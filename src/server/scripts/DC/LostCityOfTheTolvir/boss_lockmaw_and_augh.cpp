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

// DarkChaos downport of Lockmaw and Augh (Lost City of the Tol'vir), from CataTC 4.3.4.
// AC deltas vs the source:
//   * CreatureScript / SpellScriptLoader wrappers -> RegisterLostCityOfTheTolvirAI structs, RegisterSpellScript
//   * RemoveFlag(UNIT_FIELD_FLAGS, ...)          -> RemoveUnitFlag
//   * IsSummonedBy(Unit*)                        -> IsSummonedBy(WorldObject*)
//   * _DespawnAtEvade()                          -> Creature::DespawnOnEvade() (Augh is a summon: the instance
//                                                   re-summons him 30 s after a FAIL)
//   * AddThreat (ScriptedAI)                     -> Unit::AddThreat

#include "Containers.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "lost_city_of_the_tolvir.h"

namespace LostCityOfTheTolvir::Lockmaw
{
enum Texts
{
    // Augh Boss
    SAY_ANNOUNCE_AUGH_APPEAR    = 0,
    SAY_AUGH_INTRO_1            = 1,
    SAY_AUGH_INTRO_2            = 2,
    SAY_AUGH_TAUNT_1            = 3,
    SAY_AUGH_TAUNT_2            = 4,
    SAY_AUGH_TAUNT_3            = 5
};

enum Spells
{
    // Lockmaw
    SPELL_VISCOUS_POISON        = 81630,
    SPELL_SCENT_OF_BLOOD        = 81690,
    SPELL_SCENT_OF_BLOOD_HC     = 89998,
    SPELL_DUST_FLAIL_DUMMY      = 81652,
    SPELL_DUST_FLAIL            = 81642,
    SPELL_VENOMOUS_RAGE         = 81706,

    // Frenzied Crocolisk
    SPELL_STEALTHED             = 84244,

    // Augh (Combat Assistance)
    SPELL_PARALYTIC_BLOW_DART   = 84799,
    SPELL_SMOKE_BOMB            = 84768,
    SPELL_RANDOM_AGGRO_TAUNT    = 50230,
    SPELL_WHIRLWIND             = 84784,

    // Augh (Heroic Boss)
    SPELL_DRAGONS_BREATH        = 83776,
    SPELL_FRENZY                = 91415,
    SPELL_WHIRLWIND_BOSS        = 91408
};

enum Events
{
    // Lockmaw
    EVENT_VISCOUS_POISON = 1,
    EVENT_SCENT_OF_BLOOD,
    EVENT_DUST_FLAIL,
    EVENT_MAKE_AGGRESSIVE,
    EVENT_SUMMON_CROCOLISK,
    EVENT_SUMMON_AUGH,

    // Frenzied Crocolisk
    EVENT_FIND_PLAYER_TARGET,

    // Augh (Assistance)
    EVENT_ROAR_EMOTE,
    EVENT_PARALYTIC_BLOW_DART,
    EVENT_SMOKE_BOMB,
    EVENT_WHIRLWIND,
    EVENT_RANDOM_AGGRO,
    EVENT_ATTACK_STOP,

    // Augh Boss
    EVENT_MOVE_HOME_POS,
    EVENT_TALK_INTRO_1,
    EVENT_TALK_INTRO_2,
    EVENT_PLAY_EMOTE,
    EVENT_MAKE_ATTACKABLE,
    EVENT_TALK_TAUNT_1,
    EVENT_TALK_TAUNT_2,
    EVENT_TALK_TAUNT_3,
    EVENT_DRAGONS_BREATH
};

enum Phases
{
    PHASE_INTRO = 1,
    PHASE_COMBAT
};

enum Actions
{
    ACTION_AUGH_INTRO       = 1,
    ACTION_AUGH_ATTACKABLE  = 2
};

Position const AughMovePoint = { -11062.5f, -1662.39f, 0.7606202f, 0.8028514f };

struct ScentOfBloodTargetSelector
{
    bool operator()(Unit const* unit) const
    {
        return unit->HasAura(SPELL_SCENT_OF_BLOOD) || unit->HasAura(SPELL_SCENT_OF_BLOOD_HC);
    }
};

struct boss_lockmaw : public BossAI
{
    boss_lockmaw(Creature* creature) : BossAI(creature, DATA_LOCKMAW), _enraged(false), _lastSpellID(0) { }

    void Reset() override
    {
        instance->SetBossState(DATA_LOCKMAW_AND_AUGH, NOT_STARTED);
        instance->SetData(DATA_LOCKMAW_COMBAT_ASSISTANCE, ASSISTANCE_NONE);
        _Reset();
        _enraged = false;
        _lastSpellID = 0;
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_VISCOUS_POISON, 6s);
        events.ScheduleEvent(EVENT_SCENT_OF_BLOOD, 6s);
        events.ScheduleEvent(EVENT_DUST_FLAIL, 8s);
        events.ScheduleEvent(EVENT_SUMMON_AUGH, 6s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        _EnterEvadeMode(why);
        summons.DespawnAll();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->DespawnOnEvade(30s);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);

        if (summon->GetEntry() == NPC_DUST_FLAIL_FRONT_STALKER)
        {
            me->SetReactState(REACT_PASSIVE);
            me->StopMoving();
            me->AttackStop();
            me->SetFacingToObject(summon);
            DoCastSelf(SPELL_DUST_FLAIL);
            events.ScheduleEvent(EVENT_MAKE_AGGRESSIVE, 5s);
        }
    }

    void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (me->HealthBelowPct(30) && !_enraged)
        {
            DoCastSelf(SPELL_VENOMOUS_RAGE, true);
            _enraged = true;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_VISCOUS_POISON:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 45.0f, true))
                        DoCast(target, SPELL_VISCOUS_POISON);
                    events.Repeat(26s);
                    break;
                case EVENT_SCENT_OF_BLOOD:
                    DoCastAOE(SPELL_SCENT_OF_BLOOD, true);
                    events.ScheduleEvent(EVENT_SCENT_OF_BLOOD, 30s);
                    events.ScheduleEvent(EVENT_SUMMON_CROCOLISK, 100ms);
                    break;
                case EVENT_SUMMON_CROCOLISK:
                    instance->SetData(DATA_LOCKMAW_COMBAT_ASSISTANCE, ASSISTANCE_SUMMON_CROCOLISKS);
                    break;
                case EVENT_DUST_FLAIL:
                    DoCastAOE(SPELL_DUST_FLAIL_DUMMY, true);
                    events.Repeat(39s);
                    break;
                case EVENT_MAKE_AGGRESSIVE:
                    me->SetReactState(REACT_AGGRESSIVE);
                    break;
                case EVENT_SUMMON_AUGH:
                    if (_lastSpellID != SPELL_SUMMON_AUGH_DART)
                    {
                        _lastSpellID = SPELL_SUMMON_AUGH_DART;
                        instance->SetData(DATA_LOCKMAW_COMBAT_ASSISTANCE, ASSISTANCE_SUMMON_AUGH_DART);
                        events.Repeat(20s);
                    }
                    else
                    {
                        _lastSpellID = SPELL_SUMMON_AUGH_WHIRLWIND;
                        instance->SetData(DATA_LOCKMAW_COMBAT_ASSISTANCE, ASSISTANCE_SUMMON_AUGH_WHIRLWIND);
                        events.Repeat(40s);
                    }
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    bool _enraged;
    uint32 _lastSpellID;
};

struct boss_augh : public BossAI
{
    boss_augh(Creature* creature) : BossAI(creature, DATA_AUGH)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        me->HandleEmoteCommand(EMOTE_ONESHOT_NONE);
        DoCastSelf(SPELL_FRENZY);
        events.Reset();
        events.SetPhase(PHASE_COMBAT);
        events.ScheduleEvent(EVENT_PARALYTIC_BLOW_DART, 8s);
        events.ScheduleEvent(EVENT_WHIRLWIND, 9s);
        events.ScheduleEvent(EVENT_DRAGONS_BREATH, 6s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        _EnterEvadeMode(why);
        instance->SetBossState(DATA_AUGH, FAIL);
        me->DespawnOrUnsummon();
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_AUGH_INTRO:
                Talk(SAY_ANNOUNCE_AUGH_APPEAR);
                events.SetPhase(PHASE_INTRO);
                events.ScheduleEvent(EVENT_MOVE_HOME_POS, 1s);
                break;
            case ACTION_AUGH_ATTACKABLE:
                me->SetIsCombatDisallowed(false); // his template carries CREATURE_FLAG_EXTRA_CANNOT_ENTER_COMBAT
                me->SetReactState(REACT_AGGRESSIVE);
                me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim() && !events.IsInPhase(PHASE_INTRO))
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_MOVE_HOME_POS:
                    me->SetWalk(true);
                    me->GetMotionMaster()->MovePoint(0, AughMovePoint);
                    events.ScheduleEvent(EVENT_TALK_INTRO_1, 10500ms, 0, PHASE_INTRO);
                    break;
                case EVENT_TALK_INTRO_1:
                    me->SetFacingTo(AughMovePoint.GetOrientation());
                    Talk(SAY_AUGH_INTRO_1);
                    events.ScheduleEvent(EVENT_TALK_INTRO_2, 4s, 0, PHASE_INTRO);
                    break;
                case EVENT_TALK_INTRO_2:
                    Talk(SAY_AUGH_INTRO_2);
                    events.ScheduleEvent(EVENT_PLAY_EMOTE, 3s, 0, PHASE_INTRO);
                    break;
                case EVENT_PLAY_EMOTE:
                    me->HandleEmoteCommand(EMOTE_STATE_SPELL_CHANNEL_OMNI);
                    events.ScheduleEvent(EVENT_MAKE_ATTACKABLE, 4s, 0, PHASE_INTRO);
                    events.ScheduleEvent(EVENT_TALK_TAUNT_1, 15s, 0, PHASE_INTRO);
                    break;
                case EVENT_MAKE_ATTACKABLE:
                    me->SetIsCombatDisallowed(false);
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                    break;
                case EVENT_TALK_TAUNT_1:
                    Talk(SAY_AUGH_TAUNT_1);
                    events.ScheduleEvent(EVENT_TALK_TAUNT_2, 8s, 0, PHASE_INTRO);
                    break;
                case EVENT_TALK_TAUNT_2:
                    Talk(SAY_AUGH_TAUNT_2);
                    events.ScheduleEvent(EVENT_TALK_TAUNT_3, 8s, 0, PHASE_INTRO);
                    break;
                case EVENT_TALK_TAUNT_3:
                    Talk(SAY_AUGH_TAUNT_3);
                    events.ScheduleEvent(EVENT_TALK_TAUNT_1, 8s, 0, PHASE_INTRO);
                    break;
                case EVENT_PARALYTIC_BLOW_DART:
                    DoCastAOE(SPELL_PARALYTIC_BLOW_DART);
                    events.Repeat(10s, 15s);
                    break;
                case EVENT_WHIRLWIND:
                    DoCastAOE(SPELL_RANDOM_AGGRO_TAUNT, true);
                    DoCastSelf(SPELL_WHIRLWIND_BOSS);
                    events.Repeat(29s);
                    break;
                case EVENT_DRAGONS_BREATH:
                    DoCastAOE(SPELL_DRAGONS_BREATH);
                    events.Repeat(28s);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }
};

struct npc_lockmaw_frenzied_crocolisk : public ScriptedAI
{
    npc_lockmaw_frenzied_crocolisk(Creature* creature) : ScriptedAI(creature),
        _instance(creature->GetInstanceScript()) { }

    void JustDied(Unit* /*killer*/) override
    {
        me->DespawnOrUnsummon(5s);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        if (_instance)
            if (Creature* lockmaw = _instance->GetCreature(DATA_LOCKMAW))
                if (lockmaw->IsAIEnabled)
                    lockmaw->AI()->JustSummoned(me);

        me->SetReactState(REACT_PASSIVE);
        DoZoneInCombat();
        _events.ScheduleEvent(EVENT_FIND_PLAYER_TARGET, 1s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId != EVENT_FIND_PLAYER_TARGET)
                continue;

            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, ScentOfBloodTargetSelector()))
            {
                DoCastSelf(SPELL_STEALTHED);
                me->AddThreat(target, 50000000.0f);
                AttackStart(target);
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    InstanceScript* _instance;
};

struct npc_lockmaw_augh : public ScriptedAI
{
    npc_lockmaw_augh(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        if (_instance)
            if (Creature* lockmaw = _instance->GetCreature(DATA_LOCKMAW))
                if (lockmaw->IsAIEnabled)
                    lockmaw->AI()->JustSummoned(me);

        DoCastSelf(SPELL_STEALTHED, true);
        if (me->GetEntry() == NPC_AUGH_DART)
        {
            me->SetReactState(REACT_PASSIVE);
            _events.ScheduleEvent(EVENT_ROAR_EMOTE, 7s);
            _events.ScheduleEvent(EVENT_PARALYTIC_BLOW_DART, 8s);
            _events.ScheduleEvent(EVENT_SMOKE_BOMB, 12s);
        }
        else
            _events.ScheduleEvent(EVENT_WHIRLWIND, 4s);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        // The assisting Augh cannot be hurt (no immunity aura in the source either)
        damage = 0;
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ROAR_EMOTE:
                    me->HandleEmoteCommand(EMOTE_ONESHOT_BATTLE_ROAR);
                    break;
                case EVENT_PARALYTIC_BLOW_DART:
                    DoCastAOE(SPELL_PARALYTIC_BLOW_DART);
                    break;
                case EVENT_SMOKE_BOMB:
                    DoCastSelf(SPELL_SMOKE_BOMB);
                    me->DespawnOrUnsummon(3s);
                    break;
                case EVENT_WHIRLWIND:
                    DoCastAOE(SPELL_RANDOM_AGGRO_TAUNT, true);
                    DoCastSelf(SPELL_WHIRLWIND);
                    _events.ScheduleEvent(EVENT_RANDOM_AGGRO, 10s);
                    break;
                case EVENT_RANDOM_AGGRO:
                    DoCastAOE(SPELL_RANDOM_AGGRO_TAUNT, true);
                    _events.ScheduleEvent(EVENT_ATTACK_STOP, 10s);
                    break;
                case EVENT_ATTACK_STOP:
                    me->AttackStop();
                    me->SetReactState(REACT_PASSIVE);
                    me->DespawnOrUnsummon(6s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
    InstanceScript* _instance;
};

// 81690, 89998 - Scent of Blood
class spell_lockmaw_scent_of_blood : public SpellScript
{
    PrepareSpellScript(spell_lockmaw_scent_of_blood);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        Acore::Containers::RandomResize(targets, 1);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_lockmaw_scent_of_blood::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 84799, 89989 - Paralytic Blow Dart
class spell_lockmaw_paralytic_blow_dart : public SpellScript
{
    PrepareSpellScript(spell_lockmaw_paralytic_blow_dart);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        Acore::Containers::RandomResize(targets, 1);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_lockmaw_paralytic_blow_dart::FilterTargets,
            EFFECT_ALL, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 50230 - Random Aggro (Taunt)
class spell_lockmaw_random_aggro_taunt : public SpellScript
{
    PrepareSpellScript(spell_lockmaw_random_aggro_taunt);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        Acore::Containers::RandomResize(targets, 1);
    }

    void EffectScriptEffect(SpellEffIndex /*effIndex*/)
    {
        if (Player* target = GetHitPlayer())
            target->CastSpell(GetCaster(), uint32(GetSpellInfo()->Effects[EFFECT_0].CalcValue()), true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_lockmaw_random_aggro_taunt::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_lockmaw_random_aggro_taunt::EffectScriptEffect, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};
}

void AddSC_boss_lockmaw_and_augh()
{
    using namespace LostCityOfTheTolvir;
    using namespace LostCityOfTheTolvir::Lockmaw;
    RegisterLostCityOfTheTolvirAI(boss_lockmaw);
    RegisterLostCityOfTheTolvirAI(boss_augh);
    RegisterLostCityOfTheTolvirAI(npc_lockmaw_frenzied_crocolisk);
    RegisterLostCityOfTheTolvirAI(npc_lockmaw_augh);
    RegisterSpellScript(spell_lockmaw_scent_of_blood);
    RegisterSpellScript(spell_lockmaw_paralytic_blow_dart);
    RegisterSpellScript(spell_lockmaw_random_aggro_taunt);
}
