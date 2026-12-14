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

// DarkChaos downport of Ammunae, Construct of Life (Halls of Origination) from CataTC 4.3.4. AC deltas vs the source:
//   * the server-side summon spells are not in this Spell.dbc, so the creatures summon directly:
//     75621 Seedling Pod (40550), 75688 pod visual (40592), 75695 Spore (40585), 75769 bloom visual (40622),
//     75771 Bloodpetal Blossom (40620), 75791 Bloodpetal Sprout (40630)
//   * 75774 Summon Bloodpetal Blossom and 75790 / 89888 Rampant Growth force-cast those missing spells on the pods:
//     the spell scripts stop the force cast and Ammunae summons at the pod
//   * 59632 (server-side "mod scale 0.1") -> SetObjectScale
//   * JustAppeared -> IsSummonedBy (summons) / Reset (Ammunae)
//   * MakeInterruptable: the downported Wither has no interrupt flags, so an interrupt effect that hits Ammunae
//     while he casts it stops the cast (SpellHit)
//   * Fixate: 73687 is not in this Spell.dbc; the sprout takes a large threat on the target instead
//   * _DespawnAtEvade -> FAIL + despawn with a 30 s respawn

#include "Containers.h"
#include "InstanceScript.h"
#include "PassiveAI.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "halls_of_origination.h"

namespace HallsOfOrigination::Ammunae
{
enum Spells
{
    // Ammunae
    SPELL_ZERO_ENERGY_ZERO_REGEN                = 72242,
    SPELL_WITHER                                = 76043,
    SPELL_CONSUME_LIFE_ENERGY                   = 75725,
    SPELL_CONSUME_LIFE_ENERGY_ENERGIZE          = 75665,
    SPELL_CONSUME_LIFE_ENERGY_BURN_MANA         = 75718,
    SPELL_CONSUME_LIFE_ENERGY_BURN_RUNIC_POWER  = 79768,
    SPELL_CONSUME_LIFE_ENERGY_BURN_ENERGY       = 79766,
    SPELL_CONSUME_LIFE_ENERGY_BURN_RAGE         = 79767,
    SPELL_CONSUME_LIFE_ENERGY_BURN_FOCUS        = 80968,
    SPELL_RAMPANT_GROWTH                        = 75790,
    SPELL_SUMMON_BLOODPETAL_BLOSSOM             = 75774,

    // Seedling Pod
    SPELL_ENERGIZE                              = 75657,
    SPELL_ENERGIZING_GROWTH                     = 75624,
    SPELL_SEEDLING_POD_VISUAL                   = 75687,

    // Bloodpetal Blossom
    SPELL_SUBMERGE                              = 76486,
    SPELL_BLOODPETAL_BLOSSOM                    = 75768,
    SPELL_EMERGE                                = 76485,
    SPELL_THORN_SLASH                           = 76044,

    // Bloodpetal Sprout
    SPELL_SUMMON_BLOODPETAL_SPROUT              = 75795,
    SPELL_SUMMON_BLOODPETAL_BLOOM_STATE         = 75770,
    SPELL_FIXATE                                = 73686,

    // Spore
    SPELL_SPORE_CLOUD                           = 75701
};

enum Creatures
{
    NPC_SEEDLING_POD                            = 40550,
    NPC_SPORE                                   = 40585
};

enum Texts
{
    // Ammunae
    SAY_AGGRO               = 0,
    SAY_RAMPANT_GROWTH      = 1,
    SAY_DEATH               = 2,
    SAY_SLAY                = 3
};

enum Events
{
    // Ammunae
    EVENT_WITHER = 1,
    EVENT_CONSUME_LIFE_ENERGY,
    EVENT_RAMPANT_GROWTH,
    EVENT_SUMMON_SEEDLING_POD,
    EVENT_SUMMON_BLOODPETAL_BLOSSOM,
    EVENT_SUMMON_SPORE,

    // Bloodpetal Blossom / Sprout
    EVENT_ENGAGE_PLAYERS,
    EVENT_TRANSFORM,
    EVENT_REMOVE_SHRINK_AURA,
    EVENT_EMERGE,
    EVENT_THORN_SLASH,
    EVENT_FIXATE
};

float const ShrunkScale = 0.1f;

// The bloom visual every blossom / sprout leaves when it transforms (75769 -> 40622)
void SummonBloomVisual(Creature* source)
{
    if (TempSummon* visual = source->SummonCreature(NPC_BLOODPETAL_BLOSSOM_VISUAL, source->GetPosition(),
        TEMPSUMMON_TIMED_DESPAWN, 2600))
        visual->CastSpell(visual, SPELL_SUMMON_BLOODPETAL_BLOOM_STATE, true);
}

struct boss_ammunae : public BossAI
{
    boss_ammunae(Creature* creature) : BossAI(creature, DATA_AMMUNAE), _firstDrainLifeEnergyCycle(true) { }

    void Reset() override
    {
        _Reset();
        _firstDrainLifeEnergyCycle = true;
        me->AddAura(SPELL_ZERO_ENERGY_ZERO_REGEN, me);
        me->SetPower(POWER_ENERGY, 0);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_SUMMON_SEEDLING_POD, 7s);
        events.ScheduleEvent(EVENT_SUMMON_SEEDLING_POD, 14s, 15s);
        events.ScheduleEvent(EVENT_WITHER, 7s, 9s);
        events.ScheduleEvent(EVENT_CONSUME_LIFE_ENERGY, 21s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        summons.DespawnAll();
        _EnterEvadeMode(why);
        instance->SetBossState(DATA_AMMUNAE, FAIL);
        me->DespawnOrUnsummon(0ms, 30s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _JustDied();
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY, victim);
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (spell->HasEffect(SPELL_EFFECT_INTERRUPT_CAST) && me->FindCurrentSpellBySpellId(SPELL_WITHER))
            me->InterruptNonMeleeSpells(false);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.RemoveNotExisting();
        summons.Summon(summon);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim() || !CheckInRoom())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_WITHER:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true))
                        DoCast(target, SPELL_WITHER);
                    break;
                case EVENT_CONSUME_LIFE_ENERGY:
                    DoCastAOE(SPELL_CONSUME_LIFE_ENERGY);
                    events.Repeat(20s);
                    events.ScheduleEvent(EVENT_SUMMON_SEEDLING_POD, 6s);
                    events.ScheduleEvent(EVENT_RAMPANT_GROWTH, 6s);
                    if (_firstDrainLifeEnergyCycle)
                        events.ScheduleEvent(EVENT_SUMMON_BLOODPETAL_BLOSSOM, 6s);
                    else
                        events.ScheduleEvent(EVENT_SUMMON_SPORE, 7s);
                    _firstDrainLifeEnergyCycle = !_firstDrainLifeEnergyCycle;
                    events.ScheduleEvent(EVENT_SUMMON_SEEDLING_POD, 14s, 15s);
                    events.ScheduleEvent(EVENT_WITHER, 7s, 8s);
                    break;
                case EVENT_RAMPANT_GROWTH:
                    if (me->GetPower(POWER_ENERGY) == me->GetMaxPower(POWER_ENERGY))
                    {
                        Talk(SAY_RAMPANT_GROWTH);
                        DoCastAOE(SPELL_RAMPANT_GROWTH);
                        events.RescheduleEvent(EVENT_SUMMON_SEEDLING_POD, 11s);
                        events.RescheduleEvent(EVENT_WITHER, 3s);
                    }
                    break;
                case EVENT_SUMMON_SEEDLING_POD:
                    me->SummonCreature(NPC_SEEDLING_POD, me->GetRandomNearPosition(15.0f),
                        TEMPSUMMON_CORPSE_TIMED_DESPAWN, 1200);
                    break;
                case EVENT_SUMMON_BLOODPETAL_BLOSSOM:
                    DoCastAOE(SPELL_SUMMON_BLOODPETAL_BLOSSOM);
                    break;
                case EVENT_SUMMON_SPORE:
                    me->SummonCreature(NPC_SPORE, me->GetRandomNearPosition(10.0f), TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                        30 * IN_MILLISECONDS);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    bool _firstDrainLifeEnergyCycle;
};

struct npc_ammunae_seedling_pod : public NullCreatureAI
{
    npc_ammunae_seedling_pod(Creature* creature) : NullCreatureAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        if (TempSummon* visual = me->SummonCreature(NPC_SEEDLING_POD_VISUAL, me->GetPosition(),
            TEMPSUMMON_TIMED_DESPAWN, 2600))
            visual->CastSpell(visual, SPELL_SEEDLING_POD_VISUAL, true);

        DoCastSelf(SPELL_ENERGIZING_GROWTH, true);
        DoCastSelf(SPELL_ENERGIZE, true);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
    }
};

struct npc_ammunae_bloodpetal_blossom : public ScriptedAI
{
    npc_ammunae_bloodpetal_blossom(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetObjectScale(ShrunkScale);
        DoCastSelf(SPELL_SUBMERGE, true);
        _events.ScheduleEvent(EVENT_ENGAGE_PLAYERS, 1s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->DespawnOrUnsummon(2s);
    }

    void UpdateAI(uint32 diff) override
    {
        UpdateVictim();

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ENGAGE_PLAYERS:
                    DoZoneInCombat();
                    _events.ScheduleEvent(EVENT_TRANSFORM, 1s);
                    break;
                case EVENT_TRANSFORM:
                    DoCastSelf(SPELL_BLOODPETAL_BLOSSOM, true);
                    SummonBloomVisual(me);
                    _events.ScheduleEvent(EVENT_REMOVE_SHRINK_AURA, 1500ms);
                    break;
                case EVENT_REMOVE_SHRINK_AURA:
                    me->SetObjectScale(me->GetNativeObjectScale());
                    _events.ScheduleEvent(EVENT_EMERGE, 3400ms);
                    break;
                case EVENT_EMERGE:
                    me->RemoveAurasDueToSpell(SPELL_SUBMERGE);
                    DoCastSelf(SPELL_EMERGE, true);
                    me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                    _events.ScheduleEvent(EVENT_THORN_SLASH, 3s);
                    break;
                case EVENT_THORN_SLASH:
                    DoCastVictim(SPELL_THORN_SLASH);
                    _events.Repeat(8s);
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

struct npc_ammunae_bloodpetal_sprout : public ScriptedAI
{
    npc_ammunae_bloodpetal_sprout(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_SUBMERGE, true);
        _events.ScheduleEvent(EVENT_ENGAGE_PLAYERS, 400ms);
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->DespawnOrUnsummon(2s);
    }

    void UpdateAI(uint32 diff) override
    {
        UpdateVictim();

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ENGAGE_PLAYERS:
                    DoZoneInCombat();
                    _events.ScheduleEvent(EVENT_TRANSFORM, 1200ms);
                    break;
                case EVENT_TRANSFORM:
                    DoCastSelf(SPELL_SUMMON_BLOODPETAL_SPROUT, true);
                    SummonBloomVisual(me);
                    _events.ScheduleEvent(EVENT_EMERGE, 5s);
                    break;
                case EVENT_EMERGE:
                    me->RemoveAurasDueToSpell(SPELL_SUBMERGE);
                    me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 35.0f, true))
                        DoCast(target, SPELL_FIXATE);
                    DoCastSelf(SPELL_EMERGE, true);
                    _events.ScheduleEvent(EVENT_FIXATE, 5s);
                    break;
                case EVENT_FIXATE:
                    DoCastVictim(SPELL_FIXATE);
                    _events.Repeat(5s);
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

struct npc_ammunae_spore : public ScriptedAI
{
    npc_ammunae_spore(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        _events.ScheduleEvent(EVENT_ENGAGE_PLAYERS, 1s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        // The corpse keeps the cloud for 29 s (the summon's corpse timer removes it after 30 s)
        me->CastSpell(me, SPELL_SPORE_CLOUD, true);
    }

    void UpdateAI(uint32 diff) override
    {
        UpdateVictim();

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == EVENT_ENGAGE_PLAYERS)
            {
                me->SetReactState(REACT_AGGRESSIVE);
                DoZoneInCombat();
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
};

// 75725 - Consume Life Energy
class spell_ammunae_consume_life_energy : public SpellScript
{
    PrepareSpellScript(spell_ammunae_consume_life_energy);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        Acore::Containers::RandomResize(targets, 1);
    }

    void HandleScriptEffect(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        caster->CastSpell(caster, SPELL_CONSUME_LIFE_ENERGY_ENERGIZE, true);

        Player* player = GetHitPlayer();
        if (!player)
            return;

        uint32 spellId = SPELL_CONSUME_LIFE_ENERGY_BURN_MANA;
        switch (player->getClass())
        {
            case CLASS_WARRIOR:
                spellId = SPELL_CONSUME_LIFE_ENERGY_BURN_RAGE;
                break;
            case CLASS_HUNTER:
                spellId = SPELL_CONSUME_LIFE_ENERGY_BURN_FOCUS;
                break;
            case CLASS_DEATH_KNIGHT:
                spellId = SPELL_CONSUME_LIFE_ENERGY_BURN_RUNIC_POWER;
                break;
            case CLASS_ROGUE:
                spellId = SPELL_CONSUME_LIFE_ENERGY_BURN_ENERGY;
                break;
            case CLASS_DRUID:
                if (player->GetShapeshiftForm() == FORM_CAT)
                    spellId = SPELL_CONSUME_LIFE_ENERGY_BURN_ENERGY;
                else if (player->GetShapeshiftForm() == FORM_BEAR || player->GetShapeshiftForm() == FORM_DIREBEAR)
                    spellId = SPELL_CONSUME_LIFE_ENERGY_BURN_RAGE;
                break;
            default:
                break;
        }

        caster->CastSpell(player, spellId, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ammunae_consume_life_energy::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_ammunae_consume_life_energy::HandleScriptEffect, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// Shared by 75774 and 75790 / 89888: the pod is replaced by a summon of Ammunae's
void ReplacePod(Unit* caster, Creature* pod, uint32 entry, Milliseconds podDespawn)
{
    if (!caster || !pod || pod->GetEntry() != NPC_SEEDLING_POD)
        return;

    caster->SummonCreature(entry, pod->GetPosition(), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2 * IN_MILLISECONDS);
    pod->DespawnOrUnsummon(podDespawn);
}

// 75774 - Summon Bloodpetal Blossom
class spell_ammunae_summon_bloodpetal_blossom : public SpellScript
{
    PrepareSpellScript(spell_ammunae_summon_bloodpetal_blossom);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target) { return target->GetEntry() != NPC_SEEDLING_POD; });
        if (targets.empty())
            return;

        Acore::Containers::RandomResize(targets, 1);
    }

    void HandleForceCast(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        ReplacePod(GetCaster(), GetHitCreature(), NPC_BLOODPETAL_BLOSSOM, 1200ms);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(
            spell_ammunae_summon_bloodpetal_blossom::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
        OnEffectHitTarget += SpellEffectFn(spell_ammunae_summon_bloodpetal_blossom::HandleForceCast, EFFECT_0,
            SPELL_EFFECT_FORCE_CAST);
    }
};

// 75790, 89888 - Rampant Growth
class spell_ammunae_rampant_growth : public SpellScript
{
    PrepareSpellScript(spell_ammunae_rampant_growth);

    void HandleForceCast(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        ReplacePod(GetCaster(), GetHitCreature(), NPC_BLOODPETAL_SPROUT, 1600ms);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ammunae_rampant_growth::HandleForceCast, EFFECT_0,
            SPELL_EFFECT_FORCE_CAST);
    }
};

// 73686 - Fixate (its taunt 73687 is not in this Spell.dbc)
class spell_ammunae_fixate : public SpellScript
{
    PrepareSpellScript(spell_ammunae_fixate);

    void HandleScriptEffect(SpellEffIndex /*effIndex*/)
    {
        Creature* sprout = GetCaster() ? GetCaster()->ToCreature() : nullptr;
        Unit* target = GetHitUnit();
        if (!sprout || !target)
            return;

        sprout->GetThreatMgr().AddThreat(target, 1000000.0f, nullptr, true, true);
        if (sprout->IsAIEnabled)
            sprout->AI()->AttackStart(target);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ammunae_fixate::HandleScriptEffect, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};
}

void AddSC_boss_ammunae()
{
    using namespace HallsOfOrigination;
    using namespace HallsOfOrigination::Ammunae;
    RegisterHallsOfOriginationCreatureAI(boss_ammunae);
    RegisterHallsOfOriginationCreatureAI(npc_ammunae_seedling_pod);
    RegisterHallsOfOriginationCreatureAI(npc_ammunae_bloodpetal_blossom);
    RegisterHallsOfOriginationCreatureAI(npc_ammunae_bloodpetal_sprout);
    RegisterHallsOfOriginationCreatureAI(npc_ammunae_spore);
    RegisterSpellScript(spell_ammunae_consume_life_energy);
    RegisterSpellScript(spell_ammunae_summon_bloodpetal_blossom);
    RegisterSpellScript(spell_ammunae_rampant_growth);
    RegisterSpellScript(spell_ammunae_fixate);
}
