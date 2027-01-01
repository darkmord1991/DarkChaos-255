/*
 * The Secrets of Ragefire (map 1131) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (instance_secrets_of_ragefire.cpp and secrets_of_ragefire.cpp of
 * src/server/scripts/Pandaria/Scenarios/SecretsOfRagefire at 02665d9f). LoA is GPL-2.0-or-later; its copyright holders
 * are listed in its THANKS.md.
 *
 *   instance_secrets_of_ragefire   map 1131
 *
 * Six stages:
 *   Follow the Gob Squad       Five goblins blow up the iron gate.
 *   Defeat the Kor'kron        six guards, then Dark Shaman Xorenth, who seals the way on
 *   Search the chamber         three places
 *   The sealed gate            Whelps hatch. Ticker builds a bomb of seven parts that lie about in the chamber.
 *   Defend the Gob Squad       The bomb fails. Four attacks from the galleries
 *   Overseer Elaglo            jumps down when they are beaten
 *
 * DC deltas vs LoA:
 *   * Nothing here needs a click. The charges go off when somebody comes near the detonator, a place is searched when
 *     somebody comes near it, a part is picked up by walking over it and handed over near Ticker. When nobody does it
 *     for a while, the goblins do it themselves.
 *   * Whoever picks up a part takes all of its kind (MoP: one thing in the hands at a time, seven walks).
 *   * No goblin costume for the players: it had no use but the look.
 *   * No bonus objective against the clock.
 */

#include "Creature.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "StringFormat.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "pandaria_scenario.h"
#include "secrets_of_ragefire_dc.h"
#include <cmath>
#include <map>
#include <vector>

using namespace SecretsOfRagefire;

namespace
{
enum WorldStates
{
    WORLD_STATE_STAGE_FOLLOW    = 9880,
    WORLD_STATE_STAGE_KORKRON   = 9881,
    WORLD_STATE_STAGE_SEARCH    = 9882,
    WORLD_STATE_STAGE_GATE      = 9883,
    WORLD_STATE_STAGE_HOLDOUT   = 9884,
    WORLD_STATE_STAGE_ELAGLO    = 9885,
    WORLD_STATE_FINISHED        = 9886,
    WORLD_STATE_PLACES_LEFT     = 9887,
    WORLD_STATE_PARTS_LEFT      = 9888,
    WORLD_STATE_ATTACK          = 9889
};

enum GameObjects
{
    GO_IRON_GATE                = 220168,       // at the entrance: the goblins blow it up
    GO_SEALED_GATE              = 220169,       // at the other end: ready is open here, active is shut
    GO_EMERGENCY_TELEPORTER     = 220066
};

enum Texts
{
    SAY_PATCH_EGGS              = 0,
    SAY_NEWT_ARTIFACTS          = 3,
    SAY_TICKER_EGG              = 6,
    SAY_TICKER_CANNON_BALLS     = 7,
    SAY_TICKER_PONY             = 8,
    SAY_TICKER_CAREFUL          = 9,
    SAY_TICKER_BATTERIES        = 10
};

uint32 const SPELL_SEALED_GATE = 140923;

struct Line
{
    uint32 Speaker;
    uint8 Text;
    Milliseconds Pause;                         // after the line before
};

// The squad leaves while it still talks: see BeginFollow.
Line const Intro[] =
{
    { NPC_GRIT,    0, 3500ms },
    { NPC_NEWT,    0, 3200ms },
    { NPC_GRIT,    1, 2100ms },
    { NPC_TICKER,  0, 3900ms },
    { NPC_GRIT,    2, 3500ms },
    { NPC_GRIT,    5, 3000ms },
    { NPC_GRIT,    3, 2500ms },
    { NPC_GRIT,    4, 6000ms },
    { NPC_GRIT,    6, 6000ms },
    { NPC_NEWT,    1, 2700ms },
    { NPC_NEWT,    2, 5000ms }
};

Line const Ambush[] =
{
    { NPC_GRIT,    8, 100ms  },
    { NPC_XORENTH, 0, 1500ms },
    { NPC_TICKER,  1, 2500ms },
    { NPC_GRIT,    9, 4700ms }
};

Line const XorenthComes[] =
{
    { NPC_XORENTH, 1, 500ms  },
    { NPC_XORENTH, 2, 2400ms },
    { NPC_GRIT,   10, 5000ms },
    { NPC_XORENTH, 3, 2500ms },
    { NPC_GRIT,   11, 4800ms }
};

Line const AfterXorenth[] =
{
    { NPC_VOLT,    0, 1500ms },
    { NPC_GRIT,   12, 4500ms },
    { NPC_GRIT,   13, 3500ms }
};

Line const AtTheGate[] =
{
    { NPC_GRIT,   15, 1000ms },
    { NPC_TICKER,  2, 3700ms },
    { NPC_TICKER,  3, 2700ms },
    { NPC_GRIT,   16, 3600ms },
    { NPC_TICKER,  4, 6100ms },
    { NPC_TICKER,  5, 4900ms }
};

Line const TheBomb[] =
{
    { NPC_TICKER, 11, 3000ms },
    { NPC_TICKER, 12, 3500ms },
    { NPC_NEWT,    4, 2900ms },
    { NPC_VOLT,    1, 1500ms },
    { NPC_TICKER, 13, 2500ms },
    { NPC_GRIT,   17, 2600ms },
    { NPC_TICKER, 14, 4500ms },
    { NPC_TICKER, 15, 3600ms }
};

Milliseconds const TheBombExplodes = 26800ms;   // 2.7 seconds after the last line

Line const AfterTheBomb[] =
{
    { NPC_VOLT,    2, 3900ms },
    { NPC_PATCH,   1, 1000ms },
    { NPC_VOLT,    3, 1500ms },
    { NPC_PATCH,   2, 2100ms },
    { NPC_NEWT,    5, 1500ms },
    { NPC_GRIT,   18, 1400ms },
    { NPC_GRIT,   19, 4900ms },
    { NPC_PATCH,   3, 4500ms }
};

Milliseconds const SquadGetsUp = 13s;           // after the explosion
Milliseconds const ElagloComes = 23500ms;

Line const ElagloWatches[] =
{
    { NPC_ELAGLO,  2, 1500ms },
    { NPC_ELAGLO,  3, 3700ms },
    { NPC_ELAGLO,  4, 5000ms },
    { NPC_GRIT,   20, 3000ms }
};

Line const Outro[] =
{
    { NPC_PATCH,   4, 2000ms },
    { NPC_GRIT,   22, 5500ms }
};

struct Place
{
    uint32 Entry;
    Position Where;
};

Place const AtTheIronGate[] =
{
    { NPC_NEWT,   { 1419.8f, 887.0f, 38.2f, 1.7f } },
    { NPC_GRIT,   { 1412.0f, 857.5f, 38.2f, 1.2f } },
    { NPC_PATCH,  { 1411.0f, 871.0f, 38.2f, 1.3f } },
    { NPC_VOLT,   { 1415.7f, 851.8f, 38.5f, 1.5f } },
    { NPC_TICKER, { 1408.5f, 864.0f, 38.2f, 1.2f } }
};

Place const BehindTheIronGate[] =
{
    { NPC_NEWT,   { 1409.9f, 923.0f, 37.0f, 1.2f } },
    { NPC_GRIT,   { 1411.5f, 924.9f, 37.0f, 1.2f } },
    { NPC_PATCH,  { 1407.5f, 920.1f, 37.0f, 1.2f } },
    { NPC_VOLT,   { 1414.6f, 920.9f, 37.2f, 1.2f } },
    { NPC_TICKER, { 1411.1f, 917.8f, 37.2f, 1.2f } }
};

Place const InTheChamber[] =
{
    { NPC_NEWT,   { 1449.0f, 1057.0f, 34.5f, 0.98f } },     // the artifacts
    { NPC_PATCH,  { 1416.7f, 1043.3f, 34.7f, 2.56f } },     // the eggs
    { NPC_VOLT,   { 1391.0f, 996.0f, 34.3f, 3.95f } },      // the crates
    { NPC_GRIT,   { 1436.0f, 1010.0f, 34.5f, 1.8f } },
    { NPC_TICKER, { 1432.0f, 1014.0f, 34.4f, 1.8f } }
};

Place const AtTheSealedGate[] =
{
    { NPC_NEWT,   { 1483.8f, 1009.4f, 37.9f, 5.8f } },
    { NPC_PATCH,  { 1482.2f, 1006.8f, 37.6f, 6.0f } },
    { NPC_VOLT,   { 1483.4f, 999.7f, 37.7f, 0.1f } },
    { NPC_GRIT,   { 1491.2f, 1003.2f, 38.2f, 5.9f } },
    { NPC_TICKER, { 1493.1f, 1001.0f, 38.2f, 0.0f } }
};

Place const AroundTheTeleporter[] =
{
    { NPC_NEWT,   { 1449.0f, 1000.0f, 34.4f, 2.4f } },
    { NPC_PATCH,  { 1441.0f, 1007.5f, 34.5f, 2.5f } },
    { NPC_VOLT,   { 1455.0f, 1010.0f, 34.6f, 3.1f } },
    { NPC_GRIT,   { 1448.0f, 1012.0f, 34.5f, 3.3f } },
    { NPC_TICKER, { 1452.0f, 1005.0f, 34.3f, 2.9f } }
};

Position const NewtAtTheDetonator = { 1422.6f, 862.7f, 38.4f, 2.2f };

// Xorenth's guards
Place const Guards[] =
{
    { NPC_EMBERGUARD,  { 1421.4f, 997.5f, 34.1f, 5.6f } },
    { NPC_EMBERGUARD,  { 1439.5f, 988.9f, 34.1f, 4.4f } },
    { NPC_SHADOWBLADE, { 1443.1f, 984.4f, 34.1f, 4.4f } },
    { NPC_SHADOWBLADE, { 1421.4f, 990.2f, 34.1f, 5.4f } },
    { NPC_DARK_SHAMAN, { 1434.9f, 984.7f, 34.1f, 4.4f } },
    { NPC_DARK_SHAMAN, { 1414.6f, 997.9f, 34.1f, 5.4f } }
};

Position const Start = { 1395.8f, 805.0f, 39.4f, 2.03f };
Position const Detonator = { 1420.8f, 865.5f, 38.5f, 0.0f };
Position const InsideTheIronGate = { 1415.0f, 903.0f, 38.6f, 1.6f };
Position const Xorenth = { 1435.8f, 1006.4f, 34.6f, 4.32f };
Position const EndOfTheChamber = { 1432.0f, 985.0f, 34.4f, 1.5f };
Position const MiddleOfTheChamber = { 1443.0f, 1000.0f, 34.4f, 0.1f };
Position const SealedGate = { 1491.0f, 1002.0f, 38.2f, 0.0f };
Position const BeforeTheSealedGate = { 1486.0f, 1003.0f, 37.9f, 3.1f };
Position const Bomb = { 1498.8f, 1001.1f, 38.5f, 3.1f };
Position const Teleporter = { 1437.8f, 1010.2f, 34.3f, 4.68f };
Position const ElagloOnTheGallery = { 1453.5f, 1069.5f, 49.2f, 4.37f };
Position const ElagloInTheChamber = { 1441.8f, 1036.5f, 34.0f, 4.37f };
float const BehindTheSealedGate = 1501.0f;

Position const Whelps[] =
{
    { 1412.2f, 1047.3f, 34.9f, 5.4f },
    { 1409.6f, 1047.3f, 35.2f, 5.4f },
    { 1412.4f, 1045.2f, 35.0f, 5.4f },
    { 1407.6f, 1045.7f, 35.4f, 5.4f },
    { 1413.1f, 1049.4f, 35.0f, 5.4f },
    { 1409.8f, 1043.8f, 35.1f, 5.4f }
};

// Something to look at in the chamber, and the goblin who has something to say about it
struct Find
{
    Position Where;
    uint32 Speaker;
    uint8 Text;
    char const* Announcement;                   // when he has no text
};

Find const Finds[] =
{
    { { 1411.0f, 1047.0f, 35.0f, 0.0f }, NPC_PATCH, SAY_PATCH_EGGS, nullptr },
    { { 1453.2f, 1063.2f, 35.0f, 0.0f }, NPC_NEWT, SAY_NEWT_ARTIFACTS, nullptr },
    { { 1387.5f, 992.0f, 34.0f, 0.0f }, NPC_VOLT, 0, "Crates of weapons, enough for a whole army!" }
};

uint32 const FindCount = uint32(std::size(Finds));

struct Part
{
    uint32 Entry;
    uint32 Count;
    Position Where;
    uint8 Text;                                 // of Ticker, when he gets it
    char const* Name;
};

Part const Parts[] =
{
    { NPC_BATTERY,      2, { 1385.0f, 995.3f, 34.2f, 0.0f },  SAY_TICKER_BATTERIES,    "the two batteries"         },
    { NPC_POOL_PONY,    1, { 1387.7f, 1006.8f, 36.9f, 0.0f }, SAY_TICKER_PONY,         "the pool pony"             },
    { NPC_BROKEN_EGG,   1, { 1414.7f, 1051.8f, 34.6f, 0.0f }, SAY_TICKER_EGG,          "the proto-drake egg yolk"  },
    { NPC_CANNON_BALLS, 3, { 1447.7f, 1065.5f, 34.9f, 0.0f }, SAY_TICKER_CANNON_BALLS, "the three cannon balls"    }
};

uint32 const PartCount = uint32(std::size(Parts));

// One who jumps down from a gallery
struct Attacker
{
    uint32 Entry;
    Position From;
    Position To;
};

std::vector<Attacker> const Attacks[] =
{
    {
        { NPC_FLAME_HOUND,  { 1447.3f, 1072.0f, 49.8f, 4.45f }, { 1441.0f, 1037.0f, 34.0f, 4.45f } },
        { NPC_FLAME_HOUND,  { 1460.9f, 1066.0f, 50.5f, 4.41f }, { 1447.0f, 1035.0f, 34.3f, 4.41f } },
        { NPC_DARK_SHAMAN,  { 1450.5f, 1070.0f, 49.4f, 4.45f }, { 1438.2f, 1038.2f, 34.0f, 4.45f } },
        { NPC_DARK_SHAMAN,  { 1456.7f, 1067.4f, 49.7f, 4.41f }, { 1434.0f, 1040.0f, 34.0f, 4.41f } }
    },
    {
        { NPC_DARK_SHAMAN,  { 1468.3f, 950.8f, 53.6f, 2.58f },  { 1436.0f, 980.0f, 34.5f, 2.0f }   },
        { NPC_FLAME_HOUND,  { 1466.7f, 948.4f, 53.5f, 2.56f },  { 1430.0f, 975.0f, 34.0f, 2.0f }   },
        { NPC_FLAME_HOUND,  { 1462.3f, 943.0f, 53.0f, 2.56f },  { 1424.0f, 972.0f, 33.4f, 1.6f }   },
        { NPC_DARK_SHAMAN,  { 1462.2f, 939.8f, 52.3f, 2.58f },  { 1434.0f, 968.0f, 34.6f, 1.6f }   },
        { NPC_DIRE_SOLDIER, { 1464.4f, 945.6f, 53.2f, 2.53f },  { 1428.0f, 966.0f, 33.7f, 1.6f }   }
    },
    {
        { NPC_DARK_SHAMAN,  { 1395.8f, 1054.8f, 56.8f, 5.65f }, { 1424.0f, 1030.0f, 34.4f, 5.6f }  },
        { NPC_EMBERGUARD,   { 1398.2f, 1057.2f, 56.5f, 5.48f }, { 1428.0f, 1018.0f, 34.4f, 5.6f }  },
        { NPC_EMBERGUARD,   { 1399.8f, 1060.6f, 56.5f, 5.48f }, { 1430.0f, 1026.0f, 34.1f, 5.5f }  },
        { NPC_SHADOWBLADE,  { 1402.3f, 1064.0f, 57.1f, 5.60f }, { 1435.0f, 1022.0f, 34.4f, 5.5f }  }
    },
    {
        { NPC_SHADOWBLADE,  { 1356.3f, 995.0f, 60.4f, 0.22f },  { 1405.0f, 1002.0f, 34.4f, 0.1f }  },
        { NPC_DIRE_SOLDIER, { 1352.8f, 1001.1f, 60.5f, 0.22f }, { 1399.0f, 1011.0f, 34.6f, 0.1f }  },
        { NPC_EMBERGUARD,   { 1359.8f, 1003.6f, 63.1f, 0.22f }, { 1408.0f, 1016.0f, 34.4f, 6.2f }  },
        { NPC_DARK_SHAMAN,  { 1353.6f, 1008.2f, 60.9f, 0.22f }, { 1403.0f, 1008.0f, 34.5f, 0.0f }  }
    }
};

uint32 const AttackCount = uint32(std::size(Attacks));

// Yards
float const DetonatorRange = 7.0f;
float const AmbushRange = 50.0f;
float const FindRange = 9.0f;
float const GateRange = 20.0f;
float const PartRange = 8.0f;
float const TickerRange = 9.0f;

// Seconds, one step of the script each
uint32 const DetonatorWaits = 30;
uint32 const FindWaits = 75;                    // then a goblin tells what he sees
uint32 const GateWaits = 45;
uint32 const PartWaits = 90;                    // then a goblin brings a part, and every PartWaitsMore the next one
uint32 const PartWaitsMore = 30;
uint32 const FirstAttackAfter = 14;
uint32 const NextAttackAfter = 3;

uint32 const StepInterval = 1 * IN_MILLISECONDS;
Milliseconds const JumpLasts = 3s;
}

class instance_secrets_of_ragefire : public InstanceMapScript
{
public:
    instance_secrets_of_ragefire() : InstanceMapScript(SORScriptName, MapSecretsOfRagefire) { }

    struct instance_secrets_of_ragefire_InstanceMapScript : public DCPandaria::ScenarioInstance
    {
        instance_secrets_of_ragefire_InstanceMapScript(Map* map) : ScenarioInstance(map,
            {
                { WORLD_STATE_STAGE_FOLLOW,  "Follow the Gob Squad to the iron gate!"                         },
                { WORLD_STATE_STAGE_KORKRON, "The gate is open. Storm the chamber!"                           },
                { WORLD_STATE_STAGE_SEARCH,  "Search the chamber: eggs, crates and artifacts!"                },
                { WORLD_STATE_STAGE_GATE,    "The Gob Squad needs you at the sealed gate!"                    },
                { WORLD_STATE_STAGE_HOLDOUT, "Defend the Gob Squad until the teleporter is ready!"            },
                { WORLD_STATE_STAGE_ELAGLO,  "Overseer Elaglo joins the battle!"                              },
                { WORLD_STATE_FINISHED,      "Overseer Elaglo is dead. The teleporter is ready!"              }
            }, NPC_ELAGLO, Start)
        {
            SetHeaders(DataHeader);
            SetBossNumber(ENCOUNTER_COUNT);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            ScenarioInstance::OnCreatureCreate(creature);
            switch (creature->GetEntry())
            {
                case NPC_GRIT:
                case NPC_NEWT:
                case NPC_PATCH:
                case NPC_VOLT:
                case NPC_TICKER:
                    creature->setActive(true);
                    creature->SetReactState(REACT_PASSIVE);
                    _actors[creature->GetEntry()] = creature->GetGUID();
                    break;
                case NPC_XORENTH:
                case NPC_ELAGLO:
                case NPC_DETONATOR:
                case NPC_MANTID_BOMB:
                case NPC_BATTERY:
                case NPC_POOL_PONY:
                case NPC_BROKEN_EGG:
                case NPC_CANNON_BALLS:
                    _actors[creature->GetEntry()] = creature->GetGUID();
                    break;
                case NPC_BOMB:
                    _bombs.push_back(creature->GetGUID());
                    break;
                case NPC_RAGEFIRE_PEON:
                    _peons.push_back(creature->GetGUID());
                    break;
                default:
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            ScenarioInstance::OnGameObjectCreate(go);
            switch (go->GetEntry())
            {
                case GO_IRON_GATE:
                    _ironGate = go->GetGUID();
                    break;
                case GO_SEALED_GATE:
                    _sealedGate = go->GetGUID();
                    break;
                default:
                    break;
            }
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!ScenarioInstance::SetBossState(type, state))
                return false;

            if (type == DATA_ELAGLO && state == DONE && !IsFinished())
                Celebrate();

            return true;
        }

        void Update(uint32 diff) override
        {
            ScenarioInstance::Update(diff);
            if (_stepTimer > diff)
            {
                _stepTimer -= diff;
                return;
            }

            _stepTimer = StepInterval;
            if (!GetAnyPlayer())
                return;

            KeepSquadMoving();
            if (IsFinished())
                return;

            if (!_isPrepared)
                Prepare();

            if (!_isStageBegun)
            {
                _isStageBegun = true;
                _idle = 0;
                BeginStage();
                return;
            }

            if (GetStage() >= STAGE_SEARCH)
                BringBackFromBehindTheGate();

            switch (GetStage())
            {
                case STAGE_FOLLOW:
                    UpdateFollow();
                    break;
                case STAGE_KORKRON:
                    UpdateKorkron();
                    break;
                case STAGE_SEARCH:
                    UpdateSearch();
                    break;
                case STAGE_GATE:
                    UpdateGate();
                    break;
                case STAGE_HOLDOUT:
                    UpdateHoldout();
                    break;
                default:
                    break;
            }
        }

    private:
        enum GatePhases
        {
            GATE_GATHER                 = 0,
            GATE_PARTS                  = 1,
            GATE_BOMB                   = 2
        };

        struct PartState
        {
            ObjectGuid Carrier;
            bool IsDelivered = false;
        };

        // ---------------------------------------------------------------------------------- tools

        Creature* GetActor(uint32 entry)
        {
            auto const itr = _actors.find(entry);
            return itr == _actors.end() ? nullptr : instance->GetCreature(itr->second);
        }

        Player* GetPlayerNear(Position const& where, float range) const
        {
            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster() && player->GetExactDist(&where) < range)
                        return player;

            return nullptr;
        }

        Player* GetRandomPlayer() const
        {
            std::vector<Player*> players;
            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster())
                        players.push_back(player);

            return players.empty() ? nullptr : players[urand(0, players.size() - 1)];
        }

        template <class Action>
        void Later(Milliseconds time, Action action)
        {
            scheduler.Schedule(time, [action](TaskContext const& /*context*/) { action(); });
        }

        void Say(uint32 speaker, uint8 text, Milliseconds delay = 0ms)
        {
            DCPandaria::SayIfText(GetActor(speaker), text, GetAnyPlayer(), delay);
        }

        template <std::size_t N>
        void Converse(Line const (&lines)[N])
        {
            Milliseconds time = 0ms;
            for (Line const& line : lines)
            {
                time += line.Pause;
                Say(line.Speaker, line.Text, time);
            }
        }

        void Attack(Creature* creature)
        {
            if (Player* player = GetRandomPlayer())
                creature->AI()->AttackStart(player);
        }

        // Sends whoever stands about idle at the players. How many are still alive?
        uint32 KeepFighting(std::vector<ObjectGuid> const& fighters)
        {
            uint32 alive = 0;
            for (ObjectGuid const& guid : fighters)
            {
                Creature* creature = instance->GetCreature(guid);
                if (!creature || !creature->IsAlive())
                    continue;

                ++alive;
                if (creature->HasReactState(REACT_AGGRESSIVE) && !creature->IsInCombat() && !creature->IsInEvadeMode())
                    Attack(creature);
            }

            return alive;
        }

        void RemoveActor(uint32 entry, Milliseconds delay = 0ms)
        {
            if (Creature* creature = GetActor(entry))
                creature->DespawnOrUnsummon(delay);
        }

        void SetGate(ObjectGuid const& guid, GOState state)
        {
            if (GameObject* gate = instance->GetGameObject(guid))
                gate->SetGoState(state);
        }

        void Explode(ObjectGuid const& guid)
        {
            if (Creature* bomb = instance->GetCreature(guid))
            {
                bomb->CastSpell(bomb, SPELL_EXPLOSION, true);
                bomb->DespawnOrUnsummon(1s);
            }
        }

        // ---------------------------------------------------------------------------------- the squad

        void SendGoblin(uint32 entry, Position const& where)
        {
            _ways[entry] = where;
            if (Creature* goblin = GetActor(entry))
            {
                goblin->SetStandState(UNIT_STAND_STATE_STAND);
                goblin->SetWalk(false);
                goblin->SetHomePosition(where);
                goblin->GetMotionMaster()->MovePoint(0, where);
            }
        }

        template <std::size_t N>
        void SendSquad(Place const (&places)[N])
        {
            for (Place const& place : places)
                SendGoblin(place.Entry, place.Where);
        }

        template <std::size_t N>
        void PutSquad(Place const (&places)[N])
        {
            _ways.clear();
            for (Place const& place : places)
                if (Creature* goblin = GetActor(place.Entry))
                {
                    goblin->SetHomePosition(place.Where);
                    goblin->NearTeleportTo(place.Where.GetPositionX(), place.Where.GetPositionY(),
                        place.Where.GetPositionZ(), place.Where.GetOrientation());
                }
        }

        // Somebody who talks to Grit stops him.
        void KeepSquadMoving()
        {
            for (auto itr = _ways.begin(); itr != _ways.end();)
            {
                Creature* goblin = GetActor(itr->first);
                if (goblin && !goblin->IsStopped())
                {
                    ++itr;
                    continue;
                }

                if (goblin && goblin->GetExactDist2d(&itr->second) > 2.0f)
                {
                    goblin->GetMotionMaster()->MovePoint(0, itr->second);
                    ++itr;
                    continue;
                }

                if (goblin)
                    goblin->SetFacingTo(itr->second.GetOrientation());
                itr = _ways.erase(itr);
            }
        }

        // ---------------------------------------------------------------------------------- the stages

        // With the first player, in a new copy and after a restart of the server
        void Prepare()
        {
            _isPrepared = true;
            for (Position const& where : { Start, Detonator, EndOfTheChamber, SealedGate, ElagloInTheChamber })
                instance->LoadGrid(where.GetPositionX(), where.GetPositionY());

            if (GetStage() > STAGE_FOLLOW)
            {
                SetGate(_ironGate, GO_STATE_ACTIVE);
                RemoveActor(NPC_DETONATOR);
                for (ObjectGuid const& guid : _bombs)
                    if (Creature* bomb = instance->GetCreature(guid))
                        bomb->DespawnOrUnsummon();
            }

            if (GetStage() <= STAGE_KORKRON && GetBossState(DATA_XORENTH) != DONE)
            {
                for (Place const& guard : Guards)
                    if (TempSummon* summon = instance->SummonCreature(guard.Entry, guard.Where))
                    {
                        summon->SetReactState(REACT_PASSIVE);
                        summon->SetImmuneToAll(true);
                        _fighters.push_back(summon->GetGUID());
                    }
                instance->SummonCreature(NPC_XORENTH, Xorenth);
            }

            if (GetStage() > STAGE_KORKRON)
                SealGate();

            switch (GetStage())
            {
                case STAGE_KORKRON:
                    PutSquad(BehindTheIronGate);
                    break;
                case STAGE_SEARCH:
                case STAGE_GATE:
                    PutSquad(InTheChamber);
                    break;
                case STAGE_HOLDOUT:
                case STAGE_ELAGLO:
                    PutSquad(AroundTheTeleporter);
                    break;
                default:
                    break;
            }
        }

        void NextStage()
        {
            StartStage(GetStage() + 1);
            _isStageBegun = false;
        }

        // Once for every stage, and again after a restart of the server
        void BeginStage()
        {
            switch (GetStage())
            {
                case STAGE_FOLLOW:
                    BeginFollow();
                    break;
                case STAGE_KORKRON:
                    SetCheckpoint(InsideTheIronGate);
                    Say(NPC_GRIT, 7, 1s);
                    Later(2s, [this] { SendSquad(BehindTheIronGate); });
                    break;
                case STAGE_SEARCH:
                    SetCheckpoint(EndOfTheChamber);
                    SealGate();
                    Converse(AfterXorenth);
                    Later(3s, [this] { SendSquad(InTheChamber); });
                    ShowWorldState(WORLD_STATE_PLACES_LEFT, FindCount);
                    break;
                case STAGE_GATE:
                    SetCheckpoint(MiddleOfTheChamber);
                    Say(NPC_GRIT, 14, 2s);
                    SendSquad(AtTheSealedGate);
                    break;
                case STAGE_HOLDOUT:
                    SetCheckpoint(MiddleOfTheChamber);
                    BringTeleporter();
                    BringElaglo();
                    Converse(ElagloWatches);
                    _untilAttack = FirstAttackAfter;
                    break;
                case STAGE_ELAGLO:
                    SetCheckpoint(MiddleOfTheChamber);
                    BringTeleporter();
                    BringElaglo();
                    ElagloJumps();
                    break;
                default:
                    break;
            }
        }

        // ---------------------------------------------------------------------------------- the iron gate

        void BeginFollow()
        {
            Converse(Intro);
            Later(9s, [this] { SendGoblin(NPC_NEWT, AtTheIronGate[0].Where); });
            Later(14s, [this]
            {
                for (Place const& place : AtTheIronGate)
                    if (place.Entry != NPC_NEWT && place.Entry != NPC_GRIT)
                        SendGoblin(place.Entry, place.Where);
            });
            Later(20s, [this] { SendGoblin(NPC_GRIT, AtTheIronGate[1].Where); });
            Later(38500ms, [this] { SendGoblin(NPC_NEWT, NewtAtTheDetonator); });
            Later(43s, [this] { _isDetonatorReady = true; });
        }

        void UpdateFollow()
        {
            ShowWay({ Detonator }, "The Gob Squad");
            if (!_isDetonatorReady)
                return;

            if (!GetPlayerNear(Detonator, DetonatorRange) && ++_idle < DetonatorWaits)
                return;

            RemoveActor(NPC_DETONATOR, 1s);
            for (ObjectGuid const& guid : _bombs)
                Explode(guid);
            SetGate(_ironGate, GO_STATE_ACTIVE);
            NextStage();
        }

        // ---------------------------------------------------------------------------------- the Kor'kron

        void UpdateKorkron()
        {
            if (GetBossState(DATA_XORENTH) == DONE)
            {
                _fighters.clear();
                NextStage();
                return;
            }

            ShowWay({ Xorenth }, "The Kor'kron");
            if (!_isAmbush)
            {
                if (GetPlayerNear(Xorenth, AmbushRange))
                    BeginAmbush();
                return;
            }

            if (!KeepFighting(_fighters) && !_isXorenthIn)
                XorenthJoins();
        }

        void BeginAmbush()
        {
            _isAmbush = true;
            Converse(Ambush);
            Later(2500ms, [this]
            {
                for (ObjectGuid const& guid : _fighters)
                    if (Creature* guard = instance->GetCreature(guid))
                    {
                        guard->SetImmuneToAll(false);
                        guard->SetReactState(REACT_AGGRESSIVE);
                        Attack(guard);
                    }
            });
        }

        void XorenthJoins()
        {
            _isXorenthIn = true;
            Converse(XorenthComes);
            Later(3s, [this]
            {
                for (ObjectGuid const& guid : _peons)
                    if (Creature* peon = instance->GetCreature(guid))
                    {
                        peon->SetWalk(false);
                        peon->GetMotionMaster()->MovePoint(0, SealedGate);
                        peon->DespawnOrUnsummon(20s);
                    }
            });
            Later(9500ms, [this]
            {
                SetGate(_sealedGate, GO_STATE_ACTIVE);
                if (Creature* xorenth = GetActor(NPC_XORENTH))
                    xorenth->CastSpell(xorenth, SPELL_SEALED_GATE, true);
            });
            Later(11500ms, [this]
            {
                if (Creature* xorenth = GetActor(NPC_XORENTH))
                    xorenth->AI()->DoAction(ACTION_FIGHT);
            });
        }

        void SealGate()
        {
            SetGate(_sealedGate, GO_STATE_ACTIVE);
            for (ObjectGuid const& guid : _peons)
                if (Creature* peon = instance->GetCreature(guid))
                    peon->DespawnOrUnsummon();
        }

        void BringBackFromBehindTheGate()
        {
            instance->DoForAllPlayers([](Player* player)
            {
                if (player->GetPositionX() > BehindTheSealedGate && player->IsAlive() && !player->IsGameMaster())
                    player->NearTeleportTo(BeforeTheSealedGate.GetPositionX(), BeforeTheSealedGate.GetPositionY(),
                        BeforeTheSealedGate.GetPositionZ(), BeforeTheSealedGate.GetOrientation());
            });
        }

        // ---------------------------------------------------------------------------------- the search

        void UpdateSearch()
        {
            std::vector<Position> places;
            for (uint32 i = 0; i < FindCount; ++i)
            {
                if (_isFound[i])
                    continue;

                if (GetPlayerNear(Finds[i].Where, FindRange) || _idle >= FindWaits)
                {
                    _isFound[i] = true;
                    _idle = 0;
                    if (Finds[i].Announcement)
                        Announce(Finds[i].Announcement);
                    else
                        Say(Finds[i].Speaker, Finds[i].Text);
                    continue;
                }

                places.push_back(Finds[i].Where);
            }

            ++_idle;
            ShowWorldState(WORLD_STATE_PLACES_LEFT, places.size());
            if (!places.empty())
                ShowWay(places, "Search here");
            else if (_idle > 5)                 // somebody still talks about the last one
                NextStage();
        }

        // ---------------------------------------------------------------------------------- the sealed gate

        void UpdateGate()
        {
            switch (_gatePhase)
            {
                case GATE_GATHER:
                    ShowWay({ SealedGate }, "The sealed gate");
                    if (GetPlayerNear(SealedGate, GateRange) || ++_idle >= GateWaits)
                        AskForParts();
                    break;
                case GATE_PARTS:
                    KeepFighting(_fighters);
                    UpdateParts();
                    break;
                default:
                    break;
            }
        }

        void AskForParts()
        {
            _gatePhase = GATE_PARTS;
            _idle = 0;
            Converse(AtTheGate);
            ShowWorldState(WORLD_STATE_PARTS_LEFT, GetPartsLeft());
            Later(7500ms, [this] { instance->SummonCreature(NPC_MANTID_BOMB, Bomb); });
            Later(3s, [this]
            {
                Announce("Proto-Drake Whelps hatch from the nearby eggs!");
                for (Position const& where : Whelps)
                    if (TempSummon* whelp = instance->SummonCreature(NPC_WHELP, where))
                    {
                        _fighters.push_back(whelp->GetGUID());
                        Attack(whelp);
                    }
            });
        }

        uint32 GetPartsLeft() const
        {
            uint32 left = 0;
            for (uint32 i = 0; i < PartCount; ++i)
                if (!_parts[i].IsDelivered)
                    left += Parts[i].Count;

            return left;
        }

        void ShowPart(uint32 index, bool isThere)
        {
            if (Creature* part = GetActor(Parts[index].Entry))
                part->SetVisible(isThere);
        }

        void UpdateParts()
        {
            ++_idle;
            std::vector<Position> places;
            Milliseconds talk = 0ms;
            for (uint32 i = 0; i < PartCount; ++i)
            {
                PartState& state = _parts[i];
                if (state.IsDelivered)
                    continue;

                // Nobody cares: a goblin does it.
                if (_idle >= PartWaits)
                {
                    _idle = PartWaits - PartWaitsMore;
                    Deliver(i, SAY_TICKER_CAREFUL, talk);
                    continue;
                }

                if (state.Carrier)
                {
                    Player const* carrier = ObjectAccessor::GetPlayer(instance, state.Carrier);
                    if (!carrier || !carrier->IsAlive())
                    {
                        state.Carrier.Clear();
                        ShowPart(i, true);
                    }
                    else if (carrier->GetExactDist(&AtTheSealedGate[4].Where) < TickerRange)
                    {
                        _idle = 0;
                        Deliver(i, Parts[i].Text, talk);
                        talk += 2500ms;
                    }
                    continue;
                }

                if (Player const* player = GetPlayerNear(Parts[i].Where, PartRange))
                {
                    _idle = 0;
                    state.Carrier = player->GetGUID();
                    ShowPart(i, false);
                    Announce(Acore::StringFormat("{} carries {} to Ticker.", player->GetName(), Parts[i].Name));
                    continue;
                }

                places.push_back(Parts[i].Where);
            }

            uint32 const left = GetPartsLeft();
            ShowWorldState(WORLD_STATE_PARTS_LEFT, left);
            if (!left)
                BuildBomb();
            else if (places.empty())
                ShowWay({ SealedGate }, "Ticker");
            else
                ShowWay(places, "A part for Ticker");
        }

        void Deliver(uint32 index, uint8 text, Milliseconds delay)
        {
            _parts[index].IsDelivered = true;
            _parts[index].Carrier.Clear();
            ShowPart(index, false);
            Say(NPC_TICKER, text, delay);
        }

        void BuildBomb()
        {
            _gatePhase = GATE_BOMB;
            Converse(TheBomb);
            Later(TheBombExplodes, [this] { BombExplodes(); });
        }

        // The gate stays shut. The goblins do not stay where they are.
        void BombExplodes()
        {
            if (Creature* bomb = GetActor(NPC_MANTID_BOMB))
                Explode(bomb->GetGUID());

            _ways.clear();
            for (Place const& place : AroundTheTeleporter)
                if (Creature* goblin = GetActor(place.Entry))
                {
                    goblin->SetHomePosition(place.Where);
                    goblin->GetMotionMaster()->MoveJump(place.Where, 25.0f, 12.0f);
                }

            instance->DoForAllPlayers([](Player* player)
            {
                if (player->IsAlive() && !DCPandaria::IsBot(player) && player->GetExactDist(&Bomb) < GateRange)
                    player->KnockbackFrom(Bomb.GetPositionX(), Bomb.GetPositionY(), 15.0f, 7.0f);
            });

            Converse(AfterTheBomb);
            Later(2500ms, [this] { SetSquadStandState(UNIT_STAND_STATE_SLEEP); });
            Later(SquadGetsUp, [this] { SetSquadStandState(UNIT_STAND_STATE_STAND); });
            Later(ElagloComes, [this] { NextStage(); });
        }

        void SetSquadStandState(uint8 state)
        {
            for (Place const& place : AroundTheTeleporter)
                if (Creature* goblin = GetActor(place.Entry))
                    goblin->SetStandState(state);
        }

        // ---------------------------------------------------------------------------------- the attacks

        void BringTeleporter()
        {
            if (_isTeleporterThere)
                return;

            _isTeleporterThere = true;
            float const half = Teleporter.GetOrientation() / 2.0f;
            instance->SummonGameObject(GO_EMERGENCY_TELEPORTER, Teleporter, 0.0f, 0.0f, std::sin(half), std::cos(half),
                WEEK);
        }

        void BringElaglo()
        {
            if (!GetActor(NPC_ELAGLO))
                instance->SummonCreature(NPC_ELAGLO, ElagloOnTheGallery);
        }

        void UpdateHoldout()
        {
            if (_untilAttack)
            {
                if (!--_untilAttack)
                    BeginAttack();
                return;
            }

            if (KeepFighting(_fighters))
                return;

            _fighters.clear();
            if (_attack < AttackCount)
                _untilAttack = NextAttackAfter;
            else
                NextStage();
        }

        void BeginAttack()
        {
            for (Attacker const& attacker : Attacks[_attack])
            {
                TempSummon* summon = instance->SummonCreature(attacker.Entry, attacker.From);
                if (!summon)
                    continue;

                summon->SetReactState(REACT_PASSIVE);
                summon->SetHomePosition(attacker.To);
                _fighters.push_back(summon->GetGUID());
                Later(500ms, [this, guid = summon->GetGUID(), &attacker]
                {
                    if (Creature* creature = instance->GetCreature(guid))
                        creature->GetMotionMaster()->MoveJump(attacker.To, 20.0f, 20.0f);
                });
                Later(500ms + JumpLasts, [this, guid = summon->GetGUID(), &attacker]
                {
                    Creature* creature = instance->GetCreature(guid);
                    if (!creature || !creature->IsAlive())
                        return;

                    Land(creature, attacker.To);
                    creature->SetReactState(REACT_AGGRESSIVE);
                    Attack(creature);
                });
            }

            ShowWorldState(WORLD_STATE_ATTACK, ++_attack);
        }

        // Whoever was held up in the air or on the gallery
        void Land(Creature* creature, Position const& where)
        {
            if (creature->GetExactDist(&where) > 4.0f)
                creature->NearTeleportTo(where.GetPositionX(), where.GetPositionY(), where.GetPositionZ(),
                    where.GetOrientation());
        }

        // ---------------------------------------------------------------------------------- Elaglo

        void ElagloJumps()
        {
            ShowWorldState(WORLD_STATE_ATTACK, 0);
            Say(NPC_ELAGLO, 6, 1s);
            Later(4s, [this]
            {
                if (Creature* elaglo = GetActor(NPC_ELAGLO))
                {
                    elaglo->SetHomePosition(ElagloInTheChamber);
                    elaglo->GetMotionMaster()->MoveJump(ElagloInTheChamber, 20.0f, 15.0f);
                }
            });
            Later(4s + JumpLasts, [this]
            {
                if (Creature* elaglo = GetActor(NPC_ELAGLO))
                {
                    Land(elaglo, ElagloInTheChamber);
                    elaglo->AI()->DoAction(ACTION_FIGHT);
                }
            });
        }

        // Grit pays the quest and leads out.
        void Celebrate()
        {
            FinishScenario();
            SetSquadStandState(UNIT_STAND_STATE_STAND);
            Converse(Outro);
            ShowWay({ AroundTheTeleporter[3].Where }, "Grit");
        }

        std::map<uint32, ObjectGuid> _actors;   // everybody of whom there is only one
        std::map<uint32, Position> _ways;       // goblins on their way
        std::vector<ObjectGuid> _bombs;
        std::vector<ObjectGuid> _peons;
        std::vector<ObjectGuid> _fighters;      // whom the players have to beat now
        ObjectGuid _ironGate;
        ObjectGuid _sealedGate;

        PartState _parts[PartCount];
        bool _isFound[FindCount] = { };

        uint32 _stepTimer = StepInterval;
        uint32 _idle = 0;                       // seconds in which nobody did what the stage needs
        uint32 _gatePhase = GATE_GATHER;
        uint32 _untilAttack = 0;                // seconds
        uint32 _attack = 0;
        bool _isPrepared = false;
        bool _isStageBegun = false;
        bool _isDetonatorReady = false;
        bool _isAmbush = false;
        bool _isXorenthIn = false;
        bool _isTeleporterThere = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_secrets_of_ragefire_InstanceMapScript(map);
    }
};

void AddSC_instance_secrets_of_ragefire()
{
    new instance_secrets_of_ragefire();

    // Grit below the Tavern in the Mists
    DCPandaria::AddScenarioGuide({ NPC_GRIT, MapSecretsOfRagefire, 230,
        "Take us to Ragefire. (Scenario \"The Secrets of Ragefire\", 1 to 3 players)",
        { 1395.8f, 805.0f, 39.4f, 2.03f }, WorldLocation(870, 806.0f, -196.0f, 405.9f, 0.93f), TEAM_NEUTRAL });
}
