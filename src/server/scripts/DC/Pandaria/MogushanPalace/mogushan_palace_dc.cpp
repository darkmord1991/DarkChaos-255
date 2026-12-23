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
 * Mogu'shan Palace (map 994): the lift and the scout in the cave.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/MogushanPalace/boss_trial_of_the_king.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_glintrok_scout_2               creature 61399
 *   go_mogushan_palace_lift            gameobject 212162, the Mogu Elevator with the jade quilen
 *
 * The trash in the halls has SmartAI (05_ of the SQL set), the Glintrok kinds are in boss_gekkan_dc.cpp.
 *
 * DC deltas vs LoA:
 *   * The scout warns the others with his call, and the ironhide among them raises his shield. LoA sent the three
 *     nearest saurok 30 yards ahead, over the edge of the cave.
 *   * The lift. LoA's core lets it go up and down by itself; ours waits at each end for a state change.
 */

#include "GameObject.h"
#include "GameObjectAI.h"
#include "GameObjectScript.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include "mogushan_palace_dc.h"

namespace MogushanPalace::Halls
{
enum Spells
{
    SPELL_SCOUT_WARNING             = 119076,
    SPELL_IRON_PROTECTOR            = 118958
};

// 61399 - Glintrok Scout: sees the group come down and warns the others.
struct npc_glintrok_scout_2 : public ScriptedAI
{
    npc_glintrok_scout_2(Creature* creature) : ScriptedAI(creature) { }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_warned && who->IsPlayer() && me->IsWithinDistInMap(who, 15.0f))
        {
            _warned = true;
            me->SetFacingTo(float(M_PI));
            DoCastSelf(SPELL_SCOUT_WARNING, true);
            if (Creature* ironhide = me->FindNearestCreature(NPC_GLINTROK_IRONHIDE, 100.0f))
                if (!ironhide->HasAura(SPELL_IRON_PROTECTOR))
                    ironhide->CastSpell(ironhide, SPELL_IRON_PROTECTOR, true);
        }

        ScriptedAI::MoveInLineOfSight(who);
    }

private:
    bool _warned = false;
};

// 212162 - Mogu Elevator: waits at the top and at the bottom, long enough to get on.
struct go_mogushan_palace_lift : public GameObjectAI
{
    go_mogushan_palace_lift(GameObject* go) : GameObjectAI(go)
    {
        ScheduleDeparture();
    }

    void JustReachedStopPoint() override
    {
        ScheduleDeparture();
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    void ScheduleDeparture()
    {
        _scheduler.CancelAll();
        _scheduler.Schedule(10s, [this](TaskContext const& /*context*/)
        {
            me->SetGoState(me->GetGoState() == GO_STATE_READY ? GO_STATE_ACTIVE : GO_STATE_READY);
        });
    }

    TaskScheduler _scheduler;
};
}

void AddSC_mogushan_palace_dc()
{
    using namespace MogushanPalace;
    using namespace MogushanPalace::Halls;
    RegisterMGPCreatureAI(npc_glintrok_scout_2);
    RegisterGameObjectAI(go_mogushan_palace_lift);
}
