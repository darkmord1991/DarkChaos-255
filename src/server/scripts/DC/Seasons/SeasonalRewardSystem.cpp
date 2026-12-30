/*
 * Seasonal Reward System Implementation - DarkChaos
 *
 * Core C++ implementation for seasonal rewards, caps, and progression
 *
 * Author: DarkChaos Development Team
 * Date: November 22, 2025
 */

#include "SeasonalRewardSystem.h"
#include "Config.h"
#include "DatabaseEnv.h"
#include "Log.h"
#include "Timer.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Creature.h"
#include "Item.h"
#include "Chat.h"
#include "Quests/QuestDef.h"
#include "DC/ItemUpgrades/ItemUpgradeManager.h"
#include "DC/Seasons/DCWeeklyResetHub.h"
#include "DC/CrossSystem/CrossSystemDbSchema.h"
#include "DC/CrossSystem/CrossSystemWorldBossMgr.h"
#include "DC/CrossSystem/RewardDistributor.h"
#include "DC/CrossSystem/SeasonResolver.h"
#include "DC/RareSpawns/dc_rare_loot.h"
#include <sstream>
#include <mutex>
#include <unordered_set>

namespace
{
    std::unordered_set<uint32> sMissingAchievementTemplates;
    std::mutex sMissingAchievementTemplatesLock;
}

namespace DarkChaos
{
    namespace SeasonalRewards
    {
        // =====================================================================
        // Singleton Implementation
        // =====================================================================

        SeasonalRewardManager* SeasonalRewardManager::instance()
        {
            static SeasonalRewardManager instance;
            return &instance;
        }

        // =====================================================================
        // Initialization
        // =====================================================================

        void SeasonalRewardManager::LoadConfiguration()
        {
            config_.enabled = sConfigMgr->GetOption<bool>("SeasonalRewards.Enable", true);

            // The rule every other DC system uses: the config override first, then the seasonal manager.
            config_.activeSeason = DarkChaos::CrossSystem::GetActiveSeasonId(true);

            // Load canonical seasonal currency from DarkChaos.Seasonal.* (Section 9 unified settings)
            config_.tokenItemId = DarkChaos::ItemUpgrade::GetUpgradeTokenItemId();
            config_.essenceItemId = DarkChaos::ItemUpgrade::GetArtifactEssenceItemId();
            config_.weeklyTokenCap = sConfigMgr->GetOption<uint32>("SeasonalRewards.MaxTokensPerWeek", 0);
            config_.weeklyEssenceCap = sConfigMgr->GetOption<uint32>("SeasonalRewards.MaxEssencePerWeek", 0);
            config_.questMultiplier = sConfigMgr->GetOption<float>("SeasonalRewards.QuestMultiplier", 1.0f);
            config_.creatureMultiplier = sConfigMgr->GetOption<float>("SeasonalRewards.CreatureMultiplier", 1.0f);
            config_.worldBossMultiplier = sConfigMgr->GetOption<float>("SeasonalRewards.WorldBossBonus", 1.5f);
            config_.eventBossMultiplier = sConfigMgr->GetOption<float>("SeasonalRewards.EventBossBonus", 1.25f);
            config_.logTransactions = sConfigMgr->GetOption<bool>("SeasonalRewards.LogTransactions", true);
            config_.achievementTracking = sConfigMgr->GetOption<bool>("SeasonalRewards.AchievementTracking", true);
            config_.resetDay = sConfigMgr->GetOption<uint8>("SeasonalRewards.WeeklyResetDay", WEEKLY_RESET_DAY);
            config_.resetHour = sConfigMgr->GetOption<uint8>("SeasonalRewards.WeeklyResetHour", WEEKLY_RESET_HOUR);

            LOG_INFO("module.dc", ">> [SeasonalRewards] Configuration loaded:");
            LOG_INFO("module.dc", ">>   Active Season: {}", config_.activeSeason);
            LOG_INFO("module.dc", ">>   Token Item: {}, Essence Item: {}", config_.tokenItemId, config_.essenceItemId);
            LOG_INFO("module.dc", ">>   Weekly Caps: {} tokens, {} essence",
                config_.weeklyTokenCap == 0 ? "unlimited" : std::to_string(config_.weeklyTokenCap),
                config_.weeklyEssenceCap == 0 ? "unlimited" : std::to_string(config_.weeklyEssenceCap));
        }

        void SeasonalRewardManager::LoadPlayerStats()
        {
            std::lock_guard<std::recursive_mutex> guard(mutex_);

            hasWeeklyBossColumn_ = DC::DbSchema::CharacterColumnExists("dc_player_seasonal_stats",
                "weekly_dungeon_bosses_killed");
            if (!hasWeeklyBossColumn_)
                LOG_ERROR("module.dc", ">> [SeasonalRewards] dc_player_seasonal_stats.weekly_dungeon_bosses_killed "
                    "is missing: weekly chest slots still unlock, but the week's boss count is lost on restart. "
                    "Apply the pending characters SQL that adds it.");

            std::string sql = Acore::StringFormat("SELECT player_guid, season_id, total_tokens_earned, "
                "total_essence_earned, weekly_tokens_earned, weekly_essence_earned, quests_completed, "
                "creatures_killed, dungeon_bosses_killed, world_bosses_killed, prestige_level, last_weekly_reset, "
                "last_updated, {} FROM dc_player_seasonal_stats WHERE season_id = {}",
                hasWeeklyBossColumn_ ? "weekly_dungeon_bosses_killed" : "0", config_.activeSeason);  // sql-ok: compile-time column name or literal 0

            QueryResult result = CharacterDatabase.Query(sql.c_str());

            if (!result)
            {
                LOG_INFO("module.dc", ">> [SeasonalRewards] No player stats loaded (fresh season or no data)");
                return;
            }

            uint32 count = 0;
            do
            {
                Field* fields = result->Fetch();
                PlayerSeasonStats stats;
                stats.playerGuid = fields[0].Get<uint32>();
                stats.seasonId = fields[1].Get<uint32>();
                stats.seasonalTokensEarned = fields[2].Get<uint32>();
                stats.seasonalEssenceEarned = fields[3].Get<uint32>();
                stats.weeklyTokensEarned = fields[4].Get<uint32>();
                stats.weeklyEssenceEarned = fields[5].Get<uint32>();
                stats.questsCompleted = fields[6].Get<uint32>();
                stats.creaturesKilled = fields[7].Get<uint32>();
                stats.dungeonBossesKilled = fields[8].Get<uint32>();
                stats.worldBossesKilled = fields[9].Get<uint32>();
                stats.prestigeLevel = fields[10].Get<uint32>();
                stats.lastWeeklyReset = fields[11].Get<uint32>();
                stats.lastUpdated = fields[12].Get<uint32>();
                stats.weeklyDungeonBossesKilled = fields[13].Get<uint32>();

                playerStats_[stats.playerGuid] = stats;
                count++;
            } while (result->NextRow());

            LOG_INFO("module.dc", ">> [SeasonalRewards] Loaded {} player stats for season {}", count, config_.activeSeason);
        }

        void SeasonalRewardManager::Initialize()
        {
            if (!config_.enabled)
            {
                LOG_WARN("module.dc", ">> [SeasonalRewards] System is DISABLED in config");
                return;
            }

            // Load quest rewards
            std::string questSql = Acore::StringFormat("SELECT quest_id, base_token_amount, base_essence_amount FROM dc_seasonal_quest_rewards WHERE season_id = {}", config_.activeSeason);
            QueryResult questResult = WorldDatabase.Query(questSql.c_str());
            if (questResult)
            {
                uint32 questCount = 0;
                do
                {
                    Field* fields = questResult->Fetch();
                    uint32 questId = fields[0].Get<uint32>();
                    uint32 tokens = fields[1].Get<uint32>();
                    uint32 essence = fields[2].Get<uint32>();
                    questRewards_[questId] = {tokens, essence};
                    questCount++;
                } while (questResult->NextRow());
                LOG_INFO("module.dc", ">> [SeasonalRewards] Loaded {} quest rewards", questCount);
            }

            // Load creature rewards
            std::string creatureSql = Acore::StringFormat("SELECT creature_id, base_token_amount, base_essence_amount FROM dc_seasonal_creature_rewards WHERE season_id = {}", config_.activeSeason);
            QueryResult creatureResult = WorldDatabase.Query(creatureSql.c_str());
            if (creatureResult)
            {
                uint32 creatureCount = 0;
                do
                {
                    Field* fields = creatureResult->Fetch();
                    uint32 creatureEntry = fields[0].Get<uint32>();
                    uint32 tokens = fields[1].Get<uint32>();
                    uint32 essence = fields[2].Get<uint32>();
                    creatureRewards_[creatureEntry] = {tokens, essence};
                    creatureCount++;
                } while (creatureResult->NextRow());
                LOG_INFO("module.dc", ">> [SeasonalRewards] Loaded {} creature rewards", creatureCount);
            }

            LOG_INFO("module.dc", ">> [SeasonalRewards] System initialized successfully!");
        }

        void SeasonalRewardManager::ReloadConfiguration()
        {
            uint32 const oldSeason = config_.activeSeason;
            LoadConfiguration();
            if (config_.activeSeason != oldSeason)
                SwitchPlayerStats();

            questRewards_.clear();
            creatureRewards_.clear();
            Initialize();
            LOG_INFO("module.dc", ">> [SeasonalRewards] Configuration reloaded!");
        }

        // =====================================================================
        // Reward Distribution
        // =====================================================================

        bool SeasonalRewardManager::AwardTokens(Player* player, uint32 amount, std::string const& source, uint32 sourceId)
        {
            return AwardCurrency(player, config_.tokenItemId, amount, source, sourceId);
        }

        bool SeasonalRewardManager::AwardEssence(Player* player, uint32 amount, std::string const& source, uint32 sourceId)
        {
            return AwardCurrency(player, config_.essenceItemId, amount, source, sourceId);
        }

        bool SeasonalRewardManager::AwardBoth(Player* player, uint32 tokens, uint32 essence, std::string const& source, uint32 sourceId)
        {
            bool success = true;
            if (tokens > 0)
                success &= AwardTokens(player, tokens, source, sourceId);
            if (essence > 0)
                success &= AwardEssence(player, essence, source, sourceId);
            return success;
        }

        bool SeasonalRewardManager::AwardCurrency(Player* player, uint32 itemId, uint32 amount, std::string const& source, uint32 sourceId)
        {
            std::lock_guard<std::recursive_mutex> guard(mutex_);

            if (!config_.enabled || !player || amount == 0)
                return false;

            // Determine if tokens or essence
            bool isToken = (itemId == config_.tokenItemId);
            bool isEssence = (itemId == config_.essenceItemId);

            if (!isToken && !isEssence)
                return false;

            // Check weekly cap
            uint32 tokens = isToken ? amount : 0;
            uint32 essence = isEssence ? amount : 0;

            if (!CheckWeeklyCap(player, tokens, essence))
            {
                ChatHandler(player->GetSession()).PSendSysMessage("|cffff0000You've reached your weekly cap! No rewards awarded.|r");
                return false;
            }

            // Update amount if capped
            uint32 actualAmount = isToken ? tokens : essence;
            if (actualAmount < amount)
            {
                ChatHandler(player->GetSession()).PSendSysMessage("|cffffff00Weekly cap reached! Rewards reduced from {} to {}.|r", amount, actualAmount);
            }

            // Award item; DistributeItem mails it via the Postmaster if bags are full (no silent data loss).
            if (DarkChaos::CrossSystem::GetRewardDistributor()->DistributeItem(
                    player, itemId, actualAmount, DarkChaos::CrossSystem::SystemId::SeasonalRewards, source))
            {
                // Update stats
                PlayerSeasonStats* stats = GetOrCreatePlayerStats(player);
                if (isToken)
                {
                    stats->seasonalTokensEarned += actualAmount;
                    stats->weeklyTokensEarned += actualAmount;
                }
                else
                {
                    stats->seasonalEssenceEarned += actualAmount;
                    stats->weeklyEssenceEarned += actualAmount;
                }
                stats->lastUpdated = time(nullptr);
                SavePlayerStats(*stats);

                // Log transaction
                if (config_.logTransactions)
                {
                    RewardTransaction trans;
                    trans.playerGuid = player->GetGUID().GetCounter();
                    trans.seasonId = config_.activeSeason;
                    trans.source = source;
                    trans.sourceId = sourceId;
                    trans.tokensAwarded = isToken ? actualAmount : 0;
                    trans.essenceAwarded = isEssence ? actualAmount : 0;
                    trans.timestamp = time(nullptr);
                    LogTransaction(trans);
                }

                // Check achievements
                if (config_.achievementTracking)
                {
                    CheckAchievements(player);
                }

                // Notify player (via AIO if available)
                NotifyPlayer(player, isToken ? actualAmount : 0, isEssence ? actualAmount : 0, source);

                return true;
            }
            else
            {
                ChatHandler(player->GetSession()).PSendSysMessage("|cffff0000Failed to award seasonal rewards.|r");
                return false;
            }
        }

        // =====================================================================
        // Quest Rewards
        // =====================================================================

        bool SeasonalRewardManager::ProcessQuestReward(Player* player, Quest const* quest)
        {
            std::lock_guard<std::recursive_mutex> guard(mutex_);

            if (!config_.enabled || !player || !quest)
                return false;

            uint32 questId = quest->GetQuestId();

            uint32 tokens = 0;
            uint32 essence = 0;

            auto it = questRewards_.find(questId);
            if (it != questRewards_.end())
            {
                tokens = static_cast<uint32>(it->second.first * config_.questMultiplier);
                essence = static_cast<uint32>(it->second.second * config_.questMultiplier);
            }

            if (tokens == 0 && essence == 0)
                return false;

            bool success = AwardBoth(player, tokens, essence, "Quest", questId);

            if (success)
            {
                PlayerSeasonStats* stats = GetPlayerStats(player->GetGUID().GetCounter());
                if (stats)
                {
                    stats->questsCompleted++;
                    SavePlayerStats(*stats);
                }
            }

            return success;
        }

        // =====================================================================
        // Creature Kill Rewards
        // =====================================================================

        bool SeasonalRewardManager::ProcessCreatureKill(Player* player, Creature const* creature)
        {
            if (!config_.enabled || !player || !creature)
                return false;

            std::lock_guard<std::recursive_mutex> guard(mutex_);

            uint32 creatureEntry = creature->GetEntry();
            bool isDungeonBoss = creature->IsDungeonBoss();
            bool isWorldBoss = creature->isWorldBoss();

            uint32 tokens = 0;
            uint32 essence = 0;

            auto it = creatureRewards_.find(creatureEntry);
            if (it != creatureRewards_.end())
            {
                float multiplier = config_.creatureMultiplier;
                if (isWorldBoss)
                    multiplier *= config_.worldBossMultiplier;
                else if (isDungeonBoss)
                    multiplier *= 1.0f; // Dungeon bosses use base multiplier

                tokens = static_cast<uint32>(it->second.first * multiplier);
                essence = static_cast<uint32>(it->second.second * multiplier);
            }

            // One boss or rare pays a character once in the time its loot is locked: a registered world boss
            // for seven days, a rare until it is back when the map has several layers.
            if ((tokens > 0 || essence > 0) && (sWorldBossMgr->IsRewardLocked(player, creature) ||
                !DarkChaos::RareLoot::Claim(player, creature)))
            {
                tokens = 0;
                essence = 0;
            }

            bool success = false;
            if (tokens > 0 || essence > 0)
            {
                success = AwardBoth(player, tokens, essence,
                    isWorldBoss ? "WorldBoss" : (isDungeonBoss ? "DungeonBoss" : "Creature"),
                    creatureEntry);

                if (success)
                {
                    if (PlayerSeasonStats* stats = GetPlayerStats(player->GetGUID().GetCounter()))
                        stats->creaturesKilled++;
                }
            }

            // Every boss counts, not only the ~30 entries that carry a seasonal
            // reward row: the boss counters used to move only inside the reward
            // branch, so dungeon_bosses_killed stayed near 0 server-wide and
            // nearly every weekly chest was generated with no slot unlocked.
            if (isDungeonBoss || isWorldBoss)
                RecordBossKill(player, isDungeonBoss, isWorldBoss);
            else if (success)
            {
                if (PlayerSeasonStats* stats = GetPlayerStats(player->GetGUID().GetCounter()))
                    SavePlayerStats(*stats);
            }

            return success;
        }

        void SeasonalRewardManager::RecordBossKill(Player* player, bool isDungeonBoss, bool isWorldBoss)
        {
            std::lock_guard<std::recursive_mutex> guard(mutex_);

            // Roll the week first, so a kill early in a new week (before any
            // reward has rolled it) counts toward the new week, not last week's
            // chest.
            if (IsNewWeek(player))
                ResetWeeklyStats(player);

            PlayerSeasonStats* stats = GetOrCreatePlayerStats(player);
            if (!stats)
                return;

            if (isDungeonBoss)
            {
                stats->dungeonBossesKilled++;
                stats->weeklyDungeonBossesKilled++;
            }
            if (isWorldBoss)
                stats->worldBossesKilled++;

            stats->lastUpdated = time(nullptr);
            SavePlayerStats(*stats);
        }

        // =====================================================================
        // Weekly Cap Management
        // =====================================================================

        bool SeasonalRewardManager::CheckWeeklyCap(Player* player, uint32& tokens, uint32& essence)
        {
            std::lock_guard<std::recursive_mutex> guard(mutex_);

            if (!player)
                return false;

            // Check if new week
            if (IsNewWeek(player))
            {
                ResetWeeklyStats(player);
            }

            PlayerSeasonStats* stats = GetPlayerStats(player->GetGUID().GetCounter());
            if (!stats)
                return true; // No stats yet, allow reward

            // Check token cap
            if (config_.weeklyTokenCap > 0 && stats->weeklyTokensEarned + tokens > config_.weeklyTokenCap)
            {
                uint32 remaining = config_.weeklyTokenCap > stats->weeklyTokensEarned ?
                    config_.weeklyTokenCap - stats->weeklyTokensEarned : 0;
                tokens = remaining;
            }

            // Check essence cap
            if (config_.weeklyEssenceCap > 0 && stats->weeklyEssenceEarned + essence > config_.weeklyEssenceCap)
            {
                uint32 remaining = config_.weeklyEssenceCap > stats->weeklyEssenceEarned ?
                    config_.weeklyEssenceCap - stats->weeklyEssenceEarned : 0;
                essence = remaining;
            }

            return (tokens > 0 || essence > 0);
        }

        time_t SeasonalRewardManager::GetCurrentWeekTimestamp() const
        {
            return static_cast<time_t>(DarkChaos::Seasons::GetVaultWeekStartTimestamp());
        }

        bool SeasonalRewardManager::IsNewWeek(Player* player)
        {
            std::lock_guard<std::recursive_mutex> guard(mutex_);

            if (!player)
                return false;

            PlayerSeasonStats* stats = GetPlayerStats(player->GetGUID().GetCounter());
            if (!stats)
                return true; // No stats = treat as new week

            time_t currentWeek = GetCurrentWeekTimestamp();
            return currentWeek > stats->lastWeeklyReset;
        }

        void SeasonalRewardManager::ResetWeeklyStats(Player* player)
        {
            std::lock_guard<std::recursive_mutex> guard(mutex_);

            if (!player)
                return;

            PlayerSeasonStats* stats = GetOrCreatePlayerStats(player);
            if (!stats)
                return;

            // Archive previous week, unless nothing happened in it. dungeons_completed is the
            // week's own boss count (it used to be the season total).
            if (stats->weeklyTokensEarned || stats->weeklyEssenceEarned || stats->weeklyDungeonBossesKilled)
            {
                std::string sql = Acore::StringFormat("INSERT INTO dc_player_weekly_cap_snapshot "
                    "(player_guid, season_id, week_timestamp, tokens_earned, essence_earned, dungeons_completed) "
                    "VALUES ({}, {}, {}, {}, {}, {}) "
                    "ON DUPLICATE KEY UPDATE "
                    "tokens_earned = VALUES(tokens_earned), "
                    "essence_earned = VALUES(essence_earned), "
                    "dungeons_completed = VALUES(dungeons_completed)",
                    stats->playerGuid, stats->seasonId, stats->lastWeeklyReset,
                    stats->weeklyTokensEarned, stats->weeklyEssenceEarned, stats->weeklyDungeonBossesKilled);
                CharacterDatabase.Execute(sql.c_str());
            }

            // Generate weekly chest before reset
            GenerateWeeklyChest(player);

            // Reset weekly counters
            stats->weeklyTokensEarned = 0;
            stats->weeklyEssenceEarned = 0;
            stats->weeklyDungeonBossesKilled = 0;
            stats->lastWeeklyReset = GetCurrentWeekTimestamp();
            stats->lastUpdated = time(nullptr);

            SavePlayerStats(*stats);

            LOG_DEBUG("module.dc", "[SeasonalRewards] Reset weekly stats for player {}", player->GetName());
        }

        // =====================================================================
        // Weekly Chest System
        // =====================================================================

        void SeasonalRewardManager::GenerateWeeklyChest(Player* player)
        {
            std::lock_guard<std::recursive_mutex> guard(mutex_);

            if (!player)
                return;

            PlayerSeasonStats* stats = GetPlayerStats(player->GetGUID().GetCounter());
            if (!stats)
                return;

            // Calculate chest rewards (10% of previous week earnings)
            uint32 bonusTokens = static_cast<uint32>(stats->weeklyTokensEarned * 0.1f);
            uint32 bonusEssence = static_cast<uint32>(stats->weeklyEssenceEarned * 0.1f);

            if (bonusTokens == 0 && bonusEssence == 0)
                return; // No activity last week

            // Slots unlock on the dungeon and raid bosses killed in that same
            // week (1 / 4 / 10). This read the season total before, which
            // only ever moved for the few bosses with a seasonal reward row.
            uint8 slotsUnlocked = 0;
            if (stats->weeklyDungeonBossesKilled >= 1) slotsUnlocked = 1;
            if (stats->weeklyDungeonBossesKilled >= 4) slotsUnlocked = 2;
            if (stats->weeklyDungeonBossesKilled >= 10) slotsUnlocked = 3;

            // No slot, no chest. A row of zeroes used to be stored here every
            // week for every character with any seasonal income, and the login
            // notice then sent the player to claim it.
            if (slotsUnlocked == 0)
                return;

            WeeklyChest chest;
            chest.playerGuid = player->GetGUID().GetCounter();
            chest.seasonId = config_.activeSeason;
            chest.weekTimestamp = stats->lastWeeklyReset;
            chest.slotsUnlocked = slotsUnlocked;

            // Distribute rewards across slots
            if (slotsUnlocked >= 1)
            {
                chest.slot1Tokens = bonusTokens / 3;
                chest.slot1Essence = bonusEssence / 3;
            }
            if (slotsUnlocked >= 2)
            {
                chest.slot2Tokens = bonusTokens / 3;
                chest.slot2Essence = bonusEssence / 3;
            }
            if (slotsUnlocked >= 3)
            {
                chest.slot3Tokens = bonusTokens - (chest.slot1Tokens + chest.slot2Tokens);
                chest.slot3Essence = bonusEssence - (chest.slot1Essence + chest.slot2Essence);
            }

            // A slot share can round down to nothing (e.g. 2 tokens split three
            // ways); such a chest would pay nothing either.
            if (chest.slot1Tokens + chest.slot2Tokens + chest.slot3Tokens == 0
                && chest.slot1Essence + chest.slot2Essence + chest.slot3Essence == 0)
                return;

            // Save to database. IGNORE: (player, season, week) is unique, and a
            // chest for that week already stored stays as it was.
            std::string sql = Acore::StringFormat("INSERT IGNORE INTO dc_player_seasonal_chests "
                "(player_guid, season_id, week_timestamp, slot1_tokens, slot1_essence, slot2_tokens, slot2_essence, "
                "slot3_tokens, slot3_essence, slots_unlocked, collected) "
                "VALUES ({}, {}, {}, {}, {}, {}, {}, {}, {}, {}, 0)",
                chest.playerGuid, chest.seasonId, chest.weekTimestamp,
                chest.slot1Tokens, chest.slot1Essence, chest.slot2Tokens, chest.slot2Essence,
                chest.slot3Tokens, chest.slot3Essence, chest.slotsUnlocked);
            CharacterDatabase.Execute(sql.c_str());

            weeklyChests_[chest.playerGuid] = chest;

            LOG_DEBUG("module.dc", "[SeasonalRewards] Generated weekly chest for player {} with {} slots",
                player->GetName(), slotsUnlocked);
        }

        bool SeasonalRewardManager::CollectWeeklyChest(Player* player)
        {
            std::lock_guard<std::recursive_mutex> guard(mutex_);

            if (!player)
                return false;

            WeeklyChest* chest = GetWeeklyChest(player);
            if (!chest || chest->collected)
                return false;

            // Award chest contents
            uint32 totalTokens = chest->slot1Tokens + chest->slot2Tokens + chest->slot3Tokens;
            uint32 totalEssence = chest->slot1Essence + chest->slot2Essence + chest->slot3Essence;

            if (!PayWeeklyChest(player, totalTokens, totalEssence, 0))
                return false;

            // Mark as collected
            chest->collected = true;
            std::string sql = Acore::StringFormat("UPDATE dc_player_seasonal_chests SET collected = 1, "
                "collected_at = CURRENT_TIMESTAMP "
                "WHERE player_guid = {} AND season_id = {} AND week_timestamp = {} AND collected = 0",
                chest->playerGuid, chest->seasonId, chest->weekTimestamp);
            CharacterDatabase.Execute(sql.c_str());

            ChatHandler(player->GetSession()).PSendSysMessage("|cff00ff00Weekly chest collected! Received {} tokens and {} essence.|r",
                totalTokens, totalEssence);

            return true;
        }

        bool SeasonalRewardManager::PayWeeklyChest(Player* player, uint32 tokens, uint32 essence, uint32 chestId)
        {
            if (!config_.enabled || !player)
                return false;

            if (tokens == 0 && essence == 0)
                return true;

            auto* distributor = DarkChaos::CrossSystem::GetRewardDistributor();
            // DistributeItem mails what does not fit in the bags.
            if (tokens > 0 && !distributor->DistributeItem(player, config_.tokenItemId, tokens,
                    DarkChaos::CrossSystem::SystemId::SeasonalRewards, "WeeklyChest"))
                return false;

            if (essence > 0 && !distributor->DistributeItem(player, config_.essenceItemId, essence,
                    DarkChaos::CrossSystem::SystemId::SeasonalRewards, "WeeklyChest"))
            {
                // The tokens are already out; report the shortfall rather than
                // failing the claim and letting it pay the tokens again.
                LOG_ERROR("module.dc", "[SeasonalRewards] Weekly chest {} for player {}: {} essence could not be "
                    "delivered after {} tokens were", chestId, player->GetGUID().ToString(), essence, tokens);
            }

            if (config_.logTransactions)
            {
                RewardTransaction trans;
                trans.playerGuid = player->GetGUID().GetCounter();
                trans.seasonId = config_.activeSeason;
                trans.source = "WeeklyChest";
                trans.sourceId = chestId;
                trans.tokensAwarded = tokens;
                trans.essenceAwarded = essence;
                trans.timestamp = time(nullptr);
                LogTransaction(trans);
            }

            NotifyPlayer(player, tokens, essence, "your weekly chest");
            return true;
        }

        void SeasonalRewardManager::ForgetWeeklyChest(uint32 playerGuid)
        {
            std::lock_guard<std::recursive_mutex> guard(mutex_);
            weeklyChests_.erase(playerGuid);
        }

        WeeklyChest* SeasonalRewardManager::GetWeeklyChest(Player* player)
        {
            std::lock_guard<std::recursive_mutex> guard(mutex_);

            if (!player)
                return nullptr;

            uint32 playerGuid = player->GetGUID().GetCounter();
            auto it = weeklyChests_.find(playerGuid);
            if (it != weeklyChests_.end())
                return &it->second;

            // Load from database
            std::string sql = Acore::StringFormat("SELECT week_timestamp, slot1_tokens, slot1_essence, "
                "slot2_tokens, slot2_essence, slot3_tokens, slot3_essence, slots_unlocked, collected "
                "FROM dc_player_seasonal_chests WHERE player_guid = {} AND season_id = {} AND collected = 0 "
                "AND slot1_tokens + slot1_essence + slot2_tokens + slot2_essence + slot3_tokens + slot3_essence > 0 "
                "ORDER BY week_timestamp DESC LIMIT 1",
                playerGuid, config_.activeSeason);

            QueryResult result = CharacterDatabase.Query(sql.c_str());

            if (!result)
                return nullptr;

            Field* fields = result->Fetch();
            WeeklyChest chest;
            chest.playerGuid = playerGuid;
            chest.seasonId = config_.activeSeason;
            chest.weekTimestamp = fields[0].Get<uint32>();
            chest.slot1Tokens = fields[1].Get<uint32>();
            chest.slot1Essence = fields[2].Get<uint32>();
            chest.slot2Tokens = fields[3].Get<uint32>();
            chest.slot2Essence = fields[4].Get<uint32>();
            chest.slot3Tokens = fields[5].Get<uint32>();
            chest.slot3Essence = fields[6].Get<uint32>();
            chest.slotsUnlocked = fields[7].Get<uint8>();
            chest.collected = fields[8].Get<bool>();

            weeklyChests_[playerGuid] = chest;
            return &weeklyChests_[playerGuid];
        }

        // =====================================================================
        // Player Stats Management
        // =====================================================================

        PlayerSeasonStats* SeasonalRewardManager::GetPlayerStats(uint32 playerGuid)
        {
            std::lock_guard<std::recursive_mutex> guard(mutex_);

            auto it = playerStats_.find(playerGuid);
            return (it != playerStats_.end()) ? &it->second : nullptr;
        }

        PlayerSeasonStats* SeasonalRewardManager::GetOrCreatePlayerStats(Player* player)
        {
            std::lock_guard<std::recursive_mutex> guard(mutex_);

            if (!player)
                return nullptr;

            uint32 playerGuid = player->GetGUID().GetCounter();
            PlayerSeasonStats* stats = GetPlayerStats(playerGuid);

            if (!stats)
            {
                // Create new stats
                PlayerSeasonStats newStats;
                newStats.playerGuid = playerGuid;
                newStats.seasonId = config_.activeSeason;
                newStats.lastWeeklyReset = GetCurrentWeekTimestamp();
                newStats.lastUpdated = time(nullptr);

                playerStats_[playerGuid] = newStats;
                SavePlayerStats(newStats);

                return &playerStats_[playerGuid];
            }

            return stats;
        }

        void SeasonalRewardManager::SavePlayerStats(PlayerSeasonStats const& stats)
        {
            std::lock_guard<std::recursive_mutex> guard(mutex_);
            pendingStatSaves_.insert(stats.playerGuid);
        }

        void SeasonalRewardManager::FlushPlayerStats()
        {
            std::lock_guard<std::recursive_mutex> guard(mutex_);

            for (uint32 playerGuid : pendingStatSaves_)
                if (PlayerSeasonStats const* stats = GetPlayerStats(playerGuid))
                    WritePlayerStats(*stats);

            pendingStatSaves_.clear();
        }

        void SeasonalRewardManager::SwitchPlayerStats()
        {
            std::lock_guard<std::recursive_mutex> guard(mutex_);

            FlushPlayerStats();
            playerStats_.clear();
            weeklyChests_.clear();
            LoadPlayerStats();
        }

        // An upsert, not a REPLACE: that resets the columns not named here to their defaults.
        void SeasonalRewardManager::WritePlayerStats(PlayerSeasonStats const& stats)
        {
            static char const* const updateColumns =
                "total_tokens_earned = new.total_tokens_earned, total_essence_earned = new.total_essence_earned, "
                "weekly_tokens_earned = new.weekly_tokens_earned, weekly_essence_earned = new.weekly_essence_earned, "
                "quests_completed = new.quests_completed, creatures_killed = new.creatures_killed, "
                "dungeon_bosses_killed = new.dungeon_bosses_killed, world_bosses_killed = new.world_bosses_killed, "
                "prestige_level = new.prestige_level, last_weekly_reset = new.last_weekly_reset, "
                "last_updated = new.last_updated";

            if (hasWeeklyBossColumn_)
            {
                CharacterDatabase.Execute("INSERT INTO dc_player_seasonal_stats "
                    "(player_guid, season_id, total_tokens_earned, total_essence_earned, "
                    "weekly_tokens_earned, weekly_essence_earned, quests_completed, creatures_killed, "
                    "dungeon_bosses_killed, world_bosses_killed, prestige_level, last_weekly_reset, last_updated, "
                    "weekly_dungeon_bosses_killed) "
                    "VALUES ({}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}) AS new "
                    "ON DUPLICATE KEY UPDATE {}, weekly_dungeon_bosses_killed = new.weekly_dungeon_bosses_killed",
                    stats.playerGuid, stats.seasonId, stats.seasonalTokensEarned, stats.seasonalEssenceEarned,
                    stats.weeklyTokensEarned, stats.weeklyEssenceEarned, stats.questsCompleted, stats.creaturesKilled,
                    stats.dungeonBossesKilled, stats.worldBossesKilled, stats.prestigeLevel,
                    stats.lastWeeklyReset, stats.lastUpdated, stats.weeklyDungeonBossesKilled,
                    updateColumns);  // sql-ok: compile-time column list
                return;
            }

            std::string sql = Acore::StringFormat("INSERT INTO dc_player_seasonal_stats "
                "(player_guid, season_id, total_tokens_earned, total_essence_earned, "
                "weekly_tokens_earned, weekly_essence_earned, quests_completed, creatures_killed, "
                "dungeon_bosses_killed, world_bosses_killed, prestige_level, last_weekly_reset, last_updated) "
                "VALUES ({}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}) AS new ON DUPLICATE KEY UPDATE {}",
                stats.playerGuid, stats.seasonId, stats.seasonalTokensEarned, stats.seasonalEssenceEarned,
                stats.weeklyTokensEarned, stats.weeklyEssenceEarned, stats.questsCompleted, stats.creaturesKilled,
                stats.dungeonBossesKilled, stats.worldBossesKilled, stats.prestigeLevel,
                stats.lastWeeklyReset, stats.lastUpdated, updateColumns);  // sql-ok: compile-time column list
            CharacterDatabase.Execute(sql.c_str());
        }

        // =====================================================================
        // Achievement Tracking
        // =====================================================================

        void SeasonalRewardManager::CheckAchievements(Player* player)
        {
            if (!player || !config_.achievementTracking)
                return;

            PlayerSeasonStats* stats = GetPlayerStats(player->GetGUID().GetCounter());
            if (!stats)
                return;

            // Token milestones (Achievement IDs 11100-11109). 11000-11099 belong to the class pets
            const std::vector<std::pair<uint32, uint32>> tokenMilestones = {
                {11100, 1000}, {11101, 5000}, {11102, 10000}, {11103, 25000}, {11104, 50000},
                {11105, 100000}, {11106, 250000}, {11107, 500000}, {11108, 1000000}, {11109, 2500000}
            };

            for (auto const& [achievementId, threshold] : tokenMilestones)
            {
                if (stats->seasonalTokensEarned >= threshold && !player->HasAchieved(achievementId))
                    GrantAchievement(player, achievementId);
            }

            // Essence milestones (Achievement IDs 11110-11119)
            const std::vector<std::pair<uint32, uint32>> essenceMilestones = {
                {11110, 500}, {11111, 2500}, {11112, 5000}, {11113, 12500}, {11114, 25000},
                {11115, 50000}, {11116, 125000}, {11117, 250000}, {11118, 500000}, {11119, 1250000}
            };

            for (auto const& [achievementId, threshold] : essenceMilestones)
            {
                if (stats->seasonalEssenceEarned >= threshold && !player->HasAchieved(achievementId))
                    GrantAchievement(player, achievementId);
            }
        }

        void SeasonalRewardManager::GrantAchievement(Player* player, uint32 achievementId)
        {
            if (!player)
                return;

            AchievementEntry const* achievement = sAchievementMgr->GetAchievement(achievementId);
            if (!achievement)
            {
                bool shouldLogMissingTemplate = false;
                {
                    std::lock_guard<std::mutex> guard(sMissingAchievementTemplatesLock);
                    shouldLogMissingTemplate = sMissingAchievementTemplates.insert(achievementId).second;
                }

                if (shouldLogMissingTemplate)
                    LOG_ERROR("module.dc", "[SeasonalRewards] Missing achievement template {} (first occurrence)", achievementId);
                return;
            }

            player->CompletedAchievement(achievement);
            LOG_DEBUG("module.dc", "[SeasonalRewards] Granted achievement {} to player {}", achievementId, player->GetName());
        }

        // =====================================================================
        // Admin Commands
        // =====================================================================

        void SeasonalRewardManager::ResetPlayerSeason(Player* player)
        {
            std::lock_guard<std::recursive_mutex> guard(mutex_);

            if (!player)
                return;

            uint32 playerGuid = player->GetGUID().GetCounter();

            // Not saved again behind the delete below.
            pendingStatSaves_.erase(playerGuid);

            // Archive then delete atomically - both must succeed together or neither applies,
            // otherwise a crash between the two calls could lose or duplicate the stats row.
            SQLTransaction trans = CharacterDatabase.BeginTransaction();

            // Columns by name: the two tables differ, and a SELECT * failed and rolled the delete back.
            // The history keeps one row per player and season, the latest reset.
            trans->Append("REPLACE INTO dc_player_seasonal_stats_history "
                "(player_guid, season_id, total_tokens_earned, total_essence_earned, weekly_tokens_earned, "
                "weekly_essence_earned, quests_completed, creatures_killed, dungeon_bosses_killed, "
                "world_bosses_killed, prestige_level, last_weekly_reset, last_updated) "
                "SELECT player_guid, season_id, total_tokens_earned, total_essence_earned, weekly_tokens_earned, "
                "weekly_essence_earned, quests_completed, creatures_killed, dungeon_bosses_killed, "
                "world_bosses_killed, prestige_level, last_weekly_reset, last_updated "
                "FROM dc_player_seasonal_stats WHERE player_guid = {} AND season_id = {}",
                playerGuid, config_.activeSeason);

            trans->Append("DELETE FROM dc_player_seasonal_stats WHERE player_guid = {} AND season_id = {}",
                playerGuid, config_.activeSeason);

            CharacterDatabase.CommitTransaction(trans);

            // Remove from cache
            playerStats_.erase(playerGuid);
            weeklyChests_.erase(playerGuid);

            LOG_INFO("module.dc", "[SeasonalRewards] Reset season data for player {}", player->GetName());
        }

        void SeasonalRewardManager::SetActiveSeason(uint32 seasonId)
        {
            std::lock_guard<std::recursive_mutex> guard(mutex_);

            if (config_.activeSeason != seasonId)
            {
                config_.activeSeason = seasonId;
                SwitchPlayerStats();
            }
            Initialize();
            LOG_INFO("module.dc", "[SeasonalRewards] Active season changed to {}", seasonId);
        }

        void SeasonalRewardManager::SetMultiplier(std::string const& type, float value)
        {
            if (type == "quest")
                config_.questMultiplier = value;
            else if (type == "creature")
                config_.creatureMultiplier = value;
            else if (type == "worldboss")
                config_.worldBossMultiplier = value;
            else if (type == "event")
                config_.eventBossMultiplier = value;

            LOG_INFO("module.dc", "[SeasonalRewards] Set {} multiplier to {}", type, value);
        }

        // =====================================================================
        // Periodic Tasks
        // =====================================================================

        void SeasonalRewardManager::CheckWeeklyReset()
        {
            time_t now = time(nullptr);
            tm const timeInfo = Acore::Time::TimeBreakdown(now);

            // Check if we're at reset time (Tuesday 3 PM by default)
            if (timeInfo.tm_wday == config_.resetDay &&
                timeInfo.tm_hour == config_.resetHour &&
                now - lastWeeklyCheck_ > 3600) // Don't check more than once per hour
            {
                LOG_INFO("module.dc", "[SeasonalRewards] Weekly reset triggered!");

                // Process all loaded players
                // Note: This only affects online players. Offline players will be reset on login.
                lastWeeklyCheck_ = now;
            }
        }

        void SeasonalRewardManager::Update(uint32 diff)
        {
            saveTimer_ += diff;
            if (saveTimer_ >= IN_MILLISECONDS)
            {
                saveTimer_ = 0;
                FlushPlayerStats();
            }

            if (!config_.enabled)
                return;

            updateTimer_ += diff;

            // Check weekly reset every minute
            if (updateTimer_ >= 60000)
            {
                CheckWeeklyReset();
                updateTimer_ = 0;
            }
        }

        // =====================================================================
        // Transaction Logging
        // =====================================================================

        void SeasonalRewardManager::LogTransaction(RewardTransaction const& transaction)
        {
            std::string transactionType = "manual";
            if (transaction.source == "Quest")
                transactionType = "quest";
            else if (transaction.source == "WeeklyChest")
                transactionType = "chest";
            else if (transaction.source == "DungeonBoss" || transaction.source == "WorldBoss" || transaction.source == "Creature")
                transactionType = "creature";

            std::string sql = Acore::StringFormat("INSERT INTO dc_reward_transactions "
                "(player_guid, season_id, transaction_type, source_id, source_name, reward_type, token_amount, essence_amount, transaction_at) "
                "VALUES ({}, {}, '{}', {}, '{}', {}, {}, {}, {})",
                transaction.playerGuid, transaction.seasonId, transactionType,
                transaction.sourceId, transaction.source,
                (transaction.tokensAwarded > 0 && transaction.essenceAwarded > 0) ? 3 : (transaction.tokensAwarded > 0 ? 1 : 2),
                transaction.tokensAwarded, transaction.essenceAwarded,
                transaction.timestamp);
            CharacterDatabase.Execute(sql.c_str());
        }

        std::vector<RewardTransaction> SeasonalRewardManager::GetPlayerTransactions(uint32 playerGuid, uint32 limit)
        {
            std::vector<RewardTransaction> transactions;

            std::string sql = Acore::StringFormat("SELECT season_id, transaction_type, source_id, token_amount, "
                "essence_amount, transaction_at FROM dc_reward_transactions WHERE player_guid = {} "
                "ORDER BY transaction_at DESC LIMIT {}",
                playerGuid, limit);

            QueryResult result = CharacterDatabase.Query(sql.c_str());

            if (!result)
                return transactions;

            do
            {
                Field* fields = result->Fetch();
                RewardTransaction trans;
                trans.playerGuid = playerGuid;
                trans.seasonId = fields[0].Get<uint32>();
                trans.source = fields[1].Get<std::string>();
                trans.sourceId = fields[2].Get<uint32>();
                trans.tokensAwarded = fields[3].Get<uint32>();
                trans.essenceAwarded = fields[4].Get<uint32>();
                trans.timestamp = fields[5].Get<uint32>();

                transactions.push_back(trans);
            } while (result->NextRow());

            return transactions;
        }

        // =====================================================================
        // SeasonalParticipant Interface Implementation
        // =====================================================================

        void SeasonalRewardManager::OnSeasonStart(uint32 season_id)
        {
            LOG_INFO("module.dc", ">> [SeasonalRewards] Season {} started - initializing reward system", season_id);

            // Update active season. The stats in memory belong to the old one and would keep
            // collecting its tokens and weekly caps.
            if (config_.activeSeason != season_id)
            {
                std::lock_guard<std::recursive_mutex> guard(mutex_);
                config_.activeSeason = season_id;
                SwitchPlayerStats();
            }

            // Reload reward definitions for new season
            questRewards_.clear();
            creatureRewards_.clear();
            Initialize();

            LOG_INFO("module.dc", ">> [SeasonalRewards] Season {} initialization complete", season_id);
        }

        void SeasonalRewardManager::OnSeasonEnd(uint32 season_id)
        {
            LOG_INFO("module.dc", ">> [SeasonalRewards] Season {} ending - finalizing rewards", season_id);

            // Generate final weekly chests for all active players
            for (auto& [playerGuid, stats] : playerStats_)
            {
                if (stats.seasonId == season_id)
                {
                    // Final chest generation would happen here
                    LOG_DEBUG("module.dc", ">> [SeasonalRewards] Finalizing season {} for player {}", season_id, playerGuid);
                }
            }

            LOG_INFO("module.dc", ">> [SeasonalRewards] Season {} finalization complete", season_id);
        }

        void SeasonalRewardManager::OnPlayerSeasonChange(uint32 player_guid, uint32 old_season, uint32 new_season)
        {
            std::lock_guard<std::recursive_mutex> guard(mutex_);

            LOG_INFO("module.dc", ">> [SeasonalRewards] Player {} transitioning from season {} to {}",
                player_guid, old_season, new_season);

            // Archive old season stats
            auto statsIt = playerStats_.find(player_guid);
            if (statsIt != playerStats_.end() && statsIt->second.seasonId == old_season)
            {
                // Right away: the entry is replaced below, and the row has its own season_id
                WritePlayerStats(statsIt->second);
            }

            // Initialize new season stats
            PlayerSeasonStats newStats;
            newStats.playerGuid = player_guid;
            newStats.seasonId = new_season;
            newStats.lastWeeklyReset = time(nullptr);
            newStats.lastUpdated = time(nullptr);

            playerStats_[player_guid] = newStats;
            SavePlayerStats(newStats);

            LOG_INFO("module.dc", ">> [SeasonalRewards] Player {} season transition complete", player_guid);
        }

        bool SeasonalRewardManager::ValidateSeasonTransition(uint32 /*player_guid*/, uint32 /*season_id*/)
        {
            // No special validation needed for reward system
            // Players can transition freely
            return true;
        }

        bool SeasonalRewardManager::InitializeForSeason(uint32 season_id)
        {
            LOG_INFO("module.dc", ">> [SeasonalRewards] Initializing system for season {}", season_id);

            config_.activeSeason = season_id;

            // Load reward definitions for this season
            questRewards_.clear();
            creatureRewards_.clear();

            std::string questSql = Acore::StringFormat(
                "SELECT quest_id, token_reward, essence_reward FROM dc_seasonal_quest_rewards WHERE season_id = {}",
                season_id);
            QueryResult questResult = WorldDatabase.Query(questSql.c_str());
            if (questResult)
            {
                uint32 count = 0;
                do
                {
                    Field* fields = questResult->Fetch();
                    questRewards_[fields[0].Get<uint32>()] = {fields[1].Get<uint32>(), fields[2].Get<uint32>()};
                    count++;
                } while (questResult->NextRow());
                LOG_INFO("module.dc", ">> [SeasonalRewards] Loaded {} quest rewards for season {}", count, season_id);
            }

            std::string creatureSql = Acore::StringFormat(
                "SELECT creature_entry, token_reward, essence_reward FROM dc_seasonal_creature_rewards WHERE season_id = {}",
                season_id);
            QueryResult creatureResult = WorldDatabase.Query(creatureSql.c_str());
            if (creatureResult)
            {
                uint32 count = 0;
                do
                {
                    Field* fields = creatureResult->Fetch();
                    creatureRewards_[fields[0].Get<uint32>()] = {fields[1].Get<uint32>(), fields[2].Get<uint32>()};
                    count++;
                } while (creatureResult->NextRow());
                LOG_INFO("module.dc", ">> [SeasonalRewards] Loaded {} creature rewards for season {}", count, season_id);
            }

            return true;
        }

        bool SeasonalRewardManager::CleanupFromSeason(uint32 season_id)
        {
            std::lock_guard<std::recursive_mutex> guard(mutex_);

            LOG_INFO("module.dc", ">> [SeasonalRewards] Cleaning up season {}", season_id);

            // Save all player stats for this season
            for (auto& [playerGuid, stats] : playerStats_)
            {
                if (stats.seasonId == season_id)
                {
                    WritePlayerStats(stats);
                }
            }

            // Clear cached reward definitions
            questRewards_.clear();
            creatureRewards_.clear();

            LOG_INFO("module.dc", ">> [SeasonalRewards] Season {} cleanup complete", season_id);
            return true;
        }

        // =====================================================================
        // Internal Helpers
        // =====================================================================

        void SeasonalRewardManager::NotifyPlayer(Player* player, uint32 tokens, uint32 essence, std::string const& source)
        {
            // Chat notification. (The comment that used to sit here promised an Eluna AIO
            // bridge would take this over; AIO is gone, so chat is the final behaviour --
            // route through the native addon protocol if a richer UI is ever wanted.)
            if (tokens > 0 && essence > 0)
            {
                ChatHandler(player->GetSession()).PSendSysMessage(
                    "|cff00ff00[Seasonal Reward]|r Earned |cffffd700{} tokens|r and |cff00ffff{} essence|r from {}!",
                    tokens, essence, source);
            }
            else if (tokens > 0)
            {
                ChatHandler(player->GetSession()).PSendSysMessage(
                    "|cff00ff00[Seasonal Reward]|r Earned |cffffd700{} tokens|r from {}!",
                    tokens, source);
            }
            else if (essence > 0)
            {
                ChatHandler(player->GetSession()).PSendSysMessage(
                    "|cff00ff00[Seasonal Reward]|r Earned |cff00ffff{} essence|r from {}!",
                    essence, source);
            }
        }

    } // namespace SeasonalRewards
} // namespace DarkChaos
