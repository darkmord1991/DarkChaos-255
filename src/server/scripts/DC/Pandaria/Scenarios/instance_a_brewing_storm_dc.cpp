/*
 * A Brewing Storm (map 1005) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/BrewingStorm/instance_brewing_storm.cpp and brewing_storm.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_a_brewing_storm    map 1005
 *
 * Three stages:
 *   Make Boomer's Brew          lightning strikes the rods round the hilltop. It lights the kegs beside the rod, and
 *                               every lit keg brings the brew on. Sauroks come up the hill meanwhile.
 *   The road to Thunderpaw      Blanche walks to the refuge. Sauroks lie in wait on the way; she goes on when they are
 *                               dead.
 *   Save Thunderpaw Refuge      three groups of sauroks, then Borokhula the Destroyer.
 *
 * DC deltas vs LoA:
 *   * No step needs a click: each stage starts by gossip or when its countdown is over, a burning keg goes out by
 *     itself (whoever puts it out helps the brew), and Blanche throws the Boomer Brew (MoP: a button of the players).
 *   * The strike hurts whoever stands beside the rod. The beam into the sky shows it three seconds ahead.
 *   * The sauroks come from fixed places and jump onto the way (LoA: from the nearest mark, some of them far below it,
 *     where they stay and Blanche waits for ever).
 *   * The brew is counted here (LoA: an alternate power bar of the players), Blanche cannot die.
 *   * When everybody is dead, the sauroks are gone, and the stage goes on where it was.
 */

#include "Creature.h"
#include "EventMap.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "Weather.h"
#include "../pandaria_script_helpers.h"
#include "a_brewing_storm_dc.h"
#include "pandaria_scenario.h"
#include <algorithm>
#include <array>
#include <iterator>
#include <vector>

using namespace ABrewingStorm;

namespace
{
enum Texts
{
    // Blanche
    SAY_INTRO                   = 0,
    SAY_KEGS                    = 1,
    SAY_LIGHTNING               = 2,
    SAY_SAUROKS                 = 3,
    SAY_STORM_GROWS             = 4,
    SAY_ELIXIR                  = 5,
    SAY_STAY_ON_YOUR_TOES       = 6,
    SAY_BREW_DONE               = 7,
    SAY_PREPARE_KEG             = 8,
    SAY_LETS_ROLL               = 9,
    SAY_HIGH_GROUND             = 10,
    SAY_SCALING_THE_CLIFF       = 12,
    SAY_WATCH_YOUR_FOOTING      = 13,
    SAY_BEHIND_US               = 14,
    SAY_BREATHER                = 15,
    SAY_NO_TIME                 = 16,
    SAY_AT_THE_REFUGE           = 17,
    SAY_BE_HEROES               = 18,
    SAY_BOROKHULA               = 20,
    SAY_BOROKHULA_LOW           = 21,
    SAY_VICTORY                 = 22,
    SAY_NOTHING                 = 255
};

enum Spells
{
    SPELL_LIGHTNING_CHANNEL     = 111828,
    SPELL_LIGHTNING_IMPACT      = 111544,
    SPELL_ELIXIR                = 114663,
    SPELL_BREWMASTER_KEG        = 136288
};

enum WorldStates
{
    WORLD_STATE_STAGE_BREW      = 9620,
    WORLD_STATE_STAGE_ROAD      = 9621,
    WORLD_STATE_STAGE_REFUGE    = 9622,
    WORLD_STATE_FINISHED        = 9623,
    WORLD_STATE_STORM_IN        = 9624,         // seconds
    WORLD_STATE_BREW            = 9625,         // of 100
    WORLD_STATE_SETS_OUT_IN     = 9626,         // seconds
    WORLD_STATE_ATTACK_IN       = 9627,         // seconds
    WORLD_STATE_SAUROKS         = 9628          // how many are alive
};

enum Events
{
    EVENT_SAY_KEGS              = 1,
    EVENT_LIGHTNING,
    EVENT_STRIKE,
    EVENT_SAUROKS,
    EVENT_ELIXIR,
    EVENT_BREW_STRIKE,
    EVENT_REFUGE_GROUP
};

enum class Step : uint8
{
    Idle,                                       // the countdown of the stage runs or comes next
    Storm,
    Walk,
    Refuge,
    Boss
};

struct Jump
{
    Position From;
    Position To;
};

struct Ambush
{
    uint32 Point;                               // of Blanche's way
    uint8 Say;
    uint8 SayAfterwards;
    std::array<uint32, 3> Entries;
    std::array<Jump, 3> Jumps;
};

ObjectData const creatureData[] =
{
    { NPC_BLANCHE, DATA_BLANCHE },
    { 0,           0            }
};

Position const Hilltop = { 2249.3f, -1131.8f, 486.5f, 4.656f };    // out of reach of every rod

// Blanche's way from the hilltop to the refuge
Position const BlancheWay[] =
{
    { 2247.05f, -1124.02f, 485.24f, 2.24f },
    { 2233.69f, -1111.92f, 477.90f, 2.97f },
    { 2224.81f, -1116.85f, 476.07f, 3.92f },
    { 2220.96f, -1121.52f, 471.68f, 4.19f },
    { 2218.30f, -1127.26f, 471.34f, 4.27f },
    { 2215.21f, -1138.47f, 462.39f, 4.55f },
    { 2214.71f, -1144.21f, 461.83f, 4.57f },    // 6: sauroks
    { 2214.52f, -1155.72f, 453.06f, 4.68f },
    { 2214.67f, -1161.76f, 452.09f, 4.70f },
    { 2214.92f, -1173.37f, 443.02f, 4.71f },
    { 2220.30f, -1179.90f, 442.49f, 5.44f },
    { 2228.66f, -1188.30f, 433.55f, 5.46f },
    { 2236.92f, -1194.25f, 432.86f, 5.66f },
    { 2246.77f, -1200.86f, 423.91f, 5.64f },
    { 2252.95f, -1206.57f, 421.38f, 5.66f },    // 14: sauroks
    { 2278.30f, -1176.83f, 422.26f, 0.95f },    // 15: sauroks
    { 2288.00f, -1148.67f, 434.14f, 1.23f },    // 16: sauroks
    { 2288.74f, -1124.68f, 445.17f, 1.52f },
    { 2285.31f, -1107.08f, 446.39f, 1.91f },    // 18: sauroks
    { 2272.71f, -1094.15f, 432.50f, 2.31f },
    { 2266.89f, -1088.70f, 432.13f, 2.36f },
    { 2259.51f, -1081.15f, 424.30f, 2.31f },
    { 2238.84f, -1079.53f, 424.49f, 3.10f },    // 22: sauroks
    { 2230.83f, -1079.35f, 428.94f, 3.08f },
    { 2226.93f, -1079.22f, 428.98f, 3.14f },
    { 2218.87f, -1079.19f, 424.56f, 3.09f },
    { 2190.66f, -1076.98f, 430.27f, 3.05f },
    { 2169.34f, -1072.05f, 430.87f, 2.84f },
    { 2164.84f, -1062.99f, 431.73f, 1.57f },
    { 2164.62f, -1051.40f, 440.93f, 1.57f },
    { 2164.55f, -1044.36f, 441.19f, 1.55f },
    { 2164.60f, -1039.15f, 445.29f, 1.41f },
    { 2167.85f, -1025.10f, 446.52f, 0.98f },
    { 2171.70f, -1021.15f, 450.88f, 0.75f },
    { 2179.65f, -1016.12f, 450.77f, 0.16f }
};
uint32 const LastPoint = uint32(std::size(BlancheWay)) - 1;

// Up the slopes to the hilltop
Jump const HillJumps[] =
{
    { { 2227.22f, -1136.80f, 481.47f }, { 2237.0f, -1137.0f, 486.6f } },
    { { 2275.81f, -1131.57f, 479.75f }, { 2266.0f, -1132.0f, 487.0f } },
    { { 2264.70f, -1162.13f, 479.94f }, { 2258.0f, -1151.0f, 486.6f } },
    { { 2242.02f, -1113.07f, 481.79f }, { 2243.0f, -1122.0f, 485.2f } }
};

// Onto the road, from the cliffs beside it
Ambush const Ambushes[] =
{
    { 6, SAY_HIGH_GROUND, SAY_NOTHING, {{ NPC_RAIDER, NPC_RAIDER, NPC_SKIRMISHER }},
        {{ { { 2206.72f, -1169.80f, 442.40f }, { 2214.67f, -1161.76f, 452.3f } },
           { { 2211.53f, -1173.80f, 442.60f }, { 2214.52f, -1155.72f, 453.3f } },
           { { 2206.72f, -1169.80f, 442.40f }, { 2214.67f, -1159.00f, 452.6f } } }} },
    { 14, SAY_SCALING_THE_CLIFF, SAY_NOTHING, {{ NPC_RAIDER, NPC_SKIRMISHER, NPC_SKIRMISHER }},
        {{ { { 2271.12f, -1198.07f, 414.90f }, { 2260.5f, -1201.5f, 421.4f } },
           { { 2268.00f, -1205.00f, 414.90f }, { 2262.0f, -1194.0f, 421.2f } },
           { { 2262.00f, -1212.00f, 414.90f }, { 2256.0f, -1200.0f, 421.6f } } }} },
    { 15, SAY_WATCH_YOUR_FOOTING, SAY_NOTHING, {{ NPC_DECIMATOR, NPC_RAIDER, 0 }},
        {{ { { 2292.72f, -1170.01f, 421.90f }, { 2283.0f, -1166.0f, 427.3f } },
           { { 2280.00f, -1192.00f, 414.90f }, { 2270.0f, -1185.0f, 421.6f } },
           { } }} },
    { 16, SAY_BEHIND_US, SAY_NOTHING, {{ NPC_RAIDER, NPC_RAIDER, NPC_SKIRMISHER }},
        {{ { { 2298.00f, -1158.00f, 424.00f }, { 2287.0f, -1158.0f, 430.8f } },
           { { 2298.00f, -1155.00f, 424.00f }, { 2283.0f, -1158.0f, 430.6f } },
           { { 2296.84f, -1127.65f, 439.50f }, { 2291.0f, -1135.0f, 441.8f } } }} },
    { 18, SAY_BREATHER, SAY_NO_TIME, {{ NPC_DECIMATOR, NPC_SKIRMISHER, 0 }},
        {{ { { 2270.70f, -1092.20f, 432.40f }, { 2279.0f, -1100.0f, 439.4f } },
           { { 2272.70f, -1094.20f, 432.50f }, { 2284.0f, -1101.0f, 442.5f } },
           { } }} },
    { 22, SAY_NOTHING, SAY_NOTHING, {{ NPC_RAIDER, NPC_SKIRMISHER, NPC_SKIRMISHER }},
        {{ { { 2219.51f, -1066.73f, 426.80f }, { 2228.0f, -1079.0f, 429.5f } },
           { { 2253.56f, -1060.33f, 421.70f }, { 2246.0f, -1080.0f, 424.7f } },
           { { 2239.64f, -1068.15f, 419.50f }, { 2246.0f, -1077.0f, 424.7f } } }} }
};

// From the roofs and rocks round the refuge, four sauroks a group
Jump const RefugeJumps[][4] =
{
    { { { 2204.79f, -1059.15f, 458.00f }, { 2206.0f, -1044.0f, 451.0f } },
      { { 2208.95f, -1058.70f, 458.50f }, { 2211.0f, -1047.0f, 451.0f } },
      { { 2179.52f, -1040.41f, 457.00f }, { 2189.0f, -1037.0f, 451.0f } },
      { { 2178.44f, -1040.78f, 456.00f }, { 2189.0f, -1041.0f, 451.0f } } },
    { { { 2183.82f, -973.84f, 457.40f }, { 2192.0f, -982.0f, 451.0f } },
      { { 2183.40f, -975.14f, 457.70f }, { 2192.0f, -986.0f, 451.0f } },
      { { 2203.19f, -956.72f, 457.20f }, { 2206.0f, -970.0f, 451.0f } },
      { { 2201.58f, -957.51f, 456.50f }, { 2202.0f, -970.0f, 451.0f } } },
    { { { 2243.26f, -977.10f, 466.30f }, { 2222.0f, -985.0f, 451.0f } },
      { { 2243.77f, -976.52f, 466.60f }, { 2222.0f, -989.0f, 451.0f } },
      { { 2204.79f, -1059.15f, 458.00f }, { 2206.0f, -1044.0f, 451.0f } },
      { { 2183.82f, -973.84f, 457.40f }, { 2192.0f, -982.0f, 451.0f } } }
};
uint32 const RefugeGroupCount = uint32(std::size(RefugeJumps));
uint32 const RefugeGroupEntries[4] = { NPC_RAIDER, NPC_RAIDER, NPC_SKIRMISHER, NPC_SKIRMISHER };

Position const GuardianPos[] =
{
    { 2212.478f, -1032.934f, 450.854f, 5.21177f  },
    { 2204.878f, -1036.394f, 450.854f, 4.699734f },
    { 2196.233f, -1029.097f, 450.854f, 4.043215f },
    { 2216.510f, -985.750f,  450.854f, 0.543074f },
    { 2190.200f, -979.000f,  450.854f, 5.612819f },
    { 2209.250f, -1004.730f, 450.854f, 3.621843f }
};

Jump const BorokhulaJump = { { 2232.47f, -1017.27f, 483.22f }, { 2207.5f, -1016.4f, 452.0f } };

uint32 const BrewDone = 100;
uint32 const BrewPerKeg = 5;
uint32 const BrewPerFireOut = 3;
uint32 const MaxSauroksOnHill = 5;
float const RodRange = 8.0f;                    // of the spell as well
float const BlancheWaits = 40.0f;
uint32 const LongestWalk = 20 * IN_MILLISECONDS;        // from one point to the next
uint32 const StepInterval = 1 * IN_MILLISECONDS;

Seconds const FirstWait = 60s;
Seconds const NextWait = 20s;
}

class instance_a_brewing_storm : public InstanceMapScript
{
public:
    instance_a_brewing_storm() : InstanceMapScript(BSTScriptName, MapABrewingStorm) { }

    struct instance_a_brewing_storm_InstanceMapScript : public DCPandaria::ScenarioInstance
    {
        instance_a_brewing_storm_InstanceMapScript(Map* map) : ScenarioInstance(map,
            {
                { WORLD_STATE_STAGE_BREW,
                    "Make Boomer's Brew: keep the sauroks off and stay away from the lightning rods!" },
                { WORLD_STATE_STAGE_ROAD,   "The road to Thunderpaw: go with Blanche!"               },
                { WORLD_STATE_STAGE_REFUGE, "Save Thunderpaw Refuge from the sauroks!"               },
                { WORLD_STATE_FINISHED,     "Thunderpaw Refuge is saved!"                            }
            }, NPC_QUEST_CREDIT, Hilltop)
        {
            SetHeaders(DataHeader);
            SetBossNumber(ENCOUNTER_COUNT);
            LoadObjectData(creatureData, nullptr);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            ScenarioInstance::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_BLANCHE:
                    // The road was done before a restart: she is in the refuge.
                    if (GetStage() >= STAGE_REFUGE)
                    {
                        SetCheckpoint(BlancheWay[LastPoint]);
                        scheduler.Schedule(2s, [this](TaskContext const& /*context*/) { MoveBlancheTo(LastPoint); });
                    }
                    break;
                case NPC_LIGHTNING_ROD:
                    _rods.push_back(creature->GetGUID());
                    break;
                case NPC_SKY_BUNNY:
                    _skyBunnies.push_back(creature->GetGUID());
                    break;
                case NPC_BREWKEG:
                    _kegs.push_back(creature->GetGUID());
                    break;
                default:
                    break;
            }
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
                case DATA_BLANCHE_ARRIVED:
                    BlancheArrived(data);
                    break;
                case DATA_KEG_PUT_OUT:
                    if (_step == Step::Storm)
                        AddBrew(BrewPerFireOut);
                    break;
                case DATA_BOROKHULA_LANDED:
                    BlancheSays(SAY_BOROKHULA);
                    break;
                case DATA_BOROKHULA_LOW:
                    BlancheSays(SAY_BOROKHULA_LOW);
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

            if (type == DATA_BOROKHULA && state == DONE && !IsFinished())
            {
                _events.Reset();
                _step = Step::Idle;
                FinishScenario();
                BlancheSays(SAY_VICTORY);
                instance->SetZoneWeather(ZoneABrewingStorm, WEATHER_STATE_FINE, 0.0f);
            }

            return true;
        }

        void Update(uint32 diff) override
        {
            ScenarioInstance::Update(diff);
            if (IsFinished())
                return;

            _events.Update(diff);
            while (uint32 const eventId = _events.ExecuteEvent())
                ExecuteEvent(eventId);

            _walkTime += diff;
            if (_stepTimer > diff)
            {
                _stepTimer -= diff;
                return;
            }

            _stepTimer = StepInterval;
            UpdateStep();
        }

    protected:
        // Whoever dies early waits for the end of the fight, or until everybody is dead.
        bool CanRevive() const override
        {
            return ScenarioInstance::CanRevive() && !_sauroksAlive;
        }

    private:
        void BlancheSays(uint8 text)
        {
            if (text != SAY_NOTHING)
                DCPandaria::SayIfText(GetCreature(DATA_BLANCHE), text);
        }

        void UpdateStep()
        {
            CountSauroks();
            if (!GetAnyPlayer())
            {
                GiveUp();
                return;
            }

            switch (_step)
            {
                case Step::Idle:
                    if (!_sauroksAlive && !IsCountdownRunning())
                        CallStage();
                    break;
                case Step::Walk:
                    UpdateWalk();
                    break;
                case Step::Refuge:
                    if (!_sauroksAlive && !_events.HasTimeUntilEvent(EVENT_REFUGE_GROUP))
                        _events.ScheduleEvent(EVENT_REFUGE_GROUP, 4s);
                    break;
                case Step::Boss:
                {
                    // He has won against the guardians or lost his way.
                    Creature const* borokhula = instance->GetCreature(_borokhula);
                    if (!borokhula || !borokhula->IsAlive())
                        _step = Step::Idle;
                    break;
                }
                case Step::Storm:
                    break;
            }
        }

        // Everybody is dead or gone: the stage waits for a new try.
        void GiveUp()
        {
            if (_step == Step::Idle)
                return;

            _events.Reset();
            for (ObjectGuid const& guid : _sauroks)
                if (Creature* saurok = instance->GetCreature(guid))
                    saurok->DespawnOrUnsummon();

            if (_step == Step::Walk && _sauroksAlive)
                _ambushDone = false;
            else if (_step == Step::Refuge && _sauroksAlive && _refugeGroups)
                --_refugeGroups;

            // He leaves by himself after that, and his fight is over for the instance.
            if (Creature* borokhula = instance->GetCreature(_borokhula))
                if (borokhula->IsAlive())
                    borokhula->AI()->EnterEvadeMode(CreatureAI::EVADE_REASON_NO_HOSTILES);

            CountSauroks();
            if (_step == Step::Walk)
                _events.ScheduleEvent(EVENT_ELIXIR, 45s);
            else
                _step = Step::Idle;
        }

        void CallStage()
        {
            switch (GetStage())
            {
                case STAGE_BREW:
                    StartCountdown(WORLD_STATE_STORM_IN, _firstCall ? FirstWait : NextWait, [this] { StartStorm(); });
                    break;
                case STAGE_ROAD:
                    StartCountdown(WORLD_STATE_SETS_OUT_IN, NextWait, [this] { SetOut(); });
                    break;
                case STAGE_REFUGE:
                    StartCountdown(WORLD_STATE_ATTACK_IN, NextWait, [this] { StartRefuge(); });
                    break;
                default:
                    break;
            }

            _firstCall = false;
        }

        // ---------------------------------------------------------------------------------- stage 1

        void StartStorm()
        {
            _step = Step::Storm;
            instance->SetZoneWeather(ZoneABrewingStorm, WEATHER_STATE_HEAVY_RAIN, 0.9f);
            BlancheSays(SAY_INTRO);
            _events.ScheduleEvent(EVENT_SAY_KEGS, 4500ms);
            _events.ScheduleEvent(EVENT_LIGHTNING, 9s);
            _events.ScheduleEvent(EVENT_SAUROKS, 14s);
            _events.ScheduleEvent(EVENT_ELIXIR, 40s);
        }

        // The rod gathers the lightning: three seconds to get away
        void GatherLightning()
        {
            std::vector<ObjectGuid> rods = _rods;
            std::erase(rods, _rod);
            if (rods.empty())
                return;

            _rod = rods[urand(0, uint32(rods.size()) - 1)];
            Creature* rod = instance->GetCreature(_rod);
            if (!rod)
                return;

            Creature* above = nullptr;
            for (ObjectGuid const& guid : _skyBunnies)
                if (Creature* bunny = instance->GetCreature(guid))
                    if (!above || rod->GetExactDist2dSq(bunny) < rod->GetExactDist2dSq(above))
                        above = bunny;

            if (above)
                rod->CastSpell(above, SPELL_LIGHTNING_CHANNEL, true);

            _events.ScheduleEvent(EVENT_STRIKE, 3s);
        }

        void Strike()
        {
            Creature* rod = instance->GetCreature(_rod);
            if (!rod)
                return;

            bool isPlayerHit = false;
            for (auto const& ref : instance->GetPlayers())
                if (Player const* player = ref.GetSource())
                    isPlayerHit = isPlayerHit || (player->IsAlive() && rod->GetExactDist(player) < RodRange);

            rod->CastSpell(rod, SPELL_LIGHTNING_IMPACT, true);
            if (isPlayerHit && roll_chance_i(35))
                BlancheSays(SAY_STAY_ON_YOUR_TOES);

            for (ObjectGuid const& guid : _kegs)
                if (Creature* keg = instance->GetCreature(guid))
                    if (rod->GetExactDist2d(keg) < RodRange && !keg->HasAura(SPELL_ON_FIRE))
                    {
                        keg->CastSpell(keg, SPELL_ON_FIRE, true);
                        AddBrew(BrewPerKeg);
                    }
        }

        void AddBrew(uint32 amount)
        {
            if (_step != Step::Storm)
                return;

            uint32 const before = _brew;
            _brew = std::min(_brew + amount, BrewDone);
            ShowWorldState(WORLD_STATE_BREW, _brew);
            if (before <= BrewDone / 2 && _brew > BrewDone / 2)
                BlancheSays(SAY_STORM_GROWS);

            if (_brew < BrewDone)
                return;

            _events.Reset();
            _step = Step::Idle;
            ShowWorldState(WORLD_STATE_BREW, 0);
            instance->SetZoneWeather(ZoneABrewingStorm, WEATHER_STATE_LIGHT_RAIN, 0.4f);
            StartStage(STAGE_ROAD);
            BlancheSays(SAY_BREW_DONE);
            scheduler.Schedule(5s, [this](TaskContext const& /*context*/) { BlancheSays(SAY_PREPARE_KEG); });
        }

        // ---------------------------------------------------------------------------------- stage 2

        void SetOut()
        {
            _step = Step::Walk;
            BlancheSays(SAY_LETS_ROLL);
            _events.ScheduleEvent(EVENT_ELIXIR, 45s);
            if (Creature* blanche = GetCreature(DATA_BLANCHE))
                blanche->CastSpell(blanche, SPELL_BREWMASTER_KEG, true);

            MoveBlancheOn(0);
        }

        void MoveBlancheOn(uint32 point)
        {
            Creature* blanche = GetCreature(DATA_BLANCHE);
            if (!blanche)
                return;

            _isWalking = true;
            _walkTime = 0;
            _nextPoint = point;
            blanche->GetMotionMaster()->MovePoint(point, BlancheWay[point]);
        }

        void MoveBlancheTo(uint32 point)
        {
            Creature* blanche = GetCreature(DATA_BLANCHE);
            if (!blanche)
                return;

            Position const& where = BlancheWay[point];
            blanche->SetHomePosition(where);
            blanche->NearTeleportTo(where.GetPositionX(), where.GetPositionY(), where.GetPositionZ(),
                where.GetOrientation());
        }

        void BlancheArrived(uint32 point)
        {
            if (_step != Step::Walk || !_isWalking || point != _nextPoint)
                return;

            _isWalking = false;
            _ambushDone = false;
            SetCheckpoint(BlancheWay[point]);

            // On from the next update, not out of her own movement
            if (!FindAmbush(point) && point < LastPoint)
                _stepTimer = 0;
        }

        static Ambush const* FindAmbush(uint32 point)
        {
            auto const itr = std::find_if(std::begin(Ambushes), std::end(Ambushes),
                [point](Ambush const& ambush) { return ambush.Point == point; });
            return itr != std::end(Ambushes) ? itr : nullptr;
        }

        bool IsSomebodyNearBlanche()
        {
            Creature const* blanche = GetCreature(DATA_BLANCHE);
            if (!blanche)
                return false;

            for (auto const& ref : instance->GetPlayers())
                if (Player const* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster() && player->IsWithinDist(blanche, BlancheWaits))
                        return true;

            return false;
        }

        void UpdateWalk()
        {
            if (_isWalking)
            {
                // She hangs somewhere.
                if (_walkTime > LongestWalk)
                {
                    MoveBlancheTo(_nextPoint);
                    BlancheArrived(_nextPoint);
                }
                return;
            }

            if (_sauroksAlive || !IsSomebodyNearBlanche())
                return;

            if (Ambush const* ambush = FindAmbush(_nextPoint))
            {
                if (!_ambushDone)
                {
                    _ambushDone = true;
                    BlancheSays(ambush->Say);
                    for (uint32 i = 0; i < ambush->Entries.size(); ++i)
                        if (ambush->Entries[i])
                            SummonJumping(ambush->Entries[i], ambush->Jumps[i]);
                    return;
                }

                BlancheSays(ambush->SayAfterwards);
            }

            if (_nextPoint < LastPoint)
            {
                MoveBlancheOn(_nextPoint + 1);
                return;
            }

            _events.Reset();
            _step = Step::Idle;
            StartStage(STAGE_REFUGE);
            BlancheSays(SAY_AT_THE_REFUGE);
        }

        // ---------------------------------------------------------------------------------- stage 3

        void StartRefuge()
        {
            _step = Step::Refuge;
            BlancheSays(SAY_BE_HEROES);
            _events.ScheduleEvent(EVENT_REFUGE_GROUP, 2s);
            _events.ScheduleEvent(EVENT_BREW_STRIKE, 12s);
            _events.ScheduleEvent(EVENT_ELIXIR, 25s);

            _guardians.resize(std::size(GuardianPos));
            for (uint32 i = 0; i < _guardians.size(); ++i)
            {
                Creature const* guardian = instance->GetCreature(_guardians[i]);
                if (guardian && guardian->IsAlive())
                    continue;

                if (TempSummon* summon = instance->SummonCreature(NPC_GUARDIAN, GuardianPos[i]))
                    _guardians[i] = summon->GetGUID();
            }
        }

        void CallRefugeGroup()
        {
            if (_refugeGroups < RefugeGroupCount)
            {
                for (uint32 i = 0; i < std::size(RefugeGroupEntries); ++i)
                    SummonJumping(RefugeGroupEntries[i], RefugeJumps[_refugeGroups][i]);

                ++_refugeGroups;
                return;
            }

            _step = Step::Boss;
            if (Creature* borokhula = SummonJumping(NPC_BOROKHULA, BorokhulaJump))
                _borokhula = borokhula->GetGUID();
        }

        void ThrowBrew()
        {
            std::vector<Creature*> targets;
            for (ObjectGuid const& guid : _sauroks)
                if (Creature* saurok = instance->GetCreature(guid))
                    if (saurok->IsAlive() && saurok->IsInCombat() && saurok->GetEntry() != NPC_DECIMATOR
                        && !saurok->HasAura(SPELL_BOOMER_BREW_STRIKE))
                        targets.push_back(saurok);

            Creature* blanche = GetCreature(DATA_BLANCHE);
            if (blanche && !targets.empty())
                blanche->CastSpell(targets[urand(0, uint32(targets.size()) - 1)], SPELL_BOOMER_BREW_STRIKE, true);
        }

        // ---------------------------------------------------------------------------------- all stages

        Creature* SummonJumping(uint32 entry, Jump const& jump)
        {
            Position from = jump.From;
            from.SetOrientation(from.GetAbsoluteAngle(jump.To));
            TempSummon* summon = instance->SummonCreature(entry, from);
            if (!summon)
                return nullptr;

            if (entry != NPC_BOROKHULA)
            {
                _sauroks.push_back(summon->GetGUID());
                ++_sauroksAlive;
                ShowWorldState(WORLD_STATE_SAUROKS, _sauroksAlive);
            }

            summon->AI()->DoAction(ACTION_JUMPED_IN);
            summon->GetMotionMaster()->MoveJump(jump.To, 15.0f, 15.0f, POINT_LANDED);
            return summon;
        }

        void CountSauroks()
        {
            std::erase_if(_sauroks, [this](ObjectGuid const& guid)
            {
                Creature const* saurok = instance->GetCreature(guid);
                return !saurok || !saurok->IsAlive();
            });

            _sauroksAlive = uint32(_sauroks.size());
            ShowWorldState(WORLD_STATE_SAUROKS, _sauroksAlive);
        }

        // Nobody has to run to it: it lands at the feet of whoever needs it most.
        void DropElixir()
        {
            Player* weakest = nullptr;
            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster()
                        && (!weakest || player->GetHealthPct() < weakest->GetHealthPct()))
                        weakest = player;

            Creature* blanche = GetCreature(DATA_BLANCHE);
            if (!blanche || !weakest)
                return;

            blanche->CastSpell(weakest->GetPositionX(), weakest->GetPositionY(), weakest->GetPositionZ(), SPELL_ELIXIR,
                true);
            BlancheSays(SAY_ELIXIR);
        }

        void ExecuteEvent(uint32 eventId)
        {
            switch (eventId)
            {
                case EVENT_SAY_KEGS:
                    BlancheSays(SAY_KEGS);
                    break;
                case EVENT_LIGHTNING:
                    if (!_lightningSaid)
                        BlancheSays(SAY_LIGHTNING);

                    _lightningSaid = true;
                    GatherLightning();
                    _events.ScheduleEvent(EVENT_LIGHTNING, 6s);
                    break;
                case EVENT_STRIKE:
                    Strike();
                    break;
                case EVENT_SAUROKS:
                {
                    if (!_sauroksSaid)
                        BlancheSays(SAY_SAUROKS);

                    _sauroksSaid = true;
                    _events.ScheduleEvent(EVENT_SAUROKS, 35s);
                    if (_sauroksAlive >= MaxSauroksOnHill)
                        break;

                    uint32 const first = urand(0, std::size(HillJumps) - 1);
                    SummonJumping(NPC_RAIDER, HillJumps[first]);
                    SummonJumping(NPC_RAIDER, HillJumps[(first + 1) % std::size(HillJumps)]);
                    SummonJumping(NPC_SKIRMISHER, HillJumps[(first + 2) % std::size(HillJumps)]);
                    break;
                }
                case EVENT_ELIXIR:
                    // On the road only where there is a fight
                    if (_step != Step::Walk || _sauroksAlive)
                        DropElixir();
                    _events.ScheduleEvent(EVENT_ELIXIR, 40s);
                    break;
                case EVENT_BREW_STRIKE:
                    ThrowBrew();
                    _events.ScheduleEvent(EVENT_BREW_STRIKE, 12s);
                    break;
                case EVENT_REFUGE_GROUP:
                    CallRefugeGroup();
                    break;
                default:
                    break;
            }
        }

        EventMap _events;
        Step _step = Step::Idle;
        uint32 _stepTimer = StepInterval;
        bool _firstCall = true;

        GuidVector _rods;
        GuidVector _skyBunnies;
        GuidVector _kegs;
        ObjectGuid _rod;                        // the one that is struck
        uint32 _brew = 0;
        bool _lightningSaid = false;
        bool _sauroksSaid = false;

        uint32 _nextPoint = 0;                  // where Blanche goes, or stands when she has arrived
        uint32 _walkTime = 0;
        bool _isWalking = false;
        bool _ambushDone = false;

        GuidVector _sauroks;
        uint32 _sauroksAlive = 0;
        GuidVector _guardians;
        ObjectGuid _borokhula;
        uint32 _refugeGroups = 0;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_a_brewing_storm_InstanceMapScript(map);
    }
};

void AddSC_instance_a_brewing_storm()
{
    new instance_a_brewing_storm();
}
