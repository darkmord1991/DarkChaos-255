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

// Zul'Aman 4.1 on map 826: Vol'jin and the gong, the guards of the gate, the way up to Akil'zon, the scouts with their
// drums and the four hostages. Vol'jin's words and the guards follow TrinityCore's CataTC branch, the way up and the
// scouts our stock scripts of map 568 (both GPL version 2 or later), written anew here.

#include "CreatureScript.h"
#include "GameObject.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptedGossip.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "zulaman_cata.h"

namespace ZulAmanCata::Trash
{
enum Texts
{
    VOLJIN_FOLLOW_ME        = 0,
    VOLJIN_THE_GONG         = 1,
    VOLJIN_HEAR_ME          = 2,
    VOLJIN_ATTACK           = 3,
    VOLJIN_GONG_FAILED      = 4,
    VOLJIN_HEAR_ME_AGAIN    = 5,

    GUARDIAN_ALERT          = 0,
    GUARDIAN_ENRAGE         = 1,

    LOOKOUT_INVADERS        = 0,
    SCOUT_ALARM             = 0
};

enum Events
{
    // Vol'jin
    EVENT_LOOK_AROUND       = 1,
    EVENT_DISMOUNT,
    EVENT_FOLLOW_ME,
    EVENT_WALK_TO_GONG,
    EVENT_ARRIVED,
    EVENT_FACE_GONG,
    EVENT_EXPLAIN_GONG,
    EVENT_LIFT_THE_MACE,
    EVENT_WAIT_FOR_GONG,
    EVENT_GONG_FAILED,
    EVENT_GO_HOME,
    EVENT_OPEN_GATE,
    EVENT_CALL_TO_ATTACK,
    EVENT_START_RUN,

    // Guards of the gate
    EVENT_GUARD_WALKS,
    EVENT_GUARD_ARRIVED,
    EVENT_GUARD_READY,
    EVENT_REND,
    EVENT_HAMSTRING,
    EVENT_SUNDER_ARMOR,

    // The way up to Akil'zon
    EVENT_NEXT_POINT,
    EVENT_EAGLES,
    EVENT_WARRIORS,
    EVENT_CHECK_AREA,
    EVENT_CHAIN_LIGHTNING,
    EVENT_THUNDERCLAP,

    // Scouts
    EVENT_RUN_TO_THE_DRUM,
    EVENT_AT_THE_DRUM,
    EVENT_FIGHT,
    EVENT_SHOOT,
    EVENT_MULTI_SHOT,

    // Hostages
    EVENT_FIRST_WORDS,
    EVENT_WAITING_WORDS,
    EVENT_LEAVE_CAGE,
    EVENT_OUT_OF_CAGE,
    EVENT_AT_CHEST,
    EVENT_LAST_WORDS
};

// All that stands behind the Massive Gate and in front of the stairs
constexpr float GATE_AREA_MIN_Y = 1500.0f;

// ---------------------------------------------------------------------------------
// 52924 Vol'jin: a click, or a group that stands around him, starts the ritual
// ---------------------------------------------------------------------------------
enum VoljinMisc : uint32
{
    VOLJIN_NPC_TEXT         = 17988,
    VOLJIN_MACE             = 5301,
    VOLJIN_RAPTOR           = 29261,    // display of his mount
    VOLJIN_DATA_READY       = 1,

    POINT_VOLJIN_GONG_1     = 1,
    POINT_VOLJIN_GONG_2,
    POINT_VOLJIN_SPEECH,
    POINT_VOLJIN_HOME
};

Position const voljinToGong1  = { 117.7349f, 1662.77f, 42.02f };
Position const voljinToGong2  = { 132.14f, 1645.143f, 42.02f };
Position const voljinSpeech   = { 122.618f, 1639.546f, 42.117f, 4.747f };
Position const voljinHome     = { 121.0399f, 1672.196f, 42.02f, 4.782f };

// Nobody has to click. Seconds that the whole living group must stand around him, or at the gong; with people in the
// group there is time to read and to talk.
constexpr uint32 START_AFTER_HUMANS     = 30;
constexpr uint32 START_AFTER_BOTS       = 10;
constexpr uint32 START_MIN_PLAYERS      = 3;
constexpr uint32 GONG_AFTER_HUMANS      = 20;
constexpr uint32 GONG_AFTER_BOTS        = 5;
// So long at the gong and it sounds for whoever is there, also if somebody lies dead
constexpr uint32 GONG_AFTER_ANYBODY     = 45;

struct npc_zulaman_voljin_za826AI : public ScriptedAI
{
    enum Stage
    {
        STAGE_NONE,
        STAGE_WAITING,      // at the entrance
        STAGE_TO_THE_GONG,
        STAGE_AT_THE_GONG,
        STAGE_SPEECH,       // the gong has sounded
        STAGE_DONE,
        STAGE_SECOND        // the one in front of Daakara
    };

    npc_zulaman_voljin_za826AI(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() override
    {
        if (_stage != STAGE_NONE)
            return;

        if (me->GetPositionY() < GATE_AREA_MIN_Y)
            _stage = STAGE_SECOND;
        else if (_instance->GetData(DATA_ZA_GATE) == DONE)
            _stage = STAGE_DONE;
        else
            _stage = STAGE_WAITING;

        if (_stage == STAGE_WAITING)
            me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        else
            me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);

        if (_stage != STAGE_DONE)
            events.ScheduleEvent(EVENT_LOOK_AROUND, 1s);
    }

    uint32 GetData(uint32 type) const override
    {
        return type == VOLJIN_DATA_READY && _stage == STAGE_WAITING ? 1 : 0;
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_ZA_GONG_STRUCK)
            GongStruck();
    }

    void BeginRitual(Player* starter)
    {
        if (_stage != STAGE_WAITING)
            return;

        _stage = STAGE_TO_THE_GONG;
        _starterGUID = starter ? starter->GetGUID() : ObjectGuid::Empty;
        _standing = 0;
        events.Reset();
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);

        bool const mounted = me->IsMounted();
        if (mounted)
            events.ScheduleEvent(EVENT_DISMOUNT, 1s);
        events.ScheduleEvent(EVENT_FOLLOW_ME, mounted ? 4s : 2s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == _point)
            events.RescheduleEvent(EVENT_ARRIVED, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_LOOK_AROUND:
                    LookAround();
                    break;
                case EVENT_DISMOUNT:
                    me->Dismount();
                    break;
                case EVENT_FOLLOW_ME:
                {
                    // The words name the class of the player they are said to
                    Player* player = ObjectAccessor::GetPlayer(*me, _starterGUID);
                    if (!player)
                        player = me->SelectNearestPlayer(60.0f);
                    if (player)
                        Talk(VOLJIN_FOLLOW_ME, player);
                    events.ScheduleEvent(EVENT_WALK_TO_GONG, 1s);
                    break;
                }
                case EVENT_WALK_TO_GONG:
                    WalkTo(POINT_VOLJIN_GONG_1, voljinToGong1, 6s);
                    break;
                case EVENT_ARRIVED:
                    Arrived();
                    break;
                case EVENT_FACE_GONG:
                    if (GameObject* gong = _instance->GetGameObject(DATA_ZA_GONG))
                        me->SetFacingToObject(gong);
                    events.ScheduleEvent(EVENT_EXPLAIN_GONG, 1400ms);
                    break;
                case EVENT_EXPLAIN_GONG:
                    Talk(VOLJIN_THE_GONG);
                    events.ScheduleEvent(EVENT_LIFT_THE_MACE, 2100ms);
                    break;
                case EVENT_LIFT_THE_MACE:
                    _stage = STAGE_AT_THE_GONG;
                    _standing = 0;
                    _waited = 0;
                    DoCastSelf(SPELL_ZA_BANGING_THE_GONG);
                    me->SetVirtualItem(0, VOLJIN_MACE);
                    MakeGongUsable(true);
                    events.ScheduleEvent(EVENT_WAIT_FOR_GONG, 1s);
                    events.ScheduleEvent(EVENT_GONG_FAILED, 63s);
                    break;
                case EVENT_WAIT_FOR_GONG:
                    WaitForGong();
                    break;
                case EVENT_GONG_FAILED:
                    PutMaceAway();
                    _stage = STAGE_TO_THE_GONG;
                    Talk(VOLJIN_GONG_FAILED);
                    events.ScheduleEvent(EVENT_GO_HOME, 2200ms);
                    break;
                case EVENT_GO_HOME:
                    WalkTo(POINT_VOLJIN_HOME, voljinHome, 12s);
                    break;
                case EVENT_OPEN_GATE:
                    _instance->SetData(DATA_ZA_MASSIVE_GATE, 1);
                    break;
                case EVENT_CALL_TO_ATTACK:
                    Talk(VOLJIN_ATTACK);
                    events.ScheduleEvent(EVENT_GO_HOME, 4500ms);
                    events.ScheduleEvent(EVENT_START_RUN, 12s);
                    break;
                case EVENT_START_RUN:
                    _instance->SetData(DATA_ZA_RUN, IN_PROGRESS);
                    break;
                default:
                    break;
            }
        }
    }

private:
    void WalkTo(uint32 point, Position const& pos, Milliseconds limit)
    {
        // The limit counts if the walk is interrupted: the ritual must never stop half way
        _point = point;
        me->GetMotionMaster()->MovePoint(point, pos, FORCED_MOVEMENT_RUN);
        events.RescheduleEvent(EVENT_ARRIVED, limit);
    }

    void Arrived()
    {
        uint32 const point = _point;
        _point = 0;                             // whoever comes late does not arrive twice
        switch (point)
        {
            case POINT_VOLJIN_GONG_1:
                WalkTo(POINT_VOLJIN_GONG_2, voljinToGong2, 8s);
                break;
            case POINT_VOLJIN_GONG_2:
                events.ScheduleEvent(EVENT_FACE_GONG, 400ms);
                break;
            case POINT_VOLJIN_SPEECH:
                me->SetFacingTo(voljinSpeech.GetOrientation());
                Talk(VOLJIN_HEAR_ME);
                events.ScheduleEvent(EVENT_OPEN_GATE, 5400ms);
                events.ScheduleEvent(EVENT_CALL_TO_ATTACK, 9s);
                break;
            case POINT_VOLJIN_HOME:
                me->SetFacingTo(voljinHome.GetOrientation());
                if (_stage == STAGE_SPEECH)
                {
                    _stage = STAGE_DONE;
                    me->Mount(VOLJIN_RAPTOR);
                    break;
                }

                _stage = STAGE_WAITING;
                me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
                events.ScheduleEvent(EVENT_LOOK_AROUND, 1s);
                break;
            default:
                break;
        }
    }

    void LookAround()
    {
        if (_stage == STAGE_SECOND)
        {
            if (CheckGroup(me, 40.0f).close)
                Talk(VOLJIN_HEAR_ME_AGAIN);
            else
                events.ScheduleEvent(EVENT_LOOK_AROUND, 2s);
            return;
        }

        ZaGroupCheck const group = CheckGroup(me, 30.0f);
        _standing = group.AllNear() && group.living >= START_MIN_PLAYERS ? _standing + 1 : 0;
        if (_standing >= (group.humans ? START_AFTER_HUMANS : START_AFTER_BOTS))
            BeginRitual(nullptr);
        else
            events.ScheduleEvent(EVENT_LOOK_AROUND, 1s);
    }

    void WaitForGong()
    {
        ZaGroupCheck const group = CheckGroup(me, 25.0f);
        ++_waited;
        _standing = group.AllNear() ? _standing + 1 : 0;
        if (_standing >= (group.humans ? GONG_AFTER_HUMANS : GONG_AFTER_BOTS) ||
            (_waited >= GONG_AFTER_ANYBODY && group.close))
        {
            me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK1H);
            GongStruck();
        }
        else
            events.ScheduleEvent(EVENT_WAIT_FOR_GONG, 1s);
    }

    void GongStruck()
    {
        if (_stage != STAGE_AT_THE_GONG)
            return;

        _stage = STAGE_SPEECH;
        events.Reset();
        PutMaceAway();
        _instance->SetData(DATA_ZA_GATE, DONE);
        WalkTo(POINT_VOLJIN_SPEECH, voljinSpeech, 6s);
    }

    void PutMaceAway()
    {
        MakeGongUsable(false);
        events.CancelEvent(EVENT_WAIT_FOR_GONG);
        me->RemoveAurasDueToSpell(SPELL_ZA_BANGING_THE_GONG);
        me->SetVirtualItem(0, 0);
    }

    void MakeGongUsable(bool usable)
    {
        GameObject* gong = _instance->GetGameObject(DATA_ZA_GONG);
        if (!gong)
            return;

        if (usable)
            gong->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
        else
            gong->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
    }

    InstanceScript* const _instance;
    ObjectGuid _starterGUID;
    Stage _stage = STAGE_NONE;
    uint32 _point = 0;
    uint32 _standing = 0;
    uint32 _waited = 0;
};

class npc_zulaman_voljin_za826 : public CreatureScript
{
public:
    npc_zulaman_voljin_za826() : CreatureScript("npc_zulaman_voljin_za826") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->AI()->GetData(VOLJIN_DATA_READY))
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "We're ready to open the gates.", GOSSIP_SENDER_MAIN,
                GOSSIP_ACTION_INFO_DEF);

        SendGossipMenuFor(player, VOLJIN_NPC_TEXT, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        CloseGossipMenuFor(player);
        if (action == GOSSIP_ACTION_INFO_DEF)
            if (npc_zulaman_voljin_za826AI* voljin = dynamic_cast<npc_zulaman_voljin_za826AI*>(creature->AI()))
                voljin->BeginRitual(player);
        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetZulAmanCataAI<npc_zulaman_voljin_za826AI>(creature);
    }
};

// ---------------------------------------------------------------------------------
// 23597 Amani'shi Guardian: two of them walk to the gate and wait there, the others are plain guards
// ---------------------------------------------------------------------------------
constexpr uint32 GUARDIAN_SPEAR = 13631;

Position const guardianPostWest = { 107.7912f, 1586.498f, 43.588f, 1.047f };
Position const guardianPostEast = { 131.8407f, 1590.247f, 43.614f, 2.0246f };

struct npc_zulaman_guardian_za826 : public ScriptedAI
{
    npc_zulaman_guardian_za826(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()),
        _atGate(creature->GetPositionY() >= GATE_AREA_MIN_Y), _speaker(creature->GetPositionX() >= 120.0f) { }

    void Reset() override
    {
        events.Reset();
        _enraged = false;
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_ZA_GATE_OPENING || !_atGate || !me->IsAlive())
            return;

        // The gate opens about ten seconds after the gong. The last event sets him free even if he cannot walk.
        _gate.Reset();
        _gate.ScheduleEvent(EVENT_GUARD_WALKS, _speaker ? 16500ms : 19200ms);
        _gate.ScheduleEvent(EVENT_GUARD_READY, 40s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == EVENT_GUARD_WALKS)
            _gate.RescheduleEvent(EVENT_GUARD_ARRIVED, 1ms);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_REND, 5s, 7s);
        if (_atGate)
            _instance->SetData(DATA_ZA_SAVAGES, 1);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_enraged || damage >= me->GetHealth() || !me->HealthBelowPctDamaged(50, damage))
            return;

        _enraged = true;
        Talk(GUARDIAN_ENRAGE);
        DoCastSelf(SPELL_ZA_ENRAGE_TRASH, true);
    }

    void UpdateAI(uint32 diff) override
    {
        _gate.Update(diff);
        while (uint32 eventId = _gate.ExecuteEvent())
            HandleGateEvent(eventId);

        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (events.ExecuteEvent() == EVENT_REND)
        {
            DoCastVictim(SPELL_ZA_REND);
            events.ScheduleEvent(EVENT_REND, 5s);
        }

        DoMeleeAttackIfReady();
    }

private:
    void HandleGateEvent(uint32 eventId)
    {
        Position const& post = _speaker ? guardianPostEast : guardianPostWest;
        switch (eventId)
        {
            case EVENT_GUARD_WALKS:
                if (_speaker)
                    me->SetVirtualItem(0, GUARDIAN_SPEAR);
                me->SetHomePosition(post);
                me->GetMotionMaster()->MovePoint(EVENT_GUARD_WALKS, post, FORCED_MOVEMENT_RUN);
                break;
            case EVENT_GUARD_ARRIVED:
                me->SetFacingTo(post.GetOrientation());
                me->SetEmoteState(EMOTE_STATE_READY1H);
                if (_speaker)
                    Talk(GUARDIAN_ALERT);
                _gate.RescheduleEvent(EVENT_GUARD_READY, _speaker ? 4s : 1s);
                break;
            case EVENT_GUARD_READY:
                me->SetImmuneToAll(false);
                break;
            default:
                break;
        }
    }

    InstanceScript* const _instance;
    EventMap _gate;             // not part of the fight: a reset must not stop the walk
    bool const _atGate;
    bool const _speaker;
    bool _enraged = false;
};

// ---------------------------------------------------------------------------------
// 23889 Amani'shi Savage: eight wait below the stairs and storm the gate, the others stand in front of Daakara
// ---------------------------------------------------------------------------------
Position const savageGoal = { 122.0f, 1580.0f, 43.6f, 1.57f };

struct npc_zulaman_savage_za826 : public ScriptedAI
{
    npc_zulaman_savage_za826(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_ZA_CHARGE || !me->IsAlive() || me->IsInCombat())
            return;

        Position goal = savageGoal;
        goal.m_positionX += frand(-7.0f, 7.0f);
        goal.m_positionY += frand(-3.0f, 3.0f);
        me->SetHomePosition(goal);
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->GetMotionMaster()->MovePoint(EVENT_FIGHT, goal, FORCED_MOVEMENT_RUN);
        _charge.Reset();
        _charge.ScheduleEvent(EVENT_FIGHT, 9s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == EVENT_FIGHT && !_charge.Empty())
            _charge.RescheduleEvent(EVENT_FIGHT, 1ms);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_HAMSTRING, 5s, 7s);
        events.ScheduleEvent(EVENT_SUNDER_ARMOR, 4s, 9s);
    }

    void UpdateAI(uint32 diff) override
    {
        _charge.Update(diff);
        if (_charge.ExecuteEvent() == EVENT_FIGHT)
        {
            me->SetImmuneToAll(false);
            DoZoneInCombat(me, 100.0f);
        }

        if (!UpdateVictim())
            return;

        events.Update(diff);
        switch (events.ExecuteEvent())
        {
            case EVENT_HAMSTRING:
                DoCastVictim(SPELL_ZA_HAMSTRING);
                events.ScheduleEvent(EVENT_HAMSTRING, 15s, 16s);
                break;
            case EVENT_SUNDER_ARMOR:
                DoCastVictim(SPELL_ZA_SUNDER_ARMOR);
                events.ScheduleEvent(EVENT_SUNDER_ARMOR, 10s, 18s);
                break;
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _charge;
};

// ---------------------------------------------------------------------------------
// The way up to Akil'zon: once the lookout has seen somebody, or somebody has walked past one of the triggers, the
// Tempest sends eagles and warriors until it is dead or everybody has left
// ---------------------------------------------------------------------------------
Position const lookoutWay[] =
{
    { 226.085f, 1461.75f, 25.9f },   { 228.176f, 1433.85f, 27.1f },   { 227.731f, 1412.55f, 34.5f },
    { 228.171f, 1388.29f, 42.45f },  { 232.543f, 1374.38f, 47.33f },  { 263.187f, 1376.49f, 49.3f },
    { 281.357f, 1378.96f, 49.3f },   { 312.537f, 1389.23f, 57.29f },  { 330.478f, 1394.2f, 71.36f }
};

// 24175 Amani'shi Lookout
struct npc_zulaman_lookout_za826 : public ScriptedAI
{
    npc_zulaman_lookout_za826(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() override
    {
        if (!_running)
            events.RescheduleEvent(EVENT_LOOK_AROUND, 1s);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_ZA_GAUNTLET_START:
                _running = true;
                _step = 0;
                events.Reset();
                me->CombatStop(true);
                // Without this a hit would not be noticed any more when the players try it again
                if (IsEngaged())
                    EngagementOver();

                me->SetImmuneToAll(true);
                Talk(LOOKOUT_INVADERS);
                NextPoint();
                break;
            case ACTION_ZA_GAUNTLET_RESET:
            {
                _running = false;
                _struck = false;
                events.Reset();
                me->GetMotionMaster()->Clear();
                Position home = me->GetHomePosition();
                me->NearTeleportTo(home);
                me->SetVisible(true);
                me->SetImmuneToAll(false);
                events.ScheduleEvent(EVENT_LOOK_AROUND, 5s);
                break;
            }
            default:
                break;
        }
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _struck = true;
        events.RescheduleEvent(EVENT_LOOK_AROUND, 1ms);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && _running && id == _step)
            events.RescheduleEvent(EVENT_NEXT_POINT, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        switch (events.ExecuteEvent())
        {
            case EVENT_LOOK_AROUND:
                // If he is told to run, his events begin anew
                events.ScheduleEvent(EVENT_LOOK_AROUND, 1s);
                if (_instance->GetData(DATA_ZA_GAUNTLET) == NOT_STARTED &&
                    (_struck || CheckGroup(me, 35.0f).close))
                    _instance->SetData(DATA_ZA_GAUNTLET, IN_PROGRESS);
                break;
            case EVENT_NEXT_POINT:
                NextPoint();
                break;
            default:
                break;
        }
    }

private:
    void NextPoint()
    {
        if (_step >= std::size(lookoutWay))
        {
            me->SetVisible(false);
            return;
        }

        Position const& goal = lookoutWay[_step];
        ++_step;
        me->GetMotionMaster()->MovePoint(_step, goal, FORCED_MOVEMENT_RUN);
        events.RescheduleEvent(EVENT_NEXT_POINT, 8s);
    }

    InstanceScript* const _instance;
    uint32 _step = 0;
    bool _running = false;
    bool _struck = false;
};

// 24223 Zone Aggro Trigger
struct npc_zulaman_eagle_trigger_za826 : public ScriptedAI
{
    npc_zulaman_eagle_trigger_za826(Creature* creature) : ScriptedAI(creature),
        _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 2000)
            return;

        _timer = 0;
        if (_instance->GetData(DATA_ZA_GAUNTLET) == NOT_STARTED && CheckGroup(me, 25.0f).close)
            _instance->SetData(DATA_ZA_GAUNTLET, IN_PROGRESS);
    }

private:
    InstanceScript* const _instance;
    uint32 _timer = 0;
};

// 24549 Amani'shi Tempest: the one on the way up sends the eagles and warriors, the others guard the Hex Lord
Position const reinforcementsPlace = { 192.938f, 1422.35f, 15.724f, 0.4f };
constexpr Milliseconds EAGLES_EVERY         = 30s;
constexpr Milliseconds WARRIORS_EVERY       = 40s;
// Bots turn round for every wave and meet it at the foot of the way. With a wave every 10 to 20 s they never got up,
// so for bots alone eagles and warriors come together, and the pause after them is long enough for the climb.
constexpr Milliseconds WAVES_EVERY_FOR_BOTS = 90s;

struct npc_zulaman_tempest_za826 : public ScriptedAI
{
    npc_zulaman_tempest_za826(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()),
        _summons(creature), _commander(creature->GetPositionZ() >= 50.0f) { }

    void Reset() override
    {
        events.Reset();
    }

    void DoAction(int32 action) override
    {
        if (!_commander)
            return;

        _waves.Reset();
        if (action == ACTION_ZA_GAUNTLET_RESET)
        {
            _summons.DespawnAll();
            return;
        }

        if (action != ACTION_ZA_GAUNTLET_START || me->IsInCombat())
            return;

        _nobody = 0;
        _botsAlone = !CheckGroup(me, 40.0f).humans;
        _waves.ScheduleEvent(EVENT_EAGLES, 10s);
        _waves.ScheduleEvent(EVENT_WARRIORS, 20s);
        _waves.ScheduleEvent(EVENT_CHECK_AREA, 3s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _waves.Reset();
        events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 2s, 4500ms);
        events.ScheduleEvent(EVENT_THUNDERCLAP, 9s, 11s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _waves.Reset();
        if (_commander)
            _instance->SetData(DATA_ZA_GAUNTLET, DONE);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        ScriptedAI::EnterEvadeMode(why);
        if (_commander)
            _instance->SetData(DATA_ZA_GAUNTLET, NOT_STARTED);
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
        summon->SetNoCallAssistance(true);      // or the eagles bring the boss with them
        DoZoneInCombat(summon, 150.0f);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void UpdateAI(uint32 diff) override
    {
        _waves.Update(diff);
        while (uint32 eventId = _waves.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_EAGLES:
                    CallHelp(NPC_ZA_AMANI_EAGLE, 3, 10.0f);
                    _waves.ScheduleEvent(EVENT_EAGLES, _botsAlone ? WAVES_EVERY_FOR_BOTS : EAGLES_EVERY);
                    break;
                case EVENT_WARRIORS:
                    CallHelp(NPC_ZA_WARRIOR, 2, 0.0f);
                    _waves.ScheduleEvent(EVENT_WARRIORS, _botsAlone ? WAVES_EVERY_FOR_BOTS : WARRIORS_EVERY);
                    break;
                case EVENT_CHECK_AREA:
                    _nobody = IsAnybodyOnTheWay() ? 0 : _nobody + 1;
                    if (_nobody >= 5)
                    {
                        // Calls DoAction with the reset, so nothing may come after it
                        _instance->SetData(DATA_ZA_GAUNTLET, NOT_STARTED);
                        return;
                    }
                    _waves.ScheduleEvent(EVENT_CHECK_AREA, 3s);
                    break;
                default:
                    break;
            }
        }

        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (events.ExecuteEvent())
        {
            case EVENT_CHAIN_LIGHTNING:
                DoCastVictim(SPELL_ZA_CHAIN_LIGHTNING_TEMPEST);
                events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 12s, 15s);
                break;
            case EVENT_THUNDERCLAP:
                DoCastVictim(SPELL_ZA_THUNDERCLAP_TEMPEST);
                events.ScheduleEvent(EVENT_THUNDERCLAP, 9s, 11s);
                break;
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

private:
    void CallHelp(uint32 entry, uint32 count, float height)
    {
        // A slow group must not drown in them
        for (uint32 i = 0; i < count && _summons.size() < 8; ++i)
        {
            Position pos = reinforcementsPlace;
            pos.m_positionX += frand(-4.0f, 4.0f);
            pos.m_positionY += frand(-4.0f, 4.0f);
            pos.m_positionZ += height;
            me->SummonCreature(entry, pos, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 20 * IN_MILLISECONDS);
        }
    }

    bool IsAnybodyOnTheWay() const
    {
        bool found = false;
        me->GetMap()->DoForAllPlayers([&found](Player* player)
        {
            if (player->IsAlive() && !player->IsGameMaster() &&
                player->GetPositionX() > 185.0f && player->GetPositionX() < 345.0f &&
                player->GetPositionY() > 1340.0f && player->GetPositionY() < 1490.0f)
                found = true;
        });
        return found;
    }

    InstanceScript* const _instance;
    SummonList _summons;
    EventMap _waves;
    uint32 _nobody = 0;
    bool _botsAlone = false;
    bool const _commander;
};

// ---------------------------------------------------------------------------------
// 23586 Amani'shi Scout: runs to the next drum and calls two reinforcements out of a hut
// ---------------------------------------------------------------------------------
// Drums and huts are marked with the same trigger creature; only its place and direction tell which is which
bool IsHut(Creature const* trigger)
{
    return trigger->GetOrientation() > 2.7f || (trigger->GetPositionY() > 1270.0f && trigger->GetPositionY() < 1280.0f);
}

struct npc_zulaman_scout_za826 : public ScriptedAI
{
    npc_zulaman_scout_za826(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
        me->SetReactState(REACT_AGGRESSIVE);
        _drumGUID.Clear();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Talk(SCOUT_ALARM);

        // Not here: the chase of his first target begins after this function
        events.ScheduleEvent(EVENT_RUN_TO_THE_DRUM, 1ms);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == EVENT_AT_THE_DRUM && _drumGUID)
            events.RescheduleEvent(EVENT_AT_THE_DRUM, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        switch (events.ExecuteEvent())
        {
            case EVENT_RUN_TO_THE_DRUM:
                RunToTheDrum();
                break;
            case EVENT_AT_THE_DRUM:
                BeatTheDrum();
                events.ScheduleEvent(EVENT_FIGHT, 5s);
                break;
            case EVENT_FIGHT:
                me->InterruptNonMeleeSpells(false);
                me->SetReactState(REACT_AGGRESSIVE);
                if (Unit* target = SelectTarget(SelectTargetMethod::MaxThreat))
                    AttackStart(target);
                events.ScheduleEvent(EVENT_SHOOT, 2s);
                events.ScheduleEvent(EVENT_MULTI_SHOT, 6s);
                break;
            case EVENT_SHOOT:
                DoCastVictim(SPELL_ZA_SHOOT);
                events.ScheduleEvent(EVENT_SHOOT, 4s, 5s);
                break;
            case EVENT_MULTI_SHOT:
                DoCastVictim(SPELL_ZA_MULTI_SHOT);
                events.ScheduleEvent(EVENT_MULTI_SHOT, 20s, 24s);
                break;
            default:
                break;
        }

        if (me->GetVictim())
            DoMeleeAttackIfReady();
    }

private:
    // The nearest drum, or any one of the huts
    Creature* FindMark(bool hut) const
    {
        std::list<Creature*> marks;
        me->GetCreatureListWithEntryInGrid(marks, NPC_ZA_WORLD_TRIGGER, 50.0f);
        // Those with a greater x belong to Jan'alai
        marks.remove_if([hut](Creature const* mark)
        {
            return mark->GetPositionX() >= -90.0f || IsHut(mark) != hut;
        });
        if (marks.empty())
            return nullptr;

        if (hut)
            return Acore::Containers::SelectRandomContainerElement(marks);

        marks.sort(Acore::ObjectDistanceOrderPred(me));
        return marks.front();
    }

    void RunToTheDrum()
    {
        Creature* drum = FindMark(false);
        if (!drum)
        {
            events.ScheduleEvent(EVENT_FIGHT, 1ms);
            return;
        }

        _drumGUID = drum->GetGUID();
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->MovePoint(EVENT_AT_THE_DRUM, drum->GetPosition(), FORCED_MOVEMENT_RUN);
        events.ScheduleEvent(EVENT_AT_THE_DRUM, 10s);
    }

    void BeatTheDrum()
    {
        if (Creature* drum = ObjectAccessor::GetCreature(*me, _drumGUID))
            me->SetFacingToObject(drum);

        _drumGUID.Clear();
        DoCastSelf(SPELL_ZA_ALERT_DRUMS);

        Creature* hut = FindMark(true);
        for (uint8 i = 0; hut && i < 2; ++i)
            if (Creature* helper = me->SummonCreature(NPC_ZA_REINFORCEMENT, hut->GetNearPosition(2.0f, i * 3.0f),
                TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 60 * IN_MILLISECONDS))
                DoZoneInCombat(helper, 80.0f);
    }

    ObjectGuid _drumGUID;
};

// ---------------------------------------------------------------------------------
// 52939, 52941, 52943, 52945: the four hostages. The instance script summons them and tells them when their boss is
// dead.
// ---------------------------------------------------------------------------------
constexpr uint8 NO_TEXT = 255;

struct HostageTexts
{
    uint32 entry;
    uint8 saved;        // the boss is dead
    uint8 waiting;      // still in the cage
    uint8 free;
    uint8 search;       // on the way to the things
    uint8 done;
};

HostageTexts const hostageTexts[] =
{
    { NPC_ZA_HAZLEK,    0,          1,          4,  NO_TEXT,    5 },
    { NPC_ZA_BAKKALZU,  0,          0,          1,  2,          3 },
    { NPC_ZA_NORKANI,   0,          1,          2,  3,          5 },
    { NPC_ZA_KASHA,     NO_TEXT,    NO_TEXT,    0,  1,          3 }
};

// What a freed hostage still has to say
constexpr uint32 HOSTAGE_NPC_TEXT           = 18002;
constexpr uint32 HOSTAGE_NPC_TEXT_NORKANI   = 18005;

// A player opens the cage with a click. If nobody does, the hostage helps himself: so many seconds after the boss, and
// somebody must have stood in front of the cage for some seconds
constexpr uint32 HOSTAGE_AFTER_BOSS     = 45;
constexpr uint32 HOSTAGE_AFTER_VISIT    = 8;

struct npc_zulaman_hostage_za826 : public ScriptedAI
{
    npc_zulaman_hostage_za826(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        for (HostageTexts const& texts : hostageTexts)
            if (texts.entry == me->GetEntry())
                _texts = &texts;
    }

    void AttackStart(Unit* /*who*/) override { }

    void DoAction(int32 action) override
    {
        if (action == ACTION_ZA_HOSTAGE_FREE)
        {
            SetFree();
            return;
        }

        if (action != ACTION_ZA_HOSTAGE_SAVED || _saved)
            return;

        _saved = true;
        events.ScheduleEvent(EVENT_FIRST_WORDS, 8s);
        events.ScheduleEvent(EVENT_LOOK_AROUND, 8s);
    }

    void sGossipHello(Player* player) override
    {
        if (_free)
        {
            ClearGossipMenuFor(player);
            SendGossipMenuFor(player,
                me->GetEntry() == NPC_ZA_NORKANI ? HOSTAGE_NPC_TEXT_NORKANI : HOSTAGE_NPC_TEXT, me->GetGUID());
            return;
        }

        // The menu of the database has one line to choose; if there is none, the click is enough
        if (player->PlayerTalkClass->GetGossipMenu().Empty())
            sGossipSelect(player, 0, 0);
    }

    void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
    {
        CloseGossipMenuFor(player);
        if (_saved && !_leaving)
            Leave();
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && (id == EVENT_OUT_OF_CAGE || id == EVENT_AT_CHEST) && id == _goal)
            events.RescheduleEvent(id, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_FIRST_WORDS:
                    me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
                    Say(_texts ? _texts->saved : NO_TEXT);
                    events.ScheduleEvent(EVENT_WAITING_WORDS, 60s);
                    break;
                case EVENT_WAITING_WORDS:
                    Say(_texts ? _texts->waiting : NO_TEXT);
                    events.ScheduleEvent(EVENT_WAITING_WORDS, 60s);
                    break;
                case EVENT_LOOK_AROUND:
                    ++_waited;
                    if (CheckGroup(me, 20.0f).close)
                        ++_visited;
                    if (_waited >= HOSTAGE_AFTER_BOSS && _visited >= HOSTAGE_AFTER_VISIT)
                        Leave();
                    else
                        events.ScheduleEvent(EVENT_LOOK_AROUND, 1s);
                    break;
                case EVENT_LEAVE_CAGE:
                    if (ZaHostageInfo const* info = GetHostageInfo(me->GetEntry()))
                        WalkTo(EVENT_OUT_OF_CAGE, info->exit, 5s);
                    break;
                case EVENT_OUT_OF_CAGE:
                    Say(_texts ? _texts->free : NO_TEXT);
                    if (ZaHostageInfo const* info = GetHostageInfo(me->GetEntry()))
                        WalkTo(EVENT_AT_CHEST, info->atChest, 20s);
                    break;
                case EVENT_AT_CHEST:
                    _goal = 0;
                    if (ZaHostageInfo const* info = GetHostageInfo(me->GetEntry()))
                    {
                        me->SetHomePosition(info->atChest);
                        me->SetFacingTo(info->atChest.GetOrientation());
                    }
                    Say(_texts ? _texts->search : NO_TEXT);
                    events.ScheduleEvent(EVENT_LAST_WORDS, 4s);
                    break;
                case EVENT_LAST_WORDS:
                    Say(_texts ? _texts->done : NO_TEXT);
                    _instance->SetData(DATA_ZA_HOSTAGE_FREED, me->GetEntry());
                    SetFree();
                    break;
                default:
                    break;
            }
        }
    }

private:
    void Say(uint8 text)
    {
        if (text != NO_TEXT)
            Talk(text);
    }

    void SetFree()
    {
        _free = true;
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    }

    void Leave()
    {
        _leaving = true;
        events.Reset();
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        if (ZaHostageInfo const* info = GetHostageInfo(me->GetEntry()))
            if (GameObject* cage = me->FindNearestGameObject(info->cage, 30.0f))
                cage->SetGoState(GO_STATE_ACTIVE);

        events.ScheduleEvent(EVENT_LEAVE_CAGE, 1500ms);
    }

    void WalkTo(uint32 goal, Position const& pos, Milliseconds limit)
    {
        _goal = goal;
        me->GetMotionMaster()->MovePoint(goal, pos, FORCED_MOVEMENT_RUN);
        events.RescheduleEvent(goal, limit);
    }

    InstanceScript* const _instance;
    HostageTexts const* _texts = nullptr;
    uint32 _goal = 0;
    uint32 _waited = 0;
    uint32 _visited = 0;
    bool _saved = false;
    bool _leaving = false;
    bool _free = false;
};

// 97978 - Ancient Guardian (Zandalari Hierophant): takes away the next deadly hit and leaves its target with at least
// half of its health
class spell_zulaman_ancient_guardian_za826 : public AuraScript
{
    PrepareAuraScript(spell_zulaman_ancient_guardian_za826);

    void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
    {
        amount = -1;
    }

    void HandleAbsorb(AuraEffect* /*aurEff*/, DamageInfo& damageInfo, uint32& absorbAmount)
    {
        absorbAmount = 0;
        Unit* target = GetTarget();
        if (damageInfo.GetDamage() < target->GetHealth())
            return;

        absorbAmount = damageInfo.GetDamage();
        target->SetHealth(std::max(target->GetHealth(), target->CountPctFromMaxHealth(50)));
        Remove(AURA_REMOVE_BY_ENEMY_SPELL);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_zulaman_ancient_guardian_za826::CalculateAmount, EFFECT_1,
            SPELL_AURA_SCHOOL_ABSORB);
        OnEffectAbsorb += AuraEffectAbsorbFn(spell_zulaman_ancient_guardian_za826::HandleAbsorb, EFFECT_1);
    }
};
}

void AddSC_zulaman_trash_za826()
{
    using namespace ZulAmanCata;
    using namespace ZulAmanCata::Trash;

    new npc_zulaman_voljin_za826();
    RegisterZulAmanCataCreatureAI(npc_zulaman_guardian_za826);
    RegisterZulAmanCataCreatureAI(npc_zulaman_savage_za826);
    RegisterZulAmanCataCreatureAI(npc_zulaman_lookout_za826);
    RegisterZulAmanCataCreatureAI(npc_zulaman_eagle_trigger_za826);
    RegisterZulAmanCataCreatureAI(npc_zulaman_tempest_za826);
    RegisterZulAmanCataCreatureAI(npc_zulaman_scout_za826);
    RegisterZulAmanCataCreatureAI(npc_zulaman_hostage_za826);
    RegisterSpellScript(spell_zulaman_ancient_guardian_za826);
}
