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

// Nalorakk, the bear: he sends four groups of guards down his stairs and then fights in two shapes.
// The four groups follow our stock script and TrinityCore (GPL version 2 or later); shapes and times are those of 4.1.

#include "CreatureScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "zulaman_cata.h"

namespace ZulAmanCata::Nalorakk
{
enum Texts
{
    SAY_WAVE_1          = 0,    // 0 to 3, one for each group
    SAY_AGGRO           = 4,
    SAY_SLAY            = 5,
    SAY_SURGE           = 6,
    EMOTE_SURGE         = 7,
    EMOTE_BEAR          = 8,
    SAY_TO_BEAR         = 9,
    SAY_TO_TROLL        = 10,
    SAY_DEATH           = 11
};

enum Events
{
    EVENT_BRUTAL_STRIKE = 1,
    EVENT_SURGE,
    EVENT_LACERATING_SLASH,
    EVENT_REND_FLESH,
    EVENT_DEAFENING_ROAR,
    EVENT_TO_BEAR,
    EVENT_TO_TROLL,
    EVENT_BERSERK
};

enum WaveState
{
    WAVE_WAITING,       // his guards stand around him, nobody has come near yet
    WAVE_FIGHTING,
    WAVE_WALKING,       // he goes up to the next place
    WAVE_ALL_DONE
};

constexpr uint32 WAVE_COUNT = 4;
constexpr float GUARD_SEARCH_RANGE = 100.0f;

// How near somebody has to come before he sends the guards, and how far around him their places are
struct WaveInfo
{
    float trigger;
    float guards;
    std::vector<uint32> entries;
};

WaveInfo const waves[WAVE_COUNT] =
{
    { 50.0f, 12.0f, { NPC_ZA_AXE_THROWER, NPC_ZA_TRIBESMAN }                        },
    { 40.0f, 12.0f, { NPC_ZA_AXE_THROWER, NPC_ZA_TRIBESMAN, NPC_ZA_MEDICINE_MAN }   },
    { 40.0f, 12.0f, { NPC_ZA_WARBRINGER }                                           },
    { 60.0f, 25.0f, { NPC_ZA_WARBRINGER, NPC_ZA_MEDICINE_MAN }                      }
};

// The way he goes after each group; the last point is the place where he waits
std::vector<Position> const ways[WAVE_COUNT] =
{
    { { -52.642f, 1419.36f, 27.31f, 6.25f } },
    { { -69.908f, 1419.72f, 27.31f }, { -79.929f, 1395.96f, 27.31f }, { -80.072f, 1374.56f, 40.87f, 1.54f } },
    { { -80.072f, 1314.4f, 40.87f }, { -80.072f, 1295.78f, 48.6f, 1.54f } },
    { }
};

struct boss_nalorakk_za826 : public ZaBossAI
{
    boss_nalorakk_za826(Creature* creature) : ZaBossAI(creature, DATA_ZA_NALORAKK, SAY_SLAY, SAY_DEATH) { }

    void InitializeAI() override
    {
        _wave = instance->GetData(DATA_ZA_WAVE);
        _state = _wave >= WAVE_COUNT ? WAVE_ALL_DONE : WAVE_WAITING;
        _placed = false;
        ZaBossAI::InitializeAI();
    }

    void Reset() override
    {
        ZaBossAI::Reset();
        me->RemoveAurasDueToSpell(SPELL_ZA_BEAR_SHAPE);
        SetPeaceful(_state != WAVE_ALL_DONE);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_BERSERK, 10min);
        StartTrollForm();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BRUTAL_STRIKE:
                DoCastVictim(SPELL_ZA_BRUTAL_STRIKE);
                events.Repeat(10s, 12s);
                break;
            case EVENT_SURGE:
                CastSurge();
                events.Repeat(8s);
                break;
            case EVENT_LACERATING_SLASH:
                DoCastVictim(SPELL_ZA_LACERATING_SLASH);
                events.Repeat(12s, 15s);
                break;
            case EVENT_REND_FLESH:
                DoCastVictim(SPELL_ZA_REND_FLESH);
                events.Repeat(8s, 10s);
                break;
            case EVENT_DEAFENING_ROAR:
                DoCastSelf(SPELL_ZA_DEAFENING_ROAR);
                events.Repeat(10s, 13s);
                break;
            case EVENT_TO_BEAR:
                StartBearForm();
                break;
            case EVENT_TO_TROLL:
                Talk(SAY_TO_TROLL);
                me->RemoveAurasDueToSpell(SPELL_ZA_BEAR_SHAPE);
                StartTrollForm();
                break;
            case EVENT_BERSERK:
                DoCastSelf(SPELL_ZA_BERSERK, true);
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || _state != WAVE_WALKING || id != _step)
            return;

        ++_step;
        _waveScheduler.Schedule(1ms, [this](TaskContext /*context*/)
        {
            WalkOn();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_placed)
        {
            _placed = true;
            PutAtPlace();
        }

        if (_state != WAVE_ALL_DONE)
        {
            _waveScheduler.Update(diff);
            return;
        }

        ZaBossAI::UpdateAI(diff);
    }

private:
    // ----- the four groups -----
    void SetPeaceful(bool peaceful)
    {
        me->SetImmuneToAll(peaceful);
        me->SetReactState(peaceful ? REACT_PASSIVE : REACT_AGGRESSIVE);
    }

    // After a reload of the instance he stands where the beaten groups had left him
    void PutAtPlace()
    {
        for (uint32 i = 0; i < _wave && i < WAVE_COUNT; ++i)
            if (!ways[i].empty())
                _place = ways[i].back();

        if (_wave && _place.IsPositionValid())
        {
            me->SetHomePosition(_place);
            me->NearTeleportTo(_place.GetPositionX(), _place.GetPositionY(), _place.GetPositionZ(),
                _place.GetOrientation());
        }

        if (_state != WAVE_ALL_DONE)
            ScheduleWatch();
    }

    void ScheduleWatch()
    {
        _waveScheduler.CancelAll();
        _waveScheduler.Schedule(1s, [this](TaskContext context)
        {
            switch (_state)
            {
                case WAVE_WAITING:
                    LookForPlayers();
                    break;
                case WAVE_FIGHTING:
                    CheckGuards();
                    break;
                default:
                    break;
            }

            if (_state == WAVE_WAITING || _state == WAVE_FIGHTING)
                context.Repeat();
        });
    }

    void LookForPlayers()
    {
        Player* nearest = nullptr;
        me->GetMap()->DoForAllPlayers([&](Player* player)
        {
            if (player->IsAlive() && !player->IsGameMaster() && me->IsWithinDistInMap(player, waves[_wave].trigger)
                && (!nearest || me->GetExactDist(player) < me->GetExactDist(nearest)))
                nearest = player;
        });
        if (!nearest)
            return;

        // The words come once for each group, also when the players have to try it again
        if (_lastTalk != int32(_wave))
        {
            _lastTalk = int32(_wave);
            Talk(SAY_WAVE_1 + _wave);
        }

        // Players who run ahead of him may have pulled them away already, so what counts is where they belong
        std::list<Creature*> guards;
        me->GetCreatureListWithEntryInGrid(guards, waves[_wave].entries, GUARD_SEARCH_RANGE);
        _guardGUIDs.clear();
        for (Creature* guard : guards)
        {
            if (!guard->IsAlive() || me->GetExactDist(guard->GetHomePosition()) > waves[_wave].guards)
                continue;

            _guardGUIDs.insert(guard->GetGUID());
            if (!guard->IsInCombat())
                guard->AI()->AttackStart(nearest);
        }

        _state = WAVE_FIGHTING;
        _quietChecks = 0;
    }

    void CheckGuards()
    {
        bool alive = false;
        bool fighting = false;
        for (ObjectGuid const& guid : _guardGUIDs)
        {
            Creature* guard = ObjectAccessor::GetCreature(*me, guid);
            if (!guard || !guard->IsAlive())
                continue;

            alive = true;
            fighting = fighting || guard->IsInCombat() || guard->IsInEvadeMode();
        }

        if (!alive)
        {
            GuardsBeaten();
            return;
        }

        // They came back without a victory: the next player who comes near starts it again
        _quietChecks = fighting ? 0 : _quietChecks + 1;
        if (_quietChecks >= 5)
            _state = WAVE_WAITING;
    }

    void GuardsBeaten()
    {
        uint32 const beaten = _wave++;
        instance->SetData(DATA_ZA_WAVE, _wave);
        _guardGUIDs.clear();
        if (_wave >= WAVE_COUNT)
        {
            _state = WAVE_ALL_DONE;
            me->SetHomePosition(me->GetPosition());
            SetPeaceful(false);
            return;
        }

        _state = WAVE_WALKING;
        _way = beaten;
        _step = 0;
        _place = ways[beaten].back();
        me->SetHomePosition(_place);
        me->SetWalk(false);
        _waveScheduler.CancelAll();

        // If something stops him on the stairs, he is put there
        _waveScheduler.Schedule(25s, [this](TaskContext /*context*/)
        {
            if (_state != WAVE_WALKING)
                return;

            me->NearTeleportTo(_place.GetPositionX(), _place.GetPositionY(), _place.GetPositionZ(),
                _place.GetOrientation());
            Arrive();
        });
        WalkOn();
    }

    void WalkOn()
    {
        if (_step >= ways[_way].size())
        {
            Arrive();
            return;
        }

        me->GetMotionMaster()->MovePoint(_step, ways[_way][_step], FORCED_MOVEMENT_RUN);
    }

    void Arrive()
    {
        _state = WAVE_WAITING;
        me->SetFacingTo(_place.GetOrientation());
        ScheduleWatch();
    }

    // ----- fight -----
    void StartTrollForm()
    {
        events.CancelEvent(EVENT_LACERATING_SLASH);
        events.CancelEvent(EVENT_REND_FLESH);
        events.CancelEvent(EVENT_DEAFENING_ROAR);
        events.ScheduleEvent(EVENT_BRUTAL_STRIKE, 5s);
        events.ScheduleEvent(EVENT_SURGE, 8s);
        events.ScheduleEvent(EVENT_TO_BEAR, 30s);
    }

    void StartBearForm()
    {
        Talk(SAY_TO_BEAR);
        Talk(EMOTE_BEAR);
        DoCastSelf(SPELL_ZA_BEAR_SHAPE, true);
        events.CancelEvent(EVENT_BRUTAL_STRIKE);
        events.CancelEvent(EVENT_SURGE);
        events.ScheduleEvent(EVENT_LACERATING_SLASH, 3s);
        events.ScheduleEvent(EVENT_REND_FLESH, 6s);
        events.ScheduleEvent(EVENT_DEAFENING_ROAR, 9s, 11s);
        events.ScheduleEvent(EVENT_TO_TROLL, 30s);
    }

    void CastSurge()
    {
        Unit* target = SelectSurgeTarget();
        if (!target)
            return;

        Talk(SAY_SURGE);
        Talk(EMOTE_SURGE, target);
        DoCast(target, SPELL_ZA_SURGE, true);
    }

    TaskScheduler _waveScheduler;
    GuidSet _guardGUIDs;
    Position _place;
    WaveState _state = WAVE_WAITING;
    uint32 _wave = 0;       // how many groups are beaten
    uint32 _way = 0;
    uint32 _step = 0;
    uint32 _quietChecks = 0;
    int32 _lastTalk = -1;
    bool _placed = false;
};
}

void AddSC_boss_nalorakk_za826()
{
    using namespace ZulAmanCata;
    using namespace ZulAmanCata::Nalorakk;

    RegisterZulAmanCataCreatureAI(boss_nalorakk_za826);
}
