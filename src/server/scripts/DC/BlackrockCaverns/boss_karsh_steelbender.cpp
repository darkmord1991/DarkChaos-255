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

// DarkChaos downport of Karsh Steelbender (Blackrock Caverns), from CataTC 4.3.4.
// AC deltas vs the source:
//   * Reset                             -> calls _Reset() first (CataTC skipped it, so the encounter state and the
//                                          Bound Flames were never reset)
//   * CastSpellExtraArgs(...).AddSpellBP0 -> Unit::CastCustomSpell with bp0
//   * AttackStartEvent (BasicEvent)     -> a lambda on the Bound Flames' own event list
//   * Forcecast Lava Spout (88538)      -> not cast: no Spell.dbc row here (Cata server-side spell; the lava
//                                          fountain's spout is a visual only)
//   * achievement Too Hot to Handle     -> not ported (achievements are not)

#include "InstanceScript.h"
#include "Map.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "blackrock_caverns.h"

namespace BlackrockCaverns::KarshSteelbender
{
enum Texts
{
    SAY_AGGRO                                   = 0,
    SAY_SLAY                                    = 1,
    SAY_SUPERHEATED_QUICKSILVER_ARMOR           = 2,
    SAY_DEATH                                   = 3,
    SAY_ANNOUNCE_SUPERHEATED_QUICKSILVER_ARMOR  = 4
};

enum Spells
{
    SPELL_QUICKSILVER_ARMOR                         = 75854,
    SPELL_QUICKSILVER_ARMOR_DAMAGE_REDUCTION        = 75842,
    SPELL_SUPERHEATED_QUICKSILVER_ARMOR_PROC_AURA   = 76015,
    SPELL_SUPERHEATED_QUICKSILVER_ARMOR             = 75846,
    SPELL_HEAT_WAVE                                 = 75851,
    SPELL_CLEAVE                                    = 15284,
    SPELL_BOUND_FLAMES                              = 93499,
    SPELL_TRANSFORM                                 = 93750
};

enum Events
{
    EVENT_CLEAVE = 1
};

enum Actions
{
    ACTION_ANNOUNCE_SUPERHEATED_QUICKSILVER_ARMOR = 0
};

Position const InvisibleStalkerLavaFountainPos = { 237.2951f, 784.7761f, 95.99241f };

struct boss_karsh_steelbender : public BossAI
{
    boss_karsh_steelbender(Creature* creature) : BossAI(creature, DATA_KARSH_STEELBENDER) { }

    void Reset() override
    {
        _Reset();
        DoCastSelf(SPELL_QUICKSILVER_ARMOR);
        DoCastSelf(SPELL_QUICKSILVER_ARMOR_DAMAGE_REDUCTION);
        DoCastSelf(SPELL_SUPERHEATED_QUICKSILVER_ARMOR_PROC_AURA);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_CLEAVE, 10s, 12s);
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
        me->DespawnOnEvade(30s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        Talk(SAY_DEATH);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);

        if (summon->GetEntry() != NPC_BOUND_FLAMES)
            return;

        summon->SetCorpseDelay(6);
        summon->SetReactState(REACT_PASSIVE);
        // The event list belongs to the summon itself, so the pointer cannot outlive it
        summon->m_Events.AddEventAtOffset([summon]()
        {
            summon->SetReactState(REACT_AGGRESSIVE);
            if (summon->IsAIEnabled)
                summon->AI()->DoZoneInCombat();
        }, 2s);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_ANNOUNCE_SUPERHEATED_QUICKSILVER_ARMOR)
            return;

        Talk(SAY_SUPERHEATED_QUICKSILVER_ARMOR);
        Talk(SAY_ANNOUNCE_SUPERHEATED_QUICKSILVER_ARMOR);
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
            if (eventId != EVENT_CLEAVE)
                continue;

            DoCastVictim(SPELL_CLEAVE);
            events.Repeat(10s, 12s);
        }

        DoMeleeAttackIfReady();
    }
};

// 75854 - Quicksilver Armor: standing in the lava fountain superheats it
class spell_karsh_quicksilver_armor : public AuraScript
{
    PrepareAuraScript(spell_karsh_quicksilver_armor);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SUPERHEATED_QUICKSILVER_ARMOR, SPELL_TRANSFORM });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* target = GetTarget();
        float const range = std::max(1.0f, 5.0f - target->GetCombatReach());
        Creature* stalker = target->FindNearestCreature(NPC_INVISIBLE_STALKER, range, true);
        if (!stalker || stalker->GetExactDist2d(&InvisibleStalkerLavaFountainPos) >= 1.0f)
            return;

        target->RemoveAurasDueToSpell(SPELL_QUICKSILVER_ARMOR_DAMAGE_REDUCTION);
        target->CastSpell(target, SPELL_TRANSFORM, true);
        target->CastSpell(target, SPELL_SUPERHEATED_QUICKSILVER_ARMOR, false);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_karsh_quicksilver_armor::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 75846, 93567 - Superheated Quicksilver Armor: every stack adds to the Heat Wave
class spell_karsh_superheated_quicksilver_armor : public SpellScript
{
    PrepareSpellScript(spell_karsh_superheated_quicksilver_armor);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HEAT_WAVE });
    }

    void HandleHeatWave()
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        Aura* superheatedArmor = target->GetAura(sSpellMgr->GetSpellIdForDifficulty(
            SPELL_SUPERHEATED_QUICKSILVER_ARMOR, target));
        if (!superheatedArmor)
            return;

        SpellInfo const* heatWave = sSpellMgr->AssertSpellInfo(SPELL_HEAT_WAVE);
        int32 const bp = heatWave->Effects[EFFECT_0].CalcValue() * int32(superheatedArmor->GetStackAmount());
        target->CastCustomSpell(target, SPELL_HEAT_WAVE, &bp, nullptr, nullptr, true);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_karsh_superheated_quicksilver_armor::HandleHeatWave);
    }
};

class spell_karsh_superheated_quicksilver_armor_aura : public AuraScript
{
    PrepareAuraScript(spell_karsh_superheated_quicksilver_armor_aura);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_QUICKSILVER_ARMOR_DAMAGE_REDUCTION, SPELL_BOUND_FLAMES, SPELL_TRANSFORM });
    }

    void AfterApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Creature* creature = GetTarget()->ToCreature())
            if (creature->IsAIEnabled)
                creature->AI()->DoAction(ACTION_ANNOUNCE_SUPERHEATED_QUICKSILVER_ARMOR);
    }

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        target->RemoveAurasDueToSpell(SPELL_TRANSFORM);
        target->CastSpell(target, SPELL_QUICKSILVER_ARMOR_DAMAGE_REDUCTION, false);

        if (target->GetMap()->IsHeroic())
            target->CastSpell(target, SPELL_BOUND_FLAMES, true);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_karsh_superheated_quicksilver_armor_aura::AfterApply, EFFECT_1,
            SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_karsh_superheated_quicksilver_armor_aura::AfterRemove, EFFECT_1,
            SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, AURA_EFFECT_HANDLE_REAL);
    }
};

// 76015 - Superheated Quicksilver Armor (proc): the melee damage grows with the stacks
class spell_karsh_superheated_quicksilver_armor_proc : public AuraScript
{
    PrepareAuraScript(spell_karsh_superheated_quicksilver_armor_proc);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SUPERHEATED_QUICKSILVER_ARMOR });
    }

    bool CheckProc(ProcEventInfo& /*eventInfo*/)
    {
        return GetTarget()->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_SUPERHEATED_QUICKSILVER_ARMOR,
            GetTarget()));
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();

        Unit* target = GetTarget();
        Aura* superheatedArmor = target->GetAura(sSpellMgr->GetSpellIdForDifficulty(
            SPELL_SUPERHEATED_QUICKSILVER_ARMOR, target));
        Unit* procTarget = eventInfo.GetProcTarget();
        if (!superheatedArmor || !procTarget)
            return;

        SpellInfo const* spell = sSpellMgr->GetSpellInfo(GetSpellInfo()->Effects[aurEff->GetEffIndex()].TriggerSpell);
        if (!spell)
            return;

        int32 const bp = spell->Effects[EFFECT_0].CalcValue() * int32(superheatedArmor->GetStackAmount());
        target->CastCustomSpell(procTarget, spell->Id, &bp, nullptr, nullptr, true, nullptr, aurEff);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_karsh_superheated_quicksilver_armor_proc::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_karsh_superheated_quicksilver_armor_proc::HandleProc, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};
}

void AddSC_boss_karsh_steelbender()
{
    using namespace BlackrockCaverns;
    using namespace BlackrockCaverns::KarshSteelbender;
    RegisterBlackrockCavernsCreatureAI(boss_karsh_steelbender);
    RegisterSpellScript(spell_karsh_quicksilver_armor);
    RegisterSpellAndAuraScriptPair(spell_karsh_superheated_quicksilver_armor,
        spell_karsh_superheated_quicksilver_armor_aura);
    RegisterSpellScript(spell_karsh_superheated_quicksilver_armor_proc);
}
