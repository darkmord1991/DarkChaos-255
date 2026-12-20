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

// DarkChaos downport of Ascendant Lord Obsidius (Blackrock Caverns), from CataTC 4.3.4.
// AC deltas vs the source:
//   * dead Element Wardens              -> counted by the instance (DATA_DEAD_ELEMENTAL_WARDENS, saved); Obsidius
//                                          and his shadows are freed once all seven died or Raz reached him, also
//                                          after an evade (CataTC's count lived in the AI and restarted at 0)
//   * Twilight Corruption               -> normal id; this core swaps in the heroic spell. The target filter and the
//                                          clean-up use the id for the map's difficulty
//   * Twitchy                           -> ThreatManager ResetAllThreat / AddThreat; no SpellVisualKit 14893 here
//   * Crepuscular Veil / world state 5637 (achievement Ascendant Descending) -> not ported (achievements are not)
//   * Transformation swap               -> NearTeleportTo with coordinates

#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "ThreatManager.h"
#include "blackrock_caverns.h"

namespace BlackrockCaverns::AscendantLordObsidius
{
enum Texts
{
    SAY_AGGRO                   = 0,
    SAY_SLAY                    = 1,
    SAY_TRANSFORMATION          = 2,
    SAY_DEATH                   = 3,
    SAY_ANNOUNCE_TRANSFORMATION = 4
};

enum Spells
{
    // Ascendant Lord Obsidius
    SPELL_STOP_HEART            = 82393,
    SPELL_STONE_BLOW            = 76185,
    SPELL_THUNDERCLAP           = 76186,
    SPELL_TRANSFORMATION        = 76196,
    SPELL_TWILIGHT_CORRUPTION   = 76188,

    // Shadow of Obsidius
    SPELL_SHADOWY_CORRUPTION    = 75054
};

enum Events
{
    EVENT_STONE_BLOW = 1,
    EVENT_TWILIGHT_CORRUPTION,
    EVENT_THUNDERCLAP
};

enum Data
{
    DATA_DEAD_ELEMENTAL_WARDEN = 0  // SetData id the wardens' SmartAI sends
};

Position const ShadowOfObsidiusPositions[] =
{
    { 331.6267f, 563.5573f, 66.08982f, 3.141593f },
    { 332.2361f, 544.75f,   66.08982f, 3.141593f },
    { 324.6545f, 554.1979f, 66.10867f, 3.141593f }  // Heroic only
};

struct boss_ascendant_lord_obsidius : public BossAI
{
    boss_ascendant_lord_obsidius(Creature* creature) : BossAI(creature, DATA_ASCENDANT_LORD_OBSIDIUS),
        _transformationCount(0) { }

    void Reset() override
    {
        _Reset();
        _transformationCount = 0;

        for (uint8 i = 0; i < (IsHeroic() ? 3 : 2); ++i)
            DoSummon(NPC_SHADOW_OF_OBSIDIUS, ShadowOfObsidiusPositions[i], 0, TEMPSUMMON_MANUAL_DESPAWN);

        if (IsFreed())
            Free();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_STONE_BLOW, 8s);
        events.ScheduleEvent(EVENT_TWILIGHT_CORRUPTION, 12s);

        if (IsHeroic())
            events.ScheduleEvent(EVENT_THUNDERCLAP, 15s + 600ms);

        for (ObjectGuid const& guid : summons)
            if (Creature* shadow = ObjectAccessor::GetCreature(*me, guid))
                if (shadow->IsAIEnabled)
                    shadow->AI()->DoZoneInCombat();
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        ClearTwilightCorruption();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        Talk(SAY_DEATH);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        _EnterEvadeMode(why);
        ClearTwilightCorruption();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        summons.DespawnAll();
        me->DespawnOnEvade(30s);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damageType, SpellSchoolMask schoolMask) override
    {
        BossAI::DamageTaken(attacker, damage, damageType, schoolMask);

        if (damage >= me->GetHealth())
            return;

        if ((_transformationCount == 0 && me->HealthBelowPctDamaged(69, damage))
            || (_transformationCount == 1 && me->HealthBelowPctDamaged(34, damage)))
        {
            Talk(SAY_TRANSFORMATION);
            Talk(SAY_ANNOUNCE_TRANSFORMATION);
            DoCastAOE(SPELL_TRANSFORMATION, true);
            ++_transformationCount;
        }
    }

    void SetData(uint32 type, uint32 /*data*/) override
    {
        if (type != DATA_DEAD_ELEMENTAL_WARDEN)
            return;

        if (instance->GetData(DATA_DEAD_ELEMENTAL_WARDENS) >= ElementalWardenCount)
            return;

        instance->SetData(DATA_DEAD_ELEMENTAL_WARDENS, 0);
        if (instance->GetData(DATA_DEAD_ELEMENTAL_WARDENS) < ElementalWardenCount)
            return;

        Free();
        DoCastAOE(SPELL_STOP_HEART);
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
                case EVENT_STONE_BLOW:
                    DoCastVictim(SPELL_STONE_BLOW);
                    events.Repeat(12s);
                    break;
                case EVENT_TWILIGHT_CORRUPTION:
                {
                    int32 const corruption = int32(sSpellMgr->GetSpellIdForDifficulty(SPELL_TWILIGHT_CORRUPTION, me));
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true, true, -corruption))
                        DoCast(target, SPELL_TWILIGHT_CORRUPTION);
                    events.Repeat(12s);
                    break;
                }
                case EVENT_THUNDERCLAP:
                    DoCastAOE(SPELL_THUNDERCLAP);
                    events.Repeat(23s);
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
    uint8 _transformationCount;

    bool IsFreed() const
    {
        return instance->GetData(DATA_RAZ_LAST_AREA_INDEX) == RAZ_AREA_INDEX_OBSIDIUS
            || instance->GetData(DATA_DEAD_ELEMENTAL_WARDENS) >= ElementalWardenCount;
    }

    // Obsidius and his shadows wait, bound and immune, until the wardens are dead
    void Free()
    {
        me->SetImmuneToAll(false);
        me->RemoveUnitFlag(UNIT_FLAG_STUNNED);
        me->RemoveAurasDueToSpell(SPELL_SHADOWY_CORRUPTION);

        for (ObjectGuid const& guid : summons)
        {
            if (Creature* shadow = ObjectAccessor::GetCreature(*me, guid))
            {
                shadow->SetImmuneToAll(false);
                shadow->RemoveAurasDueToSpell(SPELL_SHADOWY_CORRUPTION);
            }
        }
    }

    void ClearTwilightCorruption()
    {
        uint32 const heroicCorruption = sSpellMgr->GetSpellIdForDifficulty(SPELL_TWILIGHT_CORRUPTION, me);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_CORRUPTION);
        if (heroicCorruption != SPELL_TWILIGHT_CORRUPTION)
            instance->DoRemoveAurasDueToSpellOnPlayers(heroicCorruption);
    }
};

// 76167 - Twitchy (Shadow of Obsidius): turns on whoever hits it
class spell_obsidius_twitchy : public AuraScript
{
    PrepareAuraScript(spell_obsidius_twitchy);

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();

        DamageInfo* damage = eventInfo.GetDamageInfo();
        Unit* attacker = damage ? damage->GetAttacker() : nullptr;
        if (!attacker)
            return;

        Unit* target = GetTarget();
        target->GetThreatMgr().ResetAllThreat();
        target->GetThreatMgr().AddThreat(attacker, 100000000.0f);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_obsidius_twitchy::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 76196 - Transformation: casts the spells named in its effects' base points on a shadow
class spell_obsidius_transformation : public SpellScript
{
    PrepareSpellScript(spell_obsidius_transformation);

    void HandleEffect(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target)
            return;

        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
            if (SpellInfo const* spell = sSpellMgr->GetSpellInfo(uint32(GetSpellInfo()->Effects[i].BasePoints)))
                caster->CastSpell(target, spell->Id, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_obsidius_transformation::HandleEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 76242 - Transformation: Obsidius and the shadow swap places
class spell_obsidius_transformation_not_selectable : public AuraScript
{
    PrepareAuraScript(spell_obsidius_transformation_not_selectable);

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* caster = GetCaster();
        Unit* target = GetTarget();
        if (!caster || caster == target)
            return;

        Position const targetPos = target->GetPosition();
        Position const casterPos = caster->GetPosition();
        caster->NearTeleportTo(targetPos.GetPositionX(), targetPos.GetPositionY(), targetPos.GetPositionZ(),
            targetPos.GetOrientation());
        target->NearTeleportTo(casterPos.GetPositionX(), casterPos.GetPositionY(), casterPos.GetPositionZ(),
            casterPos.GetOrientation());
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_obsidius_transformation_not_selectable::AfterRemove, EFFECT_0,
            SPELL_AURA_MOD_UNATTACKABLE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 76200 - Transformation (scale): casts the spell in effect 2's base points, then ends
class spell_obsidius_transformation_scale : public AuraScript
{
    PrepareAuraScript(spell_obsidius_transformation_scale);

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        if (SpellInfo const* spell = sSpellMgr->GetSpellInfo(
            uint32(GetSpellInfo()->Effects[aurEff->GetEffIndex()].BasePoints)))
            GetTarget()->CastSpell(GetTarget(), spell->Id, true);

        Remove();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_obsidius_transformation_scale::HandlePeriodic, EFFECT_2,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 76164 - Shadow of Obsidius: the shadows take no damage
class spell_obsidius_shadow_of_obsidius : public AuraScript
{
    PrepareAuraScript(spell_obsidius_shadow_of_obsidius);

    void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
    {
        amount = -1;
    }

    void Absorb(AuraEffect* /*aurEff*/, DamageInfo& dmgInfo, uint32& absorbAmount)
    {
        absorbAmount = dmgInfo.GetDamage();
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_obsidius_shadow_of_obsidius::CalculateAmount, EFFECT_0,
            SPELL_AURA_SCHOOL_ABSORB);
        OnEffectAbsorb += AuraEffectAbsorbFn(spell_obsidius_shadow_of_obsidius::Absorb, EFFECT_0);
    }
};
}

void AddSC_boss_ascendant_lord_obsidius()
{
    using namespace BlackrockCaverns;
    using namespace BlackrockCaverns::AscendantLordObsidius;
    RegisterBlackrockCavernsCreatureAI(boss_ascendant_lord_obsidius);
    RegisterSpellScript(spell_obsidius_twitchy);
    RegisterSpellScript(spell_obsidius_transformation);
    RegisterSpellScript(spell_obsidius_transformation_not_selectable);
    RegisterSpellScript(spell_obsidius_transformation_scale);
    RegisterSpellScript(spell_obsidius_shadow_of_obsidius);
}
