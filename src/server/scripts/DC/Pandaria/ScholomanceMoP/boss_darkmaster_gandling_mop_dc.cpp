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
 * Scholomance of Pandaria (map 1007): Darkmaster Gandling, the last boss.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/EasternKingdoms/Scholomance/boss_grandmaster_gandling.cpp at 02665d9f). LoA is
 * GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_darkmaster_gandling_mop_dc         creature 59080
 *   npc_gandling_fresh_subject_mop_dc       creature 59099
 *
 * The fight: he stands and casts. Rise! calls students who failed; Harsh Lesson sends a player alone into one of six
 * side rooms full of Expired Test Subjects. A Fresh one blows up when it dies and takes the others with it; when no
 * Expired one is left, the door opens.
 *
 * DC deltas vs LoA:
 *   * The rooms, their doors and the way back out are the instance's work: see instance_scholomance_mop_dc.cpp.
 *   * Nobody is sent away when he is the only one left in the hall, and never the one Gandling is fighting with.
 *   * When his victim is out of sight he casts at somebody else.
 *   * Rise! really calls students, one every five seconds of the channel. LoA only played the spell.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "../pandaria_script_helpers.h"
#include "scholomance_mop_dc.h"
#include <cmath>
#include <list>

namespace ScholomanceMoP::Gandling
{
enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_SLAY                        = 1,
    SAY_DEATH                       = 2,
    EMOTE_HARSH_LESSON              = 3
};

enum Spells
{
    SPELL_INCINERATE                = 113136,
    SPELL_IMMOLATE                  = 113141,
    SPELL_RISE                      = 113143,
    SPELL_HARSH_LESSON              = 113395,

    // Fresh Test Subject
    SPELL_EXPLOSIVE_PAIN            = 113312
};

Position const HallCenter = { 30.8f, 57.8f, 74.0f, 0.0f };
float const HallRadius = 100.0f;                // the side rooms included
float const HallEndX = 57.0f;                   // the corridor to his hall begins there

float const ExplosionRange = 8.0f;

// 59080 - Darkmaster Gandling
struct boss_darkmaster_gandling_mop_dc : public BossAI
{
    enum Events
    {
        EVENT_INCINERATE            = 1,
        EVENT_IMMOLATE,
        EVENT_RISE,
        EVENT_HARSH_LESSON,
        EVENT_WIPE_CHECK,

        EVENT_STUDENT
    };

    boss_darkmaster_gandling_mop_dc(Creature* creature) : BossAI(creature, DATA_GANDLING)
    {
        me->SetCombatMovement(false);
        DCPandariaSMC::MakeSteadfast(me);
    }

    void Reset() override
    {
        _Reset();
        _students.Reset();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DCPandariaSMC::GatherBots(me->GetMap(), GandlingHallPos, 40.0f);

        events.ScheduleEvent(EVENT_INCINERATE, 500ms);
        events.ScheduleEvent(EVENT_IMMOLATE, 5s, 10s);
        events.ScheduleEvent(EVENT_HARSH_LESSON, 25s, 40s);
        events.ScheduleEvent(EVENT_RISE, 45s);
        events.ScheduleEvent(EVENT_WIPE_CHECK, 5s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        DCPandaria::SayIfText(me, SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        // The students come while he channels
        _students.Update(diff);
        if (_students.ExecuteEvent() == EVENT_STUDENT)
            CallStudent();

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_INCINERATE:
                    if (Unit* target = SelectSeenTarget())
                        DoCast(target, SPELL_INCINERATE);
                    events.Repeat(2500ms, 3s);
                    break;
                case EVENT_IMMOLATE:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0,
                        [this](Unit const* unit) { return CanSee(unit); }))
                        DoCast(target, SPELL_IMMOLATE);
                    events.Repeat(5s, 10s);
                    break;
                case EVENT_RISE:
                    DoCastSelf(SPELL_RISE);
                    _students.RescheduleEvent(EVENT_STUDENT, 1500ms);
                    events.Repeat(70s);
                    break;
                case EVENT_HARSH_LESSON:
                    events.Repeat(GiveLesson() ? 60s : 10s);
                    break;
                case EVENT_WIPE_CHECK:
                    if (IsWipe())
                    {
                        EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                        return;
                    }
                    events.Repeat(3s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }
    }

private:
    // A pupil in his room counts: the fight goes on without him
    bool IsWipe()
    {
        for (Player const* player : DCPandariaSMC::GetFighters(me->GetMap(), HallCenter, HallRadius))
            if (player->GetPositionX() < HallEndX)
                return false;

        return true;
    }

    bool CanSee(Unit const* unit) const
    {
        return unit->IsPlayer() && DCPandariaSMC::RoomOf(unit->GetPosition()) == ROOM_NONE
            && me->IsWithinLOSInMap(unit);
    }

    Unit* SelectSeenTarget()
    {
        Unit* victim = me->GetVictim();
        if (victim && CanSee(victim))
            return victim;

        // A pet or a guardian may hold him as well
        if (victim && !victim->IsPlayer() && me->IsWithinLOSInMap(victim))
            return victim;

        return SelectTarget(SelectTargetMethod::MaxThreat, 0, [this](Unit const* unit) { return CanSee(unit); });
    }

    bool GiveLesson()
    {
        if (!instance->GetData(DATA_LESSON))
            return false;

        uint32 inHall = 0;
        for (Player const* player : DCPandariaSMC::GetFighters(me->GetMap(), HallCenter, HallRadius))
            if (player->GetPositionX() < HallEndX && DCPandariaSMC::RoomOf(player->GetPosition()) == ROOM_NONE)
                ++inHall;

        if (inHall < 2)
            return false;

        Unit const* victim = me->GetVictim();
        Unit* pupil = SelectTarget(SelectTargetMethod::Random, 0, [victim](Unit const* unit)
        {
            return unit != victim && unit->IsPlayer() && DCPandariaSMC::RoomOf(unit->GetPosition()) == ROOM_NONE;
        });
        if (!pupil)
            return false;

        DCPandaria::SayIfText(me, EMOTE_HARSH_LESSON, pupil);
        DoCast(pupil, SPELL_HARSH_LESSON, true);
        instance->SetGuidData(DATA_LESSON, pupil->GetGUID());
        return true;
    }

    void CallStudent()
    {
        Spell const* channel = me->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
        if (!channel || channel->GetSpellInfo()->Id != SPELL_RISE)
            return;

        // On the floor of the hall, not behind him
        float const angle = frand(0.0f, 2.0f * float(M_PI));
        float const distance = frand(3.0f, 11.0f);
        Position spot = { GandlingHallPos.GetPositionX() + distance * std::cos(angle),
            GandlingHallPos.GetPositionY() + distance * std::sin(angle), GandlingHallPos.GetPositionZ(), angle };
        me->SummonCreature(NPC_FAILED_STUDENT, spot, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 6000);
        _students.ScheduleEvent(EVENT_STUDENT, 5s);
    }

    EventMap _students;
};

// 59099 - Fresh Test Subject: its explosion ends the Expired ones around it
struct npc_gandling_fresh_subject_mop_dc : public ScriptedAI
{
    npc_gandling_fresh_subject_mop_dc(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _exploded = false;
        me->SetReactState(REACT_DEFENSIVE);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        // The dead do not cast: the explosion comes with the last blow
        if (_exploded || damage < me->GetHealth())
            return;

        _exploded = true;
        DoCastSelf(SPELL_EXPLOSIVE_PAIN, true);

        std::list<Creature*> expired;
        me->GetCreatureListWithEntryInGrid(expired, NPC_EXPIRED_SUBJECT, ExplosionRange);
        for (Creature* subject : expired)
            if (subject->IsAlive())
                Unit::Kill(attacker ? attacker : subject, subject);
    }

private:
    bool _exploded = false;
};
}

void AddSC_boss_darkmaster_gandling_mop_dc()
{
    using namespace ScholomanceMoP;
    using namespace ScholomanceMoP::Gandling;

    RegisterSMCCreatureAI(boss_darkmaster_gandling_mop_dc);
    RegisterSMCCreatureAI(npc_gandling_fresh_subject_mop_dc);
}
