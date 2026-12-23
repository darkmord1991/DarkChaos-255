/*
 * Unga Ingoo (map 1048) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (instance_unga_ingoo.cpp and unga_ingoo.cpp of src/server/scripts/Pandaria/Scenarios/UngaIngoo at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_unga_ingoo            map 1048
 *
 * Three stages:
 *   Escort Brewmaster Bo       from the beach to the cauldron. An ambush, a tamer with his birds and two gladiators.
 *   Brew for the cauldron      kegs and mugs lie about on the island. Meanwhile hozen come for the brew.
 *   Captain Ook                lands with his ship.
 *
 * DC deltas vs LoA:
 *   * A keg or a mug is found by going to it, and what the group has found goes into the cauldron as soon as one of
 *     them is there. MoP: a click for each, and every player carries his own up to a limit.
 *   * The brew also grows by itself, one point in four seconds: the stage ends without anybody who searches.
 *   * Hozen who reach the cauldron and fight nobody drink from it (LoA: they do nothing there).
 *   * The captain and his ship come at the end of a countdown. He is no passenger on it.
 *   * Not here: the cannon, the bombs, the zip line, the swings, the flights and the food, all of them clicks for
 *     one player.
 */

#include "Creature.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "pandaria_scenario.h"
#include "unga_ingoo_dc.h"
#include <algorithm>
#include <iterator>
#include <vector>

using namespace UngaIngoo;

namespace
{
enum Texts
{
    // Bo on the road
    SAY_INTRO                   = 0,
    SAY_SURPRISE                = 1,
    SAY_WATCH_OUT               = 2,
    SAY_NEW_TRICK               = 3,
    SAY_BIRDS                   = 4,
    SAY_FIRST_KEG               = 5,
    SAY_KEEP_MOVING             = 6,
    SAY_GLADIATORS              = 7,
    SAY_GOOD_PLACE              = 8,

    // Bo at the cauldron
    SAY_CAULDRON                = 0,
    SAY_WHAT_WAS_THAT           = 1,
    SAY_THE_DEAL                = 2,
    SAY_FIND_BREW               = 3,
    SAY_DELICIOUS               = 7,
    SAY_STRONG_BREW             = 8,
    SAY_REST_MY_EYES            = 9,
    SAY_THIEF                   = 12,
    SAY_SHIPS                   = 13,

    SAY_RAIDERS                 = 0
};

enum WorldStates
{
    WORLD_STATE_STAGE_ROAD      = 9641,
    WORLD_STATE_STAGE_BREW      = 9642,
    WORLD_STATE_STAGE_CAPTAIN   = 9643,
    WORLD_STATE_FINISHED        = 9644,
    WORLD_STATE_BREW            = 9645,         // of 100
    WORLD_STATE_BREW_CARRIED    = 9646,
    WORLD_STATE_SETS_OUT_IN     = 9647,         // seconds
    WORLD_STATE_CAPTAIN_IN      = 9648          // seconds
};

enum Events
{
    EVENT_BREW_GROWS            = 1,
    EVENT_ASSAULT,
    EVENT_DRINK,
    EVENT_SHIP_LANDS
};

enum class Assault : uint8
{
    None,
    Ship,
    Thief,
    Raiders
};

struct Container
{
    ObjectGuid Guid;
    uint32 Brew;
    bool IsOnHut;                               // no way leads there on foot: the flag does not show it
};

ObjectData const creatureData[] =
{
    { NPC_BO,              DATA_BO             },
    { NPC_BO_AT_CAULDRON,  DATA_BO_AT_CAULDRON },
    { NPC_UNGA_BIRD_HAVER, DATA_BIRD_HAVER     },
    { NPC_OKU_OKU,         DATA_OKU_OKU        },
    { NPC_GAGOON,          DATA_GAGOON         },
    { 0,                   0                   }
};

Position const Beach = { -3092.0f, 742.0f, 1.4f, 1.0f };

// Where he stops for something
uint32 const PointAmbush = 0;
uint32 const PointBirds = 4;
uint32 const PointFirstKeg = 5;
uint32 const PointGladiators = 6;
uint32 const PointClimb = 9;                    // from here up a plank onto the cauldron, where the navmesh has no way

Position const BoWay[] =
{
    { -3074.82f, 778.71f, 1.87f,  0.95f },
    { -3057.22f, 795.54f, 13.85f, 1.06f },
    { -3043.37f, 822.87f, 17.12f, 1.08f },
    { -3031.89f, 847.37f, 11.95f, 1.12f },
    { -3006.71f, 853.58f, 14.98f, 6.22f },
    { -2998.78f, 850.25f, 16.40f, 5.83f },
    { -2966.58f, 846.41f, 8.72f,  5.86f },
    { -2939.70f, 788.55f, 4.08f,  5.15f },
    { -2947.48f, 763.37f, 5.30f,  4.77f },
    { -2944.01f, 763.17f, 6.94f,  6.23f },
    { -2940.23f, 763.09f, 8.10f,  6.26f },
    { -2939.23f, 763.88f, 8.13f,  0.87f },
    { -2938.92f, 767.23f, 9.44f,  1.55f }
};

uint32 const LastPoint = uint32(std::size(BoWay)) - 1;

Position const BoAtCauldron = { -2939.14f, 767.2f, 9.43f, 3.244f };
Position const AtTheCauldron = { -2946.0f, 767.0f, 5.5f, 0.0f };        // what is brought here goes in
Position const BoSleeps = { -2926.35f, 763.54f, 3.17f, 0.22f };

Position const AmbushFrom[] =
{
    { -3050.62f, 808.76f, 16.85f, 4.13f },
    { -3052.60f, 806.00f, 16.85f, 4.13f },
    { -3048.90f, 811.50f, 16.85f, 4.13f }
};

Position const ShipsFrom[] =
{
    { -2758.25f, 759.63f, 0.25f, 3.06f },
    { -2766.41f, 798.41f, 0.54f, 3.15f },
    { -2781.87f, 859.92f, 1.59f, 3.49f }
};

Position const ShipLands = { -2871.77f, 762.73f, -0.15f, 2.93f };
Position const CaptainLands = { -2885.0f, 764.6f, 0.3f, 3.07f };

Position const ThievesFrom[] =
{
    { -2964.28f, 737.46f, 11.94f, 0.82f },
    { -2983.38f, 756.48f, 13.42f, 0.17f },
    { -2960.25f, 781.47f, 6.59f,  5.29f }
};

Position const RaidersFrom[] =
{
    { -2893.92f, 713.37f, 2.82f, 2.27f },
    { -2898.63f, 834.32f, 0.21f, 4.43f }
};

// The mugs in the hozen's huts high up
Position const HutMugs[] =
{
    { -3012.15f, 828.87f, 30.34f },
    { -3028.24f, 760.77f, 22.88f },
    { -2940.56f, 659.74f, 25.71f },
    { -2939.99f, 659.46f, 25.72f }
};

uint32 const BrewWanted = 100;
uint32 const FullHands = 25;                    // the flag leads back to the cauldron
uint32 const MaxRaiders = 6;
float const BoWaits = 40.0f;
float const FindRange = 5.0f;
float const CauldronRange = 15.0f;
float const DrinkRange = 20.0f;
uint32 const LongestWalk = 25 * IN_MILLISECONDS;        // from one point to the next
uint32 const StepInterval = 1 * IN_MILLISECONDS;

Seconds const FirstWait = 60s;
Seconds const CaptainWait = 15s;               // what his ship needs

bool IsOnHut(GameObject const* go)
{
    return std::any_of(std::begin(HutMugs), std::end(HutMugs),
        [go](Position const& mug) { return go->GetExactDist(&mug) < 1.0f; });
}

uint32 GetBrewOf(uint32 object)
{
    switch (object)
    {
        case GO_BIGGA_UNGA_KEG:
        case GO_BIGGA_UNGA_KEG_2:
            return 10;
        case GO_UNGA_KEG:
        case GO_UNGA_KEG_2:
            return 5;
        case GO_UNGA_MUG:
        case GO_UNGA_MUG_2:
        case GO_UNGA_MUG_3:
        case GO_UNGA_MUG_4:
            return 2;
        default:
            return 0;
    }
}
}

class instance_unga_ingoo : public InstanceMapScript
{
public:
    instance_unga_ingoo() : InstanceMapScript(UNIScriptName, MapUngaIngoo) { }

    struct instance_unga_ingoo_InstanceMapScript : public DCPandaria::ScenarioInstance
    {
        instance_unga_ingoo_InstanceMapScript(Map* map) : ScenarioInstance(map,
            {
                { WORLD_STATE_STAGE_ROAD,    "Escort Brewmaster Bo across the island!"                              },
                { WORLD_STATE_STAGE_BREW,
                    "Find the hozen's kegs and mugs, bring the brew to the cauldron and defend it!"                 },
                { WORLD_STATE_STAGE_CAPTAIN, "The brew is done, but Captain Ook is coming!"                         },
                { WORLD_STATE_FINISHED,      "The hozen pirates of Unga Ingoo are beaten!"                          }
            }, NPC_CAPTAIN_OOK, Beach)
        {
            SetHeaders(DataHeader);
            SetBossNumber(ENCOUNTER_COUNT);
            LoadObjectData(creatureData, nullptr);
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            ScenarioInstance::OnGameObjectCreate(go);
            uint32 const brew = GetBrewOf(go->GetEntry());
            if (!brew)
                return;

            // Taken before a restart: the brew is not saved and starts at 0 again, so the containers come back too.
            if (!go->isSpawned())
                go->Respawn();

            _containers.push_back({ go->GetGUID(), brew, IsOnHut(go) });
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_READY)
                return IsCountdownRunning() ? GetStage() + 1 : 0;

            return ScenarioInstance::GetData(type);
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_READY:
                    SkipCountdown();
                    break;
                case DATA_BO_ARRIVED:
                    BoArrived(data);
                    break;
                case DATA_BREW_STOLEN:
                    LoseBrew(data);
                    break;
                default:
                    ScenarioInstance::SetData(type, data);
                    break;
            }
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!ScenarioInstance::SetBossState(type, state))
                return false;

            if (type == DATA_CAPTAIN_OOK && state == DONE && !IsFinished())
                Celebrate();

            return true;
        }

        void Update(uint32 diff) override
        {
            ScenarioInstance::Update(diff);
            if (IsFinished())
                return;

            bool const isAnybodyThere = GetAnyPlayer() != nullptr;
            if (isAnybodyThere)
            {
                _events.Update(diff);
                while (uint32 const eventId = _events.ExecuteEvent())
                    ExecuteEvent(eventId);
            }

            _walkTime += diff;
            if (_stepTimer > diff)
            {
                _stepTimer -= diff;
                return;
            }

            _stepTimer = StepInterval;
            CountRaiders();
            if (!isAnybodyThere)
            {
                GiveUp();
                return;
            }

            switch (GetStage())
            {
                case STAGE_ROAD:
                    UpdateRoad();
                    break;
                case STAGE_BREW:
                    UpdateBrew();
                    break;
                case STAGE_CAPTAIN:
                    UpdateCaptain();
                    break;
                default:
                    break;
            }
        }

    private:
        void BoSays(uint8 text, Milliseconds delay = 0ms)
        {
            DCPandaria::SayIfText(GetCreature(GetStage() == STAGE_ROAD ? DATA_BO : DATA_BO_AT_CAULDRON), text, nullptr,
                delay);
        }

        bool IsPlayerNear(Position const& where, float range) const
        {
            for (auto const& ref : instance->GetPlayers())
                if (Player const* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster() && player->GetExactDist(&where) < range)
                        return true;

            return false;
        }

        // Everybody is dead or gone. The hozen the script has brought leave, those of the island go home by themselves.
        void GiveUp()
        {
            for (ObjectGuid const& guid : _raiders)
                if (Creature* raider = instance->GetCreature(guid))
                    raider->DespawnOrUnsummon();

            if (_raiders.empty())
                return;

            _raiders.clear();
            if (GetStage() == STAGE_ROAD && _nextPoint == PointAmbush)
                _hasStopped = false;
        }

        void CountRaiders()
        {
            std::erase_if(_raiders, [this](ObjectGuid const& guid)
            {
                Creature const* raider = instance->GetCreature(guid);
                return !raider || !raider->IsAlive();
            });
        }

        // They run to the place and stay there, unless they meet somebody on the way.
        void SummonRaider(uint32 entry, Position const& from, Position const& where)
        {
            Position start = from;
            start.m_positionX += frand(-3.0f, 3.0f);
            start.m_positionY += frand(-3.0f, 3.0f);
            start.m_positionZ = instance->GetHeight(start.GetPositionX(), start.GetPositionY(),
                from.GetPositionZ() + 5.0f);
            if (start.GetPositionZ() <= INVALID_HEIGHT)
                start = from;

            TempSummon* raider = instance->SummonCreature(entry, start);
            if (!raider)
                return;

            _raiders.push_back(raider->GetGUID());
            if (entry == NPC_JUNGLE_BREWSTEALER)
                return;                         // knows his way

            raider->setActive(true);
            raider->SetWalk(false);
            raider->SetHomePosition(where);
            raider->GetMotionMaster()->MovePoint(0, where);
        }

        // ---------------------------------------------------------------------------------- stage 1

        void UpdateRoad()
        {
            Creature* bo = GetCreature(DATA_BO);
            if (!bo)
                return;

            if (!_hasSetOut)
            {
                if (!_introSaid && IsPlayerNear(bo->GetPosition(), 25.0f))
                {
                    _introSaid = true;
                    BoSays(SAY_INTRO);
                }

                if (!IsCountdownRunning())
                    StartCountdown(WORLD_STATE_SETS_OUT_IN, FirstWait, [this]
                    {
                        _hasSetOut = true;
                        BoSays(SAY_SURPRISE);
                        MoveBoOn(0);
                    });
                return;
            }

            if (_isWalking)
            {
                // He hangs somewhere.
                if (_walkTime > LongestWalk)
                {
                    Position const& where = BoWay[_nextPoint];
                    bo->NearTeleportTo(where.GetPositionX(), where.GetPositionY(), where.GetPositionZ(),
                        where.GetOrientation());
                    BoArrived(_nextPoint);
                }
                return;
            }

            if (!IsPlayerNear(bo->GetPosition(), BoWaits) || !IsRoadClear())
                return;

            if (_nextPoint < LastPoint)
            {
                MoveBoOn(_nextPoint + 1);
                return;
            }

            BoSays(SAY_GOOD_PLACE);
            _walkTime = 0;
            StartStage(STAGE_BREW);
        }

        void MoveBoOn(uint32 point)
        {
            Creature* bo = GetCreature(DATA_BO);
            if (!bo)
                return;

            _isWalking = true;
            _walkTime = 0;
            _nextPoint = point;
            bo->SetWalk(false);
            bo->GetMotionMaster()->MovePoint(point, BoWay[point], FORCED_MOVEMENT_NONE, 0.0f, point < PointClimb);
        }

        void BoArrived(uint32 point)
        {
            if (!_isWalking || point != _nextPoint)
                return;

            _isWalking = false;
            _hasStopped = false;
            SetCheckpoint(BoWay[point]);
        }

        bool IsDead(uint32 dataType)
        {
            Creature const* creature = GetCreature(dataType);
            return !creature || !creature->IsAlive();
        }

        // What happens where he stands. True when he can go on.
        bool IsRoadClear()
        {
            bool const isFirstCall = !_hasStopped;
            _hasStopped = true;

            switch (_nextPoint)
            {
                case PointAmbush:
                    if (isFirstCall)
                    {
                        BoSays(SAY_WATCH_OUT);
                        for (Position const& from : AmbushFrom)
                            SummonRaider(NPC_UNGA_SPEARSCAMP, from, BoWay[PointAmbush]);
                        return false;
                    }

                    if (!_raiders.empty())
                        return false;

                    BoSays(SAY_NEW_TRICK);
                    return true;
                case PointBirds:
                    if (isFirstCall)
                        BoSays(SAY_BIRDS);
                    return IsDead(DATA_BIRD_HAVER);
                case PointFirstKeg:
                    if (isFirstCall)
                    {
                        BoSays(SAY_FIRST_KEG);
                        BoSays(SAY_KEEP_MOVING, 5s);
                        _walkTime = 0;
                    }
                    return _walkTime > 7 * IN_MILLISECONDS;
                case PointGladiators:
                {
                    bool const areDead = IsDead(DATA_OKU_OKU) && IsDead(DATA_GAGOON);
                    if (isFirstCall && !areDead)
                        BoSays(SAY_GLADIATORS);
                    return areDead;
                }
                default:
                    return true;
            }
        }

        // ---------------------------------------------------------------------------------- stage 2

        // He is another creature there. After a restart of the server he is there at once.
        void BringBo()
        {
            if (GetCreature(DATA_BO_AT_CAULDRON))
                return;

            if (Creature* bo = GetCreature(DATA_BO))
                bo->DespawnOrUnsummon();

            instance->SummonCreature(NPC_BO_AT_CAULDRON, BoAtCauldron);
            SetCheckpoint(AtTheCauldron);
        }

        void UpdateBrew()
        {
            if (!_brewBegun)
            {
                // He says his last words on the road.
                if (_hasSetOut && _walkTime < 4 * IN_MILLISECONDS)
                    return;

                BringBo();
                _brewBegun = true;
                BoSays(SAY_CAULDRON, 3s);
                BoSays(SAY_WHAT_WAS_THAT, 9s);
                BoSays(SAY_THE_DEAL, 13s);
                BoSays(SAY_FIND_BREW, 18s);
                _events.ScheduleEvent(EVENT_BREW_GROWS, 4s);
                _events.ScheduleEvent(EVENT_DRINK, 5s);
                _events.ScheduleEvent(EVENT_ASSAULT, 25s);
            }

            std::vector<Position> hidden;
            std::erase_if(_containers, [&](Container const& container)
            {
                GameObject* go = instance->GetGameObject(container.Guid);
                if (!go)
                    return true;

                if (!IsPlayerNear(go->GetPosition(), FindRange))
                {
                    if (!container.IsOnHut)
                        hidden.push_back(go->GetPosition());
                    return false;
                }

                _carried += container.Brew;
                go->DespawnOrUnsummon(0ms, Seconds(DAY));
                return true;
            });

            if (_carried && IsPlayerNear(AtTheCauldron, CauldronRange))
            {
                _brew = std::min(_brew + _carried, BrewWanted);
                _carried = 0;
            }

            ShowBrew();
            if (_carried >= FullHands || hidden.empty())
                hidden = { AtTheCauldron };
            ShowWay(hidden, _carried >= FullHands ? "Bo's cauldron" : "Unga brew");

            if (_brew < BrewWanted)
                return;

            _events.Reset();
            _carried = 0;
            ShowWorldState(WORLD_STATE_BREW, 0);
            ShowWorldState(WORLD_STATE_BREW_CARRIED, 0);
            StartStage(STAGE_CAPTAIN);
        }

        void ShowBrew()
        {
            ShowWorldState(WORLD_STATE_BREW, _brew);
            ShowWorldState(WORLD_STATE_BREW_CARRIED, _carried);
        }

        void LoseBrew(uint32 amount)
        {
            if (GetStage() != STAGE_BREW)
                return;

            _brew -= std::min(_brew, amount);
            ShowBrew();
        }

        void BeginAssault()
        {
            if (_raiders.size() >= MaxRaiders)
                return;

            std::vector<Assault> assaults = { Assault::Ship, Assault::Thief, Assault::Raiders };
            std::erase(assaults, _lastAssault);
            _lastAssault = assaults[urand(0, uint32(assaults.size()) - 1)];

            switch (_lastAssault)
            {
                case Assault::Ship:
                    BoSays(SAY_SHIPS);
                    SendShip();
                    break;
                case Assault::Thief:
                    BoSays(SAY_THIEF);
                    SummonRaider(NPC_JUNGLE_BREWSTEALER, ThievesFrom[urand(0, std::size(ThievesFrom) - 1)],
                        AtTheCauldron);
                    break;
                case Assault::Raiders:
                {
                    Position const& from = RaidersFrom[urand(0, std::size(RaidersFrom) - 1)];
                    for (uint32 i = 0; i < 3; ++i)
                        SummonRaider(NPC_UNGA_HOZEKATEER, from, AtTheCauldron);
                    LetRaiderShout();
                    break;
                }
                case Assault::None:
                    break;
            }
        }

        void SendShip()
        {
            TempSummon* ship = instance->SummonCreature(NPC_HOZEN_PIRATE_SHIP,
                ShipsFrom[urand(0, std::size(ShipsFrom) - 1)]);
            if (!ship)
                return;

            ship->setActive(true);
            ship->SetReactState(REACT_PASSIVE);
            ship->SetDisableGravity(true);
            ship->GetMotionMaster()->MovePoint(0, ShipLands, FORCED_MOVEMENT_NONE, 9.0f, false);
            ship->DespawnOrUnsummon(20s);
            _events.ScheduleEvent(EVENT_SHIP_LANDS, 15s);
        }

        void LetRaiderShout()
        {
            if (!_raiders.empty())
                DCPandaria::SayIfText(instance->GetCreature(_raiders.back()), SAY_RAIDERS);
        }

        // Whoever stands at the cauldron without a fight drinks.
        void Drink()
        {
            uint32 drinkers = 0;
            for (ObjectGuid const& guid : _raiders)
                if (Creature const* raider = instance->GetCreature(guid))
                    if (raider->GetEntry() != NPC_JUNGLE_BREWSTEALER && !raider->IsInCombat()
                        && raider->GetExactDist(&AtTheCauldron) < DrinkRange)
                        ++drinkers;

            if (drinkers)
                LoseBrew(std::min<uint32>(drinkers, 3));
        }

        // ---------------------------------------------------------------------------------- stage 3

        void UpdateCaptain()
        {
            BringBo();
            Creature const* captain = instance->GetCreature(_captain);
            if (IsCountdownRunning() || (captain && captain->IsAlive()))
                return;

            SendShip();
            _events.CancelEvent(EVENT_SHIP_LANDS);
            StartCountdown(WORLD_STATE_CAPTAIN_IN, CaptainWait, [this]
            {
                if (TempSummon* summon = instance->SummonCreature(NPC_CAPTAIN_OOK, ShipLands))
                {
                    _captain = summon->GetGUID();
                    summon->SetHomePosition(CaptainLands);
                    summon->GetMotionMaster()->MoveJump(CaptainLands, 10.0f, 8.0f);
                    ShowWay({ CaptainLands }, "Captain Ook");
                }
            });
        }

        void Celebrate()
        {
            for (ObjectGuid const& guid : _raiders)
                if (Creature* raider = instance->GetCreature(guid))
                    raider->DespawnOrUnsummon(2s);

            BoSays(SAY_DELICIOUS, 2s);
            BoSays(SAY_STRONG_BREW, 9s);
            BoSays(SAY_REST_MY_EYES, 16s);
            FinishScenario();

            scheduler.Schedule(14s, [this](TaskContext const& /*context*/)
            {
                if (Creature* bo = GetCreature(DATA_BO_AT_CAULDRON))
                {
                    bo->SetHomePosition(BoSleeps);
                    bo->GetMotionMaster()->MoveJump(BoSleeps, 10.0f, 10.0f);
                }
            }).Schedule(18s, [this](TaskContext const& /*context*/)
            {
                if (Creature* bo = GetCreature(DATA_BO_AT_CAULDRON))
                    bo->SetStandState(UNIT_STAND_STATE_SLEEP);
            });
        }

        void ExecuteEvent(uint32 eventId)
        {
            switch (eventId)
            {
                case EVENT_BREW_GROWS:
                    _brew = std::min(_brew + 1, BrewWanted);
                    _events.ScheduleEvent(EVENT_BREW_GROWS, 4s);
                    break;
                case EVENT_ASSAULT:
                    BeginAssault();
                    _events.ScheduleEvent(EVENT_ASSAULT, 40s, 50s);
                    break;
                case EVENT_DRINK:
                    Drink();
                    _events.ScheduleEvent(EVENT_DRINK, 5s);
                    break;
                case EVENT_SHIP_LANDS:
                    for (uint32 i = 0; i < 3; ++i)
                        SummonRaider(NPC_UNGA_SCALLYWAG, CaptainLands, AtTheCauldron);
                    LetRaiderShout();
                    break;
                default:
                    break;
            }
        }

        EventMap _events;
        uint32 _stepTimer = StepInterval;

        bool _introSaid = false;
        bool _hasSetOut = false;
        uint32 _nextPoint = 0;                  // where Bo goes, or stands when he has arrived
        uint32 _walkTime = 0;
        bool _isWalking = false;
        bool _hasStopped = false;               // what waits at the point has begun

        bool _brewBegun = false;
        std::vector<Container> _containers;
        uint32 _brew = 0;
        uint32 _carried = 0;                    // found, not yet in the cauldron
        Assault _lastAssault = Assault::None;
        GuidVector _raiders;                    // whom this script has brought

        ObjectGuid _captain;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_unga_ingoo_InstanceMapScript(map);
    }
};

void AddSC_instance_unga_ingoo()
{
    new instance_unga_ingoo();
}
