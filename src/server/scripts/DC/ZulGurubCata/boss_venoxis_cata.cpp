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

// High Priest Venoxis: a maze of venom, a link between two players, the form of the snake god, and the bloodvenom from
// his altar. The course comes from CataTC (GPL version 2 or later), written anew here. Differences on purpose: the boss
// looks himself who stands in his pools; bots, who walk through them, get a smaller part of the damage, and what lies
// on the ground goes away sooner in a group of bots.

#include "Containers.h"
#include "MotionMaster.h"
#include "MoveSplineInitArgs.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "zulgurub_cata.h"
#include <algorithm>
#include <array>

namespace ZulGurubCata
{
namespace
{
enum Texts : uint8
{
    SAY_AGGRO               = 0,
    SAY_TOXIC_LINK          = 1,
    SAY_BLESSING            = 2,
    SAY_BLOODVENOM          = 3,
    SAY_BLOODVENOM_ANNOUNCE = 4,
    SAY_EXHAUSTED           = 5,
    SAY_SLAY                = 6,
    SAY_DEATH               = 7
};

enum Events : uint32
{
    EVENT_EFFUSION          = 1,
    EVENT_WHISPERS,
    EVENT_TOXIC_LINK,
    EVENT_BLESSING,
    EVENT_POOL,
    EVENT_BREATH,
    EVENT_ALTAR
};

enum SchedulerGroups : uint32
{
    GROUP_WALKERS           = 1,
    GROUP_ALTAR             = 2
};

enum Points : uint32
{
    POINT_ALTAR             = 1
};

// ----- numbers to calibrate -----
// How long the venom of the maze and the pools of tears stay
constexpr Milliseconds EFFUSION_TIME_PEOPLE = 90s;
constexpr Milliseconds EFFUSION_TIME_BOTS   = 15s;
constexpr Milliseconds TEARS_TIME_PEOPLE    = 45s;
constexpr Milliseconds TEARS_TIME_BOTS      = 15s;
constexpr float EFFUSION_RADIUS = 2.0f;
constexpr float EFFUSION_WALK_SPEED = 1.5f;     // 3.75 yards a second

// The link breaks at this distance, or by itself after so many seconds. Bots do not run apart.
constexpr float LINK_BREAK_RANGE = 25.0f;
constexpr float LINK_RADIUS = 8.0f;
constexpr uint32 LINK_SECONDS_PEOPLE = 10;
constexpr uint32 LINK_SECONDS_BOTS = 5;

constexpr float BREATH_RANGE = 15.0f;
constexpr float BREATH_ARC = float(M_PI) / 3.0f;

constexpr Milliseconds BLESSING_TIME = 20s;     // as the snake, before he goes to the altar
constexpr Milliseconds BLOODVENOM_TIME = 14s;   // at the altar, the cast not counted
constexpr Milliseconds EXHAUSTED_TIME = 10s;
constexpr float BLOODVENOM_RADIUS = 4.0f;
constexpr uint32 TENDRILS_PEOPLE = 3;
constexpr uint32 TENDRILS_BOTS = 2;

constexpr float ALTAR_CLOUD_RADIUS = 4.0f;

// ----- places -----
Position const altarPos     = { -12020.56f, -1699.814f, 39.55114f, 0.5585054f };
Position const withdrawPos  = { -12004.07f, -1689.513f, 32.40856f, 0.5585054f };

Position const totemPos[] =
{
    { -12011.01f, -1705.972f, 43.47624f, 0.5235988f },
    { -12021.83f, -1688.281f, 43.45235f, 0.5585054f }
};

Position const snakeEyesPos[] =
{
    { -12024.7f, -1720.48f, 47.7639f, 0.925025f },
    { -12038.1f, -1698.08f, 47.8078f, 0.0872665f },
    { -11983.2f, -1719.93f, 42.8957f, 1.88496f },
    { -12025.1f, -1666.8f, 41.4725f, 5.044f }
};

Position const cloudPos[] =
{
    { -12019.1f, -1724.89f, 39.6277f },
    { -12031.1f, -1717.54f, 39.782f },
    { -12013.6f, -1723.38f, 39.3954f },
    { -12021.6f, -1718.47f, 39.3401f },
    { -12037.2f, -1705.58f, 40.3635f },
    { -12026.2f, -1712.12f, 39.3988f },
    { -12015.8f, -1713.22f, 39.3736f },
    { -12027.9f, -1705.49f, 39.3986f },
    { -12032.1f, -1700.49f, 39.4003f },
    { -12037.2f, -1694.58f, 39.3539f },
    { -12019.0f, -1707.24f, 39.456f },
    { -12022.3f, -1700.57f, 39.5043f },
    { -12037.0f, -1686.64f, 39.3952f },
    { -12027.5f, -1693.6f, 39.4573f },
    { -12031.2f, -1686.85f, 39.4894f },
    { -12017.0f, -1697.56f, 37.9073f },
    { -12036.9f, -1678.58f, 39.3986f },
    { -12013.7f, -1695.36f, 34.7955f },
    { -12010.5f, -1693.47f, 32.3669f },
    { -12034.4f, -1671.43f, 39.7001f },
    { -12000.8f, -1727.63f, 39.4153f },
    { -12005.5f, -1722.99f, 39.437f }
};

// The two ways of the maze; the first point is the start
Movement::PointsArray const walkerPaths[] =
{
    {
        { -12003.96f, -1698.644f, 32.36689f }, { -11998.4f, -1710.42f, 32.3f }, { -12001.8f, -1713.52f, 32.57f },
        { -11991.3f, -1723.13f, 32.76f }, { -11983.5f, -1714.76f, 32.68f }, { -11978.0f, -1719.53f, 33.12f },
        { -11971.8f, -1713.59f, 32.74f }, { -11977.0f, -1708.42f, 32.62f }, { -11970.0f, -1700.3f, 32.88f },
        { -11974.5f, -1695.62f, 32.57f }, { -11969.7f, -1690.43f, 32.69f }, { -11975.9f, -1684.45f, 32.82f },
        { -11985.8f, -1694.7f, 32.32f }, { -11980.3f, -1700.08f, 32.3f }, { -11986.7f, -1706.91f, 32.3f },
        { -11996.8f, -1697.58f, 32.32f }, { -11993.9f, -1694.17f, 32.32f }, { -11999.0f, -1689.17f, 32.32f }
    },
    {
        { -12013.51f, -1684.175f, 32.36689f }, { -12026.6f, -1670.94f, 33.59f }, { -12017.6f, -1661.31f, 34.09f },
        { -12009.1f, -1668.43f, 32.6f }, { -12006.2f, -1665.15f, 32.84f }, { -12000.4f, -1670.09f, 32.41f },
        { -11994.2f, -1663.37f, 32.44f }, { -11978.9f, -1677.67f, 32.78f }, { -11989.2f, -1688.75f, 32.32f },
        { -11994.4f, -1684.13f, 32.32f }, { -11990.2f, -1679.26f, 32.32f }, { -11994.8f, -1675.16f, 32.32f },
        { -11999.0f, -1679.78f, 32.32f }, { -12005.0f, -1674.78f, 32.41f }, { -12009.2f, -1679.03f, 32.41f },
        { -12017.3f, -1671.65f, 32.41f }
    }
};

struct VenomSpot
{
    Position pos;
    uint32 checks = 0;      // so many checks of half a second are left
};

struct Walker
{
    ObjectGuid guid;
    Position last;          // where his last pool lies
};
}

void ZgToxicLink::Start(TaskScheduler& scheduler)
{
    std::vector<Player*> found = GetPlayers(_owner, 60.0f);
    if (found.size() < _linked.size())
        return;

    // The one who is fought only if there is nobody else
    Unit const* victim = _owner->GetVictim();
    Acore::Containers::RandomShuffle(found);
    std::stable_partition(found.begin(), found.end(), [victim](Player const* player)
    {
        return player != victim;
    });

    Break();
    bool const withBot = IsBotPlayer(found[0]) || IsBotPlayer(found[1]);
    for (std::size_t i = 0; i < _linked.size(); ++i)
    {
        _linked[i] = found[i]->GetGUID();
        _owner->CastSpell(found[i], SPELL_TOXIC_LINK_AURA, true);
    }

    scheduler.Schedule(1s, [this, withBot](TaskContext context)
    {
        uint32 const longest = withBot ? LINK_SECONDS_BOTS : LINK_SECONDS_PEOPLE;
        if (Hold(context.GetRepeatCounter() + 1 >= longest))
            context.Repeat();
    });
}

bool ZgToxicLink::Hold(bool last)
{
    Player* first = ObjectAccessor::GetPlayer(*_owner, _linked[0]);
    Player* second = ObjectAccessor::GetPlayer(*_owner, _linked[1]);
    if (!first || !second || !first->IsAlive() || !second->IsAlive())
    {
        Break();
        return false;
    }

    Position const firstPos = first->GetPosition();
    Position const secondPos = second->GetPosition();
    PlayerCondition const nearLink = [&firstPos, &secondPos](Player const* player)
    {
        return player->GetExactDist(firstPos) < LINK_RADIUS || player->GetExactDist(secondPos) < LINK_RADIUS;
    };

    if (last || firstPos.GetExactDist(secondPos) > LINK_BREAK_RANGE)
    {
        Break();
        HitPlayers(_owner, SPELL_TOXIC_EXPLOSION, nearLink);
        return false;
    }

    first->CastSpell(second, SPELL_TOXIC_LINK_TENDRIL, true);
    HitPlayers(_owner, SPELL_TOXIC_LINK_DAMAGE, nearLink);
    return true;
}

void ZgToxicLink::Break()
{
    for (ObjectGuid& guid : _linked)
    {
        if (guid)
            if (Player* player = ObjectAccessor::GetPlayer(*_owner, guid))
                player->RemoveAurasDueToSpell(SPELL_TOXIC_LINK_AURA);
        guid.Clear();
    }
}

// 52155 - High Priest Venoxis
struct boss_venoxis_zg859 : public ZgBossAI
{
    boss_venoxis_zg859(Creature* creature) : ZgBossAI(creature, DATA_VENOXIS, SAY_SLAY, SAY_DEATH),
        _link(creature) { }

    void Reset() override
    {
        ZgBossAI::Reset();
        if (me->IsEngaged() || !me->IsAlive())
            return;

        me->SetReactState(REACT_AGGRESSIVE);
        _link.Break();
        _venom.clear();
        _clouds.clear();
        _walkers.clear();
        _atAltar = false;
        me->m_Events.AddEventAtOffset([this]
        {
            PrepareAltar();
        }, 1s);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        _bots = IsGroupOfBots(me->GetMap());
        me->RemoveAurasDueToSpell(SPELL_TOTEM_BEAM_LEFT);
        me->RemoveAurasDueToSpell(SPELL_TOTEM_BEAM_RIGHT);

        // The clouds keep people away from the altar. Bots would stand in them.
        if (_bots)
        {
            for (ObjectGuid const& guid : _clouds)
                if (Creature* cloud = ObjectAccessor::GetCreature(*me, guid))
                    cloud->DespawnOrUnsummon();
            _clouds.clear();
        }

        DoCastSelf(SPELL_WORD_OF_HETHISS);
        StartHumanForm();
        scheduler.Schedule(500ms, [this](TaskContext context)
        {
            CheckVenom(context.GetRepeatCounter());
            context.Repeat();
        });
    }

    void JustDied(Unit* killer) override
    {
        _link.Break();
        ZgBossAI::JustDied(killer);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_ALTAR)
            ArriveAtAltar();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_EFFUSION:
                StartEffusion();
                break;
            case EVENT_WHISPERS:
                CastAt(SelectNonTank(50.0f), SPELL_WHISPERS_OF_HETHISS);
                events.Repeat(8500ms, 9s);
                break;
            case EVENT_TOXIC_LINK:
                Talk(SAY_TOXIC_LINK);
                DoCastSelf(SPELL_TOXIC_LINK);
                scheduler.Schedule(2s, [this](TaskContext /*context*/)
                {
                    _link.Start(scheduler);
                });
                break;
            case EVENT_BLESSING:
                Talk(SAY_BLESSING);
                DoCastSelf(SPELL_BLESSING_OF_THE_SNAKE_GOD);
                events.Reset();
                events.ScheduleEvent(EVENT_POOL, 5s);
                events.ScheduleEvent(EVENT_BREATH, 8500ms);
                events.ScheduleEvent(EVENT_ALTAR, BLESSING_TIME);
                break;
            case EVENT_POOL:
                ThrowPool();
                events.Repeat(3500ms);
                break;
            case EVENT_BREATH:
                Breathe();
                events.Repeat(13s);
                break;
            case EVENT_ALTAR:
                GoToAltar();
                break;
            default:
                break;
        }
    }

private:
    // ----- before the fight -----
    void PrepareAltar()
    {
        if (!me->IsAlive() || me->IsEngaged())
            return;

        for (Position const& pos : cloudPos)
            if (Creature* cloud = CallDummy(me, pos, 0ms))
            {
                cloud->CastSpell(cloud, SPELL_ALTAR_CLOUD_LOOK, true);
                _clouds.push_back(cloud->GetGUID());
            }

        for (Position const& pos : snakeEyesPos)
            if (Creature* eyes = CallDummy(me, pos, 0ms))
                eyes->CastSpell(eyes, SPELL_SNAKE_EYES, true);

        for (std::size_t i = 0; i < std::size(totemPos); ++i)
            if (Creature* totem = CallDummy(me, totemPos[i], 0ms))
            {
                totem->CastSpell(totem, SPELL_VENOM_TOTEM, true);
                totem->CastSpell(me, i ? SPELL_TOTEM_BEAM_RIGHT : SPELL_TOTEM_BEAM_LEFT, true);
            }
    }

    // ----- the form of a troll -----
    void StartHumanForm()
    {
        events.Reset();
        events.ScheduleEvent(EVENT_EFFUSION, 2200ms);
        events.ScheduleEvent(EVENT_WHISPERS, 6s);
        events.ScheduleEvent(EVENT_TOXIC_LINK, 14400ms);
        events.ScheduleEvent(EVENT_BLESSING, 26s);
    }

    void StartEffusion()
    {
        scheduler.CancelGroup(GROUP_WALKERS);
        _walkers.clear();
        for (Movement::PointsArray const& path : walkerPaths)
        {
            Position const start = { path[0].x, path[0].y, path[0].z };
            Creature* walker = me->SummonCreature(NPC_VENOMOUS_EFFUSION_WALKER, start, TEMPSUMMON_TIMED_DESPAWN, 43000);
            if (!walker)
                continue;

            Movement::PointsArray points = path;
            walker->SetSpeed(MOVE_WALK, EFFUSION_WALK_SPEED);
            walker->GetMotionMaster()->MoveSplinePath(&points, FORCED_MOVEMENT_WALK);
            _walkers.push_back({ walker->GetGUID(), Position() });
        }

        scheduler.Schedule(1s, GROUP_WALKERS, [this](TaskContext context)
        {
            for (Walker& walker : _walkers)
                LeaveVenom(walker);

            if (context.GetRepeatCounter() < 42)
                context.Repeat();
        });
    }

    void LeaveVenom(Walker& walker)
    {
        Creature const* creature = ObjectAccessor::GetCreature(*me, walker.guid);
        // At the end of his way he stands: one pool there is enough
        if (!creature || creature->GetExactDist2d(walker.last) < 0.5f)
            return;

        walker.last = creature->GetPosition();
        Milliseconds const time = _bots ? EFFUSION_TIME_BOTS : EFFUSION_TIME_PEOPLE;
        if (me->SummonCreature(NPC_VENOMOUS_EFFUSION, walker.last, TEMPSUMMON_TIMED_DESPAWN, uint32(time.count())))
            _venom.push_back({ walker.last, uint32(time / 500ms) });
    }

    // Every second who stands in the venom, every two seconds who stands in the clouds of the altar. The venom itself
    // is counted twice a second.
    void CheckVenom(uint32 count)
    {
        std::erase_if(_venom, [](VenomSpot& spot)
        {
            return !spot.checks || !--spot.checks;
        });

        if (count % 2 == 0 && !_venom.empty())
            HitPlayers(me, SPELL_EFFUSION_DAMAGE, [this](Player const* player)
            {
                return std::any_of(_venom.begin(), _venom.end(), [player](VenomSpot const& spot)
                {
                    return IsOnSpot(*player, spot.pos, EFFUSION_RADIUS);
                });
            });

        if (count % 4 == 0 && !_clouds.empty())
            HitPlayers(me, SPELL_ALTAR_CLOUD_DAMAGE, [](Player const* player)
            {
                return std::any_of(std::begin(cloudPos), std::end(cloudPos), [player](Position const& pos)
                {
                    return player->GetExactDist(pos) < ALTAR_CLOUD_RADIUS;
                });
            });
    }

    // ----- the form of the snake -----
    void ThrowPool()
    {
        std::vector<Player*> const found = GetPlayers(me, 60.0f);
        if (found.empty())
            return;

        // At the one who stands farthest away. Bots stand close together: there it is anybody.
        Player* target = _bots ? Acore::Containers::SelectRandomContainerElement(found) :
            *std::max_element(found.begin(), found.end(), [this](Player const* left, Player const* right)
            {
                return me->GetExactDist(left) < me->GetExactDist(right);
            });

        me->CastSpell(target, SPELL_POOL_MISSILE, true);
        scheduler.Schedule(800ms, [this, pos = target->GetPosition()](TaskContext /*context*/)
        {
            Milliseconds const time = _bots ? TEARS_TIME_BOTS : TEARS_TIME_PEOPLE;
            me->SummonCreature(NPC_POOL_OF_ACRID_TEARS, pos, TEMPSUMMON_TIMED_DESPAWN, uint32(time.count()));
        });
    }

    void Breathe()
    {
        Unit const* victim = me->GetVictim();
        if (!victim)
            return;

        float const angle = me->GetAngle(victim);
        HoldFacing(angle);
        DoCastSelf(SPELL_BREATH_OF_HETHISS);
        // He draws breath for 1.5 seconds and breathes for three: nothing hurts before it is seen
        scheduler.Schedule(1800ms, [this, angle](TaskContext context)
        {
            HitPlayers(me, SPELL_BREATH_OF_HETHISS_DAMAGE, [this, angle](Player const* player)
            {
                return IsInCone(*player, *me, angle, BREATH_ARC, BREATH_RANGE);
            });

            if (context.GetRepeatCounter() < 5)
                context.Repeat(500ms);
            else
                ReleaseFacing();
        });
    }

    // ----- the altar -----
    void GoToAltar()
    {
        _atAltar = true;
        _arrived = false;
        events.Reset();
        ReleaseFacing();
        RemoveDifficultyAura(me, SPELL_BLESSING_OF_THE_SNAKE_GOD);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(POINT_ALTAR, altarPos, FORCED_MOVEMENT_RUN);

        // Whatever holds him on the way must not hold up the fight
        scheduler.Schedule(8s, GROUP_ALTAR, [this](TaskContext /*context*/)
        {
            if (_arrived)
                return;

            me->NearTeleportTo(altarPos.GetPositionX(), altarPos.GetPositionY(), altarPos.GetPositionZ(),
                altarPos.GetOrientation());
            ArriveAtAltar();
        });
    }

    void ArriveAtAltar()
    {
        if (!_atAltar || _arrived)
            return;

        _arrived = true;
        Talk(SAY_BLOODVENOM);
        Talk(SAY_BLOODVENOM_ANNOUNCE);

        // Not within the end of his movement
        scheduler.Schedule(1ms, GROUP_ALTAR, [this](TaskContext /*context*/)
        {
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveIdle();
            me->SetFacingTo(altarPos.GetOrientation());
            DoCastSelf(SPELL_BLOODVENOM);
        });
        scheduler.Schedule(3s, GROUP_ALTAR, [this](TaskContext /*context*/)
        {
            CallTendrils();
        });
        scheduler.Schedule(1s, GROUP_ALTAR, [this](TaskContext context)
        {
            if (!_clouds.empty())
                if (Creature* cloud = ObjectAccessor::GetCreature(*me,
                    Acore::Containers::SelectRandomContainerElement(_clouds)))
                    cloud->CastSpell(me, SPELL_ALTAR_MISSILE, true);

            if (context.GetRepeatCounter() < 14)
                context.Repeat();
        });
        scheduler.Schedule(3s + BLOODVENOM_TIME, GROUP_ALTAR, [this](TaskContext /*context*/)
        {
            LeaveAltar();
        });
    }

    void CallTendrils()
    {
        std::vector<Player*> found = GetPlayers(me, 80.0f);
        Acore::Containers::RandomResize(found, _bots ? TENDRILS_BOTS : TENDRILS_PEOPLE);
        for (Player const* player : found)
            if (Creature* tendril = me->SummonCreature(NPC_BLOODVENOM, altarPos, TEMPSUMMON_TIMED_DESPAWN, 12000))
            {
                tendril->CastSpell(me, SPELL_BLOODVENOM_BEAM, true);
                tendril->AI()->SetGUID(player->GetGUID());
            }
    }

    // The venom has used him up: for a while he stands there and takes more damage
    void LeaveAltar()
    {
        summons.DespawnEntry(NPC_BLOODVENOM);
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_BLOODVENOM_BEAM);
        Talk(SAY_EXHAUSTED);
        me->GetMotionMaster()->MoveJump(withdrawPos, 20.0f, 8.0f);
        scheduler.Schedule(1500ms, GROUP_ALTAR, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_VENOM_WITHDRAWAL, true);
        });
        scheduler.Schedule(1500ms + EXHAUSTED_TIME, GROUP_ALTAR, [this](TaskContext /*context*/)
        {
            me->RemoveAurasDueToSpell(SPELL_VENOM_WITHDRAWAL);
            _atAltar = false;
            me->SetReactState(REACT_AGGRESSIVE);
            StartHumanForm();
        });
    }

    std::vector<VenomSpot> _venom;
    std::vector<Walker> _walkers;
    GuidVector _clouds;
    ZgToxicLink _link;
    bool _bots = false;
    bool _atAltar = false;
    bool _arrived = false;
};

// 52197 - Pool of Acrid Tears, 52320 - the pool of a Venomguard Destroyer: they grow, and who stands in them is hurt
struct npc_acrid_pool_zg859 : public ZgHazardAI
{
    explicit npc_acrid_pool_zg859(Creature* creature) : ZgHazardAI(creature) { }

    void InitializeAI() override
    {
        _scale = me->GetObjectScale();
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            // From 3 to 8 yards within twenty seconds
            float const grown = std::min(1.0f, float(context.GetRepeatCounter()) / 20.0f);
            float const radius = 3.0f + 5.0f * grown;
            me->SetObjectScale(_scale * (1.0f + 1.5f * grown));
            HitPlayers(me, SPELL_POOL_DAMAGE, [this, radius](Player const* player)
            {
                return IsOnSpot(*player, *me, radius);
            });
            context.Repeat();
        });
    }

private:
    float _scale = 1.0f;
};

// 52525 - Bloodvenom: follows one player as long as the priest feeds it
struct npc_venoxis_bloodvenom_zg859 : public ZgHazardAI
{
    explicit npc_venoxis_bloodvenom_zg859(Creature* creature) : ZgHazardAI(creature) { }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _target = guid;
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            Follow();
            // Bots do not run away from it: they feel it only every second time
            bool const botsToo = context.GetRepeatCounter() % 2 == 0;
            HitPlayers(me, SPELL_BLOODVENOM_DAMAGE, [this, botsToo](Player const* player)
            {
                return player->GetExactDist(me) < BLOODVENOM_RADIUS && (botsToo || !IsBotPlayer(player));
            });
            context.Repeat();
        });
    }

private:
    void Follow()
    {
        Player* player = ObjectAccessor::GetPlayer(*me, _target);
        if (!player || !player->IsAlive())
        {
            _follows = false;
            player = SelectRandomPlayer(me, 80.0f);
            _target = player ? player->GetGUID() : ObjectGuid::Empty;
            if (!player)
            {
                me->GetMotionMaster()->Clear();
                return;
            }
        }

        if (_follows)
            return;

        _follows = true;
        me->GetMotionMaster()->MoveFollow(player, 0.0f, 0.0f);
    }

    ObjectGuid _target;
    bool _follows = false;
};

// 52302 - Venomous Effusion: walks the way of the maze; the boss lets the venom grow behind it
struct npc_venoxis_walker_zg859 : public ZgHazardAI
{
    explicit npc_venoxis_walker_zg859(Creature* creature) : ZgHazardAI(creature) { }
};
}

void AddSC_boss_venoxis_zg859()
{
    using namespace ZulGurubCata;
    RegisterZulGurubCataCreatureAI(boss_venoxis_zg859);
    RegisterZulGurubCataCreatureAI(npc_acrid_pool_zg859);
    RegisterZulGurubCataCreatureAI(npc_venoxis_bloodvenom_zg859);
    RegisterZulGurubCataCreatureAI(npc_venoxis_walker_zg859);
}
