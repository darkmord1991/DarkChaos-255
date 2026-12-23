/*
 * Dark Chaos - per-map tick summary (DC.Perf.MapSummary.*)
 *
 * Times each Map::Update and its phases, the cost of player updates (session,
 * core Player::Update, script hooks, after-update hooks where the playerbots
 * AI runs) on one tick in PLAYER_SAMPLE_TICKS, and the cost per zone, then
 * logs a three-line summary per map under "dc.perf" every
 * DC.Perf.MapSummary.IntervalSec seconds.
 *
 * A Map only owns a MapTickStats while the summary is enabled. The object is
 * touched only by the thread running that map's Update (Player::Update is
 * only called from Map::Update), so it needs no locks.
 *
 * With DC.Perf.MapSummary.Paths = 1 a fourth line splits the pathfinding time
 * (PathGenerator::BuildPolyPath) by who asked (bot, real player, player pet,
 * creature in or out of combat), its movement type and the straight distance.
 * Paths are counted on the map whose Update runs on the calling thread; a path
 * built outside a map update (world thread, CLI) is not counted. A fifth line
 * names the code that asked, where it set a PathCallSite (the playerbots
 * engine names its actions and triggers).
 *
 * With DC.Perf.MapSummary.Terrain = 1 two more lines split the time of the
 * vmap queries (line of sight, height, area and liquid, hit position; static
 * tree and game object models) by whose update ran them (TerrainOwnerScope),
 * by what that update was doing (TerrainActivityScope, the innermost activity
 * and the one it was entered from) and, inside the playerbots AI, by call site.
 * Counted like the paths: only on the map whose Update runs on the thread.
 *
 * With DC.Perf.MapSummary.Objects = 1 one more line splits the time of the
 * non-player phase (Map::UpdateNonPlayerObjects) by why each object is in the
 * update list (seen by a player, owned by a player, or unseen and kept by
 * combat, a summon, a waypoint path, a formation, evade, an active flag) and
 * names the costliest creature and game object entries. Objects are timed on
 * the full ticks that time their players (one in PLAYER_SAMPLE_TICKS), and on
 * the light ticks after such a full tick: with DC.Perf.SpreadObjectUpdates = 1
 * these update the rest of the same objects.
 */

#ifndef DC_MAP_TICK_STATS_H
#define DC_MAP_TICK_STATS_H

#include "Define.h"
#include <array>
#include <chrono>
#include <string>
#include <unordered_map>
#include <vector>

class Player;
class WorldObject;

namespace DarkChaos
{
    class MapTickStats
    {
    public:
        using Clock = std::chrono::steady_clock;

        enum Phase : uint8
        {
            PHASE_SESSIONS = 0, // session updates; on light ticks also every Player::Update
            PHASE_PLAYERS,      // Player::Update on full ticks
            PHASE_NON_PLAYER,   // creatures, game objects, dynamic objects, corpses
            PHASE_SEND_UPDATES, // SendObjectUpdates
            PHASE_MOVE_LISTS,   // ScriptsProcess and the creature/GO/dynobj move lists
            PHASE_VISIBILITY,   // HandleDelayedVisibility
            PHASE_MAP_HOOKS,    // OnMapUpdate scripts
            PHASE_COUNT
        };

        enum PlayerPart : uint8
        {
            PART_HOOKS = 0,     // OnPlayerBeforeUpdate + OnPlayerUpdate
            PART_AFTER_UPDATE,  // OnPlayerAfterUpdate (playerbots AI)
            PART_COUNT
        };

        // Players are timed on one tick in this many: their timers read the clock about ten times per player per
        // full tick, which at 4,000 bots cost more than everything else the summary does. Tick, phase and player
        // counts stay exact on every tick; player and zone times are averaged over the timed ticks.
        static constexpr uint32 PLAYER_SAMPLE_TICKS = 4;

        MapTickStats(uint32 mapId, uint32 instanceId);

        // DC.Perf.MapSummary.IntervalSec > 0; read once at startup.
        static bool IsEnabled();

        void BeginTick(bool fullTick);
        void EndTick();

        // Whether this tick times its players (see PLAYER_SAMPLE_TICKS).
        bool TimesPlayers() const { return _timePlayers; }

        // Whether this tick times its non-player objects: a full tick that times its players, and the light ticks
        // after it, while DC.Perf.MapSummary.Objects is on.
        bool TimesObjects() const { return _timeObjects; }

        // Why an object is in the map's update list when it is updated (first match, see ClassifyUpdatedObject).
        enum ObjectReason : uint8
        {
            OBJ_PLAYER_OWNED = 0, // creature charmed or owned by a player (pets, guardians, totems)
            OBJ_SEEN,             // creature that a player has at its client
            OBJ_ACTIVE,           // unseen creature with the active flag
            OBJ_COMBAT,           // unseen creature in combat
            OBJ_SUMMON,           // unseen temporary summon
            OBJ_WAYPOINT,         // unseen creature on a waypoint path
            OBJ_EVADE,            // unseen creature in evade
            OBJ_FORMATION,        // unseen formation follower
            OBJ_UNSEEN,           // unseen creature with none of the above: near a player at the last list recheck
                                  // (every 30 s) or added since (spawn, grid load, move)
            OBJ_GO_SEEN,          // game object that a player has at its client
            OBJ_GO_TRANSPORT,     // unseen transport
            OBJ_GO_UNSEEN,        // other unseen game object
            OBJ_DYNAMIC,          // dynamic object (spell area)
            OBJ_UNSEEN_WAIT,      // idle unseen creature that waits for its update (DC.Perf.UnseenCreatureUpdateMs):
                                  // counted, not updated, not in the totals
            OBJ_REASON_COUNT
        };

        // reason: ObjectReason; key: see ObjectKey in MapTickStats.cpp
        void AddObject(uint8 reason, uint64 key, Clock::duration elapsed);

        // Counts an idle unseen creature that waits for its update on a tick that times its objects.
        void AddWaitingObject()
        {
            if (_timeObjects)
                ++_objectByReason[OBJ_UNSEEN_WAIT].Calls;
        }

        void AddPhase(Phase phase, Clock::duration elapsed) { _phaseSum[_kind][phase] += elapsed; }
        void AddPlayerPart(PlayerPart part, Clock::duration elapsed) { _partSum[part] += elapsed; }

        // countTick: the first visit of this player in this tick (the session loop). The times count only on a tick
        // that times its players.
        void AddPlayer(uint32 zoneId, bool bot, bool countTick, Clock::duration session, Clock::duration update);

        enum PathSource : uint8
        {
            PATH_BOT = 0,           // player with a bot session
            PATH_REAL,              // player with a real session
            PATH_PLAYER_OWNED,      // creature charmed or owned by a player (pets, guardians)
            PATH_CREATURE_COMBAT,   // other creature, in combat
            PATH_CREATURE,          // other creature, out of combat
            PATH_OTHER,             // not a unit
            PATH_SOURCE_COUNT
        };

        static constexpr uint8 PATH_MOTION_COUNT = 21; // MovementGeneratorType 0..19, then "none"
        static constexpr uint8 PATH_DIST_COUNT = 4;    // straight distance < 10, < 40, < 100, >= 100 yd

        // The stats of the map whose Update runs on this thread, while DC.Perf.MapSummary.Paths is on; else null.
        static MapTickStats* CurrentForPaths();

        // site: "<source>@<call site>" (see PathCallSite), "<source>@-" when none was set
        void AddPath(uint8 source, uint8 motion, uint8 distance, bool raycast, std::string const& site,
            Clock::duration elapsed);

        static char const* PathSourceName(uint8 source);

        // Terrain queries (DC.Perf.MapSummary.Terrain): the static vmap tree (terrain models, buildings) and the
        // dynamic tree (game object models).
        enum TerrainQuery : uint8
        {
            TERRAIN_LOS = 0,
            TERRAIN_HEIGHT,
            TERRAIN_AREA,      // area, floor and liquid (GetAreaAndLiquidData)
            TERRAIN_HITPOS,
            TERRAIN_GO_LOS,
            TERRAIN_GO_HEIGHT,
            TERRAIN_GO_AREA,
            TERRAIN_GO_HITPOS,
            TERRAIN_QUERY_COUNT
        };

        // What the map thread was doing when a terrain query ran (see TerrainActivityScope).
        enum TerrainActivity : uint8
        {
            ACT_NONE = 0,
            ACT_SESSION,            // WorldSession::Update (packets, also real players' movement)
            ACT_PLAYER_UPDATE,      // Player::Update
            ACT_PLAYER_HOOKS,       // OnPlayerBeforeUpdate / OnPlayerUpdate
            ACT_AFTER_UPDATE_HOOKS, // OnPlayerAfterUpdate (playerbots AI)
            ACT_OBJECT_UPDATE,      // Creature / GameObject / DynamicObject::Update
            ACT_CREATURE_AI,        // CreatureAI::UpdateAI
            ACT_SPELLS,             // Unit::_UpdateSpells
            ACT_MOTION,             // MotionMaster::UpdateMotion (movement generators)
            ACT_SPLINE,             // Unit::UpdateSplineMovement
            ACT_POSITION_DATA,      // WorldObject::UpdatePositionData (zone, area, floor, liquid)
            ACT_AI_NOTIFY,          // Unit::ExecuteDelayedUnitAINotifyEvent (nearby creatures' MoveInLineOfSight)
            ACT_RELOCATION_NOTIFY,  // Unit::ExecuteDelayedUnitRelocationEvent (visibility)
            ACT_SEND,               // SendObjectUpdates
            ACT_MOVE_LISTS,         // scripts and the creature / game object / dynamic object move lists
            ACT_MAP_HOOKS,          // OnMapUpdate
            TERRAIN_ACTIVITY_COUNT
        };

        // The stats of the map whose Update runs on this thread, while DC.Perf.MapSummary.Terrain is on; else null.
        static MapTickStats* CurrentForTerrain();

        // The stats call sites are named for: while the path line or the terrain line is on; else null.
        static MapTickStats* CurrentForSites();

        // owner: PathSource; outer, inner: TerrainActivity; siteId: InternSite id, 0 when no call site was named
        void AddTerrain(uint8 query, uint8 owner, uint8 outer, uint8 inner, uint32 siteId, Clock::duration elapsed);

        // A lasting id (from 1) for a call-site name, so a terrain query is charged to its site without a string copy.
        uint32 InternSite(std::string const& name);

    private:
        struct PathCell
        {
            uint64 Calls = 0;
            Clock::duration Time = Clock::duration::zero();
        };

        struct PathSiteCell
        {
            PathCell All;
            PathCell Far; // straight distance >= 100 yd
        };
        struct ZoneStats
        {
            Clock::duration Time = Clock::duration::zero();
            uint64 PlayerTicks = 0;
            uint64 BotTicks = 0;
        };

        struct ObjectEntryCell
        {
            PathCell All;
            Clock::duration Unseen = Clock::duration::zero(); // time in the unseen reasons
        };

        void Report(Clock::time_point now);
        void ReportObjects() const;
        void ReportPaths(uint32 ticks, double meanTickMs) const;
        void ReportPathSites(uint32 ticks) const;
        void ReportTerrain(uint32 ticks, double meanTickMs) const;
        void ReportTerrainSites(uint32 ticks) const;
        void Reset(Clock::time_point now);

        uint32 _mapId;
        uint32 _instanceId;

        // current tick
        uint8 _kind = 0; // 0 light, 1 full
        bool _timePlayers = false;
        bool _timeObjects = false;
        std::array<uint32, 2> _tickSerial{}; // per kind, so the timed ticks keep the light/full mix
        Clock::time_point _tickStart;
        uint64 _tickCpuStart = 0;

        // current interval
        Clock::time_point _intervalStart;
        std::array<uint32, 2> _tickCount{};
        std::array<Clock::duration, 2> _tickSum{};
        std::array<std::array<Clock::duration, PHASE_COUNT>, 2> _phaseSum{};
        std::vector<uint32> _tickUs;
        uint64 _cpuNs = 0;
        uint32 _fastCoreTicks = 0;

        uint32 _timedTicks = 0;
        std::array<uint64, 2> _playerTicks{};                 // [real, bot]
        std::array<uint64, 2> _timedPlayerTicks{};            // [real, bot], on ticks that time players
        std::array<Clock::duration, 2> _playerTime{};          // session + update, [real, bot]
        Clock::duration _sessionTime = Clock::duration::zero();
        Clock::duration _updateTime = Clock::duration::zero();
        std::array<Clock::duration, PART_COUNT> _partSum{};
        std::unordered_map<uint32, ZoneStats> _zones;

        uint32 _objectTicks = 0; // full ticks that timed their objects
        std::array<PathCell, OBJ_REASON_COUNT> _objectByReason{};
        std::unordered_map<uint64, ObjectEntryCell> _objectEntries;

        std::array<std::array<PathCell, PATH_MOTION_COUNT>, PATH_SOURCE_COUNT> _pathByMotion{};
        std::array<std::array<PathCell, PATH_DIST_COUNT>, PATH_SOURCE_COUNT> _pathByDistance{};
        std::array<PathCell, PATH_SOURCE_COUNT> _pathRaycast{};
        std::unordered_map<std::string, PathSiteCell> _pathSites;

        // [owner][outer activity][inner activity][query], sized on the first terrain query of this map
        std::vector<PathCell> _terrain;
        std::unordered_map<uint32, std::array<PathCell, TERRAIN_QUERY_COUNT>> _terrainSites;
        std::unordered_map<std::string, uint32> _siteIds; // kept across intervals, so ids stay valid
        std::vector<std::string> _siteNames;              // name of id i at i - 1
    };

    // Names the code running on this thread for the call-site split of the path and terrain lines, for its lifetime;
    // nested sites read "outer>inner". Does nothing (not even copy the name) while both lines are off or no map update
    // runs here.
    class PathCallSite
    {
    public:
        explicit PathCallSite(char const* tag);
        PathCallSite(char const* prefix, std::string const& name);
        ~PathCallSite();

        // Whether a site would be recorded now: callers whose name costs a copy check this first.
        static bool IsActive() { return MapTickStats::CurrentForSites() != nullptr; }

        PathCallSite(PathCallSite const&) = delete;
        PathCallSite& operator=(PathCallSite const&) = delete;

    private:
        void Enter(std::string&& name);

        bool _active = false;
        std::string _name;
        std::string const* _previous = nullptr;
        uint32 _previousId = 0;
    };

    // Sets what this thread is doing for the terrain line, for its lifetime: the activity becomes the inner one and the
    // previous inner one the outer. Does nothing while the terrain line is off or no map update runs here.
    class TerrainActivityScope
    {
    public:
        explicit TerrainActivityScope(MapTickStats::TerrainActivity activity);
        ~TerrainActivityScope();

        TerrainActivityScope(TerrainActivityScope const&) = delete;
        TerrainActivityScope& operator=(TerrainActivityScope const&) = delete;

    private:
        bool _active = false;
        uint8 _previousOuter = 0;
        uint8 _previousInner = 0;
    };

    // Sets whose update runs on this thread (bot, real player, player pet, creature in or out of combat, other) for the
    // terrain line, for its lifetime. Classifies the object up front (reads only); does nothing while the line is off.
    class TerrainOwnerScope
    {
    public:
        explicit TerrainOwnerScope(WorldObject const* object);
        ~TerrainOwnerScope();

        TerrainOwnerScope(TerrainOwnerScope const&) = delete;
        TerrainOwnerScope& operator=(TerrainOwnerScope const&) = delete;

    private:
        bool _active = false;
        uint8 _previous = 0;
    };

    // Times one vmap query for the terrain line; does nothing while it is off or no map update runs on this thread.
    class TerrainTimer
    {
    public:
        explicit TerrainTimer(MapTickStats::TerrainQuery query);
        ~TerrainTimer();

        TerrainTimer(TerrainTimer const&) = delete;
        TerrainTimer& operator=(TerrainTimer const&) = delete;

    private:
        MapTickStats* _stats;
        uint8 _query;
        MapTickStats::Clock::time_point _start;
    };

    // Times one PathGenerator::BuildPolyPath for the summary's path line; does nothing while the path line is off or
    // when no map update runs on this thread. The source is classified up front (reads only, no state change).
    class PathTimer
    {
    public:
        PathTimer(WorldObject const* source, float x, float y, float z, float destX, float destY, float destZ, bool raycast);
        ~PathTimer();

        PathTimer(PathTimer const&) = delete;
        PathTimer& operator=(PathTimer const&) = delete;

    private:
        MapTickStats* _stats;
        uint8 _source = 0;
        uint8 _motion = 0;
        uint8 _distance = 0;
        bool _raycast = false;
        std::string _site;
        MapTickStats::Clock::time_point _start;
    };

    // Times one object's Update in Map::UpdateNonPlayerObjects for the object line; does nothing when stats is null or
    // the tick does not time its objects. The object is classified up front (reads only) and not touched afterwards.
    class ObjectUpdateTimer
    {
    public:
        ObjectUpdateTimer(MapTickStats* stats, WorldObject const* object)
            : _stats(stats && stats->TimesObjects() ? stats : nullptr)
        {
            if (_stats)
                Start(object);
        }

        ~ObjectUpdateTimer()
        {
            if (_stats)
                _stats->AddObject(_reason, _key, MapTickStats::Clock::now() - _start);
        }

        ObjectUpdateTimer(ObjectUpdateTimer const&) = delete;
        ObjectUpdateTimer& operator=(ObjectUpdateTimer const&) = delete;

    private:
        void Start(WorldObject const* object);

        MapTickStats* _stats;
        uint8 _reason = 0;
        uint64 _key = 0;
        MapTickStats::Clock::time_point _start;
    };

    // Times one phase of Map::Update; does nothing when stats is null. Also sets the phase's terrain activity.
    class MapPhaseTimer
    {
    public:
        MapPhaseTimer(MapTickStats* stats, MapTickStats::Phase phase)
            : _stats(stats), _phase(phase), _activity(PhaseActivity(phase))
        {
            if (_stats)
                _start = MapTickStats::Clock::now();
        }

        ~MapPhaseTimer()
        {
            if (_stats)
                _stats->AddPhase(_phase, MapTickStats::Clock::now() - _start);
        }

        MapPhaseTimer(MapPhaseTimer const&) = delete;
        MapPhaseTimer& operator=(MapPhaseTimer const&) = delete;

    private:
        static MapTickStats::TerrainActivity PhaseActivity(MapTickStats::Phase phase)
        {
            switch (phase)
            {
                case MapTickStats::PHASE_SESSIONS:
                    return MapTickStats::ACT_SESSION;
                case MapTickStats::PHASE_PLAYERS:
                    return MapTickStats::ACT_PLAYER_UPDATE;
                case MapTickStats::PHASE_NON_PLAYER:
                    return MapTickStats::ACT_OBJECT_UPDATE;
                case MapTickStats::PHASE_SEND_UPDATES:
                    return MapTickStats::ACT_SEND;
                case MapTickStats::PHASE_MOVE_LISTS:
                    return MapTickStats::ACT_MOVE_LISTS;
                case MapTickStats::PHASE_VISIBILITY:
                    return MapTickStats::ACT_RELOCATION_NOTIFY;
                case MapTickStats::PHASE_MAP_HOOKS:
                    return MapTickStats::ACT_MAP_HOOKS;
                default:
                    return MapTickStats::ACT_NONE;
            }
        }

        MapTickStats* _stats;
        MapTickStats::Phase _phase;
        MapTickStats::Clock::time_point _start;
        TerrainActivityScope _activity;
    };

    // Times one part of Player::Update; does nothing when stats is null or the tick does not time its players.
    class PlayerPartTimer
    {
    public:
        PlayerPartTimer(MapTickStats* stats, MapTickStats::PlayerPart part)
            : _stats(stats && stats->TimesPlayers() ? stats : nullptr), _part(part)
        {
            if (_stats)
                _start = MapTickStats::Clock::now();
        }

        ~PlayerPartTimer()
        {
            if (_stats)
                _stats->AddPlayerPart(_part, MapTickStats::Clock::now() - _start);
        }

        PlayerPartTimer(PlayerPartTimer const&) = delete;
        PlayerPartTimer& operator=(PlayerPartTimer const&) = delete;

    private:
        MapTickStats* _stats;
        MapTickStats::PlayerPart _part;
        MapTickStats::Clock::time_point _start;
    };

    // Times one player's session update and Player::Update inside a Map::Update loop (only counts the player when the
    // tick does not time its players). Zone and bot flag are read up front, so the player is not touched again after
    // its update.
    class PlayerTickTimer
    {
    public:
        PlayerTickTimer(MapTickStats* stats, Player const* player, bool countTick);
        ~PlayerTickTimer();

        void SessionDone();

        PlayerTickTimer(PlayerTickTimer const&) = delete;
        PlayerTickTimer& operator=(PlayerTickTimer const&) = delete;

    private:
        MapTickStats* _stats;
        uint32 _zoneId = 0;
        bool _bot = false;
        bool _countTick;
        bool _timed = false;
        MapTickStats::Clock::time_point _start;
        MapTickStats::Clock::time_point _sessionEnd;
    };

    // Begins a tick on construction and ends it on destruction, so every return path of Map::Update is counted.
    class MapTickScope
    {
    public:
        MapTickScope(MapTickStats* stats, bool fullTick) : _stats(stats)
        {
            if (_stats)
                _stats->BeginTick(fullTick);
        }

        ~MapTickScope()
        {
            if (_stats)
                _stats->EndTick();
        }

        MapTickScope(MapTickScope const&) = delete;
        MapTickScope& operator=(MapTickScope const&) = delete;

    private:
        MapTickStats* _stats;
    };
}

#endif // DC_MAP_TICK_STATS_H
