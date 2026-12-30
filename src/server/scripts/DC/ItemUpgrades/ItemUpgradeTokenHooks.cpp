/*
 * DarkChaos Item Upgrade - Token System Hooks
 *
 * This file implements server event hooks to award upgrade tokens and artifact essence
 * to players through various gameplay activities:
 * - Quest completion
 * - Creature kills (dungeon/raid/world bosses)
 * - PvP kills
 * - Achievements
 * - Battleground wins
 *
 * Author: DarkChaos Development Team
 * Date: November 4, 2025
 */

#include "ScriptMgr.h"
#include "Player.h"
#include "AchievementMgr.h"
#include "Battleground.h"
#include "Creature.h"
#include "Formulas.h"
#include "Quests/QuestDef.h"
#include "Log.h"
#include "Chat.h"
#include "Config.h"
#include "GameTime.h"
#include "Map.h"
#include "World.h"
#include "WorldSession.h"
#include "DC/CrossSystem/SeasonResolver.h"
#include "DC/CrossSystem/CrossSystemUtilities.h"
#include "DC/CrossSystem/CrossSystemWorldBossMgr.h"
#include "DC/Seasons/DCWeeklyResetHub.h"
#include "DC/AddonExtension/dc_addon_namespace.h"
#include "DatabaseEnv.h"
#include "StringFormat.h"
#include "Common.h"
#include <algorithm>
#include <limits>
#include <mutex>
#include <sstream>
#include <unordered_map>
#include <unordered_set>

namespace DarkChaos
{
    namespace ItemUpgrade
    {
        // =====================================================================
        // Constants for Token Rewards
        // =====================================================================

    [[maybe_unused]] static const uint32 DAILY_QUEST_CAP = 100;

        // ---------------------------------------------------------------------
        // Reward rates
        //
        // These were hardcoded constants, so every rebalance meant a rebuild.
        // They are config-backed now and read per award, which makes them live:
        // `.reload config` retunes the economy without restarting the world.
        //
        // Sizing note, for whoever changes these next. A full ~16-slot set costs
        // 3,360 tokens at tier 1 (10+20+..+60 per slot) and 28,800 at tier 2
        // (15+30+..+225 per slot). Divide by DarkChaos.Seasonal.WeeklyTokenCap to
        // get the weeks-to-max a capped character needs; that is the number worth
        // targeting, because the cap -- not these rates -- is what bounds income
        // for anyone who plays regularly.
        // ---------------------------------------------------------------------

        static uint32 RewardOption(char const* name, uint32 fallback)
        {
            return sConfigMgr->GetOption<uint32>(name, fallback);
        }

        // Quest reward tier: base tokens awarded for quest completion. Kept
        // modest because CalculateQuestReward multiplies it by the level scaling
        // (1 + level/LevelDivisor), which is already ~7.4x at level 255.
        static uint32 QuestRewardBase() { return RewardOption("ItemUpgrade.Reward.QuestBase", 15); }

        static float QuestScalingFactor()
        {
            return sConfigMgr->GetOption<float>("ItemUpgrade.Reward.QuestDifficultyScale", 0.5f);
        }

        // Creature kill rewards.
        static uint32 DungeonTrashReward() { return RewardOption("ItemUpgrade.Reward.DungeonTrash", 10); }
        static uint32 DungeonBossReward() { return RewardOption("ItemUpgrade.Reward.DungeonBoss", 60); }
        static uint32 DungeonBossEssence() { return RewardOption("ItemUpgrade.Reward.DungeonBossEssence", 10); }
        static uint32 RaidTrashReward() { return RewardOption("ItemUpgrade.Reward.RaidTrash", 20); }
        static uint32 RaidBossReward() { return RewardOption("ItemUpgrade.Reward.RaidBoss", 125); }
        static uint32 RaidBossEssence() { return RewardOption("ItemUpgrade.Reward.RaidBossEssence", 25); }
        static uint32 WorldBossReward() { return RewardOption("ItemUpgrade.Reward.WorldBoss", 250); }
        static uint32 WorldBossEssence() { return RewardOption("ItemUpgrade.Reward.WorldBossEssence", 50); }

        // PvP rewards
        static uint32 PvpKillReward() { return RewardOption("ItemUpgrade.Reward.PvpKill", 25); }

        // Creatures below this level never pay out.
        //
        // This was a hardcoded 50, which meant a dead zone covering most of the
        // realm: a level-30 character grinds level-30 mobs, so the kill hook paid
        // it nothing and quests were its only income. A relative "is this grey for
        // the player" rule is the usual fix, but it does not work here -- creature
        // templates top out at level 160 while players reach 255, whose grey level
        // is 246, so it would zero out max-level income instead. Hence a low
        // absolute floor: it keeps starter-zone trivia worthless without excluding
        // everyone who is still levelling.
        static uint32 MinRewardedCreatureLevel()
        {
            return RewardOption("ItemUpgrade.Reward.MinCreatureLevel", 10);
        }

    [[maybe_unused]] static const float PVP_LEVEL_SCALING = 1.0f;

        // Battleground rewards
    [[maybe_unused]] static const uint32 BATTLEGROUND_WIN_REWARD = 25;
    [[maybe_unused]] static const uint32 BATTLEGROUND_LOSS_REWARD = 5;

        // Achievement essence rewards
        static const uint32 ACHIEVEMENT_ESSENCE_REWARD = 50;

        // =====================================================================
        // Helper Functions
        // =====================================================================

        static uint32 GetLogSamplePct(char const* option, uint32 defaultValue)
        {
            int32 value = sConfigMgr->GetOption<int32>(option, static_cast<int32>(defaultValue));
            if (value < 0)
                value = 0;
            if (value > 100)
                value = 100;
            return static_cast<uint32>(value);
        }

        static uint32 GetLogMinIntervalMs(char const* option, uint32 defaultValue)
        {
            int32 value = sConfigMgr->GetOption<int32>(option, static_cast<int32>(defaultValue));
            return value > 0 ? static_cast<uint32>(value) : 0u;
        }

        static bool ShouldEmitTokenLog(char const* samplePctOption, char const* minIntervalOption,
                                       uint32 defaultSamplePct, uint32 defaultMinIntervalMs)
        {
            uint32 samplePct = GetLogSamplePct(samplePctOption, defaultSamplePct);
            if (samplePct == 0)
                return false;

            uint32 minIntervalMs = GetLogMinIntervalMs(minIntervalOption, defaultMinIntervalMs);
            if (minIntervalMs > 0)
            {
                static std::mutex s_logThrottleMutex;
                static std::unordered_map<char const*, uint64> s_nextAllowedLogMs;

                uint64 nowMs = GameTime::GetGameTimeMS().count();

                std::lock_guard<std::mutex> guard(s_logThrottleMutex);
                uint64& nextAllowed = s_nextAllowedLogMs[minIntervalOption];
                if (nowMs < nextAllowed)
                    return false;

                nextAllowed = nowMs + minIntervalMs;
            }

            if (samplePct >= 100)
                return true;

            return urand(1, 100) <= samplePct;
        }

        static bool TryClaimArtifactAchievement(uint32 playerGuid, uint32 achievementId)
        {
            static std::mutex s_claimMutex;
            static std::unordered_map<uint64, uint64> s_claimedUntilMs;

            uint64 claimKey = (uint64(playerGuid) << 32) | uint64(achievementId);
            uint32 cacheTtlMs = GetLogMinIntervalMs("ItemUpgrade.Perf.AchievementClaimCacheMs", 5000);
            uint64 nowMs = GameTime::GetGameTimeMS().count();

            // The claim is noted before the read below, so the lock is not held during a database round
            // trip: every map thread that completes an achievement comes through here.
            if (cacheTtlMs > 0)
            {
                std::lock_guard<std::mutex> guard(s_claimMutex);

                auto cached = s_claimedUntilMs.find(claimKey);
                if (cached != s_claimedUntilMs.end())
                {
                    if (nowMs < cached->second)
                        return false;

                    s_claimedUntilMs.erase(cached);
                }

                if (s_claimedUntilMs.size() > 4096)
                {
                    for (auto it = s_claimedUntilMs.begin(); it != s_claimedUntilMs.end();)
                    {
                        it = (nowMs >= it->second) ? s_claimedUntilMs.erase(it) : std::next(it);
                    }
                }

                s_claimedUntilMs[claimKey] = nowMs + cacheTtlMs;
            }

            QueryResult existing = CharacterDatabase.Query(
                "SELECT 1 FROM dc_player_artifact_discoveries "
                "WHERE player_guid = {} AND artifact_id = {} LIMIT 1",
                playerGuid, achievementId);

            if (existing)
                return false;

            CharacterDatabase.Execute(
                "INSERT IGNORE INTO dc_player_artifact_discoveries (player_guid, artifact_id, discovery_type, discovered_at) "
                "VALUES ({}, {}, 'event', NOW())",
                playerGuid, achievementId);
            return true;
        }

        // Get quest difficulty tier (0 = trivial, 1 = easy, 2 = normal, 3 = hard, 4 = legendary)
        //
        // quest_level is int32 on purpose: Quest::GetQuestLevel() returns int32
        // and a scaling quest carries -1. Taking it as uint32 made -1 wrap to
        // 0xFFFFFFFF, `quest_level + 5` overflow back to 4, and every such
        // quest score "trivial" (0 tokens). It also removes the matching
        // underflow on the `quest_level - 5` branch for level 1-4 quests.
        static uint8 GetQuestDifficultyTier(int32 quest_level, uint8 player_level)
        {
            int32 const level = int32(player_level);

            if (level >= quest_level + 5)
                return 0;  // Trivial
            else if (level >= quest_level + 3)
                return 1;  // Easy
            else if (level >= quest_level)
                return 2;  // Normal
            else if (level >= quest_level - 5)
                return 3;  // Hard
            else
                return 4;  // Legendary
        }

        // Calculate quest token reward based on quest level and player level
        static uint32 CalculateQuestReward(int32 quest_level, uint8 player_level)
        {
            // QuestLevel -1 means "scales to whoever is doing it" -- resolve it
            // to the player's level exactly like Quest::XPValue does, so scaled
            // quests are graded Normal instead of silently paying nothing.
            if (quest_level <= 0)
                quest_level = int32(player_level);

            uint8 difficulty = GetQuestDifficultyTier(quest_level, player_level);
            if (difficulty == 0)
                return 0;  // Trivial quests don't reward tokens

            float reward = QuestRewardBase() * (1.0f + (difficulty - 1) * QuestScalingFactor());

            // Level scaling: upgrade costs climb steeply with tier (210 tokens
            // to max a level-80 leveling piece vs 5,500 for a Hyjal-band one),
            // so a flat per-quest payout is worth progressively less the higher
            // you go. Divisor 0 disables scaling and restores the flat rate.
            int32 const divisor = sConfigMgr->GetOption<int32>("ItemUpgrade.QuestReward.LevelDivisor", 40);
            if (divisor > 0)
                reward *= 1.0f + (float(player_level) / float(divisor));

            return uint32(reward);
        }

        // True when the quest hands the upgrade token over itself (a visible
        // "You will receive" reward). Those quests must NOT also be paid by
        // this hook or the player is rewarded twice for one turn-in. Checked
        // against the quest's own reward lists rather than an id list, so any
        // future quest that bakes tokens in is handled automatically.
        static bool QuestGrantsTokenDirectly(Quest const* quest)
        {
            uint32 const tokenId = GetUpgradeTokenItemId();
            if (!tokenId)
                return false;

            for (uint8 i = 0; i < QUEST_REWARDS_COUNT; ++i)
                if (quest->RewardItemId[i] == tokenId)
                    return true;

            for (uint8 i = 0; i < QUEST_REWARD_CHOICES_COUNT; ++i)
                if (quest->RewardChoiceItemId[i] == tokenId)
                    return true;

            return false;
        }

        // Determine if creature is a boss (based on rank)
        static bool IsCreatureBoss(Creature const* creature)
        {
            if (!creature)
                return false;

            CreatureTemplate const* cTemplate = creature->GetCreatureTemplate();
            if (!cTemplate)
                return false;

            // Rank 1 = Normal, 2 = Elite, 3 = Rare Elite, 4 = Boss/Raid Boss
            return cTemplate->rank >= CREATURE_ELITE_RARE;
        }

        // Determine dungeon/raid type from creature info
        static bool IsRaidCreature(Creature const* creature)
        {
            if (!creature)
                return false;

            Map const* map = creature->GetMap();
            return map && map->IsRaid();
        }

        // Log token transaction to database
        static void LogTokenTransaction(uint32 player_guid, char const* transaction_type,
                                       char const* reason, int32 token_change, int32 essence_change)
        {
            if (token_change == 0 && essence_change == 0)
                return;

            // Determine currency type based on what changed
            char const* currency_type = (essence_change != 0) ? "artifact_essence" : "upgrade_token";
            uint32 amount = (essence_change != 0) ? std::abs(essence_change) : std::abs(token_change);

            // Copy and sanitize free-form strings before embedding into SQL
            std::string safeTransaction = transaction_type ? transaction_type : "";
            std::string safeReason = reason ? reason : "";
            CleanStringForMysqlQuery(safeTransaction);
            CleanStringForMysqlQuery(safeReason);

            CharacterDatabase.Execute(
                "INSERT INTO dc_token_transaction_log (player_guid, currency_type, amount, transaction_type, reason) "
                "VALUES ({}, '{}', {}, '{}', '{}')",
                player_guid, currency_type, amount, safeTransaction, safeReason);
        }

        // =====================================================================
        // Weekly Token Cap
        // =====================================================================
        //
        // The currency is item-based now, so there is no balance row to read a
        // weekly counter off: `dc_player_upgrade_tokens.weekly_earned` is dead
        // (nothing writes it -- see DCWeeklyResetHub::ResetItemUpgradeWeeklyEarned).
        //
        // No new table is needed, though. Every award path below already writes
        // an audit row via LogTokenTransaction(), so `dc_token_transaction_log`
        // IS the weekly-earned ledger -- it carries player_guid, currency_type,
        // amount and created_at, and is indexed on player_guid and created_at.
        //
        // That table cannot be queried on the award path itself: OnCreatureKill
        // fires for every elite kill, and a synchronous SELECT there would put a
        // DB round-trip in combat. Instead each player's weekly total is held in
        // memory, seeded once per week by an async query and incremented locally
        // as awards are made. A restart re-seeds from the log, so the counter
        // survives it.
        struct WeeklyEarnedEntry
        {
            uint32 weekStart = 0;   // GetVaultWeekStartTimestamp() this total belongs to
            uint32 earned = 0;      // upgrade tokens earned during that week
            bool seeded = false;    // false while the seeding query is still in flight
        };

        static std::mutex s_weeklyEarnedMutex;
        static std::unordered_map<uint32, WeeklyEarnedEntry> s_weeklyEarned;

        // 0 disables the cap. Shared with the addon-facing readers in
        // dc_addon_seasons.cpp and dc_addon_welcome.cpp so the number the client
        // displays is the number the server enforces.
        static uint32 GetWeeklyTokenCap()
        {
            return sConfigMgr->GetOption<uint32>("DarkChaos.Seasonal.WeeklyTokenCap", 0);
        }

        // Queue the one-per-player-per-week seeding query. Caller holds the lock.
        static void SeedWeeklyEarnedAsync(uint32 player_guid, uint32 weekStart)
        {
            DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(
                Acore::StringFormat(
                    // SUM() over an INT UNSIGNED column yields DECIMAL; cast so the
                    // driver hands back an integer field rather than a decimal one.
                    "SELECT CAST(COALESCE(SUM(amount), 0) AS UNSIGNED) FROM dc_token_transaction_log "
                    "WHERE player_guid = {} AND currency_type = 'upgrade_token' "
                    "AND transaction_type IN ('earn', 'reward') AND created_at >= FROM_UNIXTIME({})",
                    player_guid, weekStart))
                .WithCallback([player_guid, weekStart](QueryResult result)
                {
                    uint64 const loggedRaw = result ? result->Fetch()[0].Get<uint64>() : 0u;
                    uint32 const logged = static_cast<uint32>(
                        std::min<uint64>(loggedRaw, std::numeric_limits<uint32>::max()));

                    std::lock_guard<std::mutex> guard(s_weeklyEarnedMutex);

                    // A late callback for a player who has logged out since, or for a
                    // week that has since rolled over, must not resurrect the old total.
                    auto itr = s_weeklyEarned.find(player_guid);
                    if (itr == s_weeklyEarned.end() || itr->second.weekStart != weekStart)
                        return;

                    WeeklyEarnedEntry& entry = itr->second;

                    // Awards granted while the query was in flight were counted
                    // optimistically into entry.earned; the log now includes them,
                    // so take the log's value rather than adding to it.
                    entry.earned = std::max(entry.earned, logged);
                    entry.seeded = true;
                }));
        }

        enum class WeeklyCapState : uint8
        {
            Below,
            Reached,
            Loading     // the week's total is still being read from the log
        };

        // Starts the seeding query on the first check of the week.
        static WeeklyCapState GetWeeklyTokenCapState(uint32 player_guid)
        {
            uint32 const cap = GetWeeklyTokenCap();
            if (cap == 0)
                return WeeklyCapState::Below;

            uint32 const weekStart = DarkChaos::Seasons::GetVaultWeekStartTimestamp();

            std::lock_guard<std::mutex> guard(s_weeklyEarnedMutex);
            WeeklyEarnedEntry& entry = s_weeklyEarned[player_guid];

            if (entry.weekStart != weekStart)
            {
                // First check this week (or the week just rolled over): reset and seed.
                entry.weekStart = weekStart;
                entry.earned = 0;
                entry.seeded = false;
                SeedWeeklyEarnedAsync(player_guid, weekStart);
            }

            if (!entry.seeded)
                return WeeklyCapState::Loading;

            return entry.earned >= cap ? WeeklyCapState::Reached : WeeklyCapState::Below;
        }

        static bool IsAtWeeklyTokenCap(uint32 player_guid, [[maybe_unused]] uint32 season = 1)
        {
            // Fail open until the seed lands. This matches the behaviour the cap
            // had while it was disabled and keeps one DB round-trip from denying
            // a quest or creature reward the player actually earned (those can
            // not be repeated at will). The PvP award does not use this: see
            // OnPlayerPVPKill.
            return GetWeeklyTokenCapState(player_guid) == WeeklyCapState::Reached;
        }

        // Count an award against the in-memory weekly total. Call this only for
        // upgrade tokens; artifact essence is not capped.
        static void RecordWeeklyTokensEarned(uint32 player_guid, uint32 amount)
        {
            if (amount == 0 || GetWeeklyTokenCap() == 0)
                return;

            uint32 const weekStart = DarkChaos::Seasons::GetVaultWeekStartTimestamp();

            std::lock_guard<std::mutex> guard(s_weeklyEarnedMutex);
            WeeklyEarnedEntry& entry = s_weeklyEarned[player_guid];

            if (entry.weekStart != weekStart)
            {
                entry.weekStart = weekStart;
                entry.earned = 0;
                entry.seeded = false;
                SeedWeeklyEarnedAsync(player_guid, weekStart);
            }

            entry.earned += amount;
        }

        // Drop a logged-out player's counter so the map stays bounded by online
        // players; it re-seeds from the log on their next award.
        static void ForgetWeeklyEarned(uint32 player_guid)
        {
            std::lock_guard<std::mutex> guard(s_weeklyEarnedMutex);
            s_weeklyEarned.erase(player_guid);
        }

        static bool IsSeasonalConsolidationEnabled()
        {
            return sConfigMgr->GetOption<bool>("SeasonalRewards.Enable", true);
        }

        // =====================================================================
        // PvP kill eligibility
        // =====================================================================
        //
        // A PvP kill pays only when the core would call it honorable (see
        // Player::RewardHonor): the victim is on the other team and not grey to
        // the killer. It never pays for a victim on the killer's own account or
        // IP, and one killer is paid for one victim at most once per cooldown,
        // so a second account or a willing friend cannot be farmed.

        constexpr uint64 PVP_VICTIM_COOLDOWN_MS = 5 * MINUTE * IN_MILLISECONDS;
        constexpr std::size_t PVP_VICTIM_PRUNE_SIZE = 4096;
        constexpr std::size_t PVP_VICTIM_HARD_LIMIT = 65536;

        static bool IsHonorableTokenKill(Player* killer, Player* victim)
        {
            if (victim->HasNoPVPCreditAura() || killer->HasAura(SPELL_AURA_PLAYER_INACTIVE))
                return false;

            WorldSession* killerSession = killer->GetSession();
            WorldSession* victimSession = victim->GetSession();
            if (!killerSession || !victimSession)
                return false;

            if (killerSession->GetAccountId() == victimSession->GetAccountId())
                return false;

            // Bot and headless sessions carry a placeholder address ("bot",
            // "headless"), which would match every other bot.
            if (!killerSession->IsBot() && !victimSession->IsBot() &&
                killerSession->GetRemoteAddress() == victimSession->GetRemoteAddress())
                return false;

            // Arena: the core gives no honor there but counts a kill of the other team.
            if (killer->InArena())
                return killer->GetBgTeamId() != victim->GetBgTeamId();

            if (killer->GetTeamId() == victim->GetTeamId() && !sWorld->IsFFAPvPRealm())
                return false;

            return victim->GetLevel() > Acore::XP::GetGrayLevel(killer->GetLevel());
        }

        // True when this killer may be paid for this victim now; starts the cooldown.
        static bool TryClaimPvpVictim(uint32 killerGuid, uint32 victimGuid)
        {
            static std::mutex s_pvpVictimMutex;
            static std::unordered_map<uint64, uint64> s_pvpVictimPaidAtMs;

            uint64 const key = (uint64(killerGuid) << 32) | uint64(victimGuid);
            uint64 const nowMs = GameTime::GetGameTimeMS().count();

            std::lock_guard<std::mutex> guard(s_pvpVictimMutex);

            auto paid = s_pvpVictimPaidAtMs.find(key);
            if (paid != s_pvpVictimPaidAtMs.end() && nowMs < paid->second + PVP_VICTIM_COOLDOWN_MS)
                return false;

            if (s_pvpVictimPaidAtMs.size() >= PVP_VICTIM_PRUNE_SIZE)
            {
                for (auto it = s_pvpVictimPaidAtMs.begin(); it != s_pvpVictimPaidAtMs.end();)
                {
                    if (nowMs >= it->second + PVP_VICTIM_COOLDOWN_MS)
                        it = s_pvpVictimPaidAtMs.erase(it);
                    else
                        ++it;
                }

                // Every entry is still cooling down: refuse rather than grow without bound.
                if (s_pvpVictimPaidAtMs.size() >= PVP_VICTIM_HARD_LIMIT)
                    return false;
            }

            s_pvpVictimPaidAtMs[key] = nowMs;
            return true;
        }

        // =====================================================================
        // Player Script Hooks
        // =====================================================================

        class PlayerTokenHooks : public PlayerScript
        {
        public:
            PlayerTokenHooks() : PlayerScript("PlayerTokenHooks",
            {
                PLAYERHOOK_ON_ACHI_COMPLETE, PLAYERHOOK_ON_PLAYER_COMPLETE_QUEST, PLAYERHOOK_ON_PVP_KILL,
                PLAYERHOOK_ON_LOGOUT, PLAYERHOOK_ON_PLAYER_ENTER_COMBAT
            }) {}

            void OnPlayerLogout(Player* player) override
            {
                if (player)
                    ForgetWeeklyEarned(player->GetGUID().GetCounter());
            }

            // The PvP award waits for the weekly total to load (see OnPlayerPVPKill).
            // Start that load when a fight with a player begins, so it is in by the kill.
            void OnPlayerEnterCombat(Player* player, Unit* enemy) override
            {
                if (!player || !enemy || !enemy->GetCharmerOrOwnerPlayerOrPlayerItself())
                    return;

                GetWeeklyTokenCapState(player->GetGUID().GetCounter());
            }

            void OnPlayerPVPKill(Player* killer, Player* victim) override
            {
                if (!killer || !victim)
                    return;

                if (killer == victim || killer->GetGUID() == victim->GetGUID())
                    return;

                if (!IsHonorableTokenKill(killer, victim))
                    return;

                uint32 season = DarkChaos::ItemUpgrade::GetCurrentSeasonId();

                // Calculate reward based on victim level (clamp to avoid unsigned underflow)
                int32 levelDelta = std::max<int32>(0, int32(victim->GetLevel()) - 60);
                uint32 reward = static_cast<uint32>(PvpKillReward() * (1.0f + levelDelta * 0.05f));

                if (reward == 0)
                    return;

                uint32 killerGuid = killer->GetGUID().GetCounter();

                // Check weekly cap. Unlike quests, kills can be repeated at will, so
                // a total that is still loading (after a relog) counts as capped.
                WeeklyCapState const capState = GetWeeklyTokenCapState(killerGuid);
                if (capState == WeeklyCapState::Reached)
                {
                    ChatHandler(killer->GetSession()).PSendSysMessage("|cffff0000 Weekly token cap reached! No tokens awarded.|r");
                    return;
                }

                if (capState == WeeklyCapState::Loading)
                    return;

                if (!TryClaimPvpVictim(killerGuid, victim->GetGUID().GetCounter()))
                    return;

                // Award tokens using centralized utility
                if (!DarkChaos::CrossSystem::CurrencyUtils::AddCurrencyAndSync(
                    killerGuid, CURRENCY_UPGRADE_TOKEN, reward, season, killer, true))
                    return;

                RecordWeeklyTokensEarned(killerGuid, reward);

                // Log transaction
                std::ostringstream reason;
                reason << "PvP Kill: " << victim->GetName();
                LogTokenTransaction(killer->GetGUID().GetCounter(), "reward", reason.str().c_str(), reward, 0);

                // Send notification
                std::string pvpMsg = "|cff00ff00+" + std::to_string(reward) + " Upgrade Tokens|r (PvP Kill)";
                ChatHandler(killer->GetSession()).SendSysMessage(pvpMsg.c_str());

                if (ShouldEmitTokenLog("ItemUpgrade.Perf.PvpReward.SamplePct", "ItemUpgrade.Perf.PvpReward.MinIntervalMs",
                                       20, 1500))
                {
                    LOG_INFO("scripts.dc", "ItemUpgrade: Player {} earned {} tokens from PvP kill of {}",
                        killer->GetGUID().GetCounter(), reward, victim->GetGUID().GetCounter());
                }
            }

            void OnPlayerCompleteQuest(Player* player, Quest const* quest) override
            {
                if (!player || !quest)
                    return;

                if (IsSeasonalConsolidationEnabled())
                    return;

                // Quests that hand the token over as a visible reward pay the
                // player directly -- paying again here would double it.
                if (QuestGrantsTokenDirectly(quest))
                    return;

                uint32 season = DarkChaos::ItemUpgrade::GetCurrentSeasonId();

                // Calculate reward
                uint32 reward = CalculateQuestReward(quest->GetQuestLevel(), player->GetLevel());

                // If reward is 0, skip (trivial quest)
                if (reward == 0)
                    return;

                // Check weekly cap
                if (IsAtWeeklyTokenCap(player->GetGUID().GetCounter(), season))
                {
                    LOG_DEBUG("scripts.dc", "ItemUpgrade: Player {} at weekly token cap, no quest reward", player->GetGUID().GetCounter());
                    return;
                }

                // Award tokens using centralized utility
                uint32 playerGuid = player->GetGUID().GetCounter();
                if (!DarkChaos::CrossSystem::CurrencyUtils::AddCurrencyAndSync(
                    playerGuid, CURRENCY_UPGRADE_TOKEN, reward, season, player, true))
                    return;

                RecordWeeklyTokensEarned(playerGuid, reward);

                // Log transaction
                std::ostringstream reason;
                reason << "Quest: " << quest->GetTitle();
                LogTokenTransaction(player->GetGUID().GetCounter(), "reward", reason.str().c_str(), reward, 0);

                // Send notification
                std::string questMsg = "|cff00ff00+" + std::to_string(reward) + " Upgrade Tokens|r (Quest Complete: " +
                                      std::string(quest->GetTitle()) + ")";
                ChatHandler(player->GetSession()).SendSysMessage(questMsg.c_str());

                if (ShouldEmitTokenLog("ItemUpgrade.Perf.QuestReward.SamplePct",
                                       "ItemUpgrade.Perf.QuestReward.MinIntervalMs", 20, 1500))
                {
                    LOG_INFO("scripts.dc", "ItemUpgrade: Player {} earned {} tokens from quest {} ({})",
                        player->GetGUID().GetCounter(), reward, quest->GetQuestId(), quest->GetTitle());
                }
            }

            void OnPlayerAchievementComplete(Player* player, AchievementEntry const* achievement) override
            {
                if (!player || !achievement)
                    return;

                // Account-wide sync replays achievements another character earned onto this
                // one: no essence for those, only for achievements this character completes.
                if (AchievementMgr const* achievementMgr = player->GetAchievementMgr())
                    if (achievementMgr->IsReplaying())
                        return;

                uint32 playerGuid = player->GetGUID().GetCounter();
                if (!TryClaimArtifactAchievement(playerGuid, achievement->ID))
                    return;

                uint32 season = DarkChaos::ItemUpgrade::GetCurrentSeasonId();

                // Award essence for achievement
                uint32 essence_reward = ACHIEVEMENT_ESSENCE_REWARD;

                // Prepare a locale-aware achievement name (achievement->name is an array of locale strings)
                uint8 loc = player->GetSession() ? player->GetSession()->GetSessionDbcLocale() : 0;
                std::string achName = achievement->name[loc] ? achievement->name[loc] : "<unknown>";

                // Award essence using centralized utility
                if (!DarkChaos::CrossSystem::CurrencyUtils::AddCurrencyAndSync(
                    playerGuid, CURRENCY_ARTIFACT_ESSENCE, essence_reward, season, player, true))
                    return;

                // Log transaction
                std::ostringstream reason;
                reason << "Achievement: " << achName;
                LogTokenTransaction(playerGuid, "reward", reason.str().c_str(), 0, essence_reward);

                // Send notification
                std::string achieveMsg = "|cffff9900+" + std::to_string(essence_reward) + " Artifact Essence|r (Achievement: " +
                                        achName + ")";
                ChatHandler(player->GetSession()).SendSysMessage(achieveMsg.c_str());

                if (ShouldEmitTokenLog("ItemUpgrade.Perf.AchievementReward.SamplePct",
                                       "ItemUpgrade.Perf.AchievementReward.MinIntervalMs", 30, 3000))
                {
                    LOG_INFO("scripts.dc", "ItemUpgrade: Player {} earned {} essence from achievement {} ({})",
                        playerGuid, essence_reward, achievement->ID, achName);
                }
            }
        };

        // =====================================================================
        // Creature Script Hooks
        // =====================================================================

        class CreatureTokenHooks : public UnitScript
        {
        public:
            // Explicit list: an empty one enables every hook, including the per-tick OnUnitUpdate.
            CreatureTokenHooks() : UnitScript("CreatureTokenHooks", true, { UNITHOOK_ON_UNIT_DEATH }) { }

            void OnUnitDeath(Unit* unit, Unit* killer) override
            {
                if (!unit || !killer)
                    return;

                Creature* creature = unit->ToCreature();
                if (!creature)
                    return;

                Player* player = killer->GetCharmerOrOwnerPlayerOrPlayerItself();
                if (!player)
                    return;

                if (IsSeasonalConsolidationEnabled())
                    return;

                uint32 season = DarkChaos::ItemUpgrade::GetCurrentSeasonId();

                // Don't award tokens for trivial kills. See MinRewardedCreatureLevel
                // for why this is an absolute floor rather than a grey-level test.
                if (creature->GetLevel() < MinRewardedCreatureLevel())
                    return;

                // Determine reward based on creature type
                uint32 token_reward = 0;
                uint32 essence_reward = 0;
                std::ostringstream reward_reason;

                bool is_boss = IsCreatureBoss(creature);
                bool is_raid = IsRaidCreature(creature);
                bool is_world_boss = creature->isWorldBoss() && !is_raid;

                if (is_world_boss)
                {
                    // The same lock as for its loot
                    if (sWorldBossMgr->IsRewardLocked(player, creature))
                        return;

                    token_reward = WorldBossReward();
                    essence_reward = WorldBossEssence();
                    reward_reason << "World Boss: " << creature->GetName();
                }
                else if (is_raid)
                {
                    // Raid mob
                    if (is_boss)
                    {
                        token_reward = RaidBossReward();
                        essence_reward = RaidBossEssence();
                        reward_reason << "Raid Boss: " << creature->GetName();
                    }
                    else
                    {
                        token_reward = RaidTrashReward();
                        reward_reason << "Raid Trash: " << creature->GetName();
                    }
                }
                else
                {
                    // Dungeon or world creature
                    if (is_boss)
                    {
                        token_reward = DungeonBossReward();
                        essence_reward = DungeonBossEssence();
                        reward_reason << "Dungeon Boss: " << creature->GetName();
                    }
                    else
                    {
                        token_reward = DungeonTrashReward();
                        reward_reason << "Creature Kill: " << creature->GetName();
                    }
                }

                if (token_reward == 0)
                    return;

                // Check weekly cap (only for regular tokens, not essence)
                if (IsAtWeeklyTokenCap(player->GetGUID().GetCounter(), season))
                {
                    LOG_DEBUG("scripts.dc", "ItemUpgrade: Player {} at weekly token cap, creature kill reward only essence", player->GetGUID().GetCounter());
                    token_reward = 0;  // Zero out tokens, but still award essence
                }

                // Award tokens and essence
                uint32 playerGuid = player->GetGUID().GetCounter();
                if (token_reward > 0)
                {
                    if (DarkChaos::CrossSystem::CurrencyUtils::AddCurrencyAndSync(
                        playerGuid, CURRENCY_UPGRADE_TOKEN, token_reward, season, player, true))
                        RecordWeeklyTokensEarned(playerGuid, token_reward);
                    else
                        token_reward = 0;
                }
                if (essence_reward > 0 &&
                    !DarkChaos::CrossSystem::CurrencyUtils::AddCurrencyAndSync(
                        playerGuid, CURRENCY_ARTIFACT_ESSENCE, essence_reward, season, player, true))
                    essence_reward = 0;

                if (token_reward == 0 && essence_reward == 0)
                    return;

                // Log transaction: one row per currency, the weekly total is read back from the token rows
                std::string const reasonText = reward_reason.str();
                LogTokenTransaction(playerGuid, "reward", reasonText.c_str(), token_reward, 0);
                LogTokenTransaction(playerGuid, "reward", reasonText.c_str(), 0, essence_reward);

                // Send notification
                if (ShouldEmitTokenLog("ItemUpgrade.Perf.CreatureRewardChat.SamplePct",
                                       "ItemUpgrade.Perf.CreatureRewardChat.MinIntervalMs", 100, 0))
                {
                    if (token_reward > 0 && essence_reward > 0)
                        ChatHandler(player->GetSession()).SendSysMessage(Acore::StringFormat("|cff00ff00+{} Tokens|r, |cffff9900+{} Essence|r", token_reward, essence_reward).c_str());
                    else if (token_reward > 0)
                        ChatHandler(player->GetSession()).SendSysMessage(Acore::StringFormat("|cff00ff00+{} Upgrade Tokens|r", token_reward).c_str());
                    else if (essence_reward > 0)
                        ChatHandler(player->GetSession()).SendSysMessage(Acore::StringFormat("|cffff9900+{} Artifact Essence|r", essence_reward).c_str());
                }

                if (ShouldEmitTokenLog("ItemUpgrade.Perf.CreatureReward.SamplePct",
                                       "ItemUpgrade.Perf.CreatureReward.MinIntervalMs", 10, 750))
                {
                    LOG_INFO("scripts.dc", "ItemUpgrade: Player {} earned {} tokens, {} essence from creature kill {}",
                        player->GetGUID().GetCounter(), token_reward, essence_reward, creature->GetGUID().GetCounter());
                }
            }
        };

        // =====================================================================
        // Registration Functions
        // =====================================================================

    } // namespace ItemUpgrade
} // namespace DarkChaos

// Registration function must be in global namespace for dc_script_loader.cpp
void AddSC_ItemUpgradeTokenHooks()
{
    try
    {
        new DarkChaos::ItemUpgrade::PlayerTokenHooks();
        new DarkChaos::ItemUpgrade::CreatureTokenHooks();
        LOG_INFO("scripts.dc", "ItemUpgrade: Token system hooks registered successfully");
    }
    catch (std::exception const& e)
    {
        LOG_ERROR("scripts.dc", "ItemUpgrade: Failed to register token hooks: {}", e.what());
    }
}
