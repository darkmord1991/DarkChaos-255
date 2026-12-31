/*
 * This file is part of the AzerothCore Project. See AUTHORS file for
 * Copyright information.
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
 * for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Scarlet Citadel (map 816) -- the way in and out: one invisible trigger creature at each end.
//
// Same method as StratholmeDC/npc_stratholme_dc_portal_trigger.cpp, which explains why client area triggers do not work
// on the custom maps. MoveInLineOfSight only runs for a trigger creature because it has a ScriptName.

#include "DC/dc_portal_trigger_ghosts.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "scarlet_citadel_dc.h"

using namespace ScarletCitadelDC;

namespace
{
struct PortalDest
{
    uint32 entry;
    float radius;
    uint32 map;
    float x, y, z, o;
};

// Each radius must stay smaller than the way to the place where the other side puts players down (18 and 24 yards).
PortalDest const Portals[] =
{
    { NPC_PORTAL_IN,  6.0f, MapScarletCitadel, 66.0f,    11.0f,    18.78f,   0.0f   },
    { NPC_PORTAL_OUT, 4.0f, MapFoyer,          2884.45f, -822.01f, 160.333f, 1.953f }
};

PortalDest const* FindPortal(uint32 entry)
{
    for (PortalDest const& portal : Portals)
        if (portal.entry == entry)
            return &portal;

    return nullptr;
}
}

struct npc_scarlet_citadel_dc_portal : public ScriptedAI
{
    npc_scarlet_citadel_dc_portal(Creature* creature) : ScriptedAI(creature),
        _dest(FindPortal(creature->GetEntry())) { }

    void AttackStart(Unit* /*who*/) override { }

    // MoveInLineOfSight never sees ghosts. The trigger outside looks for them, so that a player who released can get
    // back in to the corpse.
    void Reset() override
    {
        scheduler.CancelAll();

        if (!_dest || me->GetMap()->Instanceable())
            return;

        scheduler.Schedule(DCPortalTriggerGhosts::POLL_INTERVAL, [this](TaskContext context)
        {
            for (Player* ghost : DCPortalTriggerGhosts::FindGhostsBoundFor(me, _dest->radius, _dest->map))
                Send(ghost);

            context.Repeat();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_dest || !who->IsPlayer() || me->GetExactDist(who) > _dest->radius)
            return;

        Player* player = who->ToPlayer();
        if (!player->GetMovementMgr().IsBeingTeleported())
            Send(player);
    }

private:
    // TeleportTo checks the level (dungeon_access_template) and tells the player.
    void Send(Player* player) const
    {
        player->GetMovementMgr().TeleportTo(_dest->map, _dest->x, _dest->y, _dest->z, _dest->o);
    }

    PortalDest const* const _dest;
};

void AddSC_npc_scarlet_citadel_dc_portal()
{
    RegisterCreatureAI(npc_scarlet_citadel_dc_portal);
}
