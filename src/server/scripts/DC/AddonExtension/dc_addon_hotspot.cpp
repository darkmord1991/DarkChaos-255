/*
 * Dark Chaos - Hotspot Addon Module Handler
 * ==========================================
 *
 * Handles DC|SPOT|... messages for Hotspot XP bonus zones.
 * Integrates with ac_hotspots.cpp
 *
 * Copyright (C) 2024 Dark Chaos Development Team
 */

#include "dc_addon_namespace.h"
#include "ScriptMgr.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "WorldSession.h"
#include "WorldPacket.h"
#include "Opcodes.h"
#include "Log.h"
#include "GameTime.h"
#include "DBCStores.h"
#include "World.h"
#include "WorldSessionMgr.h"
#include "DC/Hotspot/HotspotMgr.h"
#include "DC/Hotspot/HotspotJson.h"
#include <algorithm>

// Defined in HotspotMgr.cpp.
extern uint32 GetHotspotXPBonusPercentage();

namespace DCAddon
{
namespace Hotspot
{
    // Module identifier
    constexpr char const* MODULE_HOTSPOT = Module::HOTSPOT;

    // =======================================================================
    // Native transport bridge (CMSG_REQUEST_HOTSPOT / SMSG_HOTSPOT). Falls back
    // to the addon (chat) protocol when HOTSPOT_NATIVE is not negotiated. Both
    // request responses and spawn/expire broadcasts pick transport per-player.
    // =======================================================================
    namespace BridgeOpcode
    {
        enum : uint16
        {
            CMSG_REQUEST_HOTSPOT = ::CMSG_REQUEST_HOTSPOT,
            SMSG_HOTSPOT         = ::SMSG_HOTSPOT,
        };
    }

    static DCAddon::TransportPolicyDecision ResolveHotspotTransport(Player* player)
    {
        DCAddon::TransportPolicyRequest request;
        request.featureName = "hotspot";
        request.nativeCapability =
            DCAddon::ProtocolVersion::Capability::HOTSPOT_NATIVE;
        return DCAddon::ResolveTransportPolicy(player, request);
    }

    static void SendNativeHotspotPayload(Player* player, uint8 logicalOpcode,
        std::string const& payload)
    {
        if (!player || !player->GetSession() || payload.empty())
            return;

        WorldPacket data(BridgeOpcode::SMSG_HOTSPOT,
            sizeof(uint32) + payload.size() + 1);
        data << uint32(logicalOpcode);
        data << payload;
        player->GetSession()->SendPacket(&data);

        std::string preview = "logical="
            + std::to_string(static_cast<uint32>(logicalOpcode))
            + "|bytes=" + std::to_string(payload.size());
        DCAddon::LogNativeS2CMessage(player, MODULE_HOTSPOT, logicalOpcode,
            BridgeOpcode::SMSG_HOTSPOT, data.size(), preview, true, 0);
    }

    // Transport-aware send: native dedicated opcode when negotiated and the
    // payload fits the client's reader, else addon.
    static void SendHotspotMessage(Player* player,
        DCAddon::JsonMessage const& msg)
    {
        if (ResolveHotspotTransport(player).UsesNative())
        {
            std::string const payload = msg.Encode();
            if (DCAddon::NativePayloadFits(player, payload.size(),
                    DCAddon::LegacyNativePayloadMax::HOTSPOT))
            {
                SendNativeHotspotPayload(player, msg.GetOpcode(), payload);
                return;
            }
        }

        msg.Send(player);
    }

    static uint32 ReadHotspotId(ParsedMessage const& msg)
    {
        if (IsJsonMessage(msg))
        {
            JsonValue json = GetJsonData(msg);
            if (json.IsObject())
            {
                if (json.HasKey("id"))
                    return static_cast<uint32>(json["id"].AsUInt32());
                if (json.HasKey("hotspotId"))
                    return static_cast<uint32>(json["hotspotId"].AsUInt32());
            }
            return 0;
        }

        return msg.GetUInt32(0);
    }

    // Active hotspots sorted by id, expired entries dropped. (::Hotspot is the
    // global struct; unqualified it would resolve to this namespace.)
    static std::vector<::Hotspot> GetActiveHotspotsSorted()
    {
        std::vector<::Hotspot> active = sHotspotMgr->GetGrid().GetAll();
        time_t now = GameTime::GetGameTime().count();
        active.erase(std::remove_if(active.begin(), active.end(),
            [now](::Hotspot const& hotspot) { return hotspot.expireTime <= now; }),
            active.end());
        std::sort(active.begin(), active.end(),
            [](::Hotspot const& a, ::Hotspot const& b) { return a.id < b.id; });
        return active;
    }

    // List version: changes whenever the active set changes (spawn, expire,
    // admin clear). Lets clients poll cheaply -- a request echoing the current
    // version gets a tiny "unchanged" reply instead of the full list.
    static uint32 ComputeHotspotListVersion(std::vector<::Hotspot> const& hotspots)
    {
        uint32 version = 2166136261u;
        auto mix = [&version](uint32 value)
        {
            version ^= value;
            version *= 16777619u;
        };

        mix(static_cast<uint32>(hotspots.size()));
        for (::Hotspot const& hotspot : hotspots)
        {
            mix(hotspot.id);
            mix(static_cast<uint32>(hotspot.expireTime));
        }

        return version ? version : 1u;
    }

    // Handler: Get list of active hotspots (served from the in-memory grid;
    // no world-thread DB roundtrip).
    static void HandleGetList(Player* player, ParsedMessage const& msg)
    {
        std::vector<::Hotspot> active = GetActiveHotspotsSorted();
        uint32 version = ComputeHotspotListVersion(active);

        uint32 clientVersion = 0;
        if (IsJsonMessage(msg))
        {
            JsonValue json = GetJsonData(msg);
            if (json.IsObject() && json.HasKey("v"))
                clientVersion = json["v"].AsUInt32();
        }

        if (clientVersion && clientVersion == version)
        {
            SendHotspotMessage(player,
                JsonMessage(MODULE_HOTSPOT, Opcode::Hotspot::SMSG_HOTSPOT_LIST)
                    .Set("unchanged", true)
                    .Set("v", version));
            return;
        }

        // Get XP bonus from config (same for all hotspots)
        uint32 xpBonus = GetHotspotXPBonusPercentage();
        time_t now = GameTime::GetGameTime().count();

        JsonValue hotspots; hotspots.SetArray();
        for (::Hotspot const& hotspot : active)
            hotspots.Push(DCHotspotJson::Compact(hotspot, xpBonus, now));

        SendHotspotMessage(player,
            JsonMessage(MODULE_HOTSPOT, Opcode::Hotspot::SMSG_HOTSPOT_LIST)
                .Set("hotspots", hotspots)
                .Set("v", version));
    }

    // Handler: Get specific hotspot info
    static void HandleGetInfo(Player* player, ParsedMessage const& msg)
    {
        uint32 hotspotId = ReadHotspotId(msg);
        if (!hotspotId)
        {
            SendHotspotMessage(player,
                JsonMessage(MODULE_HOTSPOT, Opcode::Hotspot::SMSG_HOTSPOT_INFO)
                    .Set("found", false)
                    .Set("error", "Missing hotspot id"));
            return;
        }

        ::Hotspot const* hotspot = sHotspotMgr->GetGrid().GetById(hotspotId);
        time_t now = GameTime::GetGameTime().count();
        if (!hotspot || hotspot->expireTime <= now)
        {
            SendHotspotMessage(player,
                JsonMessage(MODULE_HOTSPOT, Opcode::Hotspot::SMSG_HOTSPOT_INFO)
                    .Set("found", false)
                    .Set("id", hotspotId));
            return;
        }

        JsonValue hs = DCHotspotJson::Compact(*hotspot, GetHotspotXPBonusPercentage(), now);

        JsonMessage reply(MODULE_HOTSPOT, Opcode::Hotspot::SMSG_HOTSPOT_INFO);
        reply.Set("found", true);
        // Flatten hotspot fields at top-level for legacy consumers.
        for (auto const& [k, v] : hs.AsObject())
            reply.Set(k, v);
        SendHotspotMessage(player, reply);
    }

    // Handler: Teleport to hotspot (GM only or with item)
    static void HandleTeleport(Player* player, ParsedMessage const& msg)
    {
        uint32 hotspotId = ReadHotspotId(msg);
        if (!hotspotId)
        {
            SendHotspotMessage(player,
                JsonMessage(MODULE_HOTSPOT, Opcode::Hotspot::SMSG_TELEPORT_RESULT)
                    .Set("success", false)
                    .Set("error", "Missing hotspot id"));
            return;
        }

        // Must match the ".hotspot tp" chat command, which is SEC_GAMEMASTER.
        // This path used to sit one rank lower (SEC_MODERATOR), so a moderator
        // could do over the addon protocol what the command denied them.
        bool canTeleport = player->GetSession()->GetSecurity() >= SEC_GAMEMASTER;

        // Could also check for teleport item here
        // uint32 teleportItemId = sConfigMgr->GetOption<uint32>("Hotspot.TeleportItemId", 0);
        // if (teleportItemId > 0 && player->HasItemCount(teleportItemId, 1))
        //     canTeleport = true;

        if (!canTeleport)
        {
            SendHotspotMessage(player,
                JsonMessage(MODULE_HOTSPOT, Opcode::Hotspot::SMSG_TELEPORT_RESULT)
                    .Set("success", false)
                    .Set("id", hotspotId)
                    .Set("error", "No permission to teleport"));
            return;
        }

        ::Hotspot const* hotspot = sHotspotMgr->GetGrid().GetById(hotspotId);
        if (!hotspot || !hotspot->IsActive())
        {
            SendHotspotMessage(player,
                JsonMessage(MODULE_HOTSPOT, Opcode::Hotspot::SMSG_TELEPORT_RESULT)
                    .Set("success", false)
                    .Set("id", hotspotId)
                    .Set("error", "Hotspot not found or expired"));
            return;
        }

        player->GetMovementMgr().TeleportTo(hotspot->mapId, hotspot->x, hotspot->y, hotspot->z,
            player->GetOrientation());

        SendHotspotMessage(player,
            JsonMessage(MODULE_HOTSPOT, Opcode::Hotspot::SMSG_TELEPORT_RESULT)
                .Set("success", true)
                .Set("id", hotspotId));
    }

    // Note: spawn/expire pushes to clients are broadcast via the WORLD module
    // (see HotspotMgr::RegisterHotspot / CleanupExpiredHotspots). The HOTSPOT
    // module here serves on-demand list/info/teleport requests only.

    // Register all handlers
    void RegisterHandlers()
    {
        DC_REGISTER_HANDLER(MODULE_HOTSPOT, Opcode::Hotspot::CMSG_GET_LIST, HandleGetList);
        DC_REGISTER_HANDLER(MODULE_HOTSPOT, Opcode::Hotspot::CMSG_GET_INFO, HandleGetInfo);
        DC_REGISTER_HANDLER(MODULE_HOTSPOT, Opcode::Hotspot::CMSG_TELEPORT, HandleTeleport);

        LOG_INFO("dc.addon", "Hotspot module handlers registered");
    }

}  // namespace Hotspot
}  // namespace DCAddon

// Native transport receive hook: decodes CMSG_REQUEST_HOTSPOT and routes it
// through the shared MessageRouter so native and addon clients hit the same
// handlers. Responses pick their transport in SendHotspotMessage().
class HotspotNativeServerScript : public ServerScript
{
public:
    HotspotNativeServerScript()
        : ServerScript("HotspotNativeServerScript",
            { SERVERHOOK_CAN_PACKET_RECEIVE })
    {
    }

private:
    bool CanPacketReceive(WorldSession* session,
        WorldPacket const& packet) override
    {
        if (packet.GetOpcode()
            != DCAddon::Hotspot::BridgeOpcode::CMSG_REQUEST_HOTSPOT)
        {
            return true;
        }

        return DCAddon::HandleNativeModuleRequest(session, packet,
            DCAddon::Hotspot::BridgeOpcode::CMSG_REQUEST_HOTSPOT,
            DCAddon::Hotspot::MODULE_HOTSPOT);
    }
};

void AddSC_dc_addon_hotspot()
{
    DCAddon::Hotspot::RegisterHandlers();
    new HotspotNativeServerScript();
}
