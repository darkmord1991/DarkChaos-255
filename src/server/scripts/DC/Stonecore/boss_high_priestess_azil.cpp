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

// DarkChaos downport of The Stonecore (map 725) boss High Priestess Azil, from CataTC 4.3.4.
// AC deltas vs the source:
//   * CreatureScript wrappers           -> RegisterStonecoreCreatureAI structs
//   * TC Register() syntax              -> AC "+= SpellEffectFn(...)" hook macros
//   * JustAppeared() (Winter Veil hat)  -> Reset(): AC has no JustAppeared hook; Reset() runs on
//                                          spawn, respawn and evade
//   * OnSpellCastFinished(!= SUCCESS)   -> OnSpellFailed (TC CANCELED) + OnChannelFinished
//                                          (TC CHANNELING_COMPLETE)
//   * CastSpell(t, id, { BP0, n })      -> CastSpell(t, id, CastSpellExtraArgs(SPELLVALUE_BASE_POINT0, n))
//   * Spell::SetSpellValue({ mod, v })  -> Spell::SetSpellValue(mod, v)
//   * GetStaticHeight(phaseShift, ...)  -> Map::GetHeight(phaseMask, ...)
//   * MovePoint(id, pos, false)         -> MovePoint(id, pos, FORCED_MOVEMENT_NONE, 0.f, false)
//   * GetNextEmptySeat()->first         -> AC returns the seat id (-1 when none; TC deref'd unchecked)
//   * CreateVehicleKit() at runtime     -> also broadcasts SMSG_PLAYER_VEHICLE_DATA, the 3.3.5 form of
//                                          the SMSG_SET_VEHICLE_REC_ID that TC's CreateVehicleKit sends
//   * _EnterEvadeMode() + _DespawnAtEvade() -> CreatureAI::_EnterEvadeMode(why) + DespawnOnEvade(30s)
//                                          + SetBossState(FAIL)

#include "CreatureScript.h"
#include "DynamicObject.h"
#include "GameEventMgr.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "MoveSplineInitArgs.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "Vehicle.h"
#include "WorldPacket.h"
#include "stonecore.h"
#include <G3D/Vector3.h>
#include <cmath>

namespace Stonecore::HighPriestessAzil
{
enum Spells
{
    SPELL_ENERGY_SHIELD                     = 82858,
    SPELL_CURSE_OF_BLOOD                    = 79345,
    SPELL_FORCE_GRIP                        = 79351,
    SPELL_FORCE_GRIP_CHANGE_SEAT            = 79359,
    SPELL_FORCE_GRIP_DAMAGE                 = 79358,
    SPELL_SUMMON_GRAVITY_WELL               = 79340,
    SPELL_EARTH_FURY_ENERGY_SHIELD          = 79050,
    SPELL_GRAVITY_WELL_VISUAL               = 79245,
    SPELL_GRAVITY_WELL_AURA_DAMAGE          = 79244,
    SPELL_GRAVITY_WELL_AURA_PULL            = 79333,
    SPELL_GRAVITY_WELL_DAMAGE               = 79249,
    SPELL_GRAVITY_WELL_PULL                 = 79332,
    SPELL_EARTH_FURY_CASTING_VISUAL         = 79002,
    SPELL_SEISMIC_SHARD_SUMMON_1            = 86860,
    SPELL_SEISMIC_SHARD_SUMMON_2            = 86858,
    SPELL_SEISMIC_SHARD_SUMMON_3            = 86856,
    SPELL_SEISMIC_SHARD_VISUAL              = 79009,
    SPELL_SEISMIC_SHARD_PREPARE             = 86862,
    SPELL_SEISMIC_SHARD_TARGETING           = 80511,
    SPELL_SEISMIC_SHARD_LAUNCH              = 79015,
    SPELL_SEISMIC_SHARD_MISSLE              = 79014,
    SPELL_EJECT_ALL_PASSENGERS              = 68576,
    SPELL_SUMMON_WAVE_SOUTH                 = 79200,
    SPELL_SUMMON_WAVE_WEST                  = 79196,
    SPELL_SUMMON_ADD_SOUTH                  = 79193,
    SPELL_SUMMON_ADD_WEST                   = 79199,
    SPELL_WEAR_CHRISTMAS_HAT_RED_SELF_DND   = 61400,
    SPELL_GRAVITY_WELL_SHRINK               = 92475
};

enum Texts
{
    SAY_AGGRO       = 0,
    SAY_PHASE_TWO   = 1,
    SAY_DEATH       = 2
};

enum Events
{
    EVENT_INTRO_MOVE = 1,
    EVENT_CURSE_OF_BLOOD,
    EVENT_FORCE_GRIP,
    EVENT_FORCE_GRIP_SMASH,
    EVENT_FORCE_GRIP_DAMAGE,
    EVENT_REPEAT_FORCE_GRIP_SMASH,
    EVENT_SUMMON_GRAVITY_WELL,
    EVENT_ENERGY_SHIELD,
    EVENT_EARTH_FURY,
    EVENT_SUMMON_FOLLOWERS,
    EVENT_GRAVITY_WELL_AURA_DAMAGE,
    EVENT_GRAVITY_WELL_AURA_PULL,
    EVENT_EARTH_FURY_FLY_UP,
    EVENT_EARTH_FURY_FLY_ABOVE_PLATFORM,
    EVENT_EARTH_FURY_PREPARE_SHARD,
    EVENT_EARTH_FURY_LAUNCH_SHARD,
    EVENT_EARTH_FURY_FLY_DOWN,
    EVENT_START_ATTACK,
    EVENT_LAUNCH,
    EVENT_SEISMIC_SHARD_MOUNT
};

enum Phases
{
    PHASE_ONE = 1,
    PHASE_TWO = 2
};

enum Points
{
    POINT_NONE,
    POINT_INTRO_MOVE,
    POINT_FLY_UP,
    POINT_ABOVE_PLATFORM,
    POINT_PLATFORM,
    POINT_GROUND
};

enum Seats
{
    SEAT_FORCE_GRIP_PREPARE_SMASH   = 1,
    SEAT_FORCE_GRIP_SMASH           = 2
};

enum VehicleIds
{
    VEHICLE_ID_DEFAULT      = 903,
    VEHICLE_ID_FORCE_GRIP   = 892
};

enum Misc
{
    GAME_EVENT_WINTER_VEIL = 2
};

Position const GroundPos = { 1331.82f, 980.314f, 207.542f };
Position const AbovePlatformPos = { 1336.21f, 960.813f, 215.0f };

// 42333 - High Priestess Azil
struct boss_high_priestess_azil : public BossAI
{
    boss_high_priestess_azil(Creature* creature) : BossAI(creature, DATA_HIGH_PRIESTESS_AZIL)
    {
        Initialize();
    }

    void Initialize()
    {
        _seismicShardCount = 0;
        _isChannelingForceGrip = false;
    }

    void Reset() override
    {
        _Reset();
        Initialize();
        me->SetCanFly(false);
        me->SetDisableGravity(false);
        me->SetReactState(REACT_PASSIVE);
        MakeInterruptable(false);

        // TC JustAppeared(): AC has no such hook, and Reset() also runs on spawn and respawn.
        if (sGameEventMgr->IsActiveEvent(GAME_EVENT_WINTER_VEIL))
            DoCastSelf(SPELL_WEAR_CHRISTMAS_HAT_RED_SELF_DND);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        DoCast(me, SPELL_ENERGY_SHIELD);
        Talk(SAY_AGGRO);
        SchedulePhaseOne();
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        Talk(SAY_DEATH);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        CreatureAI::_EnterEvadeMode(why);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        summons.DespawnAll();
        // TC _DespawnAtEvade(): despawn with a 30s respawn and flag the encounter as failed.
        me->DespawnOnEvade(30s);
        instance->SetBossState(DATA_HIGH_PRIESTESS_AZIL, FAIL);
    }

    void MakeInterruptable(bool apply)
    {
        me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_INTERRUPT, !apply);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_INTERRUPT_CAST, !apply);
    }

    // TC OnSpellCastFinished(spell, reason != SPELL_FINISHED_SUCCESSFUL_CAST): an interrupted
    // (CANCELED) or fully channeled (CHANNELING_COMPLETE) Force Grip ends the grip.
    void OnSpellFailed(SpellInfo const* spell) override
    {
        BossAI::OnSpellFailed(spell);
        if (spell->Id == SPELL_FORCE_GRIP)
            EndForceGrip();
    }

    void OnChannelFinished(SpellInfo const* spell) override
    {
        BossAI::OnChannelFinished(spell);
        if (spell->Id == SPELL_FORCE_GRIP)
            EndForceGrip();
    }

    void PassengerBoarded(Unit* who, int8 seatId, bool apply) override
    {
        if (!who->IsPlayer() || !apply)
            return;

        if (seatId == SEAT_FORCE_GRIP_PREPARE_SMASH)
        {
            events.ScheduleEvent(EVENT_FORCE_GRIP_SMASH, 800ms);
            _isChannelingForceGrip = true;
        }
        else if (seatId == SEAT_FORCE_GRIP_SMASH && _isChannelingForceGrip)
            events.ScheduleEvent(EVENT_FORCE_GRIP_DAMAGE, 800ms);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE && id != POINT_INTRO_MOVE)
            return;

        switch (id)
        {
            case POINT_INTRO_MOVE:
                me->RemoveAurasDueToSpell(SPELL_ENERGY_SHIELD);
                me->SetReactState(REACT_AGGRESSIVE);
                DoStartMovement(me->GetVictim());
                break;
            case POINT_FLY_UP:
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                events.ScheduleEvent(EVENT_EARTH_FURY_FLY_ABOVE_PLATFORM, 1s, 0, PHASE_TWO);
                break;
            case POINT_ABOVE_PLATFORM:
                me->SetFacingTo(5.218534f);
                DoCastSelf(SPELL_EARTH_FURY_CASTING_VISUAL);
                DoCastSelf(SPELL_SEISMIC_SHARD_SUMMON_1);
                DoCastSelf(SPELL_SEISMIC_SHARD_SUMMON_2);
                DoCastSelf(SPELL_SEISMIC_SHARD_SUMMON_3);
                events.ScheduleEvent(EVENT_EARTH_FURY_PREPARE_SHARD, 6700ms, 0, PHASE_TWO);
                break;
            case POINT_GROUND:
                DoCast(me, SPELL_EJECT_ALL_PASSENGERS);
                me->SetCanFly(false);
                me->SetDisableGravity(false);
                me->SetReactState(REACT_AGGRESSIVE);
                DoStartMovement(me->GetVictim());
                SchedulePhaseOne();
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING) && !_isChannelingForceGrip)
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_INTRO_MOVE:
                    me->GetMotionMaster()->MoveJump(GroundPos, me->GetSpeed(MOVE_FLIGHT), 1.918408f, POINT_INTRO_MOVE);
                    break;
                case EVENT_CURSE_OF_BLOOD:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                        DoCast(target, SPELL_CURSE_OF_BLOOD);
                    events.Repeat(13s, 15s);
                    break;
                case EVENT_FORCE_GRIP:
                    MakeInterruptable(true);
                    SetVehicleId(VEHICLE_ID_FORCE_GRIP);
                    DoCastVictim(SPELL_FORCE_GRIP);
                    events.Repeat(13s, 15s);
                    break;
                case EVENT_FORCE_GRIP_SMASH:
                    if (Vehicle* vehicle = me->GetVehicleKit())
                        if (Unit* passenger = vehicle->GetPassenger(SEAT_FORCE_GRIP_PREPARE_SMASH))
                            DoCast(passenger, SPELL_FORCE_GRIP_CHANGE_SEAT, true);
                    break;
                case EVENT_FORCE_GRIP_DAMAGE:
                    if (Vehicle* vehicle = me->GetVehicleKit())
                        if (Unit* passenger = vehicle->GetPassenger(SEAT_FORCE_GRIP_SMASH))
                            DoCast(passenger, SPELL_FORCE_GRIP_DAMAGE, true);
                    events.ScheduleEvent(EVENT_REPEAT_FORCE_GRIP_SMASH, 400ms, 0, PHASE_ONE);
                    break;
                case EVENT_REPEAT_FORCE_GRIP_SMASH:
                    if (Vehicle* vehicle = me->GetVehicleKit())
                        if (Unit* passenger = vehicle->GetPassenger(SEAT_FORCE_GRIP_SMASH))
                            if (SpellInfo const* spell = sSpellMgr->GetSpellInfo(SPELL_FORCE_GRIP_DAMAGE))
                                if (uint32 spellId = spell->Effects[EFFECT_0].TriggerSpell)
                                    passenger->CastSpell(me, spellId, true);
                    break;
                case EVENT_SUMMON_GRAVITY_WELL:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                        DoCast(target, SPELL_SUMMON_GRAVITY_WELL);
                    events.Repeat(13s, 15s);
                    break;
                case EVENT_ENERGY_SHIELD:
                    events.SetPhase(PHASE_TWO);
                    DoCastSelf(SPELL_EARTH_FURY_ENERGY_SHIELD);
                    events.ScheduleEvent(EVENT_EARTH_FURY, 1ms, 0, PHASE_TWO);
                    events.ScheduleEvent(EVENT_SUMMON_FOLLOWERS, 3800ms, 0, PHASE_TWO);
                    break;
                case EVENT_EARTH_FURY:
                    _seismicShardCount = 0;
                    me->SetReactState(REACT_PASSIVE);
                    me->AttackStop();
                    events.ScheduleEvent(EVENT_EARTH_FURY_FLY_UP, 1600ms, 0, PHASE_TWO);
                    break;
                case EVENT_EARTH_FURY_FLY_UP:
                    Talk(SAY_PHASE_TWO);
                    me->GetMotionMaster()->MovePoint(POINT_FLY_UP, me->GetPositionX(), me->GetPositionY(),
                        me->GetPositionZ() + 5.0f);
                    break;
                case EVENT_EARTH_FURY_FLY_ABOVE_PLATFORM:
                    me->GetMotionMaster()->MovePoint(POINT_ABOVE_PLATFORM, AbovePlatformPos, FORCED_MOVEMENT_NONE,
                        0.0f, false);
                    break;
                case EVENT_EARTH_FURY_PREPARE_SHARD:
                    DoCast(me, SPELL_SEISMIC_SHARD_PREPARE);
                    events.ScheduleEvent(EVENT_EARTH_FURY_LAUNCH_SHARD, 1800ms, 0, PHASE_TWO);
                    break;
                case EVENT_EARTH_FURY_LAUNCH_SHARD:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                    {
                        me->SetFacingToObject(target);
                        DoCast(target, SPELL_SEISMIC_SHARD_TARGETING);
                        DoCast(me, SPELL_SEISMIC_SHARD_LAUNCH);
                        _seismicShardCount++;
                    }
                    events.ScheduleEvent(
                        _seismicShardCount < 3 ? EVENT_EARTH_FURY_PREPARE_SHARD : EVENT_EARTH_FURY_FLY_DOWN,
                        4800ms, 0, PHASE_TWO);
                    break;
                case EVENT_EARTH_FURY_FLY_DOWN:
                {
                    me->RemoveAurasDueToSpell(SPELL_EARTH_FURY_CASTING_VISUAL);
                    me->RemoveAurasDueToSpell(sSpellMgr->GetSpellIdForDifficulty(SPELL_EARTH_FURY_ENERGY_SHIELD, me));
                    Position pos = me->GetPosition();
                    float groundZ = me->GetMap()->GetHeight(me->GetPhaseMask(), pos.GetPositionX(), pos.GetPositionY(),
                        pos.GetPositionZ());
                    pos.Relocate(pos.GetPositionX(), pos.GetPositionY(), groundZ);
                    me->GetMotionMaster()->MovePoint(POINT_GROUND, pos, FORCED_MOVEMENT_NONE, 0.0f, false);
                    break;
                }
                case EVENT_SUMMON_FOLLOWERS:
                    if (events.IsInPhase(PHASE_ONE))
                    {
                        if (Creature* worldtrigger = me->FindNearestCreature(NPC_WORLDTRIGGER, 150.0f))
                            worldtrigger->CastSpell(worldtrigger, SPELL_SUMMON_WAVE_SOUTH,
                                CastSpellExtraArgs(SPELLVALUE_BASE_POINT0, 3));
                    }
                    else if (Creature* worldtrigger = me->FindNearestCreature(NPC_WORLDTRIGGER, 150.0f))
                    {
                        worldtrigger->CastSpell(worldtrigger, SPELL_SUMMON_WAVE_SOUTH,
                            CastSpellExtraArgs(SPELLVALUE_BASE_POINT0, 10));
                        worldtrigger->CastSpell(worldtrigger, SPELL_SUMMON_WAVE_WEST,
                            CastSpellExtraArgs(SPELLVALUE_BASE_POINT0, 10));
                        events.Repeat(10s, 13s);
                    }
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    void EndForceGrip()
    {
        MakeInterruptable(false);
        SetVehicleId(VEHICLE_ID_DEFAULT);
        events.CancelEvent(EVENT_FORCE_GRIP_DAMAGE);
        events.CancelEvent(EVENT_FORCE_GRIP_SMASH);
        events.CancelEvent(EVENT_REPEAT_FORCE_GRIP_SMASH);
        _isChannelingForceGrip = false;
    }

    void SetVehicleId(uint32 id)
    {
        me->RemoveVehicleKit();
        if (!me->CreateVehicleKit(id, me->GetEntry()))
            return;

        // TC's CreateVehicleKit() tells nearby clients about the new vehicle id; AC's does not.
        WorldPacket data(SMSG_PLAYER_VEHICLE_DATA, me->GetPackGUID().size() + 4);
        data << me->GetPackGUID();
        data << uint32(id);
        me->SendMessageToSet(&data, true);
    }

    void SchedulePhaseOne()
    {
        events.SetPhase(PHASE_ONE);
        events.ScheduleEvent(EVENT_INTRO_MOVE, 2s, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_CURSE_OF_BLOOD, 6s, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_FORCE_GRIP, 8s, 10s, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_SUMMON_GRAVITY_WELL, 16s, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_ENERGY_SHIELD, 35s, 36s, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_SUMMON_FOLLOWERS, 22500ms, 0, PHASE_ONE);
    }

    uint8 _seismicShardCount;
    bool _isChannelingForceGrip;
};

// 42428 - Devout Follower
struct npc_azil_devout_follower : public ScriptedAI
{
    npc_azil_devout_follower(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        if (Creature* azil = _instance->GetCreature(DATA_HIGH_PRIESTESS_AZIL))
            azil->AI()->JustSummoned(me);

        DoZoneInCombat();
    }

private:
    InstanceScript* _instance;
};

// 42499 - Gravity Well
struct npc_azil_gravity_well : public ScriptedAI
{
    npc_azil_gravity_well(Creature* creature) : ScriptedAI(creature)
    {
        DoCast(me, SPELL_GRAVITY_WELL_VISUAL);
        _events.ScheduleEvent(EVENT_GRAVITY_WELL_AURA_DAMAGE, 3200ms);
        _events.ScheduleEvent(EVENT_GRAVITY_WELL_AURA_PULL, 4500ms);
        if (!IsHeroic())
            me->DespawnOrUnsummon(20s);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetEntry() != NPC_DEVOUT_FOLLOWER)
            return;

        if (Aura const* aura = me->GetAura(SPELL_GRAVITY_WELL_SHRINK))
        {
            if (aura->GetStackAmount() == aura->GetSpellInfo()->StackAmount)
            {
                me->DespawnOrUnsummon(1s);
                return;
            }
        }

        DoCastSelf(SPELL_GRAVITY_WELL_SHRINK);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_GRAVITY_WELL_AURA_DAMAGE:
                    me->RemoveAurasDueToSpell(SPELL_GRAVITY_WELL_VISUAL);
                    DoCast(me, SPELL_GRAVITY_WELL_AURA_DAMAGE);
                    break;
                case EVENT_GRAVITY_WELL_AURA_PULL:
                    DoCast(me, SPELL_GRAVITY_WELL_AURA_PULL);
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
};

// 42355 - Seismic Shard
struct npc_azil_seismic_shard : public ScriptedAI
{
    npc_azil_seismic_shard(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetDisableGravity(true);
        DoCast(me, SPELL_SEISMIC_SHARD_VISUAL);

        Movement::MoveSplineInit init(me);
        FillPath(init.Path());
        init.SetFly();
        init.Launch();

        _events.ScheduleEvent(EVENT_SEISMIC_SHARD_MOUNT, 2400ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SEISMIC_SHARD_MOUNT:
                {
                    Creature* azil = _instance->GetCreature(DATA_HIGH_PRIESTESS_AZIL);
                    Vehicle* vehicle = azil ? azil->GetVehicleKit() : nullptr;
                    int8 const seatId = vehicle ? vehicle->GetNextEmptySeat(0, false) : -1;
                    if (seatId >= 0)
                        me->EnterVehicle(azil, seatId);
                    break;
                }
                default:
                    break;
            }
        }
    }

private:
    void FillPath(Movement::PointsArray& path) const
    {
        G3D::Vector3 point;
        me->GetPosition(point.x, point.y, point.z);

        point.x -= 1.0f;
        path.push_back(point);

        point.x += 1.0f;
        path.push_back(point);

        point.z += 25.0f;
        path.push_back(point);

        path.push_back(point);
    }

    InstanceScript* _instance;
    EventMap _events;
};

// 79200 - Summon Wave South
class spell_azil_summon_wave_south : public SpellScript
{
    PrepareSpellScript(spell_azil_summon_wave_south);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SUMMON_ADD_SOUTH });
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        for (int32 i = 0; i < GetEffectValue(); i++)
            caster->CastSpell(caster, SPELL_SUMMON_ADD_SOUTH, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_azil_summon_wave_south::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 79196 - Summon Wave West
class spell_azil_summon_wave_west : public SpellScript
{
    PrepareSpellScript(spell_azil_summon_wave_west);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SUMMON_ADD_WEST });
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        for (int32 i = 0; i < GetEffectValue(); i++)
            caster->CastSpell(caster, SPELL_SUMMON_ADD_WEST, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_azil_summon_wave_west::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 79193, 79199 - Summon Add (South/West)
class spell_azil_summon_follower : public SpellScript
{
    PrepareSpellScript(spell_azil_summon_follower);

    void SetDestPosition(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        WorldLocation const* explTargetDest = GetExplTargetDest();
        WorldLocation* hitDest = GetHitDest();
        if (!caster || !explTargetDest || !hitDest)
            return;

        float angle = frand(0.0f, float(M_PI * 2));
        float dist = frand(0.0f, GetSpellInfo()->Effects[EFFECT_0].CalcRadius());
        Position const pos = explTargetDest->GetPosition();

        float x = pos.GetPositionX() + dist * std::cos(angle);
        float y = pos.GetPositionY() + dist * std::sin(angle);
        float z = caster->GetMapHeight(x, y, pos.GetPositionZ() + 5.0f);
        hitDest->Relocate(x, y, z);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_azil_summon_follower::SetDestPosition, EFFECT_0, SPELL_EFFECT_SUMMON);
    }
};

class PlayerPetOrDevoutFollowerCheck
{
public:
    bool operator()(WorldObject* object) const
    {
        // Valid targets are players, pets and Devout Followers
        if (Creature* creature = object->ToCreature())
            return !creature->IsPet() && object->GetEntry() != NPC_DEVOUT_FOLLOWER;

        return !object->IsPlayer();
    }
};

// 79251 - Gravity Well (damage nearby)
class spell_azil_gravity_well_damage_nearby : public SpellScript
{
    PrepareSpellScript(spell_azil_gravity_well_damage_nearby);

    void SetRadiusMod()
    {
        GetSpell()->SetSpellValue(SPELLVALUE_RADIUS_MOD, int32(GetCaster()->GetObjectScale() * 10000 * 2 / 3));
    }

    void FilterTargets(std::list<WorldObject*>& unitList)
    {
        unitList.remove_if(PlayerPetOrDevoutFollowerCheck());
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_GRAVITY_WELL_DAMAGE, true);
    }

    void Register() override
    {
        BeforeCast += SpellCastFn(spell_azil_gravity_well_damage_nearby::SetRadiusMod);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_azil_gravity_well_damage_nearby::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_azil_gravity_well_damage_nearby::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 79249 - Gravity Well (damage)
class spell_azil_gravity_well_damage : public SpellScript
{
    PrepareSpellScript(spell_azil_gravity_well_damage);

    void CalculateDamage(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        float distance = GetCaster()->GetDistance2d(target);

        // need more research on this formula, damage values from sniffs:
        // 189264, 190318, 190478, 196134, 197672, 199735
        if (target->GetEntry() == NPC_DEVOUT_FOLLOWER)
            SetHitDamage(int32(200000 - (1000 * distance)));
        else
            SetHitDamage(int32(4000 - (200 * distance)));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_azil_gravity_well_damage::CalculateDamage, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 79332 - Gravity Well (pull)
class spell_azil_gravity_well_pull : public SpellScript
{
    PrepareSpellScript(spell_azil_gravity_well_pull);

    void SetRadiusMod()
    {
        GetSpell()->SetSpellValue(SPELLVALUE_RADIUS_MOD, int32(GetCaster()->GetObjectScale() * 10000 * 2 / 3));
    }

    void Register() override
    {
        BeforeCast += SpellCastFn(spell_azil_gravity_well_pull::SetRadiusMod);
    }
};

// 86863 - Seismic Shard (change seat)
class spell_azil_seismic_shard_change_seat : public SpellScript
{
    PrepareSpellScript(spell_azil_seismic_shard_change_seat);

    void ExitVehicle()
    {
        GetCaster()->ExitVehicle();
    }

    void Register() override
    {
        BeforeCast += SpellCastFn(spell_azil_seismic_shard_change_seat::ExitVehicle);
    }
};

// 79015 - Seismic Shard (launch)
class spell_azil_seismic_shard : public SpellScript
{
    PrepareSpellScript(spell_azil_seismic_shard);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Creature* target = GetHitCreature();
        if (!target)
            return;

        target->ExitVehicle();
        if (DynamicObject* dynamicObject = GetCaster()->GetDynObject(SPELL_SEISMIC_SHARD_TARGETING))
            target->CastSpell(dynamicObject->GetPositionX(), dynamicObject->GetPositionY(),
                dynamicObject->GetPositionZ(), SPELL_SEISMIC_SHARD_MISSLE, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_azil_seismic_shard::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 79351 - Force Grip
class spell_azil_force_grip : public SpellScript
{
    PrepareSpellScript(spell_azil_force_grip);

    void HandleScript(SpellEffIndex effIndex)
    {
        if (Unit* caster = GetCaster())
            GetHitUnit()->CastSpell(caster, GetSpellInfo()->Effects[effIndex].TriggerSpell, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_azil_force_grip::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 79359 - Force Grip (change seat)
class spell_azil_force_grip_change_seat : public SpellScript
{
    PrepareSpellScript(spell_azil_force_grip_change_seat);

    void HandleScript(SpellEffIndex effIndex)
    {
        if (Unit* caster = GetCaster())
            GetHitUnit()->CastSpell(caster, GetSpellInfo()->Effects[effIndex].TriggerSpell, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_azil_force_grip_change_seat::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};
}

void AddSC_boss_high_priestess_azil()
{
    using namespace Stonecore;
    using namespace Stonecore::HighPriestessAzil;
    RegisterStonecoreCreatureAI(boss_high_priestess_azil);
    RegisterStonecoreCreatureAI(npc_azil_devout_follower);
    RegisterStonecoreCreatureAI(npc_azil_gravity_well);
    RegisterStonecoreCreatureAI(npc_azil_seismic_shard);
    RegisterSpellScript(spell_azil_summon_wave_south);
    RegisterSpellScript(spell_azil_summon_wave_west);
    RegisterSpellScript(spell_azil_summon_follower);
    RegisterSpellScript(spell_azil_gravity_well_damage_nearby);
    RegisterSpellScript(spell_azil_gravity_well_damage);
    RegisterSpellScript(spell_azil_gravity_well_pull);
    RegisterSpellScript(spell_azil_seismic_shard_change_seat);
    RegisterSpellScript(spell_azil_seismic_shard);
    RegisterSpellScript(spell_azil_force_grip);
    RegisterSpellScript(spell_azil_force_grip_change_seat);
}
