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

// Hour of Twilight: Thrall, who leads the group from the entrance to Benedictus, the monsters on his way and the small
// helpers of all fights.
// Thrall's ways, words and halts come from MiauCore and Legends-of-Azeroth, the abilities of the monsters from
// ArgusCore (all GPL version 2 or later), written anew here. Differences on purpose: Thrall is no fighter of the core.
// Nobody can attack him, he is never in combat and holds nobody in it; he stands by and helps with his spells. So he
// cannot die, cannot pull and cannot keep a boss from going home.

#include "GameObjectAI.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedGossip.h"
#include "TemporarySummon.h"
#include "hour_of_twilight.h"
#include <algorithm>
#include <array>

namespace HourOfTwilight
{
namespace
{
// Every one of the five Thralls has his own words, so the same number means something else for each of them
enum ThrallTexts : uint8
{
    // 54548, from the entrance to the wall of ice
    SAY_1_GREETING              = 0,
    SAY_1_WHAT_MAGIC            = 1,
    SAY_1_LOOK_OUT              = 2,
    SAY_1_HURRY                 = 3,
    SAY_1_ANOTHER_AMBUSH        = 4,
    SAY_1_CATCH_BREATH          = 5,
    SAY_1_HOW_FOUND             = 6,

    // 55779, Arcurion
    SAY_2_SHOW_YOURSELF         = 0,
    SAY_2_SURROUNDED            = 1,
    SAY_2_ALMOST                = 2,
    SAY_2_DISCOVERED            = 3,
    SAY_2_FOLLOW                = 4,

    // 54972, the canyon and Asira
    SAY_3_BEWARE                = 0,
    SAY_3_NONE_STAND            = 1,
    SAY_3_LET_THEM_COME         = 2,
    SAY_3_DRAKES                = 3,
    SAY_3_UP_THERE              = 4,
    SAY_3_ASSASSIN              = 5,
    SAY_3_NOT_STOPPED           = 6,
    SAY_3_WELL_DONE             = 7,
    SAY_3_FLY_AHEAD             = 8,

    // 54634, the tunnel under the temple
    SAY_4_FOLLOW                = 0,
    SAY_4_AMBUSH                = 1,
    SAY_4_HURRY                 = 2,

    // 54971, Benedictus: 0 and 1 belong to the talk in boss_archbishop_benedictus.cpp
    EMOTE_5_CLEANSE             = 2
};

struct WayPoint
{
    Position pos;
    uint8 say = NO_TEXT;
    float ambush = 0.0f;        // monsters so near come at once when he gets here
};

struct Stage
{
    uint32 entry;
    Position home;
    uint8 startText;
    uint32 patience;            // seconds he waits at the start if people are there and nobody talks to him
    uint32 boss;                // HOT_ENCOUNTER_COUNT: there is none
    uint32 bossPoint;           // he waits for the boss when so many points lie behind him
    std::vector<WayPoint> way;
};

// The wall behind Arcurion is melted from here
constexpr uint32 WALL_STAGE = 2;
constexpr uint32 WALL_POINT = 4;

std::vector<Stage> const& GetStages()
{
    static std::vector<Stage> const stages =
    {
        {
            NPC_THRALL_ENTRANCE, { 4926.79f, 308.82f, 98.72f, 1.57f }, NO_TEXT, 40, HOT_ENCOUNTER_COUNT, 0,
            {
                { { 4930.4f, 283.0f, 97.4f },     SAY_1_WHAT_MAGIC,       25.0f },
                { { 4927.6f, 258.4f, 97.18f },    NO_TEXT,                0.0f  },
                { { 4913.66f, 238.0f, 98.6f },    SAY_1_LOOK_OUT,         22.0f },
                { { 4900.03f, 219.13f, 99.36f },  SAY_1_HURRY,            0.0f  },
                { { 4895.5f, 211.0f, 99.7f },     SAY_1_ANOTHER_AMBUSH,   24.0f },
                { { 4884.59f, 190.41f, 99.47f },  SAY_1_CATCH_BREATH,     0.0f  },
                { { 4872.6f, 172.0f, 98.3f },     SAY_1_HOW_FOUND,        34.0f },
                { { 4864.29f, 159.25f, 97.53f },  NO_TEXT,                0.0f  }
            }
        },
        {
            NPC_THRALL_ARCURION, { 4864.29f, 159.24f, 97.53f, 3.91f }, SAY_2_DISCOVERED, 15, DATA_ARCURION, 3,
            {
                { { 4816.36f, 109.99f, 80.31f },  SAY_2_FOLLOW,           0.0f  },
                { { 4802.72f, 95.36f, 76.12f },   NO_TEXT,                0.0f  },
                { { 4793.36f, 82.8f, 72.43f },    NO_TEXT,                0.0f  },
                { { 4730.32f, 39.59f, 65.74f },   NO_TEXT,                0.0f  },
                { { 4691.53f, 12.23f, 65.78f },   NO_TEXT,                0.0f  },
                { { 4674.44f, 26.74f, 68.33f },   NO_TEXT,                0.0f  },
                { { 4660.06f, 47.1f, 74.4f },     NO_TEXT,                0.0f  },
                { { 4651.69f, 69.71f, 80.2f },    NO_TEXT,                0.0f  },
                { { 4658.71f, 117.57f, 91.66f },  NO_TEXT,                0.0f  },
                { { 4653.26f, 151.58f, 96.78f },  NO_TEXT,                0.0f  },
                { { 4634.25f, 186.87f, 97.89f },  NO_TEXT,                0.0f  },
                { { 4616.71f, 233.64f, 95.8f },   NO_TEXT,                0.0f  },
                { { 4607.48f, 277.75f, 94.86f },  NO_TEXT,                0.0f  },
                { { 4606.71f, 314.65f, 95.84f },  NO_TEXT,                0.0f  },
                { { 4587.56f, 342.48f, 95.38f },  NO_TEXT,                0.0f  },
                { { 4545.98f, 366.89f, 84.89f },  NO_TEXT,                0.0f  },
                { { 4512.38f, 395.82f, 71.54f },  NO_TEXT,                0.0f  },
                { { 4489.38f, 435.99f, 60.08f },  NO_TEXT,                0.0f  },
                { { 4477.94f, 457.11f, 56.44f },  NO_TEXT,                0.0f  },
                { { 4451.23f, 459.79f, 49.92f },  NO_TEXT,                0.0f  },
                { { 4423.06f, 456.05f, 41.15f },  NO_TEXT,                0.0f  },
                { { 4409.15f, 460.99f, 37.06f },  NO_TEXT,                0.0f  }
            }
        },
        {
            NPC_THRALL_ASIRA, { 4409.15f, 460.99f, 37.06f, 5.83f }, NO_TEXT, 25, DATA_ASIRA, 17,
            {
                { { 4400.61f, 438.45f, 26.84f },  SAY_3_BEWARE,           34.0f },
                { { 4384.27f, 419.52f, 12.14f },  NO_TEXT,                0.0f  },
                { { 4366.44f, 406.7f, -0.12f },   NO_TEXT,                0.0f  },
                { { 4343.65f, 400.08f, -7.5f },   NO_TEXT,                0.0f  },
                { { 4325.07f, 400.25f, -8.08f },  SAY_3_NONE_STAND,       42.0f },
                { { 4335.39f, 421.2f, -8.03f },   NO_TEXT,                0.0f  },
                { { 4340.9f, 448.11f, -7.73f },   SAY_3_NOT_STOPPED,      38.0f },
                { { 4339.93f, 466.51f, -7.78f },  NO_TEXT,                0.0f  },
                { { 4320.72f, 482.7f, -8.74f },   SAY_3_LET_THEM_COME,    44.0f },
                { { 4325.45f, 501.59f, -8.8f },   NO_TEXT,                0.0f  },
                { { 4319.51f, 523.3f, -9.1f },    NO_TEXT,                0.0f  },
                { { 4318.23f, 551.48f, -8.1f },   NO_TEXT,                0.0f  },
                { { 4335.21f, 561.38f, -4.54f },  NO_TEXT,                52.0f },
                { { 4315.38f, 556.96f, -8.32f },  SAY_3_DRAKES,           0.0f  },
                { { 4295.5f, 561.2f, -7.77f },    NO_TEXT,                0.0f  },
                { { 4279.81f, 570.16f, -6.64f },  NO_TEXT,                55.0f },
                { { 4271.15f, 571.36f, -6.56f },  NO_TEXT,                0.0f  }
            }
        },
        {
            NPC_THRALL_TUNNEL, { 3943.19f, 288.46f, 13.5f, 2.88f }, SAY_4_FOLLOW, 20, HOT_ENCOUNTER_COUNT, 0,
            {
                { { 3922.48f, 279.31f, 10.13f },  NO_TEXT,                38.0f },
                { { 3895.59f, 278.93f, 2.48f },   SAY_4_AMBUSH,           40.0f },
                { { 3835.43f, 280.2f, -20.9f },   SAY_4_HURRY,            52.0f },
                { { 3764.61f, 289.71f, -63.22f }, NO_TEXT,                52.0f },
                { { 3755.73f, 291.17f, -69.48f }, SAY_4_AMBUSH,           50.0f },
                { { 3645.72f, 285.04f, -119.72f }, NO_TEXT,               0.0f  },
                { { 3615.19f, 280.43f, -120.14f }, NO_TEXT,               0.0f  },
                { { 3564.83f, 274.95f, -115.81f }, NO_TEXT,               0.0f  }
            }
        },
        {
            NPC_THRALL_BENEDICTUS, { 3563.01f, 274.59f, -115.88f, 3.32f }, NO_TEXT, 25, DATA_BENEDICTUS, 0, { }
        }
    };
    return stages;
}

// The last point but two of the tunnel: from here one sees the hall of Benedictus
constexpr uint32 WELCOME_STAGE = 4;
constexpr uint32 WELCOME_POINT = 6;

// Seconds. Only bots: they do not read what he says.
constexpr uint32 PATIENCE_BOTS = 8;

constexpr float CLOSE_RANGE = 35.0f;        // so near they are with him
constexpr float ESCORT_RANGE = 100.0f;      // so near they are still on their way with him
constexpr float RUN_SPEED = 7.0f;

enum ThrallEvents : uint32
{
    EVENT_LAVA_BURST            = 1,
    EVENT_SHOOT_SERVITOR,
    EVENT_FIRE_TOTEM,
    EVENT_HEALING_WAVE
};

bool IsSomebodyFighting(Creature const* center, float range)
{
    return !GetPlayers(center, range, [](Player const* player)
    {
        return player->IsInCombat();
    }).empty();
}

// Somebody near him who fights with one of the players
Creature* FindEnemy(Creature const* thrall, float range)
{
    Creature* nearest = nullptr;
    for (Player* player : GetPlayers(thrall, ESCORT_RANGE))
        for (auto const& [guid, reference] : player->GetCombatManager().GetPvECombatRefs())
        {
            Creature* enemy = reference->GetOther(player)->ToCreature();
            if (enemy && enemy->IsAlive() && thrall->IsWithinDist(enemy, range) && thrall->IsValidAttackTarget(enemy) &&
                (!nearest || thrall->GetExactDist(enemy) < thrall->GetExactDist(nearest)))
                nearest = enemy;
        }
    return nearest;
}
}

ThrallPlace GetThrallPlace(uint32 stage, uint32 point)
{
    std::vector<Stage> const& stages = GetStages();
    if (!stage || stage > stages.size())
        return { };

    Stage const& info = stages[stage - 1];
    if (!point || info.way.empty())
        return { info.entry, info.home };

    std::size_t const last = std::min<std::size_t>(point, info.way.size()) - 1;
    Position pos = info.way[last].pos;
    pos.SetOrientation(last + 1 < info.way.size() ? pos.GetAbsoluteAngle(info.way[last + 1].pos) :
        info.home.GetOrientation());
    return { info.entry, pos };
}

// ---------------------------------------------------------------------------------
// 54548, 55779, 54972, 54634, 54971 - Thrall
// ---------------------------------------------------------------------------------
struct npc_hot_thrall : public NullCreatureAI
{
    explicit npc_hot_thrall(Creature* creature) : NullCreatureAI(creature), _instance(creature->GetInstanceScript())
    {
        std::vector<Stage> const& stages = GetStages();
        for (std::size_t i = 0; i < stages.size(); ++i)
            if (stages[i].entry == creature->GetEntry())
            {
                _stage = uint32(i) + 1;
                _info = &stages[i];
            }
    }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetIsCombatDisallowed(true);
        me->SetFaction(FACTION_THRALL);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        me->setActive(true);
        if (!_info || !_instance)
            return;

        // A second one, from the database: the instance has called the one who counts
        if (_instance->GetData(DATA_THRALL_STAGE) != _stage)
        {
            me->SetPhaseMask(PHASE_HIDDEN, true);
            return;
        }

        _point = std::min<uint32>(_instance->GetData(DATA_THRALL_POINT), uint32(_info->way.size()));
        _mode = _point ? Mode::Holds : Mode::Starts;
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            Tick();
            context.Repeat();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (_mode != Mode::Fights || _bound)
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 const eventId = events.ExecuteEvent())
            HandleEvent(eventId);
    }

    // ----- talk: it only makes him go at once -----
    void sGossipHello(Player* player) override
    {
        // The menu of the database has one line to choose; if there is none, the click is enough. Some of the five have
        // quests: that window stays open.
        if (!player->PlayerTalkClass->GetGossipMenu().Empty())
            return;

        if (player->PlayerTalkClass->GetQuestMenu().Empty())
            CloseGossipMenuFor(player);
        TellToGo();
    }

    void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
    {
        CloseGossipMenuFor(player);
        TellToGo();
    }

    // ----- what the bosses tell him -----
    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_BIND:
                _bound = true;
                me->CastStop();
                me->StopMoving();
                break;
            case ACTION_FREE:
                _bound = false;
                RemoveDifficultyAura(me, SPELL_ICY_TOMB_LOOK);
                RemoveDifficultyAura(me, SPELL_ENGULFING_TWILIGHT);
                break;
            case ACTION_BLOODLUST:
                if (_stage == 2)
                    Talk(SAY_2_ALMOST);
                me->CastSpell(me, SPELL_BLOODLUST, true);
                break;
            case ACTION_WATER_SHELL:
                me->CastStop();
                me->CastSpell(me, SPELL_WATER_SHELL_CAST, false);
                break;
            default:
                break;
        }
    }

    // Benedictus: this player carries the Shear
    void SetGUID(ObjectGuid const& guid, int32 /*id*/ = 0) override
    {
        Player* player = ObjectAccessor::GetPlayer(*me, guid);
        if (!player || _bound)
            return;

        me->CastSpell(player, SPELL_CLEANSE_SPIRIT, true);
        Talk(EMOTE_5_CLEANSE, player);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || _mode != Mode::Walks || id != _point + 1)
            return;

        // Not from within the movement that has just ended
        scheduler.Schedule(1ms, [this, id](TaskContext /*context*/)
        {
            if (_mode == Mode::Walks && id == _point + 1)
                Arrive();
        });
    }

private:
    enum class Mode : uint8
    {
        Idle,           // nothing to do any more
        Starts,         // at the beginning of his way
        Walks,
        Holds,          // at a point: a fight, or somebody lags behind
        Melts,          // the wall behind Arcurion
        AtBoss,
        Fights          // the boss fights, and he helps
    };

    [[nodiscard]] bool HasBoss() const { return _info->boss < HOT_ENCOUNTER_COUNT; }
    [[nodiscard]] bool IsBossDead() const { return HasBoss() && _instance->IsBossDone(_info->boss); }

    [[nodiscard]] uint32 GetPatience(uint32 people) const
    {
        return IsGroupOfBots(me->GetMap()) ? PATIENCE_BOTS : people;
    }

    void TellToGo()
    {
        if (_mode == Mode::Starts || _mode == Mode::AtBoss)
            _toldToGo = true;
    }

    // Once a second
    void Tick()
    {
        if (HasBoss() && _instance->GetBossState(_info->boss) == IN_PROGRESS)
        {
            if (_mode != Mode::Fights)
                BeginFight();
            return;
        }

        if (_mode == Mode::Fights)
            EndFight();

        if (_mode == Mode::Idle || _mode == Mode::Melts)
            return;

        // Nobody lives here: they come back from the entrance, and he is where they have left him
        GroupCheck const escort = CheckGroup(me->GetMap(), *me, ESCORT_RANGE);
        if (!escort.living)
        {
            _waited = 0;
            _fightTime = 0;
            if (_mode != Mode::Walks)
                return;
        }

        if (_mode != Mode::Walks)
            Shoot();

        if (CatchUp())
            return;

        switch (_mode)
        {
            case Mode::Starts:
                WaitForStart(escort);
                break;
            case Mode::Walks:
                if (++_walked > _walkLimit)
                    Arrive();
                break;
            case Mode::Holds:
                Hold(escort);
                break;
            case Mode::AtBoss:
                WaitForBoss(escort);
                break;
            default:
                break;
        }
    }

    void WaitForStart(GroupCheck const& escort)
    {
        GroupCheck const close = CheckGroup(me->GetMap(), *me, CLOSE_RANGE);
        if (_stage == 1 && close.close && !_greeted)
        {
            _greeted = true;
            Talk(SAY_1_GREETING);
        }

        if (!_toldToGo)
        {
            // Those who are far away hold him up no longer than anybody
            if (!escort.living || ++_waited < (close.close ? GetPatience(_info->patience) : LONGEST_WAIT))
                return;
        }

        if (_info->startText != NO_TEXT)
            Talk(_info->startText);
        GoOn();
    }

    void GoOn()
    {
        _toldToGo = false;
        _waited = 0;
        _fightTime = 0;
        if (HasBoss() && _point == _info->bossPoint && !IsBossDead())
        {
            _mode = Mode::AtBoss;
            return;
        }

        if (_point >= _info->way.size())
        {
            EndStage();
            return;
        }

        if (_stage == WALL_STAGE && _point == WALL_POINT && !_instance->GetData(DATA_MELT_WALL))
        {
            MeltWall();
            return;
        }

        if (_stage == WALL_STAGE && _point > WALL_POINT && !me->HasAura(SPELL_GHOST_WOLF))
            me->CastSpell(me, SPELL_GHOST_WOLF, true);

        Position const& goal = _info->way[_point].pos;
        _mode = Mode::Walks;
        _walked = 0;
        _walkLimit = uint32(me->GetExactDist(goal) / RUN_SPEED * 1.5f) + 5;
        me->GetMotionMaster()->MovePoint(_point + 1, goal, FORCED_MOVEMENT_RUN);
    }

    // At the next point, on his own feet or because he has been stuck for too long
    void Arrive()
    {
        WayPoint const& here = _info->way[_point];
        if (me->GetExactDist(here.pos) > 6.0f)
            Jump(here.pos);

        SetPoint(_point + 1);
        _mode = Mode::Holds;
        _waited = 0;
        _fightTime = 0;
        _held = false;
        if (_stage == WELCOME_STAGE && _point == WELCOME_POINT)
            TellBoss(DATA_BENEDICTUS, ACTION_WELCOME);

        if (here.say != NO_TEXT)
            Talk(here.say);

        // Without a halt if nothing holds him here
        Hold(CheckGroup(me->GetMap(), *me, ESCORT_RANGE));
    }

    void Hold(GroupCheck const& escort)
    {
        if (!escort.living)
            return;

        if (IsSomebodyFighting(me, ESCORT_RANGE) && ++_fightTime < LONGEST_FIGHT)
            return;

        uint32 const patience = GetPatience(LONGEST_WAIT);
        WayPoint const& here = _info->way[_point ? _point - 1 : 0];
        GroupCheck const close = CheckGroup(me->GetMap(), *me, CLOSE_RANGE);
        if (here.ambush > 0.0f && _fightTime < LONGEST_FIGHT && close.close && _waited < patience)
        {
            // Those who still hide come by the instance; one more second for them
            bool found = !_held;
            _held = true;
            for (Creature* creature : GetTrash(me, here.ambush))
                found = SetOnNearestPlayer(creature, 80.0f) || found;
            if (found)
            {
                ++_waited;
                return;
            }
        }

        // Everybody who is on the way with him is here, or he has waited long enough
        if (escort.close && close.close >= escort.close)
            GoOn();
        else if (++_waited >= (escort.close ? patience : LONGEST_WAIT))
            GoOn();
    }

    // They have run ahead of him, or fight at the boss already: he comes after them
    bool CatchUp()
    {
        if (_mode == Mode::AtBoss || _mode == Mode::Fights)
            return false;

        Player const* nearest = SelectNearestPlayer(me, MAX_VISIBILITY_DISTANCE);
        if (nearest && me->GetExactDist(nearest) < 50.0f)
            return false;

        uint32 const end = HasBoss() && !IsBossDead() ? _info->bossPoint : uint32(_info->way.size());
        for (uint32 i = end; i > _point; --i)
        {
            Position const& pos = _info->way[i - 1].pos;
            if (!CheckGroup(me->GetMap(), pos, 20.0f).close)
                continue;

            Jump(pos);
            _point = i - 1;
            Arrive();
            return true;
        }
        return false;
    }

    void EndStage()
    {
        _mode = Mode::Idle;
        if (_stage != 3 && _stage < 5)
            _instance->SetData(DATA_THRALL_STAGE, _stage + 1);
    }

    void MeltWall()
    {
        _mode = Mode::Melts;
        Position const wall = { 4711.87f, 33.51f, 67.5f };
        me->SetFacingTo(me->GetAngle(wall.GetPositionX(), wall.GetPositionY()));
        if (Creature* target = CallDummy(me, wall, 8s))
            me->CastSpell(target, SPELL_MOLTEN_FURY, false);
        scheduler.Schedule(5s, [this](TaskContext /*context*/)
        {
            _instance->SetData(DATA_MELT_WALL, 1);
            if (_mode == Mode::Melts)
                GoOn();
        });
    }

    // ----- the bosses -----
    void WaitForBoss(GroupCheck const& escort)
    {
        if (IsBossDead())
        {
            GoOn();
            return;
        }

        // He is there already, in this instance or before it was loaded again
        if (_instance->GetData(DATA_BOSSES_SEEN) & (1 << _info->boss))
            _bossCalled = true;

        if (_bossCalled || !escort.close)
            return;

        // Not into the middle of another fight, unless somebody tells him to
        if (!_toldToGo && IsSomebodyFighting(me, ESCORT_RANGE) && ++_fightTime < LONGEST_FIGHT)
            return;

        GroupCheck const close = CheckGroup(me->GetMap(), *me, CLOSE_RANGE);
        ++_waited;
        if (!_toldToGo && _waited < (close.close >= escort.close ? 4 : GetPatience(LONGEST_WAIT)))
            return;

        // From here on the boss needs nobody: he comes, and after a wipe he stands there
        _bossCalled = true;
        _toldToGo = false;
        TellBoss(_info->boss, ACTION_SHOW);
        if (_stage == 2)
        {
            Talk(SAY_2_SHOW_YOURSELF);
            Later(9s, SAY_2_SURROUNDED);
        }
        else if (_stage == 3)
        {
            Talk(SAY_3_UP_THERE);
            Later(7s, SAY_3_ASSASSIN);
        }
    }

    void TellBoss(uint32 bossId, int32 action) const
    {
        if (Creature* boss = _instance->GetCreature(bossId))
            if (boss->IsAIEnabled)
                boss->AI()->DoAction(action);
    }

    void Later(Milliseconds time, uint8 text)
    {
        scheduler.Schedule(time, [this, text](TaskContext /*context*/)
        {
            Talk(text);
        });
    }

    void BeginFight()
    {
        _mode = Mode::Fights;
        _bossCalled = true;
        _bound = false;
        me->StopMoving();
        me->GetMotionMaster()->Clear();
        SetPoint(_info->bossPoint);
        Position const stand = GetThrallPlace(_stage, _point).pos;
        if (me->GetExactDist(stand) > 20.0f)
            Jump(stand);

        events.Reset();
        events.ScheduleEvent(EVENT_LAVA_BURST, 4s);
        if (_info->boss == DATA_ARCURION)
            events.ScheduleEvent(EVENT_SHOOT_SERVITOR, 6s);
        else
            events.ScheduleEvent(EVENT_HEALING_WAVE, 10s);
        if (_info->boss == DATA_ASIRA)
            events.ScheduleEvent(EVENT_FIRE_TOTEM, 8s);
    }

    void EndFight()
    {
        events.Reset();
        DoAction(ACTION_FREE);
        _mode = Mode::AtBoss;
        _waited = 0;
        if (!IsBossDead())
            return;

        if (_stage == 3)
        {
            // The instance sends him ahead to the temple
            _mode = Mode::Idle;
            Later(2s, SAY_3_WELL_DONE);
            Later(8s, SAY_3_FLY_AHEAD);
        }
        else if (_stage == 5)
            _mode = Mode::Idle;
    }

    void HandleEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_LAVA_BURST:
                if (Creature* boss = _instance->GetCreature(_info->boss))
                    me->CastSpell(boss, SPELL_LAVA_BURST, false);
                events.Repeat(7s, 9s);
                break;
            case EVENT_SHOOT_SERVITOR:
                ShootServitor();
                events.Repeat(5s);
                break;
            case EVENT_FIRE_TOTEM:
                me->CastSpell(me, SPELL_RISING_FIRE_TOTEM, false);
                scheduler.Schedule(1s, [this](TaskContext /*context*/)
                {
                    // Beside those who fight, and not in the middle of the smoke
                    Creature const* boss = _instance->GetCreature(_info->boss);
                    Position const center = boss ? boss->GetPosition() : me->GetPosition();
                    if (_mode == Mode::Fights)
                        me->SummonCreature(NPC_RISING_FIRE_TOTEM, GetGroundPoint(me, center,
                            me->GetAngle(center.GetPositionX(), center.GetPositionY()) + float(M_PI), 10.0f),
                            TEMPSUMMON_TIMED_DESPAWN, 40 * IN_MILLISECONDS);
                });
                events.Repeat(45s);
                break;
            case EVENT_HEALING_WAVE:
                HealSomebody();
                events.Repeat(8s);
                break;
            default:
                break;
        }
    }

    // Arcurion's servitors on the ledges are his business: every one he hits is gone
    void ShootServitor()
    {
        std::list<Creature*> servitors;
        me->GetCreatureListWithEntryInGrid(servitors, NPC_FROZEN_SERVITOR_LEDGE, ESCORT_RANGE);
        for (Creature* servitor : servitors)
        {
            if (!servitor->IsAlive())
                continue;

            me->SetFacingToObject(servitor);
            me->CastSpell(servitor, SPELL_LAVA_BURST, false);
            scheduler.Schedule(3500ms, [this, guid = servitor->GetGUID()](TaskContext /*context*/)
            {
                // Not if he has been frozen before the end of his cast
                Creature* target = ObjectAccessor::GetCreature(*me, guid);
                if (target && target->IsAlive() && !_bound)
                    target->KillSelf();
            });
            return;
        }
    }

    void HealSomebody()
    {
        Player* weakest = nullptr;
        for (Player* player : GetPlayers(me, 80.0f))
            if (player->GetHealthPct() < 65.0f && (!weakest || player->GetHealthPct() < weakest->GetHealthPct()))
                weakest = player;

        if (weakest)
            me->CastSpell(weakest, SPELL_HEALING_WAVE, false);
    }

    // He helps against the monsters on the way
    void Shoot()
    {
        if (++_sinceShot < 4 || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        Creature* enemy = FindEnemy(me, 50.0f);
        if (!enemy)
            return;

        _sinceShot = 0;
        me->RemoveAurasDueToSpell(SPELL_GHOST_WOLF);
        me->SetFacingToObject(enemy);
        me->CastSpell(enemy, SPELL_LAVA_BURST, false);
    }

    void Jump(Position const& target)
    {
        me->GetMotionMaster()->Clear();
        me->NearTeleportTo(target.GetPositionX(), target.GetPositionY(), target.GetPositionZ(), me->GetOrientation());
    }

    void SetPoint(uint32 point)
    {
        _point = point;
        _instance->SetData(DATA_THRALL_POINT, point);
    }

    InstanceScript* const _instance;
    Stage const* _info = nullptr;
    uint32 _stage = 0;
    uint32 _point = 0;              // so many points of the way lie behind him
    Mode _mode = Mode::Idle;
    uint32 _waited = 0;
    uint32 _fightTime = 0;
    uint32 _walked = 0;
    uint32 _walkLimit = 0;
    uint32 _sinceShot = 0;
    bool _greeted = false;
    bool _toldToGo = false;
    bool _held = false;             // he has looked for an ambush here
    bool _bossCalled = false;
    bool _bound = false;
};

// ---------------------------------------------------------------------------------
// 55549 - Life Warden: carries the group from the canyon to the temple, without a ride on a vehicle
// ---------------------------------------------------------------------------------
struct npc_hot_life_warden : public NullCreatureAI
{
    explicit npc_hot_life_warden(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetIsCombatDisallowed(true);
        me->SetFaction(FACTION_FRIENDLY);
        me->ReplaceAllUnitFlags(UNIT_FLAG_NON_ATTACKABLE);
        me->ReplaceAllNpcFlags(UNIT_NPC_FLAG_GOSSIP);
    }

    void sGossipHello(Player* player) override
    {
        CloseGossipMenuFor(player);
        CarryForward(player);
    }
};

// 210026 - the device in time at the entrance
struct go_hot_time_transit_device : public GameObjectAI
{
    explicit go_hot_time_transit_device(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        if (!reportUse)
            CarryForward(player);
        return true;
    }
};

// ---------------------------------------------------------------------------------
// Small helpers
// ---------------------------------------------------------------------------------
// All that only shows something: orbs, waves, burning ground, the haze, the tentacles, the invisible helper
struct npc_hot_helper : public HotHazardAI
{
    explicit npc_hot_helper(Creature* creature) : HotHazardAI(creature) { }
};

// 55474 - Rising Fire Totem: it makes the group stronger from time to time
struct npc_hot_rising_fire_totem : public HotHazardAI
{
    explicit npc_hot_rising_fire_totem(Creature* creature) : HotHazardAI(creature) { }

    void InitializeAI() override
    {
        me->SetFaction(FACTION_THRALL);
        me->SetControlled(true, UNIT_STATE_ROOT);
        me->CastSpell(me, SPELL_RISING_FIRE, true);
    }
};

// ---------------------------------------------------------------------------------
// The monsters on the way
// ---------------------------------------------------------------------------------
enum class Aim : uint8
{
    Victim,
    Behind,         // the victim, if it looks away
    TooClose,       // on himself, if the victim stands beside him
    Anybody,
    Self
};

struct Ability
{
    uint32 entry;
    uint32 spell;
    Aim aim;
    Milliseconds firstMin;
    Milliseconds firstMax;
    Milliseconds nextMin;
    Milliseconds nextMax;
};

// Times of ArgusCore; those that could hold one player for too long are longer here
constexpr std::array<Ability, 20> abilities =
{{
    { NPC_FROZEN_SERVITOR,          SPELL_SERVITOR_BOULDER,     Aim::Anybody,   3s,  7s,  5s,  9s  },
    { NPC_CRYSTALLINE_ELEMENTAL,    SPELL_IMPALE,               Aim::Anybody,   3s,  7s,  6s,  9s  },
    { NPC_TWILIGHT_ASSASSIN,        SPELL_GARROTE,              Aim::Behind,    1s,  2s,  18s, 22s },
    { NPC_TWILIGHT_ASSASSIN,        SPELL_BACKSTAB,             Aim::Behind,    2s,  4s,  4s,  6s  },
    { NPC_TWILIGHT_ASSASSIN,        SPELL_EVISCERATE,           Aim::Victim,    6s,  9s,  20s, 25s },
    { NPC_TWILIGHT_BRUISER,         SPELL_CLEAVE,               Aim::Victim,    3s,  4s,  5s,  7s  },
    { NPC_TWILIGHT_BRUISER,         SPELL_STAGGERING_BLOW,      Aim::Victim,    4s,  6s,  12s, 15s },
    { NPC_TWILIGHT_BRUISER,         SPELL_MORTAL_STRIKE,        Aim::Victim,    7s,  8s,  10s, 12s },
    { NPC_TWILIGHT_RANGER,          SPELL_SHOOT,                Aim::Anybody,   1s,  2s,  2s,  3s  },
    { NPC_TWILIGHT_RANGER,          SPELL_ICE_ARROW,            Aim::Anybody,   3s,  7s,  8s,  11s },
    { NPC_TWILIGHT_RANGER,          SPELL_DISENGAGE,            Aim::TooClose,  2s,  4s,  15s, 18s },
    { NPC_TWILIGHT_THUG,            SPELL_BASH,                 Aim::Victim,    3s,  7s,  10s, 14s },
    { NPC_TWILIGHT_THUG,            SPELL_BEATDOWN,             Aim::Self,      8s,  10s, 15s, 18s },
    { NPC_TWILIGHT_SHADOW_WALKER,   SPELL_MIND_FLAY,            Aim::Anybody,   2s,  5s,  8s,  11s },
    { NPC_TWILIGHT_SHADOW_WALKER,   SPELL_HUNGERING_SHADOWS,    Aim::Self,      8s,  10s, 12s, 15s },
    { NPC_FACELESS_BRUTE,           SPELL_TENTACLE_SMASH,       Aim::Victim,    3s,  5s,  9s,  12s },
    { NPC_FACELESS_BRUTE,           SPELL_SQUEEZE_LIFELESS,     Aim::Anybody,   9s,  11s, 18s, 22s },
    { NPC_FACELESS_SHADOW_WEAVER,   SPELL_SEEKING_SHADOWS,      Aim::Anybody,   3s,  5s,  9s,  12s },
    { NPC_FACELESS_SHADOW_WEAVER,   SPELL_SHADOW_VOLLEY,        Aim::Self,      7s,  10s, 8s,  11s },
    { NPC_FACELESS_BORER,           SPELL_SHADOW_BORE,          Aim::Anybody,   2s,  5s,  12s, 15s }
}};

struct npc_hot_trash : public ScriptedAI
{
    explicit npc_hot_trash(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
        if (me->GetEntry() == NPC_TWILIGHT_ASSASSIN)
            DoCastSelf(SPELL_STEALTH, true);
    }

    [[nodiscard]] bool CanAIAttack(Unit const* target) const override
    {
        return !target->IsCreature() || target->GetFaction() != FACTION_THRALL;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->RemoveAurasDueToSpell(SPELL_STEALTH);
        for (std::size_t i = 0; i < abilities.size(); ++i)
            if (abilities[i].entry == me->GetEntry())
                events.ScheduleEvent(uint32(i) + 1, abilities[i].firstMin, abilities[i].firstMax);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            Ability const& ability = abilities[eventId - 1];
            if (Use(ability))
                events.ScheduleEvent(eventId, ability.nextMin, ability.nextMax);
            else
                events.ScheduleEvent(eventId, 1500ms);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    bool Use(Ability const& ability)
    {
        Unit* target = me->GetVictim();
        switch (ability.aim)
        {
            case Aim::Self:
                target = me;
                break;
            case Aim::Behind:
                if (!target || !me->IsWithinMeleeRange(target) || target->HasInArc(float(M_PI), me))
                    return false;
                break;
            case Aim::TooClose:
                if (!target || !me->IsWithinMeleeRange(target))
                    return false;
                target = me;
                break;
            case Aim::Anybody:
                if (Unit* other = SelectTarget(SelectTargetMethod::Random, 0, 45.0f, true))
                    target = other;
                break;
            case Aim::Victim:
                if (!target || !me->IsWithinMeleeRange(target))
                    return false;
                break;
        }
        return target && DoCast(target, ability.spell) == SPELL_CAST_OK;
    }
};
}

void AddSC_hour_of_twilight_ways()
{
    using namespace HourOfTwilight;
    RegisterHourOfTwilightCreatureAI(npc_hot_thrall);
    RegisterHourOfTwilightCreatureAI(npc_hot_life_warden);
    RegisterHourOfTwilightGameObjectAI(go_hot_time_transit_device);
    RegisterHourOfTwilightCreatureAI(npc_hot_helper);
    RegisterHourOfTwilightCreatureAI(npc_hot_rising_fire_totem);
    RegisterHourOfTwilightCreatureAI(npc_hot_trash);
}
