/*
 * Dark Chaos - First Start Experience System (DC-FirstStart)
 * ===========================================================
 *
 * Comprehensive first-login experience system that handles:
 * - New character initialization (BoA gear, bags, gold, skills)
 * - DC-Welcome addon triggering
 * - Season/Prestige account-wide bonuses
 *
 * Based on: https://github.com/Brian-Aldridge/mod-customlogin
 * Extended with: DC-Welcome addon triggers, Prestige bonuses, Seasonal tokens
 *
 * Features:
 * 1. First-login BoA gear distribution (class-specific)
 * 2. Starting bags, gold, professions, mounts
 * 3. Weapon skills and special abilities
 * 4. Reputation configuration
 * 5. DC-Welcome addon trigger (shows welcome popup)
 * 6. Seasonal starter tokens
 * 7. Prestige account-wide bonus application
 * 8. Progressive tutorial triggers
 *
 * Copyright (C) 2025 Dark Chaos Development Team
 * Based on mod-customlogin by Brian Aldridge (MIT License)
 */

#include "ScriptMgr.h"
#include "Player.h"
#include "Bag.h"
#include "Config.h"
#include "Chat.h"
#include "DC/ItemUpgrades/ItemUpgradeManager.h"
#include "DC/CrossSystem/CrossSystemRewards.h"
#include "DC/CrossSystem/CrossSystemCommon.h"
#include "ObjectGuid.h"
#include "World.h"
#include "WorldSession.h"
#include "SpellMgr.h"
#include "ObjectMgr.h"
#include "QuestDef.h"
#include "GuildMgr.h"
#include "Guild.h"
#include "CharacterCache.h"
#include "Channel.h"
#include "ChannelMgr.h"
#include "CharacterDatabase.h"
#include "DatabaseEnv.h"
#include "Log.h"
#include "dc_firststart_learnspells.h"
#include <sstream>
#include <map>
#include <vector>

namespace DCFirstStart
{
    // Configuration keys (matches darkchaos-custom.conf.dist)
    namespace Config
    {
        // Master toggles
        constexpr char const* ENABLE = "DCFirstStart.Enable";
        constexpr char const* DEBUG = "DCFirstStart.Debug";
        constexpr char const* ANNOUNCE = "DCFirstStart.Announce";
        constexpr char const* ANNOUNCE_MESSAGE = "DCFirstStart.AnnounceMessage";
        constexpr char const* PLAYER_ANNOUNCE = "DCFirstStart.PlayerAnnounce";

        // BoA Items
        constexpr char const* BOA_ENABLE = "DCFirstStart.BoA";

        // Skills
        constexpr char const* SKILLS_ENABLE = "DCFirstStart.Skills.Enable";
        constexpr char const* SKILLS_LIST = "DCFirstStart.Skills.List";

        // Starting Gold
        constexpr char const* GOLD_ENABLE = "DCFirstStart.StartingGold.Enable";
        constexpr char const* GOLD_GOLD = "DCFirstStart.StartingGold.Gold";
        constexpr char const* GOLD_SILVER = "DCFirstStart.StartingGold.Silver";
        constexpr char const* GOLD_COPPER = "DCFirstStart.StartingGold.Copper";

        // Starting Mount
        constexpr char const* MOUNT_ENABLE = "DCFirstStart.StartingMount.Enable";
        constexpr char const* MOUNT_SPELL = "DCFirstStart.StartingMount.Spell";
        constexpr char const* MOUNT_SKILL = "DCFirstStart.StartingMount.Skill";
        constexpr char const* MOUNT_MIN_LEVEL = "DCFirstStart.StartingMount.MinLevel";

        // Starting Professions
        constexpr char const* PROF_ENABLE = "DCFirstStart.StartingProfessions.Enable";
        constexpr char const* PROF_LIST = "DCFirstStart.StartingProfessions.List";

        // Bags
        constexpr char const* BAGS_DEFAULT = "DCFirstStart.Bags.Default";
        constexpr char const* BAGS_HUNTER = "DCFirstStart.Bags.Hunter";
        constexpr char const* BAGS_HUNTER_GUN = "DCFirstStart.Bags.HunterGun";
        constexpr char const* BAGS_WARLOCK = "DCFirstStart.Bags.Warlock";
        constexpr char const* BAGS_ROGUE = "DCFirstStart.Bags.Rogue";

        // Special Abilities
        constexpr char const* SPECIAL_ENABLE = "DCFirstStart.SpecialAbility.Enable";
        constexpr char const* SPECIAL_SPELL1 = "DCFirstStart.SpecialAbility.Spell1";
        constexpr char const* SPECIAL_SPELL2 = "DCFirstStart.SpecialAbility.Spell2";
        constexpr char const* SPECIAL_TITLE = "DCFirstStart.SpecialAbility.Title";
        constexpr char const* SPECIAL_MOUNT = "DCFirstStart.SpecialAbility.Mount";

        // Reputation
        constexpr char const* REP_ENABLE = "DCFirstStart.Reputation.Enable";

        // DC Integrations
        constexpr char const* DC_WELCOME_TRIGGER = "DCFirstStart.TriggerWelcome";
        constexpr char const* DC_SEASONAL_TOKENS = "DCFirstStart.SeasonalTokens.Enable";
        constexpr char const* DC_SEASONAL_TOKENS_USE_CANONICAL = "DCFirstStart.SeasonalTokens.UseCanonicalCurrency";
        constexpr char const* DC_SEASONAL_TOKENS_ITEM = "DCFirstStart.SeasonalTokens.ItemId";
        constexpr char const* DC_SEASONAL_TOKENS_AMOUNT = "DCFirstStart.SeasonalTokens.Amount";
        constexpr char const* DC_PRESTIGE_BONUSES = "DCFirstStart.PrestigeBonuses";
        constexpr char const* DC_MOBILE_TELEPORTER = "DCFirstStart.MobileTeleporter.Enable";
        constexpr char const* DC_MOBILE_TELEPORTER_ITEM = "DCFirstStart.MobileTeleporter.ItemId";

        // Dual Spec
        constexpr char const* DUALSPEC_ENABLE = "DCFirstStart.DualSpec.Enable";
        constexpr char const* DUALSPEC_LEVEL = "DCFirstStart.DualSpec.Level";

        // Onboarding: welcome quest, starter guild, newcomer chat
        constexpr char const* WELCOME_QUEST_ENABLE = "DCFirstStart.WelcomeQuest.Enable";
        constexpr char const* WELCOME_QUEST_ID = "DCFirstStart.WelcomeQuest.Id";

        // Hand-off from Azshara Crater (1-80) to the 80-130 continent (map 750)
        constexpr char const* HYJAL_CALL_ENABLE = "DCFirstStart.HyjalCall.Enable";
        constexpr char const* HYJAL_CALL_LEVEL = "DCFirstStart.HyjalCall.Level";
        constexpr char const* HYJAL_CALL_QUEST_ALLIANCE = "DCFirstStart.HyjalCall.QuestAlliance";
        constexpr char const* HYJAL_CALL_QUEST_HORDE = "DCFirstStart.HyjalCall.QuestHorde";

        // Systems primer: the level-80 breadcrumb to the Jade Forest player base.
        constexpr char const* SYSTEMS_PRIMER_ENABLE = "DCFirstStart.SystemsPrimer.Enable";
        constexpr char const* SYSTEMS_PRIMER_LEVEL = "DCFirstStart.SystemsPrimer.Level";
        constexpr char const* SYSTEMS_PRIMER_QUEST = "DCFirstStart.SystemsPrimer.QuestId";
        constexpr char const* STARTER_GUILD_ENABLE = "DCFirstStart.StarterGuild.Enable";
        constexpr char const* STARTER_GUILD_NAME_ALLIANCE = "DCFirstStart.StarterGuild.NameAlliance";
        constexpr char const* STARTER_GUILD_NAME_HORDE = "DCFirstStart.StarterGuild.NameHorde";
        constexpr char const* STARTER_GUILD_AUTOCREATE = "DCFirstStart.StarterGuild.AutoCreate";
        constexpr char const* STARTER_GUILD_MOTD = "DCFirstStart.StarterGuild.Motd";
        constexpr char const* STARTER_GUILD_INFO = "DCFirstStart.StarterGuild.Info";
        constexpr char const* STARTER_GUILD_SYSTEM_LEADER_ALLIANCE = "DCFirstStart.StarterGuild.SystemLeaderGuidAlliance";
        constexpr char const* STARTER_GUILD_SYSTEM_LEADER_HORDE = "DCFirstStart.StarterGuild.SystemLeaderGuidHorde";
        constexpr char const* NEWCOMER_CHAT_ENABLE = "DCFirstStart.NewcomerChat.Enable";
        constexpr char const* NEWCOMER_CHAT_CHANNEL = "DCFirstStart.NewcomerChat.ChannelName";
        constexpr char const* NEWCOMER_CHAT_MAXLEVEL = "DCFirstStart.NewcomerChat.MaxLevel";
    }

    // Class names for config lookups
    const std::vector<std::pair<uint8, std::string>> CLASS_NAMES = {
        {CLASS_WARRIOR, "Warrior"},
        {CLASS_PALADIN, "Paladin"},
        {CLASS_HUNTER, "Hunter"},
        {CLASS_ROGUE, "Rogue"},
        {CLASS_PRIEST, "Priest"},
        {CLASS_DEATH_KNIGHT, "DeathKnight"},
        {CLASS_SHAMAN, "Shaman"},
        {CLASS_MAGE, "Mage"},
        {CLASS_WARLOCK, "Warlock"},
        {CLASS_DRUID, "Druid"}
    };

    // Slot names for config lookups
    const std::vector<std::string> ITEM_SLOTS = {
        "Shoulders", "Chest", "Trinket", "Weapon1", "Weapon2", "Weapon3"
    };

    // Reputation faction IDs and config keys
    const std::map<uint32, std::string> REPUTATION_FACTIONS = {
        // Alliance
        {72, "Stormwind"},
        {47, "Ironforge"},
        {69, "Darnassus"},
        {54, "Gnomeregan"},
        {930, "Exodar"},
        // Horde
        {76, "Orgrimmar"},
        {81, "ThunderBluff"},
        {68, "Undercity"},
        {530, "DarkspearTrolls"},
        {911, "Silvermoon"},
        // Neutral
        {529, "ArgentDawn"},
        {609, "CenarionCircle"},
        {576, "TimbermawHold"},
        {270, "ZandalarTribe"},
        {87, "BloodsailBuccaneers"},
        {21, "SteamwheedleCartel"},
        // TBC
        {935, "ShaTar"},
        {1011, "LowerCity"},
        {942, "CenarionExpedition"},
        {932, "TheAldor"},
        {934, "TheScryers"},
        {933, "TheConsortium"},
        {941, "TheMaghar"},
        {978, "Kurenai"},
        {970, "Sporeggar"},
        {1015, "Netherwing"},
        // WotLK
        {1106, "ArgentCrusade"},
        {1104, "FrenzyheartTribe"},
        {1105, "TheOracles"},
        {1090, "KirinTor"},
        {1091, "TheWyrmrestAccord"},
        {1052, "HordeExpedition"},
        {1037, "AllianceVanguard"},
        {1119, "TheSonsOfHodir"},
        {1156, "TheAshenVerdict"}
    };

    // Helper: Parse comma-separated list of IDs
    std::vector<uint32> ParseIdList(std::string const& list)
    {
        // DCUtils::ParseUInt32List keeps id 0; this callsite has always dropped it, so filter it out here.
        std::vector<uint32> result;
        for (uint32 id : DCUtils::ParseUInt32List(list))
        {
            if (id > 0)
                result.push_back(id);
        }
        return result;
    }

    // Get class name for config lookup
    std::string GetClassName(uint8 classId)
    {
        for (auto const& pair : CLASS_NAMES)
        {
            if (pair.first == classId)
                return pair.second;
        }
        return "";
    }

    bool IsItemEquipped(Player* player, uint32 itemId)
    {
        for (uint8 slot = EQUIPMENT_SLOT_START; slot < EQUIPMENT_SLOT_END; ++slot)
        {
            Item* equipped = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
            if (equipped && equipped->GetEntry() == itemId)
                return true;
        }

        return false;
    }

    bool EquipExistingItem(Player* player, uint32 itemId, bool debug)
    {
        Item* item = player->GetItemByEntry(itemId);
        if (!item)
            return false;

        if (Player::IsEquipmentPos(item->GetPos()))
            return true;

        ItemTemplate const* proto = item->GetTemplate();
        if (!proto)
            return false;

        uint8 equipSlot = player->FindEquipSlot(proto, NULL_SLOT, true);
        if (equipSlot == NULL_SLOT)
        {
            if (debug)
                LOG_WARN("module.dc", "[DCFirstStart] Could not find equip slot for existing item {} on {}",
                         itemId, player->GetName());
            return false;
        }

        uint16 srcPos = item->GetPos();
        uint16 dstPos = (INVENTORY_SLOT_BAG_0 << 8) | equipSlot;

        if (srcPos == dstPos)
            return true;

        player->SwapItem(srcPos, dstPos);
        player->AutoUnequipOffhandIfNeed();

        return IsItemEquipped(player, itemId);
    }

    bool AddAndEquipItem(Player* player, uint32 itemId, bool debug)
    {
        uint16 destPos = 0;
        InventoryResult result = player->CanEquipNewItem(NULL_SLOT, destPos, itemId, true);
        if (result == EQUIP_ERR_OK)
        {
            player->EquipNewItem(destPos, itemId, true);
            player->AutoUnequipOffhandIfNeed();
            return true;
        }

        if (player->AddItem(itemId, 1))
            return EquipExistingItem(player, itemId, debug);

        if (debug)
            LOG_WARN("module.dc", "[DCFirstStart] Failed to add BoA item {} to {}",
                     itemId, player->GetName());

        return false;
    }

    bool HasFirstLoginMarker(ObjectGuid guid)
    {
        QueryResult result = CharacterDatabase.Query(
            "SELECT 1 FROM dc_player_welcome WHERE guid = {} LIMIT 1",
            guid.GetCounter()
        );

        return result != nullptr;
    }

    void MarkFirstLoginComplete(ObjectGuid guid)
    {
        CharacterDatabase.Execute(
            "INSERT IGNORE INTO dc_player_welcome (guid, is_new_character, created_at) VALUES ({}, 1, NOW())",
            guid.GetCounter()
        );
    }

    // Grant starting professions
    void GrantProfessions(Player* player, bool debug)
    {
        if (!sConfigMgr->GetOption<bool>(Config::PROF_ENABLE, false))
            return;

        std::string profList = sConfigMgr->GetOption<std::string>(Config::PROF_LIST, "");
        auto profIds = ParseIdList(profList);

        for (uint32 profId : profIds)
        {
            if (!sSpellMgr->GetSpellInfo(profId))
            {
                LOG_WARN("module.dc", "[DCFirstStart] {}: {} is not a spell. The list takes the spell that teaches "
                    "the profession, not the skill id", Config::PROF_LIST, profId);
                continue;
            }

            player->learnSpell(profId, false);
            if (debug)
                LOG_INFO("module.dc", "[DCFirstStart] Granted profession {} to {}", profId, player->GetName());
        }
    }

    // Grant weapon/extra skills
    void GrantSkills(Player* player, bool debug)
    {
        if (!sConfigMgr->GetOption<bool>(Config::SKILLS_ENABLE, false))
            return;

        std::string className = GetClassName(player->getClass());
        std::string skillsKey = "DCFirstStart.Skills." + className;
        std::string skillsList = sConfigMgr->GetOption<std::string>(skillsKey, "");

        // Fall back to global list if no class-specific
        if (skillsList.empty())
            skillsList = sConfigMgr->GetOption<std::string>(Config::SKILLS_LIST, "");

        if (skillsList.empty())
            return;

        auto skillIds = ParseIdList(skillsList);
        for (uint32 skillId : skillIds)
        {
            if (!sSpellMgr->GetSpellInfo(skillId))
            {
                if (debug)
                    LOG_WARN("module.dc", "[DCFirstStart] Skill spell {} not found", skillId);
                continue;
            }

            player->learnSpell(skillId, false);
            if (debug)
                LOG_INFO("module.dc", "[DCFirstStart] Granted skill {} to {}", skillId, player->GetName());
        }
    }

    // Grant starting mount and riding skill
    void GrantMount(Player* player, bool debug)
    {
        if (!sConfigMgr->GetOption<bool>(Config::MOUNT_ENABLE, false))
            return;

        uint32 minLevel = sConfigMgr->GetOption<uint32>(Config::MOUNT_MIN_LEVEL, 10);
        if (player->GetLevel() < minLevel)
            return;

        uint32 ridingSkill = sConfigMgr->GetOption<uint32>(Config::MOUNT_SKILL, 0);
        uint32 mountSpell = sConfigMgr->GetOption<uint32>(Config::MOUNT_SPELL, 0);

        if (ridingSkill && sSpellMgr->GetSpellInfo(ridingSkill))
        {
            player->learnSpell(ridingSkill, false);
            if (debug)
                LOG_INFO("module.dc", "[DCFirstStart] Granted riding skill {} to {}", ridingSkill, player->GetName());
        }

        if (mountSpell && sSpellMgr->GetSpellInfo(mountSpell))
        {
            player->learnSpell(mountSpell, false);
            if (debug)
                LOG_INFO("module.dc", "[DCFirstStart] Granted mount {} to {}", mountSpell, player->GetName());
        }
    }

    void GrantDualSpec(Player* player, bool debug)
    {
        if (!sConfigMgr->GetOption<bool>(Config::DUALSPEC_ENABLE, true))
            return;

        uint32 level = sConfigMgr->GetOption<uint32>(Config::DUALSPEC_LEVEL, 10);
        if (player->GetLevel() < level)
            return;

        if (player->GetSpecsCount() >= 2)
            return;

        player->UpdateSpecCount(2);

        if (debug)
            LOG_INFO("module.dc", "[DCFirstStart] Granted free dual spec to {}", player->GetName());
    }

    // A quiver holds only arrows and an ammo pouch only bullets, so the hunter's
    // container follows the ranged weapon from the starting outfit.
    uint32 GetHunterBagId(Player* player)
    {
        Item const* ranged = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_RANGED);
        if (!ranged)
            return 0;

        switch (ranged->GetTemplate()->SubClass)
        {
            case ITEM_SUBCLASS_WEAPON_BOW:
            case ITEM_SUBCLASS_WEAPON_CROSSBOW:
                return sConfigMgr->GetOption<uint32>(Config::BAGS_HUNTER, 0);
            case ITEM_SUBCLASS_WEAPON_GUN:
                return sConfigMgr->GetOption<uint32>(Config::BAGS_HUNTER_GUN, 0);
            default:
                return 0;
        }
    }

    // Grant starting bags
    void GrantBags(Player* player, bool debug)
    {
        std::string defaultBags = sConfigMgr->GetOption<std::string>(Config::BAGS_DEFAULT, "");
        auto bagIds = ParseIdList(defaultBags);

        // Class-specific bag
        uint32 classBagId = 0;
        switch (player->getClass())
        {
            case CLASS_HUNTER:
                classBagId = GetHunterBagId(player);
                break;
            case CLASS_WARLOCK:
                classBagId = sConfigMgr->GetOption<uint32>(Config::BAGS_WARLOCK, 0);
                break;
            case CLASS_ROGUE:
                classBagId = sConfigMgr->GetOption<uint32>(Config::BAGS_ROGUE, 0);
                break;
            default:
                break;
        }

        if (classBagId && !sObjectMgr->GetItemTemplate(classBagId))
        {
            LOG_ERROR("module.dc", "[DCFirstStart] Class bag {} for class {} does not exist", classBagId,
                player->getClass());
            classBagId = 0;
        }

        // Only one quiver or ammo pouch may be equipped (Player::CanEquipItem), and the
        // hunter's starting outfit already equips a 6-slot one holding the starter ammo.
        // Keep the larger of the two; the ammo moves into the class bag below.
        std::vector<std::pair<uint32, uint32>> ammo;
        ItemTemplate const* classBagProto = classBagId ? sObjectMgr->GetItemTemplate(classBagId) : nullptr;
        if (classBagProto && classBagProto->Class == ITEM_CLASS_QUIVER)
        {
            for (uint8 s = INVENTORY_SLOT_BAG_START; s < INVENTORY_SLOT_BAG_END; ++s)
            {
                Bag* bag = player->GetBagByPos(s);
                if (!bag || bag->GetTemplate()->Class != ITEM_CLASS_QUIVER)
                    continue;

                if (bag->GetBagSize() >= classBagProto->ContainerSlots)
                {
                    classBagId = 0;
                    break;
                }

                for (uint8 i = 0; i < bag->GetBagSize(); ++i)
                    if (Item* item = bag->GetItemByPos(i))
                        ammo.emplace_back(item->GetEntry(), item->GetCount());

                if (debug)
                    LOG_INFO("module.dc", "[DCFirstStart] Removed outfit ammo bag {} from slot {}", bag->GetEntry(), s);

                player->DestroyItem(INVENTORY_SLOT_BAG_0, s, true);
            }
        }

        // The class bag replaces one default bag, so the slot kept free for the
        // Welcome quest's heirloom bag stays free.
        if (classBagId && !bagIds.empty())
            bagIds.pop_back();

        int slot = 19;  // Bag slots 19-22
        for (uint32 bagId : bagIds)
        {
            if (slot > 22)
                break;

            if (bagId > 0 && !player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot))
            {
                if (Item* bag = Item::CreateItem(bagId, 1, player))
                {
                    player->EquipItem(slot, bag, true);
                    if (debug)
                        LOG_INFO("module.dc", "[DCFirstStart] Equipped bag {} in slot {}", bagId, slot);
                }
            }
            slot++;
        }

        if (classBagId > 0)
        {
            for (int s = 19; s <= 22; ++s)
            {
                if (!player->GetItemByPos(INVENTORY_SLOT_BAG_0, s))
                {
                    if (Item* bag = Item::CreateItem(classBagId, 1, player))
                    {
                        player->EquipItem(s, bag, true);
                        if (debug)
                            LOG_INFO("module.dc", "[DCFirstStart] Equipped class bag {} in slot {}", classBagId, s);
                    }
                    break;
                }
            }
        }

        // NULL_BAG lets the store pick the quiver/pouch first, then the other bags.
        for (auto const& [entry, count] : ammo)
        {
            ItemPosCountVec dest;
            if (player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, entry, count) == EQUIP_ERR_OK)
                player->StoreNewItem(dest, entry, true);
            else
                LOG_ERROR("module.dc", "[DCFirstStart] No room to restore {}x item {} for {}", count, entry,
                    player->GetName());
        }
    }

    // Grant starting gold
    void GrantGold(Player* player, bool debug)
    {
        if (!sConfigMgr->GetOption<bool>(Config::GOLD_ENABLE, false))
            return;

        uint32 gold = sConfigMgr->GetOption<uint32>(Config::GOLD_GOLD, 0);
        uint32 silver = sConfigMgr->GetOption<uint32>(Config::GOLD_SILVER, 0);
        uint32 copper = sConfigMgr->GetOption<uint32>(Config::GOLD_COPPER, 0);

        uint32 totalCopper = (gold * 10000) + (silver * 100) + copper;
        if (totalCopper > 0)
        {
            player->ModifyMoney(totalCopper);
            if (debug)
                LOG_INFO("module.dc", "[DCFirstStart] Granted {}g {}s {}c to {}", gold, silver, copper, player->GetName());
        }
    }

    // Grant BoA items based on class
    void GrantBoAItems(Player* player, bool debug)
    {
        if (!sConfigMgr->GetOption<bool>(Config::BOA_ENABLE, true))
            return;

        std::string className = GetClassName(player->getClass());
        if (className.empty())
            return;

        for (auto const& slot : ITEM_SLOTS)
        {
            std::string key = "DCFirstStart." + className + "." + slot;
            uint32 itemId = sConfigMgr->GetOption<uint32>(key, 0);

            if (itemId > 0)
            {
                if (player->GetItemCount(itemId, true) == 0)
                {
                    bool equipped = AddAndEquipItem(player, itemId, debug);
                    if (debug)
                    {
                        LOG_INFO("module.dc", "[DCFirstStart] Added BoA item {} ({}) to {} (equipped: {})",
                                 itemId, slot, player->GetName(), equipped ? "yes" : "no");
                    }
                }
                else
                {
                    bool equipped = IsItemEquipped(player, itemId) || EquipExistingItem(player, itemId, debug);
                    if (debug)
                    {
                        LOG_INFO("module.dc", "[DCFirstStart] BoA item {} ({}) already exists for {} (equipped: {})",
                                 itemId, slot, player->GetName(), equipped ? "yes" : "no");
                    }
                }
            }
        }

        ChatHandler(player->GetSession()).SendSysMessage("|cffFF0000[DarkChaos]:|cffFF8000 You have received heirloom starting gear!");
    }

    // Grant special abilities (spells, title, mount)
    void GrantSpecialAbilities(Player* player, bool debug)
    {
        if (!sConfigMgr->GetOption<bool>(Config::SPECIAL_ENABLE, false))
            return;

        uint32 spell1 = sConfigMgr->GetOption<uint32>(Config::SPECIAL_SPELL1, 0);
        uint32 spell2 = sConfigMgr->GetOption<uint32>(Config::SPECIAL_SPELL2, 0);
        uint32 title = sConfigMgr->GetOption<uint32>(Config::SPECIAL_TITLE, 0);
        uint32 mount = sConfigMgr->GetOption<uint32>(Config::SPECIAL_MOUNT, 0);

        if (spell1 && sSpellMgr->GetSpellInfo(spell1))
        {
            player->learnSpell(spell1, false);
            if (debug)
                LOG_INFO("module.dc", "[DCFirstStart] Granted special spell1 {} to {}", spell1, player->GetName());
        }

        if (spell2 && sSpellMgr->GetSpellInfo(spell2))
        {
            player->learnSpell(spell2, false);
            if (debug)
                LOG_INFO("module.dc", "[DCFirstStart] Granted special spell2 {} to {}", spell2, player->GetName());
        }

        if (title)
        {
            if (CharTitlesEntry const* titleEntry = sCharTitlesStore.LookupEntry(title))
            {
                player->SetTitle(titleEntry);
                if (debug)
                    LOG_INFO("module.dc", "[DCFirstStart] Granted title {} to {}", title, player->GetName());
            }
        }

        if (mount && sSpellMgr->GetSpellInfo(mount))
        {
            player->learnSpell(mount, false);
            if (debug)
                LOG_INFO("module.dc", "[DCFirstStart] Granted special mount {} to {}", mount, player->GetName());
        }
    }

    // Set starting reputations
    void SetReputations(Player* player, bool debug)
    {
        if (!sConfigMgr->GetOption<bool>(Config::REP_ENABLE, false))
            return;

        for (auto const& [factionId, name] : REPUTATION_FACTIONS)
        {
            std::string key = "DCFirstStart.Reputation." + name;
            uint32 repValue = sConfigMgr->GetOption<uint32>(key, 0);

            if (repValue > 0)
            {
                player->SetReputation(factionId, repValue);
                if (debug)
                    LOG_INFO("module.dc", "[DCFirstStart] Set {} reputation to {} for {}", name, repValue, player->GetName());
            }
        }
    }

    // DC Integration: Grant seasonal tokens
    void GrantSeasonalTokens(Player* player, bool debug)
    {
        if (!sConfigMgr->GetOption<bool>(Config::DC_SEASONAL_TOKENS, false))
            return;

        uint32 amount = sConfigMgr->GetOption<uint32>(Config::DC_SEASONAL_TOKENS_AMOUNT, 100);

        // Get the seasonal token item ID
        // Priority: UseCanonicalCurrency -> DarkChaos.Seasonal.TokenItemID
        //           Otherwise -> DCFirstStart.SeasonalTokens.ItemId
        bool useCanonical = sConfigMgr->GetOption<bool>(Config::DC_SEASONAL_TOKENS_USE_CANONICAL, true);
        uint32 tokenItemId;

        if (useCanonical)
        {
            // Use canonical seasonal token from DarkChaos.Seasonal.TokenItemID
            tokenItemId = DarkChaos::ItemUpgrade::GetUpgradeTokenItemId();
        }
        else
        {
            // Use custom token item ID
            tokenItemId = sConfigMgr->GetOption<uint32>(Config::DC_SEASONAL_TOKENS_ITEM, 0);
        }

        if (tokenItemId > 0)
        {
            if (!DarkChaos::CrossSystem::Rewards::AwardItemOrSeasonalCurrency(
                    player, tokenItemId, amount,
                    DarkChaos::CrossSystem::SystemId::Welcome,
                    DarkChaos::CrossSystem::EventType::PlayerLogin,
                    "firststart_tokens"))
                return;

            if (debug)
                LOG_INFO("module.dc", "[DCFirstStart] Granted {} seasonal tokens (item {}) to {}",
                         amount, tokenItemId, player->GetName());

            ChatHandler(player->GetSession()).PSendSysMessage(
                "|cff00ff00[Season]:|r You received |cfffff000{}|r seasonal starter tokens!", amount);
        }
        else if (debug)
        {
            LOG_WARN("module.dc", "[DCFirstStart] SeasonalTokens not configured (UseCanonical={}, ItemId={}), skipping token grant",
                     useCanonical, tokenItemId);
        }
    }

    // DC Integration: Grant mobile teleporter
    void GrantMobileTeleporter(Player* player, bool debug)
    {
        if (!sConfigMgr->GetOption<bool>(Config::DC_MOBILE_TELEPORTER, true))
            return;

        uint32 itemId = sConfigMgr->GetOption<uint32>(Config::DC_MOBILE_TELEPORTER_ITEM, 0);

        if (itemId > 0)
        {
            player->AddItem(itemId, 1);
            if (debug)
                LOG_INFO("module.dc", "[DCFirstStart] Granted mobile teleporter {} to {}", itemId, player->GetName());

            ChatHandler(player->GetSession()).SendSysMessage(
                "|cff00ccff[DarkChaos]:|r You received a |cffff8000Mobile Teleporter|r - use it to travel anywhere!");
        }
    }

    // DC Integration: Apply account-wide prestige bonuses
    void ApplyPrestigeBonuses(Player* player, bool debug)
    {
        if (!sConfigMgr->GetOption<bool>(Config::DC_PRESTIGE_BONUSES, true))
            return;

        // Dead feature removed: this used to query dc_prestige_players, a
        // table nothing in the codebase ever writes (the live prestige system
        // stores per-guid levels in dc_character_prestige), so the message
        // below never fired and the blocking query was pure waste. The
        // prestige system itself announces the level at login.
        (void)player;
        (void)debug;
    }

    // DC Integration: Trigger DC-Welcome addon
    void TriggerWelcomeAddon(Player* player, bool debug)
    {
        if (!sConfigMgr->GetOption<bool>(Config::DC_WELCOME_TRIGGER, true))
            return;

        // This is handled by the DC-Welcome PlayerScript (OnFirstLogin)
        // We just set a flag so the welcome system knows this is a fresh character
        CharacterDatabase.Execute(
            "INSERT IGNORE INTO dc_player_welcome (guid, is_new_character, created_at) VALUES ({}, 1, NOW())",
            player->GetGUID().GetCounter()
        );

        if (debug)
            LOG_INFO("module.dc", "[DCFirstStart] Marked {} for DC-Welcome first-login trigger", player->GetName());
    }

    // Onboarding: auto-grant the "Welcome to Azshara Crater" quest (820056) on
    // first login so every fresh character starts with it in their log.
    void GrantWelcomeQuest(Player* player, bool debug)
    {
        if (!sConfigMgr->GetOption<bool>(Config::WELCOME_QUEST_ENABLE, true))
            return;

        uint32 questId = sConfigMgr->GetOption<uint32>(Config::WELCOME_QUEST_ID, 820056);
        if (!questId)
            return;

        Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
        if (!quest)
        {
            if (debug)
                LOG_WARN("module.dc", "[DCFirstStart] Welcome quest {} not found in quest_template", questId);
            return;
        }

        // Already have it in the log, completed, or turned in? Leave it alone.
        if (player->GetQuestStatus(questId) != QUEST_STATUS_NONE)
            return;

        if (!player->CanTakeQuest(quest, false) || !player->CanAddQuest(quest, false))
        {
            if (debug)
                LOG_INFO("module.dc", "[DCFirstStart] {} cannot take welcome quest {} (requirements or full log)",
                         player->GetName(), questId);
            return;
        }

        player->AddQuestAndCheckCompletion(quest, nullptr);

        if (debug)
            LOG_INFO("module.dc", "[DCFirstStart] Granted welcome quest {} to {}", questId, player->GetName());
    }

    // Hand-off to the 80-130 continent: at the configured level the player is
    // handed their faction's "call" quest, which points at the two portals in
    // Azshara Crater (GO 3809082 Alliance / 3809083 Horde, themselves gated to
    // the same level) and turns in at the start hub on map 750.
    //
    // Called from BOTH the level-up hook and every login: the level-up path is
    // the normal one, the login path retro-grants characters that were already
    // past the level before this shipped and retries anyone whose quest log was
    // full at level-up. The quest-status guard below is what makes that safe to
    // run repeatedly.
    void GrantHyjalCall(Player* player, bool debug)
    {
        if (!sConfigMgr->GetOption<bool>(Config::HYJAL_CALL_ENABLE, true))
            return;

        // Bots reach Hyjal by their level brackets; granted on every login, the breadcrumb sat in 900+ bot logs.
        if (player->GetSession()->IsBot())
            return;

        if (player->GetLevel() < sConfigMgr->GetOption<uint32>(Config::HYJAL_CALL_LEVEL, 78))
            return;

        uint32 questId = (player->GetTeamId() == TEAM_ALLIANCE)
            ? sConfigMgr->GetOption<uint32>(Config::HYJAL_CALL_QUEST_ALLIANCE, 81300)
            : sConfigMgr->GetOption<uint32>(Config::HYJAL_CALL_QUEST_HORDE, 81301);

        if (!questId)
            return;

        Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
        if (!quest)
        {
            if (debug)
                LOG_WARN("module.dc", "[DCFirstStart] Hyjal call quest {} not found in quest_template", questId);
            return;
        }

        // Already in the log, handed in, or otherwise not takeable (log full,
        // wrong race mask): leave it alone and try again on the next login.
        if (player->GetQuestStatus(questId) != QUEST_STATUS_NONE)
            return;

        if (!player->CanTakeQuest(quest, false) || !player->CanAddQuest(quest, false))
        {
            if (debug)
                LOG_INFO("module.dc", "[DCFirstStart] {} cannot take Hyjal call quest {} (requirements or full log)",
                         player->GetName(), questId);
            return;
        }

        player->AddQuestAndCheckCompletion(quest, nullptr);

        if (debug)
            LOG_INFO("module.dc", "[DCFirstStart] Granted Hyjal call quest {} to {}", questId, player->GetName());
    }

    // Onboarding: at level 80 the player is handed "A Wider World" (820062), the
    // breadcrumb to the Jade Forest player base and the head of the systems primer -
    // Mythic+ keystones, item and heirloom upgrades, guild housing and the HLBG.
    // Level 80 is the gate because that is where npc_keystone_vendor starts issuing
    // keystones at all; everything else in the line is reachable from the same hub.
    //
    // Called from BOTH the level-up hook and every login, exactly like GrantHyjalCall:
    // the level-up path is the normal one, and the login path retro-grants characters
    // that were already past 80 before this shipped and retries anyone whose quest log
    // was full at level-up. The quest-status guard is what makes that safe to repeat.
    void GrantSystemsPrimer(Player* player, bool debug)
    {
        if (!sConfigMgr->GetOption<bool>(Config::SYSTEMS_PRIMER_ENABLE, true))
            return;

        // Not for bots: its turn-in is on map 745, which bots never visit, and a bot that drops it got it back at
        // the next login (1,771 bots held it finished on 11-20).
        if (player->GetSession()->IsBot())
            return;

        if (player->GetLevel() < sConfigMgr->GetOption<uint32>(Config::SYSTEMS_PRIMER_LEVEL, 80))
            return;

        uint32 questId = sConfigMgr->GetOption<uint32>(Config::SYSTEMS_PRIMER_QUEST, 820062);
        if (!questId)
            return;

        Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
        if (!quest)
        {
            if (debug)
                LOG_WARN("module.dc", "[DCFirstStart] Systems primer quest {} not found in quest_template", questId);
            return;
        }

        // Already in the log, handed in, or otherwise not takeable (log full):
        // leave it alone and try again on the next login.
        if (player->GetQuestStatus(questId) != QUEST_STATUS_NONE)
            return;

        if (!player->CanTakeQuest(quest, false) || !player->CanAddQuest(quest, false))
        {
            if (debug)
                LOG_INFO("module.dc", "[DCFirstStart] {} cannot take systems primer quest {} (requirements or full log)",
                         player->GetName(), questId);
            return;
        }

        player->AddQuestAndCheckCompletion(quest, nullptr);

        if (debug)
            LOG_INFO("module.dc", "[DCFirstStart] Granted systems primer quest {} to {}", questId, player->GetName());
    }

    // Onboarding: transfer starter-guild leadership to a dedicated "system"
    // character so no real player ever owns/controls it. The system character
    // is created once by staff on an account nobody logs into (random/unknown
    // password, or login disabled) - see DCFirstStart.StarterGuild.SystemLeaderGuid*
    // in the config. If unset (0), missing, or the wrong faction, this is a
    // no-op and the bootstrap creator simply remains the (ordinary) leader.
    void PromoteSystemGuildLeader(Guild* guild, Player* bootstrapCreator, bool debug)
    {
        char const* key = (bootstrapCreator->GetTeamId() == TEAM_ALLIANCE)
            ? Config::STARTER_GUILD_SYSTEM_LEADER_ALLIANCE
            : Config::STARTER_GUILD_SYSTEM_LEADER_HORDE;

        uint32 systemLowGuid = sConfigMgr->GetOption<uint32>(key, 0);
        if (!systemLowGuid)
            return;

        ObjectGuid systemGuid = ObjectGuid::Create<HighGuid::Player>(systemLowGuid);

        // GetCharacterTeamByGuid() returns 0 for an unknown guid, which is also
        // the value of TEAM_ALLIANCE - so existence must be checked separately,
        // or a missing/typo'd Alliance system guid would silently "match".
        if (!sCharacterCache->HasCharacterCacheEntry(systemGuid) ||
            sCharacterCache->GetCharacterTeamByGuid(systemGuid) != bootstrapCreator->GetTeamId())
        {
            if (debug)
                LOG_WARN("module.dc", "[DCFirstStart] Configured system guild leader (guid {}) missing or wrong faction; {} remains leader of '{}'",
                          systemLowGuid, bootstrapCreator->GetName(), guild->GetName());
            return;
        }

        if (!guild->AddMember(systemGuid))
        {
            if (debug)
                LOG_WARN("module.dc", "[DCFirstStart] Failed to add system guild leader (guid {}) to '{}'", systemLowGuid, guild->GetName());
            return;
        }

        guild->ChangeMemberRank(systemGuid, GR_GUILDMASTER);
        guild->ChangeMemberRank(bootstrapCreator->GetGUID(), GR_INITIATE);

        if (debug)
            LOG_INFO("module.dc", "[DCFirstStart] Transferred leadership of '{}' to system character (guid {}); {} is now a regular member",
                      guild->GetName(), systemLowGuid, bootstrapCreator->GetName());
    }

    // Onboarding: auto-join a per-faction "newcomer" guild on first login. Guilds
    // are single-faction, so Alliance and Horde use separate guilds/names. If the
    // guild does not exist yet and AutoCreate is on, it is bootstrapped with this
    // first newcomer as its leader.
    void JoinStarterGuild(Player* player, bool debug)
    {
        if (!sConfigMgr->GetOption<bool>(Config::STARTER_GUILD_ENABLE, true))
            return;

        // Respect players who are already in a guild (e.g. re-run/edge cases).
        if (player->GetGuildId())
            return;

        std::string guildName = (player->GetTeamId() == TEAM_ALLIANCE)
            ? sConfigMgr->GetOption<std::string>(Config::STARTER_GUILD_NAME_ALLIANCE, "Alliance Newcomers")
            : sConfigMgr->GetOption<std::string>(Config::STARTER_GUILD_NAME_HORDE, "Horde Newcomers");

        if (guildName.empty())
            return;

        if (Guild* guild = sGuildMgr->GetGuildByName(guildName))
        {
            if (guild->AddMember(player->GetGUID()) && debug)
                LOG_INFO("module.dc", "[DCFirstStart] Added {} to starter guild '{}'", player->GetName(), guildName);
            return;
        }

        if (!sConfigMgr->GetOption<bool>(Config::STARTER_GUILD_AUTOCREATE, true))
        {
            if (debug)
                LOG_WARN("module.dc", "[DCFirstStart] Starter guild '{}' missing and AutoCreate is off", guildName);
            return;
        }

        // Bootstrap: create the guild with this player as leader.
        Guild* guild = new Guild();
        if (!guild->Create(player, guildName))
        {
            delete guild;
            if (debug)
                LOG_WARN("module.dc", "[DCFirstStart] Failed to create starter guild '{}'", guildName);
            return;
        }

        sGuildMgr->AddGuild(guild);

        // Give the fresh guild an identity so newcomers don't land in a blank
        // shell. The creating player is leader and has the required rights.
        std::string motd = sConfigMgr->GetOption<std::string>(Config::STARTER_GUILD_MOTD,
            "Welcome to the newcomer guild! Ask your questions in guild chat or the Newcomer channel - and have fun out there!");
        std::string info = sConfigMgr->GetOption<std::string>(Config::STARTER_GUILD_INFO,
            "Automatic starter guild for new characters. Feel free to leave once you find a home - no hard feelings!");

        if (!motd.empty())
            guild->HandleSetMOTD(player->GetSession(), motd);
        if (!info.empty())
            guild->HandleSetInfo(player->GetSession(), info);

        if (debug)
            LOG_INFO("module.dc", "[DCFirstStart] Created starter guild '{}' with leader {}", guildName, player->GetName());

        PromoteSystemGuildLeader(guild, player, debug);
    }

    // Onboarding: (re)join a custom "newcomer" help channel. Called on every login
    // because custom channels are not auto-restored across sessions.
    void JoinNewcomerChannel(Player* player, bool debug)
    {
        if (!sConfigMgr->GetOption<bool>(Config::NEWCOMER_CHAT_ENABLE, true))
            return;

        uint32 maxLevel = sConfigMgr->GetOption<uint32>(Config::NEWCOMER_CHAT_MAXLEVEL, 0);
        if (maxLevel > 0 && player->GetLevel() > maxLevel)
            return;

        std::string channelName = sConfigMgr->GetOption<std::string>(Config::NEWCOMER_CHAT_CHANNEL, "Newcomer");
        if (channelName.empty())
            return;

        ChannelMgr* cMgr = ChannelMgr::forTeam(player->GetTeamId());
        if (!cMgr)
            return;

        // channel_id 0 = custom (non-DBC) channel.
        if (Channel* channel = cMgr->GetJoinChannel(channelName, 0))
        {
            channel->JoinChannel(player, "");
            if (debug)
                LOG_INFO("module.dc", "[DCFirstStart] {} joined newcomer channel '{}'", player->GetName(), channelName);
        }
    }

    // Main function: Give all first login rewards
    void GiveFirstLoginRewards(Player* player)
    {
        bool debug = sConfigMgr->GetOption<bool>(Config::DEBUG, false);

        if (debug)
            LOG_INFO("module.dc", "[DCFirstStart] Processing first login for {}", player->GetName());

        // Standard rewards (from mod-customlogin)
        GrantProfessions(player, debug);
        GrantSkills(player, debug);
        LearnSpells::GrantClassSpells(player, debug);
        GrantMount(player, debug);
        GrantBags(player, debug);
        GrantGold(player, debug);
        GrantBoAItems(player, debug);
        GrantSpecialAbilities(player, debug);
        SetReputations(player, debug);
        GrantDualSpec(player, debug);

        // DC-specific integrations
        GrantSeasonalTokens(player, debug);
        GrantMobileTeleporter(player, debug);
        ApplyPrestigeBonuses(player, debug);
        TriggerWelcomeAddon(player, debug);
        GrantWelcomeQuest(player, debug);
        JoinStarterGuild(player, debug);

        if (debug)
            LOG_INFO("module.dc", "[DCFirstStart] Completed first login rewards for {}", player->GetName());
    }

} // namespace DCFirstStart

// =============================================================================
// Player Script
// =============================================================================

class DCFirstStart_PlayerScript : public PlayerScript
{
public:
    DCFirstStart_PlayerScript() : PlayerScript("DCFirstStart_PlayerScript",
    {
        PLAYERHOOK_ON_LEVEL_CHANGED, PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_LOGOUT
    }) { }

    void OnPlayerLogin(Player* player) override
    {
        if (!sConfigMgr->GetOption<bool>(
            DCFirstStart::Config::ENABLE, true))
            return;

        bool debug = sConfigMgr->GetOption<bool>(
            DCFirstStart::Config::DEBUG, false);

        // Check for first login using total played time (in-memory) first, so
        // the marker query only runs for genuinely brand-new characters
        // instead of on every login of every character.
        if (player->GetTotalPlayedTime() == 0 &&
            !DCFirstStart::HasFirstLoginMarker(player->GetGUID()))
        {
            if (debug)
                LOG_INFO("module.dc", "[DCFirstStart] First login detected for {}", player->GetName());

            DCFirstStart::GiveFirstLoginRewards(player);
            DCFirstStart::MarkFirstLoginComplete(player->GetGUID());
        }

        // Newcomer chat: (re)join on every login so the custom help channel
        // persists across sessions (custom channels are not auto-restored).
        DCFirstStart::JoinNewcomerChannel(player, debug);

        // Hand-off to the 80-130 continent. Safe on every login (guards on
        // quest status); this is what covers characters that were already past
        // the level when the feature shipped.
        DCFirstStart::GrantHyjalCall(player, debug);

        // Systems primer breadcrumb. Same rationale as the Hyjal call above: safe
        // on every login, and this is what covers characters that were already past
        // level 80 when the feature shipped.
        DCFirstStart::GrantSystemsPrimer(player, debug);

        // Class spell ranks. Same rationale again: ranks added later (levels 81-255)
        // reach characters that are already past their level at the next login.
        DCFirstStart::LearnSpells::CatchUpClassSpells(player, debug);

        // Announce module if enabled
        bool announce = sConfigMgr->GetOption<bool>(
            DCFirstStart::Config::ANNOUNCE, false);
        if (announce)
        {
            std::string msg = sConfigMgr->GetOption<std::string>(
                DCFirstStart::Config::ANNOUNCE_MESSAGE,
                "Welcome to |cff00ff00DarkChaos-255|r! Type |cfffff000/welcome|r to get started.");
            ChatHandler(player->GetSession()).SendSysMessage(msg);
        }

        // Player announce (faction-colored login message)
        bool playerAnnounce = sConfigMgr->GetOption<bool>(
            DCFirstStart::Config::PLAYER_ANNOUNCE, false);
        if (playerAnnounce)
        {
            std::ostringstream ss;
            if (player->GetTeamId() == TEAM_ALLIANCE)
            {
                ss << "|cffFFFFFF[|cff2897FF Alliance |cffFFFFFF]:|cff4CFF00 "
                   << player->GetName() << "|cffFFFFFF has come online.";
            }
            else
            {
                ss << "|cffFFFFFF[|cffFF0000 Horde |cffFFFFFF]:|cff4CFF00 "
                   << player->GetName() << "|cffFFFFFF has come online.";
            }
            ChatHandler(nullptr).SendGlobalSysMessage(ss.str().c_str());
        }
    }

    void OnPlayerLogout(Player* player) override
    {
        bool playerAnnounce = sConfigMgr->GetOption<bool>(
            DCFirstStart::Config::PLAYER_ANNOUNCE, false);
        if (playerAnnounce)
        {
            std::ostringstream ss;
            if (player->GetTeamId() == TEAM_ALLIANCE)
            {
                ss << "|cffFFFFFF[|cff2897FF Alliance |cffFFFFFF]|cff4CFF00 "
                   << player->GetName() << "|cffFFFFFF has left the game.";
            }
            else
            {
                ss << "|cffFFFFFF[|cffFF0000 Horde |cffFFFFFF]|cff4CFF00 "
                   << player->GetName() << "|cffFFFFFF has left the game.";
            }
            ChatHandler(nullptr).SendGlobalSysMessage(ss.str().c_str());
        }
    }

    void OnPlayerLevelChanged(Player* player, uint8 oldLevel) override
    {
        if (!sConfigMgr->GetOption<bool>(
            DCFirstStart::Config::ENABLE, true))
            return;

        bool debug = sConfigMgr->GetOption<bool>(
            DCFirstStart::Config::DEBUG, false);
        DCFirstStart::LearnSpells::GrantClassSpellsOnLevelUp(player, oldLevel, debug);

        uint32 mountLevel = sConfigMgr->GetOption<uint32>(
            DCFirstStart::Config::MOUNT_MIN_LEVEL, 10);
        if (oldLevel < mountLevel && player->GetLevel() >= mountLevel)
            DCFirstStart::GrantMount(player, debug);

        uint32 dualSpecLevel = sConfigMgr->GetOption<uint32>(
            DCFirstStart::Config::DUALSPEC_LEVEL, 10);
        if (oldLevel < dualSpecLevel && player->GetLevel() >= dualSpecLevel)
            DCFirstStart::GrantDualSpec(player, debug);

        uint32 hyjalCallLevel = sConfigMgr->GetOption<uint32>(
            DCFirstStart::Config::HYJAL_CALL_LEVEL, 78);
        if (oldLevel < hyjalCallLevel && player->GetLevel() >= hyjalCallLevel)
            DCFirstStart::GrantHyjalCall(player, debug);

        uint32 systemsPrimerLevel = sConfigMgr->GetOption<uint32>(
            DCFirstStart::Config::SYSTEMS_PRIMER_LEVEL, 80);
        if (oldLevel < systemsPrimerLevel && player->GetLevel() >= systemsPrimerLevel)
            DCFirstStart::GrantSystemsPrimer(player, debug);
    }
};

// =============================================================================
// Script Loader
// =============================================================================

void AddSC_dc_firststart()
{
    new DCFirstStart_PlayerScript();
}
