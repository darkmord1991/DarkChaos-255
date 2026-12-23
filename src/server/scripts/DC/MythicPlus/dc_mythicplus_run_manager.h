/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license
 * Copyright (C) 2025+ DarkChaos-255 Custom Scripts
 */

#ifndef DC_MYTHICPLUS_RUN_MANAGER_H
#define DC_MYTHICPLUS_RUN_MANAGER_H

#include "Config.h"
#include "GameObject.h"
#include "dc_mythicplus_affixes.h"
#include "dc_mythicplus_difficulty_scaling.h"
#include "dc_mythicplus_constants.h"
#include "ObjectGuid.h"
#include "Optional.h"
#include "SharedDefines.h"
#include <list>
#include <mutex>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

class Creature;
class GameObject;
class Map;
class Player;
class Unit;
struct DungeonEncounter;
struct DungeonProfile;

struct KeystoneDescriptor
{
    uint32 mapId = 0;
    uint8 level = 0;
    uint32 seasonId = 0;
    uint64 expiresOn = 0;
    ObjectGuid ownerGuid;
};

class MythicPlusRunManager
{
public:
    struct WeeklyAffixInfo
    {
        uint32 affixId = 0;
        std::string name;
        std::string description;
    };

    // Time-graded keystone upgrade (MythicPlus.Upgrade.*). Read from config on
    // each call; only completion and the keystone tooltip ask for it. The
    // defaults live in GetUpgradeTuning, the single reader.
    struct UpgradeTuning
    {
        uint32 threeLevelsTimeLeftPct = 0;
        uint32 twoLevelsTimeLeftPct = 0;
        bool downgradeWhenOverTime = false;
        uint32 bonusTokensPctPerLevel = 0;
    };

    static UpgradeTuning GetUpgradeTuning();
    // Levels a TIMED run earns for the given share of par left: 1, 2 or 3.
    static uint8 GradeTimedRun(uint32 timeLeftPct, UpgradeTuning const& tuning);

    // Define InstanceState first so it can be used in method signatures
    struct InstanceState
    {
        uint64 instanceKey = 0;
        uint32 mapId = 0;
        uint32 instanceId = 0;
        Difficulty difficulty = DUNGEON_DIFFICULTY_NORMAL;
        uint8 keystoneLevel = 0;
        uint32 seasonId = 0;
        ObjectGuid ownerGuid;
        uint64 startedAt = 0;
        // uint32, not uint8: with MythicPlus.DeathBudget.Enabled off a long run
        // could pass 255 and wrap back to 0, silently resetting the run summary,
        // the score penalty and the auto-upgrade tier.
        uint32 deaths = 0;
        uint32 wipes = 0;
        uint32 npcsKilled = 0;         // Total non-boss hostile creatures killed
        uint32 bossesKilled = 0;       // Boss creatures killed
        uint32 tokensAwarded = 0;      // Total tokens awarded to keystone owner
        // Per credited participant: tokens paid and the bonus percent in them
        // (timed grade + personal best), so each result frame shows its own.
        std::unordered_map<ObjectGuid::LowType, uint32> tokensByPlayer;
        std::unordered_map<ObjectGuid::LowType, uint32> tokenBonusPctByPlayer;
        std::unordered_set<ObjectGuid::LowType> personalBestPlayers;
        std::vector<uint64> bossDeathTimes; // Timestamps of boss deaths for statistics
        std::map<uint32, uint32> deathsByPlayer; // Player GUID Low -> Count
        std::map<uint32, uint32> deathsByBoss;   // Boss Entry -> Count (deaths during encounter)
        uint8 upgradeLevel = 0;        // New keystone level after upgrade
        // Timed grade, decided once at completion (SettleRunGrade) so the
        // keystone, the token bonus and the CHEST_TIER worldstate agree:
        // 0 = over par, otherwise 1-3 levels earned by the share of par left.
        uint8 upgradeSteps = 0;
        uint32 timeLeftPct = 0;        // Percent of par left at completion (0 over par)
        bool failed = false;
        bool completed = false;
        bool tokensGranted = false;
        bool keystoneUpgraded = false; // Tracks if keystone was upgraded
        uint64 abandonedAt = 0;  // Timestamp when last player left
        bool cancellationPending = false;
        uint64 countdownStarted = 0;  // Timestamp in ms when countdown began
        bool countdownActive = false;
        bool scalingApplied = false;
        ObjectGuid countdownBarrierGuid;
        std::unordered_set<ObjectGuid::LowType> participants;
        // First time each participant was seen in the run (game time, seconds). Kept across a
        // disconnect and rejoin; GetCreditedParticipants uses it to refuse late joiners.
        std::unordered_map<ObjectGuid::LowType, uint64> joinedAt;
        // Participants driven by playerbots. They stay in every record the
        // run writes (deaths, score, vault rows) but are flagged so the
        // leaderboards can label them.
        std::unordered_set<ObjectGuid::LowType> bots;
        // Started by StartBotRun (a group made only of bots). Counts and pays
        // out like any run; the live spectator list labels its leader "BOT"
        // and no replay is recorded.
        bool botRun = false;
        std::unordered_set<ObjectGuid::LowType> cancellationVotes;  // Players who voted to cancel
        uint64 cancellationVoteStarted = 0;  // Timestamp when first vote was cast
        std::unordered_set<uint32> lootGrantedBosses; // Prevent duplicate loot generation per boss (spawnId fallback to entry)
        bool finalBossLootGranted = false;
        std::unordered_map<uint32, uint64> recentBossEvades; // Tracks per-boss reset timestamps
        uint64 timerEndsAt = 0;
        // Set once the par timer runs out. Without this the countdown in the
        // HUD was purely decorative: nothing ever compared timerEndsAt against
        // the clock, so a run could take any length of time and still upgrade.
        bool timerExpired = false;
        // Death time penalty (MythicPlus.DeathTimePenaltySeconds), snapshotted
        // when the timer starts so a config reload cannot change a running
        // run. timePenaltyTotal is how far timerEndsAt has been pulled in.
        uint32 deathPenaltySeconds = 0;
        uint32 timePenaltyTotal = 0;
        // Enemy forces (MythicPlus.Forces.*). The roster is the spawn ids of
        // the living hostile trash counted when the timer started; a spawn id
        // is credited once (forcesCounted), so a respawned copy cannot be
        // farmed and summons never count. All of it stays empty while forces
        // do not gate completion (forcesGateCompletion false).
        bool forcesGateCompletion = false;
        uint32 forcesTotal = 0;
        uint32 forcesRequired = 0;
        uint32 forcesKilled = 0;
        std::unordered_set<ObjectGuid::LowType> forcesRoster;
        std::unordered_set<ObjectGuid::LowType> forcesCounted;
        uint8 forcesAnnouncedSteps = 0;     // 25% steps already announced
        bool forcesMissingAnnounced = false; // "all bosses down, forces missing" said once
        // Last boss killed, so a run that completes on a trash kill can still
        // hand GenerateBossLoot that boss when it is resolvable.
        ObjectGuid lastBossGuid;
        uint32 lastBossEntry = 0;
        // Each non-bot participant's best successful time on this map and key
        // level from dc_mplus_runs, loaded asynchronously when the timer starts
        // (WarmPersonalBests). Missing = no record or not loaded yet.
        std::unordered_map<ObjectGuid::LowType, uint32> personalBestSeconds;
        uint64 lastHudBroadcast = 0;
        uint64 lastAioBroadcast = 0;
        uint32 hudTimerDuration = 0;
        bool hudInitialized = false;
        std::unordered_map<uint32, uint32> hudWorldStates;
        // Countdown seconds already announced to chat. Lives on the run (not in
        // a function-local static) so it cannot outlive the instance or leak a
        // stale marker onto a recycled instance key.
        std::unordered_set<uint32> announcedCountdownSeconds;
        // Resolved once in BuildBossTracking instead of re-walking the
        // DungeonEncounter lists on every HUD snapshot.
        uint32 totalBosses = 0;
        std::vector<uint32> bossOrder;
        std::vector<std::string> bossNames;   // parallel to bossOrder: DungeonEncounter name (creature name fallback)
        std::unordered_map<uint32, uint8> bossIndexLookup;
        std::unordered_map<uint32, uint64> bossKillStamps;
        // Every encounter is a spell credit (Trial of the Champion): its champions yield instead of dying, so the
        // boss objective counts the instance's completed encounters, not boss deaths.
        bool countsEncounterCredits = false;
        uint32 encountersCredited = 0;
        // Trial of the Champion: the Grand Champions skipped keystone scaling while mounted and get it once on foot.
        bool joustScaled = false;
        std::vector<uint32> activeAffixes; // Runtime affix ids matching AffixType.
        std::string lastHudPayload;

        // Per-player reward ledger for the end-of-run summary. Populated by
        // GenerateBossLoot so SendRunSummary can render the same list the
        // player just received, without re-rolling or re-querying anything.
        struct LootAward
        {
            ObjectGuid::LowType playerGuid = 0;
            uint32 itemId = 0;
            uint32 itemLevel = 0;
            uint8 quality = 0;
            bool mailed = false;
        };
        std::vector<LootAward> lootAwards;

        // Item ids each player has already been handed on this run, keyed by
        // player GUID low. The reward roll draws uniformly from a filtered
        // pool of a few dozen entries, and with MythicPlus.RewardsAtRunEndOnly
        // the whole run is paid in one burst, so without this a player can be
        // handed two or three copies of the same piece in a single roll.
        std::unordered_map<ObjectGuid::LowType, std::unordered_set<uint32>> awardedItemsByPlayer;
    };

    // Public methods
    static MythicPlusRunManager* instance();

    void Reset();

    // Keystone lifecycle
    // lockedKeystoneOwner names the group member the ready check reserved the key
    // from; empty means the activator carries it themselves.
    bool TryActivateKeystone(Player* player, GameObject* font,
        uint8 forcedKeystoneLevel = 0,
        uint8 lockedInventoryLevel = 0,
        ObjectGuid lockedKeystoneOwner = ObjectGuid::Empty);
    bool CanActivateKeystone(Player* player, GameObject* font,
        KeystoneDescriptor& outDescriptor, std::string& outErrorText,
        uint8 forcedKeystoneLevel = 0);
    uint32 GetKeystoneLevel(Map* map) const;
    // Resurrects a released player at the last killed boss (DC.CheckpointRelease.MythicPlus) or the entrance.
    bool RespawnPlayerAtEntrance(Player* player, float healthPct = 0.5f, bool* atCheckpoint = nullptr);

    // Participation tracking
    void RegisterPlayerEnter(Player* player);
    // For a player leaving the map while the start countdown holds everybody in place.
    void ReleaseCountdownRoot(Map* map, Player* player);
    void HandlePlayerDeath(Player* player, Creature* killer);
    void HandleBossEvade(Creature* creature);
    void HandleBossDeath(Creature* creature, Unit* killer);
    void HandleEncounterCredit(Map* map, std::list<DungeonEncounter const*> const* encounters);
    void HandleCreatureKill(Creature* creature, Unit* killer);
    void HandleInstanceReset(Map* map);
    bool IsBossCreature(Creature const* creature) const;
    // Trial of the Champion's joust runs on the event's mounts, where gear cannot answer a keystone multiplier.
    bool IsKeystoneExemptJouster(Creature const* creature) const;
    bool IsRecognizedBoss(uint32 mapId, uint32 bossEntry) const;

    // Weekly vault support
    void ResetWeeklyVaultProgress();
    void ResetWeeklyVaultProgress(Player* player);

    // Vault reward pool management
    bool GenerateVaultRewardPool(ObjectGuid::LowType playerGuid, uint32 seasonId, uint32 weekStart);
    std::vector<std::tuple<uint8, uint32, uint32>> GetVaultRewardPool(ObjectGuid::LowType playerGuid, uint32 seasonId, uint32 weekStart);
    bool ClaimVaultItemReward(Player* player, uint8 slot, uint32 itemId);
    uint32 GetCurrentSeasonId() const;
    uint32 GetWeekStartTimestamp() const;
    uint32 GetVaultTokenReward(uint8 slot) const;
    uint8 GetVaultThreshold(uint8 slot) const;
    std::vector<WeeklyAffixInfo> GetWeeklyAffixInfo(uint32 seasonId) const;

    // Keystone item management
    uint8 GetPlayerKeystoneLevel(ObjectGuid::LowType playerGuid) const;
    // Level of the best keystone in the player's bags, 0 without one. A keystone fits every dungeon.
    static uint8 GetCarriedKeystoneLevel(Player* player);
    bool GiveKeystoneToPlayer(Player* player, uint8 keystoneLevel);
    void GenerateNewKeystone(ObjectGuid::LowType playerGuid, uint8 level);

    // Run cancellation and management
    void InitiateCancellation(Map* map);
    void ProcessCancellationTimers();
    void ProcessCountdowns();
    void ProcessHudUpdates();
    bool VoteToCancelRun(Player* player, Map* map);
    void ProcessCancellationVotes();
    bool IsFinalBoss(uint32 mapId, uint32 bossEntry) const;

    // Boss loot generation (retail-like spec-based drops)
    // LoadLootTable preloads dc_vault_loot_table and dc_heroic_loot_pool
    // into memory at startup so reward rolls never query the database on
    // the map thread.
    void LoadLootTable();
    void GenerateBossLoot(Creature* boss, Map* map, InstanceState* state);

    // Roll one item appropriate to this player from the preloaded pools.
    // Applies the same five-stage class/spec/armour/role fallback the
    // Mythic+ rewards use, so the Heroic path in
    // dc_mythicplus_heroic_loot.cpp does not need a second copy of it.
    // Returns false when no stage produced a candidate.
    // exclude, when given, holds item ids the caller has already awarded and
    // wants kept out of the roll (the Mythic+ path passes the per-player run
    // ledger, the Heroic path its per-instance one).
    bool SelectPooledItemForPlayer(Player* player, uint32 targetItemLevel, uint32& outItemId,
                                   std::unordered_set<uint32> const* exclude = nullptr) const;
    uint32 GetTotalBossesForDungeon(uint32 mapId) const;
    // Par time of a run in seconds.
    uint32 GetHudTimerDuration(uint32 mapId, uint8 keystoneLevel) const;
    bool IsMythicPlusActive(Map* map) const;
    bool IsMythicPlusDungeon(uint32 mapId) const;
    bool ShouldSuppressLoot(Creature* creature) const;
    bool ShouldSuppressReputation(Player* player) const;

    // Spectator support - read-only state access
    InstanceState const* GetRunState(Map* map) const;

    // Bot-only runs (driven from mod-playerbots through DCMythicPlusBots below).
    // StartBotRun: the activator is a bot already inside a Mythic instance;
    // starts a forced-level run (no keystone item, no ready check) and marks it
    // botRun. Call without _stateMutex held (activation warms DB caches).
    bool StartBotRun(Player* activator, uint8 keystoneLevel, std::string& outError);
    // Fails the run like a group cancel vote (keystone depleted, dungeon reset).
    bool AbortRun(Map* map, std::string_view reason);
    // 0 = no run, 1 = countdown (or not started yet), 2 = running.
    uint8 GetRunPhase(Map* map) const;
    // Tracked boss entries not yet killed, in pull order.
    void GetRemainingBossEntries(Map* map, std::vector<uint32>& out) const;

    // Cache warmers. Each performs the synchronous DB read that the matching
    // getter used to do inline, and MUST be called while _stateMutex is NOT
    // held: a blocking MySQL round-trip under the global run lock stalls every
    // other Mythic+ instance on the realm for its duration. The matching
    // getters are then cache-only and never block.
    void WarmBestRunDurationCache(uint32 mapId, uint8 keystoneLevel) const;
    void WarmActiveBestRunDurations() const;
    void WarmEntranceLocation(uint32 mapId) const;
    void WarmWeeklyAffixCache(uint32 seasonId) const;

    // Debug/Testing
    void SimulateRun(Player* player, uint8 level, bool success);

private:
    MythicPlusRunManager() = default;

    uint64 MakeInstanceKey(Map const* map) const;
    InstanceState* GetOrCreateState(Map* map);
    InstanceState* GetState(Map* map);
    InstanceState const* GetState(Map* map) const;
    void RegisterGroupMembers(Player* activator, InstanceState* state);
    void AddParticipant(InstanceState* state, Player* player);
    // Participants a completed run pays: in the instance at completion and in the run from
    // (about) its start. `participants` itself only ever grows.
    std::unordered_set<ObjectGuid::LowType> GetCreditedParticipants(InstanceState const* state) const;
    bool LoadPlayerKeystone(Player* player, uint32 expectedMap, KeystoneDescriptor& outDescriptor);
    // A group only ever needs ONE keystone. Falls back to the activator's party
    // when the activator is not carrying a key, so the leader can start a run on
    // a member's keystone instead of the pedestal refusing everyone.
    bool LoadGroupKeystone(Player* activator, uint32 expectedMap, KeystoneDescriptor& outDescriptor);
    void ConsumePlayerKeystone(Player* player, uint32* consumedItemId = nullptr, uint8* consumedLevel = nullptr);
    void AnnounceToInstance(Map* map, std::string_view message) const;
    void ApplyCountdownRoot(Map* map) const;
    void ResetDungeonForRunStart(Map* map) const;
    void ApplyKeystoneScaling(Map* map, uint8 keystoneLevel) const;
    void HandleFailState(InstanceState* state, std::string_view reason, bool downgradeKeystone);
    bool IsDeathBudgetEnabled() const;
    bool IsWipeBudgetEnabled() const;
    bool IsKeystoneRequirementEnabled() const;
    void CacheBossMetadata();
    void RecordRunResult(InstanceState const* state, bool success, uint32 bossEntry);
    void AwardTokens(InstanceState* state, uint32 bossEntry);
    // Single writer for dc_player_keystones. Upserts, because a bare UPDATE is
    // a silent no-op for any character that has never had a row inserted.
    void PersistKeystoneLevel(ObjectGuid::LowType playerGuid, uint8 level) const;
    void SendRunSummary(InstanceState* state, Player* player);
    // Pushes the final stats + this player's loot over SMSG_RUN_END. Must not
    // rely on the polled HUD cache: both the completion and the failure path
    // delete the instance's cache row immediately, so a "completed"/"failed"
    // snapshot written moments earlier is usually gone before the next poll.
    void SendRunResultPayload(InstanceState* state, Player* player);
    void BroadcastRunResultPayload(InstanceState* state, Map* map);
    // True when the player runs DC-MythicPlus, i.e. the end-of-run stats are
    // rendered in the result frame and the chat transcript is redundant.
    static bool PlayerUsesRunSummaryAddon(Player* player);
    void AutoUpgradeKeystone(InstanceState* state);
    void ProcessAchievements(InstanceState* state, Player* player, bool success);
    void InsertTokenLog(ObjectGuid::LowType playerGuid, uint32 mapId, Difficulty difficulty, uint8 keystoneLevel, uint8 playerLevel, uint32 bossEntry, uint32 tokenCount);
    void SendGenericError(Player* player, std::string_view text);
    std::string SerializeParticipants(InstanceState const* state) const;

    // Teleportation helpers
    bool GetEntranceLocation(Map* map, float& x, float& y, float& z, float& o) const;
    void TeleportGroupToEntrance(Player* activator, Map* map);
    void TeleportPlayerToEntrance(Player* player, Map* map);
    void SpawnCountdownBarrier(InstanceState* state, Map* map, Player* activator) const;
    void DespawnCountdownBarrier(InstanceState* state, Map* map) const;
    void StartRunAfterCountdown(InstanceState* state, Map* map, Player* activator);
    bool AreCompletionObjectivesMet(InstanceState const* state) const;
    bool AreBossObjectivesMet(InstanceState const* state) const;
    bool AreEnemyForcesMet(InstanceState const* state) const;
    bool IsFinalBossEncounter(InstanceState const* state, Creature const* creature) const;

    // Completion: the single success path, reached from a boss kill or - once
    // every boss is down - from the trash kill that fills the enemy forces.
    // lastBoss may be null on the trash path (the boss is no longer resolvable).
    void CompleteRun(InstanceState* state, Map* map, Creature* lastBoss);
    // Settles the 0-3 upgrade grade (and the share of par left) against the
    // penalised end time. timerExpired must already be settled.
    void SettleRunGrade(InstanceState* state, uint64 completionTime);
    // Flips timerExpired once the (penalised) par end time has passed. True when
    // this call did it.
    bool CheckParTimerExpired(InstanceState* state, Map* map, uint64 now);
    void ApplyDeferredJoustScaling(InstanceState* state, Map* map);
    void ApplyDeathTimePenalty(InstanceState* state, Map* map, Player* victim);

    // Enemy forces
    bool IsEnemyForcesCandidate(Creature const* creature) const;
    void BuildEnemyForcesRoster(InstanceState* state, Map* map);
    bool CreditEnemyForces(InstanceState* state, Creature const* creature);
    void AnnounceEnemyForcesProgress(InstanceState* state, Map* map);
    void AnnounceMissingEnemyForces(InstanceState* state, Map* map);

    // Personal best token bonus: async load at timer start, cache-only at payout.
    void WarmPersonalBests(InstanceState* state);

    // Seasonal validation and affix system (NEW)
    bool IsDungeonFeaturedThisSeason(uint32 mapId, uint32 seasonId) const;
    std::vector<uint32> GetWeeklyAffixes(uint32 seasonId) const;
    void ActivateAffixes(Map* map, std::vector<uint32> const& affixes, uint8 keystoneLevel);
    void AnnounceAffixes(Player* player, std::vector<uint32> const& affixes);
    std::string GetAffixName(uint32 affixId) const;
    bool ResolveWeeklyAffixInfo(uint32 scheduledAffixId, WeeklyAffixInfo& outInfo) const;
    void InitializeHud(InstanceState* state, Map* map);
    void BuildBossTracking(InstanceState* state);
    void SetHudWorldState(InstanceState* state, Map* map, uint32 worldStateId, uint32 value);
    void SyncHudToPlayer(InstanceState* state, Player* player) const;
    void UpdateHud(InstanceState* state, Map* map, bool forceBroadcast, std::string_view reason = {});
    void ProcessHudUpdatesInternal(InstanceState* state, Map* map);
    void MaybeSendAioSnapshot(InstanceState* state, Map* map, std::string_view reason, bool forceBroadcast);
    void PersistHudSnapshot(InstanceState* state, std::string_view payload, bool forceUpdate);
    void ClearHudSnapshot(InstanceState* state);
    int32 GetBossIndex(InstanceState const* state, uint32 bossEntry) const;
    void MarkBossKilled(InstanceState* state, Map* map, uint32 bossEntry);
    std::string GetMapDisplayName(uint32 mapId) const;

    // Cache-only lookup - never queries. Returns 0 on a miss so the HUD simply
    // omits the personal best rather than stalling the world thread.
    uint32 GetBestRunDuration(uint32 mapId, uint8 keystoneLevel) const;
    void UpdateBestRunDuration(uint32 mapId, uint8 keystoneLevel, uint32 durationSeconds);
    uint64 MakeBestRunCacheKey(uint32 mapId, uint8 keystoneLevel) const;

    // Guards every container below. Instances update on MapUpdate.Threads
    // worker threads while the 1s sweep runs on the world thread, so an
    // unsynchronised rehash in GetOrCreateState could corrupt a concurrent
    // GetState walk. Recursive because the call graph legitimately re-enters
    // through public methods (TryActivateKeystone -> CanActivateKeystone,
    // HandleBossDeath -> GenerateBossLoot -> ShouldSuppressLoot, ...).
    mutable std::recursive_mutex _stateMutex;

    std::unordered_map<uint64, InstanceState> _instanceStates;
    std::unordered_map<uint32, std::unordered_set<uint32>> _mapBossEntries;
    std::unordered_map<uint32, std::unordered_set<uint32>> _mapFinalBossEntries;

    // The three read-through caches below each have their own narrow mutex
    // rather than living under _stateMutex. That keeps their warmers callable
    // from outside the run lock, so the DB read never happens while _stateMutex
    // is held. Lock order is always _stateMutex -> cache mutex; none of these
    // ever reach back for _stateMutex, so the order cannot invert.
    struct EntranceLocation
    {
        bool loaded = false;
        bool valid = false;
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
        float o = 0.0f;
    };

    mutable std::mutex _bestRunCacheMutex;
    mutable std::unordered_map<uint64, uint32> _bestRunDurationCache;

    mutable std::mutex _entranceCacheMutex;
    mutable std::unordered_map<uint32, EntranceLocation> _entranceCache;

    // Keyed (seasonId << 32) | weekNumber.
    mutable std::mutex _affixScheduleMutex;
    mutable std::unordered_map<uint64, std::vector<WeeklyAffixInfo>> _weeklyAffixCache;
};

inline bool MythicPlusRunManager::CanActivateKeystone(Player* player,
    GameObject* font, KeystoneDescriptor& outDescriptor,
    std::string& outErrorText, uint8 forcedKeystoneLevel)
{
    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    outErrorText.clear();

    if (!player || !font)
    {
        outErrorText = "Invalid keystone activation request.";
        return false;
    }

    if (!IsKeystoneRequirementEnabled())
    {
        outErrorText = "Mythic+ keystones are currently disabled.";
        return false;
    }

    Map* map = font->GetMap();
    if (!map || !map->IsDungeon())
    {
        outErrorText = "The Font of Power must be used inside a dungeon instance.";
        return false;
    }

    if (sMythicScaling->ResolveDungeonDifficulty(map) != DUNGEON_DIFFICULTY_EPIC)
    {
        outErrorText = "Set the instance to Mythic difficulty before activating a keystone.";
        return false;
    }

    DungeonProfile* profile = sMythicScaling->GetDungeonProfile(map->GetId());
    if (!profile || !profile->mythicEnabled)
    {
        outErrorText = "This dungeon is not configured for Mythic+ runs yet.";
        return false;
    }

    if (forcedKeystoneLevel)
    {
        // GM/test path: activate with an explicit key level without inventory item.
        constexpr uint8 MAX_FORCED_KEYSTONE_LEVEL = 30;
        if (forcedKeystoneLevel < MythicPlusConstants::MIN_KEYSTONE_LEVEL ||
            forcedKeystoneLevel > MAX_FORCED_KEYSTONE_LEVEL)
        {
            outErrorText = Acore::StringFormat(
                "Forced keystone level must be between {} and {}.",
                MythicPlusConstants::MIN_KEYSTONE_LEVEL,
                MAX_FORCED_KEYSTONE_LEVEL);
            return false;
        }

        outDescriptor.mapId = map->GetId();
        outDescriptor.level = forcedKeystoneLevel;
        outDescriptor.seasonId = GetCurrentSeasonId();
        outDescriptor.expiresOn = 0;
        outDescriptor.ownerGuid = player->GetGUID();
    }
    else if (!LoadGroupKeystone(player, map->GetId(), outDescriptor))
    {
        outErrorText = "Nobody in your group has a valid keystone for this dungeon.";
        return false;
    }

    if (outDescriptor.level == 0)
    {
        outErrorText = "Keystone data is invalid. Please relog or contact a GM.";
        return false;
    }

    uint32 seasonId = outDescriptor.seasonId ? outDescriptor.seasonId : GetCurrentSeasonId();
    if (sConfigMgr->GetOption<bool>("MythicPlus.FeaturedOnly", true) && !IsDungeonFeaturedThisSeason(map->GetId(), seasonId))
    {
        outErrorText = "This dungeon is not featured in the current Mythic+ season.";
        return false;
    }

    if (InstanceState* state = GetState(map))
    {
        if (state->keystoneLevel > 0 && !state->failed && !state->completed)
        {
            outErrorText = "A keystone is already active in this instance.";
            return false;
        }
    }

    return true;
}

#define sMythicRuns MythicPlusRunManager::instance()

// Exported for mod-playerbots, whose DCMythicPlusBots.cpp re-declares these:
// scripts.lib does not export its include directory to modules.lib. Both
// libraries link into worldserver, so the symbols resolve at the final link -
// but only while the signatures stay byte-for-byte identical on both sides.
namespace DCMythicPlusBots
{
    bool StartBotRun(Player* activator, uint8 keystoneLevel, std::string& outError);
    bool AbortRun(Map* map, std::string const& reason);
    uint8 GetRunPhase(Map* map);
    void GetRemainingBossEntries(Map* map, std::vector<uint32>& out);

    // Great Vault for bots, which have no vault panel. All three work on the
    // claim week (last week, see GreatVaultMgr::ClaimVaultItemReward).
    // Candidates: characters with a successful bot Mythic+ run that week and no
    // claim recorded for it - online or not, players filtered by the caller.
    void GetBotVaultCandidates(std::vector<uint32>& outGuids);
    // Builds the bot's reward pool if needed and returns it as (slot, itemId).
    void GetBotVaultChoices(Player* bot, std::vector<std::pair<uint8, uint32>>& out);
    bool ClaimBotVaultReward(Player* bot, uint8 slot, uint32 itemId);
}

#endif // DC_MYTHICPLUS_RUN_MANAGER_H
