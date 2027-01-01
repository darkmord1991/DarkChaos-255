/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license
 * Copyright (C) 2025+ DarkChaos-255 Custom Scripts
 */

#include "dc_mythicplus_run_manager.h"
#include "DC/Seasons/DCWeeklyResetHub.h"
#include "DC/dc_constants.h"

#include "AchievementMgr.h"
#include "Chat.h"
#include "Config.h"
#include "Creature.h"
#include "DatabaseEnv.h"
#include "DBCStores.h"
#include "GameObject.h"
#include "GameTime.h"
#include "Tokenize.h"
#include <set>
#include "Group.h"
#include "Item.h"
#include "InstanceScript.h"
#include "Log.h"
#include "Map.h"
#include "MapMgr.h"
#include "DC/CrossSystem/CrossSystemAffixes.h"
#include "DC/CrossSystem/CrossSystemCommon.h"
#include "DC/CrossSystem/EventBus.h"
#include "DC/CrossSystem/SeasonResolver.h"
#include "DC/ItemUpgrades/ItemUpgradeManager.h"
#include "ObjectGuid.h"
#include "dc_mythicplus_difficulty_scaling.h"
#include "dc_mythicplus_constants.h"
#include "dc_mythicplus_affixes.h"
#include "dc_mythicplus_spectator.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "StringFormat.h"

#include "World.h"
#include "DC/AddonExtension/dc_addon_groupfinder_mgr.h"
#include "DC/AddonExtension/dc_addon_namespace.h"
#include "DC/AddonExtension/dc_addon_mythicplus.h"
#include "DC/DungeonQoL/dc_dungeon_qol.h"
#include "DC/GreatVault/GreatVault.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <sstream>

// Forward-declared rather than included: the only thing Mythic+ needs from the
// DENC addon module is "re-evaluate the standalone boss tracker for this map",
// and pulling in the whole addon-protocol header for one call would drag the
// AddonExtension layer into every Mythic+ TU.
namespace DCAddon { namespace Encounters { void RefreshForMap(Map* map); } }

namespace
{
constexpr uint32 DEFAULT_VAULT_TOKENS[3] = { 50, 100, 150 };
constexpr uint32 DEFAULT_HUD_TIMER_SECONDS = 2400; // 40 minutes baseline
constexpr uint32 DEFAULT_HUD_PER_BOSS = 60;        // +1 minute per boss over baseline
constexpr uint32 DEFAULT_HUD_UPDATE_INTERVAL = 1;  // seconds
constexpr uint64 MILLISECONDS_PER_SECOND = 1000;
constexpr uint32 COUNTDOWN_BARRIER_ENTRY = 700003;
constexpr uint32 COUNTDOWN_BARRIER_EARLY_DESPAWN_SECONDS = 1;

// Time-graded keystone upgrade and its token bonus (MythicPlus.Upgrade.*).
constexpr uint32 DEFAULT_UPGRADE_THREE_LEVELS_TIME_LEFT_PCT = 55;
constexpr uint32 DEFAULT_UPGRADE_TWO_LEVELS_TIME_LEFT_PCT = 40;
constexpr uint32 DEFAULT_UPGRADE_BONUS_TOKENS_PCT_PER_LEVEL = 25;
constexpr uint8 UPGRADE_STEPS_TIMED = 1;
constexpr uint8 UPGRADE_STEPS_TWO_LEVELS = 2;
constexpr uint8 UPGRADE_STEPS_THREE_LEVELS = 3;
constexpr uint32 PERCENT = 100;
// Ceiling on the summed token bonus (grade + personal best), so a typo in the
// config cannot mint thousands of tokens per run.
constexpr uint32 MAX_TOKEN_BONUS_PCT = 500;

// Enemy forces: share of the start-time hostile trash a run has to kill.
constexpr float DEFAULT_FORCES_CLEAR_SHARE = 0.58f;
// Absorbs float error in count * share, so 50 * 0.58 needs 29 and not 30.
constexpr double FORCES_SHARE_EPSILON = 1e-6;
constexpr uint32 FORCES_ANNOUNCE_STEP_PCT = 25;

// Personal best token bonus.
constexpr uint32 DEFAULT_PERSONAL_BEST_BONUS_PCT = 20;

constexpr std::string_view HUD_REASON_PERIODIC = "tick";
constexpr char const* HUD_CACHE_TABLE = "dc_mplus_hud_cache";

struct ParticipantPresence
{
    bool hasTrackedParticipant = false;
    bool hasLivingParticipant = false;
};

ParticipantPresence GetParticipantPresence(
    MythicPlusRunManager::InstanceState const* state, Map* map)
{
    ParticipantPresence presence;
    if (!state || !map)
        return presence;

    Map::PlayerList const& players = map->GetPlayers();
    for (auto const& ref : players)
    {
        Player* player = ref.GetSource();
        if (!player || !player->GetSession())
            continue;

        if (state->participants.find(player->GetGUID().GetCounter()) ==
            state->participants.end())
        {
            continue;
        }

        presence.hasTrackedParticipant = true;
        if (player->IsAlive())
        {
            presence.hasLivingParticipant = true;
            break;
        }
    }

    return presence;
}

// Spectators stand inside the run's instance but take no part in it. The pending id covers the moment of
// arrival, before the spectator session is visible to every caller.
bool StandsAsSpectator(Player* player)
{
    return sMythicSpectator.IsSpectating(player) || player->HasPendingSpectatorForBG(player->GetInstanceId());
}

bool HasParticipantInside(MythicPlusRunManager::InstanceState const& state)
{
    for (ObjectGuid::LowType const guidLow : state.participants)
        if (Player* player = ObjectAccessor::FindConnectedPlayer(ObjectGuid::Create<HighGuid::Player>(guidLow)))
            if (player->GetMapId() == state.mapId && player->GetInstanceId() == state.instanceId &&
                !StandsAsSpectator(player))
                return true;

    return false;
}

// Ends the root of ApplyCountdownRoot. A root from an aura stays (SetControlled checks that).
void LiftCountdownRoot(Player* player)
{
    if (player && player->HasUnitState(UNIT_STATE_ROOT))
        player->SetControlled(false, UNIT_STATE_ROOT);
}

void LiftCountdownRoot(Map* map)
{
    if (!map)
        return;

    for (auto const& ref : map->GetPlayers())
        LiftCountdownRoot(ref.GetSource());
}

uint32 GetCountdownRemainingSeconds(uint64 countdownStartedMs,
    uint32 countdownDurationSeconds, uint64 nowMs)
{
    if (countdownDurationSeconds == 0)
        return 0;

    uint64 durationMs = static_cast<uint64>(countdownDurationSeconds) *
        MILLISECONDS_PER_SECOND;
    uint64 countdownEndMs = countdownStartedMs + durationMs;
    if (nowMs >= countdownEndMs)
        return 0;

    uint64 remainingMs = countdownEndMs - nowMs;
    return static_cast<uint32>((remainingMs + MILLISECONDS_PER_SECOND - 1) /
        MILLISECONDS_PER_SECOND);
}

uint32 GetConfiguredTokenItem()
{
    // 0 means "unset": ResolveValidTokenItem treats that as a hard failure and
    // logs, rather than silently handing out item 0.
    if (sConfigMgr->GetOption<bool>("ItemUpgrade.Currency.UseSeasonalCurrency", false))
        return sConfigMgr->GetOption<uint32>("DarkChaos.Seasonal.TokenItemID", 0u);

    return sConfigMgr->GetOption<uint32>("ItemUpgrade.Currency.TokenId", 0u);
}

uint32 ResolveValidTokenItem(uint32 configuredToken, uint32 mapId, std::string_view source)
{
    if (configuredToken && sObjectMgr->GetItemTemplate(configuredToken))
        return configuredToken;

    uint32 fallbackToken = GetConfiguredTokenItem();
    if (fallbackToken && sObjectMgr->GetItemTemplate(fallbackToken))
    {
        LOG_WARN("mythic.run", "Invalid Mythic+ token {} from {} (map {}), using {}", configuredToken, source, mapId, fallbackToken);
        return fallbackToken;
    }

    LOG_ERROR("mythic.run", "Invalid Mythic+ token {} from {} (map {}), fallback {} missing", configuredToken, source, mapId, fallbackToken);
    return 0;
}

std::string EscapeJson(std::string_view input)
{
    return DarkChaos::CrossSystem::Utils::EscapeJson(input);
}

}

MythicPlusRunManager* MythicPlusRunManager::instance()
{
    static MythicPlusRunManager instance;
    return &instance;
}

void MythicPlusRunManager::Reset()
{
    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    for (auto& [_, state] : _instanceStates)
        DespawnCountdownBarrier(&state, nullptr);

    _instanceStates.clear();
    CacheBossMetadata();

    {
        std::lock_guard<std::mutex> bestRunGuard(_bestRunCacheMutex);
        _bestRunDurationCache.clear();
    }
    {
        std::lock_guard<std::mutex> entranceGuard(_entranceCacheMutex);
        _entranceCache.clear();
    }
    {
        std::lock_guard<std::mutex> affixGuard(_affixScheduleMutex);
        _weeklyAffixCache.clear();
    }

    CharacterDatabase.DirectExecute("DELETE FROM `{}`", HUD_CACHE_TABLE);
    LOG_INFO("mythic.run", "Mythic+ Run Manager reset complete");
}

namespace
{
    // The Violet Hold draws two of its six prisoners at random, but instance_encounters credits "First Prisoner" to
    // Erekem and "Second Prisoner" to Moragg: a keystone only completed when exactly those two came out
    // (MAP_VIOLET_HOLD is the stock 608 from AreaDefines.h).
    constexpr std::array<uint32, 2> VIOLET_HOLD_PRISONER_SLOTS = { 29315, 29316 }; // Erekem, Moragg
    constexpr std::array<uint32, 6> VIOLET_HOLD_PRISONERS =
        { 29266, 29312, 29313, 29314, 29315, 29316 }; // Xevozz, Lavanthor, Ichoron, Zuramat, Erekem, Moragg

    bool IsVioletHoldPrisoner(uint32 entry)
    {
        return std::find(VIOLET_HOLD_PRISONERS.begin(), VIOLET_HOLD_PRISONERS.end(), entry) !=
            VIOLET_HOLD_PRISONERS.end();
    }

    // A faction-dependent boss whose encounter credits only one side's version: instance_encounters 519 "Frozen
    // Commander" names Commander Stoutbeard, so a group that meets Commander Kolurg never earned it.
    struct BossStandIn
    {
        uint32 mapId;
        uint32 entry;
        uint32 creditEntry;
    };

    constexpr std::array<BossStandIn, 7> BOSS_STAND_INS = { {
        { MAP_THE_NEXUS, 26798, 26796 }, // Commander Kolurg -> Commander Stoutbeard
        { 960, 58826, 59051 }, // Temple of the Jade Serpent: Zao Sunseeker -> Strife, one of its two tales
        { 859, 52269, 52258 }, // Zul'Gurub, Cache of Madness: Renataki -> Gri'lek, one of the four stands there
        { 859, 52271, 52258 }, // Hazza'rah -> Gri'lek
        { 859, 52286, 52258 }, // Wushoolay -> Gri'lek
        { 938, 54544, 54123 }, // End Time: Echo of Tyrande -> Echo of Sylvanas, one of the two is drawn
        { 938, 54431, 54445 }, // Echo of Baine -> Echo of Jaina, one of the two is drawn
    } };

    uint32 GetStandInCredit(uint32 mapId, uint32 entry)
    {
        for (BossStandIn const& standIn : BOSS_STAND_INS)
            if (standIn.mapId == mapId && standIn.entry == entry)
                return standIn.creditEntry;

        return 0;
    }

    // Hostile spawns that do not count for the enemy forces of a keystone, because most of them live off the way to the
    // bosses. IsEnemyForcesCandidate asks for them, so they are missing in the total and as a kill alike.
    struct ForcesExemption
    {
        uint32 mapId;
        uint32 entry;
    };

    constexpr std::array<ForcesExemption, 2> FORCES_EXEMPTIONS = { {
        { 859, 52413 }, // Zul'Gurub: Zulian Gnasher, in the rivers
        { 859, 52418 }, // Zul'Gurub: Lost Offspring of Gahz'ranka, in the rivers
    } };

    bool IsExemptFromForces(uint32 mapId, uint32 entry)
    {
        for (ForcesExemption const& exemption : FORCES_EXEMPTIONS)
            if (exemption.mapId == mapId && exemption.entry == entry)
                return true;

        return false;
    }

    // Trial of the Champion (trial_of_the_champion.h): DATA_INSTANCE_PROGRESS and INSTANCE_PROGRESS_CHAMPIONS_UNMOUNTED.
    constexpr uint32 TOC_DATA_INSTANCE_PROGRESS = 4;
    constexpr uint32 TOC_PROGRESS_CHAMPIONS_UNMOUNTED = 5;

    // The Grand Champions fight mounted first, then on foot.
    constexpr std::array<uint32, 10> TOC_GRAND_CHAMPIONS = {
        34705, 34702, 34701, 34657, 34703, // Jacob, Ambrose, Colosos, Jaelyne, Lana
        35572, 35569, 35571, 35570, 35617  // Mokra, Eressea, Runok, Zul'tore, Visceri
    };

    // Their mounted minions exist only in the joust.
    constexpr std::array<uint32, 10> TOC_JOUST_MINIONS = {
        35329, 35328, 35331, 35330, 35332, // Ironforge, Stormwind, Gnomeregan, Exodar, Darnassus
        35314, 35326, 35325, 35323, 35327  // Orgrimmar, Silvermoon, Thunder Bluff, Sen'jin, Undercity
    };

    bool IsTocGrandChampion(uint32 entry)
    {
        return std::find(TOC_GRAND_CHAMPIONS.begin(), TOC_GRAND_CHAMPIONS.end(), entry) != TOC_GRAND_CHAMPIONS.end();
    }

    bool IsTocJoustMinion(uint32 entry)
    {
        return std::find(TOC_JOUST_MINIONS.begin(), TOC_JOUST_MINIONS.end(), entry) != TOC_JOUST_MINIONS.end();
    }

    struct TocGrandChampionCollector
    {
        std::vector<ObjectGuid> champions;

        void Visit(MapStoredObjectsOf<Creature>& creatures)
        {
            for (auto const& [guid, creature] : creatures)
                if (creature && creature->IsAlive() && IsTocGrandChampion(creature->GetEntry()))
                    champions.push_back(guid);
        }

        template<class T>
        void Visit(MapStoredObjectsOf<T>&) { }
    };

    struct CreatureCollector
    {
        std::vector<Creature*> creatures;

        void Visit(MapStoredObjectsOf<Creature>& stored)
        {
            creatures.reserve(stored.size());
            for (auto const& [guid, creature] : stored)
                if (creature)
                    creatures.push_back(creature);
        }

        template<class T>
        void Visit(MapStoredObjectsOf<T>&) { }
    };

    // By its template an enemy, whatever its script has made of it for now: the kings in the Halls of Valor sit
    // peacefully on their thrones until somebody talks to them.
    bool IsEnemyByTemplate(Creature const* creature)
    {
        FactionTemplateEntry const* faction = sFactionTemplateStore.LookupEntry(
            creature->GetCreatureTemplate()->faction);
        return faction && faction->IsHostileToPlayers();
    }
}

bool MythicPlusRunManager::IsKeystoneExemptJouster(Creature const* creature) const
{
    if (!creature || creature->GetMapId() != MAP_TRIAL_OF_THE_CHAMPION)
        return false;

    uint32 const entry = creature->GetEntry();
    if (IsTocJoustMinion(entry))
        return true;

    if (!IsTocGrandChampion(entry))
        return false;

    InstanceScript const* instance = creature->GetInstanceScript();
    return instance && instance->GetData(TOC_DATA_INSTANCE_PROGRESS) < TOC_PROGRESS_CHAMPIONS_UNMOUNTED;
}

void MythicPlusRunManager::ApplyDeferredJoustScaling(InstanceState* state, Map* map)
{
    if (!state || !map || state->joustScaled || state->mapId != MAP_TRIAL_OF_THE_CHAMPION)
        return;

    InstanceMap* instanceMap = map->ToInstanceMap();
    InstanceScript* instance = instanceMap ? instanceMap->GetInstanceScript() : nullptr;
    if (!instance || instance->GetData(TOC_DATA_INSTANCE_PROGRESS) < TOC_PROGRESS_CHAMPIONS_UNMOUNTED)
        return;

    state->joustScaled = true;

    TocGrandChampionCollector collector;
    TypeContainerVisitor<TocGrandChampionCollector, MapStoredObjectTypesContainer> visitor(collector);
    visitor.Visit(map->GetObjectsStore());

    // SelectLevel refills health, so each champion keeps the share it had: this sweep can land after the attack.
    uint32 scaled = 0;
    for (ObjectGuid const& guid : collector.champions)
    {
        Creature* champion = map->GetCreature(guid);
        if (!champion || !champion->IsAlive())
            continue;

        float const healthPct = champion->GetHealthPct();
        champion->SelectLevel();
        champion->SetHealth(std::max<uint32>(1, uint32(champion->GetMaxHealth() * healthPct / 100.0f)));
        ++scaled;
    }

    LOG_INFO("mythic.run", "Trial of the Champion instance {}: the joust is over, {} Grand Champion(s) now carry the +{} "
             "keystone scaling", map->GetInstanceId(), scaled, uint32(state->keystoneLevel));
}

void MythicPlusRunManager::CacheBossMetadata()
{
    _mapBossEntries.clear();
    _mapFinalBossEntries.clear();

    // `DungeonEncounter.dbc` is loaded into `sDungeonEncounterStore`.
    // We intentionally avoid the world DB table `dungeonencounter_dbc` here.
    //                                            0         1            2                3
    QueryResult result = WorldDatabase.Query("SELECT entry, creditType, creditEntry, lastEncounterDungeon FROM instance_encounters");

    if (!result)
    {
        LOG_WARN("mythic.run", "Boss metadata query returned no rows (instance_encounters empty); defaulting to creature flags only");
        return;
    }

    uint32 bossEntries = 0;
    uint32 finalEntries = 0;

    do
    {
        Field* fields = result->Fetch();
        uint32 encounterId = fields[0].Get<uint32>();
        uint8 creditType = fields[1].Get<uint8>();
        uint32 bossEntry = fields[2].Get<uint32>();
        uint16 lastEncounterDungeon = fields[3].Get<uint16>();

        // Match `ObjectMgr::LoadInstanceEncounters()` logic: only creature-kill credits set boss flags.
        if (creditType != ENCOUNTER_CREDIT_KILL_CREATURE)
            continue;

        DungeonEncounterEntry const* dungeonEncounter = sDungeonEncounterStore.LookupEntry(encounterId);
        if (!dungeonEncounter)
        {
            // Keep log noise low; this can happen if server DBCs are missing/mismatched.
            LOG_DEBUG("mythic.run", "Missing DungeonEncounter DBC entry for encounter id {} (from instance_encounters); skipping", encounterId);
            continue;
        }

        uint32 mapId = dungeonEncounter->mapId;

        auto& bossSet = _mapBossEntries[mapId];
        if (bossSet.insert(bossEntry).second)
            ++bossEntries;

        if (lastEncounterDungeon > 0)
        {
            auto& finalSet = _mapFinalBossEntries[mapId];
            if (finalSet.insert(bossEntry).second)
                ++finalEntries;
        }
    }
    while (result->NextRow());

    if (!bossEntries)
    {
        LOG_WARN("mythic.run", "Boss metadata loaded from instance_encounters but no usable entries were cached; defaulting to creature flags only");
        return;
    }

    // Every Violet Hold prisoner is a boss, not only the two the encounters name (MarkBossKilled fills their slots).
    if (auto itr = _mapBossEntries.find(MAP_VIOLET_HOLD); itr != _mapBossEntries.end())
        for (uint32 entry : VIOLET_HOLD_PRISONERS)
            if (itr->second.insert(entry).second)
                ++bossEntries;

    // A stand-in is a boss wherever the boss it stands in for is one (MarkBossKilled stamps that boss's credit).
    for (BossStandIn const& standIn : BOSS_STAND_INS)
    {
        auto itr = _mapBossEntries.find(standIn.mapId);
        if (itr != _mapBossEntries.end() && itr->second.count(standIn.creditEntry) &&
            itr->second.insert(standIn.entry).second)
            ++bossEntries;
    }

    LOG_INFO("mythic.run", "Cached {} boss entries ({} marked final) across {} maps for Mythic+ detection", bossEntries, finalEntries, _mapBossEntries.size());
}

// The dc_mplus_hud_cache table is created by the SQL migration, not at runtime.

void MythicPlusRunManager::PersistHudSnapshot(InstanceState* state, std::string_view payload, bool forceUpdate)
{
    if (!state || state->instanceKey == 0)
        return;

    std::string serialized(payload);
    if (!forceUpdate && state->lastHudPayload == serialized)
        return;

    state->lastHudPayload = serialized;

    std::string escapedPayload = serialized;
    CharacterDatabase.EscapeString(escapedPayload);

    // Use millisecond precision so rapid state transitions (e.g. countdown -> start)
    // are never collapsed into the same cache version.
    //
    // Async Execute, not DirectExecute: this runs once per active instance per
    // snapshot interval plus a forced write on every death, boss kill, wipe and
    // countdown tick. DirectExecute blocked the world thread on a MySQL
    // round-trip each time. Nothing reads the row back synchronously.
    uint64 updatedAt = GameTime::GetGameTimeMS().count();
    CharacterDatabase.Execute(
        "INSERT INTO `{}` (`instance_key`, `map_id`, `instance_id`, `owner_guid`, `keystone_level`, `season_id`, `payload`, `updated_at`) "
        "VALUES ({}, {}, {}, {}, {}, {}, '{}', {}) "
        "ON DUPLICATE KEY UPDATE `map_id` = VALUES(`map_id`), `instance_id` = VALUES(`instance_id`), "
        "`owner_guid` = VALUES(`owner_guid`), `keystone_level` = VALUES(`keystone_level`), "
        "`season_id` = VALUES(`season_id`), `payload` = VALUES(`payload`), `updated_at` = VALUES(`updated_at`)",
        HUD_CACHE_TABLE,
        state->instanceKey,
        state->mapId,
        state->instanceId,
        state->ownerGuid.GetCounter(),
        uint32(state->keystoneLevel),
        state->seasonId,
        escapedPayload,
        updatedAt);
}

void MythicPlusRunManager::ClearHudSnapshot(InstanceState* state)
{
    if (!state || state->instanceKey == 0)
        return;

    state->lastHudPayload.clear();
    CharacterDatabase.Execute(
        "DELETE FROM `{}` WHERE `instance_key` = {}",
        HUD_CACHE_TABLE,
        state->instanceKey);
}

// Deliberately does NOT take _stateMutex.
//
// _mapBossEntries and _mapFinalBossEntries are populated once by
// CacheBossMetadata() during OnStartup and are read-only afterwards, so no lock
// is needed - and taking one here would be actively harmful. Historically the
// affix handlers called this while MythicPlusAffixManager held its global
// dispatch lock (now gone - handlers run unlocked and guard their own state),
// whereas TryActivateKeystone takes _stateMutex and then calls into
// sAffixMgr->ActivateAffixes. Locking here would risk re-creating that
// lock-order inversion between the two managers.
bool MythicPlusRunManager::IsRecognizedBoss(uint32 mapId, uint32 bossEntry) const
{
    auto itr = _mapBossEntries.find(mapId);
    if (itr == _mapBossEntries.end())
        return false;

    return itr->second.find(bossEntry) != itr->second.end();
}

bool MythicPlusRunManager::IsBossCreature(Creature const* creature) const
{
    if (!creature)
        return false;

    if (creature->IsDungeonBoss())
        return true;

    // Use cached metadata check
    Map const* map = creature->GetMap();
    if (!map)
        return false;

    return IsRecognizedBoss(map->GetId(), creature->GetEntry());
}

bool MythicPlusRunManager::TryActivateKeystone(Player* player,
    GameObject* font, uint8 forcedKeystoneLevel,
    uint8 lockedInventoryLevel, ObjectGuid lockedKeystoneOwner)
{
    // Warm every read-through cache this activation will touch BEFORE taking
    // the run lock. Each of these is a blocking DB round-trip; performing one
    // while holding _stateMutex would stall every other Mythic+ instance on the
    // realm for its duration.
    if (font)
    {
        if (Map* activationMap = font->GetMap())
        {
            WarmEntranceLocation(activationMap->GetId());

            uint8 warmLevel = forcedKeystoneLevel ? forcedKeystoneLevel : lockedInventoryLevel;
            if (warmLevel)
                WarmBestRunDurationCache(activationMap->GetId(), warmLevel);
        }
    }
    WarmWeeklyAffixCache(GetCurrentSeasonId());

    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    if (forcedKeystoneLevel && lockedInventoryLevel)
    {
        SendGenericError(player, "Invalid activation request: forced and locked key levels cannot be combined.");
        return false;
    }

    uint8 validationKeystoneLevel =
        forcedKeystoneLevel ? forcedKeystoneLevel : lockedInventoryLevel;

    KeystoneDescriptor descriptor;
    std::string validationError;
    if (!CanActivateKeystone(player, font, descriptor, validationError,
        validationKeystoneLevel))
    {
        SendGenericError(player, validationError);
        return false;
    }

    if (!player || !font)
        return false;

    Map* map = font->GetMap();
    if (!map)
        return false;

    DungeonProfile* profile = sMythicScaling->GetDungeonProfile(map->GetId());
    if (!profile)
        return false;

    // A group needs one keystone between them, so the key is not necessarily the
    // activator's (see LoadGroupKeystone). Resolve who actually carries it: they
    // pay for the run, and they are the one the refund/upgrade must go back to.
    // The ready-check path re-validates through the forced-level branch, which
    // overwrites descriptor.ownerGuid, so the reserved owner is passed in.
    ObjectGuid keyOwnerGuid = lockedKeystoneOwner ? lockedKeystoneOwner : descriptor.ownerGuid;
    Player* keyOwner = player;
    if (!forcedKeystoneLevel && keyOwnerGuid && keyOwnerGuid != player->GetGUID())
    {
        Player* owner = ObjectAccessor::FindPlayer(keyOwnerGuid);
        if (!owner || owner->GetMapId() != map->GetId() ||
            owner->GetInstanceId() != map->GetInstanceId())
        {
            SendGenericError(player,
                "The group member carrying the keystone is no longer in this instance.");
            return false;
        }

        keyOwner = owner;
    }

    InstanceState* state = GetOrCreateState(map);
    if (!state)
    {
        SendGenericError(player, "Unable to initialize Mythic+ state for this instance.");
        return false;
    }

    state->mapId = map->GetId();
    state->instanceId = map->GetInstanceId();
    state->difficulty = sMythicScaling->ResolveDungeonDifficulty(map);
    state->keystoneLevel = descriptor.level;
    state->seasonId = descriptor.seasonId ? descriptor.seasonId : GetCurrentSeasonId();
    state->ownerGuid = keyOwner->GetGUID();
    state->startedAt = 0; // Will be set after countdown
    state->deaths = 0;
    state->wipes = 0;
    state->failed = false;
    state->completed = false;
    state->tokensGranted = false;
    state->countdownActive = false;
    state->scalingApplied = false;
    state->countdownStarted = 0;
    state->participants.clear();
    state->joinedAt.clear();
    state->bots.clear();
    state->botRun = false;
    state->lootAwards.clear();
    state->awardedItemsByPlayer.clear();
    state->recentBossEvades.clear();
    state->bossDeathTimes.clear();
    state->bossKillStamps.clear();
    state->joustScaled = false;
    state->bossOrder.clear();
    state->bossNames.clear();
    state->bossIndexLookup.clear();
    state->activeAffixes.clear();
    state->hudWorldStates.clear();
    state->hudInitialized = false;
    state->hudTimerDuration = GetHudTimerDuration(state->mapId, state->keystoneLevel);
    state->timerEndsAt = 0;
    state->timerExpired = false;
    state->announcedCountdownSeconds.clear();
    state->lastHudBroadcast = 0;
    state->lastAioBroadcast = 0;
    state->lootGrantedBosses.clear();
    state->finalBossLootGranted = false;
    state->cancellationVotes.clear();
    state->cancellationVoteStarted = 0;
    state->cancellationPending = false;
    state->abandonedAt = 0;
    state->npcsKilled = 0;
    state->bossesKilled = 0;
    state->tokensAwarded = 0;
    state->tokensByPlayer.clear();
    state->tokenBonusPctByPlayer.clear();
    state->personalBestPlayers.clear();
    state->upgradeLevel = 0;
    state->upgradeSteps = 0;
    state->timeLeftPct = 0;
    state->keystoneUpgraded = false;
    state->deathPenaltySeconds = 0;
    state->timePenaltyTotal = 0;
    state->forcesGateCompletion = false;
    state->forcesTotal = 0;
    state->forcesRequired = 0;
    state->forcesKilled = 0;
    state->forcesRoster.clear();
    state->forcesCounted.clear();
    state->forcesAnnouncedSteps = 0;
    state->forcesMissingAnnounced = false;
    state->lastBossGuid.Clear();
    state->lastBossEntry = 0;
    state->personalBestSeconds.clear();
    state->deathsByPlayer.clear();
    state->deathsByBoss.clear();
    BuildBossTracking(state);
    RegisterGroupMembers(player, state);

    // Seasonal validation - check if dungeon is featured this season
    if (sConfigMgr->GetOption<bool>("MythicPlus.FeaturedOnly", true))
    {
        if (!IsDungeonFeaturedThisSeason(map->GetId(), state->seasonId))
        {
            SendGenericError(player, "This dungeon is not featured in the current Mythic+ season.");
            ClearHudSnapshot(state);
            _instanceStates.erase(state->instanceKey);
            return false;
        }
    }

    // Affix activation - apply weekly affixes to the run
    if (sConfigMgr->GetOption<bool>("MythicPlus.Affixes.Enabled", false))
    {
        std::vector<uint32> affixes = GetWeeklyAffixes(state->seasonId);
        if (!affixes.empty())
        {
            ActivateAffixes(map, affixes, descriptor.level);
            AnnounceAffixes(player, affixes);
        }
    }

    uint32 consumedKeystoneItemId = 0;
    uint8 effectiveKeystoneLevel = descriptor.level;

    if (!forcedKeystoneLevel)
    {
        if (lockedInventoryLevel)
        {
            uint32 lockedItemId =
                MythicPlusConstants::GetItemIdFromKeystoneLevel(lockedInventoryLevel);

            // A key parked in an open trade window counts for HasItemCount, but
            // DestroyItemCount skips it: the run would start and keep the key
            if (!lockedItemId ||
                DarkChaos::ItemUpgrade::GetSpendableItemCount(keyOwner, lockedItemId) < 1)
            {
                std::string const ownerLabel = keyOwner == player
                    ? std::string("your inventory")
                    : Acore::StringFormat("{}'s inventory", keyOwner->GetName());

                SendGenericError(player,
                    Acore::StringFormat(
                        "Ready-check keystone +{} is no longer in {}.",
                        uint32(lockedInventoryLevel), ownerLabel));
                ClearHudSnapshot(state);
                _instanceStates.erase(state->instanceKey);
                return false;
            }

            keyOwner->DestroyItemCount(lockedItemId, 1, true);
            consumedKeystoneItemId = lockedItemId;
            effectiveKeystoneLevel = lockedInventoryLevel;

            LOG_INFO("mythic.run",
                "Consumed locked ready-check keystone +{} (item {}) from player {}",
                uint32(lockedInventoryLevel), consumedKeystoneItemId,
                keyOwner->GetGUID().GetCounter());
        }
        else
        {
            ConsumePlayerKeystone(keyOwner, &consumedKeystoneItemId, &effectiveKeystoneLevel);
            if (effectiveKeystoneLevel == 0)
                effectiveKeystoneLevel = descriptor.level;
        }
    }

    // Keep all activation displays and runtime state aligned to the effective key.
    state->keystoneLevel = effectiveKeystoneLevel;
    descriptor.level = effectiveKeystoneLevel;
    state->hudTimerDuration =
        GetHudTimerDuration(state->mapId, state->keystoneLevel);

    LOG_INFO("mythic.run",
             "Activation audit: player {} map {} forced {} consumedItem {} effectiveKey +{}",
             player->GetGUID().GetCounter(),
             state->mapId,
             forcedKeystoneLevel ? uint32(forcedKeystoneLevel) : 0,
             consumedKeystoneItemId,
             uint32(effectiveKeystoneLevel));

    // Teleport all players to entrance
    TeleportGroupToEntrance(player, map);

    // Apply root to all players during countdown
    ApplyCountdownRoot(map);

    DespawnCountdownBarrier(state, map);
    SpawnCountdownBarrier(state, map, player);

    InitializeHud(state, map);

    // Respawn the dungeon BEFORE the countdown rather than after it.
    // ResetDungeonForRunStart only *triggers* the respawns - the creatures
    // actually pop in over the following seconds - so running it at countdown
    // end meant the group watched mobs vanish and trickle back while their
    // timer was already ticking. Doing it here lets the respawns settle behind
    // the barrier, and the run starts on a fully populated dungeon.
    ResetDungeonForRunStart(map);

    // Lock in Mythic+ scaling as soon as the keystone is committed so loaded
    // mobs are already refreshed during the visible start countdown. Must stay
    // after the reset: it scales what is currently spawned.
    ApplyKeystoneScaling(map, state->keystoneLevel);

    // Start the run countdown only after the prep work above has completed so
    // chat announcements and HUD countdowns share the same zero-point.
    uint32 countdownDuration = sConfigMgr->GetOption<uint32>("MythicPlus.CountdownDuration", 10);
    state->countdownStarted = GameTime::GetGameTimeMS().count();
    state->countdownActive = true;

    // Calculate scaling multiplier for display
    float hpMult = 0.0f, damageMult = 0.0f;
    sMythicScaling->CalculateMythicPlusMultipliers(descriptor.level, hpMult, damageMult);

    // Announce keystone activation with proper formatting
    AnnounceToInstance(map, "|cff00ff00=== Keystone Activated ===");
    AnnounceToInstance(map, ("Dungeon: |cffffffff" + profile->name + "|r").c_str());
    AnnounceToInstance(map, Acore::StringFormat("Keystone Level: |cffff8000+{}|r", descriptor.level));
    AnnounceToInstance(map, Acore::StringFormat("M+ Multiplier: |cffaaaaaa+{:.0f}% HP, +{:.0f}% Damage|r",
        (hpMult - 1.0f) * 100.0f, (damageMult - 1.0f) * 100.0f));
    AnnounceToInstance(map, Acore::StringFormat("Starting in: |cffffff00{} seconds...|r", countdownDuration));

    // Push an immediate HUD snapshot so clients pop the frame as soon as the countdown begins
    UpdateHud(state, map, true, "countdown_start");

    return true;
}

uint32 MythicPlusRunManager::GetKeystoneLevel(Map* map) const
{
    if (!map)
        return 0;

    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    auto itr = _instanceStates.find(MakeInstanceKey(map));
    if (itr == _instanceStates.end())
        return 0;

    return itr->second.keystoneLevel;
}

bool MythicPlusRunManager::RespawnPlayerAtEntrance(Player* player,
    float healthPct, bool* atCheckpoint)
{
    if (!player)
        return false;

    Map* map = player->GetMap();
    if (!map || !map->IsDungeon())
        return false;

    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    InstanceState const* state = GetState(map);
    if (!state || state->keystoneLevel == 0 || state->completed || state->failed)
        return false;

    if (healthPct <= 0.0f)
        healthPct = 0.5f;

    player->ResurrectPlayer(healthPct);
    player->SpawnCorpseBones();

    // The last killed boss when nobody is fighting (DungeonQoL checkpoint release), else the entrance.
    Position checkpoint;
    bool const useCheckpoint = DC::DungeonQoL::GetMythicPlusReleaseCheckpoint(map, checkpoint);
    if (useCheckpoint)
        player->GetMovementMgr().TeleportTo(map->GetId(), checkpoint.GetPositionX(), checkpoint.GetPositionY(),
            checkpoint.GetPositionZ(), checkpoint.GetOrientation());
    else
        TeleportPlayerToEntrance(player, map);

    if (atCheckpoint)
        *atCheckpoint = useCheckpoint;

    LOG_DEBUG("mythic.run", "Player {} released in Mythic+ +{} and was returned to the {}",
        player->GetName(), uint32(state->keystoneLevel), useCheckpoint ? "last boss checkpoint" : "dungeon entrance");
    return true;
}

void MythicPlusRunManager::RegisterPlayerEnter(Player* player)
{
    if (!player)
        return;

    Map* map = player->GetMap();
    if (!map || !map->IsDungeon())
        return;

    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    InstanceState* state = GetState(map);
    if (!state)
        return;

    AddParticipant(state, player);

    // Somebody is back in the run: stop the timer that InitiateCancellation started.
    if (state->cancellationPending && state->participants.count(player->GetGUID().GetCounter()) &&
        !StandsAsSpectator(player))
    {
        state->cancellationPending = false;
        state->abandonedAt = 0;
    }

    SyncHudToPlayer(state, player);
}

void MythicPlusRunManager::ReleaseCountdownRoot(Map* map, Player* player)
{
    if (!map || !player)
        return;

    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    InstanceState const* state = GetState(map);
    if (state && state->countdownActive)
        LiftCountdownRoot(player);
}

void MythicPlusRunManager::HandlePlayerDeath(Player* player, Creature* killer)
{
    if (!player)
        return;

    Map* map = player->GetMap();
    if (!map || !map->IsDungeon())
        return;

    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    InstanceState* state = GetState(map);
    if (!state || state->completed)
        return;

    // Not a death of the run: the timer has not started yet, or somebody who takes no part in it.
    if (state->countdownActive || !state->startedAt || player->IsGameMaster() || StandsAsSpectator(player))
        return;

    AddParticipant(state, player);
    ++state->deaths;

    // Before the forced HUD push below, so that push carries the new end time.
    ApplyDeathTimePenalty(state, map, player);

    SetHudWorldState(state, map, MythicPlusConstants::Hud::DEATHS, state->deaths);
    UpdateHud(state, map, true, "death");

    // Track per-player deaths
    state->deathsByPlayer[player->GetGUID().GetCounter()]++;

    // Track per-boss deaths (if in combat with a boss)
    // We check if any boss is currently in combat with the group
    // This is a simplified check; a more robust one would check the player's threat list
    // but for now, we can check if the player was killed by a boss or if a boss is engaged.
    // However, finding the "active" boss without iterating all creatures is hard.
    // For now, let's skip complex boss death association unless we have a specific boss reference.
    if (killer && IsBossCreature(killer))
    {
        state->deathsByBoss[killer->GetEntry()]++;
    }

    if (!IsDeathBudgetEnabled())
        return;

    DungeonProfile* profile = sMythicScaling->GetDungeonProfile(state->mapId);
    if (!profile)
        return;

    if (state->deaths >= profile->deathBudget)
    {
        HandleFailState(state, "Death budget exceeded", true);
        return;
    }

    uint32 remaining = (profile->deathBudget > state->deaths) ? (profile->deathBudget - state->deaths) : 0;
    if (Player* owner = ObjectAccessor::FindConnectedPlayer(state->ownerGuid))
        ChatHandler(owner->GetSession()).PSendSysMessage("|cffff8000[Mythic+]|r Death recorded. {} remaining.", remaining);
}

void MythicPlusRunManager::HandleBossEvade(Creature* creature)
{
    if (!creature)
        return;

    Map* map = creature->GetMap();
    if (!map || !map->IsDungeon())
        return;

    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    if (!IsBossCreature(creature))
        return;

    InstanceState* state = GetState(map);
    if (!state || state->completed)
        return;

    // Ignore boss resets that occur before the countdown has finished
    if (state->startedAt == 0)
        return;

    ParticipantPresence presence = GetParticipantPresence(state, map);
    if (!presence.hasTrackedParticipant)
    {
        LOG_DEBUG("mythic.run",
            "Ignoring boss evade for {} in instance {} because no tracked participants are present",
            creature->GetEntry(), state->instanceId);
        return;
    }

    if (presence.hasLivingParticipant)
    {
        LOG_DEBUG("mythic.run",
            "Ignoring boss evade for {} in instance {} because tracked participants are still alive",
            creature->GetEntry(), state->instanceId);
        return;
    }

    uint32 graceWindow = sConfigMgr->GetOption<uint32>("MythicPlus.WipeBudget.GraceWindow", 5);
    if (graceWindow > 0)
    {
        uint64 now = GameTime::GetGameTime().count();
        uint64& lastReset = state->recentBossEvades[creature->GetEntry()];
        if (lastReset != 0 && now >= lastReset && now - lastReset < graceWindow)
        {
            AnnounceToInstance(map, "|cffffa500[Mythic+]|r Ignoring duplicate boss reset (grace window active).");
            return;
        }

        lastReset = now;
    }

    ++state->wipes;

    SetHudWorldState(state, map, MythicPlusConstants::Hud::WIPES, state->wipes);
    UpdateHud(state, map, true, "wipe");

    if (IsWipeBudgetEnabled())
    {
        DungeonProfile* profile = sMythicScaling->GetDungeonProfile(state->mapId);
        if (profile && state->wipes >= profile->wipeBudget)
        {
            HandleFailState(state, "Wipe budget exceeded", true);
            return;
        }
    }

    AnnounceToInstance(map, "|cffff0000[Mythic+]|r Boss reset detected. Prepare for another pull!");
}

void MythicPlusRunManager::HandleCreatureKill(Creature* creature, Unit* /*killer*/)
{
    if (!creature)
        return;

    Map* map = creature->GetMap();
    if (!map || !map->IsDungeon())
        return;

    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    InstanceState* state = GetState(map);
    if (!state || state->completed || state->failed)
        return;

    if (IsBossCreature(creature))
        return; // Boss-specific handling occurs in HandleBossDeath

    if (creature->IsHostileToPlayers() && !creature->IsPet() && !creature->IsTotem())
        ++state->npcsKilled;

    // Forces are checked separately from the statistic above: a creature on the
    // start-time roster counts even if a script changed its faction since.
    if (!CreditEnemyForces(state, creature))
        return;

    // No forced HUD push per trash kill (an AoE pull kills ten at once and each
    // push is a DB write); the periodic snapshot carries the new count.
    SetHudWorldState(state, map, MythicPlusConstants::Hud::FORCES_CURRENT, state->forcesKilled);
    AnnounceEnemyForcesProgress(state, map);

    if (!AreCompletionObjectivesMet(state))
        return;

    // Every boss was already down: this kill finished the forces and the run.
    // Hand the loot generator the last boss if its object is still on the map
    // (corpse or awaiting respawn); a despawned summon boss resolves to null and
    // GenerateBossLoot pays from the boss kill record alone.
    Creature* lastBoss = state->lastBossGuid ? map->GetCreature(state->lastBossGuid) : nullptr;
    CompleteRun(state, map, lastBoss);
}

void MythicPlusRunManager::HandleBossDeath(Creature* creature, Unit* /*killer*/)
{
    if (!creature)
        return;

    Map* map = creature->GetMap();
    if (!map || !map->IsDungeon())
        return;

    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    InstanceState* state = GetState(map);
    if (!state || state->completed || state->failed)
        return;

    if (!IsBossCreature(creature))
        return;

    ++state->bossesKilled;
    state->lastBossGuid = creature->GetGUID();
    state->lastBossEntry = creature->GetEntry();

    // Record boss death time for statistics
    state->bossDeathTimes.push_back(GameTime::GetGameTime().count());
    MarkBossKilled(state, map, creature->GetEntry());
    SetHudWorldState(state, map, MythicPlusConstants::Hud::BOSSES_KILLED, state->bossesKilled);
    UpdateHud(state, map, true, "boss_kill");

    bool rewardsAtRunEndOnly =
        sConfigMgr->GetOption<bool>("MythicPlus.RewardsAtRunEndOnly", true);

    // Optional legacy mode: immediate boss rewards.
    if (!rewardsAtRunEndOnly)
        GenerateBossLoot(creature, map, state);

    uint32 totalBosses = state->totalBosses;
    uint32 killedBosses = state->bossOrder.empty() ?
        state->bossesKilled :
        std::max<uint32>(state->bossesKilled,
            static_cast<uint32>(state->bossKillStamps.size()));

    if (totalBosses == 0)
        totalBosses = std::max<uint32>(killedBosses, state->bossesKilled);

    // Announce boss kill to the group
    std::string bossName = creature->GetName();
    AnnounceToInstance(map, "|cffff8000[Mythic+]|r Boss defeated: |cff00ff00" +
        bossName + "|r (" + std::to_string(killedBosses) + "/" +
        std::to_string(totalBosses) + ")");

    if (!AreBossObjectivesMet(state))
    {
        uint32 remainingBosses = (totalBosses > killedBosses) ?
            (totalBosses - killedBosses) : 0;
        if (remainingBosses > 0 && IsFinalBoss(state->mapId, creature->GetEntry()))
        {
            AnnounceToInstance(map, Acore::StringFormat(
                "|cffffa500[Mythic+]|r Final boss defeated, but {} required "
                "boss objective{} remain.",
                remainingBosses,
                remainingBosses == 1 ? "" : "s"));
        }
        return;
    }

    if (!AreEnemyForcesMet(state))
    {
        // The run now completes on the trash kill that fills the forces
        // (HandleCreatureKill), still against the par timer.
        AnnounceMissingEnemyForces(state, map);
        return;
    }

    CompleteRun(state, map, creature);
}

void MythicPlusRunManager::HandleEncounterCredit(Map* map, DungeonEncounterList const* encounters)
{
    if (!map || !encounters || !map->IsDungeon())
        return;

    InstanceMap* instanceMap = map->ToInstanceMap();
    InstanceScript* instance = instanceMap ? instanceMap->GetInstanceScript() : nullptr;
    if (!instance)
        return;

    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    InstanceState* state = GetState(map);
    if (!state || !state->countsEncounterCredits || state->completed || state->failed)
        return;

    uint32 const completedMask = instance->GetCompletedEncounterMask();
    uint32 credited = 0;
    for (DungeonEncounter const* encounter : *encounters)
        if (encounter && encounter->dbcEntry && (completedMask & (1u << encounter->dbcEntry->encounterIndex)))
            ++credited;

    if (credited <= state->encountersCredited)
        return;

    state->encountersCredited = credited;
    state->bossesKilled = std::max(state->bossesKilled, credited);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::BOSSES_KILLED, state->bossesKilled);
    UpdateHud(state, map, true, "boss_kill");

    LOG_INFO("mythic.run", "Encounter credited for instance {} (map {}): {}/{} encounters",
        map->GetInstanceId(), state->mapId, credited, state->totalBosses);

    if (!AreBossObjectivesMet(state))
        return;

    if (!AreEnemyForcesMet(state))
    {
        AnnounceMissingEnemyForces(state, map);
        return;
    }

    // The last boss to die, if it is still on the map; the run then pays from bossKillStamps as on a trash finish.
    Creature* lastBoss = state->lastBossGuid ? map->GetCreature(state->lastBossGuid) : nullptr;
    CompleteRun(state, map, lastBoss);
}

void MythicPlusRunManager::CompleteRun(InstanceState* state, Map* map, Creature* lastBoss)
{
    if (!state || !map)
        return;

    state->completed = true;
    state->failed = false;

    // Settle the par timer before anything reads it, against the end time the
    // death penalties have pulled in. A run finished past it still completes
    // and still pays out, but it does not upgrade the keystone (see
    // AutoUpgradeKeystone).
    //
    // GetGameTime().count() is signed (chrono rep is long), so bind it to a
    // uint64 first rather than comparing it against timerEndsAt inline - that
    // is a -Wsign-compare warning, and CI builds with -Werror.
    uint64 completionTime = GameTime::GetGameTime().count();
    if (!state->timerExpired && state->timerEndsAt &&
        completionTime > state->timerEndsAt)
    {
        state->timerExpired = true;
    }

    // The grade feeds the token bonus (AwardTokens) and the keystone
    // (AutoUpgradeKeystone), so it is decided before either runs.
    SettleRunGrade(state, completionTime);

    SetHudWorldState(state, map, MythicPlusConstants::Hud::RESULT, 1);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::ACTIVE, 0);
    UpdateHud(state, map, true, "complete");

    // End-of-run reward mode: generate all loot now, never at kill time.
    // lastBoss is null only when the run completed on a trash kill after its
    // last boss despawned; GenerateBossLoot then pays from bossKillStamps.
    if (sConfigMgr->GetOption<bool>("MythicPlus.RewardsAtRunEndOnly", true))
        GenerateBossLoot(lastBoss, map, state);

    uint32 const bossEntry = lastBoss ? lastBoss->GetEntry() : state->lastBossEntry;
    AwardTokens(state, bossEntry);
    RecordRunResult(state, true, bossEntry);

    // Automate keystone upgrade
    AutoUpgradeKeystone(state);

    // The success path only: RecordRunResult also runs for a failed run.
    DarkChaos::CrossSystem::DungeonCompleteEvent runEvent;
    runEvent.type = DarkChaos::CrossSystem::EventType::MythicPlusComplete;
    runEvent.timestamp = completionTime;
    runEvent.mapId = state->mapId;
    runEvent.instanceId = state->instanceId;
    runEvent.difficulty = DarkChaos::CrossSystem::ContentDifficulty::MythicPlus;
    runEvent.keystoneLevel = state->keystoneLevel;
    runEvent.timedSuccess = !state->timerExpired;
    std::unordered_set<ObjectGuid::LowType> const credited = GetCreditedParticipants(state);
    runEvent.participants.reserve(credited.size());
    for (ObjectGuid::LowType const guidLow : credited)
        runEvent.participants.push_back(ObjectGuid::Create<HighGuid::Player>(guidLow));
    DarkChaos::CrossSystem::EventBus::instance()->PublishDungeonComplete(runEvent);

    // Send comprehensive run summary to all participants
    Map::PlayerList const& players = map->GetPlayers();
    for (auto const& ref : players)
    {
        if (Player* player = ref.GetSource())
        {
            if (credited.count(player->GetGUID().GetCounter()))
            {
                SendRunSummary(state, player);
                ProcessAchievements(state, player, true);

                // Onboarding quest 820064 "Into the Breach" - one credit per
                // participant, only on the success path (this block is unreachable
                // for a failed or timed-out-and-abandoned run). Harmless for anyone
                // not holding the quest.
                player->KilledMonsterCredit(DCConstants::NPC_CREDIT_MYTHIC_RUN_DONE);

                // Group Finder Reward
                if (DCAddon::sGroupFinderMgr.IsEnabled())
                {
                    DCAddon::sGroupFinderMgr.HandleDungeonCompletion(player, state->mapId, state->difficulty);
                }
            }
        }
    }

    sMythicSpectator.UnregisterActiveRun(state->instanceId);
    ClearHudSnapshot(state);
    _instanceStates.erase(state->instanceKey);
}

void MythicPlusRunManager::HandleInstanceReset(Map* map)
{
    if (!map)
        return;

    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    uint64 key = MakeInstanceKey(map);
    auto itr = _instanceStates.find(key);
    if (itr != _instanceStates.end())
    {
        sMythicSpectator.UnregisterActiveRun(itr->second.instanceId);
        ClearHudSnapshot(&itr->second);
        _instanceStates.erase(itr);
    }
}

// Forwarding wrappers to Great Vault manager
bool MythicPlusRunManager::GenerateVaultRewardPool(ObjectGuid::LowType playerGuid, uint32 seasonId, uint32 weekStart)
{
    return sGreatVault->GenerateVaultRewardPool(playerGuid, seasonId, weekStart);
}

std::vector<std::tuple<uint8, uint32, uint32>> MythicPlusRunManager::GetVaultRewardPool(ObjectGuid::LowType playerGuid, uint32 seasonId, uint32 weekStart)
{
    return sGreatVault->GetVaultRewardPool(playerGuid, seasonId, weekStart);
}

bool MythicPlusRunManager::ClaimVaultItemReward(Player* player, uint8 slot, uint32 itemId)
{
    return sGreatVault->ClaimVaultItemReward(player, slot, itemId);
}

// Reset weekly vault progress for all or specific players
void MythicPlusRunManager::ResetWeeklyVaultProgress()
{
    uint32 nowWeek = DarkChaos::Seasons::GetVaultWeekStartTimestamp();
    DarkChaos::Seasons::CleanupGreatVaultTables(nowWeek);
}

void MythicPlusRunManager::ResetWeeklyVaultProgress(Player* player)
{
    if (!player)
        return;
    uint32 nowWeek = GetWeekStartTimestamp();
    uint32 guidLow = player->GetGUID().GetCounter();
    uint32 keepFrom = DarkChaos::Seasons::GetPreviousVaultWeekStart(nowWeek);
    // Async: the confirmation below does not depend on the delete landing.
    CharacterDatabase.Execute("DELETE FROM dc_weekly_vault WHERE character_guid = {} AND week_start < {}", guidLow, keepFrom);
    CharacterDatabase.Execute("DELETE FROM dc_vault_reward_pool WHERE character_guid = {} AND week_start < {}", guidLow, keepFrom);
    ChatHandler(player->GetSession()).SendSysMessage("Your weekly vault progress was reset.");
}

uint64 MythicPlusRunManager::MakeInstanceKey(Map const* map) const
{
    if (!map)
        return 0;

    return (uint64(map->GetId()) << 32) | uint32(map->GetInstanceId());
}

MythicPlusRunManager::InstanceState* MythicPlusRunManager::GetOrCreateState(Map* map)
{
    if (!map)
        return nullptr;

    uint64 key = MakeInstanceKey(map);
    auto [itr, inserted] = _instanceStates.try_emplace(key);
    InstanceState& state = itr->second;

    if (inserted)
    {
        state.instanceKey = key;
        state.mapId = map->GetId();
        state.instanceId = map->GetInstanceId();
        state.difficulty = sMythicScaling->ResolveDungeonDifficulty(map);
    }

    return &state;
}

MythicPlusRunManager::InstanceState* MythicPlusRunManager::GetState(Map* map)
{
    if (!map)
        return nullptr;

    auto itr = _instanceStates.find(MakeInstanceKey(map));
    if (itr == _instanceStates.end())
        return nullptr;

    return &itr->second;
}

MythicPlusRunManager::InstanceState const* MythicPlusRunManager::GetState(Map* map) const
{
    if (!map)
        return nullptr;

    auto itr = _instanceStates.find(MakeInstanceKey(map));
    if (itr == _instanceStates.end())
        return nullptr;

    return &itr->second;
}

void MythicPlusRunManager::RegisterGroupMembers(Player* activator, InstanceState* state)
{
    if (!activator || !state)
        return;

    Map* map = activator->GetMap();
    if (!map)
        return;

    Map::PlayerList const& players = map->GetPlayers();
    for (auto const& ref : players)
    {
        if (Player* member = ref.GetSource())
            AddParticipant(state, member);
    }
}

// Bots ride along in a run exactly like players, but are remembered as bots
// so RecordRunResult can flag their rows. WorldSession::IsBot() is the
// core-side marker added by the playerbots core patch.
void MythicPlusRunManager::AddParticipant(InstanceState* state, Player* player)
{
    if (!state || !player)
        return;

    // No deaths, loot, tokens or records for a spectator.
    if (StandsAsSpectator(player))
        return;

    ObjectGuid::LowType guidLow = player->GetGUID().GetCounter();
    state->participants.insert(guidLow);
    state->joinedAt.emplace(guidLow, static_cast<uint64>(GameTime::GetGameTime().count()));
    if (player->GetSession() && player->GetSession()->IsBot())
        state->bots.insert(guidLow);
}

// Participants are never removed, so crediting `participants` paid every character that zoned
// in at any point: alts taking turns in the instance each got a success row (Great Vault
// progress), weekly best, score and Path credit, and a player invited just before the last boss
// got the full payout. A completed run now pays only who is inside at completion (or died in it and
// is running back) and was in the run within LATE_JOIN_GRACE_SECONDS of the timer starting (a
// disconnect keeps the first entry).
std::unordered_set<ObjectGuid::LowType> MythicPlusRunManager::GetCreditedParticipants(InstanceState const* state) const
{
    constexpr uint64 LATE_JOIN_GRACE_SECONDS = 120;

    std::unordered_set<ObjectGuid::LowType> credited;
    if (!state)
        return credited;

    Map* map = sMapMgr->FindMap(state->mapId, state->instanceId);
    if (!map)
        return credited;

    uint64 const lateJoinLimit = state->startedAt ? state->startedAt + LATE_JOIN_GRACE_SECONDS : 0;

    for (auto const& ref : map->GetPlayers())
    {
        Player* player = ref.GetSource();
        if (!player)
            continue;

        ObjectGuid::LowType const guidLow = player->GetGUID().GetCounter();
        if (!state->participants.count(guidLow))
            continue;

        // Left the run and came back only to watch it.
        if (StandsAsSpectator(player))
            continue;

        auto const joined = state->joinedAt.find(guidLow);
        if (lateJoinLimit && joined != state->joinedAt.end() && joined->second > lateJoinLimit)
            continue;

        credited.insert(guidLow);
    }

    // A participant who died and released is a ghost outside the instance when the last boss
    // falls; their corpse is still in it (map-local data, so no other map's player is touched).
    for (ObjectGuid::LowType const guidLow : state->participants)
    {
        if (credited.count(guidLow))
            continue;

        if (!map->GetCorpseByPlayer(ObjectGuid::Create<HighGuid::Player>(guidLow)))
            continue;

        auto const joined = state->joinedAt.find(guidLow);
        if (lateJoinLimit && joined != state->joinedAt.end() && joined->second > lateJoinLimit)
            continue;

        credited.insert(guidLow);
    }

    return credited;
}

uint8 MythicPlusRunManager::GetCarriedKeystoneLevel(Player* player)
{
    if (!player)
        return 0;

    // If multiple keystones exist, select the highest level one so the run
    // matches player intent and does not silently fall back to a lower key.
    uint8 selectedLevel = 0;

    for (uint8 level = MythicPlusConstants::MIN_KEYSTONE_LEVEL; level <= MythicPlusConstants::MAX_KEYSTONE_LEVEL; ++level)
    {
        uint32 keystoneItemId = MythicPlusConstants::GetItemIdFromKeystoneLevel(level);
        if (!keystoneItemId)
            continue;

        // Not a key in an open trade window: DestroyItemCount skips it
        if (DarkChaos::ItemUpgrade::GetSpendableItemCount(player, keystoneItemId) < 1)
            continue;

        selectedLevel = level;
    }

    return selectedLevel;
}

bool MythicPlusRunManager::LoadPlayerKeystone(Player* player, uint32 expectedMap, KeystoneDescriptor& outDescriptor)
{
    uint8 const selectedLevel = GetCarriedKeystoneLevel(player);
    if (!selectedLevel)
        return false;

    // Fill descriptor
    outDescriptor.mapId = expectedMap; // Keystone is valid for the current dungeon
    outDescriptor.level = selectedLevel;
    outDescriptor.seasonId = GetCurrentSeasonId();
    outDescriptor.expiresOn = 0; // No expiration for inventory keystones
    outDescriptor.ownerGuid = player->GetGUID();

    return true;
}

bool MythicPlusRunManager::LoadGroupKeystone(Player* activator, uint32 expectedMap,
    KeystoneDescriptor& outDescriptor)
{
    if (!activator)
        return false;

    // The activator's own key always wins, so a leader who brought one never
    // silently spends a member's (possibly much higher) keystone instead.
    if (LoadPlayerKeystone(activator, expectedMap, outDescriptor))
        return true;

    Group* group = activator->GetGroup();
    if (!group)
        return false;

    // A run only ever consumes ONE keystone, so requiring it to be the clicker's
    // left a group holding a single key unable to start at all: the holder was
    // refused for not being leader, and the leader was refused for not holding a
    // key. Fall back to the best key carried by a member standing in this very
    // instance - anyone outside it cannot have it consumed.
    Player* bestHolder = nullptr;
    KeystoneDescriptor best;

    for (GroupReference* ref = group->GetFirstMember(); ref != nullptr; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || member == activator)
            continue;

        if (member->GetMapId() != activator->GetMapId() ||
            member->GetInstanceId() != activator->GetInstanceId())
            continue;

        KeystoneDescriptor candidate;
        if (!LoadPlayerKeystone(member, expectedMap, candidate))
            continue;

        if (!bestHolder || candidate.level > best.level)
        {
            bestHolder = member;
            best = candidate;
        }
    }

    if (!bestHolder)
        return false;

    outDescriptor = best;
    return true;
}

void MythicPlusRunManager::ConsumePlayerKeystone(Player* player, uint32* consumedItemId, uint8* consumedLevel)
{
    if (!player)
        return;

    if (consumedItemId)
        *consumedItemId = 0;
    if (consumedLevel)
        *consumedLevel = 0;

    uint8 selectedLevel = 0;
    uint32 selectedItemId = 0;

    // Mirror LoadPlayerKeystone() behavior by consuming the highest available key.
    for (uint8 level = MythicPlusConstants::MIN_KEYSTONE_LEVEL; level <= MythicPlusConstants::MAX_KEYSTONE_LEVEL; ++level)
    {
        uint32 keystoneItemId = MythicPlusConstants::GetItemIdFromKeystoneLevel(level);
        if (!keystoneItemId)
            continue;

        // Not a key in an open trade window: DestroyItemCount skips it
        if (DarkChaos::ItemUpgrade::GetSpendableItemCount(player, keystoneItemId) < 1)
            continue;

        selectedLevel = level;
        selectedItemId = keystoneItemId;
    }

    if (!selectedItemId)
        return;

    player->DestroyItemCount(selectedItemId, 1, true);

    if (consumedItemId)
        *consumedItemId = selectedItemId;
    if (consumedLevel)
        *consumedLevel = selectedLevel;

    LOG_INFO("mythic.run", "Consumed keystone +{} (item {}) from player {}",
             uint32(selectedLevel), selectedItemId, player->GetGUID().GetCounter());
}

void MythicPlusRunManager::AnnounceToInstance(Map* map, std::string_view message) const
{
    if (!map)
        return;

    std::string text(message);
    Map::PlayerList const& players = map->GetPlayers();
    for (auto const& ref : players)
    {
        if (Player* player = ref.GetSource())
            ChatHandler(player->GetSession()).SendSysMessage(text.c_str());
    }
}

void MythicPlusRunManager::ApplyCountdownRoot(Map* map) const
{
    if (!map)
        return;

    Map::PlayerList const& players = map->GetPlayers();
    uint32 countdownDuration = sConfigMgr->GetOption<uint32>("MythicPlus.CountdownDuration", 10);
    for (auto const& ref : players)
    {
        Player* player = ref.GetSource();
        if (!player || !player->GetSession())
            continue;

        bool wasRooted = player->HasUnitState(UNIT_STATE_ROOT);
        if (!wasRooted)
        {
            // Root via movement state (no aura dependency) so players can still cast/eat/drink.
            player->SetControlled(true, UNIT_STATE_ROOT);
            ChatHandler(player->GetSession()).PSendSysMessage(
                "|cffffff00[Countdown]|r You are rooted for {} seconds. You may cast spells, eat, or drink.",
                countdownDuration);
        }
    }
}

void MythicPlusRunManager::ResetDungeonForRunStart(Map* map) const
{
    if (!map || !map->IsDungeon())
        return;

    uint32 encountersReset = 0;
    if (InstanceMap* instanceMap = map->ToInstanceMap())
    {
        if (InstanceScript* instanceScript = instanceMap->GetInstanceScript())
        {
            uint32 encounterCount = instanceScript->GetEncounterCount();
            for (uint32 encounterId = 0; encounterId < encounterCount; ++encounterId)
            {
                EncounterState state = instanceScript->GetBossState(encounterId);
                if (state == TO_BE_DECIDED || state == NOT_STARTED)
                    continue;

                if (instanceScript->SetBossState(encounterId, NOT_STARTED))
                    ++encountersReset;
            }

            instanceScript->SetCompletedEncountersMask(0, true);
        }
    }

    auto const& creatureStore = map->GetCreatureBySpawnIdStore();
    std::vector<Creature*> creatureSnapshot;
    creatureSnapshot.reserve(creatureStore.size());
    for (auto const& pair : creatureStore)
        creatureSnapshot.push_back(pair.second);

    uint32 creaturesReset = 0;
    uint32 creaturesEvaded = 0;
    for (Creature* creature : creatureSnapshot)
    {
        if (!creature || creature->GetMap() != map)
            continue;

        if (!creature->GetSpawnId())
            continue;

        if (creature->IsControlledByPlayer())
            continue;

        // Only the dead are brought back. Outside Respawn.ForceCompatibilityMode, Respawn(true) on a living
        // creature is no reset: it destroys the object and the map re-creates it under a NEW guid, and instance
        // scripts that latch a creature's guid once never see the new one. instance_pit_of_saron stores its
        // gauntlet orchestrator `if (!_tyrannusEventGUID)`, so every Pit of Saron key lost the orchestrator here
        // and the gauntlet could never open. A living creature is in its run-start state already; one still
        // fighting from a pull before the key is sent home instead.
        if (creature->IsAlive())
        {
            if (creature->IsInCombat() && creature->IsAIEnabled)
            {
                creature->AI()->EnterEvadeMode();
                ++creaturesEvaded;
            }
            continue;
        }

        creature->Respawn(true);
        ++creaturesReset;
    }

    LOG_INFO("mythic.run", "Reset dungeon state for instance {} (map {}): {} encounters, {} creatures respawned, "
             "{} evaded", map->GetInstanceId(), map->GetId(), encountersReset, creaturesReset, creaturesEvaded);
}

void MythicPlusRunManager::SpawnCountdownBarrier(InstanceState* state, Map* map, Player* activator) const
{
    if (!state || !map || !activator)
        return;

    if (!sObjectMgr->GetGameObjectTemplate(COUNTDOWN_BARRIER_ENTRY))
        return;

    if (!state->countdownBarrierGuid.IsEmpty())
    {
        if (map->GetGameObject(state->countdownBarrierGuid))
            return;

        state->countdownBarrierGuid.Clear();
    }

    float x = activator->GetPositionX();
    float y = activator->GetPositionY();
    float z = activator->GetPositionZ();
    float o = activator->GetOrientation();
    GetEntranceLocation(map, x, y, z, o);

    GameObject* barrier = new GameObject();
    if (!barrier->Create(map->GenerateLowGuid<HighGuid::GameObject>(),
            COUNTDOWN_BARRIER_ENTRY, map, activator->GetPhaseMaskForSpawn(),
            x, y, z, o, G3D::Quat(), 255, GO_STATE_READY))
    {
        delete barrier;
        return;
    }

    barrier->SetRespawnTime(0);
    if (map->AddToMap(barrier))
        state->countdownBarrierGuid = barrier->GetGUID();
    else
        delete barrier;
}

void MythicPlusRunManager::DespawnCountdownBarrier(InstanceState* state, Map* map) const
{
    if (!state || state->countdownBarrierGuid.IsEmpty())
        return;

    if (!map)
        map = sMapMgr->FindMap(state->mapId, state->instanceId);

    if (map)
        if (GameObject* barrier = map->GetGameObject(state->countdownBarrierGuid))
        {
            barrier->SetRespawnTime(0);
            barrier->Delete();
        }

    state->countdownBarrierGuid.Clear();
}

void MythicPlusRunManager::ApplyKeystoneScaling(Map* map, uint8 keystoneLevel) const
{
    if (!map || keystoneLevel < 2)
        return;

    // Every creature of the map, not only the spawns of the database: a script may have summoned a boss already.
    CreatureCollector collector;
    TypeContainerVisitor<CreatureCollector, MapStoredObjectTypesContainer> visitor(collector);
    visitor.Visit(map->GetObjectsStore());

    uint32 refreshed = 0;
    uint32 peaceful = 0;
    for (Creature* creature : collector.creatures)
    {
        // A boss who is still peaceful (Odyn) fights later, and nothing scales him then.
        bool const isHostile = creature->IsHostileToPlayers();
        if (!isHostile && !IsBossCreature(creature) && !IsEnemyByTemplate(creature))
            continue;

        if (creature->IsControlledByPlayer() || creature->IsPet() || creature->IsTotem()
            || creature->GetCharmerOrOwnerGUID().IsPlayer())
            continue;

        // Only the summoned bosses: other summons have their health from whoever summoned them.
        if (!creature->GetSpawnId() && !IsBossCreature(creature))
            continue;

        // Re-run SelectLevel against the active keystone state so already
        // loaded dungeon NPCs immediately pick up the Mythic+ multipliers.
        float const healthPct = creature->GetHealthPct();
        creature->SelectLevel();

        // Whoever is peaceful keeps the share he had: a script may show him wounded.
        if (creature->IsAlive())
            creature->SetHealth(isHostile || healthPct >= 100.0f ? creature->GetMaxHealth()
                : std::max<uint32>(1, uint32(creature->GetMaxHealth() * healthPct / 100.0f)));

        ++refreshed;
        if (!isHostile)
            ++peaceful;
    }

    LOG_INFO("mythic.run", "Refreshed {} creatures ({} of them still peaceful) for keystone level +{} in instance {} "
             "(map {})", refreshed, peaceful, keystoneLevel, map->GetInstanceId(), map->GetId());
}

void MythicPlusRunManager::HandleFailState(InstanceState* state, std::string_view reason, bool downgradeKeystone)
{
    if (!state)
        return;

    state->failed = true;
    state->completed = true;

    Map* map = sMapMgr->FindMap(state->mapId, state->instanceId);
    DespawnCountdownBarrier(state, map);
    if (state->countdownActive)
        LiftCountdownRoot(map);

    if (map)
    {
        std::ostringstream ss;
        ss << "|cffff0000Mythic+ Failed|r: " << reason;
        AnnounceToInstance(map, ss.str());
        SetHudWorldState(state, map, MythicPlusConstants::Hud::RESULT, 2);
        SetHudWorldState(state, map, MythicPlusConstants::Hud::ACTIVE, 0);
        UpdateHud(state, map, true, "failed");

        // ClearHudSnapshot below removes the row this "failed" snapshot was
        // written to, usually before the 1s HUD poll ever reads it. Push the
        // result directly so the addon can raise its failure frame.
        BroadcastRunResultPayload(state, map);
    }

    RecordRunResult(state, false, 0);
    sMythicSpectator.UnregisterActiveRun(state->instanceId);
    ClearHudSnapshot(state);

    ObjectGuid ownerGuid = state->ownerGuid;
    uint32 instanceId = state->instanceId;
    uint32 mapId = state->mapId;
    uint64 instanceKey = state->instanceKey;
    uint8 keystoneLevel = state->keystoneLevel;

    _instanceStates.erase(instanceKey);

    if (downgradeKeystone && ownerGuid && keystoneLevel)
    {
        // Activation consumed the key, so without a refund here the owner simply
        // loses it -- even though the cancel path already announces "keystone
        // downgraded". Depleted by one, never past the floor.
        uint8 const refundLevel = keystoneLevel > MythicPlusConstants::MIN_KEYSTONE_LEVEL
            ? static_cast<uint8>(keystoneLevel - 1)
            : MythicPlusConstants::MIN_KEYSTONE_LEVEL;

        // Persist first: this is the record the keystone vendor reissues from,
        // so it has to be right even when the owner is offline or out of bag
        // space. Upserts - a bare UPDATE was a no-op for first-time players.
        PersistKeystoneLevel(ownerGuid.GetCounter(), refundLevel);

        if (Player* owner = ObjectAccessor::FindPlayer(ownerGuid))
        {
            if (GiveKeystoneToPlayer(owner, refundLevel))
            {
                ChatHandler(owner->GetSession()).PSendSysMessage(
                    "|cffff8000[Mythic+]|r Your keystone was depleted to |cffffffff+{}|r.",
                    static_cast<uint32>(refundLevel));
            }
            else
            {
                ChatHandler(owner->GetSession()).PSendSysMessage(
                    "|cffff0000[Mythic+]|r Bags full - your |cffffffff+{}|r keystone is held at the keystone vendor.",
                    static_cast<uint32>(refundLevel));
            }
        }

        LOG_INFO("mythic.run",
            "Mythic+ run failed for instance {} (map {}); keystone {} -> {} for owner {}",
            instanceId, mapId, keystoneLevel, refundLevel, ownerGuid.ToString());
    }
    else
    {
        LOG_INFO("mythic.run", "Mythic+ run failed for instance {} (map {})", instanceId, mapId);
    }
}

bool MythicPlusRunManager::IsDeathBudgetEnabled() const
{
    return sConfigMgr->GetOption<bool>("MythicPlus.DeathBudget.Enabled", false);
}

bool MythicPlusRunManager::IsWipeBudgetEnabled() const
{
    return sConfigMgr->GetOption<bool>("MythicPlus.WipeBudget.Enabled", false);
}

bool MythicPlusRunManager::IsKeystoneRequirementEnabled() const
{
    return sConfigMgr->GetOption<bool>("MythicPlus.Keystone.Enabled", false);
}

void MythicPlusRunManager::RecordRunResult(InstanceState const* state, bool success, uint32 bossEntry)
{
    if (!state)
        return;

    uint32 seasonId = state->seasonId ? state->seasonId : GetCurrentSeasonId();
    uint32 duration = 0;
    uint64 now = GameTime::GetGameTime().count();
    if (state->startedAt && now >= state->startedAt)
        duration = static_cast<uint32>(now - state->startedAt);

    int32 baseScore = static_cast<int32>(state->keystoneLevel) * 60;
    int32 penalty = static_cast<int32>(state->deaths) * 5 + static_cast<int32>(state->wipes) * 15;
    int32 scoreValue = std::max(0, baseScore - penalty);
    if (!success)
        scoreValue = 0;

    std::string groupBlob = SerializeParticipants(state);
    CharacterDatabase.EscapeString(groupBlob);

    uint32 unsignedScore = static_cast<uint32>(scoreValue);

    // One row per participant, not just the keystone owner. Great Vault
    // progress is derived by counting a character's dc_mplus_runs rows
    // (GreatVault.cpp GetMPlusSummaryForWeek), so writing only the owner's row
    // meant the other four players in every group earned no vault progress at
    // all. group_members stays identical across the rows so a single run is
    // still identifiable as one run.
    // A success row is vault progress, so a completed run writes them only for the credited
    // participants (present at the end, in from the start). A failed run still records everyone.
    std::unordered_set<ObjectGuid::LowType> recipients;
    if (success)
        recipients = GetCreditedParticipants(state);
    else
    {
        recipients = state->participants;
        if (state->ownerGuid)
            recipients.insert(state->ownerGuid.GetCounter());
    }

    for (ObjectGuid::LowType guidLow : recipients)
    {
        CharacterDatabase.Execute(
            "INSERT INTO dc_mplus_runs (character_guid, season_id, map_id, keystone_level, score, deaths, wipes, completion_time, success, group_members, is_bot, completed_at) "
            "VALUES ({}, {}, {}, {}, {}, {}, {}, {}, {}, '{}', {}, FROM_UNIXTIME({}))",
            guidLow, seasonId, state->mapId, state->keystoneLevel,
            unsignedScore, std::min<uint32>(state->deaths, 255), std::min<uint32>(state->wipes, 255), // TINYINT
            duration, success ? 1 : 0, groupBlob,
            state->bots.count(guidLow) ? 1 : 0, now);

        // dc_mplus_scores feeds every ranked Mythic+ board. Every run counts toward total_runs; only a
        // completed one can raise the best level.
        CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_MPLUS_SCORE);
        stmt->SetData(0, guidLow);
        stmt->SetData(1, seasonId);
        stmt->SetData(2, state->mapId);
        stmt->SetData(3, success ? state->keystoneLevel : uint8(0));
        stmt->SetData(4, unsignedScore);
        CharacterDatabase.Execute(stmt);
    }

    // Track Dungeon Statistics. The run is counted once for the group, not once
    // per participant, so this stays outside the loop.
    CharacterDatabase.Execute(
        "INSERT INTO dc_mythic_dungeon_stats (season_id, map_id, keystone_level, runs_completed, total_time, deaths_total) "
        "VALUES ({}, {}, {}, {}, {}, {}) "
        "ON DUPLICATE KEY UPDATE runs_completed = runs_completed + {}, total_time = total_time + {}, deaths_total = deaths_total + {}",
        state->seasonId, state->mapId, state->keystoneLevel,
        success ? 1 : 0, duration, state->deaths,
        success ? 1 : 0, duration, state->deaths);

    // Track Weekly Best for all participants
    // Only if successful run
    if (success)
    {
        uint32 weekStart = GetWeekStartTimestamp();

        for (auto const& guidLow : recipients)
        {
            // Check if this run is better than their current best
            // Better defined as: Higher Key OR (Same Key AND Faster Time)
            // SQL ON DUPLICATE doesn't support complex "IF" conditions easily for rows that exist
            // So we do a read-check-write pattern or a clever SQL

            // We use a clever SQL:
            // INSERT ... ON DUPLICATE KEY UPDATE
            // score = IF(VALUES(score) > score, VALUES(score), score),
            // completion_time = IF(VALUES(score) > score, VALUES(completion_time), IF(VALUES(score) = score AND VALUES(completion_time) < completion_time, VALUES(completion_time), completion_time)),
            // keystone_level = IF(VALUES(keystone_level) > keystone_level, VALUES(keystone_level), keystone_level)

            // Actually, simply tracking by score uses specific logic.
            // For now, let's just insert/update if the score is higher.

            CharacterDatabase.Execute(
                "INSERT INTO dc_mythic_weekly_best (week_start, player_guid, map_id, keystone_level, score, completion_time) "
                "VALUES ({}, {}, {}, {}, {}, {}) "
                "ON DUPLICATE KEY UPDATE "
                "keystone_level = IF(VALUES(score) > score, VALUES(keystone_level), keystone_level), "
                "completion_time = IF(VALUES(score) > score, VALUES(completion_time), IF(VALUES(score) = score AND VALUES(completion_time) < completion_time, VALUES(completion_time), completion_time)), "
                "score = IF(VALUES(score) > score, VALUES(score), score)",
                weekStart, guidLow, state->mapId, state->keystoneLevel, unsignedScore, duration);
        }
    }

    if (success && duration > 0)
        UpdateBestRunDuration(state->mapId, state->keystoneLevel, duration);

    LOG_INFO("mythic.run", "Mythic+ run {} for map {} instance {} (boss {})", success ? "completed" : "failed", state->mapId, state->instanceId, bossEntry);
}

void MythicPlusRunManager::AwardTokens(InstanceState* state, uint32 bossEntry)
{
    if (!state || state->tokensGranted)
        return;

    DungeonProfile* profile = sMythicScaling->GetDungeonProfile(state->mapId);
    if (!profile)
        return;

    Map* map = sMapMgr->FindMap(state->mapId, state->instanceId);
    if (!map)
        return;

    uint32 tokenEntry = ResolveValidTokenItem(profile->tokenReward, state->mapId,
        "dc_dungeon_mythic_profile.token_reward");
    if (!tokenEntry)
    {
        state->tokensGranted = true;
        return;
    }

    std::unordered_set<ObjectGuid::LowType> const credited = GetCreditedParticipants(state);

    // Bonus percentages on top of the base payout. The timed grade pays every
    // credited participant alike; the personal best bonus is per character and
    // only for one who beat their own best time on this map and key level. Item
    // drops are left alone: the only item knobs are per boss (BossItems /
    // FinalBossItems), so the extra reward for a fast run is paid in tokens.
    uint32 const timedBonusPct = state->completed && !state->failed
        ? GetUpgradeTuning().bonusTokensPctPerLevel * state->upgradeSteps
        : 0;
    uint32 const personalBestBonusPct = sConfigMgr->GetOption<uint32>(
        "MythicPlus.PersonalBestBonusPct", DEFAULT_PERSONAL_BEST_BONUS_PCT);
    uint32 runDuration = 0;
    if (uint64 const now = GameTime::GetGameTime().count(); state->startedAt && now >= state->startedAt)
        runDuration = static_cast<uint32>(now - state->startedAt);

    Map::PlayerList const& players = map->GetPlayers();
    for (auto const& ref : players)
    {
        Player* player = ref.GetSource();
        if (!player)
            continue;

        ObjectGuid::LowType const guidLow = player->GetGUID().GetCounter();
        if (!credited.count(guidLow))
            continue;

        uint32 tokenCount;
        switch (state->difficulty)
        {
            case DUNGEON_DIFFICULTY_EPIC:
                // Shared with the keystone tooltip and the .mplus commands so
                // the advertised payout and the real one cannot drift apart.
                tokenCount = MythicPlusConstants::CalculateTokenReward(
                    player->GetLevel(), state->keystoneLevel);
                break;
            case DUNGEON_DIFFICULTY_HEROIC:
                tokenCount = static_cast<uint32>(
                    MythicPlusConstants::GetBaseTokenReward(player->GetLevel()) * 1.5f);
                break;
            default:
                tokenCount = MythicPlusConstants::GetBaseTokenReward(player->GetLevel());
                break;
        }

        tokenCount = std::max<uint32>(tokenCount, 1);

        uint32 bonusPct = timedBonusPct;
        if (personalBestBonusPct && state->completed && !state->failed && runDuration)
        {
            // Cache-only: WarmPersonalBests loaded it when the timer started.
            auto const best = state->personalBestSeconds.find(guidLow);
            if (best != state->personalBestSeconds.end() && best->second && runDuration < best->second)
            {
                bonusPct += personalBestBonusPct;
                state->personalBestPlayers.insert(guidLow);
            }
        }

        bonusPct = std::min(bonusPct, MAX_TOKEN_BONUS_PCT);
        if (bonusPct)
            tokenCount = static_cast<uint32>(uint64(tokenCount) * (PERCENT + bonusPct) / PERCENT);

        state->tokensByPlayer[guidLow] = tokenCount;
        state->tokenBonusPctByPlayer[guidLow] = bonusPct;

        ItemPosCountVec dest;
        if (player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, tokenEntry, tokenCount) == EQUIP_ERR_OK)
        {
            if (Item* item = player->StoreNewItem(dest, tokenEntry, true))
                player->SendNewItem(item, tokenCount, true, false);
        }
        else
        {
            player->SendItemRetrievalMail(tokenEntry, tokenCount);
            ChatHandler(player->GetSession()).SendSysMessage("|cff00ff00[Mythic+]|r Tokens could not be added to your bags and were mailed instead.");
        }

        InsertTokenLog(player->GetGUID().GetCounter(), state->mapId, state->difficulty, state->keystoneLevel, player->GetLevel(), bossEntry, tokenCount);

        // Addon users read the token count off the result frame instead.
        if (!PlayerUsesRunSummaryAddon(player))
        {
            if (bonusPct)
                ChatHandler(player->GetSession()).PSendSysMessage(
                    "|cff00ff00[Mythic+]|r Awarded {} tokens (+{}% bonus).", tokenCount, bonusPct);
            else
                ChatHandler(player->GetSession()).PSendSysMessage(
                    "|cff00ff00[Mythic+]|r Awarded {} tokens.", tokenCount);
        }

        // Track tokens for run summary (only for keystone owner)
        if (player->GetGUID() == state->ownerGuid)
            state->tokensAwarded = tokenCount;
    }

    state->tokensGranted = true;
}

// NOTE: UpdateWeeklyVault, UpdateScore and InsertRunHistory used to live here.
// All three were unreferenced: RecordRunResult writes the same data inline, and
// Great Vault progress is derived from dc_mplus_runs rather than from
// dc_weekly_vault.runs_completed. Removed so there is one writer per table.

void MythicPlusRunManager::InsertTokenLog(ObjectGuid::LowType playerGuid, uint32 mapId, Difficulty difficulty, uint8 keystoneLevel, uint8 playerLevel, uint32 bossEntry, uint32 tokenCount)
{
    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_MPLUS_TOKEN_LOG);
    stmt->SetData(0, playerGuid);
    stmt->SetData(1, mapId);
    stmt->SetData(2, static_cast<uint8>(difficulty));
    stmt->SetData(3, keystoneLevel);
    stmt->SetData(4, playerLevel);
    stmt->SetData(5, tokenCount);
    stmt->SetData(6, bossEntry);

    CharacterDatabase.Execute(stmt);
}

uint32 MythicPlusRunManager::GetCurrentSeasonId() const
{
    // Resolve live rather than reading sMythicScaling's copy: that one is a
    // snapshot taken once during LoadScalingMultipliers() at startup, so a
    // season change while the server was up left Mythic+ writing runs and
    // vault progress under the previous season for the rest of uptime.
    return DarkChaos::CrossSystem::GetActiveSeasonId();
}

uint32 MythicPlusRunManager::GetWeekStartTimestamp() const
{
    return DarkChaos::Seasons::GetVaultWeekStartTimestamp();
}

uint32 MythicPlusRunManager::GetVaultTokenReward(uint8 slot) const
{
    if (slot == 0 || slot > 3)
        return 0;
    return DEFAULT_VAULT_TOKENS[slot - 1];
}

uint8 MythicPlusRunManager::GetVaultThreshold(uint8 slot) const
{
    // Forward to the Great Vault manager rather than keeping a second copy.
    // This used to return a hardcoded {1, 4, 8}, so raising
    // MythicPlus.Vault.ThresholdN moved the real unlock while the addon UI -
    // which reads this function - kept quoting the old number.
    if (slot == 0 || slot > 3)
        return 0;

    return sGreatVault->GetVaultThreshold(slot);
}

void MythicPlusRunManager::SendGenericError(Player* player, std::string_view text)
{
    if (!player || !player->GetSession())
        return;

    // Materialise before sending: string_view::data() is not guaranteed to be
    // null-terminated, so passing it straight to a C-string API reads past the
    // end for any caller that hands us a substr or a non-owning slice.
    ChatHandler(player->GetSession()).SendSysMessage(std::string(text).c_str());
}

bool MythicPlusRunManager::IsFinalBoss(uint32 mapId, uint32 bossEntry) const
{
    auto itr = _mapFinalBossEntries.find(mapId);
    if (itr != _mapFinalBossEntries.end() &&
        itr->second.find(bossEntry) != itr->second.end())
    {
        return true;
    }

    auto isFinalFromEncounterList = [&](Difficulty difficulty) -> bool
    {
        DungeonEncounterList const* encounters =
            sObjectMgr->GetDungeonEncounterList(mapId, difficulty);
        if (!encounters || encounters->empty())
            return false;

        uint32 lastCreatureEntry = 0;
        for (DungeonEncounter const* encounter : *encounters)
        {
            if (!encounter ||
                encounter->creditType != ENCOUNTER_CREDIT_KILL_CREATURE ||
                !encounter->creditEntry)
            {
                continue;
            }

            lastCreatureEntry = encounter->creditEntry;
            if (encounter->creditEntry == bossEntry &&
                encounter->lastEncounterDungeon > 0)
            {
                return true;
            }
        }

        return lastCreatureEntry != 0 && lastCreatureEntry == bossEntry;
    };

    return isFinalFromEncounterList(DUNGEON_DIFFICULTY_HEROIC) ||
        isFinalFromEncounterList(DUNGEON_DIFFICULTY_NORMAL) ||
        isFinalFromEncounterList(DUNGEON_DIFFICULTY_EPIC);
}

bool MythicPlusRunManager::IsDungeonFeaturedThisSeason(uint32 mapId, uint32 seasonId) const
{
    // Reads the dc_dungeon_setup snapshot cached at startup. This used to be a
    // synchronous world-DB query on every call, and it is reached from
    // OnPlayerNotAvoidSatisfy (per zone entry) and twice per Font of Power
    // gossip click.
    return sMythicScaling->IsDungeonFeatured(mapId, seasonId);
}

void MythicPlusRunManager::WarmWeeklyAffixCache(uint32 seasonId) const
{
    uint32 weekStart = GetWeekStartTimestamp();
    uint32 weekNumber = (weekStart / (7 * 24 * 60 * 60)) % 52;
    uint64 cacheKey = (static_cast<uint64>(seasonId) << 32) | weekNumber;

    {
        std::lock_guard<std::mutex> guard(_affixScheduleMutex);
        if (_weeklyAffixCache.find(cacheKey) != _weeklyAffixCache.end())
            return;
    }

    // Both this and the per-affix lookups inside ResolveWeeklyAffixInfo are
    // synchronous world-DB reads, and they used to run under _stateMutex on
    // every keystone activation. Resolved here with no lock held; the result is
    // then good for the rest of the week.
    std::vector<WeeklyAffixInfo> affixes;

    if (QueryResult result = WorldDatabase.Query(
            "SELECT affix1, affix2 FROM dc_mplus_affix_schedule "
            "WHERE season_id = {} AND week_number = {}",
            seasonId, weekNumber))
    {
        auto tryAddAffix = [&](uint32 scheduledAffixId)
        {
            WeeklyAffixInfo info;
            if (!ResolveWeeklyAffixInfo(scheduledAffixId, info))
                return;

            auto duplicateItr = std::find_if(affixes.begin(), affixes.end(), [&](WeeklyAffixInfo const& existing)
            {
                return existing.affixId == info.affixId;
            });

            if (duplicateItr == affixes.end())
                affixes.push_back(std::move(info));
        };

        Field* fields = result->Fetch();
        tryAddAffix(fields[0].Get<uint32>());
        tryAddAffix(fields[1].Get<uint32>());
    }

    std::lock_guard<std::mutex> guard(_affixScheduleMutex);
    _weeklyAffixCache.emplace(cacheKey, std::move(affixes));
}

std::vector<MythicPlusRunManager::WeeklyAffixInfo> MythicPlusRunManager::GetWeeklyAffixInfo(uint32 seasonId) const
{
    uint32 weekStart = GetWeekStartTimestamp();
    uint32 weekNumber = (weekStart / (7 * 24 * 60 * 60)) % 52;
    uint64 cacheKey = (static_cast<uint64>(seasonId) << 32) | weekNumber;

    // Cache-only; WarmWeeklyAffixCache does the reads outside the run lock.
    std::lock_guard<std::mutex> guard(_affixScheduleMutex);

    auto itr = _weeklyAffixCache.find(cacheKey);
    return itr != _weeklyAffixCache.end() ? itr->second : std::vector<WeeklyAffixInfo>();
}

std::vector<uint32> MythicPlusRunManager::GetWeeklyAffixes(uint32 seasonId) const
{
    std::vector<uint32> affixes;

    for (WeeklyAffixInfo const& affix : GetWeeklyAffixInfo(seasonId))
        affixes.push_back(affix.affixId);

    return affixes;
}

void MythicPlusRunManager::ActivateAffixes(Map* map, std::vector<uint32> const& affixes, uint8 keystoneLevel)
{
    if (!map || affixes.empty())
        return;

    // Store active affixes in instance state for later use
    InstanceState* state = GetState(map);
    if (state)
    {
        state->activeAffixes = affixes;

        if (Map* liveMap = sMapMgr->FindMap(state->mapId, state->instanceId))
        {
            uint32 affixOne = !affixes.empty() ? affixes[0] : 0;
            uint32 affixTwo = affixes.size() > 1 ? affixes[1] : 0;
            SetHudWorldState(state, liveMap, MythicPlusConstants::Hud::AFFIX_ONE, affixOne);
            SetHudWorldState(state, liveMap, MythicPlusConstants::Hud::AFFIX_TWO, affixTwo);
            UpdateHud(state, liveMap, true, "affix");
        }

        // Activate affix handlers for this instance
        std::vector<AffixType> handlerAffixes;
        handlerAffixes.reserve(affixes.size());
        for (uint32 affixId : affixes)
        {
            if (affixId <= AFFIX_NONE || affixId > AFFIX_VOLCANIC)
                continue;

            AffixType affixType = static_cast<AffixType>(affixId);
            if (!sAffixMgr->HasHandler(affixType))
            {
                LOG_WARN("mythic.affix", "Skipping runtime affix {} because no handler is registered", affixId);
                continue;
            }

            handlerAffixes.push_back(affixType);
        }

        if (!handlerAffixes.empty())
        {
            sAffixMgr->DeactivateAffixes(map);
            sAffixMgr->ActivateAffixes(map, handlerAffixes, keystoneLevel);
        }

        LOG_INFO("mythic.affix", "Activated {} affixes for keystone level {} in map {}",
            handlerAffixes.size(), keystoneLevel, map->GetId());

        // Debug logging for affixes
        if (sConfigMgr->GetOption<bool>("MythicPlus.AffixDebug", false))
        {
            for (uint32 affixId : affixes)
            {
                LOG_DEBUG("mythic.affix", "Affix ID {} active", affixId);
            }
        }
    }
}

void MythicPlusRunManager::AnnounceAffixes(Player* player, std::vector<uint32> const& affixes)
{
    if (!player || affixes.empty())
        return;

    // Build affix name string
    std::ostringstream ss;
    ss << "|cffff8000Active Affixes|r: ";

    for (size_t i = 0; i < affixes.size(); ++i)
    {
        std::string affixName = GetAffixName(affixes[i]);
        ss << affixName;
        if (i < affixes.size() - 1)
            ss << ", ";
    }

    ChatHandler(player->GetSession()).SendSysMessage(ss.str().c_str());
}

std::string MythicPlusRunManager::GetAffixName(uint32 affixId) const
{
    return DarkChaos::CrossSystem::Affixes::GetName(
        DarkChaos::CrossSystem::SystemId::MythicPlus,
        affixId);
}

bool MythicPlusRunManager::ResolveWeeklyAffixInfo(uint32 scheduledAffixId, WeeklyAffixInfo& outInfo) const
{
    outInfo = {};

    if (scheduledAffixId == 0)
        return false;

    QueryResult result = WorldDatabase.Query(
        "SELECT name, enabled FROM dc_mplus_affixes WHERE affix_id = {}",
        scheduledAffixId);

    if (!result)
    {
        LOG_WARN("mythic.affix", "Scheduled affix id {} has no dc_mplus_affixes row", scheduledAffixId);
        return false;
    }

    Field* fields = result->Fetch();
    std::string dbName = fields[0].Get<std::string>();
    bool enabled = fields[1].Get<bool>();

    if (!enabled)
    {
        LOG_INFO("mythic.affix", "Scheduled affix {} ({}) is disabled in the world database and will be skipped", scheduledAffixId, dbName);
        return false;
    }

    auto const* definition = DarkChaos::CrossSystem::Affixes::FindDefinitionByName(
        DarkChaos::CrossSystem::SystemId::MythicPlus,
        dbName);
    if (!definition)
    {
        LOG_WARN("mythic.affix", "Scheduled affix {} ({}) does not map to a supported runtime affix and will be skipped", scheduledAffixId, dbName);
        return false;
    }

    AffixType affixType = static_cast<AffixType>(definition->affixId);

    if (!sAffixMgr->HasHandler(affixType))
    {
        LOG_WARN("mythic.affix", "Scheduled affix {} ({}) resolves to {} but no handler is registered", scheduledAffixId, dbName, sAffixMgr->GetAffixName(affixType));
        return false;
    }

    outInfo.affixId = definition->affixId;
    outInfo.name = definition->name;
    outInfo.description = definition->description;
    return true;
}

std::string MythicPlusRunManager::SerializeParticipants(InstanceState const* state) const
{
    if (!state)
        return "[]";

    std::ostringstream stream;
    stream << "[";
    bool first = true;
    for (ObjectGuid::LowType guidLow : state->participants)
    {
        if (!first)
            stream << ",";
        stream << guidLow;
        first = false;
    }
    stream << "]";

    return stream.str();
}

std::string MythicPlusRunManager::GetMapDisplayName(uint32 mapId) const
{
    if (DungeonProfile* profile = sMythicScaling->GetDungeonProfile(mapId))
    {
        if (!profile->name.empty())
            return profile->name;
    }

    if (MapEntry const* entry = sMapStore.LookupEntry(mapId))
    {
        if (entry->name[0] && entry->name[0][0] != '\0')
            return entry->name[0];
    }

    return Acore::StringFormat("Map {}", mapId);
}

uint64 MythicPlusRunManager::MakeBestRunCacheKey(uint32 mapId, uint8 keystoneLevel) const
{
    return (static_cast<uint64>(mapId) << 8) | keystoneLevel;
}

uint32 MythicPlusRunManager::GetBestRunDuration(uint32 mapId, uint8 keystoneLevel) const
{
    // Cache-only. This is reached from MaybeSendAioSnapshot with _stateMutex
    // held, so it must never touch the database - WarmActiveBestRunDurations
    // does that from outside the lock instead.
    std::lock_guard<std::mutex> guard(_bestRunCacheMutex);

    auto itr = _bestRunDurationCache.find(MakeBestRunCacheKey(mapId, keystoneLevel));
    return itr != _bestRunDurationCache.end() ? itr->second : 0;
}

void MythicPlusRunManager::WarmBestRunDurationCache(uint32 mapId, uint8 keystoneLevel) const
{
    uint64 key = MakeBestRunCacheKey(mapId, keystoneLevel);

    {
        std::lock_guard<std::mutex> guard(_bestRunCacheMutex);
        if (_bestRunDurationCache.find(key) != _bestRunDurationCache.end())
            return;
    }

    // Query with no lock held at all.
    uint32 duration = 0;
    if (CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_MPLUS_BEST_TIME))
    {
        stmt->SetData(0, mapId);
        stmt->SetData(1, static_cast<uint32>(keystoneLevel));
        if (PreparedQueryResult result = CharacterDatabase.Query(stmt))
            duration = result->Fetch()->Get<uint32>();
    }

    std::lock_guard<std::mutex> guard(_bestRunCacheMutex);
    _bestRunDurationCache.emplace(key, duration);
}

void MythicPlusRunManager::WarmActiveBestRunDurations() const
{
    // Snapshot what needs warming under the run lock, then release it before
    // going anywhere near the database.
    std::vector<std::pair<uint32, uint8>> pending;
    {
        std::lock_guard<std::recursive_mutex> guard(_stateMutex);
        pending.reserve(_instanceStates.size());
        for (auto const& [key, state] : _instanceStates)
        {
            if (state.keystoneLevel == 0)
                continue;

            pending.emplace_back(state.mapId, state.keystoneLevel);
        }
    }

    for (auto const& [mapId, keystoneLevel] : pending)
        WarmBestRunDurationCache(mapId, keystoneLevel);
}

void MythicPlusRunManager::UpdateBestRunDuration(uint32 mapId, uint8 keystoneLevel, uint32 durationSeconds)
{
    if (durationSeconds == 0)
        return;

    std::lock_guard<std::mutex> guard(_bestRunCacheMutex);

    uint64 key = MakeBestRunCacheKey(mapId, keystoneLevel);
    auto itr = _bestRunDurationCache.find(key);
    if (itr == _bestRunDurationCache.end() || itr->second == 0 || durationSeconds < itr->second)
        _bestRunDurationCache[key] = durationSeconds;
}

// ============================================================
// Keystone Item Management Methods (NEW)
// ============================================================

uint8 MythicPlusRunManager::GetPlayerKeystoneLevel(ObjectGuid::LowType playerGuid) const
{
    auto result = CharacterDatabase.Query(
        "SELECT current_keystone_level FROM dc_player_keystones WHERE player_guid = {}", playerGuid);

    if (result)
    {
        return result->Fetch()->Get<uint8>();
    }

    return MythicPlusConstants::MIN_KEYSTONE_LEVEL;  // Default to M+2
}

bool MythicPlusRunManager::GiveKeystoneToPlayer(Player* player, uint8 keystoneLevel)
{
    if (!player || keystoneLevel < MythicPlusConstants::MIN_KEYSTONE_LEVEL || keystoneLevel > MythicPlusConstants::MAX_KEYSTONE_LEVEL)
        return false;

    uint32 keystoneItemId = MythicPlusConstants::GetItemIdFromKeystoneLevel(keystoneLevel);
    if (!keystoneItemId)
        return false;

    // Give player the keystone item
    ItemPosCountVec dest;
    InventoryResult msg = player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, keystoneItemId, 1);

    if (msg == EQUIP_ERR_OK)
    {
        Item* keystoneItem = player->StoreNewItem(dest, keystoneItemId, true);
        return keystoneItem != nullptr;
    }

    return false;
}

void MythicPlusRunManager::PersistKeystoneLevel(ObjectGuid::LowType playerGuid, uint8 level) const
{
    // Upsert, not UPDATE. A bare UPDATE affects zero rows for any character
    // that has never had a dc_player_keystones row inserted and reports success,
    // so the stored level never moved off the default for new players.
    CharacterDatabase.Execute(
        "INSERT INTO dc_player_keystones (player_guid, current_keystone_level, last_updated) "
        "VALUES ({}, {}, UNIX_TIMESTAMP()) "
        "ON DUPLICATE KEY UPDATE current_keystone_level = {}, last_updated = UNIX_TIMESTAMP()",
        playerGuid, level, level);
}

void MythicPlusRunManager::GenerateNewKeystone(ObjectGuid::LowType playerGuid, uint8 level)
{
    if (level < MythicPlusConstants::MIN_KEYSTONE_LEVEL || level > MythicPlusConstants::MAX_KEYSTONE_LEVEL)
        return;

    uint32 keystoneItemId = MythicPlusConstants::GetItemIdFromKeystoneLevel(level);
    if (!keystoneItemId)
        return;

    // This used to call sWorldSessionMgr->FindSession(playerGuid). That map is
    // keyed by ACCOUNT id, not character GUID, so the lookup normally missed
    // and the player silently received no keystone at all - while the DB row
    // was updated regardless, leaving their stored level climbing and their
    // bags empty. On a collision it handed the key to a different account.
    Player* player = ObjectAccessor::FindPlayerByLowGUID(playerGuid);
    if (!player)
    {
        // Offline owner. dc_player_keystones already holds the correct level,
        // and the keystone vendor reissues from that record, so nothing is lost.
        LOG_INFO("mythic.run",
                 "Player {} is offline; keystone +{} will be reissued by the vendor from their stored level",
                 playerGuid, uint32(level));
        return;
    }

    ItemPosCountVec dest;
    if (player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, keystoneItemId, 1) == EQUIP_ERR_OK)
    {
        if (Item* keystoneItem = player->StoreNewItem(dest, keystoneItemId, true))
        {
            player->SendNewItem(keystoneItem, 1, true, false);
            ChatHandler(player->GetSession()).PSendSysMessage(
                "|cff00ff00[Mythic+]|r New keystone generated (M+{})",
                static_cast<uint32>(level));
            return;
        }
    }

    player->SendItemRetrievalMail(keystoneItemId, 1);
    ChatHandler(player->GetSession()).PSendSysMessage(
        "|cffff8000[Mythic+]|r Bags full - your |cffffffff+{}|r keystone was mailed to you.",
        static_cast<uint32>(level));
}

bool MythicPlusRunManager::PlayerUsesRunSummaryAddon(Player* player)
{
    if (!player)
        return false;

    if (!sConfigMgr->GetOption<bool>("MythicPlus.RunSummary.UseAddonUI", true))
        return false;

    return DCAddon::MythicPlus::PlayerHasMythicPlusAddon(player);
}

void MythicPlusRunManager::SendRunResultPayload(InstanceState* state, Player* player)
{
    if (!state || !player)
        return;

    uint32 duration = 0;
    uint64 now = GameTime::GetGameTime().count();
    if (state->startedAt && now >= state->startedAt)
        duration = static_cast<uint32>(now - state->startedAt);

    int32 keyChange = state->keystoneUpgraded
        ? static_cast<int32>(state->upgradeLevel) - static_cast<int32>(state->keystoneLevel)
        : 0;

    uint32 totalBosses = state->totalBosses;

    std::ostringstream payload;
    payload << '{';
    payload << "\"success\":" << (state->completed && !state->failed ? 1 : 0) << ',';
    payload << "\"map\":" << state->mapId << ',';
    payload << "\"mapName\":\"" << EscapeJson(GetMapDisplayName(state->mapId)) << "\",";
    payload << "\"keystone\":" << uint32(state->keystoneLevel) << ',';
    payload << "\"keyLevel\":" << uint32(state->keystoneLevel) << ',';
    payload << "\"newKeyLevel\":" << uint32(state->upgradeLevel) << ',';
    payload << "\"keyChange\":" << keyChange << ',';
    payload << "\"keystoneUpgraded\":" << (state->keystoneUpgraded ? 1 : 0) << ',';
    payload << "\"elapsed\":" << duration << ',';
    payload << "\"timeElapsed\":" << duration << ',';
    payload << "\"bossesKilled\":" << state->bossesKilled << ',';
    payload << "\"bossesTotal\":" << totalBosses << ',';
    payload << "\"enemiesKilled\":" << state->npcsKilled << ',';
    payload << "\"deaths\":" << uint32(state->deaths) << ',';
    payload << "\"wipes\":" << uint32(state->wipes) << ',';

    // Tokens are per player now (the personal best bonus is personal), so the
    // viewer sees their own count; the owner's stays the fallback.
    ObjectGuid::LowType viewerGuid = player->GetGUID().GetCounter();
    auto const viewerTokens = state->tokensByPlayer.find(viewerGuid);
    auto const viewerBonus = state->tokenBonusPctByPlayer.find(viewerGuid);
    payload << "\"tokensAwarded\":"
            << (viewerTokens != state->tokensByPlayer.end() ? viewerTokens->second : state->tokensAwarded) << ',';
    payload << "\"tokenBonusPct\":"
            << (viewerBonus != state->tokenBonusPctByPlayer.end() ? viewerBonus->second : 0u) << ',';
    payload << "\"personalBest\":" << (state->personalBestPlayers.count(viewerGuid) ? 1 : 0) << ',';
    payload << "\"upgradeSteps\":" << uint32(state->upgradeSteps) << ',';
    payload << "\"timeLeftPct\":" << state->timeLeftPct << ',';
    payload << "\"timed\":" << (state->completed && !state->failed && !state->timerExpired ? 1 : 0) << ',';
    payload << "\"timePenalty\":" << state->timePenaltyTotal << ',';
    // Absent unless forces gated this run, so an addon can tell "not tracked"
    // from "0 killed".
    if (state->forcesGateCompletion)
    {
        payload << "\"forces\":" << state->forcesKilled << ',';
        payload << "\"forcesRequired\":" << state->forcesRequired << ',';
    }

    // Only this player's own rewards - loot is personal, not group-wide.
    payload << "\"rewards\":[";
    bool firstReward = true;
    for (InstanceState::LootAward const& award : state->lootAwards)
    {
        if (award.playerGuid != viewerGuid)
            continue;

        if (!firstReward)
            payload << ',';
        firstReward = false;

        payload << '{';
        payload << "\"itemId\":" << award.itemId << ',';
        payload << "\"itemLevel\":" << award.itemLevel << ',';
        payload << "\"quality\":" << uint32(award.quality) << ',';
        payload << "\"mailed\":" << (award.mailed ? 1 : 0);
        payload << '}';
    }
    payload << ']';
    payload << '}';

    DCAddon::JsonMessage(DCAddon::Module::MYTHIC_PLUS,
        DCAddon::Opcode::MPlus::SMSG_RUN_END)
        .SetPreEncodedJson(payload.str())
        .Send(player);
}

void MythicPlusRunManager::BroadcastRunResultPayload(InstanceState* state, Map* map)
{
    if (!state || !map)
        return;

    Map::PlayerList const& players = map->GetPlayers();
    for (auto const& ref : players)
    {
        if (Player* player = ref.GetSource())
        {
            if (state->participants.find(player->GetGUID().GetCounter()) != state->participants.end())
                SendRunResultPayload(state, player);
        }
    }
}

void MythicPlusRunManager::SendRunSummary(InstanceState* state, Player* player)
{
    if (!state || !player)
        return;

    ChatHandler handler(player->GetSession());

    // Calculate duration
    uint32 duration = 0;
    uint64 now = GameTime::GetGameTime().count();
    if (state->startedAt && now >= state->startedAt)
        duration = static_cast<uint32>(now - state->startedAt);

    uint32 minutes = duration / 60;
    uint32 seconds = duration % 60;

    SendRunResultPayload(state, player);

    // Addon users get the result frame; the chat transcript below is the
    // fallback for clients running without DC-MythicPlus.
    if (PlayerUsesRunSummaryAddon(player))
        return;

    std::string dungeonNameForPayload = GetMapDisplayName(state->mapId);

    // Header
    handler.SendSysMessage("|cff00ff00========================================|r");
    handler.SendSysMessage("|cffff8000        MYTHIC+ RUN COMPLETE       |r");
    handler.SendSysMessage("|cff00ff00========================================|r");

    handler.PSendSysMessage("|cffffd700Dungeon:|r {}", dungeonNameForPayload);
    handler.PSendSysMessage("|cffffd700Keystone Level:|r +{}",
        static_cast<uint32>(state->keystoneLevel));
    handler.PSendSysMessage("|cffffd700Duration:|r {} min {} sec", minutes, seconds);
    if (state->timerExpired)
        handler.SendSysMessage("|cffffd700Timer:|r |cffff6600Over par|r");
    else
        handler.PSendSysMessage("|cffffd700Timer:|r |cff00ff00Timed|r with {}% of par left (+{})",
            state->timeLeftPct, static_cast<uint32>(state->upgradeSteps));
    if (state->timePenaltyTotal)
        handler.PSendSysMessage("|cffffd700Death penalties:|r -{} sec", state->timePenaltyTotal);
    handler.SendSysMessage("|cff00ff00----------------------------------------|r");

    // Combat statistics
    handler.SendSysMessage("|cffff8000Combat Statistics:|r");
    handler.SendSysMessage(Acore::StringFormat(
        "|cffffffffBosses Killed:|r {}", state->bossesKilled));
    handler.SendSysMessage(Acore::StringFormat(
        "|cffffffffEnemies Killed:|r {}", state->npcsKilled));
    if (state->forcesGateCompletion)
        handler.SendSysMessage(Acore::StringFormat(
            "|cffffffffEnemy Forces:|r {}/{}", state->forcesKilled, state->forcesRequired));
    handler.SendSysMessage(Acore::StringFormat(
        "|cffffffffTotal Deaths:|r {}", static_cast<uint32>(state->deaths)));
    handler.SendSysMessage(Acore::StringFormat(
        "|cffffffffGroup Wipes:|r {}", static_cast<uint32>(state->wipes)));
    handler.SendSysMessage("|cff00ff00----------------------------------------|r");

    // Rewards
    ObjectGuid::LowType const viewerGuid = player->GetGUID().GetCounter();
    auto const viewerTokens = state->tokensByPlayer.find(viewerGuid);
    auto const viewerBonus = state->tokenBonusPctByPlayer.find(viewerGuid);
    uint32 const tokens = viewerTokens != state->tokensByPlayer.end() ? viewerTokens->second : state->tokensAwarded;
    uint32 const bonusPct = viewerBonus != state->tokenBonusPctByPlayer.end() ? viewerBonus->second : 0u;
    handler.SendSysMessage("|cffff8000Rewards:|r");
    if (bonusPct)
        handler.SendSysMessage(Acore::StringFormat(
            "|cffffffffTokens Awarded:|r {} (+{}% bonus{})", tokens, bonusPct,
            state->personalBestPlayers.count(viewerGuid) ? ", new personal best" : ""));
    else
        handler.SendSysMessage(Acore::StringFormat(
            "|cffffffffTokens Awarded:|r {}", tokens));

    if (state->keystoneUpgraded)
    {
        uint8 oldLevel = state->keystoneLevel;
        uint8 newLevel = state->upgradeLevel;
        int8 levelChange = static_cast<int8>(newLevel) - static_cast<int8>(oldLevel);

        if (levelChange > 0)
            handler.PSendSysMessage("|cff00ff00  Keystone:|r Upgraded from +{} to |cff00ff00+{}|r (+{})",
                static_cast<uint32>(oldLevel), static_cast<uint32>(newLevel), static_cast<int32>(levelChange));
        else if (levelChange < 0)
            handler.PSendSysMessage("|cffffaa00  Keystone:|r Downgraded from +{} to |cffffaa00+{}|r ({})",
                static_cast<uint32>(oldLevel), static_cast<uint32>(newLevel), static_cast<int32>(levelChange));
        else
            handler.PSendSysMessage("|cffffffff  Keystone:|r Maintained at +{}",
                static_cast<uint32>(newLevel));
    }
    else if (player->GetGUID() == state->ownerGuid)
    {
        handler.SendSysMessage("|cffffffff  Keystone:|r Check your inventory");
    }

    handler.SendSysMessage("|cff00ff00========================================|r");

    // Performance message. The keystone grade comes from the time left, not
    // from deaths (deaths only cost time through the death penalty).
    if (state->timerExpired)
        handler.SendSysMessage("|cffff6600Over the timer - beat the par time to upgrade the keystone.|r");
    else if (state->upgradeSteps >= UPGRADE_STEPS_THREE_LEVELS)
        handler.SendSysMessage("|cff00ff00Blazing fast - timed for +3!|r");
    else if (state->upgradeSteps == UPGRADE_STEPS_TWO_LEVELS)
        handler.SendSysMessage("|cff00ff00Excellent pace - timed for +2!|r");
    else
        handler.SendSysMessage("|cffffaa00Timed!|r");

    if (state->deaths == 0)
        handler.SendSysMessage("|cff00ff00Flawless Victory - No Deaths!|r");
}

MythicPlusRunManager::UpgradeTuning MythicPlusRunManager::GetUpgradeTuning()
{
    UpgradeTuning tuning;
    tuning.threeLevelsTimeLeftPct = std::min(PERCENT, sConfigMgr->GetOption<uint32>(
        "MythicPlus.Upgrade.ThreeLevelsTimeLeftPct", DEFAULT_UPGRADE_THREE_LEVELS_TIME_LEFT_PCT));
    tuning.twoLevelsTimeLeftPct = std::min(PERCENT, sConfigMgr->GetOption<uint32>(
        "MythicPlus.Upgrade.TwoLevelsTimeLeftPct", DEFAULT_UPGRADE_TWO_LEVELS_TIME_LEFT_PCT));
    tuning.downgradeWhenOverTime = sConfigMgr->GetOption<bool>("MythicPlus.Upgrade.DowngradeWhenOverTime", false);
    tuning.bonusTokensPctPerLevel = sConfigMgr->GetOption<uint32>(
        "MythicPlus.Upgrade.BonusTokensPctPerLevel", DEFAULT_UPGRADE_BONUS_TOKENS_PCT_PER_LEVEL);
    return tuning;
}

uint8 MythicPlusRunManager::GradeTimedRun(uint32 timeLeftPct, UpgradeTuning const& tuning)
{
    if (timeLeftPct >= tuning.threeLevelsTimeLeftPct)
        return UPGRADE_STEPS_THREE_LEVELS;

    if (timeLeftPct >= tuning.twoLevelsTimeLeftPct)
        return UPGRADE_STEPS_TWO_LEVELS;

    return UPGRADE_STEPS_TIMED;
}

// Grades a completed run by the share of the par time still left, measured
// against the end time the death penalties pulled in. The par itself
// (hudTimerDuration) is the denominator, so a death costs the same share at any
// point of the run.
void MythicPlusRunManager::SettleRunGrade(InstanceState* state, uint64 completionTime)
{
    if (!state)
        return;

    state->upgradeSteps = 0;
    state->timeLeftPct = 0;

    if (state->timerExpired)
        return;

    // No par timer configured: the run cannot be graded on time, so it earns
    // the plain timed upgrade.
    if (!state->timerEndsAt || !state->hudTimerDuration)
    {
        state->upgradeSteps = UPGRADE_STEPS_TIMED;
        return;
    }

    uint64 const timeLeft = state->timerEndsAt > completionTime ? state->timerEndsAt - completionTime : 0;
    state->timeLeftPct = static_cast<uint32>(std::min<uint64>(PERCENT, timeLeft * PERCENT / state->hudTimerDuration));
    state->upgradeSteps = GradeTimedRun(state->timeLeftPct, GetUpgradeTuning());
}

void MythicPlusRunManager::AutoUpgradeKeystone(InstanceState* state)
{
    if (!state || !state->ownerGuid)
        return;

    ObjectGuid::LowType ownerGuidLow = state->ownerGuid.GetCounter();
    uint8 currentLevel = state->keystoneLevel;
    bool const downgradeWhenOverTime = GetUpgradeTuning().downgradeWhenOverTime;

    // Graded by time, not deaths (SettleRunGrade): a timed run gains
    // upgradeSteps levels (+1, +2 with TwoLevelsTimeLeftPct of par left, +3
    // with ThreeLevelsTimeLeftPct). Deaths cost time through the death penalty
    // and fail the run at the death budget. Over par the key holds its level,
    // or loses one with MythicPlus.Upgrade.DowngradeWhenOverTime.
    int32 levelDelta = 0;
    if (!state->timerExpired)
        levelDelta = state->upgradeSteps;
    else if (downgradeWhenOverTime)
        levelDelta = -1;

    uint8 const newLevel = static_cast<uint8>(std::clamp<int32>(
        static_cast<int32>(currentLevel) + levelDelta,
        MythicPlusConstants::MIN_KEYSTONE_LEVEL, MythicPlusConstants::MAX_KEYSTONE_LEVEL));

    state->upgradeLevel = newLevel;
    state->keystoneUpgraded = true;

    PersistKeystoneLevel(ownerGuidLow, newLevel);
    GenerateNewKeystone(ownerGuidLow, newLevel);

    // The chest tier is the grade the run earned (0 over par). It equals the
    // levels gained except at the keystone cap, where the key cannot climb but
    // the run still earned - and was paid for - its grade.
    if (Map* map = sMapMgr->FindMap(state->mapId, state->instanceId))
    {
        SetHudWorldState(state, map, MythicPlusConstants::Hud::CHEST_TIER, state->upgradeSteps);
        UpdateHud(state, map, true, "upgrade");
    }

    LOG_INFO("mythic.run",
             "Keystone for player {}: +{} -> +{} ({}, {}% of par left, grade +{}, deaths {}, death penalty {}s)",
             ownerGuidLow, uint32(currentLevel), uint32(newLevel),
             state->timerExpired ? "over par" : "timed", state->timeLeftPct,
             uint32(state->upgradeSteps), state->deaths, state->timePenaltyTotal);
}

namespace
{
    // Mythic+ achievements, Achievement.dbc 60001-60010 (client CSV: Custom/CSV DBC/Achievement.csv)
    constexpr uint32 ACHIEVEMENT_MYTHIC_PLUS_INITIATE        = 60001; // first Mythic+2
    constexpr uint32 ACHIEVEMENT_MYTHIC_PLUS_CHALLENGER      = 60002; // 8 season dungeons at Mythic+2
    constexpr uint32 ACHIEVEMENT_MYTHIC_PLUS_CONTENDER       = 60003; // 8 season dungeons at Mythic+5
    constexpr uint32 ACHIEVEMENT_MYTHIC_PLUS_KEYSTONE_MASTER = 60004; // 8 season dungeons at Mythic+10
    constexpr uint32 ACHIEVEMENT_MYTHIC_PLUS_FLAWLESS_VICTORY = 60005; // Mythic+5, 0 deaths
    constexpr uint32 ACHIEVEMENT_MYTHIC_PLUS_DEATHLESS_ASCENT = 60006; // Mythic+10, 0 deaths
    constexpr uint32 ACHIEVEMENT_MYTHIC_PLUS_SPEED_DEMON     = 60007; // 10 runs within 24 hours
    constexpr uint32 ACHIEVEMENT_MYTHIC_PLUS_CENTURY_CLUB    = 60008; // 100 runs
    constexpr uint32 ACHIEVEMENT_MYTHIC_PLUS_VETERAN         = 60009; // 500 runs
    constexpr uint32 ACHIEVEMENT_MYTHIC_PLUS_CONQUEROR       = 60010; // top 100 season score

    // The achievement text says "all 8 Season 1 dungeons"; seasons can feature more
    // (season 1 has 16), so any 8 distinct featured dungeons count.
    constexpr uint32 FEATURED_DUNGEONS_REQUIRED = 8;
    constexpr uint32 SPEED_DEMON_RUNS = 10;
    constexpr uint32 CENTURY_CLUB_RUNS = 100;
    constexpr uint32 VETERAN_RUNS = 500;
    constexpr uint32 CONQUEROR_RANK = 100;

    void GrantMythicAchievement(Player* player, uint32 achievementId)
    {
        if (player->HasAchieved(achievementId))
            return;

        if (AchievementEntry const* achievement = sAchievementMgr->GetAchievement(achievementId))
            player->CompletedAchievement(achievement);
    }

    std::set<uint32> ParseMapList(Field const& field)
    {
        std::set<uint32> maps;
        if (field.IsNull())
            return maps;

        std::string const list = field.Get<std::string>();
        for (std::string_view token : Acore::Tokenize(list, ',', false))
            if (Optional<uint32> mapId = Acore::StringTo<uint32>(token))
                maps.insert(*mapId);
        return maps;
    }

    // Achievements that need the player's run history. Runs on completion, off the
    // map thread: one character DB read plus the season's featured dungeon list.
    void CheckMythicHistoryAchievements(ObjectGuid playerGuid, uint32 seasonId, uint32 mapId, uint8 keystoneLevel)
    {
        // RecordRunResult writes THIS run through async Executes that may not have
        // committed yet (the character DB has several workers), so count only runs
        // from before this completion and add the current one below.
        uint64 const cutoff = GameTime::GetGameTime().count() - 2;
        std::string const sql = Acore::StringFormat(
            "SELECT "
            "(SELECT COUNT(*) FROM dc_mplus_runs WHERE character_guid = {0} AND success = 1 "
            "AND completed_at < FROM_UNIXTIME({1})), "
            "(SELECT COUNT(*) FROM dc_mplus_runs WHERE character_guid = {0} AND success = 1 "
            "AND completed_at >= FROM_UNIXTIME({1} - 86400) AND completed_at < FROM_UNIXTIME({1})), "
            "(SELECT GROUP_CONCAT(DISTINCT map_id) FROM dc_mplus_runs WHERE character_guid = {0} AND season_id = {2} "
            "AND success = 1 AND keystone_level >= 2 AND completed_at < FROM_UNIXTIME({1})), "
            "(SELECT GROUP_CONCAT(DISTINCT map_id) FROM dc_mplus_runs WHERE character_guid = {0} AND season_id = {2} "
            "AND success = 1 AND keystone_level >= 5 AND completed_at < FROM_UNIXTIME({1})), "
            "(SELECT GROUP_CONCAT(DISTINCT map_id) FROM dc_mplus_runs WHERE character_guid = {0} AND season_id = {2} "
            "AND success = 1 AND keystone_level >= 10 AND completed_at < FROM_UNIXTIME({1})), "
            // Same ranking as the leaderboard's "mplus_score" board: SUM(best_score) per character.
            "CAST(COALESCE((SELECT SUM(best_score) FROM dc_mplus_scores WHERE character_guid = {0} AND season_id = {2}), 0) AS UNSIGNED), "
            "(SELECT COUNT(*) FROM (SELECT SUM(best_score) AS total FROM dc_mplus_scores WHERE season_id = {2} "
            "GROUP BY character_guid) t WHERE t.total > "
            "COALESCE((SELECT SUM(best_score) FROM dc_mplus_scores WHERE character_guid = {0} AND season_id = {2}), 0))",
            playerGuid.GetCounter(), cutoff, seasonId);

        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(sql)
            .WithCallback([playerGuid, seasonId, mapId, keystoneLevel](QueryResult history)
        {
            if (!history)
                return;

            Field* fields = history->Fetch();
            uint64 const totalRuns = fields[0].Get<uint64>() + 1;
            uint64 const recentRuns = fields[1].Get<uint64>() + 1;
            std::set<uint32> maps2 = ParseMapList(fields[2]);
            std::set<uint32> maps5 = ParseMapList(fields[3]);
            std::set<uint32> maps10 = ParseMapList(fields[4]);
            uint64 const seasonScore = fields[5].Get<uint64>();
            uint64 const playersAhead = fields[6].Get<uint64>();

            if (keystoneLevel >= 2)
                maps2.insert(mapId);
            if (keystoneLevel >= 5)
                maps5.insert(mapId);
            if (keystoneLevel >= 10)
                maps10.insert(mapId);

            DCAddon::EnqueueQueryCallback(WorldDatabase.AsyncQuery(Acore::StringFormat(
                "SELECT map_id FROM dc_mplus_featured_dungeons WHERE season_id = {}", seasonId))
                .WithCallback([=](QueryResult featuredResult) mutable
            {
                Player* player = ObjectAccessor::FindPlayer(playerGuid);
                if (!player)
                    return;

                if (recentRuns >= SPEED_DEMON_RUNS)
                    GrantMythicAchievement(player, ACHIEVEMENT_MYTHIC_PLUS_SPEED_DEMON);
                if (totalRuns >= CENTURY_CLUB_RUNS)
                    GrantMythicAchievement(player, ACHIEVEMENT_MYTHIC_PLUS_CENTURY_CLUB);
                if (totalRuns >= VETERAN_RUNS)
                    GrantMythicAchievement(player, ACHIEVEMENT_MYTHIC_PLUS_VETERAN);
                if (seasonScore > 0 && playersAhead < CONQUEROR_RANK)
                    GrantMythicAchievement(player, ACHIEVEMENT_MYTHIC_PLUS_CONQUEROR);

                std::set<uint32> featured;
                if (featuredResult)
                {
                    do
                        featured.insert(featuredResult->Fetch()[0].Get<uint32>());
                    while (featuredResult->NextRow());
                }

                std::size_t const required = std::min<std::size_t>(FEATURED_DUNGEONS_REQUIRED, featured.size());
                if (!required)
                    return;

                auto featuredCount = [&featured](std::set<uint32> const& maps)
                {
                    std::size_t count = 0;
                    for (uint32 map : maps)
                        if (featured.count(map))
                            ++count;
                    return count;
                };

                if (featuredCount(maps2) >= required)
                    GrantMythicAchievement(player, ACHIEVEMENT_MYTHIC_PLUS_CHALLENGER);
                if (featuredCount(maps5) >= required)
                    GrantMythicAchievement(player, ACHIEVEMENT_MYTHIC_PLUS_CONTENDER);
                if (featuredCount(maps10) >= required)
                    GrantMythicAchievement(player, ACHIEVEMENT_MYTHIC_PLUS_KEYSTONE_MASTER);
            }));
        }));
    }
}

void MythicPlusRunManager::ProcessAchievements(InstanceState* state, Player* player, bool success)
{
    if (!state || !player || !success)
        return;

    // Boss kills count through the normal kill credit; KILL_CREATURE takes a creature entry, not a map id.
    // Track dungeon completion (using raid completion as proxy for mythic dungeons)
    player->UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_COMPLETE_RAID, state->mapId);

    // Mythic+ achievements (Achievement.dbc 60001-60010). They also feed the
    // prestige talent challenges (world.dc_prestige_talent_challenges).
    // Single-run milestones are decided here...
    if (state->keystoneLevel >= 2)
        GrantMythicAchievement(player, ACHIEVEMENT_MYTHIC_PLUS_INITIATE);
    if (state->deaths == 0 && state->keystoneLevel >= 5)
        GrantMythicAchievement(player, ACHIEVEMENT_MYTHIC_PLUS_FLAWLESS_VICTORY);
    if (state->deaths == 0 && state->keystoneLevel >= 10)
        GrantMythicAchievement(player, ACHIEVEMENT_MYTHIC_PLUS_DEATHLESS_ASCENT);

    // ...the history-based ones (run counts, season dungeons, top 100) asynchronously.
    // Bot participants are skipped: the queries would run for every bot group run.
    if (!state->bots.count(player->GetGUID().GetCounter()))
        CheckMythicHistoryAchievements(player->GetGUID(), state->seasonId, state->mapId, state->keystoneLevel);

    // Special tracking for flawless completions
    if (state->deaths == 0)
    {
        LOG_INFO("mythic.achievement", "Player {} earned flawless completion for map {} (M+{})",
                 player->GetGUID().GetCounter(), state->mapId, state->keystoneLevel);
    }

    // Log keystone level milestones
    if (state->keystoneLevel >= 5)
    {
        LOG_INFO("mythic.achievement", "Player {} completed M+5 milestone in map {}",
                 player->GetGUID().GetCounter(), state->mapId);
    }

    if (state->keystoneLevel >= 10)
    {
        LOG_INFO("mythic.achievement", "Player {} completed M+10 milestone in map {}",
                 player->GetGUID().GetCounter(), state->mapId);
    }

    LOG_INFO("mythic.achievement", "Processed achievements for player {} in map {} (M+{}, deaths: {}, bosses: {})",
             player->GetGUID().GetCounter(), state->mapId, state->keystoneLevel, state->deaths, state->bossesKilled);
}

// ============================================================
// Run Cancellation System
// ============================================================

void MythicPlusRunManager::InitiateCancellation(Map* map)
{
    if (!map)
        return;

    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    InstanceState* state = GetState(map);
    if (!state || state->completed || state->failed)
        return;

    if (!state->cancellationPending && !HasParticipantInside(*state))
    {
        state->cancellationPending = true;
        state->abandonedAt = GameTime::GetGameTime().count();
        LOG_INFO("mythic.run", "Cancellation initiated for instance {} (map {})",
                 state->instanceId, state->mapId);
    }
}

void MythicPlusRunManager::ProcessCancellationTimers()
{
    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    uint64 now = GameTime::GetGameTime().count();
    uint64 cancelTimeout = sConfigMgr->GetOption<uint32>("MythicPlus.CancellationTimeout", 180);

    std::vector<uint64> toCancel;
    for (auto& [key, state] : _instanceStates)
    {
        if (state.cancellationPending && !state.completed && !state.failed)
        {
            if (now - state.abandonedAt < cancelTimeout)
                continue;

            // Never fail a run that somebody is playing.
            if (HasParticipantInside(state))
            {
                state.cancellationPending = false;
                state.abandonedAt = 0;
                continue;
            }

            toCancel.push_back(key);
        }
    }

    for (uint64 key : toCancel)
    {
        auto itr = _instanceStates.find(key);
        if (itr != _instanceStates.end())
        {
            InstanceState& state = itr->second;
            uint32 instanceId = state.instanceId;
            uint32 mapId = state.mapId;
            HandleFailState(&state, "Run abandoned - all players left", true);
            LOG_INFO("mythic.run", "Auto-cancelled abandoned run for instance {} (map {})",
                     instanceId, mapId);
        }
    }
}

void MythicPlusRunManager::ProcessCountdowns()
{
    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    uint64 nowMs = GameTime::GetGameTimeMS().count();
    uint32 countdownDuration = sConfigMgr->GetOption<uint32>("MythicPlus.CountdownDuration", 10);
    uint64 countdownDurationMs = static_cast<uint64>(countdownDuration) *
        MILLISECONDS_PER_SECOND;

    for (auto& [key, state] : _instanceStates)
    {
        if (!state.countdownActive || state.completed || state.failed)
            continue;

        uint32 remaining = GetCountdownRemainingSeconds(
            state.countdownStarted, countdownDuration, nowMs);

        Map* map = sMapMgr->FindMap(state.mapId, state.instanceId);
        if (!map)
        {
            state.countdownBarrierGuid.Clear();
            state.countdownActive = false;
            state.announcedCountdownSeconds.clear();
            continue;
        }

        Player* starter = nullptr;
        if (remaining == 0 && nowMs >= state.countdownStarted + countdownDurationMs)
        {
            // Prefer the keystone owner, but fall back to any present participant.
            starter = ObjectAccessor::GetPlayer(map, state.ownerGuid);
            if (!starter)
            {
                for (auto const& ref : map->GetPlayers())
                {
                    Player* candidate = ref.GetSource();
                    if (candidate && state.participants.count(candidate->GetGUID().GetCounter()) &&
                        !StandsAsSpectator(candidate))
                    {
                        starter = candidate;
                        break;
                    }
                }
            }

            // Everybody is outside or on a loading screen. Keep the countdown open, so the run starts as soon as
            // one of them is back; ending it here left a run that could never start with the key already spent.
            if (!starter)
                continue;
        }

        // Re-apply root as needed in case players join late or lose root unexpectedly.
        ApplyCountdownRoot(map);

        if (remaining <= COUNTDOWN_BARRIER_EARLY_DESPAWN_SECONDS)
            DespawnCountdownBarrier(&state, map);

        SetHudWorldState(&state, map, MythicPlusConstants::Hud::COUNTDOWN_REMAINING, remaining);
        // Force countdown HUD pushes so clients receive each second consistently.
        UpdateHud(&state, map, true, "countdown");

        // The activation routine already announces the initial countdown duration.
        // Skip re-broadcasting the same value so the 10-second warning is not duplicated.
        if (remaining && remaining == countdownDuration)
            continue;

        // Announce at specific intervals: 10, 5, 4, 3, 2, 1
        if ((remaining == 10 || (remaining > 0 && remaining <= 5)) &&
            state.announcedCountdownSeconds.find(remaining) == state.announcedCountdownSeconds.end())
        {
            AnnounceToInstance(map, Acore::StringFormat("Starting in: |cffffff00{}...|r", remaining));
            state.announcedCountdownSeconds.insert(remaining);
        }

        // Start the run when countdown completes
        if (starter)
        {
            state.countdownActive = false;
            state.announcedCountdownSeconds.clear();
            StartRunAfterCountdown(&state, map, starter);
        }
    }
}

bool MythicPlusRunManager::VoteToCancelRun(Player* player, Map* map)
{
    if (!player || !map)
        return false;

    // MythicPlus.AllowManualCancellation was defined in the config but read by
    // nothing. Honour it as the master switch its name promises rather than
    // leaving a dead knob in the dist file.
    if (!sConfigMgr->GetOption<bool>("MythicPlus.AllowManualCancellation", true))
    {
        SendGenericError(player, "Manual Mythic+ cancellation is disabled on this realm.");
        return false;
    }

    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    InstanceState* state = GetState(map);
    if (!state || state->completed || state->failed)
    {
        SendGenericError(player, "No active Mythic+ run to cancel.");
        return false;
    }

    // Check if player is a participant
    if (state->participants.find(player->GetGUID().GetCounter()) == state->participants.end())
    {
        SendGenericError(player, "You are not part of this Mythic+ run.");
        return false;
    }

    // Check if player already voted
    if (state->cancellationVotes.find(player->GetGUID().GetCounter()) != state->cancellationVotes.end())
    {
        SendGenericError(player, "You have already voted to cancel this run.");
        return false;
    }

    // Add vote
    state->cancellationVotes.insert(player->GetGUID().GetCounter());
    if (state->cancellationVotes.size() == 1)
    {
        state->cancellationVoteStarted = GameTime::GetGameTime().count();
    }

    uint32 requiredVotes = sConfigMgr->GetOption<uint32>("MythicPlus.CancellationVotesRequired", 2);

    // Participants are never removed, so only votes of characters inside the instance right now count:
    // otherwise one person could vote, leave, and vote again on an alt.
    uint32 currentVotes = 0;
    for (auto const& ref : map->GetPlayers())
    {
        Player* present = ref.GetSource();
        if (present && state->cancellationVotes.count(present->GetGUID().GetCounter()))
            ++currentVotes;
    }

    // Announce vote
    AnnounceToInstance(map, Acore::StringFormat(
        "|cffff8000[Cancellation Vote]|r {} voted to cancel ({}/{} votes needed)",
        player->GetName(), currentVotes, requiredVotes));

    // Check if enough votes
    if (currentVotes >= requiredVotes)
    {
        // HandleFailState refunds the depleted key and erases the run state, so
        // nothing below may touch `state` again.
        HandleFailState(state, "Run cancelled by group vote", true);
        AnnounceToInstance(map, "|cffff0000Mythic+ run cancelled by group vote. Keystone downgraded.|r");

        // Collect before ejecting: TeleportTo mutates the map's player list, so
        // teleporting inside the iteration would invalidate it mid-walk.
        std::vector<ObjectGuid> toEject;
        Map::PlayerList const& players = map->GetPlayers();
        for (auto const& ref : players)
        {
            if (Player* member = ref.GetSource())
                toEject.push_back(member->GetGUID());
        }

        // Respawn the dungeon before anyone leaves, so a player who walks back
        // into the same instance id finds it clean rather than half-cleared.
        ResetDungeonForRunStart(map);

        for (ObjectGuid const& guid : toEject)
        {
            if (Player* member = ObjectAccessor::FindPlayer(guid))
                member->GetMovementMgr().TeleportToEntryPoint();
        }

        LOG_INFO("mythic.run", "Cancelled run on map {} instance {}: ejected {} player(s), dungeon reset",
            map->GetId(), map->GetInstanceId(), static_cast<uint32>(toEject.size()));
        return true;
    }

    ChatHandler(player->GetSession()).SendSysMessage(
        Acore::StringFormat("|cff00ff00Vote registered.|r {}/{} votes needed to cancel the run.",
                             currentVotes, requiredVotes));
    return true;
}

void MythicPlusRunManager::ProcessCancellationVotes()
{
    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    uint64 now = GameTime::GetGameTime().count();
    uint64 voteTimeout = sConfigMgr->GetOption<uint32>("MythicPlus.CancellationVoteTimeout", 60);

    for (auto& [key, state] : _instanceStates)
    {
        if (!state.cancellationVotes.empty() && !state.completed && !state.failed)
        {
            // Reset votes after timeout
            if (now - state.cancellationVoteStarted >= voteTimeout)
            {
                state.cancellationVotes.clear();
                state.cancellationVoteStarted = 0;
                LOG_INFO("mythic.run", "Cancellation votes reset for instance {} (map {}) due to timeout",
                         state.instanceId, state.mapId);
            }
        }
    }
}

// ============================================================
// Teleportation System
// ============================================================

void MythicPlusRunManager::TeleportGroupToEntrance(Player* activator, Map* map)
{
    if (!activator || !map)
        return;

    if (!sConfigMgr->GetOption<bool>("MythicPlus.TeleportToEntrance", true))
        return;

    Group* group = activator->GetGroup();
    if (!group)
    {
        // Solo player
        TeleportPlayerToEntrance(activator, map);
        return;
    }

    // Teleport all group members in the instance
    for (GroupReference* itr = group->GetFirstMember(); itr != nullptr; itr = itr->next())
    {
        Player* member = itr->GetSource();
        if (member && member->GetMapId() == map->GetId() &&
            member->GetInstanceId() == map->GetInstanceId())
        {
            TeleportPlayerToEntrance(member, map);
        }
    }
}

void MythicPlusRunManager::WarmEntranceLocation(uint32 mapId) const
{
    {
        std::lock_guard<std::mutex> guard(_entranceCacheMutex);
        if (auto itr = _entranceCache.find(mapId); itr != _entranceCache.end() && itr->second.loaded)
            return;
    }

    // areatrigger_teleport is the first source for the INSIDE drop
    // point (dc_dungeon_entrances holds the outside portal coordinates, on a
    // different map, so it is not usable here).
    //
    // For a dungeon with several entrance triggers there is no server-side way
    // to know which one the group walked through, so the lowest id wins. That
    // is arbitrary but at least deterministic; the warning below surfaces the
    // ambiguous maps so an admin can check them.
    //
    // Queried with no lock held - see WarmBestRunDurationCache.
    EntranceLocation loc;
    loc.loaded = true;

    QueryResult result = WorldDatabase.Query(
        "SELECT t.target_position_x, t.target_position_y, t.target_position_z, t.target_orientation, "
        "(SELECT COUNT(*) FROM areatrigger_teleport c WHERE c.target_map = {}) AS candidates "
        "FROM areatrigger_teleport t "
        "WHERE t.target_map = {} "
        "ORDER BY t.id ASC LIMIT 1",
        mapId, mapId);

    // The teleporter is the only way into some dungeons, so no trigger leads there: its row holds the drop point.
    if (!result)
        result = WorldDatabase.Query("SELECT x, y, z, o, 1 FROM dc_teleporter WHERE type = 2 AND map = {} "
            "ORDER BY id ASC LIMIT 1", mapId);

    if (result)
    {
        Field* fields = result->Fetch();
        loc.x = fields[0].Get<float>();
        loc.y = fields[1].Get<float>();
        loc.z = fields[2].Get<float>();
        loc.o = fields[3].Get<float>();
        loc.valid = true;

        if (uint32 candidates = fields[4].Get<uint32>(); candidates > 1)
        {
            LOG_WARN("mythic.run",
                "Map {} has {} entrance areatriggers; Mythic+ will always return players to the lowest-id one",
                mapId, candidates);
        }
    }

    std::lock_guard<std::mutex> guard(_entranceCacheMutex);
    _entranceCache.emplace(mapId, loc);
}

bool MythicPlusRunManager::GetEntranceLocation(Map* map, float& x, float& y,
    float& z, float& o) const
{
    if (!map)
        return false;

    // Cache-only; WarmEntranceLocation performs the read from outside the run
    // lock. A miss here means the warm-up has not run for this map yet, which
    // is handled by the caller's "no entrance coordinates" path.
    std::lock_guard<std::mutex> guard(_entranceCacheMutex);

    auto itr = _entranceCache.find(map->GetId());
    if (itr == _entranceCache.end() || !itr->second.valid)
        return false;

    x = itr->second.x;
    y = itr->second.y;
    z = itr->second.z;
    o = itr->second.o;
    return true;
}

void MythicPlusRunManager::TeleportPlayerToEntrance(Player* player, Map* map)
{
    if (!player || !map)
        return;

    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    float o = 0.0f;
    if (!GetEntranceLocation(map, x, y, z, o))
    {
        LOG_WARN("mythic.run", "No entrance areatrigger found for map {} - player not teleported",
                 map->GetId());
        ChatHandler(player->GetSession()).SendSysMessage(
            "|cffff0000Warning:|r No entrance coordinates found for this dungeon.");
        return;
    }

    player->GetMovementMgr().TeleportTo(map->GetId(), x, y, z, o);
    ChatHandler(player->GetSession()).SendSysMessage("|cff00ff00Teleported to dungeon entrance.|r");

    LOG_DEBUG("mythic.run", "Teleported {} to entrance of map {} at ({}, {}, {})",
              player->GetName(), map->GetId(), x, y, z);
}

// ============================================================
// Countdown and Run Start System
// ============================================================

void MythicPlusRunManager::StartRunAfterCountdown(InstanceState* state, Map* map, Player* activator)
{
    if (!state || !map || !activator)
        return;

    state->countdownActive = false;
    state->countdownStarted = 0;
    DespawnCountdownBarrier(state, map);
    if (state->hudTimerDuration == 0)
        state->hudTimerDuration = GetHudTimerDuration(state->mapId, state->keystoneLevel);

    // No reset here: the dungeon was respawned at keystone activation so the
    // pops had the whole countdown to settle. Resetting again would despawn
    // everything a second time and charge the group for it on the clock.
    // Scaling still runs, to catch anything that spawned during the countdown.
    ApplyKeystoneScaling(map, state->keystoneLevel);
    state->scalingApplied = true;

    // Snapshot the per-kill/per-death tuning for the whole run, so neither hot
    // path reads config and a config reload cannot change a running run. The
    // roster is taken here, after the activation respawn has settled behind
    // the countdown barrier (instances keep every grid loaded, so the spawn
    // store covers the whole dungeon). botRun is known by now: StartBotRun
    // sets it right after activation, well before the countdown ends.
    state->deathPenaltySeconds = sConfigMgr->GetOption<uint32>(
        "MythicPlus.DeathTimePenaltySeconds", MythicPlusConstants::DEFAULT_DEATH_TIME_PENALTY_SECONDS);
    state->timePenaltyTotal = 0;
    BuildEnemyForcesRoster(state, map);

    LiftCountdownRoot(map);

    // Mark the run as started only after reset/scaling prep completes so
    // timer math and boss-evade wipe checks do not include setup work.
    state->startedAt = GameTime::GetGameTime().count();
    state->timerEndsAt = state->hudTimerDuration ?
        state->startedAt + state->hudTimerDuration : 0;

    SetHudWorldState(state, map, MythicPlusConstants::Hud::COUNTDOWN_REMAINING, 0);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::TIMER_DURATION, state->hudTimerDuration);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::ACTIVE, 1);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::OWNER_GUID_LOW, state->ownerGuid.GetCounter());
    SetHudWorldState(state, map, MythicPlusConstants::Hud::KEYSTONE_LEVEL, state->keystoneLevel);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::DUNGEON_ID, state->mapId);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::BOSSES_TOTAL, state->totalBosses);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::FORCES_CURRENT, state->forcesKilled);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::FORCES_REQUIRED,
        state->forcesGateCompletion ? state->forcesRequired : 0);
    UpdateHud(state, map, true, "start");

    // Needs startedAt (the callbacks match on it) and the final participant set.
    WarmPersonalBests(state);

    // Withdraw the standalone DENC boss tracker: the group may have walked in
    // and had it drawn well before the keystone was activated, and from here the
    // Mythic+ HUD owns the boss checklist. It comes back on the next map change
    // once this run's instance state is gone.
    DCAddon::Encounters::RefreshForMap(map);

    std::string leaderName = activator->GetName();
    if (Player* owner = ObjectAccessor::FindConnectedPlayer(state->ownerGuid))
        leaderName = owner->GetName();
    if (state->botRun)
        leaderName = "BOT " + leaderName;

    std::string dungeonName = GetMapDisplayName(state->mapId);
    sMythicSpectator.RegisterActiveRun(state->instanceId, state->mapId,
        state->keystoneLevel, leaderName, true, state->instanceId,
        dungeonName, state->botRun);

    if (DCMythicSpectator::SpectateableRun* liveRun =
            sMythicSpectator.GetRunMutable(state->instanceId))
    {
        uint64 now = GameTime::GetGameTime().count();
        liveRun->runId = state->instanceId;
        liveRun->startedAt = static_cast<uint32>(state->startedAt);
        liveRun->timerRemaining = state->timerEndsAt > now
            ? static_cast<uint32>(state->timerEndsAt - now)
            : 0;
        liveRun->bossesKilled = static_cast<uint8>(state->bossesKilled);
        liveRun->bossesTotal = static_cast<uint8>(state->totalBosses);
        liveRun->deaths = static_cast<uint8>(std::min<uint32>(state->deaths, 255));
        liveRun->leaderName = leaderName;
        liveRun->dungeonName = dungeonName;
        liveRun->participantNames.clear();

        Map::PlayerList const& players = map->GetPlayers();
        for (auto const& ref : players)
        {
            Player* player = ref.GetSource();
            if (!player)
                continue;

            if (state->participants.find(player->GetGUID().GetCounter()) ==
                state->participants.end())
            {
                continue;
            }

            liveRun->participantNames.push_back(player->GetName());
        }
    }

    AnnounceToInstance(map, "|cff00ff00Mythic+ timer started! Good luck!|r");
    if (state->forcesGateCompletion)
        AnnounceToInstance(map, Acore::StringFormat(
            "|cffff8000[Mythic+]|r Defeat every boss and |cffffffff{}|r of the {} enemies to complete the run.",
            state->forcesRequired, state->forcesTotal));

    LOG_INFO("mythic.run", "Started Mythic+ run for instance {} (map {}) at keystone level +{}",
             state->instanceId, state->mapId, state->keystoneLevel);
}

// ============================================================
// Mythic+ HUD and AIO helpers
// ============================================================

uint32 MythicPlusRunManager::GetHudTimerDuration(uint32 mapId, uint8 keystoneLevel) const
{
    uint32 base = sConfigMgr->GetOption<uint32>("MythicPlus.Hud.Timer.DefaultSeconds", DEFAULT_HUD_TIMER_SECONDS);
    uint32 perBoss = sConfigMgr->GetOption<uint32>("MythicPlus.Hud.Timer.PerBossBonus", DEFAULT_HUD_PER_BOSS);
    uint32 minSeconds = sConfigMgr->GetOption<uint32>("MythicPlus.Hud.Timer.MinimumSeconds", 600u);
    uint32 perLevelPenalty = sConfigMgr->GetOption<uint32>("MythicPlus.Hud.Timer.PerLevelPenalty", 0u);

    uint32 totalBosses = GetTotalBossesForDungeon(mapId);
    if (totalBosses > 3 && perBoss > 0)
        base += (totalBosses - 3) * perBoss;

    if (perLevelPenalty > 0 && keystoneLevel > MythicPlusConstants::MIN_KEYSTONE_LEVEL)
    {
        uint32 delta = keystoneLevel - MythicPlusConstants::MIN_KEYSTONE_LEVEL;
        uint32 penalty = delta * perLevelPenalty;
        base = penalty >= base ? minSeconds : std::max(minSeconds, base - penalty);
    }
    else
    {
        base = std::max(base, minSeconds);
    }

    // Longer boss fights: the seconds they cost at keystone level 2, times the health of this level.
    DungeonProfile const* profile = sMythicScaling->GetDungeonProfile(mapId);
    if (profile && profile->bossExtraSeconds)
    {
        float hpMult = 1.0f;
        float damageMult = 1.0f;
        sMythicScaling->CalculateMythicPlusMultipliers(keystoneLevel, hpMult, damageMult);
        base += static_cast<uint32>(profile->bossExtraSeconds * std::max(1.0f, hpMult));
    }

    return base;
}

void MythicPlusRunManager::BuildBossTracking(InstanceState* state)
{
    if (!state)
        return;

    state->bossOrder.clear();
    state->bossNames.clear();
    state->bossIndexLookup.clear();

    // The display name is what the HUD checklist shows. Prefer the
    // DungeonEncounter name, which is the ENCOUNTER's name rather than one
    // creature's ("Omnotron Defense System", not "Electron"); fall back to the
    // credit creature for the flags-only path below, which has no encounter row.
    auto pushBoss = [&](uint32 entry, char const* encounterName)
    {
        if (!entry)
            return;
        if (state->bossIndexLookup.find(entry) != state->bossIndexLookup.end())
            return;
        if (state->bossOrder.size() >= MythicPlusConstants::Hud::MAX_TRACKED_BOSSES)
            return;

        std::string name = encounterName ? encounterName : "";
        if (name.empty())
            if (CreatureTemplate const* creatureInfo = sObjectMgr->GetCreatureTemplate(entry))
                name = creatureInfo->Name;

        uint8 index = static_cast<uint8>(state->bossOrder.size());
        state->bossIndexLookup.emplace(entry, index);
        state->bossOrder.push_back(entry);
        state->bossNames.push_back(std::move(name));
    };

    auto addEncounters = [&](Difficulty difficulty) -> bool
    {
        DungeonEncounterList const* encounters =
            sObjectMgr->GetDungeonEncounterList(state->mapId, difficulty);
        if (!encounters || encounters->empty())
            return false;

        // GetDungeonEncounterList hands back instance_encounters row order, not
        // pull order. Sort by DungeonEncounter.orderIndex (SIGNED - Blizzard
        // front-loads bosses with negatives) so the checklist reads top-to-bottom
        // in the order the group will actually fight them.
        std::vector<DungeonEncounter const*> ordered;
        ordered.reserve(encounters->size());
        for (DungeonEncounter const* encounter : *encounters)
        {
            if (!encounter || !encounter->dbcEntry ||
                encounter->creditType != ENCOUNTER_CREDIT_KILL_CREATURE ||
                !encounter->creditEntry)
            {
                continue;
            }

            ordered.push_back(encounter);
        }

        std::sort(ordered.begin(), ordered.end(),
            [](DungeonEncounter const* a, DungeonEncounter const* b)
        {
            if (a->dbcEntry->orderIndex != b->dbcEntry->orderIndex)
                return a->dbcEntry->orderIndex < b->dbcEntry->orderIndex;
            return a->dbcEntry->id < b->dbcEntry->id;
        });

        bool added = false;
        for (DungeonEncounter const* encounter : ordered)
        {
            size_t before = state->bossOrder.size();
            pushBoss(encounter->creditEntry, encounter->dbcEntry->encounterName[0]);
            if (state->bossOrder.size() > before)
                added = true;
        }

        return added;
    };

    Difficulty preferredDifficulty = state->difficulty;
    if (preferredDifficulty != DUNGEON_DIFFICULTY_NORMAL &&
        preferredDifficulty != DUNGEON_DIFFICULTY_HEROIC)
    {
        preferredDifficulty = DUNGEON_DIFFICULTY_HEROIC;
    }

    bool hasEncounterData = addEncounters(preferredDifficulty);

    if (!hasEncounterData && preferredDifficulty != DUNGEON_DIFFICULTY_HEROIC)
        hasEncounterData = addEncounters(DUNGEON_DIFFICULTY_HEROIC);

    if (!hasEncounterData && preferredDifficulty != DUNGEON_DIFFICULTY_NORMAL)
        hasEncounterData = addEncounters(DUNGEON_DIFFICULTY_NORMAL);

    if (!hasEncounterData && preferredDifficulty != DUNGEON_DIFFICULTY_EPIC)
        hasEncounterData = addEncounters(DUNGEON_DIFFICULTY_EPIC);

    if (!hasEncounterData &&
        state->bossOrder.size() < MythicPlusConstants::Hud::MAX_TRACKED_BOSSES)
    {
        if (auto itr = _mapBossEntries.find(state->mapId); itr != _mapBossEntries.end())
        {
            for (uint32 entry : itr->second)
            {
                pushBoss(entry, nullptr);
                if (state->bossOrder.size() >= MythicPlusConstants::Hud::MAX_TRACKED_BOSSES)
                    break;
            }
        }
    }

    // Resolve once here. GetTotalBossesForDungeon walks up to three
    // DungeonEncounter lists and never changes for a given map, but it was
    // being called from the HUD snapshot, the result payload, the completion
    // check and the final-boss check - several times per second, per instance.
    state->totalBosses = !state->bossOrder.empty()
        ? static_cast<uint32>(state->bossOrder.size())
        : GetTotalBossesForDungeon(state->mapId);

    state->countsEncounterCredits = false;
    state->encountersCredited = 0;
    if (!state->bossOrder.empty())
        return;

    for (Difficulty difficulty : { preferredDifficulty, DUNGEON_DIFFICULTY_HEROIC, DUNGEON_DIFFICULTY_NORMAL })
    {
        DungeonEncounterList const* encounters = sObjectMgr->GetDungeonEncounterList(state->mapId, difficulty);
        if (!encounters || encounters->empty())
            continue;

        bool const allSpellCredits = std::all_of(encounters->begin(), encounters->end(),
            [](DungeonEncounter const* encounter)
            {
                return encounter && encounter->creditType == ENCOUNTER_CREDIT_CAST_SPELL;
            });
        if (allSpellCredits)
        {
            state->countsEncounterCredits = true;
            state->totalBosses = static_cast<uint32>(encounters->size());
        }
        break;
    }
}

void MythicPlusRunManager::InitializeHud(InstanceState* state, Map* map)
{
    if (!state || !map)
        return;

    if (!sConfigMgr->GetOption<bool>("MythicPlus.Hud.WorldStates", true))
        return;

    state->hudInitialized = true;
    state->hudWorldStates.clear();

    SetHudWorldState(state, map, MythicPlusConstants::Hud::ACTIVE, 0);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::KEYSTONE_LEVEL, state->keystoneLevel);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::DUNGEON_ID, state->mapId);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::BOSSES_TOTAL, state->totalBosses);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::BOSSES_KILLED, state->bossesKilled);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::DEATHS, state->deaths);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::WIPES, state->wipes);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::RESULT, 0);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::COUNTDOWN_REMAINING, sConfigMgr->GetOption<uint32>("MythicPlus.CountdownDuration", 10));
    SetHudWorldState(state, map, MythicPlusConstants::Hud::CHEST_TIER, 0);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::FORCES_CURRENT, 0);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::FORCES_REQUIRED, 0);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::TIMER_DURATION, state->hudTimerDuration);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::OWNER_GUID_LOW, state->ownerGuid.GetCounter());

    uint32 affixOne = !state->activeAffixes.empty() ? state->activeAffixes[0] : 0;
    uint32 affixTwo = state->activeAffixes.size() > 1 ? state->activeAffixes[1] : 0;
    SetHudWorldState(state, map, MythicPlusConstants::Hud::AFFIX_ONE, affixOne);
    SetHudWorldState(state, map, MythicPlusConstants::Hud::AFFIX_TWO, affixTwo);

    for (size_t i = 0; i < state->bossOrder.size() && i < MythicPlusConstants::Hud::MAX_TRACKED_BOSSES; ++i)
    {
        uint32 worldStateId = MythicPlusConstants::Hud::BOSS_ENTRY_BASE + static_cast<uint32>(i);
        SetHudWorldState(state, map, worldStateId, state->bossOrder[i]);
        SetHudWorldState(state, map, MythicPlusConstants::Hud::BOSS_KILLTIME_BASE + static_cast<uint32>(i), 0);
    }
}

void MythicPlusRunManager::SetHudWorldState(InstanceState* state, Map* map, uint32 worldStateId, uint32 value)
{
    if (!state || !map)
        return;

    if (!sConfigMgr->GetOption<bool>("MythicPlus.Hud.WorldStates", true))
        return;

    auto [itr, inserted] = state->hudWorldStates.try_emplace(worldStateId, value);
    if (!inserted && itr->second == value)
        return;

    itr->second = value;

    Map::PlayerList const& players = map->GetPlayers();
    for (auto const& ref : players)
    {
        if (Player* player = ref.GetSource())
            player->SendUpdateWorldState(worldStateId, value);
    }
}

void MythicPlusRunManager::SyncHudToPlayer(InstanceState* state, Player* player) const
{
    if (!state || !player)
        return;

    if (!sConfigMgr->GetOption<bool>("MythicPlus.Hud.WorldStates", true))
        return;

    for (auto const& pair : state->hudWorldStates)
        player->SendUpdateWorldState(pair.first, pair.second);
}

void MythicPlusRunManager::ProcessHudUpdates()
{
    // Resolve any missing personal-best times first, outside the run lock. The
    // snapshot builder below reads them from cache and must never block.
    WarmActiveBestRunDurations();

    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    bool hudEnabled = sConfigMgr->GetOption<bool>("MythicPlus.Hud.WorldStates", true);
    bool aioEnabled = sConfigMgr->GetOption<bool>("MythicPlus.Hud.Aio.Enabled", true);
    uint64 now = GameTime::GetGameTime().count();

    for (auto& [key, state] : _instanceStates)
    {
        if (state.keystoneLevel == 0)
            continue;

        if (!state.countdownActive && state.startedAt == 0)
            continue;

        Map* map = sMapMgr->FindMap(state.mapId, state.instanceId);
        if (!map)
            continue;

        // Par timer. Compared against the clock here every sweep, and right
        // after a death penalty pulls the end time in (ApplyDeathTimePenalty).
        CheckParTimerExpired(&state, map, now);
        ApplyDeferredJoustScaling(&state, map);

        if (!hudEnabled && !aioEnabled)
            continue;

        ProcessHudUpdatesInternal(&state, map);
    }
}

bool MythicPlusRunManager::CheckParTimerExpired(InstanceState* state, Map* map, uint64 now)
{
    // Previously timerEndsAt was written once and then only ever read for
    // display, so running out of time had no effect whatsoever.
    if (!state || !map || state->timerExpired || state->completed || state->failed ||
        !state->startedAt || !state->timerEndsAt || now < state->timerEndsAt)
    {
        return false;
    }

    state->timerExpired = true;
    AnnounceToInstance(map, GetUpgradeTuning().downgradeWhenOverTime
        ? "|cffff0000[Mythic+]|r Time is up! The dungeon can still be completed, "
          "but the keystone will lose a level."
        : "|cffff0000[Mythic+]|r Time is up! The dungeon can still be completed, "
          "but the keystone will not be upgraded.");
    LOG_INFO("mythic.run", "Par timer expired for instance {} (map {}, +{}, death penalty {}s)",
             state->instanceId, state->mapId, uint32(state->keystoneLevel), state->timePenaltyTotal);
    UpdateHud(state, map, true, "timer_expired");
    return true;
}

void MythicPlusRunManager::ApplyDeathTimePenalty(InstanceState* state, Map* map, Player* victim)
{
    if (!state || !map || !state->deathPenaltySeconds)
        return;

    // Only while the par timer is running: a death in the countdown has no
    // timer to shorten, and past par there is nothing left to take.
    if (!state->startedAt || !state->timerEndsAt || state->timerExpired)
        return;

    // Never before the start, so the HUD cannot be handed an end time in the
    // past of the run itself.
    uint64 const earliestEnd = state->startedAt;
    uint64 const penalty = state->deathPenaltySeconds;
    uint64 const newEnd = state->timerEndsAt > earliestEnd + penalty
        ? state->timerEndsAt - penalty
        : earliestEnd;
    uint32 const applied = static_cast<uint32>(state->timerEndsAt - newEnd);
    if (!applied)
        return;

    state->timerEndsAt = newEnd;
    state->timePenaltyTotal += applied;

    AnnounceToInstance(map, Acore::StringFormat(
        "|cffff8000[Mythic+]|r {} died: |cffff0000-{}s|r on the timer.",
        victim ? victim->GetName() : std::string("A player"), applied));

    // The caller pushes the HUD next (forced "death" update), which is how the
    // HUD learns the new end time: TIMER_REMAINING and the snapshot's
    // "remaining" are both computed from timerEndsAt.
    CheckParTimerExpired(state, map, static_cast<uint64>(GameTime::GetGameTime().count()));
}

void MythicPlusRunManager::ProcessHudUpdatesInternal(InstanceState* state, Map* map)
{
    if (!state || !map)
        return;

    UpdateHud(state, map, false, HUD_REASON_PERIODIC);
}

void MythicPlusRunManager::UpdateHud(InstanceState* state, Map* map, bool forceBroadcast, std::string_view reason)
{
    if (!state || !map)
        return;

    bool hudEnabled = sConfigMgr->GetOption<bool>("MythicPlus.Hud.WorldStates", true);
    if (hudEnabled)
    {
        uint64 now = GameTime::GetGameTime().count();
        uint32 interval = sConfigMgr->GetOption<uint32>("MythicPlus.Hud.UpdateInterval", DEFAULT_HUD_UPDATE_INTERVAL);
        if (forceBroadcast || interval == 0 || now >= state->lastHudBroadcast + interval)
        {
            state->lastHudBroadcast = now;

            uint32 timerRemaining = 0;
            uint32 timerElapsed = 0;
            if (state->startedAt && state->hudTimerDuration > 0)
            {
                timerElapsed = now >= state->startedAt ? static_cast<uint32>(now - state->startedAt) : 0;
                if (state->timerEndsAt > now)
                    timerRemaining = static_cast<uint32>(state->timerEndsAt - now);
            }

            SetHudWorldState(state, map, MythicPlusConstants::Hud::TIMER_ELAPSED, timerElapsed);
            SetHudWorldState(state, map, MythicPlusConstants::Hud::TIMER_REMAINING, timerRemaining);
        }
    }

    // Keep the spectator listing in step. MythicSpectatorManager::UpdateRunStatus
    // had no callers at all, so a registered run kept broadcasting its
    // start-of-run snapshot - every live run showed 0 bosses and 0 deaths for
    // its entire duration.
    {
        uint64 now = GameTime::GetGameTime().count();
        uint32 remaining = (state->timerEndsAt > now)
            ? static_cast<uint32>(state->timerEndsAt - now)
            : 0;

        sMythicSpectator.UpdateRunStatus(
            state->instanceId,
            remaining,
            static_cast<uint8>(std::min<uint32>(state->bossesKilled, 255)),
            static_cast<uint8>(std::min<uint32>(state->totalBosses, 255)),
            static_cast<uint8>(std::min<uint32>(state->deaths, 255)));
    }

    MaybeSendAioSnapshot(state, map, reason, forceBroadcast);
}

int32 MythicPlusRunManager::GetBossIndex(InstanceState const* state, uint32 bossEntry) const
{
    if (!state)
        return -1;

    auto itr = state->bossIndexLookup.find(bossEntry);
    if (itr == state->bossIndexLookup.end())
        return -1;

    return itr->second;
}

void MythicPlusRunManager::MarkBossKilled(InstanceState* state, Map* map, uint32 bossEntry)
{
    if (!state || !map)
        return;

    uint64 now = GameTime::GetGameTime().count();

    // A Violet Hold prisoner takes the next open prisoner slot, whichever two of the six the instance drew.
    if (state->mapId == MAP_VIOLET_HOLD && IsVioletHoldPrisoner(bossEntry))
    {
        bool tracked = false;
        uint32 openSlot = 0;
        for (uint32 slot : VIOLET_HOLD_PRISONER_SLOTS)
        {
            if (GetBossIndex(state, slot) < 0)
                continue;

            tracked = true;
            if (!openSlot && state->bossKillStamps.find(slot) == state->bossKillStamps.end())
                openSlot = slot;
        }

        if (tracked)
        {
            // Both prisoner slots are filled: a further prisoner kill must not take Cyanigosa's slot.
            if (!openSlot)
                return;

            bossEntry = openSlot;
        }
    }

    // Before the fallback below, which would hand the kill to whichever tracked boss is still open.
    uint32 const creditEntry = GetStandInCredit(state->mapId, bossEntry);
    if (creditEntry && GetBossIndex(state, creditEntry) >= 0)
        bossEntry = creditEntry;

    int32 idx = GetBossIndex(state, bossEntry);
    uint32 stampedEntry = bossEntry;

    if (idx < 0 && !state->bossOrder.empty())
    {
        for (size_t i = 0; i < state->bossOrder.size(); ++i)
        {
            uint32 trackedEntry = state->bossOrder[i];
            if (state->bossKillStamps.find(trackedEntry) !=
                state->bossKillStamps.end())
            {
                continue;
            }

            stampedEntry = trackedEntry;
            idx = static_cast<int32>(i);
            LOG_DEBUG("mythic.run",
                "Mapped boss entry {} to tracked encounter entry {} for map {}",
                bossEntry, trackedEntry, state->mapId);
            break;
        }
    }

    state->bossKillStamps[stampedEntry] = now;

    if (idx < 0)
        return;

    uint32 killAt = (state->startedAt && now >= state->startedAt) ? static_cast<uint32>(now - state->startedAt) : 0;
    SetHudWorldState(state, map, MythicPlusConstants::Hud::BOSS_KILLTIME_BASE + static_cast<uint32>(idx), killAt);
}

void MythicPlusRunManager::MaybeSendAioSnapshot(InstanceState* state, Map* map, std::string_view reason, bool forceBroadcast)
{
    if (!state || !map)
        return;

    uint32 intervalMs = sConfigMgr->GetOption<uint32>("MythicPlus.Hud.Aio.IntervalMS", 1500u);
    uint64 nowMs = GameTime::GetGameTimeMS().count();
    if (!forceBroadcast && intervalMs > 0 && nowMs < state->lastAioBroadcast + intervalMs)
        return;

    state->lastAioBroadcast = nowMs;

    uint64 now = GameTime::GetGameTime().count();
    uint32 remaining = (state->timerEndsAt > now) ? static_cast<uint32>(state->timerEndsAt - now) : 0;
    uint32 elapsed = (state->startedAt && now >= state->startedAt) ? static_cast<uint32>(now - state->startedAt) : 0;
    uint32 countdown = 0;
    if (state->countdownActive)
    {
        uint32 countdownDuration = sConfigMgr->GetOption<uint32>("MythicPlus.CountdownDuration", 10);
        countdown = GetCountdownRemainingSeconds(
            state->countdownStarted, countdownDuration,
            GameTime::GetGameTimeMS().count());
    }

    uint32 totalBosses = state->totalBosses;
    uint32 bestTime = GetBestRunDuration(state->mapId, state->keystoneLevel);
    std::string mapName = GetMapDisplayName(state->mapId);
    bool inProgress = !state->completed && !state->failed && (state->countdownActive || state->startedAt > 0);
    int32 keyChange = 0;
    if (state->keystoneUpgraded)
    {
        keyChange = static_cast<int32>(state->upgradeLevel) -
            static_cast<int32>(state->keystoneLevel);
    }

    std::ostringstream payload;
    payload << '{';
    payload << "\"op\":\"hud\",";
    payload << "\"run\":" << state->instanceKey << ',';
    payload << "\"map\":" << state->mapId << ',';
    payload << "\"mapName\":\"" << EscapeJson(mapName) << "\",";
    payload << "\"instance\":" << state->instanceId << ',';
    payload << "\"keystone\":" << uint32(state->keystoneLevel) << ',';
    payload << "\"keyLevel\":" << uint32(state->keystoneLevel) << ',';
    payload << "\"owner\":" << state->ownerGuid.GetCounter() << ',';
    payload << "\"inProgress\":" << (inProgress ? 1 : 0) << ',';
    payload << "\"started\":" << state->startedAt << ',';
    payload << "\"duration\":" << state->hudTimerDuration << ',';
    payload << "\"remaining\":" << remaining << ',';
    payload << "\"elapsed\":" << elapsed << ',';
    payload << "\"countdown\":" << countdown << ',';
    payload << "\"deaths\":" << uint32(state->deaths) << ',';
    payload << "\"wipes\":" << uint32(state->wipes) << ',';
    payload << "\"resets\":" << uint32(state->wipes) << ',';
    payload << "\"enemiesKilled\":" << state->npcsKilled << ',';
    payload << "\"bossesKilled\":" << state->bossesKilled << ',';
    payload << "\"bossesTotal\":" << totalBosses << ',';
    payload << "\"completed\":" << (state->completed ? 1 : 0) << ',';
    payload << "\"failed\":" << (state->failed ? 1 : 0) << ',';
    payload << "\"tokensAwarded\":" << state->tokensAwarded << ',';
    payload << "\"upgradeLevel\":" << uint32(state->upgradeLevel) << ',';
    payload << "\"keystoneUpgraded\":" <<
        (state->keystoneUpgraded ? 1 : 0) << ',';
    payload << "\"keyChange\":" << keyChange << ',';
    payload << "\"reason\":\"" << EscapeJson(reason) << "\",";
    payload << "\"bestTime\":" << bestTime << ',';
    // Seconds the death penalty took off the par: "remaining" already counts
    // it, "duration" stays the full par, so the effective limit is the difference.
    payload << "\"timePenalty\":" << state->timePenaltyTotal << ',';
    payload << "\"upgradeSteps\":" << uint32(state->upgradeSteps) << ',';
    // Absent unless forces gate this run: the addon hides the counter when the
    // field is missing (old server, forces off, exempt bot run).
    if (state->forcesGateCompletion)
    {
        payload << "\"forces\":" << state->forcesKilled << ',';
        payload << "\"forcesRequired\":" << state->forcesRequired << ',';
        payload << "\"forcesTotal\":" << state->forcesTotal << ',';
    }

    payload << "\"affixes\":[";
    for (size_t i = 0; i < state->activeAffixes.size(); ++i)
    {
        if (i > 0)
            payload << ',';
        payload << '{';
        payload << "\"id\":" << state->activeAffixes[i] << ',';
        payload << "\"name\":\"" << EscapeJson(GetAffixName(state->activeAffixes[i])) << "\"";
        payload << '}';
    }
    payload << "],";

    payload << "\"bosses\":[";
    for (size_t i = 0; i < state->bossOrder.size(); ++i)
    {
        if (i > 0)
            payload << ',';
        uint32 entry = state->bossOrder[i];
        payload << '{';
        payload << "\"entry\":" << entry << ',';
        // Name is what the HUD checklist renders; bossNames is built parallel to
        // bossOrder in BuildBossTracking, but guard the index in case a future
        // path pushes into one without the other.
        payload << "\"name\":\"" << EscapeJson(i < state->bossNames.size() ? state->bossNames[i] : std::string()) << "\",";
        bool killed = state->bossKillStamps.find(entry) != state->bossKillStamps.end();
        payload << "\"killed\":" << (killed ? 1 : 0);
        if (killed && state->startedAt)
        {
            uint64 killedAt = state->bossKillStamps[entry];
            uint32 killSeconds = killedAt > state->startedAt ? static_cast<uint32>(killedAt - state->startedAt) : 0;
            payload << ",\"at\":" << killSeconds;
        }
        payload << '}';
    }
    payload << "],";

    payload << "\"participants\":[";
    bool first = true;
    for (ObjectGuid::LowType guid : state->participants)
    {
        if (!first)
            payload << ',';
        payload << guid;
        first = false;
    }
    payload << ']';

    payload << '}';

    std::string data = payload.str();
    PersistHudSnapshot(state, data, forceBroadcast);
}

// Also lock-free, for the same reason as IsRecognizedBoss: it reads only
// sObjectMgr's encounter lists and the startup-populated _mapBossEntries.
uint32 MythicPlusRunManager::GetTotalBossesForDungeon(uint32 mapId) const
{
    auto getEncounterCount = [&](Difficulty difficulty) -> uint32
    {
        DungeonEncounterList const* encounters =
            sObjectMgr->GetDungeonEncounterList(mapId, difficulty);
        if (!encounters || encounters->empty())
            return 0;

        uint32 count = 0;
        for (DungeonEncounter const* encounter : *encounters)
        {
            if (!encounter ||
                encounter->creditType != ENCOUNTER_CREDIT_KILL_CREATURE ||
                !encounter->creditEntry)
            {
                continue;
            }

            ++count;
        }

        return count;
    };

    uint32 encounterCount = getEncounterCount(DUNGEON_DIFFICULTY_HEROIC);
    if (encounterCount > 0)
        return encounterCount;

    encounterCount = getEncounterCount(DUNGEON_DIFFICULTY_NORMAL);
    if (encounterCount > 0)
        return encounterCount;

    encounterCount = getEncounterCount(DUNGEON_DIFFICULTY_EPIC);
    if (encounterCount > 0)
        return encounterCount;

    auto cached = _mapBossEntries.find(mapId);
    if (cached != _mapBossEntries.end() && !cached->second.empty())
        return cached->second.size();

    // Fallback to hardcoded values if no DBC data
    switch (mapId)
    {
        case 33:   return 5;  // Shadowfang Keep
        case 34:   return 4;  // The Stockade
        case 36:   return 6;  // Deadmines
        case 43:   return 5;  // Wailing Caverns
        case 47:   return 6;  // Razorfen Kraul
        case 48:   return 6;  // Blackfathom Deeps
        case 189:  return 4;  // Scarlet Monastery
        case 209:  return 5;  // Zul'Farrak
        case 249:  return 8;  // Onyxia's Lair
        case 269:  return 4;  // The Black Morass
        case 389:  return 8;  // Ragefire Chasm
        case 429:  return 7;  // Dire Maul
        case 533:  return 15; // Naxxramas
        case 534:  return 9;  // The Battle for Mount Hyjal
        case 542:  return 4;  // Blood Furnace
        case 543:  return 6;  // Hellfire Ramparts
        case 545:  return 3;  // The Steamvault
        case 546:  return 3;  // The Underbog
        case 547:  return 3;  // The Slave Pens
        case 548:  return 4;  // Serpentshrine Cavern (Coilfang Reservoir)
        case 550:  return 4;  // The Eye (Tempest Keep)
        case 552:  return 5;  // The Arcatraz
        case 553:  return 4;  // The Botanica
        case 554:  return 5;  // The Mechanar
        case 555:  return 4;  // Shadow Labyrinth
        case 556:  return 3;  // Sethekk Halls
        case 557:  return 3;  // Mana-Tombs
        case 558:  return 4;  // Auchenai Crypts
        case 560:  return 3;  // Old Hillsbrad Foothills
        case 568:  return 4;  // Zul'Aman
        case 574:  return 5;  // Utgarde Keep
        case 575:  return 4;  // Utgarde Pinnacle
        case 576:  return 4;  // The Nexus
        case 578:  return 5;  // The Oculus
        case 595:  return 4;  // The Culling of Stratholme
        case 599:  return 4;  // Halls of Stone
        case 600:  return 3;  // Drak'Tharon Keep
        case 601:  return 4;  // Azjol-Nerub
        case 602:  return 3;  // Halls of Lightning
        case 603:  return 5;  // Ulduar
        case 604:  return 4;  // Gundrak
        case 608:  return 4;  // Violet Hold
        case 615:  return 5;  // The Obsidian Sanctum
        case 616:  return 2;  // The Eye of Eternity
        case 619:  return 4;  // Ahn'kahet: The Old Kingdom
        case 624:  return 3;  // Vault of Archavon
        case 631:  return 12; // Icecrown Citadel
        case 632:  return 4;  // The Forge of Souls
        case 649:  return 5;  // Trial of the Crusader
        case 650:  return 3;  // Trial of the Champion
        case 658:  return 3;  // Pit of Saron
        case 668:  return 4;  // Halls of Reflection
        case 724:  return 4;  // The Ruby Sanctum
        default:   return 4;  // Default fallback
    }
}

bool MythicPlusRunManager::IsFinalBossEncounter(InstanceState const* state, Creature const* creature) const
{
    if (!state || !creature)
        return false;

    if (IsFinalBoss(state->mapId, creature->GetEntry()))
        return true;

    if (!IsBossCreature(creature))
        return false;

    uint32 totalBosses = state->totalBosses;
    if (totalBosses == 0)
        return false;

    return state->bossesKilled >= totalBosses;
}

bool MythicPlusRunManager::AreCompletionObjectivesMet(InstanceState const* state) const
{
    return AreBossObjectivesMet(state) && AreEnemyForcesMet(state);
}

bool MythicPlusRunManager::AreEnemyForcesMet(InstanceState const* state) const
{
    if (!state)
        return false;

    return !state->forcesGateCompletion || state->forcesKilled >= state->forcesRequired;
}

// The filter for "enemy forces": hostile trash the group is meant to fight.
// No alive check here - CreditEnemyForces runs it on a corpse; the roster
// builder adds IsAlive() itself.
bool MythicPlusRunManager::IsEnemyForcesCandidate(Creature const* creature) const
{
    if (!creature)
        return false;

    // Placed in the world DB. Summons (affix adds, boss adds, totems, pets)
    // carry no spawn id; checking IsSummon as well keeps that true even if a
    // script ever hands one a spawn id.
    if (!creature->GetSpawnId() || creature->IsSummon() || creature->IsPet() ||
        creature->IsTotem() || creature->IsGuardian() || creature->IsControlledByPlayer())
    {
        return false;
    }

    // Critters, triggers/stalkers, civilians and creatures that cannot fight
    // or cannot be targeted would inflate the count with things nobody kills.
    if (creature->IsCritter() || creature->IsTrigger() || creature->IsCivilian() ||
        creature->HasFlagsExtra(CREATURE_FLAG_EXTRA_CANNOT_ENTER_COMBAT) ||
        creature->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
    {
        return false;
    }

    if (IsExemptFromForces(creature->GetMapId(), creature->GetEntry()))
        return false;

    // Same hostility test the kill statistic and the keystone scaling use.
    if (!creature->IsHostileToPlayers())
        return false;

    return !IsBossCreature(creature);
}

void MythicPlusRunManager::BuildEnemyForcesRoster(InstanceState* state, Map* map)
{
    if (!state || !map)
        return;

    state->forcesGateCompletion = false;
    state->forcesTotal = 0;
    state->forcesRequired = 0;
    state->forcesKilled = 0;
    state->forcesRoster.clear();
    state->forcesCounted.clear();
    state->forcesAnnouncedSteps = 0;
    state->forcesMissingAnnounced = false;

    if (!sConfigMgr->GetOption<bool>("MythicPlus.Forces.Enable", true))
        return;

    // mod-dungeon-clear drives bot-only runs and may route past trash packs,
    // so those runs only need forces when the realm asks for it. A group made
    // only of bots counts as one even without the botRun flag (it is set just
    // after activation returns, so a zero-length countdown could beat it here).
    bool const botOnly = state->botRun ||
        (!state->participants.empty() && state->bots.size() >= state->participants.size());
    if (botOnly && !sConfigMgr->GetOption<bool>("MythicPlus.Forces.RequiredForBotRuns", false))
        return;

    float const share = std::clamp(sConfigMgr->GetOption<float>(
        "MythicPlus.Forces.ClearShare", DEFAULT_FORCES_CLEAR_SHARE), 0.0f, 1.0f);
    if (share <= 0.0f)
        return;

    // The store is a multimap and can briefly hold two objects for one spawn
    // id around a respawn; the set counts each spawn once.
    for (auto const& [spawnId, creature] : map->GetCreatureBySpawnIdStore())
    {
        (void)spawnId;
        if (!creature || creature->GetMap() != map || !creature->IsInWorld() || !creature->IsAlive())
            continue;

        if (IsEnemyForcesCandidate(creature))
            state->forcesRoster.insert(creature->GetSpawnId());
    }

    state->forcesTotal = static_cast<uint32>(state->forcesRoster.size());
    if (!state->forcesTotal)
    {
        LOG_INFO("mythic.run", "Enemy forces: no hostile trash in instance {} (map {}); bosses alone complete the run",
                 state->instanceId, state->mapId);
        return;
    }

    uint32 const required = static_cast<uint32>(std::ceil(
        static_cast<double>(state->forcesTotal) * share - FORCES_SHARE_EPSILON));
    state->forcesRequired = std::clamp<uint32>(required, 1, state->forcesTotal);
    state->forcesGateCompletion = true;

    LOG_INFO("mythic.run", "Enemy forces for instance {} (map {}, +{}): {} of {} hostile trash required ({:.0f}%)",
             state->instanceId, state->mapId, uint32(state->keystoneLevel),
             state->forcesRequired, state->forcesTotal, share * PERCENT);
}

// Credits one trash kill. A spawn id counts once for the whole run (a
// respawned copy is not new forces), and only if it was on the start roster or
// passes the same filter now - so a DB spawn that appeared after the start
// counts, a summon never does.
bool MythicPlusRunManager::CreditEnemyForces(InstanceState* state, Creature const* creature)
{
    if (!state || !creature || !state->forcesGateCompletion || !state->startedAt)
        return false;

    ObjectGuid::LowType const spawnId = creature->GetSpawnId();
    if (!spawnId || creature->IsSummon() || state->forcesCounted.count(spawnId))
        return false;

    bool const onRoster = state->forcesRoster.erase(spawnId) > 0;
    if (!onRoster && !IsEnemyForcesCandidate(creature))
        return false;

    state->forcesCounted.insert(spawnId);
    ++state->forcesKilled;
    return true;
}

void MythicPlusRunManager::AnnounceEnemyForcesProgress(InstanceState* state, Map* map)
{
    if (!state || !map || !state->forcesGateCompletion || !state->forcesRequired)
        return;

    uint32 const pct = state->forcesKilled >= state->forcesRequired
        ? PERCENT
        : state->forcesKilled * PERCENT / state->forcesRequired;
    uint8 const steps = static_cast<uint8>(pct / FORCES_ANNOUNCE_STEP_PCT);
    if (steps <= state->forcesAnnouncedSteps)
        return;

    state->forcesAnnouncedSteps = steps;
    AnnounceToInstance(map, Acore::StringFormat(
        "|cffff8000[Mythic+]|r Enemy forces: |cff00ff00{}%|r ({}/{})",
        steps * FORCES_ANNOUNCE_STEP_PCT, state->forcesKilled, state->forcesRequired));
}

void MythicPlusRunManager::AnnounceMissingEnemyForces(InstanceState* state, Map* map)
{
    if (!state || !map || state->forcesMissingAnnounced || !state->forcesGateCompletion)
        return;

    if (state->forcesKilled >= state->forcesRequired)
        return;

    state->forcesMissingAnnounced = true;
    uint32 const missing = state->forcesRequired - state->forcesKilled;
    // Rounded up, so "0% missing" is never shown while an enemy is still needed.
    uint32 const missingPct = (missing * PERCENT + state->forcesRequired - 1) / state->forcesRequired;
    AnnounceToInstance(map, Acore::StringFormat(
        "|cffffa500[Mythic+]|r All bosses defeated - {}% of the enemy forces still needed ({} more {}).",
        missingPct, missing, missing == 1 ? "enemy" : "enemies"));
}

// Loads each non-bot participant's best successful time on this map and key
// level, one async prepared query each (at most a group's worth). The results
// land on the world thread through DCAddon::EnqueueQueryCallback and are matched
// back to this run by instance key + start time, so a late answer for a run
// that already ended (or a recycled instance) is dropped. Nothing waits on them:
// a participant whose answer has not arrived by the payout simply gets no
// personal best bonus. Bots are skipped, as for the history achievements.
void MythicPlusRunManager::WarmPersonalBests(InstanceState* state)
{
    if (!state || !state->startedAt || !state->keystoneLevel)
        return;

    state->personalBestSeconds.clear();
    if (!sConfigMgr->GetOption<uint32>("MythicPlus.PersonalBestBonusPct", DEFAULT_PERSONAL_BEST_BONUS_PCT))
        return;

    uint64 const instanceKey = state->instanceKey;
    uint64 const startedAt = state->startedAt;

    for (ObjectGuid::LowType const guidLow : state->participants)
    {
        if (state->bots.count(guidLow))
            continue;

        CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_MPLUS_PERSONAL_BEST);
        stmt->SetData(0, guidLow);
        stmt->SetData(1, state->mapId);
        stmt->SetData(2, static_cast<uint32>(state->keystoneLevel));

        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(stmt)
            .WithPreparedCallback([this, instanceKey, startedAt, guidLow](PreparedQueryResult result)
        {
            if (!result)
                return;

            Field const* fields = result->Fetch();
            if (fields[0].IsNull())
                return;

            uint32 const best = fields[0].Get<uint32>();
            if (!best)
                return;

            std::lock_guard<std::recursive_mutex> guard(_stateMutex);
            auto itr = _instanceStates.find(instanceKey);
            if (itr == _instanceStates.end() || itr->second.startedAt != startedAt ||
                itr->second.completed || itr->second.failed)
            {
                return;
            }

            itr->second.personalBestSeconds[guidLow] = best;
        }));
    }
}

bool MythicPlusRunManager::AreBossObjectivesMet(InstanceState const* state) const
{
    if (!state)
        return false;

    if (state->countsEncounterCredits)
        return state->encountersCredited >= state->totalBosses;

    if (!state->bossOrder.empty())
    {
        uint32 trackedKilled = 0;
        for (uint32 bossEntry : state->bossOrder)
        {
            if (state->bossKillStamps.find(bossEntry) !=
                state->bossKillStamps.end())
                ++trackedKilled;
        }

        if (trackedKilled >= state->bossOrder.size())
            return true;

        uint32 totalBosses = state->totalBosses;
        if (totalBosses > 0 && state->bossesKilled >= totalBosses)
            return true;

        return false;
    }

    uint32 totalBosses = state->totalBosses;
    if (totalBosses == 0)
        return false;

    return state->bossesKilled >= totalBosses;
}

MythicPlusRunManager::InstanceState const* MythicPlusRunManager::GetRunState(Map* map) const
{
    // NOTE: returns a pointer into _instanceStates. Callers read it on the same
    // map thread that owns the instance, within the current call, so it cannot
    // be erased underneath them - but it must not be cached across ticks.
    std::lock_guard<std::recursive_mutex> guard(_stateMutex);
    return GetState(map);
}

bool MythicPlusRunManager::StartBotRun(Player* activator, uint8 keystoneLevel, std::string& outError)
{
    outError.clear();

    if (!activator || !activator->IsInWorld())
    {
        outError = "The activating bot is not in the world.";
        return false;
    }

    if (!activator->GetSession() || !activator->GetSession()->IsBot())
    {
        outError = "Bot runs must be activated by a bot.";
        return false;
    }

    Map* map = activator->GetMap();
    if (!map || !map->IsDungeon())
    {
        outError = "The activating bot is not inside a dungeon.";
        return false;
    }

    // TryActivateKeystone only uses the Font of Power to identify the instance,
    // so any loaded copy on this map will do.
    GameObject* font = nullptr;
    for (auto const& [spawnId, gameObject] : map->GetGameObjectBySpawnIdStore())
    {
        (void)spawnId;
        if (gameObject && gameObject->GetEntry() == MythicPlusConstants::GO_FONT_OF_POWER)
        {
            font = gameObject;
            break;
        }
    }

    if (!font)
    {
        outError = "No Font of Power is loaded in this instance.";
        return false;
    }

    // Validate first: TryActivateKeystone reports its failures only to the
    // activator's client, and a bot has none.
    KeystoneDescriptor descriptor;
    if (!CanActivateKeystone(activator, font, descriptor, outError, keystoneLevel))
        return false;

    if (!TryActivateKeystone(activator, font, keystoneLevel))
    {
        outError = "Keystone activation failed; see the mythic.run log.";
        return false;
    }

    std::lock_guard<std::recursive_mutex> guard(_stateMutex);
    if (InstanceState* state = GetState(map))
        state->botRun = true;

    LOG_INFO("mythic.run", "Bot run activated by {} on map {} instance {} at +{}",
        activator->GetName(), map->GetId(), map->GetInstanceId(), uint32(keystoneLevel));
    return true;
}

bool MythicPlusRunManager::AbortRun(Map* map, std::string_view reason)
{
    if (!map)
        return false;

    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    InstanceState* state = GetState(map);
    if (!state || state->keystoneLevel == 0 || state->completed || state->failed)
        return false;

    // Same outcome as a group cancel vote. HandleFailState erases the state.
    HandleFailState(state, reason, true);
    ResetDungeonForRunStart(map);
    return true;
}

uint8 MythicPlusRunManager::GetRunPhase(Map* map) const
{
    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    InstanceState const* state = GetState(map);
    if (!state || state->keystoneLevel == 0 || state->completed || state->failed)
        return 0;

    return (state->countdownActive || !state->startedAt) ? 1 : 2;
}

void MythicPlusRunManager::GetRemainingBossEntries(Map* map, std::vector<uint32>& out) const
{
    out.clear();

    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    InstanceState const* state = GetState(map);
    if (!state)
        return;

    for (uint32 entry : state->bossOrder)
        if (state->bossKillStamps.find(entry) == state->bossKillStamps.end())
            out.push_back(entry);
}

namespace DCMythicPlusBots
{
    bool StartBotRun(Player* activator, uint8 keystoneLevel, std::string& outError)
    {
        return sMythicRuns->StartBotRun(activator, keystoneLevel, outError);
    }

    bool AbortRun(Map* map, std::string const& reason)
    {
        return sMythicRuns->AbortRun(map, reason);
    }

    uint8 GetRunPhase(Map* map)
    {
        return sMythicRuns->GetRunPhase(map);
    }

    void GetRemainingBossEntries(Map* map, std::vector<uint32>& out)
    {
        sMythicRuns->GetRemainingBossEntries(map, out);
    }

    // The week a vault claim targets: last week, the grace window
    // GreatVaultMgr::ClaimVaultItemReward uses. 0 when there is none.
    static uint32 GetVaultClaimWeekStart()
    {
        return DarkChaos::Seasons::GetPreviousVaultWeekStart(sMythicRuns->GetWeekStartTimestamp());
    }

    void GetBotVaultCandidates(std::vector<uint32>& outGuids)
    {
        outGuids.clear();

        uint32 const weekStart = GetVaultClaimWeekStart();
        if (!weekStart)
            return;

        // The claim week is matched by week_start alone (as in
        // GreatVaultMgr::ClaimVaultItemReward), so the week before a season
        // change still finds its runs and its claim state.
        QueryResult result = CharacterDatabase.Query(
            "SELECT DISTINCT r.character_guid FROM dc_mplus_runs r "
            "LEFT JOIN (SELECT character_guid, MAX(reward_claimed) AS claimed FROM dc_weekly_vault "
            "WHERE {} GROUP BY character_guid) v ON v.character_guid = r.character_guid "
            "WHERE r.is_bot = 1 AND r.success = 1 "
            "AND r.completed_at >= FROM_UNIXTIME({}) AND r.completed_at < FROM_UNIXTIME({}) "
            "AND (v.claimed IS NULL OR v.claimed = 0)",
            DarkChaos::GreatVault::ClaimWeekSql(weekStart), weekStart,
            DarkChaos::Seasons::GetNextVaultWeekStart(weekStart));

        if (!result)
            return;

        do
        {
            outGuids.push_back((*result)[0].Get<uint32>());
        } while (result->NextRow());
    }

    void GetBotVaultChoices(Player* bot, std::vector<std::pair<uint8, uint32>>& out)
    {
        out.clear();
        if (!bot)
            return;

        uint32 const weekStart = GetVaultClaimWeekStart();
        if (!weekStart)
            return;

        ObjectGuid::LowType const guidLow = bot->GetGUID().GetCounter();
        uint32 const seasonId = sMythicRuns->GetCurrentSeasonId();

        // Adds only the slots not rolled yet, so a repeat call is cheap and
        // never rerolls what the pool already offers.
        sGreatVault->GenerateVaultRewardPool(guidLow, seasonId, weekStart);

        for (auto const& [slot, itemId, itemLevel] : sGreatVault->GetVaultRewardPool(guidLow, seasonId, weekStart))
        {
            (void)itemLevel;
            if (itemId)
                out.emplace_back(slot, itemId);
        }
    }

    bool ClaimBotVaultReward(Player* bot, uint8 slot, uint32 itemId)
    {
        return sGreatVault->ClaimVaultItemReward(bot, slot, itemId);
    }
}

bool MythicPlusRunManager::IsMythicPlusActive(Map* map) const
{
    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    InstanceState const* state = GetState(map);
    if (!state)
        return false;

    return state->keystoneLevel > 0 && !state->completed && !state->failed;
}

bool MythicPlusRunManager::IsMythicPlusDungeon(uint32 mapId) const
{
    DungeonProfile* profile = sMythicScaling->GetDungeonProfile(mapId);
    if (!profile || !profile->mythicEnabled)
        return false;

    if (!sConfigMgr->GetOption<bool>("MythicPlus.FeaturedOnly", true))
        return true;

    return IsDungeonFeaturedThisSeason(mapId, GetCurrentSeasonId());
}

bool MythicPlusRunManager::ShouldSuppressLoot(Creature* creature) const
{
    if (!creature || !creature->GetMap())
        return false;

    bool rewardsAtRunEndOnly =
        sConfigMgr->GetOption<bool>("MythicPlus.RewardsAtRunEndOnly", true);
    if (!rewardsAtRunEndOnly &&
        !sConfigMgr->GetOption<bool>("MythicPlus.SuppressTrashLoot", true))
        return false;

    Map* map = creature->GetMap();
    if (!map->IsDungeon())
        return false;

    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    InstanceState const* state = GetState(map);
    if (!state || state->keystoneLevel == 0)
        return false;

    if (state->completed || state->failed)
        return false;
    // While the run is active, suppress kill-time loot. Rewards are delivered at run end.
    return true;
}

bool MythicPlusRunManager::ShouldSuppressReputation(Player* player) const
{
    if (!player)
        return false;

    if (!sConfigMgr->GetOption<bool>("MythicPlus.SuppressTrashLoot", true))
        return false;

    Map* map = player->GetMap();
    if (!map || !map->IsDungeon())
        return false;

    std::lock_guard<std::recursive_mutex> guard(_stateMutex);

    InstanceState const* state = GetState(map);
    if (!state || state->keystoneLevel == 0)
        return false;

    if (state->completed || state->failed)
        return false;

    return true;
}

void MythicPlusRunManager::SimulateRun(Player* player, uint8 level, bool success)
{
    if (!player)
        return;

    // Writes the same dc_mplus_runs row a real completion writes, so the
    // simulated run shows up in vault progress. It used to call the (unused)
    // UpdateWeeklyVault, which wrote a table the vault no longer reads from.
    CharacterDatabase.Execute(
        "INSERT INTO dc_mplus_runs (character_guid, season_id, map_id, keystone_level, score, deaths, wipes, completion_time, success, group_members, completed_at) "
        "VALUES ({}, {}, {}, {}, {}, 0, 0, {}, {}, '[]', FROM_UNIXTIME({}))",
        player->GetGUID().GetCounter(), GetCurrentSeasonId(), 0, level,
        success ? uint32(level) * 60 : 0, 1800, success ? 1 : 0,
        GameTime::GetGameTime().count());

    LOG_INFO("mythic.debug", "Simulated Mythic+ run for player {} (Level {}, Success {})",
             player->GetName(), level, success);
}
