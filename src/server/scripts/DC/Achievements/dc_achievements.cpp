/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>
 * Released under GNU AGPL v3 License
 *
 * DarkChaos-255 Achievement System
 *
 * Features:
 * - Automatic achievement progression tracking
 * - Custom zone exploration
 * - Custom dungeon completion
 * - Hinterlands BG statistics
 * - Prestige level achievements
 * - Collection tracking
 * - Challenge mode achievements
 * - Level milestone achievements
 */

#include "ScriptMgr.h"
#include "Player.h"
#include "Config.h"
#include "Chat.h"
#include "DC/Progression/Prestige/dc_prestige_api.h"
#include "DC/Progression/ChallengeMode/dc_challenge_modes.h"
#include "DC/AddonExtension/dc_addon_namespace.h"
#include "AchievementMgr.h"
#include "Map.h"
#include "Battleground.h"
#include "DatabaseEnv.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "WorldSessionMgr.h"
#include "SpellMgr.h"
#include "SpellInfo.h"
#include "ChatCommand.h"
#include "Log.h"
#include <atomic>
#include <chrono>

// Achievement IDs
enum DCAchievements
{
    // Zone Exploration
    ACHIEVEMENT_EXPLORE_AZSHARA_CRATER      = 10001,
    ACHIEVEMENT_AZSHARA_CRATER_QUESTS       = 10002,
    ACHIEVEMENT_EXPLORE_HYJAL               = 10003,
    ACHIEVEMENT_HYJAL_QUESTS                = 10004,

    // Hinterlands BG
    ACHIEVEMENT_HINTERLANDS_NOVICE          = 10200,
    ACHIEVEMENT_HINTERLANDS_VICTOR          = 10201,
    ACHIEVEMENT_HINTERLANDS_HERO            = 10202,
    ACHIEVEMENT_FLAG_RUNNER                 = 10203,
    ACHIEVEMENT_FLAG_MASTER                 = 10204,
    ACHIEVEMENT_HINTERLANDS_DEFENDER        = 10205,

    // Prestige
    ACHIEVEMENT_PRESTIGE_1                  = 10300,
    ACHIEVEMENT_PRESTIGE_2                  = 10301,
    ACHIEVEMENT_PRESTIGE_3                  = 10302,
    ACHIEVEMENT_PRESTIGE_4                  = 10303,
    ACHIEVEMENT_PRESTIGE_5                  = 10304,
    ACHIEVEMENT_PRESTIGE_6                  = 10305,
    ACHIEVEMENT_PRESTIGE_7                  = 10306,
    ACHIEVEMENT_PRESTIGE_8                  = 10307,
    ACHIEVEMENT_PRESTIGE_9                  = 10308,
    ACHIEVEMENT_PRESTIGE_10                 = 10309,

    // Collections
    ACHIEVEMENT_MOUNT_COLLECTOR             = 10400,
    ACHIEVEMENT_MOUNT_MASTER                = 10401,
    ACHIEVEMENT_PET_COLLECTOR               = 10402,
    ACHIEVEMENT_PET_MASTER                  = 10403,
    ACHIEVEMENT_TITLE_COLLECTOR             = 10404,
    ACHIEVEMENT_THE_TITLED                  = 10405,

    // Server Firsts
    ACHIEVEMENT_FIRST_255                   = 10500,
    ACHIEVEMENT_FIRST_PRESTIGE              = 10501,

    // Challenge Modes
    ACHIEVEMENT_HARDCORE_SURVIVOR           = 10600,
    ACHIEVEMENT_HARDCORE_LEGEND             = 10601,
    ACHIEVEMENT_IRON_MAN                    = 10602,
    ACHIEVEMENT_IRON_LEGEND                 = 10603,
    ACHIEVEMENT_SELF_SUFFICIENT             = 10604,

    // Level Milestones
    ACHIEVEMENT_LEVEL_100                   = 10700,
    ACHIEVEMENT_LEVEL_150                   = 10701,
    ACHIEVEMENT_LEVEL_200                   = 10702,
    ACHIEVEMENT_LEVEL_255                   = 10703,

    // Custom Quests
    ACHIEVEMENT_CUSTOM_QUEST_NOVICE         = 10800,
    ACHIEVEMENT_CUSTOM_QUEST_HERO           = 10801,
    ACHIEVEMENT_CUSTOM_QUEST_MASTER         = 10802,
};

// Custom achievement criteria types
enum DCAchievementCriteriaTypes
{
    DC_CRITERIA_TYPE_HINTERLANDS_MATCHES    = 1,
    DC_CRITERIA_TYPE_HINTERLANDS_WINS       = 2,
    DC_CRITERIA_TYPE_FLAGS_CAPTURED         = 3,
    DC_CRITERIA_TYPE_BASE_DEFENSES          = 4,
    DC_CRITERIA_TYPE_CUSTOM_QUESTS          = 5,
};

class DCAchievementSystem : public PlayerScript
{
public:
    DCAchievementSystem() : PlayerScript("DCAchievementSystem",
    {
        PLAYERHOOK_ON_LEVEL_CHANGED, PLAYERHOOK_ON_PLAYER_COMPLETE_QUEST
    }) { }

    static bool IsEnabled()
    {
        return sConfigMgr->GetOption<bool>("DC.Achievements.Enable", true);
    }

    static uint32 GetDebugLevel()
    {
        return sConfigMgr->GetOption<uint32>("DC.Achievements.Debug", 0);
    }

    // A challenge mode counts only if it was switched on at a low level ("levelled with the mode on"),
    // otherwise enabling it at 59 or 254 would hand out the achievement for one level.
    static bool IsChallengeModeEligible(Player* player, ChallengeModeSettings setting, uint8 oldLevel)
    {
        if (player->GetPlayerSetting(DCChallengeModes::SETTINGS_SOURCE, setting).value != 1)
            return false;

        uint32 activationLevel = DCChallengeModes::GetActivationLevel(player, setting);

        // Modes enabled before the level was recorded: the mode was on at oldLevel, so that is a valid record.
        if (!activationLevel && oldLevel && oldLevel <= DCChallengeModes::ACHIEVEMENT_MAX_ACTIVATION_LEVEL)
        {
            player->UpdatePlayerSetting(DCChallengeModes::ACTIVATION_LEVEL_SOURCE, setting, oldLevel);
            activationLevel = oldLevel;
        }

        return activationLevel && activationLevel <= DCChallengeModes::ACHIEVEMENT_MAX_ACTIVATION_LEVEL;
    }

    // Level achievements
    void OnPlayerLevelChanged(Player* player, uint8 oldLevel) override
    {
        if (!player || !IsEnabled())
            return;

        uint8 newLevel = player->GetLevel();

        uint32 debug = GetDebugLevel();
        if (debug >= 2)
            ChatHandler(player->GetSession()).PSendSysMessage("[DC.Achievements] Level: {} -> {}", oldLevel, newLevel);

        // Level milestone achievements
        if (newLevel >= 100 && oldLevel < 100)
        {
            if (debug >= 2)
                ChatHandler(player->GetSession()).PSendSysMessage("[DC.Achievements] Granting Level 100 achievement");
            CompleteAchievement(player, ACHIEVEMENT_LEVEL_100);
        }

        if (newLevel >= 150 && oldLevel < 150)
        {
            if (debug >= 2)
                ChatHandler(player->GetSession()).PSendSysMessage("[DC.Achievements] Granting Level 150 achievement");
            CompleteAchievement(player, ACHIEVEMENT_LEVEL_150);
        }

        if (newLevel >= 200 && oldLevel < 200)
        {
            if (debug >= 2)
                ChatHandler(player->GetSession()).PSendSysMessage("[DC.Achievements] Granting Level 200 achievement");
            CompleteAchievement(player, ACHIEVEMENT_LEVEL_200);
        }

        if (newLevel >= 255 && oldLevel < 255)
        {
            if (debug >= 2)
                ChatHandler(player->GetSession()).PSendSysMessage("[DC.Achievements] Granting Level 255 achievement");
            CompleteAchievement(player, ACHIEVEMENT_LEVEL_255);

            // Check for server first
            TryClaimServerFirst(player, "first_255", ACHIEVEMENT_FIRST_255, "First to Level 255");
        }

        // Challenge mode achievements: only for modes switched on at a low level
        if (IsChallengeModeEligible(player, SETTING_HARDCORE, oldLevel))
        {
            if (newLevel >= 60)
                CompleteAchievement(player, ACHIEVEMENT_HARDCORE_SURVIVOR);
            if (newLevel >= 255)
                CompleteAchievement(player, ACHIEVEMENT_HARDCORE_LEGEND);
        }

        if (IsChallengeModeEligible(player, SETTING_IRON_MAN, oldLevel))
        {
            if (newLevel >= 60)
                CompleteAchievement(player, ACHIEVEMENT_IRON_MAN);
            if (newLevel >= 255)
                CompleteAchievement(player, ACHIEVEMENT_IRON_LEGEND);
        }

        if (IsChallengeModeEligible(player, SETTING_SELF_CRAFTED, oldLevel))
        {
            if (newLevel >= 60)
                CompleteAchievement(player, ACHIEVEMENT_SELF_SUFFICIENT);
        }
    }

    // Quest achievements
    void OnPlayerCompleteQuest(Player* player, Quest const* quest) override
    {
        if (!player || !quest || !IsEnabled())
            return;

        uint32 questId = quest->GetQuestId();
        if (questId < 700000 || questId > 700999)
            return;

        // Skip the count entirely once every tier is already earned.
        if (player->HasAchieved(ACHIEVEMENT_CUSTOM_QUEST_NOVICE) &&
            player->HasAchieved(ACHIEVEMENT_CUSTOM_QUEST_HERO) &&
            player->HasAchieved(ACHIEVEMENT_CUSTOM_QUEST_MASTER))
            return;

        // Counted in memory: the rows of character_queststatus_rewarded are written with the next
        // character save, so a query here missed the quest that was just handed in.
        uint32 completedCount = 0;
        for (uint32 rewardedQuest : player->getRewardedQuests())
            if (rewardedQuest >= 700000 && rewardedQuest <= 700999)
                ++completedCount;

        static uint32 const totalCustomQuests = []()
        {
            uint32 total = 0;
            for (uint32 id = 700000; id <= 700999; ++id)
                if (sObjectMgr->GetQuestTemplate(id))
                    ++total;
            return total;
        }();

        if (completedCount >= 25)
            CompleteAchievement(player, ACHIEVEMENT_CUSTOM_QUEST_NOVICE);

        if (completedCount >= 100)
            CompleteAchievement(player, ACHIEVEMENT_CUSTOM_QUEST_HERO);

        if (totalCustomQuests > 0 && completedCount >= totalCustomQuests)
            CompleteAchievement(player, ACHIEVEMENT_CUSTOM_QUEST_MASTER);
    }

private:
    void CompleteAchievement(Player* player, uint32 achievementId)
    {
        AchievementEntry const* achievement = sAchievementStore.LookupEntry(achievementId);
        if (achievement && !player->HasAchieved(achievementId))
        {
            player->CompletedAchievement(achievement);
        }
    }

    void TryClaimServerFirst(Player* player, std::string const& category, uint32 achievementId, std::string const& description)
    {
        if (!player)
            return;

        std::string safeCategory = category;
        std::string safePlayerName = player->GetName();
        CharacterDatabase.EscapeString(safeCategory);
        CharacterDatabase.EscapeString(safePlayerName);

        // Table has UNIQUE(category). This makes the claim authoritative.
        std::string const claimSql = Acore::StringFormat(
            "INSERT IGNORE INTO dc_server_firsts (category, player_guid, player_name, achievement_time) VALUES ('{}', {}, '{}', UNIX_TIMESTAMP())",
            safeCategory, player->GetGUID().GetCounter(), safePlayerName
        );
        std::string const winnerSql = Acore::StringFormat(
            "SELECT player_guid FROM dc_server_firsts WHERE category = '{}' LIMIT 1", safeCategory);

        // Resolve the claim asynchronously so the caller never blocks the
        // world thread; the continuation runs on the world thread and
        // re-resolves the player by guid. The SELECT waits for the INSERT:
        // sent side by side, a second database worker could run it first.
        ObjectGuid const playerGuid = player->GetGUID();
        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(claimSql)
            .WithChainingCallback([winnerSql](QueryCallback& queryCallback, QueryResult /*result*/)
        {
            queryCallback.SetNextQuery(CharacterDatabase.AsyncQuery(winnerSql));
        })
            .WithCallback([this, playerGuid, category, achievementId, description](QueryResult result)
        {
            if (!result || result->Fetch()[0].Get<uint32>() != playerGuid.GetCounter())
                return;

            Player* player = ObjectAccessor::FindPlayer(playerGuid);
            if (!player)
                return;

            if (GetDebugLevel() >= 1)
                LOG_INFO("scripts.dc", "DC.Achievements: Server First claimed: {} by {}", category, player->GetName());

            CompleteAchievement(player, achievementId);
            AnnounceServerFirst(player, description);
        }));
    }

    void AnnounceServerFirst(Player* player, std::string const& achievement)
    {
        std::string announcement = Acore::StringFormat(
            "|cFFFFD700[Server First!]|r Player {} has achieved: {}!",
            player->GetName(), achievement
        );
        sWorldSessionMgr->SendServerMessage(SERVER_MSG_STRING, announcement);
    }
};

// Prestige achievement tracker
class DCAchievementPrestige : public PlayerScript
{
public:
    DCAchievementPrestige() : PlayerScript("DCAchievementPrestige", { PLAYERHOOK_ON_LOGIN }) { }

    void OnPlayerLogin(Player* player) override
    {
        // The prestige system skips bots at login, so GetPrestigeLevel would query the database here and block.
        if (!player || !DCAchievementSystem::IsEnabled() || DCAddon::IsBotRecipient(player))
            return;

        // Deferred: the prestige system warms its level cache asynchronously
        // at login, so by the time this runs GetPrestigeLevel is a cache hit
        // instead of a blocking query on the world thread.
        player->m_Events.AddEventAtOffset([playerGuid = player->GetGUID()]()
        {
            Player* player = ObjectAccessor::FindPlayer(playerGuid);
            if (!player || !player->GetSession())
                return;

            CheckPrestigeAchievements(player);
        }, std::chrono::milliseconds(2000));
    }

    static void CheckPrestigeAchievements(Player* player)
    {
        uint32 debug = DCAchievementSystem::GetDebugLevel();
        if (debug >= 2)
            ChatHandler(player->GetSession()).PSendSysMessage("[DC.Achievements] Prestige achievement check");

        // Check prestige level and grant achievements
        uint32 prestigeLevel = PrestigeAPI::GetPrestigeLevel(player);
        if (debug >= 2)
            ChatHandler(player->GetSession()).PSendSysMessage("[DC.Achievements] Prestige level: {}", prestigeLevel);

        // Grant all prestige achievements up to current level
        for (uint32 i = 1; i <= prestigeLevel && i <= 10; ++i)
        {
            uint32 achievementId = ACHIEVEMENT_PRESTIGE_1 + (i - 1);
            AchievementEntry const* achievement = sAchievementStore.LookupEntry(achievementId);

            if (achievement)
            {
                if (debug >= 2)
                    ChatHandler(player->GetSession()).PSendSysMessage("[DC.Achievements] Checking prestige achievement {} (ID: {})", i, achievementId);

                if (!player->HasAchieved(achievementId))
                {
                    player->CompletedAchievement(achievement);
                    if (debug >= 2)
                        ChatHandler(player->GetSession()).PSendSysMessage("[DC.Achievements] Granted prestige achievement {}", achievementId);
                }
            }
            else
            {
                LOG_ERROR("scripts.dc", "DC.Achievements: Prestige achievement {} not found in store", achievementId);
            }
        }

        // Check for server first prestige
        if (prestigeLevel >= 1)
        {
            // The claim can only ever be won once; remember the winner
            // in-process so relogs don't re-issue queries for a settled claim.
            static std::atomic<uint32> s_firstPrestigeClaimedBy{0};

            uint32 const guidLow = player->GetGUID().GetCounter();
            uint32 const cachedWinner = s_firstPrestigeClaimedBy.load();
            if (cachedWinner != 0 &&
                (cachedWinner != guidLow || player->HasAchieved(ACHIEVEMENT_FIRST_PRESTIGE)))
                return;

            std::string safePlayerName = player->GetName();
            CharacterDatabase.EscapeString(safePlayerName);

            // Atomic claim using UNIQUE(category)
            std::string const claimSql = Acore::StringFormat(
                "INSERT IGNORE INTO dc_server_firsts (category, player_guid, player_name, achievement_time) VALUES ('first_prestige', {}, '{}', UNIX_TIMESTAMP())",
                guidLow, safePlayerName
            );

            // Resolve the claim asynchronously so the login handler never
            // blocks the world thread; the continuation runs on the world
            // thread and re-resolves the player by guid. The SELECT waits
            // for the INSERT, as in TryClaimServerFirst.
            ObjectGuid const playerGuid = player->GetGUID();
            DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(claimSql)
                .WithChainingCallback([](QueryCallback& queryCallback, QueryResult /*result*/)
            {
                queryCallback.SetNextQuery(CharacterDatabase.AsyncQuery(
                    "SELECT player_guid FROM dc_server_firsts WHERE category = 'first_prestige' LIMIT 1"));
            })
                .WithCallback([playerGuid, debug](QueryResult claimed)
            {
                if (!claimed)
                    return;

                uint32 const winner = claimed->Fetch()[0].Get<uint32>();
                s_firstPrestigeClaimedBy.store(winner);

                if (winner != playerGuid.GetCounter())
                    return;

                Player* player = ObjectAccessor::FindPlayer(playerGuid);
                if (!player || player->HasAchieved(ACHIEVEMENT_FIRST_PRESTIGE))
                    return;

                AchievementEntry const* achievement = sAchievementStore.LookupEntry(ACHIEVEMENT_FIRST_PRESTIGE);
                if (achievement)
                {
                    player->CompletedAchievement(achievement);
                    if (debug >= 2)
                        ChatHandler(player->GetSession()).PSendSysMessage("[DC.Achievements] Granted FIRST PRESTIGE achievement");

                    std::string announcement = Acore::StringFormat(
                        "|cFFFFD700[Server First!]|r Player {} is the first to achieve Prestige!",
                        player->GetName()
                    );
                    sWorldSessionMgr->SendServerMessage(SERVER_MSG_STRING, announcement);
                }
            }));
        }
    }
};

// Collection achievement tracker
class DCAchievementCollections : public PlayerScript
{
public:
    DCAchievementCollections() : PlayerScript("DCAchievementCollections", { PLAYERHOOK_ON_LOGIN }) { }

    void OnPlayerLogin(Player* player) override
    {
        if (!player || !DCAchievementSystem::IsEnabled())
            return;

        uint32 debug = DCAchievementSystem::GetDebugLevel();
        if (debug >= 2)
            ChatHandler(player->GetSession()).PSendSysMessage("[DC.Achievements] Collection achievement check");

        // Check mount count
        uint32 mountCount = GetMountCount(player);
        if (debug >= 2)
            ChatHandler(player->GetSession()).PSendSysMessage("[DC.Achievements] Mounts: {}", mountCount);
        if (mountCount >= 50)
        {
            CompleteAchievement(player, ACHIEVEMENT_MOUNT_COLLECTOR);
            if (debug >= 2)
                ChatHandler(player->GetSession()).PSendSysMessage("[DC.Achievements] Mount Collector (50+)");
        }
        if (mountCount >= 100)
        {
            CompleteAchievement(player, ACHIEVEMENT_MOUNT_MASTER);
            if (debug >= 2)
                ChatHandler(player->GetSession()).PSendSysMessage("[DC.Achievements] Mount Master (100+)");
        }

        // Check pet count
        uint32 petCount = GetCompanionCount(player);
        if (debug >= 2)
            ChatHandler(player->GetSession()).PSendSysMessage("[DC.Achievements] Pets: {}", petCount);
        if (petCount >= 50)
        {
            CompleteAchievement(player, ACHIEVEMENT_PET_COLLECTOR);
            if (debug >= 2)
                ChatHandler(player->GetSession()).PSendSysMessage("[DC.Achievements] Pet Collector (50+)");
        }
        if (petCount >= 100)
        {
            CompleteAchievement(player, ACHIEVEMENT_PET_MASTER);
            if (debug >= 2)
                ChatHandler(player->GetSession()).PSendSysMessage("[DC.Achievements] Pet Master (100+)");
        }

        // Check title count
        uint32 titleCount = GetTitleCount(player);
        if (debug >= 2)
            ChatHandler(player->GetSession()).PSendSysMessage("[DC.Achievements] Titles: {}", titleCount);
        if (titleCount >= 25)
        {
            CompleteAchievement(player, ACHIEVEMENT_TITLE_COLLECTOR);
            if (debug >= 2)
                ChatHandler(player->GetSession()).PSendSysMessage("[DC.Achievements] Title Collector (25+)");
        }
        if (titleCount >= 50)
        {
            CompleteAchievement(player, ACHIEVEMENT_THE_TITLED);
            if (debug >= 2)
                ChatHandler(player->GetSession()).PSendSysMessage("[DC.Achievements] The Titled (50+)");
        }
    }

private:
    uint32 GetMountCount(Player* player)
    {
        // Count learned mount spells (Effect 6 = SPELL_EFFECT_APPLY_AURA with mount aura)
        uint32 count = 0;
        PlayerSpellMap const& spells = player->GetSpellMap();
        for (auto const& spell : spells)
        {
            if (spell.second->State == PLAYERSPELL_REMOVED)
                continue;

            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spell.first);
            if (!spellInfo)
                continue;

            // Check if it's a mount spell (has mount aura effect)
            for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
            {
                if (spellInfo->Effects[i].Effect == SPELL_EFFECT_APPLY_AURA &&
                    (spellInfo->Effects[i].ApplyAuraName == SPELL_AURA_MOUNTED ||
                     spellInfo->Effects[i].ApplyAuraName == SPELL_AURA_MOD_INCREASE_MOUNTED_FLIGHT_SPEED))
                {
                    count++;
                    break;
                }
            }
        }
        return count;
    }

    // Learned companion spells. The character_pet table this once counted holds the pets of
    // hunters and warlocks.
    uint32 GetCompanionCount(Player* player)
    {
        uint32 count = 0;
        for (auto const& spell : player->GetSpellMap())
        {
            if (spell.second->State == PLAYERSPELL_REMOVED)
                continue;

            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spell.first);
            if (!spellInfo)
                continue;

            for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
            {
                if (spellInfo->Effects[i].Effect != SPELL_EFFECT_SUMMON &&
                    spellInfo->Effects[i].Effect != SPELL_EFFECT_SUMMON_PET)
                    continue;

                SummonPropertiesEntry const* properties =
                    sSummonPropertiesStore.LookupEntry(spellInfo->Effects[i].MiscValueB);
                if (properties && properties->Type == SUMMON_TYPE_MINIPET)
                {
                    ++count;
                    break;
                }
            }
        }
        return count;
    }

    uint32 GetTitleCount(Player* player)
    {
        // Count number of titles player has earned
        uint32 count = 0;
        for (uint32 i = 1; i < sCharTitlesStore.GetNumRows(); ++i)
        {
            CharTitlesEntry const* titleEntry = sCharTitlesStore.LookupEntry(i);
            if (titleEntry && player->HasTitle(titleEntry))
                count++;
        }
        return count;
    }

    void CompleteAchievement(Player* player, uint32 achievementId)
    {
        AchievementEntry const* achievement = sAchievementStore.LookupEntry(achievementId);
        if (achievement && !player->HasAchieved(achievementId))
        {
            player->CompletedAchievement(achievement);
        }
    }
};

// Debug command to check achievements
class DCDebugAchievementCommand : public CommandScript
{
public:
    DCDebugAchievementCommand() : CommandScript("dc_debug_achievement") { }

    Acore::ChatCommands::ChatCommandTable GetCommands() const override
    {
        static Acore::ChatCommands::ChatCommandTable commandTable =
        {
            Acore::ChatCommands::ChatCommandBuilder("checkachievements", HandleCheckAchievements, SEC_ADMINISTRATOR, Acore::ChatCommands::Console::No)
        };
        return commandTable;
    }

    static bool HandleCheckAchievements(ChatHandler* handler, char const* /*args*/)
    {
        handler->PSendSysMessage("=== ACHIEVEMENT STORE DEBUG ===");

        uint32 prestige1 = 10300;
        AchievementEntry const* ach = sAchievementStore.LookupEntry(prestige1);

        if (!ach)
        {
            handler->PSendSysMessage("ERROR: Achievement {} not found in store!", prestige1);
        }
        else
        {
            std::string achName = ach->name[0] ? std::string(ach->name[0]) : "Unknown";
            handler->PSendSysMessage("Found Achievement {}: {}", prestige1, achName);
            handler->PSendSysMessage("Category: {} | Points: {} | Flags: {}", ach->categoryId, ach->points, ach->flags);
        }

        // Check category
        AchievementCategoryEntry const* cat = sAchievementCategoryStore.LookupEntry(10004);
        if (!cat)
        {
            handler->PSendSysMessage("ERROR: Category 10004 not found in store!");
        }
        else
        {
            handler->PSendSysMessage("Found Category 10004 in store");
        }

        // Check a few prestige achievements
        for (uint32 i = 10300; i <= 10306; ++i)
        {
            AchievementEntry const* achievement = sAchievementStore.LookupEntry(i);
            if (achievement)
            {
                std::string name = achievement->name[0] ? std::string(achievement->name[0]) : "Unknown";
                handler->PSendSysMessage("  {} - {}", i, name);
            }
            else
            {
                handler->PSendSysMessage("  {} - NOT FOUND", i);
            }
        }

        handler->PSendSysMessage("=== END ACHIEVEMENT STORE DEBUG ===");
        return true;
    }
};

void AddSC_dc_achievements()
{
    new DCAchievementSystem();
    new DCAchievementPrestige();
    new DCAchievementCollections();
    new DCDebugAchievementCommand();
}
