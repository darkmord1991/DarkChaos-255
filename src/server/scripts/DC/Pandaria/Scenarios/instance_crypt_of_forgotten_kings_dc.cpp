/*
 * Crypt of Forgotten Kings (map 1030) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (instance_crypt_of_forgotten_kings.cpp and crypt_of_forgotten_kings.cpp of
 * src/server/scripts/Pandaria/Scenarios/CryptOfForgottenKings at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_crypt_of_forgotten_kings      map 1030
 *
 * Four stages:
 *   Find Jin Ironfist          the teacher of the lost scouts, possessed by the sha.
 *   Cleanse the Pool of Life   40 Essences of Hate.
 *   The hall of the guardians  two statues come to life, the last one falls in front of the vault.
 *   The Abomination of Anger   down through the vault. It comes when its three fires are out.
 *
 * DC deltas vs LoA:
 *   * The traps are places the script knows (MoP: ten areatrigger entities). Whoever steps on one gets it, then it
 *     rests for a while. A trap costs a tenth of the health at most.
 *   * The pool also gets clean by itself, one point in five seconds: the stage ends without anybody who can fight well.
 *   * The Abomination waits for the three Shadows of Anger, so the way through the lower hall has a goal.
 *   * Not here: the power bar of Uncontrolled Anger (it is an aura), the urn's loot.
 */

#include "Creature.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "SharedDefines.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "crypt_of_forgotten_kings_dc.h"
#include "pandaria_scenario.h"
#include <algorithm>
#include <cmath>
#include <iterator>
#include <list>
#include <vector>

using namespace CryptOfForgottenKings;

namespace
{
enum Texts
{
    SAY_INTRUDERS               = 0             // 61766
};

enum Spells
{
    SPELL_STONE_FORM            = 117838,
    SPELL_FIRE_TRAP             = 119667,
    SPELL_KNOCKBACK_TRAP        = 120365
};

enum WorldStates
{
    WORLD_STATE_STAGE_IRONFIST  = 9700,
    WORLD_STATE_STAGE_POOL      = 9701,
    WORLD_STATE_STAGE_HALL      = 9702,
    WORLD_STATE_STAGE_ANGER     = 9703,
    WORLD_STATE_FINISHED        = 9704,
    WORLD_STATE_POOL            = 9705,         // of 40
    WORLD_STATE_SHADOWS         = 9706
};

enum class TrapKind : uint8
{
    Fire,
    Lightning,
    Knockback,
    Statue                                      // wakes the quilen beside it
};

struct Trap
{
    TrapKind Kind;
    Position Where;
};

struct Checkpoint
{
    uint32 Stage;                               // not before this one
    Position Where;
};

ObjectData const creatureData[] =
{
    { NPC_CRYPT_GUARDIAN_HALL,  DATA_HALL_GUARDIAN  },
    { NPC_CRYPT_GUARDIAN_VAULT, DATA_VAULT_GUARDIAN },
    { 0,                        0                   }
};

ObjectData const objectData[] =
{
    { GO_HALL_DOOR,             DATA_HALL_DOOR      },
    { GO_VAULT_DOOR,            DATA_VAULT_DOOR     },
    { GO_SHA_CORRUPTION,        DATA_SHA_CORRUPTION },
    { 0,                        0                   }
};

Trap const Traps[] =
{
    { TrapKind::Fire,      { 818.7f, 2384.6f, 82.1f } },
    { TrapKind::Fire,      { 825.3f, 2317.6f, 82.1f } },
    { TrapKind::Fire,      { 718.2f, 2360.5f, 82.4f } },
    { TrapKind::Fire,      { 656.5f, 2341.7f, 82.4f } },
    { TrapKind::Fire,      { 796.1f, 2479.7f, 82.5f } },
    { TrapKind::Lightning, { 812.4f, 2366.2f, 82.1f } },
    { TrapKind::Lightning, { 743.0f, 2347.5f, 82.4f } },
    { TrapKind::Lightning, { 694.7f, 2341.8f, 82.4f } },
    { TrapKind::Lightning, { 784.1f, 2443.3f, 82.4f } },
    { TrapKind::Lightning, { 814.1f, 2461.5f, 82.4f } },
    { TrapKind::Knockback, { 818.7f, 2335.8f, 82.1f } },
    { TrapKind::Knockback, { 767.5f, 2317.5f, 82.1f } },
    { TrapKind::Knockback, { 662.8f, 2335.5f, 82.3f } },
    { TrapKind::Knockback, { 587.2f, 2366.5f, 67.5f } },
    { TrapKind::Knockback, { 760.1f, 2461.6f, 82.4f } },
    { TrapKind::Statue,    { 593.5f, 2384.8f, 67.5f } },
    { TrapKind::Statue,    { 593.7f, 2347.8f, 67.5f } },
    { TrapKind::Statue,    { 593.5f, 2323.4f, 67.5f } },
    { TrapKind::Statue,    { 621.0f, 2353.8f, 82.6f } }     // in front of the urn: both of the vault
};

Checkpoint const Checkpoints[] =
{
    { STAGE_IRONFIST,    { 893.0f, 2353.9f, 97.6f, 3.13f } },
    { STAGE_IRONFIST,    { 802.1f, 2354.0f, 82.3f, 1.57f } },
    { STAGE_IRONFIST,    { 802.0f, 2462.0f, 82.6f, 1.57f } },
    { STAGE_POOL,        { 712.0f, 2467.0f, 75.4f, 3.14f } },
    { STAGE_HALL,        { 745.0f, 2354.0f, 82.6f, 3.14f } },
    { STAGE_ABOMINATION, { 632.0f, 2354.0f, 82.6f, 3.14f } },
    { STAGE_ABOMINATION, { 623.0f, 2355.0f, 63.4f, 0.0f  } },
    { STAGE_ABOMINATION, { 701.0f, 2354.0f, 45.1f, 0.0f  } }
};

Position const Ironfist = { 797.1f, 2486.0f, 82.7f, 4.81f };
Position const Pool = { 700.7f, 2467.4f, 75.0f, 0.0f };
Position const HallDoor = { 751.8f, 2353.9f, 82.6f, 3.14f };
Position const VaultDoor = { 639.4f, 2353.9f, 82.6f, 3.14f };
Position const WayDown = { 587.2f, 2354.0f, 67.7f, 3.14f };
Position const AbominationComes = { 749.9f, 2353.5f, 52.8f, 3.01f };
Position const SnowComes = { 741.0f, 2350.0f, 52.8f, 0.4f };

Position const AmbushFrom[] =
{
    { 802.3f, 2406.0f, 82.6f, 1.58f },
    { 802.3f, 2402.0f, 82.6f, 1.58f }
};

Position const EssencesFrom[] =
{
    { 700.7f, 2453.9f, 75.4f, 3.52f },
    { 696.5f, 2459.9f, 74.6f, 2.96f },
    { 698.8f, 2463.0f, 73.9f, 3.92f },
    { 703.2f, 2465.0f, 73.9f, 1.98f },
    { 705.1f, 2479.3f, 75.4f, 4.10f },
    { 694.3f, 2448.4f, 75.4f, 0.89f },
    { 694.2f, 2469.9f, 74.2f, 3.13f },
    { 692.8f, 2459.4f, 75.2f, 3.10f },
    { 713.9f, 2469.8f, 75.4f, 6.08f },
    { 712.4f, 2460.3f, 75.4f, 3.19f },
    { 711.3f, 2476.0f, 75.4f, 2.44f }
};

uint32 const PoolWanted = 40;
uint32 const EssencesAtOnce = 4;
uint32 const MostEssences[DCPandaria::ScenarioMaxPlayers] = { 6, 9, 12 };

float const OneFloor = 10.0f;                   // the halls lie above each other
float const TrapRange = 2.2f;
float const AmbushRange = 40.0f;                // from the first steps out of Ironfist's room
float const HallGuardianRange = 22.0f;
float const PoolRange = 55.0f;
float const AbominationRange = 75.0f;           // from the middle of the lower hall
float const CheckpointRange = 14.0f;

uint32 const TrapInterval = 200;
uint32 const TrapRests = 25 * IN_MILLISECONDS;
uint32 const StepInterval = 1 * IN_MILLISECONDS;
uint32 const WaveInterval = 8 * IN_MILLISECONDS;
uint32 const PoolGrowsAfter = 5 * IN_MILLISECONDS;
}

class instance_crypt_of_forgotten_kings : public InstanceMapScript
{
public:
    instance_crypt_of_forgotten_kings() : InstanceMapScript(CFKScriptName, MapCrypt) { }

    struct instance_crypt_of_forgotten_kings_InstanceMapScript : public DCPandaria::ScenarioInstance
    {
        instance_crypt_of_forgotten_kings_InstanceMapScript(Map* map) : ScenarioInstance(map,
            {
                { WORLD_STATE_STAGE_IRONFIST, "Search the crypt for the scouts' teacher, Jin Ironfist!"            },
                { WORLD_STATE_STAGE_POOL,     "The sha has spoiled the Pool of Life. Destroy the Essences of Hate!" },
                { WORLD_STATE_STAGE_HALL,     "The pool is clean, but the guardians of the crypt are awake!"        },
                { WORLD_STATE_STAGE_ANGER,
                    "The vault is open. Go down, put out the three Shadows of Anger and face the Abomination!"      },
                { WORLD_STATE_FINISHED,       "The Crypt of Forgotten Kings is at peace. Novice Snow leads you out." }
            }, NPC_ABOMINATION_OF_ANGER, Checkpoints[0].Where)
        {
            SetHeaders(DataHeader);
            SetBossNumber(ENCOUNTER_COUNT);
            LoadObjectData(creatureData, objectData);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            ScenarioInstance::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_QUILEN_STATUE:
                    creature->SetReactState(REACT_PASSIVE);
                    _statues.push_back(creature->GetGUID());
                    break;
                case NPC_SHADOWS_OF_ANGER:
                    _shadows.push_back(creature->GetGUID());
                    break;
                case NPC_WOUNDED_SHADO_PAN:
                    creature->SetHealth(creature->CountPctFromMaxHealth(10));
                    break;
                default:
                    break;
            }
        }

        void OnUnitDeath(Unit* unit) override
        {
            ScenarioInstance::OnUnitDeath(unit);
            if (unit->GetEntry() == NPC_ESSENCE_OF_HATE && GetStage() == STAGE_POOL)
                ++_cleansed;
        }

        void Update(uint32 diff) override
        {
            ScenarioInstance::Update(diff);
            if (IsFinished())
            {
                ShowSnow();
                return;
            }

            if (!GetAnyPlayer())
            {
                GiveUp();
                return;
            }

            UpdateTraps(diff);

            _waveTimer += diff;
            _poolTimer += diff;
            if (_stepTimer > diff)
            {
                _stepTimer -= diff;
                return;
            }

            _stepTimer = StepInterval;
            UpdateDoors();
            UpdateCheckpoint();
            switch (GetStage())
            {
                case STAGE_IRONFIST:
                    UpdateIronfist();
                    break;
                case STAGE_POOL:
                    UpdatePool();
                    break;
                case STAGE_HALL:
                    UpdateHall();
                    break;
                case STAGE_ABOMINATION:
                    UpdateAbomination();
                    break;
                default:
                    break;
            }
        }

    private:
        // The first player who stands there, on the same floor
        Player* FindPlayerNear(Position const& where, float range) const
        {
            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster() && player->GetExactDist2d(&where) < range
                        && std::fabs(player->GetPositionZ() - where.GetPositionZ()) < OneFloor)
                        return player;

            return nullptr;
        }

        bool IsDead(uint32 dataType)
        {
            Creature const* creature = GetCreature(dataType);
            return !creature || !creature->IsAlive();
        }

        // Everybody is dead or gone: the essences leave, the others go home by themselves.
        void GiveUp()
        {
            DespawnEssences();
        }

        // After a restart of the server they are closed again.
        void UpdateDoors()
        {
            OpenDoor(DATA_HALL_DOOR, GetStage() >= STAGE_HALL);
            OpenDoor(DATA_VAULT_DOOR, GetStage() >= STAGE_ABOMINATION);

            if (GetStage() > STAGE_POOL)
                if (GameObject* corruption = GetGameObject(DATA_SHA_CORRUPTION))
                    if (corruption->isSpawned())
                        corruption->DespawnOrUnsummon(0ms, Seconds(DAY));
        }

        void OpenDoor(uint32 dataType, bool open)
        {
            GameObject* door = GetGameObject(dataType);
            if (door && (door->GetGoState() == GO_STATE_ACTIVE) != open)
                HandleGameObject(ObjectGuid::Empty, open, door);
        }

        // The farthest one the group has reached
        void UpdateCheckpoint()
        {
            for (uint32 i = uint32(std::size(Checkpoints)) - 1; i > _checkpoint; --i)
                if (GetStage() >= Checkpoints[i].Stage && FindPlayerNear(Checkpoints[i].Where, CheckpointRange))
                {
                    _checkpoint = i;
                    SetCheckpoint(Checkpoints[i].Where);
                    return;
                }
        }

        // Turns a statue into an enemy.
        void Wake(Creature* statue, Player* player)
        {
            statue->RemoveAurasDueToSpell(SPELL_STONE_FORM);
            statue->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            statue->SetImmuneToAll(false);
            statue->SetFaction(FACTION_MONSTER);
            statue->SetReactState(REACT_AGGRESSIVE);
            AddGroupSizeHealth(statue);
            if (statue->IsAIEnabled)
                statue->AI()->AttackStart(player);
        }

        // ---------------------------------------------------------------------------------- the traps

        void UpdateTraps(uint32 diff)
        {
            for (uint32& rest : _trapRests)
                rest -= std::min(rest, diff);

            _trapTimer += diff;
            if (_trapTimer < TrapInterval)
                return;

            _trapTimer = 0;
            for (std::size_t i = 0; i < std::size(Traps); ++i)
                if (!_trapRests[i])
                    if (Player* player = FindPlayerNear(Traps[i].Where, TrapRange))
                        if (Spring(Traps[i], player))
                            _trapRests[i] = TrapRests;
        }

        // False: the trap stays ready for somebody else.
        bool Spring(Trap const& trap, Player* player)
        {
            switch (trap.Kind)
            {
                case TrapKind::Fire:
                    player->CastSpell(player, SPELL_FIRE_TRAP, true);
                    return true;
                case TrapKind::Lightning:
                    if (instance->SummonCreature(NPC_BALL_LIGHTNING, trap.Where))
                        Announce(player->GetName() + " stepped on a lightning trap!");
                    return true;
                case TrapKind::Knockback:
                    if (DCPandaria::IsBot(player))
                        return false;           // it would stand in the air
                    player->CastSpell(player, SPELL_KNOCKBACK_TRAP, true);
                    return true;
                case TrapKind::Statue:
                    if (GetStage() < STAGE_ABOMINATION)
                        return false;
                    WakeStatues(trap.Where, player);
                    return true;
                default:
                    return false;
            }
        }

        void WakeStatues(Position const& where, Player* player)
        {
            float const besideTheTrap = 12.0f;
            std::erase_if(_statues, [&](ObjectGuid const& guid)
            {
                Creature* statue = instance->GetCreature(guid);
                if (!statue || !statue->IsAlive())
                    return true;

                if (statue->GetExactDist(&where) > besideTheTrap)
                    return false;

                Wake(statue, player);
                return true;
            });
        }

        // ---------------------------------------------------------------------------------- stage 1

        void UpdateIronfist()
        {
            if (GetBossState(DATA_JIN_IRONFIST) == DONE)
            {
                _poolTimer = 0;
                StartStage(STAGE_POOL);
                return;
            }

            ShowWay({ Ironfist }, "Jin Ironfist");
        }

        // ---------------------------------------------------------------------------------- stage 2

        void UpdatePool()
        {
            ShowWorldState(WORLD_STATE_POOL, std::min(_cleansed, PoolWanted));
            if (_cleansed >= PoolWanted)
            {
                DespawnEssences();
                ShowWorldState(WORLD_STATE_POOL, 0);
                StartStage(STAGE_HALL);
                return;
            }

            ShowWay({ Pool }, "Pool of Life");
            if (!FindPlayerNear(Pool, PoolRange))
            {
                _poolTimer = 0;
                return;
            }

            if (_poolTimer >= PoolGrowsAfter)
            {
                _poolTimer = 0;
                ++_cleansed;
            }

            if (_waveTimer >= WaveInterval)
            {
                _waveTimer = 0;
                SummonEssences();
            }
        }

        void SummonEssences()
        {
            std::erase_if(_essences, [this](ObjectGuid const& guid)
            {
                Creature const* essence = instance->GetCreature(guid);
                return !essence || !essence->IsAlive();
            });

            uint32 const players = std::clamp<uint32>(instance->GetPlayersCountExceptGMs(), 1,
                DCPandaria::ScenarioMaxPlayers);
            uint32 const most = MostEssences[players - 1];
            uint32 place = urand(0, uint32(std::size(EssencesFrom)) - 1);
            for (uint32 i = 0; i < EssencesAtOnce && _essences.size() < most; ++i)
            {
                TempSummon* essence = instance->SummonCreature(NPC_ESSENCE_OF_HATE, EssencesFrom[place]);
                place = (place + 1) % uint32(std::size(EssencesFrom));
                if (!essence)
                    continue;

                _essences.push_back(essence->GetGUID());
                if (Player* player = FindPlayerNear(essence->GetPosition(), PoolRange))
                    if (essence->IsAIEnabled)
                        essence->AI()->AttackStart(player);
            }
        }

        void DespawnEssences()
        {
            for (ObjectGuid const& guid : _essences)
                if (Creature* essence = instance->GetCreature(guid))
                    if (essence->IsAlive())
                        essence->DespawnOrUnsummon();

            _essences.clear();
        }

        // ---------------------------------------------------------------------------------- stage 3

        void UpdateHall()
        {
            // The way back from the pool leads past them.
            if (!_hasAmbush)
                if (Player* player = FindPlayerNear(AmbushFrom[0], AmbushRange))
                {
                    _hasAmbush = true;
                    for (Position const& from : AmbushFrom)
                        if (TempSummon* guardian = instance->SummonCreature(NPC_CRYPT_GUARDIAN_AMBUSH, from))
                        {
                            if (from.GetPositionY() == AmbushFrom[0].GetPositionY())
                                DCPandaria::SayIfText(guardian, SAY_INTRUDERS);
                            Wake(guardian, player);
                        }
                }

            Creature* guardian = GetCreature(DATA_HALL_GUARDIAN);
            if (guardian && guardian->IsAlive() && guardian->IsImmuneToPC())
                if (Player* player = FindPlayerNear(guardian->GetPosition(), HallGuardianRange))
                    Wake(guardian, player);

            bool const isHallClear = IsDead(DATA_HALL_GUARDIAN);
            if (isHallClear && IsDead(DATA_VAULT_GUARDIAN))
            {
                StartStage(STAGE_ABOMINATION);
                return;
            }

            ShowWay({ isHallClear ? VaultDoor : HallDoor }, "Crypt Guardian");
        }

        // ---------------------------------------------------------------------------------- stage 4

        void UpdateAbomination()
        {
            std::vector<Position> fires;
            for (ObjectGuid const& guid : _shadows)
                if (Creature const* shadow = instance->GetCreature(guid))
                    if (shadow->IsAlive())
                        fires.push_back(shadow->GetPosition());

            ShowWorldState(WORLD_STATE_SHADOWS, uint32(fires.size()));

            bool const isAnybodyBelow = FindPlayerNear(AbominationComes, AbominationRange) != nullptr;
            if (!isAnybodyBelow)
                ShowWay({ WayDown }, "The way down");
            else
                ShowWay(fires.empty() ? std::vector<Position>{ AbominationComes } : fires,
                    fires.empty() ? "Abomination of Anger" : "Shadows of Anger");

            if (GetBossState(DATA_ABOMINATION) == DONE)
            {
                ShowWorldState(WORLD_STATE_SHADOWS, 0);
                FinishScenario();
                return;
            }

            if (!fires.empty() || !isAnybodyBelow || instance->GetCreature(_abomination))
                return;

            if (TempSummon* abomination = instance->SummonCreature(NPC_ABOMINATION_OF_ANGER, AbominationComes))
                _abomination = abomination->GetGUID();
        }

        // The way back up is long.
        void ShowSnow()
        {
            if (_isSnowThere)
                return;

            _isSnowThere = true;
            instance->SummonCreature(NPC_NOVICE_SNOW, SnowComes);
        }

        std::list<ObjectGuid> _statues;
        std::vector<ObjectGuid> _shadows;
        std::vector<ObjectGuid> _essences;
        ObjectGuid _abomination;

        uint32 _trapRests[std::size(Traps)] = { };
        uint32 _trapTimer = 0;
        uint32 _stepTimer = StepInterval;
        uint32 _waveTimer = 0;
        uint32 _poolTimer = 0;
        uint32 _cleansed = 0;
        uint32 _checkpoint = 0;
        bool _hasAmbush = false;
        bool _isSnowThere = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_crypt_of_forgotten_kings_InstanceMapScript(map);
    }
};

void AddSC_instance_crypt_of_forgotten_kings()
{
    // Novice Rain, Winter's Blossom in Kun-Lai Summit
    DCPandaria::AddScenarioGuide({ 872000, MapCrypt, 230,
        "Take us to the crypt. (Scenario \"Crypt of Forgotten Kings\", 1 to 3 players)",
        { 899.1f, 2353.91f, 97.56f, 3.13f }, WorldLocation(870, 3149.5f, 2661.5f, 578.9f, 2.44f) });

    new instance_crypt_of_forgotten_kings();
}
