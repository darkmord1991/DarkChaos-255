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

// End Time: which echoes are there, the ways between the places, Jaina's staff, Baine's platforms and what is saved;
// also the helpers that all files of this folder share.
// The course comes from ArgusCore, MiauCore and Legends-of-Azeroth (GPL version 2 or later), written anew here.
// Differences on purpose: the bosses are no spawns of the database, this script calls the two that were drawn when
// somebody comes to their place. A device leads people to every place that is open and bots to the right one by
// itself. Whoever falls into the lava is lifted out again.

#include "Containers.h"
#include "DC/MythicPlus/dc_mythicplus_run_manager.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "Log.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "WorldSession.h"
#include "WorldStatePackets.h"
#include "end_time.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace EndTime
{
namespace
{
enum SchedulerGroups : uint32
{
    GROUP_FIRE_WALLS        = 1
};

// Seconds outside of all places, then a player is brought back
constexpr uint32 OUTSIDE_SECONDS = 8;

// Heights up to this count as "the same floor"
constexpr float SAME_FLOOR = 8.0f;

// ----- the places -----
struct PlaceInfo
{
    Position arrival;       // where the devices lead to (Cataclysm's 102564, 102579, 104761, 102126, 103868, 104764)
    Position center;
};

std::array<PlaceInfo, std::size_t(Place::Count)> const places =
{{
    { { 3707.46f, -374.6f, 113.64f, 1.99f }, { 3715.0f, -385.0f, 112.0f } },
    { { 3827.66f, 1103.65f, 84.14f, 4.5f },  { 3835.0f, 1000.0f, 70.0f }  },
    { { 2949.47f, 69.05f, 9.21f, 3.19f },    { 2870.0f, 70.0f, 5.0f }     },
    { { 3027.33f, 515.13f, 21.78f, 0.05f },  { 3045.0f, 516.0f, 22.0f }   },
    { { 4347.06f, 1298.96f, 147.6f, 1.2f }, { 4360.0f, 1400.0f, 132.0f } },
    { { 4038.72f, -358.38f, 121.66f, 5.49f }, { 4110.0f, -400.0f, 121.0f } }
}};

// What belongs to each place, 8 yards and more wider than one can walk there (measured with the path mesh). Whoever
// climbs over an edge and slides down a slope comes to the land outside, and from there no way leads back.
struct PlaceBounds
{
    float lowX;
    float highX;
    float lowY;
    float highY;
    float lowZ;
};

std::array<PlaceBounds, std::size_t(Place::Count)> const placeBounds =
{{
    { 3643.0f, 3814.0f, -507.0f, -327.0f, 80.0f },
    { 3713.0f, 3941.0f, 820.0f, 1147.0f, 47.0f },
    { 2634.0f, 3012.0f, -123.0f, 224.0f, -10.0f },
    { 2951.0f, 3253.0f, 397.0f, 645.0f, -10.0f },
    { 4330.0f, 4445.0f, 1267.0f, 1501.0f, 120.0f },
    { 4001.0f, 4229.0f, -528.0f, -303.0f, 106.0f }
}};

bool IsOutside(Position const& pos)
{
    return std::none_of(placeBounds.begin(), placeBounds.end(), [&pos](PlaceBounds const& bounds)
    {
        return pos.GetPositionX() > bounds.lowX && pos.GetPositionX() < bounds.highX &&
            pos.GetPositionY() > bounds.lowY && pos.GetPositionY() < bounds.highY &&
            pos.GetPositionZ() > bounds.lowZ;
    });
}

struct Echo
{
    uint32 entry;
    uint32 bossId;
    Place place;
    Position home;
};

Echo const echoOfSylvanas =
{
    BOSS_ECHO_OF_SYLVANAS, DATA_FIRST_PAIR, Place::Ruby, sylvanasPos
};
Echo const echoOfTyrande =
{
    BOSS_ECHO_OF_TYRANDE, DATA_FIRST_PAIR, Place::Emerald, tyrandePos
};
Echo const echoOfJaina =
{
    BOSS_ECHO_OF_JAINA, DATA_SECOND_PAIR, Place::Azure, jainasCirclePos
};
Echo const echoOfBaine =
{
    BOSS_ECHO_OF_BAINE, DATA_SECOND_PAIR, Place::Obsidian, bainePos
};

// ----- Jaina's staff -----
// So many of its sixteen pieces are enough
constexpr uint32 FRAGMENTS_NEEDED = 12;
constexpr float FRAGMENT_REACH = 4.0f;
constexpr float FRAGMENT_GUARDS = 24.0f;    // the soldiers so near to a piece come when it is taken

std::array<Position, 16> const fragmentPos =
{{
    { 3107.0f, 475.6f, 21.4f },  { 3110.4f, 589.5f, 24.5f }, { 3118.7f, 618.7f, 26.4f }, { 3139.3f, 456.0f, 25.2f },
    { 3147.8f, 506.1f, 21.0f },  { 3166.7f, 583.2f, 27.1f }, { 3170.8f, 487.3f, 27.6f }, { 3189.6f, 536.5f, 27.5f },
    { 2987.6f, 524.9f, 27.5f },  { 3046.8f, 529.0f, 20.6f }, { 3038.6f, 512.0f, 21.5f }, { 3035.1f, 457.5f, 27.9f },
    { 3024.9f, 562.3f, 28.2f },  { 3104.0f, 429.3f, 26.6f }, { 3066.6f, 583.2f, 23.1f }, { 3065.8f, 481.4f, 21.5f }
}};

// ----- Baine's platforms -----
constexpr std::array<uint32, 4> platformEntries = { GO_PLATFORM_1, GO_PLATFORM_2, GO_PLATFORM_3, GO_PLATFORM_4 };

std::array<Position, 4> const platformPos =
{{
    { 4380.49f, 1410.17f, 126.84f }, { 4399.57f, 1446.98f, 127.27f }, { 4376.02f, 1481.99f, 127.28f },
    { 4357.86f, 1446.64f, 126.75f }
}};

constexpr float PLATFORM_TOP = 4.4f;            // above the place of the object, if nothing can be measured
constexpr Milliseconds PLATFORM_RETURNS = 30s;
constexpr float LAVA_BEGINS_Y = 1393.0f;        // behind the walls of fire
constexpr uint32 LAVA_SECONDS = 4;              // so long somebody has for getting out by himself

// The walls of fire shut a little after the pull, so that nobody who walks behind the others is shut out
constexpr Milliseconds FIRE_WALL_DELAY = 6s;

// ----- patience, in seconds -----
constexpr uint32 CARRY_ENTRANCE = 6;
constexpr uint32 CARRY_AFTER_BOSS = 15;         // loot
constexpr uint32 CARRY_LATECOMERS = 25;         // some still fight, or lie there
constexpr uint32 REST_AT_MOST = 20;             // only bots: they need no longer than that to get their breath
constexpr uint32 FRAGMENTS_BY_THEMSELVES = 90;  // people who stand at the circle for so long do not know what to do
constexpr uint32 NO_GUARDS_AT_ALL = 15;
constexpr uint32 JAINA_WAITS = 20;              // for those who have not come through the device yet
constexpr uint32 JAINA_WAITS_FOR_FIGHTS = 60;   // for the end of a fight with her soldiers

ObjectData const creatureData[] =
{
    { BOSS_ECHO_OF_SYLVANAS,    DATA_FIRST_PAIR         },
    { BOSS_ECHO_OF_TYRANDE,     DATA_FIRST_PAIR         },
    { BOSS_ECHO_OF_JAINA,       DATA_SECOND_PAIR        },
    { BOSS_ECHO_OF_BAINE,       DATA_SECOND_PAIR        },
    { BOSS_MUROZOND,            DATA_MUROZOND           },
    { 0,                        0                       }
};

ObjectData const gameObjectData[] =
{
    { GO_HOURGLASS_OF_TIME,     DATA_HOURGLASS          },
    { 0,                        0                       }
};

bool IsSoldier(uint32 entry)
{
    return entry == NPC_FOOTMAN || entry == NPC_PRIEST || entry == NPC_SORCERESS || entry == NPC_RIFLEMAN;
}

bool IsInLava(Player const* player)
{
    LiquidData const& liquid = player->GetLiquidData();
    return player->GetPositionY() > LAVA_BEGINS_Y && (liquid.Flags & MAP_LIQUID_TYPE_MAGMA) &&
        (liquid.Status & MAP_LIQUID_STATUS_IN_CONTACT);
}

// Everybody has enough health for the next fight
bool IsFresh(std::vector<Player*> const& players)
{
    return std::all_of(players.begin(), players.end(), [](Player const* player)
    {
        return player->HealthAbovePct(70);
    });
}

// The body of a dead one can be brought along too
void BringTo(Player* player, Place place)
{
    Position const& arrival = places[std::size_t(place)].arrival;
    player->NearTeleportTo(arrival.GetPositionX() + frand(-2.0f, 2.0f), arrival.GetPositionY() + frand(-2.0f, 2.0f),
        arrival.GetPositionZ() + 0.5f, arrival.GetOrientation());
}

bool IsAnybodyFighting(std::vector<Player*> const& players)
{
    return std::any_of(players.begin(), players.end(), [](Player const* player)
    {
        return player->IsInCombat();
    });
}
}

// ---------------------------------------------------------------------------------
// Shared helpers
// ---------------------------------------------------------------------------------
uint32 GetDifficultySpell(Unit const* unit, uint32 spellId)
{
    return sSpellMgr->GetSpellIdForDifficulty(spellId, unit);
}

bool IsSpell(Unit const* unit, SpellInfo const* spellInfo, uint32 spellId)
{
    return spellInfo->Id == spellId || spellInfo->Id == GetDifficultySpell(unit, spellId);
}

bool HasDifficultyAura(Unit const* unit, uint32 spellId)
{
    return unit->HasAura(GetDifficultySpell(unit, spellId));
}

void RemoveDifficultyAura(Unit* unit, uint32 spellId)
{
    unit->RemoveAurasDueToSpell(GetDifficultySpell(unit, spellId));
}

void RemoveAuraFromPlayers(WorldObject const* center, uint32 spellId)
{
    center->GetMap()->DoForAllPlayers([spellId](Player* player)
    {
        RemoveDifficultyAura(player, spellId);
    });
}

void GiveAura(Unit* caster, Unit* target, uint32 spellId, Milliseconds time)
{
    uint32 const rowId = GetDifficultySpell(caster, spellId);
    if (!target->HasAura(rowId))
        caster->AddAura(rowId, target);

    if (time == 0ms)
        return;

    if (Aura* aura = target->GetAura(rowId))
    {
        aura->SetMaxDuration(int32(time.count()));
        aura->SetDuration(int32(time.count()));
    }
}

bool IsBotPlayer(Unit const* unit)
{
    Player const* player = unit ? unit->ToPlayer() : nullptr;
    return player && player->GetSession() && player->GetSession()->IsBot();
}

bool IsGroupOfBots(Map* map)
{
    uint32 bots = 0;
    uint32 humans = 0;
    map->DoForAllPlayers([&](Player* player)
    {
        if (player->IsGameMaster())
            return;

        if (IsBotPlayer(player))
            ++bots;
        else
            ++humans;
    });
    return bots && !humans;
}

bool IsKeystoneRunning(Map* map)
{
    return sMythicRuns->IsMythicPlusActive(map);
}

Place GetPlaceOf(Position const& pos)
{
    std::size_t nearest = 0;
    for (std::size_t i = 1; i < places.size(); ++i)
        if (pos.GetExactDist2d(places[i].center) < pos.GetExactDist2d(places[nearest].center))
            nearest = i;
    return Place(nearest);
}

std::vector<Player*> GetPlayers(WorldObject const* center, float range, PlayerCondition const& condition)
{
    std::vector<Player*> found;
    center->GetMap()->DoForAllPlayers([&](Player* player)
    {
        if (player->IsAlive() && !player->IsGameMaster() && player->InSamePhase(center) &&
            player->IsWithinDist(center, range) && (!condition || condition(player)))
            found.push_back(player);
    });
    return found;
}

Player* SelectRandomPlayer(WorldObject const* center, float range)
{
    std::vector<Player*> const found = GetPlayers(center, range);
    return found.empty() ? nullptr : Acore::Containers::SelectRandomContainerElement(found);
}

Player* SelectNearestPlayer(WorldObject const* center, float range, PlayerCondition const& condition)
{
    Player* nearest = nullptr;
    for (Player* player : GetPlayers(center, range, condition))
        if (!nearest || player->GetExactDist(center) < nearest->GetExactDist(center))
            nearest = player;
    return nearest;
}

void HitPlayer(Creature* caster, Player* target, uint32 spellId, float share)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(GetDifficultySpell(caster, spellId));
    if (!spellInfo)
        return;

    for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
    {
        if (spellInfo->Effects[i].Effect != SPELL_EFFECT_SCHOOL_DAMAGE)
            continue;

        int32 const amount = std::max(1, int32(float(spellInfo->Effects[i].CalcValue()) * share));
        caster->CastCustomSpell(spellId, SpellValueMod(SPELLVALUE_BASE_POINT0 + i), amount, target, true);
        return;
    }

    // A row without damage of its own: its look and what else it does
    caster->CastSpell(target, spellId, true);
}

uint32 HitPlayers(Creature* caster, uint32 spellId, PlayerCondition const& condition, float botShare, float share)
{
    std::vector<Player*> const found = GetPlayers(caster, MAX_VISIBILITY_DISTANCE, condition);
    for (Player* player : found)
        if (player->IsAlive())
            HitPlayer(caster, player, spellId, IsBotPlayer(player) ? share * botShare : share);
    return uint32(found.size());
}

bool IsOnSpot(Position const& who, Position const& center, float radius)
{
    return who.GetExactDist2d(center) <= radius &&
        std::fabs(who.GetPositionZ() - center.GetPositionZ()) <= SAME_FLOOR;
}

bool IsInCone(Position const& who, Position const& from, float angle, float arc, float range)
{
    float const distance = who.GetExactDist2d(from);
    if (distance > range || std::fabs(who.GetPositionZ() - from.GetPositionZ()) > SAME_FLOOR)
        return false;

    // Whoever stands within him is hit in any case
    if (distance < 2.0f)
        return true;

    float const off = Position::NormalizeOrientation(from.GetAbsoluteAngle(who) - angle);
    return std::min(off, 2.0f * float(M_PI) - off) <= arc / 2.0f;
}

float GetDistanceToLine(Position const& who, Position const& from, Position const& to)
{
    float const lineX = to.GetPositionX() - from.GetPositionX();
    float const lineY = to.GetPositionY() - from.GetPositionY();
    float const length = lineX * lineX + lineY * lineY;
    float const x = who.GetPositionX() - from.GetPositionX();
    float const y = who.GetPositionY() - from.GetPositionY();
    float const along = length > 0.0f ? std::clamp((x * lineX + y * lineY) / length, 0.0f, 1.0f) : 0.0f;
    return std::hypot(x - along * lineX, y - along * lineY);
}

Position GetGroundPoint(WorldObject const* object, Position const& from, float angle, float distance)
{
    float const x = from.GetPositionX() + distance * std::cos(angle);
    float const y = from.GetPositionY() + distance * std::sin(angle);
    float z = object->GetMapHeight(x, y, from.GetPositionZ() + 4.0f);
    if (z <= INVALID_HEIGHT || std::fabs(z - from.GetPositionZ()) > SAME_FLOOR)
        z = from.GetPositionZ();
    return { x, y, z, Position::NormalizeOrientation(angle) };
}

Creature* CallDummy(Creature* summoner, Position const& place, Milliseconds time)
{
    return summoner->SummonCreature(NPC_ET_DUMMY, place, TEMPSUMMON_TIMED_DESPAWN, uint32(time.count()));
}

Creature* CallMark(Creature* summoner, Position const& place, float radius, Milliseconds time)
{
    Creature* mark = CallDummy(summoner, place, time);
    if (!mark)
        return nullptr;

    // The ring of 1046000 is 5 yards wide at a scale of 1
    mark->SetObjectScale(radius / 5.0f);
    mark->CastSpell(mark, SPELL_GROUND_MARK, true);
    return mark;
}

bool SetOnNearestPlayer(Creature* creature, float range)
{
    if (!creature->IsAlive() || !creature->IsAIEnabled || creature->IsInEvadeMode())
        return false;

    if (creature->IsEngaged())
        return true;

    Player* player = SelectNearestPlayer(creature, range);
    if (!player)
        return false;

    creature->AI()->AttackStart(player);
    return true;
}

bool IsPlaceOpen(InstanceScript const* instance, Place place)
{
    return place < Place::Count && instance->GetData(DATA_PLACE_OPEN + uint32(place));
}

bool CarryTo(Player* player, Place place)
{
    InstanceScript const* script = player->GetInstanceScript();
    if (!script || !player->IsAlive() || player->IsInCombat() || !IsPlaceOpen(script, place))
        return false;

    player->CastSpell(player, SPELL_DEVICE_TELEPORT, true);
    BringTo(player, place);
    return true;
}

// ---------------------------------------------------------------------------------
// EtBossAI
// ---------------------------------------------------------------------------------
EtBossAI::EtBossAI(Creature* creature, uint32 bossId, uint32 credit, float leash) : BossAI(creature, bossId),
    _encounterId(bossId), _credit(credit), _leash(leash)
{
    // The scheduler of BossAI stands still during a cast or channel. What these bosses put on it must come in time,
    // and nothing of it casts into the middle of another spell.
    scheduler.ClearValidator();
}

bool EtBossAI::HasBeenSeen() const
{
    return instance->GetData(DATA_BOSSES_SEEN) & (1 << _encounterId);
}

void EtBossAI::Reset()
{
    BossAI::Reset();
    ReleaseFacing();
    SetAutoAttackAllowed(true);
}

void EtBossAI::SetUntouchable(bool untouchable)
{
    _untouchable = untouchable;
    if (untouchable)
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    else
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    me->SetImmuneToAll(untouchable);
    me->SetReactState(untouchable ? REACT_PASSIVE : REACT_AGGRESSIVE);
}

void EtBossAI::GetReady(float pullRange)
{
    instance->SetData(DATA_BOSSES_SEEN, 1 << _encounterId);
    SetUntouchable(false);
    if (Player* player = SelectNearestPlayer(me, pullRange))
        AttackStart(player);
}

void EtBossAI::UpdateAI(uint32 diff)
{
    if (_untouchable)
    {
        show.Update(diff);
        return;
    }

    _leashTimer += diff;
    if (_leashTimer >= 1000)
    {
        _leashTimer = 0;
        if (me->IsEngaged() && me->GetExactDist2d(me->GetHomePosition()) > _leash)
        {
            EnterEvadeMode(EVADE_REASON_BOUNDARY);
            return;
        }
    }

    BossAI::UpdateAI(diff);
}

bool EtBossAI::StartEncounter(Unit* who)
{
    // What repeats itself in the moment of a wipe outlives the reset
    events.Reset();
    scheduler.CancelAll();
    BossAI::_JustEngagedWith(who);
    if (instance->GetBossState(_encounterId) != IN_PROGRESS)
        return false;

    instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
    return true;
}

void EtBossAI::EnterEvadeMode(EvadeReason why)
{
    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    BossAI::EnterEvadeMode(why);
}

void EtBossAI::JustDied(Unit* killer)
{
    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    BossAI::JustDied(killer);
    if (me->GetEntry() != _credit)
        me->GetMap()->UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, _credit, me);
}

void EtBossAI::HoldFacing(float angle)
{
    me->StopMoving();
    me->SetControlled(true, UNIT_STATE_ROOT);
    me->DisableRotate(true);
    // After the root: that one ends every movement, a turn too. And the orientation at once, because a cast that
    // starts now shows it to the clients again.
    me->SetOrientation(angle);
    me->SetFacingTo(angle);
}

void EtBossAI::ReleaseFacing()
{
    me->SetControlled(false, UNIT_STATE_ROOT);
    me->DisableRotate(false);
}

void EtBossAI::ResumeChase()
{
    if (Unit* victim = me->GetVictim())
        me->GetMotionMaster()->MoveChase(victim);
}

Unit* EtBossAI::SelectNonTank(float range)
{
    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, range, true, false))
        return target;

    return me->GetVictim();
}

void EtBossAI::CastAt(Unit* target, uint32 spellId, bool triggered)
{
    if (target)
        DoCast(target, spellId, triggered);
}

bool EtBossAI::IsVictimAway() const
{
    Unit const* victim = me->GetVictim();
    return victim && !me->IsWithinMeleeRange(victim);
}

// ---------------------------------------------------------------------------------
// EtRunnerAI
// ---------------------------------------------------------------------------------
EtRunnerAI::EtRunnerAI(Creature* creature, uint32 look, uint32 damage, float radius) : EtHazardAI(creature),
    _look(look), _damage(damage), _radius(radius)
{
}

void EtRunnerAI::Run(Creature* boss, float angle, float distance, float speed)
{
    _bossGUID = boss->GetGUID();
    me->CastSpell(me, _look, true);
    me->GetMotionMaster()->MovePoint(1, GetGroundPoint(me, *me, angle, distance), FORCED_MOVEMENT_NONE, speed, false);
    me->DespawnOrUnsummon(Milliseconds(uint32(distance / speed * float(IN_MILLISECONDS)) + 200));
    scheduler.Schedule(100ms, [this](TaskContext context)
    {
        Touch();
        context.Repeat();
    });
}

void EtRunnerAI::Touch()
{
    Creature* boss = me->GetMap()->GetCreature(_bossGUID);
    if (!boss || !boss->IsAlive())
        return;

    for (Player* player : GetPlayers(me, _radius + 4.0f))
        if (IsOnSpot(*player, *me, _radius) && _touched.insert(player->GetGUID()).second)
            HitPlayer(boss, player, _damage, IsBotPlayer(player) ? BOT_SHARE : 1.0f);
}

// ---------------------------------------------------------------------------------
// The instance
// ---------------------------------------------------------------------------------
class instance_end_time : public InstanceMapScript
{
public:
    instance_end_time() : InstanceMapScript(EndTimeScriptName, MAP_END_TIME) { }

    struct instance_end_time_InstanceMapScript : public InstanceScript
    {
        instance_end_time_InstanceMapScript(Map* map) : InstanceScript(map) { }

        void Initialize() override
        {
            SetHeaders(DataHeader);
            SetBossNumber(ET_ENCOUNTER_COUNT);
            SetPersistentDataCount(ET_PERSISTENT_COUNT);
            LoadObjectData(creatureData, gameObjectData);

            scheduler.Schedule(1s, [this](TaskContext context)
            {
                EverySecond();
                context.Repeat();
            });
        }

        // The first one who comes in draws the echoes, or finds what was drawn: by then a saved instance is loaded
        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);

            if (_prepared)
                return;

            _prepared = true;
            if (!(GetPersistentData(PERSIST_DRAW) & DRAW_DONE))
            {
                uint32 draw = DRAW_DONE;
                for (uint32 choice : { DRAW_TYRANDE, DRAW_BAINE, DRAW_SECOND_PAIR_FIRST })
                    if (roll_chance_i(50))
                        draw |= choice;
                StorePersistentData(PERSIST_DRAW, draw);
            }

            for (auto const& [spawnId, creature] : instance->GetCreatureBySpawnIdStore())
                ShutAway(creature);

            // The bosses come later than the group: until then their states would stay "to be decided"
            for (uint32 bossId = 0; bossId < ET_ENCOUNTER_COUNT; ++bossId)
                if (GetBossState(bossId) == TO_BE_DECIDED)
                    SetBossState(bossId, NOT_STARTED);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);
            if (_prepared && creature->GetSpawnId())
                ShutAway(creature);

            uint32 const entry = creature->GetEntry();
            if (entry == NPC_INFINITE_WARDEN || entry == NPC_INFINITE_SUPPRESSOR)
                _guardGUIDs.insert(creature->GetGUID());
            else if (IsSoldier(entry))
                _soldierGUIDs.insert(creature->GetGUID());
            else if (entry == NPC_NOZDORMU_BRONZE && GetPlaceOf(*creature) == Place::Bronze)
                _nozdormuGUID = creature->GetGUID();
        }

        void OnCreatureRemove(Creature* creature) override
        {
            InstanceScript::OnCreatureRemove(creature);
            _guardGUIDs.erase(creature->GetGUID());
            _soldierGUIDs.erase(creature->GetGUID());
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);
            switch (go->GetEntry())
            {
                case GO_FRAGMENT_OF_JAINAS_STAFF:
                    for (std::size_t i = 0; i < fragmentPos.size(); ++i)
                        if (go->GetExactDist2d(fragmentPos[i]) < 5.0f)
                        {
                            _fragmentGUIDs[i] = go->GetGUID();
                            if (AreFragmentsFound() || (GetPersistentData(PERSIST_FRAGMENTS) & (1 << i)))
                                go->SetPhaseMask(PHASE_HIDDEN, true);
                        }
                    break;
                case GO_FIRE_WALL:
                    _fireWallGUIDs.insert(go->GetGUID());
                    HandleGameObject(ObjectGuid::Empty, GetBossState(DATA_SECOND_PAIR) != IN_PROGRESS, go);
                    break;
                case GO_HOURGLASS_OF_TIME:
                    UpdateHourglass(go);
                    break;
                case GO_MUROZONDS_CACHE:
                    _cacheGUID = go->GetGUID();
                    if (!IsBossDone(DATA_MUROZOND))
                        go->SetPhaseMask(PHASE_HIDDEN, true);
                    break;
                default:
                    for (std::size_t i = 0; i < platformEntries.size(); ++i)
                        if (go->GetEntry() == platformEntries[i])
                            _platformGUIDs[i] = go->GetGUID();
                    break;
            }
        }

        ObjectGuid GetGuidData(uint32 type) const override
        {
            return type == DATA_NOZDORMU ? _nozdormuGUID : InstanceScript::GetGuidData(type);
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_BOSSES_SEEN:
                    return GetPersistentData(PERSIST_BOSSES_SEEN);
                case DATA_FRAGMENTS:
                    return CountFragments();
                case DATA_POOLS:
                    return GetPersistentData(PERSIST_POOLS);
                case DATA_GUARDS_LEFT:
                    return _guardsLeft;
                case DATA_FURTHEST_PLACE:
                    return uint32(GetFurthestPlace());
                default:
                    if (type >= DATA_PLACE_OPEN && type < DATA_PLACE_OPEN + uint32(Place::Count))
                        return uint32(IsOpen(Place(type - DATA_PLACE_OPEN)));
                    return 0;
            }
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_BOSSES_SEEN:
                    StorePersistentData(PERSIST_BOSSES_SEEN, GetPersistentData(PERSIST_BOSSES_SEEN) | data);
                    break;
                case DATA_POOLS:
                    StorePersistentData(PERSIST_POOLS, data);
                    break;
                case DATA_BREAK_PLATFORM:
                    BreakPlatform(data);
                    break;
                case DATA_REBUILD_PLATFORMS:
                    for (std::size_t i = 0; i < _platformGUIDs.size(); ++i)
                        RebuildPlatform(i);
                    break;
                default:
                    break;
            }
        }

        // Somebody has clicked at a piece of the staff
        void SetGuidData(uint32 type, ObjectGuid guid) override
        {
            if (type != DATA_FRAGMENT_TAKEN)
                return;

            for (std::size_t i = 0; i < _fragmentGUIDs.size(); ++i)
                if (_fragmentGUIDs[i] == guid)
                    TakeFragment(i);
        }

        void FillInitialWorldStates(WorldPackets::WorldState::InitWorldStates& packet) override
        {
            packet.Worldstates.reserve(2);
            packet.Worldstates.emplace_back(WORLD_STATE_SHOW_FRAGMENTS, int32(_countShown));
            packet.Worldstates.emplace_back(WORLD_STATE_FRAGMENTS, int32(CountFragments()));
        }

        // While the instance loads, the states are still "to be decided" and nothing here runs: OnPlayerEnter and the
        // two OnCreate functions set up a saved instance
        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (type == DATA_SECOND_PAIR)
                UpdateFireWalls(state);

            if (type == DATA_MUROZOND)
            {
                UpdateHourglass(GetGameObject(DATA_HOURGLASS));
                if (state == DONE)
                    if (GameObject* cache = instance->GetGameObject(_cacheGUID))
                        cache->SetPhaseMask(PHASE_WORLD, true);
            }
            return true;
        }

        bool CheckRequiredBosses(uint32 bossId, Player const* player = nullptr) const override
        {
            if (_SkipCheckRequiredBosses(player))
                return true;

            return bossId != DATA_MUROZOND || (IsBossDone(DATA_FIRST_PAIR) && IsBossDone(DATA_SECOND_PAIR));
        }

    private:
        // ----- which echoes are there, and in which order -----
        [[nodiscard]] Echo const& GetEcho(uint32 bossId) const
        {
            uint32 const draw = GetPersistentData(PERSIST_DRAW);
            if (bossId == DATA_FIRST_PAIR)
                return draw & DRAW_TYRANDE ? echoOfTyrande : echoOfSylvanas;
            return draw & DRAW_BAINE ? echoOfBaine : echoOfJaina;
        }

        [[nodiscard]] uint32 GetFirstEncounter() const
        {
            return GetPersistentData(PERSIST_DRAW) & DRAW_SECOND_PAIR_FIRST ? DATA_SECOND_PAIR : DATA_FIRST_PAIR;
        }

        [[nodiscard]] uint32 GetSecondEncounter() const
        {
            return GetFirstEncounter() == DATA_FIRST_PAIR ? DATA_SECOND_PAIR : DATA_FIRST_PAIR;
        }

        [[nodiscard]] Place GetFurthestPlace() const
        {
            if (!IsBossDone(GetFirstEncounter()))
                return GetEcho(GetFirstEncounter()).place;
            if (!IsBossDone(GetSecondEncounter()))
                return GetEcho(GetSecondEncounter()).place;
            return Place::Bronze;
        }

        [[nodiscard]] bool IsOpen(Place place) const
        {
            if (!_prepared)
                return false;

            return place == Place::Entrance || place == GetFurthestPlace() ||
                place == GetEcho(GetFirstEncounter()).place ||
                (place == GetEcho(GetSecondEncounter()).place && IsBossDone(GetSecondEncounter()));
        }

        // Nobody comes to the two places that were not drawn. A keystone counts every enemy of the map that one can
        // select, so whoever stands there must not be selectable: else there are not enough left to kill.
        void ShutAway(Creature* creature) const
        {
            Place const place = GetPlaceOf(*creature);
            if (place != Place::Entrance && place != Place::Bronze && place != GetEcho(DATA_FIRST_PAIR).place &&
                place != GetEcho(DATA_SECOND_PAIR).place)
                creature->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        }

        // ----- once a second -----
        void EverySecond()
        {
            if (!_prepared)
                return;

            CallBosses();
            CheckGuards();
            CheckFragments();
            CheckLava();
            BringBackFromOutside();
            CarryBots();
        }

        // Living players at a place
        [[nodiscard]] std::vector<Player*> GetPlayersAt(Place place) const
        {
            std::vector<Player*> found;
            instance->DoForAllPlayers([&](Player* player)
            {
                if (player->IsAlive() && !player->IsGameMaster() && !player->GetMovementMgr().IsBeingTeleported() &&
                    GetPlaceOf(*player) == place)
                    found.push_back(player);
            });
            return found;
        }

        [[nodiscard]] bool IsAnybodyAt(Place place) const
        {
            bool found = false;
            instance->DoForAllPlayers([&](Player const* player)
            {
                found = found || (!player->GetMovementMgr().IsBeingTeleported() && GetPlaceOf(*player) == place);
            });
            return found;
        }

        // Whatever has taken a boss away, he comes again. Game masters count here.
        void CallBosses()
        {
            for (uint32 bossId : { DATA_FIRST_PAIR, DATA_SECOND_PAIR })
            {
                Echo const& echo = GetEcho(bossId);
                if (!IsBossDone(bossId) && !GetCreature(bossId) && IsAnybodyAt(echo.place) &&
                    (echo.place != Place::Azure || IsTimeForJaina()))
                    CallBoss(echo.entry, echo.home);
            }

            if (IsBossDone(DATA_FIRST_PAIR) && IsBossDone(DATA_SECOND_PAIR) && !IsBossDone(DATA_MUROZOND) &&
                !GetCreature(DATA_MUROZOND) && IsAnybodyAt(Place::Bronze))
                CallBoss(BOSS_MUROZOND, GetPersistentData(PERSIST_BOSSES_SEEN) & (1 << DATA_MUROZOND) ?
                    murozondPos : murozondAirPos);
        }

        // The device leads right to her circle. After a wipe she must not fall upon the first one who comes back, nor
        // upon those who still fight for the last piece.
        bool IsTimeForJaina()
        {
            if (!AreFragmentsFound())
                return false;

            bool together = true;
            instance->DoForAllPlayers([&](Player const* player)
            {
                together = together && (player->IsGameMaster() || !player->IsAlive() ||
                    (!player->GetMovementMgr().IsBeingTeleported() && GetPlaceOf(*player) == Place::Azure));
            });
            bool const fight = IsAnybodyFighting(GetPlayersAt(Place::Azure));
            if ((fight || !together) && ++_jainaPatience < (fight ? JAINA_WAITS_FOR_FIGHTS : JAINA_WAITS))
                return false;

            _jainaPatience = 0;
            return true;
        }

        void CallBoss(uint32 entry, Position const& pos)
        {
            if (!instance->SummonCreature(entry, pos))
                LOG_ERROR("scripts.dc", "End Time 938: boss {} could not come", entry);
        }

        // ----- the Bronze Dragonshrine -----
        void CheckGuards()
        {
            if (GetFurthestPlace() != Place::Bronze || IsBossDone(DATA_MUROZOND))
                return;

            std::vector<Player*> const players = GetPlayersAt(Place::Bronze);
            if (players.empty())
                return;

            if (_guardGUIDs.empty())
            {
                // Without them nobody would ever call Murozond
                if (++_guardPatience >= NO_GUARDS_AT_ALL)
                    _guardsLeft = 0;
                return;
            }

            uint32 left = 0;
            for (ObjectGuid const& guid : _guardGUIDs)
                if (Creature const* guard = instance->GetCreature(guid))
                    left += uint32(guard->IsAlive());
            _guardsLeft = left;

            // Bots find only those who stand in their way. The others come one after the other.
            if (!left || !IsGroupOfBots(instance) || IsAnybodyFighting(players))
            {
                _guardPatience = 0;
                return;
            }

            if (++_guardPatience < (IsFresh(players) ? 8u : REST_AT_MOST))
                return;

            _guardPatience = 0;
            Creature* nearest = nullptr;
            for (ObjectGuid const& guid : _guardGUIDs)
            {
                Creature* guard = instance->GetCreature(guid);
                if (guard && guard->IsAlive() && (!nearest ||
                    guard->GetExactDist(players.front()) < nearest->GetExactDist(players.front())))
                    nearest = guard;
            }

            if (nearest)
                SetOnNearestPlayer(nearest, 300.0f);
        }

        // One can turn it only as long as Murozond fights
        void UpdateHourglass(GameObject* hourglass) const
        {
            if (!hourglass)
                return;

            if (GetBossState(DATA_MUROZOND) == IN_PROGRESS)
                hourglass->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
            else
                hourglass->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
        }

        // ----- Jaina's staff -----
        [[nodiscard]] uint32 CountFragments() const
        {
            uint32 count = 0;
            for (std::size_t i = 0; i < fragmentPos.size(); ++i)
                count += (GetPersistentData(PERSIST_FRAGMENTS) >> i) & 1;
            return count;
        }

        [[nodiscard]] bool AreFragmentsFound() const { return CountFragments() >= FRAGMENTS_NEEDED; }

        void CheckFragments()
        {
            bool const search = GetFurthestPlace() == Place::Azure && !AreFragmentsFound();
            std::vector<Player*> const players = search ? GetPlayersAt(Place::Azure) : std::vector<Player*>();
            ShowFragmentCount(!players.empty());
            if (players.empty())
            {
                _fragmentPatience = 0;
                return;
            }

            // It is enough to walk to a piece
            for (std::size_t i = 0; i < fragmentPos.size(); ++i)
                if (std::any_of(players.begin(), players.end(), [i](Player const* player)
                {
                    return IsOnSpot(*player, fragmentPos[i], FRAGMENT_REACH);
                }))
                    TakeFragment(i);

            // Bots find only those that lie in their way, and the others come to them
            if (IsAnybodyFighting(players))
            {
                _fragmentPatience = 0;
                return;
            }

            bool const waitAtCircle = std::all_of(players.begin(), players.end(), [](Player const* player)
            {
                return player->GetExactDist2d(jainasCirclePos) < 30.0f;
            });
            bool const bots = IsGroupOfBots(instance);
            if (!bots && !waitAtCircle)
            {
                _fragmentPatience = 0;
                return;
            }

            uint32 const patience = !bots ? FRAGMENTS_BY_THEMSELVES : IsFresh(players) ? 4 : REST_AT_MOST;
            if (++_fragmentPatience < patience)
                return;

            _fragmentPatience = bots ? 0 : FRAGMENTS_BY_THEMSELVES - 3;
            std::size_t nearest = fragmentPos.size();
            for (std::size_t i = 0; i < fragmentPos.size(); ++i)
                if (!(GetPersistentData(PERSIST_FRAGMENTS) & (1 << i)) && (nearest == fragmentPos.size() ||
                    fragmentPos[i].GetExactDist2d(jainasCirclePos) <
                    fragmentPos[nearest].GetExactDist2d(jainasCirclePos)))
                    nearest = i;
            if (nearest < fragmentPos.size())
                TakeFragment(nearest);
        }

        void TakeFragment(std::size_t index)
        {
            uint32 const bit = 1 << index;
            if (GetFurthestPlace() != Place::Azure || AreFragmentsFound() ||
                (GetPersistentData(PERSIST_FRAGMENTS) & bit))
                return;

            StorePersistentData(PERSIST_FRAGMENTS, GetPersistentData(PERSIST_FRAGMENTS) | bit);
            DoUpdateWorldState(WORLD_STATE_FRAGMENTS, CountFragments());

            bool const found = AreFragmentsFound();
            for (std::size_t i = 0; i < _fragmentGUIDs.size(); ++i)
                if (found || i == index)
                    if (GameObject* fragment = instance->GetGameObject(_fragmentGUIDs[i]))
                        fragment->SetPhaseMask(PHASE_HIDDEN, true);

            // The soldiers of Theramore who stand beside it do not let it go
            for (ObjectGuid const& guid : _soldierGUIDs)
                if (Creature* soldier = instance->GetCreature(guid))
                    if (soldier->IsAlive() && soldier->GetExactDist2d(fragmentPos[index]) < FRAGMENT_GUARDS)
                        SetOnNearestPlayer(soldier, 150.0f);
        }

        void ShowFragmentCount(bool show)
        {
            if (_countShown == show)
                return;

            _countShown = show;
            DoUpdateWorldState(WORLD_STATE_FRAGMENTS, CountFragments());
            DoUpdateWorldState(WORLD_STATE_SHOW_FRAGMENTS, uint32(show));
        }

        // ----- Baine's arena -----
        void UpdateFireWalls(EncounterState state)
        {
            scheduler.CancelGroup(GROUP_FIRE_WALLS);
            if (state != IN_PROGRESS)
            {
                for (ObjectGuid const& guid : _fireWallGUIDs)
                    HandleGameObject(guid, true);
                return;
            }

            if (GetEcho(DATA_SECOND_PAIR).place != Place::Obsidian)
                return;

            scheduler.Schedule(FIRE_WALL_DELAY, GROUP_FIRE_WALLS, [this](TaskContext /*context*/)
            {
                for (ObjectGuid const& guid : _fireWallGUIDs)
                    HandleGameObject(guid, false);

                // Nobody is left outside
                for (Player* player : GetPlayersAt(Place::Obsidian))
                    if (player->GetPositionY() < LAVA_BEGINS_Y)
                        LiftToPlatform(player);
            });
        }

        void BreakPlatform(std::size_t index)
        {
            GameObject* platform = index < _platformGUIDs.size() ? instance->GetGameObject(_platformGUIDs[index]) :
                nullptr;
            if (!platform || _platformBroken[index])
                return;

            _platformBroken[index] = true;
            if (platform->GetGoType() == GAMEOBJECT_TYPE_DESTRUCTIBLE_BUILDING)
                platform->SetDestructibleState(GO_DESTRUCTIBLE_DESTROYED);
            else
                platform->SetPhaseMask(PHASE_HIDDEN, true);

            scheduler.Schedule(PLATFORM_RETURNS, [this, index](TaskContext /*context*/)
            {
                RebuildPlatform(index);
            });
        }

        void RebuildPlatform(std::size_t index)
        {
            if (!_platformBroken[index])
                return;

            _platformBroken[index] = false;
            GameObject* platform = instance->GetGameObject(_platformGUIDs[index]);
            if (!platform)
                return;

            // Whoever swims below would be shut in
            std::vector<Player*> below;
            for (Player* player : GetPlayersAt(Place::Obsidian))
                if (IsInLava(player) && player->GetExactDist2d(platformPos[index]) < 28.0f)
                    below.push_back(player);

            if (platform->GetGoType() == GAMEOBJECT_TYPE_DESTRUCTIBLE_BUILDING)
                platform->SetDestructibleState(GO_DESTRUCTIBLE_INTACT);
            else
                platform->SetPhaseMask(PHASE_WORLD, true);

            for (Player* player : below)
                LiftToPlatform(player);
        }

        // On the nearest platform that is whole
        void LiftToPlatform(Player* player)
        {
            std::size_t nearest = platformPos.size();
            for (std::size_t i = 0; i < platformPos.size(); ++i)
                if (!_platformBroken[i] && (nearest == platformPos.size() ||
                    player->GetExactDist2d(platformPos[i]) < player->GetExactDist2d(platformPos[nearest])))
                    nearest = i;
            if (nearest == platformPos.size())
                return;

            float const x = platformPos[nearest].GetPositionX() + frand(-4.0f, 4.0f);
            float const y = platformPos[nearest].GetPositionY() + frand(-4.0f, 4.0f);
            float const lowest = platformPos[nearest].GetPositionZ() + 1.0f;
            float z = player->GetMapHeight(x, y, lowest + 7.0f);
            if (z < lowest)
                z = platformPos[nearest].GetPositionZ() + PLATFORM_TOP;
            player->NearTeleportTo(x, y, z + 0.3f, player->GetOrientation());
        }

        void CheckLava()
        {
            if (GetEcho(DATA_SECOND_PAIR).place != Place::Obsidian)
                return;

            Creature* baine = GetBossState(DATA_SECOND_PAIR) == IN_PROGRESS ? GetCreature(DATA_SECOND_PAIR) : nullptr;
            for (Player* player : GetPlayersAt(Place::Obsidian))
            {
                if (!IsInLava(player))
                {
                    _lavaSeconds.erase(player->GetGUID());
                    continue;
                }

                if (++_lavaSeconds[player->GetGUID()] > LAVA_SECONDS)
                {
                    _lavaSeconds.erase(player->GetGUID());
                    LiftToPlatform(player);
                    continue;
                }

                // Outside of the fight only the core burns him: the damage of Baine would pull him
                if (!baine || !baine->IsAlive())
                    continue;

                GiveAura(player, player, SPELL_MOLTEN_FISTS, 10s);
                HitPlayer(baine, player, SPELL_MAGMA, IsBotPlayer(player) ? BOT_GROUND_SHARE : 1.0f);
            }
        }

        // To the place that is nearest; if it is not open yet, to the one where the group is
        void BringBackFromOutside()
        {
            std::vector<Player*> lost;
            instance->DoForAllPlayers([&](Player* player)
            {
                if (!player->IsAlive() || player->IsGameMaster() || player->GetMovementMgr().IsBeingTeleported() ||
                    !IsOutside(*player))
                    _outsideSeconds.erase(player->GetGUID());
                else if (++_outsideSeconds[player->GetGUID()] >= OUTSIDE_SECONDS)
                    lost.push_back(player);
            });

            for (Player* player : lost)
            {
                _outsideSeconds.erase(player->GetGUID());
                Place const nearest = GetPlaceOf(*player);
                BringTo(player, IsOpen(nearest) ? nearest : GetFurthestPlace());
            }
        }

        // ----- the ways on -----
        // Nobody has to click for bots. They go as soon as they are together, but not without the people they are
        // with. People click at the devices. A bot who lies there does not release his spirit, and no healer comes
        // back for him: he is brought along and can be raised where the others are.
        void CarryBots()
        {
            Place const target = GetFurthestPlace();
            if (IsBossDone(DATA_MUROZOND) || IsEncounterInProgress())
            {
                _carryPatience = 0;
                return;
            }

            std::vector<Player*> bots;
            std::vector<Player*> fallen;
            uint32 peopleAhead = 0;
            uint32 peopleBehind = 0;
            bool busy = false;              // somebody fights, or lies there and may be raised
            bool looting = false;
            bool livingAhead = false;
            instance->DoForAllPlayers([&](Player* player)
            {
                if (player->IsGameMaster() || player->GetMovementMgr().IsBeingTeleported())
                    return;

                Place const place = GetPlaceOf(*player);
                bool const behind = place != target;
                if (!player->IsAlive())
                {
                    if (behind && place != Place::Entrance && !player->HasPlayerFlag(PLAYER_FLAGS_GHOST))
                    {
                        busy = true;
                        if (IsBotPlayer(player))
                            fallen.push_back(player);
                    }
                    return;
                }

                if (!IsBotPlayer(player))
                    ++(behind ? peopleBehind : peopleAhead);
                else if (behind && !player->IsInCombat())
                    bots.push_back(player);

                busy = busy || (behind && player->IsInCombat());
                looting = looting || (behind && place != Place::Entrance);
                livingAhead = livingAhead || !behind;
            });

            if ((bots.empty() && (fallen.empty() || !livingAhead)) || (peopleBehind && !peopleAhead))
            {
                _carryPatience = 0;
                return;
            }

            if (++_carryPatience < (busy ? CARRY_LATECOMERS : looting ? CARRY_AFTER_BOSS : CARRY_ENTRANCE))
                return;

            _carryPatience = 0;
            for (Player* bot : bots)
                CarryTo(bot, target);
            for (Player* bot : fallen)
                BringTo(bot, target);
        }

        std::array<ObjectGuid, fragmentPos.size()> _fragmentGUIDs;
        std::array<ObjectGuid, platformPos.size()> _platformGUIDs;
        std::array<bool, platformPos.size()> _platformBroken = { };
        std::unordered_map<ObjectGuid, uint32> _lavaSeconds;
        std::unordered_map<ObjectGuid, uint32> _outsideSeconds;
        GuidSet _guardGUIDs;
        GuidSet _soldierGUIDs;
        GuidSet _fireWallGUIDs;
        ObjectGuid _nozdormuGUID;
        ObjectGuid _cacheGUID;
        uint32 _guardsLeft = std::numeric_limits<uint32>::max();
        uint32 _guardPatience = 0;
        uint32 _jainaPatience = 0;
        uint32 _fragmentPatience = 0;
        uint32 _carryPatience = 0;
        bool _countShown = false;
        bool _prepared = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_end_time_InstanceMapScript(map);
    }
};
}

void AddSC_instance_end_time()
{
    new EndTime::instance_end_time();
}
