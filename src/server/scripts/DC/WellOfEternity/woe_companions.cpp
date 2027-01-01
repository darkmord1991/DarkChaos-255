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

// Well of Eternity: Illidan Stormrage, who leads the group through the courtyard and later to Mannoroth, and Tyrande,
// Malfurion and Nozdormu.
// Illidan's ways, words and halts come from ArgusCore and Legends-of-Azeroth (GPL version 2 or later), written anew
// here. Differences on purpose: none of them is a fighter of the core. Nobody can attack them, they are never in combat
// and hold nobody in it; they stand by and help with their spells. So they cannot die, cannot pull and cannot keep a
// boss from going home. The Shadow Walk is a picture and makes the guards short-sighted; it is no stealth, nobody loses
// it and nobody has to stay in it.

#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedGossip.h"
#include "TemporarySummon.h"
#include "well_of_eternity.h"
#include <algorithm>

namespace WellOfEternity
{
namespace
{
// 55500, in the courtyard
enum IllidanTexts : uint8
{
    SAY_NOTHING_WILL_STOP       = 1,
    SAY_ANOTHER_DEMON           = 2,
    SAY_HUNTER_BECAME_PREY      = 3,
    SAY_CONTINUE_ALONE          = 4,
    SAY_YOUR_MAGIC_IS_PATHETIC  = 5,
    SAY_WE_HIDE                 = 6,
    SAY_WE_ARE_LEAVING          = 7,
    SAY_HOLD_THEM_BACK          = 11,
    SAY_MAGIC_IS_FADING         = 12,
    SAY_SO_MANY_DEMONS          = 14,
    SAY_THEY_WILL_GET           = 15,
    SAY_GUARDIAN_DEMON          = 16,
    SAY_THEY_COME_ENDLESSLY     = 17,
    SAY_STENCH                  = 18,
    SAY_CUT_THIS_ONE_DOWN       = 19,
    SAY_FINAL_PORTAL            = 20,
    SAY_SHOULD_BE_LEAVING       = 21,
    SAY_NO_LONGER_POURING       = 22,
    SAY_TOO_EASY                = 23,
    SAY_OVER_HERE               = 24,
    SAY_KEPT_WAITING            = 26,   // three of them, one after the other
    SAY_STAND_UNAWARE           = 30,
    SAY_STRENGTH_RETURNS        = 31,
    SAY_DESTROY_CRYSTAL         = 32    // three of them, one for each crystal
};

// 55532, at the Well
enum IllidanWellTexts : uint8
{
    SAY_THE_ARTIFACT            = 0,
    SAY_TIMELY_ARRIVAL          = 1,
    SAY_TWISTED_BY_SPELLS       = 2,
    SAY_IF_YOU_HAVE_A_WAY       = 3,
    SAY_CLOSE_THE_PORTAL        = 4,
    SAY_WE_SHALL_BREAK_IT       = 5,
    SAY_LET_THEM_COME           = 6,
    SAY_SO_MANY_OF_THEM         = 7,
    SAY_WEAK_CREATURES          = 8,
    SAY_THIS_WILL_BE_FUN        = 9,
    SAY_I_HAVE_AN_IDEA          = 10,
    SAY_WHAT_OUR_PEOPLE         = 11,
    SAY_RAW_POWER               = 12,
    SAY_HANDLE_VAROTHEN         = 14,
    SAY_NOT_SOLE_WIELDER        = 16,
    SAY_SAVIOR                  = 17,
    SAY_DEMONIC                 = 18
};

// 55524
enum TyrandeTexts : uint8
{
    SAY_MALFURION               = 0,
    SAY_I_THANK_YOU             = 2,
    SAY_HE_KNOWS                = 3,
    SAY_MOTHER_MOON             = 4,
    SAY_WHAT_IS_IN_THAT_VIAL    = 5,
    SAY_CANNOT_STRIKE_THEM      = 6,
    SAY_HOLD_THEM               = 9,
    SAY_OUT_OF_ARROWS           = 10,
    SAY_YOU_MUST_NOT            = 11,
    SAY_NO_ILLIDAN              = 12,
    SAY_HE_HAS_DONE_IT          = 13
};

// 55570
enum MalfurionTexts : uint8
{
    SAY_HUSH                    = 0,
    SAY_OUT_OF_CONTROL          = 1,
    SAY_CAUGHT_UP               = 2,
    SAY_THIS_WAY                = 3,
    SAY_MAINTAINED              = 4,
    SAY_CANNOT_ALONE            = 5
};

// 55624
enum NozdormuTexts : uint8
{
    SAY_SOUL_IS_SAFE            = 0,
    SAY_INTRO                   = 1     // four of them
};

// What has to be done at a point before he goes on
enum class Gate : uint8
{
    None,
    HoldThemBack,       // he raises a wall of shadow
    Crystal,
    SecondDemon,
    Idea,               // he fills his vial at the Well
    Doombringer,
    Boss
};

struct WayPoint
{
    Position pos;
    uint8 say = NO_TEXT;
    float ambush = 0.0f;        // monsters so near come at once when he gets here
    Gate gate = Gate::None;
    uint32 crystal = 0;
};

// The courtyard: to the three crystals, back to Peroth'arn, and on to the palace
std::vector<WayPoint> const& GetIllidanWay()
{
    static std::vector<WayPoint> const way =
    {
        { { 3209.33f, -4895.08f, 194.34f },     SAY_SO_MANY_DEMONS },
        { { 3216.41f, -4895.89f, 194.18f },     NO_TEXT },
        { { 3244.28f, -4899.36f, 180.98f },     SAY_THEY_WILL_GET },
        { { 3282.42f, -4899.89f, 181.07f },     SAY_GUARDIAN_DEMON },
        { { 3293.63f, -4901.82f, 181.07f },     NO_TEXT,                0.0f, Gate::HoldThemBack },
        { { 3295.33f, -4982.47f, 181.07f },     NO_TEXT,                0.0f, Gate::Crystal, 0 },
        { { 3321.19f, -4996.78f, 181.07f },     NO_TEXT },
        { { 3363.5f, -4993.62f, 181.07f },      SAY_THEY_COME_ENDLESSLY },
        { { 3399.23f, -4978.25f, 181.07f },     NO_TEXT },
        { { 3410.58f, -4930.65f, 181.07f },     NO_TEXT },
        { { 3442.37f, -4887.15f, 181.07f },     NO_TEXT,                0.0f, Gate::Crystal, 1 },
        { { 3411.3f, -4864.23f, 181.07f },      SAY_STENCH },
        { { 3381.83f, -4831.82f, 181.07f },     NO_TEXT },
        { { 3395.11f, -4791.74f, 194.18f },     NO_TEXT },
        { { 3420.58f, -4768.12f, 194.14f },     NO_TEXT },
        { { 3434.49f, -4774.03f, 189.73f },     SAY_CUT_THIS_ONE_DOWN },
        { { 3447.59f, -4795.88f, 189.73f },     NO_TEXT,                0.0f, Gate::SecondDemon },
        { { 3456.04f, -4813.35f, 189.73f },     SAY_FINAL_PORTAL },
        { { 3471.12f, -4839.83f, 194.21f },     NO_TEXT,                0.0f, Gate::Crystal, 2 },
        { { 3447.59f, -4795.88f, 189.73f },     SAY_SHOULD_BE_LEAVING },
        { { 3420.58f, -4768.12f, 194.14f },     NO_TEXT },
        { { 3395.11f, -4791.74f, 194.18f },     SAY_NO_LONGER_POURING },
        { { 3365.8f, -4851.31f, 181.07f },      SAY_TOO_EASY },
        { { 3333.44f, -4886.74f, 181.07f },     SAY_STAND_UNAWARE,      0.0f, Gate::Boss },
        { { 3376.2f, -4953.67f, 181.07f },      SAY_CONTINUE_ALONE },
        { { 3390.24f, -4977.1f, 196.78f },      NO_TEXT },
        { { 3425.1f, -5036.94f, 196.78f },      NO_TEXT },
        { { 3446.79f, -5084.66f, 213.59f },     NO_TEXT }
    };
    return way;
}

Position const illidanStart     = { 3194.18f, -4893.46f, 194.35f, 4.9f };

// From the last point he jumps down from the balcony and is gone
Position const illidanLeap      = { 3425.48f, -5101.57f, 181.07f };

// The Well
std::vector<WayPoint> const& GetWellWay()
{
    static std::vector<WayPoint> const way =
    {
        { { 3159.83f, -5572.99f, 18.29f },      SAY_LET_THEM_COME,      35.0f },
        { { 3168.38f, -5582.0f, 18.06f },       NO_TEXT },
        { { 3177.7f, -5598.21f, 17.12f },       SAY_SO_MANY_OF_THEM,    35.0f },
        { { 3184.54f, -5616.82f, 17.97f },      NO_TEXT },
        { { 3192.84f, -5638.35f, 18.09f },      SAY_WEAK_CREATURES,     35.0f },
        { { 3205.32f, -5666.37f, 18.08f },      SAY_THIS_WILL_BE_FUN,   35.0f, Gate::Idea },
        { { 3219.28f, -5683.89f, 18.11f },      NO_TEXT,                0.0f, Gate::Doombringer },
        { { 3259.73f, -5703.2f, 17.23f },       NO_TEXT },
        { { 3281.67f, -5706.66f, 16.42f },      NO_TEXT,                0.0f, Gate::Boss }
    };
    return way;
}

Position const wellStart        = { 3125.57f, -5551.72f, 18.12f, 0.105f };

// Their places while Mannoroth fights, and after it
Position const illidanStand     = { 3339.29f, -5730.86f, 15.23f, 5.9f };
Position const tyrandeStand     = { 3310.19f, -5691.71f, 14.78f, 1.78f };
Position const malfurionComes   = { 3333.0f, -5722.0f, 15.1f, 5.2f };
Position const nozdormuComes    = { 3352.0f, -5714.0f, 14.4f, 3.9f };

// Seconds. Only bots: they do not read what he says.
constexpr uint32 PATIENCE_BOTS = 8;
constexpr uint32 PATIENCE_BOTS_FAR = 20;        // ... and are somewhere else
constexpr uint32 PATIENCE_COURTYARD = 20;       // at the start, if nobody talks to him
constexpr uint32 PATIENCE_WELL = 36;
constexpr uint32 PATIENCE_CRYSTAL = 15;         // then he breaks it himself
constexpr uint32 PATIENCE_CRYSTAL_BOTS = 3;
constexpr uint32 IDLE_TALK = 45;
constexpr uint32 SHOT_EVERY = 4;
constexpr uint32 CLOAK_EVERY = 2;

constexpr float CLOSE_RANGE = 35.0f;            // so near they are with him
constexpr float ESCORT_RANGE = 100.0f;          // so near they are still on their way with him
constexpr float GUARD_RANGE = 32.0f;            // the guards of a crystal
constexpr float DEMON_RANGE = 50.0f;
constexpr float SHOT_RANGE = 50.0f;
constexpr float FIGHT_SHOT_RANGE = 90.0f;
constexpr float CLOAK_RANGE = 40.0f;
constexpr float RUN_SPEED = 7.0f;

// Monsters run at people who are so near, at bots wherever they are: those do not always find the way to them
constexpr float SET_ON_PEOPLE = 80.0f;
constexpr float SET_ON_BOTS = 250.0f;

bool IsSomebodyFighting(Creature const* center, float range)
{
    return !GetPlayers(center, range, [](Player const* player)
    {
        return player->IsInCombat();
    }).empty();
}

// Somebody near him who fights with one of the players
Creature* FindEnemy(Creature const* friendly, float range)
{
    Creature* nearest = nullptr;
    for (Player* player : GetPlayers(friendly, ESCORT_RANGE))
        for (auto const& [guid, reference] : player->GetCombatManager().GetPvECombatRefs())
        {
            Creature* enemy = reference->GetOther(player)->ToCreature();
            if (enemy && enemy->IsAlive() && friendly->IsWithinDist(enemy, range) &&
                friendly->IsValidAttackTarget(enemy) &&
                (!nearest || friendly->GetExactDist(enemy) < friendly->GetExactDist(nearest)))
                nearest = enemy;
        }
    return nearest;
}

void MakeCompanion(Creature* creature)
{
    creature->SetReactState(REACT_PASSIVE);
    creature->SetIsCombatDisallowed(true);
    creature->SetFaction(FACTION_COMPANION);
    creature->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    creature->setActive(true);
}

void JumpTo(Creature* creature, Position const& target, float orientation)
{
    creature->GetMotionMaster()->Clear();
    creature->NearTeleportTo(target.GetPositionX(), target.GetPositionY(), target.GetPositionZ(), orientation);
}

Position GetPlace(std::vector<WayPoint> const& way, Position const& start, uint32 point)
{
    if (!point)
        return start;

    std::size_t const last = std::min<std::size_t>(point, way.size()) - 1;
    Position pos = way[last].pos;
    if (last + 1 < way.size())
        pos.SetOrientation(pos.GetAbsoluteAngle(way[last + 1].pos));
    return pos;
}
}

Position GetIllidanPlace(uint32 point)
{
    return GetPlace(GetIllidanWay(), illidanStart, point);
}

// One more than there are points: Mannoroth is dead
Position GetWellPlace(uint32 point)
{
    return point > GetWellWay().size() ? illidanStand : GetPlace(GetWellWay(), wellStart, point);
}

// ---------------------------------------------------------------------------------
// What both Illidans have in common: they lead a group along a way
// ---------------------------------------------------------------------------------
struct WoeEscortAI : public NullCreatureAI
{
    WoeEscortAI(Creature* creature, std::vector<WayPoint> const& way, uint32 boss, uint32 pointData) :
        NullCreatureAI(creature), _instance(creature->GetInstanceScript()), _way(way), _boss(boss),
        _pointData(pointData) { }

    void InitializeAI() override
    {
        MakeCompanion(me);
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        _point = std::min<uint32>(_instance->GetData(_pointData), uint32(_way.size()));
        _mode = _point ? Mode::Holds : Mode::Starts;
        if (_instance->IsBossDone(_boss))
            _mode = Mode::Idle;

        scheduler.Schedule(1s, [this](TaskContext context)
        {
            Tick();
            context.Repeat();
        });
    }

    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }

    // ----- talk: it only makes him go at once -----
    void sGossipHello(Player* player) override
    {
        // The menu of the database has one line to choose; if there is none, the click is enough. The one at the Well
        // has a quest: that window stays open.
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

protected:
    enum class Mode : uint8
    {
        Idle,           // nothing to do any more
        Starts,         // at the beginning of his way
        Walks,
        Holds,          // at a point: a fight, or somebody lags behind
        AtGate,         // something has to be done here
        Fights          // the boss fights, and he helps
    };

    // Once a second at the beginning of the way, as long as somebody lives; it has to end with GoOn()
    virtual void WaitForStart(GroupCheck const& escort) = 0;

    // Once a second for as long as he is not at the boss
    virtual void OnTick() { }

    [[nodiscard]] virtual bool IsGateDone(WayPoint const& here) const = 0;
    virtual void BeginGate(WayPoint const& here) = 0;
    virtual void TickGate(WayPoint const& here, GroupCheck const& escort) = 0;
    virtual void BeginFight() = 0;
    virtual void EndFight(bool won) = 0;
    virtual void EndOfWay() { }

    [[nodiscard]] bool IsBossDead() const { return _instance->IsBossDone(_boss); }
    [[nodiscard]] bool OnlyBots() const { return IsGroupOfBots(me->GetMap()); }
    [[nodiscard]] uint32 GetPatience(uint32 people) const { return OnlyBots() ? PATIENCE_BOTS : people; }

    void TellToGo()
    {
        if (_mode == Mode::Starts || _mode == Mode::AtGate)
            _toldToGo = true;
    }

    // Once a second
    void Tick()
    {
        if (_instance->GetBossState(_boss) == IN_PROGRESS)
        {
            if (_mode != Mode::Fights)
            {
                _mode = Mode::Fights;
                _bossCalled = true;
                _gateFinished = false;
                me->StopMoving();
                me->GetMotionMaster()->Clear();
                SetPoint(FindBossPoint());
                BeginFight();
            }
            if (!_bound)
                Shoot(FIGHT_SHOT_RANGE);
            return;
        }

        if (_mode == Mode::Fights)
        {
            _bound = false;
            _mode = Mode::AtGate;
            _gateTime = 0;
            EndFight(IsBossDead());
        }

        if (_mode == Mode::Idle)
            return;

        // Nobody lives here: they come back from the entrance, and he is where they have left him
        GroupCheck const escort = CheckGroup(me->GetMap(), *me, ESCORT_RANGE);
        if (!escort.living)
        {
            _waited = 0;
            _fightTime = 0;
            _gateTime = 0;
            _siege = 0;
            if (_mode != Mode::Walks)
                return;
        }

        if (_mode != Mode::Walks && (_mode != Mode::Starts || _started))
            Shoot(SHOT_RANGE);

        OnTick();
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
            case Mode::AtGate:
                if (IsHereDone())
                    GoOn();
                else
                {
                    ++_gateTime;
                    TickGate(_way[_point - 1], escort);
                }
                break;
            default:
                break;
        }
    }

    void GoOn()
    {
        _waited = 0;
        _fightTime = 0;
        if (!IsHereDone())
        {
            _mode = Mode::AtGate;
            _gateTime = 0;
            _siege = 0;
            _toldToGo = false;
            BeginGate(_way[_point - 1]);
            return;
        }

        _toldToGo = false;
        if (_point >= _way.size())
        {
            _mode = Mode::Idle;
            EndOfWay();
            return;
        }

        Position const& goal = _way[_point].pos;
        _mode = Mode::Walks;
        _walked = 0;
        _walkLimit = uint32(me->GetExactDist(goal) / RUN_SPEED * 1.5f) + 5;
        me->GetMotionMaster()->MovePoint(_point + 1, goal, FORCED_MOVEMENT_RUN);
    }

    void SetPoint(uint32 point)
    {
        _point = point;
        _instance->SetData(_pointData, point);
    }

    // Once a second at a gate where somebody has to die. true: they are dead, or one of them cannot be fought at all.
    bool AreGuardsDead(GroupCheck const& escort, float range, uint32 entry = 0)
    {
        if (!MayBeginFight(escort))
            return false;

        return !SetGuardsOn(range, entry) || ++_siege >= LONGEST_FIGHT;
    }

    // Every guard near him runs at the group. false: there is none any more.
    bool SetGuardsOn(float range, uint32 entry = 0)
    {
        bool found = false;
        for (Creature* creature : GetTrash(me, range))
            if (!entry || creature->GetEntry() == entry)
            {
                found = true;
                SetOnNearestPlayer(creature, OnlyBots() ? SET_ON_BOTS : SET_ON_PEOPLE);
            }
        return found;
    }

    // Calls the boss when the group is together. false: not yet, or he has been called before.
    bool CallBoss(GroupCheck const& escort)
    {
        // He is there already, in this instance or before it was loaded again
        if (_instance->GetData(DATA_BOSSES_SEEN) & (1 << _boss))
            _bossCalled = true;

        if (_bossCalled || !escort.close)
            return false;

        // Not into the middle of another fight, unless somebody tells him to
        if (!_toldToGo && IsSomebodyFighting(me, ESCORT_RANGE) && ++_fightTime < LONGEST_FIGHT)
            return false;

        GroupCheck const close = CheckGroup(me->GetMap(), *me, CLOSE_RANGE);
        ++_waited;
        if (!_toldToGo && _waited < (close.close >= escort.close ? 4 : GetPatience(LONGEST_WAIT)))
            return false;

        // From here on the boss needs nobody: he comes, and after a wipe he stands there
        _bossCalled = true;
        _toldToGo = false;
        Order(_instance, _boss, ACTION_SHOW);
        return true;
    }

    InstanceScript* const _instance;
    bool _toldToGo = false;
    bool _gateFinished = false;     // a gate that is only a talk
    bool _bossCalled = false;
    bool _bound = false;            // he does not shoot
    uint32 _gateTime = 0;
    uint32 _waited = 0;
    uint32 _fightTime = 0;

private:
    // People have to be there, bots are met where they are
    [[nodiscard]] bool MayBeginFight(GroupCheck const& escort) const
    {
        return CheckGroup(me->GetMap(), *me, CLOSE_RANGE).close || (OnlyBots() && _gateTime >= PATIENCE_BOTS_FAR) ||
            (escort.close && _gateTime >= LONGEST_WAIT);
    }

    [[nodiscard]] bool IsHereDone() const
    {
        return !_point || _gateFinished || IsGateDone(_way[_point - 1]);
    }

    [[nodiscard]] uint32 FindBossPoint() const
    {
        for (uint32 i = 0; i < _way.size(); ++i)
            if (_way[i].gate == Gate::Boss)
                return i + 1;
        return uint32(_way.size());
    }

    // At the next point, on his own feet or because he has been stuck for too long
    void Arrive()
    {
        WayPoint const& here = _way[_point];
        if (me->GetExactDist(here.pos) > 6.0f)
            JumpTo(me, here.pos, me->GetOrientation());

        SetPoint(_point + 1);
        _mode = Mode::Holds;
        _waited = 0;
        _fightTime = 0;
        _held = false;
        _gateFinished = false;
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
        WayPoint const& here = _way[_point ? _point - 1 : 0];
        GroupCheck const close = CheckGroup(me->GetMap(), *me, CLOSE_RANGE);
        if (here.ambush > 0.0f && _fightTime < LONGEST_FIGHT && close.close && _waited < patience)
        {
            // One more second, for those who have only just been set on somebody
            bool const found = SetGuardsOn(here.ambush) || !_held;
            _held = true;
            if (found)
            {
                ++_waited;
                return;
            }
        }

        // Everybody who is on the way with him is here, or he has waited long enough
        if (escort.close && close.close >= escort.close)
            GoOn();
        else if (++_waited >= (escort.close ? patience : OnlyBots() ? PATIENCE_BOTS_FAR : LONGEST_WAIT))
            GoOn();
    }

    // Where somebody has to die or something has to be broken, nobody gets past
    static bool IsHardGate(Gate gate)
    {
        return gate != Gate::None && gate != Gate::HoldThemBack && gate != Gate::Idea;
    }

    // They have run ahead of him: he comes after them, but only to the next thing that has to be done. His way crosses
    // itself, so the furthest point where somebody stands would be wrong.
    bool CatchUp()
    {
        if (_mode == Mode::Starts && !_started)
            return false;

        if (_point && IsHardGate(_way[_point - 1].gate) && !IsHereDone())
            return false;

        Player const* nearest = SelectNearestPlayer(me, MAX_VISIBILITY_DISTANCE);
        if (nearest && me->GetExactDist(nearest) < 50.0f)
            return false;

        uint32 end = _point;
        while (end < _way.size() && (end == _point || !IsHardGate(_way[end - 1].gate) || IsGateDone(_way[end - 1])))
            ++end;

        for (uint32 i = end; i > _point; --i)
        {
            Position const& pos = _way[i - 1].pos;
            if (!CheckGroup(me->GetMap(), pos, 20.0f).close)
                continue;

            JumpTo(me, pos, me->GetOrientation());
            _point = i - 1;
            Arrive();
            return true;
        }
        return false;
    }

    void Shoot(float range)
    {
        if (++_sinceShot < SHOT_EVERY || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        Creature* enemy = FindEnemy(me, range);
        if (!enemy)
            return;

        _sinceShot = 0;
        me->SetFacingToObject(enemy);
        me->CastSpell(enemy, SPELL_DARKLANCE, false);
    }

    std::vector<WayPoint> const& _way;
    uint32 const _boss;
    uint32 const _pointData;

protected:
    Mode _mode = Mode::Idle;
    uint32 _point = 0;              // so many points of the way lie behind him
    bool _started = false;          // the way is open, so they may outrun him from the beginning

private:
    uint32 _walked = 0;
    uint32 _walkLimit = 0;
    uint32 _sinceShot = 0;
    uint32 _siege = 0;              // so long he has seen the guards of a gate fight
    bool _held = false;             // he has looked for an ambush here
};

// ---------------------------------------------------------------------------------
// 55500 - Illidan Stormrage in the courtyard: three crystals, then Peroth'arn
// ---------------------------------------------------------------------------------
struct npc_woe_illidan : public WoeEscortAI
{
    explicit npc_woe_illidan(Creature* creature) :
        WoeEscortAI(creature, GetIllidanWay(), DATA_PEROTHARN, DATA_ILLIDAN_POINT) { }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_COUNTER:
                CounterDrain();
                break;
            case ACTION_HUNT:
                _bound = true;
                for (Player* player : GetPlayers(me, ESCORT_RANGE))
                    GiveAura(me, player, SPELL_SHADOWCLOAK, 40s);
                break;
            case ACTION_HUNT_ENDS:
                _bound = false;
                RemoveAuraFromPlayers(me, SPELL_SHADOWCLOAK);
                Say(4s, SAY_STRENGTH_RETURNS);
                break;
            default:
                break;
        }
    }

protected:
    void WaitForStart(GroupCheck const& /*escort*/) override
    {
        // The demon of the terrace holds the way
        if (!(_instance->GetData(DATA_STEPS) & STEP_ENTRY_OPEN))
            return;

        _started = true;
        GroupCheck const close = CheckGroup(me->GetMap(), *me, CLOSE_RANGE);
        if (close.close && !_greeted)
        {
            _greeted = true;
            Talk(SAY_OVER_HERE);
        }

        if (_leaving)
            return;

        if (!_toldToGo && ++_waited < (close.close ? GetPatience(PATIENCE_COURTYARD) : LONGEST_WAIT))
            return;

        _leaving = true;
        Talk(SAY_WE_HIDE);
        me->CastSpell(me, SPELL_RETURN_TO_SHADOWS, true);
        Cloak();
        scheduler.Schedule(OnlyBots() ? 1s : 4s, [this](TaskContext /*context*/)
        {
            if (_mode != Mode::Starts)
                return;

            Talk(SAY_WE_ARE_LEAVING);
            GoOn();
        });
    }

    // The Shadow Walk: everybody near him who does not fight. The guards look at it, see npc_woe_trash.
    void OnTick() override
    {
        if (_mode == Mode::Starts || IsBossDead())
            return;

        if (!_cloaked)
            Cloak();
        if (++_sinceCloak < CLOAK_EVERY)
            return;

        _sinceCloak = 0;
        for (Player* player : GetPlayers(me, CLOAK_RANGE, [](Player const* player) { return !player->IsInCombat(); }))
            GiveAura(me, player, SPELL_SHADOWCLOAK, 5s);
    }

    [[nodiscard]] bool IsGateDone(WayPoint const& here) const override
    {
        switch (here.gate)
        {
            case Gate::Crystal:
                return _instance->GetData(DATA_STEPS) & GetCrystalStep(here.crystal);
            case Gate::SecondDemon:
                return _instance->GetData(DATA_STEPS) & STEP_SECOND_DEMON;
            case Gate::HoldThemBack:
                return false;
            case Gate::Boss:
                return IsBossDead();
            default:
                return true;
        }
    }

    void BeginGate(WayPoint const& here) override
    {
        _asked = false;
        _idle = 0;
        if (here.gate != Gate::HoldThemBack)
            return;

        Talk(SAY_HOLD_THEM_BACK);
        me->CastSpell(me, SPELL_WALL_OF_SHADOW, false);
        scheduler.Schedule(OnlyBots() ? 3s : 8s, [this, point = _point](TaskContext /*context*/)
        {
            // He may be somewhere else by now, because the others have run ahead
            RemoveDifficultyAura(me, SPELL_WALL_OF_SHADOW);
            if (_mode != Mode::AtGate || _point != point)
                return;

            Talk(SAY_MAGIC_IS_FADING);
            _gateFinished = true;
        });
    }

    void TickGate(WayPoint const& here, GroupCheck const& escort) override
    {
        switch (here.gate)
        {
            case Gate::HoldThemBack:
                // The time is up long ago
                if (_gateTime > LONGEST_WAIT)
                    _gateFinished = true;
                break;
            case Gate::Crystal:
                BreakCrystal(here, escort);
                break;
            case Gate::SecondDemon:
                if (AreGuardsDead(escort, DEMON_RANGE, NPC_LEGION_DEMON))
                    _instance->SetData(DATA_STEPS, STEP_SECOND_DEMON);
                break;
            case Gate::Boss:
                if (CallBoss(escort))
                    Talk(SAY_ANOTHER_DEMON);
                else if (_bossCalled && escort.close && !OnlyBots() && ++_idle >= IDLE_TALK)
                {
                    _idle = 0;
                    Talk(SAY_KEPT_WAITING + _idleText);
                    _idleText = (_idleText + 1) % 3;
                }
                break;
            default:
                break;
        }
    }

    void BeginFight() override
    {
        Uncloak();
        Position const stand = GetIllidanPlace(_point);
        if (me->GetExactDist(stand) > 40.0f)
            JumpTo(me, stand, me->GetOrientation());
    }

    void EndFight(bool won) override
    {
        RemoveAuraFromPlayers(me, SPELL_SHADOWCLOAK);
        if (won)
            Talk(SAY_HUNTER_BECAME_PREY);
    }

    void EndOfWay() override
    {
        me->GetMotionMaster()->MoveJump(illidanLeap, 20.0f, 10.0f);
        me->DespawnOrUnsummon(3s);
    }

private:
    void Say(Milliseconds time, uint8 text)
    {
        SayLater(scheduler, _instance, time, DATA_ILLIDAN, text);
    }

    void Cloak()
    {
        _cloaked = true;
        me->CastSpell(me, SPELL_SHADOWCLOAK_ILLIDAN, true);
    }

    void Uncloak()
    {
        _cloaked = false;
        RemoveDifficultyAura(me, SPELL_SHADOWCLOAK_ILLIDAN);
    }

    // First the guards, then the crystal. Everybody may break it once the guards are dead; if nobody does, he does it.
    void BreakCrystal(WayPoint const& here, GroupCheck const& escort)
    {
        if (!_asked && !AreGuardsDead(escort, GUARD_RANGE))
            return;

        if (!_asked)
        {
            _asked = true;
            _waited = 0;
            Talk(SAY_DESTROY_CRYSTAL + here.crystal);
        }

        if (++_waited < (OnlyBots() ? PATIENCE_CRYSTAL_BOTS : PATIENCE_CRYSTAL) && !_toldToGo)
            return;

        _instance->SetData(DATA_STEPS, GetCrystalStep(here.crystal));
    }

    // Peroth'arn holds everybody and drains them
    void CounterDrain()
    {
        Creature* perotharn = _instance->GetCreature(DATA_PEROTHARN);
        if (!perotharn)
            return;

        me->CastStop();
        Talk(SAY_YOUR_MAGIC_IS_PATHETIC);
        me->SetFacingToObject(perotharn);
        me->CastSpell(perotharn, SPELL_CONSUME_ESSENCE, false);
        scheduler.Schedule(4s, [this](TaskContext /*context*/)
        {
            if (_mode != Mode::Fights)
                return;

            Talk(SAY_WE_HIDE);
            me->CastSpell(me, SPELL_RETURN_TO_SHADOWS, true);
        });
    }

    bool _greeted = false;
    bool _leaving = false;
    bool _cloaked = false;
    bool _asked = false;
    uint32 _sinceCloak = 0;
    uint32 _idle = 0;
    uint8 _idleText = 0;
};

// ---------------------------------------------------------------------------------
// 55532 - Illidan Stormrage at the Well: to Mannoroth, and through that fight
// ---------------------------------------------------------------------------------
struct npc_woe_illidan_well : public WoeEscortAI
{
    explicit npc_woe_illidan_well(Creature* creature) :
        WoeEscortAI(creature, GetWellWay(), DATA_MANNOROTH, DATA_WELL_POINT) { }

    void InitializeAI() override
    {
        WoeEscortAI::InitializeAI();

        // A saved instance after the end: he and Nozdormu are here for their quests
        if (_mode == Mode::Idle)
            scheduler.Schedule(2s, [this](TaskContext /*context*/)
            {
                CallNozdormu(false);
            });
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_GIFT_OF_SARGERAS)
            GiveTheGift();
    }

protected:
    void WaitForStart(GroupCheck const& escort) override
    {
        GroupCheck const close = CheckGroup(me->GetMap(), *me, 45.0f);
        if (close.close && !_greeted)
        {
            _greeted = true;
            _waited = 0;
            _started = true;
            if (OnlyBots())
                Talk(SAY_WE_SHALL_BREAK_IT);
            else
                TalkOver();
        }

        if (!_toldToGo && (!escort.living || ++_waited < (_greeted ? GetPatience(PATIENCE_WELL) : LONGEST_WAIT)))
            return;

        if (Creature* tyrande = _instance->GetCreature(DATA_TYRANDE))
            for (Player* player : GetPlayers(me, ESCORT_RANGE))
                GiveAura(tyrande, player, SPELL_BLESSING_OF_ELUNE, 60s);
        GoOn();
    }

    [[nodiscard]] bool IsGateDone(WayPoint const& here) const override
    {
        switch (here.gate)
        {
            case Gate::Idea:
            case Gate::Doombringer:
                return false;
            case Gate::Boss:
                return IsBossDead();
            default:
                return true;
        }
    }

    void BeginGate(WayPoint const& here) override
    {
        if (here.gate != Gate::Idea)
            return;

        Talk(SAY_I_HAVE_AN_IDEA);
        bool const bots = OnlyBots();
        if (!bots)
        {
            SayLater(scheduler, _instance, 3s, DATA_TYRANDE, SAY_WHAT_IS_IN_THAT_VIAL);
            SayLater(scheduler, _instance, 6s, DATA_ILLIDAN_WELL, SAY_WHAT_OUR_PEOPLE);
        }
        scheduler.Schedule(bots ? 2s : 10s, [this, point = _point](TaskContext /*context*/)
        {
            // He may be somewhere else by now, because the others have run ahead
            if (_mode != Mode::AtGate || _point != point)
                return;

            Talk(SAY_RAW_POWER);
            me->CastSpell(me, SPELL_WATERS_OF_ETERNITY, true);
        });
        scheduler.Schedule(bots ? 4s : 16s, [this, point = _point](TaskContext /*context*/)
        {
            if (_mode == Mode::AtGate && _point == point)
                _gateFinished = true;
        });
    }

    void TickGate(WayPoint const& here, GroupCheck const& escort) override
    {
        switch (here.gate)
        {
            case Gate::Idea:
                if (_gateTime > LONGEST_WAIT)
                    _gateFinished = true;
                break;
            case Gate::Doombringer:
                if (AreGuardsDead(escort, 60.0f, NPC_ABYSSAL_DOOMBRINGER))
                {
                    RemoveDifficultyAura(me, SPELL_WATERS_OF_ETERNITY);
                    _gateFinished = true;
                }
                break;
            case Gate::Boss:
                if (CallBoss(escort))
                    Talk(SAY_HANDLE_VAROTHEN);
                break;
            default:
                break;
        }
    }

    // He fights beside Mannoroth
    void BeginFight() override
    {
        RemoveDifficultyAura(me, SPELL_WATERS_OF_ETERNITY);
        GoTo(illidanStand);
    }

    void EndFight(bool won) override
    {
        RemoveDifficultyAura(me, SPELL_GIFT_OF_SARGERAS);
        if (!won)
        {
            GoTo(GetWellPlace(_point));
            return;
        }

        _mode = Mode::Idle;
        _instance->SetData(DATA_WELL_POINT, uint32(GetWellWay().size()) + 1);
        LastScene();
    }

private:
    void Say(Milliseconds time, uint32 who, uint8 text)
    {
        SayLater(scheduler, _instance, time, who, text);
    }

    void TalkOver()
    {
        Talk(SAY_CLOSE_THE_PORTAL);
        Say(4s, DATA_MALFURION, SAY_MAINTAINED);
        Say(11s, DATA_MALFURION, SAY_CANNOT_ALONE);
        Say(15s, DATA_ILLIDAN_WELL, SAY_WE_SHALL_BREAK_IT);
        Say(20s, DATA_TYRANDE, SAY_HE_KNOWS);
        Say(30s, DATA_TYRANDE, SAY_MOTHER_MOON);
    }

    // On foot, and if that does not work, without
    void GoTo(Position const& place)
    {
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(1000, place, FORCED_MOVEMENT_RUN);
        scheduler.Schedule(10s, [this, place, mode = _mode](TaskContext /*context*/)
        {
            if (_mode == mode && me->GetExactDist(place) > 8.0f)
                JumpTo(me, place, place.GetOrientation());
        });
    }

    // Half of Mannoroth's health is gone, and Tyrande's light has swept the demons away
    void GiveTheGift()
    {
        Talk(SAY_NOT_SOLE_WIELDER);
        me->CastStop();
        me->CastSpell(me, SPELL_GIFT_OF_SARGERAS, false);
        scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            if (_mode == Mode::Fights)
                for (Player* player : GetPlayers(me, MAX_VISIBILITY_DISTANCE))
                    GiveAura(me, player, SPELL_GIFT_OF_SARGERAS_PLAYER, 5min);
        });
        if (OnlyBots())
            return;

        SayInFight(6s, DATA_TYRANDE, SAY_YOU_MUST_NOT);
        SayInFight(11s, DATA_ILLIDAN_WELL, SAY_SAVIOR);
        SayInFight(17s, DATA_TYRANDE, SAY_NO_ILLIDAN);
        SayInFight(21s, DATA_ILLIDAN_WELL, SAY_DEMONIC);
    }

    void SayInFight(Milliseconds time, uint32 who, uint8 text)
    {
        scheduler.Schedule(time, [this, who, text](TaskContext /*context*/)
        {
            if (_mode == Mode::Fights)
                SayLater(scheduler, _instance, 1ms, who, text);
        });
    }

    // The way home stands open and the loot lies there while they talk: nobody has to wait for the end of it
    void LastScene()
    {
        if (OnlyBots())
        {
            scheduler.Schedule(3s, [this](TaskContext /*context*/)
            {
                CallNozdormu(true);
            });
            return;
        }

        Say(3s, DATA_TYRANDE, SAY_HE_HAS_DONE_IT);
        Say(8s, DATA_ILLIDAN_WELL, SAY_THE_ARTIFACT);
        scheduler.Schedule(11s, [this](TaskContext /*context*/)
        {
            if (Creature* malfurion = _instance->GetCreature(DATA_MALFURION))
                JumpTo(malfurion, malfurionComes, malfurionComes.GetOrientation());
        });
        Say(13s, DATA_TYRANDE, SAY_MALFURION);
        Say(17s, DATA_MALFURION, SAY_HUSH);
        Say(21s, DATA_MALFURION, SAY_OUT_OF_CONTROL);
        Say(25s, DATA_ILLIDAN_WELL, SAY_TIMELY_ARRIVAL);
        Say(29s, DATA_ILLIDAN_WELL, SAY_TWISTED_BY_SPELLS);
        Say(43s, DATA_MALFURION, SAY_CAUGHT_UP);
        Say(50s, DATA_ILLIDAN_WELL, SAY_IF_YOU_HAVE_A_WAY);
        Say(60s, DATA_MALFURION, SAY_THIS_WAY);
        Say(63s, DATA_TYRANDE, SAY_I_THANK_YOU);
        scheduler.Schedule(6s, [this](TaskContext /*context*/)
        {
            CallNozdormu(false);
        });
        scheduler.Schedule(72s, [this](TaskContext /*context*/)
        {
            if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, _nozdormuGUID))
                if (nozdormu->IsAIEnabled)
                    nozdormu->AI()->Talk(SAY_SOUL_IS_SAFE);
        });
    }

    void CallNozdormu(bool speaks)
    {
        Creature* nozdormu = me->SummonCreature(NPC_NOZDORMU, nozdormuComes);
        if (!nozdormu)
            return;

        _nozdormuGUID = nozdormu->GetGUID();
        if (speaks && nozdormu->IsAIEnabled)
            nozdormu->AI()->Talk(SAY_SOUL_IS_SAFE);
    }

    ObjectGuid _nozdormuGUID;
    bool _greeted = false;
};

// ---------------------------------------------------------------------------------
// 55524 - Tyrande Whisperwind: follows Illidan and shoots; in the fight she holds the demons off
// ---------------------------------------------------------------------------------
struct npc_woe_tyrande : public NullCreatureAI
{
    explicit npc_woe_tyrande(Creature* creature) : NullCreatureAI(creature),
        _instance(creature->GetInstanceScript()) { }

    void InitializeAI() override
    {
        MakeCompanion(me);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            Tick();
            context.Repeat();
        });
    }

    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_BIND:
                _bound = true;
                me->CastStop();
                Talk(SAY_CANNOT_STRIKE_THEM);
                break;
            case ACTION_FREE:
                _bound = false;
                break;
            case ACTION_HAND_OF_ELUNE:
                _bound = false;
                Talk(SAY_HOLD_THEM);
                me->CastSpell(me, SPELL_HAND_OF_ELUNE, true);
                break;
            case ACTION_WRATH_OF_ELUNE:
                Talk(SAY_OUT_OF_ARROWS);
                me->CastStop();
                me->CastSpell(me, SPELL_WRATH_OF_ELUNE_CAST, false);
                break;
            default:
                break;
        }
    }

private:
    void Tick()
    {
        bool const fights = _instance->GetBossState(DATA_MANNOROTH) == IN_PROGRESS;
        if (fights != _fights)
        {
            _fights = fights;
            _bound = false;
            RemoveDifficultyAura(me, SPELL_HAND_OF_ELUNE);
            me->GetMotionMaster()->Clear();
            if (fights)
                me->GetMotionMaster()->MovePoint(1, tyrandeStand, FORCED_MOVEMENT_RUN);
        }

        if (fights)
        {
            if (++_fightTime == 10 && me->GetExactDist(tyrandeStand) > 8.0f)
                JumpTo(me, tyrandeStand, tyrandeStand.GetOrientation());
        }
        else
        {
            _fightTime = 0;
            Follow();
        }

        if (!_bound)
            Shoot(fights ? FIGHT_SHOT_RANGE : SHOT_RANGE);
    }

    // She waits at her place until Illidan goes, and stays where Mannoroth has fallen
    void Follow()
    {
        if (!_instance->GetData(DATA_WELL_POINT))
            return;

        Creature* illidan = _instance->GetCreature(DATA_ILLIDAN_WELL);
        if (!illidan)
            return;

        if (me->GetExactDist(illidan) > 40.0f)
            JumpTo(me, *illidan, illidan->GetOrientation());
        if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() != FOLLOW_MOTION_TYPE)
            me->GetMotionMaster()->MoveFollow(illidan, 3.5f, 2.3f);
    }

    void Shoot(float range)
    {
        if (++_sinceShot < SHOT_EVERY || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        Creature* enemy = FindEnemy(me, range);
        if (!enemy)
            return;

        _sinceShot = 0;
        me->SetFacingToObject(enemy);
        me->CastSpell(enemy, SPELL_LUNAR_SHOT, false);
    }

    InstanceScript* const _instance;
    uint32 _fightTime = 0;
    uint32 _sinceShot = 0;
    bool _fights = false;
    bool _bound = false;
};

// 55570 - Malfurion Stormrage: he speaks when Illidan's script tells him to
struct npc_woe_malfurion : public NullCreatureAI
{
    explicit npc_woe_malfurion(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override { MakeCompanion(me); }
};

// 55624 - Nozdormu: at the entrance he explains why they are here; a second one comes at the end. Both have the quests.
struct npc_woe_nozdormu : public NullCreatureAI
{
    explicit npc_woe_nozdormu(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetIsCombatDisallowed(true);
        if (me->GetExactDist(entrancePos) > 60.0f)
            return;

        scheduler.Schedule(3s, [this](TaskContext context)
        {
            // Bots do not listen
            if (GetPlayers(me, 30.0f, [](Player const* player) { return !IsBotPlayer(player); }).empty())
            {
                context.Repeat(3s);
                return;
            }

            Speak();
        });
    }

    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }

private:
    void Speak()
    {
        Milliseconds time = 1s;
        for (uint8 text : { 0, 1, 2, 3 })
        {
            scheduler.Schedule(time, [this, text](TaskContext /*context*/)
            {
                Talk(SAY_INTRO + text);
            });
            time += text ? 9s : 13s;
        }
    }
};
}

void AddSC_woe_companions()
{
    using namespace WellOfEternity;
    RegisterWellOfEternityCreatureAI(npc_woe_illidan);
    RegisterWellOfEternityCreatureAI(npc_woe_illidan_well);
    RegisterWellOfEternityCreatureAI(npc_woe_tyrande);
    RegisterWellOfEternityCreatureAI(npc_woe_malfurion);
    RegisterWellOfEternityCreatureAI(npc_woe_nozdormu);
}
