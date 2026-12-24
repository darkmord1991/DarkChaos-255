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
 * Tomb of Sargeras: what lives between the bosses. The trash fights with SmartAI; only this needs a script.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TombOfSargeras/boss_Harjatan.cpp), GPL-2.0-or-later like
 * TrinityCore, on which it is built.
 *
 *   npc_tos_sasszine_watcher_dc        creature 121184, 121190
 *
 * Mistress Sassz'ine looks down on the raid before Harjatan: from her balcony when it comes in, and once more when her
 * beast is dead. She fights nobody there.
 */

#include "tomb_of_sargeras_dc.h"

using namespace TombOfSargeras;
using namespace DCLegionToS;

namespace
{
enum WatcherTexts
{
    TEXT_WELCOME                    = 0,
    TEXT_BEAST_DEAD                 = 1,
    TEXT_GUARDS_DEAD                = 2
};

float const WelcomeRadius           = 100.0f;
}

// 121184, 121190 - Mistress Sassz'ine
struct npc_tos_sasszine_watcher_dc : public ScriptedAI
{
    npc_tos_sasszine_watcher_dc(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        _scheduler.Schedule(2s, [this](TaskContext context)
        {
            if (!_instance || Watch())
                return;

            context.Repeat(1s);
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void AttackStart(Unit* /*victim*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    // True when there is nothing left to see.
    bool Watch()
    {
        EncounterState const beast = _instance->GetBossState(DATA_HARJATAN);
        if (me->GetEntry() == NPC_SASSZINE_OUTRO)
        {
            if (beast == DONE && _hasSeenBeast)
                Say(me, TEXT_BEAST_DEAD);

            _hasSeenBeast = beast != DONE;
            return !_hasSeenBeast;
        }

        if (beast != NOT_STARTED)
        {
            SetShown(me, false);
            return true;
        }

        if (!_hasWelcomed)
        {
            if (!GetFighters(me->GetMap(), me->GetPosition(), WelcomeRadius).empty())
            {
                _hasWelcomed = true;
                Say(me, TEXT_WELCOME);
            }
            return false;
        }

        // Her two guards under the balcony.
        if (me->FindNearestCreature(NPC_TIDESCALE_WITCH, WelcomeRadius)
            || me->FindNearestCreature(NPC_TIDESCALE_LEGIONNAIRE, WelcomeRadius))
            return false;

        Say(me, TEXT_GUARDS_DEAD);
        _scheduler.Schedule(8s, [this](TaskContext const& /*context*/)
        {
            SetShown(me, false);
        });
        return true;
    }

    InstanceScript* _instance;
    TaskScheduler _scheduler;
    bool _hasWelcomed = false;
    bool _hasSeenBeast = false;
};

void AddSC_tomb_of_sargeras_dc()
{
    RegisterToSCreatureAI(npc_tos_sasszine_watcher_dc);
}
