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

// DarkChaos downport of Asaad (The Vortex Pinnacle), from CataTC 4.3.4.
// AC deltas vs the source:
//   * TC Register() syntax              -> AC "+= SpellEffectFn(...)" hook macros
//   * CastSpellExtraArgs MAX_TARGETS    -> CastCustomSpell(SPELLVALUE_MAX_TARGETS)
//   * CastSpell(Position, ...)          -> CastSpell(x, y, z, ...)
//   * JustAppeared() (grounding field)  -> IsSummonedBy(WorldObject*)
//   * TriggerGameEvent 26429            -> dropped (the Cata achievement is not in 3.3.5)
//   * Trinity::Containers               -> Acore::Containers
//   * _DespawnAtEvade()                 -> Creature::DespawnOnEvade(30s)
//   * the previous-storm-target lookup returns nothing before the field has moved (CataTC read index -1)

#include "AreaBoundary.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "vortex_pinnacle.h"
#include <array>

namespace VortexPinnacle::Asaad
{
enum Spells
{
    SPELL_STATIC_CLING                      = 87618,
    SPELL_SOTS_TARGETING                    = 86632,
    SPELL_SUMMON_SKYFALL_STAR               = 96260,
    SPELL_CHAIN_LIGHTNING                   = 87622,
    SPELL_UNSTABLE_GROUNDING_FIELD          = 86911,
    SPELL_SUPREMACY_OF_THE_STORM_TELEPORT   = 87328,
    SPELL_SUPREMACY_OF_THE_STORM            = 86930,
    SPELL_ARCANE_BARRAGE                    = 87845,
    SPELL_SOTS_SUMMON                       = 86658,
    SPELL_SOTS_TRIGGER                      = 86926,
    SPELL_STORM_RUNE_BEAM_AA                = 86981,
    SPELL_STORM_RUNE_BEAM_A                 = 86921,
    SPELL_STORM_RUNE_BEAM_B                 = 86923,
    SPELL_STORM_RUNE_BEAM_C                 = 86925,
    SPELL_SUPREMACY_OF_THE_STORM_SUMMON     = 87518,
    SPELL_GROUNDING_FIELD                   = 87514,
    SPELL_GROUNDING_FIELD_VISUAL_BEAMS      = 87517
};

enum Texts
{
    SAY_AGGRO                               = 0,
    SAY_ANNOUNCE_UNSTABLE_GROUNDING_FIELD   = 1,
    SAY_SUPREMACY_OF_THE_STORM              = 2,
    SAY_DEATH                               = 3
};

enum Events
{
    EVENT_SUPREMACY_OF_THE_STORM = 1,
    EVENT_FALL_DOWN,
    EVENT_SUMMON_SKYFALL_STAR,
    EVENT_CHAIN_LIGHTNING,
    EVENT_STATIC_CLING,
    EVENT_MOVE_TO_NEXT_CORNER,
    EVENT_LINK_STORM_TARGETS,
    EVENT_FINISH_TRIANGLE
};

enum MovePoints
{
    POINT_TRIANGLE_1    = 0,
    POINT_TRIANGLE_2    = 1,
    POINT_TRIANGLE_3    = 2
};

enum Data
{
    DATA_RANDOM_STORM_TARGET    = 0,
    DATA_PREVIOUS_STORM_TARGET  = 0,
    DATA_STORM_TARGET_1         = 0,
    DATA_STORM_TARGET_2         = 1,
    DATA_STORM_TARGET_3         = 2
};

float const TRIANGLE_Z      = 646.7143f;
float const TRIANGLE_TOP_Z  = 654.7143f;
uint8 const MaxStormTargetTrios = 13;
uint8 const MaxStormTargetTrianglePoints = 3;

std::array<Position, 39> const StormTargetSummonPositions =
{
    Position(-633.771f, 490.976f, TRIANGLE_Z, 3.141593f),
    Position(-625.688f, 501.934f, TRIANGLE_Z, 3.141593f),
    Position(-620.226f, 490.892f, TRIANGLE_Z, 3.141593f),
    Position(-649.906f, 494.905f, TRIANGLE_Z, 3.141593f),
    Position(-643.214f, 503.953f, TRIANGLE_Z, 3.141593f),
    Position(-640.542f, 487.474f, TRIANGLE_Z, 3.141593f),
    Position(-637.839f, 516.186f, TRIANGLE_Z, 1.099557f),
    Position(-634.068f, 507.51f,  TRIANGLE_Z, 1.099557f),
    Position(-650.894f, 509.323f, TRIANGLE_Z, 1.099557f),
    Position(-637.01f,  530.09f,  TRIANGLE_Z, 1.099557f),
    Position(-632.167f, 521.153f, TRIANGLE_Z, 1.099557f),
    Position(-646.939f, 519.566f, TRIANGLE_Z, 1.099557f),
    Position(-628.512f, 516.988f, TRIANGLE_Z, 1.099557f),
    Position(-622.184f, 507.908f, TRIANGLE_Z, 1.099557f),
    Position(-633.148f, 499.762f, TRIANGLE_Z, 1.099557f),
    Position(-615.528f, 515.944f, TRIANGLE_Z, 1.099557f),
    Position(-609.41f,  504.675f, TRIANGLE_Z, 1.099557f),
    Position(-618.748f, 501.946f, TRIANGLE_Z, 1.099557f),
    Position(-600.986f, 522.576f, TRIANGLE_Z, 1.099557f),
    Position(-594.96f,  507.582f, TRIANGLE_Z, 1.099557f),
    Position(-605.094f, 509.141f, TRIANGLE_Z, 1.099557f),
    Position(-617.269f, 521.168f, TRIANGLE_Z, 0.0f),
    Position(-606.75f,  530.002f, TRIANGLE_Z, 0.0f),
    Position(-608.832f, 515.175f, TRIANGLE_Z, 0.0f),
    Position(-627.957f, 529.927f, TRIANGLE_Z, 0.0f),
    Position(-616.997f, 530.564f, TRIANGLE_Z, 0.0f),
    Position(-621.91f,  517.644f, TRIANGLE_Z, 0.0f),
    Position(-604.839f, 485.186f, TRIANGLE_Z, 3.141593f),
    Position(-616.885f, 496.186f, TRIANGLE_Z, 3.141593f),
    Position(-606.833f, 500.078f, TRIANGLE_Z, 3.141593f),
    Position(-600.387f, 482.604f, TRIANGLE_Z, 3.141593f),
    Position(-602.899f, 497.245f, TRIANGLE_Z, 3.141593f),
    Position(-592.599f, 500.392f, TRIANGLE_Z, 3.141593f),
    Position(-622.946f, 483.113f, TRIANGLE_Z, 3.141593f),
    Position(-613.104f, 488.776f, TRIANGLE_Z, 3.141593f),
    Position(-606.915f, 477.097f, TRIANGLE_Z, 3.141593f),
    Position(-640.717f, 480.623f, TRIANGLE_Z, 3.141593f),
    Position(-627.049f, 486.917f, TRIANGLE_Z, 3.141593f),
    Position(-623.059f, 476.104f, TRIANGLE_Z, 3.141593f)
};

std::array<uint32, MaxStormTargetTrianglePoints> const StormRuneBeamSpellsGroundingField =
{
    SPELL_STORM_RUNE_BEAM_AA,
    SPELL_STORM_RUNE_BEAM_B,
    SPELL_STORM_RUNE_BEAM_C
};

std::array<uint32, MaxStormTargetTrianglePoints> const StormRuneBeamSpellsStormTarget =
{
    SPELL_STORM_RUNE_BEAM_A,
    SPELL_STORM_RUNE_BEAM_B,
    SPELL_STORM_RUNE_BEAM_C
};

// The three Storm Targets of the selected trio, as positions (for the triangle checks).
std::array<Position, MaxStormTargetTrianglePoints> GetTrianglePoints(Creature* asaad)
{
    std::array<Position, MaxStormTargetTrianglePoints> points;
    for (uint8 i = 0; i < MaxStormTargetTrianglePoints; ++i)
        if (Creature* stormTarget = ObjectAccessor::GetCreature(*asaad, asaad->AI()->GetGUID(DATA_STORM_TARGET_1 + i)))
            points[i] = stormTarget->GetPosition();
    return points;
}

struct boss_asaad : public BossAI
{
    boss_asaad(Creature* creature) : BossAI(creature, DATA_ASAAD), _selectedStormTargetTrio(0),
        _stormTargetTrioIndex(0) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);

        for (uint8 i = 0; i < StormTargetSummonPositions.size(); ++i)
        {
            uint8 trio = i / MaxStormTargetTrianglePoints;
            if (Creature* creature = DoSummon(NPC_STORM_TARGET, StormTargetSummonPositions[i], 0,
                TEMPSUMMON_MANUAL_DESPAWN))
                _stormTargetData[trio][i % MaxStormTargetTrianglePoints] = creature->GetGUID();
        }

        events.ScheduleEvent(EVENT_SUMMON_SKYFALL_STAR, 10s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_STATIC_CLING, 10s);
        events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 14s);
        events.ScheduleEvent(EVENT_SUPREMACY_OF_THE_STORM, 18s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        FallDown();
        _JustDied();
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

        switch (summon->GetEntry())
        {
            case NPC_UNSTABLE_GROUNDING_FIELD:
                me->AttackStop();
                me->SetReactState(REACT_PASSIVE);
                Talk(SAY_ANNOUNCE_UNSTABLE_GROUNDING_FIELD, summon);
                Talk(SAY_SUPREMACY_OF_THE_STORM, summon);
                DoCast(summon, SPELL_UNSTABLE_GROUNDING_FIELD);
                break;
            case NPC_GROUNDING_FIELD_ASAAD:
                me->InterruptNonMeleeSpells(true);
                DoCastAOE(SPELL_SUPREMACY_OF_THE_STORM_TELEPORT);
                DoCastSelf(SPELL_SUPREMACY_OF_THE_STORM);
                me->SetDisableGravity(true);
                me->SetHover(true);
                events.ScheduleEvent(EVENT_SUMMON_SKYFALL_STAR, 12s);
                if (IsHeroic())
                    events.ScheduleEvent(EVENT_STATIC_CLING, 12s);
                events.ScheduleEvent(EVENT_FALL_DOWN, 7s);
                events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 25s);
                events.ScheduleEvent(EVENT_SUPREMACY_OF_THE_STORM, 33s);
                break;
            case NPC_SKYFALL_STAR:
                summon->CastSpell(static_cast<Unit*>(nullptr), SPELL_ARCANE_BARRAGE, false);
                break;
            default:
                break;
        }
    }

    void SetGUID(ObjectGuid const& guid, int32 type) override
    {
        if (type != DATA_RANDOM_STORM_TARGET)
            return;

        for (uint8 i = 0; i < _stormTargetData.size(); ++i)
        {
            for (uint8 j = 0; j < _stormTargetData[i].size(); ++j)
            {
                if (_stormTargetData[i][j] == guid)
                {
                    _selectedStormTargetTrio = i;
                    _stormTargetTrioIndex = j;
                    return;
                }
            }
        }
    }

    ObjectGuid GetGUID(int32 type) const override
    {
        switch (type)
        {
            case DATA_STORM_TARGET_1:
            case DATA_STORM_TARGET_2:
            case DATA_STORM_TARGET_3:
                return _stormTargetData[_selectedStormTargetTrio][(_stormTargetTrioIndex + type) %
                    MaxStormTargetTrianglePoints];
            default:
                return ObjectGuid::Empty;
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
                case EVENT_SUPREMACY_OF_THE_STORM:
                    events.Reset();
                    me->CastCustomSpell(SPELL_SOTS_TARGETING, SPELLVALUE_MAX_TARGETS, 1, me, false);
                    break;
                case EVENT_FALL_DOWN:
                    FallDown();
                    summons.DespawnEntry(NPC_GROUNDING_FIELD_ASAAD);
                    break;
                case EVENT_SUMMON_SKYFALL_STAR:
                    DoCastSelf(SPELL_SUMMON_SKYFALL_STAR);
                    events.Repeat(12s);
                    break;
                case EVENT_CHAIN_LIGHTNING:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 30.0f, true))
                        DoCast(target, SPELL_CHAIN_LIGHTNING);
                    break;
                case EVENT_STATIC_CLING:
                    DoCastAOE(SPELL_STATIC_CLING);
                    events.Repeat(17s);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    std::array<std::array<ObjectGuid, MaxStormTargetTrianglePoints>, MaxStormTargetTrios> _stormTargetData;
    uint8 _selectedStormTargetTrio;
    uint8 _stormTargetTrioIndex;

    void FallDown()
    {
        if (!me->IsHovering() && !me->HasUnitMovementFlag(MOVEMENTFLAG_DISABLE_GRAVITY))
            return;

        me->SetDisableGravity(false);
        me->SetHover(false);
        me->SetReactState(REACT_AGGRESSIVE);
    }
};

// 46492 - Unstable Grounding Field: walks the triangle of the chosen Storm Targets, linking them with rune beams.
struct npc_asaad_unstable_grounding_field : public NullCreatureAI
{
    npc_asaad_unstable_grounding_field(Creature* creature) : NullCreatureAI(creature),
        _instance(creature->GetInstanceScript()), _stormTargetIndex(0) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastAOE(SPELL_SOTS_TRIGGER);

        if (!_instance)
            return;

        if (Creature* asaad = _instance->GetCreature(DATA_ASAAD))
        {
            if (asaad->IsAIEnabled)
            {
                for (uint8 i = 0; i < MaxStormTargetTrianglePoints; ++i)
                    _stormTargetGUIDs[i] = asaad->AI()->GetGUID(DATA_STORM_TARGET_1 + i);
                _events.ScheduleEvent(EVENT_MOVE_TO_NEXT_CORNER, 400ms);
            }
        }
    }

    void MovementInform(uint32 motionType, uint32 pointId) override
    {
        if (motionType != POINT_MOTION_TYPE)
            return;

        switch (pointId)
        {
            case POINT_TRIANGLE_1:
            case POINT_TRIANGLE_2:
                _events.ScheduleEvent(EVENT_LINK_STORM_TARGETS, 800ms);
                _events.ScheduleEvent(EVENT_MOVE_TO_NEXT_CORNER, 2s);
                break;
            case POINT_TRIANGLE_3:
                _events.ScheduleEvent(EVENT_LINK_STORM_TARGETS, 800ms);
                _events.ScheduleEvent(EVENT_FINISH_TRIANGLE, 400ms);
                break;
            default:
                break;
        }
    }

    ObjectGuid GetGUID(int32 type) const override
    {
        if (type == DATA_PREVIOUS_STORM_TARGET && _stormTargetIndex > 0)
            return _stormTargetGUIDs[_stormTargetIndex - 1];

        return ObjectGuid::Empty;
    }

    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() != NPC_GROUNDING_FIELD_ASAAD || !_instance)
            return;

        if (Creature* asaad = _instance->GetCreature(DATA_ASAAD))
            if (asaad->IsAIEnabled)
                asaad->AI()->JustSummoned(summon);

        summon->CastSpell(summon, SPELL_GROUNDING_FIELD, false);
        summon->CastSpell(summon, SPELL_GROUNDING_FIELD_VISUAL_BEAMS, false);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_MOVE_TO_NEXT_CORNER:
                    if (_stormTargetIndex >= MaxStormTargetTrianglePoints)
                        break;
                    me->InterruptNonMeleeSpells(true);
                    DoCastSelf(StormRuneBeamSpellsGroundingField[_stormTargetIndex]);
                    if (Creature* stormTarget = ObjectAccessor::GetCreature(*me,
                        _stormTargetGUIDs[(_stormTargetIndex + 1) % MaxStormTargetTrianglePoints]))
                    {
                        _stormTargetPositions[_stormTargetIndex] = stormTarget->GetPosition();
                        // The rune beams have no attribute that allows moving while channeling.
                        me->ClearUnitState(UNIT_STATE_CASTING);
                        me->GetMotionMaster()->MovePoint(POINT_TRIANGLE_1 + _stormTargetIndex,
                            _stormTargetPositions[_stormTargetIndex], FORCED_MOVEMENT_NONE, 5.0f);
                    }
                    ++_stormTargetIndex;
                    break;
                case EVENT_LINK_STORM_TARGETS:
                    if (_stormTargetIndex == 0)
                        break;
                    if (Creature* stormTarget = ObjectAccessor::GetCreature(*me,
                        _stormTargetGUIDs[_stormTargetIndex % MaxStormTargetTrianglePoints]))
                        stormTarget->CastSpell(stormTarget,
                            StormRuneBeamSpellsStormTarget[_stormTargetIndex - 1], false);
                    break;
                case EVENT_FINISH_TRIANGLE:
                {
                    float centerX = (_stormTargetPositions[0].GetPositionX() + _stormTargetPositions[1].GetPositionX() +
                        _stormTargetPositions[2].GetPositionX()) / 3.0f;
                    float centerY = (_stormTargetPositions[0].GetPositionY() + _stormTargetPositions[1].GetPositionY() +
                        _stormTargetPositions[2].GetPositionY()) / 3.0f;
                    me->CastSpell(centerX, centerY, TRIANGLE_TOP_Z, SPELL_SUPREMACY_OF_THE_STORM_SUMMON, false);
                    me->DespawnOrUnsummon(1s);
                    break;
                }
                default:
                    break;
            }
        }
    }

private:
    InstanceScript* _instance;
    EventMap _events;
    std::array<ObjectGuid, MaxStormTargetTrianglePoints> _stormTargetGUIDs;
    std::array<Position, MaxStormTargetTrianglePoints> _stormTargetPositions;
    uint8 _stormTargetIndex;
};

// 86632 - Supremacy of the Storm (targeting): a Storm Target outside 20 yd summons the Unstable Grounding Field.
class spell_asaad_sots_targeting : public SpellScript
{
    PrepareSpellScript(spell_asaad_sots_targeting);

    bool Load() override
    {
        return GetCaster()->IsCreature();
    }

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SOTS_SUMMON });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject const* target)
        {
            return caster->GetExactDist2d(target) <= 20.0f;
        });
    }

    void HandleDummyEffect(SpellEffIndex /*effIndex*/)
    {
        Creature* caster = GetCaster()->ToCreature();
        Unit* target = GetHitUnit();
        if (!caster || !caster->IsAIEnabled || !target)
            return;

        caster->AI()->SetGUID(target->GetGUID(), DATA_RANDOM_STORM_TARGET);
        target->CastSpell(static_cast<Unit*>(nullptr), SPELL_SOTS_SUMMON, false);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_asaad_sots_targeting::FilterTargets, EFFECT_0,
            TARGET_UNIT_DEST_AREA_ENTRY);
        OnEffectHitTarget += SpellEffectFn(spell_asaad_sots_targeting::HandleDummyEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 86926 - Supremacy of the Storm (trigger): hands the Unstable Grounding Field to Asaad as his summon.
class spell_asaad_sots_trigger : public SpellScript
{
    PrepareSpellScript(spell_asaad_sots_trigger);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_UNSTABLE_GROUNDING_FIELD });
    }

    void HandleScriptEffect(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        if (!caster || !caster->IsCreature())
            return;

        if (Creature* creature = GetHitCreature())
            if (creature->IsAIEnabled)
                creature->AI()->JustSummoned(caster->ToCreature());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_asaad_sots_trigger::HandleScriptEffect, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 86921, 86923, 86925 - Storm Rune Beam (cast by a Storm Target): aims at the previous corner.
class spell_asaad_storm_rune_beam : public SpellScript
{
    PrepareSpellScript(spell_asaad_storm_rune_beam);

    bool Load() override
    {
        return GetCaster()->IsCreature() && GetCaster()->GetEntry() != NPC_UNSTABLE_GROUNDING_FIELD;
    }

    void SetTarget(WorldObject*& target)
    {
        if (Creature* groundingField = GetCaster()->FindNearestCreature(NPC_UNSTABLE_GROUNDING_FIELD, 5.0f))
            if (groundingField->IsAIEnabled)
                target = ObjectAccessor::GetCreature(*GetCaster(),
                    groundingField->AI()->GetGUID(DATA_PREVIOUS_STORM_TARGET));
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_asaad_storm_rune_beam::SetTarget, EFFECT_0,
            TARGET_UNIT_NEARBY_ENTRY);
    }
};

// 87517 - Grounding Field (visual beams): one beam to each Storm Target of the trio.
class spell_asaad_grounding_field_visual_beams : public SpellScript
{
    PrepareSpellScript(spell_asaad_grounding_field_visual_beams);

    bool Load() override
    {
        _instance = GetCaster()->GetInstanceScript();
        return _instance != nullptr;
    }

    void SetTarget(WorldObject*& target, int32 index)
    {
        if (Creature* asaad = _instance->GetCreature(DATA_ASAAD))
            if (asaad->IsAIEnabled)
                target = ObjectAccessor::GetCreature(*GetCaster(), asaad->AI()->GetGUID(DATA_STORM_TARGET_1 + index));
    }

    void SetTarget1(WorldObject*& target) { SetTarget(target, 0); }
    void SetTarget2(WorldObject*& target) { SetTarget(target, 1); }
    void SetTarget3(WorldObject*& target) { SetTarget(target, 2); }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_asaad_grounding_field_visual_beams::SetTarget1,
            EFFECT_0, TARGET_UNIT_NEARBY_ENTRY);
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_asaad_grounding_field_visual_beams::SetTarget2,
            EFFECT_1, TARGET_UNIT_NEARBY_ENTRY);
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_asaad_grounding_field_visual_beams::SetTarget3,
            EFFECT_2, TARGET_UNIT_NEARBY_ENTRY);
    }

private:
    InstanceScript* _instance = nullptr;
};

class spell_asaad_grounding_field_visual_beams_aura : public AuraScript
{
    PrepareAuraScript(spell_asaad_grounding_field_visual_beams_aura);

    void HandleAfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->InterruptNonMeleeSpells(true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_asaad_grounding_field_visual_beams_aura::HandleAfterRemove,
            EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_asaad_grounding_field_visual_beams_aura::HandleAfterRemove,
            EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_asaad_grounding_field_visual_beams_aura::HandleAfterRemove,
            EFFECT_2, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 87474 - Grounding Field (triggered by 87514): only the players inside the triangle are grounded.
class spell_asaad_grounding_field : public SpellScript
{
    PrepareSpellScript(spell_asaad_grounding_field);

    bool Load() override
    {
        _instance = GetCaster()->GetInstanceScript();
        return _instance != nullptr;
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        Creature* asaad = _instance->GetCreature(DATA_ASAAD);
        if (!asaad || !asaad->IsAIEnabled)
            return;

        std::array<Position, MaxStormTargetTrianglePoints> points = GetTrianglePoints(asaad);
        TriangleBoundary const boundary(points[0], points[1], points[2]);
        targets.remove_if([&boundary](WorldObject const* target)
        {
            return !boundary.IsWithinBoundary(target);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_asaad_grounding_field::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }

private:
    InstanceScript* _instance = nullptr;
};

// 87618 - Static Cling: jumping players are not hit.
class spell_asaad_static_cling : public SpellScript
{
    PrepareSpellScript(spell_asaad_static_cling);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            Player const* player = target->ToPlayer();
            return !player || player->HasUnitMovementFlag(MOVEMENTFLAG_FALLING | MOVEMENTFLAG_FALLING_FAR);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_asaad_static_cling::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_asaad_static_cling::FilterTargets, EFFECT_1,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 86930 (visual effect) - Supremacy of the Storm: five random targets get the visual.
class spell_asaad_supremacy_of_the_storm_visual : public SpellScript
{
    PrepareSpellScript(spell_asaad_supremacy_of_the_storm_visual);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        Acore::Containers::RandomResize(targets, 5);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(
            spell_asaad_supremacy_of_the_storm_visual::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// Supremacy of the Storm (damage): everybody outside the grounding triangle is hit.
class spell_asaad_supremacy_of_the_storm_damage : public SpellScript
{
    PrepareSpellScript(spell_asaad_supremacy_of_the_storm_damage);

    bool Load() override
    {
        return GetCaster()->IsCreature();
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        Creature* caster = GetCaster()->ToCreature();
        if (!caster || !caster->IsAIEnabled)
            return;

        std::array<Position, MaxStormTargetTrianglePoints> points = GetTrianglePoints(caster);
        TriangleBoundary const boundary(points[0], points[1], points[2]);
        targets.remove_if([&boundary](WorldObject const* target)
        {
            return boundary.IsWithinBoundary(target);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(
            spell_asaad_supremacy_of_the_storm_damage::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};
}

void AddSC_boss_asaad()
{
    using namespace VortexPinnacle;
    using namespace VortexPinnacle::Asaad;
    RegisterVortexPinnacleCreatureAI(boss_asaad);
    RegisterVortexPinnacleCreatureAI(npc_asaad_unstable_grounding_field);
    RegisterSpellScript(spell_asaad_sots_targeting);
    RegisterSpellScript(spell_asaad_sots_trigger);
    RegisterSpellScript(spell_asaad_storm_rune_beam);
    RegisterSpellAndAuraScriptPair(spell_asaad_grounding_field_visual_beams,
        spell_asaad_grounding_field_visual_beams_aura);
    RegisterSpellScript(spell_asaad_grounding_field);
    RegisterSpellScript(spell_asaad_static_cling);
    RegisterSpellScript(spell_asaad_supremacy_of_the_storm_visual);
    RegisterSpellScript(spell_asaad_supremacy_of_the_storm_damage);
}
