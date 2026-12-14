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

// DarkChaos downport of Theralion and Valiona (The Bastion of Twilight), from CataTC 4.3.4.
// AC deltas vs the source:
//   * Twilight Realm: Cata phase id 290 -> phase mask 32 (see bastion_of_twilight.h). Both dragons live in 1 | 32.
//     Players enter it from Dazzling Destruction's impact (spell_theralion_dazzling_destruction applies 86202) and
//     from Deep Breath's Twilight Flames (86199 -> 86202, as on Cata). The Collapsing Twilight Portals (46301, spell
//     click 86291 / 86289) are not ported: the instance sends a player back after 30 s in the realm (and on any
//     encounter end), see LeaveTwilightRealm().
//   * Share Health (90345 / 90346, aura 300): applied with AddAura on the sibling instead of the nearby-entry cast.
//   * Targeting spells with Cata force casts / dummy filters (86380, 86495, 86607, 86673, 86832, 88518) -> the AI
//     picks the target (random player outside the realm) and casts the real spell: Dazzling Destruction 86386,
//     Fabulous Flames 86497, Engulfing Magic 86622 (cast by the target on itself), Blackout 86788, Devouring Flames
//     (Convective Flames 46588 summoned on the target, then the 86840 channel), Twilight Meteorite 86013.
//   * Engulfing Magic's proc (86622 -> 86631 for the damage / healing done) -> every 2 s an afflicted player hurts
//     the allies around them (86631) for 8 % of their own maximum health (no proc data on a player aura).
//   * Deep Breath: Valiona flies one of the three lanes; the Valiona dummies (46147, SQL spawns) under her path cast
//     Twilight Flames Trigger (86194) as she passes them (CataTC: Trigger Strafe auras 86138 / 92750 / 92751 + the
//     strafe spell scripts).
//   * Heroic Twilight Shift (93053 proc -> 93051 stacks, 93055 at 5) -> every 20 s the boss on the ground adds a
//     stack of 93051 to its victim; at 5 the victim releases Shifting Reality (93055) and the players within 14 yd
//     enter the realm. Twilight Sentries / Rifts (50008 / 50014), Twilight Zone (86210) and Twilight Fiends dropped.
//   * The "respond to sibling" lines come from the AI (CataTC: trigger-action spells 88815 / 88816).
//   * Anim kit 1009 (liftoff) has no 3.3.5 equivalent: dropped.

#include "Containers.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "bastion_of_twilight.h"
#include <algorithm>
#include <cmath>
#include <list>
#include <vector>

namespace BastionOfTwilight::TheralionAndValiona
{
enum Texts
{
    // Theralion and Valiona
    SAY_ARGUE_WITH_SIBLING_1            = 0,
    SAY_ARGUE_WITH_SIBLING_2            = 1,
    SAY_RESPOND_TO_SIBLING              = 5,
    SAY_SLAY                            = 6,
    SAY_DEATH                           = 7,

    // Theralion
    SAY_DAZZLING_DESTRUCTION            = 2,
    SAY_ANNOUNCE_DAZZLING_DESTRUCTION   = 3,
    SAY_ANNOUNCE_ENGULFING_MAGIC        = 4,

    // Valiona
    SAY_ANNOUNCE_BLACKOUT               = 2,
    SAY_ANNOUNCE_DEEP_BREATH            = 3,
    SAY_DEEP_BREATH                     = 4
};

enum Spells
{
    // Theralion
    SPELL_SHARE_HEALTH_1                = 90346,
    SPELL_TWILIGHT_BLAST                = 86369,
    SPELL_DAZZLING_DESTRUCTION          = 86386,
    SPELL_FABULOUS_FLAMES               = 86497,
    SPELL_ENGULFING_MAGIC               = 86622,
    SPELL_ENGULFING_MAGIC_TRIGGERED     = 86631,

    // Valiona
    SPELL_SHARE_HEALTH_2                = 90345,
    SPELL_BLACKOUT                      = 86788,
    SPELL_BLACKOUT_DAMAGE               = 86825,
    SPELL_DEVOURING_FLAMES              = 86840,
    SPELL_TWILIGHT_METEORITE            = 86013,
    SPELL_SPEED_BURST                   = 86077,

    // Valiona dummy (lane)
    SPELL_TWILIGHT_FLAMES_TRIGGER       = 86194,

    // Theralion and Valiona (heroic)
    SPELL_TWILIGHT_SHIFT_STACK          = 93051,
    SPELL_SHIFTING_REALITY              = 93055,

    // Twilight Realm
    SPELL_TWILIGHT_SHIFT                = 86202,

    // Unstable Twilight
    SPELL_UNSTABLE_TWILIGHT_DUMMY       = 86301,
    SPELL_UNSTABLE_TWILIGHT_DAMAGE      = 86305
};

enum Events
{
    // Theralion and Valiona
    EVENT_TALK_ARGUMENT_1 = 1,
    EVENT_TALK_ARGUMENT_2,
    EVENT_FLY_TO_DESTINATION,
    EVENT_LAND,
    EVENT_ATTACK_PLAYERS,
    EVENT_RESPOND_TO_SIBLING,
    EVENT_BERSERK,
    EVENT_TWILIGHT_SHIFT,

    // Theralion
    EVENT_TWILIGHT_BLAST,
    EVENT_DAZZLING_DESTRUCTION,
    EVENT_FABULOUS_FLAMES,
    EVENT_ENGULFING_MAGIC,
    EVENT_ENGULFING_MAGIC_TICK,

    // Valiona
    EVENT_BLACKOUT,
    EVENT_DEVOURING_FLAMES,
    EVENT_TWILIGHT_METEORITE,
    EVENT_DEEP_BREATH,
    EVENT_FACE_TO_DIRECTION,
    EVENT_FLY_TO_STARTING_POINT,
    EVENT_FLY_TO_OTHER_SIDE,
    EVENT_ANNOUNCE_DEEP_BREATH,
    EVENT_STRAFE_TICK,

    // Unstable Twilight
    EVENT_MOVE_RANDOM
};

enum Phases
{
    PHASE_INTRO     = 1,
    PHASE_GROUND    = 2,
    PHASE_AIR       = 3
};

enum MovementPoints
{
    POINT_TAKEOFF_DESTINATION   = 1,
    POINT_LAND                  = 2,
    POINT_DEEP_BREATH_1         = 3,
    POINT_DEEP_BREATH_2         = 4,
    POINT_DEEP_BREATH_3         = 5,
    POINT_PREPARE_LAND          = 6
};

enum LocalActions
{
    ACTION_RESPOND_TO_SIBLING = 30
};

enum DeepBreathSides
{
    SIDE_VALIONA    = 0,
    SIDE_THERALION  = 1
};

Position const TheralionLandingPos = { -740.804f, -683.642f, 831.8898f };

Position const DeepBreathStartingPositions[] =
{
    { -740.6770f, -592.3280f, 859.4559f }, // Valiona's side
    { -740.4340f, -777.5490f, 858.8010f }  // Theralion's side
};

Position const ValionaLandingPositions[] =
{
    { -740.606f, -613.623f, 836.695f }, // Valiona's side
    { -741.128f, -755.234f, 836.695f }  // Theralion's side
};

// Each lane: Valiona's side first, Theralion's side second.
struct DeepBreathLane
{
    Position ValionaSide;
    Position TheralionSide;
};

DeepBreathLane const DeepBreathLanes[] =
{
    { { -725.3699f, -600.2069f, 850.8419f }, { -724.2999f, -769.8679f, 850.0469f } }, // entrance lane
    { { -759.2269f, -603.4240f, 851.0349f }, { -757.4149f, -767.2210f, 849.9219f } }, // exit lane
    { { -740.9379f, -601.6790f, 851.0319f }, { -740.4810f, -770.5540f, 851.1469f } }  // centre lane
};

float const LaneHalfWidth = 7.0f;          // Valiona dummies within this x distance of the lane burn
float const StrafeIgniteDistance = 6.0f;   // ... once Valiona is this close to them along the lane
float const EncounterRange = 150.0f;
float const ShiftingRealityRadius = 14.0f;
uint8 const DazzlingDestructionCasts = 3;
uint8 const DeepBreaths = 3;
uint8 const TwilightShiftStacks = 5;
uint32 const EngulfingMagicPct = 8;

// A random player in range that is not in the Twilight Realm (and, optionally, not the given unit).
Unit* SelectNormalRealmTarget(Creature* me, Unit const* exclude = nullptr)
{
    std::vector<Unit*> targets;
    for (auto const& ref : me->GetMap()->GetPlayers())
    {
        Player* player = ref.GetSource();
        if (!player || !player->IsAlive() || player->IsGameMaster() || player == exclude)
            continue;
        if (IsInTwilightRealm(player) || !me->IsWithinDistInMap(player, EncounterRange))
            continue;
        targets.push_back(player);
    }

    if (targets.empty())
        return nullptr;

    return Acore::Containers::SelectRandomContainerElement(targets);
}

struct boss_theralion_and_valiona_base : public BossAI
{
    boss_theralion_and_valiona_base(Creature* creature, uint32 siblingData, uint32 shareHealthSpell) :
        BossAI(creature, DATA_THERALION_AND_VALIONA), _siblingData(siblingData), _shareHealthSpell(shareHealthSpell) { }

    Creature* GetSibling() const
    {
        return instance->GetCreature(_siblingData);
    }

    void Reset() override
    {
        _Reset();
        events.SetPhase(PHASE_INTRO);
        me->SetDisableGravity(false);
        me->SetCanFly(false);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_BERSERK, 10min);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_TWILIGHT_SHIFT, 20s);

        if (Creature* sibling = GetSibling())
        {
            if (sibling->IsAlive())
            {
                me->AddAura(_shareHealthSpell, sibling);
                if (!sibling->IsInCombat() && sibling->IsAIEnabled)
                    sibling->AI()->AttackStart(who);
            }
        }
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->SetDisableGravity(false);
        me->SetCanFly(false);

        if (Creature* sibling = GetSibling())
            if (sibling->IsAlive())
                sibling->KillSelf();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        _EnterEvadeMode(why);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        summons.DespawnAll();
        LeaveTwilightRealm(me->GetMap());

        if (Creature* sibling = GetSibling())
            if (sibling->IsAlive() && sibling->IsInCombat() && sibling->IsAIEnabled)
                sibling->AI()->EnterEvadeMode(why);

        me->DespawnOnEvade(30s);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_START_ARGUMENT_INTRO:
                events.ScheduleEvent(EVENT_TALK_ARGUMENT_1, IntroDelay());
                break;
            case ACTION_RESPOND_TO_SIBLING:
                events.RescheduleEvent(EVENT_RESPOND_TO_SIBLING, 1s);
                break;
            case ACTION_LIFTOFF:
                me->AttackStop();
                me->SetReactState(REACT_PASSIVE);
                me->SetDisableGravity(true);
                me->SetCanFly(true);
                events.SetPhase(PHASE_AIR);
                OnLiftoff();
                events.ScheduleEvent(EVENT_FLY_TO_DESTINATION, 1s);
                break;
            default:
                break;
        }
    }

    void Land(Position const& pos)
    {
        events.SetPhase(PHASE_GROUND);
        me->GetMotionMaster()->MoveLand(POINT_LAND, pos, me->GetSpeed(MOVE_RUN) * 2.67f);
        if (Creature* sibling = GetSibling())
            if (sibling->IsAlive() && sibling->IsAIEnabled)
                sibling->AI()->DoAction(ACTION_LIFTOFF);
    }

    void OnLanded()
    {
        me->SetDisableGravity(false);
        me->SetCanFly(false);
        events.ScheduleEvent(EVENT_ATTACK_PLAYERS, 2s);
    }

    void RespondFromSibling()
    {
        if (Creature* sibling = GetSibling())
            if (sibling->IsAlive() && sibling->IsAIEnabled)
                sibling->AI()->DoAction(ACTION_RESPOND_TO_SIBLING);
    }

    // Heroic: a stack of Twilight Shift on the victim; at five it shifts the victim and its neighbours.
    void DoTwilightShift()
    {
        Unit* victim = me->GetVictim();
        if (!victim || !events.IsInPhase(PHASE_GROUND))
            return;

        me->AddAura(SPELL_TWILIGHT_SHIFT_STACK, victim);
        Aura* stack = victim->GetAura(SPELL_TWILIGHT_SHIFT_STACK, me->GetGUID());
        if (!stack || stack->GetStackAmount() < TwilightShiftStacks)
            return;

        victim->RemoveAurasDueToSpell(SPELL_TWILIGHT_SHIFT_STACK);
        victim->CastSpell(victim, SPELL_SHIFTING_REALITY, true, nullptr, nullptr, me->GetGUID());

        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (player && player->IsAlive() && !IsInTwilightRealm(player)
                && player->IsWithinDist(victim, ShiftingRealityRadius))
                me->AddAura(SPELL_TWILIGHT_SHIFT, player);
        }
    }

    // Common events; returns false for the ones the derived class handles.
    bool ExecuteCommonEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_TALK_ARGUMENT_1:
                Talk(SAY_ARGUE_WITH_SIBLING_1);
                events.ScheduleEvent(EVENT_TALK_ARGUMENT_2, 11s);
                return true;
            case EVENT_TALK_ARGUMENT_2:
                Talk(SAY_ARGUE_WITH_SIBLING_2);
                return true;
            case EVENT_RESPOND_TO_SIBLING:
                Talk(SAY_RESPOND_TO_SIBLING);
                return true;
            case EVENT_ATTACK_PLAYERS:
                me->SetReactState(REACT_AGGRESSIVE);
                OnAttackPlayers();
                return true;
            case EVENT_TWILIGHT_SHIFT:
                DoTwilightShift();
                events.Repeat(20s);
                return true;
            case EVENT_BERSERK:
                DoCastSelf(SPELL_BERSERK, true);
                return true;
            default:
                return false;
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
            if (!ExecuteCommonEvent(eventId))
                ExecuteSiblingEvent(eventId);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (events.IsInPhase(PHASE_GROUND))
            DoMeleeAttackIfReady();
    }

    virtual Milliseconds IntroDelay() const = 0;
    virtual void OnLiftoff() = 0;
    virtual void OnAttackPlayers() = 0;
    virtual void ExecuteSiblingEvent(uint32 eventId) = 0;

private:
    uint32 _siblingData;
    uint32 _shareHealthSpell;
};

struct boss_theralion : public boss_theralion_and_valiona_base
{
    boss_theralion(Creature* creature) : boss_theralion_and_valiona_base(creature, DATA_VALIONA, SPELL_SHARE_HEALTH_1),
        _dazzlingDestructionCount(0) { }

    Milliseconds IntroDelay() const override { return 8800ms; }

    // Theralion opens in the air.
    void JustEngagedWith(Unit* who) override
    {
        boss_theralion_and_valiona_base::JustEngagedWith(who);
        DoAction(ACTION_LIFTOFF);
    }

    void OnLiftoff() override
    {
        _dazzlingDestructionCount = 0;
        events.CancelEvent(EVENT_FABULOUS_FLAMES);
        events.CancelEvent(EVENT_ENGULFING_MAGIC);
        events.CancelEvent(EVENT_ENGULFING_MAGIC_TICK);
        events.ScheduleEvent(EVENT_DAZZLING_DESTRUCTION, 1min + 22s);
    }

    void OnAttackPlayers() override
    {
        events.ScheduleEvent(EVENT_FABULOUS_FLAMES, 3600ms);
        events.ScheduleEvent(EVENT_ENGULFING_MAGIC, 12s);
        events.ScheduleEvent(EVENT_ENGULFING_MAGIC_TICK, 2s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE && type != EFFECT_MOTION_TYPE)
            return;

        switch (id)
        {
            case POINT_TAKEOFF_DESTINATION:
                events.ScheduleEvent(EVENT_TWILIGHT_BLAST, 400ms);
                break;
            case POINT_LAND:
                OnLanded();
                break;
            default:
                break;
        }
    }

    void ExecuteSiblingEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FLY_TO_DESTINATION:
                if (Creature* stalker = me->FindNearestCreature(NPC_THERALION_FLIGHT_TARGET_STALKER, 100.0f, true))
                    me->GetMotionMaster()->MovePoint(POINT_TAKEOFF_DESTINATION, stalker->GetPosition(),
                        FORCED_MOVEMENT_NONE, 0.0f, false);
                else
                    me->GetMotionMaster()->MovePoint(POINT_TAKEOFF_DESTINATION, me->GetPositionX(),
                        me->GetPositionY(), me->GetPositionZ() + 25.0f, FORCED_MOVEMENT_NONE, 0.0f, 0.0f, false);
                break;
            case EVENT_TWILIGHT_BLAST:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, EncounterRange, true))
                    DoCast(target, SPELL_TWILIGHT_BLAST);
                events.Repeat(2400ms);
                break;
            case EVENT_DAZZLING_DESTRUCTION:
                if (_dazzlingDestructionCount == 0)
                {
                    Talk(SAY_DAZZLING_DESTRUCTION);
                    Talk(SAY_ANNOUNCE_DAZZLING_DESTRUCTION);
                    events.CancelEvent(EVENT_TWILIGHT_BLAST);
                    RespondFromSibling();
                }

                if (Unit* target = SelectNormalRealmTarget(me))
                    DoCast(target, SPELL_DAZZLING_DESTRUCTION, true);

                if (++_dazzlingDestructionCount < DazzlingDestructionCasts)
                    events.Repeat(4700ms);
                else
                    events.ScheduleEvent(EVENT_LAND, 4s);
                break;
            case EVENT_LAND:
                Land(TheralionLandingPos);
                break;
            case EVENT_FABULOUS_FLAMES:
                if (Unit* target = SelectNormalRealmTarget(me))
                    DoCast(target, SPELL_FABULOUS_FLAMES, true);
                events.Repeat(15700ms);
                break;
            case EVENT_ENGULFING_MAGIC:
            {
                Talk(SAY_ANNOUNCE_ENGULFING_MAGIC);
                std::vector<Player*> candidates;
                for (auto const& ref : me->GetMap()->GetPlayers())
                {
                    Player* player = ref.GetSource();
                    if (!player || !player->IsAlive() || player->IsGameMaster() || IsInTwilightRealm(player))
                        continue;
                    if (player->getClass() == CLASS_HUNTER || player->getClass() == CLASS_WARRIOR
                        || player->getClass() == CLASS_DEATH_KNIGHT || player == me->GetVictim())
                        continue;
                    candidates.push_back(player);
                }

                Acore::Containers::RandomResize(candidates, Is25ManRaid() ? 3 : 1);
                for (Player* player : candidates)
                    player->CastSpell(player, SPELL_ENGULFING_MAGIC, true, nullptr, nullptr, me->GetGUID());
                events.Repeat(40s);
                break;
            }
            case EVENT_ENGULFING_MAGIC_TICK:
            {
                uint32 engulfingMagic = sSpellMgr->GetSpellIdForDifficulty(SPELL_ENGULFING_MAGIC, me);
                for (auto const& ref : me->GetMap()->GetPlayers())
                {
                    Player* player = ref.GetSource();
                    if (!player || !player->IsAlive() || !player->HasAura(engulfingMagic))
                        continue;

                    int32 damage = int32(CalculatePct(player->GetMaxHealth(), EngulfingMagicPct));
                    player->CastCustomSpell(SPELL_ENGULFING_MAGIC_TRIGGERED, SPELLVALUE_BASE_POINT0, damage, player,
                        true, nullptr, nullptr, me->GetGUID());
                }
                events.Repeat(2s);
                break;
            }
            default:
                break;
        }
    }

private:
    uint8 _dazzlingDestructionCount;
};

struct boss_valiona : public boss_theralion_and_valiona_base
{
    boss_valiona(Creature* creature) : boss_theralion_and_valiona_base(creature, DATA_THERALION, SPELL_SHARE_HEALTH_2),
        _deepBreathCount(0), _currentRoomSide(SIDE_VALIONA), _lane(0) { }

    Milliseconds IntroDelay() const override { return 4s; }

    // Valiona opens on the ground.
    void JustEngagedWith(Unit* who) override
    {
        boss_theralion_and_valiona_base::JustEngagedWith(who);
        events.SetPhase(PHASE_GROUND);
        OnAttackPlayers();
    }

    void OnLiftoff() override
    {
        _deepBreathCount = 0;
        events.CancelEvent(EVENT_BLACKOUT);
        events.CancelEvent(EVENT_DEVOURING_FLAMES);
        events.ScheduleEvent(EVENT_DEEP_BREATH, 1min + 25s);
    }

    void OnAttackPlayers() override
    {
        events.ScheduleEvent(EVENT_BLACKOUT, 10500ms);
        events.ScheduleEvent(EVENT_DEVOURING_FLAMES, 25s);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() != NPC_CONVECTIVE_FLAMES)
            return;

        summon->SetPhaseMask(PHASEMASK_NORMAL, true);
        me->SetFacingToObject(summon);
        DoCast(summon, SPELL_DEVOURING_FLAMES);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE && type != EFFECT_MOTION_TYPE)
            return;

        switch (id)
        {
            case POINT_TAKEOFF_DESTINATION:
                events.ScheduleEvent(EVENT_TWILIGHT_METEORITE, 2s);
                break;
            case POINT_LAND:
                OnLanded();
                break;
            case POINT_DEEP_BREATH_1:
                events.ScheduleEvent(EVENT_FACE_TO_DIRECTION, 1s);
                break;
            case POINT_DEEP_BREATH_2:
                events.ScheduleEvent(EVENT_FLY_TO_OTHER_SIDE, 3800ms);
                break;
            case POINT_DEEP_BREATH_3:
                me->RemoveAurasDueToSpell(SPELL_SPEED_BURST);
                events.CancelEvent(EVENT_STRAFE_TICK);
                _strafeDummies.clear();
                events.ScheduleEvent(EVENT_DEEP_BREATH, 1s);
                break;
            case POINT_PREPARE_LAND:
                events.ScheduleEvent(EVENT_LAND, 1s);
                break;
            default:
                break;
        }
    }

    Position const& LaneStart() const
    {
        return _currentRoomSide == SIDE_THERALION ? DeepBreathLanes[_lane].TheralionSide
            : DeepBreathLanes[_lane].ValionaSide;
    }

    Position const& LaneEnd() const
    {
        return _currentRoomSide == SIDE_THERALION ? DeepBreathLanes[_lane].ValionaSide
            : DeepBreathLanes[_lane].TheralionSide;
    }

    void CollectLaneDummies()
    {
        _strafeDummies.clear();
        float laneX = (DeepBreathLanes[_lane].ValionaSide.GetPositionX()
            + DeepBreathLanes[_lane].TheralionSide.GetPositionX()) / 2.0f;

        std::list<Creature*> dummies;
        me->GetCreatureListWithEntryInGrid(dummies, NPC_VALIONA_DUMMY, EncounterRange);
        for (Creature* dummy : dummies)
            if (dummy->IsAlive() && std::fabs(dummy->GetPositionX() - laneX) <= LaneHalfWidth)
                _strafeDummies.push_back(dummy->GetGUID());
    }

    void IgnitePassedDummies()
    {
        for (auto itr = _strafeDummies.begin(); itr != _strafeDummies.end();)
        {
            Creature* dummy = ObjectAccessor::GetCreature(*me, *itr);
            if (!dummy)
            {
                itr = _strafeDummies.erase(itr);
                continue;
            }

            if (std::fabs(dummy->GetPositionY() - me->GetPositionY()) <= StrafeIgniteDistance)
            {
                dummy->CastSpell(dummy, SPELL_TWILIGHT_FLAMES_TRIGGER, true, nullptr, nullptr, me->GetGUID());
                itr = _strafeDummies.erase(itr);
                continue;
            }
            ++itr;
        }
    }

    void ExecuteSiblingEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BLACKOUT:
                if (Unit* target = SelectNormalRealmTarget(me))
                {
                    DoCast(target, SPELL_BLACKOUT, true);
                    Talk(SAY_ANNOUNCE_BLACKOUT);
                }
                events.Repeat(46s);
                break;
            case EVENT_DEVOURING_FLAMES:
                if (Unit* target = SelectNormalRealmTarget(me))
                    me->SummonCreature(NPC_CONVECTIVE_FLAMES, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 9000);
                events.Repeat(41s);
                break;
            case EVENT_FLY_TO_DESTINATION:
                me->GetMotionMaster()->MoveTakeoff(POINT_TAKEOFF_DESTINATION, me->GetPositionX(), me->GetPositionY(),
                    me->GetPositionZ() + 25.0f);
                break;
            case EVENT_TWILIGHT_METEORITE:
            {
                Creature* theralion = GetSibling();
                if (Unit* target = SelectNormalRealmTarget(me, theralion ? theralion->GetVictim() : nullptr))
                    DoCast(target, SPELL_TWILIGHT_METEORITE);
                events.Repeat(1200ms);
                break;
            }
            case EVENT_DEEP_BREATH:
                if (_deepBreathCount == 0)
                {
                    events.CancelEvent(EVENT_TWILIGHT_METEORITE);
                    me->CastStop();
                    if (me->GetDistance(DeepBreathStartingPositions[SIDE_THERALION])
                        <= me->GetDistance(DeepBreathStartingPositions[SIDE_VALIONA]))
                        _currentRoomSide = SIDE_THERALION;
                    else
                        _currentRoomSide = SIDE_VALIONA;
                }

                if (_deepBreathCount < DeepBreaths)
                {
                    me->GetMotionMaster()->MovePoint(POINT_DEEP_BREATH_1, DeepBreathStartingPositions[_currentRoomSide],
                        FORCED_MOVEMENT_NONE, 0.0f, false);
                    ++_deepBreathCount;
                }
                else
                    me->GetMotionMaster()->MovePoint(POINT_PREPARE_LAND, DeepBreathStartingPositions[_currentRoomSide],
                        FORCED_MOVEMENT_NONE, 0.0f, false);
                break;
            case EVENT_FACE_TO_DIRECTION:
                _lane = urand(0, 2);
                me->SetFacingTo(me->GetAngle(&LaneStart()));
                events.ScheduleEvent(EVENT_ANNOUNCE_DEEP_BREATH, 200ms);
                events.ScheduleEvent(EVENT_FLY_TO_STARTING_POINT, 1700ms);
                break;
            case EVENT_ANNOUNCE_DEEP_BREATH:
                Talk(SAY_ANNOUNCE_DEEP_BREATH);
                if (_deepBreathCount == 1)
                {
                    Talk(SAY_DEEP_BREATH);
                    RespondFromSibling();
                }
                break;
            case EVENT_FLY_TO_STARTING_POINT:
                me->GetMotionMaster()->MovePoint(POINT_DEEP_BREATH_2, LaneStart(), FORCED_MOVEMENT_NONE, 0.0f, false);
                break;
            case EVENT_FLY_TO_OTHER_SIDE:
                DoCastSelf(SPELL_SPEED_BURST, true);
                CollectLaneDummies();
                events.ScheduleEvent(EVENT_STRAFE_TICK, 250ms);
                me->GetMotionMaster()->MovePoint(POINT_DEEP_BREATH_3, LaneEnd(), FORCED_MOVEMENT_NONE, 0.0f, false);
                _currentRoomSide = _currentRoomSide == SIDE_THERALION ? SIDE_VALIONA : SIDE_THERALION;
                break;
            case EVENT_STRAFE_TICK:
                IgnitePassedDummies();
                if (!_strafeDummies.empty())
                    events.Repeat(250ms);
                break;
            case EVENT_LAND:
                Land(ValionaLandingPositions[_currentRoomSide]);
                break;
            default:
                break;
        }
    }

private:
    uint8 _deepBreathCount;
    uint8 _currentRoomSide;
    uint8 _lane;
    std::vector<ObjectGuid> _strafeDummies;
};

// Lives in the Twilight Realm (phase mask 32) and explodes on the first player who comes close.
struct npc_theralion_and_valiona_unstable_twilight : public ScriptedAI
{
    npc_theralion_and_valiona_unstable_twilight(Creature* creature) : ScriptedAI(creature), _exploded(false) { }

    void Reset() override
    {
        _exploded = false;
        _events.Reset();
        me->SetReactState(REACT_PASSIVE);
        _events.ScheduleEvent(EVENT_MOVE_RANDOM, 1ms, 1s);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void SpellHitTarget(Unit* /*target*/, SpellInfo const* spell) override
    {
        if (_exploded || spell->Id != SPELL_UNSTABLE_TWILIGHT_DUMMY)
            return;

        _exploded = true;
        _events.Reset();
        me->RemoveAllAuras();
        DoCastAOE(SPELL_UNSTABLE_TWILIGHT_DAMAGE, true);
        me->DespawnOrUnsummon(2500ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId != EVENT_MOVE_RANDOM)
                continue;

            Position home = me->GetHomePosition();
            float angle = frand(0.0f, float(2 * M_PI));
            me->GetMotionMaster()->MovePoint(0, home.GetPositionX() + std::cos(angle) * 5.0f,
                home.GetPositionY() + std::sin(angle) * 5.0f, home.GetPositionZ());
            _events.Repeat(1s);
        }
    }

private:
    EventMap _events;
    bool _exploded;
};

// 86406 - Dazzling Destruction (impact): misses the players already in the realm, shifts the ones it hits.
class spell_theralion_dazzling_destruction : public SpellScript
{
    PrepareSpellScript(spell_theralion_dazzling_destruction);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* object)
        {
            Unit* unit = object->ToUnit();
            return !unit || IsInTwilightRealm(unit);
        });
    }

    void HandleDamage(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (caster && target && target->IsPlayer() && !IsInTwilightRealm(target))
            caster->AddAura(SPELL_TWILIGHT_SHIFT, target);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_theralion_dazzling_destruction::FilterTargets,
            EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_theralion_dazzling_destruction::HandleDamage, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 86788 - Blackout: removed by a dispel or run out -> the target releases 86825 on the players around it.
class spell_valiona_blackout : public AuraScript
{
    PrepareAuraScript(spell_valiona_blackout);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_BLACKOUT_DAMAGE });
    }

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        AuraRemoveMode removeMode = GetTargetApplication()->GetRemoveMode();
        if (removeMode != AURA_REMOVE_BY_ENEMY_SPELL && removeMode != AURA_REMOVE_BY_EXPIRE)
            return;

        if (Unit* target = GetTarget())
            target->CastSpell(target, SPELL_BLACKOUT_DAMAGE, true, nullptr, nullptr, GetCasterGUID());
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_valiona_blackout::AfterRemove, EFFECT_0,
            SPELL_AURA_SCHOOL_HEAL_ABSORB, AURA_EFFECT_HANDLE_REAL);
    }
};

// 86825 - Blackout (damage): split between the players hit.
class spell_valiona_blackout_damage : public SpellScript
{
    PrepareSpellScript(spell_valiona_blackout_damage);

    void CountTargets(std::list<WorldObject*>& targets)
    {
        _targetCount = uint32(targets.size());
    }

    void SplitDamage()
    {
        if (_targetCount > 1)
            SetHitDamage(GetHitDamage() / int32(_targetCount));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_valiona_blackout_damage::CountTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ALLY);
        OnHit += SpellHitFn(spell_valiona_blackout_damage::SplitDamage);
    }

    uint32 _targetCount = 0;
};

// 86014 - Twilight Meteorite: split between the players hit.
class spell_valiona_twilight_meteorite : public SpellScript
{
    PrepareSpellScript(spell_valiona_twilight_meteorite);

    void CountTargets(std::list<WorldObject*>& targets)
    {
        _targetCount = uint32(targets.size());
    }

    void SplitDamage()
    {
        if (_targetCount > 1)
            SetHitDamage(GetHitDamage() / int32(_targetCount));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_valiona_twilight_meteorite::CountTargets,
            EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        OnHit += SpellHitFn(spell_valiona_twilight_meteorite::SplitDamage);
    }

    uint32 _targetCount = 0;
};

// 86844 - Devouring Flames: the further from Valiona, the less damage (1 % per yard).
class spell_valiona_devouring_flames : public SpellScript
{
    PrepareSpellScript(spell_valiona_devouring_flames);

    void ChangeDamage()
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target)
            return;

        float distance = std::min(target->GetDistance(caster), 100.0f);
        int32 damage = GetHitDamage();
        SetHitDamage(damage - int32(CalculatePct(float(damage), distance)));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_valiona_devouring_flames::ChangeDamage);
    }
};
}

void AddSC_boss_theralion_and_valiona()
{
    using namespace BastionOfTwilight;
    using namespace BastionOfTwilight::TheralionAndValiona;
    RegisterBastionOfTwilightCreatureAI(boss_theralion);
    RegisterBastionOfTwilightCreatureAI(boss_valiona);
    RegisterBastionOfTwilightCreatureAI(npc_theralion_and_valiona_unstable_twilight);
    RegisterSpellScript(spell_theralion_dazzling_destruction);
    RegisterSpellScript(spell_valiona_blackout);
    RegisterSpellScript(spell_valiona_blackout_damage);
    RegisterSpellScript(spell_valiona_twilight_meteorite);
    RegisterSpellScript(spell_valiona_devouring_flames);
}
