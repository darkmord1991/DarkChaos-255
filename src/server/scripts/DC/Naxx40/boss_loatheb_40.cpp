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
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "CreatureScript.h"
#include "ScriptedCreature.h"
#include "naxx40_instance.h"
#include "naxx40_raid_size.h"

enum Spells
{
    SPELL_NECROTIC_AURA                         = 55593, // no healing for 17 seconds; taken away earlier, see below
    SPELL_POISON_SHOCK                          = 947014,
    SPELL_INEVITABLE_DOOM                       = 947087,
    SPELL_REMOVE_CURSE                          = 30281  // He periodically removes all curses on himself
};

enum Events
{
    EVENT_NECROTIC_AURA                         = 1,
    EVENT_NECROTIC_AURA_FADING                  = 2,
    EVENT_NECROTIC_AURA_REMOVED                 = 3,
    EVENT_POISON_SHOCK                          = 4,
    EVENT_INEVITABLE_DOOM                       = 5,
    EVENT_REMOVE_CURSE                          = 6,
    EVENT_SUMMON_SPORE                          = 7
};

// Healing works for five seconds out of twenty. Everybody heals in that time, nobody outside of it; shields always
// work.
constexpr Milliseconds NECROTIC_AURA_CYCLE = 20s;
constexpr Milliseconds NECROTIC_AURA_WARNING = 12s;
constexpr Milliseconds NECROTIC_AURA_END = 15s;

enum Texts
{
    SAY_NECROTIC_AURA_APPLIED                   = 0,
    SAY_NECROTIC_AURA_REMOVED                   = 1,
    SAY_NECROTIC_AURA_FADING                    = 2
};

class boss_loatheb_40 : public CreatureScript
{
public:
    boss_loatheb_40() : CreatureScript("boss_loatheb_40") { }

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return GetNaxxramasAI<boss_loatheb_40AI>(pCreature);
    }

    struct boss_loatheb_40AI : public BossAI
    {
        explicit boss_loatheb_40AI(Creature* c) : BossAI(c, BOSS_LOATHEB), summons(me)
        {
            me->SetHomePosition(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation());
        }

        uint8 doomCounter;
        EventMap events;
        SummonList summons;

        void Reset() override
        {
            BossAI::Reset();
            events.Reset();
            summons.DespawnAll();
            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_NECROTIC_AURA);
            doomCounter = 0;
        }

        void JustSummoned(Creature* cr) override
        {
            cr->SetInCombatWithZone();
            summons.Summon(cr);
        }

        void JustEngagedWith(Unit* who) override
        {
            BossAI::JustEngagedWith(who);
            me->SetInCombatWithZone();
            events.ScheduleEvent(EVENT_NECROTIC_AURA, 10s);
            events.ScheduleEvent(EVENT_POISON_SHOCK, 5s);
            events.ScheduleEvent(EVENT_INEVITABLE_DOOM, 2min);
            events.ScheduleEvent(EVENT_SUMMON_SPORE, 15s);
            events.ScheduleEvent(EVENT_REMOVE_CURSE, 5s);
        }

        void JustDied(Unit* killer) override
        {
            BossAI::JustDied(killer);
            summons.DespawnAll();
            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_NECROTIC_AURA);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim() || !IsInRoom())
                return;

            events.Update(diff);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            switch (events.ExecuteEvent())
            {
                case EVENT_SUMMON_SPORE:
                    me->CastSpell(me, SPELL_SUMMON_SPORE_40, true);
                    // One spore helps five players.
                    events.Repeat(Seconds(Naxx40::ByRaidSize(me, 30, 13)));
                    break;
                case EVENT_NECROTIC_AURA:
                    if (me->CastSpell(me, SPELL_NECROTIC_AURA, true) != SPELL_CAST_OK)
                    {
                        events.Repeat(100ms);
                        break;
                    }
                    Talk(SAY_NECROTIC_AURA_APPLIED);
                    events.ScheduleEvent(EVENT_NECROTIC_AURA_FADING, NECROTIC_AURA_WARNING);
                    events.ScheduleEvent(EVENT_NECROTIC_AURA_REMOVED, NECROTIC_AURA_END);
                    events.Repeat(NECROTIC_AURA_CYCLE);
                    break;
                case EVENT_NECROTIC_AURA_FADING:
                    Talk(SAY_NECROTIC_AURA_FADING);
                    break;
                case EVENT_NECROTIC_AURA_REMOVED:
                    instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_NECROTIC_AURA);
                    Talk(SAY_NECROTIC_AURA_REMOVED);
                    break;
                case EVENT_POISON_SHOCK:
                    events.Repeat(me->CastSpell(me, SPELL_POISON_SHOCK, true) == SPELL_CAST_OK ? 6000ms : 100ms);
                    break;
                case EVENT_INEVITABLE_DOOM:
                    if (me->CastSpell(me, SPELL_INEVITABLE_DOOM, false) == SPELL_CAST_OK)
                    {
                        ++doomCounter;
                        events.Repeat(doomCounter < 6 ? 30s : 15s);
                    }
                    else
                        events.Repeat(100ms);
                    break;
                case EVENT_REMOVE_CURSE:
                    me->CastSpell(me, SPELL_REMOVE_CURSE, true);
                    events.Repeat(30s);
                    break;
            }
            DoMeleeAttackIfReady();
        }

        bool IsInRoom()
        {
            // Calculate the distance between his home position to the gate
            if (me->GetExactDist(me->GetHomePosition().GetPositionX(),
                                 me->GetHomePosition().GetPositionY(),
                                 me->GetHomePosition().GetPositionZ()) > 50.0f)
            {
                EnterEvadeMode();
                return false;
            }
            return true;
        }
    };
};

void AddSC_boss_loatheb_40()
{
    new boss_loatheb_40();
}
