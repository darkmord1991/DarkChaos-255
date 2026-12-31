/*
 * DarkChaos: the crafting orders board (professions 80-160, phase 7).
 *
 * At the board in the Jade Forest hub a player posts an order: a recipe of the 80-160 tier, every reagent it needs
 * (taken from the bags) and a tip. Any player who knows the recipe fills it at the board: the server makes the
 * product as a craft of the crafter's (the stock "Made by" line, the skill-up chance, first-craft XP, the weekly
 * boards, the Masterwork roll; no kit perks, see DCProfessions::CraftForOrder) and mails it to the requester. The tip
 * goes to the crafter by mail. The requester may cancel an open order from anywhere; an order nobody fills within
 * DC.Professions.Orders.Duration hours expires. Either way the reagents and the tip come back by mail; the posting
 * fee does not. Either player may be offline when the mail goes out.
 *
 * Playerbots fill what players leave: an order still open DC.Professions.Orders.BotFill.Delay minutes after posting
 * goes to an online bot that knows the recipe (BotFillOrders). The bot needs neither the board nor the tools; the
 * product is its craft as for a player (the Masterwork roll included), and the tip comes back to the requester with
 * the product instead of going to the bot.
 *
 * Every step is one characters-database transaction with the bag and money changes it makes, as the auction house
 * does it: posting saves the requester's inventory and gold together with the order's rows; filling writes the
 * product, both letters and the order's deletion together; cancelling and expiring write the refund and the deletion
 * together. A crash before the commit leaves the database as it was before the step, after it the step is whole.
 *
 * Deposits are item counts, not item instances (characters table dc_profession_order_reagent): reagents are plain
 * stackable goods, and a refund makes them anew. So no item is ever both in a bag and on an order.
 *
 * Threads: the requests come through DC-AddonProtocol as thread-unsafe packets and the expiry from the world update,
 * so everything here runs on the world thread while no map updates; a step may change the requester, the crafter and
 * any receiver of its letters. The board is loaded at startup and is the only writer of its tables. A fill checks,
 * makes and writes in one call, so there is no claim step and two crafters can never fill one order. Two database
 * workers write in no fixed order, so a new order takes no fill and no cancel until its rows are in (s_savingOrders):
 * a deletion that overtook the insert would leave the order to come back at the next start.
 *
 * The Professions window (DC-Professions, Orders page) talks to it over the PROF module; the board's clerk
 * (creature 360014, ScriptName npc_dc_profession_orders) opens that page.
 */

#include "dc_professions.h"

#include "AsyncCallbackProcessor.h"
#include "CharacterCache.h"
#include "Chat.h"
#include "Config.h"
#include "Containers.h"
#include "Creature.h"
#include "DatabaseEnv.h"
#include "Item.h"
#include "Log.h"
#include "Mail.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedGossip.h"
#include "SharedDefines.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "World.h"
#include "WorldSession.h"

// The addon header leans on the types above.
#include "DC/AddonExtension/dc_addon_namespace.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <ctime>
#include <limits>
#include <map>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace
{
    namespace Op = DCAddon::Opcode::Professions;

    // Written on the world thread at config (re)load; read on the world thread, and by the clerk on map threads.
    std::atomic<bool> s_ordersEnabled{true};
    std::atomic<uint32> s_durationHours{48};
    std::atomic<uint32> s_maxOpen{10};
    std::atomic<uint32> s_postingFee{10000};
    std::atomic<uint32> s_maxTipGold{10000};
    std::atomic<float> s_boardRange{15.0f};
    std::atomic<bool> s_botFillEnabled{true};
    std::atomic<uint32> s_botFillDelayMinutes{60};
    // Set once at startup: false while the characters tables are missing (the SQL is not applied yet).
    std::atomic<bool> s_tablesFound{false};

    // The board's clerk in the Jade Forest hub; the board's letters come from it.
    constexpr uint32 BoardClerk = 360014;
    constexpr uint32 ClerkTextOpen = 360014;
    constexpr uint32 ClerkTextClosed = 360015;
    constexpr uint32 GossipShowOrders = GOSSIP_ACTION_INFO_DEF + 1;

    // A page of the recipe list carries up to 8 reagents per recipe and the names of all of them; a page of the
    // board is what the window shows at once.
    constexpr uint32 RecipesPerPage = 15;
    constexpr uint32 OrdersPerPage = 12;
    constexpr uint32 ExpiryCheckIntervalMs = 60 * IN_MILLISECONDS;
    constexpr uint32 BotFillIntervalMs = 5 * MINUTE * IN_MILLISECONDS;
    // Bots fill the oldest orders first, at most this many per run.
    constexpr std::size_t BotFillsPerRun = 10;
    // Tip and fee together stay below what ModifyMoney takes (int32) and what a player may hold.
    constexpr uint32 MaxTipGoldCap = 100000;
    constexpr uint32 MaxPostingFee = 10000 * GOLD;

    enum OrderFlags : uint32
    {
        ORDER_FLAG_MINE     = 0x1,
        ORDER_FLAG_CAN_FILL = 0x2,
    };

    enum ListFilter : uint32
    {
        LIST_ALL      = 0,
        LIST_CAN_FILL = 1,
        LIST_MINE     = 2,
    };

    struct Reagent
    {
        uint32 item;
        uint32 count;
    };

    // A recipe that may be ordered: it makes one stack of one item and nothing else, from reagents alone.
    struct OrderRecipe
    {
        uint32 spell = 0;
        uint32 skill = 0;
        uint32 item = 0;
        uint32 minCount = 1;
        uint32 maxCount = 1;
        std::vector<Reagent> reagents;
    };

    struct Order
    {
        uint32 id = 0;
        ObjectGuid::LowType requester = 0;
        uint32 spell = 0;
        uint32 tip = 0;
        uint32 created = 0;
        uint32 expires = 0;
        std::vector<Reagent> reagents; // what the requester deposited: what a refund gives back
    };

    // Filled once at startup (OnBeforeWorldInitialized), read-only after.
    std::unordered_map<uint32 /*spell*/, OrderRecipe> s_orderRecipes;
    std::map<uint32 /*skill*/, std::vector<uint32 /*spell*/>> s_orderRecipesBySkill;
    std::map<uint32 /*skill*/, uint32> s_catalogRevision;

    // The open orders. World thread only (see the header); the lock is cheap insurance, taken once per request.
    std::mutex s_boardLock;
    std::map<uint32 /*id*/, Order> s_orders;
    uint32 s_nextOrderId = 1;
    // Orders whose rows are still being written, and the callbacks that wait for them.
    std::unordered_set<uint32 /*id*/> s_savingOrders;
    AsyncCallbackProcessor<TransactionCallback> s_orderSaves;

    struct StepResult
    {
        bool ok = false;
        std::string code;
        std::string message;
        uint32 id = 0;
    };

    StepResult Refuse(char const* code, std::string message)
    {
        StepResult result;
        result.code = code;
        result.message = std::move(message);
        return result;
    }

    bool TryReadUInt(DCAddon::JsonValue const& value, uint32 maxValue, uint32& out)
    {
        if (!value.IsNumber())
            return false;

        double const number = value.AsNumber();
        if (!(number >= 0.0) || number > double(maxValue) || std::floor(number) != number)
            return false;

        out = uint32(number);
        return true;
    }

    uint32 Now()
    {
        return uint32(time(nullptr));
    }

    bool BoardOpen()
    {
        return s_ordersEnabled && s_tablesFound && DCProfessions::IsEnabled();
    }

    uint32 MaxTipCopper()
    {
        return std::min(s_maxTipGold.load(), MaxTipGoldCap) * GOLD;
    }

    uint32 PostingFee()
    {
        return std::min(s_postingFee.load(), MaxPostingFee);
    }

    bool AtBoard(Player* player)
    {
        return player->IsAlive() && player->FindNearestCreature(BoardClerk, s_boardRange.load());
    }

    std::string ItemName(uint32 itemId)
    {
        ItemTemplate const* proto = sObjectMgr->GetItemTemplate(itemId);
        return proto ? proto->Name1 : Acore::StringFormat("item {}", itemId);
    }

    std::string ItemLink(uint32 itemId)
    {
        ItemTemplate const* proto = sObjectMgr->GetItemTemplate(itemId);
        if (!proto)
            return ItemName(itemId);

        return Acore::StringFormat("|c{:08x}|Hitem:{}:0:0:0:0:0:0:0:0|h[{}]|h|r", ItemQualityColors[proto->Quality],
            proto->ItemId, proto->Name1);
    }

    std::string MoneyText(uint32 copper)
    {
        uint32 const gold = copper / GOLD;
        uint32 const silver = (copper % GOLD) / SILVER;
        uint32 const rest = copper % SILVER;
        std::string text;
        if (gold)
            text += Acore::StringFormat("{}g", gold);
        if (silver)
            text += Acore::StringFormat("{}{}s", text.empty() ? "" : " ", silver);
        if (rest || text.empty())
            text += Acore::StringFormat("{}{}c", text.empty() ? "" : " ", rest);
        return text;
    }

    std::string CharacterName(ObjectGuid::LowType guid)
    {
        std::string name;
        if (!sCharacterCache->GetCharacterNameByGuid(ObjectGuid::Create<HighGuid::Player>(guid), name))
            name = "Unknown";
        return name;
    }

    // ------------------------------------------------------------------------------------------------------------
    // The recipes that may be ordered
    // ------------------------------------------------------------------------------------------------------------

    // One create-item effect and nothing else (an enchant needs the item it goes on; a random result comes from
    // loot), no cooldown (a daily transmute stays the crafter's own), no research spell, at least one reagent.
    bool MakeOrderRecipe(uint32 spellId, uint32 skill, OrderRecipe& recipe)
    {
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
        if (!spellInfo || spellInfo->Mechanic == MECHANIC_DISCOVERY || spellInfo->RecoveryTime
            || spellInfo->CategoryRecoveryTime)
            return false;

        SpellEffectInfo const* create = nullptr;
        for (SpellEffectInfo const& effect : spellInfo->Effects)
        {
            if (!effect.Effect)
                continue;

            if (effect.Effect != SPELL_EFFECT_CREATE_ITEM || create)
                return false;

            create = &effect;
        }

        if (!create || !create->ItemType)
            return false;

        ItemTemplate const* product = sObjectMgr->GetItemTemplate(create->ItemType);
        if (!product || product->Class == ITEM_CLASS_QUEST)
            return false;

        recipe.spell = spellId;
        recipe.skill = skill;
        recipe.item = product->ItemId;

        // Spell::DoCreateItem makes CalcValue of them: BasePoints plus 1 to DieSides, within one stack.
        uint32 const stack = std::max<uint32>(1, product->GetMaxStackSize());
        int32 const base = std::max(0, create->BasePoints);
        int32 const dice = std::max(0, create->DieSides);
        recipe.minCount = std::clamp<uint32>(uint32(base + (dice ? 1 : 0)), 1, stack);
        recipe.maxCount = std::clamp<uint32>(uint32(base + dice), recipe.minCount, stack);

        for (uint8 i = 0; i < MAX_SPELL_REAGENTS; ++i)
        {
            if (spellInfo->Reagent[i] <= 0 || !spellInfo->ReagentCount[i])
                continue;

            uint32 const item = uint32(spellInfo->Reagent[i]);
            if (!sObjectMgr->GetItemTemplate(item))
                return false;

            auto const same = std::find_if(recipe.reagents.begin(), recipe.reagents.end(), [item](Reagent const& r)
            {
                return r.item == item;
            });
            if (same != recipe.reagents.end())
                same->count += spellInfo->ReagentCount[i];
            else
                recipe.reagents.push_back({ item, spellInfo->ReagentCount[i] });
        }

        return !recipe.reagents.empty();
    }

    uint32 Fnv(uint32 hash, uint32 value)
    {
        for (uint8 i = 0; i < 4; ++i)
        {
            hash ^= (value >> (i * 8)) & 0xFF;
            hash *= 16777619u;
        }
        return hash;
    }

    // The recipes of the 80-160 tier that a player can learn (DCProfessions::LearnableRecipes, built by
    // dc_professions_world's startup, which runs first) and that may be ordered; per skill by product name.
    void LoadOrderRecipes()
    {
        s_orderRecipes.clear();
        s_orderRecipesBySkill.clear();
        s_catalogRevision.clear();

        for (uint32 skill : DCProfessions::RecipeSkills())
        {
            for (uint32 spellId : DCProfessions::LearnableRecipes(skill))
            {
                if (s_orderRecipes.count(spellId) || !DCProfessions::IsNewTierRecipe(spellId))
                    continue;

                OrderRecipe recipe;
                if (!MakeOrderRecipe(spellId, skill, recipe))
                    continue;

                s_orderRecipesBySkill[skill].push_back(spellId);
                s_orderRecipes.emplace(spellId, std::move(recipe));
            }
        }

        for (auto& [skill, spells] : s_orderRecipesBySkill)
        {
            std::sort(spells.begin(), spells.end(), [](uint32 a, uint32 b)
            {
                std::string const nameA = ItemName(s_orderRecipes.at(a).item);
                std::string const nameB = ItemName(s_orderRecipes.at(b).item);
                return nameA != nameB ? nameA < nameB : a < b;
            });

            uint32 hash = 2166136261u;
            for (uint32 spellId : spells)
            {
                OrderRecipe const& recipe = s_orderRecipes.at(spellId);
                hash = Fnv(Fnv(Fnv(Fnv(hash, spellId), recipe.item), recipe.minCount), recipe.maxCount);
                for (Reagent const& reagent : recipe.reagents)
                    hash = Fnv(Fnv(hash, reagent.item), reagent.count);
            }

            // 0 is what a client that holds nothing names.
            s_catalogRevision[skill] = hash ? hash : 1;
        }

        LOG_INFO("server.loading", ">> Loaded {} recipes for the crafting orders board ({} professions)",
            s_orderRecipes.size(), s_orderRecipesBySkill.size());
    }

    // ------------------------------------------------------------------------------------------------------------
    // The board's rows
    // ------------------------------------------------------------------------------------------------------------

    void LoadOrders()
    {
        s_orders.clear();
        s_nextOrderId = 1;

        if (QueryResult result = CharacterDatabase.Query("SELECT `id`, `requester`, `spell`, `tip`, `created`, "
            "`expires` FROM `dc_profession_order`"))
        {
            do
            {
                Field* fields = result->Fetch();
                Order order;
                order.id = fields[0].Get<uint32>();
                order.requester = fields[1].Get<uint32>();
                order.spell = fields[2].Get<uint32>();
                order.tip = fields[3].Get<uint32>();
                order.created = fields[4].Get<uint32>();
                order.expires = fields[5].Get<uint32>();
                s_nextOrderId = std::max(s_nextOrderId, order.id + 1);
                s_orders.emplace(order.id, std::move(order));
            } while (result->NextRow());
        }

        if (QueryResult result = CharacterDatabase.Query("SELECT `order_id`, `item`, `count` "
            "FROM `dc_profession_order_reagent` ORDER BY `order_id`, `item`"))
        {
            do
            {
                Field* fields = result->Fetch();
                auto const order = s_orders.find(fields[0].Get<uint32>());
                if (order == s_orders.end())
                {
                    // A new order with this id could not insert its own reagents.
                    s_nextOrderId = std::max(s_nextOrderId, fields[0].Get<uint32>() + 1);
                    LOG_ERROR("sql.sql", "Professions: dc_profession_order_reagent row for order {} without an order "
                        "(item {} x{}); left alone", fields[0].Get<uint32>(), fields[1].Get<uint32>(),
                        fields[2].Get<uint32>());
                    continue;
                }

                order->second.reagents.push_back({ fields[1].Get<uint32>(), fields[2].Get<uint32>() });
            } while (result->NextRow());
        }

        LOG_INFO("server.loading", ">> Loaded {} open crafting orders", s_orders.size());
    }

    void InsertOrderRows(CharacterDatabaseTransaction trans, Order const& order)
    {
        trans->Append("INSERT INTO `dc_profession_order` (`id`, `requester`, `spell`, `tip`, `created`, `expires`) "
            "VALUES ({}, {}, {}, {}, {}, {})", order.id, order.requester, order.spell, order.tip, order.created,
            order.expires);

        for (Reagent const& reagent : order.reagents)
            trans->Append("INSERT INTO `dc_profession_order_reagent` (`order_id`, `item`, `count`) VALUES ({}, {}, {})",
                order.id, reagent.item, reagent.count);
    }

    void DeleteOrderRows(CharacterDatabaseTransaction trans, uint32 id)
    {
        trans->Append("DELETE FROM `dc_profession_order_reagent` WHERE `order_id` = {}", id);
        trans->Append("DELETE FROM `dc_profession_order` WHERE `id` = {}", id);
    }

    uint32 OpenOrdersOf(ObjectGuid::LowType requester)
    {
        return uint32(std::count_if(s_orders.begin(), s_orders.end(), [requester](auto const& entry)
        {
            return entry.second.requester == requester;
        }));
    }

    uint32 ProductOf(Order const& order)
    {
        auto const recipe = s_orderRecipes.find(order.spell);
        if (recipe != s_orderRecipes.end())
            return recipe->second.item;

        // A recipe no longer on the list (data changed since the order was posted): still named in the window.
        if (SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(order.spell))
            for (SpellEffectInfo const& effect : spellInfo->Effects)
                if (effect.Effect == SPELL_EFFECT_CREATE_ITEM && effect.ItemType)
                    return effect.ItemType;

        return 0;
    }

    uint32 SkillOf(Order const& order)
    {
        auto const recipe = s_orderRecipes.find(order.spell);
        return recipe != s_orderRecipes.end() ? recipe->second.skill : 0;
    }

    // The reagents and the tip back to the requester, into the caller's transaction: a letter holds MAX_MAIL_ITEMS
    // stacks, the tip rides on the first. The requester may be offline.
    void MailRefund(CharacterDatabaseTransaction trans, Order const& order, std::string const& subject,
        std::string const& body)
    {
        ObjectGuid const requesterGuid = ObjectGuid::Create<HighGuid::Player>(order.requester);
        std::vector<Item*> items;
        for (Reagent const& reagent : order.reagents)
        {
            ItemTemplate const* proto = sObjectMgr->GetItemTemplate(reagent.item);
            if (!proto)
            {
                LOG_ERROR("scripts.dc", "Professions: order {} returns item {} x{}, which no longer exists; not sent",
                    order.id, reagent.item, reagent.count);
                continue;
            }

            uint32 const stack = std::max<uint32>(1, proto->GetMaxStackSize());
            for (uint32 left = reagent.count; left;)
            {
                uint32 const count = std::min(left, stack);
                Item* item = Item::CreateItem(reagent.item, count, nullptr);
                if (!item)
                    break;

                item->SetOwnerGUID(requesterGuid);
                item->SaveToDB(trans);
                items.push_back(item);
                left -= count;
            }
        }

        MailReceiver const receiver(ObjectAccessor::FindPlayerByLowGUID(order.requester), order.requester);
        std::size_t next = 0;
        bool money = order.tip > 0;
        do
        {
            MailDraft draft(subject, body);
            for (std::size_t n = 0; n < MAX_MAIL_ITEMS && next < items.size(); ++n)
                draft.AddItem(items[next++]);

            if (money)
            {
                draft.AddMoney(order.tip);
                money = false;
            }

            draft.SendMailTo(trans, receiver, MailSender(MAIL_CREATURE, BoardClerk));
        } while (next < items.size());
    }

    // ------------------------------------------------------------------------------------------------------------
    // Messages
    // ------------------------------------------------------------------------------------------------------------

    void SendResult(Player* player, uint32 req, char const* op, StepResult const& result)
    {
        DCAddon::JsonMessage msg(DCAddon::Module::PROFESSIONS, Op::SMSG_ORDER_RESULT);
        msg.Set("req", req);
        msg.Set("op", op);
        msg.Set("ok", result.ok);
        msg.Set("code", result.code);
        msg.Set("msg", result.message);
        msg.Set("id", result.id);
        msg.Send(player);
    }

    void SendNotice(Player* player, Order const& order, char const* what, std::string const& by)
    {
        DCAddon::JsonMessage msg(DCAddon::Module::PROFESSIONS, Op::SMSG_ORDER_NOTICE);
        msg.Set("id", order.id);
        msg.Set("what", what);
        msg.Set("item", ProductOf(order));
        msg.Set("by", by);
        msg.Send(player);
    }

    void SendOpen(Player* player)
    {
        DCAddon::JsonMessage msg(DCAddon::Module::PROFESSIONS, Op::SMSG_ORDERS_OPEN);
        msg.Set("board", true);
        msg.Send(player);
    }

    void SendRecipes(Player* player, uint32 skill, uint32 held)
    {
        auto const spells = s_orderRecipesBySkill.find(skill);
        uint32 const revision = spells != s_orderRecipesBySkill.end() ? s_catalogRevision.at(skill) : 0;
        if (spells == s_orderRecipesBySkill.end() || held == revision)
        {
            DCAddon::JsonMessage current(DCAddon::Module::PROFESSIONS, Op::SMSG_ORDER_RECIPES);
            current.Set("skill", skill);
            current.Set("rev", revision);
            current.Set("current", true);
            current.Send(player);
            return;
        }

        uint32 const total = uint32(spells->second.size());
        uint32 const pages = std::max<uint32>(1, (total + RecipesPerPage - 1) / RecipesPerPage);
        for (uint32 page = 0; page < pages; ++page)
        {
            DCAddon::JsonValue rows;
            rows.SetArray();
            DCAddon::JsonValue names;
            names.SetArray();
            std::unordered_set<uint32> named;
            auto name = [&names, &named](uint32 itemId)
            {
                ItemTemplate const* proto = sObjectMgr->GetItemTemplate(itemId);
                if (!proto || !named.insert(itemId).second)
                    return;

                DCAddon::JsonValue entry;
                entry.SetArray(3);
                entry.Push(DCAddon::JsonValue(itemId));
                entry.Push(DCAddon::JsonValue(proto->Name1));
                entry.Push(DCAddon::JsonValue(proto->Quality));
                names.Push(std::move(entry));
            };

            for (uint32 index = page * RecipesPerPage; index < std::min(total, (page + 1) * RecipesPerPage); ++index)
            {
                OrderRecipe const& recipe = s_orderRecipes.at(spells->second[index]);
                DCAddon::JsonValue reagents;
                reagents.SetArray(recipe.reagents.size() * 2);
                for (Reagent const& reagent : recipe.reagents)
                {
                    reagents.Push(DCAddon::JsonValue(reagent.item));
                    reagents.Push(DCAddon::JsonValue(reagent.count));
                    name(reagent.item);
                }

                DCAddon::JsonValue row;
                row.SetArray(5);
                row.Push(DCAddon::JsonValue(recipe.spell));
                row.Push(DCAddon::JsonValue(recipe.item));
                row.Push(DCAddon::JsonValue(recipe.minCount));
                row.Push(DCAddon::JsonValue(recipe.maxCount));
                row.Push(std::move(reagents));
                rows.Push(std::move(row));
                name(recipe.item);
            }

            DCAddon::JsonMessage msg(DCAddon::Module::PROFESSIONS, Op::SMSG_ORDER_RECIPES);
            msg.Set("skill", skill);
            msg.Set("rev", revision);
            msg.Set("page", page + 1);
            msg.Set("pages", pages);
            msg.Set("r", std::move(rows));
            msg.Set("n", std::move(names));
            msg.Send(player);
        }
    }

    // Caller holds s_boardLock.
    void SendOrderList(Player* player, uint32 filter, uint32 skill, uint32 page)
    {
        ObjectGuid::LowType const self = player->GetGUID().GetCounter();
        std::vector<Order const*> shown;
        for (auto const& [id, order] : s_orders)
        {
            bool const mine = order.requester == self;
            if (filter == LIST_MINE && !mine)
                continue;

            if (filter == LIST_CAN_FILL && (mine || !player->HasSpell(order.spell)))
                continue;

            if (skill && SkillOf(order) != skill)
                continue;

            shown.push_back(&order);
        }

        // Newest first.
        std::sort(shown.begin(), shown.end(), [](Order const* a, Order const* b)
        {
            return a->id > b->id;
        });

        uint32 const total = uint32(shown.size());
        uint32 const pages = std::max<uint32>(1, (total + OrdersPerPage - 1) / OrdersPerPage);
        page = std::clamp<uint32>(page, 1, pages);

        DCAddon::JsonValue rows;
        rows.SetArray();
        for (uint32 index = (page - 1) * OrdersPerPage; index < std::min(total, page * OrdersPerPage); ++index)
        {
            Order const& order = *shown[index];
            uint32 flags = 0;
            if (order.requester == self)
                flags |= ORDER_FLAG_MINE;
            else if (s_orderRecipes.count(order.spell) && player->HasSpell(order.spell))
                flags |= ORDER_FLAG_CAN_FILL;

            DCAddon::JsonValue row;
            row.SetArray(8);
            row.Push(DCAddon::JsonValue(order.id));
            row.Push(DCAddon::JsonValue(order.spell));
            row.Push(DCAddon::JsonValue(SkillOf(order)));
            row.Push(DCAddon::JsonValue(ProductOf(order)));
            row.Push(DCAddon::JsonValue(order.tip));
            row.Push(DCAddon::JsonValue(order.expires));
            row.Push(DCAddon::JsonValue(flags));
            row.Push(DCAddon::JsonValue(CharacterName(order.requester)));
            rows.Push(std::move(row));
        }

        DCAddon::JsonValue skills;
        skills.SetArray();
        for (auto const& [skillId, spells] : s_orderRecipesBySkill)
            skills.Push(DCAddon::JsonValue(skillId));

        DCAddon::JsonMessage msg(DCAddon::Module::PROFESSIONS, Op::SMSG_ORDER_LIST);
        msg.Set("enabled", BoardOpen());
        msg.Set("f", filter);
        msg.Set("skill", skill);
        msg.Set("page", page);
        msg.Set("pages", pages);
        msg.Set("total", total);
        msg.Set("board", AtBoard(player));
        msg.Set("now", Now());
        msg.Set("mine", OpenOrdersOf(self));
        msg.Set("max", s_maxOpen.load());
        msg.Set("fee", PostingFee());
        msg.Set("maxTip", MaxTipCopper());
        msg.Set("botFill", s_botFillEnabled ? s_botFillDelayMinutes.load() : 0u);
        msg.Set("skills", std::move(skills));
        msg.Set("o", std::move(rows));
        msg.Send(player);
    }

    // ------------------------------------------------------------------------------------------------------------
    // The steps. Each holds s_boardLock (its caller takes it) and commits one transaction.
    // ------------------------------------------------------------------------------------------------------------

    // Gear the requester could never use is refused before anything is taken.
    bool CanUseProduct(Player* player, ItemTemplate const* proto)
    {
        if (proto->AllowableClass > 0 && !(uint32(proto->AllowableClass) & player->getClassMask()))
            return false;

        if (proto->AllowableRace > 0 && !(uint32(proto->AllowableRace) & player->getRaceMask()))
            return false;

        return !proto->RequiredSkill || player->GetSkillValue(proto->RequiredSkill) >= proto->RequiredSkillRank;
    }

    // The posting transaction is through. A failed one was rolled back: in the database the reagents never left the
    // bags, so they are back at the next login, but the gold is only written with the next save. That goes back by mail.
    void OnOrderSaved(uint32 id, uint32 cost, bool success)
    {
        std::lock_guard<std::mutex> lock(s_boardLock);
        s_savingOrders.erase(id);
        if (success)
            return;

        auto const entry = s_orders.find(id);
        if (entry == s_orders.end())
            return;

        ObjectGuid::LowType const requester = entry->second.requester;
        std::string const product = ItemName(ProductOf(entry->second));
        s_orders.erase(entry);
        LOG_ERROR("scripts.dc", "Professions: crafting order {} of guid {} could not be saved and is off the board; "
            "{} copper go back by mail", id, requester, cost);
        if (!cost)
            return;

        MailDraft draft(Acore::StringFormat("Order not posted: {}", product),
            "The board could not keep your crafting order. Here are the tip and the posting fee. The reagents are back "
            "in your bags when you log in again.");
        draft.AddMoney(cost);
        CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
        draft.SendMailTo(trans, MailReceiver(ObjectAccessor::FindPlayerByLowGUID(requester), requester),
            MailSender(MAIL_CREATURE, BoardClerk));
        CharacterDatabase.CommitTransaction(trans);
    }

    StepResult Post(Player* player, uint32 spellId, uint32 tip)
    {
        if (!BoardOpen())
            return Refuse("disabled", "The crafting orders board is closed.");

        if (!AtBoard(player))
            return Refuse("board", "Orders are posted at the Crafting Orders board in the Jade Forest.");

        auto const recipe = s_orderRecipes.find(spellId);
        if (recipe == s_orderRecipes.end())
            return Refuse("recipe", "That recipe cannot be ordered.");

        ItemTemplate const* product = sObjectMgr->GetItemTemplate(recipe->second.item);
        if (!product)
            return Refuse("recipe", "That recipe cannot be ordered.");

        if (!CanUseProduct(player, product))
            return Refuse("unusable", Acore::StringFormat("You could not use {}.", product->Name1));

        if (player->GetTradeData())
            return Refuse("trade", "Finish the trade first.");

        ObjectGuid::LowType const self = player->GetGUID().GetCounter();
        uint32 const maxOpen = s_maxOpen;
        if (OpenOrdersOf(self) >= maxOpen)
            return Refuse("limit", Acore::StringFormat("You have {} open orders, the most the board takes.", maxOpen));

        if (tip > MaxTipCopper())
            return Refuse("tip", Acore::StringFormat("The tip may be {} at most.", MoneyText(MaxTipCopper())));

        uint32 const cost = tip + PostingFee();
        if (!player->HasEnoughMoney(cost))
            return Refuse("money", Acore::StringFormat("The tip and the posting fee come to {}.", MoneyText(cost)));

        for (Reagent const& reagent : recipe->second.reagents)
            if (!player->HasItemCount(reagent.item, reagent.count))
                return Refuse("reagents", Acore::StringFormat("You need {} x{} in your bags.", ItemName(reagent.item),
                    reagent.count));

        // Everything is there: take it, then write the bags, the gold and the order in one transaction.
        for (Reagent const& reagent : recipe->second.reagents)
            player->DestroyItemCount(reagent.item, reagent.count, true);

        if (cost)
            player->ModifyMoney(-int32(cost));

        Order order;
        order.id = s_nextOrderId++;
        order.requester = self;
        order.spell = spellId;
        order.tip = tip;
        order.created = Now();
        order.expires = order.created + s_durationHours * HOUR;
        order.reagents = recipe->second.reagents;

        CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
        player->SaveInventoryAndGoldToDB(trans);
        InsertOrderRows(trans, order);
        s_savingOrders.insert(order.id);
        s_orderSaves.AddCallback(CharacterDatabase.AsyncCommitTransaction(trans)).AfterComplete(
            [id = order.id, cost](bool success) { OnOrderSaved(id, cost, success); });

        LOG_INFO("scripts.dc", "Professions: {} posted crafting order {} for {} (spell {}), tip {}, fee {}",
            player->GetName(), order.id, product->ItemId, spellId, tip, cost - tip);

        StepResult result;
        result.ok = true;
        result.id = order.id;
        result.message = Acore::StringFormat("Your order for {} is on the board.", product->Name1);
        s_orders.emplace(order.id, std::move(order));
        return result;
    }

    bool HasTools(Player* player, SpellInfo const* spellInfo)
    {
        for (uint32 totem : spellInfo->Totem)
            if (totem && !player->HasItemCount(totem, 1))
                return false;

        for (uint32 category : spellInfo->TotemCategory)
            if (category && !player->HasItemTotemCategory(category))
                return false;

        return true;
    }

    // Makes the order's product as the crafter's craft, then writes it, the letters and the order's deletion in one
    // transaction. The caller has checked the crafter, and passes a copy of the order: it leaves s_orders here. A
    // player crafter gets the tip by mail; with byBot the tip goes back to the requester with the product.
    StepResult MakeOrder(Player* crafter, Order const& order, OrderRecipe const& recipe, ItemTemplate const* proto,
        bool byBot)
    {
        // Made in no bag: a new item's slot is 0, which an item outside any bag reads as the head slot, so enchant
        // code would apply its stats to the crafter. Owned by nobody until it is written, so nothing queues it for a
        // player's inventory save either.
        uint32 const count = urand(recipe.minCount, recipe.maxCount);
        Item* product = Item::CreateItem(proto->ItemId, count, nullptr);
        if (!product)
            return Refuse("failed", "The order could not be filled.");

        product->SetSlot(NULL_SLOT);
        if (proto->HasSignature())
            product->SetGuidValue(ITEM_FIELD_CREATOR, crafter->GetGUID());

        // What Spell::DoCreateItem runs for a crafted item (the random-enchant roll), then the craft itself.
        sScriptMgr->OnPlayerCreateItem(crafter, product, count);
        bool const masterwork = DCProfessions::CraftForOrder(crafter, order.spell, product, order.requester);

        ObjectGuid const requesterGuid = ObjectGuid::Create<HighGuid::Player>(order.requester);
        product->SetOwnerGUID(requesterGuid);

        std::string const crafterName = crafter->GetName();
        bool const tipBack = byBot && order.tip;
        Player* requester = ObjectAccessor::FindPlayerByLowGUID(order.requester);
        CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
        product->SaveToDB(trans);

        std::string body = Acore::StringFormat("{} filled your crafting order.{}", crafterName,
            masterwork ? " It came out as a Masterwork." : "");
        if (tipBack)
            body += Acore::StringFormat("\n\nNo player took it within {} minutes, so your tip of {} comes back "
                "with it.", s_botFillDelayMinutes.load(), MoneyText(order.tip));

        MailDraft productMail(Acore::StringFormat("Crafting order: {}", proto->Name1), body);
        productMail.AddItem(product);
        if (tipBack)
            productMail.AddMoney(order.tip);

        productMail.SendMailTo(trans, MailReceiver(requester, order.requester), MailSender(MAIL_CREATURE, BoardClerk));

        if (order.tip && !byBot)
        {
            MailDraft tipMail(Acore::StringFormat("Tip for {}", proto->Name1), Acore::StringFormat(
                "{} thanks you for filling the crafting order.", CharacterName(order.requester)));
            tipMail.AddMoney(order.tip);
            tipMail.SendMailTo(trans, MailReceiver(crafter, crafter->GetGUID().GetCounter()),
                MailSender(MAIL_CREATURE, BoardClerk));
        }

        DeleteOrderRows(trans, order.id);
        CharacterDatabase.CommitTransaction(trans);
        s_orders.erase(order.id);

        LOG_INFO("scripts.dc", "Professions: {}{} filled crafting order {} ({} x{}, spell {}) for guid {}{}, tip {}{}",
            byBot ? "bot " : "", crafterName, order.id, proto->ItemId, count, order.spell, order.requester,
            masterwork ? ", Masterwork" : "", order.tip, tipBack ? " (returned)" : "");

        if (requester)
        {
            ChatHandler(requester->GetSession()).PSendSysMessage("Your crafting order for {} was filled by {}: it "
                "waits in your mailbox{}.", ItemLink(proto->ItemId), crafterName, tipBack ? " with your tip" : "");
            SendNotice(requester, order, "filled", crafterName);
        }

        StepResult result;
        result.ok = true;
        result.id = order.id;
        result.message = order.tip ? Acore::StringFormat("Order filled. The tip of {} comes by mail.",
            MoneyText(order.tip)) : std::string("Order filled.");
        return result;
    }

    StepResult Fill(Player* player, uint32 id)
    {
        if (!BoardOpen())
            return Refuse("disabled", "The crafting orders board is closed.");

        if (!AtBoard(player))
            return Refuse("board", "Orders are filled at the Crafting Orders board in the Jade Forest.");

        auto const entry = s_orders.find(id);
        if (entry == s_orders.end())
            return Refuse("missing", "That order is gone: filled, cancelled or expired.");

        Order const order = entry->second;
        ObjectGuid::LowType const self = player->GetGUID().GetCounter();
        if (order.requester == self)
            return Refuse("own", "You cannot fill your own order.");

        auto const recipe = s_orderRecipes.find(order.spell);
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(order.spell);
        ItemTemplate const* proto = recipe != s_orderRecipes.end()
            ? sObjectMgr->GetItemTemplate(recipe->second.item) : nullptr;
        if (!spellInfo || !proto)
            return Refuse("recipe", "That recipe can no longer be ordered; its requester may cancel the order.");

        if (!player->HasSpell(order.spell))
            return Refuse("known", "You do not know that recipe.");

        if (!HasTools(player, spellInfo))
            return Refuse("tools", "You do not carry the tools the recipe needs.");

        return MakeOrder(player, order, recipe->second, proto, false);
    }

    // The online playerbots (no gameplay-test actors). Nobody logs out while the world update runs the board's steps
    // (sessions update before it).
    std::vector<Player*> OnlineBots()
    {
        std::vector<Player*> bots;
        std::shared_lock<std::shared_mutex> playersLock(*HashMapHolder<Player>::GetLock());
        for (auto const& [guid, player] : ObjectAccessor::GetPlayers())
            if (player && player->IsInWorld() && !player->GetMovementMgr().IsBeingTeleported() &&
                DCProfessions::IsBot(player))
                bots.push_back(player);

        return bots;
    }

    // A random one of the bots that knows the order's recipe and is not its requester, or nullptr.
    Player* PickBot(std::vector<Player*> const& bots, Order const& order)
    {
        std::vector<Player*> able;
        for (Player* bot : bots)
            if (bot->GetGUID().GetCounter() != order.requester && bot->HasSpell(order.spell))
                able.push_back(bot);

        return able.empty() ? nullptr : Acore::Containers::SelectRandomContainerElement(able);
    }

    // World thread, every five minutes: an order that no player filled within DC.Professions.Orders.BotFill.Delay
    // minutes goes to an online playerbot that knows its recipe, picked at random, as that bot's craft; the oldest
    // orders first, BotFillsPerRun per run. A bot needs neither the board nor the tools, and it takes no tip: the tip
    // comes back to the requester with the product. An order that no online bot can make waits for the next run.
    void BotFillOrders()
    {
        if (!s_botFillEnabled || !BoardOpen())
            return;

        std::lock_guard<std::mutex> lock(s_boardLock);
        uint32 const now = Now();
        uint32 const delay = s_botFillDelayMinutes * MINUTE;
        std::vector<uint32> due;
        for (auto const& [id, order] : s_orders)
            if (order.created + delay <= now && s_orderRecipes.count(order.spell) && !s_savingOrders.count(id))
                due.push_back(id);

        if (due.empty())
            return;

        // Gathered once per run. Orders no online bot can make do not count towards the limit: they would hold back
        // every order behind them.
        std::vector<Player*> const bots = OnlineBots();
        std::unordered_set<uint32 /*spell*/> unknownRecipes;
        std::size_t filled = 0;
        for (uint32 id : due)
        {
            if (filled >= BotFillsPerRun)
                break;

            Order const order = s_orders.at(id);
            if (unknownRecipes.count(order.spell))
                continue;

            OrderRecipe const& recipe = s_orderRecipes.at(order.spell);
            ItemTemplate const* proto = sObjectMgr->GetItemTemplate(recipe.item);
            if (!proto)
                continue;

            Player* bot = PickBot(bots, order);
            if (!bot)
                unknownRecipes.insert(order.spell);
            else if (MakeOrder(bot, order, recipe, proto, true).ok)
                ++filled;
        }
    }

    StepResult Cancel(Player* player, uint32 id)
    {
        if (!s_tablesFound)
            return Refuse("disabled", "The crafting orders board is closed.");

        auto const entry = s_orders.find(id);
        if (entry == s_orders.end())
            return Refuse("missing", "That order is gone: filled, cancelled or expired.");

        Order const order = entry->second;
        if (order.requester != player->GetGUID().GetCounter())
            return Refuse("own", "Only its requester may cancel an order.");

        // Allowed with the board closed and away from it: it only gives back.
        std::string const product = ItemName(ProductOf(order));
        CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
        MailRefund(trans, order, Acore::StringFormat("Order cancelled: {}", product),
            "You cancelled your crafting order. Here are its reagents and its tip.");
        DeleteOrderRows(trans, order.id);
        CharacterDatabase.CommitTransaction(trans);
        s_orders.erase(order.id);

        LOG_INFO("scripts.dc", "Professions: {} cancelled crafting order {} (spell {})", player->GetName(), order.id,
            order.spell);

        StepResult result;
        result.ok = true;
        result.id = order.id;
        result.message = "Order cancelled. The reagents and the tip come back by mail.";
        return result;
    }

    // One order goes back to its requester: the refund and the deletion in one transaction. The caller holds
    // s_boardLock and passes a copy (the order leaves s_orders here).
    void ExpireOne(Order const order)
    {
        std::string const product = ItemName(ProductOf(order));
        CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
        MailRefund(trans, order, Acore::StringFormat("Order expired: {}", product),
            "Nobody filled your crafting order in time. Here are its reagents and its tip.");
        DeleteOrderRows(trans, order.id);
        CharacterDatabase.CommitTransaction(trans);
        s_orders.erase(order.id);

        LOG_INFO("scripts.dc", "Professions: crafting order {} of guid {} (spell {}) expired", order.id,
            order.requester, order.spell);

        if (Player* requester = ObjectAccessor::FindPlayerByLowGUID(order.requester))
        {
            ChatHandler(requester->GetSession()).PSendSysMessage("Your crafting order for {} expired: its "
                "reagents and its tip wait in your mailbox.", ItemLink(ProductOf(order)));
            SendNotice(requester, order, "expired", "");
        }
    }

    // World thread, once a minute: every order past its time goes back to its requester, each in its own
    // transaction.
    void ExpireOrders()
    {
        std::lock_guard<std::mutex> lock(s_boardLock);
        uint32 const now = Now();
        std::vector<uint32> expired;
        for (auto const& [id, order] : s_orders)
            if (order.expires <= now)
                expired.push_back(id);

        for (uint32 id : expired)
            ExpireOne(s_orders.at(id));
    }

    // ------------------------------------------------------------------------------------------------------------
    // Handlers (DC-AddonProtocol, world thread)
    // ------------------------------------------------------------------------------------------------------------

    bool CanAsk(Player* player)
    {
        return player && player->GetSession();
    }

    void HandleOrderRecipes(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!CanAsk(player))
            return;

        DCAddon::JsonValue const json = DCAddon::GetJsonData(msg);
        uint32 skill = 0;
        uint32 held = 0;
        TryReadUInt(json["skill"], std::numeric_limits<uint16>::max(), skill);
        TryReadUInt(json["rev"], std::numeric_limits<uint32>::max(), held);
        SendRecipes(player, skill, held);
    }

    void HandleOrderList(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!CanAsk(player))
            return;

        DCAddon::JsonValue const json = DCAddon::GetJsonData(msg);
        uint32 filter = LIST_ALL;
        uint32 skill = 0;
        uint32 page = 1;
        TryReadUInt(json["f"], LIST_MINE, filter);
        TryReadUInt(json["skill"], std::numeric_limits<uint16>::max(), skill);
        TryReadUInt(json["page"], std::numeric_limits<uint16>::max(), page);

        std::lock_guard<std::mutex> lock(s_boardLock);
        SendOrderList(player, filter, skill, page);
    }

    void HandleOrderPost(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!CanAsk(player))
            return;

        DCAddon::JsonValue const json = DCAddon::GetJsonData(msg);
        uint32 req = 0;
        uint32 spell = 0;
        uint32 tip = 0;
        TryReadUInt(json["req"], std::numeric_limits<uint32>::max(), req);
        bool const valid = TryReadUInt(json["spell"], std::numeric_limits<uint32>::max(), spell)
            && TryReadUInt(json["tip"], std::numeric_limits<uint32>::max(), tip);

        std::lock_guard<std::mutex> lock(s_boardLock);
        SendResult(player, req, "post", valid ? Post(player, spell, tip) : Refuse("request", "Bad request."));
    }

    // For the two requests that delete an order's rows. The gameplay tests run the steps without it.
    bool IsBeingSaved(uint32 id)
    {
        return s_savingOrders.count(id) != 0;
    }

    StepResult RefuseBeingSaved()
    {
        return Refuse("busy", "That order is still being posted. Try again in a moment.");
    }

    void HandleOrderFill(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!CanAsk(player))
            return;

        DCAddon::JsonValue const json = DCAddon::GetJsonData(msg);
        uint32 req = 0;
        uint32 id = 0;
        TryReadUInt(json["req"], std::numeric_limits<uint32>::max(), req);
        bool const valid = TryReadUInt(json["id"], std::numeric_limits<uint32>::max(), id);

        std::lock_guard<std::mutex> lock(s_boardLock);
        SendResult(player, req, "fill", !valid ? Refuse("request", "Bad request.")
            : IsBeingSaved(id) ? RefuseBeingSaved() : Fill(player, id));
    }

    void HandleOrderCancel(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!CanAsk(player))
            return;

        DCAddon::JsonValue const json = DCAddon::GetJsonData(msg);
        uint32 req = 0;
        uint32 id = 0;
        TryReadUInt(json["req"], std::numeric_limits<uint32>::max(), req);
        bool const valid = TryReadUInt(json["id"], std::numeric_limits<uint32>::max(), id);

        std::lock_guard<std::mutex> lock(s_boardLock);
        SendResult(player, req, "cancel", !valid ? Refuse("request", "Bad request.")
            : IsBeingSaved(id) ? RefuseBeingSaved() : Cancel(player, id));
    }

    DCProfessionOrdersTest::Result ToTestResult(StepResult const& step)
    {
        DCProfessionOrdersTest::Result result;
        result.ok = step.ok;
        result.code = step.ok ? "ok" : step.code;
        result.message = step.message;
        result.id = step.id;
        return result;
    }
}

// ----------------------------------------------------------------------------------------------------------------
// For the gameplay test harness (dc_professions.h): the same steps on the world thread, under the same lock.
// ----------------------------------------------------------------------------------------------------------------

DCProfessionOrdersTest::Result DCProfessionOrdersTest::PostOrder(Player* requester, uint32 spellId, uint32 tip)
{
    std::lock_guard<std::mutex> lock(s_boardLock);
    return ToTestResult(Post(requester, spellId, tip));
}

DCProfessionOrdersTest::Result DCProfessionOrdersTest::FillOrder(Player* crafter, uint32 orderId)
{
    std::lock_guard<std::mutex> lock(s_boardLock);
    return ToTestResult(Fill(crafter, orderId));
}

DCProfessionOrdersTest::Result DCProfessionOrdersTest::CancelOrder(Player* requester, uint32 orderId)
{
    std::lock_guard<std::mutex> lock(s_boardLock);
    return ToTestResult(Cancel(requester, orderId));
}

DCProfessionOrdersTest::Result DCProfessionOrdersTest::BotFillOrder(uint32 orderId)
{
    if (!s_botFillEnabled || !BoardOpen())
        return ToTestResult(Refuse("disabled", "Bots do not fill orders (board or BotFill off)."));

    std::lock_guard<std::mutex> lock(s_boardLock);
    auto const entry = s_orders.find(orderId);
    if (entry == s_orders.end())
        return ToTestResult(Refuse("missing", "That order is gone: filled, cancelled or expired."));

    Order const order = entry->second;
    auto const recipe = s_orderRecipes.find(order.spell);
    ItemTemplate const* proto = recipe != s_orderRecipes.end()
        ? sObjectMgr->GetItemTemplate(recipe->second.item) : nullptr;
    if (!proto)
        return ToTestResult(Refuse("recipe", "That recipe can no longer be ordered."));

    Player* bot = PickBot(OnlineBots(), order);
    if (!bot)
        return ToTestResult(Refuse("nobot", "No online bot knows the recipe."));

    return ToTestResult(MakeOrder(bot, order, recipe->second, proto, true));
}

DCProfessionOrdersTest::Result DCProfessionOrdersTest::ExpireOrder(uint32 orderId)
{
    std::lock_guard<std::mutex> lock(s_boardLock);
    auto const entry = s_orders.find(orderId);
    if (entry == s_orders.end())
        return ToTestResult(Refuse("missing", "That order is gone: filled, cancelled or expired."));

    ExpireOne(entry->second);

    StepResult done;
    done.ok = true;
    done.id = orderId;
    done.message = "Order expired. The reagents and the tip come back by mail.";
    return ToTestResult(done);
}

bool DCProfessionOrdersTest::IsOrderOpen(uint32 orderId)
{
    std::lock_guard<std::mutex> lock(s_boardLock);
    return s_orders.count(orderId) != 0;
}

uint32 DCProfessionOrdersTest::OpenOrders(ObjectGuid::LowType requester)
{
    std::lock_guard<std::mutex> lock(s_boardLock);
    return OpenOrdersOf(requester);
}

uint32 DCProfessionOrdersTest::DiscardOrders(ObjectGuid::LowType requester)
{
    std::lock_guard<std::mutex> lock(s_boardLock);
    std::vector<uint32> mine;
    for (auto const& [id, order] : s_orders)
        if (order.requester == requester)
            mine.push_back(id);

    if (mine.empty())
        return 0;

    CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
    for (uint32 id : mine)
        DeleteOrderRows(trans, id);
    CharacterDatabase.CommitTransaction(trans);

    for (uint32 id : mine)
        s_orders.erase(id);

    LOG_INFO("scripts.dc", "Professions: {} crafting orders of guid {} discarded (gameplay test cleanup)",
        mine.size(), requester);
    return uint32(mine.size());
}

class dc_professions_orders_world : public WorldScript
{
public:
    dc_professions_orders_world() : WorldScript("dc_professions_orders_world",
        { WORLDHOOK_ON_AFTER_CONFIG_LOAD, WORLDHOOK_ON_BEFORE_WORLD_INITIALIZED, WORLDHOOK_ON_UPDATE }) { }

    void OnAfterConfigLoad(bool /*reload*/) override
    {
        s_ordersEnabled = sConfigMgr->GetOption<bool>("DC.Professions.Orders.Enable", true);
        s_durationHours = std::clamp<uint32>(sConfigMgr->GetOption<uint32>("DC.Professions.Orders.Duration", 48), 1,
            24 * 30);
        s_maxOpen = sConfigMgr->GetOption<uint32>("DC.Professions.Orders.MaxOpen", 10);
        s_postingFee = sConfigMgr->GetOption<uint32>("DC.Professions.Orders.PostingFee", 10000);
        s_maxTipGold = sConfigMgr->GetOption<uint32>("DC.Professions.Orders.MaxTip", 10000);
        s_boardRange = std::clamp(sConfigMgr->GetOption<float>("DC.Professions.Orders.BoardRange", 15.0f), 5.0f,
            100.0f);
        s_botFillEnabled = sConfigMgr->GetOption<bool>("DC.Professions.Orders.BotFill.Enable", true);
        s_botFillDelayMinutes = std::min<uint32>(
            sConfigMgr->GetOption<uint32>("DC.Professions.Orders.BotFill.Delay", 60), 30 * 24 * 60);
    }

    // After dc_professions_world's (AddSC_dc_professions registers this script after its own), so the recipe
    // index is built. No map runs yet.
    void OnBeforeWorldInitialized() override
    {
        LoadOrderRecipes();

        s_tablesFound = bool(CharacterDatabase.Query("SHOW TABLES LIKE 'dc_profession_order'"))
            && bool(CharacterDatabase.Query("SHOW TABLES LIKE 'dc_profession_order_reagent'"));
        if (!s_tablesFound)
        {
            LOG_ERROR("sql.sql", "Tables dc_profession_order / dc_profession_order_reagent are missing (characters "
                "database): the crafting orders board is closed. Apply Custom feature SQLs/chardb/Professions255.");
            return;
        }

        std::lock_guard<std::mutex> lock(s_boardLock);
        LoadOrders();
    }

    // Expiry runs while the board is open or closed: a closed board still gives back what it holds. Bots fill only
    // while it is open.
    void OnUpdate(uint32 diff) override
    {
        s_orderSaves.ProcessReadyCallbacks();

        if (_botFillTimer > diff)
            _botFillTimer -= diff;
        else
        {
            _botFillTimer = BotFillIntervalMs;
            BotFillOrders();
        }

        if (_expiryTimer > diff)
        {
            _expiryTimer -= diff;
            return;
        }

        _expiryTimer = ExpiryCheckIntervalMs;
        if (s_tablesFound)
            ExpireOrders();
    }

private:
    uint32 _expiryTimer = ExpiryCheckIntervalMs;
    uint32 _botFillTimer = BotFillIntervalMs;
};

class dc_professions_orders_player : public PlayerScript
{
public:
    dc_professions_orders_player() : PlayerScript("dc_professions_orders_player",
        { PLAYERHOOK_ON_DELETE_FROM_DB }) { }

    // A deleted character's orders go with it (its mail does too); nothing is sent back.
    void OnPlayerDeleteFromDB(CharacterDatabaseTransaction trans, uint32 requester) override
    {
        if (!s_tablesFound)
            return;

        std::lock_guard<std::mutex> lock(s_boardLock);
        uint32 removed = 0;
        for (auto order = s_orders.begin(); order != s_orders.end();)
        {
            if (order->second.requester != requester)
            {
                ++order;
                continue;
            }

            order = s_orders.erase(order);
            ++removed;
        }

        // By requester, so also rows the board never loaded.
        trans->Append("DELETE r FROM `dc_profession_order_reagent` r JOIN `dc_profession_order` o "
            "ON o.`id` = r.`order_id` WHERE o.`requester` = {}", requester);
        trans->Append("DELETE FROM `dc_profession_order` WHERE `requester` = {}", requester);

        if (removed)
            LOG_INFO("scripts.dc", "Professions: {} crafting orders of deleted character {} removed", removed,
                requester);
    }
};

// The board's clerk: shows the board in the Professions window. Its text says where the window comes from.
class npc_dc_profession_orders : public CreatureScript
{
public:
    npc_dc_profession_orders() : CreatureScript("npc_dc_profession_orders") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        ClearGossipMenuFor(player);
        bool const open = BoardOpen();
        if (open)
        {
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Show me the crafting orders.", GOSSIP_SENDER_MAIN,
                GossipShowOrders);
            SendOpen(player);
        }

        SendGossipMenuFor(player, open ? ClerkTextOpen : ClerkTextClosed, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* /*creature*/, uint32 /*sender*/, uint32 action) override
    {
        CloseGossipMenuFor(player);
        if (action == GossipShowOrders && BoardOpen())
            SendOpen(player);

        return true;
    }
};

void AddSC_dc_professions_orders()
{
    new dc_professions_orders_world();
    new dc_professions_orders_player();
    new npc_dc_profession_orders();

    namespace Module = DCAddon::Module;
    DC_REGISTER_HANDLER(Module::PROFESSIONS, Op::CMSG_ORDER_RECIPES, HandleOrderRecipes);
    DC_REGISTER_HANDLER(Module::PROFESSIONS, Op::CMSG_ORDER_LIST, HandleOrderList);
    DC_REGISTER_HANDLER(Module::PROFESSIONS, Op::CMSG_ORDER_POST, HandleOrderPost);
    DC_REGISTER_HANDLER(Module::PROFESSIONS, Op::CMSG_ORDER_FILL, HandleOrderFill);
    DC_REGISTER_HANDLER(Module::PROFESSIONS, Op::CMSG_ORDER_CANCEL, HandleOrderCancel);
}
