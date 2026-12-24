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
 * Siege of Orgrimmar: the way from the entrance to the portals behind the Sha of Pride.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfOrgrimmar/siege_of_orgrimmar.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_soo_lorewalker_cho             creature 73330
 *   npc_soo_ooze_controller            creature 73222
 *   npc_soo_lesser_puddle              creatures 73197, 73260
 *   npc_soo_tormented_initiate         creature 73349
 *   npc_soo_fallen_pool_tender         creature 73342
 *   npc_soo_aqueous_defender           creature 73191
 *   npc_soo_water_vortex               creature 73409
 *   npc_soo_pressure_plate             creature 73124
 *   npc_soo_sha_cloud                  creature 72588
 *   npc_soo_vanity                     creature 72662
 *   npc_soo_zeal                       creature 72661
 *   npc_soo_fragment_of_pride          creature 72655
 *   npc_soo_amalgamated_hubris         creature 72658
 *   npc_soo_lingering_corruption       creature 72791
 *   npc_soo_sha_room_leader            creatures 73598 (Lady Jaina Proudmoore), 73605 (Lor'themar Theron)
 *   npc_soo_portal_to_orgrimmar        creature 73536
 *   spell_soo_mighty_stomp             spell 147638
 *   spell_soo_corrupted_touch          spell 149207
 *   spell_soo_sha_smash                spell 145944
 *   spell_soo_spare_bots               spells 143009, 143023, 145989, 147351
 *   spell_soo_spare_bots_aura          spells 143010, 146606
 *
 * DC deltas vs LoA:
 *   * The Aqueous Defenders' vortex and waves were area triggers: marks that look who stands in or near them. The
 *     vortex strikes once a second instead of twice, because bots do not know that its middle is safe.
 *   * Corrupted Water (a 10 s cast somebody has to interrupt) takes three quarters of a player's health at most and
 *     comes every 20 to 25 seconds (LoA: 10 to 15, one cast after the other).
 *   * Sha Smash is shared by everybody in the cone; bots behind Zeal are counted as if they stood in it.
 *   * Bubble Shield goes to another one in the fight, never to the caster himself.
 *   * Corrupted Touch jumps to three players who do not have it; its burst spares the health of bots.
 *   * The Pressure Plate also gives way without Mighty Stomp: when somebody has stood on it for ten seconds, or when a
 *     raid of bots alone has waited near it for ten seconds.
 *   * Sha Cloud and portals answer to a talk click; players are also taken through the portals by walking into them,
 *     bots and the dead are brought after the raid (instance script).
 *   * Behind the Sha of Pride the portals open after 40 seconds, while Jaina and Lor'themar still argue (LoA: 57).
 */

#include "CreatureScript.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "siege_of_orgrimmar_dc.h"
#include <span>

using namespace SiegeOfOrgrimmar;
using namespace DCPandariaSoO;

namespace
{
enum TrashSpells
{
    SPELL_WATER_CHANNEL         = 147449,       // the beam
    SPELL_BUBBLE_SHIELD         = 147333,
    SPELL_WATERBOLT             = 147398,
    SPELL_CORRUPTED_WATER       = 147351,
    SPELL_VORTEX                = 147321,
    SPELL_VORTEX_WATER          = 147392,       // the ring of the vortex
    SPELL_RUSHING_WATERS        = 147185,       // channel, 8 s
    SPELL_RUSHING_WATERS_DOT    = 147213,
    SPELL_SWIRL_ZONE            = 147178,       // the look of a wave
    SPELL_PRESSURE_PLATE        = 147639,       // the action bar with Mighty Stomp (147638)
    SPELL_SHA_CLOUD_JUMP        = 145591,
    SPELL_SELF_ABSORBED         = 145861,
    SPELL_VANITY                = 145942,
    SPELL_SHA_SMASH             = 145944,
    SPELL_GROWING_PRIDE         = 145818,
    SPELL_SHA_NOVA              = 145989,
    SPELL_CORRUPTED_TOUCH       = 149207,
    SPELL_CORRUPTED_TOUCH_BURST = 149209
};

enum TrashEvents
{
    EVENT_SPELL_1               = 1,
    EVENT_SPELL_2
};

enum TrashTexts
{
    SAY_AGGRO                   = 0
};

enum TrashActions
{
    ACTION_STOMP                = 50
};

// ---------------------------------------------------------------------------------------------------------------------
// Lorewalker Cho
// ---------------------------------------------------------------------------------------------------------------------

uint32 const ChoHimself = 0xFFFFFFFF;

struct ChoLine
{
    Milliseconds Delay;         // after the line before, the first one after he has arrived
    uint32 Speaker;             // ChoHimself or a DATA_ number
    uint8 Group;
};

struct ChoScene
{
    int32 Action;
    std::span<Position const> Way;              // a summoned Cho starts at the first place
    std::span<ChoLine const> Lines;
    Milliseconds Stay;                          // how long a summoned one is there
};

Position const WayWaters[] =
{
    { 1440.91f, 356.39f, 289.19f, 1.57f }
};

Position const WayPastImmerseus[] =
{
    { 1412.14f, 660.02f, 246.85f, 1.31f },
    { 1427.31f, 711.35f, 246.85f, 1.30f }
};

Position const WayScarredVale[] =
{
    { 1431.33f,  987.31f, 340.25f, 1.67f },
    { 1426.51f, 1035.17f, 340.25f, 1.67f },
    { 1392.97f, 1037.91f, 340.29f, 3.06f },
    { 1288.99f, 1038.16f, 434.87f, 3.14f },
    { 1275.08f, 1034.98f, 434.86f, 3.29f }
};

Position const WayPastProtectors[] =
{
    { 1275.08f, 1034.98f, 434.86f, 3.29f }
};

ChoLine const LinesIntro[] =
{
    { 2000ms, ChoHimself, 0 },
    { 11900ms, ChoHimself, 1 }
};

ChoLine const LinesWaters[] =
{
    { 0ms, ChoHimself, 2 },
    { 10700ms, ChoHimself, 3 },
    { 13300ms, ChoHimself, 4 },
    { 8500ms, ChoHimself, 5 }
};

ChoLine const LinesPastImmerseus[] =
{
    { 0ms, ChoHimself, 6 },
    { 7800ms, ChoHimself, 7 },
    { 6100ms, ChoHimself, 8 }
};

ChoLine const LinesScarredVale[] =
{
    { 0ms, ChoHimself, 9 },
    { 6000ms, ChoHimself, 10 },
    { 7900ms, DATA_FALLEN_PROTECTORS, 0 },
    { 6900ms, ChoHimself, 11 },
    { 7600ms, DATA_FALLEN_PROTECTORS, 1 },
    { 9300ms, DATA_SUN_TENDERHEART, 0 },
    { 6200ms, ChoHimself, 12 },
    { 12500ms, DATA_FALLEN_PROTECTORS, 2 },
    { 4400ms, ChoHimself, 13 }
};

ChoLine const LinesPastProtectors[] =
{
    { 1000ms, ChoHimself, 14 },
    { 5500ms, ChoHimself, 15 }
};

ChoScene const ChoScenes[] =
{
    { ACTION_START_INTRO,         { },                LinesIntro,          0ms  },
    { ACTION_CHO_UP_THE_WATERS,   WayWaters,          LinesWaters,         0ms  },
    { ACTION_CHO_PAST_IMMERSEUS,  WayPastImmerseus,   LinesPastImmerseus,  2min },
    { ACTION_CHO_SCARRED_VALE,    WayScarredVale,     LinesScarredVale,    3min },
    { ACTION_CHO_PAST_PROTECTORS, WayPastProtectors,  LinesPastProtectors, 1min }
};

ChoScene const* FindChoScene(int32 action)
{
    for (ChoScene const& scene : ChoScenes)
        if (scene.Action == action)
            return &scene;

    return nullptr;
}

// ---------------------------------------------------------------------------------------------------------------------
// The rest of the way
// ---------------------------------------------------------------------------------------------------------------------

Position const PuddleGoal       = { 1440.93f, 719.30f, 245.93f, 4.71f };
float const PuddleHeight        = 245.92f;
float const LowerWaters         = 250.0f;       // below: the pool the Pool Tenders stand in

float const VortexRadius        = 15.0f;
float const VortexEye           = 8.5f;
float const WaveRadius          = 3.0f;
float const WaveRange           = 50.0f;
float const WaveSpeed           = 6.25f;
float const WaveAngles[]        = { 0.0f, 0.785f, -0.785f, 2.356f, -2.356f };
Seconds const WaveTime          = 8s;

float const PlateRadius         = 4.0f;
uint32 const PlateSeconds       = 10;

float const SmashShareRadius    = 60.0f;
float const TouchBurstRadius    = 8.0f;

// How far Jaina and Lor'themar come into the room, and their places beside the portals.
float const LeaderWalk          = 85.0f;
Position const LeaderGoals[]    =
{
    { 782.00f, 1165.09f, 356.07f, 4.09f },
    { 695.62f, 1146.64f, 356.07f, 5.61f }
};
Seconds const PortalsOpen       = 40s;

struct LeaderLine
{
    Milliseconds Delay;         // after the line before
    bool IsJaina;
    uint8 Group;
};

LeaderLine const LeaderLines[] =
{
    { 5000ms, true, 0 },
    { 10200ms, false, 0 },
    { 4100ms, true, 1 },
    { 2600ms, false, 1 },
    { 3800ms, true, 2 },
    { 7200ms, false, 2 },
    { 6400ms, true, 3 },
    { 12000ms, false, 3 },
    { 5000ms, true, 4 }
};
}

// Lorewalker Cho comes to the place where he speaks next. He goes again by himself.
void DCPandariaSoO::SendCho(Map* map, int32 action)
{
    ChoScene const* scene = FindChoScene(action);
    if (!scene || scene->Way.empty() || scene->Stay == 0ms)
        return;

    SendAction(map->SummonCreature(NPC_LOREWALKER_CHO, scene->Way.front(), nullptr, uint32(scene->Stay.count())),
        action);
}

// 73330 - Lorewalker Cho. The one at the way in is sent by the instance script, again and again until his event is
// over; the others are called with SendCho.
struct npc_soo_lorewalker_cho : public ScriptedAI
{
    npc_soo_lorewalker_cho(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void DoAction(int32 action) override
    {
        ChoScene const* scene = FindChoScene(action);
        if (!scene || scene == _scene || (_scene && action == ACTION_START_INTRO))
            return;

        scheduler.CancelAll();
        _scene = scene;
        // A summoned one stands on the first place already.
        _place = me->IsSummon() ? 1 : 0;
        Walk();
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || !_scene || id != _place)
            return;

        ++_place;
        scheduler.Schedule(1ms, [this](TaskContext const& /*context*/)
        {
            Walk();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);

        // The raid has not waited for the end of the talk over the terrace.
        if (_scene && _scene->Action == ACTION_CHO_SCARRED_VALE
            && instance->GetBossState(DATA_FALLEN_PROTECTORS) == IN_PROGRESS)
        {
            _scene = nullptr;
            scheduler.CancelAll();
            me->DespawnOrUnsummon();
        }
    }

private:
    void Walk()
    {
        if (_place < _scene->Way.size())
            me->GetMotionMaster()->MovePoint(uint32(_place), _scene->Way[_place]);
        else
            SayLine(0);
    }

    void SayLine(std::size_t index)
    {
        if (index >= _scene->Lines.size())
        {
            if (_scene->Action == ACTION_CHO_UP_THE_WATERS)
                instance->SetData(DATA_CHO_IMMERSEUS_EVENT, DONE);
            return;
        }

        scheduler.Schedule(_scene->Lines[index].Delay, [this, index](TaskContext const& /*context*/)
        {
            ChoLine const& line = _scene->Lines[index];
            DCPandaria::SayIfText(line.Speaker == ChoHimself ? me : FindCreature(instance, line.Speaker), line.Group);
            SayLine(index + 1);
        });
    }

    InstanceScript* instance;
    ChoScene const* _scene = nullptr;
    std::size_t _place = 0;
};

// The trash of the way: a list of spells and melee.
struct SoOTrashAI : public ScriptedAI
{
    SoOTrashAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        events.Reset();
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);

        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 const eventId = events.ExecuteEvent())
        {
            HandleEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    virtual void HandleEvent(uint32 eventId) = 0;

    InstanceScript* instance;
};

// 73222 - Ooze Controller: sends puddles down to Immerseus as long as the Aqueous Defenders guard him
struct npc_soo_ooze_controller : public ScriptedAI
{
    npc_soo_ooze_controller(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
        scheduler.Schedule(1500ms, [this](TaskContext context)
        {
            if (instance->GetData(DATA_AQUEOUS_DEFENDERS) == DONE || instance->IsBossDone(DATA_IMMERSEUS))
                return;

            Position place = me->GetPosition();
            place.m_positionZ = PuddleHeight;
            // Ten at the most are on their way.
            me->SummonCreature(roll_chance_i(50) ? NPC_LESSER_SHA_PUDDLE : NPC_LESSER_CONTAMINATED_PUDDLE, place,
                TEMPSUMMON_TIMED_DESPAWN, 90 * IN_MILLISECONDS);
            context.Repeat(8s, 10s);
        });
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    InstanceScript* instance;
};

// 73197 - Lesser Sha Puddle, 73260 - Lesser Contaminated Puddle
struct npc_soo_lesser_puddle : public ScriptedAI
{
    npc_soo_lesser_puddle(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        if (me->GetEntry() != NPC_LESSER_CONTAMINATED_PUDDLE)
            return;

        me->SetReactState(REACT_PASSIVE);
        me->SetRegeneratingHealth(false);
        me->SetHealth(me->CountPctFromMaxHealth(10));
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        GoOn();
    }

    void JustReachedHome() override
    {
        if (me->IsSummon())
            GoOn();
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == PointGoal)
            me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (UpdateVictim())
            DoMeleeAttackIfReady();
    }

private:
    static constexpr uint32 PointGoal = 1;

    void GoOn()
    {
        me->GetMotionMaster()->MovePoint(PointGoal, PuddleGoal);
    }
};

// 73349 - Tormented Initiate
struct npc_soo_tormented_initiate : public SoOTrashAI
{
    npc_soo_tormented_initiate(Creature* creature) : SoOTrashAI(creature) { }

    void Reset() override
    {
        SoOTrashAI::Reset();
        scheduler.CancelAll();
        scheduler.Schedule(1s, [this](TaskContext const& /*context*/)
        {
            if (me->IsInCombat())
                return;

            Creature* target = me->GetPositionZ() < LowerWaters ? me->FindNearestCreature(NPC_FALLEN_POOL_TENDER, 20.0f)
                : FindCreature(instance, DATA_POOL_STALKER);
            if (target && me->GetExactDist2d(target) < 70.0f)
                SetBeam(me, target->GetGUID(), SPELL_WATER_CHANNEL);
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        SoOTrashAI::JustEngagedWith(who);
        scheduler.CancelAll();
        SetBeam(me, ObjectGuid::Empty, 0);
        if (roll_chance_i(20))
            DCPandaria::SayIfText(me, SAY_AGGRO);

        me->CallForHelp(28.0f);
        events.ScheduleEvent(EVENT_SPELL_1, 10s, 30s);
    }

    void HandleEvent(uint32 /*eventId*/) override
    {
        if (Creature* friendly = FindWeakest())
            DoCast(friendly, SPELL_BUBBLE_SHIELD);
        events.ScheduleEvent(EVENT_SPELL_1, 20s, 30s);
    }

private:
    Creature* FindWeakest() const
    {
        std::list<Creature*> friends;
        me->GetCreatureListWithEntryInGrid(friends, NPC_TORMENTED_INITIATE, 40.0f);
        me->GetCreatureListWithEntryInGrid(friends, NPC_FALLEN_POOL_TENDER, 40.0f);

        Creature* weakest = nullptr;
        for (Creature* creature : friends)
            if (creature != me && creature->IsAlive() && creature->IsInCombat()
                && !HasAuraFor(creature, SPELL_BUBBLE_SHIELD)
                && (!weakest || creature->GetHealthPct() < weakest->GetHealthPct()))
                weakest = creature;

        return weakest;
    }
};

// 73342 - Fallen Pool Tender
struct npc_soo_fallen_pool_tender : public SoOTrashAI
{
    npc_soo_fallen_pool_tender(Creature* creature) : SoOTrashAI(creature) { }

    void AttackStart(Unit* who) override
    {
        AttackStartCaster(who, 25.0f);
    }

    void JustEngagedWith(Unit* who) override
    {
        SoOTrashAI::JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        events.ScheduleEvent(EVENT_SPELL_1, 1500ms, 2s);
        events.ScheduleEvent(EVENT_SPELL_2, 10s);
    }

    void HandleEvent(uint32 eventId) override
    {
        if (eventId == EVENT_SPELL_1)
        {
            DoCastVictim(SPELL_WATERBOLT);
            events.ScheduleEvent(EVENT_SPELL_1, 3100ms, 3500ms);
            return;
        }

        DoCastSelf(SPELL_CORRUPTED_WATER);
        events.ScheduleEvent(EVENT_SPELL_2, 20s, 25s);
    }
};

// 73409 - Vortex: strikes who stands around it; its middle is safe
struct npc_soo_water_vortex : public ScriptedAI
{
    npc_soo_water_vortex(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        ShowLook(me, SPELL_VORTEX_WATER);
        ObjectGuid const guid = summoner->GetGUID();
        scheduler.Schedule(1500ms, [this, guid](TaskContext context)
        {
            Creature* defender = me->GetMap()->GetCreature(guid);
            if (!defender || !defender->IsAlive() || !defender->IsInCombat())
            {
                me->DespawnOrUnsummon();
                return;
            }

            for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), VortexRadius))
                if (me->GetExactDist2d(player) >= VortexEye)
                    StrikeSparing(defender, player, SPELL_VORTEX, 6);
            context.Repeat(1s);
        });
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// 73191 - Aqueous Defender. The instance counts their deaths; Immerseus can be fought without them only.
struct npc_soo_aqueous_defender : public SoOTrashAI
{
    npc_soo_aqueous_defender(Creature* creature) : SoOTrashAI(creature)
    {
        MakeSteadfast(me);
    }

    void JustEngagedWith(Unit* who) override
    {
        SoOTrashAI::JustEngagedWith(who);
        events.ScheduleEvent(EVENT_SPELL_1, 4500ms, 7s);
        events.ScheduleEvent(EVENT_SPELL_2, 11s);
    }

    void HandleEvent(uint32 eventId) override
    {
        if (eventId == EVENT_SPELL_1)
        {
            for (Player* player : PickVictims(me, 60.0f, Is25ManRaid() ? 2 : 1))
                me->SummonCreature(NPC_VORTEX, player->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 11 * IN_MILLISECONDS);
            events.ScheduleEvent(EVENT_SPELL_1, 10s, 11s);
            return;
        }

        DoCastSelf(SPELL_RUSHING_WATERS);
        events.ScheduleEvent(EVENT_SPELL_2, 15s);
    }

    // The channel has begun: the waves roll.
    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SpellFor(me, SPELL_RUSHING_WATERS))
            return;

        for (float const angle : WaveAngles)
            SendWave(Position::NormalizeOrientation(me->GetOrientation() + angle));
    }

private:
    void SendWave(float angle)
    {
        Position const goal = PointFrom(me->GetPosition(), WaveRange, angle);
        Creature* wave = PlaceMark(me, me->GetPosition(), WaveTime, SPELL_SWIRL_ZONE);
        if (!wave)
            return;

        wave->SetDisableGravity(true);
        wave->GetMotionMaster()->MovePoint(1, goal.GetPositionX(), goal.GetPositionY(), goal.GetPositionZ(),
            FORCED_MOVEMENT_NONE, WaveSpeed, 0.0f, false);

        ObjectGuid const guid = me->GetGUID();
        Pulse(wave, 500ms, [guid](Unit* unit)
        {
            Creature* defender = unit->GetMap()->GetCreature(guid);
            if (!defender || !defender->IsAlive() || !defender->IsInCombat())
                return false;

            for (Player* player : GetFighters(unit->GetMap(), unit->GetPosition(), WaveRadius))
                HoldDamage(defender, player, SPELL_RUSHING_WATERS_DOT, 1500ms, 5);
            return true;
        });
    }
};

// 73124 - Pressure Plate: Mighty Stomp on it breaks the Massive Ancient Door and opens the Scarred Vale
struct npc_soo_pressure_plate : public ScriptedAI
{
    npc_soo_pressure_plate(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            if (instance->GetData(DATA_PROTECTORS_PRE_EVENT) == DONE)
                return;

            if (instance->IsBossDone(DATA_IMMERSEUS))
                Watch();
            context.Repeat(1s);
        });
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_STOMP || !instance->IsBossDone(DATA_IMMERSEUS)
            || instance->GetData(DATA_PROTECTORS_PRE_EVENT) == DONE)
            return;

        instance->SetData(DATA_PROTECTORS_PRE_EVENT, DONE);
        SendCho(me->GetMap(), ACTION_CHO_SCARRED_VALE);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void Watch()
    {
        std::vector<Player*> const here = GetFighters(me->GetMap(), me->GetPosition(), PlateRadius);
        bool isOpening = !here.empty();
        for (Player* player : here)
            if (!IsBot(player))
                HoldAura(me, player, SPELL_PRESSURE_PLATE, 2500ms);

        if (!isOpening && IsRaidOfBots(me->GetMap()))
            isOpening = !IsWipe(me->GetMap(), me->GetPosition(), 40.0f);

        _seconds = isOpening ? _seconds + 1 : 0;
        if (_seconds > PlateSeconds)
            DoAction(ACTION_STOMP);
    }

    InstanceScript* instance;
    uint32 _seconds = 0;
};

// 72588 - Sha Cloud: throws a player from the Protectors' terrace back up to the ledge
struct npc_soo_sha_cloud : public ScriptedAI
{
    npc_soo_sha_cloud(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    }

    void AttackStart(Unit* /*who*/) override { }

    void sGossipHello(Player* player) override
    {
        CloseGossipMenuFor(player);
        if (instance->GetBossState(DATA_FALLEN_PROTECTORS) != IN_PROGRESS && !player->IsInCombat())
            player->CastSpell(player, SPELL_SHA_CLOUD_JUMP, true);
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    InstanceScript* instance;
};

// 72662 - Vanity. Zeal is as absorbed in himself as she is while she lives.
struct npc_soo_vanity : public SoOTrashAI
{
    npc_soo_vanity(Creature* creature) : SoOTrashAI(creature)
    {
        MakeSteadfast(me);
    }

    void JustEngagedWith(Unit* who) override
    {
        SoOTrashAI::JustEngagedWith(who);
        events.ScheduleEvent(EVENT_SPELL_1, 9s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Creature* zeal = FindCreature(instance, DATA_ZEAL))
            zeal->RemoveAurasDueToSpell(SPELL_VANITY);
    }

    void HandleEvent(uint32 /*eventId*/) override
    {
        DoCastSelf(SPELL_SELF_ABSORBED);
        events.ScheduleEvent(EVENT_SPELL_1, 10500ms);
    }
};

// 72661 - Zeal: with him the way to Norushen falls open
struct npc_soo_zeal : public SoOTrashAI
{
    npc_soo_zeal(Creature* creature) : SoOTrashAI(creature)
    {
        MakeSteadfast(me);
    }

    void JustEngagedWith(Unit* who) override
    {
        SoOTrashAI::JustEngagedWith(who);
        if (me->FindNearestCreature(NPC_VANITY, 250.0f))
            events.ScheduleEvent(EVENT_SPELL_1, 9s);
        else
            me->RemoveAurasDueToSpell(SPELL_VANITY);
        events.ScheduleEvent(EVENT_SPELL_2, 6s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SetData(DATA_NORUSHEN_PRE_EVENT_1, DONE);
    }

    void UpdateAI(uint32 diff) override
    {
        // The cone goes where he looks when the cast begins.
        if (_smash.IsRunning(me))
        {
            scheduler.Update(diff);
            events.Update(diff);
            return;
        }

        SoOTrashAI::UpdateAI(diff);
    }

    void HandleEvent(uint32 eventId) override
    {
        if (eventId == EVENT_SPELL_1)
        {
            if (!me->HasAura(SPELL_VANITY))
                return;

            DoCastSelf(SPELL_SELF_ABSORBED);
            events.ScheduleEvent(EVENT_SPELL_1, 10500ms);
            return;
        }

        if (Unit* victim = me->GetVictim())
            _smash.Start(me, victim, SPELL_SHA_SMASH);
        events.ScheduleEvent(EVENT_SPELL_2, 14s, 16s);
    }

private:
    AimedCast _smash;
};

// 72655 - Fragment of Pride
struct npc_soo_fragment_of_pride : public SoOTrashAI
{
    npc_soo_fragment_of_pride(Creature* creature) : SoOTrashAI(creature) { }

    void JustEngagedWith(Unit* who) override
    {
        SoOTrashAI::JustEngagedWith(who);
        events.ScheduleEvent(EVENT_SPELL_1, 5500ms, 15s);
    }

    void HandleEvent(uint32 /*eventId*/) override
    {
        DoCastSelf(SPELL_GROWING_PRIDE);
        events.ScheduleEvent(EVENT_SPELL_1, 8s, 15s);
    }
};

// 72658 - Amalgamated Hubris
struct npc_soo_amalgamated_hubris : public SoOTrashAI
{
    npc_soo_amalgamated_hubris(Creature* creature) : SoOTrashAI(creature) { }

    void JustEngagedWith(Unit* who) override
    {
        SoOTrashAI::JustEngagedWith(who);
        events.ScheduleEvent(EVENT_SPELL_1, 8500ms);
    }

    void HandleEvent(uint32 /*eventId*/) override
    {
        DoCastSelf(SPELL_SHA_NOVA);
        events.ScheduleEvent(EVENT_SPELL_1, 12s);
    }
};

// 72791 - Lingering Corruption. The Sha of Pride watches over them (boss_sha_of_pride_dc.cpp): he comes when they are
// dead.
struct npc_soo_lingering_corruption : public ScriptedAI
{
    npc_soo_lingering_corruption(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetSpeed(MOVE_RUN, 0.9f);
        me->GetMotionMaster()->MoveRandom(5.5f);
    }

    void JustDied(Unit* /*killer*/) override
    {
        for (Player* player : PickVictims(me, 40.0f, 3, SPELL_CORRUPTED_TOUCH))
            me->AddAura(SpellFor(me, SPELL_CORRUPTED_TOUCH), player);
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (UpdateVictim())
            DoMeleeAttackIfReady();
    }
};

// 73598 - Lady Jaina Proudmoore, 73605 - Lor'themar Theron: come for the raid once the Sha of Pride has fallen. She
// leads the scene for both; the instance script keeps them out of sight before.
struct npc_soo_sha_room_leader : public ScriptedAI
{
    npc_soo_sha_room_leader(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_START_INTRO || _isRunning || me->GetEntry() != NPC_JAINA_PRIDE_ROOM)
            return;

        _isRunning = true;
        for (Creature* leader : { me, FindCreature(instance, DATA_LORTHEMAR_SHA_ROOM) })
            if (leader)
            {
                SetShown(leader, true);
                Position const goal = PointFrom(leader->GetPosition(), LeaderWalk, leader->GetOrientation());
                leader->GetMotionMaster()->MovePoint(0, goal, FORCED_MOVEMENT_WALK);
            }

        SayLine(0);
        scheduler.Schedule(PortalsOpen, [this](TaskContext const& /*context*/)
        {
            me->GetMotionMaster()->MovePoint(1, LeaderGoals[0], FORCED_MOVEMENT_WALK);
            if (Creature* lorthemar = FindCreature(instance, DATA_LORTHEMAR_SHA_ROOM))
                lorthemar->GetMotionMaster()->MovePoint(1, LeaderGoals[1], FORCED_MOVEMENT_WALK);

            instance->SetData(DATA_SHA_OF_PRIDE_PAST_EVENT, DONE);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void SayLine(std::size_t index)
    {
        if (index >= std::size(LeaderLines))
            return;

        scheduler.Schedule(LeaderLines[index].Delay, [this, index](TaskContext const& /*context*/)
        {
            LeaderLine const& line = LeaderLines[index];
            DCPandaria::SayIfText(line.IsJaina ? me : FindCreature(instance, DATA_LORTHEMAR_SHA_ROOM), line.Group);
            SayLine(index + 1);
        });
    }

    InstanceScript* instance;
    bool _isRunning = false;
};

// 73536 - Portal to Orgrimmar: a click works as well as walking into it
struct npc_soo_portal_to_orgrimmar : public ScriptedAI
{
    npc_soo_portal_to_orgrimmar(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    }

    void AttackStart(Unit* /*who*/) override { }

    void sGossipHello(Player* player) override
    {
        CloseGossipMenuFor(player);
        if (instance->GetData(DATA_SHA_OF_PRIDE_PAST_EVENT) == DONE)
            player->NearTeleportTo(OrgrimmarArrival.GetPositionX(), OrgrimmarArrival.GetPositionY(),
                OrgrimmarArrival.GetPositionZ() + 0.5f, OrgrimmarArrival.GetOrientation());
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    InstanceScript* instance;
};

// 147638 - Mighty Stomp, the button of the plate's action bar
class spell_soo_mighty_stomp : public SpellScript
{
    PrepareSpellScript(spell_soo_mighty_stomp);

    void HandleAfterCast()
    {
        if (InstanceScript* instance = GetCaster()->GetInstanceScript())
            if (Creature* plate = FindCreature(instance, DATA_PRESSURE_PLATE))
                if (GetCaster()->IsWithinDist2d(plate, 15.0f))
                    SendAction(plate, ACTION_STOMP);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_soo_mighty_stomp::HandleAfterCast);
    }
};

// 149207 - Corrupted Touch: bursts when it ends, whether it was dispelled or not
class spell_soo_corrupted_touch : public AuraScript
{
    PrepareAuraScript(spell_soo_corrupted_touch);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_CORRUPTED_TOUCH_BURST });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        AuraRemoveMode const mode = GetTargetApplication()->GetRemoveMode();
        if (mode != AURA_REMOVE_BY_EXPIRE && mode != AURA_REMOVE_BY_ENEMY_SPELL && mode != AURA_REMOVE_BY_DEATH)
            return;

        // The caster lies dead on the ground; if his body is gone, nothing happens.
        Unit* caster = GetCaster();
        if (!caster)
            return;

        for (Player* player : GetFighters(caster->GetMap(), GetTarget()->GetPosition(), TouchBurstRadius))
            StrikeSparing(caster, player, SPELL_CORRUPTED_TOUCH_BURST, 8);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_soo_corrupted_touch::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 145944 - Sha Smash: shared by everybody in front of Zeal
class spell_soo_sha_smash : public SpellScript
{
    PrepareSpellScript(spell_soo_sha_smash);

    void CountTargets(std::list<WorldObject*>& targets)
    {
        _shares = std::max<uint32>(uint32(targets.size()), 1);
        for (Player* player : GetFighters(GetCaster()->GetMap(), GetCaster()->GetPosition(), SmashShareRadius))
            if (IsBot(player) && std::find(targets.begin(), targets.end(), player) == targets.end())
                ++_shares;
    }

    void HandleHit()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(std::min<int32>(GetHitDamage() / int32(_shares), int32(target->CountPctFromMaxHealth(60))));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_sha_smash::CountTargets, EFFECT_0,
            TARGET_UNIT_CONE_ENEMY_104);
        OnHit += SpellHitFn(spell_soo_sha_smash::HandleHit);
    }

    uint32 _shares = 1;
};

// 143009 - Corruption Kick, 143023 - Corrupted Brew, 145989 - Sha Nova, 147351 - Corrupted Water: blows a player walks
// out of or prevents. A bot loses a quarter of its health at most, nobody more than three quarters.
class spell_soo_spare_bots : public SpellScript
{
    PrepareSpellScript(spell_soo_spare_bots);

    void HandleHit()
    {
        if (Unit* target = GetHitUnit())
            if (GetHitDamage() > 0)
                SetHitDamage(std::min<int32>(GetHitDamage(),
                    int32(target->CountPctFromMaxHealth(IsBot(target) ? 25 : 75))));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_soo_spare_bots::HandleHit);
    }
};

uint32 const SPELL_KOVOK_POISON_BLAST = 146606;

// 143010 - Corruption Kick: the damage over time. 146606 - Poison Blast: on everybody for the whole fight with Kovok
class spell_soo_spare_bots_aura : public AuraScript
{
    PrepareAuraScript(spell_soo_spare_bots_aura);

    void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
    {
        if (Unit* target = GetUnitOwner())
            amount = SpareBot(target, amount, GetId() == SpellFor(target, SPELL_KOVOK_POISON_BLAST) ? 3 : 8);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_soo_spare_bots_aura::CalculateAmount, EFFECT_ALL,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};

void AddSC_siege_of_orgrimmar_dc()
{
    RegisterSoOCreatureAI(npc_soo_lorewalker_cho);
    RegisterSoOCreatureAI(npc_soo_ooze_controller);
    RegisterSoOCreatureAI(npc_soo_lesser_puddle);
    RegisterSoOCreatureAI(npc_soo_tormented_initiate);
    RegisterSoOCreatureAI(npc_soo_fallen_pool_tender);
    RegisterSoOCreatureAI(npc_soo_water_vortex);
    RegisterSoOCreatureAI(npc_soo_aqueous_defender);
    RegisterSoOCreatureAI(npc_soo_pressure_plate);
    RegisterSoOCreatureAI(npc_soo_sha_cloud);
    RegisterSoOCreatureAI(npc_soo_vanity);
    RegisterSoOCreatureAI(npc_soo_zeal);
    RegisterSoOCreatureAI(npc_soo_fragment_of_pride);
    RegisterSoOCreatureAI(npc_soo_amalgamated_hubris);
    RegisterSoOCreatureAI(npc_soo_lingering_corruption);
    RegisterSoOCreatureAI(npc_soo_sha_room_leader);
    RegisterSoOCreatureAI(npc_soo_portal_to_orgrimmar);

    RegisterSpellScript(spell_soo_mighty_stomp);
    RegisterSpellScript(spell_soo_corrupted_touch);
    RegisterSpellScript(spell_soo_sha_smash);
    RegisterSpellScript(spell_soo_spare_bots);
    RegisterSpellScript(spell_soo_spare_bots_aura);
}
