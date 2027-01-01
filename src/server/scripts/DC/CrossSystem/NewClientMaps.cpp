/*
 * Copyright (C) 2025+ DarkChaos-255 Custom Scripts
 *
 * Maps that only the native client has. The old client gets no new content since 2026-12-31, and a client that is sent
 * to a map it does not have can close itself. So every way in (portal, finder, summon, .tele) ends here for it, with a
 * line that says why.
 *
 * The native client tells the server at its handshake that it shows the reagent bag; the old one never does. A player
 * who has not finished the handshake yet (the first seconds after the login) counts as an old client.
 */

#include "Chat.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "WorldSession.h"

#include <algorithm>
#include <array>

namespace
{
    // 859 Zul'Gurub, 938 End Time, 939 Well of Eternity, 940 Hour of Twilight
    constexpr std::array<uint32, 4> NEW_CLIENT_MAPS = { 859, 938, 939, 940 };

    bool IsBot(WorldSession const* session)
    {
        return session->IsBot() || session->IsHeadless();
    }
}

class dc_new_client_maps : public PlayerScript
{
public:
    dc_new_client_maps() : PlayerScript("dc_new_client_maps", { PLAYERHOOK_ON_BEFORE_TELEPORT }) { }

    // Runs on map threads too: it reads only the player's own session
    bool OnPlayerBeforeTeleport(Player* player, uint32 mapid, float /*x*/, float /*y*/, float /*z*/,
        float /*orientation*/, uint32 /*options*/, Unit* /*target*/) override
    {
        if (std::find(NEW_CLIENT_MAPS.begin(), NEW_CLIENT_MAPS.end(), mapid) == NEW_CLIENT_MAPS.end())
            return true;

        if (!player || player->GetMapId() == mapid)
            return true;

        WorldSession* session = player->GetSession();
        if (!session || IsBot(session) || session->HasReagentBag())
            return true;

        ChatHandler(session).SendSysMessage("This place exists only in the new Dark Chaos client. "
            "Your client does not have its map, so the way in stays shut for you.");
        return false;
    }
};

void AddSC_dc_new_client_maps()
{
    new dc_new_client_maps();
}
