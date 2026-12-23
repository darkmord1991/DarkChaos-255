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
 * The Order of the Cloud Serpent (map 870, the Arboretum in the Jade Forest), faction 1271, level 230.
 * Quests, spawns and SmartAI come from the world database; here is what MoP ran from scenes, vehicles and areatriggers.
 *
 *   npc_order_instructor_tong        58225              30138   gives a lost serpent egg again
 *   npc_order_instructor_skythorn    58228              30142   the egg hatches
 *   npc_order_newborn_hatchling      58324 58325 58326  30142   egg, broken egg, hatchling
 *   npc_order_instructor_windblade   58420              30143 30144 30145 30187 30152   starts the flights again, too
 *   npc_order_course_marker          58426 58438 58530  30144 30187 30152   rings, checkpoints and finish line in turn
 *   npc_order_windblade_flight       58444              30145   Instructor Windblade flies ahead
 *   npc_order_hatchling              58384 58385 58386          the hatchling that follows its owner
 *   npc_order_ball_target            58395              30151   where the ball comes down
 *   npc_order_injured_hatchling      58416              30148   any First Aid bandage counts
 *   spell_order_throw_ball           110557             30151
 *
 * Nothing here keeps state between two flights: a marker knows its place in the course and goes when the player is
 * gone, dead or without the quest. The course goes on from the quest's own counter, so talking to Windblade again is
 * enough.
 */

#include "Chat.h"
#include "Creature.h"
#include "CreatureScript.h"
#include "DataMap.h"
#include "GameObject.h"
#include "GossipDef.h"
#include "Group.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PlayerScript.h"
#include "QuestDef.h"
#include "ReputationMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "WorldPacket.h"
#include "WorldSession.h"
#include "../pandaria_script_helpers.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace DCPandaria
{
namespace
{
enum OrderQuests
{
    QUEST_CHOOSING_THE_ONE          = 30138,
    QUEST_ITS_A                     = 30142,
    QUEST_GROW_LIKE_WEEDS           = 30143,
    QUEST_RING_ROUND_UP             = 30144,
    QUEST_FULL_SPEED_AHEAD          = 30145,
    QUEST_JUST_A_FLESH_WOUND        = 30148,
    QUEST_CATCH                     = 30151,
    QUEST_SKY_RACE                  = 30152,
    QUEST_FEEDING_TIME              = 30156,
    QUEST_IN_DUE_COURSE             = 30187
};

enum OrderCreatures
{
    NPC_EGG_HATCHED_CREDIT          = 58315,
    NPC_HATCHLING_FED_CREDIT        = 58351,
    NPC_BALL_TARGET                 = 58395,
    NPC_BANDAGE_CREDIT              = 58417,
    NPC_CLOUD_RING                  = 58426,
    NPC_CHECKPOINT                  = 58438,
    NPC_WINDBLADE_FLIGHT            = 58444,
    NPC_FINISH_LINE                 = 58530,
    NPC_WINDBLADE_SCENE             = 58572,
    NPC_YOUR_HATCHLING              = 65669,
    NPC_YOUR_CLOUD_SERPENT          = 65672
};

enum OrderMisc
{
    FACTION_ORDER_CLOUD_SERPENT     = 1271,
    SPELL_FEED_HATCHLING            = 110455,
    SPELL_BALL_IN_FLIGHT            = 110558,
    GO_LEATHER_BALL                 = 509929,

    AREA_ARBORETUM                  = 5931,
    AREA_WINDWARD_ISLE              = 11066,     // MoP's 6012

    // the texts of the options are in gossip_menu_option under the instructor's entry
    MENU_TONG                       = 58225,
    MENU_SKYTHORN                   = 58228,
    MENU_WINDBLADE                  = 58420,
    MENU_WINDBLADE_SERPENT          = 13422,

    ACTION_EGG                      = GOSSIP_ACTION_INFO_DEF + 1,       // + the place in SERPENTS
    ACTION_HATCH                    = GOSSIP_ACTION_INFO_DEF + 10,
    ACTION_SERPENT                  = GOSSIP_ACTION_INFO_DEF + 11,
    ACTION_FLY                      = GOSSIP_ACTION_INFO_DEF + 12
};

// One row per colour. Which one is a player's is told by the Rider's Journey quest (30139-30141) they turned in.
struct OrderSerpent
{
    uint32 JourneyQuest;
    uint32 EggItem;
    uint32 EggObject;
    uint32 BrokenEggObject;
    uint32 Newborn;
    uint32 Companion;
    uint32 MountSpell;
    uint32 GrownDisplay;
};

constexpr std::array<OrderSerpent, 3> SERPENTS =
{{
    { 30139, 78962, 210239, 214832, 58324, 58384, 300861, 500861 },     // blue egg, azure
    { 30140, 78960, 210240, 214831, 58325, 58385, 300866, 500866 },     // green egg, jade
    { 30141, 78961, 210238, 214834, 58326, 58386, 300864, 500864 },     // yellow egg, golden
}};

OrderSerpent const* FindSerpent(Player* player)
{
    for (OrderSerpent const& serpent : SERPENTS)
        if (player->GetQuestRewardStatus(serpent.JourneyQuest))
            return &serpent;

    return nullptr;
}

bool IsFlying(Player* player, uint32 quest)
{
    return player->GetQuestStatus(quest) == QUEST_STATUS_INCOMPLETE;
}

// The marker or the instructor that leads this player at the moment, and the hatchling that follows them.
struct OrderPlayerState : public DataMap::Base
{
    ObjectGuid Guide;
    ObjectGuid Hatchling;
};

constexpr char const* ORDER_STATE_KEY = "dc_order_of_the_cloud_serpent";

void DismissSummon(Player* player, ObjectGuid& guid)
{
    if (guid)
        if (Creature* summon = ObjectAccessor::GetCreature(*player, guid))
            summon->DespawnOrUnsummon();

    guid.Clear();
}

// -------------------------------------------------------------------------------------------------------------------
// Flight training 30144 and 30187, the Sky Race 30152
// -------------------------------------------------------------------------------------------------------------------
struct CoursePoint
{
    uint32 Entry;
    float X;
    float Y;
    float Z;
};

// The places are those of the 5.4.8 databases (tcmaster, skyfire). Heights: theirs where they have one that is clear of
// the 870 terrain, else 25 yards and more above it.
constexpr std::array<CoursePoint, 6> RING_COURSE =
{{
    { NPC_CLOUD_RING, 1439.0f, -2663.0f, 265.0f },
    { NPC_CLOUD_RING, 1085.0f, -2792.0f, 258.0f },
    { NPC_CLOUD_RING, 1138.0f, -3128.0f, 122.0f },
    { NPC_CLOUD_RING, 2340.0f, -3282.0f, 113.0f },
    { NPC_CLOUD_RING, 2533.0f, -2928.0f, 106.0f },
    { NPC_CLOUD_RING, 2098.0f, -2667.0f, 158.0f },
}};

constexpr std::array<CoursePoint, 10> TRAINING_COURSE =
{{
    { NPC_CHECKPOINT, 1597.0f, -2535.0f, 190.0f },
    { NPC_CHECKPOINT, 1200.0f, -2588.0f, 185.0f },
    { NPC_CHECKPOINT,  973.0f, -2812.0f, 100.0f },
    { NPC_CHECKPOINT, 1481.0f, -3515.0f,  70.0f },
    { NPC_CHECKPOINT, 1866.0f, -3457.0f,  70.0f },
    { NPC_CHECKPOINT, 2168.0f, -3308.0f,  75.0f },
    { NPC_CHECKPOINT, 2404.0f, -3168.0f,  90.0f },
    { NPC_CHECKPOINT, 2561.0f, -3006.0f, 135.0f },
    { NPC_CHECKPOINT, 2573.0f, -2659.0f,  80.0f },
    { NPC_CHECKPOINT, 2383.0f, -2621.0f,  80.0f },
}};

constexpr std::array<CoursePoint, 11> RACE_COURSE =
{{
    { NPC_CHECKPOINT, 1485.0f, -2653.0f, 265.0f },
    { NPC_CHECKPOINT, 1111.0f, -2877.0f, 250.0f },
    { NPC_CHECKPOINT, 1192.0f, -2784.0f, 161.0f },
    { NPC_CHECKPOINT, 1205.0f, -2921.0f, 210.0f },
    { NPC_CHECKPOINT, 1254.0f, -3176.0f, 150.0f },
    { NPC_CHECKPOINT, 1684.0f, -3201.0f, 165.0f },
    { NPC_CHECKPOINT, 1989.0f, -3170.0f, 110.0f },
    { NPC_CHECKPOINT, 2519.0f, -2809.0f,  90.0f },
    { NPC_CHECKPOINT, 2213.0f, -2697.0f,  90.0f },
    { NPC_CHECKPOINT, 1827.0f, -2747.0f, 110.0f },
    { NPC_FINISH_LINE, 1492.3f, -2628.85f, 248.0f },
}};

struct Course
{
    CoursePoint const* Points;
    std::size_t Size;
};

Course GetCourse(uint32 quest)
{
    switch (quest)
    {
        case QUEST_RING_ROUND_UP:
            return { RING_COURSE.data(), RING_COURSE.size() };
        case QUEST_IN_DUE_COURSE:
            return { TRAINING_COURSE.data(), TRAINING_COURSE.size() };
        case QUEST_SKY_RACE:
            return { RACE_COURSE.data(), RACE_COURSE.size() };
        default:
            return { nullptr, 0 };
    }
}

// The arrow of the minimap: the next marker is often further away than the client draws.
void SendCoursePointOfInterest(Player* player, CoursePoint const& point)
{
    std::string const name = "Next checkpoint";
    WorldPacket data(SMSG_GOSSIP_POI, 4 + 4 + 4 + 4 + 4 + name.size() + 1);
    data << uint32(99);
    data << float(point.X);
    data << float(point.Y);
    data << uint32(ICON_POI_REDFLAG);
    data << uint32(0);
    data << name;
    player->SendDirectMessage(&data);
}

bool SummonCourseMarker(Player* player, uint32 quest, std::size_t index);

constexpr Milliseconds COURSE_CHECK_INTERVAL = 100ms;
constexpr uint32 COURSE_MARKER_LIFETIME = 5 * MINUTE * IN_MILLISECONDS;
constexpr float COURSE_MARKER_RADIUS = 18.0f;
}

struct npc_order_course_marker : public ScriptedAI
{
    npc_order_course_marker(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
        me->SetVisibilityDistanceOverride(VisibilityDistanceType::Gigantic);
    }

    void Start(ObjectGuid player, uint32 quest, std::size_t index)
    {
        _player = player;
        _quest = quest;
        _index = index;
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }
    void AttackStart(Unit* /*who*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _timer += Milliseconds(diff);
        if (_done || _timer < COURSE_CHECK_INTERVAL)
            return;

        _timer = 0ms;
        Player* player = ObjectAccessor::GetPlayer(*me, _player);
        if (!player || !player->IsAlive() || player->GetQuestStatus(_quest) != QUEST_STATUS_INCOMPLETE)
        {
            _done = true;
            me->DespawnOrUnsummon();
            return;
        }

        if (!HasPassed(player))
            return;

        // The credit may finish the quest; the next marker is only for a course that goes on.
        _done = true;
        player->KilledMonsterCredit(me->GetEntry());
        if (player->GetQuestStatus(_quest) == QUEST_STATUS_INCOMPLETE)
            SummonCourseMarker(player, _quest, _index + 1);

        me->DespawnOrUnsummon(300ms);
    }

private:
    // At 28 yards a second a player can be on either side of the marker in two checks: the way between them counts.
    bool HasPassed(Player* player)
    {
        Position const now = player->GetPosition();
        Position const before = _hasLast ? _last : now;
        _last = now;
        _hasLast = true;

        float const dx = now.GetPositionX() - before.GetPositionX();
        float const dy = now.GetPositionY() - before.GetPositionY();
        float const dz = now.GetPositionZ() - before.GetPositionZ();
        float const length = dx * dx + dy * dy + dz * dz;
        float part = 1.0f;
        if (length > 0.01f && length < 100.0f * 100.0f)
            part = std::clamp(((me->GetPositionX() - before.GetPositionX()) * dx
                + (me->GetPositionY() - before.GetPositionY()) * dy
                + (me->GetPositionZ() - before.GetPositionZ()) * dz) / length, 0.0f, 1.0f);

        return me->GetExactDist(before.GetPositionX() + dx * part, before.GetPositionY() + dy * part,
            before.GetPositionZ() + dz * part) <= COURSE_MARKER_RADIUS;
    }

    ObjectGuid _player;
    Position _last;
    Milliseconds _timer = 0ms;
    std::size_t _index = 0;
    uint32 _quest = 0;
    bool _hasLast = false;
    bool _done = false;
};

namespace
{
bool SummonCourseMarker(Player* player, uint32 quest, std::size_t index)
{
    Course const course = GetCourse(quest);
    if (index >= course.Size)
        return false;

    CoursePoint const& point = course.Points[index];
    Position const position(point.X, point.Y, point.Z, player->GetAngle(point.X, point.Y));
    TempSummon* marker = player->SummonCreature(point.Entry, position, TEMPSUMMON_TIMED_DESPAWN,
        COURSE_MARKER_LIFETIME, 0, nullptr, true);
    if (!marker)
        return false;

    // Active: its AI has to run, and to end, while the player is still hundreds of yards away or gone.
    marker->setActive(true);
    if (npc_order_course_marker* ai = dynamic_cast<npc_order_course_marker*>(marker->AI()))
        ai->Start(player->GetGUID(), quest, index);

    player->CustomData.GetDefault<OrderPlayerState>(ORDER_STATE_KEY)->Guide = marker->GetGUID();
    SendCoursePointOfInterest(player, point);
    return true;
}

void MountSerpent(Player* player)
{
    OrderSerpent const* serpent = FindSerpent(player);
    if (!serpent || player->HasAura(serpent->MountSpell))
        return;

    player->RemoveAurasByType(SPELL_AURA_MOUNTED);
    player->CastSpell(player, serpent->MountSpell, true);
}

// The flight quest the player has open, or 0.
uint32 FindOpenFlight(Player* player)
{
    for (uint32 quest : { uint32(QUEST_RING_ROUND_UP), uint32(QUEST_FULL_SPEED_AHEAD), uint32(QUEST_IN_DUE_COURSE),
        uint32(QUEST_SKY_RACE) })
        if (IsFlying(player, quest))
            return quest;

    return 0;
}

// Player::KilledMonsterCredit gives nothing to a member of a raid group. Says so, instead of a course without an end.
bool IsBlockedByRaidGroup(Player* player, uint32 quest)
{
    Group const* group = player->GetGroup();
    Quest const* info = sObjectMgr->GetQuestTemplate(quest);
    if (!group || !group->isRaidGroup() || !info || info->IsAllowedInRaid(player->GetMap()->GetDifficulty()))
        return false;

    ChatHandler(player->GetSession()).SendSysMessage("This quest does not count while you are in a raid group.");
    return true;
}

void StartFlight(Player* player, Creature* windblade, uint32 quest)
{
    if (IsBlockedByRaidGroup(player, quest))
        return;

    OrderPlayerState* state = player->CustomData.GetDefault<OrderPlayerState>(ORDER_STATE_KEY);
    DismissSummon(player, state->Guide);
    MountSerpent(player);
    SayIfText(windblade, 0, player);

    if (quest == QUEST_FULL_SPEED_AHEAD)
    {
        if (TempSummon* guide = player->SummonCreature(NPC_WINDBLADE_FLIGHT, windblade->GetPosition(),
            TEMPSUMMON_TIMED_DESPAWN, COURSE_MARKER_LIFETIME, 0, nullptr, true))
        {
            guide->setActive(true);
            state->Guide = guide->GetGUID();
        }

        return;
    }

    // The quest's own counter says how far the player came before.
    Course const course = GetCourse(quest);
    std::size_t index = 0;
    if (course.Size)
        index = player->GetReqKillOrCastCurrentCount(quest, course.Points[0].Entry);

    SummonCourseMarker(player, quest, std::min(index, course.Size - 1));
}

// 30145: once around the spires north-west of the Arboretum (skyfire's path), and back to the ridge
constexpr std::array<std::array<float, 3>, 10> WINDBLADE_PATH =
{{
    {{ 1700.0f, -2560.0f, 215.0f }},
    {{ 1908.0f, -2361.0f, 292.0f }},
    {{ 1940.0f, -2325.0f, 288.0f }},
    {{ 2011.0f, -2286.0f, 284.0f }},
    {{ 1997.0f, -2197.0f, 284.0f }},
    {{ 1893.0f, -2216.0f, 280.0f }},
    {{ 1842.0f, -2267.0f, 290.0f }},
    {{ 1825.0f, -2340.0f, 330.0f }},
    {{ 1876.0f, -2389.0f, 300.0f }},
    {{ 1652.0f, -2612.0f, 178.0f }},
}};

// 21 yards a second, the player's serpent makes 28
constexpr float WINDBLADE_SPEED_RATE = 3.0f;
}

struct npc_order_windblade_flight : public ScriptedAI
{
    npc_order_windblade_flight(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (!summoner || !summoner->IsPlayer())
        {
            me->DespawnOrUnsummon();
            return;
        }

        _player = summoner->GetGUID();
        me->SetVisibilityDistanceOverride(VisibilityDistanceType::Gigantic);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
        me->Mount(SERPENTS[2].GrownDisplay);
        me->SetSpeed(MOVE_FLIGHT, WINDBLADE_SPEED_RATE, true);
        me->SetSpeed(MOVE_RUN, WINDBLADE_SPEED_RATE, true);
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_done || _timer < 500)
            return;

        _elapsed += _timer;
        _timer = 0;
        Player* player = ObjectAccessor::GetPlayer(*me, _player);
        if (!player || !player->IsAlive() || !IsFlying(player, QUEST_FULL_SPEED_AHEAD))
        {
            _done = true;
            me->DespawnOrUnsummon();
            return;
        }

        if (!_started)
        {
            if (_elapsed < 3000)
                return;

            _started = true;
            Movement::PointsArray path;
            path.push_back(G3D::Vector3(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ()));
            for (std::array<float, 3> const& point : WINDBLADE_PATH)
                path.push_back(G3D::Vector3(point[0], point[1], point[2]));

            me->GetMotionMaster()->MoveSplinePath(&path, FORCED_MOVEMENT_FLY);
            return;
        }

        // How long the player has kept up; the end of the path alone is not enough.
        ++_checks;
        if (me->IsWithinDist(player, 180.0f))
            ++_near;

        if (!me->movespline->Finalized() || _elapsed < 6000)
            return;

        // At the end she waits: the course counts for whoever followed her for the better part of it.
        if (_near * 2 < _checks)
        {
            _done = true;
            me->DespawnOrUnsummon();
            return;
        }

        if (!me->IsWithinDist(player, 60.0f))
        {
            --_checks;
            return;
        }

        _done = true;
        player->KilledMonsterCredit(NPC_WINDBLADE_FLIGHT);
        me->DespawnOrUnsummon(3s);
    }

private:
    ObjectGuid _player;
    uint32 _timer = 0;
    uint32 _elapsed = 0;
    uint32 _checks = 0;
    uint32 _near = 0;
    bool _started = false;
    bool _done = false;
};

// -------------------------------------------------------------------------------------------------------------------
// 30142 It's A...: the egg rocks, breaks, and the hatchling sits in the shells
// -------------------------------------------------------------------------------------------------------------------
struct npc_order_newborn_hatchling : public ScriptedAI
{
    npc_order_newborn_hatchling(Creature* creature) : ScriptedAI(creature) { }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (!summoner || !summoner->IsPlayer())
        {
            me->DespawnOrUnsummon();
            return;
        }

        _player = summoner->GetGUID();
        for (OrderSerpent const& serpent : SERPENTS)
            if (serpent.Newborn == me->GetEntry())
                _serpent = &serpent;

        me->SetReactState(REACT_PASSIVE);
        me->SetObjectScale(0.5f);
        me->SetVisible(false);
        _egg = PutDown(_serpent ? _serpent->EggObject : 0);

        _scheduler.Schedule(6s, [this](TaskContext /*context*/)
        {
            if (GameObject* egg = me->GetMap()->GetGameObject(_egg))
                egg->Delete();

            PutDown(_serpent ? _serpent->BrokenEggObject : 0);
            me->SetVisible(true);
            me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
        }).Schedule(8s, [this](TaskContext /*context*/)
        {
            // From wherever the player stands by now: the egg has hatched.
            Player* player = ObjectAccessor::GetPlayer(*me, _player);
            if (player && player->GetQuestStatus(QUEST_ITS_A) == QUEST_STATUS_INCOMPLETE)
                player->KilledMonsterCredit(NPC_EGG_HATCHED_CREDIT);
        }).Schedule(25s, [this](TaskContext /*context*/)
        {
            me->DespawnOrUnsummon();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    // The object goes with the hatchling: a summoned creature takes its gameobjects along.
    ObjectGuid PutDown(uint32 entry)
    {
        if (!entry)
            return ObjectGuid::Empty;

        GameObject* object = me->SummonGameObject(entry, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(),
            me->GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f, 30);
        return object ? object->GetGUID() : ObjectGuid::Empty;
    }

    TaskScheduler _scheduler;
    ObjectGuid _player;
    ObjectGuid _egg;
    OrderSerpent const* _serpent = nullptr;
};

// -------------------------------------------------------------------------------------------------------------------
// The hatchling that follows its owner in the Arboretum and on the Windward Isle, and grows with the order's trust
// -------------------------------------------------------------------------------------------------------------------
namespace
{
bool IsOrderLand(uint32 area)
{
    return area == AREA_ARBORETUM || area == AREA_WINDWARD_ISLE;
}

float HatchlingScale(Player* player)
{
    switch (player->GetReputationRank(FACTION_ORDER_CLOUD_SERPENT))
    {
        case REP_FRIENDLY:
            return 0.65f;
        case REP_HONORED:
            return 0.8f;
        case REP_REVERED:
        case REP_EXALTED:
            return 1.0f;
        default:
            return 0.5f;
    }
}

constexpr float GROWN_SERPENT_SCALE = 0.6f;
constexpr float HATCHLING_LEASH = 60.0f;
}

struct npc_order_hatchling : public ScriptedAI
{
    npc_order_hatchling(Creature* creature) : ScriptedAI(creature) { }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner ? summoner->ToPlayer() : nullptr;
        if (!player)
        {
            me->DespawnOrUnsummon();
            return;
        }

        _player = player->GetGUID();
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
        Grow(player);
        me->GetMotionMaster()->MoveFollow(player, PET_FOLLOW_DIST, PET_FOLLOW_ANGLE);
    }

    // 30156 Feeding Time; the spell's conditions let it hit only the order's hatchlings
    void SpellHit(Unit* caster, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_FEED_HATCHLING || !caster || caster->GetGUID() != _player)
            return;

        Player* player = caster->ToPlayer();
        if (!player || player->GetQuestStatus(QUEST_FEEDING_TIME) != QUEST_STATUS_INCOMPLETE)
            return;

        me->HandleEmoteCommand(EMOTE_ONESHOT_EAT);
        player->KilledMonsterCredit(NPC_HATCHLING_FED_CREDIT);
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 1500)
            return;

        _timer = 0;
        Player* player = ObjectAccessor::GetPlayer(*me, _player);
        if (!player || !player->IsAlive() || !IsOrderLand(player->GetAreaId()))
        {
            me->DespawnOrUnsummon();
            return;
        }

        Grow(player);
        if (me->IsWithinDist(player, HATCHLING_LEASH))
            return;

        me->NearTeleportTo(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
            player->GetOrientation());
        me->GetMotionMaster()->MoveFollow(player, PET_FOLLOW_DIST, PET_FOLLOW_ANGLE);
    }

private:
    void Grow(Player* player)
    {
        OrderSerpent const* serpent = FindSerpent(player);
        bool const grown = serpent && player->GetQuestRewardStatus(QUEST_GROW_LIKE_WEEDS);
        float const scale = grown ? GROWN_SERPENT_SCALE : HatchlingScale(player);
        if (std::fabs(scale - _scale) < 0.01f && grown == _grown)
            return;

        if (grown)
            me->SetDisplayId(serpent->GrownDisplay);

        me->SetObjectScale(scale);
        _scale = scale;
        _grown = grown;
    }

    ObjectGuid _player;
    uint32 _timer = 0;
    float _scale = 0.0f;
    bool _grown = false;
};

namespace
{
void CallHatchling(Player* player)
{
    if (!player->IsAlive() || player->IsInFlight() || !player->IsInWorld())
        return;

    OrderSerpent const* serpent = FindSerpent(player);
    if (!serpent || !player->GetQuestRewardStatus(QUEST_ITS_A))
        return;

    OrderPlayerState* state = player->CustomData.GetDefault<OrderPlayerState>(ORDER_STATE_KEY);
    if (state->Hatchling && ObjectAccessor::GetCreature(*player, state->Hatchling))
        return;

    Position const place = player->GetFirstCollisionPosition(PET_FOLLOW_DIST, PET_FOLLOW_ANGLE);
    if (TempSummon* hatchling = player->SummonCreature(serpent->Companion, place, TEMPSUMMON_MANUAL_DESPAWN, 0, 0,
        nullptr, true))
        state->Hatchling = hatchling->GetGUID();
}
}

class order_of_the_cloud_serpent_player : public PlayerScript
{
public:
    order_of_the_cloud_serpent_player() : PlayerScript("order_of_the_cloud_serpent_player",
        { PLAYERHOOK_ON_UPDATE_AREA, PLAYERHOOK_ON_PLAYER_COMPLETE_QUEST }) { }

    void OnPlayerUpdateArea(Player* player, uint32 /*oldArea*/, uint32 newArea) override
    {
        if (IsOrderLand(newArea) && !IsBot(player))
            CallHatchling(player);
    }

    void OnPlayerCompleteQuest(Player* player, Quest const* quest) override
    {
        if (quest && quest->GetQuestId() == QUEST_ITS_A && IsOrderLand(player->GetAreaId()) && !IsBot(player))
            CallHatchling(player);
    }

private:
    static bool IsBot(Player* player)
    {
        return !player->GetSession() || player->GetSession()->IsBot();
    }
};

// -------------------------------------------------------------------------------------------------------------------
// 30151 Catch!: the hatchling throws the ball back, the player has to be where it comes down
// -------------------------------------------------------------------------------------------------------------------
namespace
{
Creature* FindPlaymate(Player* player)
{
    if (OrderPlayerState* state = player->CustomData.Get<OrderPlayerState>(ORDER_STATE_KEY))
        if (Creature* hatchling = ObjectAccessor::GetCreature(*player, state->Hatchling))
            if (hatchling->IsWithinDist(player, 60.0f))
                return hatchling;

    for (uint32 entry : { uint32(NPC_YOUR_HATCHLING), uint32(NPC_YOUR_CLOUD_SERPENT) })
        if (Creature* hatchling = player->FindNearestCreature(entry, 40.0f))
            if (player->CanSeeOrDetect(hatchling))
                return hatchling;

    return nullptr;
}

constexpr float BALL_SPEED = 5.0f;                                       // spell 110558
constexpr float BALL_CATCH_RADIUS = 3.5f;

bool ThrowBall(Player* player)
{
    Creature* hatchling = FindPlaymate(player);
    if (!hatchling)
        return false;

    Position const place = player->GetFirstCollisionPosition(frand(8.0f, 14.0f), frand(0.0f, 2.0f * float(M_PI)));
    if (!player->SummonCreature(NPC_BALL_TARGET, place, TEMPSUMMON_TIMED_DESPAWN, 20 * IN_MILLISECONDS, 0,
        nullptr, true))
        return false;

    hatchling->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED);
    hatchling->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_BALL_IN_FLIGHT, true);
    return true;
}
}

struct npc_order_ball_target : public ScriptedAI
{
    npc_order_ball_target(Creature* creature) : ScriptedAI(creature) { }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner ? summoner->ToPlayer() : nullptr;
        if (!player)
        {
            me->DespawnOrUnsummon();
            return;
        }

        _player = player->GetGUID();
        Creature* hatchling = FindPlaymate(player);
        float const distance = hatchling ? me->GetDistance(hatchling) : 10.0f;
        _landsAt = std::clamp(uint32(distance / BALL_SPEED * IN_MILLISECONDS), 1000u, 6000u);
    }

    void UpdateAI(uint32 diff) override
    {
        _elapsed += diff;
        if (_done || _elapsed < _landsAt)
            return;

        Player* player = ObjectAccessor::GetPlayer(*me, _player);
        if (!player || player->GetQuestStatus(QUEST_CATCH) != QUEST_STATUS_INCOMPLETE)
        {
            _done = true;
            me->DespawnOrUnsummon();
            return;
        }

        if (player->IsAlive() && me->IsWithinDist(player, BALL_CATCH_RADIUS))
        {
            _done = true;
            player->KilledMonsterCredit(NPC_BALL_TARGET);
            if (player->GetQuestStatus(QUEST_CATCH) == QUEST_STATUS_INCOMPLETE)
                ThrowBall(player);

            me->DespawnOrUnsummon();
            return;
        }

        // Missed: the ball lies there for five seconds and can still be fetched; then the item starts it again.
        if (!_onGround)
        {
            _onGround = true;
            me->SummonGameObject(GO_LEATHER_BALL, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 10);
        }

        if (_elapsed > _landsAt + 5000)
        {
            _done = true;
            me->DespawnOrUnsummon();
        }
    }

private:
    ObjectGuid _player;
    uint32 _elapsed = 0;
    uint32 _landsAt = 2000;
    bool _onGround = false;
    bool _done = false;
};

// 110557 - Throw Ball (item 79043)
class spell_order_throw_ball : public SpellScript
{
    PrepareSpellScript(spell_order_throw_ball);

    SpellCastResult CheckPlaymate()
    {
        Player* player = GetCaster()->ToPlayer();
        if (!player || player->GetQuestStatus(QUEST_CATCH) != QUEST_STATUS_INCOMPLETE || !FindPlaymate(player))
            return SPELL_FAILED_NOT_HERE;

        if (IsBlockedByRaidGroup(player, QUEST_CATCH))
            return SPELL_FAILED_DONT_REPORT;

        // One ball: not while the last one is still in play
        if (HasOwnSummonNear(player, NPC_BALL_TARGET, 60.0f))
            return SPELL_FAILED_NOT_READY;

        return SPELL_CAST_OK;
    }

    // The two spells it triggers throw from the player; here the hatchling throws.
    void HandleTrigger(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void HandleAfterCast()
    {
        if (Player* player = GetCaster()->ToPlayer())
            ThrowBall(player);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_order_throw_ball::CheckPlaymate);
        OnEffectLaunch += SpellEffectFn(spell_order_throw_ball::HandleTrigger, EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
        OnEffectLaunch += SpellEffectFn(spell_order_throw_ball::HandleTrigger, EFFECT_2, SPELL_EFFECT_TRIGGER_SPELL);
        OnEffectLaunchTarget += SpellEffectFn(spell_order_throw_ball::HandleTrigger, EFFECT_1,
            SPELL_EFFECT_TRIGGER_SPELL);
        OnEffectLaunchTarget += SpellEffectFn(spell_order_throw_ball::HandleTrigger, EFFECT_2,
            SPELL_EFFECT_TRIGGER_SPELL);
        AfterCast += SpellCastFn(spell_order_throw_ball::HandleAfterCast);
    }
};

// -------------------------------------------------------------------------------------------------------------------
// 30148 Just a Flesh Wound: MoP names the two Windwool bandages; here every First Aid bandage counts
// -------------------------------------------------------------------------------------------------------------------
struct npc_order_injured_hatchling : public ScriptedAI
{
    npc_order_injured_hatchling(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetRegeneratingHealth(false);
        me->SetHealth(me->CountPctFromMaxHealth(35));
        _bandaged = false;
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void SpellHit(Unit* caster, SpellInfo const* spell) override
    {
        if (_bandaged || !caster || spell->Mechanic != MECHANIC_BANDAGE)
            return;

        Player* player = caster->ToPlayer();
        if (!player || player->GetQuestStatus(QUEST_JUST_A_FLESH_WOUND) != QUEST_STATUS_INCOMPLETE)
            return;

        _bandaged = true;
        player->KilledMonsterCredit(NPC_BANDAGE_CREDIT);
        me->DespawnOrUnsummon(4s, 60s);
    }

private:
    bool _bandaged = false;
};

// -------------------------------------------------------------------------------------------------------------------
// The instructors
// -------------------------------------------------------------------------------------------------------------------

// Instructor Tong 58225: the egg is a quest reward the player can throw away
class npc_order_instructor_tong : public CreatureScript
{
public:
    npc_order_instructor_tong() : CreatureScript("npc_order_instructor_tong") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (NeedsEgg(player))
            for (std::size_t i = 0; i < SERPENTS.size(); ++i)
                AddGossipItemFor(player, MENU_TONG, uint32(i), GOSSIP_SENDER_MAIN, ACTION_EGG + uint32(i));

        SendGossipMenuWithQuests(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* /*creature*/, uint32 /*sender*/, uint32 action) override
    {
        CloseGossipMenuFor(player);
        std::size_t const index = action - ACTION_EGG;
        if (action >= ACTION_EGG && index < SERPENTS.size() && NeedsEgg(player))
            player->AddItem(SERPENTS[index].EggItem, 1);

        return true;
    }

private:
    static bool NeedsEgg(Player* player)
    {
        if (!player->GetQuestRewardStatus(QUEST_CHOOSING_THE_ONE) || FindSerpent(player))
            return false;

        return std::none_of(SERPENTS.begin(), SERPENTS.end(), [player](OrderSerpent const& serpent)
        {
            return player->HasItemCount(serpent.EggItem, 1, true);
        });
    }
};

// Instructor Skythorn 58228
class npc_order_instructor_skythorn : public CreatureScript
{
public:
    npc_order_instructor_skythorn() : CreatureScript("npc_order_instructor_skythorn") { }

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_ITS_A)
            HatchEgg(player, creature);

        return false;
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (player->GetQuestStatus(QUEST_ITS_A) == QUEST_STATUS_INCOMPLETE && !IsHatching(player))
            AddGossipItemFor(player, MENU_SKYTHORN, 0, GOSSIP_SENDER_MAIN, ACTION_HATCH);

        SendGossipMenuWithQuests(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        CloseGossipMenuFor(player);
        if (action == ACTION_HATCH && player->GetQuestStatus(QUEST_ITS_A) == QUEST_STATUS_INCOMPLETE
            && !IsHatching(player))
            HatchEgg(player, creature);

        return true;
    }

private:
    static bool IsHatching(Player* player)
    {
        OrderSerpent const* serpent = FindSerpent(player);
        return serpent && HasOwnSummonNear(player, serpent->Newborn, 60.0f);
    }

    static void HatchEgg(Player* player, Creature* creature)
    {
        OrderSerpent const* serpent = FindSerpent(player);
        if (!serpent)
            return;

        Position const place = creature->GetFirstCollisionPosition(3.5f, 0.0f);
        player->SummonCreature(serpent->Newborn, place, TEMPSUMMON_TIMED_DESPAWN, 40 * IN_MILLISECONDS, 0,
            nullptr, true);
    }
};

// Instructor Windblade 58420
class npc_order_instructor_windblade : public CreatureScript
{
public:
    npc_order_instructor_windblade() : CreatureScript("npc_order_instructor_windblade") { }

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) override
    {
        uint32 const id = quest->GetQuestId();
        if (id == QUEST_RING_ROUND_UP || id == QUEST_FULL_SPEED_AHEAD || id == QUEST_IN_DUE_COURSE
            || id == QUEST_SKY_RACE)
            StartFlight(player, creature, id);

        return false;
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (player->GetQuestStatus(QUEST_GROW_LIKE_WEEDS) == QUEST_STATUS_INCOMPLETE)
            AddGossipItemFor(player, MENU_WINDBLADE_SERPENT, 0, GOSSIP_SENDER_MAIN, ACTION_SERPENT);

        if (FindOpenFlight(player))
            AddGossipItemFor(player, MENU_WINDBLADE, 0, GOSSIP_SENDER_MAIN, ACTION_FLY);

        SendGossipMenuWithQuests(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        CloseGossipMenuFor(player);
        if (action == ACTION_SERPENT && player->GetQuestStatus(QUEST_GROW_LIKE_WEEDS) == QUEST_STATUS_INCOMPLETE)
            ShowSerpent(player);
        else if (action == ACTION_FLY)
            if (uint32 quest = FindOpenFlight(player))
                StartFlight(player, creature, quest);

        return true;
    }

private:
    // MoP plays client scene 218: Windblade's words and the player's serpent coming in from the sea. The credit does
    // not wait for the end of it.
    static void ShowSerpent(Player* player)
    {
        OrderSerpent const* serpent = FindSerpent(player);
        Position const from(1709.67f, -2667.93f, 165.56f, 2.96f);
        if (serpent)
        {
            if (TempSummon* scene = player->SummonCreature(NPC_WINDBLADE_SCENE, from, TEMPSUMMON_TIMED_DESPAWN,
                25 * IN_MILLISECONDS, 0, nullptr, true))
            {
                scene->SetImmuneToAll(true);
                scene->SetReactState(REACT_PASSIVE);
                scene->SetCanFly(true);
                scene->SetDisableGravity(true);
                scene->SetDisplayId(serpent->GrownDisplay);
                scene->GetMotionMaster()->MovePoint(0, 1636.0f, -2643.0f, 152.5f, FORCED_MOVEMENT_NONE, 7.0f, 0.0f,
                    false, false);
                SayIfText(scene, 0, player);
            }
        }

        player->KilledMonsterCredit(NPC_WINDBLADE_SCENE);
    }
};
}

void AddSC_dc_pandaria_order_of_the_cloud_serpent()
{
    using namespace DCPandaria;

    RegisterCreatureAI(npc_order_course_marker);
    RegisterCreatureAI(npc_order_windblade_flight);
    RegisterCreatureAI(npc_order_newborn_hatchling);
    RegisterCreatureAI(npc_order_hatchling);
    RegisterCreatureAI(npc_order_ball_target);
    RegisterCreatureAI(npc_order_injured_hatchling);
    RegisterSpellScript(spell_order_throw_ball);
    new npc_order_instructor_tong();
    new npc_order_instructor_skythorn();
    new npc_order_instructor_windblade();
    new order_of_the_cloud_serpent_player();
}
