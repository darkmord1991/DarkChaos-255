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

// Well of Eternity: the terrace, the crystals and their portals, walls of fire, the ways on after a wipe and what is
// saved; also the helpers that all files of this folder share.
// The course comes from ArgusCore and Legends-of-Azeroth (GPL version 2 or later), written anew here. Differences on
// purpose: this script alone decides which Illidan is there, so there is always exactly one; the dragons that carry the
// group in Cataclysm are left out; whoever stands at the entrance finds a way to the furthest place that is open.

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
#include "well_of_eternity.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <unordered_map>

namespace WellOfEternity
{
namespace
{
enum SchedulerGroups : uint32
{
    GROUP_DOORS             = 1
};

// 939001, the Peroth'arn of the terrace: the same groups as 55085
enum TerraceTexts : uint8
{
    SAY_HE_IS_NEAR          = 3,
    SAY_FELGUARD_HOLD       = 4,
    SAY_SECURE_COURTYARD    = 5
};

enum GuardianTexts : uint8
{
    SAY_PORTAL_CLOSES       = 0,
    SAY_GO_GO               = 1
};

// The ring of fire around the courtyard shuts a little after the pull, so that nobody who walks behind the others is
// shut out
constexpr Milliseconds DOOR_DELAY = 6s;

// The ways of bots know nothing of walls of fire: who has gone through one is brought back
constexpr Milliseconds RING_CHECK = 3s;

// After the last blow at a crystal
constexpr Milliseconds CRYSTAL_BURSTS = 2500ms;
constexpr Milliseconds BEAM_STEP = 150ms;
constexpr Milliseconds PORTAL_CLOSES = 7s;

// So long after the death of a demon nobody has noticed, the way opens anyway
constexpr uint32 DEMON_MISSING = 5;

// The Legion marches out of the palace as long as a portal is open
constexpr uint32 MARCH_EVERY = 8;

// Seconds until bots go on: from the entrance, from the queen (loot), and if some of them still fight or lie there
constexpr uint32 CARRY_ENTRANCE = 6;
constexpr uint32 CARRY_PALACE = 15;
constexpr uint32 CARRY_LATECOMERS = 25;

constexpr float ENTRANCE_RANGE = 35.0f;
constexpr float QUEEN_RANGE = 90.0f;
constexpr float DEVICE_RANGE = 3.0f;
constexpr float COURTYARD_RANGE = 72.0f;        // the walls of the ring stand 72 to 78 yd from its middle
constexpr float DEMON_RANGE = 40.0f;

// Those who fight so near to the place of a boss who still waits keep him from coming
constexpr float OTHER_FIGHT_RANGE = 60.0f;

// The Well lies south of this line, everything else north of it. No way leads across.
constexpr float WELL_SIDE_Y = -5450.0f;

// Behind the invisible wall, on the stairs to the palace
bool IsBehindPalaceWall(Position const& pos)
{
    return pos.GetPositionX() > 3380.0f && pos.GetPositionY() < -4982.0f && pos.GetPositionZ() > 195.0f;
}

// The ground below the balcony, where Illidan leaps to: no way leads out of it
bool IsBelowBalcony(Position const& pos)
{
    return pos.GetPositionX() > 3240.0f && pos.GetPositionX() < 3450.0f && pos.GetPositionY() < -5021.0f &&
        pos.GetPositionY() > WELL_SIDE_Y && pos.GetPositionZ() < 194.5f;
}

// Heights and distances up to this count as "the same floor"
constexpr float SAME_FLOOR = 8.0f;

Position const devicePos            = { 3221.69f, -5003.71f, 194.09f };

// The terrace: he looks down on it, and three of his guards stand around the felguard he leaves there
Position const terraceBossPos       = { 3190.38f, -4922.25f, 194.44f, 4.9f };
Position const terraceDoorPos       = { 3193.82f, -4930.96f, 189.58f };
Position const terraceExitPos       = { 3194.5f, -4921.0f, 194.4f, 1.57f };
constexpr float TERRACE_RANGE = 30.0f;

struct TerraceGuard
{
    uint32 entry;
    Position pos;
};

std::array<TerraceGuard, 3> const terraceGuards =
{{
    { NPC_CORRUPTED_ARCANIST,   { 3198.97f, -4942.58f, 189.61f, 1.6f } },
    { NPC_DREADLORD_DEFENDER,   { 3205.73f, -4946.15f, 189.61f, 2.0f } },
    { NPC_DREADLORD_DEFENDER,   { 3197.79f, -4950.24f, 189.61f, 1.7f } }
}};

std::array<Position, CRYSTAL_COUNT> const crystalPos =
{{
    { 3290.06f, -4990.85f, 181.07f },
    { 3448.94f, -4883.71f, 181.04f },
    { 3478.31f, -4851.18f, 194.13f }
}};

// The portal that each crystal feeds
std::array<Position, CRYSTAL_COUNT> const portalPos =
{{
    { 3257.21f, -4941.79f, 181.68f },
    { 3414.25f, -4842.99f, 181.7f },
    { 3287.82f, -4817.84f, 181.47f }
}};

Position const secondDemonPos       = { 3452.16f, -4804.71f, 189.81f };

// The two walls of fire before the third crystal; all other large ones are the ring around the courtyard
std::array<Position, 2> const crystalWallPos =
{{
    { 3452.66f, -4822.94f, 186.56f },
    { 3471.33f, -4809.06f, 188.92f }
}};

// They wait at the Well for the group
Position const tyrandePos           = { 3119.22f, -5568.16f, 19.37f, 5.64f };
Position const malfurionPos         = { 3125.55f, -5557.31f, 18.09f, 0.35f };

Position const marchStart           = { 3455.8f, -5080.19f, 213.68f, 2.1f };

constexpr std::array<uint32, CRYSTAL_COUNT> portalCredits = { CREDIT_PORTAL_1, CREDIT_PORTAL_2, CREDIT_PORTAL_3 };

DoorData const doorData[] =
{
    { 0, 0, DOOR_TYPE_ROOM }
};

ObjectData const creatureData[] =
{
    { BOSS_PEROTHARN,           DATA_PEROTHARN          },
    { BOSS_QUEEN_AZSHARA,       DATA_AZSHARA            },
    { BOSS_MANNOROTH,           DATA_MANNOROTH          },
    { NPC_ILLIDAN,              DATA_ILLIDAN            },
    { NPC_ILLIDAN_WELL,         DATA_ILLIDAN_WELL       },
    { NPC_TYRANDE,              DATA_TYRANDE            },
    { NPC_MALFURION,            DATA_MALFURION          },
    { NPC_VAROTHEN,             DATA_VAROTHEN           },
    { NPC_PEROTHARN_TERRACE,    DATA_PEROTHARN_TERRACE  },
    { 0,                        0                       }
};

BossBoundaryData const boundaries =
{
    { DATA_PEROTHARN,           new CircleBoundary(Position(3335.07f, -4891.54f), 85.0)     },
    { DATA_MANNOROTH,           new CircleBoundary(Position(3353.07f, -5736.21f), 120.0)    }
};

constexpr std::array<uint32, 10> trashEntries =
{
    NPC_LEGION_DEMON, NPC_CORRUPTED_ARCANIST, NPC_DREADLORD_DEFENDER, NPC_ETERNAL_CHAMPION, NPC_EYE_OF_THE_LEGION,
    NPC_HIGHMISTRESS_FROST, NPC_HIGHMISTRESS_FIRE, NPC_ROYAL_HANDMAIDEN, NPC_DOOMGUARD_ANNIHILATOR,
    NPC_ABYSSAL_DOOMBRINGER
};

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

template<std::size_t Count>
uint32 GetNearest(std::array<Position, Count> const& places, Position const& pos)
{
    uint32 nearest = 0;
    for (uint32 i = 1; i < Count; ++i)
        if (pos.GetExactDist2d(places[i]) < pos.GetExactDist2d(places[nearest]))
            nearest = i;
    return nearest;
}

// Three chains of invisible ones carry the beam from each crystal to its portal
uint32 GetChain(Position const& pos)
{
    if (pos.GetPositionY() < -4940.0f)
        return 0;

    return pos.GetPositionX() < 3455.0f && pos.GetPositionY() < -4845.0f ? 1 : 2;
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
            HitPlayer(caster, player, spellId,
                IsBotPlayer(player) || player->HasUnitState(UNIT_STATE_STUNNED) ? botShare : 1.0f);
    return uint32(found.size());
}

bool IsOnSpot(Position const& who, Position const& center, float radius)
{
    return who.GetExactDist2d(center) <= radius &&
        std::fabs(who.GetPositionZ() - center.GetPositionZ()) <= SAME_FLOOR;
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
    if (!script || !player->IsAlive() || player->IsInCombat() || !script->IsBossDone(DATA_PEROTHARN) ||
        script->IsEncounterInProgress())
        return false;

    if (script->IsBossDone(DATA_AZSHARA))
        CarryTo(player, wellPos);
    else
        CarryTo(player, script->GetData(DATA_STEPS) & STEP_QUEEN_REACHED ? overlookPos : palacePos);
    return true;
}

void UseDevice(Player* player)
{
    if (player->GetPositionY() > WELL_SIDE_Y)
        CarryForward(player);
    else if (player->IsAlive() && !player->IsInCombat())
        CarryTo(player, entrancePos);
}

Creature* CallDummy(Creature* summoner, Position const& place, Milliseconds time)
{
    return summoner->SummonCreature(NPC_WOE_DUMMY, place, TEMPSUMMON_TIMED_DESPAWN, uint32(time.count()));
}

std::vector<Creature*> GetTrash(WorldObject const* center, float range)
{
    std::list<Creature*> found;
    center->GetCreatureListWithEntryInGrid(found, std::vector<uint32>(trashEntries.begin(), trashEntries.end()), range);

    std::vector<Creature*> living;
    for (Creature* creature : found)
        if (creature->IsAlive() && creature->InSamePhase(center) &&
            !creature->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE))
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

void SayLater(TaskScheduler& scheduler, InstanceScript* instance, Milliseconds time, uint32 who, uint8 text)
{
    scheduler.Schedule(time, [instance, who, text](TaskContext /*context*/)
    {
        Creature* speaker = instance->GetCreature(who);
        if (speaker && speaker->IsAIEnabled)
            speaker->AI()->Talk(text);
    });
}

void Order(InstanceScript* instance, uint32 who, int32 action)
{
    Creature* creature = instance->GetCreature(who);
    if (creature && creature->IsAIEnabled)
        creature->AI()->DoAction(action);
}

void GiveCredit(Map* map, uint32 entry)
{
    map->DoForAllPlayers([entry](Player* player)
    {
        player->KilledMonsterCredit(entry);
    });
}

void HarmfulGround::Hurt(Creature* caster, uint32 spellId, float radius)
{
    if (_places.empty())
        return;

    HitPlayers(caster, spellId, [this, radius](Player const* player)
    {
        return std::any_of(_places.begin(), _places.end(), [player, radius](Place const& place)
        {
            return IsOnSpot(*player, place.center, radius);
        });
    }, GROUND_BOT_SHARE);

    // The last one may have died in it, and the reset has cleared the places
    for (Place& place : _places)
        --place.seconds;
    std::erase_if(_places, [](Place const& place)
    {
        return !place.seconds;
    });
}

// ---------------------------------------------------------------------------------
// WoeBossAI
// ---------------------------------------------------------------------------------
WoeBossAI::WoeBossAI(Creature* creature, uint32 bossId, uint8 deathText) : BossAI(creature, bossId),
    _encounterId(bossId), _deathText(deathText)
{
    // The scheduler of BossAI stands still during a cast or channel. What these bosses put on it must come in time,
    // and nothing of it casts into the middle of another spell.
    scheduler.ClearValidator();

    if (instance->GetData(DATA_BOSSES_SEEN) & (1 << bossId))
        _state = State::Ready;
}

void WoeBossAI::InitializeAI()
{
    // He stands at his place, whatever his spawn says: he must not stroll about while he waits or talks
    me->SetDefaultMovementType(IDLE_MOTION_TYPE);
    me->GetMotionMaster()->Initialize();

    if (!me->isDead() && _state == State::Waits)
    {
        if (HidesBefore())
            me->SetPhaseMask(PHASE_HIDDEN, true);
        SetUntouchable(true);
        show.Schedule(1s, [this](TaskContext context)
        {
            WaitForPlayers();
            if (_state == State::Waits)
                context.Repeat();
        });
    }

    BossAI::InitializeAI();
}

void WoeBossAI::Reset()
{
    BossAI::Reset();
    if (_state == State::Ready)
        SetUntouchable(false);
}

// Once a second as long as he waits: Illidan may have lost his way, and nobody shall stand here for nothing
void WoeBossAI::WaitForPlayers()
{
    Position const home = me->GetHomePosition();
    if (!CanCome() || !CheckGroup(me->GetMap(), home, GetShowRange()).close)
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

void WoeBossAI::DoAction(int32 action)
{
    if (action == ACTION_SHOW)
        BeginShow();
}

void WoeBossAI::BeginShow()
{
    if (_state != State::Waits || !me->IsAlive() || !CanCome())
        return;

    _state = State::Shows;
    me->SetPhaseMask(PHASE_WORLD, true);
    Show();
}

void WoeBossAI::GetReady(float pullRange)
{
    _state = State::Ready;
    instance->SetData(DATA_BOSSES_SEEN, 1 << _encounterId);
    me->SetPhaseMask(PHASE_WORLD, true);
    SetUntouchable(false);
    if (Player* player = SelectNearestPlayer(me, pullRange))
        AttackStart(player);
}

void WoeBossAI::SetUntouchable(bool untouchable)
{
    if (untouchable)
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    else
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
    me->SetImmuneToAll(untouchable);
    me->SetReactState(untouchable ? REACT_PASSIVE : REACT_AGGRESSIVE);
}

void WoeBossAI::UpdateAI(uint32 diff)
{
    if (_state != State::Ready)
        show.Update(diff);
    else
        BossAI::UpdateAI(diff);
}

bool WoeBossAI::StartEncounter(Unit* who)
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

void WoeBossAI::EnterEvadeMode(EvadeReason why)
{
    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    BossAI::EnterEvadeMode(why);
}

void WoeBossAI::JustDied(Unit* killer)
{
    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    BossAI::JustDied(killer);
    if (_deathText != NO_TEXT)
        Talk(_deathText);
}

Unit* WoeBossAI::SelectNonTank(float range)
{
    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, range, true, false))
        return target;

    return me->GetVictim();
}

void WoeBossAI::CastAt(Unit* target, uint32 spellId, bool triggered)
{
    if (target)
        DoCast(target, spellId, triggered);
}

// ---------------------------------------------------------------------------------
// The instance
// ---------------------------------------------------------------------------------
class instance_well_of_eternity : public InstanceMapScript
{
public:
    instance_well_of_eternity() : InstanceMapScript(WellOfEternityScriptName, MAP_WELL_OF_ETERNITY) { }

    struct instance_well_of_eternity_InstanceMapScript : public InstanceScript
    {
        instance_well_of_eternity_InstanceMapScript(Map* map) : InstanceScript(map) { }

        void Initialize() override
        {
            SetHeaders(DataHeader);
            SetBossNumber(WOE_ENCOUNTER_COUNT);
            SetPersistentDataCount(WOE_PERSISTENT_COUNT);
            LoadObjectData(creatureData, nullptr);
            LoadBossBoundaries(boundaries);

            // UpdateDoors() works the walls of fire, because they shut later than the core would do it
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
            BuildBeams();
            CallCompanions();
            UpdateDoors();
            if (!HasStep(STEP_ENTRY_OPEN))
                SetUpTerrace();
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);
            switch (creature->GetEntry())
            {
                case NPC_LEGION_DEMON:
                    if (creature->GetExactDist(terracePos) < DEMON_RANGE)
                        _terraceDemonGUID = creature->GetGUID();
                    else if (creature->GetExactDist(secondDemonPos) < DEMON_RANGE)
                        _secondDemonGUID = creature->GetGUID();
                    break;
                case NPC_LEGION_PORTAL:
                    AddToCrystal(creature, GetNearest(portalPos, *creature));
                    break;
                case NPC_CRYSTAL_STALKER:
                case NPC_CRYSTAL_SPARK:
                    AddToCrystal(creature, GetNearest(crystalPos, *creature));
                    break;
                case NPC_GUARDIAN_DEMON:
                    // Two of them stand beside their portal, the others leave with the last crystal
                    AddToCrystal(creature, creature->GetExactDist2d(3257.82f, -4867.4f) < 10.0f ? 0 :
                        creature->GetExactDist2d(3358.83f, -4897.36f) < 10.0f ? 1 : 2);
                    break;
                case NPC_PORTAL_CONNECTOR_1:
                case NPC_PORTAL_CONNECTOR_2:
                case NPC_PORTAL_CONNECTOR_3:
                    _connectorGUIDs[GetChain(*creature)].push_back(creature->GetGUID());
                    break;
                case NPC_CHROMIE:
                    AddToReward(creature, DATA_MANNOROTH);
                    break;
                default:
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);
            switch (go->GetEntry())
            {
                case GO_CRYSTAL_1:
                case GO_CRYSTAL_2:
                case GO_CRYSTAL_3:
                {
                    uint32 const crystal = GetNearest(crystalPos, *go);
                    _crystalGUIDs[crystal] = go->GetGUID();
                    if (IsCrystalBroken(crystal))
                        go->SetPhaseMask(PHASE_HIDDEN, true);
                    break;
                }
                case GO_COURTYARD_DOOR:
                case GO_FIRE_WALL_LARGE:
                case GO_FIRE_WALL_SMALL:
                case GO_INVISIBLE_WALL:
                    _doorGUIDs.insert(go->GetGUID());
                    HandleGameObject(ObjectGuid::Empty, IsDoorOpen(go), go);
                    break;
                case GO_ROYAL_CACHE:
                case GO_ROYAL_CACHE_HEROIC:
                    AddToReward(go, DATA_AZSHARA);
                    break;
                case GO_CACHE_OF_THE_ASPECTS:
                case GO_CACHE_OF_THE_ASPECTS_HEROIC:
                    AddToReward(go, DATA_MANNOROTH);
                    break;
                case GO_DEVICE_WELL:
                    // One of them stands where the group arrives, the other one where Mannoroth has fallen
                    if (go->GetExactDist(mannorothPos) < 80.0f)
                        AddToReward(go, DATA_MANNOROTH);
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_STEPS:
                    return GetPersistentData(PERSIST_STEPS);
                case DATA_ILLIDAN_POINT:
                    return GetPersistentData(PERSIST_ILLIDAN_POINT);
                case DATA_WELL_POINT:
                    return GetPersistentData(PERSIST_WELL_POINT);
                case DATA_BOSSES_SEEN:
                    return GetPersistentData(PERSIST_BOSSES_SEEN);
                default:
                    return 0;
            }
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_STEPS:
                    TakeStep(data);
                    break;
                case DATA_ILLIDAN_POINT:
                    StorePersistentData(PERSIST_ILLIDAN_POINT, data);
                    break;
                case DATA_WELL_POINT:
                    StorePersistentData(PERSIST_WELL_POINT, data);
                    break;
                case DATA_BOSSES_SEEN:
                    StorePersistentData(PERSIST_BOSSES_SEEN, GetPersistentData(PERSIST_BOSSES_SEEN) | data);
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

            if (type == DATA_PEROTHARN)
            {
                scheduler.CancelGroup(GROUP_DOORS);
                _ringShut = false;
                if (state == IN_PROGRESS)
                    scheduler.Schedule(DOOR_DELAY, GROUP_DOORS, [this](TaskContext context)
                    {
                        bool const late = _ringShut;
                        _ringShut = true;
                        if (!late)
                            UpdateDoors();
                        BringBotsIn(late);
                        context.Repeat(RING_CHECK);
                    });
                UpdateDoors();
            }

            if (state == DONE)
                BossDone(type);
            return true;
        }

        // Every boss waits for the one before him
        bool CheckRequiredBosses(uint32 bossId, Player const* player = nullptr) const override
        {
            if (_SkipCheckRequiredBosses(player))
                return true;

            return bossId == DATA_PEROTHARN || IsBossDone(bossId - 1);
        }

        void OnUnitDeath(Unit* unit) override
        {
            switch (unit->GetEntry())
            {
                case NPC_LEGION_DEMON:
                    GiveCredit(instance, CREDIT_LEGION_DEMON);
                    if (unit->GetGUID() == _terraceDemonGUID)
                        TakeStep(STEP_ENTRY_OPEN);
                    else if (unit->GetGUID() == _secondDemonGUID)
                        TakeStep(STEP_SECOND_DEMON);
                    break;
                case NPC_ROYAL_HANDMAIDEN:
                    GiveCredit(instance, CREDIT_HANDMAIDEN);
                    break;
                case NPC_VAROTHEN:
                    GiveCredit(instance, CREDIT_VAROTHEN);
                    break;
                default:
                    break;
            }
        }

    private:
        [[nodiscard]] bool HasStep(uint32 step) const { return GetPersistentData(PERSIST_STEPS) & step; }
        [[nodiscard]] bool IsCrystalBroken(uint32 crystal) const { return HasStep(GetCrystalStep(crystal)); }

        [[nodiscard]] bool AreAllCrystalsBroken() const
        {
            return (GetPersistentData(PERSIST_STEPS) & STEP_ALL_CRYSTALS) == STEP_ALL_CRYSTALS;
        }

        void TakeStep(uint32 step)
        {
            if (HasStep(step))
                return;

            StorePersistentData(PERSIST_STEPS, GetPersistentData(PERSIST_STEPS) | step);
            for (uint32 i = 0; i < CRYSTAL_COUNT; ++i)
                if (step == GetCrystalStep(i))
                    BreakCrystal(i);
            UpdateDoors();
        }

        void BossDone(uint32 bossId)
        {
            for (auto const& [guid, id] : _rewardGUIDs)
            {
                if (id != bossId)
                    continue;

                if (GameObject* object = instance->GetGameObject(guid))
                    object->SetPhaseMask(PHASE_WORLD, true);
                else if (Creature* creature = instance->GetCreature(guid))
                    creature->SetPhaseMask(PHASE_WORLD, true);
            }

            if (bossId == DATA_PEROTHARN)
            {
                // For those who were not there when a crystal broke
                for (uint32 credit : portalCredits)
                    GiveCredit(instance, credit);
            }
            else if (bossId == DATA_AZSHARA)
                scheduler.Schedule(1s, [this](TaskContext /*context*/)
                {
                    CallCompanions();
                });
        }

        // A cache, a device or somebody who comes when the boss is dead
        void AddToReward(WorldObject* reward, uint32 bossId)
        {
            _rewardGUIDs[reward->GetGUID()] = bossId;
            if (!IsBossDone(bossId))
                reward->SetPhaseMask(PHASE_HIDDEN, true);
        }

        // ----- walls of fire -----
        bool IsDoorOpen(GameObject const* door) const
        {
            bool const isDead = IsBossDone(DATA_PEROTHARN);
            switch (door->GetEntry())
            {
                case GO_COURTYARD_DOOR:
                    return HasStep(STEP_ENTRY_OPEN);
                case GO_INVISIBLE_WALL:
                    return isDead;
                case GO_FIRE_WALL_SMALL:
                    // Those across the stairs to the palace too: nobody can be caught between them and the
                    // invisible wall before the fight
                    break;
                default:
                    if (door->GetExactDist2d(terraceDoorPos) < 5.0f)
                        return HasStep(STEP_ENTRY_OPEN);

                    if (door->GetExactDist2d(crystalWallPos[GetNearest(crystalWallPos, *door)]) < 5.0f)
                        return HasStep(STEP_SECOND_DEMON) || isDead;
                    break;
            }
            return !_ringShut;
        }

        void UpdateDoors()
        {
            for (ObjectGuid const& guid : _doorGUIDs)
                if (GameObject* door = instance->GetGameObject(guid))
                    HandleGameObject(ObjectGuid::Empty, IsDoorOpen(door), door);
        }

        // The ring has shut: a bot that is outside would stand before it until the end. Later it may have run through a
        // wall; but who has died and come back stays at the entrance.
        void BringBotsIn(bool late)
        {
            instance->DoForAllPlayers([late](Player* player)
            {
                if (IsBotPlayer(player) && player->IsAlive() && !player->GetMovementMgr().IsBeingTeleported() &&
                    player->GetExactDist2d(courtyardPos) > COURTYARD_RANGE &&
                    (!late || player->GetExactDist(entrancePos) > ENTRANCE_RANGE))
                    CarryTo(player, courtyardPos);
            });
        }

        // ----- the crystals -----
        void AddToCrystal(Creature* creature, uint32 crystal)
        {
            _crystalHelperGUIDs[crystal].insert(creature->GetGUID());
            if (IsCrystalBroken(crystal))
                creature->SetPhaseMask(PHASE_HIDDEN, true);
        }

        // From the crystal to the portal, each at the next one of the following number
        void BuildBeams()
        {
            for (uint32 chain = 0; chain < CRYSTAL_COUNT; ++chain)
            {
                if (IsCrystalBroken(chain))
                    continue;

                Creature* last = nullptr;
                uint32 entry = NPC_PORTAL_CONNECTOR_1;
                std::vector<ObjectGuid>& beam = _beamGUIDs[chain];
                for (std::size_t i = 0; i < _connectorGUIDs[chain].size(); ++i)
                {
                    Position const from = last ? last->GetPosition() : crystalPos[chain];
                    Creature* next = nullptr;
                    for (ObjectGuid const& guid : _connectorGUIDs[chain])
                    {
                        Creature* connector = instance->GetCreature(guid);
                        if (connector && connector->GetEntry() == entry &&
                            std::find(beam.begin(), beam.end(), guid) == beam.end() &&
                            (!next || connector->GetExactDist(from) < next->GetExactDist(from)))
                            next = connector;
                    }

                    if (!next)
                        break;

                    beam.push_back(next->GetGUID());
                    if (last)
                        Join(last, next);
                    last = next;
                    entry = entry == NPC_PORTAL_CONNECTOR_3 ? uint32(NPC_PORTAL_CONNECTOR_1) : entry + 1;
                }

                for (ObjectGuid const& guid : _crystalHelperGUIDs[chain])
                    if (Creature* helper = instance->GetCreature(guid))
                    {
                        if (helper->GetEntry() == NPC_LEGION_PORTAL && last)
                            Join(last, helper);
                        else if (helper->GetEntry() == NPC_CRYSTAL_STALKER)
                            helper->CastSpell(helper, SPELL_CRYSTAL_SPARKS, true);
                    }
            }
        }

        static void Join(Creature* from, Creature const* to)
        {
            from->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, to->GetGUID());
            from->SetUInt32Value(UNIT_CHANNEL_SPELL, SPELL_PORTAL_BEAM);
        }

        void BreakCrystal(uint32 crystal)
        {
            GiveCredit(instance, portalCredits[crystal]);
            if (GameObject* go = instance->GetGameObject(_crystalGUIDs[crystal]))
                go->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);

            // The guardian that leaves first says so
            bool hasSpoken = false;
            for (ObjectGuid const& guid : _crystalHelperGUIDs[crystal])
            {
                Creature* helper = instance->GetCreature(guid);
                if (!helper)
                    continue;

                if (helper->GetEntry() == NPC_CRYSTAL_STALKER)
                    helper->CastSpell(helper, SPELL_CRYSTAL_MELTS, true);
                else if (helper->GetEntry() == NPC_GUARDIAN_DEMON && !hasSpoken && helper->IsAIEnabled)
                {
                    hasSpoken = true;
                    helper->AI()->Talk(crystal + 1 < CRYSTAL_COUNT ? SAY_PORTAL_CLOSES : SAY_GO_GO);
                }

                if (helper->GetEntry() == NPC_GUARDIAN_DEMON)
                    helper->GetMotionMaster()->MovePoint(1, portalPos[crystal], FORCED_MOVEMENT_RUN);
            }

            scheduler.Schedule(CRYSTAL_BURSTS, [this, crystal](TaskContext /*context*/)
            {
                Burst(crystal);
            });
            scheduler.Schedule(PORTAL_CLOSES, [this, crystal](TaskContext /*context*/)
            {
                for (ObjectGuid const& guid : _crystalHelperGUIDs[crystal])
                    if (Creature* helper = instance->GetCreature(guid))
                        helper->SetPhaseMask(PHASE_HIDDEN, true);
            });

            scheduler.Schedule(CRYSTAL_BURSTS, [this, crystal, next = std::size_t(0)](TaskContext context) mutable
            {
                if (next >= _beamGUIDs[crystal].size())
                    return;

                if (Creature* connector = instance->GetCreature(_beamGUIDs[crystal][next++]))
                {
                    connector->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, ObjectGuid::Empty);
                    connector->SetUInt32Value(UNIT_CHANNEL_SPELL, 0);
                }
                context.Repeat(BEAM_STEP);
            });
        }

        void Burst(uint32 crystal)
        {
            if (GameObject* go = instance->GetGameObject(_crystalGUIDs[crystal]))
                go->SetPhaseMask(PHASE_HIDDEN, true);

            for (ObjectGuid const& guid : _crystalHelperGUIDs[crystal])
            {
                Creature* helper = instance->GetCreature(guid);
                if (helper && helper->GetEntry() == NPC_CRYSTAL_STALKER)
                    helper->CastSpell(helper, SPELL_CRYSTAL_BURSTS, true);
                else if (helper && helper->GetEntry() == NPC_CRYSTAL_SPARK)
                    helper->SetPhaseMask(PHASE_HIDDEN, true);
            }
        }

        // ----- the terrace: Peroth'arn leaves a Legion Demon there -----
        void SetUpTerrace()
        {
            HoldTerraceDemon(true);
            instance->SummonCreature(NPC_PEROTHARN_TERRACE, terraceBossPos);
            for (TerraceGuard const& guard : terraceGuards)
                if (Creature* creature = instance->SummonCreature(guard.entry, guard.pos))
                {
                    creature->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                    creature->SetReactState(REACT_PASSIVE);
                    _terraceGuardGUIDs.insert(creature->GetGUID());
                }
        }

        void HoldTerraceDemon(bool hold)
        {
            Creature* demon = instance->GetCreature(_terraceDemonGUID);
            if (!demon || !demon->IsAlive())
                return;

            if (hold)
                demon->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
            else
                demon->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
            demon->SetImmuneToAll(hold);
            demon->SetReactState(hold ? REACT_PASSIVE : REACT_AGGRESSIVE);
            if (!hold)
                SetOnNearestPlayer(demon, 60.0f);
        }

        void BeginTerrace()
        {
            _terraceBegan = true;

            // Bots do not listen, and with a keystone nobody has the time
            bool const brief = IsGroupOfBots(instance) || IsKeystoneRunning(instance);
            if (!brief)
            {
                SayLater(scheduler, this, 500ms, DATA_PEROTHARN_TERRACE, SAY_HE_IS_NEAR);
                SayLater(scheduler, this, 7s, DATA_PEROTHARN_TERRACE, SAY_FELGUARD_HOLD);
                SayLater(scheduler, this, 11s, DATA_PEROTHARN_TERRACE, SAY_SECURE_COURTYARD);
            }
            else
                SayLater(scheduler, this, 500ms, DATA_PEROTHARN_TERRACE, SAY_FELGUARD_HOLD);

            scheduler.Schedule(brief ? 1500ms : 13s, [this](TaskContext /*context*/)
            {
                for (ObjectGuid const& guid : _terraceGuardGUIDs)
                    if (Creature* guard = instance->GetCreature(guid))
                    {
                        guard->GetMotionMaster()->MovePoint(1, terraceExitPos, FORCED_MOVEMENT_RUN, 0.0f, false);
                        guard->DespawnOrUnsummon(3s);
                    }
                if (Creature* perotharn = GetCreature(DATA_PEROTHARN_TERRACE))
                    perotharn->DespawnOrUnsummon(2s);
            });
            scheduler.Schedule(brief ? 3s : 15s, [this](TaskContext /*context*/)
            {
                _terraceDone = true;
                HoldTerraceDemon(false);
            });
        }

        // ----- Illidan, Tyrande and Malfurion -----
        void Call(uint32 data, uint32 entry, Position const& place)
        {
            if (!GetCreature(data) && !instance->SummonCreature(entry, place))
                LOG_ERROR("scripts.dc", "Well of Eternity 939: creature {} could not come", entry);
        }

        void CallCompanions()
        {
            if (!IsBossDone(DATA_PEROTHARN))
                Call(DATA_ILLIDAN, NPC_ILLIDAN, GetIllidanPlace(GetPersistentData(PERSIST_ILLIDAN_POINT)));

            if (!IsBossDone(DATA_AZSHARA))
                return;

            Position const place = GetWellPlace(GetPersistentData(PERSIST_WELL_POINT));
            Call(DATA_ILLIDAN_WELL, NPC_ILLIDAN_WELL, place);
            Call(DATA_TYRANDE, NPC_TYRANDE, GetPersistentData(PERSIST_WELL_POINT) ?
                Position(place.GetPositionX() - 2.0f, place.GetPositionY() + 2.0f, place.GetPositionZ() + 0.5f,
                    place.GetOrientation()) : tyrandePos);
            Call(DATA_MALFURION, NPC_MALFURION, malfurionPos);
        }

        // ----- where the players are: once a second -----
        void CheckPlaces()
        {
            if (!_prepared)
                return;

            // Whatever has taken one of them away: the way goes on only with them
            if (++_sinceCompanions >= 5)
            {
                _sinceCompanions = 0;
                CallCompanions();
            }

            CheckDemons();
            if (!_terraceBegan && !HasStep(STEP_ENTRY_OPEN) && CheckGroup(instance, terracePos, TERRACE_RANGE).close)
                BeginTerrace();

            bool peopleAreHere = false;
            std::vector<Player*> atDevice;
            std::vector<Player*> below;
            std::vector<Player*> tooFar;
            instance->DoForAllPlayers([&](Player* player)
            {
                if (player->IsGameMaster() || player->GetMovementMgr().IsBeingTeleported())
                    return;

                if (player->IsAlive() && IsBelowBalcony(*player))
                    below.push_back(player);
                if (IsBotPlayer(player))
                {
                    if (player->IsAlive() && !IsBossDone(DATA_PEROTHARN) && IsBehindPalaceWall(*player))
                        tooFar.push_back(player);
                    return;
                }

                peopleAreHere = true;
                if (player->IsAlive() && IsOnSpot(*player, devicePos, DEVICE_RANGE))
                    atDevice.push_back(player);
            });

            for (Player* player : atDevice)
                CarryForward(player);

            // Whoever has jumped after Illidan, and bots who have run through the invisible wall
            for (Player* player : below)
                CarryTo(player, IsBossDone(DATA_PEROTHARN) ? palacePos : entrancePos);
            for (Player* player : tooFar)
                CarryTo(player, GetIllidanPlace(GetPersistentData(PERSIST_ILLIDAN_POINT)));

            if (peopleAreHere && HasStep(STEP_ENTRY_OPEN) && !AreAllCrystalsBroken() && ++_sinceMarch >= MARCH_EVERY)
            {
                _sinceMarch = 0;
                instance->SummonCreature(NPC_LEGION_DEMON_MARCHING, marchStart, nullptr, 75 * IN_MILLISECONDS);
            }

            CarryPlayers();
        }

        // Their death opens the way. If one has gone in another way, nobody shall wait for it.
        void CheckDemons()
        {
            CheckDemon(_terraceDone, _terraceDemonGUID, STEP_ENTRY_OPEN, _terraceDemonMissing);
            CheckDemon(true, _secondDemonGUID, STEP_SECOND_DEMON, _secondDemonMissing);
        }

        void CheckDemon(bool fights, ObjectGuid const& guid, uint32 step, uint32& missing)
        {
            if (!fights || HasStep(step))
                return;

            Creature const* demon = instance->GetCreature(guid);
            missing = demon && demon->IsAlive() ? 0 : missing + 1;
            if (missing >= DEMON_MISSING)
                TakeStep(step);
        }

        // ----- the ways on: from the entrance, and from the palace to the Well -----
        // Nobody has to click. Bots go as soon as they are together, but not without the people they are with. People
        // are carried away from the queen's hall when they have had time enough for her cache; at the entrance they
        // walk into the device or click at it. A bot that lies dead in the palace does not release, and no healer comes
        // back for it: it is brought along and can be raised at the Well.
        void CarryPlayers()
        {
            bool const palaceEmpties = IsBossDone(DATA_AZSHARA);
            if (!IsBossDone(DATA_PEROTHARN) || IsBossDone(DATA_MANNOROTH) || IsEncounterInProgress())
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

                bool const beforeWell = player->GetPositionY() > WELL_SIDE_Y;
                if (!player->IsAlive())
                {
                    if (palaceEmpties && beforeWell && !player->HasPlayerFlag(PLAYER_FLAGS_GHOST))
                    {
                        busy = true;
                        if (IsBotPlayer(player))
                            fallen.push_back(player);
                    }
                    return;
                }

                bool const bot = IsBotPlayer(player);
                bool const behind = palaceEmpties ? beforeWell : player->GetExactDist(entrancePos) < ENTRANCE_RANGE;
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

                bool const atQueen = palaceEmpties && player->GetExactDist(queenPos) < QUEEN_RANGE;
                looting = looting || atQueen;
                if (bot)
                    bots.push_back(player);
                else if (atQueen)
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

            uint32 const patience = busy ? CARRY_LATECOMERS : looting ? CARRY_PALACE : CARRY_ENTRANCE;
            if (++_botPatience < patience)
                return;

            _botPatience = 0;
            for (Player* bot : bots)
                CarryForward(bot);
            for (Player* bot : fallen)
                CarryTo(bot, wellPos);
        }

        std::array<GuidSet, CRYSTAL_COUNT> _crystalHelperGUIDs;         // portal, sparks and guardians
        std::array<GuidVector, CRYSTAL_COUNT> _connectorGUIDs;
        std::array<GuidVector, CRYSTAL_COUNT> _beamGUIDs;               // the same ones in their order
        std::array<ObjectGuid, CRYSTAL_COUNT> _crystalGUIDs;
        std::unordered_map<ObjectGuid, uint32> _rewardGUIDs;            // what belongs to which boss
        GuidSet _doorGUIDs;
        GuidSet _terraceGuardGUIDs;
        ObjectGuid _terraceDemonGUID;
        ObjectGuid _secondDemonGUID;
        uint32 _terraceDemonMissing = 0;
        uint32 _secondDemonMissing = 0;
        uint32 _sinceCompanions = 0;
        uint32 _sinceMarch = 0;
        uint32 _botPatience = 0;
        uint32 _peoplePatience = 0;
        bool _terraceBegan = false;
        bool _terraceDone = false;
        bool _ringShut = false;
        bool _prepared = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_well_of_eternity_InstanceMapScript(map);
    }
};
}

void AddSC_instance_well_of_eternity()
{
    new WellOfEternity::instance_well_of_eternity();
}
