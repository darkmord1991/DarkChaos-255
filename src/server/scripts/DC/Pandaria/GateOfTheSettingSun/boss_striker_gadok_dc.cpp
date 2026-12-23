/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for
 * more details.
 *
 * You should have received a copy of the GNU Affero General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * Gate of the Setting Sun (map 962): Striker Ga'dok on the tower, his strikers and disruptors, the flak cannons.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/GateOfTheSettingSun/boss_striker_gadok.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_striker_gadok                 creature 56589
 *   npc_krikthik_striker               creature 59778
 *   npc_krikthik_disruptor             creature 59794
 *   npc_flak_cannon                    creature 60415
 *   at_intro_gadok                     area trigger 8395
 *
 * The fight: Impaling Strike on the tank; Prey Time carries a random player off for five seconds. At 70 and at 30 %
 * he flies two Strafing Runs across the tower, crosswise, and sets their lanes on fire. Strikers land on the tower,
 * disruptors circle around it and throw acid bombs.
 *
 * DC deltas vs LoA:
 *   * The player of Prey Time is put on his back by this script: the MoP spell (106934) would take every creature with
 *     seats in the neighbourhood. He leaves the back when the aura ends, before a run and when the fight ends.
 *   * The lanes are set on fire from the boss's own update while he flies (LoA: a script on every tick of 107343).
 *   * At most five disruptors and six strikers at a time (LoA defines these limits but never uses them).
 *   * A run that gets stuck ends after 25 seconds.
 *   * The flak cannon shoots without the MoP force cast: a click after Ga'dok's death brings five bombardiers down.
 */

#include "AreaTriggerScript.h"
#include "MotionMaster.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "gate_of_the_setting_sun_dc.h"
#include <cmath>
#include <list>

namespace GateOfTheSettingSun::Gadok
{
enum Texts
{
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    SAY_DEATH                       = 2,
    SAY_SLAY                        = 3
};

enum Spells
{
    SPELL_PREY_TIME                 = 106933,
    SPELL_IMPALING_STRIKE           = 107047,
    SPELL_STRAFING_RUN              = 107342,
    SPELL_BURNING_LANE              = 116298,

    // Krik'thik Disruptor
    SPELL_ACID_BOMB                 = 115110,
    SPELL_ACID_BOMB_POOL            = 115457,

    // Flak cannon
    SPELL_FIRE_FLAK                 = 116553
};

enum Points
{
    POINT_STRAFE                    = 1,
    POINT_PLATFORM,
    POINT_CIRCLE
};

// One Strafing Run: from outside to the edge of the tower, across it and out again
struct StrafeLane
{
    uint32 StalkerEntry;
    std::size_t Next;                           // the second run goes crosswise
    Position Outside;
    Position Begin;
    Position End;
    Position Leave;
};

StrafeLane const StrafeLanes[] =
{
    { NPC_STALKER_NORTH_SOUTH, 2, { 1258.0f, 2304.6f, 438.0f, 0.0f }, { 1238.0f, 2304.6f, 435.0f, 0.0f },
        { 1153.4f, 2304.6f, 435.0f, 0.0f }, { 1133.4f, 2304.6f, 438.0f, 0.0f } },
    { NPC_STALKER_NORTH_SOUTH, 3, { 1133.4f, 2304.6f, 438.0f, 0.0f }, { 1153.4f, 2304.6f, 435.0f, 0.0f },
        { 1238.0f, 2304.6f, 435.0f, 0.0f }, { 1258.0f, 2304.6f, 438.0f, 0.0f } },
    { NPC_STALKER_WEST_EAST, 0, { 1195.3f, 2366.9f, 438.0f, 0.0f }, { 1195.3f, 2348.9f, 435.0f, 0.0f },
        { 1195.4f, 2263.4f, 435.0f, 0.0f }, { 1195.4f, 2243.4f, 438.0f, 0.0f } },
    { NPC_STALKER_WEST_EAST, 1, { 1195.4f, 2243.4f, 438.0f, 0.0f }, { 1195.4f, 2263.4f, 435.0f, 0.0f },
        { 1195.3f, 2348.9f, 435.0f, 0.0f }, { 1195.3f, 2366.9f, 438.0f, 0.0f } }
};

Position const TowerCenter = { 1195.0f, 2304.0f, 438.0f, 0.0f };
float const TowerFloor = 430.95f;
float const TowerRadius = 80.0f;
float const CircleRadius = 100.0f;

float const FlySpeed = 24.5f;
float const StrafeSpeed = 14.0f;

uint32 const MaxDisruptors = 5;
uint32 const MaxStrikers = 6;

Position GetCirclePoint(float angle, float height)
{
    return { TowerCenter.GetPositionX() + CircleRadius * std::cos(angle),
        TowerCenter.GetPositionY() + CircleRadius * std::sin(angle), height, 0.0f };
}

// 56589 - Striker Ga'dok
struct boss_striker_gadok : public BossAI
{
    enum Events
    {
        EVENT_PREY_TIME             = 1,
        EVENT_PREY_TIME_END,
        EVENT_IMPALING_STRIKE,
        EVENT_SUMMONS,
        EVENT_STRAFE_NEXT,
        EVENT_STRAFE_BURN,
        EVENT_STRAFE_STUCK,
        EVENT_WIPE_CHECK
    };

    enum Groups
    {
        GROUP_COMBAT                = 1,
        GROUP_STRAFE
    };

    enum class Strafe : uint8
    {
        None,
        Wanted,                                 // his health has reached a mark
        ToBegin,
        Aim,
        Run,
        Leave,
        ToNextLane
    };

    boss_striker_gadok(Creature* creature) : BossAI(creature, DATA_GADOK) { }

    void Reset() override
    {
        _strafe = Strafe::None;
        _strafeMarks = 0;
        _secondRun = false;
        me->SetCanFly(true);
        me->SetDisableGravity(true);
        me->SetReactState(REACT_AGGRESSIVE);
        _Reset();
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_INTRO || _introDone)
            return;

        _introDone = true;
        DCPandaria::SayIfText(me, SAY_INTRO);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        ScheduleCombat();
        events.ScheduleEvent(EVENT_SUMMONS, 2s);
        events.ScheduleEvent(EVENT_WIPE_CHECK, 3s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        DropPrey();
        BossAI::EnterEvadeMode(why);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DropPrey();
        _JustDied();
        DCPandaria::SayIfText(me, SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    // The Strafing Runs at 70 and at 30 %. He does not die while he flies them.
    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*school*/) override
    {
        if (_strafe != Strafe::None)
        {
            if (damage >= me->GetHealth())
                damage = me->GetHealth() - 1;
            return;
        }

        if (_strafeMarks >= 2 || !me->IsInCombat() || !me->HealthBelowPctDamaged(_strafeMarks ? 30 : 70, damage))
            return;

        ++_strafeMarks;
        _strafe = Strafe::Wanted;
        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_PREY_TIME || !target->IsPlayer() || !target->IsAlive() || target->GetVehicle())
            return;

        Vehicle* vehicle = me->GetVehicleKit();
        if (!vehicle || !vehicle->HasEmptySeat(0))
            return;

        target->EnterVehicle(me, 0);
        events.RescheduleEvent(EVENT_PREY_TIME_END, 5s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_STRAFE)
            return;

        switch (_strafe)
        {
            case Strafe::ToBegin:
            case Strafe::Run:
            case Strafe::Leave:
            case Strafe::ToNextLane:
                events.RescheduleEvent(EVENT_STRAFE_NEXT, 100ms, GROUP_STRAFE);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_strafe == Strafe::Wanted)
            StartStrafing();

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_PREY_TIME:
                    if (Unit* target = SelectPrey())
                        DoCast(target, SPELL_PREY_TIME);
                    events.ScheduleEvent(EVENT_PREY_TIME, 14s, 20s, GROUP_COMBAT);
                    break;
                case EVENT_PREY_TIME_END:
                    DropPrey();
                    break;
                case EVENT_IMPALING_STRIKE:
                    DoCastVictim(SPELL_IMPALING_STRIKE);
                    events.ScheduleEvent(EVENT_IMPALING_STRIKE, 13s, 19s, GROUP_COMBAT);
                    break;
                case EVENT_SUMMONS:
                    CallSwarm(NPC_DISRUPTOR, 2, MaxDisruptors);
                    CallSwarm(NPC_STRIKER, 2, MaxStrikers);
                    events.ScheduleEvent(EVENT_SUMMONS, 20s, 28s);
                    break;
                case EVENT_STRAFE_NEXT:
                    ContinueStrafing();
                    break;
                case EVENT_STRAFE_BURN:
                    BurnLane();
                    if (_strafe == Strafe::Run)
                        events.ScheduleEvent(EVENT_STRAFE_BURN, 250ms, GROUP_STRAFE);
                    break;
                case EVENT_STRAFE_STUCK:
                    EndStrafing();
                    break;
                case EVENT_WIPE_CHECK:
                    if (DCPandariaGSS::IsWipe(me->GetMap(), TowerCenter, TowerRadius, TowerFloor - 5.0f))
                    {
                        EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                        return;
                    }
                    events.ScheduleEvent(EVENT_WIPE_CHECK, 3s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (_strafe == Strafe::None)
            DoMeleeAttackIfReady();
    }

private:
    void ScheduleCombat()
    {
        events.ScheduleEvent(EVENT_PREY_TIME, 9s, 15s, GROUP_COMBAT);
        events.ScheduleEvent(EVENT_IMPALING_STRIKE, 13s, 19s, GROUP_COMBAT);
    }

    // Not the tank, if there is anybody else.
    Unit* SelectPrey()
    {
        auto const isPrey = [this](Unit const* unit)
        {
            return unit->IsPlayer() && unit->IsAlive() && !unit->GetVehicle() && unit != me->GetVictim()
                && me->IsWithinDist2d(unit, 20.0f);
        };

        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, isPrey))
            return target;

        return SelectTarget(SelectTargetMethod::Random, 0, 20.0f, true);
    }

    void DropPrey()
    {
        events.CancelEvent(EVENT_PREY_TIME_END);

        Vehicle* vehicle = me->GetVehicleKit();
        Unit* prey = vehicle ? vehicle->GetPassenger(0) : nullptr;
        if (!prey)
            return;

        prey->RemoveAurasDueToSpell(SPELL_PREY_TIME);

        // Beside the shaft of the lift and on the tower, wherever he is at the moment.
        Position place = { me->GetPositionX(), me->GetPositionY(), TowerFloor, me->GetOrientation() };
        float const distance = me->GetExactDist2d(&TowerCenter);
        if (distance < 14.0f || distance > 38.0f)
            place = { 1201.9f, 2325.0f, TowerFloor, 4.71f };
        prey->ExitVehicle(&place);
    }

    void CallSwarm(uint32 entry, uint32 count, uint32 limit)
    {
        uint32 alive = 0;
        for (ObjectGuid const& guid : summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->GetEntry() == entry && summon->IsAlive())
                    ++alive;

        for (; count && alive < limit; --count, ++alive)
            me->SummonCreature(entry, GetCirclePoint(frand(0.0f, 2.0f * float(M_PI)), TowerCenter.GetPositionZ()),
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10 * IN_MILLISECONDS);
    }

    void StartStrafing()
    {
        DropPrey();
        events.CancelEventGroup(GROUP_COMBAT);
        me->InterruptNonMeleeSpells(true);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();

        _lane = urand(0, std::size(StrafeLanes) - 1);
        _secondRun = false;
        _strafe = Strafe::ToBegin;
        FlyTo(StrafeLanes[_lane].Begin, FlySpeed);
        CallSwarm(NPC_STRIKER, 2, MaxStrikers);
        events.ScheduleEvent(EVENT_STRAFE_STUCK, 25s, GROUP_STRAFE);
    }

    void ContinueStrafing()
    {
        StrafeLane const& lane = StrafeLanes[_lane];
        switch (_strafe)
        {
            case Strafe::ToBegin:
                _strafe = Strafe::Aim;
                me->SetFacingTo(me->GetAngle(&lane.End));
                events.ScheduleEvent(EVENT_STRAFE_NEXT, 2s, GROUP_STRAFE);
                break;
            case Strafe::Aim:
                _strafe = Strafe::Run;
                DoCastSelf(SPELL_STRAFING_RUN, true);
                FlyTo(lane.End, StrafeSpeed);
                events.ScheduleEvent(EVENT_STRAFE_BURN, 100ms, GROUP_STRAFE);
                break;
            case Strafe::Run:
                me->RemoveAurasDueToSpell(SPELL_STRAFING_RUN);
                if (_secondRun)
                {
                    EndStrafing();
                    break;
                }
                _strafe = Strafe::Leave;
                FlyTo(lane.Leave, FlySpeed);
                break;
            case Strafe::Leave:
                _secondRun = true;
                _lane = lane.Next;
                _strafe = Strafe::ToNextLane;
                FlyTo(StrafeLanes[_lane].Outside, FlySpeed);
                break;
            case Strafe::ToNextLane:
                _strafe = Strafe::ToBegin;
                FlyTo(lane.Begin, FlySpeed);
                break;
            default:
                break;
        }
    }

    void EndStrafing()
    {
        events.CancelEventGroup(GROUP_STRAFE);
        me->RemoveAurasDueToSpell(SPELL_STRAFING_RUN);
        _strafe = Strafe::None;
        me->SetReactState(REACT_AGGRESSIVE);
        ScheduleCombat();
    }

    void FlyTo(Position const& pos, float speed)
    {
        me->GetMotionMaster()->MovePoint(POINT_STRAFE, pos, FORCED_MOVEMENT_NONE, speed, false);
    }

    void BurnLane()
    {
        std::list<Creature*> stalkers;
        me->GetCreatureListWithEntryInGrid(stalkers, StrafeLanes[_lane].StalkerEntry, 12.0f);
        for (Creature* stalker : stalkers)
            if (!stalker->HasAura(SPELL_BURNING_LANE))
                stalker->CastSpell(stalker, SPELL_BURNING_LANE, true);
    }

    std::size_t _lane = 0;
    uint32 _strafeMarks = 0;
    Strafe _strafe = Strafe::None;
    bool _secondRun = false;
    bool _introDone = false;
};

// 59778 - a Krik'thik Striker flies in and fights on the tower.
struct npc_krikthik_striker : public ScriptedAI
{
    enum Events
    {
        EVENT_LAND                  = 1
    };

    npc_krikthik_striker(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCanFly(true);
        me->SetDisableGravity(true);

        // Between the shaft of the lift and the edge, on the side he comes from
        float const angle = TowerCenter.GetAngle(me) + frand(-0.4f, 0.4f);
        float const distance = frand(16.0f, 28.0f);
        Position const place = { TowerCenter.GetPositionX() + distance * std::cos(angle),
            TowerCenter.GetPositionY() + distance * std::sin(angle), TowerFloor + 0.5f, 0.0f };
        me->GetMotionMaster()->MovePoint(POINT_PLATFORM, place, FORCED_MOVEMENT_NONE, 16.0f, false);
        events.ScheduleEvent(EVENT_LAND, 7s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_PLATFORM)
            events.RescheduleEvent(EVENT_LAND, 100ms);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (events.ExecuteEvent() == EVENT_LAND)
        {
            me->SetCanFly(false);
            me->SetDisableGravity(false);
            me->SetReactState(REACT_AGGRESSIVE);
            DoZoneInCombat(nullptr, 80.0f);
            if (Player* player = me->SelectNearestPlayer(60.0f))
                AttackStart(player);
        }

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }
};

// 59794 - a Krik'thik Disruptor circles around the tower and throws acid bombs. Nobody can reach it.
struct npc_krikthik_disruptor : public ScriptedAI
{
    enum Events
    {
        EVENT_MOVE                  = 1,
        EVENT_ACID_BOMB
    };

    npc_krikthik_disruptor(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        _clockwise = roll_chance_i(50);
        _angle = TowerCenter.GetAngle(me);
        events.ScheduleEvent(EVENT_MOVE, 100ms);
        events.ScheduleEvent(EVENT_ACID_BOMB, 5s, 20s);
    }

    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() == NPC_ACID_BOMB)
            summon->CastSpell(summon, SPELL_ACID_BOMB_POOL, true);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_CIRCLE)
            events.RescheduleEvent(EVENT_MOVE, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_MOVE:
                    _angle = Position::NormalizeOrientation(_angle + (_clockwise ? -1.0f : 1.0f) * float(M_PI) / 8.0f);
                    me->GetMotionMaster()->MovePoint(POINT_CIRCLE, GetCirclePoint(_angle, _clockwise ? 435.0f : 440.0f),
                        FORCED_MOVEMENT_NONE, 14.0f, false);
                    // Once more in case the way is cut short.
                    events.ScheduleEvent(EVENT_MOVE, 10s);
                    break;
                case EVENT_ACID_BOMB:
                    if (_instance->GetBossState(DATA_GADOK) == IN_PROGRESS)
                        ThrowBomb();
                    events.ScheduleEvent(EVENT_ACID_BOMB, 5s, 20s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    void ThrowBomb()
    {
        std::vector<Player*> players;
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsAlive() && !player->IsGameMaster() && !player->GetVehicle()
                    && player->GetPositionZ() > TowerFloor - 5.0f && player->IsWithinDist2d(&TowerCenter, 50.0f))
                    players.push_back(player);

        if (!players.empty())
            DoCast(players[urand(0, uint32(players.size()) - 1)], SPELL_ACID_BOMB, true);
    }

    InstanceScript* _instance;
    float _angle = 0.0f;
    bool _clockwise = false;
};

// 60415 - a flak cannon on the tower. After Ga'dok's death a click shoots at the bombardiers over Ri'mok's stairs.
struct npc_flak_cannon : public ScriptedAI
{
    npc_flak_cannon(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }

    bool BeforeSpellClick(Unit* clicker) override
    {
        if (!clicker->IsPlayer() || !_instance->IsBossDone(DATA_GADOK))
            return false;

        for (uint32 i = 0; i < 5; ++i)
        {
            Creature* bombardier = ObjectAccessor::GetCreature(*me, _instance->GetGuidData(DATA_RANDOM_BOMBARDER));
            if (!bombardier
                || bombardier->GetMotionMaster()->GetCurrentMovementGeneratorType() == EFFECT_MOTION_TYPE)
                continue;

            DoCast(bombardier, SPELL_FIRE_FLAK, true);
            bombardier->GetMotionMaster()->Clear();
            bombardier->GetMotionMaster()->MoveFall();
            bombardier->DespawnOrUnsummon(2s);
        }

        // The script has done all of it.
        return false;
    }

private:
    InstanceScript* _instance;
};

// 8395 - on the platform of the lift, on top of the tower
class at_intro_gadok : public AreaTriggerScript
{
public:
    at_intro_gadok() : AreaTriggerScript("at_intro_gadok") { }

    bool OnTrigger(Player* player, AreaTrigger const* /*trigger*/) override
    {
        if (InstanceScript* instance = player->GetInstanceScript())
            instance->SetData(DATA_GADOK_INTRO, DONE);

        return false;
    }
};
}

void AddSC_boss_striker_gadok_dc()
{
    using namespace GateOfTheSettingSun;
    using namespace GateOfTheSettingSun::Gadok;
    RegisterGSSCreatureAI(boss_striker_gadok);
    RegisterGSSCreatureAI(npc_krikthik_striker);
    RegisterGSSCreatureAI(npc_krikthik_disruptor);
    RegisterGSSCreatureAI(npc_flak_cannon);
    new at_intro_gadok();
}
