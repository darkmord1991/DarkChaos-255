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
 * Heart of Fear (map 1009): Blade Lord Ta'yak.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/HeartOfFear/boss_tayak.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_tayak                         creature 62543
 *   npc_tayak_tempest                  creature 62908
 *   npc_tayak_storm                    creature 63278
 *   spell_tayak_unseen_strike          spell 122994
 *   spell_tayak_blade_tempest          spell 125312
 *
 * The fight: his students in the four side rooms have to fall before he can be attacked. He sends whirlwinds (Tempest
 * Slash), steps to a player and cuts everybody around him (Wind Step), vanishes and strikes a marked player with a blow
 * all in front of him share (Unseen Strike), and wears the tank's armour down (Overwhelming Assault). In heroic mode he
 * pulls the raid together and spins (Blade Tempest). At 20 % he waits at the far end of the hall behind rows of
 * whirlwinds, at 10 % he changes to the other end.
 *
 * DC deltas vs LoA:
 *   * Nobody rides a whirlwind: the player vehicles (63567), the riding auras and the spells that seize players are not
 *     used. The raid is set down at the start of the hall, and a whirlwind of the last phase throws who it touches
 *     25 yards back.
 *   * This client has no movement forces. Who walks beside the lanes of the whirlwinds is blown back once a second. The
 *     pull of Blade Tempest is one jump to the boss as his cast ends.
 *   * Playerbots: 18 seconds after the hall opens those that are still far away are set down near the boss, two a
 *     second. Bots within 40 yards of the marked player take their share of Unseen Strike. Whirlwinds do not throw bots
 *     in the last phase, a Tempest Slash takes 15 % and a turn of Blade Tempest 3 % of a bot's health at most.
 *   * At most five Tempest Slashes whirl at a time (LoA: all of the fight, more than thirty).
 *   * The entry of the room is seen by distance (LoA: area trigger 8261). The braziers of the achievement are not
 *     ported.
 */

#include "Creature.h"
#include "EventMap.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "heart_of_fear_dc.h"
#include <array>
#include <deque>
#include <list>
#include <unordered_map>
#include <vector>

using namespace HeartOfFear;

namespace
{
enum TayakSpells : uint32
{
    SPELL_TEMPEST_SLASH             = 122842,
    SPELL_TEMPEST_SLASH_WHIRLWIND   = 122854,       // on a whirlwind; only its picture is used
    SPELL_TEMPEST_SLASH_DAMAGE      = 122853,
    SPELL_UNSEEN_STRIKE_MARK        = 123017,
    SPELL_UNSEEN_STRIKE_DAMAGE      = 122994,
    SPELL_WIND_STEP                 = 123180,
    SPELL_OVERWHELMING_ASSAULT      = 123474,
    SPELL_INTENSIFY_SLOW            = 123470,       // every 60 seconds
    SPELL_INTENSIFY_FAST            = 132254,       // every 10 seconds
    SPELL_INTENSIFY                 = 123471,
    SPELL_BLADE_TEMPEST             = 125310,
    SPELL_STORM_UNLEASHED           = 124785,
    SPELL_STORM_UNLEASHED_SPIN      = 123814,       // he spins inside a whirlwind
    SPELL_STORM_UNLEASHED_WHIRLWIND = 123598        // on a whirlwind of the hall; only its picture is used
};

enum TayakEvents
{
    // They wait while he is away for a strike or a step
    EVENT_TEMPEST_SLASH             = 1,
    EVENT_UNSEEN_STRIKE,
    EVENT_WIND_STEP,
    EVENT_OVERWHELMING_ASSAULT,
    EVENT_BLADE_TEMPEST,

    // They run on by themselves
    EVENT_STRIKE,
    EVENT_STEP_BACK,
    EVENT_PULL_RAID,
    EVENT_SEND_STORM,
    EVENT_BLOW,
    EVENT_BRING_BOTS,
    EVENT_BERSERK
};

enum TayakTexts
{
    TALK_READY                      = 0,
    TALK_AGGRO                      = 1,
    TALK_DEATH                      = 2,
    TALK_SLAY                       = 3,
    TALK_STUDENT_DIED               = 4,
    TALK_STORM_UNLEASHED            = 5,
    TALK_INTRO                      = 6,
    TALK_UNSEEN_STRIKE              = 7
};

uint32 const PointEnd = 1;

Position const HallCenter = { -2119.34f, 281.38f, 420.90f, 0.0f };
float const HallRadius = 115.0f;

// The two ends of the hall, each with the way he looks from there. The raid starts at the other one.
std::array<Position, 2> const HallEnds =
{{
    { -2119.07f, 379.37f, 422.17f, 4.712f },
    { -2119.07f, 184.99f, 422.17f, 1.571f }
}};

std::array<float, 3> const LaneX = {{ -2126.1f, -2119.4f, -2112.9f }};
float const LaneZ = 421.0f;
float const LaneLength = 168.0f;
float const LaneHalfWidth = 10.0f;                  // of the three lanes together
float const HallHalfWidth = 23.0f;
float const StormSpeed = 9.45f;

std::array<uint32, 4> const Instructors =
{{ NPC_INSTRUCTOR_KLITHAK, NPC_INSTRUCTOR_TAKTHOK, NPC_INSTRUCTOR_MALTIK, NPC_INSTRUCTOR_ZARIK }};

std::array<uint32, 4> const Students =
{{ NPC_SETTHIK_GALESLICER, NPC_KORTHIK_SILENTWING, NPC_KORTHIK_SWARMER, NPC_SETTHIK_TEMPEST }};

// Whom a whirlwind has thrown lately. One of these per whirlwind.
class ThrownPlayers
{
public:
    void Update(uint32 diff)
    {
        for (auto itr = _pauses.begin(); itr != _pauses.end();)
        {
            if (itr->second <= diff)
                itr = _pauses.erase(itr);
            else
            {
                itr->second -= diff;
                ++itr;
            }
        }
    }

    // True if the player has not been thrown within the time, and notes it.
    bool Catch(Player const* player, uint32 pause)
    {
        return _pauses.emplace(player->GetGUID(), pause).second;
    }

private:
    std::unordered_map<ObjectGuid, uint32> _pauses;
};
}

// 62543 - Blade Lord Ta'yak
struct boss_tayak : public DCPandariaHOF::HOFBossAI
{
    enum TayakPhase
    {
        PHASE_NORMAL,
        PHASE_STORM_FIRST,
        PHASE_STORM_SECOND
    };

    boss_tayak(Creature* creature) : HOFBossAI(creature, DATA_TAYAK, HallCenter, HallRadius) { }

    void Reset() override
    {
        _Reset();
        _stepEvents.Reset();
        _phase = PHASE_NORMAL;
        _away = false;
        _strikeTarget.Clear();
        _tempests.clear();
        _lastLane = LaneX.size();
        Show(true);
        me->SetCombatMovement(true);
        for (uint32 spellId : { SPELL_INTENSIFY_SLOW, SPELL_INTENSIFY_FAST, SPELL_INTENSIFY, SPELL_STORM_UNLEASHED,
            SPELL_STORM_UNLEASHED_SPIN })
            me->RemoveAurasDueToSpell(spellId);
        me->RemoveAurasDueToSpell(SPELL_BERSERK);
        DCPandariaHOF::RemoveAuraFromPlayers(me, SPELL_WIND_STEP);
        ShowFrame(false);

        if (_ready)
            GetReady();
        else
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        }
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_STUDENT_DIED && !me->IsEngaged() && _studentTalkPause == 0)
        {
            _studentTalkPause = 20 * IN_MILLISECONDS;
            DCPandaria::SayIfText(me, TALK_STUDENT_DIED);
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        if (!me->IsEngaged())
            return;

        ShowFrame(true);
        DCPandaria::SayIfText(me, TALK_AGGRO);
        DoCastSelf(SPELL_INTENSIFY_SLOW, true);
        events.ScheduleEvent(EVENT_TEMPEST_SLASH, 10s);
        events.ScheduleEvent(EVENT_OVERWHELMING_ASSAULT, 14500ms, 16500ms);
        events.ScheduleEvent(EVENT_WIND_STEP, 19500ms, 21500ms);
        events.ScheduleEvent(EVENT_UNSEEN_STRIKE, 30500ms);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_BLADE_TEMPEST, 60s);

        _stepEvents.ScheduleEvent(EVENT_BERSERK, 495s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        Show(true);
        HOFBossAI::EnterEvadeMode(why);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        summon->SetFaction(me->GetFaction());
        if (summon->GetEntry() != NPC_TEMPEST_STALKER)
            return;

        summon->GetMotionMaster()->MovePoint(PointEnd, _slashPlace, FORCED_MOVEMENT_NONE, 10.0f);
        _tempests.push_back(summon->GetGUID());
        if (_tempests.size() <= 5)
            return;

        if (Creature* oldest = ObjectAccessor::GetCreature(*me, _tempests.front()))
            oldest->DespawnOrUnsummon();
        _tempests.pop_front();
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
        _stepEvents.Reset();
        ShowFrame(false);
        DCPandariaHOF::RemoveAuraFromPlayers(me, SPELL_WIND_STEP);
    }

    // The marked player, for the script of the strike.
    ObjectGuid GetGUID(int32 /*id*/) const override
    {
        return _strikeTarget;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_ready)
        {
            UpdateLesson(diff);
            return;
        }

        if (!UpdateVictim())
            return;

        if (IsAbandoned(diff))
        {
            EndFight();
            return;
        }

        _stepEvents.Update(diff);
        while (uint32 eventId = _stepEvents.ExecuteEvent())
            ExecuteStepEvent(eventId);

        if (_away || _phase != PHASE_NORMAL)
        {
            if (_phase == PHASE_STORM_FIRST && me->HealthBelowPct(10))
                StartStorm(PHASE_STORM_SECOND);

            return;
        }

        events.Update(diff);
        if (_beam.IsRunning(me) || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (me->HealthBelowPct(20))
        {
            StartStorm(PHASE_STORM_FIRST);
            return;
        }

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (_away || me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_TEMPEST_SLASH:
                if (Player* target = DCPandariaHOF::PickVictim(me, 100.0f))
                {
                    _slashPlace = target->GetPosition();
                    _beam.Start(me, target, SPELL_TEMPEST_SLASH);
                }
                events.ScheduleEvent(EVENT_TEMPEST_SLASH, 15500ms);
                break;
            case EVENT_UNSEEN_STRIKE:
                StartUnseenStrike();
                events.ScheduleEvent(EVENT_UNSEEN_STRIKE, 53s, 61s);
                break;
            case EVENT_WIND_STEP:
                StepAway();
                events.ScheduleEvent(EVENT_WIND_STEP, 24s, 26s);
                break;
            case EVENT_OVERWHELMING_ASSAULT:
                DCPandariaHOF::CastGrowingBlow(me, me->GetVictim(), SPELL_OVERWHELMING_ASSAULT);
                events.ScheduleEvent(EVENT_OVERWHELMING_ASSAULT, 20500ms);
                break;
            case EVENT_BLADE_TEMPEST:
                // Three seconds of cast, six of spinning. The raid lands as the spinning starts.
                DoCastSelf(SPELL_BLADE_TEMPEST);
                _stepEvents.ScheduleEvent(EVENT_PULL_RAID, 2s);
                events.ScheduleEvent(EVENT_BLADE_TEMPEST, 60s);
                break;
            default:
                break;
        }
    }

private:
    // Before the fight

    void UpdateLesson(uint32 diff)
    {
        _studentTalkPause -= std::min(_studentTalkPause, diff);
        _lessonTimer += diff;
        if (_lessonTimer < 1500 || !instance)
            return;

        _lessonTimer = 0;
        if (instance->GetData(DATA_TAYAK_EVENT) == DONE)
        {
            GetReady();
            return;
        }

        if (DCPandariaHOF::GetFighters(me->GetMap(), HallCenter, 80.0f).empty())
            return;

        if (!_lessonStarted)
        {
            _lessonStarted = true;
            DCPandaria::SayIfText(me, TALK_INTRO);
            std::list<Creature*> instructors;
            me->GetCreatureListWithEntryInGrid(instructors,
                std::vector<uint32>(Instructors.begin(), Instructors.end()), 60.0f);
            for (Creature* instructor : instructors)
                DCPandariaHOF::SendAction(instructor, ACTION_INSTRUCTORS_GO);

            return;
        }

        if (HasStudent())
            return;

        DCPandaria::SayIfText(me, TALK_READY);
        instance->SetData(DATA_TAYAK_EVENT, DONE);
        GetReady();
    }

    bool HasStudent()
    {
        std::list<Creature*> students;
        me->GetCreatureListWithEntryInGrid(students, std::vector<uint32>(Students.begin(), Students.end()), 150.0f);
        return std::any_of(students.begin(), students.end(), [](Creature const* student)
        {
            return student->IsAlive();
        });
    }

    void GetReady()
    {
        _ready = true;
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    // Unseen Strike and Wind Step

    void Show(bool shown)
    {
        if (shown)
            me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        else
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);

        if (me->IsVisible() != shown)
            me->SetVisible(shown);
    }

    void AppearAt(Position const& place)
    {
        me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ() + 0.3f,
            place.GetOrientation());
    }

    void StartUnseenStrike()
    {
        Player* target = DCPandariaHOF::PickVictim(me, 100.0f);
        if (!target)
            return;

        _away = true;
        _strikeTarget = target->GetGUID();
        DCPandaria::SayIfText(me, TALK_UNSEEN_STRIKE, target);
        DCPandariaHOF::HoldAura(me, target, SPELL_UNSEEN_STRIKE_MARK, 5s);

        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        Show(false);
        _stepEvents.ScheduleEvent(EVENT_STRIKE, 5s);
    }

    void UnseenStrike()
    {
        // He strikes from the side he left the raid to, so that whoever stands with the marked player is in front.
        if (Player* target = ObjectAccessor::GetPlayer(*me, _strikeTarget))
            if (target->IsAlive() && target->IsWithinDist2d(&HallCenter, HallRadius))
            {
                AppearAt(DCPandariaHOF::PointFrom(*target, 3.0f, target->GetAngle(me)));
                DCPandariaHOF::FaceNow(me, target);
                Show(true);
                DoCastSelf(SPELL_UNSEEN_STRIKE_DAMAGE, true);
            }

        _strikeTarget.Clear();
        _away = false;
        Show(true);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void StepAway()
    {
        Player* target = DCPandariaHOF::PickVictim(me, 100.0f);
        if (!target || !me->GetVictim())
            return;

        _away = true;
        AppearAt(DCPandariaHOF::PointFrom(*target, 2.0f, target->GetAngle(me)));
        DCPandariaHOF::FaceNow(me, target);
        for (Player* player : DCPandariaHOF::GetFighters(me->GetMap(), *target, 8.0f))
            if (!player->IsCharmed())
                me->AddAura(DCPandariaHOF::SpellFor(me, SPELL_WIND_STEP), player);

        _stepEvents.ScheduleEvent(EVENT_STEP_BACK, 1s);
    }

    void StepBack()
    {
        _away = false;
        if (Unit* victim = me->GetVictim())
            if (!me->IsWithinMeleeRange(victim))
            {
                AppearAt(DCPandariaHOF::PointFrom(*victim, 3.0f, victim->GetOrientation()));
                DCPandariaHOF::FaceNow(me, victim);
            }
    }

    void PullRaid()
    {
        for (Player* player : Fighters())
            if (!player->IsWithinDist2d(me, 4.0f))
            {
                Position const place = DCPandariaHOF::PointFrom(*me, 2.0f, me->GetAngle(player));
                player->GetMotionMaster()->MoveJump(place, 40.0f, 8.0f);
            }
    }

    // Storm Unleashed

    std::size_t End() const
    {
        return _phase == PHASE_STORM_SECOND ? 1 : 0;
    }

    void StartStorm(TayakPhase phase)
    {
        bool const first = phase == PHASE_STORM_FIRST;
        _phase = phase;
        _away = false;
        DCPandaria::SayIfText(me, TALK_STORM_UNLEASHED);
        me->InterruptNonMeleeSpells(false);
        summons.DespawnAll();
        _tempests.clear();
        _lastLane = LaneX.size();

        if (first)
        {
            events.Reset();
            me->AttackStop();
            me->SetReactState(REACT_PASSIVE);
            me->SetCombatMovement(false);
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveIdle();
            me->RemoveAurasDueToSpell(SPELL_INTENSIFY_SLOW);
            DoCastSelf(SPELL_INTENSIFY_FAST, true);
            DoCastSelf(SPELL_STORM_UNLEASHED, true);
            DoCastSelf(SPELL_STORM_UNLEASHED_SPIN, true);
        }

        Position const& end = HallEnds[End()];
        AppearAt(end);
        DCPandariaHOF::FaceNow(me, end.GetOrientation());

        // The first time the storm carries the raid to the start of the hall; the second time it stands there already.
        if (first)
            for (Player* player : Fighters())
                if (!player->IsCharmed())
                    DCPandariaHOF::SetDownNear(player, HallEnds[1], 1.0f, 5.0f);

        for (uint32 eventId : { EVENT_SEND_STORM, EVENT_BLOW, EVENT_BRING_BOTS })
            _stepEvents.CancelEvent(eventId);
        _stepEvents.ScheduleEvent(EVENT_SEND_STORM, 1s);
        _stepEvents.ScheduleEvent(EVENT_BLOW, 2s);
        _stepEvents.ScheduleEvent(EVENT_BRING_BOTS, 18s);
    }

    // One whirlwind on a lane the last one did not take.
    void SendStorm()
    {
        bool const repeats = _lastLane < LaneX.size();
        std::size_t lane = urand(0, uint32(LaneX.size()) - (repeats ? 2 : 1));
        if (repeats && lane >= _lastLane)
            ++lane;
        _lastLane = lane;

        float const angle = HallEnds[End()].GetOrientation();
        float const startY = HallEnds[End()].GetPositionY() + (End() ? 14.0f : -14.0f);
        Position const start = { LaneX[lane], startY, LaneZ, angle };
        if (Creature* storm = me->SummonCreature(NPC_STORM_TORNADO, start, TEMPSUMMON_TIMED_DESPAWN, 25000))
            storm->GetMotionMaster()->MovePoint(PointEnd, DCPandariaHOF::PointFrom(start, LaneLength, angle),
                FORCED_MOVEMENT_NONE, StormSpeed, false);
    }

    void BlowBack()
    {
        float const angle = HallEnds[End()].GetOrientation();
        for (Player* player : Fighters())
        {
            float const beside = std::fabs(player->GetPositionX() - HallCenter.GetPositionX());
            if (beside < LaneHalfWidth || beside > HallHalfWidth || DCPandariaHOF::IsBot(player)
                || player->IsWithinDist2d(me, 25.0f) || player->IsWithinDist2d(&HallEnds[1 - End()], 25.0f))
                continue;

            Position const from = DCPandariaHOF::PointFrom(*player, -2.0f, angle);
            player->KnockbackFrom(from.GetPositionX(), from.GetPositionY(), 12.0f, 5.0f);
        }
    }

    void BringBots()
    {
        uint8 count = 0;
        for (Player* player : Fighters())
        {
            if (!DCPandariaHOF::IsBot(player) || player->IsCharmed() || player->IsWithinDist2d(me, 40.0f))
                continue;

            // In front of him, never in the wall behind him.
            Position const& end = HallEnds[End()];
            Position const place = DCPandariaHOF::PointFrom(end, frand(3.0f, 10.0f),
                end.GetOrientation() + frand(-0.8f, 0.8f));
            player->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ() + 0.5f,
                place.GetAbsoluteAngle(end));
            if (++count >= 2)
                return;
        }
    }

    void ExecuteStepEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_STRIKE:
                UnseenStrike();
                break;
            case EVENT_STEP_BACK:
                StepBack();
                break;
            case EVENT_PULL_RAID:
                if (me->HasUnitState(UNIT_STATE_CASTING))
                    PullRaid();
                break;
            case EVENT_SEND_STORM:
                SendStorm();
                _stepEvents.ScheduleEvent(EVENT_SEND_STORM, 2s);
                break;
            case EVENT_BLOW:
                BlowBack();
                _stepEvents.ScheduleEvent(EVENT_BLOW, 1s);
                break;
            case EVENT_BRING_BOTS:
                BringBots();
                _stepEvents.ScheduleEvent(EVENT_BRING_BOTS, 1s);
                break;
            case EVENT_BERSERK:
                DoCastSelf(SPELL_BERSERK, true);
                break;
            default:
                break;
        }
    }

    DCPandariaHOF::AimedCast _beam;
    EventMap _stepEvents;
    TayakPhase _phase = PHASE_NORMAL;
    bool _ready = false;
    bool _lessonStarted = false;
    bool _away = false;
    uint32 _lessonTimer = 0;
    uint32 _studentTalkPause = 0;
    std::size_t _lastLane = 0;
    ObjectGuid _strikeTarget;
    Position _slashPlace;
    std::deque<ObjectGuid> _tempests;
};

// 62908 - Tempest Slash: whirls to the place its target stood at and stays around it
struct npc_tayak_tempest : public ScriptedAI
{
    npc_tayak_tempest(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        DCPandariaHOF::MakeProp(me);
        // Its foot reaches 4.4 yards on a body of size one, and it hits within 3.
        me->SetObjectScale(0.75f);
        DCPandariaHOF::ShowOnly(me, SPELL_TEMPEST_SLASH_WHIRLWIND);
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }
    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != POINT_MOTION_TYPE || pointId != PointEnd)
            return;

        me->SetHomePosition(*me);
        me->GetMotionMaster()->MoveRandom(4.0f);
    }

    void UpdateAI(uint32 diff) override
    {
        _thrown.Update(diff);
        _checkTimer += diff;
        if (_checkTimer < 300)
            return;

        _checkTimer = 0;
        for (Player* player : DCPandariaHOF::GetFighters(me->GetMap(), *me, 3.0f))
        {
            bool const bot = DCPandariaHOF::IsBot(player);
            if (!_thrown.Catch(player, bot ? 5000 : 1500))
                continue;

            DCPandariaHOF::StrikeWith(me, player, SPELL_TEMPEST_SLASH_DAMAGE, 1.0f, EFFECT_0, bot ? 15 : 100);
            if (player->IsAlive())
                player->KnockbackFrom(me->GetPositionX(), me->GetPositionY(), 7.5f, 15.0f);
        }
    }

private:
    ThrownPlayers _thrown;
    uint32 _checkTimer = 0;
};

// 63278 - Storm Unleashed: whirls along a lane of the hall and throws back who is in the way
struct npc_tayak_storm : public ScriptedAI
{
    npc_tayak_storm(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        DCPandariaHOF::MakeProp(me);
        // Its foot and its red circle reach 4 yards on a body of size one, and it hits within 3.
        me->SetObjectScale(0.75f);
        DCPandariaHOF::ShowOnly(me, SPELL_STORM_UNLEASHED_WHIRLWIND);
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }
    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == PointEnd)
            me->DespawnOrUnsummon(100ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _thrown.Update(diff);
        _checkTimer += diff;
        if (_checkTimer < 200)
            return;

        _checkTimer = 0;
        for (Player* player : DCPandariaHOF::GetFighters(me->GetMap(), *me, 3.0f))
        {
            if (DCPandariaHOF::IsBot(player) || !_thrown.Catch(player, 3000))
                continue;

            Position const from = DCPandariaHOF::PointFrom(*player, -2.0f, me->GetOrientation());
            player->KnockbackFrom(from.GetPositionX(), from.GetPositionY(), 24.0f, 10.0f);
        }
    }

private:
    ThrownPlayers _thrown;
    uint32 _checkTimer = 0;
};

// 122994 - Unseen Strike: everybody in front of him takes a part
class spell_tayak_unseen_strike : public SpellScript
{
    PrepareSpellScript(spell_tayak_unseen_strike);

    void ShareOut(std::list<WorldObject*>& targets)
    {
        Creature* caster = GetCaster()->ToCreature();
        if (!caster)
            return;

        targets.remove_if([](WorldObject* target)
        {
            return !target->IsPlayer() || target->ToPlayer()->IsCharmed();
        });

        // Bots do not gather around a marked player. Those that are near count as if they had.
        if (Player* marked = ObjectAccessor::GetPlayer(*caster, caster->AI()->GetGUID()))
            for (Player* player : DCPandariaHOF::GetFighters(caster->GetMap(), *marked, 40.0f))
                if ((player == marked || (DCPandariaHOF::IsBot(player) && !player->HasTankSpec()))
                    && !player->IsCharmed() && std::find(targets.begin(), targets.end(), player) == targets.end())
                    targets.push_back(player);

        _shares = targets.size();
    }

    void TakeShare(SpellEffIndex /*effIndex*/)
    {
        if (_shares > 1)
            SetHitDamage(GetHitDamage() / int32(_shares));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tayak_unseen_strike::ShareOut, EFFECT_0,
            TARGET_UNIT_CONE_ENEMY_104);
        OnEffectHitTarget += SpellEffectFn(spell_tayak_unseen_strike::TakeShare, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }

    std::size_t _shares = 0;
};

// 125312 - Blade Tempest: bots stay where they are
class spell_tayak_blade_tempest : public SpellScript
{
    PrepareSpellScript(spell_tayak_blade_tempest);

    void SpareBots(SpellEffIndex /*effIndex*/)
    {
        SetHitDamage(DCPandariaHOF::SpareBot(GetHitUnit(), GetHitDamage(), 3));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_tayak_blade_tempest::SpareBots, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

void AddSC_boss_tayak_dc()
{
    RegisterHOFCreatureAI(boss_tayak);
    RegisterHOFCreatureAI(npc_tayak_tempest);
    RegisterHOFCreatureAI(npc_tayak_storm);
    RegisterSpellScript(spell_tayak_unseen_strike);
    RegisterSpellScript(spell_tayak_blade_tempest);
}
