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

// DarkChaos downport of The Vortex Pinnacle trash and environment scripts, from CataTC 4.3.4.
// AC deltas vs the source:
//   * TC Register() syntax              -> AC "+= SpellEffectFn(...)" hook macros
//   * Slipstreams / landing zones       -> not scripted here: instance_vortex_pinnacle teleports players that step into
//                                          a usable slipstream (Cata's vehicle chain does not work on 3.3.5), so
//                                          npc_slipstream, npc_slipstream_landing_zone and spell_slipstream are gone
//   * Catch Fall (npc / spell / areatrigger) -> the instance's height check
//   * JustAppeared()                    -> Reset() (Lurking Tempest)
//   * EngageWithTarget()                -> AttackStart()
//   * Trinity::Containers               -> Acore::Containers

#include "AreaBoundary.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "vortex_pinnacle.h"

namespace VortexPinnacle
{
enum VPTrashTexts
{
    SAY_FEIGN_DEATH = 0
};

enum VPTrashSpells
{
    SPELL_LIGHTNING_BOLT                = 89105,
    SPELL_LURK                          = 85467,
    SPELL_LURK_SEARCH_PERIODIC          = 85294,
    SPELL_LURK_SEARCH_FACING_PLAYERS    = 85291,
    SPELL_LURK_SEARCH_DEATH_CHECK       = 86493,
    SPELL_LURK_SEARCH_SELECT_TARGET     = 86456,
    SPELL_LURK_RESSURECT                = 85281,
    SPELL_FEIGN_DEATH                   = 85267,
    SPELL_HEALING_WELL                  = 88201,
    SPELL_CHILLING_BLAST                = 88194,
    SPELL_HOWLING_GALE_VISUAL_STRONG    = 85086,
    SPELL_HOWLING_GALE_KNOCKBACK_STRONG = 85159,
    SPELL_HOWLING_GALE_VISUAL_WEAK      = 85137,
    SPELL_HOWLING_GALE_KNOCKBACK_WEAK   = 85085,
    SPELL_PRISM_BEAMS                   = 87724,
    SPELL_GROUNDING_FIELD               = 87725,
    SPELL_SKYFALL_VISUAL                = 85719,
    SPELL_SKYFALL                       = 87850,
    SPELL_ARCANE_BARRAGE                = 87845
};

enum VPTrashEvents
{
    EVENT_TAKEOFF = 1,
    EVENT_ATTACK,
    EVENT_HEALING_WELL,
    EVENT_CHILLING_BLAST,
    EVENT_CAST_PRISM_BEAMS,
    EVENT_FLY_RANDOM
};

enum VPTrashPoints
{
    POINT_RANDOM = 1
};

// 45704 - Lurking Tempest: hides (Lurk) while a player faces it, bolts the ones that look away.
struct npc_lurking_tempest : public NullCreatureAI
{
    npc_lurking_tempest(Creature* creature) : NullCreatureAI(creature)
    {
        me->SetRegeneratingHealth(false);
    }

    void Reset() override
    {
        DoCastSelf(SPELL_LURK);
        DoCastSelf(SPELL_LURK_SEARCH_PERIODIC);
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_FEIGN_DEATH)
            Talk(SAY_FEIGN_DEATH);
    }
};

// 45572 - Howling Gale: never stays in combat.
struct npc_vp_howling_gale : public NullCreatureAI
{
    npc_vp_howling_gale(Creature* creature) : NullCreatureAI(creature) { }

    void JustEnteredCombat(Unit* /*who*/) override
    {
        me->GetThreatMgr().ClearAllThreat();
        me->CombatStop(false);
    }
};

// 45919 - Young Storm Dragon: Healing Well on the ground, then takes off.
struct npc_vp_young_storm_dragon : public ScriptedAI
{
    npc_vp_young_storm_dragon(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_AGGRESSIVE);
        _events.Reset();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        me->SetHover(false);
        ScriptedAI::EnterEvadeMode(why);
    }

    void JustEngagedWith(Unit* /*target*/) override
    {
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        _events.ScheduleEvent(EVENT_HEALING_WELL, 1ms);
        _events.ScheduleEvent(EVENT_TAKEOFF, 2800ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_TAKEOFF:
                    me->SetHover(true);
                    _events.ScheduleEvent(EVENT_ATTACK, 3s);
                    break;
                case EVENT_ATTACK:
                    me->SetReactState(REACT_AGGRESSIVE);
                    if (Unit* victim = me->GetVictim())
                        AttackStart(victim);
                    _events.RescheduleEvent(EVENT_CHILLING_BLAST, 14s);
                    _events.RescheduleEvent(EVENT_HEALING_WELL, 15s);
                    break;
                case EVENT_CHILLING_BLAST:
                    DoCastVictim(SPELL_CHILLING_BLAST);
                    _events.Repeat(14s);
                    break;
                case EVENT_HEALING_WELL:
                    DoCastSelf(SPELL_HEALING_WELL);
                    _events.Repeat(15s);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
};

// 47085 - Grounding Field (prism): the upper field pulses the prism beams.
struct npc_grounding_field : public ScriptedAI
{
    npc_grounding_field(Creature* creature) : ScriptedAI(creature) { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_GROUNDING_FIELD_TOP)
            return;

        DoCastSelf(SPELL_GROUNDING_FIELD);
        _events.ScheduleEvent(EVENT_CAST_PRISM_BEAMS, 5s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == EVENT_CAST_PRISM_BEAMS)
            {
                me->CastStop();
                DoCastSelf(SPELL_PRISM_BEAMS);
                _events.Repeat(5s);
            }
        }
    }

private:
    EventMap _events;
};

// 45981 - Skyfall: wakes its eight Skyfall Stars, goes away when they are dead.
struct npc_skyfall : public ScriptedAI
{
    npc_skyfall(Creature* creature) : ScriptedAI(creature), _deadStarsCounter(0) { }

    void Reset() override
    {
        me->SetReactState(REACT_AGGRESSIVE);
        DoCastSelf(SPELL_SKYFALL_VISUAL);
    }

    void JustEngagedWith(Unit* /*target*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        DoCastSelf(SPELL_SKYFALL);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_SKYFALL_STAR_DEAD && ++_deadStarsCounter == 8)
            me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    uint8 _deadStarsCounter;
};

// 45932 - Skyfall Star: flies around and casts Arcane Barrage.
struct npc_skyfall_star : public ScriptedAI
{
    npc_skyfall_star(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_AGGRESSIVE);
        _events.Reset();
    }

    void JustEngagedWith(Unit* /*target*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        DoCastSelf(SPELL_ARCANE_BARRAGE);
        _events.ScheduleEvent(EVENT_FLY_RANDOM, 1ms);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Creature* skyfall = me->FindNearestCreature(NPC_SKYFALL, 100.0f, true))
            if (skyfall->IsAIEnabled)
                skyfall->AI()->DoAction(ACTION_SKYFALL_STAR_DEAD);
        me->DespawnOrUnsummon();
    }

    void MovementInform(uint32 movementType, uint32 pointId) override
    {
        if (movementType == POINT_MOTION_TYPE && pointId == POINT_RANDOM)
            _events.ScheduleEvent(EVENT_FLY_RANDOM, 1s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (_events.ExecuteEvent() != EVENT_FLY_RANDOM)
            return;

        Position pos = me->GetRandomNearPosition(10.0f);
        pos.m_positionZ += frand(4.0f, 6.0f);
        me->GetMotionMaster()->MovePoint(POINT_RANDOM, pos);
    }

private:
    EventMap _events;
};

// 85294 - Lurk Search (periodic)
class spell_vp_lurk_search_periodic : public AuraScript
{
    PrepareAuraScript(spell_vp_lurk_search_periodic);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_LURK_SEARCH_FACING_PLAYERS, SPELL_LURK_SEARCH_SELECT_TARGET,
            SPELL_LURK_SEARCH_DEATH_CHECK });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* target = GetTarget();
        if (!target->HasUnitFlag(UNIT_FLAG_PREVENT_EMOTES_FROM_CHAT_TEXT))
        {
            target->CastSpell(target, SPELL_LURK_SEARCH_FACING_PLAYERS, true);
            target->CastSpell(target, SPELL_LURK_SEARCH_SELECT_TARGET, true);
        }
        else
            target->CastSpell(target, SPELL_LURK_SEARCH_DEATH_CHECK, true);

        target->GetThreatMgr().ClearAllThreat();
        target->CombatStop(false);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_vp_lurk_search_periodic::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 85291, 86493, 86456 - Lurk Search
class spell_vp_lurk_search : public SpellScript
{
    PrepareSpellScript(spell_vp_lurk_search);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_LURK_SEARCH_FACING_PLAYERS, SPELL_LURK_SEARCH_DEATH_CHECK,
            SPELL_LURK_SEARCH_SELECT_TARGET, SPELL_LURK_RESSURECT, SPELL_FEIGN_DEATH, SPELL_LIGHTNING_BOLT });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        Unit* caster = GetCaster();
        switch (GetSpellInfo()->Id)
        {
            case SPELL_LURK_SEARCH_FACING_PLAYERS:
                targets.remove_if([caster](WorldObject const* target)
                {
                    return !target->HasInArc(float(M_PI), caster);
                });
                if (!caster->HasUnitFlag(UNIT_FLAG_PREVENT_EMOTES_FROM_CHAT_TEXT) && !targets.empty())
                    caster->CastSpell(caster, SPELL_FEIGN_DEATH, false);
                break;
            case SPELL_LURK_SEARCH_DEATH_CHECK:
                targets.remove_if([caster](WorldObject const* target)
                {
                    return !target->HasInArc(float(M_PI), caster);
                });
                if (caster->HasUnitFlag(UNIT_FLAG_PREVENT_EMOTES_FROM_CHAT_TEXT) && targets.empty() &&
                    !caster->HasAura(SPELL_LURK_RESSURECT, caster->GetGUID()))
                    caster->CastSpell(caster, SPELL_LURK_RESSURECT, false);
                break;
            case SPELL_LURK_SEARCH_SELECT_TARGET:
                targets.remove_if([caster](WorldObject const* target)
                {
                    return target->HasInArc(float(M_PI), caster);
                });
                if (targets.size() > 1)
                    Acore::Containers::RandomResize(targets, 1);
                break;
            default:
                break;
        }
    }

    void HandleLightningBolt(SpellEffIndex /*effIndex*/)
    {
        if (GetSpellInfo()->Id != SPELL_LURK_SEARCH_SELECT_TARGET)
            return;

        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target || caster->HasUnitState(UNIT_STATE_CASTING))
            return;

        caster->CastSpell(target, SPELL_LIGHTNING_BOLT, false);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_vp_lurk_search::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_vp_lurk_search::HandleLightningBolt, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 85267 - Feign Death
class spell_vp_feign_death : public SpellScript
{
    PrepareSpellScript(spell_vp_feign_death);

    void HandleScriptEffect(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            target->RemoveAurasDueToSpell(SPELL_LURK);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_vp_feign_death::HandleScriptEffect, EFFECT_2,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

class spell_vp_feign_death_aura : public AuraScript
{
    PrepareAuraScript(spell_vp_feign_death_aura);

    void HandleAfterApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->SetUnitFlag(UNIT_FLAG_PREVENT_EMOTES_FROM_CHAT_TEXT);
    }

    void HandleAfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveUnitFlag(UNIT_FLAG_PREVENT_EMOTES_FROM_CHAT_TEXT);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_vp_feign_death_aura::HandleAfterApply, EFFECT_0,
            SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_vp_feign_death_aura::HandleAfterRemove, EFFECT_0,
            SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
    }
};

// 85281 - Lurk Ressurect
class spell_vp_lurk_ressurect : public AuraScript
{
    PrepareAuraScript(spell_vp_lurk_ressurect);

    void HandleAfterRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        target->RemoveAurasDueToSpell(aurEff->GetAmount());
        target->CastSpell(target, SPELL_LURK, false);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_vp_lurk_ressurect::HandleAfterRemove, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 85084 - Howling Gale: quiet for 20 ticks after it is hit, then 10 weak and then strong knockbacks.
class spell_vp_howling_gale : public AuraScript
{
    PrepareAuraScript(spell_vp_howling_gale);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HOWLING_GALE_VISUAL_STRONG, SPELL_HOWLING_GALE_KNOCKBACK_STRONG,
            SPELL_HOWLING_GALE_VISUAL_WEAK, SPELL_HOWLING_GALE_KNOCKBACK_WEAK });
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo& /*eventInfo*/)
    {
        _inactiveTicks = 20;
        _weakTicks = 10;
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        Unit* caster = GetTarget();

        if (_inactiveTicks > 0)
        {
            --_inactiveTicks;
            return;
        }

        if (_weakTicks > 0)
        {
            --_weakTicks;
            caster->CastSpell(caster, SPELL_HOWLING_GALE_VISUAL_WEAK, false);
            caster->CastSpell(caster, SPELL_HOWLING_GALE_KNOCKBACK_WEAK, false);
        }
        else
        {
            caster->CastSpell(caster, SPELL_HOWLING_GALE_VISUAL_STRONG, false);
            caster->CastSpell(caster, SPELL_HOWLING_GALE_KNOCKBACK_STRONG, false);
        }
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_vp_howling_gale::HandleProc, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_vp_howling_gale::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }

private:
    uint8 _inactiveTicks = 0;
    uint8 _weakTicks = 0;
};

// 85085, 85159 - Howling Gale (knockback)
class spell_vp_howling_gale_knockback : public AuraScript
{
    PrepareAuraScript(spell_vp_howling_gale_knockback);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->ModifyAuraState(AURA_STATE_UNKNOWN22, true);
    }

    void HandleAfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->ModifyAuraState(AURA_STATE_UNKNOWN22, false);
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_vp_howling_gale_knockback::HandleApply, EFFECT_1, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_vp_howling_gale_knockback::HandleAfterRemove, EFFECT_1,
            SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 87726 - Grounding Field (prism, triggered by 87725): only the units inside the three lower fields' triangle.
class spell_grounding_field : public SpellScript
{
    PrepareSpellScript(spell_grounding_field);

    void GetNearbyGroundFields()
    {
        std::list<Creature*> groundingFields;
        GetCaster()->GetCreatureListWithEntryInGrid(groundingFields, NPC_GROUNDING_FIELD, 60.0f);
        _count = 0;
        for (Creature* groundingField : groundingFields)
        {
            if (GetCaster()->GetGUID() == groundingField->GetGUID())
                continue;

            _groundFieldPositions[_count++] = groundingField->GetPosition();
            if (_count == PrismGroundingFieldPoints)
                break;
        }
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (_count < PrismGroundingFieldPoints)
        {
            targets.clear();
            return;
        }

        TriangleBoundary const triangle(_groundFieldPositions[0], _groundFieldPositions[1], _groundFieldPositions[2],
            true);
        targets.remove_if([&triangle](WorldObject const* target)
        {
            return triangle.IsWithinBoundary(target);
        });
    }

    void Register() override
    {
        BeforeCast += SpellCastFn(spell_grounding_field::GetNearbyGroundFields);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_grounding_field::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENTRY);
    }

private:
    uint8 _count = 0;
    Position _groundFieldPositions[PrismGroundingFieldPoints];
};

// 87850 - Skyfall: the hit Skyfall Stars attack the caster's victim.
class spell_skyfall : public SpellScript
{
    PrepareSpellScript(spell_skyfall);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        if (!caster || !caster->GetVictim())
            return;

        if (Creature* creature = GetHitCreature())
            if (creature->IsAIEnabled)
                creature->AI()->AttackStart(caster->GetVictim());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_skyfall::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 88201 - Healing Well: placed on the floor under the (flying) dragon.
class spell_vp_healing_well : public SpellScript
{
    PrepareSpellScript(spell_vp_healing_well);

    void SetDest(SpellDestination& dest)
    {
        float offset = GetCaster()->GetFloorZ() - GetCaster()->GetPositionZ();
        dest.RelocateOffset({ 0.0f, 0.0f, offset, 0.0f });
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_vp_healing_well::SetDest, EFFECT_0,
            TARGET_DEST_CASTER);
    }
};
}

void AddSC_vortex_pinnacle()
{
    using namespace VortexPinnacle;
    RegisterVortexPinnacleCreatureAI(npc_lurking_tempest);
    RegisterVortexPinnacleCreatureAI(npc_vp_howling_gale);
    RegisterVortexPinnacleCreatureAI(npc_vp_young_storm_dragon);
    RegisterVortexPinnacleCreatureAI(npc_grounding_field);
    RegisterVortexPinnacleCreatureAI(npc_skyfall);
    RegisterVortexPinnacleCreatureAI(npc_skyfall_star);
    RegisterSpellScript(spell_vp_lurk_search_periodic);
    RegisterSpellScript(spell_vp_lurk_search);
    RegisterSpellAndAuraScriptPair(spell_vp_feign_death, spell_vp_feign_death_aura);
    RegisterSpellScript(spell_vp_lurk_ressurect);
    RegisterSpellScript(spell_vp_howling_gale);
    RegisterSpellScript(spell_vp_howling_gale_knockback);
    RegisterSpellScript(spell_grounding_field);
    RegisterSpellScript(spell_skyfall);
    RegisterSpellScript(spell_vp_healing_well);
}
