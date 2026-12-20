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

// DarkChaos downport of Corla, Herald of Twilight (Blackrock Caverns), from CataTC 4.3.4.
// AC deltas vs the source:
//   * JustAppeared                      -> Reset (summons the Twilight Zealots after _Reset despawned the old ones)
//   * TC Register() syntax              -> AC hook macros
//   * Dark Command                      -> normal id; this core swaps in the heroic spell (spelldifficulty_dbc);
//                                          aura clean-up removes both. MakeInterruptable has no AC counterpart:
//                                          the spell's own interrupt flags apply
//   * Grievous Whirl                    -> ends on the first tick at full health (OnEffectPeriodic; CataTC used a
//                                          proc of the periodic damage)
//   * Evolution warning                 -> no SpellVisualKit 16957 in this client: not sent
//   * achievement Arrested Development  -> not ported (achievements are not)

#include "GameEventMgr.h"
#include "GridNotifiers.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "blackrock_caverns.h"

namespace BlackrockCaverns::CorlaHeraldOfTwilight
{
enum Texts
{
    // Corla
    SAY_AGGRO                   = 0,
    SAY_SLAY                    = 1,
    SAY_EVOLUTION_COMPLETE      = 2,
    YELL_DEATH                  = 3,
    SAY_ANNOUNCE_ZEALOT_EVOLVED = 4
};

enum Spells
{
    // Corla
    SPELL_EVOLUTION                             = 75610,
    SPELL_DRAIN_ESSENSE                         = 75645,
    SPELL_AURA_OF_ACCELERATION                  = 87376,
    SPELL_TWILIGHT_EVOLUTION                    = 75732,
    SPELL_WEAR_CHRISTMAS_HAT_RED_SELF_DND       = 61400,
    SPELL_DARK_COMMAND                          = 75823,
    SPELL_DARK_COMMAND_HC                       = 93462,

    // Twilight Zealot
    SPELL_KNEELING_SUPPLICATION                 = 75608,
    SPELL_NETHER_BEAM_PERIODIC                  = 75706,
    SPELL_NETHER_BEAM_VISUAL                    = 75677,
    SPELL_EVOLUTION_STACKS_N                    = 75697,
    SPELL_EVOLUTION_STACKS_HC                   = 87378,

    SPELL_GRIEVOUS_WHIRL                        = 76524,
    SPELL_SHADOW_STRIKE                         = 82362,
    SPELL_INVISIBILITY_AND_STEALTH_DETECTION    = 18950,
    SPELL_FORCE_BLAST                           = 76522,
    SPELL_GRAVITY_STRIKE                        = 76561,

    // Invisible Stalker
    SPELL_NETHER_DRAGON_ESSENCE_VISUAL_1        = 75650,
    SPELL_NETHER_DRAGON_ESSENCE_VISUAL_2        = 75653,
    SPELL_NETHER_DRAGON_ESSENCE_VISUAL_3        = 75654
};

enum Events
{
    // Corla
    EVENT_DRAIN_ESSENSE = 1,
    EVENT_EVOLUTION,
    EVENT_DARK_COMMAND,

    // Twilight Zealot
    EVENT_GRIEVOUS_WHIRL,
    EVENT_SHADOW_STRIKE,
    EVENT_INVISIBILITY_AND_STEALTH_DETECTION,
    EVENT_GRAVITY_STRIKE,
    EVENT_FORCE_BLAST
};

enum Phases
{
    PHASE_OUT_OF_COMBAT = 1,
    PHASE_IN_COMBAT     = 2
};

enum Actions
{
    // Twilight Zealot
    ACTION_START_EVOLUTION = 0,
    ACTION_EVOLVE
};

enum Misc
{
    GAME_EVENT_WINTER_VEIL = 2
};

Position const TwilightZealotSummonPositions[] =
{
    { 585.0278f, 982.8993f, 155.4369f, 1.500983f },
    { 561.9618f, 983.0191f, 155.4369f, 1.553343f },
    { 573.4844f, 978.5851f, 155.4369f, 1.570796f } // Heroic only
};

struct boss_corla_herald_of_twilight : public BossAI
{
    boss_corla_herald_of_twilight(Creature* creature) : BossAI(creature, DATA_CORLA_HERALD_OF_TWILIGHT) { }

    void Reset() override
    {
        _Reset();
        events.SetPhase(PHASE_OUT_OF_COMBAT);
        events.ScheduleEvent(EVENT_DRAIN_ESSENSE, 1ms, 0, PHASE_OUT_OF_COMBAT);

        for (uint8 i = 0; i < (IsHeroic() ? 3 : 2); ++i)
            DoSummon(NPC_TWILIGHT_ZEALOT, TwilightZealotSummonPositions[i], 0, TEMPSUMMON_MANUAL_DESPAWN);

        if (sGameEventMgr->IsActiveEvent(GAME_EVENT_WINTER_VEIL))
            DoCastSelf(SPELL_WEAR_CHRISTMAS_HAT_RED_SELF_DND);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        Talk(SAY_AGGRO);
        me->CastStop();
        DoCastSelf(SPELL_AURA_OF_ACCELERATION);

        events.SetPhase(PHASE_IN_COMBAT);
        events.ScheduleEvent(EVENT_DARK_COMMAND, 24s, 0, PHASE_IN_COMBAT);

        for (ObjectGuid const& guid : summons)
            if (Creature* zealot = ObjectAccessor::GetCreature(*me, guid))
                if (zealot->IsAIEnabled)
                    zealot->AI()->DoAction(ACTION_START_EVOLUTION);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        _EnterEvadeMode(why);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        summons.DespawnAll();
        ClearAuras();
        me->DespawnOnEvade(30s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        Talk(YELL_DEATH);
        ClearAuras();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void UpdateAI(uint32 diff) override
    {
        bool const isInCombat = !events.IsInPhase(PHASE_OUT_OF_COMBAT);

        if (!UpdateVictim() && isInCombat)
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING) && isInCombat)
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_DRAIN_ESSENSE:
                    DoCastSelf(SPELL_DRAIN_ESSENSE);
                    events.Repeat(19s);
                    events.ScheduleEvent(EVENT_EVOLUTION, 17s, 0, PHASE_OUT_OF_COMBAT);
                    break;
                case EVENT_EVOLUTION:
                    me->CastStop();
                    DoCastSelf(SPELL_EVOLUTION);
                    break;
                case EVENT_DARK_COMMAND:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, NonTankTargetSelector(me)))
                        DoCast(target, SPELL_DARK_COMMAND);
                    events.Repeat(23s, 28s);
                    break;
                default:
                    break;
            }
        }

        if (isInCombat)
            DoMeleeAttackIfReady();
    }

private:
    void ClearAuras()
    {
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_DARK_COMMAND);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_DARK_COMMAND_HC);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_EVOLUTION_STACKS_N);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_EVOLUTION_STACKS_HC);
    }
};

struct npc_corla_twilight_zealot : public ScriptedAI
{
    npc_corla_twilight_zealot(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    // The zealots stay with Corla: she despawns them on her own evade
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* corla = instance->GetCreature(DATA_CORLA_HERALD_OF_TWILIGHT))
                if (!corla->IsInCombat() && corla->IsAIEnabled)
                    corla->AI()->DoZoneInCombat();
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_KNEELING_SUPPLICATION);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_START_EVOLUTION:
                DoCastSelf(SPELL_NETHER_BEAM_PERIODIC);
                break;
            case ACTION_EVOLVE:
                me->RemoveAllAuras();
                me->SetReactState(REACT_AGGRESSIVE);
                me->UpdateEntry(NPC_EVOLVED_TWILIGHT_ZEALOT);
                DoZoneInCombat();
                _events.ScheduleEvent(EVENT_GRIEVOUS_WHIRL, 1ms);
                _events.ScheduleEvent(EVENT_SHADOW_STRIKE, 50ms);
                _events.ScheduleEvent(EVENT_INVISIBILITY_AND_STEALTH_DETECTION, 2s);
                _events.ScheduleEvent(EVENT_FORCE_BLAST, 2s);
                _events.ScheduleEvent(EVENT_GRAVITY_STRIKE, 3s);
                break;
            default:
                break;
        }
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
                case EVENT_GRIEVOUS_WHIRL:
                    DoCastAOE(SPELL_GRIEVOUS_WHIRL);
                    _events.Repeat(16s, 19s);
                    break;
                case EVENT_SHADOW_STRIKE:
                    DoCastVictim(SPELL_SHADOW_STRIKE);
                    _events.Repeat(14s, 17s);
                    break;
                case EVENT_INVISIBILITY_AND_STEALTH_DETECTION:
                    DoCastAOE(SPELL_INVISIBILITY_AND_STEALTH_DETECTION, true);
                    break;
                case EVENT_FORCE_BLAST:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                        DoCast(target, SPELL_FORCE_BLAST);
                    _events.Repeat(14s, 17s);
                    break;
                case EVENT_GRAVITY_STRIKE:
                    DoCastVictim(SPELL_GRAVITY_STRIKE);
                    _events.Repeat(10s, 11s);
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
};

// 75649 - Nether Dragon Essence
class spell_corla_nether_dragon_essence : public AuraScript
{
    PrepareAuraScript(spell_corla_nether_dragon_essence);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo(
            {
                SPELL_NETHER_DRAGON_ESSENCE_VISUAL_1,
                SPELL_NETHER_DRAGON_ESSENCE_VISUAL_2,
                SPELL_NETHER_DRAGON_ESSENCE_VISUAL_3
            });
    }

    void HandleTriggerSpell(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();

        static uint32 const visuals[] =
        {
            SPELL_NETHER_DRAGON_ESSENCE_VISUAL_1,
            SPELL_NETHER_DRAGON_ESSENCE_VISUAL_2,
            SPELL_NETHER_DRAGON_ESSENCE_VISUAL_3
        };

        if (Unit* caster = GetCaster())
            caster->CastSpell(caster, visuals[urand(0, 2)], true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_corla_nether_dragon_essence::HandleTriggerSpell, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 75650, 75653, 75654 - Nether Dragon Essence (visuals)
class spell_corla_nether_dragon_essence_visual : public SpellScript
{
    PrepareSpellScript(spell_corla_nether_dragon_essence_visual);

    void ModDestHeight(SpellDestination& dest)
    {
        Position offset = { frand(-35.0f, 35.0f), frand(-25.0f, 25.0f), 0.0f, 0.0f };

        switch (GetSpellInfo()->Id)
        {
            case SPELL_NETHER_DRAGON_ESSENCE_VISUAL_1:
                offset.m_positionZ = 25.0f;
                break;
            case SPELL_NETHER_DRAGON_ESSENCE_VISUAL_2:
                offset.m_positionZ = 17.0f;
                break;
            case SPELL_NETHER_DRAGON_ESSENCE_VISUAL_3:
                offset.m_positionZ = 33.0f;
                break;
            default:
                break;
        }

        dest.RelocateOffset(offset);
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(
            spell_corla_nether_dragon_essence_visual::ModDestHeight, EFFECT_0, TARGET_DEST_CASTER_RANDOM);
    }
};

// 75676 - Nether Beam
class spell_corla_nether_beam : public SpellScript
{
    PrepareSpellScript(spell_corla_nether_beam);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_NETHER_BEAM_VISUAL, SPELL_EVOLUTION_STACKS_N, SPELL_EVOLUTION_STACKS_HC });
    }

    bool Load() override
    {
        if (GetCaster()->GetMap()->IsHeroic())
            _evolutionSpellId = SPELL_EVOLUTION_STACKS_HC;

        return true;
    }

    void AddEvolution(Unit* unit)
    {
        unit->CastSpell(unit, SPELL_NETHER_BEAM_VISUAL, true);
        unit->CastSpell(unit, _evolutionSpellId, true);

        // heroic stacks twice as fast
        if (_evolutionSpellId == SPELL_EVOLUTION_STACKS_HC)
            unit->CastSpell(unit, _evolutionSpellId, true);
    }

    // Nobody stands in the beam: the zealot itself evolves. Otherwise only the closest player in the cone does.
    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
        {
            if (Unit* caster = GetCaster())
                AddEvolution(caster);
            return;
        }

        if (targets.size() > 1)
            if (Unit* caster = GetCaster())
            {
                targets.sort(Acore::ObjectDistanceOrderPred(caster, true));
                targets.resize(1);
            }
    }

    void HandleScriptEffect(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            AddEvolution(target);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_corla_nether_beam::FilterTargets, EFFECT_0,
            TARGET_UNIT_CONE_ENTRY);
        OnEffectHitTarget += SpellEffectFn(spell_corla_nether_beam::HandleScriptEffect, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }

private:
    uint32 _evolutionSpellId = SPELL_EVOLUTION_STACKS_N;
};

// 75697, 87378 - Evolution
class spell_corla_evolution : public SpellScript
{
    PrepareSpellScript(spell_corla_evolution);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_TWILIGHT_EVOLUTION });
    }

    void HandleEvolve()
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        Aura* aura = target->GetAura(GetSpellInfo()->Id);
        if (!aura || uint32(aura->GetStackAmount()) < GetSpellInfo()->StackAmount)
            return;

        if (InstanceScript* instance = target->GetInstanceScript())
        {
            if (Creature* corla = instance->GetCreature(DATA_CORLA_HERALD_OF_TWILIGHT))
            {
                if (corla->IsAIEnabled)
                    corla->AI()->Talk(SAY_EVOLUTION_COMPLETE);

                if (Creature* creature = target->ToCreature())
                {
                    if (creature->IsAIEnabled)
                    {
                        if (corla->IsAIEnabled)
                            corla->AI()->Talk(SAY_ANNOUNCE_ZEALOT_EVOLVED);
                        creature->AI()->DoAction(ACTION_EVOLVE);
                    }
                }
                else if (target->IsPlayer())
                    corla->CastSpell(target, SPELL_TWILIGHT_EVOLUTION, true);
            }
        }

        aura->Remove();
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_corla_evolution::HandleEvolve);
    }
};

// 76524, 93658 - Grievous Whirl
class spell_corla_grievous_whirl : public AuraScript
{
    PrepareAuraScript(spell_corla_grievous_whirl);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* target = GetTarget();
        if (target->GetHealth() < target->GetMaxHealth())
            return;

        PreventDefaultAction();
        Remove();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_corla_grievous_whirl::HandlePeriodic, EFFECT_1,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};
}

void AddSC_boss_corla_herald_of_twilight()
{
    using namespace BlackrockCaverns;
    using namespace BlackrockCaverns::CorlaHeraldOfTwilight;
    RegisterBlackrockCavernsCreatureAI(boss_corla_herald_of_twilight);
    RegisterBlackrockCavernsCreatureAI(npc_corla_twilight_zealot);
    RegisterSpellScript(spell_corla_nether_dragon_essence);
    RegisterSpellScript(spell_corla_nether_dragon_essence_visual);
    RegisterSpellScript(spell_corla_nether_beam);
    RegisterSpellScript(spell_corla_evolution);
    RegisterSpellScript(spell_corla_grievous_whirl);
}
