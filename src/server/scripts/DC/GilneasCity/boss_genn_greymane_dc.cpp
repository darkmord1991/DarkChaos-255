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

// Genn Greymane, King of Gilneas: the last boss of Gilneas City (map 815).

#include "CreatureScript.h"
#include "gilneas_city_dc.h"

namespace GilneasCityDC
{
enum GennSpells
{
    SPELL_DRAIN_LIFE     = 17620,
    SPELL_MORTAL_STRIKE  = 16856,
    SPELL_CURSE_OF_AGONY = 37334,
    SPELL_FEAR           = 22678
};

enum GennEvents
{
    EVENT_DRAIN_LIFE = 1,
    EVENT_MORTAL_STRIKE,
    EVENT_CURSE_OF_AGONY
};

// Per second. Drain Life adds about 550 of its own at level 136.
enum GennAmounts
{
    AMOUNT_DRAIN_LIFE     = 1400,
    AMOUNT_CURSE_OF_AGONY = 900
};

float const GennCurseRange = 30.0f;
float const GennFearRange = 20.0f;
}

struct boss_genn_greymane_dc : public BossAI
{
    boss_genn_greymane_dc(Creature* creature) : BossAI(creature, GilneasCityDC::DATA_GENN) { }

    void Reset() override
    {
        BossAI::Reset();

        ScheduleHealthCheckEvent(50, [this]
        {
            Talk(GilneasCityDC::SAY_HALF);
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, GilneasCityDC::GennFearRange, true))
                DoCast(target, GilneasCityDC::SPELL_FEAR, true);
        });
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(GilneasCityDC::EVENT_CURSE_OF_AGONY, 1s);
        events.ScheduleEvent(GilneasCityDC::EVENT_MORTAL_STRIKE, 2s);
        events.ScheduleEvent(GilneasCityDC::EVENT_DRAIN_LIFE, 4s);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(GilneasCityDC::SAY_AGGRO);
    }

    void JustDied(Unit* killer) override
    {
        BossAI::JustDied(killer);
        Talk(GilneasCityDC::SAY_DEATH);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case GilneasCityDC::EVENT_DRAIN_LIFE:
                if (Unit* victim = me->GetVictim())
                    GilneasCityDC::CastWithAmount(me, victim, GilneasCityDC::SPELL_DRAIN_LIFE,
                        GilneasCityDC::AMOUNT_DRAIN_LIFE);
                events.ScheduleEvent(eventId, 20s, 25s);
                break;
            case GilneasCityDC::EVENT_MORTAL_STRIKE:
                DoCastVictim(GilneasCityDC::SPELL_MORTAL_STRIKE);
                events.ScheduleEvent(eventId, 17s, 20s);
                break;
            case GilneasCityDC::EVENT_CURSE_OF_AGONY:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, GilneasCityDC::GennCurseRange, true))
                    GilneasCityDC::CastWithAmount(me, target, GilneasCityDC::SPELL_CURSE_OF_AGONY,
                        GilneasCityDC::AMOUNT_CURSE_OF_AGONY);
                events.ScheduleEvent(eventId, 10s, 15s);
                break;
            default:
                break;
        }
    }
};

void AddSC_boss_genn_greymane_dc()
{
    RegisterGilneasCityCreatureAI(boss_genn_greymane_dc);
}
