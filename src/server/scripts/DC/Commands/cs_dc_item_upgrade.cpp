/*
 * DarkChaos Item Upgrade System - Consolidated Commands
 *
 * This file consolidates all item upgrade related commands into a single command script.
 * Commands: .upgrade
 *
 * Subcommands:
 * - mech (stats, ilvl, reset, procs)
 * - token (add, remove, set, info)
 * - status, list, info
 * - adv (respec, guild)
 * - prog (testset, reload)
 * - season (info)
 *
 * Unified from:
 * - ItemUpgradeMechanicsCommands.cpp
 * - ItemUpgradeGMCommands.cpp
 * - ItemUpgradeAdvancedImpl.cpp
 *
 */

#include "ScriptMgr.h"
#include "Chat.h"
#include "DatabaseEnv.h"
#include "Player.h"
#include "Item.h"
#include "Config.h"
#include "ObjectMgr.h"
#include "SharedDefines.h"
#include "WorldSession.h"
#include "DC/ItemUpgrades/ItemUpgradeManager.h"
#include "DC/CrossSystem/CrossSystemUtilities.h"
#include "DC/ItemUpgrades/ItemUpgradeMechanics.h"
#include "DC/ItemUpgrades/ItemUpgradeProcScaling.h"
#include "DC/ItemUpgrades/ItemUpgradeAdvanced.h"
#include <sstream>
#include <iomanip>
#include <map>
#include <vector>
#include <cstdlib>
#include <cstring>

using namespace Acore::ChatCommands;
using namespace DarkChaos::ItemUpgrade;

namespace
{
    struct ClassTestGearSet
    {
        std::vector<uint32> itemIds;
        std::string description;
    };

    const std::map<uint8, ClassTestGearSet> kTestGearSets = {
        {CLASS_WARRIOR, {{48685, 48687, 48683, 48689, 48691, 50415, 50356}, "Warrior Tier 9.5 + Weapons"}},
        {CLASS_PALADIN, {{48627, 48625, 48623, 48621, 48629, 50415, 47661}, "Paladin Tier 9.5 + Weapons"}},
        {CLASS_HUNTER, {{48261, 48263, 48265, 48267, 48259, 50034, 47267}, "Hunter Tier 9.5 + Weapons"}},
        {CLASS_ROGUE, {{48221, 48223, 48225, 48227, 48229, 50276, 50415}, "Rogue Tier 9.5 + Weapons"}},
        {CLASS_PRIEST, {{48073, 48075, 48077, 48079, 48071, 50173, 50179}, "Priest Tier 9.5 + Weapons"}},
        {CLASS_DEATH_KNIGHT, {{48491, 48493, 48495, 48497, 48499, 50415}, "Death Knight Tier 9.5 + Weapon"}},
        {CLASS_SHAMAN, {{48313, 48315, 48317, 48319, 48321, 50428, 47666}, "Shaman Tier 9.5 + Weapons"}},
        {CLASS_MAGE, {{47751, 47753, 47755, 47757, 47749, 50173}, "Mage Tier 9.5 + Weapon"}},
        {CLASS_WARLOCK, {{47796, 47798, 47800, 47802, 47804, 50173}, "Warlock Tier 9.5 + Weapon"}},
        {CLASS_DRUID, {{48102, 48104, 48106, 48108, 48110, 50428, 47666}, "Druid Tier 9.5 + Weapons"}}
    };

    // Players see only their own currency and upgrade data; a GM (or the console) keeps the selected target.
    Player* GetUpgradeCommandTarget(ChatHandler* handler)
    {
        WorldSession* session = handler->GetSession();
        if (session && session->GetSecurity() < SEC_GAMEMASTER)
            return session->GetPlayer();

        return handler->getSelectedPlayerOrSelf();
    }

    Player* ResolveUpgradeCommandPlayer(ChatHandler* handler)
    {
        Player* player = GetUpgradeCommandTarget(handler);
        if (!player)
            handler->SendSysMessage("Select a player in-game or target one first.");

        return player;
    }

    char const* GetEquipmentSlotLabel(uint8 slot)
    {
        switch (slot)
        {
            case EQUIPMENT_SLOT_HEAD: return "Head";
            case EQUIPMENT_SLOT_NECK: return "Neck";
            case EQUIPMENT_SLOT_SHOULDERS: return "Shoulders";
            case EQUIPMENT_SLOT_BODY: return "Shirt";
            case EQUIPMENT_SLOT_CHEST: return "Chest";
            case EQUIPMENT_SLOT_WAIST: return "Waist";
            case EQUIPMENT_SLOT_LEGS: return "Legs";
            case EQUIPMENT_SLOT_FEET: return "Feet";
            case EQUIPMENT_SLOT_WRISTS: return "Wrists";
            case EQUIPMENT_SLOT_HANDS: return "Hands";
            case EQUIPMENT_SLOT_FINGER1: return "Finger1";
            case EQUIPMENT_SLOT_FINGER2: return "Finger2";
            case EQUIPMENT_SLOT_TRINKET1: return "Trinket1";
            case EQUIPMENT_SLOT_TRINKET2: return "Trinket2";
            case EQUIPMENT_SLOT_BACK: return "Back";
            case EQUIPMENT_SLOT_MAINHAND: return "MainHand";
            case EQUIPMENT_SLOT_OFFHAND: return "OffHand";
            case EQUIPMENT_SLOT_RANGED: return "Ranged";
            case EQUIPMENT_SLOT_TABARD: return "Tabard";
            default: return "Slot";
        }
    }

    uint8 ResolveItemTier(UpgradeManager* mgr, Item* item, ItemUpgradeState const* state = nullptr)
    {
        if (!mgr || !item)
            return TIER_INVALID;

        if (state && state->tier_id != TIER_INVALID)
            return state->tier_id;

        return mgr->GetItemTier(item->GetEntry());
    }

    uint8 ResolveTierMaxLevel(UpgradeManager* mgr, uint8 tier)
    {
        if (!mgr || tier == TIER_INVALID)
            return 0;

        return mgr->GetTierMaxLevel(tier);
    }

    std::string BuildEquippedUpgradeSummary(Item* item, UpgradeManager* mgr,
                                            uint8 slot)
    {
        ItemTemplate const* proto = item ? item->GetTemplate() : nullptr;
        std::string itemName = proto ? std::string(proto->Name1)
                                     : ("Item " + std::to_string(item ? item->GetEntry() : 0));
        uint16 baseItemLevel = proto ? proto->ItemLevel : 0;

        ItemUpgradeState const* state = (mgr && item)
            ? mgr->GetItemUpgradeState(item->GetGUID().GetCounter())
            : nullptr;
        uint8 tier = ResolveItemTier(mgr, item, state);
        uint8 upgradeLevel = state ? state->upgrade_level : 0;
        uint8 maxLevel = ResolveTierMaxLevel(mgr, tier);
        uint16 upgradedItemLevel = (mgr && item)
            ? mgr->GetUpgradedItemLevel(item->GetGUID().GetCounter(), baseItemLevel)
            : baseItemLevel;

        std::ostringstream oss;
        oss << "  [" << GetEquipmentSlotLabel(slot) << "] " << itemName
            << " - Tier " << static_cast<uint32>(tier)
            << ", Upgrade " << static_cast<uint32>(upgradeLevel);

        if (maxLevel > 0)
            oss << "/" << static_cast<uint32>(maxLevel);

        oss << ", iLvL " << baseItemLevel;
        if (upgradedItemLevel != baseItemLevel)
            oss << " -> " << upgradedItemLevel;

        if (mgr && maxLevel > 0 && upgradeLevel < maxLevel)
        {
            uint8 nextLevel = upgradeLevel + 1;
            oss << ", Next: " << mgr->GetUpgradeCost(tier, nextLevel)
                << " tokens / " << mgr->GetEssenceCost(tier, nextLevel)
                << " essence";
        }
        else if (maxLevel > 0 && upgradeLevel >= maxLevel)
        {
            oss << ", Maxed";
        }

        return oss.str();
    }

    Item* FindEquippedItemByEntry(Player* player, uint32 itemId, uint8& outSlot)
    {
        outSlot = EQUIPMENT_SLOT_END;

        if (!player)
            return nullptr;

        for (uint8 slot = EQUIPMENT_SLOT_START; slot < EQUIPMENT_SLOT_END; ++slot)
        {
            Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
            if (!item)
                continue;

            uint32 equippedEntry = item->GetEntry();
            if (equippedEntry != itemId)
                continue;

            outSlot = slot;
            return item;
        }

        return nullptr;
    }
}

class ItemUpgradeCommands : public CommandScript
{
public:
    ItemUpgradeCommands() : CommandScript("dc_item_upgrade_commands") { }

    ChatCommandTable GetCommands() const override
    {
        // Mechanics Subcommands
        static ChatCommandTable mechCommandTable =
        {
            { "stats",      HandleMechStatsCommand,     SEC_ADMINISTRATOR, Console::No },
            { "ilvl",       HandleMechILvLCommand,      SEC_ADMINISTRATOR, Console::No },
            { "reset",      HandleMechResetCommand,     SEC_ADMINISTRATOR, Console::No },
            { "procs",      HandleMechProcsCommand,     SEC_PLAYER,        Console::No }
        };

        // Token Subcommands
        static ChatCommandTable tokenCommandTable =
        {
            { "add",        HandleTokenAddCommand,      SEC_GAMEMASTER,    Console::Yes },
            { "remove",     HandleTokenRemoveCommand,   SEC_GAMEMASTER,    Console::Yes },
            { "set",        HandleTokenSetCommand,      SEC_GAMEMASTER,    Console::Yes },
            { "info",       HandleTokenInfoCommand,     SEC_GAMEMASTER,    Console::Yes }
        };

        // Advanced Subcommands
        static ChatCommandTable advCommandTable =
        {
            { "respec",       HandleAdvRespecCommand,      SEC_PLAYER, Console::No },
            { "guild",        HandleAdvGuildStatsCommand,   SEC_PLAYER, Console::No }
        };

        // Progression Subcommands
        static ChatCommandTable progCommandTable =
        {
            { "testset",    HandleProgTestSetCommand,       SEC_GAMEMASTER, Console::No },
            { "reload",     HandleProgReloadCommand,        SEC_GAMEMASTER, Console::No }
        };

        // Seasonal Subcommands
        static ChatCommandTable seasonCommandTable =
        {
            { "info",       HandleSeasonInfoCommand,        SEC_PLAYER,        Console::No }
        };

        // Main .upgrade Table
        static ChatCommandTable upgradeCommandTable =
        {
            { "mech",       mechCommandTable },
            { "token",      tokenCommandTable },
            { "status",     HandleUpgradeStatusCommand, SEC_PLAYER, Console::Yes },
            { "list",       HandleUpgradeListCommand,   SEC_PLAYER, Console::Yes },
            { "info",       HandleUpgradeInfoCommand,   SEC_PLAYER, Console::Yes },
            { "adv",        advCommandTable },
            { "prog",       progCommandTable },
            { "season",     seasonCommandTable }
        };

        static ChatCommandTable commandTable =
        {
            { "upgrade",    upgradeCommandTable }
        };

        return commandTable;
    }

    // =================================================================
    // Mechanics Handlers
    // =================================================================

    static bool HandleMechStatsCommand(ChatHandler* handler, char const* args)
    {
        uint8 tier, level;

        if (sscanf(args, "%hhu %hhu", &tier, &level) != 2)
        {
            handler->PSendSysMessage("|cffff0000Usage: .upgrade mech stats <tier 1-5> <level 0-15>|r");
            return false;
        }

        if (tier < 1 || tier > 5)
        {
            handler->PSendSysMessage("|cffff0000Tier must be 1-5|r");
            return false;
        }

        if (level > 15)
        {
            handler->PSendSysMessage("|cffff0000Level must be 0-15|r");
            return false;
        }

        std::string tier_names[] = { "", "Common", "Uncommon", "Rare", "Epic", "Legendary" };
        DarkChaos::ItemUpgrade::UpgradeManager* mgr = DarkChaos::ItemUpgrade::GetUpgradeManager();
        uint8 max_level = ResolveTierMaxLevel(mgr, tier);
        if (max_level == 0)
            max_level = 15;

        float final_mult = StatScalingCalculator::GetFinalMultiplier(level, tier);

        std::ostringstream oss;
        oss << "|cffffd700===== Stat Scaling: " << tier_names[tier] << " Level " << (int)level << " =====|r\n";
        oss << std::fixed << std::setprecision(3);
        oss << "|cff00ff00Max Level:|r " << static_cast<int>(max_level) << "\n";
        oss << "|cff00ff00Final Multiplier:|r " << final_mult << "x ("
            << ((final_mult - 1.0f) * 100.0f) << "% bonus)\n";

        handler->PSendSysMessage("{}", oss.str());
        return true;
    }

    static bool HandleMechILvLCommand(ChatHandler* handler, char const* args)
    {
        uint8 tier = 0;
        uint8 level = 0;
        uint16 base_ilvl = 0;   // optional

        if (sscanf(args, "%hhu %hhu %hu", &tier, &level, &base_ilvl) < 2)
        {
            handler->PSendSysMessage("|cffff0000Usage: .upgrade mech ilvl <tier 1-5> <level 0-15> [base_ilvl]|r");
            return false;
        }

        if (tier < 1 || tier > 5)
        {
            handler->PSendSysMessage("|cffff0000Tier must be 1-5|r");
            return false;
        }

        if (level > 15)
        {
            handler->PSendSysMessage("|cffff0000Level must be 0-15|r");
            return false;
        }

        if (base_ilvl == 0)
            base_ilvl = 385; // Default test ilvl

        std::string tier_names[] = { "", "Common", "Uncommon", "Rare", "Epic", "Legendary" };

        uint16 bonus = ItemLevelCalculator::GetItemLevelBonus(level, tier);
        uint16 upgraded_ilvl = ItemLevelCalculator::GetUpgradedItemLevel(base_ilvl, level, tier);

        std::ostringstream oss;
        oss << "|cffffd700===== Item Level Calculation: " << tier_names[tier] << " Level " << (int)level << " =====|r\n";
        oss << "|cff00ff00Base Item Level:|r " << base_ilvl << "\n";
        oss << "|cff00ff00iLvL Bonus:|r " << (int)bonus << "\n";
        oss << "|cff00ff00Upgraded Item Level:|r " << upgraded_ilvl << "\n";

        handler->PSendSysMessage("{}", oss.str());
        return true;
    }

    static bool HandleMechResetCommand(ChatHandler* handler, char const* args)
    {
        Player* target = nullptr;

        if (*args)
        {
            char nameBuf[100] = {};
            if (sscanf(args, "%99s", nameBuf) != 1)
            {
                handler->PSendSysMessage("|cffff0000Usage: .upgrade mech reset <name>|r");
                return false;
            }

            std::string player_name = nameBuf;
            target = ObjectAccessor::FindPlayerByName(player_name);
        }
        else
        {
            target = handler->getSelectedPlayer();
        }

        if (!target)
        {
            handler->PSendSysMessage("|cffff0000Player not found|r");
            return false;
        }

        uint32 player_guid = target->GetGUID().GetCounter();

        // Count items to reset
        std::string sql = Acore::StringFormat(
            "SELECT COUNT(*) FROM {} WHERE player_guid = {}", ITEM_UPGRADES_TABLE, player_guid);

        QueryResult result = CharacterDatabase.Query(sql.c_str());

        uint32 count = 0;
        if (result)
            count = result->Fetch()[0].Get<uint32>();

        if (count == 0)
        {
            handler->PSendSysMessage("|cffff0000{} has no upgraded items|r", target->GetName().c_str());
            return false;
        }

        std::string deleteSql = Acore::StringFormat("DELETE FROM {} WHERE player_guid = {}", ITEM_UPGRADES_TABLE, player_guid);
        CharacterDatabase.Execute(deleteSql.c_str());

        handler->PSendSysMessage("|cff00ff00Successfully reset {} items for {}|r",
            count, target->GetName().c_str());

        return true;
    }

    static bool HandleMechProcsCommand(ChatHandler* handler, char const* /*args*/)
    {
        Player* player = handler->GetSession()->GetPlayer();
        if (!player)
            return false;

        std::string info = GetPlayerProcScalingInfo(player);
        handler->SendSysMessage(info.c_str());
        return true;
    }

    // =================================================================
    // Token Handlers
    // =================================================================

    static bool HandleTokenAddCommand(ChatHandler* handler, char const* args)
    {
        if (!args || !*args)
        {
            handler->SendSysMessage("Usage: .upgrade token add <player_name> <amount> [upgrade_token|artifact_essence]");
            return false;
        }

        char* playerName = strtok((char*)args, " ");
        char* amountStr = strtok(nullptr, " ");
        char* tokenType = strtok(nullptr, " ");

        if (!playerName || !amountStr)
        {
            handler->SendSysMessage("Usage: .upgrade token add <player_name> <amount> [upgrade_token|artifact_essence]");
            return false;
        }

        uint32 amount = 0;
        if (!Acore::StringTo<uint32>(amountStr, amount) || amount == 0)
        {
            handler->SendSysMessage("Invalid amount.");
            return false;
        }

        // Determine token type (default: upgrade_token)
        uint8 currency = 1;  // 1 = upgrade_token, 2 = artifact_essence
        if (tokenType && std::string(tokenType) == "artifact_essence")
            currency = 2;

        // Get player (by name or GUID)
        Player* target = ObjectAccessor::FindPlayerByName(playerName);
        if (!target)
        {
            handler->SendSysMessage("Player not found.");
            return false;
        }

        // Award currency using centralized utility
        uint32 targetGuid = target->GetGUID().GetCounter();
        if (DarkChaos::CrossSystem::CurrencyUtils::AddCurrencyAndSync(
            targetGuid, (DarkChaos::ItemUpgrade::CurrencyType)currency, amount, 1, target, true))
        {
            handler->PSendSysMessage("Added {} {} to player {}", amount,
                currency == 1 ? "Upgrade Tokens" : "Artifact Essence", target->GetName().c_str());

            // Send notification to player
            ChatHandler playerHandler(target->GetSession());
            playerHandler.PSendSysMessage("|cff00ff00You received {} {} from GM.|r", amount,
                currency == 1 ? "Upgrade Tokens" : "Artifact Essence");
        }
        else
            handler->SendSysMessage("Error: Upgrade Manager not initialized.");

        return true;
    }

    static bool HandleTokenRemoveCommand(ChatHandler* handler, char const* args)
    {
        if (!args || !*args)
        {
            handler->SendSysMessage("Usage: .upgrade token remove <player_name> <amount> [upgrade_token|artifact_essence]");
            return false;
        }

        char* playerName = strtok((char*)args, " ");
        char* amountStr = strtok(nullptr, " ");
        char* tokenType = strtok(nullptr, " ");

        if (!playerName || !amountStr)
        {
            handler->SendSysMessage("Usage: .upgrade token remove <player_name> <amount> [upgrade_token|artifact_essence]");
            return false;
        }

        uint32 amount = 0;
        if (!Acore::StringTo<uint32>(amountStr, amount) || amount == 0)
        {
            handler->SendSysMessage("Invalid amount.");
            return false;
        }

        uint8 currency = 1;
        if (tokenType && std::string(tokenType) == "artifact_essence")
            currency = 2;

        Player* target = ObjectAccessor::FindPlayerByName(playerName);
        if (!target)
        {
            handler->SendSysMessage("Player not found.");
            return false;
        }

        uint32 targetGuid = target->GetGUID().GetCounter();
        if (DarkChaos::CrossSystem::CurrencyUtils::RemoveCurrencyAndSync(
            targetGuid, (DarkChaos::ItemUpgrade::CurrencyType)currency, amount, 1, target, true))
        {
            handler->PSendSysMessage("Removed {} {} from player {}", amount,
                currency == 1 ? "Upgrade Tokens" : "Artifact Essence", target->GetName().c_str());
            ChatHandler targetHandler(target->GetSession());
            targetHandler.PSendSysMessage("|cffff0000{} {} was removed by GM.|r", amount,
                currency == 1 ? "Upgrade Tokens" : "Artifact Essence");
        }
        else
        {
            handler->SendSysMessage("Player does not have enough tokens.");
        }

        return true;
    }

    static bool HandleTokenSetCommand(ChatHandler* handler, char const* args)
    {
        if (!args || !*args)
        {
            handler->SendSysMessage("Usage: .upgrade token set <player_name> <amount> [upgrade_token|artifact_essence]");
            return false;
        }

        char* playerName = strtok((char*)args, " ");
        char* amountStr = strtok(nullptr, " ");
        char* tokenType = strtok(nullptr, " ");

        if (!playerName || !amountStr)
        {
            handler->SendSysMessage("Usage: .upgrade token set <player_name> <amount> [upgrade_token|artifact_essence]");
            return false;
        }

        uint32 amount = 0;
        if (!Acore::StringTo<uint32>(amountStr, amount))
        {
            handler->SendSysMessage("Invalid amount.");
            return false;
        }

        uint8 currency = 1;
        if (tokenType && std::string(tokenType) == "artifact_essence")
            currency = 2;

        Player* target = ObjectAccessor::FindPlayerByName(playerName);
        if (!target)
        {
            handler->SendSysMessage("Player not found.");
            return false;
        }

        // Query current amount, then adjust using centralized utilities
        DarkChaos::ItemUpgrade::UpgradeManager* mgr = DarkChaos::ItemUpgrade::GetUpgradeManager();
        if (mgr)
        {
            uint32 targetGuid = target->GetGUID().GetCounter();
            uint32 current = mgr->GetCurrency(targetGuid, (DarkChaos::ItemUpgrade::CurrencyType)currency);

            bool success = true;
            if (amount > current)
                success = DarkChaos::CrossSystem::CurrencyUtils::AddCurrencyAndSync(
                    targetGuid, (DarkChaos::ItemUpgrade::CurrencyType)currency, amount - current, 1, target, true);
            else if (amount < current)
                success = DarkChaos::CrossSystem::CurrencyUtils::RemoveCurrencyAndSync(
                    targetGuid, (DarkChaos::ItemUpgrade::CurrencyType)currency, current - amount, 1, target, true);

            if (!success)
            {
                handler->SendSysMessage("Failed to set currency.");
                return true;
            }

            handler->PSendSysMessage("Set {} to {} for player {}",
                currency == 1 ? "Upgrade Tokens" : "Artifact Essence", amount, target->GetName().c_str());
        }
        else
            handler->SendSysMessage("Error: Upgrade Manager not initialized.");

        return true;
    }

    static bool HandleTokenInfoCommand(ChatHandler* handler, char const* args)
    {
        Player* player = nullptr;

        if (args && *args)
        {
            player = ObjectAccessor::FindPlayerByName(args);
            if (!player)
            {
                handler->SendSysMessage("Player not found.");
                return false;
            }
        }
        else
        {
            player = handler->GetSession() ? handler->GetSession()->GetPlayer() : nullptr;
            if (!player)
            {
                handler->SendSysMessage("No player specified and not in-game.");
                return false;
            }
        }

        DarkChaos::ItemUpgrade::UpgradeManager* mgr = DarkChaos::ItemUpgrade::GetUpgradeManager();
        if (!mgr)
        {
            handler->SendSysMessage("Error: Upgrade Manager not initialized.");
            return true;
        }

        uint32 tokens = mgr->GetCurrency(player->GetGUID().GetCounter(), DarkChaos::ItemUpgrade::CURRENCY_UPGRADE_TOKEN);
        uint32 essence = mgr->GetCurrency(player->GetGUID().GetCounter(), DarkChaos::ItemUpgrade::CURRENCY_ARTIFACT_ESSENCE);

        handler->SendSysMessage(("=== Token Info for " + player->GetName() + " ===").c_str());
        handler->PSendSysMessage("Upgrade Tokens: {}", tokens);
        handler->PSendSysMessage("Artifact Essence: {}", essence);

        return true;
    }

    // =================================================================
    // General Upgrade Handlers
    // =================================================================

    static bool HandleUpgradeStatusCommand(ChatHandler* handler, char const* /*args*/)
    {
        Player* player = ResolveUpgradeCommandPlayer(handler);
        if (!player)
        {
            return true;
        }

        DarkChaos::ItemUpgrade::UpgradeManager* mgr = DarkChaos::ItemUpgrade::GetUpgradeManager();
        if (!mgr)
        {
            handler->SendSysMessage("Error: Upgrade Manager not initialized.");
            return true;
        }

        uint32 playerGuid = player->GetGUID().GetCounter();
        uint32 season = DarkChaos::ItemUpgrade::GetCurrentSeasonId();
        uint32 tokens = mgr->GetCurrency(playerGuid, DarkChaos::ItemUpgrade::CURRENCY_UPGRADE_TOKEN, season);
        uint32 essence = mgr->GetCurrency(playerGuid, DarkChaos::ItemUpgrade::CURRENCY_ARTIFACT_ESSENCE, season);
        uint8 highestTier = mgr->GetPlayerHighestTier(playerGuid);

        handler->SendSysMessage(("=== Upgrade Status for " + player->GetName() + " ===").c_str());
        handler->PSendSysMessage("Season: {}", season);
        handler->PSendSysMessage("Upgrade Tokens: {}", tokens);
        handler->PSendSysMessage("Artifact Essence: {}", essence);
        handler->PSendSysMessage("Highest tier reached: {}", highestTier);
        handler->SendSysMessage("Equipped Items:");

        uint32 equippedCount = 0;
        uint32 upgradedCount = 0;
        uint32 upgradeableCount = 0;
        for (uint8 slot = EQUIPMENT_SLOT_START; slot < EQUIPMENT_SLOT_END; ++slot)
        {
            Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
            if (!item)
                continue;

            ItemUpgradeState const* state = mgr->GetItemUpgradeState(item->GetGUID().GetCounter());
            uint8 tier = ResolveItemTier(mgr, item, state);
            uint8 maxLevel = ResolveTierMaxLevel(mgr, tier);
            uint8 upgradeLevel = state ? state->upgrade_level : 0;

            if (upgradeLevel > 0)
                upgradedCount++;
            if (maxLevel > 0 && upgradeLevel < maxLevel)
                upgradeableCount++;

            handler->SendSysMessage(BuildEquippedUpgradeSummary(item, mgr, slot).c_str());
            equippedCount++;
        }

        handler->PSendSysMessage("Equipped items tracked: {}", equippedCount);
        handler->PSendSysMessage("Items with upgrades applied: {}", upgradedCount);
        handler->PSendSysMessage("Items with a next upgrade available: {}", upgradeableCount);
        return true;
    }

    static bool HandleUpgradeListCommand(ChatHandler* handler, char const* /*args*/)
    {
        Player* player = ResolveUpgradeCommandPlayer(handler);
        if (!player)
        {
            return true;
        }

        DarkChaos::ItemUpgrade::UpgradeManager* mgr = DarkChaos::ItemUpgrade::GetUpgradeManager();
        if (!mgr)
        {
            handler->SendSysMessage("Error: Upgrade Manager not initialized.");
            return true;
        }

        handler->PSendSysMessage("=== Available Upgrades ===");

        uint32 upgradeCount = 0;
        for (uint8 slot = EQUIPMENT_SLOT_START; slot < EQUIPMENT_SLOT_END; ++slot)
        {
            Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
            if (!item)
                continue;

            ItemUpgradeState const* state = mgr->GetItemUpgradeState(item->GetGUID().GetCounter());
            uint8 tier = ResolveItemTier(mgr, item, state);
            uint8 maxLevel = ResolveTierMaxLevel(mgr, tier);
            uint8 upgradeLevel = state ? state->upgrade_level : 0;
            if (maxLevel == 0 || upgradeLevel >= maxLevel)
                continue;

            handler->SendSysMessage(BuildEquippedUpgradeSummary(item, mgr, slot).c_str());
            upgradeCount++;
        }

        if (upgradeCount == 0)
            handler->SendSysMessage("All equipped items are already at their current upgrade cap.");
        else
            handler->PSendSysMessage("Total upgradeable items: {}", upgradeCount);

        return true;
    }

    static bool HandleUpgradeInfoCommand(ChatHandler* handler, char const* args)
    {
        if (!args || !*args)
        {
            handler->SendSysMessage("Usage: .upgrade info <item_id>");
            return false;
        }

        uint32 itemId = 0;
        if (!Acore::StringTo<uint32>(args, itemId))
        {
            handler->SendSysMessage("Invalid item ID.");
            return false;
        }

        ItemTemplate const* itemTemplate = sObjectMgr->GetItemTemplate(itemId);
        if (!itemTemplate)
        {
            handler->SendSysMessage("Item not found.");
            return false;
        }

        DarkChaos::ItemUpgrade::UpgradeManager* mgr = DarkChaos::ItemUpgrade::GetUpgradeManager();
        if (!mgr)
        {
            handler->SendSysMessage("Error: Upgrade Manager not initialized.");
            return true;
        }

        uint8 tier = mgr->GetItemTier(itemId);
        uint8 maxLevel = ResolveTierMaxLevel(mgr, tier);
        uint32 firstUpgradeTokens = maxLevel > 0 ? mgr->GetUpgradeCost(tier, 1) : 0;
        uint32 firstUpgradeEssence = maxLevel > 0 ? mgr->GetEssenceCost(tier, 1) : 0;

        handler->PSendSysMessage("=== Item Info ===");
        handler->SendSysMessage(("Item: " + std::string(itemTemplate->Name1)).c_str());
        handler->PSendSysMessage("Item Entry: {}", itemId);
        handler->PSendSysMessage("Item Level: {}", itemTemplate->ItemLevel);
        handler->PSendSysMessage("Upgrade Tier: {}", tier);
        handler->PSendSysMessage("Max Upgrade Level: {}", maxLevel);
        handler->PSendSysMessage("First Upgrade Cost: {} tokens / {} essence",
            firstUpgradeTokens, firstUpgradeEssence);

        uint8 equippedSlot = EQUIPMENT_SLOT_END;
        Player* player = GetUpgradeCommandTarget(handler);
        Item* equippedItem = FindEquippedItemByEntry(player, itemId, equippedSlot);
        if (!equippedItem)
        {
            if (player)
                handler->SendSysMessage("No equipped instance of this item was found on the target player.");

            return true;
        }

        ItemUpgradeState const* state = mgr->GetItemUpgradeState(equippedItem->GetGUID().GetCounter());
        uint8 currentLevel = state ? state->upgrade_level : 0;
        uint16 upgradedItemLevel = mgr->GetUpgradedItemLevel(equippedItem->GetGUID().GetCounter(), itemTemplate->ItemLevel);

        handler->PSendSysMessage("Equipped Slot: {}", GetEquipmentSlotLabel(equippedSlot));
        handler->PSendSysMessage("Current Upgrade Level: {} / {}", currentLevel, maxLevel);
        handler->PSendSysMessage("Current Effective iLvL: {}", upgradedItemLevel);
        handler->PSendSysMessage("Total Invested: {} tokens / {} essence",
            state ? state->tokens_invested : 0,
            state ? state->essence_invested : 0);

        if (maxLevel > 0 && currentLevel < maxLevel)
        {
            uint8 nextLevel = currentLevel + 1;
            handler->PSendSysMessage("Next Upgrade Cost: {} tokens / {} essence",
                mgr->GetUpgradeCost(tier, nextLevel),
                mgr->GetEssenceCost(tier, nextLevel));
        }
        else if (maxLevel > 0)
        {
            handler->SendSysMessage("This equipped item is already at its current upgrade cap.");
        }

        return true;
    }

    // =================================================================
    // Advanced Handlers
    // =================================================================

    static bool HandleAdvRespecCommand(ChatHandler* handler, char const* args)
    {
        Player* player = handler->GetSession()->GetPlayer();
        if (!player)
            return false;

        auto respecMgr = GetRespecManager();
        if (!respecMgr)
        {
             handler->SendSysMessage("Respec Manager not available.");
             return true;
        }

        if (!*args)
        {
            // Show respec info
            uint32 cooldown = respecMgr->GetRespecCooldown(player->GetGUID().GetCounter());
            uint32 count_today = respecMgr->GetRespecCountToday(player->GetGUID().GetCounter());

            handler->PSendSysMessage("|cffffd700===== Respec Information =====|r");
            handler->PSendSysMessage("|cff00ff00Respecs Today:|r {} / {}",
                count_today, respecMgr->GetConfig().daily_respec_limit);

            if (cooldown > 0)
            {
                uint32 minutes = cooldown / 60;
                handler->PSendSysMessage("|cffff0000Cooldown remaining:|r {} minutes", minutes);
            }
            else
            {
                handler->PSendSysMessage("|cff00ff00Respec is available.|r");
            }

            handler->PSendSysMessage("Use: .upgrade adv respec <item|all> [confirm]");
            return true;
        }

        char* subCmd = strtok((char*)args, " ");
        if (!subCmd) return false;

        std::string subCommand = subCmd;

        if (subCommand == "all")
        {
             if (!respecMgr->GetConfig().allow_full_respec)
             {
                 handler->SendSysMessage("Full respec is disabled.");
                 return true;
             }

             char* confirm = strtok(nullptr, " ");
             if (!confirm || std::string(confirm) != "confirm")
             {
                  uint32 tokens = 0;
                  uint32 essence = 0;
                  respecMgr->CalculateRespecCost(player->GetGUID().GetCounter(), true, tokens, essence);
                  handler->PSendSysMessage("WARNING: About to reset ALL item upgrades.");
                  handler->PSendSysMessage("Cost: {} Tokens, {} Essence.", tokens, essence);
                  handler->PSendSysMessage("Refund: {}% of invested resources.", respecMgr->GetConfig().refund_percent);
                  handler->PSendSysMessage("Type '.upgrade adv respec all confirm' to proceed.");
                  return true;
             }

             if (respecMgr->RespecAll(player->GetGUID().GetCounter()))
                 handler->SendSysMessage("Successfully adjusted all upgrades.");
             else
                 handler->SendSysMessage("Respec failed (cooldown or cost).");
        }
        else if (subCommand == "item")
        {
            // Respec item in main hand (simplified for command)
            // Ideally would take a bag/slot arg or link
            handler->SendSysMessage("Item respec via command not fully implemented yet. Use 'all'.");
        }

        return true;
    }

    static bool HandleAdvGuildStatsCommand(ChatHandler* handler, char const* /*args*/)
    {
        Player* player = handler->GetSession()->GetPlayer();
        if (!player || !player->GetGuildId())
        {
            handler->SendSysMessage("You must be in a guild.");
            return true;
        }

        auto guildMgr = GetGuildProgressionManager();
        if (!guildMgr) return false;

        GuildUpgradeStats stats = guildMgr->GetGuildStats(player->GetGuildId());

        handler->PSendSysMessage("|cffffd700===== Guild Upgrade Stats: {} =====|r", stats.guild_name.c_str());
        handler->PSendSysMessage("Tier: {}", guildMgr->GetGuildTier(player->GetGuildId()));
        handler->PSendSysMessage("Members with upgrades: {} / {}", stats.members_with_upgrades, stats.total_members);
        handler->PSendSysMessage("Total Items Upgraded: {}", stats.total_items_upgraded);
        handler->PSendSysMessage("Total Essence Invested: {}", stats.total_essence_invested);

        return true;
    }

    // =================================================================
    // Progression Handlers
    // =================================================================

    static bool HandleProgTestSetCommand(ChatHandler* handler, char const* /*args*/)
    {
        Player* player = handler->GetSession() ? handler->GetSession()->GetPlayer() : nullptr;
        if (!player)
            return false;

        uint8 playerClass = player->getClass();
        auto it = kTestGearSets.find(playerClass);
        if (it == kTestGearSets.end())
        {
            handler->PSendSysMessage("No test gear set configured for your class.");
            return false;
        }

        ClassTestGearSet const& gearSet = it->second;
        uint32 itemsAdded = 0;

        for (uint32 itemId : gearSet.itemIds)
        {
            ItemPosCountVec dest;
            InventoryResult msg = player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, itemId, 1);
            if (msg == EQUIP_ERR_OK)
            {
                if (Item* item = player->StoreNewItem(dest, itemId, true))
                {
                    player->SendNewItem(item, 1, true, false);
                    itemsAdded++;
                }
            }
        }

        uint32 essenceId = DarkChaos::ItemUpgrade::GetArtifactEssenceItemId();
        uint32 tokenId = DarkChaos::ItemUpgrade::GetUpgradeTokenItemId();
        uint32 essenceAmount = sConfigMgr->GetOption<uint32>("ItemUpgrade.Test.EssenceGrant", 5000);
        uint32 tokenAmount = sConfigMgr->GetOption<uint32>("ItemUpgrade.Test.TokensGrant", 2500);

        ItemPosCountVec essenceDest;
        if (player->CanStoreNewItem(NULL_BAG, NULL_SLOT, essenceDest, essenceId, essenceAmount) == EQUIP_ERR_OK)
        {
            if (Item* essence = player->StoreNewItem(essenceDest, essenceId, true))
                player->SendNewItem(essence, essenceAmount, true, false);
        }

        ItemPosCountVec tokenDest;
        if (player->CanStoreNewItem(NULL_BAG, NULL_SLOT, tokenDest, tokenId, tokenAmount) == EQUIP_ERR_OK)
        {
            if (Item* tokens = player->StoreNewItem(tokenDest, tokenId, true))
                player->SendNewItem(tokens, tokenAmount, true, false);
        }

        handler->PSendSysMessage("|cffffd700===== Test Set Granted =====|r");
        handler->PSendSysMessage("|cff00ff00Class:|r {}", player->GetName().c_str());
        handler->PSendSysMessage("|cff00ff00Gear Set:|r {}", gearSet.description.c_str());
        handler->PSendSysMessage("|cff00ff00Items Added:|r {}", itemsAdded);
        handler->PSendSysMessage("|cff00ff00Upgrade Essence:|r {}", essenceAmount);
        handler->PSendSysMessage("|cff00ff00Upgrade Tokens:|r {}", tokenAmount);
        handler->PSendSysMessage("|cff00ffffYou can now test the upgrade system!|r");

        return true;
    }

    static bool HandleProgReloadCommand(ChatHandler* handler, char const* /*args*/)
    {
        UpgradeManager* mgr = GetUpgradeManager();
        if (!mgr)
        {
            handler->PSendSysMessage("UpgradeManager not available.");
            return false;
        }

        uint32 season = GetCurrentSeasonId();
        mgr->LoadUpgradeData(season);
        handler->PSendSysMessage("Item upgrade tier data reloaded for season {}.", season);
        return true;
    }

    // =================================================================
    // Seasonal Handlers
    // =================================================================

    static bool HandleSeasonInfoCommand(ChatHandler* handler, char const* /*args*/)
    {
         // Get current season
        QueryResult result = WorldDatabase.Query(
            "SELECT season_id, season_name, start_timestamp FROM dc_seasons WHERE is_active = 1");

        if (!result)
        {
            handler->PSendSysMessage("No active season found.");
            return false;
        }

        Field* fields = result->Fetch();
        uint32 season_id = fields[0].Get<uint32>();
        std::string season_name = fields[1].Get<std::string>();
        uint64 start_time = fields[2].Get<uint64>();

        time_t now = time(nullptr);
        uint64 season_duration = now - start_time;
        uint32 days = season_duration / 86400;

        handler->PSendSysMessage("|cffffd700===== Season Information =====|r");
        handler->PSendSysMessage("|cff00ff00Current Season:|r {} (ID: {})", season_name.c_str(), season_id);
        handler->PSendSysMessage("|cff00ff00Season Duration:|r {} days", days);

        return true;
    }
};

void AddSC_dc_item_upgrade_commandscript()
{
    new ItemUpgradeCommands();
}
