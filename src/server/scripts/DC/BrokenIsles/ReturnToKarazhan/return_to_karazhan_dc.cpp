/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for
 * more details.
 *
 * You should have received a copy of the GNU Affero General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * Return to Karazhan: Khadgar beside the entrance and the portals back to it (map 1651).
 *
 * Neither has a script in LegionCore 7.3.5: Khadgar only gives his quests there, and the portals cast a teleport spell
 * (232406) this client does not know.
 *
 *   npc_khadgar_entrance_rtk                 creature 115496
 *   go_portal_to_entrance_rtk                object 266858
 *
 * What is new here: Khadgar takes a group to the upper half (Curator, Shade of Medivh, Mana Devourer, Viz'aduum)
 * without the lower one. In Legion the dungeon finder and a door that a click opens do it. Bots need neither: the doors
 * open with Moroes' death, and bots go where the person of their group goes.
 */

#include "GameObjectAI.h"
#include "GossipDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "return_to_karazhan_dc.h"

using namespace ReturnToKarazhan;

namespace
{
enum KhadgarTexts
{
    SAY_DIVIDE                  = 0,
    SAY_BE_ON_YOUR_GUARD        = 1
};
}

struct npc_khadgar_entrance_rtk : public ScriptedAI
{
    npc_khadgar_entrance_rtk(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        scheduler.Schedule(3s, [this](TaskContext context)
        {
            bool somebody = false;
            ForEachPlayer(me->GetMap(), [&](Player* player)
            {
                somebody |= me->IsWithinDist3d(player, 30.0f);
            });
            if (!somebody)
            {
                context.Repeat(2s);
                return;
            }

            Talk(SAY_DIVIDE);
            context.Schedule(11s, [this](TaskContext /*context*/)
            {
                Talk(SAY_BE_ON_YOUR_GUARD);
            });
        });
    }

    void sGossipHello(Player* player) override
    {
        ClearGossipMenuFor(player);
        if (me->IsQuestGiver())
            player->PrepareQuestMenu(me->GetGUID());
        if (CanGoUp(player))
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Take us to the upper half of the tower.", GOSSIP_SENDER_MAIN,
                GOSSIP_ACTION_INFO_DEF + 1);
        SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
    }

    void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
    {
        CloseGossipMenuFor(player);
        if (CanGoUp(player))
            me->GetInstanceScript()->SetData(DATA_GO_UP, 1);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    bool CanGoUp(Player* player) const
    {
        InstanceScript* instance = me->GetInstanceScript();
        return instance && !instance->IsEncounterInProgress() && !player->IsInCombat();
    }
};

struct go_portal_to_entrance_rtk : public GameObjectAI
{
    go_portal_to_entrance_rtk(GameObject* object) : GameObjectAI(object) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        if (!reportUse && !player->IsInCombat())
            player->NearTeleportTo(EntrancePos.GetPositionX(), EntrancePos.GetPositionY(),
                EntrancePos.GetPositionZ() + 0.5f, EntrancePos.GetOrientation());
        return true;
    }
};

void AddSC_return_to_karazhan_dc()
{
    RegisterRTKCreatureAI(npc_khadgar_entrance_rtk);
    RegisterGameObjectAI(go_portal_to_entrance_rtk);
}
