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
 * Throne of Thunder (map 1098): Jin'rokh the Breaker.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/ThroneOfThunder/boss_jinrokh.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_jinrokh                       creature 69465
 *   npc_jinrokh_focused_lightning      creature 69593
 *   npc_jinrokh_lightning_fissure      creature 69609
 *   npc_jinrokh_conductive_water       creature 69469
 *   npc_jinrokh_lightning_strike       creature 69676 (heroic)
 *   npc_jinrokh_strike_charge          creature 69344 (heroic)
 *   spell_jinrokh_lightning_storm      spell 137313
 *   spell_jinrokh_ionization           spell 138732 (heroic)
 *
 * The fight: Jin'rokh throws his victim at one of the four statues of the hall; it breaks and a pool of conductive
 * water spreads from it. Who stands in it does more damage and takes more of the lightning. Balls of lightning follow a
 * player and burst: outside the water they leave a fissure in the floor, inside they hit everybody in the pool. Every
 * ninety seconds he calls a storm in the middle of the hall, and the pools there are get electrified for good.
 *
 * DC deltas vs LoA:
 *   * The thrown player flies by a jump instead of a ride on a vehicle, and lands in front of the statue.
 *   * The creatures of the fight work out who stands in a pool, in a fissure or in the way of a ball themselves. LoA
 *     had seventeen spell scripts and one area trigger for it. The statues (69467) are scenery and need no script.
 *   * Static Wound: every blow of Jin'rokh on its holder strikes the raid with 2,000 (MoP's scale) per stack, the
 *     holder with three times that. LoA took 20,000 per stack for everybody, ten players dead with the third blow.
 *   * Bots do not walk out of anything. What a player has to avoid takes at most a part of a bot's health, a ball that
 *     follows a bot causes no implosion, and an electrified pool hurts bots a little only.
 *   * A ball bursts after 45 seconds at the latest; there are never more than twelve fissures.
 *   * Heroic: Ionization has no cast bar. It goes off when it runs out or is dispelled, not when its holder dies.
 */

#include "Creature.h"
#include "EventMap.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "throne_of_thunder_dc.h"
#include <array>
#include <bitset>
#include <list>

using namespace ThroneOfThunder;
using namespace DCPandariaToT;

namespace
{
enum JinrokhSpells
{
    SPELL_STATIC_BURST              = 137162,
    SPELL_STATIC_WOUND              = 138349,
    SPELL_STATIC_WOUND_DAMAGE       = 138389,

    SPELL_FOCUSED_LIGHTNING         = 137399,
    SPELL_LIGHTNING_PASSING         = 137423,       // whoever the ball rolls over
    SPELL_LIGHTNING_DETONATION      = 137374,
    SPELL_LIGHTNING_VIOLENT         = 138990,       // in an electrified pool
    SPELL_LIGHTNING_CONDUCTION      = 137530,
    SPELL_IMPLOSION                 = 137507,

    SPELL_FISSURE_VISUAL            = 137480,
    SPELL_FISSURE_DAMAGE            = 137485,
    SPELL_FISSURE_CONDUCTION        = 138133,

    SPELL_THROW_SILENCE             = 137161,
    SPELL_THROW_DAMAGE              = 137370,
    SPELL_THROW_AREA_DAMAGE         = 137167,
    SPELL_THROW_STUN                = 137371,
    SPELL_WATERFALL                 = 137340,

    SPELL_WATER_VISUAL              = 137277,
    SPELL_WATER_ELECTRIFIED_VISUAL  = 137978,
    SPELL_FLUIDITY                  = 138002,
    SPELL_CONDUCTIVE_WATERS         = 138470,
    SPELL_ELECTRIFIED_WATERS        = 138006,

    SPELL_LIGHTNING_STORM           = 137313,
    SPELL_LIGHTNING_STORM_DAMAGE    = 137261,
    SPELL_STORM_VISUAL              = 138568,

    // Heroic
    SPELL_IONIZATION                = 138732,
    SPELL_IONIZATION_DAMAGE         = 138733,
    SPELL_STRIKE_WARNING            = 138299,
    SPELL_STRIKE_EXPLOSION          = 137647,
    SPELL_STRIKE_CHARGE_VISUAL      = 137966,
    SPELL_LIGHTNING_DIFFUSION       = 137905
};

enum JinrokhTexts
{
    TALK_INTRO                      = 0,
    TALK_AGGRO                      = 1,
    TALK_STATIC_BURST               = 2,
    TALK_THUNDERING_THROW           = 3,
    TALK_LIGHTNING_STORM            = 4,
    TALK_FOCUSED_LIGHTNING          = 5,
    TALK_SLAY                       = 9,
    TALK_BERSERK                    = 10,
    TALK_DEATH                      = 11
};

enum JinrokhEvents
{
    EVENT_STATIC_BURST              = 1,
    EVENT_FOCUSED_LIGHTNING,
    EVENT_THUNDERING_THROW,
    EVENT_LIGHTNING_STORM,
    EVENT_IONIZATION,

    // They go on during a cast
    EVENT_CHECK_ROOM,
    EVENT_BERSERK,
    EVENT_WOUND_FADES,
    EVENT_BALL_LEAVES,
    EVENT_THROWN_LANDS,
    EVENT_WATERFALL,
    EVENT_WATER_RISES,
    EVENT_STORM_TIMEOUT,
    EVENT_STORM_TICK,
    EVENT_STORM_OVER,

    // Before the fight
    EVENT_INTRO_THROW,
    EVENT_INTRO_LANDED
};

enum JinrokhMisc
{
    POINT_CENTER                    = 1948,
    DATA_POOL_RADIUS                = 1,
    DATA_POOL_ELECTRIFIED           = 2,
    STATUE_COUNT                    = 4,
    MAX_FISSURES                    = 12,
    STORM_TICKS                     = 15
};

Position const Center               = { 5892.16f, 6263.58f, 124.70f, 0.0f };
float const RoomRadius              = 95.0f;
Position const StormCallerPlace     = { 5899.00f, 6277.47f, 125.11f, 4.24f };
Position const StormCallerThrown    = { 5891.75f, 6410.02f, 124.02f, 4.76f };

// What a stack of Static Wound does with a blow, in MoP's numbers.
float const WoundPerStack           = 2000.0f;
float const WoundPerStackHeroic     = 2600.0f;
float const IonizationDamage        = 450000.0f;

struct StatuePlace
{
    uint32 Statue;
    Position Pool;
};

std::array<StatuePlace, STATUE_COUNT> const Statues =
{{
    { DATA_MOGU_STATUE_1, { 5864.49f, 6290.63f, 124.03f, 5.51f } },
    { DATA_MOGU_STATUE_2, { 5865.24f, 6236.74f, 124.03f, 0.77f } },
    { DATA_MOGU_STATUE_3, { 5918.49f, 6236.85f, 124.03f, 2.36f } },
    { DATA_MOGU_STATUE_4, { 5917.63f, 6289.48f, 124.03f, 3.93f } }
}};

bool IsFightOn(Creature* creature)
{
    InstanceScript* instance = creature->GetInstanceScript();
    return instance && instance->GetBossState(DATA_JINROKH) == IN_PROGRESS;
}

// The pool the unit stands in; an electrified one before others.
Creature* FindPool(WorldObject const* object)
{
    std::list<Creature*> pools;
    object->GetCreatureListWithEntryInGrid(pools, NPC_CONDUCTIVE_WATER, 45.0f);
    Creature* found = nullptr;
    for (Creature* pool : pools)
        if (pool->IsAlive() && pool->IsAIEnabled
            && object->GetExactDist2d(pool) <= float(pool->AI()->GetData(DATA_POOL_RADIUS)))
        {
            found = pool;
            if (pool->AI()->GetData(DATA_POOL_ELECTRIFIED))
                break;
        }

    return found;
}

std::vector<Player*> PlayersInPool(Creature* pool)
{
    return GetFighters(pool->GetMap(), pool->GetPosition(), float(pool->AI()->GetData(DATA_POOL_RADIUS)));
}
}

struct boss_jinrokh : public BossAI
{
    boss_jinrokh(Creature* creature) : BossAI(creature, DATA_JINROKH) { }

    void Reset() override
    {
        _Reset();
        _roomEvents.Reset();
        _broken.reset();
        _thrownGuid.Clear();
        _ballTargetGuid.Clear();
        _woundedGuid.Clear();
        _inStorm = false;
        _stormTicks = 0;
        _statue = STATUE_COUNT;
        me->SetReactState(REACT_AGGRESSIVE);
        for (StatuePlace const& place : Statues)
            instance->HandleGameObject(place.Statue, false);

        ClearPlayers();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        if (!me->IsEngaged())
            return;

        _introEvents.Reset();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DCPandaria::SayIfText(me, TALK_AGGRO);
        events.ScheduleEvent(EVENT_STATIC_BURST, 13s);
        events.ScheduleEvent(EVENT_FOCUSED_LIGHTNING, 7500ms);
        events.ScheduleEvent(EVENT_THUNDERING_THROW, 30s);
        events.ScheduleEvent(EVENT_LIGHTNING_STORM, 90s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_IONIZATION, 60s);

        _roomEvents.ScheduleEvent(EVENT_CHECK_ROOM, 2s);
        _roomEvents.ScheduleEvent(EVENT_WOUND_FADES, 3s);
        _roomEvents.ScheduleEvent(EVENT_BERSERK, 365s);
    }

    void JustSummoned(Creature* summon) override
    {
        // None of them fights by itself, so they are not sent into combat.
        summons.Summon(summon);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, TALK_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DCPandaria::SayIfText(me, TALK_DEATH);
        _JustDied();
        _roomEvents.Reset();
        ClearPlayers();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void DamageDealt(Unit* victim, uint32& /*damage*/, DamageEffectType type, SpellSchoolMask /*school*/) override
    {
        if (type == DIRECT_DAMAGE && victim->IsPlayer() && HasAuraFor(victim, SPELL_STATIC_WOUND))
            _woundedGuid = victim->GetGUID();
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_START_INTRO || _introDone || me->IsEngaged())
            return;

        _introDone = true;
        me->setActive(true);
        if (Creature* caller = me->SummonCreature(NPC_STORM_CALLER_DOOR, StormCallerPlace, TEMPSUMMON_TIMED_DESPAWN,
            20000))
        {
            MakeProp(caller);
            _callerGuid = caller->GetGUID();
        }

        me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK1H);
        _introEvents.ScheduleEvent(EVENT_INTRO_THROW, 5s);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == EFFECT_MOTION_TYPE && pointId == POINT_CENTER && _inStorm)
            _roomEvents.RescheduleEvent(EVENT_STORM_TIMEOUT, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _introEvents.Update(diff);
        while (uint32 eventId = _introEvents.ExecuteEvent())
            ExecuteIntroEvent(eventId);

        if (!UpdateVictim())
            return;

        _roomEvents.Update(diff);
        while (uint32 eventId = _roomEvents.ExecuteEvent())
        {
            ExecuteRoomEvent(eventId);
            if (!me->IsEngaged())
                return;
        }

        if (_woundedGuid)
            StrikeThroughWound();

        if (_inStorm)
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (_inStorm || me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_STATIC_BURST:
                if (Unit* victim = me->GetVictim())
                {
                    DCPandaria::SayIfText(me, TALK_STATIC_BURST);
                    DoCast(victim, SPELL_STATIC_BURST);
                    Wound(victim);
                }

                events.Repeat(22s);
                break;
            case EVENT_FOCUSED_LIGHTNING:
                if (Player* target = PickFarFighter(me, Center, RoomRadius))
                {
                    DCPandaria::SayIfText(me, TALK_FOCUSED_LIGHTNING);
                    DoCast(target, SPELL_FOCUSED_LIGHTNING);
                    _ballTargetGuid = target->GetGUID();
                    _roomEvents.RescheduleEvent(EVENT_BALL_LEAVES, 1100ms);
                }

                events.Repeat(11s);
                break;
            case EVENT_THUNDERING_THROW:
                ThrowVictim();
                break;
            case EVENT_LIGHTNING_STORM:
                StartStorm();
                break;
            case EVENT_IONIZATION:
                for (Player* player : GetFighters(me->GetMap(), Center, RoomRadius))
                    if (!IsTank(player) && player != me->GetVictim())
                        me->AddAura(SpellFor(me, SPELL_IONIZATION), player);

                events.Repeat(90s);
                break;
            default:
                break;
        }
    }

private:
    void ExecuteIntroEvent(uint32 eventId)
    {
        Creature* caller = ObjectAccessor::GetCreature(*me, _callerGuid);
        switch (eventId)
        {
            case EVENT_INTRO_THROW:
                DCPandaria::SayIfText(me, TALK_INTRO);
                me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
                if (caller)
                    caller->GetMotionMaster()->MoveJump(StormCallerThrown, 60.0f, 20.0f);

                _introEvents.ScheduleEvent(EVENT_INTRO_LANDED, 2500ms);
                break;
            case EVENT_INTRO_LANDED:
                if (caller)
                    caller->KillSelf();

                me->setActive(false);
                break;
            default:
                break;
        }
    }

    void ExecuteRoomEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_CHECK_ROOM:
                if (!me->IsWithinDist2d(&Center, RoomRadius) || IsWipe(me->GetMap(), Center, RoomRadius))
                {
                    EnterEvadeMode(EVADE_REASON_BOUNDARY);
                    return;
                }

                _roomEvents.Repeat(2s);
                break;
            case EVENT_BERSERK:
                DCPandaria::SayIfText(me, TALK_BERSERK);
                DoCastSelf(SPELL_BERSERK, true);
                break;
            case EVENT_WOUND_FADES:
                for (Player* player : GetFighters(me->GetMap(), Center, RoomRadius))
                    if (Aura* wound = GetAuraFor(player, SPELL_STATIC_WOUND))
                        wound->ModStackAmount(-1);

                _roomEvents.Repeat(3s);
                break;
            case EVENT_BALL_LEAVES:
                ReleaseBall();
                break;
            case EVENT_THROWN_LANDS:
                LandThrown();
                break;
            case EVENT_WATERFALL:
                if (_statue < STATUE_COUNT)
                    if (Creature* spout = FindSpout(Statues[_statue].Pool))
                        spout->CastSpell(spout, SPELL_WATERFALL, true);
                break;
            case EVENT_WATER_RISES:
                if (_statue < STATUE_COUNT)
                {
                    me->SummonCreature(NPC_CONDUCTIVE_WATER, Statues[_statue].Pool);
                    if (Creature* spout = FindSpout(Statues[_statue].Pool))
                        spout->RemoveAurasDueToSpell(SPELL_WATERFALL);

                    _statue = STATUE_COUNT;
                }
                break;
            case EVENT_STORM_TIMEOUT:
                CallStorm();
                break;
            case EVENT_STORM_TICK:
                StormTick();
                break;
            case EVENT_STORM_OVER:
                _inStorm = false;
                me->SetReactState(REACT_AGGRESSIVE);
                if (Unit* victim = me->GetVictim())
                    AttackStart(victim);
                break;
            default:
                break;
        }
    }

    // Static Wound

    void Wound(Unit* victim)
    {
        Aura* wound = GetAuraFor(victim, SPELL_STATIC_WOUND);
        uint8 const stacks = std::min<uint8>((wound ? wound->GetStackAmount() : 0) + 10, 30);
        if (!wound)
            wound = me->AddAura(SpellFor(me, SPELL_STATIC_WOUND), victim);

        if (wound)
        {
            wound->SetStackAmount(stacks);
            wound->SetDuration(95000);
        }
    }

    void StrikeThroughWound()
    {
        Player* holder = ObjectAccessor::GetPlayer(*me, _woundedGuid);
        _woundedGuid.Clear();
        Aura* wound = holder ? GetAuraFor(holder, SPELL_STATIC_WOUND) : nullptr;
        if (!wound)
            return;

        int32 const damage = Scaled((IsHeroic() ? WoundPerStackHeroic : WoundPerStack) * wound->GetStackAmount());
        for (Player* player : GetFighters(me->GetMap(), Center, RoomRadius))
            StrikeFor(me, player, SPELL_STATIC_WOUND_DAMAGE, player == holder ? damage * 3 : damage);
    }

    // Focused Lightning

    void ReleaseBall()
    {
        Player* target = ObjectAccessor::GetPlayer(*me, _ballTargetGuid);
        if (!target || !target->IsAlive())
            return;

        Position const place = PointFrom(me->GetPosition(), 10.0f, me->GetAngle(target));
        if (Creature* ball = me->SummonCreature(NPC_FOCUSED_LIGHTNING, place, TEMPSUMMON_TIMED_DESPAWN, 60000))
            ball->AI()->SetGUID(target->GetGUID());
    }

    // Thundering Throw

    void ThrowVictim()
    {
        Unit* victim = me->GetVictim();
        if (!victim || !victim->IsPlayer())
            return;

        uint8 farthest = STATUE_COUNT;
        for (uint8 i = 0; i < STATUE_COUNT; ++i)
            if (!_broken.test(i) && (farthest == STATUE_COUNT
                || me->GetExactDist2d(&Statues[i].Pool) > me->GetExactDist2d(&Statues[farthest].Pool)))
                farthest = i;

        if (farthest == STATUE_COUNT)
            return;

        DCPandaria::SayIfText(me, TALK_THUNDERING_THROW);
        _broken.set(farthest);
        _statue = farthest;
        _thrownGuid = victim->GetGUID();

        float const speed = 45.0f;
        Position const& goal = Statues[farthest].Pool;
        float const distance = victim->GetExactDist2d(&goal);
        me->AddAura(SPELL_THROW_SILENCE, victim);
        victim->GetMotionMaster()->MoveJump(goal, speed, 25.0f);
        me->GetThreatMgr().ResetThreat(victim);

        Milliseconds const flight = Milliseconds(uint32(distance / speed * 1000.0f) + 200);
        _roomEvents.RescheduleEvent(EVENT_THROWN_LANDS, flight);
        _roomEvents.RescheduleEvent(EVENT_WATERFALL, flight + 1s);
        _roomEvents.RescheduleEvent(EVENT_WATER_RISES, flight + 4s);
    }

    void LandThrown()
    {
        if (_statue < STATUE_COUNT)
            instance->HandleGameObject(Statues[_statue].Statue, true);

        Player* thrown = ObjectAccessor::GetPlayer(*me, _thrownGuid);
        _thrownGuid.Clear();
        if (!thrown)
            return;

        thrown->RemoveAurasDueToSpell(SPELL_THROW_SILENCE);
        if (!thrown->IsAlive())
            return;

        for (Player* player : GetFighters(me->GetMap(), thrown->GetPosition(), 8.0f))
            if (player != thrown)
                StrikeSparing(me, player, SPELL_THROW_AREA_DAMAGE);

        me->AddAura(SPELL_THROW_STUN, thrown);
        StrikeSparing(me, thrown, SPELL_THROW_DAMAGE, 60);
    }

    Creature* FindSpout(Position const& pool) const
    {
        std::list<Creature*> spouts;
        me->GetCreatureListWithEntryInGrid(spouts, NPC_JINROKH_STATUE, 150.0f);
        for (Creature* spout : spouts)
            if (spout->IsWithinDist2d(&pool, 50.0f))
                return spout;

        return nullptr;
    }

    // Lightning Storm

    void StartStorm()
    {
        _inStorm = true;
        _stormTicks = 0;
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveJump(Center, 35.0f, 20.0f, POINT_CENTER);
        _roomEvents.RescheduleEvent(EVENT_STORM_TIMEOUT, 5s);
        events.RescheduleEvent(EVENT_LIGHTNING_STORM, 72s);
        events.RescheduleEvent(EVENT_THUNDERING_THROW, 12s);
    }

    void CallStorm()
    {
        if (!me->IsWithinDist2d(&Center, 5.0f))
            me->NearTeleportTo(Center.GetPositionX(), Center.GetPositionY(), Center.GetPositionZ(), 0.0f);

        DCPandaria::SayIfText(me, TALK_LIGHTNING_STORM);
        DoCastSelf(SPELL_LIGHTNING_STORM);
        summons.DoForAllSummons([](WorldObject* summon)
        {
            if (summon->GetEntry() == NPC_CONDUCTIVE_WATER)
                SendAction(summon->ToCreature(), ACTION_ENCOUNTER_START);
        });
        _roomEvents.RescheduleEvent(EVENT_STORM_TICK, 3500ms);
        _roomEvents.RescheduleEvent(EVENT_STORM_OVER, 18s);
    }

    void StormTick()
    {
        for (Player* player : GetFighters(me->GetMap(), Center, RoomRadius))
            StrikeSparing(me, player, SPELL_LIGHTNING_STORM_DAMAGE, 4);

        if (IsHeroic() && roll_chance_i(85))
        {
            Position const place = PointFrom(Center, frand(10.0f, 50.0f), frand(0.0f, 2.0f * float(M_PI)));
            me->SummonCreature(NPC_CALL_DA_STORM_STALKER, place, TEMPSUMMON_TIMED_DESPAWN, 10000);
        }

        if (++_stormTicks < STORM_TICKS)
            _roomEvents.Repeat(1s);
    }

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_STATIC_WOUND, SPELL_FLUIDITY, SPELL_CONDUCTIVE_WATERS, SPELL_ELECTRIFIED_WATERS,
            SPELL_THROW_SILENCE, SPELL_IONIZATION, SPELL_IMPLOSION })
            RemoveAuraFromPlayers(me, spellId);

        // Its ball is gone.
        RemoveAuraFromPlayers(me, SPELL_LIGHTNING_FIXATE);
    }

    EventMap _roomEvents;
    EventMap _introEvents;
    std::bitset<STATUE_COUNT> _broken;
    ObjectGuid _thrownGuid;
    ObjectGuid _ballTargetGuid;
    ObjectGuid _woundedGuid;
    ObjectGuid _callerGuid;
    uint8 _statue = STATUE_COUNT;           // the one that breaks just now
    uint8 _stormTicks = 0;
    bool _inStorm = false;
    bool _introDone = false;
};

// Focused Lightning: a ball that follows its player faster and faster and bursts when it has him.
struct npc_jinrokh_focused_lightning : public ScriptedAI
{
    enum Events
    {
        EVENT_FOLLOW = 1,
        EVENT_ROLL_OVER,
        EVENT_BURST
    };

    npc_jinrokh_focused_lightning(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _targetGuid = guid;
        if (Player* target = ObjectAccessor::GetPlayer(*me, guid))
            me->AddAura(SPELL_LIGHTNING_FIXATE, target);

        me->SetObjectScale(0.3f);
        DoCastSelf(SPELL_LIGHTNING_VISUAL, true);
        _events.ScheduleEvent(EVENT_FOLLOW, 2500ms);
        _events.ScheduleEvent(EVENT_ROLL_OVER, 3s);
        _events.ScheduleEvent(EVENT_BURST, 45s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (!IsFightOn(me))
            {
                Vanish();
                return;
            }

            switch (eventId)
            {
                case EVENT_FOLLOW:
                    if (!Follow())
                        return;

                    _events.Repeat(500ms);
                    break;
                case EVENT_ROLL_OVER:
                    for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 3.0f))
                        if (player->GetGUID() != _targetGuid)
                            StrikeSparing(me, player, SPELL_LIGHTNING_PASSING, 10);

                    _events.Repeat(1s);
                    break;
                case EVENT_BURST:
                    if (Player* target = ObjectAccessor::GetPlayer(*me, _targetGuid))
                        Burst(target);
                    else
                        Vanish();
                    return;
                default:
                    break;
            }
        }
    }

private:
    // False once the ball is gone.
    bool Follow()
    {
        Player* target = ObjectAccessor::GetPlayer(*me, _targetGuid);
        if (!target || !target->IsAlive() || !target->IsWithinDist2d(&Center, RoomRadius))
        {
            if (target)
                target->RemoveAurasDueToSpell(SPELL_LIGHTNING_FIXATE, me->GetGUID());

            target = PickFighter(me->GetMap(), Center, RoomRadius);
            if (!target)
            {
                Vanish();
                return false;
            }

            _targetGuid = target->GetGUID();
            _speed = 0.4f;
            me->AddAura(SPELL_LIGHTNING_FIXATE, target);
        }

        if (me->GetExactDist2d(target) <= 3.5f)
        {
            Burst(target);
            return false;
        }

        if (!IsBot(target))
            if (Creature* fissure = me->FindNearestCreature(NPC_LIGHTNING_FISSURE, 2.5f))
            {
                fissure->DespawnOrUnsummon();
                DoCastSelf(SPELL_IMPLOSION, true);
                Vanish(500ms);
                return false;
            }

        if (me->GetObjectScale() < 1.0f)
            me->SetObjectScale(me->GetObjectScale() + 0.1f);

        _speed = std::min(_speed + (me->GetMap()->IsHeroic() ? 0.05f : 0.04f), 1.4f);
        me->SetSpeed(MOVE_RUN, _speed);
        me->GetMotionMaster()->MovePoint(0, target->GetPosition());
        return true;
    }

    void Burst(Player* target)
    {
        InstanceScript* instance = me->GetInstanceScript();
        Creature* boss = instance ? instance->GetCreature(DATA_JINROKH) : nullptr;
        if (boss)
        {
            Creature* pool = FindPool(target);
            bool const violent = pool && pool->AI()->GetData(DATA_POOL_ELECTRIFIED);
            Position const place = target->GetPosition();
            for (Player* player : GetFighters(me->GetMap(), place, 8.0f))
                StrikeSparing(boss, player, violent ? SPELL_LIGHTNING_VIOLENT : SPELL_LIGHTNING_DETONATION);

            if (pool)
            {
                for (Player* player : PlayersInPool(pool))
                    StrikeSparing(boss, player, SPELL_LIGHTNING_CONDUCTION, 20);
            }
            else
                Crack(boss, place);
        }

        Vanish();
    }

    void Crack(Creature* boss, Position const& place)
    {
        std::list<Creature*> fissures;
        boss->GetCreatureListWithEntryInGrid(fissures, NPC_LIGHTNING_FISSURE, 200.0f);
        if (fissures.size() < MAX_FISSURES)
            boss->SummonCreature(NPC_LIGHTNING_FISSURE, place);
    }

    void Vanish(Milliseconds delay = 0ms)
    {
        if (Player* target = ObjectAccessor::GetPlayer(*me, _targetGuid))
            target->RemoveAurasDueToSpell(SPELL_LIGHTNING_FIXATE, me->GetGUID());

        _events.Reset();
        me->DespawnOrUnsummon(delay);
    }

    EventMap _events;
    ObjectGuid _targetGuid;
    float _speed = 0.4f;
};

struct npc_jinrokh_lightning_fissure : public ScriptedAI
{
    npc_jinrokh_lightning_fissure(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_FISSURE_VISUAL, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 1000)
            return;

        _timer = 0;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 2.0f))
            StrikeSparing(me, player, SPELL_FISSURE_DAMAGE, 5);
    }

private:
    uint32 _timer = 0;
};

// Conductive Water: spreads over ten seconds; the storm electrifies it.
struct npc_jinrokh_conductive_water : public ScriptedAI
{
    enum Events
    {
        EVENT_SPREAD = 1,
        EVENT_TICK,
        EVENT_ELECTRIFIED
    };

    npc_jinrokh_conductive_water(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetObjectScale(StartRadius / RadiusPerScale);
        DoCastSelf(SPELL_WATER_VISUAL, true);
        _events.ScheduleEvent(EVENT_SPREAD, 500ms);
        _events.ScheduleEvent(EVENT_TICK, 1s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        if (action == ACTION_ENCOUNTER_START && !_electrified)
            _events.RescheduleEvent(EVENT_ELECTRIFIED, 6500ms);
    }

    uint32 GetData(uint32 type) const override
    {
        switch (type)
        {
            case DATA_POOL_RADIUS:
                return uint32(_radius);
            case DATA_POOL_ELECTRIFIED:
                return _electrified ? 1 : 0;
            default:
                return 0;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SPREAD:
                    _radius = std::min(_radius + 1.6f, FullRadius);
                    me->SetObjectScale(_radius / RadiusPerScale);
                    if (_radius < FullRadius)
                        _events.Repeat(500ms);
                    break;
                case EVENT_TICK:
                    Tick();
                    _events.Repeat(1s);
                    break;
                case EVENT_ELECTRIFIED:
                    _electrified = true;
                    DoCastSelf(SPELL_WATER_ELECTRIFIED_VISUAL, true);
                    break;
                default:
                    break;
            }
        }
    }

private:
    static constexpr float StartRadius = 2.6f;
    static constexpr float FullRadius = 34.0f;
    static constexpr float RadiusPerScale = 3.3f;

    void Tick()
    {
        std::vector<Player*> const players = PlayersInPool(me);
        for (Player* player : players)
        {
            if (!_electrified)
                HoldAura(me, player, SPELL_FLUIDITY, 1500ms);
            else if (IsBot(player))
                StrikeSparing(me, player, SPELL_ELECTRIFIED_WATERS, 2);
            else
                HoldAura(me, player, SPELL_ELECTRIFIED_WATERS, 3s);

            HoldAura(me, player, SPELL_CONDUCTIVE_WATERS, 1500ms);
        }

        // A fissure the water reaches goes out, and everybody in the water feels it.
        std::list<Creature*> fissures;
        me->GetCreatureListWithEntryInGrid(fissures, NPC_LIGHTNING_FISSURE, _radius);
        for (Creature* fissure : fissures)
        {
            fissure->DespawnOrUnsummon();
            for (Player* player : players)
                StrikeSparing(me, player, SPELL_FISSURE_CONDUCTION, 10);
        }
    }

    EventMap _events;
    float _radius = StartRadius;
    bool _electrified = false;
};

// Heroic: a strike in the storm. Four seconds after its warning it explodes and sends a charge to each side.
struct npc_jinrokh_lightning_strike : public ScriptedAI
{
    enum Events
    {
        EVENT_EXPLODE = 1
    };

    npc_jinrokh_lightning_strike(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_STRIKE_WARNING, true);
        _events.ScheduleEvent(EVENT_EXPLODE, 4s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        if (_events.ExecuteEvent() != EVENT_EXPLODE)
            return;

        InstanceScript* instance = me->GetInstanceScript();
        Creature* boss = instance ? instance->GetCreature(DATA_JINROKH) : nullptr;
        if (boss && IsFightOn(me))
        {
            for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 4.0f))
                StrikeSparing(boss, player, SPELL_STRIKE_EXPLOSION);

            // They belong to the boss, so that a wipe takes them along.
            for (uint8 i = 0; i < 4; ++i)
            {
                Position place = me->GetPosition();
                place.SetOrientation(Position::NormalizeOrientation(place.GetOrientation() + i * float(M_PI) / 2.0f));
                boss->SummonCreature(NPC_LIGHTNING_STRIKE_CHARGE, place, TEMPSUMMON_TIMED_DESPAWN, 7000);
            }
        }

        me->DespawnOrUnsummon(1s);
    }

private:
    EventMap _events;
};

struct npc_jinrokh_strike_charge : public ScriptedAI
{
    npc_jinrokh_strike_charge(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_STRIKE_CHARGE_VISUAL, true);
        Position const goal = PointFrom(me->GetPosition(), 100.0f, me->GetOrientation());
        me->GetMotionMaster()->MovePoint(1, goal, FORCED_MOVEMENT_NONE, 15.5f, false);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == 1)
            me->DespawnOrUnsummon(100ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 200)
            return;

        _timer = 0;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 2.5f))
            if (std::find(_hit.begin(), _hit.end(), player->GetGUID()) == _hit.end())
            {
                _hit.push_back(player->GetGUID());
                StrikeSparing(me, player, SPELL_LIGHTNING_DIFFUSION, 15);
            }
    }

private:
    GuidVector _hit;
    uint32 _timer = 0;
};

// 137313 - Lightning Storm. The boss strikes the raid himself; its two trigger spells aim at entries of MoP.
class spell_jinrokh_lightning_storm : public AuraScript
{
    PrepareAuraScript(spell_jinrokh_lightning_storm);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_jinrokh_lightning_storm::HandlePeriodic, EFFECT_ALL,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 138732 - Ionization
class spell_jinrokh_ionization : public AuraScript
{
    PrepareAuraScript(spell_jinrokh_ionization);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        AuraRemoveMode const mode = GetTargetApplication()->GetRemoveMode();
        if (mode != AURA_REMOVE_BY_EXPIRE && mode != AURA_REMOVE_BY_ENEMY_SPELL)
            return;

        Player* owner = GetTarget()->ToPlayer();
        InstanceScript* instance = owner ? owner->GetInstanceScript() : nullptr;
        Creature* boss = instance ? instance->GetCreature(DATA_JINROKH) : nullptr;
        if (!boss || !boss->IsAlive() || !IsFightOn(boss))
            return;

        // A bot does not walk away from the others, so its blow stays with it.
        if (IsBot(owner))
        {
            StrikeFor(boss, owner, SPELL_IONIZATION_DAMAGE, SpareBot(owner, Scaled(IonizationDamage)));
            return;
        }

        Creature* pool = FindPool(owner);
        std::vector<Player*> const victims = pool ? PlayersInPool(pool)
            : GetFighters(owner->GetMap(), owner->GetPosition(), 8.0f);
        for (Player* player : victims)
            StrikeFor(boss, player, SPELL_IONIZATION_DAMAGE, SpareBot(player, Scaled(IonizationDamage)));
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_jinrokh_ionization::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_boss_jinrokh_dc()
{
    RegisterToTCreatureAI(boss_jinrokh);
    RegisterToTCreatureAI(npc_jinrokh_focused_lightning);
    RegisterToTCreatureAI(npc_jinrokh_lightning_fissure);
    RegisterToTCreatureAI(npc_jinrokh_conductive_water);
    RegisterToTCreatureAI(npc_jinrokh_lightning_strike);
    RegisterToTCreatureAI(npc_jinrokh_strike_charge);
    RegisterSpellScript(spell_jinrokh_lightning_storm);
    RegisterSpellScript(spell_jinrokh_ionization);
}
