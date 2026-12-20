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

// DarkChaos downport of Siamat (Lost City of the Tol'vir), from CataTC 4.3.4.
// AC deltas vs the source:
//   * JustAppeared() (Siamat)           -> Reset(): passive until Husam, Lockmaw/Augh and Barim are dead
//   * JustAppeared() (servants/minions) -> IsSummonedBy(WorldObject*)
//   * 59632 Shrink (TC server-side)     -> the creature scale: summoned at a quarter size, full size on engage
//   * 43388 Suicide (TC server-side)    -> Unit::KillSelf()
//   * CastSpellExtraArgs max targets    -> CastCustomSpell(SPELLVALUE_MAX_TARGETS)
//   * spell_siamat_lightning_charge     -> not ported: it only grants the achievement aura 93957, which does not
//                                          exist here. Headed South (achievement 5292) counts the servants' own
//                                          Lightning Charge buff 91871 instead (achievement_headed_south)
//   * _DespawnAtEvade()                 -> Creature::DespawnOnEvade()

#include "AchievementCriteriaScript.h"
#include "Containers.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "lost_city_of_the_tolvir.h"
#include <array>

namespace LostCityOfTheTolvir::Siamat
{
enum Texts
{
    SAY_UNLEASHED       = 0,
    SAY_AGGRO           = 1,
    SAY_WAILING_WINDS   = 2,
    SAY_SLAY            = 3,
    SAY_DEATH           = 4
};

enum Spells
{
    // Siamat
    SPELL_STATIC_SHOCK_1                    = 84546,
    SPELL_STATIC_SHOCK_2                    = 84555,
    SPELL_STATIC_SHOCK_3                    = 84556,
    SPELL_STORM_BOLT                        = 73564,
    SPELL_DEFLECTING_WINDS                  = 84589,
    SPELL_WAILING_WINDS                     = 83066,
    SPELL_WAILING_WINDS_DAMAGE              = 83094,
    SPELL_CLOUD_BURST                       = 83790,
    SPELL_CALL_OF_SKY                       = 84956,
    SPELL_STORM_BOLT_PHASE_2                = 91853,
    SPELL_ABSORB_STORMS                     = 83151,

    // Servant of Siamat
    SPELL_SHRINK                            = 59632,
    SPELL_THUNDER_CRASH                     = 84521,
    SPELL_LIGHTNING_NOVA                    = 84544,
    SPELL_LIGHTNING_CHARGE                  = 91872,
    SPELL_LIGHTNING_CHARGE_BUFF             = 91871, // what 91872 leaves on the players, 3 stacks at most

    // Minion of Siamat
    SPELL_DEPLETION                         = 84550,
    SPELL_CHAIN_LIGHTNING                   = 83455,
    SPELL_TEMPEST_STORM_SUMMON              = 83414,
    SPELL_TEMPEST_STORM_TRANSFORM           = 83170,
    SPELL_TEMPEST_STORM_AURA                = 83406
};

enum Events
{
    // Siamat
    EVENT_TALK_UNLEASHED = 1,
    EVENT_STATIC_SHOCK,
    EVENT_DEFLECTING_WINDS,
    EVENT_STORM_BOLT,
    EVENT_CLOUD_BURST,
    EVENT_CALL_OF_SKY,
    EVENT_WAILING_WINDS,
    EVENT_ABSORB_STORMS,

    // Servant of Siamat
    EVENT_ENGAGE_PLAYERS,
    EVENT_ATTACK_PLAYERS,
    EVENT_THUNDER_CRASH,
    EVENT_LIGHTNING_NOVA,
    EVENT_LIGHTNING_CHARGE,
    EVENT_KILL_SELF,

    // Minion of Siamat
    EVENT_CHAIN_LIGHTNING,
    EVENT_TEMPEST_STORM,
    EVENT_DESPAWN
};

enum Phases
{
    PHASE_INTRO     = 1,
    PHASE_1         = 2,
    PHASE_2         = 3
};

enum Actions
{
    ACTION_UNLEASHED = 1
};

constexpr uint8 MAX_STATIC_SHOCK_SPELLS = 3;
constexpr float SHRUNK_SCALE_FACTOR = 0.25f;

std::array<uint32, MAX_STATIC_SHOCK_SPELLS> const StaticShockSpellIds =
{
    SPELL_STATIC_SHOCK_1,
    SPELL_STATIC_SHOCK_2,
    SPELL_STATIC_SHOCK_3
};

struct boss_siamat : public BossAI
{
    boss_siamat(Creature* creature) : BossAI(creature, DATA_SIAMAT), _staticShockCount(0) { }

    void Reset() override
    {
        _Reset();
        _staticShockCount = 0;
        me->SetCombatMovement(false);
        me->SetReactState(instance->GetData(DATA_SIAMAT_ENABLED) ? REACT_AGGRESSIVE : REACT_PASSIVE);
    }

    void JustEngagedWith(Unit* who) override
    {
        // Siamat has no unit flags that keep him out of combat before the other bosses are dead, so it is done here.
        if (me->HasReactState(REACT_PASSIVE))
        {
            EnterEvadeMode(EVADE_REASON_SEQUENCE_BREAK);
            return;
        }

        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        events.SetPhase(PHASE_1);
        events.ScheduleEvent(EVENT_STATIC_SHOCK, 1ms, 0, PHASE_1);
        events.ScheduleEvent(EVENT_DEFLECTING_WINDS, 5s, 0, PHASE_1);
        events.ScheduleEvent(EVENT_STORM_BOLT, 1500ms, 0, PHASE_1);
        events.ScheduleEvent(EVENT_CLOUD_BURST, 11s, 0, PHASE_1);
        events.ScheduleEvent(EVENT_CALL_OF_SKY, 13s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        DespawnServants();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _JustDied();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        _EnterEvadeMode(why);
        summons.DespawnAll();
        DespawnServants();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->DespawnOnEvade(30s);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_UNLEASHED)
            return;

        me->SetReactState(REACT_AGGRESSIVE);
        me->setActive(true);
        events.SetPhase(PHASE_INTRO);
        events.ScheduleEvent(EVENT_TALK_UNLEASHED, 13s, 0, PHASE_INTRO);
    }

    void JustSummoned(Creature* summon) override
    {
        switch (summon->GetEntry())
        {
            case NPC_SERVANT_OF_SIAMAT_1:
            case NPC_SERVANT_OF_SIAMAT_2:
            case NPC_SERVANT_OF_SIAMAT_3:
                break;
            case NPC_CLOUD_BURST:
                summons.Summon(summon);
                summon->SetDisplayFromModel(1);
                break;
            case NPC_MINION_OF_SIAMAT_STORM:
                summons.Summon(summon);
                summon->m_Events.AddEventAtOffset([summon]()
                {
                    summon->CastSpell(summon, SPELL_TEMPEST_STORM_AURA);
                    summon->GetMotionMaster()->MoveRandom(10.0f);
                }, 2s);
                break;
            default:
                summons.Summon(summon);
                break;
        }
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        switch (summon->GetEntry())
        {
            case NPC_SERVANT_OF_SIAMAT_1:
            case NPC_SERVANT_OF_SIAMAT_2:
                events.ScheduleEvent(EVENT_STATIC_SHOCK, 1ms);
                break;
            case NPC_SERVANT_OF_SIAMAT_3:
                events.CancelEvent(EVENT_STORM_BOLT);
                events.CancelEvent(EVENT_CLOUD_BURST);
                events.SetPhase(PHASE_2);
                events.ScheduleEvent(EVENT_WAILING_WINDS, 1ms, 0, PHASE_2);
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
                case EVENT_TALK_UNLEASHED:
                    Talk(SAY_UNLEASHED);
                    me->setActive(false);
                    break;
                case EVENT_STATIC_SHOCK:
                    if (_staticShockCount < MAX_STATIC_SHOCK_SPELLS)
                        DoCastSelf(StaticShockSpellIds[_staticShockCount++]);
                    break;
                case EVENT_DEFLECTING_WINDS:
                    DoCastSelf(SPELL_DEFLECTING_WINDS);
                    break;
                case EVENT_STORM_BOLT:
                    if (Unit* target = SelectOfftankTargetIfAvailable(70.0f))
                        DoCast(target, events.IsInPhase(PHASE_1) ? SPELL_STORM_BOLT : SPELL_STORM_BOLT_PHASE_2);
                    events.Repeat(events.IsInPhase(PHASE_1) ? 2400ms : 25s);
                    break;
                case EVENT_CLOUD_BURST:
                    if (Unit* target = SelectOfftankTargetIfAvailable(100.0f))
                        me->CastCustomSpell(SPELL_CLOUD_BURST, SPELLVALUE_MAX_TARGETS, 1, target, false);
                    events.Repeat(26s);
                    break;
                case EVENT_WAILING_WINDS:
                    Talk(SAY_WAILING_WINDS);
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
                    me->RemoveAurasDueToSpell(SPELL_DEFLECTING_WINDS);
                    me->AttackStop();
                    me->SetCombatMovement(true);
                    DoCastSelf(SPELL_WAILING_WINDS);
                    events.ScheduleEvent(EVENT_STORM_BOLT, 19s);
                    events.ScheduleEvent(EVENT_ABSORB_STORMS, 14s);
                    break;
                case EVENT_CALL_OF_SKY:
                    DoCastSelf(SPELL_CALL_OF_SKY);
                    events.Repeat(31s);
                    break;
                case EVENT_ABSORB_STORMS:
                    if (me->FindNearestCreature(NPC_MINION_OF_SIAMAT_STORM, 70.0f, true))
                        me->CastCustomSpell(SPELL_ABSORB_STORMS, SPELLVALUE_MAX_TARGETS, 1, nullptr, false);
                    events.Repeat(33s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (events.IsInPhase(PHASE_2))
            DoMeleeAttackIfReady();
    }

private:
    uint8 _staticShockCount;

    void DespawnServants()
    {
        for (uint32 data : { DATA_SERVANT_OF_SIAMAT_1, DATA_SERVANT_OF_SIAMAT_2, DATA_SERVANT_OF_SIAMAT_3 })
        {
            if (Creature* servant = instance->GetCreature(data))
            {
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, servant);
                servant->DespawnOrUnsummon();
            }
        }
    }

    // A random non-tank player in range, else anyone in range
    Unit* SelectOfftankTargetIfAvailable(float radius)
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, radius, true, false);
        if (!target)
            target = SelectTarget(SelectTargetMethod::Random, 0, radius, true);
        return target;
    }
};

struct npc_siamat_servant_of_siamat : public ScriptedAI
{
    npc_siamat_servant_of_siamat(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()),
        _chargeTriggered(false), _nativeScale(creature->GetObjectScale())
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetObjectScale(_nativeScale * SHRUNK_SCALE_FACTOR);
        _events.SetPhase(PHASE_INTRO);
        _events.ScheduleEvent(EVENT_ENGAGE_PLAYERS, 1s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.SetPhase(PHASE_1);
        _events.ScheduleEvent(EVENT_THUNDER_CRASH, 11s);
        _events.ScheduleEvent(EVENT_LIGHTNING_NOVA, 13s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (_instance)
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->DespawnOrUnsummon(4400ms);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (me->HealthBelowPctDamaged(4, damage) && !_chargeTriggered && IsHeroic())
        {
            _chargeTriggered = true;
            _events.Reset();
            _events.ScheduleEvent(EVENT_LIGHTNING_CHARGE, 1ms);
        }

        if (damage >= me->GetHealth() && IsHeroic() && attacker != me)
            damage = me->GetHealth() - 1;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim() && !_events.IsInPhase(PHASE_INTRO))
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ENGAGE_PLAYERS:
                    if (_instance)
                        _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
                    me->RemoveAurasDueToSpell(SPELL_SHRINK);
                    me->SetObjectScale(_nativeScale);
                    _events.ScheduleEvent(EVENT_ATTACK_PLAYERS, 3s);
                    DoZoneInCombat();
                    break;
                case EVENT_ATTACK_PLAYERS:
                    me->SetReactState(REACT_AGGRESSIVE);
                    break;
                case EVENT_THUNDER_CRASH:
                    DoCastSelf(SPELL_THUNDER_CRASH);
                    _events.Repeat(25s);
                    break;
                case EVENT_LIGHTNING_NOVA:
                    DoCastSelf(SPELL_LIGHTNING_NOVA);
                    _events.Repeat(25s);
                    break;
                case EVENT_LIGHTNING_CHARGE:
                    DoCastAOE(SPELL_LIGHTNING_CHARGE);
                    _events.ScheduleEvent(EVENT_KILL_SELF, 1ms);
                    break;
                case EVENT_KILL_SELF:
                    me->KillSelf();
                    return;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    InstanceScript* _instance;
    bool _chargeTriggered;
    float _nativeScale;
};

struct npc_siamat_minion_of_siamat : public ScriptedAI
{
    npc_siamat_minion_of_siamat(Creature* creature) : ScriptedAI(creature), _transformed(false),
        _nativeScale(creature->GetObjectScale())
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetObjectScale(_nativeScale * SHRUNK_SCALE_FACTOR);
        _events.SetPhase(PHASE_INTRO);
        _events.ScheduleEvent(EVENT_ENGAGE_PLAYERS, 1500ms);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.SetPhase(PHASE_1);
        _events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 2600ms);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (me->HealthBelowPctDamaged(5, damage) && !_transformed)
        {
            _events.Reset();
            _events.ScheduleEvent(EVENT_TEMPEST_STORM, 1ms);
            _transformed = true;
        }

        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim() && !_events.IsInPhase(PHASE_INTRO))
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ENGAGE_PLAYERS:
                    DoCastSelf(SPELL_DEPLETION);
                    DoZoneInCombat();
                    me->RemoveAurasDueToSpell(SPELL_SHRINK);
                    me->SetObjectScale(_nativeScale);
                    me->SetReactState(REACT_AGGRESSIVE);
                    break;
                case EVENT_CHAIN_LIGHTNING:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 70.0f, true))
                        DoCast(target, SPELL_CHAIN_LIGHTNING);
                    _events.Repeat(2400ms);
                    break;
                case EVENT_TEMPEST_STORM:
                    DoCastSelf(SPELL_TEMPEST_STORM_SUMMON);
                    DoCastSelf(SPELL_TEMPEST_STORM_TRANSFORM);
                    me->AttackStop();
                    me->SetReactState(REACT_PASSIVE);
                    me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                    _events.ScheduleEvent(EVENT_DESPAWN, 4s);
                    break;
                case EVENT_DESPAWN:
                    me->SetDisableGravity(true);
                    me->SetHover(true);
                    me->DespawnOrUnsummon(400ms);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    bool _transformed;
    float _nativeScale;
};

// 84521 - Thunder Crash
class spell_siamat_thunder_crash : public AuraScript
{
    PrepareAuraScript(spell_siamat_thunder_crash);

    void HandleTick(AuraEffect const* aurEff)
    {
        PreventDefaultAction();
        if (Unit* caster = GetCaster())
            if (Unit* victim = caster->GetVictim())
                caster->CastSpell(victim, aurEff->GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_siamat_thunder_crash::HandleTick, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 83066 - Wailing Winds
class spell_siamat_wailing_winds : public AuraScript
{
    PrepareAuraScript(spell_siamat_wailing_winds);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WAILING_WINDS_DAMAGE });
    }

    void OnPeriodic(AuraEffect const* /*aurEff*/)
    {
        if (Unit* caster = GetCaster())
            caster->CastSpell(caster, SPELL_WAILING_WINDS_DAMAGE, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_siamat_wailing_winds::OnPeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 83089 - Wailing Winds (player)
class spell_siamat_wailing_winds_player : public AuraScript
{
    PrepareAuraScript(spell_siamat_wailing_winds_player);

    void OnPeriodic(AuraEffect const* aurEff)
    {
        PreventDefaultAction();
        if (InstanceScript* instance = GetTarget()->GetInstanceScript())
            if (Creature* siamat = instance->GetCreature(DATA_SIAMAT))
                siamat->CastSpell(siamat, aurEff->GetSpellInfo()->Effects[EFFECT_1].TriggerSpell, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_siamat_wailing_winds_player::OnPeriodic, EFFECT_1,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 83566 - Wailing Winds (knockback)
class spell_siamat_wailing_winds_knockback : public SpellScript
{
    PrepareSpellScript(spell_siamat_wailing_winds_knockback);

    void EffectScriptEffect(SpellEffIndex /*effIndex*/)
    {
        Unit* victim = GetHitUnit();
        if (!GetCaster() || !victim)
            return;

        float ori = frand(0.0f, float(M_PI * 2));
        float randX = victim->GetPositionX() + std::cos(ori) * frand(0.1f, 1.0f);
        float randY = victim->GetPositionY() + std::sin(ori) * frand(0.1f, 1.0f);
        victim->KnockbackFrom(randX, randY, frand(4.0f, 21.0f), 15.0f);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_siamat_wailing_winds_knockback::EffectScriptEffect, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 84987 - Gathered Storms: the normal version only hits two players
class spell_siamat_gathered_storms : public SpellScript
{
    PrepareSpellScript(spell_siamat_gathered_storms);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        Acore::Containers::RandomResize(targets, 2);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_siamat_gathered_storms::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 83151 - Absorb Storms
class spell_siamat_absorb_storms : public AuraScript
{
    PrepareAuraScript(spell_siamat_absorb_storms);

    void OnPeriodic(AuraEffect const* aurEff)
    {
        PreventDefaultAction();
        if (Unit* caster = GetCaster())
            caster->CastSpell(caster, aurEff->GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, true);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Creature* target = GetTarget()->ToCreature())
            target->DespawnOrUnsummon();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_siamat_absorb_storms::OnPeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_siamat_absorb_storms::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// Headed South (achievement 5292, criteria 15993): Siamat dies while the player carries 3 Lightning Charges.
// Heroic only, by the criteria's map difficulty row.
class achievement_headed_south : public AchievementCriteriaScript
{
public:
    achievement_headed_south() : AchievementCriteriaScript("achievement_headed_south") { }

    bool OnCheck(Player* source, Unit* /*target*/, uint32 /*criteriaId*/) override
    {
        return source && source->GetAuraCount(SPELL_LIGHTNING_CHARGE_BUFF) >= 3;
    }
};
}

void AddSC_boss_siamat()
{
    using namespace LostCityOfTheTolvir;
    using namespace LostCityOfTheTolvir::Siamat;
    RegisterLostCityOfTheTolvirAI(boss_siamat);
    RegisterLostCityOfTheTolvirAI(npc_siamat_servant_of_siamat);
    RegisterLostCityOfTheTolvirAI(npc_siamat_minion_of_siamat);
    RegisterSpellScript(spell_siamat_thunder_crash);
    RegisterSpellScript(spell_siamat_wailing_winds);
    RegisterSpellScript(spell_siamat_wailing_winds_player);
    RegisterSpellScript(spell_siamat_wailing_winds_knockback);
    RegisterSpellScript(spell_siamat_gathered_storms);
    RegisterSpellScript(spell_siamat_absorb_storms);
    new achievement_headed_south();
}
