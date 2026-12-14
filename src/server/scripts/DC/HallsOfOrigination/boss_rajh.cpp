/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// DarkChaos downport of Rajh, Construct of Sun (Halls of Origination) from CataTC 4.3.4. AC deltas vs the source:
//   * energy: the downported spells carry no power cost (Cata keeps it in SpellPower.db2), so Rajh spends energy in
//     the script (Sun Strike 25, Sun Orb 10 per tick, Inferno Leap 30) and his own regen is off (72242); at 10 or
//     less he walks to the middle for Blessing of the Sun, which refills him (76355 energize)
//   * Summon Meteor: Cata force-casts 76375 -> 76374 (server-side) on a player; the orb summons the Blazing Inferno
//     40927 at the player instead, and the inferno blasts the orb 2 s later (no ride-vehicle step)
//   * Inferno Leap: Rajh jumps to the leap marker 47040 (MoveJump) and casts 87653 at it, which runs its SmartAI
//     (87647); the Cata ride on the marker's vehicle is not used
//   * MakeInterruptable: not ported (the downported spells carry no interrupt flags)
//   * "Sun of a..." is tracked in the script (no world state read-back on this core)
//   * _DespawnAtEvade -> FAIL + despawn with a 30 s respawn

#include "Containers.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "halls_of_origination.h"

namespace HallsOfOrigination::Rajh
{
enum Spells
{
    // Rajh
    SPELL_ZERO_ENERGY_ZERO_REGEN = 72242,
    SPELL_SOLAR_WINDS_DUMMY     = 74104,
    SPELL_SOLAR_WINDS_SUMMON    = 74106,
    SPELL_SUMMON_SUN_ORB        = 80352,
    SPELL_SUN_STRIKE            = 73872,
    SPELL_BLESSING_OF_THE_SUN   = 76352,
    SPELL_INFERNO_LEAP_DUMMY    = 87650,
    SPELL_INFERNO_LEAP_VEHICLE  = 87653,

    // Solar Winds
    SPELL_SOLAR_WINDS_PERIODIC  = 74107,

    // Orb of the Sun
    SPELL_SUMMON_METEOR         = 76375,

    // Blazing Inferno
    SPELL_BLAZING_INFERNO       = 76195
};

enum Texts
{
    SAY_AGGRO                   = 0,
    SAY_BLESSING_OF_THE_SUN     = 1,
    SAY_SLAY                    = 2,
    SAY_DEATH                   = 3
};

enum Events
{
    // Rajh
    EVENT_SOLAR_WINDS = 1,
    EVENT_SUMMON_SOLAR_WINDS,
    EVENT_SUMMON_SUN_ORB,
    EVENT_SUN_STRIKE,
    EVENT_INFERNO_LEAP,
    EVENT_INFERNO_LEAP_CAST,
    EVENT_MOVE_TO_MIDDLE,
    EVENT_BLESSING_OF_THE_SUN,
    EVENT_TALK_BLESSING,
    EVENT_REENGAGE,

    // Solar Winds
    EVENT_GROW,
    EVENT_START_MOVING,
    EVENT_MOVE_ARROUND,

    // Orb of the Sun
    EVENT_SUMMON_BLAZING_INFERNO,
    EVENT_BLAZING_INFERNO
};

enum MovePoints
{
    POINT_NONE = 0,
    POINT_RAJH_CENTER,
    POINT_INFERNO_LEAP
};

enum EnergyCosts
{
    ENERGY_SUN_STRIKE       = 25,
    ENERGY_SUN_ORB_TICK     = 10,
    ENERGY_INFERNO_LEAP     = 30
};

Position const RajhMiddlePos = { -318.5936f, 192.8621f, 343.9443f, 0.0f };

// 76374's duration (index 575)
uint32 const BlazingInfernoDuration = 17 * IN_MILLISECONDS;

struct boss_rajh : public BossAI
{
    boss_rajh(Creature* creature) : BossAI(creature, DATA_RAJH), _energized(true), _randomTimerCase(0),
        _sunOfAFailed(false) { }

    void Reset() override
    {
        _Reset();
        _energized = true;
        _sunOfAFailed = false;
        me->AddAura(SPELL_ZERO_ENERGY_ZERO_REGEN, me);
        me->SetPower(POWER_ENERGY, me->GetMaxPower(POWER_ENERGY));
        me->ClearEmoteState();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        instance->DoUpdateWorldState(WORLD_STATE_ID_SUN_OF_A, 0);
        me->SetReactState(REACT_AGGRESSIVE);
        ScheduleFightEvents();
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        Talk(SAY_DEATH);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        summons.DespawnAll();
        _EnterEvadeMode(why);
        instance->SetBossState(DATA_RAJH, FAIL);
        me->DespawnOrUnsummon(0ms, 30s);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == POINT_RAJH_CENTER)
            events.ScheduleEvent(EVENT_BLESSING_OF_THE_SUN, 1ms);
        else if (type == EFFECT_MOTION_TYPE && pointId == POINT_INFERNO_LEAP)
            if (Creature* marker = ObjectAccessor::GetCreature(*me, _infernoLeapGUID))
                DoCast(marker, SPELL_INFERNO_LEAP_VEHICLE, true);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() == NPC_INFERNO_LEAP)
        {
            _infernoLeapGUID = summon->GetGUID();
            events.ScheduleEvent(EVENT_INFERNO_LEAP_CAST, 1ms);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_energized && me->GetPower(POWER_ENERGY) <= 10)
        {
            me->SetReactState(REACT_PASSIVE);
            me->AttackStop();
            events.CancelEvent(EVENT_SOLAR_WINDS);
            events.CancelEvent(EVENT_SUMMON_SUN_ORB);
            events.CancelEvent(EVENT_SUN_STRIKE);
            events.CancelEvent(EVENT_INFERNO_LEAP);
            events.ScheduleEvent(EVENT_MOVE_TO_MIDDLE, 2s);
            _energized = false;
        }

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SOLAR_WINDS:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                    {
                        me->StopMoving();
                        DoCast(target, SPELL_SOLAR_WINDS_DUMMY);
                        events.Repeat(15s, 23s);
                        events.ScheduleEvent(EVENT_SUMMON_SOLAR_WINDS, 1s);
                    }
                    break;
                case EVENT_SUMMON_SOLAR_WINDS:
                    DoCastSelf(SPELL_SOLAR_WINDS_SUMMON);
                    break;
                case EVENT_SUMMON_SUN_ORB:
                    me->StopMoving();
                    DoCastSelf(SPELL_SUMMON_SUN_ORB);
                    if (_randomTimerCase == 0)
                        events.Repeat(35s, 36s);
                    else
                        events.Repeat(31s, 37s);
                    break;
                case EVENT_SUN_STRIKE:
                    if (Unit* target = me->GetVictim())
                    {
                        DoCast(target, SPELL_SUN_STRIKE, true);
                        me->ModifyPower(POWER_ENERGY, -ENERGY_SUN_STRIKE);
                    }
                    events.Repeat(_randomTimerCase == 0 ? 35s : 27s);
                    break;
                case EVENT_MOVE_TO_MIDDLE:
                    if (me->GetVehicle())
                        events.Repeat(1s);
                    else
                        me->GetMotionMaster()->MovePoint(POINT_RAJH_CENTER, RajhMiddlePos, FORCED_MOVEMENT_NONE, 0.0f,
                            true);
                    break;
                case EVENT_BLESSING_OF_THE_SUN:
                    DoCastSelf(SPELL_BLESSING_OF_THE_SUN);
                    events.ScheduleEvent(EVENT_TALK_BLESSING, 1500ms);
                    events.ScheduleEvent(EVENT_REENGAGE, 21s);
                    me->SetFacingTo(3.124139f);
                    break;
                case EVENT_TALK_BLESSING:
                    Talk(SAY_BLESSING_OF_THE_SUN);
                    me->SetEmoteState(EMOTE_STATE_READY_SPELL_OMNI);
                    break;
                case EVENT_REENGAGE:
                    if (!_sunOfAFailed)
                    {
                        _sunOfAFailed = true;
                        instance->DoUpdateWorldState(WORLD_STATE_ID_SUN_OF_A, 1);
                    }
                    _energized = true;
                    me->ClearEmoteState();
                    me->SetReactState(REACT_AGGRESSIVE);
                    if (Unit* victim = SelectTarget(SelectTargetMethod::MaxThreat))
                        AttackStart(victim);
                    ScheduleFightEvents();
                    break;
                case EVENT_INFERNO_LEAP:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                        DoCast(target, SPELL_INFERNO_LEAP_DUMMY, true);
                    events.Repeat(59s, 60s);
                    break;
                case EVENT_INFERNO_LEAP_CAST:
                    if (Creature* marker = ObjectAccessor::GetCreature(*me, _infernoLeapGUID))
                    {
                        me->ModifyPower(POWER_ENERGY, -ENERGY_INFERNO_LEAP);
                        me->GetMotionMaster()->MoveJump(marker->GetPosition(), 25.0f, 15.0f, POINT_INFERNO_LEAP);
                    }
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    void ScheduleFightEvents()
    {
        _randomTimerCase = urand(0, 1);
        events.ScheduleEvent(EVENT_SOLAR_WINDS, 5s);
        events.ScheduleEvent(EVENT_SUMMON_SUN_ORB, _randomTimerCase == 0 ? 10s : 25s);
        events.ScheduleEvent(EVENT_SUN_STRIKE, _randomTimerCase == 0 ? 20s : 8s);
        events.ScheduleEvent(EVENT_INFERNO_LEAP, 14s);
    }

    bool _energized;
    uint8 _randomTimerCase;
    bool _sunOfAFailed;
    ObjectGuid _infernoLeapGUID;
};

struct npc_rajh_solar_winds : public ScriptedAI
{
    npc_rajh_solar_winds(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetWalk(true);
        _events.ScheduleEvent(EVENT_GROW, 1s);
    }

    void JustSummoned(Creature* summon) override
    {
        if (!_instance)
            return;

        if (Creature* rajh = _instance->GetCreature(DATA_RAJH))
            if (rajh->IsAIEnabled)
                rajh->AI()->JustSummoned(summon);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_GROW:
                    me->SetObjectScale(1.0f);
                    _events.ScheduleEvent(EVENT_START_MOVING, 2s);
                    break;
                case EVENT_START_MOVING:
                    DoCastSelf(SPELL_SOLAR_WINDS_PERIODIC, true);
                    _events.ScheduleEvent(EVENT_MOVE_ARROUND, 1ms);
                    break;
                case EVENT_MOVE_ARROUND:
                {
                    float const o = frand(0.0f, float(M_PI * 2));
                    Position pos = RajhMiddlePos;
                    pos.m_positionZ += 5.0f;
                    me->MovePositionToFirstCollision(pos, 60.0f, o);
                    me->GetMotionMaster()->MovePoint(POINT_NONE, pos, FORCED_MOVEMENT_NONE, 0.0f, true);
                    _events.Repeat(7s);
                    break;
                }
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
    InstanceScript* _instance;
};

struct npc_rajh_orb_of_the_sun : public ScriptedAI
{
    npc_rajh_orb_of_the_sun(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        _events.ScheduleEvent(EVENT_GROW, 1s);
    }

    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() == NPC_BLAZING_INFERNO)
            _infernoGUID = summon->GetGUID();
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_GROW:
                    me->SetObjectScale(1.0f);
                    _events.ScheduleEvent(EVENT_SUMMON_BLAZING_INFERNO, 1s);
                    break;
                case EVENT_SUMMON_BLAZING_INFERNO:
                    DoCastAOE(SPELL_SUMMON_METEOR, true);
                    _events.ScheduleEvent(EVENT_BLAZING_INFERNO, 2s);
                    break;
                case EVENT_BLAZING_INFERNO:
                    if (Creature* inferno = ObjectAccessor::GetCreature(*me, _infernoGUID))
                        inferno->CastSpell(me, SPELL_BLAZING_INFERNO);
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
    ObjectGuid _infernoGUID;
};

// 76375 - Summon Meteor. The orb summons the Blazing Inferno at the chosen player (76374 is server-side).
class spell_rajh_summon_meteor : public SpellScript
{
    PrepareSpellScript(spell_rajh_summon_meteor);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        Acore::Containers::RandomResize(targets, 1);
    }

    void HandleForceCast(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);

        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (caster && target)
            caster->SummonCreature(NPC_BLAZING_INFERNO, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                BlazingInfernoDuration);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_rajh_summon_meteor::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_rajh_summon_meteor::HandleForceCast, EFFECT_0,
            SPELL_EFFECT_FORCE_CAST);
    }
};

// 76338 - Summon Sun Orb: the orb appears 15 yards above the cast point
class spell_rajh_summon_sun_orb : public SpellScript
{
    PrepareSpellScript(spell_rajh_summon_sun_orb);

    void SetDest(SpellDestination& dest)
    {
        dest.RelocateOffset({ 0.0f, 0.0f, 15.0f, 0.0f });
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_rajh_summon_sun_orb::SetDest, EFFECT_0,
            TARGET_DEST_CASTER_FRONT_RIGHT);
    }
};

// 80352 - Summon Sun Orb: each tick costs energy
class spell_rajh_summon_sun_orb_power_cost : public AuraScript
{
    PrepareAuraScript(spell_rajh_summon_sun_orb_power_cost);

    void HandlePeriodicTick(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();

        Unit* target = GetTarget();
        if (target->GetPower(POWER_ENERGY) < ENERGY_SUN_ORB_TICK)
            return;

        target->ModifyPower(POWER_ENERGY, -ENERGY_SUN_ORB_TICK);
        target->CastSpell(target, GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_rajh_summon_sun_orb_power_cost::HandlePeriodicTick, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};
}

void AddSC_boss_rajh()
{
    using namespace HallsOfOrigination;
    using namespace HallsOfOrigination::Rajh;
    RegisterHallsOfOriginationCreatureAI(boss_rajh);
    RegisterHallsOfOriginationCreatureAI(npc_rajh_solar_winds);
    RegisterHallsOfOriginationCreatureAI(npc_rajh_orb_of_the_sun);
    RegisterSpellScript(spell_rajh_summon_meteor);
    RegisterSpellScript(spell_rajh_summon_sun_orb);
    RegisterSpellScript(spell_rajh_summon_sun_orb_power_cost);
}
