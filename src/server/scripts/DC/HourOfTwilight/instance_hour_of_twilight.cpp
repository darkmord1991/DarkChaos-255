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

// Hour of Twilight: walls of ice, ambushes, Thrall's stages, the ways on after a wipe and what is saved; also the
// helpers that all files of this folder share.
// The course comes from ArgusCore, MiauCore and Legends-of-Azeroth (GPL version 2 or later), written anew here.
// Differences on purpose: this script alone decides which Thrall is there, so there is always exactly one; the drakes
// to the temple are no vehicles; whoever stands at the entrance finds a way to the furthest place that is open.

#include "AreaBoundary.h"
#include "Containers.h"
#include "DC/MythicPlus/dc_mythicplus_run_manager.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "Log.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "WorldSession.h"
#include "hour_of_twilight.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace HourOfTwilight
{
namespace
{
enum SchedulerGroups : uint32
{
    GROUP_DOORS             = 1
};

enum HazeTexts : uint8
{
    EMOTE_DARK_HAZE         = 0
};

constexpr uint32 LAST_STAGE = 5;

// The stage of Thrall's way that ends at each boss
constexpr std::array<uint32, HOT_ENCOUNTER_COUNT> bossStages = { 2, 3, 5 };

// The wall before Arcurion shuts a little after the pull, so that nobody who walks behind the others is shut out
constexpr Milliseconds DOOR_DELAY = 6s;

// The wall behind him falls by then, whatever Thrall does
constexpr Milliseconds MELT_AT_THE_LATEST = 20s;

// After Asira's death: the drakes come, and Thrall flies ahead
constexpr Milliseconds DRAKES_COME = 6s;
constexpr Milliseconds THRALL_FLIES = 14s;

// Seconds until bots go on: from the entrance, from the canyon (loot), and if some of them still fight or lie there
constexpr uint32 CARRY_ENTRANCE = 6;
constexpr uint32 CARRY_CANYON = 15;
constexpr uint32 CARRY_LATECOMERS = 25;

constexpr float ENTRANCE_RANGE = 35.0f;
constexpr float CANYON_RANGE = 90.0f;
constexpr float DEVICE_RANGE = 3.0f;

// Those who fight so near to the place of a boss who still hides keep him from coming
constexpr float OTHER_FIGHT_RANGE = 60.0f;

// Everything up to the canyon lies east of this line, the temple west of it. No way leads across.
constexpr float TEMPLE_SIDE_X = 4080.0f;

// Heights and distances up to this count as "the same floor"
constexpr float SAME_FLOOR = 8.0f;

Position const devicePos        = { 4915.98f, 291.9f, 95.6f };

Position const drakePos[] =
{
    { 4315.38f, 556.96f, -8.3f, 2.9f },
    { 4295.5f, 561.2f, -7.7f, 2.7f },
    { 4276.0f, 571.0f, -6.6f, 2.7f },
    { 4248.82f, 584.81f, -5.8f, 5.99f }
};

// Monsters that nobody sees until somebody comes near
struct Ambush
{
    Position center;
    float trigger;          // how near somebody has to come
    uint32 look;            // the picture of their coming
    bool haze;              // the old gods send them: with the words of the haze, and a tentacle that lashes
    Position tentacle;
};

constexpr float AMBUSH_SIZE = 25.0f;

std::array<Ambush, 5> const ambushes =
{{
    { { 4929.3f, 267.9f, 97.5f },    20.0f, SPELL_SERVITOR_COMES, false, { } },
    { { 4908.4f, 228.4f, 99.1f },    20.0f, SPELL_SERVITOR_COMES, false, { } },
    { { 3906.71f, 252.47f, 8.3f },   38.0f, 0, true, { 3895.93f, 285.83f, 1.6f, 0.2f } },
    { { 3813.52f, 324.78f, -32.36f }, 48.0f, 0, true, { 3819.9f, 293.88f, -34.81f, 0.6f } },
    { { 3727.03f, 266.56f, -92.37f }, 42.0f, 0, true, { 3736.0f, 298.81f, -83.08f, 0.1f } }
}};

DoorData const doorData[] =
{
    { 0, 0, DOOR_TYPE_ROOM }
};

ObjectData const creatureData[] =
{
    { BOSS_ARCURION,            DATA_ARCURION           },
    { BOSS_ASIRA,               DATA_ASIRA              },
    { BOSS_BENEDICTUS,          DATA_BENEDICTUS         },
    { NPC_THRALL_ENTRANCE,      DATA_THRALL             },
    { NPC_THRALL_ARCURION,      DATA_THRALL             },
    { NPC_THRALL_ASIRA,         DATA_THRALL             },
    { NPC_THRALL_TUNNEL,        DATA_THRALL             },
    { NPC_THRALL_BENEDICTUS,    DATA_THRALL             },
    { 0,                        0                       }
};

ObjectData const gameObjectData[] =
{
    { GO_ENTRY_WALL,            DATA_ENTRY_WALL         },
    { GO_EXIT_WALL,             DATA_EXIT_WALL          },
    { 0,                        0                       }
};

BossBoundaryData const boundaries =
{
    { DATA_ARCURION,            new CircleBoundary(Position(4780.0f, 78.0f), 78.0)      },
    { DATA_ASIRA,               new CircleBoundary(Position(4265.0f, 573.0f), 85.0)     },
    { DATA_BENEDICTUS,          new CircleBoundary(Position(3546.42f, 272.74f), 85.0)   }
};

constexpr std::array<uint32, 11> trashEntries =
{
    NPC_FROZEN_SERVITOR, NPC_CRYSTALLINE_ELEMENTAL, NPC_FROZEN_SHARD, NPC_TWILIGHT_ASSASSIN, NPC_TWILIGHT_RANGER,
    NPC_TWILIGHT_SHADOW_WALKER, NPC_TWILIGHT_THUG, NPC_TWILIGHT_BRUISER, NPC_FACELESS_BRUTE,
    NPC_FACELESS_SHADOW_WEAVER, NPC_FACELESS_BORER
};

bool IsAmbusher(uint32 entry)
{
    return entry == NPC_FROZEN_SERVITOR || entry == NPC_FACELESS_BRUTE || entry == NPC_FACELESS_SHADOW_WEAVER ||
        entry == NPC_FACELESS_BORER;
}

// Not all on one spot. The ground slopes there, so each spot has its own height.
void CarryTo(Player* player, Position const& target)
{
    float const x = target.GetPositionX() + frand(-2.5f, 2.5f);
    float const y = target.GetPositionY() + frand(-2.5f, 2.5f);
    float z = player->GetMapHeight(x, y, target.GetPositionZ());
    if (std::fabs(z - target.GetPositionZ()) > 3.0f)
        z = target.GetPositionZ();
    player->NearTeleportTo(x, y, z + 0.5f, target.GetOrientation());
}
}

// ---------------------------------------------------------------------------------
// Shared helpers
// ---------------------------------------------------------------------------------
uint32 GetDifficultySpell(Unit const* unit, uint32 spellId)
{
    return sSpellMgr->GetSpellIdForDifficulty(spellId, unit);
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

GroupCheck CheckGroup(Map* map, Position const& center, float range)
{
    GroupCheck result;
    map->DoForAllPlayers([&](Player* player)
    {
        if (player->IsGameMaster() || !player->IsAlive())
            return;

        ++result.living;
        if (player->GetExactDist(center) > range)
            return;

        ++result.close;
        if (player->IsInCombat())
            ++result.fighting;
    });
    return result;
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

Player* SelectNearestPlayer(WorldObject const* center, float range)
{
    Player* nearest = nullptr;
    for (Player* player : GetPlayers(center, range))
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

uint32 HitPlayers(Creature* caster, uint32 spellId, PlayerCondition const& condition, float botShare)
{
    std::vector<Player*> const found = GetPlayers(caster, MAX_VISIBILITY_DISTANCE, condition);
    for (Player* player : found)
        if (player->IsAlive())
            HitPlayer(caster, player, spellId, IsBotPlayer(player) ? botShare : 1.0f);
    return uint32(found.size());
}

bool IsOnSpot(Position const& who, Position const& center, float radius)
{
    return who.GetExactDist2d(center) <= radius &&
        std::fabs(who.GetPositionZ() - center.GetPositionZ()) <= SAME_FLOOR;
}

LanePlace GetLanePlace(Position const& who, Position const& from, float angle)
{
    float const dx = who.GetPositionX() - from.GetPositionX();
    float const dy = who.GetPositionY() - from.GetPositionY();
    return { dx * std::cos(angle) + dy * std::sin(angle), std::fabs(dy * std::cos(angle) - dx * std::sin(angle)) };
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

bool CarryForward(Player* player)
{
    InstanceScript const* script = player->GetInstanceScript();
    if (!script || !player->IsAlive() || player->IsInCombat() || !script->IsBossDone(DATA_ARCURION))
        return false;

    CarryTo(player, script->IsBossDone(DATA_ASIRA) ? templePos : behindArcurionPos);
    return true;
}

Creature* CallDummy(Creature* summoner, Position const& place, Milliseconds time)
{
    return summoner->SummonCreature(NPC_HOT_DUMMY, place, TEMPSUMMON_TIMED_DESPAWN, uint32(time.count()));
}

std::vector<Creature*> GetTrash(WorldObject const* center, float range)
{
    std::list<Creature*> found;
    center->GetCreatureListWithEntryInGrid(found, std::vector<uint32>(trashEntries.begin(), trashEntries.end()), range);

    std::vector<Creature*> living;
    for (Creature* creature : found)
        if (creature->IsAlive() && creature->InSamePhase(center))
            living.push_back(creature);
    return living;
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

// ---------------------------------------------------------------------------------
// HotBossAI
// ---------------------------------------------------------------------------------
HotBossAI::HotBossAI(Creature* creature, uint32 bossId, uint8 deathText) : BossAI(creature, bossId),
    _encounterId(bossId), _deathText(deathText)
{
    // The scheduler of BossAI stands still during a cast or channel. What these bosses put on it must come in time,
    // and nothing of it casts into the middle of another spell.
    scheduler.ClearValidator();

    if (instance->GetData(DATA_BOSSES_SEEN) & (1 << bossId))
        _state = State::Ready;
}

void HotBossAI::InitializeAI()
{
    // He stands at his place, whatever his spawn says: he must not stroll about while he hides or talks
    me->SetDefaultMovementType(IDLE_MOTION_TYPE);
    me->GetMotionMaster()->Initialize();

    if (!me->isDead() && _state == State::Hidden)
    {
        me->SetPhaseMask(PHASE_HIDDEN, true);
        SetUntouchable(true);
        show.Schedule(1s, [this](TaskContext context)
        {
            WaitForPlayers();
            if (_state == State::Hidden)
                context.Repeat();
        });
    }

    BossAI::InitializeAI();
}

void HotBossAI::Reset()
{
    BossAI::Reset();
    if (_state == State::Ready)
        SetUntouchable(false);
}

// Once a second as long as he hides: Thrall may have lost his way, and nobody shall stand here for nothing
void HotBossAI::WaitForPlayers()
{
    Position const home = me->GetHomePosition();
    if (!instance->CheckRequiredBosses(_encounterId) || !CheckGroup(me->GetMap(), home, GetShowRange()).close)
    {
        _patience = 0;
        _fightTime = 0;
        return;
    }

    // Those on the way fight near his place: he does not come into the middle of that
    if (CheckGroup(me->GetMap(), home, OTHER_FIGHT_RANGE).fighting && ++_fightTime < LONGEST_FIGHT)
    {
        _patience = 0;
        return;
    }

    if (++_patience >= (IsGroupOfBots(me->GetMap()) ? 8u : 25u))
        BeginShow();
}

void HotBossAI::DoAction(int32 action)
{
    if (action == ACTION_SHOW)
        BeginShow();
}

// Nothing may keep him from coming but his own death
void HotBossAI::BeginShow()
{
    if (_state != State::Hidden || !me->IsAlive())
        return;

    _state = State::Shows;
    me->SetPhaseMask(PHASE_WORLD, true);

    // If the group has outrun Thrall, the right one comes now
    instance->SetData(DATA_THRALL_STAGE, bossStages[_encounterId]);
    Show();
}

void HotBossAI::GetReady(float pullRange)
{
    _state = State::Ready;
    instance->SetData(DATA_BOSSES_SEEN, 1 << _encounterId);
    me->SetPhaseMask(PHASE_WORLD, true);
    SetUntouchable(false);
    if (Player* player = SelectNearestPlayer(me, pullRange))
        AttackStart(player);
}

void HotBossAI::SetUntouchable(bool untouchable)
{
    if (untouchable)
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    else
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    me->SetImmuneToAll(untouchable);
    me->SetReactState(untouchable ? REACT_PASSIVE : REACT_AGGRESSIVE);
}

void HotBossAI::UpdateAI(uint32 diff)
{
    if (_state != State::Ready)
        show.Update(diff);
    else
        BossAI::UpdateAI(diff);
}

bool HotBossAI::StartEncounter(Unit* who)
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

void HotBossAI::EnterEvadeMode(EvadeReason why)
{
    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    BossAI::EnterEvadeMode(why);
}

void HotBossAI::JustDied(Unit* killer)
{
    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    BossAI::JustDied(killer);
    if (_deathText != NO_TEXT)
        Talk(_deathText);
}

Unit* HotBossAI::SelectNonTank(float range)
{
    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, range, true, false))
        return target;

    return me->GetVictim();
}

void HotBossAI::CastAt(Unit* target, uint32 spellId, bool triggered)
{
    if (target)
        DoCast(target, spellId, triggered);
}

void HotBossAI::OrderThrall(int32 action) const
{
    if (Creature* thrall = GetThrall())
        if (thrall->IsAIEnabled)
            thrall->AI()->DoAction(action);
}

// ---------------------------------------------------------------------------------
// The instance
// ---------------------------------------------------------------------------------
class instance_hour_of_twilight : public InstanceMapScript
{
public:
    instance_hour_of_twilight() : InstanceMapScript(HourOfTwilightScriptName, MAP_HOUR_OF_TWILIGHT) { }

    struct instance_hour_of_twilight_InstanceMapScript : public InstanceScript
    {
        instance_hour_of_twilight_InstanceMapScript(Map* map) : InstanceScript(map) { }

        void Initialize() override
        {
            SetHeaders(DataHeader);
            SetBossNumber(HOT_ENCOUNTER_COUNT);
            SetPersistentDataCount(HOT_PERSISTENT_COUNT);
            LoadObjectData(creatureData, gameObjectData);
            LoadBossBoundaries(boundaries);

            // UpdateWalls() works the walls, because the first one shuts later than the core would do it
            LoadDoorData(doorData);

            scheduler.Schedule(1s, [this](TaskContext context)
            {
                CheckPlaces();
                context.Repeat();
            });
        }

        // The first one who comes in sets up what a saved instance needs: by then its states are known
        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);

            if (_prepared)
                return;

            _prepared = true;
            _wallMelted = IsBossDone(DATA_ARCURION);
            FindRightStage();
            CallThrall();
            UpdateWalls();
            if (IsBossDone(DATA_ASIRA))
                CallDrakes();
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);
            uint32 const entry = creature->GetEntry();
            if (entry != NPC_DARK_HAZE && !IsAmbusher(entry))
                return;

            for (std::size_t i = 0; i < ambushes.size(); ++i)
            {
                if (creature->GetExactDist(ambushes[i].center) > AMBUSH_SIZE)
                    continue;

                if (entry == NPC_DARK_HAZE)
                    _hazeGUIDs[i] = creature->GetGUID();
                else
                {
                    _ambusherGUIDs[i].insert(creature->GetGUID());
                    if (!(_awake & (1 << i)))
                        creature->SetPhaseMask(PHASE_HIDDEN, true);
                }
                return;
            }
        }

        void OnCreatureRemove(Creature* creature) override
        {
            InstanceScript::OnCreatureRemove(creature);
            for (GuidSet& guids : _ambusherGUIDs)
                guids.erase(creature->GetGUID());
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);
            switch (go->GetEntry())
            {
                case GO_ENTRY_WALL:
                    HandleGameObject(ObjectGuid::Empty, GetBossState(DATA_ARCURION) != IN_PROGRESS, go);
                    break;
                case GO_EXIT_WALL:
                    HandleGameObject(ObjectGuid::Empty, IsBossDone(DATA_ARCURION), go);
                    break;
                case GO_PORTAL_STORMWIND:
                case GO_PORTAL_ORGRIMMAR:
                    _portalGUIDs.insert(go->GetGUID());
                    if (!IsBossDone(DATA_BENEDICTUS))
                        go->SetPhaseMask(PHASE_HIDDEN, true);
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_THRALL_STAGE:
                    return GetPersistentData(PERSIST_STAGE);
                case DATA_THRALL_POINT:
                    return GetPersistentData(PERSIST_POINT);
                case DATA_BOSSES_SEEN:
                    return GetPersistentData(PERSIST_BOSSES_SEEN);
                case DATA_MELT_WALL:
                    return uint32(_wallMelted);
                default:
                    return 0;
            }
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_THRALL_STAGE:
                    // He asks for this himself, so he must not vanish while his script still runs
                    scheduler.Schedule(200ms, [this, data](TaskContext /*context*/)
                    {
                        StartStage(data);
                    });
                    break;
                case DATA_THRALL_POINT:
                    StorePersistentData(PERSIST_POINT, data);
                    break;
                case DATA_BOSSES_SEEN:
                    StorePersistentData(PERSIST_BOSSES_SEEN, GetPersistentData(PERSIST_BOSSES_SEEN) | data);
                    break;
                case DATA_MELT_WALL:
                    MeltWall();
                    break;
                default:
                    break;
            }
        }

        // While the instance loads, the states are still "to be decided" and nothing here runs: OnPlayerEnter and the
        // two OnCreate functions set up a saved instance
        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            scheduler.CancelGroup(GROUP_DOORS);
            if (state == IN_PROGRESS)
            {
                SetData(DATA_THRALL_STAGE, bossStages[type]);
                scheduler.Schedule(DOOR_DELAY, GROUP_DOORS, [this](TaskContext /*context*/)
                {
                    UpdateWalls();
                });
            }
            else
                UpdateWalls();

            if (state == DONE)
                BossDied(type);
            return true;
        }

        // Every boss waits for the one before him. Without this one could be reached only by a game master anyway.
        bool CheckRequiredBosses(uint32 bossId, Player const* player = nullptr) const override
        {
            if (_SkipCheckRequiredBosses(player))
                return true;

            return bossId == DATA_ARCURION || IsBossDone(bossId - 1);
        }

    private:
        void BossDied(uint32 bossId)
        {
            switch (bossId)
            {
                case DATA_ARCURION:
                    scheduler.Schedule(MELT_AT_THE_LATEST, [this](TaskContext /*context*/)
                    {
                        MeltWall();
                    });
                    break;
                case DATA_ASIRA:
                    scheduler.Schedule(DRAKES_COME, [this](TaskContext /*context*/)
                    {
                        CallDrakes();
                    });
                    scheduler.Schedule(THRALL_FLIES, [this](TaskContext /*context*/)
                    {
                        StartStage(4);
                    });
                    break;
                case DATA_BENEDICTUS:
                    for (ObjectGuid const& guid : _portalGUIDs)
                        if (GameObject* portal = instance->GetGameObject(guid))
                            portal->SetPhaseMask(PHASE_WORLD, true);
                    break;
                default:
                    break;
            }
        }

        void UpdateWalls()
        {
            HandleGameObject(DATA_ENTRY_WALL, GetBossState(DATA_ARCURION) != IN_PROGRESS);
            HandleGameObject(DATA_EXIT_WALL, IsBossDone(DATA_ARCURION) && _wallMelted);
        }

        void MeltWall()
        {
            if (!IsBossDone(DATA_ARCURION))
                return;

            _wallMelted = true;
            UpdateWalls();
        }

        // ----- Thrall -----
        // What was saved may be older than the last dead boss, and a game master may have killed one out of turn
        void FindRightStage()
        {
            uint32 stage = std::clamp(GetPersistentData(PERSIST_STAGE), 1u, LAST_STAGE);
            uint32 point = GetPersistentData(PERSIST_STAGE) ? GetPersistentData(PERSIST_POINT) : 0;

            uint32 first = 1;
            uint32 last = 2;
            if (IsBossDone(DATA_BENEDICTUS))
                first = last = LAST_STAGE;
            else if (IsBossDone(DATA_ASIRA))
            {
                first = 4;
                last = LAST_STAGE;
            }
            else if (IsBossDone(DATA_ARCURION))
            {
                first = 2;
                last = 3;
            }

            if (stage < first || stage > last)
            {
                stage = stage < first ? first : last;
                point = 0;
            }

            StorePersistentData(PERSIST_STAGE, stage);
            StorePersistentData(PERSIST_POINT, point);
        }

        void StartStage(uint32 stage)
        {
            if (stage <= GetPersistentData(PERSIST_STAGE) || stage > LAST_STAGE)
                return;

            StorePersistentData(PERSIST_STAGE, stage);
            StorePersistentData(PERSIST_POINT, 0);
            if (Creature* thrall = GetCreature(DATA_THRALL))
                thrall->DespawnOrUnsummon();
            CallThrall();
        }

        void CallThrall()
        {
            ThrallPlace const place = GetThrallPlace(GetPersistentData(PERSIST_STAGE),
                GetPersistentData(PERSIST_POINT));
            if (place.entry && !instance->SummonCreature(place.entry, place.pos))
                LOG_ERROR("scripts.dc", "Hour of Twilight 940: Thrall {} could not come", place.entry);
        }

        // ----- where the players are: once a second -----
        void CheckPlaces()
        {
            if (!_prepared)
                return;

            // Whatever has taken him away: the way goes on only with him
            if (!GetCreature(DATA_THRALL) && ++_thrallMissing >= 5)
            {
                _thrallMissing = 0;
                CallThrall();
            }

            uint32 inTrap = 0;
            std::vector<Player*> atDevice;
            instance->DoForAllPlayers([&](Player* player)
            {
                if (player->IsGameMaster() || !player->IsAlive() || player->GetMovementMgr().IsBeingTeleported())
                    return;

                for (std::size_t i = 0; i < ambushes.size(); ++i)
                    if (player->GetExactDist(ambushes[i].center) < ambushes[i].trigger)
                        inTrap |= 1 << i;

                if (!IsBotPlayer(player) && IsOnSpot(*player, devicePos, DEVICE_RANGE))
                    atDevice.push_back(player);
            });

            for (std::size_t i = 0; i < ambushes.size(); ++i)
                if ((inTrap & ~_awake) & (1 << i))
                    Wake(i);

            for (Player* player : atDevice)
                CarryForward(player);

            CarryPlayers();
        }

        void Wake(std::size_t index)
        {
            _awake |= 1 << index;
            Ambush const& ambush = ambushes[index];
            if (ambush.haze)
            {
                if (Creature* haze = instance->GetCreature(_hazeGUIDs[index]))
                {
                    haze->CastSpell(haze, SPELL_DARK_HAZE, true);
                    if (haze->IsAIEnabled)
                        haze->AI()->Talk(EMOTE_DARK_HAZE);
                }

                instance->SummonCreature(NPC_FLAILING_TENTACLE, ambush.tentacle, nullptr, 45 * IN_MILLISECONDS);
            }

            for (ObjectGuid const& guid : _ambusherGUIDs[index])
            {
                Creature* creature = instance->GetCreature(guid);
                if (!creature)
                    continue;

                creature->SetPhaseMask(PHASE_WORLD, true);
                if (!creature->IsAlive())
                    continue;

                if (ambush.look)
                    creature->CastSpell(creature, ambush.look, true);
                creature->m_Events.AddEventAtOffset([creature]
                {
                    SetOnNearestPlayer(creature, 80.0f);
                }, 1500ms);
            }
        }

        // ----- the ways on: from the entrance, and from the canyon to the temple -----
        void CallDrakes()
        {
            if (_drakesCame)
                return;

            _drakesCame = true;
            for (Position const& pos : drakePos)
                instance->SummonCreature(NPC_LIFE_WARDEN, pos);
        }

        // Nobody has to click. Bots go as soon as they are together, but not without the people they are with. People
        // are carried out of the canyon when the drakes have waited long enough; at the entrance they walk into the
        // device or click at it. A bot who lies in the canyon does not release his spirit, and no healer comes back for
        // him: he is brought along and can be raised at the temple.
        void CarryPlayers()
        {
            bool const canyonEmpties = IsBossDone(DATA_ASIRA);
            if (!IsBossDone(DATA_ARCURION) || IsBossDone(DATA_BENEDICTUS) || IsEncounterInProgress())
            {
                _botPatience = 0;
                _peoplePatience = 0;
                return;
            }

            std::vector<Player*> bots;
            std::vector<Player*> fallen;
            std::vector<Player*> people;
            uint32 peopleAhead = 0;
            uint32 peopleBehind = 0;
            bool busy = false;              // somebody fights, or lies there and may be raised
            bool looting = false;
            bool livingAhead = false;
            instance->DoForAllPlayers([&](Player* player)
            {
                if (player->IsGameMaster() || player->GetMovementMgr().IsBeingTeleported())
                    return;

                if (!player->IsAlive())
                {
                    if (canyonEmpties && player->GetPositionX() > TEMPLE_SIDE_X &&
                        !player->HasPlayerFlag(PLAYER_FLAGS_GHOST))
                    {
                        busy = true;
                        if (IsBotPlayer(player))
                            fallen.push_back(player);
                    }
                    return;
                }

                bool const bot = IsBotPlayer(player);
                bool const behind = canyonEmpties ? player->GetPositionX() > TEMPLE_SIDE_X :
                    player->GetExactDist(entrancePos) < ENTRANCE_RANGE;
                if (!bot)
                    ++(behind ? peopleBehind : peopleAhead);
                if (!behind)
                {
                    livingAhead = true;
                    return;
                }

                if (player->IsInCombat())
                {
                    busy = true;
                    return;
                }

                bool const inCanyon = canyonEmpties && player->GetExactDist(canyonEndPos) < CANYON_RANGE;
                looting = looting || inCanyon;
                if (bot)
                    bots.push_back(player);
                else if (inCanyon)
                    people.push_back(player);
            });

            _peoplePatience = people.empty() ? 0 : _peoplePatience + 1;
            if (_peoplePatience >= LONGEST_WAIT)
            {
                _peoplePatience = 0;
                for (Player* player : people)
                    CarryForward(player);
            }

            if ((bots.empty() && (fallen.empty() || !livingAhead)) || (peopleBehind && !peopleAhead))
            {
                _botPatience = 0;
                return;
            }

            uint32 const patience = busy ? CARRY_LATECOMERS : looting ? CARRY_CANYON : CARRY_ENTRANCE;
            if (++_botPatience < patience)
                return;

            _botPatience = 0;
            for (Player* bot : bots)
                CarryForward(bot);
            for (Player* bot : fallen)
                CarryTo(bot, templePos);
        }

        std::array<GuidSet, ambushes.size()> _ambusherGUIDs;
        std::array<ObjectGuid, ambushes.size()> _hazeGUIDs;
        GuidSet _portalGUIDs;
        uint32 _awake = 0;              // bits: this ambush has begun
        uint32 _botPatience = 0;
        uint32 _peoplePatience = 0;
        uint32 _thrallMissing = 0;
        bool _wallMelted = false;
        bool _drakesCame = false;
        bool _prepared = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_hour_of_twilight_InstanceMapScript(map);
    }
};
}

void AddSC_instance_hour_of_twilight()
{
    new HourOfTwilight::instance_hour_of_twilight();
}
