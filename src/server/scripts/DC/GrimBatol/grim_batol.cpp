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

// DarkChaos downport of the Grim Batol trash scripts (Twilight Beguiler, Battered Red Drake), from CataTC 4.3.4.
// AC deltas vs the source:
//   * TC Register() syntax              -> AC "+= SpellEffectFn(...)" hook macros
//   * SelectTarget / SpellHit           -> AC signatures (SelectTargetMethod, Unit* caster)
//   * drake JustAppeared()              -> Reset() + a 1 s event (the five drakes come from a map summon group, which
//                                          has no summoner, so IsSummonedBy never runs); a drake is netted unless the
//                                          instance saved the drakes as freed (CataTC compared the state to DONE, a
//                                          value it never holds, and netted every drake again after a reload)
//   * Net deaths                        -> reported to the instance here (AC has no InstanceScript::OnUnitDeath)
//   * MoveAlongSplineChain              -> MoveSplineInit with the cata_world script_spline_chain_waypoints of 39294
//                                          (chain 1 = bombing run, chain 2 = escape, velocity 13); AC's escort spline
//                                          has no MovementInform, so the ejection is timed by the launched spline's
//                                          duration
//   * PlayOneShotAnimKitId (lift-off)   -> dropped (no anim kits on 3.3.5); the drake turns on flight instead
//   * 73917 Gear Scaling Trigger        -> not cast: its script effect only casts the Cata server-side 91401
//   * the rider is unrooted before the bombing run: AC's spline movement stops on UNIT_STATE_ROOT

#include "CombatAI.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "Vehicle.h"
#include "grim_batol.h"

namespace GrimBatol
{
enum TwilightBeguiler
{
    // Events
    EVENT_BEGUILE                       = 1,
    EVENT_MOVE_TO_HOME_POSITION,
    EVENT_ENSLAVE_GRONN_COSMETIC,
    EVENT_DECEITFUL_BLAST,
    EVENT_CHAINED_MIND,

    // Phases
    PHASE_COSMETIC                      = 1,
    PHASE_COMBAT                        = 2,

    // Spells
    SPELL_GRONN_KNOCKBACK_COSMETIC      = 76138,
    SPELL_BEGUILE                       = 76151,
    SPELL_ENSLAVE_GRONN_COSMETIC_RIGHT  = 74867,
    SPELL_ENSLAVE_GRONN_COSMETIC_LEFT   = 74884,
    SPELL_DECEITFUL_BLAST               = 76715,
    SPELL_CHAINED_MIND                  = 76711
};

struct npc_grim_batol_twilight_beguiler : public ScriptedAI
{
    npc_grim_batol_twilight_beguiler(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        _events.SetPhase(PHASE_COSMETIC);
        _events.ScheduleEvent(EVENT_ENSLAVE_GRONN_COSMETIC, 1s, 0, PHASE_COSMETIC);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.SetPhase(PHASE_COMBAT);
        _events.ScheduleEvent(EVENT_DECEITFUL_BLAST, 7s, 0, PHASE_COMBAT);
        _events.ScheduleEvent(EVENT_CHAINED_MIND, 7s, 15s, 0, PHASE_COMBAT);
        me->InterruptNonMeleeSpells(true);
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_GRONN_KNOCKBACK_COSMETIC)
            return;

        _events.ScheduleEvent(EVENT_BEGUILE, 4s, 0, PHASE_COSMETIC);
        _events.ScheduleEvent(EVENT_MOVE_TO_HOME_POSITION, 7s + 600ms, 0, PHASE_COSMETIC);
        _events.ScheduleEvent(EVENT_ENSLAVE_GRONN_COSMETIC, 7s + 600ms, 0, PHASE_COSMETIC);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim() && !_events.IsInPhase(PHASE_COSMETIC))
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING) && !_events.IsInPhase(PHASE_COSMETIC))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BEGUILE:
                    DoCastSelf(SPELL_BEGUILE);
                    break;
                case EVENT_MOVE_TO_HOME_POSITION:
                    me->GetMotionMaster()->MoveTargetedHome();
                    break;
                case EVENT_ENSLAVE_GRONN_COSMETIC:
                    if (Creature* gronn = me->FindNearestCreature(NPC_ENSLAVED_GRONN_BRUTE, 30.0f, true))
                    {
                        Position pos = gronn->GetHomePosition();
                        pos.SetOrientation(pos.GetOrientation() + float(M_PI) / 1.5f);

                        if (pos.HasInLine(&me->GetHomePosition(), 15.0f, 0.0f))
                            DoCastSelf(SPELL_ENSLAVE_GRONN_COSMETIC_LEFT);
                        else
                        {
                            pos = gronn->GetHomePosition();
                            pos.SetOrientation(pos.GetOrientation() - float(M_PI) / 1.5f);
                            if (pos.HasInLine(&me->GetHomePosition(), 15.0f, 0.0f))
                                DoCastSelf(SPELL_ENSLAVE_GRONN_COSMETIC_RIGHT);
                        }
                    }
                    break;
                case EVENT_DECEITFUL_BLAST:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 25.0f, true))
                        DoCast(target, SPELL_DECEITFUL_BLAST);

                    if (_events.GetTimeUntilEvent(EVENT_CHAINED_MIND) > 4s)
                        _events.Repeat(1s, 3s);
                    else
                        _events.Repeat(11s, 12s);
                    break;
                case EVENT_CHAINED_MIND:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 25.0f, true))
                        DoCast(target, SPELL_CHAINED_MIND);
                    _events.Repeat(18s, 27s);
                    break;
                default:
                    break;
            }
        }
        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
};

enum BatteredRedDrake
{
    SPELL_NET                               = 79377,
    SPELL_NET_SCRIPT                        = 79374,
    SPELL_BOMBING_RUN_PROTECTION_TRIGGER    = 80364,
    SPELL_EJECT_ALL_PASSENGERS              = 68576,

    EVENT_NET                               = 1,
    EVENT_LIFT_OFF,
    EVENT_PREPARE_BOMBARDMENT,
    EVENT_FLY_BOMBARDMENT,
    EVENT_EJECT_PLAYER,
    EVENT_FLY_AWAY,

    SAY_WHISPER_BOMBARDMENT                 = 0,
    SAY_ANNOUNCE_BOMBARDMENT                = 1
};

// cata_world script_spline_chain_meta 39294: both chains fly at 13 yd/s
float const DrakeSplineVelocity = 13.0f;

// cata_world script_spline_chain_waypoints 39294 chain 1 (the bombing run). The first point is replaced by the drake's
// own position when the spline is launched.
Movement::PointsArray const BombardmentPath =
{
    { -440.7260f, -335.5620f, 268.7340f },
    { -442.3390f, -345.0990f, 277.7250f },
    { -470.4240f, -328.9060f, 297.9020f },
    { -534.6600f, -322.5820f, 301.7900f },
    { -626.2830f, -381.1160f, 288.4290f },
    { -674.8020f, -396.4880f, 322.5090f },
    { -722.1860f, -463.8370f, 306.4540f },
    { -714.2640f, -588.7600f, 331.7320f },
    { -684.1720f, -676.0490f, 301.2160f },
    { -635.1010f, -714.7150f, 302.4540f },
    { -533.9250f, -731.7730f, 291.2870f },
    { -462.1370f, -724.3050f, 288.4540f },
    { -399.8450f, -697.8850f, 292.7040f },
    { -389.7380f, -662.7140f, 301.5370f },
    { -441.8420f, -673.3000f, 293.8700f },
    { -533.5640f, -720.9550f, 297.9540f },
    { -626.3610f, -689.4620f, 311.9820f },
    { -678.4480f, -646.7500f, 322.6480f },
    { -699.4380f, -607.6420f, 314.0930f },
    { -723.5940f, -524.5640f, 308.8710f },
    { -687.9360f, -424.9110f, 291.3430f },
    { -538.7360f, -318.3980f, 292.5930f },
    { -452.2270f, -357.5940f, 276.2040f }
};

// chain 2 (flying off after dropping the rider)
Movement::PointsArray const EscapePath =
{
    { -452.2270f, -357.5940f, 276.2040f },
    { -443.7080f, -350.4720f, 285.9460f },
    { -477.8750f, -344.1840f, 318.8460f },
    { -532.6540f, -296.8020f, 356.0410f },
    { -534.6090f, -281.1750f, 356.0410f }
};

struct npc_grim_batol_battered_red_drake : public VehicleAI
{
    npc_grim_batol_battered_red_drake(Creature* creature) : VehicleAI(creature),
        _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        _events.Reset();
        if (_instance && _instance->GetData(DATA_BATTERED_RED_DRAKE_STATE) != STATE_FREED)
        {
            me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
            _events.ScheduleEvent(EVENT_NET, 1s);
        }
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() != NPC_NET)
            return;

        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->RemoveAurasDueToSpell(SPELL_NET);
        DoCastSelf(SPELL_BOMBING_RUN_PROTECTION_TRIGGER);

        summon->CastSpell(summon, SPELL_NET_SCRIPT);
        summon->DespawnOrUnsummon(3s);

        if (_instance)
            _instance->SetData(DATA_NET_DESTROYED, 0);
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        Player* player = passenger->ToPlayer();
        if (!player)
            return;

        if (apply)
        {
            if (_instance)
                _instance->SetData(DATA_START_BATTERED_RED_DRAKE_DESPAWN_EVENT, IN_PROGRESS);
            me->SetControlled(true, UNIT_STATE_ROOT);

            _playerGuid = player->GetGUID();

            _events.ScheduleEvent(EVENT_PREPARE_BOMBARDMENT, 1s);
            _events.ScheduleEvent(EVENT_LIFT_OFF, 2s);
        }
        else
            me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_NET:
                    DoCastSelf(SPELL_NET);
                    break;
                case EVENT_LIFT_OFF:
                    me->SetCanFly(true);
                    me->SetDisableGravity(true);
                    break;
                case EVENT_PREPARE_BOMBARDMENT:
                    if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
                    {
                        Talk(SAY_WHISPER_BOMBARDMENT, player);
                        Talk(SAY_ANNOUNCE_BOMBARDMENT, player);
                        _events.ScheduleEvent(EVENT_FLY_BOMBARDMENT, 2s);
                    }
                    break;
                case EVENT_FLY_BOMBARDMENT:
                    me->SetControlled(false, UNIT_STATE_ROOT);
                    _events.ScheduleEvent(EVENT_EJECT_PLAYER, LaunchPath(BombardmentPath));
                    break;
                case EVENT_EJECT_PLAYER:
                    DoCastSelf(SPELL_EJECT_ALL_PASSENGERS);
                    _events.ScheduleEvent(EVENT_FLY_AWAY, 2s + 500ms);
                    break;
                case EVENT_FLY_AWAY:
                    LaunchPath(EscapePath);
                    me->DespawnOrUnsummon(6s + 700ms);
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
    InstanceScript* _instance;
    ObjectGuid _playerGuid;

    // Fly the path at the Cata chain velocity; returns how long it takes (at least 1 s).
    Milliseconds LaunchPath(Movement::PointsArray const& path)
    {
        me->GetMotionMaster()->Clear();
        Movement::MoveSplineInit init(me);
        init.MovebyPath(path);
        init.SetFly();
        init.SetVelocity(DrakeSplineVelocity);
        int32 duration = init.Launch();
        return Milliseconds(std::max<int32>(duration, 1000));
    }
};

// 74040, 90904 - Engulfing Flames
class spell_grim_batol_engulfing_flames : public SpellScript
{
    PrepareSpellScript(spell_grim_batol_engulfing_flames);

    void HandleEffect(SpellEffIndex /*effIndex*/)
    {
        if (Creature* creature = GetHitCreature())
            creature->SetRegeneratingHealth(false);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_grim_batol_engulfing_flames::HandleEffect, EFFECT_1,
            SPELL_EFFECT_DUMMY);
    }
};
}

void AddSC_grim_batol()
{
    using namespace GrimBatol;
    RegisterGrimBatolCreatureAI(npc_grim_batol_twilight_beguiler);
    RegisterGrimBatolCreatureAI(npc_grim_batol_battered_red_drake);
    RegisterSpellScript(spell_grim_batol_engulfing_flames);
}
