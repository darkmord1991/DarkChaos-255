/*
 * Dark Chaos - the layers of a continent (MapLayer.h): opens and closes them, chooses one for a player who arrives, and
 * moves players between them without a loading screen. The rules themselves are in MapLayerPolicy.h.
 *
 * Everything here runs on the world thread while no map is updated. A layer never touches another one, so its
 * creatures, fights and spells need no locks; all that connects two layers happens here.
 *
 * MapLayerMgr.cpp        settings, arrival, and how a player changes the layer
 * MapLayerCrowd.cpp      counting, opening and closing, groups, and which bots make room
 * MapLayerBelongings.cpp what a player has placed or summoned and takes along
 */

#ifndef DC_MAP_LAYER_MGR_H
#define DC_MAP_LAYER_MGR_H

#include "Define.h"
#include "Duration.h"
#include "MapLayer.h"
#include "MapLayerPolicy.h"
#include "ObjectGuid.h"
#include "Optional.h"
#include <array>
#include <deque>
#include <map>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

class Group;
class Map;
class MotionTransport;
class Player;
class Unit;

class AC_GAME_API MapLayerMgr
{
public:
    // Why a player cannot change the layer now. Keep BlockerTexts in MapLayerMgr.cpp in the same order.
    enum class Blocker : uint8
    {
        None,
        NotInWorld,     // logging in or out, or in a teleport
        Dead,           // the corpse stays in its layer, and a ghost has to find it
        Fight,          // any combat link of the player, a pet or a totem, also one the combat flag does not show
        AfterFight,
        Duel,
        Flight,
        Transport,
        Vehicle,
        Control,        // charmed or charming, seeing through other eyes, stunned, feared
        Held,           // a script needs the player here (Player::HoldLayer)
        Casting,
        Window,         // loot or trade
        Loot,           // a corpse nearby still holds loot for the player
        Portal,         // the player or somebody in the group has opened one nearby
        Scene,          // a scripted creature that the player has summoned would begin anew
        Seen,           // a bot that makes room would vanish before the eyes of a real player
        Notice,         // the player has just been told
        Loading,        // the other layer still loads the ground and creatures around the player

        Count
    };

    // Why a player changes the layer. Keep ReasonTexts in MapLayerMgr.cpp in the same order.
    enum class Reason : uint8
    {
        Order,          // game master
        Follow,         // to the player who summoned or was appeared to
        Place,          // something that only the first layer has: Wintergrasp, a world boss
        Group,
        Closing,        // a real player leaves a layer that closes
        Room,           // a bot leaves a full layer or one that closes
        Storm,          // stress test

        Count
    };

    struct LayerInfo
    {
        std::string name;
        bool isActive = true;       // takes arrivals; otherwise its bots are leaving
        DarkChaos::MapLayer::Population population;
        float tickMs = 0.0f;        // mean of the last whole minute
        float guidUse = 0.0f;
    };

    // What the interface of a real player shows. Layers count from 0 here.
    struct PlayerState
    {
        uint32 mapId = 0;
        uint32 layer = 0;
        uint32 layers = 1;                  // that take arrivals; 1 for a map without layers
        bool isClosing = false;             // the layer of the player takes no more arrivals
        bool isWaiting = false;             // a change is coming, and only then the rest says something
        uint32 to = 0;
        Reason reason = Reason::Order;
        Blocker blocker = Blocker::None;    // Notice while only the countdown runs
        Milliseconds timeLeft = 0ms;        // of the countdown
        bool mayGoNow = false;              // GoNow ends the countdown
    };

    struct Warning
    {
        Seconds time = 0s;                  // GameTime::GetGameTime
        std::string text;
    };

    using ChangeCounts = std::array<uint32, std::size_t(Reason::Count)>;

    static MapLayerMgr* instance();

    void LoadConfig();

    // Once at the start, after spawns and transports: loads the terrain of the maps that may get layers. From then on
    // the threads of the layers only read it.
    void Initialize();

    // After the map updates of every tick
    void Update();

    [[nodiscard]] bool IsEnabled() const { return _isReady; }

    // Layers open and close by the number of players. Otherwise only a game master opens them and moves players.
    [[nodiscard]] bool IsAutomatic() const { return _isAutomatic; }

    // 1 for a map without layers
    [[nodiscard]] uint32 GetMaxLayers(uint32 mapId) const;

    [[nodiscard]] uint32 GetMaxNewGridsPerTick() const { return _maxNewGridsPerTick; }

    // One more layer that takes arrivals, or nullptr when the map has all it may have
    Map* Open(uint32 mapId);

    // The last layer takes no more arrivals and its bots leave. It stays until shutdown and can be opened again.
    bool Close(uint32 mapId);

    // The layer for a player who comes to the map from somewhere else or logs in
    Map* SelectForArrival(Map* firstLayer, Player const* player);

    // Moves the player as soon as nothing blocks it. The choice also holds for later arrivals on this map.
    void Order(Player const* player, uint32 mapId, uint32 layer);
    void CancelOrder(ObjectGuid playerGuid);

    // The player is about to be brought to target, or wants to be where target is, and needs the same layer. Any
    // thread may call; without layers it does nothing.
    void Follow(Player const* player, Player const* target);

    // Stress test: so many random bots per tick change to a random other layer.
    void StartStorm(uint32 mapId, uint32 movesPerTick, Seconds duration);

    // Characters of the gameplay test harness have no client and count as bots. While they are kept, they come to the
    // first layer like real players, and neither they nor the bots in their group make room for others.
    void SetKeepsTesters(bool keeps) { _keepsTesters = keeps; }
    [[nodiscard]] bool KeepsTesters() const { return _keepsTesters; }

    // What the player waits for, or None. Changes nothing.
    [[nodiscard]] Blocker GetBlocker(Player const* player) const;
    [[nodiscard]] static char const* GetBlockerText(Blocker blocker);
    [[nodiscard]] static char const* GetReasonText(Reason reason);

    // "goes to 752#2, waits for ..." or an empty string
    [[nodiscard]] std::string DescribeOrder(ObjectGuid playerGuid) const;

    [[nodiscard]] PlayerState GetState(Player const* player) const;

    // The player does not want to wait for the end of the countdown. Everything else is waited for. False without one.
    bool GoNow(Player const* player);

    // The client of this player shows the changes itself (dc_addon_layers.cpp), so there are no chat lines.
    void SetShowsNotices(ObjectGuid playerGuid, bool shows);

    // The maps that may have layers
    [[nodiscard]] std::vector<uint32> GetMaps() const;

    [[nodiscard]] std::vector<LayerInfo> GetInfo(uint32 mapId) const;

    // Since the start of the server
    [[nodiscard]] ChangeCounts GetChanges(uint32 mapId) const;
    [[nodiscard]] Microseconds GetChangeTime() const { return _totalChangeTime; }

    // The newest 20, the last one at the end
    [[nodiscard]] std::deque<Warning> const& GetWarnings() const { return _warnings; }

    // Looks for players, pets, fights and ships in the wrong layer. Returns one line for each fault.
    std::vector<std::string> Verify() const;

    // The first layer always needs its ships, the others while they take players or have some.
    [[nodiscard]] bool NeedsShips(Map const* layer) const;

    // The layers that take arrivals; 1 for a map without layers
    [[nodiscard]] uint32 GetActiveLayers(uint32 mapId) const;

    // A player who came with the ship of another layer goes on with the same ship of the own layer. For the moment
    // between SetMap and AddPlayerToMap.
    static void BoardOwnShip(Player* player);

    // A creature that exists on the first layer only, such as a world boss. Whoever comes near it goes there. Scripts
    // add theirs at the start; those of DC.Layers.FirstLayerCreatures are there already.
    void AddFirstLayerCreature(uint32 entry) { _firstLayerCreatures.insert(entry); }
    [[nodiscard]] bool IsFirstLayerCreature(uint32 entry) const { return _firstLayerCreatures.contains(entry); }

private:
    struct Move
    {
        uint32 mapId = 0;
        uint32 from = 0;
        uint32 to = 0;
        uint32 players = 1;                 // so many will go: a group of bots follows its first one
        Reason reason = Reason::Order;
        Blocker blocker = Blocker::None;
        bool isBot = false;
        bool isReported = false;            // the log knows that it takes long
        Milliseconds start = 0ms;
        Milliseconds noticeEnd = 0ms;       // the player has been told and gets a moment
        Milliseconds fightEnd = 0ms;        // with the wait after it
        Milliseconds lastFight = 0ms;       // of a real player
        Milliseconds nextTry = 0ms;
        Milliseconds windowSince = 0ms;     // a loot or trade window has been open since then
        bool isReminded = false;            // of the end of a long notice
    };

    enum class MoveResult : uint8
    {
        Waits,
        Dropped,
        Changed
    };

    struct OrderedLayer
    {
        uint32 mapId = 0;
        uint32 layer = 0;
    };

    struct Visit
    {
        ObjectGuid target;
        Milliseconds end = 0ms;
    };

    struct RememberedLayer
    {
        uint32 layer = 0;
        Milliseconds lastSeen = 0ms;
    };

    // Changes to a group in a row
    struct Hops
    {
        uint32 count = 0;
        Milliseconds last = 0ms;
        Milliseconds lastPvP = 0ms;         // the last moment of a fight with a player
        bool isTold = false;                // that the next one has to wait
    };

    // Where something stands that only the first layer has
    struct Place
    {
        uint32 spawnId = 0;
        float x = 0.0f;
        float y = 0.0f;
    };

    struct UpdateTimeMark
    {
        Microseconds time = 0us;
        uint32 ticks = 0;
        float meanMs = 0.0f;
    };

    // Everything about one map that may have layers. The entries are made at the start and stay.
    struct Crowd
    {
        uint32 maxLayers = 1;
        uint32 active = 1;                  // so many of the layers that exist take arrivals
        DarkChaos::MapLayer::Limits limits;
        DarkChaos::MapLayer::Change wanted = DarkChaos::MapLayer::Change::None;
        Milliseconds wantedSince = 0ms;
        std::array<bool, DarkChaos::MapLayer::MAX_LAYERS> makesRoom{};
        std::array<uint32, DarkChaos::MapLayer::MAX_LAYERS> pendingRoom{};              // moves out of the layer
        std::array<std::unordered_set<uint32>, DarkChaos::MapLayer::MAX_LAYERS> seen;   // squares near real players
        std::array<Milliseconds, DarkChaos::MapLayer::MAX_LAYERS> closedAt{};           // of the layers that close
        DarkChaos::MapLayer::SlowWatch slowWatch;
        uint32 slowShare = 0;               // the map was slow with so many players per layer and got one more
        std::vector<Place> places;
        ChangeCounts changes{};             // of this minute
        ChangeCounts allChanges{};          // since the start
    };

    struct Storm
    {
        uint32 mapId = 0;
        uint32 movesPerTick = 0;
        Milliseconds end = 0ms;
        std::vector<ObjectGuid> bots;       // who may be moved, renewed every second
    };

    struct GroupFacts
    {
        bool hasRealPlayer = false;         // on any map
        bool hasRealPlayerHere = false;     // on this map
        bool hasKeptTester = false;         // on any map
        ObjectGuid first;                   // whom a group of bots follows on this map
        std::array<uint32, DarkChaos::MapLayer::MAX_LAYERS> players{};  // of the group, per layer
    };

    // A bot that may go to another layer without anybody missing it
    struct Candidate
    {
        Player const* bot;
        uint32 players;                     // see Move
    };

    MapLayerMgr() = default;

    // MapLayerMgr.cpp
    void ApplyLimits();
    static void AddMissingShips(Map* layer);
    void WakeClosedLayer(Map* layer) const;
    void Warn(std::string const& text);
    void Tell(Player const* player, std::string const& text) const;
    void TellNotice(Player const* player, Move const& move) const;
    void ProcessFollows();
    void FollowNow(ObjectGuid playerGuid, ObjectGuid targetGuid);
    [[nodiscard]] Optional<uint32> GetVisitedLayer(ObjectGuid playerGuid, uint32 mapId) const;
    uint32 ChooseForArrival(Player const* player, uint32 mapId, Crowd const& crowd) const;
    [[nodiscard]] bool HasOrder(ObjectGuid playerGuid, uint32 mapId) const;
    [[nodiscard]] bool IsKeptTester(Player const* player) const;
    void AddMove(Player const* player, uint32 mapId, uint32 to, Reason reason);
    [[nodiscard]] bool IsNeedless(ObjectGuid playerGuid, Player const* player, Move const& move) const;
    void UpdateMoves();
    MoveResult UpdateMove(ObjectGuid playerGuid, Move& move);
    void UpdatePetReturns();
    static bool HasFight(Unit const* unit, bool& isPvP);
    static bool HasFightWithPets(Player const* player, bool& isPvP);
    static Blocker GetUnfinished(Player* player, Move const& move);
    static bool ChangeLayer(Player* player, Map* to, bool takesBelongings);

    // MapLayerCrowd.cpp
    void UpdateCrowd(uint32 mapId, Crowd& crowd);
    void UpdateCrowds();
    void OpenOrClose(uint32 mapId, Crowd& crowd);
    void LoadPlaces();
    void LookAtRealPlayer(Player const* player, Crowd& crowd);
    void LeaveClosedLayer(Player const* player, Crowd const& crowd);
    [[nodiscard]] static bool IsInBattlefield(Player const* player);
    [[nodiscard]] static bool IsAtPlace(Player const* player, Crowd const& crowd);
    [[nodiscard]] static DarkChaos::MapLayer::Limits GetLimits(Crowd const& crowd);
    void UpdateTimes();
    GroupFacts GatherGroup(uint32 mapId, Group* group);
    void MakeRoom(uint32 mapId, uint32 layer, uint32 count, std::vector<uint32>& expected,
        std::vector<Candidate>& bots);
    void UpdateStorm();
    void ForgetOld();
    void ReportMinute();
    void ReportCrowd(uint32 mapId, Crowd const& crowd) const;
    void ReportLastPlayers(uint32 mapId, Crowd const& crowd) const;
    [[nodiscard]] bool IsSeen(Player const* player, Crowd const& crowd) const;
    [[nodiscard]] Milliseconds GetHopEnd(ObjectGuid playerGuid) const;

    bool _isEnabled = false;
    bool _isReady = false;                          // Initialize ran with layers on
    bool _isAutomatic = false;
    bool _keepsTesters = true;
    std::map<uint32, Crowd> _crowds;                // by map id
    DarkChaos::MapLayer::Limits _limits;
    std::vector<uint32> _hopWaits;                  // minutes
    uint32 _maxMovesPerTick = 25;
    uint32 _maxNewGridsPerTick = 4;
    Milliseconds _afterFight = 5s;
    Milliseconds _afterPvP = 30s;
    Milliseconds _arrivalGrace = 3s;
    Milliseconds _openHold = 60s;
    Milliseconds _closeHold = 30min;
    Milliseconds _closeNotice = 10min;
    Milliseconds _groupAfterPvP = 30min;
    Milliseconds _rememberTime = 30min;
    float _openAtTick = 0.0f;               // ms, 0 = never
    Milliseconds _verifyInterval = 60s;
    Milliseconds _nextVerify = 0ms;
    Milliseconds _nextCrowd = 0ms;
    Milliseconds _nextReport = 0ms;

    // Player and target. A wish waits here because scripts may have it in the middle of a change.
    std::mutex _followsLock;
    std::vector<std::pair<ObjectGuid, ObjectGuid>> _follows;

    std::unordered_map<ObjectGuid, OrderedLayer> _orders;
    std::unordered_map<ObjectGuid, Visit> _visits;
    std::map<std::pair<ObjectGuid, uint32>, RememberedLayer> _remembered;   // real players, by map id
    std::unordered_map<ObjectGuid, Hops> _hops;                             // real players
    std::map<ObjectGuid, Move> _moves;              // sorted, so every run does the same in the same order
    std::unordered_set<ObjectGuid> _groupMoves;     // the players who are in the wrong layer for their group now
    std::unordered_set<ObjectGuid> _placePlayers;   // real players near something that only the first layer has
    std::unordered_set<ObjectGuid> _noticeClients;  // see SetShowsNotices
    std::unordered_set<uint32> _firstLayerCreatures;
    bool _hasPlaces = false;                        // LoadPlaces ran
    std::map<ObjectGuid, Milliseconds> _petReturns; // players whose pet comes back at that time
    Optional<Storm> _storm;
    std::map<std::pair<uint32, uint32>, UpdateTimeMark> _updateTimes;       // of all continents, by map id and layer
    std::deque<Warning> _warnings;
    Microseconds _totalChangeTime = 0us;

    // Of this minute, for the summary
    Microseconds _changeTime = 0us;
    Microseconds _longestChanges = 0us;     // in one tick
    uint32 _minutes = 0;
};

#define sMapLayerMgr MapLayerMgr::instance()

#endif
