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

// DarkChaos downport of Erudax (Grim Batol), from CataTC 4.3.4.
// AC deltas vs the source:
//   * TC Register() syntax              -> AC "+= SpellEffectFn(...)" hook macros
//   * Enfeebling Blow RAID_MODE         -> 75789 is cast and spelldifficulty_dbc swaps in 91091 on heroic (and DC
//                                          Mythic); OnSpellCast accepts either id
//   * OnSpellCastFinished               -> OnSpellCast (AC calls it on a successful cast only)
//   * MoveCyclicPath (hatchlings)       -> one cyclic MoveSplineInit flight at 14 yd/s; Cata's closing point (a copy of
//                                          the first loop point) is dropped, the cyclic spline closes the loop itself
//   * IsSummonedBy(Unit*)               -> IsSummonedBy(WorldObject*)
//   * MakeInterruptable(false)          -> interrupt mechanic / effect immunity, as the corruptor toggles later
//   * GetChannelObjectGuid()            -> GetGuidValue(UNIT_FIELD_CHANNEL_OBJECT)
//   * CastSpellExtraArgs(...).AddSpellBP0 -> CastCustomSpell(SPELLVALUE_BASE_POINT0)
//   * AuraRemoveFlags::ByDeath          -> AURA_REMOVE_BY_DEATH
//   * _DespawnAtEvade()                 -> Creature::DespawnOnEvade(30s)
//   * Twilight Corruption damage        -> the triggered spell's effect value via SpellEffectInfo::CalcValue()

#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "grim_batol.h"

namespace GrimBatol::Erudax
{
enum Spells
{
    // Erudax
    SPELL_BINDING_SHADOWS                       = 79466,
    SPELL_SHADOW_GALE_TRIGGER                   = 75656,
    SPELL_SHADOW_GALE                           = 75664,
    SPELL_SUMMON_FACELESS_CORRUPTOR             = 75704,
    SPELL_SHIELD_OF_NIGHTMARES                  = 75809,
    SPELL_ENFEEBLING_BLOW                       = 75789,
    SPELL_ENFEEBLING_BLOW_HC                    = 91091,

    // Shadow Gale Controller
    SPELL_SUMMON_SHADOW_GALE_STALKER            = 75655,

    // Shadow Gale Stalker
    SPELL_SHADOW_GALE_TRIGGER_RUN_SPEED_TRIGGER = 75675,

    // Faceless Corruptor
    SPELL_TWILIGHT_CORRUPTION                   = 75520,
    SPELL_UMBRAL_MENDING                        = 75763,
    SPELL_SIPHON_ESSENCE                        = 75755,

    // Alexstrasza's Egg
    SPELL_SUMMON_TWILIGHT_EGG                   = 91056,
    SPELL_SUMMON_TWILIGHT_HATCHLING             = 91058
};

enum Texts
{
    SAY_AGGRO                           = 0,
    SAY_ANNOUNCE_SHADOW_GALE            = 1,
    SAY_SHADOW_GALE                     = 2,
    SAY_FACELESS_CORRUPTORS             = 3,
    SAY_ANNOUNCE_GUARDIANS              = 4,
    SAY_ANNOUNCE_SHIELD_OF_NIGHTMARES   = 5,
    SAY_SLAY                            = 6,
    SAY_DEATH                           = 7
};

enum Events
{
    // Erudax
    EVENT_BINDING_SHADOWS = 1,
    EVENT_ENFEEBLING_BLOW,
    EVENT_SHADOW_GALE,
    EVENT_CAST_SHADOW_GALE,
    EVENT_SUMMON_FACELESS_CORRUPTOR,
    EVENT_SHIELD_OF_NIGHTMARES,

    // Faceless Corruptor
    EVENT_SEND_ENCOUNTER_FRAME,
    EVENT_TWILIGHT_CORRUPTION,
    EVENT_UMBRAL_MENDING,
    EVENT_ATTACK_PLAYER,
    EVENT_SIPHON_ESSENCE
};

enum Actions
{
    ACTION_FINISH_CORRUPTION    = 0,
    ACTION_DESPAWN              = 1
};

Position const facelessCorruptorPositions1[] =
{
    { -656.2604f, -833.0052f, 234.1771f, 0.0f },
    { -701.7274f, -833.2674f, 232.4126f, 0.0f },
    { -729.4792f, -865.7899f, 232.5132f, 0.0f }
};

Position const facelessCorruptorPositions2[] =
{
    { -660.3993f, -824.5052f, 233.6518f, 0.0f },
    { -699.3420f, -818.5434f, 232.4729f, 0.0f },
    { -728.7292f, -791.1129f, 232.4201f, 0.0f }
};

// The hatchlings' loop (Cata points 1-8); the spline enters it from the hatchling's own position.
float const TwilightHatchlingVelocity = 14.0f;
G3D::Vector3 const TwilightHatchlingCyclicPath[] =
{
    { -763.168f,    -826.411f,      253.845f    },
    { -767.03644f,  -845.07465f,    259.70566f  },
    { -742.458f,    -862.333f,      248.956f    },
    { -714.226f,    -853.693f,      251.872f    },
    { -706.016f,    -835.816f,      254.206f    },
    { -705.422f,    -815.714f,      251.15f     },
    { -718.08f,     -792.307f,      249.345f    },
    { -738.84894f,  -792.05554f,    259.70566f  }
};

enum Points
{
    POINT_PATH_1,
    POINT_PATH_2,
    POINT_PATH_3
};

enum ModelIds
{
    MODEL_ID_INVISIBLE = 11686
};

struct boss_erudax : public BossAI
{
    boss_erudax(Creature* creature) : BossAI(creature, DATA_ERUDAX) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        instance->DoUpdateWorldState(WORLD_STATE_ID_DONT_NEED_TO_BREAK_EGGS, 0);
        events.ScheduleEvent(EVENT_BINDING_SHADOWS, 10s + 500ms);
        events.ScheduleEvent(EVENT_ENFEEBLING_BLOW, 19s);
        events.ScheduleEvent(EVENT_SHADOW_GALE, 26s);
    }

    void KilledUnit(Unit* who) override
    {
        if (who->IsPlayer())
            Talk(SAY_SLAY);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        _EnterEvadeMode(why);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        DespawnFacelessCorruptors();
        summons.DespawnAll();
        me->DespawnOnEvade(30s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        Talk(SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        DespawnFacelessCorruptors();
        summons.DespawnAll();
    }

    void JustSummoned(Creature* summon) override
    {
        summons.RemoveNotExisting(); // keeping the summon container clean
        summons.Summon(summon);

        switch (summon->GetEntry())
        {
            case NPC_SHADOW_GALE_STALKER:
                _shadowGaleStalkerGUID = summon->GetGUID();
                // Cast the Shadow Gale on the next update tick so the client has spawned the trigger
                events.ScheduleEvent(EVENT_CAST_SHADOW_GALE, 1ms);
                break;
            case NPC_TWILIGHT_HATCHLING:
                LaunchHatchlingLoop(summon);
                break;
            default:
                break;
        }
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        // Enfeebling Blow went off, so it is not retried this cycle
        if (spell->Id == SPELL_ENFEEBLING_BLOW || spell->Id == SPELL_ENFEEBLING_BLOW_HC)
            events.CancelEvent(EVENT_ENFEEBLING_BLOW);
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
                case EVENT_BINDING_SHADOWS:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true))
                        DoCast(target, SPELL_BINDING_SHADOWS);
                    events.Repeat(23s);
                    break;
                case EVENT_ENFEEBLING_BLOW:
                    events.Repeat(10s); // repeat the blow after 10 seconds if the cast has not been successful
                    DoCastVictim(SPELL_ENFEEBLING_BLOW);
                    break;
                case EVENT_SHADOW_GALE:
                    DoCastSelf(SPELL_SHADOW_GALE_TRIGGER);
                    events.ScheduleEvent(EVENT_SUMMON_FACELESS_CORRUPTOR, 18s);
                    events.RescheduleEvent(EVENT_BINDING_SHADOWS, 20s, 22s);
                    events.RescheduleEvent(EVENT_ENFEEBLING_BLOW, 21s);
                    events.Repeat(55s);
                    break;
                case EVENT_CAST_SHADOW_GALE:
                    Talk(SAY_SHADOW_GALE);
                    Talk(SAY_ANNOUNCE_SHADOW_GALE);
                    if (Creature* stalker = ObjectAccessor::GetCreature(*me, _shadowGaleStalkerGUID))
                    {
                        stalker->CastSpell(stalker, SPELL_SHADOW_GALE_TRIGGER_RUN_SPEED_TRIGGER, false);
                        DoCast(stalker, SPELL_SHADOW_GALE);
                    }
                    break;
                case EVENT_SUMMON_FACELESS_CORRUPTOR:
                    Talk(SAY_FACELESS_CORRUPTORS);
                    Talk(SAY_ANNOUNCE_GUARDIANS);
                    DoCastSelf(SPELL_SUMMON_FACELESS_CORRUPTOR);
                    if (IsHeroic())
                        events.ScheduleEvent(EVENT_SHIELD_OF_NIGHTMARES, 19s);
                    break;
                case EVENT_SHIELD_OF_NIGHTMARES:
                    for (ObjectGuid const& guid : summons)
                    {
                        if (guid.GetEntry() != NPC_FACELESS_CORRUPTOR_1 && guid.GetEntry() != NPC_FACELESS_CORRUPTOR_2)
                            continue;

                        Creature* corruptor = ObjectAccessor::GetCreature(*me, guid);
                        if (corruptor && corruptor->IsAlive())
                        {
                            Talk(SAY_ANNOUNCE_SHIELD_OF_NIGHTMARES, corruptor);
                            DoCastAOE(SPELL_SHIELD_OF_NIGHTMARES);
                            break;
                        }
                    }
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    void DespawnFacelessCorruptors()
    {
        EntryCheckPredicate pred1(NPC_FACELESS_CORRUPTOR_1);
        EntryCheckPredicate pred2(NPC_FACELESS_CORRUPTOR_2);
        summons.DoAction(ACTION_DESPAWN, pred1);
        summons.DoAction(ACTION_DESPAWN, pred2);
    }

    static void LaunchHatchlingLoop(Creature* hatchling)
    {
        hatchling->SetCanFly(true);
        hatchling->SetDisableGravity(true);
        hatchling->GetMotionMaster()->Clear();

        Movement::MoveSplineInit init(hatchling);
        init.Path().push_back(G3D::Vector3(hatchling->GetPositionX(), hatchling->GetPositionY(),
            hatchling->GetPositionZ()));
        for (G3D::Vector3 const& point : TwilightHatchlingCyclicPath)
            init.Path().push_back(point);
        init.SetFly();
        init.SetCyclic();
        init.SetVelocity(TwilightHatchlingVelocity);
        init.Launch();
    }

    ObjectGuid _shadowGaleStalkerGUID;
};

struct npc_erudax_faceless_corruptor : public ScriptedAI
{
    npc_erudax_faceless_corruptor(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCorpseDelay(5);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        SetInterruptImmunity(true);
        me->GetMotionMaster()->MovePoint(POINT_PATH_1, Path()[0]);
        _events.ScheduleEvent(EVENT_SEND_ENCOUNTER_FRAME, 7s + 500ms);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (_instance)
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->DespawnOrUnsummon();
    }

    void MovementInform(uint32 type, uint32 point) override
    {
        if (type != POINT_MOTION_TYPE && type != EFFECT_MOTION_TYPE)
            return;

        switch (point)
        {
            case POINT_PATH_1:
            case POINT_PATH_2:
                // A step that starts inside this call is stopped at once: the MotionMaster resets it after the arrival.
                me->m_Events.AddEventAtOffset([this, point]()
                {
                    bool const isFirst = point == POINT_PATH_1;
                    me->GetMotionMaster()->MovePoint(isFirst ? POINT_PATH_2 : POINT_PATH_3, Path()[isFirst ? 1 : 2]);
                }, 1ms);
                break;
            case POINT_PATH_3:
                _events.ScheduleEvent(EVENT_TWILIGHT_CORRUPTION, 1s);
                break;
            default:
                break;
        }
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_FINISH_CORRUPTION:
                _events.ScheduleEvent(EVENT_UMBRAL_MENDING, 400ms);
                break;
            case ACTION_DESPAWN:
                if (_instance)
                    _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                me->DespawnOrUnsummon();
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (_instance)
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void UpdateAI(uint32 diff) override
    {
        UpdateVictim();

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SEND_ENCOUNTER_FRAME:
                    if (_instance)
                        _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
                    break;
                case EVENT_TWILIGHT_CORRUPTION:
                    // Fail the achievement: its world state has to stay 0
                    if (_instance)
                        _instance->DoUpdateWorldState(WORLD_STATE_ID_DONT_NEED_TO_BREAK_EGGS, 1);
                    DoCastAOE(SPELL_TWILIGHT_CORRUPTION);
                    break;
                case EVENT_UMBRAL_MENDING:
                    SetInterruptImmunity(false);
                    DoCastAOE(SPELL_UMBRAL_MENDING);
                    _events.ScheduleEvent(EVENT_ATTACK_PLAYER, 3s);
                    _events.ScheduleEvent(EVENT_SIPHON_ESSENCE, 55s);
                    break;
                case EVENT_ATTACK_PLAYER:
                    SetInterruptImmunity(true);
                    me->SetReactState(REACT_AGGRESSIVE);
                    if (Player* player = me->SelectNearestPlayer(100.0f))
                        me->EngageWithTarget(player);
                    break;
                case EVENT_SIPHON_ESSENCE:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true))
                        DoCast(target, SPELL_SIPHON_ESSENCE);
                    _events.Repeat(11s);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    Position const* Path() const
    {
        return me->GetEntry() == NPC_FACELESS_CORRUPTOR_1 ? facelessCorruptorPositions1 : facelessCorruptorPositions2;
    }

    void SetInterruptImmunity(bool apply)
    {
        me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_INTERRUPT, apply);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_INTERRUPT_CAST, apply);
    }

    EventMap _events;
    InstanceScript* _instance;
};

// 75656 - Shadow Gale (trigger)
class spell_erudax_shadow_gale_trigger : public SpellScript
{
    PrepareSpellScript(spell_erudax_shadow_gale_trigger);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SUMMON_SHADOW_GALE_STALKER });
    }

    void HandleScriptEffect(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            target->CastSpell(target, SPELL_SUMMON_SHADOW_GALE_STALKER, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_erudax_shadow_gale_trigger::HandleScriptEffect, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 75692, 91087 - Shadow Gale
class spell_erudax_shadow_gale : public SpellScript
{
    PrepareSpellScript(spell_erudax_shadow_gale);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        Unit* caster = GetCaster();
        if (!caster)
            return;

        if (Unit* channelTarget = ObjectAccessor::GetUnit(*caster, caster->GetGuidValue(UNIT_FIELD_CHANNEL_OBJECT)))
        {
            targets.remove_if([channelTarget](WorldObject const* target)
            {
                return target->GetExactDist2d(channelTarget) <= 5.0f;
            });
        }
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_erudax_shadow_gale::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_erudax_shadow_gale::FilterTargets, EFFECT_1,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 75694 - Shadow Gale (aura)
class spell_erudax_shadow_gale_aura : public SpellScript
{
    PrepareSpellScript(spell_erudax_shadow_gale_aura);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        if (targets.empty() || !caster)
            return;

        targets.remove_if([caster](WorldObject const* target)
        {
            return target->GetExactDist2d(caster) <= 5.0f;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_erudax_shadow_gale_aura::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 75520, 91049 - Twilight Corruption
class spell_erudax_twilight_corruption : public SpellScript
{
    PrepareSpellScript(spell_erudax_twilight_corruption);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        targets.sort(Acore::ObjectDistanceOrderPred(GetCaster(), true));

        if (targets.size() > 1)
            targets.resize(1);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_erudax_twilight_corruption::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

class spell_erudax_twilight_corruption_aura : public AuraScript
{
    PrepareAuraScript(spell_erudax_twilight_corruption_aura);

    void HandleEffectPeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();

        Unit* target = GetUnitOwner();
        if (!target)
            return;

        uint32 const triggerSpellId = GetSpellInfo()->Effects[EFFECT_0].TriggerSpell;
        uint32 const spellId = sSpellMgr->GetSpellIdForDifficulty(triggerSpellId, target);
        if (SpellInfo const* spell = sSpellMgr->GetSpellInfo(spellId))
        {
            int32 const damage = int32(CalculatePct(target->GetMaxHealth(), spell->Effects[EFFECT_0].CalcValue()));
            target->CastCustomSpell(spellId, SPELLVALUE_BASE_POINT0, damage, target, true);
        }
    }

    void OnAuraRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_DEATH)
            return;

        if (Unit* caster = GetCaster())
            if (Creature* creature = caster->ToCreature())
                if (creature->IsAIEnabled)
                    creature->AI()->DoAction(ACTION_FINISH_CORRUPTION);

        if (Unit* owner = GetUnitOwner())
        {
            owner->CastSpell(owner, SPELL_SUMMON_TWILIGHT_EGG, true);
            owner->CastSpell(owner, SPELL_SUMMON_TWILIGHT_HATCHLING, true);
            owner->SetDisplayId(MODEL_ID_INVISIBLE);
        }
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_erudax_twilight_corruption_aura::HandleEffectPeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        OnEffectRemove += AuraEffectRemoveFn(spell_erudax_twilight_corruption_aura::OnAuraRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};
}

void AddSC_boss_erudax()
{
    using namespace GrimBatol;
    using namespace GrimBatol::Erudax;
    RegisterGrimBatolCreatureAI(boss_erudax);
    RegisterGrimBatolCreatureAI(npc_erudax_faceless_corruptor);
    RegisterSpellScript(spell_erudax_shadow_gale_trigger);
    RegisterSpellScript(spell_erudax_shadow_gale);
    RegisterSpellScript(spell_erudax_shadow_gale_aura);
    RegisterSpellAndAuraScriptPair(spell_erudax_twilight_corruption, spell_erudax_twilight_corruption_aura);
}
