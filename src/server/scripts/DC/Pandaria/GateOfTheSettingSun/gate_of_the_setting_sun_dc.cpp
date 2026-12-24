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
 * Gate of the Setting Sun (map 962): the fights on the wall, the corners, the lift, the signal flame, the ropes.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/GateOfTheSettingSun/gate_of_the_setting_sun.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_gss_trash_base                 every fighter without spells of its own, both sides
 *   npc_kirkthik_demolisher            creature 56875
 *   npc_kirkthik_wind_shaper           creature 59801
 *   npc_kirkthik_conscript             creature 61213
 *   npc_kirkthik_infiltrator           creatures 56890, 58108, 58109
 *   npc_kirkthik_sapper                creature 56876
 *   npc_kirthik_rager                  creature 59800
 *   npc_krikthik_bombarder             creature 56706
 *   npc_kirthik_glider                 creature 59885
 *   npc_serpents_spine_marksman        creature 56484
 *   npc_great_wall_explosion_target_stalker  creatures 59721, 63991, 63992
 *   npc_great_wall_before_gadok_intro  creatures 56742, 56743, 56745
 *   npc_gss_pandaren_cannoneer         creature 66905
 *   npc_gss_rope, npc_gss_rope_seat    creatures 64710, 64740
 *   vehicle_artillery_to_wall          creature 66904
 *   go_setting_sun_brasier             gameobject 211129
 *   go_gss_lift_lever                  gameobject 211284 (DC)
 *   at_destroy_corner_a, _b, at_before_gadok  area triggers 7332, 7665, 7104
 *   spell_gss_volatile_explosion       109986
 *   spell_gss_sabotage_explosion       107094
 *
 * DC deltas vs LoA:
 *   * A sapper puts his bomb on a player without riding him: 107097 makes the player a vehicle, and its third spell
 *     (107093) is not in the MoP client. The bomb is that of Kip'tilak's Sabotage.
 *   * The fighters find each other by their factions (LoA: a taunt half a second after every reset).
 *   * The rope and the cannon to the wall are handled by script instead of 126553 and 131497, whose targets depend on
 *     the MoP client. The conscript's Resin Burst starts (LoA defines it but never schedules it).
 *   * At most six pandaren gunners at a time run down to the courtyard, and at most 24 in all.
 */

#include "AreaTriggerScript.h"
#include "GameObjectScript.h"
#include "MotionMaster.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "ThreatManager.h"
#include "Vehicle.h"
#include "../pandaria_script_helpers.h"
#include "gate_of_the_setting_sun_dc.h"
#include <cmath>

namespace GateOfTheSettingSun::Wall
{
enum Spells
{
    // The mantid on the wall
    SPELL_THROW_EXPLOSIVES          = 107130,
    SPELL_VOLATILE_MUNITION         = 109986,
    SPELL_WIND_BLAST                = 115418,
    SPELL_GALE_FORCE                = 115421,
    SPELL_RESIN_BURST               = 118787,
    SPELL_RESIN_RESIDUE             = 118795,
    SPELL_CONSCRIPT_FRENZY          = 118777,
    SPELL_SMOKE_BOMB                = 128829,
    SPELL_SAPPER_BOMB               = 107094,
    SPELL_SAVAGE_CLEAVE             = 115436,
    SPELL_ENRAGE                    = 115430,
    SPELL_BOMBARDMENT               = 106729,
    SPELL_FIRE_BOMB                 = 106875,

    // The archers
    SPELL_ARROW                     = 106202,
    SPELL_ARROW_AT_GLIDER           = 115146,

    // The corners
    SPELL_BOULDER_A                 = 124993,
    SPELL_BOULDER_B                 = 114906,
    SPELL_BOULDER_C                 = 125000,
    SPELL_BOULDER_HIT               = 114971,

    SPELL_ROPE_VISUAL               = 126493
};

enum Texts
{
    SAY_TOWER_INTRO                 = 0
};

bool IsPlayersUnit(Unit const* unit)
{
    return unit->IsPlayer() || unit->IsControlledByPlayer();
}

// Mantid and pandaren fight on the wall until players come. Neither side wins alone, and players come first.
struct gss_trash_baseAI : public ScriptedAI
{
    gss_trash_baseAI(Creature* creature) : ScriptedAI(creature), _npcFightHealthPct(urand(92, 96)) { }

    void MoveInLineOfSight(Unit* who) override
    {
        if (who->IsPlayer() && me->IsWithinDistInMap(who, 15.0f) && me->IsValidAttackTarget(who)
            && me->HasReactState(REACT_AGGRESSIVE))
        {
            Unit* victim = me->GetVictim();
            if (victim && !IsPlayersUnit(victim))
            {
                me->GetThreatMgr().ResetAllThreat();
                me->GetThreatMgr().AddThreat(who, 100.0f);
                AttackStart(who);
                return;
            }
        }

        ScriptedAI::MoveInLineOfSight(who);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*school*/) override
    {
        if (attacker && attacker != me && !IsPlayersUnit(attacker)
            && me->HealthBelowPctDamaged(_npcFightHealthPct, damage))
            damage = 0;
    }

protected:
    uint32 _npcFightHealthPct;
};

struct npc_gss_trash_base : public gss_trash_baseAI
{
    npc_gss_trash_base(Creature* creature) : gss_trash_baseAI(creature) { }
};

// 56875 - Krik'thik Demolisher
struct npc_kirkthik_demolisher : public gss_trash_baseAI
{
    enum Events
    {
        EVENT_THROW_EXPLOSIVES      = 1
    };

    npc_kirkthik_demolisher(Creature* creature) : gss_trash_baseAI(creature) { }

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_THROW_EXPLOSIVES, 4s, 8s);
    }

    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() != NPC_VOLATILE_MUNITION)
            return;

        summon->SetReactState(REACT_PASSIVE);
        summon->CastSpell(summon, SPELL_VOLATILE_MUNITION, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (events.ExecuteEvent() == EVENT_THROW_EXPLOSIVES)
        {
            Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 20.0f);
            if (!target)
                target = me->GetVictim();
            me->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
                SPELL_THROW_EXPLOSIVES, false);
            events.ScheduleEvent(EVENT_THROW_EXPLOSIVES, 7s, 10s);
        }

        DoMeleeAttackIfReady();
    }
};

// 59801 - Krik'thik Wind Shaper
struct npc_kirkthik_wind_shaper : public gss_trash_baseAI
{
    enum Events
    {
        EVENT_WIND_BLAST            = 1,
        EVENT_GALE_FORCE
    };

    npc_kirkthik_wind_shaper(Creature* creature) : gss_trash_baseAI(creature) { }

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_WIND_BLAST, 2s);
        events.ScheduleEvent(EVENT_GALE_FORCE, 8s, 12s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (events.ExecuteEvent())
        {
            case EVENT_WIND_BLAST:
                DoCastVictim(SPELL_WIND_BLAST);
                events.ScheduleEvent(EVENT_WIND_BLAST, 4s);
                break;
            case EVENT_GALE_FORCE:
                DoCastSelf(SPELL_GALE_FORCE);
                events.ScheduleEvent(EVENT_GALE_FORCE, 12s, 16s);
                break;
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }
};

// 61213 - Krik'thik Conscript: wounded from the start
struct npc_kirkthik_conscript : public gss_trash_baseAI
{
    enum Events
    {
        EVENT_RESIN_BURST           = 1
    };

    npc_kirkthik_conscript(Creature* creature) : gss_trash_baseAI(creature) { }

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_RESIN_BURST, 5s, 9s);
        me->SetRegeneratingHealth(false);
        me->SetHealth(me->CountPctFromMaxHealth(30));
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*school*/) override
    {
        if (attacker && attacker != me && !IsPlayersUnit(attacker))
        {
            damage = 0;
            return;
        }

        if (me->HealthBelowPctDamaged(15, damage) && !me->HasAura(SPELL_CONSCRIPT_FRENZY))
            DoCastSelf(SPELL_CONSCRIPT_FRENZY, true);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DoCastSelf(SPELL_RESIN_RESIDUE, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (events.ExecuteEvent() == EVENT_RESIN_BURST)
        {
            if (IsPlayersUnit(me->GetVictim()))
                DoCastSelf(SPELL_RESIN_BURST);
            events.ScheduleEvent(EVENT_RESIN_BURST, 9s, 14s);
        }

        DoMeleeAttackIfReady();
    }
};

// 56890, 58108, 58109 - Krik'thik Infiltrator
struct npc_kirkthik_infiltrator : public gss_trash_baseAI
{
    enum Events
    {
        EVENT_SMOKE_BOMB            = 1
    };

    npc_kirkthik_infiltrator(Creature* creature) : gss_trash_baseAI(creature) { }

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_SMOKE_BOMB, 7s, 13s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (events.ExecuteEvent() == EVENT_SMOKE_BOMB)
        {
            DoCastSelf(SPELL_SMOKE_BOMB);
            events.ScheduleEvent(EVENT_SMOKE_BOMB, 7s, 13s);
        }

        DoMeleeAttackIfReady();
    }
};

// 56876 - Krik'thik Sapper: jumps at a player and leaves a bomb that goes off after five seconds
struct npc_kirkthik_sapper : public gss_trash_baseAI
{
    enum Events
    {
        EVENT_SAPPER_BOMB           = 1
    };

    npc_kirkthik_sapper(Creature* creature) : gss_trash_baseAI(creature) { }

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_SAPPER_BOMB, 7s, 13s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (events.ExecuteEvent() == EVENT_SAPPER_BOMB)
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 20.0f, true, true, -SPELL_SAPPER_BOMB))
                me->AddAura(SPELL_SAPPER_BOMB, target);
            events.ScheduleEvent(EVENT_SAPPER_BOMB, 11s, 17s);
        }

        DoMeleeAttackIfReady();
    }
};

// 59800 - Krik'thik Rager
struct npc_kirthik_rager : public gss_trash_baseAI
{
    enum Events
    {
        EVENT_SAVAGE_CLEAVE         = 1
    };

    npc_kirthik_rager(Creature* creature) : gss_trash_baseAI(creature) { }

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_SAVAGE_CLEAVE, 6s);
        _enraged = false;
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        gss_trash_baseAI::DamageTaken(attacker, damage, type, school);

        if (_enraged || !me->HealthBelowPctDamaged(30, damage))
            return;

        _enraged = true;
        DoCastSelf(SPELL_ENRAGE, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (events.ExecuteEvent() == EVENT_SAVAGE_CLEAVE)
        {
            DoCastVictim(SPELL_SAVAGE_CLEAVE);
            events.ScheduleEvent(EVENT_SAVAGE_CLEAVE, 6s, 8s);
        }

        DoMeleeAttackIfReady();
    }

private:
    bool _enraged = false;
};

// 56706 - a Krik'thik Bombardier over Ri'mok's stairs: fire bombs on the way to the signal flame
struct npc_krikthik_bombarder : public ScriptedAI
{
    npc_krikthik_bombarder(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
        me->GetMotionMaster()->MoveRandom(5.0f);
        _bombTimer = urand(1000, 18000);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_BOMBARDMENT && target->GetEntry() == NPC_BOMB_STALKER)
            target->CastSpell(target, SPELL_FIRE_BOMB, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_bombTimer > diff)
        {
            _bombTimer -= diff;
            return;
        }

        // 18 of them throw at 33 places and each fire burns for 10 s: about eight places burn at once. With 4 to 9 s it
        // were fifteen, and in the harder modes nobody lived long enough there to be resurrected.
        _bombTimer = urand(12000, 24000);

        // Ri'mok's fight has enough of its own.
        if (_instance->GetBossState(DATA_RIMOK) == IN_PROGRESS || _instance->IsBossDone(DATA_RIMOK))
            return;

        Creature* stalker = ObjectAccessor::GetCreature(*me, _instance->GetGuidData(DATA_RANDOM_BOMB_STALKER));
        if (stalker && !stalker->HasAura(SPELL_FIRE_BOMB))
            DoCast(stalker, SPELL_BOMBARDMENT, true);
    }

private:
    InstanceScript* _instance;
    uint32 _bombTimer = 0;
};

// 59885 - a Krik'thik Glider flies at the wall. The archers shoot it down, or it is gone after 13 seconds.
struct npc_kirthik_glider : public ScriptedAI
{
    npc_kirthik_glider(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        float const angle = 4.743f;
        me->GetMotionMaster()->MovePoint(0, me->GetPositionX() + 130.0f * std::cos(angle),
            me->GetPositionY() + 130.0f * std::sin(angle), me->GetPositionZ(), FORCED_MOVEMENT_NONE, 10.0f, 0.0f,
            false);
        me->DespawnOrUnsummon(13s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->DespawnOrUnsummon(2s);
    }
};

// 56484 - an archer on the wall
struct npc_serpents_spine_marksman : public ScriptedAI
{
    npc_serpents_spine_marksman(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        _shotTimer = urand(1000, 5000);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*school*/) override
    {
        // Nothing hurts them but the boulder at the second corner. The archers at the first one stay.
        damage = attacker && attacker->GetEntry() == NPC_BLAST_CASTER && me->GetPositionX() > 860.0f
            ? me->GetHealth() : 0;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_shotTimer > diff)
        {
            _shotTimer -= diff;
            return;
        }

        _shotTimer = urand(4000, 7000);
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoCastSelf(roll_chance_i(50) ? SPELL_ARROW : SPELL_ARROW_AT_GLIDER);
    }

private:
    uint32 _shotTimer = 0;
};

// 63992, 59721, 63991 - behind the corners A, B and C of the wall: a catapult outside shoots at them
struct npc_great_wall_explosion_target_stalker : public ScriptedAI
{
    npc_great_wall_explosion_target_stalker(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_HURL_BOULDER)
            return;

        Creature* caster = me->FindNearestCreature(NPC_BLAST_CASTER, 200.0f);
        if (!caster)
            return;

        switch (me->GetEntry())
        {
            case NPC_BLAST_TARGET_A:
                caster->CastSpell(me, SPELL_BOULDER_A, true);
                caster->CastSpell(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), SPELL_BOULDER_HIT,
                    false);
                break;
            case NPC_BLAST_TARGET_B:
                caster->CastSpell(me, SPELL_BOULDER_B, true);
                break;
            case NPC_BLAST_TARGET_C:
                caster->CastSpell(me, SPELL_BOULDER_C, true);
                break;
            default:
                break;
        }
    }
};

// 56742, 56743, 56745 - two defenders and a trainee below the tower. After Ri'mok's death the first of them sends the
// gunners down to the courtyard.
struct npc_great_wall_before_gadok_intro : public ScriptedAI
{
    enum Events
    {
        EVENT_TALK                  = 1,
        EVENT_RUN,
        EVENT_GUNNER_LEFT,
        EVENT_GUNNER_RIGHT
    };

    npc_great_wall_before_gadok_intro(Creature* creature) : ScriptedAI(creature), _summons(creature),
        _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        if (me->GetEntry() == NPC_SPINE_DEFENDER_A && _instance->IsBossDone(DATA_RIMOK))
            DoAction(ACTION_CANNONEERS);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void DoAction(int32 action) override
    {
        if (action == ACTION_INTRO)
        {
            switch (me->GetEntry())
            {
                case NPC_SPINE_DEFENDER_A:
                    events.ScheduleEvent(EVENT_TALK, 3s);
                    break;
                case NPC_SPINE_DEFENDER_B:
                    events.ScheduleEvent(EVENT_TALK, 8s);
                    break;
                case NPC_SPINE_TRAINEE:
                    events.ScheduleEvent(EVENT_TALK, 12s);
                    events.ScheduleEvent(EVENT_RUN, 14s);
                    break;
                default:
                    break;
            }
        }
        else if (action == ACTION_CANNONEERS)
        {
            events.RescheduleEvent(EVENT_GUNNER_LEFT, 2s, 8s);
            events.RescheduleEvent(EVENT_GUNNER_RIGHT, 2s, 8s);
        }
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_TALK:
                    DCPandaria::SayIfText(me, SAY_TOWER_INTRO);
                    break;
                case EVENT_RUN:
                    // Off to the signal flame, and into the mantid
                    DCPandariaGSS::FollowPoints(me,
                    {
                        { 1233.13f, 2304.80f, 388.15f }, { 1240.63f, 2304.55f, 388.15f },
                        { 1248.13f, 2304.55f, 383.65f }, { 1253.13f, 2304.30f, 381.65f },
                        { 1259.13f, 2299.80f, 381.90f }, { 1264.63f, 2309.05f, 381.90f },
                        { 1271.63f, 2298.80f, 382.15f }
                    }, FORCED_MOVEMENT_RUN);
                    me->DespawnOrUnsummon(12s);
                    break;
                case EVENT_GUNNER_LEFT:
                    if (SendGunner(roll_chance_i(50) ? 2336.8f : 2333.0f, 4.71f, ACTION_RUN_LEFT))
                        events.ScheduleEvent(EVENT_GUNNER_LEFT, 8s, 14s);
                    break;
                case EVENT_GUNNER_RIGHT:
                    if (SendGunner(roll_chance_i(50) ? 2272.6f : 2276.0f, 1.57f, ACTION_RUN_RIGHT))
                        events.ScheduleEvent(EVENT_GUNNER_RIGHT, 8s, 14s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    // False when enough of them have gone.
    bool SendGunner(float y, float orientation, int32 action)
    {
        if (_gunnersSent >= 24)
            return false;

        if (_summons.size() >= 6)
            return true;

        Position const pos = { frand(1190.0f, 1200.0f), y, 388.25f, orientation };
        if (Creature* gunner = me->SummonCreature(NPC_CANNONEER, pos, TEMPSUMMON_TIMED_DESPAWN,
            60 * IN_MILLISECONDS))
        {
            ++_gunnersSent;
            DCPandariaGSS::SendAction(gunner, action);
        }

        return true;
    }

    SummonList _summons;
    InstanceScript* _instance;
    uint32 _gunnersSent = 0;
};

// 66905 - a pandaren gunner: along the wall, down through the broken corner in two jumps, on to the courtyard
struct npc_gss_pandaren_cannoneer : public ScriptedAI
{
    enum Events
    {
        EVENT_CHECK                 = 1,
        EVENT_NEXT_STEP
    };

    enum Points
    {
        POINT_LEDGE                 = 1,
        POINT_ROOF
    };

    enum class Step : uint8
    {
        OnTheWall,
        ToLedge,
        ToRoof,
        Below
    };

    npc_gss_pandaren_cannoneer(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_RUN_LEFT && action != ACTION_RUN_RIGHT)
            return;

        _left = action == ACTION_RUN_LEFT;
        events.ScheduleEvent(EVENT_NEXT_STEP, 2s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != EFFECT_MOTION_TYPE || (id != POINT_LEDGE && id != POINT_ROOF))
            return;

        events.RescheduleEvent(EVENT_NEXT_STEP, 100ms);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            if (eventId == EVENT_NEXT_STEP)
                NextStep();
            else if (DCPandariaGSS::IsFollowingPoints(me))
                events.ScheduleEvent(EVENT_CHECK, 500ms);
            else if (_step == Step::Below)
                me->DespawnOrUnsummon(1ms);
            else
                events.ScheduleEvent(EVENT_NEXT_STEP, 1ms);
        }
    }

private:
    void NextStep()
    {
        switch (_step)
        {
            case Step::OnTheWall:
                _step = Step::ToLedge;
                if (_left)
                    DCPandariaGSS::FollowPoints(me,
                    {
                        { 1188.12f, 2319.76f, 388.16f }, { 1178.50f, 2313.40f, 388.24f },
                        { 1168.85f, 2305.60f, 388.11f }, { 1150.94f, 2306.34f, 388.07f },
                        { 1140.85f, 2311.23f, 381.25f }, { 1124.93f, 2312.64f, 381.58f },
                        { 1111.43f, 2311.04f, 381.56f }, { 1098.46f, 2311.51f, 381.56f },
                        { 1088.49f, 2317.63f, 381.23f }, { 1080.30f, 2312.15f, 381.05f }
                    }, FORCED_MOVEMENT_RUN);
                else
                    DCPandariaGSS::FollowPoints(me,
                    {
                        { 1176.13f, 2302.67f, 388.15f }, { 1168.97f, 2303.12f, 388.11f },
                        { 1150.59f, 2301.95f, 388.06f }, { 1132.36f, 2299.89f, 381.54f },
                        { 1113.76f, 2300.00f, 381.58f }, { 1102.58f, 2299.81f, 381.55f },
                        { 1096.03f, 2296.81f, 381.43f }, { 1091.09f, 2296.20f, 381.05f }
                    }, FORCED_MOVEMENT_RUN);
                events.ScheduleEvent(EVENT_CHECK, 1s);
                break;
            case Step::ToLedge:
                _step = Step::ToRoof;
                if (_left)
                    me->GetMotionMaster()->MoveJump(1085.26f, 2304.05f, 361.19f, 15.0f, 15.0f, POINT_LEDGE);
                else
                    me->GetMotionMaster()->MoveJump(1079.03f, 2298.70f, 364.22f, 15.0f, 17.0f, POINT_LEDGE);
                break;
            case Step::ToRoof:
                _step = Step::Below;
                me->GetMotionMaster()->MoveJump(_left ? 1090.68f : 1093.57f, _left ? 2315.01f : 2310.65f, 330.81f,
                    15.0f, 21.0f, POINT_ROOF);
                break;
            case Step::Below:
                if (_left)
                    DCPandariaGSS::FollowPoints(me,
                    {
                        { 1092.34f, 2275.80f, 330.81f }, { 1091.54f, 2260.02f, 329.41f },
                        { 1090.71f, 2251.69f, 323.67f }, { 1091.10f, 2244.62f, 318.80f },
                        { 1091.06f, 2225.08f, 314.28f }, { 1086.46f, 2219.05f, 314.27f },
                        { 1059.33f, 2221.60f, 311.21f }, { 1047.21f, 2223.29f, 311.16f },
                        { 1038.68f, 2223.45f, 305.31f }, { 1032.52f, 2223.50f, 299.21f },
                        { 1034.60f, 2238.99f, 296.23f }, { 1055.56f, 2246.69f, 296.23f }
                    }, FORCED_MOVEMENT_RUN);
                else
                    DCPandariaGSS::FollowPoints(me,
                    {
                        { 1094.24f, 2264.52f, 330.80f }, { 1094.35f, 2259.94f, 329.36f },
                        { 1094.42f, 2256.96f, 327.30f }, { 1094.25f, 2248.53f, 321.54f },
                        { 1094.15f, 2239.34f, 315.16f }, { 1093.65f, 2226.18f, 314.27f },
                        { 1079.10f, 2214.84f, 314.28f }, { 1064.37f, 2214.70f, 311.14f },
                        { 1047.55f, 2216.68f, 311.09f }, { 1038.17f, 2215.88f, 304.78f },
                        { 1028.65f, 2217.19f, 296.23f }, { 1022.74f, 2223.58f, 296.23f },
                        { 1025.12f, 2236.53f, 296.23f }, { 1050.47f, 2251.89f, 296.23f }
                    }, FORCED_MOVEMENT_RUN);
                events.ScheduleEvent(EVENT_CHECK, 1s);
                break;
            default:
                break;
        }
    }

    Step _step = Step::OnTheWall;
    bool _left = true;
};

// 64710 - a rope from the wall down to the courtyard, usable when Ri'mok is dead
struct npc_gss_rope : public ScriptedAI
{
    npc_gss_rope(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
        LetDown(_instance->IsBossDone(DATA_RIMOK));
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }

    void DoAction(int32 action) override
    {
        if (action == ACTION_ROPE_DOWN)
            LetDown(true);
    }

    bool BeforeSpellClick(Unit* clicker) override
    {
        if (!clicker->IsPlayer() || clicker->GetVehicle() || !_instance->IsBossDone(DATA_RIMOK))
            return false;

        Position pos = { me->GetPositionX() + 1.85f * std::cos(me->GetOrientation()),
            me->GetPositionY() + 1.85f * std::sin(me->GetOrientation()), 382.26f, 3.10f };
        if (Creature* seat = me->SummonCreature(NPC_ROPE_SEAT, pos, TEMPSUMMON_TIMED_DESPAWN, 20 * IN_MILLISECONDS))
            clicker->EnterVehicle(seat, 0);

        // The script has done all of it.
        return false;
    }

private:
    void LetDown(bool usable)
    {
        DCPandariaGSS::SetClickable(me, usable);
        if (usable)
            DoCastSelf(SPELL_ROPE_VISUAL, true);
    }

    InstanceScript* _instance;
};

// 64740 - the seat that glides down along the rope
struct npc_gss_rope_seat : public ScriptedAI
{
    enum Events
    {
        EVENT_ARRIVED               = 1
    };

    enum Points
    {
        POINT_COURTYARD             = 1
    };

    npc_gss_rope_seat(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void PassengerBoarded(Unit* /*passenger*/, int8 /*seatId*/, bool apply) override
    {
        if (!apply)
        {
            me->DespawnOrUnsummon(1s);
            return;
        }

        me->GetMotionMaster()->MovePoint(POINT_COURTYARD, me->GetPositionX(), me->GetPositionY(),
            me->GetPositionZ() - 68.0f, FORCED_MOVEMENT_NONE, 10.0f, 0.0f, false);
        events.ScheduleEvent(EVENT_ARRIVED, 9s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_COURTYARD)
            events.RescheduleEvent(EVENT_ARRIVED, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (events.ExecuteEvent() != EVENT_ARRIVED)
            return;

        Position const place = { me->GetPositionX() + 8.0f, me->GetPositionY(), 296.3f, 0.0f };
        if (Vehicle* vehicle = me->GetVehicleKit())
            if (Unit* passenger = vehicle->GetPassenger(0))
                passenger->ExitVehicle(&place);
        me->DespawnOrUnsummon(1s);
    }
};

// 66904 - a cannon in the courtyard: shoots a player back up to the ropes on the wall.
struct vehicle_artillery_to_wall : public ScriptedAI
{
    enum Events
    {
        EVENT_SHOOT                 = 1,
        EVENT_LAND
    };

    vehicle_artillery_to_wall(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    bool BeforeSpellClick(Unit* clicker) override
    {
        return clicker->IsPlayer() && _instance->GetData(DATA_ARTILLERY) == NOT_STARTED;
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (!apply)
            return;

        _passengerGUID = passenger->GetGUID();
        events.RescheduleEvent(EVENT_SHOOT, 1s);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        switch (events.ExecuteEvent())
        {
            case EVENT_SHOOT:
                if (Vehicle* vehicle = me->GetVehicleKit())
                    if (Unit* passenger = vehicle->GetPassenger(0))
                    {
                        passenger->ExitVehicle();
                        events.ScheduleEvent(EVENT_LAND, 200ms);
                    }
                break;
            case EVENT_LAND:
                if (Player* player = ObjectAccessor::GetPlayer(*me, _passengerGUID))
                    if (player->IsAlive() && !player->GetVehicle())
                        player->NearTeleportTo(836.1f, 2304.5f, 381.7f, 0.0f);
                break;
            default:
                break;
        }
    }

private:
    InstanceScript* _instance;
    ObjectGuid _passengerGUID;
};

// 211129 - the Signal Flame at the head of Ri'mok's stairs
class go_setting_sun_brasier : public GameObjectScript
{
public:
    go_setting_sun_brasier() : GameObjectScript("go_setting_sun_brasier") { }

    bool OnGossipHello(Player* /*player*/, GameObject* go) override
    {
        if (InstanceScript* instance = go->GetInstanceScript())
            instance->SetData(DATA_BRAZIER, DONE);

        return true;
    }
};

// 211284 - the levers of the lift, one above and one below
class go_gss_lift_lever : public GameObjectScript
{
public:
    go_gss_lift_lever() : GameObjectScript("go_gss_lift_lever") { }

    bool OnGossipHello(Player* /*player*/, GameObject* go) override
    {
        if (InstanceScript* instance = go->GetInstanceScript())
            instance->SetData(DATA_LIFT, DONE);

        // The lever itself moves as usual.
        return false;
    }
};

// 7332, 7665, 7104 - the two corners of the wall and the way into the tower
template <uint32 DATA>
class at_gss_place : public AreaTriggerScript
{
public:
    at_gss_place(char const* name) : AreaTriggerScript(name) { }

    bool OnTrigger(Player* player, AreaTrigger const* /*trigger*/) override
    {
        if (InstanceScript* instance = player->GetInstanceScript())
            instance->SetData(DATA, DONE);

        return false;
    }
};

// 109986 - Volatile Munitions: the thrown explosive goes off after four seconds.
class spell_gss_volatile_explosion : public AuraScript
{
    PrepareAuraScript(spell_gss_volatile_explosion);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MUNITION_EXPLOSION });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
            GetTarget()->CastSpell(GetTarget(), SPELL_MUNITION_EXPLOSION, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_gss_volatile_explosion::HandleRemove, EFFECT_0,
            SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 107094 - Sabotage of a sapper
class spell_gss_sabotage_explosion : public AuraScript
{
    PrepareAuraScript(spell_gss_sabotage_explosion);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SABOTAGE_BLAST });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        if (Unit* caster = GetCaster())
            if (caster->IsAlive())
                caster->CastSpell(GetTarget(), SPELL_SABOTAGE_BLAST, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_gss_sabotage_explosion::HandleRemove, EFFECT_0,
            SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};
}

void AddSC_gate_of_the_setting_sun_dc()
{
    using namespace GateOfTheSettingSun;
    using namespace GateOfTheSettingSun::Wall;
    RegisterGSSCreatureAI(npc_gss_trash_base);
    RegisterGSSCreatureAI(npc_kirkthik_demolisher);
    RegisterGSSCreatureAI(npc_kirkthik_wind_shaper);
    RegisterGSSCreatureAI(npc_kirkthik_conscript);
    RegisterGSSCreatureAI(npc_kirkthik_infiltrator);
    RegisterGSSCreatureAI(npc_kirkthik_sapper);
    RegisterGSSCreatureAI(npc_kirthik_rager);
    RegisterGSSCreatureAI(npc_krikthik_bombarder);
    RegisterGSSCreatureAI(npc_kirthik_glider);
    RegisterGSSCreatureAI(npc_serpents_spine_marksman);
    RegisterGSSCreatureAI(npc_great_wall_explosion_target_stalker);
    RegisterGSSCreatureAI(npc_great_wall_before_gadok_intro);
    RegisterGSSCreatureAI(npc_gss_pandaren_cannoneer);
    RegisterGSSCreatureAI(npc_gss_rope);
    RegisterGSSCreatureAI(npc_gss_rope_seat);
    RegisterGSSCreatureAI(vehicle_artillery_to_wall);
    new go_setting_sun_brasier();
    new go_gss_lift_lever();
    new at_gss_place<DATA_CORNER_A>("at_destroy_corner_a");
    new at_gss_place<DATA_CORNER_B>("at_destroy_corner_b");
    new at_gss_place<DATA_BEFORE_GADOK>("at_before_gadok");
    RegisterSpellScript(spell_gss_volatile_explosion);
    RegisterSpellScript(spell_gss_sabotage_explosion);
}
