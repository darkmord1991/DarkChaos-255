/*
 * This file is part of the DarkChaos-255 project, based on AzerothCore (GNU AGPL v3).
 *
 * Game master commands for the layers of a continent (game/Maps/MapLayerMgr.h). Layers count from 1 here.
 *
 *   .dca layer info [map]                     the layers of a map with their players, bots and tick time
 *   .dca layer open <map>                     one more layer
 *   .dca layer close <map>                    the last layer takes no more players, and those on it leave
 *   .dca layer go <layer>                     changes your own layer
 *   .dca layer move <player> <layer>          changes the layer of a player or bot
 *   .dca layer auto [player]                  takes the order of go or move back
 *   .dca layer why [player]                   where a player is and what a change waits for
 *   .dca layer storm <map> <moves> <seconds>  stress test: so many random bots per tick change the layer
 *   .dca layer testers [on|off]               on: characters of the gameplay tests stay on their layer (at the start)
 *   .dca layer verify                         the self-check
 */

#include "Chat.h"
#include "CommandScript.h"
#include "Map.h"
#include "MapLayer.h"
#include "MapLayerMgr.h"
#include "MapMgr.h"
#include "Player.h"
#include "StringFormat.h"
#include <algorithm>
#include <string>
#include <vector>

using namespace Acore::ChatCommands;

namespace
{
    // Not the formatting SendErrorMessage: that one prints nothing on the console.
    bool Fail(ChatHandler* handler, std::string const& text)
    {
        handler->SendSysMessage(text);
        handler->SetSentErrorMessage(true);
        return false;
    }

    Player* FindTarget(ChatHandler* handler, Optional<PlayerIdentifier> target)
    {
        if (!target)
            target = PlayerIdentifier::FromTargetOrSelf(handler);

        return target ? target->GetConnectedPlayer() : nullptr;
    }

    bool OrderMove(ChatHandler* handler, Player* player, uint32 number)
    {
        if (!number || !sMapMgr->FindLayer(player->GetMapId(), number - 1))
            return Fail(handler, Acore::StringFormat("Map {} has no layer {}. It can be opened with .dca layer open.",
                player->GetMapId(), number));

        sMapLayerMgr->Order(player, player->GetMapId(), number - 1);
        handler->SendSysMessage(Acore::StringFormat("{} goes to {} as soon as nothing holds the player.",
            player->GetName(), DarkChaos::MapLayer::Name(player->GetMapId(),
            DarkChaos::MapLayer::ToInstanceId(number - 1))));
        return true;
    }
}

class dc_layer_commandscript : public CommandScript
{
public:
    dc_layer_commandscript() : CommandScript("dc_layer_commandscript") { }

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable layerTable =
        {
            { "info",    HandleInfo,    SEC_GAMEMASTER,    Console::Yes },
            { "open",    HandleOpen,    SEC_ADMINISTRATOR, Console::Yes },
            { "close",   HandleClose,   SEC_ADMINISTRATOR, Console::Yes },
            { "go",      HandleGo,      SEC_GAMEMASTER,    Console::No },
            { "move",    HandleMove,    SEC_ADMINISTRATOR, Console::Yes },
            { "auto",    HandleAuto,    SEC_GAMEMASTER,    Console::Yes },
            { "why",     HandleWhy,     SEC_GAMEMASTER,    Console::Yes },
            { "storm",   HandleStorm,   SEC_ADMINISTRATOR, Console::Yes },
            { "testers", HandleTesters, SEC_ADMINISTRATOR, Console::Yes },
            { "verify",  HandleVerify,  SEC_GAMEMASTER,    Console::Yes }
        };
        static ChatCommandTable dcaTable =
        {
            { "layer", layerTable }
        };
        static ChatCommandTable commandTable =
        {
            { "dca", dcaTable }
        };
        return commandTable;
    }

    static bool HandleInfo(ChatHandler* handler, Optional<uint32> mapId)
    {
        if (!sMapLayerMgr->IsEnabled())
            return Fail(handler, "Layers are off (DC.Layers.Enable, DC.Layers.Maps).");

        if (!mapId && handler->GetPlayer())
            mapId = handler->GetPlayer()->GetMapId();

        if (!mapId)
            return Fail(handler, "Name a map.");

        std::vector<MapLayerMgr::LayerInfo> const layers = sMapLayerMgr->GetInfo(*mapId);
        if (layers.empty())
            return Fail(handler, Acore::StringFormat("Map {} is no continent or not loaded.", *mapId));

        for (MapLayerMgr::LayerInfo const& layer : layers)
            handler->SendSysMessage(Acore::StringFormat("{}: {} players, {} bots, tick {:.1f} ms, guids {:.1f}% used{}",
                layer.name, layer.population.realPlayers, layer.population.bots, layer.tickMs, layer.guidUse * 100.0f,
                layer.isActive ? "" : ", closed"));

        handler->SendSysMessage(Acore::StringFormat("{} of {} layers are open{}.",
            std::ranges::count(layers, true, &MapLayerMgr::LayerInfo::isActive), sMapLayerMgr->GetMaxLayers(*mapId),
            sMapLayerMgr->IsAutomatic() ? "" : ", by command only (DC.Layers.Auto)"));
        return true;
    }

    static bool HandleOpen(ChatHandler* handler, uint32 mapId)
    {
        Map const* layer = sMapLayerMgr->Open(mapId);
        if (!layer)
            return Fail(handler, Acore::StringFormat("Map {} cannot get another layer (DC.Layers.Maps allows {}).",
                mapId, sMapLayerMgr->GetMaxLayers(mapId)));

        handler->SendSysMessage(Acore::StringFormat("Layer {} is open.",
            DarkChaos::MapLayer::Name(mapId, layer->GetInstanceId())));
        return true;
    }

    static bool HandleClose(ChatHandler* handler, uint32 mapId)
    {
        if (!sMapLayerMgr->IsAutomatic())
            return Fail(handler, "Nobody would leave the layer: DC.Layers.Auto is off.");

        if (!sMapLayerMgr->Close(mapId))
            return Fail(handler, Acore::StringFormat("Map {} has only one open layer.", mapId));

        handler->SendSysMessage("The last layer takes no more players. Its bots leave now, real players after a notice "
            "(DC.Layers.CloseNoticeMinutes).");
        return true;
    }

    static bool HandleStorm(ChatHandler* handler, uint32 mapId, uint32 movesPerTick, uint32 seconds)
    {
        constexpr uint32 MAX_MOVES = 200;
        constexpr uint32 MAX_SECONDS = 3600;
        if (!sMapLayerMgr->IsAutomatic() || sMapLayerMgr->GetMaxLayers(mapId) < 2)
            return Fail(handler, "The stress test needs DC.Layers.Auto and a map that may have layers.");

        if (!movesPerTick || movesPerTick > MAX_MOVES || !seconds || seconds > MAX_SECONDS)
            return Fail(handler, Acore::StringFormat("Up to {} moves per tick for up to {} seconds.", MAX_MOVES,
                MAX_SECONDS));

        sMapLayerMgr->StartStorm(mapId, movesPerTick, Seconds(seconds));
        handler->SendSysMessage(Acore::StringFormat("Bots of map {} change the layer at random for {} seconds.", mapId,
            seconds));
        return true;
    }

    static bool HandleGo(ChatHandler* handler, uint32 number)
    {
        return OrderMove(handler, handler->GetPlayer(), number);
    }

    static bool HandleMove(ChatHandler* handler, PlayerIdentifier target, uint32 number)
    {
        Player* player = target.GetConnectedPlayer();
        return player ? OrderMove(handler, player, number) : Fail(handler, "The player is not online.");
    }

    static bool HandleAuto(ChatHandler* handler, Optional<PlayerIdentifier> target)
    {
        Player const* player = FindTarget(handler, target);
        if (!player)
            return Fail(handler, "The player is not online.");

        sMapLayerMgr->CancelOrder(player->GetGUID());
        handler->SendSysMessage(Acore::StringFormat("{} has no order any more and stays until the next arrival.",
            player->GetName()));
        return true;
    }

    static bool HandleWhy(ChatHandler* handler, Optional<PlayerIdentifier> target)
    {
        Player const* player = FindTarget(handler, target);
        if (!player)
            return Fail(handler, "The player is not online.");

        std::string const order = sMapLayerMgr->DescribeOrder(player->GetGUID());
        handler->SendSysMessage(Acore::StringFormat("{} is on {}, {}. A change now would wait for {}.",
            player->GetName(), DarkChaos::MapLayer::Name(player->GetMapId(), player->GetInstanceId()),
            order.empty() ? "no order" : order, MapLayerMgr::GetBlockerText(sMapLayerMgr->GetBlocker(player))));
        return true;
    }

    static bool HandleTesters(ChatHandler* handler, Optional<bool> keeps)
    {
        if (keeps)
            sMapLayerMgr->SetKeepsTesters(*keeps);

        handler->SendSysMessage(sMapLayerMgr->KeepsTesters()
            ? "testers: on. Characters of the gameplay tests come to the first layer and never make room for others."
            : "testers: off until the next start. Characters of the gameplay tests are moved like bots.");
        return true;
    }

    static bool HandleVerify(ChatHandler* handler)
    {
        if (!sMapLayerMgr->IsEnabled())
            return Fail(handler, "Layers are off (DC.Layers.Enable, DC.Layers.Maps).");

        std::vector<std::string> const faults = sMapLayerMgr->Verify();
        for (std::string const& fault : faults)
            handler->SendSysMessage(fault);

        handler->SendSysMessage(faults.empty() ? std::string("verify: ok")
            : Acore::StringFormat("verify: {} faults", faults.size()));
        return true;
    }
};

void AddSC_dc_layer_commandscript()
{
    new dc_layer_commandscript();
}
