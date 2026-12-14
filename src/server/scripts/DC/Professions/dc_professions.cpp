/*
 * DarkChaos: professions above Grand Master (skill 450).
 *
 * Ranks 7-10 (Illustrious Grand Master, Zen Master, Exalted Master, Chaos Master) raise the profession cap to
 * 525 / 600 / 675 / 750 at levels 100 / 120 / 140 / 160; ranks 11-13 (Draenor, Legion and Azerothian Master) to
 * 825 / 900 / 975 at 180 / 200 / 220 for the 160-220 band. The ranks themselves are data: spells,
 * SkillLineAbility, SkillTiers, spell_ranks and trainer rows written by tools/professions/gen_professions.py.
 * This script covers the places where the core stops at 450, and the parts of gathering that are not data:
 *
 * - Skill-reward spells. Player::UpdateSkillPro learns what a profession grants at a skill value
 *   (SkillLineAbility AcquireMethod 1) only when the skill crosses 75, 150, ... 450 (bonusSkillLevels in
 *   PlayerUpdates.cpp). Crossing a rank cap above 450 (525 ... 975) does the same here. Login already learns
 *   all of them.
 * - Fishing. Player::UpdateFishingSkill gives a point on every catch above 450, where its table ends
 *   (getProbabilityOfLevelUp). Above 450 a point takes DC.Professions.Fishing.CatchesPerPoint catches on
 *   average instead; below 450 nothing changes.
 * - Gathering XP. A node, herb or skinned corpse that is not grey for the gatherer gives a share of a
 *   same-level kill (DC.Professions.GatheringXP.*), through the normal XP hooks. Not below level 81, so
 *   levels 1-80 are untouched.
 * - The profession kit. Kit pieces (world table dc_profession_kit) work from the bags: a tool for one more
 *   ore, herb or leather, a first accessory for a bonus item, a second accessory for the zone's signature
 *   material (dc_profession_zone_material). Only the best tier per slot counts, and a piece counts only while
 *   the skill reaches its RequiredSkillRank. Nothing is equipped and no aura is applied, so selling or mailing a
 *   piece leaves nothing behind. The accessories pay only on a node or corpse that is not grey (the tool on every
 *   one). From tier 4 (the 750-975 climb) a gathering accessory pays the material of the node's band (world table
 *   dc_profession_band_material, by the node's required skill): the first in place of its bonus item, the second
 *   where the zone has no signature material.
 * - The crafting kit (Alchemy, Enchanting, Jewelcrafting, Inscription; same table): on a recipe of the 80-160
 *   tier the tool may make one more of a stackable product (an enchant keeps a reagent instead), the first
 *   accessory may keep one reagent, the second may give one more skill point while the recipe is not grey.
 *   Epic and better reagents are never kept.
 * - First-craft XP. The first craft of each recipe of the 80-160 tier gives DC.Professions.FirstCraftXP.Factor
 *   times a same-level kill, once per character (characters table dc_character_first_craft, read at login).
 * - Masterwork crafts. A piece of gear made by a recipe of the 80-160 tier may come out as a Masterwork: the
 *   chance grows with the crafter's skill above the recipe's yellow level and with the kit tool carried
 *   (DC.Professions.Masterwork.*). A Masterwork gets one free upgrade level (item upgrade tiers, not the
 *   heirloom ones) or one more random-enchant line, whichever fits; when both do, either at random. The
 *   stock "Made by" line already names the crafter. The level is free, so a respec takes it back for nothing.
 * - Greater glyphs. A greater glyph and the glyph it improves (world table dc_profession_glyph_link) would
 *   stack, and Spell::CheckCast only refuses the same glyph twice. Here the cast that would inscribe one while
 *   the other sits in another slot of the active spec fails with "unique glyph"; inscribing it into the slot
 *   that holds the other replaces it. Playerbots set glyphs without a cast, so their module keeps them apart; it
 *   asks the pairs through DCProfessionsBots (dc_professions.h), and through GreaterGlyph it gives a bot the greater
 *   version of a glyph from its spec's list once the bot's level allows it. The greater glyphs themselves are data
 *   (tools/professions/gen_glyphs.py): stronger copies of glyphs whose effects are plain spell modifiers.
 * - Titles. Reaching 750 in a profession grants its title ("Chaos Alchemist %s", CharTitles 241-254) through the
 *   collection system, so every character of the account may wear it; a character already at 750 gets it at login.
 * - Recipe counter. The PROF addon module tells the Professions window how many recipes of each profession the
 *   character knows, out of those a player of its race and class can learn: taught by a trainer or a quest, by a
 *   recipe item that something hands out (loot, vendor, quest), or learned with the skill. Built at startup.
 * - Weekly boards. Crafts of the 80-160 tier, gathers that are not grey from a required skill of
 *   DC.Professions.Weekly.GatherMinSkill up, and crafting orders filled are counted per character and week
 *   (characters table dc_character_profession_week). The leaderboards show them; after each weekly reset the world
 *   thread mails the top places of the week that ended their Artisan's Tokens from the Artisan Quartermaster
 *   (DC.Professions.Weekly.*).
 * - Crafting orders: the board itself is dc_professions_orders.cpp. A filled order is a craft for the crafter here
 *   (CraftForOrder): skill-up chance, first-craft XP, weekly counts and the Masterwork roll, but no kit perks.
 *
 * Both gathering parts hang on Player::UpdateGatherSkill, which runs once per node and player per respawn,
 * and once per skinned corpse, after the loot is filled. The crafting parts hang on Player::UpdateCraftSkill,
 * which runs once per successful craft, enchant or disenchant; Masterwork also notes the item the craft made in
 * OnPlayerCreateItem, which Spell::DoCreateItem calls just before it. The world tables are read at startup;
 * changing them needs a restart.
 *
 * Playerbots follow the same rules, except that gathering and first-craft XP and the weekly counts skip them unless
 * the matching .Bots key is set, and they get no titles. Gameplay-test actors count as players for the XP and the
 * titles, but never for the weekly boards, whose prizes their runs would take.
 */

#include "dc_professions.h"

#include "DC/GameplayTest/GameplayTestSession.h"
#include "DC/ItemUpgrades/ItemUpgradeManager.h"
#include "DC/ItemUpgrades/ItemUpgradeMechanics.h"
#include "DC/RandomEnchants/dc_random_enchants.h"
#include "DC/Seasons/DCWeeklyResetHub.h"

#include "Chat.h"
#include "Config.h"
#include "Containers.h"
#include "Creature.h"
#include "DBCStores.h"
#include "DataMap.h"
#include "DatabaseEnv.h"
#include "Formulas.h"
#include "GameObject.h"
#include "Item.h"
#include "Log.h"
#include "LootMgr.h"
#include "Mail.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "QueryCallback.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "SharedDefines.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "StringConvert.h"
#include "Tokenize.h"
#include "World.h"
#include "WorldSession.h"

// The addon headers lean on the types above.
#include "DC/AddonExtension/dc_addon_namespace.h"
#include "DC/CollectionSystem/CollectionGrant.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <ctime>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace
{
    // Written on the world thread at config (re)load, read on map threads.
    std::atomic<bool> s_enabled{true};
    std::atomic<uint32> s_fishingCatchesPerPoint{8};
    std::atomic<bool> s_kitEnabled{true};
    std::atomic<bool> s_gatheringXpEnabled{true};
    std::atomic<float> s_gatheringXpFactor{0.4f};
    std::atomic<uint32> s_gatheringXpMinLevel{81};
    std::atomic<bool> s_gatheringXpBots{false};
    std::atomic<bool> s_firstCraftXpEnabled{true};
    std::atomic<float> s_firstCraftXpFactor{2.5f};
    std::atomic<uint32> s_firstCraftXpMinLevel{81};
    std::atomic<bool> s_firstCraftXpBots{false};
    std::atomic<bool> s_masterworkEnabled{true};
    std::atomic<float> s_masterworkBaseChance{2.0f};
    std::atomic<float> s_masterworkChancePerPoint{0.1f};
    std::atomic<uint32> s_masterworkMaxPoints{100};
    std::atomic<float> s_masterworkKitFactor{0.5f};
    std::atomic<bool> s_titlesEnabled{true};
    std::atomic<bool> s_weeklyEnabled{true};
    std::atomic<uint32> s_weeklyGatherMinSkill{425};
    std::atomic<bool> s_weeklyBots{false};
    std::atomic<uint32> s_weeklyPayoutDelay{300};
    std::atomic<uint32> s_weeklyRetentionWeeks{8};
    // Set once at startup: false when the characters table is missing (the SQL is not applied yet).
    std::atomic<bool> s_firstCraftTableFound{false};
    std::atomic<bool> s_weeklyTableFound{false};

    // Artisan's Tokens per place on each weekly board, first place first. Written at config (re)load, read by the
    // world thread's payout and the status replies on map threads.
    std::mutex s_weeklyPrizeLock;
    std::vector<uint32> s_weeklyPrize{ 5, 3, 2 };
    constexpr std::size_t MaxPrizePlaces = 10;

    constexpr uint32 GrandMasterSkill = 450;

    // A recipe of the 80-160 tier turns yellow above this skill (the lowest is 473). WotLK's last raid patterns
    // turn yellow at 455-460 and its flasks at 450, so they stay outside the crafting kit and first-craft XP.
    constexpr uint32 NewTierYellowSkill = 470;

    // Where the core's own reward thresholds stop, the ranks above Grand Master continue.
    constexpr std::array<uint32, 7> RankRewardSkillValues{ 525, 600, 675, 750, 825, 900, 975 };

    // Chaos Master's cap: the skill that earns a profession's title.
    constexpr uint32 TitleSkill = 750;

    struct ProfessionTitle
    {
        uint32 skill;
        uint32 title; // CharTitles id
    };

    // tools/professions/spec/titles.json, written by gen_titles.py (CharTitles 241-254, bits 143-156).
    constexpr std::array<ProfessionTitle, 14> ProfessionTitles{{
        { SKILL_ALCHEMY, 241 },       { SKILL_BLACKSMITHING, 242 }, { SKILL_ENCHANTING, 243 },
        { SKILL_ENGINEERING, 244 },   { SKILL_HERBALISM, 245 },     { SKILL_INSCRIPTION, 246 },
        { SKILL_JEWELCRAFTING, 247 }, { SKILL_LEATHERWORKING, 248 }, { SKILL_MINING, 249 },
        { SKILL_SKINNING, 250 },      { SKILL_TAILORING, 251 },     { SKILL_COOKING, 252 },
        { SKILL_FIRST_AID, 253 },     { SKILL_FISHING, 254 }
    }};

    // Player::UpdateGatherSkill passes the node's or corpse's required skill plus this as the grey level.
    constexpr uint32 GreyAboveRequiredSkill = 100;

    // The weekly boards' prize and who sends it (Artisan's Token, the Artisan Quartermaster in the Jade Forest hub).
    constexpr uint32 ArtisanTokenItem = 380000;
    constexpr uint32 ArtisanQuartermaster = 360000;
    // dc_weekly_reset_state row: the weekly reset whose finished weeks are paid.
    constexpr char const* WeeklyStateKey = "dc_professions";
    constexpr uint32 WeeklyCheckIntervalMs = 60 * IN_MILLISECONDS;

    struct WeeklyBoard
    {
        char const* column; // dc_character_profession_week column
        char const* noun;   // for the prize mail
    };

    constexpr std::array<WeeklyBoard, 3> WeeklyBoards{{ { "crafts", "crafts" }, { "gathers", "gathers" },
        { "orders", "orders" } }};
    constexpr std::size_t WeeklyCrafts = 0;
    constexpr std::size_t WeeklyGathers = 1;
    constexpr std::size_t WeeklyOrders = 2;

    // Gathering meaning first, crafting meaning second.
    enum KitSlot : uint8
    {
        KIT_SLOT_TOOL  = 0, // the node's main material twice / one more of the product
        KIT_SLOT_BONUS = 1, // the piece's bonus_item (a volatile, a hide) / keep one reagent
        KIT_SLOT_ZONE  = 2, // the zone's signature material / one more skill point
        MAX_KIT_SLOTS
    };

    // The crafting kit keeps reagents up to this quality; boss materials are epic.
    constexpr uint32 KitMaxKeptReagentQuality = ITEM_QUALITY_RARE;

    // From this tier on, a gathering accessory pays the band material of dc_profession_band_material (phase 8.4n).
    // Every gathering accessory, of any tier, pays only on a node that is not grey (ApplyKitPerks).
    constexpr uint8 KitBandTier = 4;

    // The characters' first crafts, on the Player (CustomData) so they end with the login. Filled by an async
    // query at login; until it answers, crafts give no first-craft XP. Read and written on the map thread.
    constexpr char const* FirstCraftKey = "dc_professions_first_crafts";

    struct FirstCrafts : public DataMap::Base
    {
        std::unordered_set<uint32> spells;
        bool loaded = false;
        bool persist = true; // gameplay-test actors keep theirs for the login only
    };

    // The piece of gear the player's last craft made. OnPlayerCreateItem notes it and the craft-skill hook that
    // Spell::DoCreateItem calls right after takes it, so it never outlives the craft. Map thread only.
    constexpr char const* MasterworkCandidateKey = "dc_professions_masterwork_candidate";

    struct MasterworkCandidate : public DataMap::Base
    {
        ObjectGuid item;
        uint32 entry = 0;
    };

    enum class MasterworkBonus : uint8
    {
        UpgradeLevel,
        EnchantLine
    };

    // On the Player (CustomData), for the gameplay test harness: the Masterworks made since login (any player),
    // and for a test actor what the weekly boards would count plus the forced Masterwork and kit rolls
    // (DCProfessionsTest).
    constexpr char const* TestStateKey = "dc_professions_test_state";

    struct TestState : public DataMap::Base
    {
        uint32 masterworks = 0;
        std::array<uint32, WeeklyBoards.size()> week{};
        bool forceMasterwork = false;
        bool forceKit = false;
    };

    // A kit perk's chance roll; DCProfessionsTest::ForceKit, which only a gameplay-test actor can have, makes it
    // succeed.
    bool RollKit(Player const* player, float chance)
    {
        if (TestState const* test = player->CustomData.Get<TestState>(TestStateKey); test && test->forceKit)
            return true;

        return roll_chance_f(chance);
    }

    // Set while CraftForOrder runs Player::UpdateCraftSkill for an order's product, so the craft-skill hook leaves
    // out the crafting kit and the Masterwork roll (CraftForOrder rolls that itself). Per thread: a map thread's own
    // craft never sees the world thread's order.
    thread_local bool t_orderCraft = false;

    struct KitPiece
    {
        uint32 item;
        uint8 slot;
        uint8 tier;
        float chance;
        uint32 bonusItem;
        uint32 minSkill = 0; // the item's RequiredSkillRank when its RequiredSkill is this profession
    };

    // What a gathering accessory of KitBandTier and up adds on a node whose required skill is in [minSkill, maxSkill].
    struct BandMaterial
    {
        uint32 minSkill;
        uint32 maxSkill;
        uint32 item;
        float chance;
    };

    // Filled once at startup (OnBeforeWorldInitialized), before any map thread runs; read-only after.
    std::unordered_map<uint32 /*skill*/, std::vector<KitPiece>> s_kitBySkill;
    std::unordered_map<uint32 /*zone*/, uint32 /*item*/> s_zoneMaterial;
    std::unordered_set<uint32> s_zoneMaterialItems;
    std::unordered_map<uint32 /*skill * MAX_KIT_SLOTS + slot*/, std::vector<BandMaterial>> s_bandMaterial;
    // GlyphProperties id -> the glyphs it must not be inscribed with (greater -> base and base -> greater).
    std::unordered_map<uint32, std::vector<uint32>> s_glyphLinks;
    // Base glyph -> the greater glyph that improves it (the first one, should the table ever list two), for bots.
    std::unordered_map<uint32, uint32> s_greaterGlyph;

    // A recipe a player can learn, for the recipe counter. Masks of 0 mean every race / class.
    struct RecipeMasks
    {
        uint32 skill = 0;
        uint32 raceMask = 0;
        uint32 classMask = 0;
    };

    // Filled once at startup (OnBeforeWorldInitialized), before any map thread runs; read-only after.
    std::unordered_map<uint32 /*spell*/, RecipeMasks> s_recipes;
    std::unordered_map<uint32 /*skill*/, std::vector<uint32 /*spell*/>> s_recipesBySkill;

    bool IsGatheringSkill(uint32 skillId)
    {
        return skillId == SKILL_MINING || skillId == SKILL_HERBALISM || skillId == SKILL_SKINNING;
    }

    // A playerbot, but not a gameplay-test actor (the harness logs those in headless, which counts as a bot).
    bool IsBotPlayer(Player const* player)
    {
        WorldSession const* session = player->GetSession();
        return session && session->IsBot() && !DC::GameplayTest::IsGameplayTestActor(player);
    }

    void LoadBandMaterials()
    {
        s_bandMaterial.clear();

        // Startup only: until the 8.4n SQL is applied the table is missing, and the query would log an SQL error.
        if (!WorldDatabase.Query("SHOW TABLES LIKE 'dc_profession_band_material'"))
        {
            LOG_INFO("server.loading", ">> dc_profession_band_material is missing: tier 4 kit accessories pay no band "
                "material");
            return;
        }

        uint32 rows = 0;
        if (QueryResult result = WorldDatabase.Query(
            "SELECT `skill`, `slot`, `min_skill`, `max_skill`, `item`, `chance` FROM `dc_profession_band_material`"))
        {
            do
            {
                Field* fields = result->Fetch();
                uint32 const skill = fields[0].Get<uint16>();
                uint8 const slot = fields[1].Get<uint8>();
                BandMaterial band;
                band.minSkill = fields[2].Get<uint16>();
                band.maxSkill = fields[3].Get<uint16>();
                band.item = fields[4].Get<uint32>();
                band.chance = fields[5].Get<float>();

                if (!IsGatheringSkill(skill) || (slot != KIT_SLOT_BONUS && slot != KIT_SLOT_ZONE)
                    || band.minSkill > band.maxSkill || band.chance <= 0.0f || band.chance > 100.0f
                    || !sObjectMgr->GetItemTemplate(band.item))
                {
                    LOG_ERROR("sql.sql", "dc_profession_band_material: skill {} slot {} from {} (item {}) is invalid, "
                        "skipped", skill, slot, band.minSkill, band.item);
                    continue;
                }

                s_bandMaterial[skill * MAX_KIT_SLOTS + slot].push_back(band);
                ++rows;
            } while (result->NextRow());
        }

        LOG_INFO("server.loading", ">> Loaded {} profession band materials", rows);
    }

    void LoadKitTables()
    {
        s_kitBySkill.clear();
        s_zoneMaterial.clear();
        s_zoneMaterialItems.clear();

        uint32 pieces = 0;
        if (QueryResult result = WorldDatabase.Query(
            "SELECT `item`, `skill`, `slot`, `tier`, `chance`, `bonus_item` FROM `dc_profession_kit`"))
        {
            do
            {
                Field* fields = result->Fetch();
                KitPiece piece;
                piece.item = fields[0].Get<uint32>();
                uint32 const skill = fields[1].Get<uint16>();
                piece.slot = fields[2].Get<uint8>();
                piece.tier = fields[3].Get<uint8>();
                piece.chance = fields[4].Get<float>();
                piece.bonusItem = fields[5].Get<uint32>();

                // Only the gathering accessory hands out a bonus item; a crafting one keeps a reagent instead.
                ItemTemplate const* proto = sObjectMgr->GetItemTemplate(piece.item);
                if (piece.slot >= MAX_KIT_SLOTS || !proto
                    || (piece.slot == KIT_SLOT_BONUS && IsGatheringSkill(skill)
                        && !sObjectMgr->GetItemTemplate(piece.bonusItem)))
                {
                    LOG_ERROR("sql.sql", "dc_profession_kit: item {} (slot {}, bonus {}) is invalid, skipped",
                        piece.item, piece.slot, piece.bonusItem);
                    continue;
                }

                // The tooltip's "Requires <profession> (<rank>)" line: below it the piece does not count.
                piece.minSkill = proto->RequiredSkill == skill ? proto->RequiredSkillRank : 0;
                s_kitBySkill[skill].push_back(piece);
                ++pieces;
            } while (result->NextRow());
        }

        if (QueryResult result = WorldDatabase.Query("SELECT `zone`, `item` FROM `dc_profession_zone_material`"))
        {
            do
            {
                Field* fields = result->Fetch();
                uint32 const zone = fields[0].Get<uint32>();
                uint32 const item = fields[1].Get<uint32>();
                if (!sObjectMgr->GetItemTemplate(item))
                {
                    LOG_ERROR("sql.sql", "dc_profession_zone_material: zone {} has unknown item {}, skipped", zone,
                        item);
                    continue;
                }

                s_zoneMaterial[zone] = item;
                s_zoneMaterialItems.insert(item);
            } while (result->NextRow());
        }

        LOG_INFO("server.loading", ">> Loaded {} profession kit pieces and {} zone materials", pieces,
            s_zoneMaterial.size());

        LoadBandMaterials();
    }

    void LoadGlyphLinks()
    {
        s_glyphLinks.clear();
        s_greaterGlyph.clear();

        // Startup only: until its SQL is applied the table is missing, and the query would log an SQL error.
        if (!WorldDatabase.Query("SHOW TABLES LIKE 'dc_profession_glyph_link'"))
        {
            LOG_ERROR("sql.sql", "Table dc_profession_glyph_link is missing (world database): greater glyphs are not "
                "kept apart from their base glyphs. Apply Custom feature SQLs/worlddb/Professions255.");
            return;
        }

        uint32 pairs = 0;
        if (QueryResult result = WorldDatabase.Query("SELECT `glyph`, `base_glyph` FROM `dc_profession_glyph_link`"))
        {
            do
            {
                Field* fields = result->Fetch();
                uint32 const glyph = fields[0].Get<uint32>();
                uint32 const baseGlyph = fields[1].Get<uint32>();
                GlyphPropertiesEntry const* greater = sGlyphPropertiesStore.LookupEntry(glyph);
                GlyphPropertiesEntry const* improved = sGlyphPropertiesStore.LookupEntry(baseGlyph);
                // A major glyph cannot share a slot with a minor one, so such a pair could never replace each other.
                if (!greater || !improved || glyph == baseGlyph || greater->TypeFlags != improved->TypeFlags)
                {
                    LOG_ERROR("sql.sql", "dc_profession_glyph_link: glyph {} with base glyph {} is invalid (unknown, "
                        "the same glyph, or major with minor), skipped", glyph, baseGlyph);
                    continue;
                }

                s_glyphLinks[glyph].push_back(baseGlyph);
                s_glyphLinks[baseGlyph].push_back(glyph);
                s_greaterGlyph.emplace(baseGlyph, glyph);
                ++pairs;
            } while (result->NextRow());
        }

        LOG_INFO("server.loading", ">> Loaded {} greater glyph pairs", pairs);
    }

    // True when the glyph would join a glyph it must not be inscribed with, in a slot other than its target.
    bool ConflictsWithInscribedGlyph(Player const* player, uint32 glyph, uint32 targetSlot)
    {
        auto const links = s_glyphLinks.find(glyph);
        if (links == s_glyphLinks.end())
            return false;

        for (uint8 slot = 0; slot < MAX_GLYPH_SLOT_INDEX; ++slot)
        {
            if (slot == targetSlot)
                continue;

            uint32 const inscribed = player->GetGlyph(slot);
            if (inscribed && std::find(links->second.begin(), links->second.end(), inscribed) != links->second.end())
                return true;
        }

        return false;
    }

    struct LootStack
    {
        uint32 item = 0;
        uint32 count = 0;
    };

    // The node's or corpse's main material: the ore, herb or leather with the largest stack in the loot the
    // player has open. Zone materials never count, so the tool does not copy them.
    LootStack FindMainMaterial(Player* player)
    {
        ObjectGuid const lootGuid = player->GetLootGUID();
        Loot const* loot = nullptr;
        if (lootGuid.IsGameObject())
        {
            if (GameObject* go = player->GetMap()->GetGameObject(lootGuid))
                loot = &go->loot;
        }
        else if (lootGuid.IsCreatureOrVehicle())
        {
            if (Creature* creature = player->GetMap()->GetCreature(lootGuid))
                loot = &creature->loot;
        }

        LootStack best;
        if (!loot)
            return best;

        for (LootItem const& lootItem : loot->items)
        {
            if (lootItem.count <= best.count || s_zoneMaterialItems.count(lootItem.itemid))
                continue;

            ItemTemplate const* proto = sObjectMgr->GetItemTemplate(lootItem.itemid);
            if (!proto || proto->Class != ITEM_CLASS_TRADE_GOODS)
                continue;

            if (proto->SubClass != ITEM_SUBCLASS_METAL_STONE && proto->SubClass != ITEM_SUBCLASS_HERB
                && proto->SubClass != ITEM_SUBCLASS_LEATHER)
                continue;

            best.item = lootItem.itemid;
            best.count = lootItem.count;
        }

        return best;
    }

    void GiveKitItem(Player* player, uint32 itemId, uint32 count = 1)
    {
        ItemPosCountVec dest;
        if (player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, itemId, count) != EQUIP_ERR_OK)
            return;

        if (Item* item = player->StoreNewItem(dest, itemId, true))
            player->SendNewItem(item, count, false, false);
    }

    using KitPieces = std::array<KitPiece const*, MAX_KIT_SLOTS>;

    // The best piece per slot the player carries in the bags (the bank does not count) and has the skill for.
    KitPieces FindKitPieces(Player* player, uint32 skillId)
    {
        KitPieces best{};
        auto const itr = s_kitBySkill.find(skillId);
        if (itr == s_kitBySkill.end())
            return best;

        uint32 const skillValue = player->GetSkillValue(skillId);
        for (KitPiece const& piece : itr->second)
        {
            KitPiece const*& current = best[piece.slot];
            if (current && current->tier >= piece.tier)
                continue;

            if (skillValue >= piece.minSkill && player->HasItemCount(piece.item, 1, false))
                current = &piece;
        }

        return best;
    }

    // The band row of a gathering accessory for a node of this required skill, or nullptr.
    BandMaterial const* FindBandMaterial(uint32 skillId, uint8 slot, uint32 nodeSkill)
    {
        auto const itr = s_bandMaterial.find(skillId * MAX_KIT_SLOTS + slot);
        if (itr == s_bandMaterial.end())
            return nullptr;

        for (BandMaterial const& band : itr->second)
            if (nodeSkill >= band.minSkill && nodeSkill <= band.maxSkill)
                return &band;

        return nullptr;
    }

    // current and gray as OnPlayerUpdateGatheringSkill has them: the gatherer's skill and the node's grey level.
    void ApplyKitPerks(Player* player, uint32 skillId, uint32 current, uint32 gray)
    {
        KitPieces const best = FindKitPieces(player, skillId);

        // The tool doubles the main stack: one more item would add under 2% to a node that yields 2-7. It works on
        // every node, grey ones too: it only repeats what the node itself gave.
        if (KitPiece const* tool = best[KIT_SLOT_TOOL])
            if (RollKit(player, tool->chance))
                if (LootStack const material = FindMainMaterial(player); material.item)
                    GiveKitItem(player, material.item, material.count);

        // The accessories add materials the node does not hold, so they pay nothing on a grey node, whatever their
        // tier: else a high skill would farm trivial nodes (Copper in Elwynn) for volatiles, motes and the zone's
        // signature material.
        if (current >= gray)
            return;

        uint32 const nodeSkill = gray > GreyAboveRequiredSkill ? gray - GreyAboveRequiredSkill : 0;

        // A band piece pays its band's material instead of the bonus item; outside every band row (older nodes) it
        // works as the pieces below it do.
        if (KitPiece const* bonus = best[KIT_SLOT_BONUS])
        {
            BandMaterial const* band = bonus->tier >= KitBandTier
                ? FindBandMaterial(skillId, KIT_SLOT_BONUS, nodeSkill) : nullptr;
            if (band)
            {
                if (RollKit(player, band->chance))
                    GiveKitItem(player, band->item);
            }
            else if (RollKit(player, bonus->chance))
                GiveKitItem(player, bonus->bonusItem);
        }

        // The zone's signature material first; a band piece falls back to the band's rare material.
        if (KitPiece const* zone = best[KIT_SLOT_ZONE])
        {
            auto const material = s_zoneMaterial.find(player->GetZoneId());
            if (material != s_zoneMaterial.end())
            {
                if (RollKit(player, zone->chance))
                    GiveKitItem(player, material->second);
            }
            else if (zone->tier >= KitBandTier)
            {
                BandMaterial const* band = FindBandMaterial(skillId, KIT_SLOT_ZONE, nodeSkill);
                if (band && RollKit(player, band->chance))
                    GiveKitItem(player, band->item);
            }
        }
    }

    void GiveGatheringXP(Player* player, uint32 skillValue, uint32 grayLevel)
    {
        if (!s_gatheringXpEnabled || skillValue >= grayLevel)
            return;

        uint8 const level = player->GetLevel();
        if (level < s_gatheringXpMinLevel.load() || player->IsMaxLevel())
            return;

        if (!s_gatheringXpBots && IsBotPlayer(player))
            return;

        uint32 xp = uint32(Acore::XP::BaseGain(level, level, CONTENT_71_80) * sWorld->getRate(RATE_XP_KILL)
            * s_gatheringXpFactor.load());
        if (!xp)
            return;

        // As exploration does it: the XP hooks (personal rate, challenge modes, hotspots) see it first.
        sScriptMgr->OnPlayerGiveXP(player, xp, nullptr, PlayerXPSource::XPSOURCE_EXPLORE);
        player->GiveXP(xp, nullptr);
    }

    // The item a recipe makes, when it stacks; enchants, gear and random results (spell loot) give 0.
    uint32 FindStackableProduct(SpellInfo const* spellInfo)
    {
        for (SpellEffectInfo const& effect : spellInfo->Effects)
        {
            if (effect.Effect != SPELL_EFFECT_CREATE_ITEM || !effect.ItemType)
                continue;

            ItemTemplate const* proto = sObjectMgr->GetItemTemplate(effect.ItemType);
            return proto && proto->GetMaxStackSize() > 1 ? effect.ItemType : 0;
        }

        return 0;
    }

    // One of the recipe's reagents back, picked at random among those that are not epic or better.
    void KeepOneReagent(Player* player, SpellInfo const* spellInfo)
    {
        std::vector<uint32> reagents;
        for (uint8 i = 0; i < MAX_SPELL_REAGENTS; ++i)
        {
            if (spellInfo->Reagent[i] <= 0 || spellInfo->ReagentCount[i] == 0)
                continue;

            ItemTemplate const* proto = sObjectMgr->GetItemTemplate(uint32(spellInfo->Reagent[i]));
            if (proto && proto->Quality <= KitMaxKeptReagentQuality)
                reagents.push_back(proto->ItemId);
        }

        if (!reagents.empty())
            GiveKitItem(player, Acore::Containers::SelectRandomContainerElement(reagents));
    }

    void ApplyCraftingKitPerks(Player* player, SkillLineAbilityEntry const* ability, uint32 skillValue)
    {
        KitPieces const best = FindKitPieces(player, ability->SkillLine);
        if (!best[KIT_SLOT_TOOL] && !best[KIT_SLOT_BONUS] && !best[KIT_SLOT_ZONE])
            return;

        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(ability->Spell);
        if (!spellInfo)
            return;

        if (KitPiece const* tool = best[KIT_SLOT_TOOL]; tool && RollKit(player, tool->chance))
        {
            if (uint32 const product = FindStackableProduct(spellInfo))
                GiveKitItem(player, product);
            else
                KeepOneReagent(player, spellInfo);
        }

        if (KitPiece const* keeper = best[KIT_SLOT_BONUS]; keeper && RollKit(player, keeper->chance))
            KeepOneReagent(player, spellInfo);

        // UpdateSkillPro rolls 1..1000 and stops at the rank cap itself.
        if (KitPiece const* teacher = best[KIT_SLOT_ZONE]; teacher && skillValue < ability->TrivialSkillLineRankHigh
            && RollKit(player, teacher->chance))
            player->UpdateSkillPro(ability->SkillLine, 1000, 1);
    }

    void LoadFirstCrafts(Player* player)
    {
        if (!s_firstCraftXpEnabled || !s_firstCraftTableFound || (!s_firstCraftXpBots && IsBotPlayer(player)))
            return;

        player->CustomData.Set(FirstCraftKey, new FirstCrafts());
        ObjectGuid const guid = player->GetGUID();
        player->GetSession()->GetQueryProcessor().AddCallback(CharacterDatabase.AsyncQuery(Acore::StringFormat(
            "SELECT `spell` FROM `dc_character_first_craft` WHERE `guid` = {}", guid.GetCounter()))
            .WithCallback([guid](QueryResult result)
            {
                Player* owner = ObjectAccessor::FindConnectedPlayer(guid);
                if (!owner)
                    return;

                FirstCrafts* crafts = owner->CustomData.Get<FirstCrafts>(FirstCraftKey);
                if (!crafts)
                    return;

                if (result)
                {
                    do
                    {
                        crafts->spells.insert(result->Fetch()[0].Get<uint32>());
                    } while (result->NextRow());
                }

                crafts->loaded = true;
            }));
    }

    // Once per character and recipe of the 80-160 tier. Only recorded when XP was given, so a craft at the
    // level cap (or below MinLevel) still pays after a prestige reset or a few more levels.
    void GiveFirstCraftXP(Player* player, uint32 spellId)
    {
        if (!s_firstCraftXpEnabled)
            return;

        uint8 const level = player->GetLevel();
        if (level < s_firstCraftXpMinLevel.load() || player->IsMaxLevel())
            return;

        FirstCrafts* crafts = player->CustomData.Get<FirstCrafts>(FirstCraftKey);
        if (DC::GameplayTest::IsGameplayTestActor(player) && (!crafts || crafts->persist))
        {
            // Test actors log in before the harness marks them (as bots, which get a stored set only with
            // FirstCraftXP.Bots): keep their crafts for this login only, so every run sees the same first craft.
            crafts = new FirstCrafts();
            crafts->loaded = true;
            crafts->persist = false;
            player->CustomData.Set(FirstCraftKey, crafts);
        }

        if (!crafts || !crafts->loaded)
            return;

        if (!s_firstCraftXpBots && IsBotPlayer(player))
            return;

        uint32 const xp = uint32(Acore::XP::BaseGain(level, level, CONTENT_71_80) * sWorld->getRate(RATE_XP_KILL)
            * s_firstCraftXpFactor.load());
        if (!xp || !crafts->spells.insert(spellId).second)
            return;

        if (crafts->persist)
            CharacterDatabase.Execute("INSERT IGNORE INTO `dc_character_first_craft` (`guid`, `spell`) VALUES ({}, {})",
                player->GetGUID().GetCounter(), spellId);

        uint32 gain = xp;
        sScriptMgr->OnPlayerGiveXP(player, gain, nullptr, PlayerXPSource::XPSOURCE_EXPLORE);
        player->GiveXP(gain, nullptr);
    }

    // Gear as the upgrade window and the random-enchant roll know it: a weapon or armor piece that can be worn,
    // uncommon or better. Shirts and tabards have no stats; heirlooms have an upgrade path of their own.
    bool IsMasterworkGear(ItemTemplate const* proto)
    {
        if (!proto || (proto->Class != ITEM_CLASS_WEAPON && proto->Class != ITEM_CLASS_ARMOR))
            return false;

        if (proto->Quality < ITEM_QUALITY_UNCOMMON || proto->Quality == ITEM_QUALITY_HEIRLOOM || !proto->ItemLevel)
            return false;

        return proto->InventoryType != INVTYPE_NON_EQUIP && proto->InventoryType != INVTYPE_BODY
            && proto->InventoryType != INVTYPE_TABARD;
    }

    void NoteMasterworkCandidate(Player* player, Item* item)
    {
        MasterworkCandidate* candidate = player->CustomData.GetDefault<MasterworkCandidate>(MasterworkCandidateKey);
        candidate->item = item->GetGUID();
        candidate->entry = item->GetEntry();
    }

    // The gear the craft of `spellInfo` just made, or an empty guid. Clears the note either way, so an enchant or
    // a craft of something else never picks up an older item.
    ObjectGuid TakeMasterworkCandidate(Player* player, SpellInfo const* spellInfo)
    {
        MasterworkCandidate* candidate = player->CustomData.Get<MasterworkCandidate>(MasterworkCandidateKey);
        if (!candidate || !candidate->entry)
            return ObjectGuid::Empty;

        ObjectGuid const guid = candidate->item;
        uint32 const entry = candidate->entry;
        candidate->item.Clear();
        candidate->entry = 0;

        for (SpellEffectInfo const& effect : spellInfo->Effects)
        {
            if ((effect.Effect == SPELL_EFFECT_CREATE_ITEM || effect.Effect == SPELL_EFFECT_CREATE_ITEM_2)
                && effect.ItemType == entry)
                return guid;
        }

        return ObjectGuid::Empty;
    }

    // One upgrade level for nothing, written as the upgrade window writes a paid one, for `owner` (the crafter, or an
    // order's requester). Only in a tier the window upgrades: not an heirloom tier, and with a price for the first
    // level (a tier without one is misconfigured).
    bool GrantUpgradeLevel(ObjectGuid::LowType owner, Item* item)
    {
        namespace IU = DarkChaos::ItemUpgrade;

        IU::UpgradeManager* mgr = IU::GetUpgradeManager();
        if (!mgr)
            return false;

        ItemTemplate const* proto = item->GetTemplate();
        uint8 const tier = mgr->GetItemTier(proto->ItemId);
        IU::TierDefinition const* definition = tier != IU::TIER_INVALID ? mgr->GetTierDefinition(tier) : nullptr;
        if (!definition || definition->is_artifact || !mgr->GetTierMaxLevel(tier))
            return false;

        if (!mgr->GetUpgradeCost(tier, 1) && !mgr->GetEssenceCost(tier, 1))
            return false;

        // A new item has no upgrade row and is not saved yet, so this lookup reads the characters database (twice,
        // finding nothing; Masterworks are rare) and the owner, tier and item level are written here instead.
        uint32 const itemGuid = item->GetGUID().GetCounter();
        IU::ItemUpgradeState* state = mgr->GetItemUpgradeState(itemGuid);
        if (!state || state->upgrade_level)
            return false;

        time_t const now = time(nullptr);
        state->player_guid = owner;
        state->item_entry = proto->ItemId;
        state->base_item_name = proto->Name1;
        state->tier_id = tier;
        state->upgrade_level = 1;
        state->tokens_invested = 0;
        state->essence_invested = 0;
        state->base_item_level = uint16(proto->ItemLevel);
        state->upgraded_item_level = IU::ItemLevelCalculator::GetUpgradedItemLevel(uint16(proto->ItemLevel), 1, tier);
        state->stat_multiplier = IU::StatScalingCalculator::GetFinalMultiplier(1, tier);
        state->first_upgraded_at = now;
        state->last_upgraded_at = now;

        // Also bumps the tooltip revision. The item sits in the bags (or in no bag, made for an order), so no stat
        // refresh is due.
        mgr->SaveItemUpgrade(itemGuid);
        return true;
    }

    // One more random-enchant line, in the first empty line the realm allows, rolled as any other line is.
    bool AddEnchantLine(Player* player, Item* item)
    {
        namespace RE = DarkChaos::RandomEnchants;

        if (RE::GetEligibility(item) != RE::Eligibility::Eligible)
            return false;

        RE::Lines const lines = RE::GetLines(item);
        uint8 const maxLines = std::min<uint8>(RE::GetMaxLines(), RE::MAX_LINES);
        for (uint8 line = 0; line < maxLines; ++line)
        {
            if (lines[line])
                continue;

            uint32 const enchant = RE::RollLine(item, std::unordered_set<uint32>(lines.begin(), lines.end()));
            if (!enchant)
                return false;

            RE::SetLine(player, item, line, enchant);

            // The native tooltip keeps a snapshot per item revision; without the bump it would miss the new line.
            if (DarkChaos::ItemUpgrade::UpgradeManager* mgr = DarkChaos::ItemUpgrade::GetUpgradeManager())
                mgr->InvalidateTooltipSnapshot(item->GetGUID().GetCounter());

            return true;
        }

        return false;
    }

    void AnnounceMasterwork(Player* player, Item* item, MasterworkBonus bonus)
    {
        ItemTemplate const* proto = item->GetTemplate();
        bool const upgrade = bonus == MasterworkBonus::UpgradeLevel;
        LOG_DEBUG("scripts.dc", "DC-Professions: {} crafted a Masterwork of item {} ({}): {}", player->GetName(),
            proto->ItemId, item->GetGUID().ToString(), upgrade ? "upgrade level" : "enchant line");
        ++player->CustomData.GetDefault<TestState>(TestStateKey)->masterworks;

        if (IsBotPlayer(player))
            return;

        std::string const link = Acore::StringFormat("|c{:08x}|Hitem:{}:0:0:0:0:0:0:0:0|h[{}]|h|r",
            ItemQualityColors[proto->Quality], proto->ItemId, proto->Name1);
        ChatHandler(player->GetSession()).PSendSysMessage("|cffff8000Masterwork!|r {} {}", link,
            upgrade ? "gains a free upgrade level." : "gains one more random enchant.");
    }

    // The Masterwork roll for gear just made by `ability` at skill `skillValue`, for `owner` (the crafter, or an
    // order's requester). True when the item became a Masterwork.
    bool TryMasterwork(Player* player, Item* item, SkillLineAbilityEntry const* ability, uint32 skillValue,
        ObjectGuid::LowType owner)
    {
        uint32 const yellow = ability->TrivialSkillLineRankLow;
        uint32 const points = std::min<uint32>(skillValue > yellow ? skillValue - yellow : 0,
            s_masterworkMaxPoints.load());
        float chance = s_masterworkBaseChance.load() + float(points) * s_masterworkChancePerPoint.load();
        if (s_kitEnabled)
            if (KitPiece const* tool = FindKitPieces(player, ability->SkillLine)[KIT_SLOT_TOOL])
                chance += tool->chance * s_masterworkKitFactor.load();

        // DCProfessionsTest::ForceMasterwork, which only a gameplay-test actor can have.
        if (TestState const* test = player->CustomData.Get<TestState>(TestStateKey); test && test->forceMasterwork)
            chance = 100.0f;

        if (!roll_chance_f(chance))
            return false;

        // Either bonus when both fit; the other one when the first does not (no tier, no free line).
        std::array<MasterworkBonus, 2> order{ MasterworkBonus::UpgradeLevel, MasterworkBonus::EnchantLine };
        if (urand(0, 1))
            std::swap(order[0], order[1]);

        for (MasterworkBonus bonus : order)
        {
            bool const applied = bonus == MasterworkBonus::UpgradeLevel ? GrantUpgradeLevel(owner, item)
                : AddEnchantLine(player, item);
            if (!applied)
                continue;

            AnnounceMasterwork(player, item, bonus);
            return true;
        }

        return false;
    }

    CharTitlesEntry const* FindProfessionTitle(uint32 skillId)
    {
        for (ProfessionTitle const& entry : ProfessionTitles)
            if (entry.skill == skillId)
                return sCharTitlesStore.LookupEntry(entry.title);

        return nullptr;
    }

    // Account-wide through the collection. The character itself is given the title as well: the collection may be
    // off, or the account may own it already from another character whose login sync has not reached this one.
    void GrantProfessionTitle(Player* player, uint32 skillId)
    {
        if (!s_titlesEnabled || IsBotPlayer(player))
            return;

        CharTitlesEntry const* title = FindProfessionTitle(skillId);
        if (!title || player->HasTitle(title))
            return;

        DCCollection::GrantOptions options;
        options.sourceType = "PROFESSION";
        options.sourceId = skillId;
        if (SkillLineEntry const* skillLine = sSkillLineStore.LookupEntry(skillId))
            options.sourceText = Acore::StringFormat("{} {}", skillLine->name[sWorld->GetDefaultDbcLocale()],
                TitleSkill);

        DCCollection::GrantResult const result = DCCollection::GrantCollectible(player,
            DCCollection::CollectionType::TITLE, title->ID, options);
        if (!player->HasTitle(title))
            player->SetTitle(title);

        LOG_DEBUG("scripts.dc", "Professions: {} earned title {} (skill {}, collection: {})",
            player->GetGUID().ToString(), title->ID, skillId, DCCollection::GrantResultToString(result));
    }

    void GrantEarnedTitles(Player* player)
    {
        for (ProfessionTitle const& entry : ProfessionTitles)
            if (player->GetPureSkillValue(entry.skill) >= TitleSkill)
                GrantProfessionTitle(player, entry.skill);
    }

    bool IsRecipeSpell(SpellInfo const* spellInfo)
    {
        return spellInfo->HasEffect(SPELL_EFFECT_CREATE_ITEM) || spellInfo->HasEffect(SPELL_EFFECT_CREATE_ITEM_2)
            || spellInfo->HasEffect(SPELL_EFFECT_ENCHANT_ITEM)
            || spellInfo->HasEffect(SPELL_EFFECT_ENCHANT_ITEM_PRISMATIC)
            || spellInfo->HasEffect(SPELL_EFFECT_CREATE_RANDOM_ITEM);
    }

    // What a trainer, quest or item spell teaches: a teaching spell names its recipe in a Learn Spell effect.
    void AddTaughtSpell(std::unordered_set<uint32>& taught, uint32 spellId)
    {
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
        if (!spellInfo)
            return;

        bool teaches = false;
        for (SpellEffectInfo const& effect : spellInfo->Effects)
        {
            if (effect.Effect == SPELL_EFFECT_LEARN_SPELL && effect.TriggerSpell)
            {
                taught.insert(effect.TriggerSpell);
                teaches = true;
            }
        }

        if (!teaches)
            taught.insert(spellId);
    }

    // The recipes of the 14 professions that a player can learn: taught by a trainer or a quest, by a recipe item
    // that something hands out, or learned with the skill. An orphan recipe item (nothing drops, sells or rewards
    // it) does not count, so every profession can be completed.
    void LoadRecipeIndex()
    {
        s_recipes.clear();
        s_recipesBySkill.clear();

        // RewardSpell is signed and holds -1 on some quests (13833): reading that as uint32 logs a FATAL line.
        std::unordered_set<uint32> taught;
        if (QueryResult result = WorldDatabase.Query("SELECT `SpellId` AS `spell` FROM `trainer_spell` "
            "UNION SELECT `RewardSpell` FROM `quest_template` WHERE `RewardSpell` > 0 "
            "UNION SELECT `RewardDisplaySpell` FROM `quest_template`"))
        {
            do
            {
                if (uint32 const spellId = result->Fetch()[0].Get<uint32>())
                    AddTaughtSpell(taught, spellId);
            } while (result->NextRow());
        }

        // One materialized union: an IN (... UNION ...) subquery would run once per item.
        if (QueryResult result = WorldDatabase.Query("SELECT DISTINCT s.`item` FROM ("
            "SELECT `Item` AS `item` FROM `creature_loot_template` UNION SELECT `Item` FROM `gameobject_loot_template` "
            "UNION SELECT `Item` FROM `item_loot_template` UNION SELECT `Item` FROM `reference_loot_template` "
            "UNION SELECT `Item` FROM `fishing_loot_template` UNION SELECT `Item` FROM `skinning_loot_template` "
            "UNION SELECT `Item` FROM `pickpocketing_loot_template` UNION SELECT `Item` FROM `spell_loot_template` "
            "UNION SELECT `Item` FROM `mail_loot_template` UNION SELECT `item` FROM `npc_vendor` "
            "UNION SELECT `RewardItem1` FROM `quest_template` UNION SELECT `RewardItem2` FROM `quest_template` "
            "UNION SELECT `RewardItem3` FROM `quest_template` UNION SELECT `RewardItem4` FROM `quest_template` "
            "UNION SELECT `RewardChoiceItemID1` FROM `quest_template` "
            "UNION SELECT `RewardChoiceItemID2` FROM `quest_template` "
            "UNION SELECT `RewardChoiceItemID3` FROM `quest_template` "
            "UNION SELECT `RewardChoiceItemID4` FROM `quest_template` "
            "UNION SELECT `RewardChoiceItemID5` FROM `quest_template` "
            "UNION SELECT `RewardChoiceItemID6` FROM `quest_template`"
            ") s JOIN `item_template` it ON it.`entry` = s.`item` WHERE it.`class` = 9"))
        {
            do
            {
                ItemTemplate const* proto = sObjectMgr->GetItemTemplate(result->Fetch()[0].Get<uint32>());
                if (!proto)
                    continue;

                for (_Spell const& spell : proto->Spells)
                {
                    if (spell.SpellId <= 0)
                        continue;

                    if (spell.SpellTrigger == ITEM_SPELLTRIGGER_LEARN_SPELL_ID)
                        taught.insert(uint32(spell.SpellId));
                    else
                        AddTaughtSpell(taught, uint32(spell.SpellId));
                }
            } while (result->NextRow());
        }

        for (uint32 i = 0; i < sSkillLineAbilityStore.GetNumRows(); ++i)
        {
            SkillLineAbilityEntry const* ability = sSkillLineAbilityStore.LookupEntry(i);
            if (!ability || !IsProfessionSkill(ability->SkillLine))
                continue;

            bool const automatic = ability->AcquireMethod == SKILL_LINE_ABILITY_LEARNED_ON_SKILL_VALUE
                || ability->AcquireMethod == SKILL_LINE_ABILITY_LEARNED_ON_SKILL_LEARN;
            if (!automatic && !taught.count(ability->Spell))
                continue;

            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(ability->Spell);
            if (!spellInfo || !IsRecipeSpell(spellInfo))
                continue;

            auto const [recipe, inserted] = s_recipes.try_emplace(ability->Spell);
            RecipeMasks& masks = recipe->second;
            if (inserted)
            {
                masks = { ability->SkillLine, ability->RaceMask, ability->ClassMask };
                s_recipesBySkill[ability->SkillLine].push_back(ability->Spell);
                continue;
            }

            // A second row for another race or class widens the masks; a row for everyone clears them.
            masks.raceMask = masks.raceMask && ability->RaceMask ? masks.raceMask | ability->RaceMask : 0;
            masks.classMask = masks.classMask && ability->ClassMask ? masks.classMask | ability->ClassMask : 0;
        }

        LOG_INFO("server.loading", ">> Loaded {} learnable profession recipes for the recipe counter",
            s_recipes.size());
    }

    bool MatchesMask(uint32 mask, uint32 playerMask)
    {
        return !mask || (mask & playerMask);
    }

    bool IsLearnableBy(RecipeMasks const& masks, Player const* player)
    {
        return MatchesMask(masks.raceMask, player->getRaceMask())
            && MatchesMask(masks.classMask, player->getClassMask());
    }

    std::vector<uint32> GetWeeklyPrize()
    {
        std::lock_guard<std::mutex> lock(s_weeklyPrizeLock);
        return s_weeklyPrize;
    }

    std::vector<uint32> ParseWeeklyPrize(std::string const& text)
    {
        std::vector<uint32> prize;
        for (std::string_view token : Acore::Tokenize(text, ' ', false))
        {
            Optional<uint32> const tokens = Acore::StringTo<uint32>(token);
            if (tokens && prize.size() < MaxPrizePlaces)
                prize.push_back(*tokens);
        }

        return prize;
    }

    // Players, and bots with Weekly.Bots. A gameplay-test actor counts on its Player only (CountForWeek), so the
    // harness can check the rules while no lab character reaches a board.
    bool CountsForWeek(Player* player)
    {
        if (!s_weeklyEnabled || !s_weeklyTableFound)
            return false;

        if (DC::GameplayTest::IsGameplayTestActor(player))
            return true;

        return s_weeklyBots || !IsBotPlayer(player);
    }

    // board is WeeklyCrafts, WeeklyGathers or WeeklyOrders.
    void CountForWeek(Player* player, std::size_t board)
    {
        if (DC::GameplayTest::IsGameplayTestActor(player))
        {
            ++player->CustomData.GetDefault<TestState>(TestStateKey)->week[board];
            return;
        }

        char const* column = WeeklyBoards[board].column;
        CharacterDatabase.Execute("INSERT INTO `dc_character_profession_week` (`guid`, `week_start`, `{}`) "
            "VALUES ({}, {}, 1) ON DUPLICATE KEY UPDATE `{}` = `{}` + 1", column, player->GetGUID().GetCounter(),
            DarkChaos::Seasons::GetVaultWeekStartTimestamp(), column, column);
    }

    // [skill, known, total] for every profession the character has that has recipes, [skill, bit, owned] for the
    // titles; the week's counts and places follow from an async query when the boards are on.
    void SendProfessionStatus(Player* player)
    {
        DCAddon::JsonValue professions;
        professions.SetArray();
        DCAddon::JsonValue titles;
        titles.SetArray();

        if (s_enabled)
        {
            std::unordered_map<uint32, uint32> known;
            for (auto const& [spellId, spell] : player->GetSpellMap())
            {
                if (spell->State == PLAYERSPELL_REMOVED)
                    continue;

                auto const recipe = s_recipes.find(spellId);
                if (recipe != s_recipes.end() && IsLearnableBy(recipe->second, player))
                    ++known[recipe->second.skill];
            }

            for (auto const& [skill, spells] : s_recipesBySkill)
            {
                if (!player->HasSkill(skill))
                    continue;

                uint32 const total = uint32(std::count_if(spells.begin(), spells.end(), [player](uint32 spellId)
                {
                    return IsLearnableBy(s_recipes.at(spellId), player);
                }));
                if (!total)
                    continue;

                DCAddon::JsonValue row;
                row.SetArray(3);
                row.Push(DCAddon::JsonValue(skill));
                row.Push(DCAddon::JsonValue(known[skill]));
                row.Push(DCAddon::JsonValue(total));
                professions.Push(std::move(row));
            }

            if (s_titlesEnabled)
            {
                for (ProfessionTitle const& entry : ProfessionTitles)
                {
                    CharTitlesEntry const* title = sCharTitlesStore.LookupEntry(entry.title);
                    if (!title)
                        continue;

                    DCAddon::JsonValue row;
                    row.SetArray(3);
                    row.Push(DCAddon::JsonValue(entry.skill));
                    row.Push(DCAddon::JsonValue(title->bit_index));
                    row.Push(DCAddon::JsonValue(player->HasTitle(title)));
                    titles.Push(std::move(row));
                }
            }
        }

        auto send = [](Player* receiver, DCAddon::JsonValue const& professionRows, DCAddon::JsonValue const& titleRows,
            DCAddon::JsonValue const* week)
        {
            DCAddon::JsonMessage msg(DCAddon::Module::PROFESSIONS, DCAddon::Opcode::Professions::SMSG_STATUS);
            msg.Set("v", uint32(1));
            msg.Set("enabled", s_enabled.load());
            msg.Set("p", professionRows);
            msg.Set("t", titleRows);
            if (week)
                msg.Set("w", *week);
            msg.Send(receiver);
        };

        if (!s_enabled || !s_weeklyEnabled || !s_weeklyTableFound)
        {
            send(player, professions, titles, nullptr);
            return;
        }

        uint32 const weekStart = DarkChaos::Seasons::GetVaultWeekStartTimestamp();
        DCAddon::JsonValue prize;
        prize.SetArray();
        for (uint32 tokens : GetWeeklyPrize())
            prize.Push(DCAddon::JsonValue(tokens));

        // A place counts every row ahead in the boards' order (count, then guid).
        ObjectGuid const guid = player->GetGUID();
        player->GetSession()->GetQueryProcessor().AddCallback(CharacterDatabase.AsyncQuery(Acore::StringFormat(
            "SELECT w.`crafts`, w.`gathers`, w.`orders`, "
            "(SELECT COUNT(*) FROM `dc_character_profession_week` o WHERE o.`week_start` = w.`week_start` "
            "AND (o.`crafts` > w.`crafts` OR (o.`crafts` = w.`crafts` AND o.`guid` < w.`guid`))), "
            "(SELECT COUNT(*) FROM `dc_character_profession_week` o WHERE o.`week_start` = w.`week_start` "
            "AND (o.`gathers` > w.`gathers` OR (o.`gathers` = w.`gathers` AND o.`guid` < w.`guid`))), "
            "(SELECT COUNT(*) FROM `dc_character_profession_week` o WHERE o.`week_start` = w.`week_start` "
            "AND (o.`orders` > w.`orders` OR (o.`orders` = w.`orders` AND o.`guid` < w.`guid`))) "
            "FROM `dc_character_profession_week` w WHERE w.`guid` = {} AND w.`week_start` = {}",
            guid.GetCounter(), weekStart))
            .WithCallback([guid, weekStart, professions, titles, prize, send](QueryResult result)
            {
                Player* owner = ObjectAccessor::FindConnectedPlayer(guid);
                if (!owner)
                    return;

                uint32 crafts = 0;
                uint32 gathers = 0;
                uint32 orders = 0;
                uint32 craftPlace = 0;
                uint32 gatherPlace = 0;
                uint32 orderPlace = 0;
                if (result)
                {
                    Field* fields = result->Fetch();
                    crafts = fields[0].Get<uint32>();
                    gathers = fields[1].Get<uint32>();
                    orders = fields[2].Get<uint32>();
                    craftPlace = crafts ? uint32(fields[3].Get<uint64>()) + 1 : 0;
                    gatherPlace = gathers ? uint32(fields[4].Get<uint64>()) + 1 : 0;
                    orderPlace = orders ? uint32(fields[5].Get<uint64>()) + 1 : 0;
                }

                DCAddon::JsonValue week;
                week.SetObject();
                week.Set("c", DCAddon::JsonValue(crafts));
                week.Set("g", DCAddon::JsonValue(gathers));
                week.Set("o", DCAddon::JsonValue(orders));
                week.Set("cr", DCAddon::JsonValue(craftPlace));
                week.Set("gr", DCAddon::JsonValue(gatherPlace));
                week.Set("or", DCAddon::JsonValue(orderPlace));
                week.Set("ends", DCAddon::JsonValue(weekStart + DarkChaos::Seasons::SECONDS_PER_WEEK));
                week.Set("prize", prize);
                send(owner, professions, titles, &week);
            }));
    }

    void HandleGetStatus(Player* player, DCAddon::ParsedMessage const& /*msg*/)
    {
        if (player && player->GetSession())
            SendProfessionStatus(player);
    }

    char const* PlaceName(uint32 place)
    {
        switch (place)
        {
            case 1: return "First";
            case 2: return "Second";
            case 3: return "Third";
            default: return nullptr;
        }
    }

    // Into the caller's transaction. The receiver may be offline; an online one sees the mail at once.
    void MailWeeklyPrize(CharacterDatabaseTransaction trans, ObjectGuid::LowType receiverGuid, WeeklyBoard const& board,
        uint32 place, uint32 count, uint32 tokens)
    {
        Item* item = Item::CreateItem(ArtisanTokenItem, tokens, nullptr);
        if (!item)
        {
            LOG_ERROR("scripts.dc", "Professions: item {} (Artisan's Token) is missing, weekly prize for guid {} "
                "not sent", ArtisanTokenItem, receiverGuid);
            return;
        }

        item->SetOwnerGUID(ObjectGuid::Create<HighGuid::Player>(receiverGuid));
        item->SaveToDB(trans);

        char const* placeName = PlaceName(place);
        std::string const placeText = placeName ? placeName : Acore::StringFormat("Place {}", place);
        MailDraft draft("Weekly profession board", Acore::StringFormat(
            "{} place on last week's {} board, with {} {}.\n\nThe Artisan Quartermaster sends {} Artisan's Token{}.",
            placeText, board.noun, count, board.noun, tokens, tokens == 1 ? "" : "s"));
        draft.AddItem(item);
        draft.SendMailTo(trans, MailReceiver(ObjectAccessor::FindPlayerByLowGUID(receiverGuid), receiverGuid),
            MailSender(MAIL_CREATURE, ArtisanQuartermaster));
    }

    // World thread, once per weekly reset: the top places of every finished week from handledWeek on (normally the
    // one that just ended, more after a long downtime), the state row and the purge of old weeks, all in one
    // transaction, so a crash neither pays twice nor pays half.
    void PayWeeklyPrizes(uint32 handledWeek, uint32 currentWeek)
    {
        std::vector<uint32> const prize = GetWeeklyPrize();
        CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
        uint32 mails = 0;

        QueryResult weeks = prize.empty() ? QueryResult() : CharacterDatabase.Query(
            "SELECT DISTINCT `week_start` FROM `dc_character_profession_week` WHERE `week_start` >= {} "
            "AND `week_start` < {} ORDER BY `week_start`", handledWeek, currentWeek);
        if (weeks)
        {
            do
            {
                uint32 const week = weeks->Fetch()[0].Get<uint32>();
                for (WeeklyBoard const& board : WeeklyBoards)
                {
                    QueryResult top = CharacterDatabase.Query("SELECT `guid`, `{}` FROM `dc_character_profession_week` "
                        "WHERE `week_start` = {} AND `{}` > 0 ORDER BY `{}` DESC, `guid` LIMIT {}",
                        board.column, week, board.column, board.column, prize.size());
                    if (!top)
                        continue;

                    uint32 place = 0;
                    do
                    {
                        Field* fields = top->Fetch();
                        uint32 const tokens = prize[place++];
                        if (!tokens)
                            continue;

                        MailWeeklyPrize(trans, fields[0].Get<uint32>(), board, place, fields[1].Get<uint32>(), tokens);
                        ++mails;
                    } while (top->NextRow());
                }
            } while (weeks->NextRow());
        }

        trans->Append("INSERT INTO `dc_weekly_reset_state` (`system`, `week_start`) VALUES ('{}', {}) "
            "ON DUPLICATE KEY UPDATE `week_start` = {}",
            WeeklyStateKey, currentWeek, currentWeek); // sql-ok: constant key

        uint32 const retention = s_weeklyRetentionWeeks;
        if (retention && currentWeek > retention * DarkChaos::Seasons::SECONDS_PER_WEEK)
            trans->Append("DELETE FROM `dc_character_profession_week` WHERE `week_start` < {}",
                currentWeek - retention * DarkChaos::Seasons::SECONDS_PER_WEEK);

        CharacterDatabase.CommitTransaction(trans);
        LOG_INFO("scripts.dc", "Professions: weekly boards before {} paid ({} prize mails)", currentWeek, mails);
    }
}

bool DCProfessionsBots::GlyphsLinked(uint32 glyph, uint32 other)
{
    if (!s_enabled || !glyph || !other)
        return false;

    auto const links = s_glyphLinks.find(glyph);
    return links != s_glyphLinks.end()
        && std::find(links->second.begin(), links->second.end(), other) != links->second.end();
}

bool DCProfessionsBots::GlyphConflicts(Player const* player, uint32 glyph, uint8 slot)
{
    return s_enabled && player && ConflictsWithInscribedGlyph(player, glyph, slot);
}

uint32 DCProfessionsBots::GreaterGlyph(uint32 glyph)
{
    if (!s_enabled)
        return 0;

    auto const greater = s_greaterGlyph.find(glyph);
    return greater != s_greaterGlyph.end() ? greater->second : 0;
}

bool DCProfessions::IsEnabled()
{
    return s_enabled;
}

bool DCProfessions::IsBot(Player const* player)
{
    return player && IsBotPlayer(player);
}

std::vector<uint32> const& DCProfessions::LearnableRecipes(uint32 skillId)
{
    static std::vector<uint32> const none;
    auto const recipes = s_recipesBySkill.find(skillId);
    return recipes != s_recipesBySkill.end() ? recipes->second : none;
}

std::vector<uint32> DCProfessions::RecipeSkills()
{
    std::vector<uint32> skills;
    skills.reserve(s_recipesBySkill.size());
    for (auto const& [skill, spells] : s_recipesBySkill)
        if (!spells.empty())
            skills.push_back(skill);

    std::sort(skills.begin(), skills.end());
    return skills;
}

bool DCProfessions::IsNewTierRecipe(uint32 spellId)
{
    SkillLineAbilityMapBounds const bounds = sSpellMgr->GetSkillLineAbilityMapBounds(spellId);
    for (auto ability = bounds.first; ability != bounds.second; ++ability)
        if (ability->second->SkillLine && ability->second->TrivialSkillLineRankLow > NewTierYellowSkill)
            return true;

    return false;
}

bool DCProfessions::CraftForOrder(Player* crafter, uint32 spellId, Item* product, ObjectGuid::LowType owner)
{
    SkillLineAbilityEntry const* ability = nullptr;
    SkillLineAbilityMapBounds const bounds = sSpellMgr->GetSkillLineAbilityMapBounds(spellId);
    for (auto entry = bounds.first; entry != bounds.second && !ability; ++entry)
        if (entry->second->SkillLine)
            ability = entry->second;

    if (!crafter || !product || !ability)
        return false;

    // As for the crafter's own craft: the roll sees the skill from before this craft's skill-up.
    bool masterwork = false;
    if (s_enabled && s_masterworkEnabled && ability->TrivialSkillLineRankLow > NewTierYellowSkill
        && IsMasterworkGear(product->GetTemplate()))
        masterwork = TryMasterwork(crafter, product, ability, crafter->GetPureSkillValue(ability->SkillLine), owner);

    t_orderCraft = true;
    crafter->UpdateCraftSkill(spellId);
    t_orderCraft = false;

    if (s_enabled && CountsForWeek(crafter))
        CountForWeek(crafter, WeeklyOrders);

    return masterwork;
}

DCProfessionsTest::WeekCounts DCProfessionsTest::WeeklyCounts(Player const* player)
{
    WeekCounts counts;
    if (TestState const* test = player->CustomData.Get<TestState>(TestStateKey))
    {
        counts.crafts = test->week[WeeklyCrafts];
        counts.gathers = test->week[WeeklyGathers];
        counts.orders = test->week[WeeklyOrders];
    }

    return counts;
}

uint32 DCProfessionsTest::MasterworkCount(Player const* player)
{
    TestState const* test = player->CustomData.Get<TestState>(TestStateKey);
    return test ? test->masterworks : 0;
}

bool DCProfessionsTest::ForceMasterwork(Player* player, bool on)
{
    if (!DC::GameplayTest::IsGameplayTestActor(player))
        return false;

    player->CustomData.GetDefault<TestState>(TestStateKey)->forceMasterwork = on;
    return true;
}

bool DCProfessionsTest::ForceKit(Player* player, bool on)
{
    if (!DC::GameplayTest::IsGameplayTestActor(player))
        return false;

    player->CustomData.GetDefault<TestState>(TestStateKey)->forceKit = on;
    return true;
}

void DCProfessionsTest::Reset(Player* player)
{
    player->CustomData.Erase(TestStateKey);
}

uint32 DCProfessionsTest::ProfessionTitle(uint32 skillId)
{
    CharTitlesEntry const* title = FindProfessionTitle(skillId);
    return title ? title->ID : 0;
}

class dc_professions_world : public WorldScript
{
public:
    dc_professions_world() : WorldScript("dc_professions_world",
        { WORLDHOOK_ON_AFTER_CONFIG_LOAD, WORLDHOOK_ON_BEFORE_WORLD_INITIALIZED, WORLDHOOK_ON_UPDATE }) { }

    void OnAfterConfigLoad(bool /*reload*/) override
    {
        s_enabled = sConfigMgr->GetOption<bool>("DC.Professions.Enable", true);
        // UpdateSkillPro rolls 1..1000, so more than 1000 catches per point would mean never.
        s_fishingCatchesPerPoint = std::min<uint32>(
            sConfigMgr->GetOption<uint32>("DC.Professions.Fishing.CatchesPerPoint", 8), 1000);
        s_kitEnabled = sConfigMgr->GetOption<bool>("DC.Professions.Kit.Enable", true);
        s_gatheringXpEnabled = sConfigMgr->GetOption<bool>("DC.Professions.GatheringXP.Enable", true);
        s_gatheringXpFactor = std::max(0.0f, sConfigMgr->GetOption<float>("DC.Professions.GatheringXP.Factor", 0.4f));
        s_gatheringXpMinLevel = sConfigMgr->GetOption<uint32>("DC.Professions.GatheringXP.MinLevel", 81);
        s_gatheringXpBots = sConfigMgr->GetOption<bool>("DC.Professions.GatheringXP.Bots", false);
        s_firstCraftXpEnabled = sConfigMgr->GetOption<bool>("DC.Professions.FirstCraftXP.Enable", true);
        s_firstCraftXpFactor = std::max(0.0f, sConfigMgr->GetOption<float>("DC.Professions.FirstCraftXP.Factor", 2.5f));
        s_firstCraftXpMinLevel = sConfigMgr->GetOption<uint32>("DC.Professions.FirstCraftXP.MinLevel", 81);
        s_firstCraftXpBots = sConfigMgr->GetOption<bool>("DC.Professions.FirstCraftXP.Bots", false);
        s_masterworkEnabled = sConfigMgr->GetOption<bool>("DC.Professions.Masterwork.Enable", true);
        s_masterworkBaseChance = std::max(0.0f,
            sConfigMgr->GetOption<float>("DC.Professions.Masterwork.BaseChance", 2.0f));
        s_masterworkChancePerPoint = std::max(0.0f,
            sConfigMgr->GetOption<float>("DC.Professions.Masterwork.ChancePerPoint", 0.1f));
        s_masterworkMaxPoints = sConfigMgr->GetOption<uint32>("DC.Professions.Masterwork.MaxPoints", 100);
        s_masterworkKitFactor = std::max(0.0f,
            sConfigMgr->GetOption<float>("DC.Professions.Masterwork.KitFactor", 0.5f));
        s_titlesEnabled = sConfigMgr->GetOption<bool>("DC.Professions.Titles.Enable", true);
        s_weeklyEnabled = sConfigMgr->GetOption<bool>("DC.Professions.Weekly.Enable", true);
        s_weeklyGatherMinSkill = sConfigMgr->GetOption<uint32>("DC.Professions.Weekly.GatherMinSkill", 425);
        s_weeklyBots = sConfigMgr->GetOption<bool>("DC.Professions.Weekly.Bots", false);
        s_weeklyPayoutDelay = sConfigMgr->GetOption<uint32>("DC.Professions.Weekly.PayoutDelay", 300);
        s_weeklyRetentionWeeks = sConfigMgr->GetOption<uint32>("DC.Professions.Weekly.RetentionWeeks", 8);

        std::vector<uint32> prize = ParseWeeklyPrize(sConfigMgr->GetOption<std::string>("DC.Professions.Weekly.Prize",
            "5 3 2"));
        std::lock_guard<std::mutex> lock(s_weeklyPrizeLock);
        s_weeklyPrize = std::move(prize);
    }

    // Item templates are loaded by now (OnLoadCustomDatabaseTable runs before them) and no map runs yet.
    void OnBeforeWorldInitialized() override
    {
        LoadKitTables();
        LoadGlyphLinks();

        // Startup only, before any player logs in: without the table every login would log an SQL error.
        s_firstCraftTableFound = bool(CharacterDatabase.Query("SHOW TABLES LIKE 'dc_character_first_craft'"));
        if (!s_firstCraftTableFound)
            LOG_ERROR("sql.sql", "Table dc_character_first_craft is missing (characters database): first-craft XP is "
                "off. Apply Custom feature SQLs/chardb/Professions255.");

        LoadRecipeIndex();

        for (ProfessionTitle const& entry : ProfessionTitles)
            if (!sCharTitlesStore.LookupEntry(entry.title))
                LOG_ERROR("server.loading", "Professions: CharTitles row {} (title of skill {}) is missing: deploy "
                    "CharTitles.dbc or apply the world SQL rev_1796410922034285700.", entry.title, entry.skill);

        s_weeklyTableFound = bool(CharacterDatabase.Query("SHOW TABLES LIKE 'dc_character_profession_week'"));
        if (!s_weeklyTableFound)
        {
            LOG_ERROR("sql.sql", "Table dc_character_profession_week is missing (characters database): the weekly "
                "profession boards are off. Apply Custom feature SQLs/chardb/Professions255.");
            return;
        }

        if (QueryResult state = CharacterDatabase.Query("SELECT `week_start` FROM `dc_weekly_reset_state` "
            "WHERE `system` = '{}'", WeeklyStateKey)) // sql-ok: constant key
            _weeklyHandledWeek = state->Fetch()[0].Get<uint32>();
    }

    // Once a minute: after a weekly reset (and PayoutDelay, for the last counts still queued) the finished weeks
    // are paid. Nothing but a comparison until then.
    void OnUpdate(uint32 diff) override
    {
        if (_weeklyTimer > diff)
        {
            _weeklyTimer -= diff;
            return;
        }

        _weeklyTimer = WeeklyCheckIntervalMs;
        if (!s_enabled || !s_weeklyEnabled || !s_weeklyTableFound)
            return;

        uint32 const week = DarkChaos::Seasons::GetVaultWeekStartTimestamp();
        if (week <= _weeklyHandledWeek || uint64(time(nullptr)) < uint64(week) + s_weeklyPayoutDelay)
            return;

        PayWeeklyPrizes(_weeklyHandledWeek, week);
        _weeklyHandledWeek = week;
    }

private:
    uint32 _weeklyTimer = WeeklyCheckIntervalMs;
    uint32 _weeklyHandledWeek = 0; // dc_weekly_reset_state 'dc_professions'
};

class dc_professions_player : public PlayerScript
{
public:
    dc_professions_player() : PlayerScript("dc_professions_player",
        { PLAYERHOOK_ON_UPDATE_SKILL, PLAYERHOOK_ON_UPDATE_FISHING_SKILL, PLAYERHOOK_ON_UPDATE_GATHERING_SKILL,
          PLAYERHOOK_ON_UPDATE_CRAFTING_SKILL, PLAYERHOOK_ON_CREATE_ITEM, PLAYERHOOK_ON_LOGIN,
          PLAYERHOOK_ON_DELETE }) { }

    void OnPlayerLogin(Player* player) override
    {
        if (!s_enabled || !player)
            return;

        LoadFirstCrafts(player);
        GrantEarnedTitles(player);
    }

    void OnPlayerDelete(ObjectGuid guid, uint32 /*accountId*/) override
    {
        if (s_firstCraftTableFound)
            CharacterDatabase.Execute("DELETE FROM `dc_character_first_craft` WHERE `guid` = {}", guid.GetCounter());

        if (s_weeklyTableFound)
            CharacterDatabase.Execute("DELETE FROM `dc_character_profession_week` WHERE `guid` = {}",
                guid.GetCounter());
    }

    // Spell::DoCreateItem, once per created stack; the craft-skill hook below follows for the player's own crafts.
    // Every create-item hook, the random-enchant roll among them, is done by then, so Masterwork sees its lines.
    void OnPlayerCreateItem(Player* player, Item* item, uint32 /*count*/) override
    {
        if (s_enabled && s_masterworkEnabled && player && item && IsMasterworkGear(item->GetTemplate()))
            NoteMasterworkCandidate(player, item);
    }

    // Once per successful craft, enchant or disenchant, before the core rolls the skill-up. Only recipes of the
    // 80-160 tier (disenchanting and every older recipe are left alone).
    void OnPlayerUpdateCraftingSkill(Player* player, SkillLineAbilityEntry const* ability, uint32 currentLevel,
        uint32& /*gain*/) override
    {
        if (!s_enabled || !player || !ability)
            return;

        // Taken on every craft, so an older recipe's gear is never left noted.
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(ability->Spell);
        ObjectGuid const crafted = spellInfo ? TakeMasterworkCandidate(player, spellInfo) : ObjectGuid::Empty;

        if (ability->TrivialSkillLineRankLow <= NewTierYellowSkill)
            return;

        GiveFirstCraftXP(player, ability->Spell);

        if (CountsForWeek(player))
            CountForWeek(player, WeeklyCrafts);

        // An order's product: the kit would pay the crafter out of the requester's reagents (a kept reagent, one more
        // of the product), and CraftForOrder has rolled the Masterwork already.
        if (t_orderCraft)
            return;

        if (s_kitEnabled)
            ApplyCraftingKitPerks(player, ability, currentLevel);

        if (s_masterworkEnabled && !crafted.IsEmpty())
            if (Item* item = player->GetItemByGuid(crafted))
                TryMasterwork(player, item, ability, currentLevel, player->GetGUID().GetCounter());
    }

    void OnPlayerUpdateSkill(Player* player, uint32 skillId, uint32 value, uint32 /*max*/, uint32 /*step*/,
        uint32 newValue) override
    {
        if (!s_enabled || !player || newValue <= GrandMasterSkill || !IsProfessionSkill(skillId))
            return;

        if (value < TitleSkill && newValue >= TitleSkill)
            GrantProfessionTitle(player, skillId);

        for (uint32 threshold : RankRewardSkillValues)
        {
            if (value < threshold && newValue >= threshold)
            {
                player->learnSkillRewardedSpells(skillId, newValue);
                return;
            }
        }
    }

    // Called on every catch and every junk haul; returning false skips Player::UpdateFishingSkill.
    bool OnPlayerUpdateFishingSkill(Player* player, int32 /*skill*/, int32 /*zoneSkill*/, int32 /*chance*/,
        int32 /*roll*/) override
    {
        uint32 const catchesPerPoint = s_fishingCatchesPerPoint;
        if (!s_enabled || !catchesPerPoint || !player)
            return true;

        if (player->GetPureSkillValue(SKILL_FISHING) < GrandMasterSkill)
            return true;

        // UpdateSkillPro itself stops at the rank cap.
        player->UpdateSkillPro(SKILL_FISHING, int32(1000 / catchesPerPoint),
            sWorld->getIntConfig(CONFIG_SKILL_GAIN_GATHERING));
        return false;
    }

    // Once per node and player per respawn, once per skinned corpse; also for lockpicking, prospecting and
    // milling, which are left alone. The loot is already filled when this runs.
    void OnPlayerUpdateGatheringSkill(Player* player, uint32 skillId, uint32 current, uint32 gray, uint32 /*green*/,
        uint32 /*yellow*/, uint32& /*gain*/) override
    {
        if (!s_enabled || !player || !IsGatheringSkill(skillId))
            return;

        GiveGatheringXP(player, current, gray);

        if (current < gray && gray >= s_weeklyGatherMinSkill + GreyAboveRequiredSkill && CountsForWeek(player))
            CountForWeek(player, WeeklyGathers);

        if (s_kitEnabled)
            ApplyKitPerks(player, skillId, current, gray);
    }
};

// Runs for every spell check; anything that is not a glyph inscription leaves after two tests.
class dc_professions_glyphs : public AllSpellScript
{
public:
    dc_professions_glyphs() : AllSpellScript("dc_professions_glyphs", { ALLSPELLHOOK_ON_SPELL_CHECK_CAST }) { }

    void OnSpellCheckCast(Spell* spell, bool /*strict*/, SpellCastResult& res) override
    {
        if (res != SPELL_CAST_OK || !s_enabled || s_glyphLinks.empty())
            return;

        SpellInfo const* spellInfo = spell->GetSpellInfo();
        if (!spellInfo->HasEffect(SPELL_EFFECT_APPLY_GLYPH))
            return;

        Player const* player = spell->GetCaster()->ToPlayer();
        if (!player)
            return;

        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
        {
            if (spellInfo->Effects[i].Effect == SPELL_EFFECT_APPLY_GLYPH
                && ConflictsWithInscribedGlyph(player, uint32(spellInfo->Effects[i].MiscValue), spell->m_glyphIndex))
            {
                res = SPELL_FAILED_UNIQUE_GLYPH;
                return;
            }
        }
    }
};

void AddSC_dc_professions()
{
    new dc_professions_world();
    new dc_professions_player();
    new dc_professions_glyphs();

    // Routed even with DC.Professions.Enable off, so the window hears enabled=false rather than the router's
    // generic "module disabled" error.
    DCAddon::MessageRouter::Instance().SetModuleEnabled(DCAddon::Module::PROFESSIONS, true);
    DC_REGISTER_HANDLER(DCAddon::Module::PROFESSIONS, DCAddon::Opcode::Professions::CMSG_GET_STATUS, HandleGetStatus);

    // After the scripts above: the board's startup reads the recipe index theirs builds (scripts run their hooks in
    // the order they were registered).
    AddSC_dc_professions_orders();

    // The spell scripts of the 750-975 profession gear (phase 8.4k).
    AddSC_dc_professions_spells();

    // The creature scripts of the summoned devices (phase 8.4m).
    AddSC_dc_professions_devices();
}
