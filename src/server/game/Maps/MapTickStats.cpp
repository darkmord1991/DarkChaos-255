/*
 * Dark Chaos - per-map tick summary (DC.Perf.MapSummary.*)
 */

#include "MapTickStats.h"
#include "Config.h"
#include "Creature.h"
#include "CreatureGroups.h"
#include "GameObject.h"
#include "Log.h"
#include "MotionMaster.h"
#include "MovementGenerator.h"
#include "Player.h"
#include "StringFormat.h"
#include "WorldSession.h"
#include "dc_thread_utils.h"
#include <algorithm>
#include <cmath>
#include <string>
#include <tuple>
#include <vector>

namespace
{
    struct SummaryConfig
    {
        uint32 IntervalSec;
        uint32 MinTickMs;
        uint32 Zones;
        bool Paths;
        bool Terrain;
        bool Objects;
    };

    SummaryConfig const& GetSummaryConfig()
    {
        static SummaryConfig const config
        {
            sConfigMgr->GetOption<uint32>("DC.Perf.MapSummary.IntervalSec", 0),
            sConfigMgr->GetOption<uint32>("DC.Perf.MapSummary.MinTickMs", 5),
            sConfigMgr->GetOption<uint32>("DC.Perf.MapSummary.Zones", 5),
            sConfigMgr->GetOption<bool>("DC.Perf.MapSummary.Paths", false),
            sConfigMgr->GetOption<bool>("DC.Perf.MapSummary.Terrain", false),
            sConfigMgr->GetOption<bool>("DC.Perf.MapSummary.Objects", false)
        };
        return config;
    }

    char const* const ObjectReasonNames[DarkChaos::MapTickStats::OBJ_REASON_COUNT] =
    {
        "player-owned", "seen", "active", "combat", "summon", "waypoint", "evade", "formation", "unseen", "go-seen",
        "go-transport", "go-unseen", "dynamic", "unseen-wait"
    };

    bool IsSeenReason(uint8 reason)
    {
        return reason == DarkChaos::MapTickStats::OBJ_PLAYER_OWNED || reason == DarkChaos::MapTickStats::OBJ_SEEN ||
            reason == DarkChaos::MapTickStats::OBJ_GO_SEEN;
    }

    // The object kind in the high half (0 creature, 1 game object, 2 dynamic object, 3 other) and the entry in the
    // low half; a dynamic object's entry is its spell.
    uint64 ObjectKey(WorldObject const* object)
    {
        uint64 kind = 3;
        if (object->IsCreature())
            kind = 0;
        else if (object->IsGameObject())
            kind = 1;
        else if (object->IsDynamicObject())
            kind = 2;

        return (kind << 32) | object->GetEntry();
    }

    std::string ObjectKeyName(uint64 key)
    {
        static char const* const prefixes[4] = { "creature ", "go ", "dynamic ", "other " };
        return Acore::StringFormat("{}{}", prefixes[(key >> 32) & 3], uint32(key & 0xFFFFFFFF));
    }

    // Why the object is in the update list, in the order of Creature::IsUpdateNeeded after the two "seen" reasons.
    // Reads only.
    uint8 ClassifyUpdatedObject(WorldObject const* object)
    {
        bool const seen = !object->GetObjectVisibilityContainer().GetVisiblePlayersMap().empty();

        if (Creature const* creature = object->ToCreature())
        {
            if (creature->GetCharmerOrOwnerGUID().IsPlayer())
                return DarkChaos::MapTickStats::OBJ_PLAYER_OWNED;
            if (seen)
                return DarkChaos::MapTickStats::OBJ_SEEN;
            if (creature->isActiveObject())
                return DarkChaos::MapTickStats::OBJ_ACTIVE;
            if (creature->IsInCombat())
                return DarkChaos::MapTickStats::OBJ_COMBAT;
            if (creature->IsSummon())
                return DarkChaos::MapTickStats::OBJ_SUMMON;

            MotionMaster const* motionMaster = creature->GetMotionMaster();
            if (motionMaster && motionMaster->HasMovementGeneratorType(WAYPOINT_MOTION_TYPE))
                return DarkChaos::MapTickStats::OBJ_WAYPOINT;
            if (creature->HasUnitState(UNIT_STATE_EVADE))
                return DarkChaos::MapTickStats::OBJ_EVADE;

            CreatureGroup const* formation = creature->GetFormation();
            if (formation && formation->GetLeader() != creature)
                return DarkChaos::MapTickStats::OBJ_FORMATION;

            return DarkChaos::MapTickStats::OBJ_UNSEEN;
        }

        if (GameObject const* gameObject = object->ToGameObject())
        {
            if (seen)
                return DarkChaos::MapTickStats::OBJ_GO_SEEN;
            return gameObject->IsTransport() ? DarkChaos::MapTickStats::OBJ_GO_TRANSPORT
                : DarkChaos::MapTickStats::OBJ_GO_UNSEEN;
        }

        return DarkChaos::MapTickStats::OBJ_DYNAMIC;
    }

    // The map whose Update runs on this thread, set for the length of its tick while the path line is on.
    thread_local DarkChaos::MapTickStats* CurrentPathStats = nullptr;

    // The innermost active PathCallSite on this thread (points at its name), or null.
    thread_local std::string const* CurrentPathSite = nullptr;

    // The same for the terrain line: its map, the interned id of the innermost call site (0 = none), whose update
    // runs (PathSource) and what it is doing (TerrainActivity, innermost and the one it was entered from).
    thread_local DarkChaos::MapTickStats* CurrentTerrainStats = nullptr;
    thread_local uint32 CurrentSiteId = 0;
    thread_local uint8 CurrentTerrainOwner = DarkChaos::MapTickStats::PATH_OTHER;
    thread_local uint8 CurrentTerrainOuter = DarkChaos::MapTickStats::ACT_NONE;
    thread_local uint8 CurrentTerrainInner = DarkChaos::MapTickStats::ACT_NONE;

    char const* const TerrainQueryNames[DarkChaos::MapTickStats::TERRAIN_QUERY_COUNT] =
    {
        "los", "height", "area", "hitpos", "go-los", "go-height", "go-area", "go-hitpos"
    };

    char const* const TerrainActivityNames[DarkChaos::MapTickStats::TERRAIN_ACTIVITY_COUNT] =
    {
        "none", "session", "player-update", "player-hooks", "after-update-hooks", "object-update", "creature-ai",
        "spells", "motion", "spline", "position-data", "ai-notify", "relocation-notify", "send", "move-lists",
        "map-hooks"
    };

    constexpr std::size_t TerrainCellCount = std::size_t(DarkChaos::MapTickStats::PATH_SOURCE_COUNT) *
        DarkChaos::MapTickStats::TERRAIN_ACTIVITY_COUNT * DarkChaos::MapTickStats::TERRAIN_ACTIVITY_COUNT *
        DarkChaos::MapTickStats::TERRAIN_QUERY_COUNT;

    char const* const PathSourceNames[DarkChaos::MapTickStats::PATH_SOURCE_COUNT] =
    {
        "bot", "real", "player-pet", "creature-combat", "creature", "other"
    };

    char const* const PathMotionNames[DarkChaos::MapTickStats::PATH_MOTION_COUNT] =
    {
        "idle", "random", "waypoint", "animal-random", "confused", "chase", "home", "flight", "point", "fleeing",
        "distract", "assistance", "assistance-distract", "timed-fleeing", "follow", "rotate", "effect", "escort",
        "formation", "null", "none"
    };

    char const* const PathDistanceNames[DarkChaos::MapTickStats::PATH_DIST_COUNT] = { "<10", "<40", "<100", "100+" };

    uint8 ClassifyPathSource(WorldObject const* source)
    {
        if (Player const* player = source->ToPlayer())
        {
            WorldSession const* session = player->GetSession();
            return session && session->IsBot() ? DarkChaos::MapTickStats::PATH_BOT : DarkChaos::MapTickStats::PATH_REAL;
        }

        if (Creature const* creature = source->ToCreature())
        {
            if (creature->GetCharmerOrOwnerGUID().IsPlayer())
                return DarkChaos::MapTickStats::PATH_PLAYER_OWNED;

            return creature->IsInCombat() ? DarkChaos::MapTickStats::PATH_CREATURE_COMBAT : DarkChaos::MapTickStats::PATH_CREATURE;
        }

        return DarkChaos::MapTickStats::PATH_OTHER;
    }

    // The type of the active movement generator. Reads the top slot itself (not MotionMaster::top(), which asserts)
    // so a path built while the motion master is being changed reads as "none" instead of failing.
    uint8 ClassifyPathMotion(WorldObject const* source)
    {
        uint8 const none = DarkChaos::MapTickStats::PATH_MOTION_COUNT - 1;
        Unit const* unit = source->ToUnit();
        if (!unit)
            return none;

        MotionMaster const* motionMaster = unit->GetMotionMaster();
        if (!motionMaster || motionMaster->empty())
            return none;

        MovementGenerator* top = motionMaster->GetMotionSlot(motionMaster->size() - 1);
        if (!top)
            return none;

        uint32 const type = top->GetMovementGeneratorType();
        return type < none ? uint8(type) : none;
    }

    uint8 ClassifyPathDistance(float x, float y, float z, float destX, float destY, float destZ)
    {
        float const dx = destX - x;
        float const dy = destY - y;
        float const dz = destZ - z;
        float const distance = std::sqrt(dx * dx + dy * dy + dz * dz);
        if (distance < 10.0f)
            return 0;
        if (distance < 40.0f)
            return 1;
        if (distance < 100.0f)
            return 2;
        return 3;
    }

    double Ms(DarkChaos::MapTickStats::Clock::duration d)
    {
        return std::chrono::duration<double, std::milli>(d).count();
    }

    char const* const PhaseNames[DarkChaos::MapTickStats::PHASE_COUNT] =
    {
        "sessions", "players", "non-player", "send", "scripts+moves", "visibility", "map-hooks"
    };
}

namespace DarkChaos
{
    MapTickStats::MapTickStats(uint32 mapId, uint32 instanceId) : _mapId(mapId),
        _instanceId(MapLayer::IsLayerId(instanceId) ? MapLayer::ToLayer(instanceId) : instanceId)
    {
        _tickUs.reserve(1024);
        Reset(Clock::now());
    }

    bool MapTickStats::IsEnabled()
    {
        return GetSummaryConfig().IntervalSec > 0;
    }

    void MapTickStats::BeginTick(bool fullTick)
    {
        _kind = fullTick ? 1 : 0;
        _timePlayers = (++_tickSerial[_kind] % PLAYER_SAMPLE_TICKS) == 0;
        if (_timePlayers)
            ++_timedTicks;

        // Light ticks keep the choice of the full tick before them: they can update the rest of its objects.
        if (fullTick)
        {
            _timeObjects = _timePlayers && GetSummaryConfig().Objects;
            if (_timeObjects)
                ++_objectTicks;
        }

        _tickCpuStart = GetThreadCpuTimeNs();
        _tickStart = Clock::now();

        if (GetSummaryConfig().Paths)
            CurrentPathStats = this;

        if (GetSummaryConfig().Terrain)
        {
            CurrentTerrainStats = this;
            CurrentSiteId = 0;
            CurrentTerrainOwner = PATH_OTHER;
            CurrentTerrainOuter = ACT_NONE;
            CurrentTerrainInner = ACT_NONE;
        }
    }

    void MapTickStats::EndTick()
    {
        CurrentPathStats = nullptr;
        CurrentTerrainStats = nullptr;

        Clock::time_point const now = Clock::now();
        Clock::duration const elapsed = now - _tickStart;

        ++_tickCount[_kind];
        _tickSum[_kind] += elapsed;

        long long const us = std::chrono::duration_cast<std::chrono::microseconds>(elapsed).count();
        _tickUs.push_back(uint32(std::clamp<long long>(us, 0, UINT32_MAX)));

        uint64 const cpuNow = GetThreadCpuTimeNs();
        if (cpuNow >= _tickCpuStart)
            _cpuNs += cpuNow - _tickCpuStart;

        if (IsOnFastCore())
            ++_fastCoreTicks;

        if (now - _intervalStart >= std::chrono::seconds(GetSummaryConfig().IntervalSec))
        {
            Report(now);
            Reset(now);
        }
    }

    void MapTickStats::AddPlayer(uint32 zoneId, bool bot, bool countTick, Clock::duration session, Clock::duration update)
    {
        uint8 const index = bot ? 1 : 0;
        ZoneStats& zone = _zones[zoneId];

        if (countTick)
        {
            ++_playerTicks[index];
            ++zone.PlayerTicks;
            if (bot)
                ++zone.BotTicks;

            if (_timePlayers)
                ++_timedPlayerTicks[index];
        }

        if (!_timePlayers)
            return;

        Clock::duration const total = session + update;
        _playerTime[index] += total;
        _sessionTime += session;
        _updateTime += update;
        zone.Time += total;
    }

    void MapTickStats::AddObject(uint8 reason, uint64 key, Clock::duration elapsed)
    {
        if (reason >= OBJ_REASON_COUNT)
            return;

        PathCell& byReason = _objectByReason[reason];
        ++byReason.Calls;
        byReason.Time += elapsed;

        ObjectEntryCell& entry = _objectEntries[key];
        ++entry.All.Calls;
        entry.All.Time += elapsed;
        if (!IsSeenReason(reason))
            entry.Unseen += elapsed;
    }

    MapTickStats* MapTickStats::CurrentForPaths()
    {
        return CurrentPathStats;
    }

    MapTickStats* MapTickStats::CurrentForTerrain()
    {
        return CurrentTerrainStats;
    }

    MapTickStats* MapTickStats::CurrentForSites()
    {
        return CurrentPathStats ? CurrentPathStats : CurrentTerrainStats;
    }

    void MapTickStats::AddTerrain(uint8 query, uint8 owner, uint8 outer, uint8 inner, uint32 siteId,
        Clock::duration elapsed)
    {
        if (query >= TERRAIN_QUERY_COUNT || owner >= PATH_SOURCE_COUNT || outer >= TERRAIN_ACTIVITY_COUNT ||
            inner >= TERRAIN_ACTIVITY_COUNT)
            return;

        if (_terrain.empty())
            _terrain.resize(TerrainCellCount);

        std::size_t const outerIndex = std::size_t(owner) * TERRAIN_ACTIVITY_COUNT + outer;
        std::size_t const index = (outerIndex * TERRAIN_ACTIVITY_COUNT + inner) * TERRAIN_QUERY_COUNT + query;
        PathCell& cell = _terrain[index];
        ++cell.Calls;
        cell.Time += elapsed;

        if (!siteId)
            return;

        PathCell& site = _terrainSites[siteId][query];
        ++site.Calls;
        site.Time += elapsed;
    }

    uint32 MapTickStats::InternSite(std::string const& name)
    {
        auto const [itr, inserted] = _siteIds.try_emplace(name, uint32(_siteNames.size() + 1));
        if (inserted)
            _siteNames.push_back(name);

        return itr->second;
    }

    char const* MapTickStats::PathSourceName(uint8 source)
    {
        return source < PATH_SOURCE_COUNT ? PathSourceNames[source] : "?";
    }

    void MapTickStats::AddPath(uint8 source, uint8 motion, uint8 distance, bool raycast, std::string const& site,
        Clock::duration elapsed)
    {
        PathSiteCell& bySite = _pathSites[site];
        ++bySite.All.Calls;
        bySite.All.Time += elapsed;
        if (distance == PATH_DIST_COUNT - 1)
        {
            ++bySite.Far.Calls;
            bySite.Far.Time += elapsed;
        }

        PathCell& byMotion = _pathByMotion[source][motion];
        ++byMotion.Calls;
        byMotion.Time += elapsed;

        PathCell& byDistance = _pathByDistance[source][distance];
        ++byDistance.Calls;
        byDistance.Time += elapsed;

        if (raycast)
        {
            ++_pathRaycast[source].Calls;
            _pathRaycast[source].Time += elapsed;
        }
    }

    void MapTickStats::Reset(Clock::time_point now)
    {
        _intervalStart = now;
        _tickCount = {};
        _tickSum = {};
        _phaseSum = {};
        _tickUs.clear();
        _cpuNs = 0;
        _fastCoreTicks = 0;
        _timedTicks = 0;
        _playerTicks = {};
        _timedPlayerTicks = {};
        _playerTime = {};
        _sessionTime = Clock::duration::zero();
        _updateTime = Clock::duration::zero();
        _partSum = {};
        _zones.clear();
        _objectTicks = 0;
        _objectByReason = {};
        _objectEntries.clear();
        _pathByMotion = {};
        _pathByDistance = {};
        _pathRaycast = {};
        _pathSites.clear();
        std::fill(_terrain.begin(), _terrain.end(), PathCell());
        _terrainSites.clear();
    }

    void MapTickStats::Report(Clock::time_point now)
    {
        SummaryConfig const& config = GetSummaryConfig();

        uint32 const ticks = _tickCount[0] + _tickCount[1];
        if (!ticks || _tickUs.empty())
            return;

        double const wallMs = Ms(_tickSum[0] + _tickSum[1]);
        double const meanMs = wallMs / ticks;
        if (meanMs < double(config.MinTickMs))
            return;

        std::size_t const p95Index = std::min(_tickUs.size() - 1, (_tickUs.size() * 95) / 100);
        std::nth_element(_tickUs.begin(), _tickUs.begin() + p95Index, _tickUs.end());
        double const p95Ms = _tickUs[p95Index] / 1000.0;
        double const maxMs = *std::max_element(_tickUs.begin(), _tickUs.end()) / 1000.0;

        double const cpuPct = wallMs > 0.0 ? 100.0 * (double(_cpuNs) / 1e6) / wallMs : 0.0;
        double const seconds = std::chrono::duration<double>(now - _intervalStart).count();
        double const players = double(_playerTicks[0] + _playerTicks[1]) / ticks;
        double const bots = double(_playerTicks[1]) / ticks;

        std::string const fastCores = HasMixedCoreSpeeds()
            ? Acore::StringFormat(", on fast cores {:.0f}% of ticks", 100.0 * _fastCoreTicks / ticks)
            : std::string();

        LOG_INFO("dc.perf", "[MapSummary] map {}:{} {:.0f}s: {} ticks ({} full), tick mean {:.1f} p95 {:.1f} max {:.1f} ms, "
            "thread CPU {:.0f}% of wall{}, players {:.0f} (bots {:.0f})",
            _mapId, _instanceId, seconds, ticks, _tickCount[1], meanMs, p95Ms, maxMs, cpuPct, fastCores, players, bots);

        auto phaseText = [this](uint8 kind) -> std::string
        {
            if (!_tickCount[kind])
                return "none";

            double const count = _tickCount[kind];
            double const tickMs = Ms(_tickSum[kind]) / count;
            double namedMs = 0.0;
            std::string text = Acore::StringFormat("{:.1f} ms =", tickMs);
            for (uint8 phase = 0; phase < PHASE_COUNT; ++phase)
            {
                double const phaseMs = Ms(_phaseSum[kind][phase]) / count;
                namedMs += phaseMs;
                if (phaseMs >= 0.05)
                    text += Acore::StringFormat(" {} {:.1f},", PhaseNames[phase], phaseMs);
            }

            text += Acore::StringFormat(" rest {:.1f}", std::max(0.0, tickMs - namedMs));
            return text;
        };

        LOG_INFO("dc.perf", "[MapSummary] map {}:{} full tick {} | light tick {}",
            _mapId, _instanceId, phaseText(1), phaseText(0));

        if (config.Objects)
            ReportObjects();

        if (config.Paths)
        {
            ReportPaths(ticks, meanMs);
            ReportPathSites(ticks);
        }

        if (config.Terrain)
        {
            ReportTerrain(ticks, meanMs);
            ReportTerrainSites(ticks);
        }

        // Player times come from the ticks that timed their players, so they are divided by those counts.
        uint64 const timedPlayerTicks = _timedPlayerTicks[0] + _timedPlayerTicks[1];
        if (!timedPlayerTicks || !_timedTicks)
            return;

        auto perPlayer = [this](uint8 index) -> std::string
        {
            if (!_timedPlayerTicks[index])
                return "n/a";

            return Acore::StringFormat("{:.3f}", Ms(_playerTime[index]) / double(_timedPlayerTicks[index]));
        };

        double const sessionMs = Ms(_sessionTime) / double(timedPlayerTicks);
        double const hooksMs = Ms(_partSum[PART_HOOKS]) / double(timedPlayerTicks);
        double const afterMs = Ms(_partSum[PART_AFTER_UPDATE]) / double(timedPlayerTicks);
        double const coreMs = std::max(0.0, Ms(_updateTime) / double(timedPlayerTicks) - hooksMs - afterMs);
        double const timedTicks = _timedTicks;

        std::string zones;
        if (config.Zones)
        {
            std::vector<std::pair<uint32, ZoneStats const*>> sorted;
            sorted.reserve(_zones.size());
            for (auto const& [zoneId, stats] : _zones)
                sorted.emplace_back(zoneId, &stats);

            std::size_t const shown = std::min<std::size_t>(config.Zones, sorted.size());
            std::partial_sort(sorted.begin(), sorted.begin() + shown, sorted.end(),
                [](auto const& a, auto const& b) { return a.second->Time > b.second->Time; });

            zones = " | zones (players/bots, ms per tick):";
            for (std::size_t i = 0; i < shown; ++i)
            {
                ZoneStats const& stats = *sorted[i].second;
                zones += Acore::StringFormat(" {} {:.0f}/{:.0f} {:.1f};", sorted[i].first,
                    double(stats.PlayerTicks) / ticks, double(stats.BotTicks) / ticks, Ms(stats.Time) / timedTicks);
            }
        }

        LOG_INFO("dc.perf", "[MapSummary] map {}:{} ms per player per tick: bot {}, real {}; "
            "split session {:.3f}, core update {:.3f}, player hooks {:.3f}, after-update hooks (bot AI) {:.3f}{}",
            _mapId, _instanceId, perPlayer(1), perPlayer(0), sessionMs, coreMs, hooksMs, afterMs, zones);
    }

    void MapTickStats::ReportObjects() const
    {
        PathCell total;
        PathCell unseen;
        for (uint8 reason = 0; reason < OBJ_REASON_COUNT; ++reason)
        {
            if (reason == OBJ_UNSEEN_WAIT)
                continue;

            total.Calls += _objectByReason[reason].Calls;
            total.Time += _objectByReason[reason].Time;
            if (!IsSeenReason(reason))
            {
                unseen.Calls += _objectByReason[reason].Calls;
                unseen.Time += _objectByReason[reason].Time;
            }
        }

        if (!_objectTicks || !total.Calls)
        {
            LOG_INFO("dc.perf", "[MapSummary] map {}:{} objects: none timed", _mapId, _instanceId);
            return;
        }

        // per timed full tick: objects updated, their time and the mean cost of one update
        double const ticks = _objectTicks;
        auto cellText = [ticks](PathCell const& cell) -> std::string
        {
            return Acore::StringFormat("{:.0f} x {:.2f} ms ({:.1f} us)", double(cell.Calls) / ticks,
                Ms(cell.Time) / ticks, cell.Calls ? 1000.0 * Ms(cell.Time) / double(cell.Calls) : 0.0);
        };

        std::string reasons;
        for (uint8 reason = 0; reason < OBJ_REASON_COUNT; ++reason)
            if (_objectByReason[reason].Calls)
                reasons += Acore::StringFormat(" {} {};", ObjectReasonNames[reason], cellText(_objectByReason[reason]));

        std::vector<std::pair<uint64, ObjectEntryCell const*>> sorted;
        sorted.reserve(_objectEntries.size());
        for (auto const& [key, cell] : _objectEntries)
            sorted.emplace_back(key, &cell);

        std::size_t const shown = std::min<std::size_t>(12, sorted.size());
        std::partial_sort(sorted.begin(), sorted.begin() + shown, sorted.end(),
            [](auto const& a, auto const& b) { return a.second->All.Time > b.second->All.Time; });

        std::string top;
        for (std::size_t i = 0; i < shown; ++i)
        {
            ObjectEntryCell const& cell = *sorted[i].second;
            top += Acore::StringFormat(" {} {} (unseen {:.2f} ms);", ObjectKeyName(sorted[i].first), cellText(cell.All),
                Ms(cell.Unseen) / ticks);
        }

        LOG_INFO("dc.perf", "[MapSummary] map {}:{} objects per full tick ({} timed): {}, of these unseen {} | "
            "by reason:{} | top entries ({} entries):{}", _mapId, _instanceId, _objectTicks, cellText(total),
            cellText(unseen), reasons, _objectEntries.size(), top);
    }

    void MapTickStats::ReportPaths(uint32 ticks, double meanTickMs) const
    {
        PathCell total;
        std::array<PathCell, PATH_SOURCE_COUNT> bySource{};
        std::array<PathCell, PATH_DIST_COUNT> byDistance{};
        PathCell raycast;
        std::vector<std::tuple<Clock::duration, uint8, uint8>> pairs;
        for (uint8 source = 0; source < PATH_SOURCE_COUNT; ++source)
        {
            for (uint8 motion = 0; motion < PATH_MOTION_COUNT; ++motion)
            {
                PathCell const& cell = _pathByMotion[source][motion];
                if (!cell.Calls)
                    continue;

                bySource[source].Calls += cell.Calls;
                bySource[source].Time += cell.Time;
                pairs.emplace_back(cell.Time, source, motion);
            }

            for (uint8 distance = 0; distance < PATH_DIST_COUNT; ++distance)
            {
                byDistance[distance].Calls += _pathByDistance[source][distance].Calls;
                byDistance[distance].Time += _pathByDistance[source][distance].Time;
            }

            total.Calls += bySource[source].Calls;
            total.Time += bySource[source].Time;
            raycast.Calls += _pathRaycast[source].Calls;
            raycast.Time += _pathRaycast[source].Time;
        }

        if (!total.Calls)
        {
            LOG_INFO("dc.perf", "[MapSummary] map {}:{} paths: none", _mapId, _instanceId);
            return;
        }

        // per tick of the interval (light and full ticks), and the mean cost of one call
        auto cellText = [ticks](PathCell const& cell) -> std::string
        {
            return Acore::StringFormat("{:.2f} ms ({} calls, {:.0f} us)", Ms(cell.Time) / ticks, cell.Calls,
                cell.Calls ? 1000.0 * Ms(cell.Time) / double(cell.Calls) : 0.0);
        };

        std::string sources;
        for (uint8 source = 0; source < PATH_SOURCE_COUNT; ++source)
            if (bySource[source].Calls)
                sources += Acore::StringFormat(" {} {};", PathSourceNames[source], cellText(bySource[source]));

        std::size_t const shown = std::min<std::size_t>(8, pairs.size());
        std::partial_sort(pairs.begin(), pairs.begin() + shown, pairs.end(),
            [](auto const& a, auto const& b) { return std::get<0>(a) > std::get<0>(b); });

        std::string top;
        for (std::size_t i = 0; i < shown; ++i)
        {
            uint8 const source = std::get<1>(pairs[i]);
            uint8 const motion = std::get<2>(pairs[i]);
            top += Acore::StringFormat(" {}/{} {};", PathSourceNames[source], PathMotionNames[motion],
                cellText(_pathByMotion[source][motion]));
        }

        std::string distances;
        for (uint8 distance = 0; distance < PATH_DIST_COUNT; ++distance)
            if (byDistance[distance].Calls)
                distances += Acore::StringFormat(" {} {};", PathDistanceNames[distance], cellText(byDistance[distance]));

        double const totalMs = Ms(total.Time) / ticks;
        LOG_INFO("dc.perf", "[MapSummary] map {}:{} paths per tick: {} = {:.0f}% of the mean tick | by source:{} | "
            "top source/motion:{} | by straight distance (yd):{} | of these raycast {}",
            _mapId, _instanceId, cellText(total), meanTickMs > 0.0 ? 100.0 * totalMs / meanTickMs : 0.0, sources, top,
            distances, cellText(raycast));
    }

    void MapTickStats::ReportPathSites(uint32 ticks) const
    {
        if (_pathSites.empty())
            return;

        std::vector<std::pair<std::string const*, PathSiteCell const*>> sorted;
        sorted.reserve(_pathSites.size());
        for (auto const& [site, cell] : _pathSites)
            sorted.emplace_back(&site, &cell);

        std::size_t const shown = std::min<std::size_t>(14, sorted.size());
        std::partial_sort(sorted.begin(), sorted.begin() + shown, sorted.end(),
            [](auto const& a, auto const& b) { return a.second->All.Time > b.second->All.Time; });

        std::string text;
        for (std::size_t i = 0; i < shown; ++i)
        {
            PathSiteCell const& cell = *sorted[i].second;
            text += Acore::StringFormat(" {} {:.2f} ms ({} calls, {:.0f} us; 100+ yd {:.2f} ms, {} calls);", *sorted[i].first,
                Ms(cell.All.Time) / ticks, cell.All.Calls,
                cell.All.Calls ? 1000.0 * Ms(cell.All.Time) / double(cell.All.Calls) : 0.0,
                Ms(cell.Far.Time) / ticks, cell.Far.Calls);
        }

        LOG_INFO("dc.perf", "[MapSummary] map {}:{} path call sites per tick ({} sites, top {}):{}", _mapId, _instanceId,
            _pathSites.size(), shown, text);
    }

    void MapTickStats::ReportTerrain(uint32 ticks, double meanTickMs) const
    {
        PathCell total;
        std::array<PathCell, TERRAIN_QUERY_COUNT> byQuery{};
        std::array<PathCell, PATH_SOURCE_COUNT> byOwner{};
        std::vector<std::pair<Clock::duration, std::size_t>> cells;
        for (std::size_t index = 0; index < _terrain.size(); ++index)
        {
            PathCell const& cell = _terrain[index];
            if (!cell.Calls)
                continue;

            std::size_t const query = index % TERRAIN_QUERY_COUNT;
            std::size_t const owner = index / (TerrainCellCount / PATH_SOURCE_COUNT);
            total.Calls += cell.Calls;
            total.Time += cell.Time;
            byQuery[query].Calls += cell.Calls;
            byQuery[query].Time += cell.Time;
            byOwner[owner].Calls += cell.Calls;
            byOwner[owner].Time += cell.Time;
            cells.emplace_back(cell.Time, index);
        }

        if (!total.Calls)
        {
            LOG_INFO("dc.perf", "[MapSummary] map {}:{} terrain: none", _mapId, _instanceId);
            return;
        }

        // per tick of the interval (light and full ticks), and the mean cost of one call
        auto cellText = [ticks](PathCell const& cell) -> std::string
        {
            return Acore::StringFormat("{:.2f} ms ({} calls, {:.0f} us)", Ms(cell.Time) / ticks, cell.Calls,
                cell.Calls ? 1000.0 * Ms(cell.Time) / double(cell.Calls) : 0.0);
        };

        std::string queries;
        for (uint8 query = 0; query < TERRAIN_QUERY_COUNT; ++query)
            if (byQuery[query].Calls)
                queries += Acore::StringFormat(" {} {};", TerrainQueryNames[query], cellText(byQuery[query]));

        std::string owners;
        for (uint8 owner = 0; owner < PATH_SOURCE_COUNT; ++owner)
            if (byOwner[owner].Calls)
                owners += Acore::StringFormat(" {} {};", PathSourceNames[owner], cellText(byOwner[owner]));

        std::size_t const shown = std::min<std::size_t>(12, cells.size());
        std::partial_sort(cells.begin(), cells.begin() + shown, cells.end(),
            [](auto const& a, auto const& b) { return a.first > b.first; });

        std::string top;
        for (std::size_t i = 0; i < shown; ++i)
        {
            std::size_t rest = cells[i].second;
            std::size_t const query = rest % TERRAIN_QUERY_COUNT;
            rest /= TERRAIN_QUERY_COUNT;
            std::size_t const inner = rest % TERRAIN_ACTIVITY_COUNT;
            rest /= TERRAIN_ACTIVITY_COUNT;
            std::size_t const outer = rest % TERRAIN_ACTIVITY_COUNT;
            std::size_t const owner = rest / TERRAIN_ACTIVITY_COUNT;
            std::string const activity = outer != ACT_NONE
                ? Acore::StringFormat("{}>{}", TerrainActivityNames[outer], TerrainActivityNames[inner])
                : std::string(TerrainActivityNames[inner]);
            top += Acore::StringFormat(" {}/{}/{} {};", PathSourceNames[owner], activity, TerrainQueryNames[query],
                cellText(_terrain[cells[i].second]));
        }

        double const totalMs = Ms(total.Time) / ticks;
        LOG_INFO("dc.perf", "[MapSummary] map {}:{} terrain per tick: {} = {:.0f}% of the mean tick | by query:{} | "
            "by owner:{} | top owner/activity/query:{}", _mapId, _instanceId, cellText(total),
            meanTickMs > 0.0 ? 100.0 * totalMs / meanTickMs : 0.0, queries, owners, top);
    }

    void MapTickStats::ReportTerrainSites(uint32 ticks) const
    {
        if (_terrainSites.empty())
            return;

        struct SiteRow
        {
            uint32 Id;
            PathCell All;
            std::array<double, 4> KindMs; // los, height, area, hitpos: static and game object trees together
        };

        std::vector<SiteRow> rows;
        rows.reserve(_terrainSites.size());
        for (auto const& [id, queries] : _terrainSites)
        {
            SiteRow row{ id, PathCell(), {} };
            for (uint8 query = 0; query < TERRAIN_QUERY_COUNT; ++query)
            {
                row.All.Calls += queries[query].Calls;
                row.All.Time += queries[query].Time;
                row.KindMs[query % 4] += Ms(queries[query].Time) / ticks;
            }

            rows.push_back(row);
        }

        std::size_t const shown = std::min<std::size_t>(14, rows.size());
        std::partial_sort(rows.begin(), rows.begin() + shown, rows.end(),
            [](SiteRow const& a, SiteRow const& b) { return a.All.Time > b.All.Time; });

        std::string text;
        for (std::size_t i = 0; i < shown; ++i)
        {
            SiteRow const& row = rows[i];
            std::string const name = row.Id && row.Id <= _siteNames.size() ? _siteNames[row.Id - 1] : std::string("?");
            text += Acore::StringFormat(" {} {:.2f} ms ({} calls, {:.0f} us; los {:.2f}, height {:.2f}, area {:.2f}, "
                "hitpos {:.2f});", name, Ms(row.All.Time) / ticks, row.All.Calls,
                row.All.Calls ? 1000.0 * Ms(row.All.Time) / double(row.All.Calls) : 0.0, row.KindMs[0], row.KindMs[1],
                row.KindMs[2], row.KindMs[3]);
        }

        LOG_INFO("dc.perf", "[MapSummary] map {}:{} terrain call sites per tick ({} sites, top {}):{}", _mapId,
            _instanceId, _terrainSites.size(), shown, text);
    }

    void ObjectUpdateTimer::Start(WorldObject const* object)
    {
        _reason = ClassifyUpdatedObject(object);
        _key = ObjectKey(object);
        _start = MapTickStats::Clock::now();
    }

    PathTimer::PathTimer(WorldObject const* source, float x, float y, float z, float destX, float destY, float destZ,
        bool raycast) : _stats(source ? MapTickStats::CurrentForPaths() : nullptr)
    {
        if (!_stats)
            return;

        _source = ClassifyPathSource(source);
        _motion = ClassifyPathMotion(source);
        _distance = ClassifyPathDistance(x, y, z, destX, destY, destZ);
        _raycast = raycast;
        _site = MapTickStats::PathSourceName(_source);
        _site += '@';
        _site += CurrentPathSite ? *CurrentPathSite : std::string("-");
        _start = MapTickStats::Clock::now();
    }

    PathTimer::~PathTimer()
    {
        if (_stats)
            _stats->AddPath(_source, _motion, _distance, _raycast, _site, MapTickStats::Clock::now() - _start);
    }

    PathCallSite::PathCallSite(char const* tag)
    {
        if (MapTickStats::CurrentForSites())
            Enter(std::string(tag));
    }

    PathCallSite::PathCallSite(char const* prefix, std::string const& name)
    {
        if (MapTickStats::CurrentForSites())
            Enter(std::string(prefix) + name);
    }

    void PathCallSite::Enter(std::string&& name)
    {
        _active = true;
        _previous = CurrentPathSite;
        _name = _previous ? *_previous + ">" + name : std::move(name);
        CurrentPathSite = &_name;

        _previousId = CurrentSiteId;
        if (CurrentTerrainStats)
            CurrentSiteId = CurrentTerrainStats->InternSite(_name);
    }

    PathCallSite::~PathCallSite()
    {
        if (!_active)
            return;

        CurrentPathSite = _previous;
        CurrentSiteId = _previousId;
    }

    TerrainActivityScope::TerrainActivityScope(MapTickStats::TerrainActivity activity)
    {
        if (!CurrentTerrainStats)
            return;

        _active = true;
        _previousOuter = CurrentTerrainOuter;
        _previousInner = CurrentTerrainInner;
        CurrentTerrainOuter = CurrentTerrainInner;
        CurrentTerrainInner = activity;
    }

    TerrainActivityScope::~TerrainActivityScope()
    {
        if (!_active)
            return;

        CurrentTerrainOuter = _previousOuter;
        CurrentTerrainInner = _previousInner;
    }

    TerrainOwnerScope::TerrainOwnerScope(WorldObject const* object)
    {
        if (!CurrentTerrainStats || !object)
            return;

        _active = true;
        _previous = CurrentTerrainOwner;
        CurrentTerrainOwner = ClassifyPathSource(object);
    }

    TerrainOwnerScope::~TerrainOwnerScope()
    {
        if (_active)
            CurrentTerrainOwner = _previous;
    }

    TerrainTimer::TerrainTimer(MapTickStats::TerrainQuery query) : _stats(CurrentTerrainStats), _query(query)
    {
        if (_stats)
            _start = MapTickStats::Clock::now();
    }

    TerrainTimer::~TerrainTimer()
    {
        if (_stats)
            _stats->AddTerrain(_query, CurrentTerrainOwner, CurrentTerrainOuter, CurrentTerrainInner, CurrentSiteId,
                MapTickStats::Clock::now() - _start);
    }

    PlayerTickTimer::PlayerTickTimer(MapTickStats* stats, Player const* player, bool countTick)
        : _stats(stats), _countTick(countTick)
    {
        if (!_stats)
            return;

        _timed = _stats->TimesPlayers();
        if (!_timed && !_countTick)
        {
            _stats = nullptr; // nothing to time, and the session loop already counted this player
            return;
        }

        _zoneId = player->GetZoneId();
        WorldSession const* session = player->GetSession();
        _bot = session && session->IsBot();
        if (!_timed)
            return;

        _start = MapTickStats::Clock::now();
        _sessionEnd = _start;
    }

    void PlayerTickTimer::SessionDone()
    {
        if (_stats && _timed)
            _sessionEnd = MapTickStats::Clock::now();
    }

    PlayerTickTimer::~PlayerTickTimer()
    {
        if (!_stats)
            return;

        if (!_timed)
        {
            _stats->AddPlayer(_zoneId, _bot, _countTick, MapTickStats::Clock::duration::zero(),
                MapTickStats::Clock::duration::zero());
            return;
        }

        MapTickStats::Clock::time_point const now = MapTickStats::Clock::now();
        _stats->AddPlayer(_zoneId, _bot, _countTick, _sessionEnd - _start, now - _sessionEnd);
    }
}
