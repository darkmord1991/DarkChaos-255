/*
 * Dark Chaos - Layers Addon Handler (LAYR)
 * ========================================
 *
 * What the interface shows about the layers of a continent (game/Maps/MapLayerMgr.h):
 *
 * Players: the own layer, how many are open, and a change that is coming, with its countdown. DC-QOS draws the notice,
 * DC-InfoBar the number. A client gets this only after it has asked, and then only what is new. Who shows no notices
 * gets the chat lines of MapLayerMgr.
 *
 * Game masters: the load of the maps for the "Server load" window of DC-GM, one record per interval while the window is
 * open, and the warnings as they come. Its buttons use the chat commands (.dca layer).
 *
 * All of it runs on the world thread while no map is updated: chat messages are handled there, and so is OnUpdate.
 */

#include "dc_addon_namespace.h"
#include "Config.h"
#include "DBCStores.h"
#include "GameTime.h"
#include "Map.h"
#include "MapLayerMgr.h"
#include "MapMgr.h"
#include "ObjectAccessor.h"
#include "Optional.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "UpdateTime.h"
#include "WorldSession.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <map>
#include <set>
#include <unordered_map>
#include <utility>

namespace DCAddon
{
namespace Layers
{
    using Blocker = MapLayerMgr::Blocker;
    using Reason = MapLayerMgr::Reason;

    // How often a player is looked at, also while a change is coming
    constexpr Milliseconds LOOK_INTERVAL = 1s;
    constexpr Milliseconds WAITING_LOOK_INTERVAL = 250ms;

    // A countdown that ends this much earlier or later is sent again.
    constexpr Milliseconds COUNTDOWN_TOLERANCE = 1s;

    // The client says again and again that it shows the notices. After a reload without DC-QOS nobody else would.
    constexpr Milliseconds NOTICES_TIME = 5min;

    constexpr Seconds DEFAULT_LOAD_INTERVAL = 5s;
    constexpr Seconds MIN_LOAD_INTERVAL = 2s;
    constexpr Seconds MAX_LOAD_INTERVAL = 60s;
    constexpr Milliseconds LOAD_WATCH_TIME = 2min;

    // A map without layers and without players is listed from this mean on.
    constexpr double MIN_TICK_LISTED = 1.0;

    constexpr uint32 REQUEST_BURST = 5;
    constexpr uint32 REQUESTS_PER_SECOND = 1;

    // What the client knows them by (DC-QOS/Modules/Layers.lua, DC-InfoBar, DC-GM), in the order of the enums
    constexpr std::array<char const*, std::size_t(Reason::Count)> ReasonKeys =
    {
        "order", "follow", "place", "group", "closing", "room", "storm"
    };

    constexpr std::array<char const*, std::size_t(Blocker::Count)> BlockerKeys =
    {
        "", "world", "dead", "fight", "afterfight", "duel", "flight", "ship", "vehicle", "control", "held", "cast",
        "window", "loot", "portal", "scene", "seen", "notice", "loading"
    };

    static_assert(ReasonKeys.back() && BlockerKeys.back(), "A new reason or blocker needs a key here.");

    struct Throttle : public DataMap::Base
    {
        RequestTokenBucket bucket;
    };

    // A real player whose client has asked
    struct Viewer
    {
        MapLayerMgr::PlayerState sent;
        bool isSent = false;
        Milliseconds sentEnd = 0ms;         // of the countdown
        Milliseconds nextLook = 0ms;
        Milliseconds noticesEnd = 0ms;      // 0: the client shows no notices
    };

    struct LayerMark
    {
        Microseconds time = 0us;
        uint32 ticks = 0;
    };

    // A game master with an open "Server load" window. The marks are those of the last record.
    struct LoadWatcher
    {
        Milliseconds interval = 0ms;
        Milliseconds end = 0ms;
        Milliseconds last = 0ms;
        Milliseconds next = 0ms;
        std::map<std::pair<uint32, uint32>, LayerMark> layers;      // by map id and layer
        std::map<uint32, MapLayerMgr::ChangeCounts> changes;
        Microseconds changeTime = 0us;
        Optional<MapLayerMgr::Warning> warning;
    };

    static char const* GetKey(Reason reason)
    {
        return ReasonKeys[std::size_t(reason)];
    }

    static char const* GetKey(Blocker blocker)
    {
        return BlockerKeys[std::size_t(blocker)];
    }

    static std::string GetMapName(Player const* player, uint32 mapId)
    {
        MapEntry const* entry = sMapStore.LookupEntry(mapId);
        return entry ? entry->name[player->GetSession()->GetSessionDbcLocale()] : "";
    }

    static double RoundToTenth(double number)
    {
        return std::round(number * 10.0) / 10.0;
    }

    static double ToMilliseconds(Microseconds time)
    {
        return std::chrono::duration<double, std::milli>(time).count();
    }

    static bool IsSame(MapLayerMgr::Warning const& warning, Optional<MapLayerMgr::Warning> const& other)
    {
        return other && warning.time == other->time && warning.text == other->text;
    }

    static bool IsNews(Viewer const& viewer, MapLayerMgr::PlayerState const& state, Milliseconds now)
    {
        MapLayerMgr::PlayerState const& sent = viewer.sent;
        if (!viewer.isSent || sent.mapId != state.mapId || sent.layer != state.layer || sent.layers != state.layers ||
            sent.isClosing != state.isClosing || sent.isWaiting != state.isWaiting)
            return true;

        if (!state.isWaiting)
            return false;

        return sent.to != state.to || sent.reason != state.reason || sent.blocker != state.blocker ||
            sent.mayGoNow != state.mayGoNow || (state.timeLeft > 0ms &&
            std::chrono::abs(now + state.timeLeft - viewer.sentEnd) > COUNTDOWN_TOLERANCE);
    }

    static void SendState(Player* player, MapLayerMgr::PlayerState const& state, char const* event = nullptr,
        Optional<Reason> eventReason = {})
    {
        JsonMessage message(Module::LAYERS, Opcode::Layers::SMSG_STATE);
        message.Set("m", state.mapId);
        message.Set("n", GetMapName(player, state.mapId));
        message.Set("l", state.layer + 1);
        message.Set("o", state.layers);
        message.Set("x", sMapLayerMgr->IsEnabled() ? sMapLayerMgr->GetMaxLayers(state.mapId) : 1u);
        if (state.isClosing)
            message.Set("c", true);

        if (state.isWaiting)
        {
            message.Set("to", state.to + 1);
            message.Set("r", GetKey(state.reason));
            message.Set("b", GetKey(state.blocker));
            message.Set("t", uint32(state.timeLeft.count()));
            message.Set("g", state.mayGoNow);
        }

        if (event)
            message.Set("e", event);

        if (eventReason)
            message.Set("why", GetKey(*eventReason));

        message.Send(player);
    }

    class LayerDisplay
    {
    public:
        static LayerDisplay& Instance()
        {
            static LayerDisplay instance;
            return instance;
        }

        // showsNotices: empty when this addon does not care about them
        void Watch(Player* player, Optional<bool> showsNotices)
        {
            if (!sMapLayerMgr->IsEnabled())
            {
                MapLayerMgr::PlayerState state;
                state.mapId = player->GetMapId();
                SendState(player, state);
                return;
            }

            Viewer& viewer = _viewers[player->GetGUID()];
            viewer.isSent = false;
            viewer.nextLook = 0ms;
            if (showsNotices)
            {
                viewer.noticesEnd = *showsNotices ? GameTime::GetGameTimeMS() + NOTICES_TIME : 0ms;
                sMapLayerMgr->SetShowsNotices(player->GetGUID(), *showsNotices);
            }
        }

        void GoNow(Player* player)
        {
            bool const goes = sMapLayerMgr->GoNow(player);

            JsonMessage reply(Module::LAYERS, Opcode::Layers::SMSG_GO_RESULT);
            reply.Set("ok", goes);
            reply.Set("b", GetKey(sMapLayerMgr->GetState(player).blocker));
            reply.Send(player);

            if (auto const itr = _viewers.find(player->GetGUID()); itr != _viewers.end())
                itr->second.nextLook = 0ms;
        }

        void WatchLoad(Player const* player, Seconds interval)
        {
            Milliseconds const now = GameTime::GetGameTimeMS();
            auto const [itr, isNew] = _loadWatchers.try_emplace(player->GetGUID());
            LoadWatcher& watcher = itr->second;
            watcher.interval = interval;
            watcher.end = now + LOAD_WATCH_TIME;
            if (!isNew)
                return;

            // The first record comes soon, but with numbers of its own.
            MarkAll(watcher);
            watcher.last = now;
            watcher.next = now + MIN_LOAD_INTERVAL;
        }

        void StopWatchingLoad(ObjectGuid playerGuid)
        {
            _loadWatchers.erase(playerGuid);
        }

        void Forget(ObjectGuid playerGuid)
        {
            StopWatchingLoad(playerGuid);
            if (_viewers.erase(playerGuid))
                sMapLayerMgr->SetShowsNotices(playerGuid, false);
        }

        void Update()
        {
            Milliseconds const now = GameTime::GetGameTimeMS();
            for (auto& [playerGuid, viewer] : _viewers)
            {
                if (now < viewer.nextLook)
                    continue;

                if (Player* player = ObjectAccessor::FindConnectedPlayer(playerGuid))
                    Look(player, viewer, now);
            }

            for (auto itr = _loadWatchers.begin(); itr != _loadWatchers.end();)
            {
                LoadWatcher& watcher = itr->second;
                Player* player = ObjectAccessor::FindConnectedPlayer(itr->first);
                if (!player || now >= watcher.end || !CheckAddonPermission(player, Module::LAYERS, SEC_GAMEMASTER))
                {
                    itr = _loadWatchers.erase(itr);
                    continue;
                }

                SendNewWarnings(player, watcher);
                if (now >= watcher.next)
                    SendLoad(player, watcher, now);

                ++itr;
            }
        }

    private:
        static void Look(Player* player, Viewer& viewer, Milliseconds now)
        {
            viewer.nextLook = now + LOOK_INTERVAL;
            if (viewer.noticesEnd != 0ms && now >= viewer.noticesEnd)
            {
                viewer.noticesEnd = 0ms;
                sMapLayerMgr->SetShowsNotices(player->GetGUID(), false);
            }

            if (!player->IsInWorld() || player->GetMovementMgr().IsBeingTeleported())
                return;

            MapLayerMgr::PlayerState const state = sMapLayerMgr->GetState(player);
            if (state.isWaiting)
                viewer.nextLook = now + WAITING_LOOK_INTERVAL;

            if (!IsNews(viewer, state, now))
                return;

            char const* event = nullptr;
            Optional<Reason> eventReason;
            if (viewer.isSent && viewer.sent.mapId == state.mapId)
            {
                if (viewer.sent.layer != state.layer)
                    event = "done";
                else if (viewer.sent.isWaiting && !state.isWaiting)
                    event = "off";

                if (event && viewer.sent.isWaiting)
                    eventReason = viewer.sent.reason;
            }

            SendState(player, state, event, eventReason);
            viewer.sent = state;
            viewer.isSent = true;
            viewer.sentEnd = now + state.timeLeft;
        }

        // The maps with layers and all other continents that are loaded
        static std::set<uint32> GetMaps()
        {
            std::vector<uint32> const layered = sMapLayerMgr->GetMaps();
            std::set<uint32> maps(layered.begin(), layered.end());
            sMapMgr->DoForAllMaps([&maps](Map const* map)
            {
                if (!map->Instanceable())
                    maps.insert(map->GetId());
            });
            return maps;
        }

        static void MarkAll(LoadWatcher& watcher)
        {
            for (uint32 mapId : GetMaps())
            {
                watcher.changes[mapId] = sMapLayerMgr->GetChanges(mapId);
                for (Map const* layer : sMapMgr->GetAllLayers(mapId))
                    watcher.layers[{ mapId, layer->GetLayer() }] = { layer->GetUpdateTime(), layer->GetTickCount() };
            }

            watcher.changeTime = sMapLayerMgr->GetChangeTime();
        }

        static void SendLoad(Player* player, LoadWatcher& watcher, Milliseconds now)
        {
            Milliseconds const elapsed = std::max(now - watcher.last, Milliseconds(1));
            Microseconds const changeTime = sMapLayerMgr->GetChangeTime();

            DarkChaos::MapLayer::Population online;
            sMapMgr->DoForAllMaps([&online](Map const* map)
            {
                DarkChaos::MapLayer::Population const population = map->GetPopulation();
                online.realPlayers += population.realPlayers;
                online.bots += population.bots;
            });

            JsonValue maps;
            maps.SetArray();
            for (uint32 mapId : GetMaps())
                AddMap(maps, player, watcher, mapId, elapsed);

            MapLayerMgr::PlayerState const own = sMapLayerMgr->GetState(player);
            JsonMessage message(Module::LAYERS, Opcode::Layers::SMSG_GM_LOAD);
            message.Set("m", own.mapId);
            message.Set("l", own.layer + 1);
            message.Set("i", uint32(std::chrono::duration_cast<Seconds>(watcher.interval).count()));
            message.Set("dt", uint32(elapsed.count()));
            message.Set("w", sWorldUpdateTime.GetAverageUpdateTime());
            message.Set("w95", sWorldUpdateTime.GetPercentile(95));
            message.Set("p", online.realPlayers);
            message.Set("b", online.bots);
            message.Set("e", sMapLayerMgr->IsEnabled());
            message.Set("a", sMapLayerMgr->IsAutomatic());
            message.Set("ct", RoundToTenth(ToMilliseconds(changeTime - watcher.changeTime)));
            message.Set("maps", std::move(maps));
            message.Send(player);

            watcher.changeTime = changeTime;
            watcher.last = now;
            watcher.next = now + watcher.interval;
        }

        static void AddMap(JsonValue& maps, Player const* player, LoadWatcher& watcher, uint32 mapId,
            Milliseconds elapsed)
        {
            uint32 const maxLayers = sMapLayerMgr->GetMaxLayers(mapId);
            uint32 const activeLayers = sMapLayerMgr->GetActiveLayers(mapId);

            JsonValue layers;
            layers.SetArray();
            bool isListed = maxLayers > 1;
            for (Map const* layer : sMapMgr->GetAllLayers(mapId))
            {
                LayerMark& mark = watcher.layers[{ mapId, layer->GetLayer() }];
                uint32 const ticks = layer->GetTickCount() - mark.ticks;
                double const tickMs = ticks ? ToMilliseconds(layer->GetUpdateTime() - mark.time) / ticks : 0.0;
                mark = { layer->GetUpdateTime(), layer->GetTickCount() };

                DarkChaos::MapLayer::Population const population = layer->GetPopulation();
                isListed = isListed || population.All() || tickMs >= MIN_TICK_LISTED;

                JsonValue row;
                row.SetArray();
                row.Push(JsonValue(population.realPlayers));
                row.Push(JsonValue(population.bots));
                row.Push(JsonValue(RoundToTenth(tickMs)));
                row.Push(JsonValue(RoundToTenth(ticks * 1000.0 / elapsed.count())));
                row.Push(JsonValue(RoundToTenth(layer->GetGuidRangeUse() * 100.0)));
                row.Push(JsonValue(layer->GetLayer() < activeLayers));
                layers.Push(std::move(row));
            }

            MapLayerMgr::ChangeCounts const counts = sMapLayerMgr->GetChanges(mapId);
            MapLayerMgr::ChangeCounts& marked = watcher.changes[mapId];
            JsonValue changes;
            changes.SetObject();
            for (std::size_t i = 0; i < counts.size(); ++i)
                if (counts[i] != marked[i])
                    changes.Set(ReasonKeys[i], JsonValue(counts[i] - marked[i]));

            marked = counts;
            if (!isListed)
                return;

            JsonValue entry;
            entry.SetObject();
            entry.Set("m", JsonValue(mapId));
            entry.Set("n", JsonValue(GetMapName(player, mapId)));
            entry.Set("x", JsonValue(maxLayers));
            entry.Set("o", JsonValue(activeLayers));
            entry.Set("c", std::move(changes));
            entry.Set("l", std::move(layers));
            maps.Push(std::move(entry));
        }

        static void SendNewWarnings(Player* player, LoadWatcher& watcher)
        {
            auto const& warnings = sMapLayerMgr->GetWarnings();
            if (warnings.empty() || IsSame(warnings.back(), watcher.warning))
                return;

            auto const lastSent = std::find_if(warnings.rbegin(), warnings.rend(),
                [&watcher](MapLayerMgr::Warning const& warning) { return IsSame(warning, watcher.warning); });

            Seconds const now = GameTime::GetGameTime();
            JsonValue list;
            list.SetArray();
            for (auto itr = lastSent.base(); itr != warnings.end(); ++itr)
            {
                JsonValue row;
                row.SetArray();
                row.Push(JsonValue(uint32(std::max(now - itr->time, Seconds(0)).count())));
                row.Push(JsonValue(itr->text));
                list.Push(std::move(row));
            }

            JsonMessage message(Module::LAYERS, Opcode::Layers::SMSG_GM_WARNINGS);
            message.Set("w", std::move(list));
            message.Set("all", lastSent == warnings.rend());
            message.Send(player);
            watcher.warning = warnings.back();
        }

        std::unordered_map<ObjectGuid, Viewer> _viewers;
        std::unordered_map<ObjectGuid, LoadWatcher> _loadWatchers;
    };

    static bool IsAllowedToAsk(Player* player)
    {
        if (!player || IsBotRecipient(player))
            return false;

        Throttle* throttle = player->CustomData.GetDefault<Throttle>("DCLayersThrottle");
        return throttle->bucket.TryConsume(REQUEST_BURST, REQUESTS_PER_SECOND, getMSTime());
    }

    static void HandleWatch(Player* player, ParsedMessage const& msg)
    {
        if (!IsAllowedToAsk(player))
            return;

        JsonValue const request = GetJsonData(msg);
        LayerDisplay::Instance().Watch(player,
            request.HasKey("n") ? Optional<bool>(request["n"].AsBool()) : Optional<bool>());
    }

    static void HandleGoNow(Player* player, ParsedMessage const& /*msg*/)
    {
        if (IsAllowedToAsk(player) && player->IsInWorld() && sMapLayerMgr->IsEnabled())
            LayerDisplay::Instance().GoNow(player);
    }

    static void HandleLoadWatch(Player* player, ParsedMessage const& msg)
    {
        if (!IsAllowedToAsk(player))
            return;

        if (!CheckAddonPermission(player, Module::LAYERS, SEC_GAMEMASTER))
        {
            SendPermissionDenied(player, Module::LAYERS);
            return;
        }

        JsonValue const request = GetJsonData(msg);
        Seconds const interval = request.HasKey("i") ? Seconds(request["i"].AsUInt32()) : DEFAULT_LOAD_INTERVAL;
        LayerDisplay::Instance().WatchLoad(player, std::clamp(interval, MIN_LOAD_INTERVAL, MAX_LOAD_INTERVAL));
    }

    static void HandleLoadStop(Player* player, ParsedMessage const& /*msg*/)
    {
        if (player)
            LayerDisplay::Instance().StopWatchingLoad(player->GetGUID());
    }
} // namespace Layers
} // namespace DCAddon

class dc_addon_layers_world : public WorldScript
{
public:
    dc_addon_layers_world() : WorldScript("dc_addon_layers_world", { WORLDHOOK_ON_UPDATE }) { }

    void OnUpdate(uint32 /*diff*/) override
    {
        DCAddon::Layers::LayerDisplay::Instance().Update();
    }
};

class dc_addon_layers_player : public PlayerScript
{
public:
    dc_addon_layers_player() : PlayerScript("dc_addon_layers_player", { PLAYERHOOK_ON_LOGOUT }) { }

    void OnPlayerLogout(Player* player) override
    {
        if (!DCAddon::IsBotRecipient(player))
            DCAddon::Layers::LayerDisplay::Instance().Forget(player->GetGUID());
    }
};

void AddSC_dc_addon_layers()
{
    using namespace DCAddon;

    bool const isEnabled = sConfigMgr->GetOption<bool>("DC.AddonProtocol.Layers.Enable", true);
    MessageRouter::Instance().SetModuleEnabled(Module::LAYERS, isEnabled);
    if (!isEnabled)
        return;

    DC_REGISTER_HANDLER(Module::LAYERS, Opcode::Layers::CMSG_WATCH, Layers::HandleWatch);
    DC_REGISTER_HANDLER(Module::LAYERS, Opcode::Layers::CMSG_GO_NOW, Layers::HandleGoNow);
    DC_REGISTER_HANDLER(Module::LAYERS, Opcode::Layers::CMSG_GM_WATCH, Layers::HandleLoadWatch);
    DC_REGISTER_HANDLER(Module::LAYERS, Opcode::Layers::CMSG_GM_STOP, Layers::HandleLoadStop);
    LOG_INFO("dc.addon", "Layers (LAYR) module handlers registered");

    new dc_addon_layers_world();
    new dc_addon_layers_player();
}
