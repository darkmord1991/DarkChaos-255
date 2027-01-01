/*
 * Dark Heart of Pandaria (map 1144) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (instance_dark_heart_of_pandaria.cpp and dark_heart_of_pandaria.cpp of
 * src/server/scripts/Pandaria/Scenarios/DarkHeartOfPandaria at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_dark_heart_of_pandaria        map 1144
 *
 * Four stages:
 *   Urtharges the Destroyer    each of his servants that dies takes some of his shield. When it breaks he comes.
 *   Save the artifacts         50 points: crates count 2, a vase 5, a scroll and a book 10.
 *   Into the mine              the boulders are gone. Crafty the Ambitious waits at the end with a large bomb.
 *   The Echo of Y'Shaarj       Crafty touches the heart behind the wall.
 *
 * DC deltas vs LoA:
 *   * Nobody clicks: Grizzle and Crafty speak when somebody comes near, artifacts are taken by walking past them, and
 *     the goblins save one point themselves every four seconds.
 *   * The bloods in the mine wake up when the boulders are gone.
 *   * The first Grizzle and the one who comes to the heart lead the group out. Malkorok goes in his place.
 *   * Not here: the goblin disguise of the Alliance, MoP's bonus "Accelerated Archaeology".
 */

#include "Creature.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SharedDefines.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "dark_heart_of_pandaria_dc.h"
#include "pandaria_scenario.h"
#include <algorithm>
#include <cmath>
#include <iterator>
#include <string>
#include <vector>

using namespace DarkHeartOfPandaria;

namespace
{
enum Texts
{
    // 70956
    SAY_GRIZZLE_HELLO           = 0,
    SAY_GRIZZLE_FOUND           = 1,
    SAY_GRIZZLE_PLEASE          = 2,
    SAY_GRIZZLE_WHAT            = 3,
    SAY_GRIZZLE_DONT_WORRY      = 4,
    SAY_GRIZZLE_A_FIFTH         = 5,
    SAY_GRIZZLE_CONTRACT        = 6,
    SAY_GRIZZLE_WHEN_IT_COUNTS  = 7,
    SAY_GRIZZLE_BYE             = 8,

    // 71177
    SAY_MALKOROK_STEP_ASIDE     = 0,
    SAY_MALKOROK_PAID           = 1,
    SAY_MALKOROK_THIS           = 2,
    SAY_MALKOROK_POCKETS        = 3,
    SAY_MALKOROK_DISGUSTS       = 4,
    SAY_MALKOROK_WHAT_WAS_THAT  = 5,

    // 71246
    SAY_NORUSHEN_FAILURE        = 0,

    // 71358
    SAY_CRAFTY_CLEAR            = 0,
    SAY_CRAFTY_NO_TIME          = 1,
    SAY_CRAFTY_EXPLOSION        = 2,
    SAY_CRAFTY_CHEST            = 3
};

enum Spells
{
    SPELL_EXPLOSION_VISUAL      = 52052         // stock
};

enum WorldStates
{
    WORLD_STATE_STAGE_URTHARGES = 9900,
    WORLD_STATE_STAGE_ARTIFACTS = 9901,
    WORLD_STATE_STAGE_MINE      = 9902,
    WORLD_STATE_STAGE_ECHO      = 9903,
    WORLD_STATE_FINISHED        = 9904,
    WORLD_STATE_SHIELD          = 9905,         // of 20
    WORLD_STATE_ARTIFACTS       = 9906          // of 50
};

struct Checkpoint
{
    uint32 Stage;                               // not before this one
    Position Where;
};

ObjectData const creatureData[] =
{
    { NPC_URTHARGES,            DATA_URTHARGES    },
    { NPC_CRAFTY,               DATA_CRAFTY       },
    { NPC_NORUSHEN,             DATA_NORUSHEN     },
    { 0,                        0                 }
};

ObjectData const objectData[] =
{
    { GO_BOULDERS,              DATA_BOULDERS     },
    { GO_STRANGE_WALL,          DATA_STRANGE_WALL },
    { 0,                        0                 }
};

Checkpoint const Checkpoints[] =
{
    { STAGE_URTHARGES, { 1138.4f, 892.7f,  404.2f, 3.12f } },
    { STAGE_URTHARGES, { 1165.6f, 846.6f,  380.2f, 5.0f  } },
    { STAGE_URTHARGES, { 1071.1f, 837.5f,  382.4f, 2.9f  } },
    { STAGE_MINE,      { 943.8f,  912.6f,  381.1f, 1.6f  } },
    { STAGE_MINE,      { 907.8f,  971.2f,  374.9f, 3.1f  } },
    { STAGE_MINE,      { 884.1f,  1032.0f, 368.4f, 1.6f  } },
    { STAGE_MINE,      { 868.0f,  1087.0f, 359.9f, 2.9f  } },
    { STAGE_ECHO,      { 808.5f,  1120.0f, 357.2f, 2.6f  } }
};

Position const PatrolMiddle = { 1165.2f, 830.0f, 378.4f, 2.77f };
Position const MineEntrance = { 942.5f, 938.7f, 382.3f, 1.6f };
Position const Bomb = { 863.5f, 1089.2f, 359.7f, 5.74f };
Position const StrangeWall = { 848.7f, 1093.8f, 358.0f, 0.0f };
Position const BehindTheWall = { 841.0f, 1090.2f, 356.7f, 2.9f };
Position const BeforeTheHeart = { 814.1f, 1109.8f, 357.3f, 2.5f };
Position const Heart = { 773.6f, 1144.9f, 357.8f, 5.66f };
Position const GrizzleStands = { 784.3f, 1123.8f, 357.6f, 5.1f };
Position const MalkorokStands = { 791.0f, 1119.0f, 357.5f, 2.5f };

uint32 const ShieldCharges = 20;
uint32 const ArtifactsWanted = 50;

float const OneFloor = 10.0f;
float const GrizzleRange = 15.0f;
float const ArtifactRange = 4.0f;
float const CraftyRange = 14.0f;
float const HeartRange = 60.0f;
float const CheckpointRange = 14.0f;
float const CraftyRuns = 2.4f;                  // of a goblin with rocket boots
float const CraftyFloats = 4.0f;

uint32 const StepInterval = 1 * IN_MILLISECONDS;
uint32 const ArtifactInterval = 400;
uint32 const GoblinsSaveOneAfter = 4 * IN_MILLISECONDS;

uint32 GetShieldPart(uint32 entry)
{
    switch (entry)
    {
        case NPC_EARTHBORN_HATRED:
            return 4;
        case NPC_FIERY_ANGER:
            return 2;
        default:
            return 0;
    }
}

uint32 GetArtifactValue(uint32 entry)
{
    switch (entry)
    {
        case NPC_CRATE_OF_ARTIFACTS:
            return 2;
        case NPC_VASE_ARTIFACT:
            return 5;
        case NPC_BOOK_ARTIFACT:
        case NPC_SCROLL_ARTIFACT:
            return 10;
        default:
            return 0;
    }
}

// What lies on the ground for the creature, 0 for a crate
uint32 GetArtifactObject(uint32 entry)
{
    switch (entry)
    {
        case NPC_VASE_ARTIFACT:
            return GO_VASE_ARTIFACT;
        case NPC_BOOK_ARTIFACT:
            return GO_BOOK_ARTIFACT;
        case NPC_SCROLL_ARTIFACT:
            return GO_SCROLL_ARTIFACT;
        default:
            return 0;
    }
}
}

class instance_dark_heart_of_pandaria : public InstanceMapScript
{
public:
    instance_dark_heart_of_pandaria() : InstanceMapScript(DHPScriptName, MapDarkHeart) { }

    struct instance_dark_heart_of_pandaria_InstanceMapScript : public DCPandaria::ScenarioInstance
    {
        instance_dark_heart_of_pandaria_InstanceMapScript(Map* map) : ScenarioInstance(map,
            {
                { WORLD_STATE_STAGE_URTHARGES,
                    "The rocks fight back! Slay the servants of Urtharges the Destroyer to break his shield!"      },
                { WORLD_STATE_STAGE_ARTIFACTS, "Save the goblins' finds: walk past the crates to pick them up!"    },
                { WORLD_STATE_STAGE_MINE,
                    "The boulders are gone. Go down into the mine and look for Crafty the Ambitious!"              },
                { WORLD_STATE_STAGE_ECHO,      "Crafty has blown up the wall! What is behind it?"                  },
                { WORLD_STATE_FINISHED,        "The Echo of Y'Shaarj sleeps again. Grizzle Gearslip leads you out." }
            }, NPC_ECHO_OF_YSHAARJ, Checkpoints[0].Where)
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
                case NPC_GRIZZLE_GEARSLIP:
                    if (!_grizzle)
                        _grizzle = creature->GetGUID();
                    break;
                case NPC_EARTHBORN_HATRED:
                case NPC_FIERY_ANGER:
                    if (creature->GetSpawnId())
                        _servants.push_back(creature->GetGUID());
                    break;
                case NPC_CRATE_OF_ARTIFACTS:
                case NPC_VASE_ARTIFACT:
                case NPC_BOOK_ARTIFACT:
                case NPC_SCROLL_ARTIFACT:
                    _artifacts.push_back(creature->GetGUID());
                    break;
                case NPC_BLOOD_OF_YSHAARJ:
                case NPC_QUIVERING_BLOOD:
                case NPC_MOUTH_OF_TERROR:
                    if (creature->GetSpawnId() && !_isMineOpen)
                    {
                        creature->SetImmuneToAll(true);
                        creature->SetReactState(REACT_PASSIVE);
                        _bloods.push_back(creature->GetGUID());
                    }
                    break;
                default:
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* object) override
        {
            ScenarioInstance::OnGameObjectCreate(object);

            switch (object->GetEntry())
            {
                case GO_BIG_ONE:
                case GO_SMALL_BARREL:
                case GO_EXPLOSIVE_CRATE:
                    _explosives.push_back(object->GetGUID());
                    break;
                default:
                    break;
            }
        }

        void OnUnitDeath(Unit* unit) override
        {
            ScenarioInstance::OnUnitDeath(unit);
            if (_isShieldCounted && GetStage() == STAGE_URTHARGES)
                TakeShield(GetShieldPart(unit->GetEntry()));
        }

        uint32 GetData(uint32 type) const override
        {
            return type == DATA_SHIELD ? _shield : ScenarioInstance::GetData(type);
        }

        void Update(uint32 diff) override
        {
            ScenarioInstance::Update(diff);
            _play.Update(diff);
            if (IsFinished())
            {
                ShowEnd();
                return;
            }

            if (!GetAnyPlayer())
                return;

            _savedTimer += diff;
            if (GetStage() == STAGE_ARTIFACTS)
                PickUpArtifacts(diff);

            if (_stepTimer > diff)
            {
                _stepTimer -= diff;
                return;
            }

            _stepTimer = StepInterval;
            UpdateWays();
            UpdateCheckpoint();
            switch (GetStage())
            {
                case STAGE_URTHARGES:
                    UpdateUrtharges();
                    break;
                case STAGE_ARTIFACTS:
                    UpdateArtifacts();
                    break;
                case STAGE_MINE:
                    UpdateMine();
                    break;
                case STAGE_ECHO:
                    UpdateEcho();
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

        void Say(ObjectGuid const& guid, uint8 text)
        {
            if (Creature* creature = instance->GetCreature(guid))
                DCPandaria::SayIfText(creature, text);
        }

        void SayLater(Milliseconds time, ObjectGuid const& guid, uint8 text)
        {
            _play.Schedule(time, [this, guid, text](TaskContext const& /*context*/) { Say(guid, text); });
        }

        // After a restart of the server the boulders and the wall are there again.
        void UpdateWays()
        {
            if (GetStage() >= STAGE_MINE && !_isMineOpen)
            {
                _isMineOpen = true;
                if (GameObject* boulders = GetGameObject(DATA_BOULDERS))
                    boulders->DespawnOrUnsummon(0ms, Seconds(DAY));

                for (ObjectGuid const& guid : _bloods)
                    if (Creature* blood = instance->GetCreature(guid))
                    {
                        blood->SetImmuneToAll(false);
                        blood->SetReactState(REACT_AGGRESSIVE);
                    }

                _bloods.clear();
            }

            if (GetStage() >= STAGE_ECHO)
                OpenWall();
        }

        void OpenWall()
        {
            GameObject* wall = GetGameObject(DATA_STRANGE_WALL);
            if (!wall || wall->GetGoState() == GO_STATE_ACTIVE)
                return;

            HandleGameObject(ObjectGuid::Empty, true, wall);
            for (ObjectGuid const& guid : _explosives)
                if (GameObject* explosive = instance->GetGameObject(guid))
                    explosive->DespawnOrUnsummon(0ms, Seconds(DAY));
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

        // ---------------------------------------------------------------------------------- stage 1

        void UpdateUrtharges()
        {
            Greet();

            // In a saved copy some of his servants are dead already.
            std::vector<Position> servants;
            uint32 dead = 0;
            for (ObjectGuid const& guid : _servants)
            {
                Creature const* servant = instance->GetCreature(guid);
                if (servant && servant->IsAlive())
                    servants.push_back(servant->GetHomePosition());
                else
                    dead += GetShieldPart(guid.GetEntry());
            }

            if (!_isShieldCounted)
            {
                _isShieldCounted = true;
                TakeShield(dead);
            }
            else if (servants.empty())
                TakeShield(ShieldCharges);

            if (GetBossState(DATA_URTHARGES) == DONE)
            {
                ShowWorldState(WORLD_STATE_SHIELD, 0);
                _savedTimer = 0;
                StartStage(STAGE_ARTIFACTS);
                return;
            }

            ShowWorldState(WORLD_STATE_SHIELD, _shield);
            if (_shield)
                ShowWay(servants, "Servants of Y'Shaarj");
            else
                ShowWay({ PatrolMiddle }, "Urtharges the Destroyer");
        }

        void Greet()
        {
            if (_hasGreeted)
                return;

            Creature const* grizzle = instance->GetCreature(_grizzle);
            if (!grizzle || !FindPlayerNear(grizzle->GetPosition(), GrizzleRange))
                return;

            _hasGreeted = true;
            Say(_grizzle, SAY_GRIZZLE_HELLO);
            SayLater(5500ms, _grizzle, SAY_GRIZZLE_FOUND);
            SayLater(13500ms, _grizzle, SAY_GRIZZLE_PLEASE);
        }

        void TakeShield(uint32 part)
        {
            if (!part || !_shield)
                return;

            _shield -= std::min(_shield, part);
            if (Creature* urtharges = GetCreature(DATA_URTHARGES))
                if (urtharges->IsAIEnabled)
                    urtharges->AI()->DoAction(ACTION_SHIELD_CHANGED);
        }

        // ---------------------------------------------------------------------------------- stage 2

        void UpdateArtifacts()
        {
            if (_savedTimer >= GoblinsSaveOneAfter)
            {
                _savedTimer = 0;
                ++_saved;
            }

            if (_saved >= ArtifactsWanted)
            {
                ShowWorldState(WORLD_STATE_ARTIFACTS, 0);
                StartStage(STAGE_MINE);
                return;
            }

            ShowWorldState(WORLD_STATE_ARTIFACTS, _saved);

            std::vector<Position> places;
            for (ObjectGuid const& guid : _artifacts)
                if (Creature const* artifact = instance->GetCreature(guid))
                    places.push_back(artifact->GetPosition());

            ShowWay(places, "Artifacts");
        }

        // Whoever walks past an artifact has it, playerbots too.
        void PickUpArtifacts(uint32 diff)
        {
            _artifactTimer += diff;
            if (_artifactTimer < ArtifactInterval)
                return;

            _artifactTimer = 0;
            std::erase_if(_artifacts, [this](ObjectGuid const& guid)
            {
                Creature* artifact = instance->GetCreature(guid);
                if (!artifact)
                    return true;

                if (!FindPlayerNear(artifact->GetPosition(), ArtifactRange))
                    return false;

                Save(artifact);
                return true;
            });
        }

        void Save(Creature* artifact)
        {
            uint32 const value = GetArtifactValue(artifact->GetEntry());
            _saved += value;
            ShowWorldState(WORLD_STATE_ARTIFACTS, std::min(_saved, ArtifactsWanted));
            if (uint32 const objectEntry = GetArtifactObject(artifact->GetEntry()))
            {
                Announce("+" + std::to_string(value) + " Artifact Bonus!");
                if (GameObject* object = artifact->FindNearestGameObject(objectEntry, ArtifactRange))
                    object->DespawnOrUnsummon(0ms, Seconds(DAY));
            }

            artifact->DespawnOrUnsummon();
        }

        // ---------------------------------------------------------------------------------- stage 3

        void UpdateMine()
        {
            if (_isCraftyBusy)
                return;

            Creature* crafty = GetCreature(DATA_CRAFTY);
            if (!FindPlayerNear(Bomb, CraftyRange))
            {
                ShowWay({ FindPlayerNear(MineEntrance, HeartRange) ? Bomb : MineEntrance }, "Crafty the Ambitious");
                return;
            }

            _isCraftyBusy = true;
            if (!crafty)
            {
                _isHeartTouched = true;
                StartStage(STAGE_ECHO);
                return;
            }

            // The bomb, then his way to the heart
            ObjectGuid const guid = crafty->GetGUID();
            Say(guid, SAY_CRAFTY_CLEAR);
            SayLater(5500ms, guid, SAY_CRAFTY_NO_TIME);
            _play.Schedule(11s, [this, guid](TaskContext const& /*context*/)
            {
                if (Creature* goblin = instance->GetCreature(guid))
                    goblin->CastSpell(StrangeWall.GetPositionX(), StrangeWall.GetPositionY(),
                        StrangeWall.GetPositionZ(), SPELL_EXPLOSION_VISUAL, true);

                OpenWall();
                StartStage(STAGE_ECHO);
            });
            SayLater(12s, guid, SAY_CRAFTY_EXPLOSION);
            MoveLater(14s, guid, BehindTheWall);
            MoveLater(17s, guid, BeforeTheHeart);
            SayLater(21s, guid, SAY_CRAFTY_CHEST);
            _play.Schedule(24s, [this, guid](TaskContext const& /*context*/)
            {
                if (Creature* goblin = instance->GetCreature(guid))
                    goblin->SetSpeed(MOVE_RUN, CraftyRuns);
            });
            MoveLater(24s, guid, Heart);
            _play.Schedule(27s, [this, guid](TaskContext const& /*context*/)
            {
                if (Creature* norushen = GetCreature(DATA_NORUSHEN))
                    DCPandaria::SayIfText(norushen, SAY_NORUSHEN_FAILURE);

                if (Creature* goblin = instance->GetCreature(guid))
                {
                    Position above = Heart;
                    above.m_positionZ += CraftyFloats;
                    goblin->SetDisableGravity(true);
                    goblin->GetMotionMaster()->MoveTakeoff(0, above);
                }
            });
            _play.Schedule(33s, [this, guid](TaskContext const& /*context*/)
            {
                if (Creature* goblin = instance->GetCreature(guid))
                    goblin->DespawnOrUnsummon();

                _isHeartTouched = true;
            });
        }

        void MoveLater(Milliseconds time, ObjectGuid const& guid, Position const& where)
        {
            _play.Schedule(time, [this, guid, where](TaskContext const& /*context*/)
            {
                if (Creature* creature = instance->GetCreature(guid))
                    creature->GetMotionMaster()->MovePoint(0, where);
            });
        }

        // ---------------------------------------------------------------------------------- stage 4

        void UpdateEcho()
        {
            if (GetBossState(DATA_ECHO) == DONE)
            {
                _hasWon = true;
                FinishScenario();
                return;
            }

            ShowWay({ Heart }, "Heart of Y'Shaarj");

            // A saved copy: Crafty has been there already.
            if (!_isCraftyBusy)
            {
                _isCraftyBusy = true;
                _isHeartTouched = true;
                if (Creature* crafty = GetCreature(DATA_CRAFTY))
                    crafty->DespawnOrUnsummon();
            }

            if (!_isHeartTouched || instance->GetCreature(_echo))
                return;

            Player* player = FindPlayerNear(Heart, HeartRange);
            if (!player)
                return;

            TempSummon* echo = instance->SummonCreature(NPC_ECHO_OF_YSHAARJ, Heart);
            if (!echo)
                return;

            _echo = echo->GetGUID();
            if (echo->IsAIEnabled)
                echo->AI()->AttackStart(player);
        }

        // ---------------------------------------------------------------------------------- the end

        // The way back up is long: Grizzle comes down. Then Malkorok takes what the goblins have found.
        void ShowEnd()
        {
            if (_isEndShown)
                return;

            _isEndShown = true;
            Position const& from = _hasWon ? BeforeTheHeart : GrizzleStands;
            Creature* grizzle = instance->SummonCreature(NPC_GRIZZLE_GEARSLIP, from);
            if (!grizzle || !_hasWon)
                return;

            ObjectGuid const goblin = grizzle->GetGUID();
            grizzle->GetMotionMaster()->MovePoint(0, GrizzleStands);
            ShowWay({ GrizzleStands }, "Grizzle Gearslip");
            SayLater(6s, goblin, SAY_GRIZZLE_WHAT);
            _play.Schedule(9s, [this, goblin](TaskContext const& /*context*/)
            {
                Creature* malkorok = instance->SummonCreature(NPC_MALKOROK, BehindTheWall);
                if (!malkorok)
                    return;

                ObjectGuid const orc = malkorok->GetGUID();
                malkorok->SetReactState(REACT_PASSIVE);
                malkorok->GetMotionMaster()->MovePoint(0, MalkorokStands);
                SayLater(8s, orc, SAY_MALKOROK_STEP_ASIDE);
                SayLater(17s, goblin, SAY_GRIZZLE_DONT_WORRY);
                SayLater(24s, goblin, SAY_GRIZZLE_A_FIFTH);
                SayLater(29s, orc, SAY_MALKOROK_PAID);
                SayLater(35s, goblin, SAY_GRIZZLE_CONTRACT);
                SayLater(38s, orc, SAY_MALKOROK_THIS);
                SayLater(44s, orc, SAY_MALKOROK_POCKETS);
                SayLater(54s, orc, SAY_MALKOROK_DISGUSTS);
                SayLater(63s, goblin, SAY_GRIZZLE_WHEN_IT_COUNTS);
                SayLater(66s, orc, SAY_MALKOROK_WHAT_WAS_THAT);
                SayLater(69s, goblin, SAY_GRIZZLE_BYE);
                MoveLater(74s, orc, BehindTheWall);
                _play.Schedule(84s, [this, orc](TaskContext const& /*context*/)
                {
                    if (Creature* leaving = instance->GetCreature(orc))
                        leaving->DespawnOrUnsummon();
                });
            });
        }

        ObjectGuid _grizzle;
        ObjectGuid _echo;
        std::vector<ObjectGuid> _servants;
        std::vector<ObjectGuid> _artifacts;
        std::vector<ObjectGuid> _bloods;
        std::vector<ObjectGuid> _explosives;

        TaskScheduler _play;                        // who speaks and walks when

        uint32 _stepTimer = StepInterval;
        uint32 _artifactTimer = 0;
        uint32 _savedTimer = 0;
        uint32 _shield = ShieldCharges;
        uint32 _saved = 0;
        uint32 _checkpoint = 0;
        bool _isShieldCounted = false;
        bool _hasGreeted = false;
        bool _isMineOpen = false;
        bool _isCraftyBusy = false;
        bool _isHeartTouched = false;
        bool _hasWon = false;
        bool _isEndShown = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_dark_heart_of_pandaria_InstanceMapScript(map);
    }
};

void AddSC_instance_dark_heart_of_pandaria()
{
    // Lorewalker Cho at the Seat of Knowledge. His Dream Brew shows what others see.
    DCPandaria::AddScenarioGuide({ 61962, MapDarkHeart, 230,
        "Drink the Dream Brew. (Scenario \"Dark Heart of Pandaria\", 1 to 3 players)",
        { 1127.2f, 905.24f, 404.15f, 3.36f }, WorldLocation(870, 1446.8f, 376.5f, 550.9f, 4.78f) });

    new instance_dark_heart_of_pandaria();
}
