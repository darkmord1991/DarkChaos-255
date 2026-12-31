/*
 * Dark Chaos - the layers of a continent (MapLayerMgr.h): settings, arrival, and how a player changes the layer
 */

#include "MapLayerMgr.h"
#include "Chat.h"
#include "CombatManager.h"
#include "Config.h"
#include "Corpse.h"
#include "Creature.h"
#include "DBCStores.h"
#include "GameTime.h"
#include "GameplayTestActor.h"
#include "GossipDef.h"
#include "Group.h"
#include "GroupReference.h"
#include "Log.h"
#include "Map.h"
#include "MapLayer.h"
#include "MapLayerBelongings.h"
#include "MapMgr.h"
#include "MapThread.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "StringFormat.h"
#include "TC9Sidecar.h"
#include "Timer.h"
#include "Transport.h"
#include "UpdateData.h"
#include "Vehicle.h"
#include "WorldPacket.h"
#include "WorldSession.h"
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <mutex>

namespace
{
    constexpr std::array<char const*, std::size_t(MapLayerMgr::Blocker::Count)> BlockerTexts =
    {
        "nothing", "the player to be in the world", "the player to be alive", "the end of the fight",
        "the time after the fight", "the end of the duel", "the end of the flight", "the player to leave the lift or ship",
        "the player to leave the vehicle", "the player to have control again", "a script that needs the player here",
        "the end of the cast", "the loot or trade window", "the loot of a corpse nearby", "the open portal nearby",
        "the end of a scene with a summoned creature", "real players nearby to look away", "the moment after the notice",
        "the other layer to load the place"
    };

    constexpr std::array<char const*, std::size_t(MapLayerMgr::Reason::Count)> ReasonTexts =
    {
        "order", "follow", "place", "group", "closing", "room", "storm"
    };

    // "No zone" for Map::UpdatePlayerZoneStats, same value as MAP_INVALID_ZONE in Map.cpp
    constexpr uint32 NO_ZONE = 0xFFFFFFFF;

    // The pet is saved when it leaves and loaded when it returns, by different database threads.
    constexpr Milliseconds PET_RETURN_DELAY = 1s;

    // An open loot or trade window holds the player this long, then it is closed.
    constexpr Milliseconds WINDOW_WAIT = 10s;

    // Loot stays in its layer, so somebody who goes to a group may take it first: so long after the fight, so near.
    constexpr Milliseconds LOOT_WAIT = 60s;
    constexpr float LOOT_RANGE = 50.0f;

    // A portal stands for one minute, a scene of a quest may take longer. After this time they come along.
    constexpr Milliseconds SUMMON_WAIT = 2min;

    // A real player is told this long before a change that nobody ordered, and once more before the end of a long notice.
    constexpr Milliseconds NOTICE = 3s;
    constexpr Milliseconds PLACE_NOTICE = 5s;
    constexpr Milliseconds REMINDER = 10s;

    // Two ships with the same guid may be this far apart in time. More is a fault.
    constexpr int32 MAX_SHIP_LAG = 1000;

    constexpr std::size_t MAX_WARNINGS = 20;

    // A bot that has to wait is asked again after this time.
    constexpr Milliseconds BOT_RETRY = 250ms;

    // A bot that cannot make room within this time stays, and another one goes.
    constexpr Milliseconds ROOM_PATIENCE = 60s;

    // Bots stop changing for this tick when it has taken so long.
    constexpr Microseconds MAX_CHANGE_TIME = 5ms;

    // A move that somebody waits for goes to the log after this time.
    constexpr Milliseconds LONG_WAIT = 10min;

    // How long somebody who is summoned to another map may take to arrive
    constexpr Milliseconds VISIT_TIME = 30s;

    // Ships and zeppelins; not the lifts, which are spawned like any other object.
    std::vector<MotionTransport*> GetShips(Map const* firstLayer)
    {
        std::vector<MotionTransport*> ships;
        for (Transport* transport : firstLayer->GetAllTransports())
            if (MotionTransport* ship = transport->ToMotionTransport())
                ships.push_back(ship);

        return ships;
    }

    bool IsForSomebody(MapLayerMgr::Reason reason)
    {
        return reason != MapLayerMgr::Reason::Room && reason != MapLayerMgr::Reason::Storm;
    }

    // Changes that the rules want and not a person: they are announced and leave time for loot.
    bool IsByRule(MapLayerMgr::Reason reason)
    {
        return reason == MapLayerMgr::Reason::Place || reason == MapLayerMgr::Reason::Group ||
            reason == MapLayerMgr::Reason::Closing;
    }

    // "layer 2 of Pandaria"
    std::string DescribeLayer(Player const* player, uint32 mapId, uint32 layer)
    {
        MapEntry const* entry = sMapStore.LookupEntry(mapId);
        return Acore::StringFormat("layer {} of {}", layer + 1,
            entry ? entry->name[player->GetSession()->GetSessionDbcLocale()] : "this map");
    }

    // The client forgets everything around the player and keeps the own character.
    void SendOutOfView(Player* player)
    {
        UpdateData data;
        if (VisibleWorldObjectsMap const* objects = player->GetObjectVisibilityContainer().GetVisibleWorldObjectsMap())
            for (auto const& [guid, object] : *objects)
                data.AddOutOfRangeGUID(guid);

        if (!data.HasData())
            return;

        WorldPacket packet;
        data.BuildPacket(packet);
        player->SendDirectMessage(&packet);
    }

    bool MayLoot(Player* player, Creature const* creature)
    {
        if (player->isAllowedToLoot(creature))
            return true;

        // Who joins a group after the kill may still open the corpse (Player::SendLoot).
        Loot const& loot = creature->loot;
        return creature->isDead() && creature->HasDynamicFlag(UNIT_DYNFLAG_LOOTABLE) &&
            creature->GetLootRecipientGUID() == player->GetGUID() && !creature->GetLootRecipientGroup() &&
            !loot.isLooted() && (loot.hasItemForAll() || loot.hasItemFor(player));
    }

    bool HasLootNearby(Player* player)
    {
        VisibleWorldObjectsMap const* objects = player->GetObjectVisibilityContainer().GetVisibleWorldObjectsMap();
        return objects && std::any_of(objects->begin(), objects->end(), [player](auto const& entry)
        {
            Creature const* creature = entry.second->ToCreature();
            return creature && creature->IsWithinDist(player, LOOT_RANGE) && MayLoot(player, creature);
        });
    }

    void CloseWindows(Player* player)
    {
        if (ObjectGuid const lootGuid = player->GetLootGUID())
            player->GetSession()->DoLootRelease(lootGuid);

        if (player->GetTradeData())
            player->TradeCancel(true);
    }

    template<class Action>
    void ForPlayerAndPets(Player const* player, Action&& action)
    {
        action(player);
        for (Unit const* controlled : player->m_Controlled)
            action(controlled);

        for (uint8 slot = SUMMON_SLOT_TOTEM_FIRE; slot < MAX_TOTEM_SLOT; ++slot)
            if (Creature const* totem = player->GetMap()->GetCreature(player->m_SummonSlot[slot]))
                action(totem);
    }
}

MapLayerMgr* MapLayerMgr::instance()
{
    static MapLayerMgr instance;
    return &instance;
}

void MapLayerMgr::LoadConfig()
{
    // The maps are read at the start only: their terrain has to be complete before a second thread reads it.
    if (!_isReady)
        _isEnabled = sConfigMgr->GetOption<bool>("DC.Layers.Enable", false);

    _isAutomatic = sConfigMgr->GetOption<bool>("DC.Layers.Auto", false);
    _limits.openAt = sConfigMgr->GetOption<uint32>("DC.Layers.OpenAtPlayers", 1300);
    _limits.hardMax = sConfigMgr->GetOption<uint32>("DC.Layers.HardMax", 1500);
    _limits.realPlayers = sConfigMgr->GetOption<uint32>("DC.Layers.RealPlayersPerLayer", 1200);
    _limits.target = sConfigMgr->GetOption<uint32>("DC.Layers.TargetPlayers", 900);
    if (!_limits.target || _limits.target > _limits.realPlayers || _limits.target > _limits.openAt ||
        _limits.openAt > _limits.hardMax)
    {
        // Layers would open and close for ever.
        LOG_ERROR("dc.layers", "DC.Layers: TargetPlayers has to be above 0 and not above RealPlayersPerLayer or "
            "OpenAtPlayers, and OpenAtPlayers not above HardMax. The defaults are used.");
        _limits = {};
    }

    std::string errors;
    _hopWaits = DarkChaos::MapLayer::ParseNumbers(
        sConfigMgr->GetOption<std::string>("DC.Layers.HopWaitMinutes", "1,2,5,10"), errors);
    if (!errors.empty())
        LOG_ERROR("dc.layers", "DC.Layers.HopWaitMinutes: cannot read {}.", errors);
    errors.clear();

    _openHold = Seconds(sConfigMgr->GetOption<uint32>("DC.Layers.OpenHoldSec", 60));
    _closeHold = Minutes(sConfigMgr->GetOption<uint32>("DC.Layers.CloseHoldMinutes", 30));
    _closeNotice = Minutes(sConfigMgr->GetOption<uint32>("DC.Layers.CloseNoticeMinutes", 10));
    _groupAfterPvP = Minutes(sConfigMgr->GetOption<uint32>("DC.Layers.GroupAfterPvPMinutes", 30));
    _openAtTick = sConfigMgr->GetOption<float>("DC.Layers.OpenAtTickMs", 20.0f);
    _rememberTime = Minutes(sConfigMgr->GetOption<uint32>("DC.Layers.RememberMinutes", 30));
    _maxMovesPerTick = std::max<uint32>(sConfigMgr->GetOption<uint32>("DC.Layers.MaxMovesPerTick", 25), 1);
    _maxNewGridsPerTick = std::max<uint32>(sConfigMgr->GetOption<uint32>("DC.Layers.MaxNewGridsPerTick", 4), 1);
    _afterFight = Milliseconds(sConfigMgr->GetOption<uint32>("DC.Layers.AfterCombatMs", 5000));
    _afterPvP = Milliseconds(sConfigMgr->GetOption<uint32>("DC.Layers.AfterPvPMs", 30000));
    _arrivalGrace = Milliseconds(sConfigMgr->GetOption<uint32>("DC.Layers.ArrivalGraceMs", 3000));
    _verifyInterval = Seconds(sConfigMgr->GetOption<uint32>("DC.Layers.VerifyIntervalSec", 60));

    std::vector<uint32> const firstLayerCreatures = DarkChaos::MapLayer::ParseNumbers(
        sConfigMgr->GetOption<std::string>("DC.Layers.FirstLayerCreatures",
            "6109,14887,14888,14889,14890,17711,18728,3714887"), errors);
    if (!errors.empty())
        LOG_ERROR("dc.layers", "DC.Layers.FirstLayerCreatures: cannot read {}.", errors);
    if (!_isReady)
        _firstLayerCreatures.insert(firstLayerCreatures.begin(), firstLayerCreatures.end());

    if (_isReady)
        ApplyLimits();
}

void MapLayerMgr::ApplyLimits()
{
    std::string errors;
    std::map<uint32, DarkChaos::MapLayer::Limits> const perMap = DarkChaos::MapLayer::ParseLimits(
        sConfigMgr->GetOption<std::string>("DC.Layers.Limits", ""), _limits, errors);
    if (!errors.empty())
        LOG_ERROR("dc.layers", "DC.Layers.Limits: cannot read {}. Expected is map:open:target.", errors);

    for (auto& [mapId, crowd] : _crowds)
    {
        auto const itr = perMap.find(mapId);
        crowd.limits = itr != perMap.end() ? itr->second : _limits;
        LOG_INFO("dc.layers",
            "Map {}: up to {} layers{}, one more above {} players for {} s or at {}, one less when {} on each are enough.",
            mapId, crowd.maxLayers, _isAutomatic ? "" : " by command only", crowd.limits.openAt,
            std::chrono::duration_cast<Seconds>(_openHold).count(), crowd.limits.hardMax, crowd.limits.target);
    }
}

void MapLayerMgr::Initialize()
{
    if (!_isEnabled)
        return;

    if (sToCloud9Sidecar->ClusterModeEnabled())
    {
        LOG_ERROR("dc.layers", "Layers stay off: a cluster sends players to a server by the map id alone.");
        return;
    }

    std::string errors;
    std::map<uint32, uint32> const maps = DarkChaos::MapLayer::ParseMaps(
        sConfigMgr->GetOption<std::string>("DC.Layers.Maps", ""), errors);
    if (!errors.empty())
        LOG_ERROR("dc.layers", "DC.Layers.Maps: cannot read {}. Expected is map:layers with 1 to {} layers.", errors,
            DarkChaos::MapLayer::MAX_LAYERS);

    for (auto const& [mapId, layers] : maps)
    {
        MapEntry const* entry = sMapStore.LookupEntry(mapId);
        if (!entry || entry->Instanceable())
        {
            LOG_ERROR("dc.layers", "DC.Layers.Maps: map {} is no continent.", mapId);
            continue;
        }

        if (layers == 1)
            continue;

        uint32 const start = getMSTime();
        sMapMgr->CreateBaseMap(mapId)->CreateAllGrids();
        _crowds[mapId].maxLayers = layers;
        LOG_INFO("dc.layers", "Map {} can have {} layers, terrain loaded in {} ms.", mapId, layers,
            GetMSTimeDiffToNow(start));
    }

    _isReady = !_crowds.empty();
    if (_isReady)
        ApplyLimits();
}

uint32 MapLayerMgr::GetMaxLayers(uint32 mapId) const
{
    auto const itr = _crowds.find(mapId);
    return itr != _crowds.end() ? itr->second.maxLayers : 1;
}

Map* MapLayerMgr::Open(uint32 mapId)
{
    auto const itr = _crowds.find(mapId);
    if (!_isReady || itr == _crowds.end() || itr->second.active >= itr->second.maxLayers)
        return nullptr;

    // One that was closed before is still there.
    Crowd& crowd = itr->second;
    Map* layer = sMapMgr->FindLayer(mapId, crowd.active);
    if (!layer)
        layer = sMapMgr->AddLayer(mapId);

    ++crowd.active;
    crowd.wanted = DarkChaos::MapLayer::Change::None;
    crowd.slowWatch.Reset();
    AddMissingShips(layer);

    // Those who were about to leave it stay (IsNeedless).
    for (auto const& [guid, move] : _moves)
        if (move.reason == Reason::Closing && move.mapId == mapId && move.from == layer->GetLayer())
            if (Player const* player = ObjectAccessor::FindConnectedPlayer(guid))
                Tell(player, "This layer stays open, and you stay here.");

    LOG_INFO("dc.layers", "Layer {} is open.", DarkChaos::MapLayer::Name(layer));
    return layer;
}

bool MapLayerMgr::Close(uint32 mapId)
{
    auto const itr = _crowds.find(mapId);
    if (itr == _crowds.end() || itr->second.active <= 1)
        return false;

    Crowd& crowd = itr->second;
    --crowd.active;
    crowd.wanted = DarkChaos::MapLayer::Change::None;
    crowd.closedAt[crowd.active] = GameTime::GetGameTimeMS();
    crowd.slowShare = 0;
    crowd.slowWatch.Reset();

    Map const* layer = sMapMgr->FindLayer(mapId, crowd.active);
    LOG_INFO("dc.layers", "Layer {} takes no more players, its bots leave and its {} real players get {} minutes.",
        DarkChaos::MapLayer::Name(layer), layer->GetPopulation().realPlayers,
        std::chrono::duration_cast<Minutes>(_closeNotice).count());
    return true;
}

void MapLayerMgr::AddMissingShips(Map* layer)
{
    for (MotionTransport* ship : GetShips(sMapMgr->FindLayer(layer->GetId(), 0)))
        ship->AddLayerShip(layer);
}

// A closed layer without players loses each ship that goes to another map (NeedsShips). Now somebody comes back to it.
void MapLayerMgr::WakeClosedLayer(Map* layer) const
{
    if (layer->GetLayer() >= GetActiveLayers(layer->GetId()) && !layer->HavePlayers())
        AddMissingShips(layer);
}

bool MapLayerMgr::NeedsShips(Map const* layer) const
{
    return layer->GetLayer() < GetActiveLayers(layer->GetId()) || layer->HavePlayers();
}

uint32 MapLayerMgr::GetActiveLayers(uint32 mapId) const
{
    auto const itr = _crowds.find(mapId);
    return itr != _crowds.end() ? itr->second.active : 1;
}

std::vector<uint32> MapLayerMgr::GetMaps() const
{
    std::vector<uint32> maps;
    for (auto const& [mapId, crowd] : _crowds)
        maps.push_back(mapId);

    return maps;
}

MapLayerMgr::ChangeCounts MapLayerMgr::GetChanges(uint32 mapId) const
{
    auto const itr = _crowds.find(mapId);
    return itr != _crowds.end() ? itr->second.allChanges : ChangeCounts();
}

void MapLayerMgr::BoardOwnShip(Player* player)
{
    Map* map = player->GetMap();
    Transport* transport = player->GetTransport();
    MotionTransport* ship = transport ? transport->ToMotionTransport() : nullptr;
    if (!ship || ship->FindMap() == map || ship->GetMapId() != map->GetId())
        return;

    // Without one the player leaves the ship on arrival, as after every teleport that went wrong.
    if (Transport* own = map->GetTransport(ship->GetGUID()))
        ship->HandOver(player, own->ToMotionTransport());
}

Map* MapLayerMgr::SelectForArrival(Map* firstLayer, Player const* player)
{
    uint32 const mapId = firstLayer->GetId();
    std::vector<Map*> const& others = sMapMgr->GetLayers(mapId);
    if (others.empty() || !player)
        return firstLayer;

    // Reads the corpses and players of all layers, so no map thread may ask.
    if (DarkChaos::MapThread::IsWorker())
    {
        DarkChaos::MapThread::CheckWorldThread(DarkChaos::MapThread::Place::LayerChoice);
        return firstLayer;
    }

    for (Map* layer : others)
        if (layer->GetCorpseByPlayer(player->GetGUID()))
        {
            WakeClosedLayer(layer);
            return layer;
        }

    if (firstLayer->GetCorpseByPlayer(player->GetGUID()))
        return firstLayer;

    // The wish may be a moment old: a bot arrives in the same tick in which it is summoned.
    ProcessFollows();

    // Who comes by ship stays on it. At a login the ship is that of the first layer and says nothing.
    Transport const* ship = player->FindMap() ? player->GetTransport() : nullptr;
    uint32 number = 0;
    if (HasOrder(player->GetGUID(), mapId))
        number = _orders.at(player->GetGUID()).layer;
    else if (ship && ship->FindMap() && ship->GetMapId() == mapId)
        number = ship->FindMap()->GetLayer();
    else if (Optional<uint32> const visited = GetVisitedLayer(player->GetGUID(), mapId))
        number = *visited;
    else if (_isAutomatic)
        number = ChooseForArrival(player, mapId, _crowds.at(mapId));

    Map* layer = sMapMgr->FindLayer(mapId, number);
    if (!layer)
        return firstLayer;

    WakeClosedLayer(layer);
    return layer;
}

Optional<uint32> MapLayerMgr::GetVisitedLayer(ObjectGuid playerGuid, uint32 mapId) const
{
    if (auto const itr = _visits.find(playerGuid); itr != _visits.end() && GameTime::GetGameTimeMS() < itr->second.end)
        if (Player const* target = ObjectAccessor::FindConnectedPlayer(itr->second.target))
            if (Map const* map = target->FindMap(); map && map->GetId() == mapId)
                return map->GetLayer();

    return {};
}

uint32 MapLayerMgr::ChooseForArrival(Player const* player, uint32 mapId, Crowd const& crowd) const
{
    Milliseconds const now = GameTime::GetGameTimeMS();
    ObjectGuid const guid = player->GetGUID();
    bool const isBot = player->GetSession()->IsBot();

    Optional<uint32> remembered;
    if (!isBot)
        if (auto const itr = _remembered.find({ guid, mapId }); itr != _remembered.end() &&
            now - itr->second.lastSeen <= _rememberTime && itr->second.layer < crowd.active)
            remembered = itr->second.layer;

    // The group, but a real player does not go to bots: they come along.
    if (Group const* group = player->GetGroup())
    {
        std::vector<DarkChaos::MapLayer::Member> members;
        for (GroupReference const* itr = group->GetFirstMember(); itr; itr = itr->next())
        {
            Player const* member = itr->GetSource();
            if (!member || member == player || !member->FindMap() || member->GetMapId() != mapId)
                continue;

            bool const isRealPlayer = !member->GetSession()->IsBot();
            if (isBot || isRealPlayer)
                members.push_back({ .layer = member->GetMap()->GetLayer(), .isRealPlayer = isRealPlayer,
                    .isLeader = group->IsLeader(member->GetGUID()) });
        }

        if (!members.empty())
        {
            uint32 const layer = DarkChaos::MapLayer::ChooseGroupLayer(members);
            if (!remembered || layer == *remembered || now >= GetHopEnd(guid))
                return layer;
        }
    }

    if (remembered)
        return *remembered;

    std::vector<DarkChaos::MapLayer::Population> populations;
    std::vector<uint32> players;
    for (uint32 layer = 0; layer < crowd.active; ++layer)
    {
        populations.push_back(sMapMgr->FindLayer(mapId, layer)->GetPopulation());
        players.push_back(populations.back().All());
    }

    return isBot && !IsKeptTester(player) ? DarkChaos::MapLayer::ChooseForBot(players)
        : DarkChaos::MapLayer::ChooseForRealPlayer(populations, GetLimits(crowd));
}

bool MapLayerMgr::HasOrder(ObjectGuid playerGuid, uint32 mapId) const
{
    auto const itr = _orders.find(playerGuid);
    return itr != _orders.end() && itr->second.mapId == mapId;
}

bool MapLayerMgr::IsKeptTester(Player const* player) const
{
    return _keepsTesters && DC::GameplayTest::IsGameplayTestActor(player);
}

void MapLayerMgr::Order(Player const* player, uint32 mapId, uint32 layer)
{
    _orders[player->GetGUID()] = { mapId, layer };
    AddMove(player, mapId, layer, Reason::Order);
}

void MapLayerMgr::CancelOrder(ObjectGuid playerGuid)
{
    _orders.erase(playerGuid);
    if (auto const itr = _moves.find(playerGuid); itr != _moves.end() && itr->second.reason == Reason::Order)
        _moves.erase(itr);
}

void MapLayerMgr::Follow(Player const* player, Player const* target)
{
    if (!_isReady || !player || !target || player == target)
        return;

    std::lock_guard<std::mutex> const lock(_followsLock);
    _follows.emplace_back(player->GetGUID(), target->GetGUID());
}

void MapLayerMgr::ProcessFollows()
{
    std::vector<std::pair<ObjectGuid, ObjectGuid>> follows;
    {
        std::lock_guard<std::mutex> const lock(_followsLock);
        follows.swap(_follows);
    }

    for (auto const& [playerGuid, targetGuid] : follows)
        FollowNow(playerGuid, targetGuid);
}

void MapLayerMgr::FollowNow(ObjectGuid playerGuid, ObjectGuid targetGuid)
{
    Player const* player = ObjectAccessor::FindConnectedPlayer(playerGuid);
    Player const* target = ObjectAccessor::FindConnectedPlayer(targetGuid);
    Map const* to = target ? target->FindMap() : nullptr;
    if (!player || !to || sMapMgr->GetLayers(to->GetId()).empty())
        return;

    // The last wish counts, also after an order.
    if (HasOrder(playerGuid, to->GetId()))
        CancelOrder(playerGuid);

    _visits[playerGuid] = { targetGuid, GameTime::GetGameTimeMS() + VISIT_TIME };
    if (player->GetMapId() == to->GetId() && player->FindMap() != to)
        AddMove(player, to->GetId(), to->GetLayer(), Reason::Follow);
}

void MapLayerMgr::AddMove(Player const* player, uint32 mapId, uint32 to, Reason reason)
{
    auto const [itr, isNew] = _moves.try_emplace(player->GetGUID());
    Move& move = itr->second;
    if (!isNew && (move.reason < reason || (move.reason == reason && move.mapId == mapId && move.to == to)))
        return;

    Milliseconds const now = GameTime::GetGameTimeMS();
    move = Move();
    move.mapId = mapId;
    move.from = player->FindMap() ? player->FindMap()->GetLayer() : 0;
    move.to = to;
    move.reason = reason;
    move.isBot = player->GetSession()->IsBot();
    move.start = now;
    if (move.isBot || !IsByRule(reason))
        return;

    // Who comes to a layer that closes later than the others still gets a moment.
    move.noticeEnd = now + (reason == Reason::Place ? PLACE_NOTICE : NOTICE);
    if (reason == Reason::Closing)
        move.noticeEnd = std::max(now + 1min, _crowds.at(mapId).closedAt[move.from] + _closeNotice);

    TellNotice(player, move);
}

void MapLayerMgr::Tell(Player const* player, std::string const& text) const
{
    if (!_noticeClients.contains(player->GetGUID()))
        ChatHandler(player->GetSession()).SendSysMessage(text);
}

void MapLayerMgr::TellNotice(Player const* player, Move const& move) const
{
    std::string const to = DescribeLayer(player, move.mapId, move.to);
    Milliseconds const timeLeft = move.noticeEnd - GameTime::GetGameTimeMS();
    constexpr char const* AS_SOON_AS = "You go there as soon as no fight, cast or flight holds you. Loot stays here, so "
        "you get up to a minute for corpses nearby.";
    if (move.reason == Reason::Group)
        Tell(player, Acore::StringFormat("Your group is on {}. {}", to, AS_SOON_AS));
    else if (move.reason == Reason::Place)
        Tell(player, Acore::StringFormat("What happens here is on {} only. {}", to, AS_SOON_AS));
    else if (timeLeft > 1min)
        Tell(player, Acore::StringFormat("There are few players left, so this layer closes. You go to {} in {} minutes.",
            to, std::chrono::duration_cast<Minutes>(timeLeft + 30s).count()));
    else
        Tell(player, Acore::StringFormat("This layer closes. You go to {} in {} seconds, or after your fight.", to,
            std::chrono::duration_cast<Seconds>(timeLeft + 999ms).count()));
}

MapLayerMgr::PlayerState MapLayerMgr::GetState(Player const* player) const
{
    PlayerState state;
    Map const* map = player->FindMap();
    if (!map)
        return state;

    state.mapId = map->GetId();
    state.layer = map->GetLayer();
    state.layers = GetActiveLayers(state.mapId);
    state.isClosing = state.layer >= state.layers;

    auto const itr = _moves.find(player->GetGUID());
    if (itr == _moves.end() || itr->second.mapId != state.mapId)
        return state;

    Move const& move = itr->second;
    state.isWaiting = true;
    state.to = move.to;
    state.reason = move.reason;
    state.blocker = move.blocker;
    state.timeLeft = std::max(move.noticeEnd - GameTime::GetGameTimeMS(), 0ms);
    state.mayGoNow = state.timeLeft > 0ms;
    return state;
}

bool MapLayerMgr::GoNow(Player const* player)
{
    auto const itr = _moves.find(player->GetGUID());
    if (itr == _moves.end() || itr->second.noticeEnd <= GameTime::GetGameTimeMS())
        return false;

    // The waits for what the player wants to finish count from here.
    itr->second.noticeEnd = GameTime::GetGameTimeMS();
    return true;
}

void MapLayerMgr::SetShowsNotices(ObjectGuid playerGuid, bool shows)
{
    if (shows)
        _noticeClients.insert(playerGuid);
    else
        _noticeClients.erase(playerGuid);
}

void MapLayerMgr::Warn(std::string const& text)
{
    // The self-check finds the same fault again every minute.
    Seconds const now = GameTime::GetGameTime();
    auto const itr = std::ranges::find(_warnings, text, &Warning::text);
    if (itr != _warnings.end())
        _warnings.erase(itr);

    _warnings.push_back({ now, text });
    if (_warnings.size() > MAX_WARNINGS)
        _warnings.pop_front();
}

char const* MapLayerMgr::GetBlockerText(Blocker blocker)
{
    return BlockerTexts[static_cast<std::size_t>(blocker)];
}

char const* MapLayerMgr::GetReasonText(Reason reason)
{
    return ReasonTexts[static_cast<std::size_t>(reason)];
}

std::string MapLayerMgr::DescribeOrder(ObjectGuid playerGuid) const
{
    if (auto const itr = _moves.find(playerGuid); itr != _moves.end())
        return Acore::StringFormat("goes to {} ({}), waits for {}", DarkChaos::MapLayer::Name(itr->second.mapId,
            DarkChaos::MapLayer::ToInstanceId(itr->second.to)), GetReasonText(itr->second.reason),
            GetBlockerText(itr->second.blocker));

    if (auto const itr = _orders.find(playerGuid); itr != _orders.end())
        return Acore::StringFormat("ordered to {}", DarkChaos::MapLayer::Name(itr->second.mapId,
            DarkChaos::MapLayer::ToInstanceId(itr->second.layer)));

    return {};
}

void MapLayerMgr::Update()
{
    if (!_isReady)
        return;

    Milliseconds const now = GameTime::GetGameTimeMS();
    if (now >= _nextCrowd)
    {
        _nextCrowd = now + 1s;
        UpdateCrowds();
    }

    ProcessFollows();
    UpdateStorm();
    UpdateMoves();
    UpdatePetReturns();

    if (now >= _nextReport)
    {
        _nextReport = now + 1min;
        UpdateTimes();
        ReportMinute();
        ForgetOld();
    }

    if (_verifyInterval == 0ms || now < _nextVerify)
        return;

    _nextVerify = now + _verifyInterval;
    for (std::string const& fault : Verify())
    {
        LOG_ERROR("dc.layers", "Self-check: {}", fault);
        Warn(fault);
    }
}

void MapLayerMgr::UpdateMoves()
{
    if (_moves.empty())
        return;

    uint32 const maxBots = std::max(_maxMovesPerTick, _storm ? _storm->movesPerTick : 0);
    TimePoint const start = std::chrono::steady_clock::now();
    auto getTime = [start]
    {
        return std::chrono::duration_cast<Microseconds>(std::chrono::steady_clock::now() - start);
    };

    // Real players first, then as many bots as fit into the tick
    uint32 changes = 0;
    uint32 botChanges = 0;
    for (bool const isBot : { false, true })
    {
        for (auto itr = _moves.begin(); itr != _moves.end();)
        {
            if (itr->second.isBot != isBot)
            {
                ++itr;
                continue;
            }

            if (isBot && (botChanges >= maxBots || getTime() >= MAX_CHANGE_TIME))
                break;

            MoveResult const result = UpdateMove(itr->first, itr->second);
            if (result == MoveResult::Changed)
            {
                ++changes;
                botChanges += isBot ? 1 : 0;
            }

            itr = result == MoveResult::Waits ? std::next(itr) : _moves.erase(itr);
        }
    }

    if (changes)
    {
        Microseconds const time = getTime();
        _changeTime += time;
        _totalChangeTime += time;
        _longestChanges = std::max(_longestChanges, time);
    }
}

bool MapLayerMgr::IsNeedless(ObjectGuid playerGuid, Player const* player, Move const& move) const
{
    Crowd const& crowd = _crowds.at(move.mapId);
    switch (move.reason)
    {
        case Reason::Place:
            return !_isAutomatic || !_placePlayers.contains(playerGuid);
        case Reason::Group: // the group may have broken up or changed the layer
            return !_isAutomatic || !_groupMoves.contains(playerGuid);
        case Reason::Closing: // the layer may be needed again
            return !_isAutomatic || move.from < crowd.active || move.to >= crowd.active;
        case Reason::Room:
            return !crowd.makesRoom[move.from] || move.to >= crowd.active ||
                player->FindMap() != sMapMgr->FindLayer(move.mapId, move.from) || IsKeptTester(player) ||
                GameTime::GetGameTimeMS() - move.start > ROOM_PATIENCE;
        case Reason::Storm:
            return !_storm || GameTime::GetGameTimeMS() - move.start > ROOM_PATIENCE;
        default:
            return false;
    }
}

MapLayerMgr::MoveResult MapLayerMgr::UpdateMove(ObjectGuid playerGuid, Move& move)
{
    Milliseconds const now = GameTime::GetGameTimeMS();
    if (now < move.nextTry)
        return MoveResult::Waits;

    Player* player = ObjectAccessor::FindConnectedPlayer(playerGuid);
    Map* to = sMapMgr->FindLayer(move.mapId, move.to);

    // Who left the map or the game gets the layer on the next arrival (SelectForArrival).
    if (!player || !to || player->GetMapId() != move.mapId || player->FindMap() == to ||
        IsNeedless(playerGuid, player, move))
        return MoveResult::Dropped;

    WakeClosedLayer(to);

    // A bot goes on right after a fight; the wait is there for people, who may want to loot or fight on.
    Blocker blocker = GetBlocker(player);
    if (blocker == Blocker::None && player->GetTransport() && !to->GetTransport(player->GetTransport()->GetGUID()))
        blocker = Blocker::Transport;

    if (blocker == Blocker::Fight)
    {
        bool isPvP = false;
        HasFightWithPets(player, isPvP);
        if (!move.isBot)
        {
            move.fightEnd = std::max(move.fightEnd, now + (isPvP ? _afterPvP : _afterFight));
            move.lastFight = now;
        }
    }
    else if (blocker == Blocker::None && now < move.fightEnd)
        blocker = Blocker::AfterFight;
    else if (blocker == Blocker::None && now < move.noticeEnd)
        blocker = Blocker::Notice;
    else if (blocker == Blocker::None && !IsForSomebody(move.reason) && IsSeen(player, _crowds.at(move.mapId)))
        blocker = Blocker::Seen;
    else if (blocker == Blocker::None && !move.isBot && IsByRule(move.reason))
        blocker = GetUnfinished(player, move);

    if (blocker != Blocker::Window)
        move.windowSince = 0ms;
    else if (move.windowSince == 0ms)
        move.windowSince = now;
    else if (now - move.windowSince >= WINDOW_WAIT)
        CloseWindows(player);

    if (move.reason == Reason::Closing && !move.isReminded && move.noticeEnd - now <= REMINDER)
    {
        move.isReminded = true;
        if (now < move.noticeEnd)
            TellNotice(player, move);
    }

    // The other layer loads the place on its own thread, also while the player still has to wait. A long notice is no
    // reason to load everything the player passes.
    if (player->IsInWorld() && move.noticeEnd - now <= REMINDER && !to->AreGridsLoadedAround(*player))
    {
        to->RequestGridsAround(*player);
        if (blocker == Blocker::None)
            blocker = Blocker::Loading;
    }

    move.blocker = blocker;
    if (blocker != Blocker::None)
    {
        if (move.isBot)
            move.nextTry = now + BOT_RETRY;

        Milliseconds const waited = now - std::max(move.start, move.noticeEnd);
        if (!move.isReported && IsForSomebody(move.reason) && waited > LONG_WAIT)
        {
            move.isReported = true;
            std::string const text = Acore::StringFormat("{} ({}) has waited for {} minutes to go to {} ({}): {}.",
                player->GetName(), playerGuid.ToString(), std::chrono::duration_cast<Minutes>(waited).count(),
                DarkChaos::MapLayer::Name(to), GetReasonText(move.reason), GetBlockerText(blocker));
            LOG_WARN("dc.layers", "{}", text);
            Warn(text);
        }

        return MoveResult::Waits;
    }

    std::string const from = DarkChaos::MapLayer::Name(player->GetMap());
    TimePoint const start = std::chrono::steady_clock::now();
    if (!ChangeLayer(player, to, IsForSomebody(move.reason)))
        return MoveResult::Dropped;

    player->SetLayerGrace(_arrivalGrace);
    _petReturns[playerGuid] = now + PET_RETURN_DELAY;
    Crowd& crowd = _crowds.at(move.mapId);
    ++crowd.changes[static_cast<std::size_t>(move.reason)];
    ++crowd.allChanges[static_cast<std::size_t>(move.reason)];

    // Only changes that the player can bring about count for the waits against hopping (LookAtRealPlayer).
    if (move.reason == Reason::Place || move.reason == Reason::Closing || move.from >= GetActiveLayers(move.mapId))
        if (auto const itr = _remembered.find({ playerGuid, move.mapId }); itr != _remembered.end())
            itr->second.layer = move.to;

    std::string const text = Acore::StringFormat("{} ({}) changed from {} to {} ({}) after {} ms, took {} us.",
        player->GetName(), playerGuid.ToString(), from, DarkChaos::MapLayer::Name(to), GetReasonText(move.reason),
        (now - move.start).count(), std::chrono::duration_cast<Microseconds>(
            std::chrono::steady_clock::now() - start).count());
    if (move.isBot && move.reason != Reason::Order)
        LOG_DEBUG("dc.layers", "{}", text);
    else
        LOG_INFO("dc.layers", "{}", text);

    if (!move.isBot)
        Tell(player, Acore::StringFormat("You are on {} now.", DescribeLayer(player, move.mapId, move.to)));

    return MoveResult::Changed;
}

void MapLayerMgr::UpdatePetReturns()
{
    Milliseconds const now = GameTime::GetGameTimeMS();
    for (auto itr = _petReturns.begin(); itr != _petReturns.end();)
    {
        if (now < itr->second)
        {
            ++itr;
            continue;
        }

        Player* player = ObjectAccessor::FindConnectedPlayer(itr->first);
        if (player && player->IsInWorld())
            player->ResummonPetTemporaryUnSummonedIfAny();

        itr = _petReturns.erase(itr);
    }
}

bool MapLayerMgr::HasFight(Unit const* unit, bool& isPvP)
{
    // The lists and not the combat flag: a link that is suppressed after Vanish or for a spell in flight shows no
    // combat, but still points to a unit of this layer.
    CombatManager const& combat = unit->GetCombatManager();
    if (!combat.GetPvPCombatRefs().empty())
        isPvP = true;

    return isPvP || !combat.GetPvECombatRefs().empty();
}

bool MapLayerMgr::HasFightWithPets(Player const* player, bool& isPvP)
{
    bool hasFight = false;
    ForPlayerAndPets(player, [&hasFight, &isPvP](Unit const* unit) { hasFight = HasFight(unit, isPvP) || hasFight; });
    return hasFight;
}

MapLayerMgr::Blocker MapLayerMgr::GetBlocker(Player const* player) const
{
    if (!player->IsInWorld() || player->GetMovementMgr().IsBeingTeleported() || player->GetSession()->PlayerLogout() ||
        !Acore::IsValidMapCoord(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ()))
        return Blocker::NotInWorld;

    if (!player->IsAlive())
        return Blocker::Dead;

    bool isPvP = false;
    if (HasFightWithPets(player, isPvP))
        return Blocker::Fight;

    if (player->duel)
        return Blocker::Duel;

    if (player->IsInFlight())
        return Blocker::Flight;

    // Who is on a ship changes to the same ship of the other layer. Lifts are not at the same height there.
    if (Transport const* transport = player->GetTransport(); transport && !transport->ToMotionTransport())
        return Blocker::Transport;

    if (player->GetVehicle() || (player->GetVehicleKit() && player->GetVehicleKit()->IsVehicleInUse()))
        return Blocker::Vehicle;

    if (player->GetCharmerGUID() || player->GetCharmGUID() || player->GetSeer() != player ||
        player->HasUnitState(UNIT_STATE_LOST_CONTROL))
        return Blocker::Control;

    // The map of a duel sends its spectators back at the end.
    if (player->IsLayerHeld() || player->IsSpectator())
        return Blocker::Held;

    if (player->IsNonMeleeSpellCast(false))
        return Blocker::Casting;

    if (player->GetLootGUID() || player->GetTradeData())
        return Blocker::Window;

    return Blocker::None;
}

// What a person may want to finish on this layer
MapLayerMgr::Blocker MapLayerMgr::GetUnfinished(Player* player, Move const& move)
{
    Milliseconds const now = GameTime::GetGameTimeMS();
    if (now - std::max(move.start, move.lastFight) < LOOT_WAIT && HasLootNearby(player))
        return Blocker::Loot;

    if (now - std::max(move.start, move.noticeEnd) >= SUMMON_WAIT)
        return Blocker::None;

    if (DarkChaos::MapLayer::HasPortalNearby(player))
        return Blocker::Portal;

    return DarkChaos::MapLayer::HasSceneNearby(player) ? Blocker::Scene : Blocker::None;
}

bool MapLayerMgr::ChangeLayer(Player* player, Map* to, bool takesBelongings)
{
    Map* const from = player->GetMap();
    bool const hasClient = !player->GetSession()->IsBot();

    // What points at this layer ends while everything in it can still be found.
    player->SetSelection(ObjectGuid::Empty);
    player->CombatStop();
    player->CancelSpellCastRequests();
    player->PlayerTalkClass->SendCloseGossip();
    player->PlayerTalkClass->ClearMenus();
    player->UnsummonPetTemporaryIfAny();
    DarkChaos::MapLayer::Belongings belongings;
    if (takesBelongings)
        belongings.Take(player);

    player->UnsummonAllTotems();

    // A movement generator keeps the path query of its map.
    if (player->GetMotionMaster()->GetCurrentMovementGeneratorType() != IDLE_MOTION_TYPE)
    {
        player->GetMotionMaster()->Clear();
        player->GetMotionMaster()->MoveIdle();
    }

    if (!player->movespline->Finalized())
        player->StopMoving();

    // Leaving the world forgets every change that was not sent yet, and the client keeps its own character, so what
    // waits goes out now and what changes until the arrival is sent below.
    std::vector<uint32> knownValues;
    if (hasClient)
    {
        from->SendObjectUpdates();
        knownValues.resize(player->GetValuesCount());
        for (uint16 i = 0; i < knownValues.size(); ++i)
            knownValues[i] = player->GetUInt32Value(i);

        SendOutOfView(player);
    }

    player->SetChangingLayer(true);
    from->RemovePlayerFromMap(player, false);
    player->ResetMap();
    from->AfterPlayerUnlinkFromMap();

    player->SetMap(to);
    player->UpdatePositionData();
    BoardOwnShip(player);
    if (!to->AddPlayerToMap(player))
    {
        player->SetChangingLayer(false);
        LOG_ERROR("dc.layers", "{} ({}) could not enter {} and goes home.", player->GetName(),
            player->GetGUID().ToString(), DarkChaos::MapLayer::Name(to));
        player->GetMovementMgr().TeleportTo(player->m_homebindMapId, player->m_homebindX, player->m_homebindY,
            player->m_homebindZ,
            player->GetOrientation(), 0, nullptr, true);
        return false;
    }

    player->UpdateVisibilityForPlayer(true);
    for (uint16 i = 0; i < knownValues.size(); ++i)
        if (knownValues[i] != player->GetUInt32Value(i))
            player->ForceValuesUpdateAtIndex(i);

    // The zone is the same, but its weather, light, player count and managers are those of the new layer.
    uint32 zoneId = 0;
    uint32 areaId = 0;
    player->GetZoneAndAreaId(zoneId, areaId);
    uint32 const playersInZone = to->GetPlayerCountInZone(zoneId);
    player->UpdateZone(zoneId, areaId, true);
    if (to->GetPlayerCountInZone(zoneId) == playersInZone)
        to->UpdatePlayerZoneStats(NO_ZONE, zoneId);

    player->SetChangingLayer(false);
    belongings.Place(player);
    if (hasClient)
    {
        player->GetAurasForTarget(player, true);
        player->SendQuestGiverStatusMultiple();
        player->SendTaxiNodeStatusMultiple();
    }

    return true;
}

std::vector<std::string> MapLayerMgr::Verify() const
{
    std::vector<std::string> faults;
    for (auto const& [mapId, crowd] : _crowds)
    {
        if (sMapMgr->GetLayers(mapId).empty())
            continue;

        std::vector<Map*> const layers = sMapMgr->GetAllLayers(mapId);
        for (MotionTransport const* ship : GetShips(layers.front()))
            for (uint32 layer = 1; layer < layers.size(); ++layer)
            {
                MotionTransport const* layerShip = ship->GetLayerShip(layer);
                if (!layerShip && NeedsShips(layers[layer]))
                    faults.push_back(Acore::StringFormat("ship {} is missing on {}", ship->GetEntry(),
                        DarkChaos::MapLayer::Name(layers[layer])));
                else if (layerShip && std::abs(int32(layerShip->GetPathProgress() - ship->GetPathProgress())) >
                    MAX_SHIP_LAG)
                    faults.push_back(Acore::StringFormat("ship {} on {} is {} ms away from that of the first layer",
                        ship->GetEntry(), DarkChaos::MapLayer::Name(layers[layer]),
                        int32(layerShip->GetPathProgress() - ship->GetPathProgress())));
            }

        for (Map* map : layers)
        {
            uint32 realPlayers = 0;
            Map::PlayerList const& players = map->GetPlayers();
            for (auto itr = players.begin(); itr != players.end(); ++itr)
            {
                Player const* player = itr->GetSource();
                if (!player || !player->IsInWorld())
                    continue;

                if (!player->GetSession()->IsBot())
                    ++realPlayers;

                ForPlayerAndPets(player, [&faults, map, player](Unit const* unit)
                {
                    if (unit->FindMap() != map)
                        faults.push_back(Acore::StringFormat("{} of player {} on {} is on {}",
                            unit->GetGUID().ToString(), player->GetName(), DarkChaos::MapLayer::Name(map),
                            DarkChaos::MapLayer::Name(unit->FindMap())));

                    auto checkLink = [&faults, map, unit](CombatReference const* link)
                    {
                        Unit const* other = link->GetOther(unit);
                        if (other->FindMap() != map)
                            faults.push_back(Acore::StringFormat("{} on {} fights with {} on {}",
                                unit->GetGUID().ToString(), DarkChaos::MapLayer::Name(map), other->GetGUID().ToString(),
                                DarkChaos::MapLayer::Name(other->FindMap())));
                    };

                    for (auto const& [guid, link] : unit->GetCombatManager().GetPvECombatRefs())
                        checkLink(link);

                    for (auto const& [guid, link] : unit->GetCombatManager().GetPvPCombatRefs())
                        checkLink(link);
                });

                std::size_t const corpses = std::count_if(layers.begin(), layers.end(), [player](Map const* layer)
                {
                    return layer->GetCorpseByPlayer(player->GetGUID()) != nullptr;
                });
                if (corpses > 1)
                    faults.push_back(Acore::StringFormat("player {} has {} corpses on map {}", player->GetName(),
                        corpses, mapId));
            }

            if (realPlayers != map->GetRealPlayerCount())
                faults.push_back(Acore::StringFormat("{} counts {} real players and has {}",
                    DarkChaos::MapLayer::Name(map), map->GetRealPlayerCount(), realPlayers));
        }
    }

    return faults;
}
