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
 * Gate of the Setting Sun (map 962): Raigonn, his Weak Spot, the swarm in the courtyard and the pandaren artillery.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/GateOfTheSettingSun/boss_raigonn.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_raigonn                       creature 56877
 *   npc_raigonn_weak_spot              creature 56895 (rides on Raigonn, has seats for two players)
 *   npc_krikthik_protectorat           creature 56929
 *   npc_krikthik_engulfer              creature 56912
 *   npc_krikthik_swarm_bringer         creature 56930
 *   npc_engulfing_winds                creature 56928
 *   vehicle_artillery                  creature 59819
 *   spell_raigonn_battering_headbutt   111671
 *   spell_raigonn_stomp                111728
 *
 * The fight: Raigonn runs against the gate again and again, first against the outer one, and after Ri'mok's death
 * against the inner one. His Impervious Carapace takes 99 % of all damage. The artillery shoots players onto his back,
 * where they can break the Weak Spot; every blow against the gate throws them off. Without the shell he fights on
 * foot: he fixates a player for 15 seconds and stomps, and every Stomp makes him stronger.
 *
 * DC deltas vs LoA:
 *   * Nobody has to ride: while no player is on his back the pandaren gunners shoot at the Weak Spot themselves, at
 *     once in a group of playerbots, else after half a minute. Ranged attacks from the ground reach it as in LoA.
 *   * Before Ri'mok's death he cannot be attacked at all (LoA: every blow is set to zero).
 *   * The blow against the gate stuns with an aura on the players near him; the MoP spell stuns the whole map. The
 *     charge itself is a scripted move, 118685 is not cast.
 *   * The swarm bringers come back by their own timer (LoA starts the timer of the engulfers instead).
 *   * Fixate uses the fixed target of the threat list. Texts and combat work with the normal boss frame.
 */

#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "ThreatManager.h"
#include "Vehicle.h"
#include "../pandaria_script_helpers.h"
#include "gate_of_the_setting_sun_dc.h"
#include <list>

namespace GateOfTheSettingSun::Raigonn
{
enum Texts
{
    EMOTE_WEAK_SPOT                 = 0,
    EMOTE_SWARM_BRINGER             = 1,
    EMOTE_ENGULFERS                 = 2,
    EMOTE_PROTECTORATE              = 3
};

enum Spells
{
    // Raigonn
    SPELL_IMPERVIOUS_CARAPACE       = 107118,
    SPELL_BROKEN_CARAPACE_DAMAGE    = 107146,       // takes the shell away: +300 % damage taken
    SPELL_BROKEN_CARAPACE           = 111742,
    SPELL_BATTERING_HEADBUTT        = 111671,
    SPELL_HEADBUTT_STUN             = 130772,
    SPELL_FIXATE                    = 111723,
    SPELL_STOMP                     = 111728,

    // The swarm
    SPELL_HIVE_MIND                 = 107314,
    SPELL_ENGULFING_WINDS           = 107274,
    SPELL_ENGULFING_WINDS_PERIODIC  = 107278,
    SPELL_SCREECHING_SWARM          = 111600
};

enum StompVictims
{
    // The defenders in the courtyard
    NPC_COURTYARD_DEFENDER_1        = 58824,
    NPC_COURTYARD_DEFENDER_2        = 58844,
    NPC_COURTYARD_DEFENDER_3        = 59820
};

Position const CourtyardCenter = { 958.0f, 2300.0f, 296.2f, 0.0f };
Position const InsidePos = { 958.0f, 2270.0f, 296.3f, 1.57f };
float const CourtyardRadius = 140.0f;

// Where he hits the gate and where he starts from: the outer gate, and the inner one after Ri'mok's death
Position const OuterGatePos = { 958.30f, 2386.92f, 297.43f, 4.71f };
Position const OuterStartPos = { 958.30f, 2458.59f, 300.29f, 4.71f };
Position const InnerGatePos = { 958.30f, 2241.68f, 296.10f, 4.71f };
Position const InnerStartPos = { 958.30f, 2330.15f, 296.18f, 4.71f };

float const ChargeSpeed = 37.0f;
float const BackSpeed = 5.0f;

// The swarm comes through the broken gate.
float const SwarmY = 2374.85f;
float const SwarmZ = 296.67f;

// 56877 - Raigonn
struct boss_raigonn : public BossAI
{
    // Runs in and out of combat, as long as the shell is whole
    enum GateEvents
    {
        EVENT_BOARD_WEAK_SPOT       = 1,
        EVENT_CHARGE,
        EVENT_IMPACT,
        EVENT_MOVE_BACK
    };

    enum Events
    {
        EVENT_PROTECTORATE          = 1,
        EVENT_ENGULFERS,
        EVENT_SWARM_BRINGER,
        EVENT_ARTILLERY_SHOT,
        EVENT_FIXATE,
        EVENT_FIXATE_END,
        EVENT_STOMP,
        EVENT_WIPE_CHECK
    };

    enum class Shell : uint8
    {
        Whole,
        Broken,                                 // the Weak Spot is dead, he has not noticed yet
        Gone
    };

    boss_raigonn(Creature* creature) : BossAI(creature, DATA_RAIGONN) { }

    void Reset() override
    {
        _shell = Shell::Whole;
        _shotsWaited = 0;
        _gateEvents.Reset();
        me->GetThreatMgr().ClearFixate();
        me->RemoveAurasDueToSpell(SPELL_BROKEN_CARAPACE_DAMAGE);
        me->RemoveAurasDueToSpell(SPELL_BROKEN_CARAPACE);
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(!instance->IsBossDone(DATA_RIMOK));
        DoCastSelf(SPELL_IMPERVIOUS_CARAPACE, true);
        instance->SetData(DATA_ARTILLERY, NOT_STARTED);
        _Reset();

        // After a wipe he walks home first, see JustReachedHome.
        if (!me->IsInEvadeMode())
            StartRamming();
    }

    void JustReachedHome() override
    {
        BossAI::JustReachedHome();
        StartRamming();
    }

    void AttackStart(Unit* who) override
    {
        if (_shell == Shell::Gone)
            BossAI::AttackStart(who);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_GATE_BROKEN)
            me->SetImmuneToAll(false);
        else if (action == ACTION_WEAK_SPOT_DEAD && _shell == Shell::Whole)
            _shell = Shell::Broken;
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        DCPandaria::SayIfText(me, EMOTE_WEAK_SPOT);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DCPandariaGSS::PullBotsInside(me->GetMap(), CourtyardCenter, 115.0f, 220.0f, InsidePos);

        if (Creature* weakSpot = GetWeakSpot())
        {
            // The seat has made it untouchable.
            weakSpot->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
            weakSpot->SetImmuneToAll(false);
            weakSpot->SetFaction(me->GetFaction());
            instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, weakSpot);
        }

        instance->SetData(DATA_ARTILLERY, IN_PROGRESS);

        events.ScheduleEvent(EVENT_PROTECTORATE, 15s, 30s);
        events.ScheduleEvent(EVENT_ENGULFERS, 15s, 30s);
        events.ScheduleEvent(EVENT_SWARM_BRINGER, 15s, 30s);
        events.ScheduleEvent(EVENT_ARTILLERY_SHOT, 10s);
        events.ScheduleEvent(EVENT_WIPE_CHECK, 5s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        if (Creature* weakSpot = GetWeakSpot())
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, weakSpot);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_FIXATE);
        ThrowRidersOff();
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _gateEvents.Reset();
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_FIXATE);
        instance->SetData(DATA_ARTILLERY, NOT_STARTED);
    }

    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() == NPC_WEAK_SPOT)
            summons.Summon(summon);
        else
            BossAI::JustSummoned(summon);
    }

    void UpdateAI(uint32 diff) override
    {
        UpdateRamming(diff);

        if (!UpdateVictim())
            return;

        if (_shell == Shell::Broken)
            LoseShell();

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_PROTECTORATE:
                    DCPandaria::SayIfText(me, EMOTE_PROTECTORATE);
                    for (uint32 i = 0; i < 8; ++i)
                        CallSwarm(NPC_PROTECTORATE, 0.0f);
                    events.ScheduleEvent(EVENT_PROTECTORATE, 30s, 45s);
                    break;
                case EVENT_ENGULFERS:
                    DCPandaria::SayIfText(me, EMOTE_ENGULFERS);
                    for (uint32 i = 0; i < 3; ++i)
                        CallSwarm(NPC_ENGULFER, 20.0f);
                    events.ScheduleEvent(EVENT_ENGULFERS, 95s, 105s);
                    break;
                case EVENT_SWARM_BRINGER:
                    DCPandaria::SayIfText(me, EMOTE_SWARM_BRINGER);
                    CallSwarm(NPC_SWARM_BRINGER, 0.0f);
                    events.ScheduleEvent(EVENT_SWARM_BRINGER, 35s, 50s);
                    break;
                case EVENT_ARTILLERY_SHOT:
                    ShootAtWeakSpot();
                    events.ScheduleEvent(EVENT_ARTILLERY_SHOT, 10s);
                    break;
                case EVENT_FIXATE:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                    {
                        DoCast(target, SPELL_FIXATE);
                        me->GetThreatMgr().AddThreat(target, 1.0f);
                        me->GetThreatMgr().FixateTarget(target);
                    }
                    events.ScheduleEvent(EVENT_FIXATE_END, 15s);
                    break;
                case EVENT_FIXATE_END:
                    me->GetThreatMgr().ClearFixate();
                    events.ScheduleEvent(EVENT_FIXATE, 30s);
                    events.ScheduleEvent(EVENT_STOMP, 14s, 20s);
                    break;
                case EVENT_STOMP:
                    DoCastSelf(SPELL_STOMP);
                    break;
                case EVENT_WIPE_CHECK:
                    if (DCPandariaGSS::IsWipe(me->GetMap(), CourtyardCenter, CourtyardRadius))
                    {
                        EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                        return;
                    }
                    events.ScheduleEvent(EVENT_WIPE_CHECK, 5s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (_shell == Shell::Gone)
            DoMeleeAttackIfReady();
    }

private:
    Creature* GetWeakSpot()
    {
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == NPC_WEAK_SPOT)
                return ObjectAccessor::GetCreature(*me, guid);

        return nullptr;
    }

    void StartRamming()
    {
        if (!me->IsAlive() || _shell != Shell::Whole)
            return;

        // His spawn point lies inside; as long as the outer gate stands he runs against it from outside.
        if (!instance->IsBossDone(DATA_RIMOK))
            me->NearTeleportTo(OuterStartPos.GetPositionX(), OuterStartPos.GetPositionY(),
                OuterStartPos.GetPositionZ(), OuterStartPos.GetOrientation());

        _gateEvents.Reset();
        _gateEvents.ScheduleEvent(EVENT_BOARD_WEAK_SPOT, 1s);
        _gateEvents.ScheduleEvent(EVENT_CHARGE, 3s);
    }

    void UpdateRamming(uint32 diff)
    {
        if (_shell != Shell::Whole || me->IsInEvadeMode() || !me->IsAlive())
            return;

        _gateEvents.Update(diff);

        bool const inside = instance->IsBossDone(DATA_RIMOK);
        switch (_gateEvents.ExecuteEvent())
        {
            case EVENT_BOARD_WEAK_SPOT:
                if (!GetWeakSpot())
                    if (Creature* weakSpot = me->SummonCreature(NPC_WEAK_SPOT, me->GetPosition(),
                        TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS))
                    {
                        weakSpot->SetImmuneToAll(!me->IsInCombat());
                        weakSpot->EnterVehicle(me, 0);
                    }
                break;
            case EVENT_CHARGE:
                _gateEvents.ScheduleEvent(EVENT_IMPACT,
                    MoveAlong(inside ? InnerGatePos : OuterGatePos, ChargeSpeed, false));
                break;
            case EVENT_IMPACT:
                HitGate(inside);
                _gateEvents.ScheduleEvent(EVENT_MOVE_BACK, 3s);
                break;
            case EVENT_MOVE_BACK:
                _gateEvents.ScheduleEvent(EVENT_CHARGE,
                    MoveAlong(inside ? InnerStartPos : OuterStartPos, BackSpeed, true) + 2s);
                break;
            default:
                break;
        }
    }

    // A straight way with a fixed speed; backwards he keeps his eyes on the gate. Returns how long it takes.
    Milliseconds MoveAlong(Position const& pos, float speed, bool backwards)
    {
        Movement::MoveSplineInit init(me);
        init.MoveTo(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ());
        init.SetVelocity(speed);
        if (backwards)
            init.SetOrientationInversed();

        return Milliseconds(std::max<int32>(init.Launch(), 500));
    }

    void HitGate(bool inside)
    {
        ThrowRidersOff();

        // Only the inner gate has anybody near it.
        if (inside)
            me->CastSpell(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), SPELL_BATTERING_HEADBUTT, true);
    }

    void ThrowRidersOff()
    {
        if (Creature* weakSpot = GetWeakSpot())
            if (Vehicle* vehicle = weakSpot->GetVehicleKit())
                vehicle->RemoveAllPassengers();
    }

    void CallSwarm(uint32 entry, float height)
    {
        Position const pos = { frand(941.0f, 974.0f), SwarmY, SwarmZ + height, 4.73f };
        Creature* mantid = me->SummonCreature(entry, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS);
        if (!mantid || !mantid->IsAIEnabled)
            return;

        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
            mantid->AI()->AttackStart(target);
    }

    // Every ten seconds the gunners look at his back. They hold their fire while somebody rides there.
    void ShootAtWeakSpot()
    {
        Creature* weakSpot = GetWeakSpot();
        if (!weakSpot || !weakSpot->IsAlive())
            return;

        Vehicle* vehicle = weakSpot->GetVehicleKit();
        if (vehicle && vehicle->IsVehicleInUse())
        {
            _shotsWaited = 0;
            return;
        }

        if (DCPandariaGSS::HasHuman(me->GetMap()) && ++_shotsWaited < 3)
            return;

        Unit::DealDamage(weakSpot, weakSpot, weakSpot->CountPctFromMaxHealth(8), nullptr, DIRECT_DAMAGE,
            SPELL_SCHOOL_MASK_FIRE, nullptr, false);
    }

    void LoseShell()
    {
        _shell = Shell::Gone;
        _gateEvents.Reset();
        events.CancelEvent(EVENT_ARTILLERY_SHOT);

        me->InterruptNonMeleeSpells(true);
        me->StopMoving();
        me->RemoveAurasDueToSpell(SPELL_IMPERVIOUS_CARAPACE);
        DoCastSelf(SPELL_BROKEN_CARAPACE, true);
        DoCastSelf(SPELL_BROKEN_CARAPACE_DAMAGE, true);
        instance->SetData(DATA_ARTILLERY, SPECIAL);

        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat(nullptr, CourtyardRadius);
        if (Unit* target = SelectTarget(SelectTargetMethod::MaxThreat, 0, 0.0f, true))
            AttackStart(target);

        events.ScheduleEvent(EVENT_STOMP, 16s);
        events.ScheduleEvent(EVENT_FIXATE, 30s);
    }

    EventMap _gateEvents;
    uint32 _shotsWaited = 0;
    Shell _shell = Shell::Whole;
};

// 56895 - the Weak Spot on Raigonn's back
struct npc_raigonn_weak_spot : public ScriptedAI
{
    npc_raigonn_weak_spot(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetRegeneratingHealth(false);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    // It sits on a vehicle and cannot go home. Raigonn ends the fight for both.
    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }

    // Whoever hits it fights Raigonn.
    void DamageTaken(Unit* attacker, uint32& /*damage*/, DamageEffectType /*type*/,
        SpellSchoolMask /*school*/) override
    {
        if (!attacker || attacker == me)
            return;

        if (Creature* raigonn = _instance->GetCreature(DATA_RAIGONN))
            if (raigonn->IsAlive())
                raigonn->GetThreatMgr().AddThreat(attacker, 1.0f);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        if (Vehicle* vehicle = me->GetVehicleKit())
            vehicle->RemoveAllPassengers();
        DCPandariaGSS::SendAction(_instance->GetCreature(DATA_RAIGONN), ACTION_WEAK_SPOT_DEAD);
    }

private:
    InstanceScript* _instance;
};

// 56929 - Krik'thik Protectorate
struct npc_krikthik_protectorat : public ScriptedAI
{
    npc_krikthik_protectorat(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _hiveMind = false;
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*school*/) override
    {
        if (_hiveMind || !me->HealthBelowPctDamaged(20, damage))
            return;

        _hiveMind = true;
        DoCastSelf(SPELL_HIVE_MIND, true);
    }

private:
    bool _hiveMind = false;
};

// 56912 - Krik'thik Engulfer: stays in the air and sends whirlwinds
struct npc_krikthik_engulfer : public ScriptedAI
{
    enum Events
    {
        EVENT_ENGULFING_WINDS       = 1
    };

    npc_krikthik_engulfer(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
    }

    void AttackStart(Unit* /*who*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        Position const pos = { frand(930.0f, 986.0f), frand(2280.0f, 2340.0f), me->GetPositionZ(), 0.0f };
        me->GetMotionMaster()->MovePoint(0, pos, FORCED_MOVEMENT_NONE, 10.0f, false);
        events.ScheduleEvent(EVENT_ENGULFING_WINDS, 7500ms, 12500ms);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (events.ExecuteEvent() != EVENT_ENGULFING_WINDS)
            return;

        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 70.0f, true))
            DoCast(target, SPELL_ENGULFING_WINDS);
        events.ScheduleEvent(EVENT_ENGULFING_WINDS, 7500ms, 12500ms);
    }
};

// 56930 - Krik'thik Swarm Bringer
struct npc_krikthik_swarm_bringer : public ScriptedAI
{
    enum Events
    {
        EVENT_SCREECHING_SWARM      = 1
    };

    npc_krikthik_swarm_bringer(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_SCREECHING_SWARM, 17500ms, 22500ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (events.ExecuteEvent() == EVENT_SCREECHING_SWARM)
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 70.0f, true))
                DoCast(target, SPELL_SCREECHING_SWARM);
            events.ScheduleEvent(EVENT_SCREECHING_SWARM, 17500ms, 22500ms);
        }

        DoMeleeAttackIfReady();
    }
};

// 56928 - Engulfing Winds: a whirlwind that wanders through the courtyard
struct npc_engulfing_winds : public ScriptedAI
{
    npc_engulfing_winds(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_ENGULFING_WINDS_PERIODIC, true);
        me->GetMotionMaster()->MoveRandom(16.0f);
    }
};

// 59819 - a cannon in the courtyard: shoots a player onto Raigonn's back.
struct vehicle_artillery : public ScriptedAI
{
    enum Events
    {
        EVENT_SHOOT                 = 1
    };

    vehicle_artillery(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    bool BeforeSpellClick(Unit* clicker) override
    {
        return clicker->IsPlayer() && _instance->GetData(DATA_ARTILLERY) == IN_PROGRESS;
    }

    void PassengerBoarded(Unit* /*passenger*/, int8 /*seatId*/, bool apply) override
    {
        if (apply)
            events.RescheduleEvent(EVENT_SHOOT, 1500ms);
        else
            events.CancelEvent(EVENT_SHOOT);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (events.ExecuteEvent() != EVENT_SHOOT)
            return;

        Vehicle* vehicle = me->GetVehicleKit();
        Unit* passenger = vehicle ? vehicle->GetPassenger(0) : nullptr;
        if (!passenger)
            return;

        passenger->ExitVehicle();
        if (_instance->GetData(DATA_ARTILLERY) != IN_PROGRESS)
            return;

        Creature* weakSpot = _instance->GetCreature(DATA_WEAK_SPOT);
        if (weakSpot && weakSpot->IsAlive() && weakSpot->GetVehicleKit()
            && weakSpot->GetVehicleKit()->GetAvailableSeatCount())
            passenger->EnterVehicle(weakSpot);
    }

private:
    InstanceScript* _instance;
};

// 111671 - Battering Headbutt: whoever stands near the gate is stunned for two seconds.
class spell_raigonn_battering_headbutt : public SpellScript
{
    PrepareSpellScript(spell_raigonn_battering_headbutt);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HEADBUTT_STUN });
    }

    void HandleAfterCast()
    {
        Unit* caster = GetCaster();
        for (auto const& ref : caster->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsAlive() && !player->IsGameMaster() && !player->IsFalling() && !player->GetVehicle()
                    && caster->IsWithinDist3d(player, 60.0f))
                    caster->AddAura(SPELL_HEADBUTT_STUN, player);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_raigonn_battering_headbutt::HandleAfterCast);
    }
};

// 111728 - Stomp: the third effect kills the defenders around him, and nobody else.
class spell_raigonn_stomp : public SpellScript
{
    PrepareSpellScript(spell_raigonn_stomp);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            switch (target->GetEntry())
            {
                case NPC_COURTYARD_DEFENDER_1:
                case NPC_COURTYARD_DEFENDER_2:
                case NPC_COURTYARD_DEFENDER_3:
                    return !target->IsCreature();
                default:
                    return true;
            }
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_raigonn_stomp::FilterTargets, EFFECT_2,
            TARGET_UNIT_SRC_AREA_ENTRY);
    }
};
}

void AddSC_boss_raigonn_dc()
{
    using namespace GateOfTheSettingSun;
    using namespace GateOfTheSettingSun::Raigonn;
    RegisterGSSCreatureAI(boss_raigonn);
    RegisterGSSCreatureAI(npc_raigonn_weak_spot);
    RegisterGSSCreatureAI(npc_krikthik_protectorat);
    RegisterGSSCreatureAI(npc_krikthik_engulfer);
    RegisterGSSCreatureAI(npc_krikthik_swarm_bringer);
    RegisterGSSCreatureAI(npc_engulfing_winds);
    RegisterGSSCreatureAI(vehicle_artillery);
    RegisterSpellScript(spell_raigonn_battering_headbutt);
    RegisterSpellScript(spell_raigonn_stomp);
}
