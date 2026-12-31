/*
 * Dark Chaos - the layers of a continent (MapLayerMgr.h): when one opens or closes, which players are together, and
 * which bots make room. Looks at the players once per second; the moves themselves are done in MapLayerMgr.cpp.
 */

#include "BattlefieldMgr.h"
#include "Chat.h"
#include "CombatManager.h"
#include "Containers.h"
#include "Creature.h"
#include "GameTime.h"
#include "GridDefines.h"
#include "Group.h"
#include "GroupReference.h"
#include "Log.h"
#include "Map.h"
#include "MapLayerMgr.h"
#include "MapMgr.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "Random.h"
#include "StringFormat.h"
#include "WorldSession.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <iterator>
#include <numeric>

namespace
{
    // At most so many bots of a layer are chosen per second, so the other layer can load the ground for them.
    constexpr uint32 MAX_PICKS = 100;

    // After so long without a change to a group the waits against hopping begin anew.
    constexpr Milliseconds HOPS_END = 1h;

    // A map that has been slow for so many minutes gets one more layer. Not right after the start, when everything loads.
    constexpr uint32 SLOW_MINUTES = 5;
    constexpr Seconds START_REST = 15min;

    // Whoever comes so near to a creature that only the first layer has goes there.
    constexpr float PLACE_RANGE = 150.0f;

    // With so few players left in a layer that closes, the log names them and what holds them.
    constexpr uint32 LAST_PLAYERS = 5;
    constexpr uint32 LAST_PLAYERS_MINUTES = 10;

    // Whether the creature is alive, or would be if the first layer had loaded the place
    bool IsThere(Map const* firstLayer, uint32 spawnId, float x, float y)
    {
        auto const [begin, end] = firstLayer->GetCreatureBySpawnIdStore().equal_range(spawnId);
        if (begin != end)
            return begin->second->IsAlive();

        // Neither at a place that its pool has not chosen, nor outside its game event
        GridCoord const grid = Acore::ComputeGridCoord(x, y);
        CreatureData const* data = sObjectMgr->GetCreatureData(spawnId);
        return data && !firstLayer->IsGridLoaded(grid) && firstLayer->ShouldSpawnOnGridLoad(data, spawnId) &&
            firstLayer->GetCreatureRespawnTime(spawnId) <= GameTime::GetGameTime().count() &&
            sObjectMgr->GetGridObjectGuids(firstLayer->GetId(), firstLayer->GetSpawnMode(),
                grid.GetId()).creatures.contains(spawnId);
    }

    // The map in squares as wide as a player can see, so that nobody beyond the next square is seen
    int32 GetSquareIndex(float coordinate, float size)
    {
        return int32(std::floor((coordinate + MAP_HALFSIZE) / size));
    }

    uint32 GetSquare(int32 x, int32 y)
    {
        return (uint32(x) << 16) | (uint32(y) & 0xFFFF);
    }

    float GetSquareSize(Map const* map)
    {
        return std::max(map->GetVisibilityRange(), 50.0f);
    }

    Seconds ToSeconds(Milliseconds time)
    {
        return std::chrono::duration_cast<Seconds>(time);
    }

    float ToMs(Microseconds time)
    {
        return float(time.count()) / 1000.0f;
    }
}

// Only what the settings and scripts name before the first player comes
void MapLayerMgr::LoadPlaces()
{
    _hasPlaces = true;
    if (_firstLayerCreatures.empty())
        return;

    for (auto const& [spawnId, data] : sObjectMgr->GetAllCreatureData())
        if (IsFirstLayerCreature(data.id))
            if (auto const itr = _crowds.find(data.mapid); itr != _crowds.end())
                itr->second.places.push_back({ .spawnId = uint32(spawnId), .x = data.posX, .y = data.posY });
}

bool MapLayerMgr::IsInBattlefield(Player const* player)
{
    return sBattlefieldMgr->GetBattlefieldToZoneId(player->GetZoneId()) != nullptr;
}

bool MapLayerMgr::IsAtPlace(Player const* player, Crowd const& crowd)
{
    if (IsInBattlefield(player))
        return true;

    Map const* firstLayer = sMapMgr->FindLayer(player->GetMapId(), 0);
    return std::ranges::any_of(crowd.places, [player, firstLayer](Place const& place)
    {
        return player->GetExactDist2dSq(place.x, place.y) <= PLACE_RANGE * PLACE_RANGE &&
            IsThere(firstLayer, place.spawnId, place.x, place.y);
    });
}

DarkChaos::MapLayer::Limits MapLayerMgr::GetLimits(Crowd const& crowd)
{
    DarkChaos::MapLayer::Limits limits = DarkChaos::MapLayer::LowerTarget(crowd.limits, crowd.slowShare);
    if (crowd.slowShare)
        limits.realPlayers = std::min(limits.realPlayers, limits.target);

    return limits;
}

void MapLayerMgr::UpdateCrowds()
{
    _groupMoves.clear();
    _placePlayers.clear();
    if (!_isAutomatic)
        return;

    if (!_hasPlaces)
        LoadPlaces();

    for (auto& [mapId, crowd] : _crowds)
        UpdateCrowd(mapId, crowd);
}

void MapLayerMgr::UpdateCrowd(uint32 mapId, Crowd& crowd)
{
    if (!sMapMgr->FindLayer(mapId, 0))
        return;

    OpenOrClose(mapId, crowd);

    std::vector<Map*> const layers = sMapMgr->GetAllLayers(mapId);
    if (layers.size() < 2)
        return;

    // Bots leave a layer that has clearly more players than the others, down to an even share, and one that closes.
    std::vector<uint32> players;
    for (Map const* map : layers)
        players.push_back(map->GetPopulation().All());

    uint32 const goal = DarkChaos::MapLayer::GetGoal(std::accumulate(players.begin(), players.end(), 0u),
        crowd.active);
    for (uint32 layer = 0; layer < layers.size(); ++layer)
    {
        bool& makesRoom = crowd.makesRoom[layer];
        if (layer >= crowd.active)
            makesRoom = true;
        else
            makesRoom = players[layer] > (makesRoom ? goal : DarkChaos::MapLayer::GetStartOfMoves(goal));

        crowd.seen[layer].clear();
        for (auto const& reference : layers[layer]->GetPlayers())
            if (Player const* player = reference.GetSource(); player && player->IsInWorld() &&
                !player->GetSession()->IsBot())
                LookAtRealPlayer(player, crowd);
    }

    std::unordered_map<Group*, GroupFacts> groups;
    for (Map const* map : layers)
        for (auto const& reference : map->GetPlayers())
            if (Player* player = reference.GetSource(); player && player->IsInWorld() && player->GetGroup())
                if (auto const [itr, isNew] = groups.try_emplace(player->GetGroup()); isNew)
                    itr->second = GatherGroup(mapId, itr->first);

    // After the groups, whose layer comes first
    for (uint32 layer = crowd.active; layer < layers.size(); ++layer)
        for (auto const& reference : layers[layer]->GetPlayers())
            if (Player const* player = reference.GetSource(); player && player->IsInWorld() &&
                !player->GetSession()->IsBot())
                LeaveClosedLayer(player, crowd);

    // Who is about to go counts for the layer they go to.
    crowd.pendingRoom.fill(0);
    std::vector<uint32> expected(players.begin(), players.begin() + crowd.active);
    for (auto const& [guid, move] : _moves)
    {
        if (move.mapId != mapId || (move.reason != Reason::Room && move.reason != Reason::Group))
            continue;

        crowd.pendingRoom[move.from] += move.players;
        if (move.from < expected.size())
            expected[move.from] -= std::min(expected[move.from], move.players);

        if (move.to < expected.size())
            expected[move.to] += move.players;
    }

    bool const isStorm = _storm && _storm->mapId == mapId;
    if (isStorm)
        _storm->bots.clear();

    for (uint32 layer = 0; layer < layers.size(); ++layer)
    {
        std::vector<Candidate> bots;
        for (auto const& reference : layers[layer]->GetPlayers())
        {
            Player* player = reference.GetSource();
            if (!player || !player->IsInWorld())
                continue;

            uint32 followers = 0;
            ObjectGuid const guid = player->GetGUID();
            if (Group* group = player->GetGroup())
            {
                // The bots of a real player stay with them, and a group of bots goes with its first one. A layer that
                // closes would never be empty if they waited there for somebody on another map.
                GroupFacts const& facts = groups.at(group);
                bool const waitsForPlayer = layer < crowd.active ? facts.hasRealPlayer : facts.hasRealPlayerHere;
                if (waitsForPlayer || facts.hasKeptTester || facts.first != guid)
                    continue;

                followers = facts.players[layer] - 1;
            }

            // A bot on a ship goes ashore first. Only for its own player it changes on board.
            if ((crowd.makesRoom[layer] || isStorm) && player->GetSession()->IsBot() && !_moves.contains(guid) &&
                !HasOrder(guid, mapId) && !player->GetTransport() && GetBlocker(player) == Blocker::None &&
                !IsSeen(player, crowd) && (layer || !IsInBattlefield(player)) && !IsKeptTester(player))
                bots.push_back({ player, 1 + followers });
        }

        if (isStorm)
            for (Candidate const& candidate : bots)
                _storm->bots.push_back(candidate.bot->GetGUID());

        if (!crowd.makesRoom[layer])
            continue;

        uint32 const keep = (layer < crowd.active ? goal : 0) + crowd.pendingRoom[layer];
        if (players[layer] > keep)
            MakeRoom(mapId, layer, std::min(players[layer] - keep, MAX_PICKS), expected, bots);
    }
}

void MapLayerMgr::OpenOrClose(uint32 mapId, Crowd& crowd)
{
    std::vector<DarkChaos::MapLayer::Population> populations;
    for (uint32 layer = 0; layer < crowd.active; ++layer)
        populations.push_back(sMapMgr->FindLayer(mapId, layer)->GetPopulation());

    using DarkChaos::MapLayer::Change;
    Milliseconds const now = GameTime::GetGameTimeMS();
    uint32 const players = std::accumulate(populations.begin(), populations.end(), 0u,
        [](uint32 sum, DarkChaos::MapLayer::Population const& layer) { return sum + layer.All(); });
    if (crowd.slowWatch.GetSlowMinutes() >= SLOW_MINUTES && crowd.active < crowd.maxLayers &&
        players >= crowd.active * crowd.limits.target / 2)
    {
        LOG_INFO("dc.layers", "Map {} has needed {:.0f} ms and more per tick for {} minutes with {} players.", mapId,
            _openAtTick, crowd.slowWatch.GetSlowMinutes(), players);
        crowd.slowShare = players / crowd.active;
        Open(mapId);
        return;
    }

    // Real players keep their own limit here: a lower one would open one layer after the other.
    DarkChaos::MapLayer::Limits limits = GetLimits(crowd);
    limits.realPlayers = crowd.limits.realPlayers;
    Change const wanted = DarkChaos::MapLayer::GetWantedChange(populations, crowd.maxLayers, limits);
    if (wanted != crowd.wanted)
    {
        crowd.wanted = wanted;
        crowd.wantedSince = now;
    }

    if (wanted == Change::OpenNow || (wanted == Change::Open && now - crowd.wantedSince >= _openHold))
        Open(mapId);
    else if (wanted == Change::Close && now - crowd.wantedSince >= _closeHold)
        Close(mapId);
}

void MapLayerMgr::LookAtRealPlayer(Player const* player, Crowd& crowd)
{
    Map const* map = player->GetMap();
    uint32 const layer = map->GetLayer();
    ObjectGuid const guid = player->GetGUID();
    Milliseconds const now = GameTime::GetGameTimeMS();

    // Every change counts for the waits against hopping, also the one on the way through a dungeon.
    auto const [itr, isNew] = _remembered.try_emplace({ guid, map->GetId() }, layer, now);
    RememberedLayer& remembered = itr->second;
    if (!isNew && remembered.layer != layer && !HasOrder(guid, map->GetId()))
    {
        Hops& hops = _hops[guid];
        hops.count = now - hops.last > HOPS_END ? 1 : hops.count + 1;
        hops.last = now;
        hops.isTold = false;
    }

    remembered.layer = layer;
    remembered.lastSeen = now;

    if (!player->duel && !player->GetCombatManager().GetPvPCombatRefs().empty())
    {
        Hops& hops = _hops[guid];
        if (now - hops.lastPvP > 1min)
            hops.isTold = false;

        hops.lastPvP = now;
    }

    if (!HasOrder(guid, map->GetId()) && !player->IsInFlight() && IsAtPlace(player, crowd))
    {
        _placePlayers.insert(guid);
        if (layer)
            AddMove(player, map->GetId(), 0, Reason::Place);
    }

    float const size = GetSquareSize(map);
    int32 const x = GetSquareIndex(player->GetPositionX(), size);
    int32 const y = GetSquareIndex(player->GetPositionY(), size);
    for (int32 dx = -1; dx <= 1; ++dx)
        for (int32 dy = -1; dy <= 1; ++dy)
            crowd.seen[layer].insert(GetSquare(x + dx, y + dy));
}

void MapLayerMgr::LeaveClosedLayer(Player const* player, Crowd const& crowd)
{
    uint32 const mapId = player->GetMapId();
    if (HasOrder(player->GetGUID(), mapId))
        return;

    std::vector<DarkChaos::MapLayer::Population> populations;
    for (uint32 layer = 0; layer < crowd.active; ++layer)
        populations.push_back(sMapMgr->FindLayer(mapId, layer)->GetPopulation());

    // Keeps the first choice (AddMove): the target must not change while the countdown runs.
    if (auto const itr = _moves.find(player->GetGUID()); itr == _moves.end() || itr->second.reason > Reason::Closing)
        AddMove(player, mapId, DarkChaos::MapLayer::ChooseForRealPlayer(populations, GetLimits(crowd)),
            Reason::Closing);
}

bool MapLayerMgr::IsSeen(Player const* player, Crowd const& crowd) const
{
    Map const* map = player->GetMap();
    float const size = GetSquareSize(map);
    return crowd.seen[map->GetLayer()].contains(GetSquare(GetSquareIndex(player->GetPositionX(), size),
        GetSquareIndex(player->GetPositionY(), size)));
}

MapLayerMgr::GroupFacts MapLayerMgr::GatherGroup(uint32 mapId, Group* group)
{
    GroupFacts facts;
    std::vector<Player const*> players;
    std::vector<DarkChaos::MapLayer::Member> members;
    bool isAtPlace = false;
    for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
    {
        Player const* player = itr->GetSource();
        if (!player)
            continue;

        bool const isRealPlayer = !player->GetSession()->IsBot();
        facts.hasRealPlayer = facts.hasRealPlayer || isRealPlayer;
        facts.hasKeptTester = facts.hasKeptTester || IsKeptTester(player);
        if (!player->IsInWorld() || player->GetMapId() != mapId)
            continue;

        // Not before this player is there: a fight, death or the notice may still hold the player on the old layer.
        facts.hasRealPlayerHere = facts.hasRealPlayerHere || isRealPlayer;
        isAtPlace = isAtPlace || (!player->GetMap()->GetLayer() && _placePlayers.contains(player->GetGUID()));
        bool const isLeader = group->IsLeader(player->GetGUID());
        if (players.empty() || isLeader)
            facts.first = player->GetGUID();

        ++facts.players[player->GetMap()->GetLayer()];
        players.push_back(player);
        members.push_back({ .layer = player->GetMap()->GetLayer(), .isRealPlayer = isRealPlayer,
            .isLeader = isLeader });
    }

    if (players.size() < 2)
        return facts;

    // The whole group follows to something that only the first layer has. A layer that closes is no goal while
    // anybody who decides is somewhere else, and bots decide nothing for people.
    Milliseconds const now = GameTime::GetGameTimeMS();
    uint32 const active = GetActiveLayers(mapId);
    std::vector<DarkChaos::MapLayer::Member> staying;
    std::ranges::copy_if(members, std::back_inserter(staying),
        [active, &facts](DarkChaos::MapLayer::Member const& member)
        {
            return member.layer < active && (member.isRealPlayer || !facts.hasRealPlayerHere);
        });
    uint32 const layer = isAtPlace ? 0 : DarkChaos::MapLayer::ChooseGroupLayer(staying.empty() ? members : staying);
    for (std::size_t i = 0; i < players.size(); ++i)
    {
        ObjectGuid const guid = players[i]->GetGUID();
        if (members[i].layer == layer || HasOrder(guid, mapId))
            continue;

        // Who has to leave a layer that closes gains nothing by it, so nobody waits there.
        if (members[i].isRealPlayer && members[i].layer < active)
        {
            if (Milliseconds const end = GetHopEnd(guid); now < end)
            {
                if (Hops& hops = _hops[guid]; !hops.isTold)
                {
                    // Always in the chat: no change is coming yet that the interface could show.
                    hops.isTold = true;
                    ChatHandler(players[i]->GetSession()).SendSysMessage(Acore::StringFormat("Your group is on layer {} "
                        "of this map. You have {}, so you can go there in {} minutes.", layer + 1,
                        end == hops.lastPvP + _groupAfterPvP ? "fought against a player" : "changed the layer often",
                        std::chrono::duration_cast<Minutes>(end - now + 59s).count()));
                }

                continue;
            }
        }

        _groupMoves.insert(guid);
        AddMove(players[i], mapId, layer, Reason::Group);
    }

    return facts;
}

void MapLayerMgr::MakeRoom(uint32 mapId, uint32 layer, uint32 count, std::vector<uint32>& expected,
    std::vector<Candidate>& bots)
{
    // From a layer that closes everybody has to go.
    bool const stays = layer < expected.size();
    if (stays)
        std::erase_if(bots, [&expected, layer](Candidate const& candidate)
        {
            return !DarkChaos::MapLayer::MakesEven(expected[layer],
                expected[DarkChaos::MapLayer::ChooseForBot(expected, layer)], candidate.players);
        });

    uint32 players = 0;
    for (Candidate const& candidate : bots)
        players += candidate.players;

    if (!players)
        return;

    // Groups go as a whole, so fewer picks do when many bots are in one.
    std::size_t const picks = std::max<std::size_t>(uint64(count) * bots.size() / players, 1);

    // Sorted by zone, so that every zone gives its share and none is suddenly empty
    std::ranges::sort(bots, {}, [](Candidate const& candidate)
    {
        return std::pair(candidate.bot->GetZoneId(), candidate.bot->GetGUID());
    });
    for (std::size_t const index : DarkChaos::MapLayer::PickEvenly(bots.size(), std::min<std::size_t>(picks, count)))
    {
        Candidate const& candidate = bots[index];
        uint32 const to = DarkChaos::MapLayer::ChooseForBot(expected, layer);
        if (to == layer)
            return;

        if (stays && !DarkChaos::MapLayer::MakesEven(expected[layer], expected[to], candidate.players))
            continue;

        expected[to] += candidate.players;
        if (stays)
            expected[layer] -= std::min(expected[layer], candidate.players);

        AddMove(candidate.bot, mapId, to, Reason::Room);
        _moves.at(candidate.bot->GetGUID()).players = candidate.players;
    }
}

void MapLayerMgr::StartStorm(uint32 mapId, uint32 movesPerTick, Seconds duration)
{
    _storm.emplace();
    _storm->mapId = mapId;
    _storm->movesPerTick = movesPerTick;
    _storm->end = GameTime::GetGameTimeMS() + duration;
    LOG_INFO("dc.layers", "Stress test on map {}: up to {} random changes per tick for {} s.", mapId, movesPerTick,
        duration.count());
}

void MapLayerMgr::UpdateStorm()
{
    if (!_storm)
        return;

    if (GameTime::GetGameTimeMS() >= _storm->end || !_isAutomatic)
    {
        LOG_INFO("dc.layers", "The stress test on map {} is over.", _storm->mapId);
        _storm.reset();
        return;
    }

    uint32 const active = _crowds.at(_storm->mapId).active;
    if (active < 2 || _storm->bots.empty())
        return;

    for (uint32 i = 0; i < _storm->movesPerTick; ++i)
    {
        ObjectGuid const guid = Acore::Containers::SelectRandomContainerElement(_storm->bots);
        Player const* bot = ObjectAccessor::FindConnectedPlayer(guid);
        if (!bot || !bot->IsInWorld() || bot->GetMapId() != _storm->mapId || _moves.contains(guid))
            continue;

        uint32 const to = (bot->GetMap()->GetLayer() + urand(1, active - 1)) % active;
        if (to != bot->GetMap()->GetLayer())
            AddMove(bot, _storm->mapId, to, Reason::Storm);
    }
}

Milliseconds MapLayerMgr::GetHopEnd(ObjectGuid playerGuid) const
{
    auto const itr = _hops.find(playerGuid);
    if (itr == _hops.end())
        return 0ms;

    Hops const& hops = itr->second;
    Milliseconds const afterPvP = hops.lastPvP > 0ms ? hops.lastPvP + _groupAfterPvP : 0ms;
    if (GameTime::GetGameTimeMS() - hops.last > HOPS_END)
        return afterPvP;

    return std::max<Milliseconds>(afterPvP, hops.last + DarkChaos::MapLayer::GetHopWait(_hopWaits, hops.count));
}

void MapLayerMgr::ForgetOld()
{
    Milliseconds const now = GameTime::GetGameTimeMS();
    std::erase_if(_visits, [now](auto const& visit) { return now >= visit.second.end; });
    std::erase_if(_hops, [now](auto const& hops)
    {
        return now - std::max(hops.second.last, hops.second.lastPvP) > HOPS_END;
    });
    std::erase_if(_noticeClients, [](ObjectGuid const& guid) { return !ObjectAccessor::FindConnectedPlayer(guid); });
    std::erase_if(_remembered, [this, now](auto const& layer) { return now - layer.second.lastSeen > _rememberTime; });
}

std::vector<MapLayerMgr::LayerInfo> MapLayerMgr::GetInfo(uint32 mapId) const
{
    std::vector<LayerInfo> infos;
    auto const itr = _crowds.find(mapId);
    std::vector<Map*> const layers = sMapMgr->GetAllLayers(mapId);
    for (uint32 layer = 0; layer < layers.size(); ++layer)
    {
        LayerInfo& info = infos.emplace_back();
        info.name = DarkChaos::MapLayer::Name(layers[layer]);
        info.population = layers[layer]->GetPopulation();
        info.guidUse = layers[layer]->GetGuidRangeUse();
        if (itr != _crowds.end())
        {
            info.isActive = layer < itr->second.active;
            if (auto const mark = _updateTimes.find({ mapId, layer }); mark != _updateTimes.end())
                info.tickMs = mark->second.meanMs;
        }
    }

    return infos;
}

// The update times of the last minute, also of the maps that have no layers: only the slowest map sets the pace.
void MapLayerMgr::UpdateTimes()
{
    std::map<uint32, float> slowestLayers;
    float slowest = 0.0f;
    float all = 0.0f;
    sMapMgr->DoForAllMaps([&](Map const* map)
    {
        if (map->Instanceable())
            return;

        UpdateTimeMark& mark = _updateTimes[{ map->GetId(), map->GetLayer() }];
        Microseconds const time = map->GetUpdateTime();
        uint32 const ticks = map->GetTickCount();
        mark.meanMs = ticks == mark.ticks ? 0.0f : ToMs(time - mark.time) / float(ticks - mark.ticks);
        mark.time = time;
        mark.ticks = ticks;

        float& layer = slowestLayers[map->GetId()];
        layer = std::max(layer, mark.meanMs);
        slowest = std::max(slowest, mark.meanMs);
        all += mark.meanMs;
    });

    bool const isStart = GameTime::GetUptime() < START_REST;
    for (auto& [mapId, crowd] : _crowds)
    {
        float own = 0.0f;
        for (uint32 layer = 0; layer < DarkChaos::MapLayer::MAX_LAYERS; ++layer)
            if (auto const itr = _updateTimes.find({ mapId, layer }); itr != _updateTimes.end())
                own += itr->second.meanMs;

        crowd.slowWatch.AddMinute(slowestLayers[mapId], slowest, all - own, isStart ? 0.0f : _openAtTick);
    }
}

void MapLayerMgr::ReportMinute()
{
    ++_minutes;
    for (auto& [mapId, crowd] : _crowds)
    {
        if (!sMapMgr->GetLayers(mapId).empty())
            ReportCrowd(mapId, crowd);

        if (_minutes % LAST_PLAYERS_MINUTES == 0)
            ReportLastPlayers(mapId, crowd);

        crowd.changes.fill(0);
    }

    if (_changeTime > 0us)
        LOG_INFO("dc.layers", "Changes took {:.1f} ms of the world thread this minute, {:.1f} ms in the longest tick.",
            ToMs(_changeTime), ToMs(_longestChanges));

    _changeTime = 0us;
    _longestChanges = 0us;
}

void MapLayerMgr::ReportLastPlayers(uint32 mapId, Crowd const& crowd) const
{
    std::vector<Map*> const layers = sMapMgr->GetAllLayers(mapId);
    for (uint32 layer = crowd.active; layer < layers.size(); ++layer)
    {
        if (layers[layer]->GetPopulation().All() > LAST_PLAYERS)
            continue;

        for (auto const& reference : layers[layer]->GetPlayers())
            if (Player const* player = reference.GetSource())
                LOG_INFO("dc.layers", "{} closes, but {} ({}) is still there. A change now would wait for {}.",
                    DarkChaos::MapLayer::Name(layers[layer]), player->GetName(), player->GetGUID().ToString(),
                    GetBlockerText(GetBlocker(player)));
    }
}

void MapLayerMgr::ReportCrowd(uint32 mapId, Crowd const& crowd) const
{
    std::string text;
    for (LayerInfo const& info : GetInfo(mapId))
        text += Acore::StringFormat("{}{} {} players {} bots {:.1f} ms{}", text.empty() ? "" : ", ", info.name,
            info.population.realPlayers, info.population.bots, info.tickMs, info.isActive ? "" : " (closes)");

    text += "; changed:";
    for (std::size_t reason = 0; reason < crowd.changes.size(); ++reason)
        if (crowd.changes[reason])
            text += Acore::StringFormat(" {} {}", crowd.changes[reason], GetReasonText(static_cast<Reason>(reason)));

    std::array<uint32, std::size_t(Blocker::Count)> waits{};
    uint32 waiting = 0;
    Milliseconds longest = 0ms;
    for (auto const& [guid, move] : _moves)
    {
        if (move.mapId != mapId)
            continue;

        ++waiting;
        ++waits[static_cast<std::size_t>(move.blocker)];
        longest = std::max(longest, GameTime::GetGameTimeMS() - move.start);
    }

    text += Acore::StringFormat("; waiting: {}", waiting);
    for (std::size_t blocker = 1; blocker < waits.size(); ++blocker)
        if (waits[blocker])
            text += Acore::StringFormat(", {} for {}", waits[blocker], GetBlockerText(static_cast<Blocker>(blocker)));

    if (waiting)
        text += Acore::StringFormat(", longest {} s", ToSeconds(longest).count());

    LOG_INFO("dc.layers", "{}", text);
}
