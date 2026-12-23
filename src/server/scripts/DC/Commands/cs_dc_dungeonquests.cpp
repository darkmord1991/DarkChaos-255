/*
 * AzerothCore Command Script: .dcquests (dc_dungeonquests_commandscript)
 *
 * Purpose / Feature Overview:
 * - Provides admin debugging and management commands for DC Dungeon Quest System
 * - Allows admins to test, verify, and manage quest rewards, tokens, and achievements
 * - Supports player assistance features (quest list, status checking)
 *
 * Command names:
 * - .dcquests help                    - Show all available subcommands
 * - .dcquests list [type]             - List quests (type: daily, weekly, dungeon, all)
 * - .dcquests info <quest_id>         - Show quest details
 * - .dcquests give-token <player> <token_id> [count]  - Give tokens to player
 * - .dcquests reward <player> <quest_id>  - Test reward system
 * - .dcquests progress <player> [quest_id] - Check quest progress
 * - .dcquests reset <player> [quest_id]    - Reset quest for player
 * - .dcquests debug [on|off]          - Toggle debug mode
 * - .dcquests achievement <player> <ach_id> - Award achievement
 * - .dcquests title <player> <title_id>    - Award title
 *
 * Script names and integration:
 * - Class: dc_dungeonquests_commandscript (CommandScript)
 * - Registration: AddSC_dc_dungeonquests_commandscript() (call in Commands/cs_script_loader.cpp)
 * - DB: No ScriptName needed; CommandScripts are loaded globally via the loader.
 *
 * Notes:
 * - All commands require admin access (SEC_ADMINISTRATOR or SEC_GAMEMASTER)
 * - Debug mode logs all quest events to console
 * - Token IDs: 700001-700005 (Explorer, Specialist, Legendary, Challenge, SpeedRunner)
 * - Quest ID ranges: 700101-700104 (daily), 700201-700204 (weekly), 700701+ (dungeons)
 * - Achievement ID ranges: 700001-700403 (various achievements)
 * - Title ID ranges: 1000-1102 (various titles)
 */

#include "ScriptMgr.h"
#include "Chat.h"
#include "CommandScript.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "WorldDatabase.h"
#include "CharacterDatabase.h"
#include "Creature.h"
#include "StringConvert.h"
#include "DC/DungeonQuests/DungeonQuestConstants.h"
#include "DC/DungeonQuests/DungeonQuestHelpers.h"
#include <string>
#include <sstream>

using namespace Acore::ChatCommands;

namespace DC_DungeonQuests
{
    // Debug flag for logging
    static bool DEBUG_MODE = false;

    // Token definitions
    enum TokenType
    {
        TOKEN_EXPLORER = 700001,
        TOKEN_SPECIALIST = 700002,
        TOKEN_LEGENDARY = 700003,
        TOKEN_CHALLENGE = 700004,
        TOKEN_SPEEDRUNNER = 700005
    };

    // Quest type ranges
    inline void DebugLog(std::string const& msg)
    {
        if (DEBUG_MODE)
            LOG_INFO("scripts.dc", msg);
    }

    inline void SendCommandError(ChatHandler* handler, std::string const& msg)
    {
        if (handler)
            handler->SendErrorMessage(msg.c_str());
    }

    inline void SendCommandSuccess(ChatHandler* handler, std::string const& msg)
    {
        if (handler)
            handler->SendSysMessage(msg.c_str());
    }

    static std::string GetQuestType(uint32 questId)
    {
        if (questId >= DungeonQuest::QUEST_DAILY_MIN && questId <= DungeonQuest::QUEST_DAILY_MAX)
            return "Daily";
        else if (questId >= DungeonQuest::QUEST_WEEKLY_MIN && questId <= DungeonQuest::QUEST_WEEKLY_MAX)
            return "Weekly";
        else if (questId >= DungeonQuest::QUEST_DUNGEON_MIN && questId <= DungeonQuest::QUEST_DUNGEON_MAX)
            return "Dungeon";
        return "Unknown";
    }

    static bool HandleDCQuestsHelp(ChatHandler* handler, char const* /*args*/)
    {
        handler->SendSysMessage("DC Dungeon Quest System - Admin Commands");
        handler->SendSysMessage("============================================");
        handler->PSendSysMessage(".dcquests help                      - Show this help");
        handler->PSendSysMessage(".dcquests list [type]              - List quests (daily|weekly|dungeon|all)");
        handler->PSendSysMessage(".dcquests info <quest_id>          - Show quest details from DB");
        handler->PSendSysMessage(".dcquests give-token <player> <token_id> [count] - Give tokens");
        handler->PSendSysMessage(".dcquests reward <player> <quest_id> - Test reward system");
        handler->PSendSysMessage(".dcquests progress <player> [quest_id] - Check quest progress");
        handler->PSendSysMessage(".dcquests reset <player> [quest_id] - Reset quest for player");
        handler->PSendSysMessage(".dcquests debug [on|off]            - Toggle debug logging");
        handler->PSendSysMessage(".dcquests achievement <player> <ach_id> - Award achievement");
        handler->PSendSysMessage(".dcquests title <player> <title_id> - Award title");
        handler->PSendSysMessage(".dcquests audit                     - Log missing mappings and quest_template gaps");
        return true;
    }

    static bool HandleDCQuestsList(ChatHandler* handler, char const* args)
    {
        if (!handler)
            return false;

        std::string type = args && *args ? args : "all";

        handler->SendSysMessage("DC Dungeon Quests:");
        handler->SendSysMessage("==================");

        int count = 0;
        for (uint32 questId = DungeonQuest::QUEST_SYSTEM_MIN; questId <= DungeonQuest::QUEST_SYSTEM_MAX; ++questId)
        {
            Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
            if (!quest)
                continue;

            if (type == "all" ||
                (type == "daily" && questId >= DungeonQuest::QUEST_DAILY_MIN && questId <= DungeonQuest::QUEST_DAILY_MAX) ||
                (type == "weekly" && questId >= DungeonQuest::QUEST_WEEKLY_MIN && questId <= DungeonQuest::QUEST_WEEKLY_MAX) ||
                (type == "dungeon" && questId >= DungeonQuest::QUEST_DUNGEON_MIN && questId <= DungeonQuest::QUEST_DUNGEON_MAX))
            {
                std::string questType = GetQuestType(questId);
                handler->PSendSysMessage("[{}] {} ({})", questId, quest->GetTitle(), questType);
                ++count;
            }
        }

        handler->PSendSysMessage("Total: {} quests", count);
        return true;
    }

    static bool HandleDCQuestsInfo(ChatHandler* handler, char const* args)
    {
        if (!handler || !args || !*args)
        {
            SendCommandError(handler, "Usage: .dcquests info <quest_id>");
            return false;
        }

        Optional<uint32> questIdOpt = Acore::StringTo<uint32>(args);
        if (!questIdOpt)
        {
            SendCommandError(handler, "Usage: .dcquests info <quest_id>");
            return false;
        }
        uint32 questId = *questIdOpt;

        Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
        if (!quest)
        {
            handler->PSendSysMessage("Quest {} not found!", questId);
            return false;
        }

        handler->SendSysMessage("Quest Information:");
        handler->PSendSysMessage("  ID: {}", questId);
        handler->PSendSysMessage("  Title: {}", quest->GetTitle());
        handler->PSendSysMessage("  Description: {}", quest->GetDetails());
        handler->PSendSysMessage("  Type: {}", GetQuestType(questId));
        handler->PSendSysMessage("  Flags: 0x{:04X}", quest->GetFlags());

        if (quest->IsDaily())
            handler->SendSysMessage("  - DAILY quest (resets every 24h)");
        if (quest->IsWeekly())
            handler->SendSysMessage("  - WEEKLY quest (resets every 7d)");

        DebugLog("Quest info requested for ID: " + std::to_string(questId));
        return true;
    }

    static bool HandleDCQuestsGiveToken(ChatHandler* handler, char const* args)
    {
        if (!handler || !args || !*args)
        {
            SendCommandError(handler, "Usage: .dcquests give-token <player_name> <token_id> [count]");
            return false;
        }

        char playerName[MAX_PLAYER_NAME + 1];
        uint32 tokenId = 0;
        uint32 count = 1;

        if (sscanf(args, "%12s %u %u", playerName, &tokenId, &count) < 2)
        {
            SendCommandError(handler, "Usage: .dcquests give-token <player_name> <token_id> [count]");
            return false;
        }

        // Validate token ID
        if (tokenId < TOKEN_EXPLORER || tokenId > TOKEN_SPEEDRUNNER)
        {
            handler->PSendSysMessage("Invalid token ID! Valid range: {}-{}", uint32(TOKEN_EXPLORER), uint32(TOKEN_SPEEDRUNNER));
            return false;
        }

        Player* player = ObjectAccessor::FindPlayerByName(playerName);
        if (!player)
        {
            handler->PSendSysMessage("Player '{}' not found!", playerName);
            return false;
        }

        // Add items to player's inventory
        ItemPosCountVec dest;
        InventoryResult msg = player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, tokenId, count);
        if (msg != EQUIP_ERR_OK)
        {
            handler->PSendSysMessage("Cannot give tokens to {}: inventory full!", playerName);
            return false;
        }

        Item* item = player->StoreNewItem(dest, tokenId, true, Item::GenerateItemRandomPropertyId(tokenId));
        if (item)
        {
            player->SendNewItem(item, count, true, false);
            handler->PSendSysMessage("Given {} token(s) [ID: {}] to {}", count, tokenId, playerName);
            DebugLog("Tokens given to player: " + std::string(playerName) + " (ID: " + std::to_string(tokenId) + ")");
            return true;
        }

        return false;
    }

    static bool HandleDCQuestsReward(ChatHandler* handler, char const* args)
    {
        if (!handler || !args || !*args)
        {
            SendCommandError(handler, "Usage: .dcquests reward <player_name> <quest_id>");
            return false;
        }

        char playerName[MAX_PLAYER_NAME + 1];
        uint32 questId = 0;

        if (sscanf(args, "%12s %u", playerName, &questId) != 2)
        {
            SendCommandError(handler, "Usage: .dcquests reward <player_name> <quest_id>");
            return false;
        }

        Player* player = ObjectAccessor::FindPlayerByName(playerName);
        if (!player)
        {
            handler->PSendSysMessage("Player '{}' not found!", playerName);
            return false;
        }

        // Verify quest exists
        Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
        if (!quest)
        {
            handler->PSendSysMessage("Quest {} not found in database!", questId);
            return false;
        }

    // Query reward from DC reward tables with preference order:
    // 1) daily-specific table
    // 2) weekly-specific table
    // 3) fallback default table `dc_quest_reward_tokens`

    QueryResult resultDaily = WorldDatabase.Query(
        "SELECT token_item_id, token_amount, multiplier FROM dc_daily_quest_token_rewards WHERE quest_id = {}",
        questId);

    QueryResult resultWeekly;
    QueryResult resultDefault;

    Field* fields = nullptr;
    uint32 rewardTokenId = 0;
    uint32 rewardCount = 0;
    float rewardMultiplier = 1.0f;

    if (resultDaily)
    {
        fields = resultDaily->Fetch();
        rewardTokenId = fields[0].Get<uint32>();
        rewardCount = fields[1].Get<uint32>();
        rewardMultiplier = fields[2].Get<float>();
    }
    else
    {
        // Try weekly
        resultWeekly = WorldDatabase.Query(
            "SELECT token_item_id, token_amount, multiplier FROM dc_weekly_quest_token_rewards WHERE quest_id = {}",
            questId);

        if (resultWeekly)
        {
            fields = resultWeekly->Fetch();
            rewardTokenId = fields[0].Get<uint32>();
            rewardCount = fields[1].Get<uint32>();
            rewardMultiplier = fields[2].Get<float>();
        }
        else
        {
            // Fallback to default token configuration table
            resultDefault = WorldDatabase.Query(
                "SELECT token_item_id, token_amount, multiplier FROM dc_quest_reward_tokens LIMIT 1");

            if (resultDefault)
            {
                fields = resultDefault->Fetch();
                rewardTokenId = fields[0].Get<uint32>();
                rewardCount = fields[1].Get<uint32>();
                rewardMultiplier = fields[2].Get<float>();
            }
        }
    }

    if (!fields)
    {
        handler->PSendSysMessage("No reward configuration found for quest {}", questId);
        return false;
    }

        // Calculate final reward
        uint32 finalCount = static_cast<uint32>(rewardCount * rewardMultiplier);

        // Give tokens
        ItemPosCountVec dest;
        InventoryResult msg = player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, rewardTokenId, finalCount);
        if (msg == EQUIP_ERR_OK)
        {
            player->StoreNewItem(dest, rewardTokenId, true);
            handler->PSendSysMessage("Rewarded {} token(s) to {} for quest {} ({:.1f}x multiplier)",
                                    finalCount, playerName, questId, rewardMultiplier);
            DebugLog("Quest reward given - Player: " + std::string(playerName) + ", Quest: " + std::to_string(questId));
        }
        else
        {
            handler->PSendSysMessage("Cannot give reward - player inventory full!");
        }

        return true;
    }

    static bool HandleDCQuestsProgress(ChatHandler* handler, char const* args)
    {
        if (!handler || !args || !*args)
        {
            SendCommandError(handler, "Usage: .dcquests progress <player_name> [quest_id]");
            return false;
        }

        char playerName[MAX_PLAYER_NAME + 1];
        uint32 questId = 0;

        if (sscanf(args, "%12s %u", playerName, &questId) < 1)
        {
            SendCommandError(handler, "Usage: .dcquests progress <player_name> [quest_id]");
            return false;
        }

        Player* player = ObjectAccessor::FindPlayerByName(playerName);
        if (!player)
        {
            handler->PSendSysMessage("Player '{}' not found!", playerName);
            return false;
        }

        if (questId > 0)
        {
            // Check specific quest
            if (player->HasQuest(questId))
            {
                handler->PSendSysMessage("Player has active quest: {}", questId);
                if (player->GetQuestStatus(questId) == QUEST_STATUS_COMPLETE)
                    handler->SendSysMessage("Status: COMPLETED");
                else if (player->GetQuestStatus(questId) == QUEST_STATUS_INCOMPLETE)
                    handler->SendSysMessage("Status: IN PROGRESS");
            }
            else
            {
                handler->PSendSysMessage("Player does not have quest {}", questId);
            }
        }
        else
        {
            // Show all DC dungeon quests for player
            handler->PSendSysMessage("DC Dungeon Quests for {}:", playerName);
            handler->SendSysMessage("Daily Quests:");
            for (uint32 i = DungeonQuest::QUEST_DAILY_MIN; i <= DungeonQuest::QUEST_DAILY_MAX; ++i)
            {
                if (player->GetQuestStatus(i) != QUEST_STATUS_NONE)
                {
                    char const* status = player->GetQuestStatus(i) == QUEST_STATUS_COMPLETE ? "COMPLETED" : "IN PROGRESS";
                    handler->PSendSysMessage("  [{}] - {}", i, status);
                }
            }
            handler->SendSysMessage("Weekly Quests:");
            for (uint32 i = DungeonQuest::QUEST_WEEKLY_MIN; i <= DungeonQuest::QUEST_WEEKLY_MAX; ++i)
            {
                if (player->GetQuestStatus(i) != QUEST_STATUS_NONE)
                {
                    char const* status = player->GetQuestStatus(i) == QUEST_STATUS_COMPLETE ? "COMPLETED" : "IN PROGRESS";
                    handler->PSendSysMessage("  [{}] - {}", i, status);
                }
            }
        }

        DebugLog("Quest progress checked for player: " + std::string(playerName));
        return true;
    }

    // Out of the quest log, the active and the rewarded quests, as `.quest remove` does it. The daily and weekly marks
    // are the core's own and stay until their reset.
    static void ResetQuest(Player* player, uint32 questId)
    {
        for (uint8 slot = 0; slot < MAX_QUEST_LOG_SIZE; ++slot)
        {
            if (player->GetQuestSlotQuestId(slot) != questId)
                continue;

            player->SetQuestSlot(slot, 0);
            player->TakeQuestSourceItem(questId, false);
        }

        player->RemoveRewardedQuest(questId);
        player->RemoveActiveQuest(questId, false);
    }

    static bool HandleDCQuestsReset(ChatHandler* handler, char const* args)
    {
        if (!handler || !args || !*args)
        {
            SendCommandError(handler, "Usage: .dcquests reset <player_name> [quest_id]");
            return false;
        }

        char playerName[MAX_PLAYER_NAME + 1];
        uint32 questId = 0;

        if (sscanf(args, "%12s %u", playerName, &questId) < 1)
        {
            SendCommandError(handler, "Usage: .dcquests reset <player_name> [quest_id]");
            return false;
        }

        Player* player = ObjectAccessor::FindPlayerByName(playerName);
        if (!player)
        {
            handler->PSendSysMessage("Player '{}' not found!", playerName);
            return false;
        }

        if (questId > 0)
        {
            Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
            if (!quest)
            {
                handler->PSendSysMessage("Quest {} not found!", questId);
                return false;
            }

            ResetQuest(player, questId);
            handler->PSendSysMessage("Quest {} reset for player {}", questId, playerName);
            if (!player->SatisfyQuestDay(quest, false) || !player->SatisfyQuestWeek(quest, false))
                handler->PSendSysMessage("It was already done {}: {} can take it again after the {} reset.",
                    quest->IsWeekly() ? "this week" : "today", playerName, quest->IsWeekly() ? "weekly" : "daily");
            DebugLog("Quest reset - Player: " + std::string(playerName) + ", Quest: " + std::to_string(questId));
        }
        else
        {
            for (uint32 i = DungeonQuest::QUEST_DAILY_MIN; i <= DungeonQuest::QUEST_DAILY_MAX; ++i)
                ResetQuest(player, i);
            for (uint32 i = DungeonQuest::QUEST_WEEKLY_MIN; i <= DungeonQuest::QUEST_WEEKLY_MAX; ++i)
                ResetQuest(player, i);
            handler->PSendSysMessage("Daily and weekly DC dungeon quests reset for player {}. Those already done "
                "can be taken again after the daily or weekly reset.", playerName);
            DebugLog("All quests reset for player: " + std::string(playerName));
        }

        return true;
    }

    static bool HandleDCQuestsDebug(ChatHandler* handler, char const* args)
    {
        if (!handler)
            return false;

        if (!args || !*args)
        {
            // Toggle
            DEBUG_MODE = !DEBUG_MODE;
        }
        else
        {
            std::string mode = args;
            if (mode == "on")
                DEBUG_MODE = true;
            else if (mode == "off")
                DEBUG_MODE = false;
            else
            {
                SendCommandError(handler, "Usage: .dcquests debug [on|off]");
                return false;
            }
        }

        handler->PSendSysMessage("DC Dungeon Quest debug mode: {}", DEBUG_MODE ? "ENABLED" : "DISABLED");
        return true;
    }

    static bool HandleDCQuestsAchievement(ChatHandler* handler, char const* args)
    {
        if (!handler || !args || !*args)
        {
            SendCommandError(handler, "Usage: .dcquests achievement <player_name> <achievement_id>");
            return false;
        }

        char playerName[MAX_PLAYER_NAME + 1];
        uint32 achievementId = 0;

        if (sscanf(args, "%12s %u", playerName, &achievementId) != 2)
        {
            SendCommandError(handler, "Usage: .dcquests achievement <player_name> <achievement_id>");
            return false;
        }

        Player* player = ObjectAccessor::FindPlayerByName(playerName);
        if (!player)
        {
            handler->PSendSysMessage("Player '{}' not found!", playerName);
            return false;
        }

        AchievementEntry const* achievement = sAchievementMgr->GetAchievement(achievementId);
        if (!achievement)
        {
            handler->PSendSysMessage("Achievement {} not found!", achievementId);
            return false;
        }

        player->CompletedAchievement(achievement);
        handler->PSendSysMessage("Achievement {} awarded to {}", achievementId, playerName);
        DebugLog("Achievement awarded - Player: " + std::string(playerName) + ", Achievement: " + std::to_string(achievementId));
        return true;
    }

    static bool HandleDCQuestsTitle(ChatHandler* handler, char const* args)
    {
        if (!handler || !args || !*args)
        {
            SendCommandError(handler, "Usage: .dcquests title <player_name> <title_id>");
            return false;
        }

        char playerName[MAX_PLAYER_NAME + 1];
        uint32 titleId = 0;

        if (sscanf(args, "%12s %u", playerName, &titleId) != 2)
        {
            SendCommandError(handler, "Usage: .dcquests title <player_name> <title_id>");
            return false;
        }

        Player* player = ObjectAccessor::FindPlayerByName(playerName);
        if (!player)
        {
            handler->PSendSysMessage("Player '{}' not found!", playerName);
            return false;
        }

        CharTitlesEntry const* titleEntry = sCharTitlesStore.LookupEntry(titleId);
        if (!titleEntry)
        {
            handler->PSendSysMessage("Title {} not found!", titleId);
            return false;
        }

        player->SetTitle(titleEntry);
        handler->PSendSysMessage("Title {} awarded to {}", titleId, playerName);
        DebugLog("Title awarded - Player: " + std::string(playerName) + ", Title: " + std::to_string(titleId));
        return true;
    }

    static bool HandleDCQuestsAudit(ChatHandler* handler, char const* /*args*/)
    {
        if (!handler)
            return false;

        handler->SendSysMessage("DC Dungeon Quests: running mapping audit (check server logs)...");

        DungeonQuestHelpers::QuestMappingAuditResult audit = DungeonQuestHelpers::AuditQuestMappings(true);

        LOG_INFO("scripts.dc", "DCQuests Audit: {} mapped quests missing in quest_template", audit.missingQuestTemplate);
        LOG_INFO("scripts.dc", "DCQuests Audit: {} enabled dungeons without quest mappings", audit.missingDungeons);
        LOG_INFO("scripts.dc", "DCQuests Audit: {} duplicate dungeon quest mappings", audit.duplicateMappings);

        handler->PSendSysMessage("Audit complete. Missing quest_template entries: {}. Dungeons without mappings: {}. Duplicate mappings: {}.",
                                 audit.missingQuestTemplate, audit.missingDungeons, audit.duplicateMappings);
        return true;
    }
}

class dc_dungeonquests_commandscript : public CommandScript
{
public:
    dc_dungeonquests_commandscript() : CommandScript("dc_dungeonquests_commandscript") { }

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable dcquestsSubTable =
        {
            { "help",         DC_DungeonQuests::HandleDCQuestsHelp,        SEC_ADMINISTRATOR, Console::No },
            { "list",         DC_DungeonQuests::HandleDCQuestsList,        SEC_ADMINISTRATOR, Console::No },
            { "info",         DC_DungeonQuests::HandleDCQuestsInfo,        SEC_ADMINISTRATOR, Console::No },
            { "give-token",   DC_DungeonQuests::HandleDCQuestsGiveToken,   SEC_ADMINISTRATOR, Console::No },
            { "reward",       DC_DungeonQuests::HandleDCQuestsReward,      SEC_ADMINISTRATOR, Console::No },
            { "progress",     DC_DungeonQuests::HandleDCQuestsProgress,    SEC_ADMINISTRATOR, Console::No },
            { "reset",        DC_DungeonQuests::HandleDCQuestsReset,       SEC_ADMINISTRATOR, Console::No },
            { "debug",        DC_DungeonQuests::HandleDCQuestsDebug,       SEC_ADMINISTRATOR, Console::No },
            { "achievement",  DC_DungeonQuests::HandleDCQuestsAchievement, SEC_ADMINISTRATOR, Console::No },
            { "title",        DC_DungeonQuests::HandleDCQuestsTitle,       SEC_ADMINISTRATOR, Console::No },
            { "audit",        DC_DungeonQuests::HandleDCQuestsAudit,       SEC_ADMINISTRATOR, Console::No }
        };

        static ChatCommandTable commandTable =
        {
            { "dcquests", dcquestsSubTable }
        };

        return commandTable;
    }
};

void AddSC_dc_dungeonquests_commandscript()
{
    new dc_dungeonquests_commandscript();
}
