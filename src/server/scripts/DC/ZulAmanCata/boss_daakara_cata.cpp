/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Daakara, who took Zul'jin's place: a troll until 80 %, then bear or lynx, and from 40 % on eagle or dragonhawk.
// Which two of the four shapes he takes is rolled in every fight.
// Learned from Legends of Azeroth's Daakara and our stock Zul'jin (both GPL version 2 or later), written anew here.

#include "CreatureScript.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "zulaman_cata.h"

namespace ZulAmanCata::Daakara
{
enum Texts
{
    SAY_INTRO           = 0,
    SAY_AGGRO           = 1,
    SAY_BEAR            = 2,
    SAY_EAGLE           = 3,
    SAY_LYNX            = 4,
    SAY_DRAGONHAWK      = 5,
    SAY_FIRE            = 6,
    SAY_BERSERK         = 7,
    SAY_SLAY            = 8,
    SAY_DEATH           = 9,
    EMOTE_LYNX          = 10,
    EMOTE_DRAGONHAWK    = 11,
    EMOTE_BEAR          = 12,
    EMOTE_EAGLE         = 13
};

enum Events
{
    // Troll
    EVENT_GRIEVOUS_THROW = 1,
    EVENT_WHIRLWIND,

    // The change of the shape
    EVENT_CHANGE,
    EVENT_SPIRIT_BEAM,
    EVENT_TAKE_SHAPE,
    EVENT_FIGHT_AGAIN,

    // Bear
    EVENT_CREEPING_PARALYSIS,
    EVENT_OVERPOWER,
    EVENT_SURGE,

    // Lynx
    EVENT_CLAW_RAGE,
    EVENT_CLAW,
    EVENT_LYNX_RUSH,
    EVENT_NEXT_RUSH,

    // Eagle
    EVENT_SWEEPING_WINDS,
    EVENT_LIGHTNING_TOTEM,

    // Dragonhawk
    EVENT_FLAME_WHIRL,
    EVENT_FLAME_BREATH,
    EVENT_PILLAR_OF_FIRE,

    EVENT_BERSERK,

    // His helpers
    EVENT_FERAL_SWIPE,
    EVENT_CYCLONE,
    EVENT_BURN
};

enum EventGroups
{
    GROUP_SHAPE         = 1     // everything that ends with the shape he has now
};

enum Shapes
{
    SHAPE_TROLL,
    SHAPE_BEAR,
    SHAPE_LYNX,
    SHAPE_EAGLE,
    SHAPE_DRAGONHAWK
};

struct ShapeInfo
{
    uint32 spell;
    uint32 spirit;
    uint8 text;
    uint8 emote;
};

ShapeInfo const shapes[] =
{
    { 0,                             0,                         0,              0                },
    { SPELL_ZA_SHAPE_OF_THE_BEAR,    DATA_ZA_SPIRIT_BEAR,       SAY_BEAR,       EMOTE_BEAR       },
    { SPELL_ZA_SHAPE_OF_THE_LYNX,    DATA_ZA_SPIRIT_LYNX,       SAY_LYNX,       EMOTE_LYNX       },
    { SPELL_ZA_SHAPE_OF_THE_EAGLE,   DATA_ZA_SPIRIT_EAGLE,      SAY_EAGLE,      EMOTE_EAGLE      },
    { SPELL_ZA_SHAPE_OF_THE_DRAGON,  DATA_ZA_SPIRIT_DRAGONHAWK, SAY_DRAGONHAWK, EMOTE_DRAGONHAWK }
};

Position const middle = { 120.149f, 703.714f, 45.111f, 1.57f };

constexpr uint32 POINT_MIDDLE = 1;
constexpr uint32 CLAWS = 10;            // one each half second

struct boss_daakara_za826 : public ZaBossAI
{
    boss_daakara_za826(Creature* creature) : ZaBossAI(creature, DATA_ZA_DAAKARA, SAY_SLAY, SAY_DEATH) { }

    void Reset() override
    {
        ZaBossAI::Reset();
        me->GetThreatMgr().ClearFixate();
        me->SetReactState(REACT_AGGRESSIVE);
        SetAutoAttackAllowed(true);
        for (ShapeInfo const& info : shapes)
        {
            if (!info.spell)
                continue;

            me->RemoveAurasDueToSpell(info.spell);
            if (Creature* spirit = instance->GetCreature(info.spirit))
            {
                spirit->RemoveAurasDueToSpell(SPELL_ZA_SPIRIT_BEAM);
                spirit->SetVisible(true);
            }
        }
        me->RemoveAurasDueToSpell(SPELL_ZA_ENERGY_STORM);
        SetEquipmentSlots(true);
        _shape = SHAPE_TROLL;
        _onTheWay = false;
        _claws = 0;
        _rushes = 0;
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_greeted && who->IsPlayer() && !me->IsEngaged() && me->IsWithinDistInMap(who, 60.0f))
        {
            _greeted = true;
            Talk(SAY_INTRO);
        }

        ZaBossAI::MoveInLineOfSight(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_GRIEVOUS_THROW, 10s, GROUP_SHAPE);
        events.ScheduleEvent(EVENT_WHIRLWIND, 15s, GROUP_SHAPE);
        events.ScheduleEvent(EVENT_BERSERK, 10min);

        ScheduleHealthCheckEvent(80, [this]
        {
            PlanChange(RAND(SHAPE_BEAR, SHAPE_LYNX));
        });
        ScheduleHealthCheckEvent(40, [this]
        {
            PlanChange(RAND(SHAPE_EAGLE, SHAPE_DRAGONHAWK));
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_MIDDLE && _onTheWay)
            events.RescheduleEvent(EVENT_SPIRIT_BEAM, 1ms);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        ZaBossAI::OnSpellCast(spellInfo);

        // The wind drives the cyclones to somebody new
        if (spellInfo->Id == SPELL_ZA_SWEEPING_WINDS)
            for (ObjectGuid const& guid : summons)
                if (Creature* vortex = ObjectAccessor::GetCreature(*me, guid))
                    if (vortex->GetEntry() == NPC_ZA_FEATHER_VORTEX)
                        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                            vortex->GetMotionMaster()->MovePoint(0, target->GetPosition(), FORCED_MOVEMENT_RUN);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            // ----- troll -----
            case EVENT_GRIEVOUS_THROW:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 80.0f, true))
                    DoCast(target, SPELL_ZA_GRIEVOUS_THROW);
                events.Repeat(15s);
                break;
            case EVENT_WHIRLWIND:
                DoCastSelf(SPELL_ZA_WHIRLWIND);
                events.Repeat(15s);
                break;

            // ----- change -----
            case EVENT_CHANGE:
                GoToTheMiddle();
                break;
            case EVENT_SPIRIT_BEAM:
                CallSpirit();
                break;
            case EVENT_TAKE_SHAPE:
                TakeShape();
                break;
            case EVENT_FIGHT_AGAIN:
                StartShape();
                break;

            // ----- bear -----
            case EVENT_CREEPING_PARALYSIS:
                DoCastSelf(SPELL_ZA_CREEPING_PARALYSIS);
                events.Repeat(25s, 27s);
                break;
            case EVENT_OVERPOWER:
                DoCastVictim(SPELL_ZA_OVERPOWER);
                events.Repeat(8s, 12s);
                break;
            case EVENT_SURGE:
                if (Unit* target = SelectSurgeTarget())
                    DoCast(target, SPELL_ZA_SURGE, true);
                events.Repeat(8s);
                break;

            // ----- lynx -----
            case EVENT_CLAW_RAGE:
                StartClawRage();
                events.Repeat(30s);
                break;
            case EVENT_CLAW:
                Claw();
                break;
            case EVENT_LYNX_RUSH:
                _rushes = DUNGEON_MODE(4u, 6u);
                events.ScheduleEvent(EVENT_NEXT_RUSH, 1ms, GROUP_SHAPE);
                events.Repeat(25s);
                break;
            case EVENT_NEXT_RUSH:
                Rush();
                break;

            // ----- eagle -----
            case EVENT_SWEEPING_WINDS:
                DoCastSelf(SPELL_ZA_SWEEPING_WINDS);
                events.Repeat(8500ms);
                break;
            case EVENT_LIGHTNING_TOTEM:
                me->SummonCreature(NPC_ZA_LIGHTNING_TOTEM,
                    me->GetNearPosition(8.0f, frand(0.0f, 2.0f * float(M_PI))), TEMPSUMMON_TIMED_OR_DEAD_DESPAWN,
                    60000);
                events.Repeat(16s, 20s);
                break;

            // ----- dragonhawk -----
            case EVENT_FLAME_WHIRL:
                DoCastSelf(SPELL_ZA_FLAME_WHIRL);
                events.Repeat(12s);
                break;
            case EVENT_FLAME_BREATH:
                DoCastVictim(SPELL_ZA_DAAKARA_BREATH);
                events.Repeat(10s);
                break;
            case EVENT_PILLAR_OF_FIRE:
                if (roll_chance_i(30))
                    Talk(SAY_FIRE);
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                    me->SummonCreature(NPC_ZA_COLUMN_OF_FIRE, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 32000);
                events.Repeat(8s, 15s);
                break;

            case EVENT_BERSERK:
                Talk(SAY_BERSERK);
                DoCastSelf(SPELL_ZA_BERSERK, true);
                break;
            default:
                break;
        }
    }

private:
    // ----- the change of the shape -----
    void PlanChange(Shapes next)
    {
        _next = next;
        events.RescheduleEvent(EVENT_CHANGE, 1ms);
    }

    void GoToTheMiddle()
    {
        StopShape();
        events.CancelEvent(EVENT_TAKE_SHAPE);
        events.CancelEvent(EVENT_FIGHT_AGAIN);
        _onTheWay = true;
        me->SetReactState(REACT_PASSIVE);
        SetAutoAttackAllowed(false);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(POINT_MIDDLE, middle, FORCED_MOVEMENT_RUN);

        // If something keeps him from getting there, he takes the shape where he stands
        events.RescheduleEvent(EVENT_SPIRIT_BEAM, 6s);
    }

    void CallSpirit()
    {
        _onTheWay = false;
        if (Creature* spirit = instance->GetCreature(shapes[_next].spirit))
            spirit->CastSpell(me, SPELL_ZA_SPIRIT_BEAM, true);
        Talk(shapes[_next].emote);
        events.CancelEvent(EVENT_SPIRIT_BEAM);
        events.RescheduleEvent(EVENT_TAKE_SHAPE, 2s);
    }

    void TakeShape()
    {
        if (Creature* spirit = instance->GetCreature(shapes[_next].spirit))
        {
            spirit->InterruptNonMeleeSpells(true);
            spirit->SetVisible(false);
        }
        me->RemoveAurasDueToSpell(SPELL_ZA_SPIRIT_BEAM);
        if (_shape != SHAPE_TROLL)
            me->RemoveAurasDueToSpell(shapes[_shape].spell);

        _shape = _next;
        SetEquipmentSlots(false, EQUIP_UNEQUIP, EQUIP_UNEQUIP, EQUIP_UNEQUIP);
        Talk(shapes[_shape].text);
        DoCastSelf(shapes[_shape].spell);
        events.RescheduleEvent(EVENT_FIGHT_AGAIN, 1200ms);
    }

    // A shape ends: nothing of it may go on
    void StopShape()
    {
        events.CancelEventGroup(GROUP_SHAPE);
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_ZA_WHIRLWIND);
        me->GetThreatMgr().ClearFixate();
        _claws = 0;
        _rushes = 0;
    }

    void StartShape()
    {
        // The eagle stays in the middle and lets the wind fight for him
        if (_shape != SHAPE_EAGLE)
        {
            me->SetReactState(REACT_AGGRESSIVE);
            SetAutoAttackAllowed(true);
        }

        switch (_shape)
        {
            case SHAPE_BEAR:
                events.ScheduleEvent(EVENT_CREEPING_PARALYSIS, 3s, GROUP_SHAPE);
                events.ScheduleEvent(EVENT_SURGE, 8s, GROUP_SHAPE);
                events.ScheduleEvent(EVENT_OVERPOWER, 5s, 9s, GROUP_SHAPE);
                break;
            case SHAPE_LYNX:
                for (float const angle : { float(M_PI) / 2.0f, -float(M_PI) / 2.0f })
                    if (Creature* lynx = me->SummonCreature(NPC_ZA_AMANI_LYNX, me->GetNearPosition(5.0f, angle),
                        TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                        lynx->AI()->DoZoneInCombat();
                events.ScheduleEvent(EVENT_CLAW_RAGE, 12s, GROUP_SHAPE);
                events.ScheduleEvent(EVENT_LYNX_RUSH, 24s, GROUP_SHAPE);
                break;
            case SHAPE_EAGLE:
                DoCastSelf(SPELL_ZA_ENERGY_STORM, true);
                CallCyclones();
                events.ScheduleEvent(EVENT_SWEEPING_WINDS, 2s, GROUP_SHAPE);
                events.ScheduleEvent(EVENT_LIGHTNING_TOTEM, 9s, GROUP_SHAPE);
                break;
            case SHAPE_DRAGONHAWK:
                events.ScheduleEvent(EVENT_FLAME_WHIRL, 5s, GROUP_SHAPE);
                events.ScheduleEvent(EVENT_FLAME_BREATH, 8s, GROUP_SHAPE);
                events.ScheduleEvent(EVENT_PILLAR_OF_FIRE, 10s, GROUP_SHAPE);
                break;
            default:
                break;
        }
    }

    // ----- lynx -----
    // He leaps at one player and tears at them for five seconds; the healer has to work
    void StartClawRage()
    {
        Unit* target = SelectNonTank(80.0f);
        if (!target)
            return;

        _clawTargetGUID = target->GetGUID();
        _claws = CLAWS;
        me->GetThreatMgr().FixateTarget(target);
        DoCast(target, SPELL_ZA_CLAW_RAGE_CHARGE, true);
        SetAutoAttackAllowed(false);
        events.ScheduleEvent(EVENT_CLAW, 1s, GROUP_SHAPE);
    }

    void Claw()
    {
        Unit* target = ObjectAccessor::GetUnit(*me, _clawTargetGUID);
        if (!_claws || !target || !target->IsAlive() || !target->IsWithinDist(me, 15.0f))
        {
            EndClawRage();
            return;
        }

        --_claws;
        me->CastSpell(target, SPELL_ZA_CLAW_RAGE, true);
        events.ScheduleEvent(EVENT_CLAW, 500ms, GROUP_SHAPE);
    }

    void EndClawRage()
    {
        _claws = 0;
        me->GetThreatMgr().ClearFixate();
        SetAutoAttackAllowed(true);
    }

    // From one player to the next; those who do not bleed yet come first
    void Rush()
    {
        if (!_rushes)
            return;

        --_rushes;
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, [this](Unit const* unit)
        {
            return unit->IsPlayer() && unit->IsWithinDist(me, 80.0f) && !HasDifficultyAura(unit, SPELL_ZA_LYNX_RUSH);
        });
        if (!target && IsHeroic())
            target = SelectTarget(SelectTargetMethod::Random, 0, 80.0f, true);
        if (target)
            DoCast(target, SPELL_ZA_LYNX_RUSH, true);

        if (_rushes)
            events.ScheduleEvent(EVENT_NEXT_RUSH, 1s, GROUP_SHAPE);
    }

    // ----- eagle -----
    void CallCyclones()
    {
        uint32 const count = DUNGEON_MODE(4u, 5u);
        for (uint32 i = 0; i < count; ++i)
            me->SummonCreature(NPC_ZA_FEATHER_VORTEX,
                me->GetNearPosition(12.0f, 2.0f * float(M_PI) * float(i) / float(count)), TEMPSUMMON_MANUAL_DESPAWN);
    }

    Shapes _shape = SHAPE_TROLL;
    Shapes _next = SHAPE_TROLL;
    ObjectGuid _clawTargetGUID;
    uint32 _claws = 0;
    uint32 _rushes = 0;
    bool _onTheWay = false;
    bool _greeted = false;
};

// 7452839 - Amani Lynx
struct npc_daakara_lynx_za826 : public ScriptedAI
{
    npc_daakara_lynx_za826(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FERAL_SWIPE, 5s, 9s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (events.ExecuteEvent() == EVENT_FERAL_SWIPE)
        {
            DoCastVictim(SPELL_ZA_FERAL_SWIPE);
            events.ScheduleEvent(EVENT_FERAL_SWIPE, 15s);
        }

        DoMeleeAttackIfReady();
    }
};

// 7424136 - Feather Vortex: Daakara sends it from player to player
struct npc_daakara_vortex_za826 : public ScriptedAI
{
    npc_daakara_vortex_za826(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_ZA_FEATHER_CYCLONE_VISUAL, true);
        events.ScheduleEvent(EVENT_CYCLONE, 2s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        if (events.ExecuteEvent() == EVENT_CYCLONE)
            DoCastSelf(SPELL_ZA_FEATHER_CYCLONE, true);
    }
};

// 7424187 - Column of Fire: first the sign on the ground, then the fire
struct npc_daakara_fire_column_za826 : public ScriptedAI
{
    npc_daakara_fire_column_za826(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_ZA_PILLAR_OF_FIRE_VISUAL, true);
        events.ScheduleEvent(EVENT_BURN, 2s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        if (events.ExecuteEvent() == EVENT_BURN)
            DoCastSelf(SPELL_ZA_PILLAR_OF_FIRE, true);
    }
};

// 483093, 97639 - Grievous Throw: the wound closes when the health is full again
class spell_daakara_grievous_throw_za826 : public AuraScript
{
    PrepareAuraScript(spell_daakara_grievous_throw_za826);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        if (GetTarget()->IsFullHealth())
        {
            PreventDefaultAction();
            Remove(AURA_REMOVE_BY_ENEMY_SPELL);
        }
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_daakara_grievous_throw_za826::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};

// 483983 - Energy Storm: whoever casts a spell that costs something is struck by the nearest cyclone
class spell_daakara_energy_storm_za826 : public AuraScript
{
    PrepareAuraScript(spell_daakara_energy_storm_za826);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ZA_ZAP });
    }

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        SpellInfo const* spellInfo = eventInfo.GetSpellInfo();
        return spellInfo && (spellInfo->ManaCost > 0 || spellInfo->ManaCostPercentage > 0);
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo& /*eventInfo*/)
    {
        PreventDefaultAction();
        Unit* target = GetTarget();
        Unit* caster = target->FindNearestCreature(NPC_ZA_FEATHER_VORTEX, 60.0f);
        if (!caster)
            caster = GetCaster();
        if (caster && caster != target)
            caster->CastSpell(target, SPELL_ZA_ZAP, true);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_daakara_energy_storm_za826::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_daakara_energy_storm_za826::HandleProc, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};
}

void AddSC_boss_daakara_za826()
{
    using namespace ZulAmanCata;
    using namespace ZulAmanCata::Daakara;

    RegisterZulAmanCataCreatureAI(boss_daakara_za826);
    RegisterZulAmanCataCreatureAI(npc_daakara_lynx_za826);
    RegisterZulAmanCataCreatureAI(npc_daakara_vortex_za826);
    RegisterZulAmanCataCreatureAI(npc_daakara_fire_column_za826);
    RegisterSpellScript(spell_daakara_grievous_throw_za826);
    RegisterSpellScript(spell_daakara_energy_storm_za826);
}
