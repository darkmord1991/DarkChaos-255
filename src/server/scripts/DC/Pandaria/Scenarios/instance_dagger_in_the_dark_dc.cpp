/*
 * Dagger in the Dark (map 1095) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (instance_dagger_in_the_dark.cpp and dagger_in_the_dark.cpp of src/server/scripts/Pandaria/Scenarios/DaggerInTheDark
 * at 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_dagger_in_the_dark    map 1095
 *
 * Six stages:
 *   The ride                   Vol'jin rides from the camp to the cave, Rak'gor and his Kor'kron fly ahead.
 *   The guards of the cave     a patrol, then the Darkhatched Lizard-Lord.
 *   The river                  beside Grizzle's boat through the cave. Sorcerers hold the boat until they are dead.
 *   The Broodmaster            in her nest at the end of the cave.
 *   The mogu tablets           Vol'jin finds out what the cave was for. Rak'gor has come as well.
 *   Rak'gor Bloodrazor         strikes Vol'jin down and turns on the group.
 *
 * DC deltas vs LoA:
 *   * The boat floats along by itself and shoots. Everybody walks beside it: the river is shallow. In MoP it is a
 *     vehicle with a gun for one player.
 *   * Vol'jin, Grizzle, the boat, the Lizard-Lord and the Kor'kron come with their stage. After a restart of the server
 *     the stage begins again at its start.
 *   * Whoever hangs on his way for too long is put to its end: nobody has to look for Vol'jin.
 *   * The runes of the mogu work for the whole group as soon as one of them is there.
 *   * A tablet is read by going to it. When nobody does, Vol'jin is done after a while.
 *   * Not here: the extra button against swarms, the swarmlings on the roof.
 */

#include "Creature.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInitArgs.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "SharedDefines.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "dagger_in_the_dark_dc.h"
#include "pandaria_scenario.h"
#include <algorithm>
#include <iterator>
#include <vector>

using namespace DaggerInTheDark;

namespace
{
enum Texts
{
    // Vol'jin
    SAY_EVERYONE_HERE           = 0,
    SAY_AS_COMMANDED            = 1,
    SAY_WATCH_MY_BACK           = 2,
    SAY_MOUNT_UP                = 3,
    SAY_ANCIENT_MAGICS          = 4,
    SAY_SAUROK_GUARD            = 5,
    SAY_SOMETHING_THERE         = 8,
    SAY_LIZARD_BEAST            = 9,
    SAY_FOUGHT_BEFORE           = 10,
    SAY_NO_BRAINS               = 11,
    SAY_KILL_ANYTHING           = 13,
    SAY_STOP_THE_BOAT           = 14,
    SAY_SPAWNING_CHAMBER        = 15,
    SAY_UGLY_MUDDER             = 16,
    SAY_ROOF_FALLS              = 17,
    SAY_BIG_BAD_VOODOO          = 18,
    SAY_UNNATURAL               = 19,
    SAY_VOODOO                  = 20,
    SAY_INVESTIGATE             = 21,
    SAY_THESE_MOGU              = 22,
    SAY_CREATED                 = 23,
    SAY_BLACKEST_MAGIC          = 24,
    SAY_PLAYING_GOD             = 25,
    SAY_HELP                    = 26,
    SAY_WARCHIEFS_HAND          = 27,
    SAY_WHAT_THE_HORDE_IS       = 28,
    SAY_I_NEED_YOU              = 29,
    SAY_TELL_HIM                = 30,
    SAY_WHEN_TIME_IS_RIGHT      = 31,
    SAY_OTHERS_LIKE_ME          = 32,
    SAY_BLOOD_OATH              = 33,

    // Rak'gor
    SAY_BY_FOOT                 = 0,
    SAY_THE_CHAMBER             = 1,
    SAY_CONNECTION              = 2,
    SAY_YOU_KNOW_VOODOO         = 3,
    SAY_SHAPE_FLESH             = 4,
    SAY_TRAITOR                 = 5,

    // Grizzle
    SAY_WAIT_FOR_ME             = 0,
    SAY_TAKE_THIS_BOAT          = 1,
    SAY_BOAT_DONE               = 2,
    SAY_GET_IT_OFF              = 3,
    SAY_STAY_HERE               = 5,

    SAY_RUNE                    = 0,
    SAY_TABLET                  = 0
};

enum WorldStates
{
    WORLD_STATE_STAGE_RIDE      = 9800,
    WORLD_STATE_STAGE_GUARDS    = 9801,
    WORLD_STATE_STAGE_RIVER     = 9802,
    WORLD_STATE_STAGE_NEST      = 9803,
    WORLD_STATE_STAGE_TABLETS   = 9804,
    WORLD_STATE_STAGE_RAKGOR    = 9805,
    WORLD_STATE_FINISHED        = 9806,
    WORLD_STATE_SETS_OUT_IN     = 9807,         // seconds
    WORLD_STATE_SORCERERS       = 9808,         // how many hold the boat
    WORLD_STATE_TABLETS_READ    = 9809,         // of 2
    WORLD_STATE_VOLJIN_DONE_IN  = 9810          // seconds
};

ObjectData const creatureData[] =
{
    { NPC_LIZARD_LORD, DATA_LIZARD_LORD },
    { NPC_BROODMASTER, DATA_BROODMASTER },
    { NPC_RAKGOR,      DATA_RAKGOR      },
    { NPC_VOLJIN,      DATA_VOLJIN      },
    { NPC_GRIZZLE,     DATA_GRIZZLE     },
    { NPC_BOAT,        DATA_BOAT        },
    { 0,               0                }
};

Position const Camp = { 778.34f, -191.18f, 402.45f, 6.26f };

// Where Vol'jin stands when a stage begins, the last one for the finished scenario
Position const VoljinAt[] =
{
    { 790.40f,  -193.40f, 403.0f, 1.32f },
    { 1122.03f, -134.11f, 476.9f, 0.10f },
    { 1165.73f, -124.31f, 476.0f, 0.50f },
    { 1443.16f, 50.37f,   476.0f, 5.33f },
    { 1570.22f, -4.89f,   480.0f, 0.60f },
    { 1574.22f, 19.60f,   479.9f, 4.70f },
    { 1574.22f, 19.60f,   479.9f, 4.70f }
};

Position const RakgorAtCamp = { 792.90f, -189.20f, 403.4f, 4.44f };
Position const GrizzleAtCamp = { 774.80f, -184.00f, 402.2f, 2.28f };
Position const GuardsAtCamp[] =
{
    { 800.80f, -188.70f, 405.3f, 3.71f },
    { 797.00f, -183.50f, 405.0f, 4.63f }
};

// The Kor'kron fly over the hills.
Position const KorkronWay[] =
{
    { 786.24f, -190.63f, 406.10f },
    { 762.48f, -205.51f, 421.49f },
    { 775.64f, -257.64f, 446.63f },
    { 780.50f, -277.12f, 462.26f },
    { 826.34f, -299.92f, 478.90f },
    { 875.11f, -310.61f, 492.08f },
    { 981.13f, -304.26f, 516.05f }
};

// The road up to the cave
std::vector<Position> const RideWay[] =
{
    {
        { 790.48f, -196.87f, 402.73f }, { 794.36f, -207.11f, 402.65f }, { 809.71f, -210.15f, 402.96f },
        { 820.71f, -208.40f, 404.96f }, { 830.21f, -206.40f, 407.21f }, { 838.21f, -202.40f, 408.96f },
        { 845.71f, -202.40f, 411.21f }, { 868.66f, -197.92f, 416.51f }, { 876.79f, -189.23f, 417.52f },
        { 883.55f, -178.72f, 421.06f }, { 894.55f, -168.22f, 422.31f }, { 903.07f, -156.24f, 424.34f }
    },
    {
        { 910.65f, -153.83f, 425.37f }, { 916.65f, -146.08f, 426.37f }, { 926.31f, -137.62f, 428.52f },
        { 930.74f, -126.04f, 430.00f }, { 936.99f, -123.54f, 430.75f }, { 942.50f, -121.33f, 432.18f },
        { 951.75f, -114.58f, 435.43f }, { 967.87f, -109.47f, 440.46f }, { 975.19f, -107.92f, 444.22f },
        { 984.33f, -113.10f, 448.67f }, { 999.08f, -113.10f, 453.42f }, { 1011.39f, -114.68f, 457.68f }
    },
    {
        { 1020.63f, -115.78f, 460.62f }, { 1023.91f, -116.30f, 463.07f }, { 1039.88f, -120.03f, 465.37f },
        { 1052.51f, -122.66f, 469.30f }, { 1066.19f, -125.59f, 470.14f }, { 1072.94f, -126.84f, 472.14f },
        { 1085.37f, -129.32f, 475.15f }, { 1122.03f, -134.11f, 476.90f }
    }
};

Position const Patrol = { 1161.0f, -126.0f, 476.2f };
Position const VoljinAtPatrol = { 1156.06f, -121.21f, 476.5f, 0.40f };
Position const LizardLordFrom = { 1202.43f, -73.80f, 478.2f, 3.90f };
Position const LizardLordTo = { 1167.0f, -118.5f, 476.2f, 3.60f };

Position const BoatWithoutGunAt = { 1172.2f, -118.2f, 475.8f, 4.11f };
Position const BoatAt = { 1175.3f, -117.1f, 475.8f, 0.88f };
Position const GrizzleAtBoat = { 1168.74f, -121.84f, 476.1f, 0.60f };

// The boat floats over the shallow water.
Position const BoatWay[] =
{
    { 1200.50f, -107.50f, 476.88f },
    { 1228.48f, -80.06f,  476.88f },
    { 1267.16f, -45.75f,  476.88f },
    { 1335.67f, -32.55f,  476.88f },
    { 1325.63f, -17.76f,  476.88f },
    { 1364.34f, 0.89f,    476.88f },
    { 1436.96f, 55.17f,   476.88f }
};

uint32 const PointFirstSwarm = 2;
uint32 const PointSecondSwarm = 4;

// To the nest and into it
Position const NestWay[] =
{
    { 1445.86f, 11.53f,  477.6f, 5.00f },
    { 1466.96f, -7.38f,  479.7f, 5.60f },
    { 1508.27f, -47.79f, 481.4f, 0.50f },
    { 1533.80f, -33.61f, 482.6f, 0.60f }
};

Position const AtTheNest = { 1533.80f, -33.61f, 482.6f, 0.60f };
Position const InTheNest = { 1570.22f, -4.89f, 480.0f, 0.60f };

Position const RakgorFrom = { 1504.70f, -49.60f, 481.4f, 0.41f };
Position const RakgorInNest = { 1566.00f, -9.00f, 480.0f, 1.20f };
Position const RakgorBehindVoljin = { 1572.80f, 16.60f, 479.9f, 1.10f };
Position const GuardsFrom[] =
{
    { 1505.52f, -57.28f, 481.1f, 1.54f },
    { 1499.35f, -54.41f, 481.3f, 0.97f }
};

Position const GuardsInNest[] =
{
    { 1574.00f, -10.00f, 480.0f, 1.60f },
    { 1562.00f, -4.00f,  480.0f, 1.20f }
};

// Mounts
uint32 const DisplayRaptor = 29261;
uint32 const DisplayMotorcycle = 25871;
uint32 const DisplayWyvern = 17719;

uint32 const SpellMoguPower = 133475;
uint32 const SpellHealingWave = 25391;          // a stock look: Vol'jin gets up

uint32 const Tablets = 2;
uint32 const SwarmSize = 5;
uint32 const StepInterval = 1 * IN_MILLISECONDS;

float const Near = 40.0f;
float const RideSpeed = 1.7f;
float const BoatSpeed = 5.0f;                   // yards in a second
float const StasisRange = 42.0f;
float const RuneRange = 8.0f;
float const TabletRange = 9.0f;
float const GuardRange = 20.0f;                 // of Vol'jin's way

Seconds const FirstWait = 60s;
Seconds const TabletWait = 45s;
}

class instance_dagger_in_the_dark : public InstanceMapScript
{
public:
    instance_dagger_in_the_dark() : InstanceMapScript(DIDScriptName, MapDaggerInTheDark) { }

    struct instance_dagger_in_the_dark_InstanceMapScript : public DCPandaria::ScenarioInstance
    {
        instance_dagger_in_the_dark_InstanceMapScript(Map* map) : ScenarioInstance(map,
            {
                { WORLD_STATE_STAGE_RIDE,    "Ride with Vol'jin to the cave of the saurok!"                         },
                { WORLD_STATE_STAGE_GUARDS,  "Kill the saurok who guard the cave!"                                  },
                { WORLD_STATE_STAGE_RIVER,   "Bring Grizzle's boat down the river. Kill the sorcerers who hold it!" },
                { WORLD_STATE_STAGE_NEST,    "Go with Vol'jin to the spawning chamber and kill Broodmaster Noshi!"  },
                { WORLD_STATE_STAGE_TABLETS, "Look at the broken tablets while Vol'jin finds out what happened!"    },
                { WORLD_STATE_STAGE_RAKGOR,  "Rak'gor wants Vol'jin dead. Kill Rak'gor Bloodrazor!"                 },
                { WORLD_STATE_FINISHED,      "Vol'jin lives, and nobody but you knows it."                          }
            }, NPC_RAKGOR, Camp)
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
                case NPC_SHAMAN:
                case NPC_ORACLE:
                case NPC_SKULKER:
                case NPC_SKINFLAYER:
                case NPC_FLESH_HUNTER:
                case NPC_SLAYER:
                    _guards.push_back(creature->GetGUID());
                    break;
                case NPC_SORCERER:
                    _sorcerers.push_back(creature->GetGUID());
                    break;
                case NPC_MOGU_RUNE:
                    _runes.push_back(creature->GetGUID());
                    break;
                case NPC_TABLET:
                case NPC_TABLET_2:
                    _tablets.push_back(creature->GetGUID());
                    break;
                case NPC_BODYGUARD:
                    _bodyguards.push_back(creature->GetGUID());
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_READY)
                return GetStage() == STAGE_RIDE && IsCountdownRunning() ? 1 : 0;

            return ScenarioInstance::GetData(type);
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_READY:
                    if (GetData(DATA_READY))
                        SkipCountdown();
                    break;
                case DATA_DOME:
                    _isWalking = false;
                    if (data)
                        Say(DATA_VOLJIN, SAY_BIG_BAD_VOODOO);
                    if (Creature* voljin = GetCreature(DATA_VOLJIN))
                        voljin->AI()->DoAction(data ? ACTION_DOME : ACTION_DOME_END);
                    break;
                case DATA_ROOF_FALLS:
                    if (!_hasRoofFallen)
                        Say(DATA_VOLJIN, SAY_ROOF_FALLS);
                    _hasRoofFallen = true;
                    break;
                default:
                    ScenarioInstance::SetData(type, data);
                    break;
            }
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

            _stepTime += StepInterval;
            _walkTime += StepInterval;
            if (!_isSetUp)
            {
                _isSetUp = true;
                SetUpStage();
            }

            switch (GetStage())
            {
                case STAGE_RIDE:
                    UpdateRide();
                    break;
                case STAGE_GUARDS:
                    UpdateGuards();
                    break;
                case STAGE_RIVER:
                    UpdateRiver();
                    break;
                case STAGE_NEST:
                    UpdateNest();
                    break;
                case STAGE_TABLETS:
                    UpdateTablets();
                    break;
                case STAGE_RAKGOR:
                    UpdateRakgor();
                    break;
                default:
                    break;
            }
        }

    private:
        // ---------------------------------------------------------------------------------- what all stages share

        void Say(uint32 who, uint8 text, Milliseconds delay = 0ms)
        {
            DCPandaria::SayIfText(GetCreature(who), text, nullptr, delay);
        }

        // Who should be there: the one who is, or a new one at the place
        Creature* Bring(uint32 type, uint32 entry, Position const& where)
        {
            Creature* creature = GetCreature(type);
            return creature && creature->IsAlive() ? creature : instance->SummonCreature(entry, where);
        }

        void NextStep()
        {
            ++_step;
            _stepTime = 0;
            _isStepBegun = false;
        }

        // True once in each step
        bool IsStepNew()
        {
            bool const isNew = !_isStepBegun;
            _isStepBegun = true;
            return isNew;
        }

        void EnterStage(uint32 stage)
        {
            StartStage(stage);
            SetUpStage();
        }

        // At the beginning of a stage and after a restart of the server: brings whoever is missing.
        void SetUpStage()
        {
            uint32 const stage = std::min<uint32>(GetStage(), uint32(std::size(VoljinAt)) - 1);
            _step = 0;
            _stepTime = 0;
            _isStepBegun = false;

            Bring(DATA_VOLJIN, NPC_VOLJIN, VoljinAt[stage]);
            SetCheckpoint(stage == STAGE_RIDE ? Camp : VoljinAt[stage]);
            switch (stage)
            {
                case STAGE_RIDE:
                    Bring(DATA_GRIZZLE, NPC_GRIZZLE, GrizzleAtCamp);
                    Bring(DATA_RAKGOR, NPC_RAKGOR, RakgorAtCamp);
                    BringBodyguards(GuardsAtCamp);
                    break;
                case STAGE_RIVER:
                    Bring(DATA_GRIZZLE, NPC_GRIZZLE, GrizzleAtBoat);
                    if (!GetCreature(DATA_BOAT) && !instance->GetCreature(_boatWithoutGun))
                        if (Creature* boat = instance->SummonCreature(NPC_BOAT_WITHOUT_GUN, BoatWithoutGunAt))
                            _boatWithoutGun = boat->GetGUID();
                    break;
                case STAGE_TABLETS:
                    SetCheckpoint(AtTheNest);
                    Bring(DATA_RAKGOR, NPC_RAKGOR, RakgorFrom);
                    BringBodyguards(GuardsFrom);
                    break;
                case STAGE_RAKGOR:
                    SetCheckpoint(AtTheNest);
                    Bring(DATA_RAKGOR, NPC_RAKGOR, RakgorInNest);
                    BringBodyguards(GuardsInNest);
                    break;
                default:
                    break;
            }
        }

        void BringBodyguards(Position const (&places)[2])
        {
            std::erase_if(_bodyguards, [this](ObjectGuid const& guid)
            {
                Creature const* guard = instance->GetCreature(guid);
                return !guard || !guard->IsAlive();
            });

            // OnCreatureCreate writes them down.
            for (std::size_t i = _bodyguards.size(); i < std::size(places); ++i)
                instance->SummonCreature(NPC_BODYGUARD, places[i]);
        }

        bool IsPlayerNear(Position const& where, float range) const
        {
            for (auto const& ref : instance->GetPlayers())
                if (Player const* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster() && player->GetExactDist(&where) < range)
                        return true;

            return false;
        }

        // Near him, or ahead of him, which is nearer to the end of the whole way. Points of his present way are not enough:
        // whoever has run past the last one of them would stop him for ever.
        bool IsGroupWith(Creature const* leader) const
        {
            float const left = leader->GetExactDist2d(&InTheNest);
            for (auto const& ref : instance->GetPlayers())
            {
                Player const* player = ref.GetSource();
                if (!player || !player->IsAlive() || player->IsGameMaster())
                    continue;

                if (player->GetExactDist2d(leader) < Near || player->GetExactDist2d(&InTheNest) < left)
                    return true;
            }

            return false;
        }

        bool IsAnybodyFighting() const
        {
            for (auto const& ref : instance->GetPlayers())
                if (Player const* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster() && player->IsInCombat())
                        return true;

            return false;
        }

        bool IsGuardNear(Position const& where, float range) const
        {
            return std::any_of(_guards.begin(), _guards.end(), [&](ObjectGuid const& guid)
            {
                Creature const* guard = instance->GetCreature(guid);
                return guard && guard->IsAlive() && guard->GetExactDist(&where) < range;
            });
        }

        bool IsGuardOnWay(Position const& from, Position const& to) const
        {
            uint32 const parts = 5;
            for (uint32 i = 0; i <= parts; ++i)
            {
                float const share = float(i) / parts;
                Position const place = { from.GetPositionX() + (to.GetPositionX() - from.GetPositionX()) * share,
                    from.GetPositionY() + (to.GetPositionY() - from.GetPositionY()) * share,
                    from.GetPositionZ() + (to.GetPositionZ() - from.GetPositionZ()) * share };
                if (IsGuardNear(place, GuardRange))
                    return true;
            }

            return false;
        }

        void SendTo(Creature* creature, Position const& where)
        {
            _walkTime = 0;
            creature->SetWalk(false);
            creature->GetMotionMaster()->MovePoint(0, where);
        }

        // Whoever hangs somewhere is there when the time is up.
        bool HasArrived(Creature* creature, Position const& where, uint32 longest)
        {
            if (creature->GetExactDist2d(&where) < 2.5f)
                return true;

            if (_walkTime < longest)
                return false;

            creature->GetMotionMaster()->Clear();
            creature->NearTeleportTo(where.GetPositionX(), where.GetPositionY(), where.GetPositionZ(),
                where.GetOrientation());
            return true;
        }

        // ---------------------------------------------------------------------------------- stage 1

        void UpdateRide()
        {
            Creature* voljin = GetCreature(DATA_VOLJIN);
            if (!voljin)
                return;

            switch (_step)
            {
                case 0:                         // in the camp
                    if (!_hasGreeted && IsPlayerNear(voljin->GetPosition(), 25.0f))
                    {
                        _hasGreeted = true;
                        Say(DATA_VOLJIN, SAY_EVERYONE_HERE, 2s);
                    }

                    if (!IsCountdownRunning())
                        StartCountdown(WORLD_STATE_SETS_OUT_IN, FirstWait, [this] { NextStep(); });
                    break;
                case 1:                         // the Kor'kron leave
                    if (IsStepNew())
                    {
                        Say(DATA_RAKGOR, SAY_BY_FOOT);
                        Say(DATA_VOLJIN, SAY_AS_COMMANDED, 4s);
                        Say(DATA_VOLJIN, SAY_WATCH_MY_BACK, 10s);
                        Say(DATA_VOLJIN, SAY_MOUNT_UP, 16s);
                        scheduler.Schedule(6s, [this](TaskContext const& /*context*/) { SendKorkronAway(); });
                    }

                    if (_stepTime < 19 * IN_MILLISECONDS)
                        break;

                    Mount(voljin, DisplayRaptor);
                    if (Creature* grizzle = GetCreature(DATA_GRIZZLE))
                    {
                        Mount(grizzle, DisplayMotorcycle);
                        grizzle->GetMotionMaster()->MoveFollow(voljin, 5.0f, float(M_PI) * 0.8f);
                    }
                    Say(DATA_GRIZZLE, SAY_WAIT_FOR_ME, 2s);
                    _point = 0;
                    Ride(voljin);
                    NextStep();
                    break;
                case 2:                         // on the road
                {
                    Position const& end = RideWay[_point].back();
                    if (!HasArrived(voljin, end, 40 * IN_MILLISECONDS))
                        break;

                    SetCheckpoint(end);
                    if (_point + 1 < std::size(RideWay))
                    {
                        if (!IsGroupWith(voljin))
                            break;

                        ++_point;
                        Ride(voljin);
                        break;
                    }

                    Dismount(voljin);
                    if (Creature* grizzle = GetCreature(DATA_GRIZZLE))
                    {
                        Dismount(grizzle);
                        if (grizzle->GetExactDist2d(voljin) > Near)
                            grizzle->NearTeleportTo(end.GetPositionX() - 4.0f, end.GetPositionY(), end.GetPositionZ(),
                                0.0f);
                    }
                    Say(DATA_VOLJIN, SAY_ANCIENT_MAGICS);
                    NextStep();
                    break;
                }
                default:                        // in front of the cave
                    if (_stepTime > 7 * IN_MILLISECONDS && IsPlayerNear(voljin->GetPosition(), Near))
                    {
                        Say(DATA_VOLJIN, SAY_SAUROK_GUARD);
                        EnterStage(STAGE_GUARDS);
                    }
                    break;
            }
        }

        void Mount(Creature* creature, uint32 display)
        {
            creature->Mount(display);
            creature->SetSpeed(MOVE_RUN, RideSpeed);
        }

        void Dismount(Creature* creature)
        {
            creature->Dismount();
            creature->SetSpeed(MOVE_RUN, creature->GetCreatureTemplate()->speed_run);
        }

        void Ride(Creature* voljin)
        {
            _walkTime = 0;
            Movement::PointsArray way = { { voljin->GetPositionX(), voljin->GetPositionY(), voljin->GetPositionZ() } };
            for (Position const& point : RideWay[_point])
                way.emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());

            voljin->GetMotionMaster()->MoveSplinePath(&way, FORCED_MOVEMENT_RUN);
        }

        void SendKorkronAway()
        {
            std::vector<Creature*> riders = { GetCreature(DATA_RAKGOR) };
            for (ObjectGuid const& guid : _bodyguards)
                riders.push_back(instance->GetCreature(guid));

            for (Creature* rider : riders)
            {
                if (!rider)
                    continue;

                rider->Mount(DisplayWyvern);
                rider->SetCanFly(true);
                rider->SetDisableGravity(true);
                rider->SetSpeed(MOVE_FLIGHT, 2.0f);

                float const aside = rider->GetPositionX() - KorkronWay[0].GetPositionX();
                Movement::PointsArray way =
                    { { rider->GetPositionX(), rider->GetPositionY(), rider->GetPositionZ() } };
                for (Position const& point : KorkronWay)
                    way.emplace_back(point.GetPositionX() + aside / 2.0f, point.GetPositionY() - aside / 2.0f,
                        point.GetPositionZ());

                rider->GetMotionMaster()->MoveSplinePath(&way, FORCED_MOVEMENT_FLY);
                rider->DespawnOrUnsummon(24s);
            }
        }

        // ---------------------------------------------------------------------------------- stage 2

        void UpdateGuards()
        {
            Creature* voljin = GetCreature(DATA_VOLJIN);
            if (!voljin)
                return;

            switch (_step)
            {
                case 0:                         // the patrol
                    if (IsGuardNear(Patrol, 25.0f) || IsAnybodyFighting())
                        break;

                    SendTo(voljin, VoljinAtPatrol);
                    NextStep();
                    break;
                case 1:
                    if (!HasArrived(voljin, VoljinAtPatrol, 12 * IN_MILLISECONDS)
                        || !IsPlayerNear(voljin->GetPosition(), Near))
                        break;

                    if (GetBossState(DATA_LIZARD_LORD) != DONE)
                    {
                        Say(DATA_VOLJIN, SAY_SOMETHING_THERE);
                        Say(DATA_VOLJIN, SAY_LIZARD_BEAST, 5s);
                    }
                    NextStep();
                    break;
                case 2:                         // the Lizard-Lord
                    if (GetBossState(DATA_LIZARD_LORD) == DONE)
                    {
                        Say(DATA_VOLJIN, SAY_FOUGHT_BEFORE, 2s);
                        Say(DATA_VOLJIN, SAY_NO_BRAINS, 6s);
                        NextStep();
                        break;
                    }

                    if (!GetCreature(DATA_LIZARD_LORD))
                        if (Creature* lord = instance->SummonCreature(NPC_LIZARD_LORD, LizardLordFrom))
                        {
                            lord->setActive(true);
                            lord->SetHomePosition(LizardLordTo);
                            SendTo(lord, LizardLordTo);
                        }
                    break;
                default:
                    if (_stepTime > 9 * IN_MILLISECONDS)
                        EnterStage(STAGE_RIVER);
                    break;
            }
        }

        // ---------------------------------------------------------------------------------- stage 3

        void UpdateRiver()
        {
            switch (_step)
            {
                case 0:                         // Grizzle builds his gun
                    if (IsStepNew())
                    {
                        if (Creature* grizzle = GetCreature(DATA_GRIZZLE))
                            SendTo(grizzle, GrizzleAtBoat);
                        Say(DATA_GRIZZLE, SAY_TAKE_THIS_BOAT, 1s);
                    }

                    if (_stepTime > 9 * IN_MILLISECONDS)
                        NextStep();
                    break;
                case 1:
                {
                    if (!IsStepNew())
                    {
                        if (_stepTime > 6 * IN_MILLISECONDS)
                            NextStep();
                        break;
                    }

                    if (Creature* old = instance->GetCreature(_boatWithoutGun))
                        old->DespawnOrUnsummon();

                    Creature* boat = Bring(DATA_BOAT, NPC_BOAT, BoatAt);
                    if (!boat)
                        break;

                    Say(DATA_GRIZZLE, SAY_BOAT_DONE);
                    Say(DATA_VOLJIN, SAY_KILL_ANYTHING, 4s);
                    _point = 0;
                    if (Creature* voljin = GetCreature(DATA_VOLJIN))
                        voljin->GetMotionMaster()->MoveFollow(boat, 7.0f, float(M_PI));
                    if (Creature* grizzle = GetCreature(DATA_GRIZZLE))
                        grizzle->GetMotionMaster()->MoveFollow(boat, 7.0f, float(M_PI) * 0.7f);
                    break;
                }
                default:                        // down the river
                    if (Creature* boat = GetCreature(DATA_BOAT))
                        UpdateBoat(boat);
                    else
                        SetUpStage();
                    break;
            }

            UpdateRunes();
        }

        void UpdateBoat(Creature* boat)
        {
            uint32 holding = 0;
            for (ObjectGuid const& guid : _sorcerers)
            {
                Creature* sorcerer = instance->GetCreature(guid);
                if (!sorcerer || !sorcerer->IsAlive() || boat->GetExactDist2d(sorcerer) > StasisRange)
                    continue;

                ++holding;
                sorcerer->AI()->DoAction(ACTION_STASIS);
            }

            ShowWorldState(WORLD_STATE_SORCERERS, holding);
            if (holding)
            {
                if (_isBoatMoving)
                {
                    boat->GetMotionMaster()->Clear();
                    boat->StopMoving();
                    if (!_isBoatHeldOnce)
                        Say(DATA_GRIZZLE, SAY_GET_IT_OFF, 3s);
                    _isBoatHeldOnce = true;
                }

                _isBoatMoving = false;
                return;
            }

            Position const& next = BoatWay[_point];
            if (!_isBoatMoving)
            {
                if (IsAnybodyFighting() || !IsGroupWith(boat))
                    return;

                _isBoatMoving = true;
                _walkTime = 0;
                boat->GetMotionMaster()->MovePoint(_point, next, FORCED_MOVEMENT_NONE, BoatSpeed, false);
                return;
            }

            if (!HasArrived(boat, next, 30 * IN_MILLISECONDS))
                return;

            _isBoatMoving = false;
            BringBackLostFriends(boat);
            Position ashore = boat->GetPosition();
            ashore.m_positionZ = instance->GetHeight(boat->GetPhaseMask(), ashore.GetPositionX(), ashore.GetPositionY(),
                ashore.GetPositionZ());
            if (ashore.GetPositionZ() > INVALID_HEIGHT)
                SetCheckpoint(ashore);

            if (_point == PointFirstSwarm || _point == PointSecondSwarm)
                DropSwarm(boat);

            if (++_point < std::size(BoatWay))
                return;

            Say(DATA_VOLJIN, SAY_STOP_THE_BOAT);
            Say(DATA_GRIZZLE, SAY_STAY_HERE, 5s);
            if (Creature* grizzle = GetCreature(DATA_GRIZZLE))
                grizzle->GetMotionMaster()->Clear();
            EnterStage(STAGE_NEST);
        }

        void BringBackLostFriends(Creature* boat)
        {
            for (uint32 const type : { DATA_VOLJIN, DATA_GRIZZLE })
                if (Creature* companion = GetCreature(type))
                    if (companion->GetExactDist2d(boat) > Near)
                        companion->NearTeleportTo(boat->GetPositionX() - 4.0f, boat->GetPositionY(),
                            boat->GetPositionZ(), boat->GetOrientation());
        }

        // From the roof of the cave
        void DropSwarm(Creature* boat)
        {
            for (uint32 i = 0; i < SwarmSize; ++i)
            {
                Position from = boat->GetPosition();
                float const angle = float(M_PI) * 2.0f * float(i) / SwarmSize;
                from.RelocateOffset({ 9.0f * std::cos(angle), 9.0f * std::sin(angle), 0.0f, 0.0f });
                float const ground = instance->GetHeight(boat->GetPhaseMask(), from.GetPositionX(),
                    from.GetPositionY(), from.GetPositionZ() + 2.0f);
                if (ground <= INVALID_HEIGHT || std::fabs(ground - from.GetPositionZ()) > 6.0f)
                    continue;

                from.m_positionZ = ground;
                if (Creature* swarmling = instance->SummonCreature(NPC_SWARMLING, from))
                    if (Player* player = swarmling->SelectNearestPlayer(60.0f))
                        swarmling->EngageWithTarget(player);
            }
        }

        void UpdateRunes()
        {
            std::erase_if(_runes, [this](ObjectGuid const& guid)
            {
                Creature* rune = instance->GetCreature(guid);
                if (!rune || !IsPlayerNear(rune->GetPosition(), RuneRange))
                    return false;

                instance->DoForAllPlayers([rune](Player* player)
                {
                    if (!player->IsAlive() || player->IsGameMaster())
                        return;

                    player->AddAura(SpellMoguPower, player);
                    DCPandaria::SayIfText(rune, SAY_RUNE, player);
                });
                rune->DespawnOrUnsummon(500ms);
                return true;
            });
        }

        // ---------------------------------------------------------------------------------- stage 4

        void UpdateNest()
        {
            Creature* voljin = GetCreature(DATA_VOLJIN);
            if (!voljin)
                return;

            switch (_step)
            {
                case 0:                         // through the cave
                    if (IsStepNew())
                    {
                        _point = 0;
                        _isWalking = false;
                    }

                    if (!_isWalking)
                    {
                        Position const& next = NestWay[_point];
                        // Somebody who does not come out to fight must not stop him for ever.
                        bool const isClear = !IsAnybodyFighting() && !IsGuardOnWay(voljin->GetPosition(), next);
                        if ((!isClear && _stepTime < 3 * MINUTE * IN_MILLISECONDS) || !IsGroupWith(voljin))
                            break;

                        _isWalking = true;
                        SendTo(voljin, next);
                        break;
                    }

                    if (!HasArrived(voljin, NestWay[_point], 20 * IN_MILLISECONDS))
                        break;

                    _isWalking = false;
                    _stepTime = 0;
                    SetCheckpoint(NestWay[_point]);
                    if (++_point == std::size(NestWay))
                        NextStep();
                    break;
                case 1:                         // in front of the nest
                    if (IsStepNew())
                    {
                        Say(DATA_VOLJIN, SAY_SPAWNING_CHAMBER);
                        Say(DATA_VOLJIN, SAY_UGLY_MUDDER, 5s);
                    }

                    if (_stepTime < 8 * IN_MILLISECONDS)
                        break;

                    WakeBroodmaster();
                    SendTo(voljin, InTheNest);
                    _isWalking = true;
                    NextStep();
                    break;
                default:                        // the fight
                    if (GetBossState(DATA_BROODMASTER) == DONE)
                    {
                        EnterStage(STAGE_TABLETS);
                        break;
                    }

                    if (_isWalking && HasArrived(voljin, InTheNest, 15 * IN_MILLISECONDS))
                        _isWalking = false;
                    WakeBroodmaster();          // she is a new one when somebody had her respawned
                    break;
            }
        }

        void WakeBroodmaster()
        {
            if (Creature* broodmaster = GetCreature(DATA_BROODMASTER))
                if (broodmaster->IsAlive() && broodmaster->IsImmuneToPC())
                    broodmaster->AI()->DoAction(ACTION_BEGIN);
        }

        // ---------------------------------------------------------------------------------- stage 5

        void UpdateTablets()
        {
            Creature* voljin = GetCreature(DATA_VOLJIN);
            if (!voljin)
                return;

            switch (_step)
            {
                case 0:                         // Rak'gor comes
                    if (IsStepNew())
                    {
                        SendTo(voljin, VoljinAt[STAGE_RAKGOR]);
                        SendKorkronIn();
                        Say(DATA_VOLJIN, SAY_UNNATURAL, 1s);
                        Say(DATA_RAKGOR, SAY_THE_CHAMBER, 6s);
                        Say(DATA_RAKGOR, SAY_CONNECTION, 10s);
                        Say(DATA_RAKGOR, SAY_YOU_KNOW_VOODOO, 16s);
                        Say(DATA_VOLJIN, SAY_VOODOO, 21s);
                        Say(DATA_VOLJIN, SAY_INVESTIGATE, 24s);
                    }

                    HasArrived(voljin, VoljinAt[STAGE_RAKGOR], 15 * IN_MILLISECONDS);
                    if (_stepTime < 26 * IN_MILLISECONDS)
                        break;

                    voljin->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_KNEEL);
                    StartCountdown(WORLD_STATE_VOLJIN_DONE_IN, TabletWait, [this] { NextStep(); });
                    NextStep();
                    break;
                case 1:                         // the tablets
                    ReadTablets();
                    break;
                default:                        // what Vol'jin has found
                    if (IsStepNew())
                    {
                        ShowWorldState(WORLD_STATE_TABLETS_READ, 0);
                        voljin->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                        Say(DATA_VOLJIN, SAY_THESE_MOGU, 1s);
                        Say(DATA_VOLJIN, SAY_CREATED, 6s);
                        Say(DATA_VOLJIN, SAY_BLACKEST_MAGIC, 13s);
                        Say(DATA_RAKGOR, SAY_SHAPE_FLESH, 17s);
                        Say(DATA_VOLJIN, SAY_PLAYING_GOD, 23s);
                    }

                    if (_stepTime > 28 * IN_MILLISECONDS)
                        EnterStage(STAGE_RAKGOR);
                    break;
            }
        }

        void SendKorkronIn()
        {
            if (Creature* rakgor = GetCreature(DATA_RAKGOR))
            {
                rakgor->SetWalk(false);
                rakgor->GetMotionMaster()->MovePoint(0, RakgorInNest);
            }

            for (std::size_t i = 0; i < _bodyguards.size() && i < std::size(GuardsInNest); ++i)
                if (Creature* guard = instance->GetCreature(_bodyguards[i]))
                {
                    guard->SetWalk(false);
                    guard->GetMotionMaster()->MovePoint(0, GuardsInNest[i]);
                }
        }

        void ReadTablets()
        {
            std::vector<Position> unread;
            std::erase_if(_tablets, [&](ObjectGuid const& guid)
            {
                Creature* tablet = instance->GetCreature(guid);
                if (!tablet)
                    return true;

                if (!IsPlayerNear(tablet->GetPosition(), TabletRange))
                {
                    unread.push_back(tablet->GetPosition());
                    return false;
                }

                DCPandaria::SayIfText(tablet, SAY_TABLET);
                ++_tabletsRead;
                return true;
            });

            ShowWorldState(WORLD_STATE_TABLETS_READ, _tabletsRead);
            ShowWay(unread, "Broken Mogu Tablet");
            if (unread.empty() && _tabletsRead == Tablets)
                SkipCountdown();
        }

        // ---------------------------------------------------------------------------------- stage 6

        void UpdateRakgor()
        {
            Creature* voljin = GetCreature(DATA_VOLJIN);
            Creature* rakgor = GetCreature(DATA_RAKGOR);
            if (GetBossState(DATA_RAKGOR) == DONE)
            {
                FinishScenario();
                SayGoodbye();
                return;
            }

            if (!voljin || !rakgor)
            {
                SetUpStage();
                return;
            }

            switch (_step)
            {
                case 0:                         // he goes to Vol'jin
                    if (IsStepNew())
                    {
                        HasArrived(voljin, VoljinAt[STAGE_RAKGOR], 0);
                        rakgor->GetMotionMaster()->Clear();
                        _walkTime = 0;
                        rakgor->SetWalk(true);
                        rakgor->GetMotionMaster()->MovePoint(0, RakgorBehindVoljin);
                    }

                    if (!HasArrived(rakgor, RakgorBehindVoljin, 15 * IN_MILLISECONDS))
                        break;

                    rakgor->SetFacingToObject(voljin);
                    Say(DATA_RAKGOR, SAY_TRAITOR);
                    NextStep();
                    break;
                case 1:                         // and strikes him down
                    if (_stepTime < 3 * IN_MILLISECONDS)
                        break;

                    rakgor->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK1H);
                    voljin->SetStandState(UNIT_STAND_STATE_DEAD);
                    Say(DATA_VOLJIN, SAY_HELP, 1s);
                    NextStep();
                    break;
                case 2:
                    if (_stepTime < 4 * IN_MILLISECONDS)
                        break;

                    rakgor->SetWalk(false);
                    AddGroupSizeHealth(rakgor);
                    rakgor->AI()->DoAction(ACTION_BEGIN);
                    TurnBodyguards();
                    NextStep();
                    break;
                default:                        // the fight; after a defeat the dead bodyguards come again
                {
                    bool const isFighting = GetBossState(DATA_RAKGOR) == IN_PROGRESS;
                    if (!isFighting && _wasFighting)
                    {
                        BringBodyguards(GuardsInNest);
                        TurnBodyguards();
                    }
                    _wasFighting = isFighting;
                    break;
                }
            }
        }

        void TurnBodyguards()
        {
            for (ObjectGuid const& guid : _bodyguards)
            {
                Creature* guard = instance->GetCreature(guid);
                if (!guard || !guard->IsAlive() || guard->GetFaction() == FACTION_MONSTER)
                    continue;

                AddGroupSizeHealth(guard);
                guard->SetFaction(FACTION_MONSTER);
                guard->SetHomePosition(guard->GetPosition());
                if (GetBossState(DATA_RAKGOR) == IN_PROGRESS)
                    guard->AI()->DoZoneInCombat();
            }
        }

        void SayGoodbye()
        {
            Creature* voljin = GetCreature(DATA_VOLJIN);
            if (!voljin)
                return;

            scheduler.Schedule(6s, [this](TaskContext const& /*context*/)
            {
                if (Creature* friendOnFloor = GetCreature(DATA_VOLJIN))
                {
                    friendOnFloor->SetStandState(UNIT_STAND_STATE_STAND);
                    friendOnFloor->CastSpell(friendOnFloor, SpellHealingWave, true);
                }
            });

            Say(DATA_VOLJIN, SAY_WARCHIEFS_HAND, 3s);
            Say(DATA_VOLJIN, SAY_WHAT_THE_HORDE_IS, 9s);
            Say(DATA_VOLJIN, SAY_I_NEED_YOU, 17s);
            Say(DATA_VOLJIN, SAY_TELL_HIM, 21s);
            Say(DATA_VOLJIN, SAY_WHEN_TIME_IS_RIGHT, 29s);
            Say(DATA_VOLJIN, SAY_OTHERS_LIKE_ME, 35s);
            Say(DATA_VOLJIN, SAY_BLOOD_OATH, 41s);
        }

        std::vector<ObjectGuid> _guards;
        std::vector<ObjectGuid> _sorcerers;
        std::vector<ObjectGuid> _runes;
        std::vector<ObjectGuid> _tablets;
        std::vector<ObjectGuid> _bodyguards;
        ObjectGuid _boatWithoutGun;

        bool _isSetUp = false;
        uint32 _stepTimer = StepInterval;
        uint32 _step = 0;                       // of the stage; not saved, the stage begins again after a restart
        uint32 _stepTime = 0;
        bool _isStepBegun = false;

        uint32 _point = 0;                      // of the way in the stage
        uint32 _walkTime = 0;
        bool _isWalking = false;
        bool _hasGreeted = false;
        bool _isBoatMoving = false;
        bool _isBoatHeldOnce = false;
        bool _hasRoofFallen = false;
        bool _wasFighting = false;
        uint32 _tabletsRead = 0;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_dagger_in_the_dark_InstanceMapScript(map);
    }
};

void AddSC_instance_dagger_in_the_dark()
{
    // The Darkspear Messenger at the Shrine of Two Moons, for everybody. The first row is the way out as well.
    DCPandaria::AddScenarioGuide({ NPC_DARKSPEAR_MESSENGER, MapDaggerInTheDark, 230,
        "Take us to Vol'jin. (Scenario \"Dagger in the Dark\", 1 to 3 players)", Camp,
        WorldLocation(870, 1595.6f, 923.2f, 424.1f, 0.06f), TEAM_HORDE });
    // General Nazgrim at Domination Point, for those who play the landfall (phase 8192)
    DCPandaria::AddScenarioGuide({ 67939, MapDaggerInTheDark, 230,
        "Take us to Vol'jin. (Scenario \"Dagger in the Dark\", 1 to 3 players)", Camp,
        WorldLocation(870, -1797.6f, 2461.2f, 26.4f, 0.52f), TEAM_HORDE });

    new instance_dagger_in_the_dark();
}
