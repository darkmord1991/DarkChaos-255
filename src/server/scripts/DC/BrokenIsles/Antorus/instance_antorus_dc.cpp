/*
 * Antorus, the Burning Throne - instance script
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/AntorusTheBurningThrone/instance_antorus.cpp at 9fa16d1ff).
 * LegionCore is GPL-2.0-or-later.
 *
 *   instance_antorus                   map 1712
 *
 * DC deltas vs LegionCore:
 *   * The raid is five places on one map, joined by portals, a teleport pod and a lift. Bots find none of these ways:
 *     they are brought after the players as soon as most of them have gone ahead, and in a raid of bots alone half a
 *     minute after the victory (Crossings).
 *   * Whoever enters after the first victories, and every ghost at the way in, is set down further in (Entrances).
 *   * Whoever falls off the platforms is brought back alive (Falls). Legion kills them first.
 *   * The door before Aggramar shuts only while he fights. In Legion's data it opens with his death, and the raid could
 *     never reach him.
 *   * Hasabel and Eonar can be fought in either order, all others in the order of the raid.
 *   * The chests of Eonar and of Argus are one object per difficulty. They appear with the victory and not again after
 *     a restart of the server.
 *   * The battle in the background (ships, dreadwings, soldiers who run to their death) and the talks on the way in
 *     are not ported.
 */

#include "GameObject.h"
#include "GameTime.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "TaskScheduler.h"
#include "antorus_dc.h"
#include <array>

using namespace Antorus;
using namespace DCAntorus;

namespace
{
DoorData const doorData[] =
{
    { GO_ROCK,               DATA_GAROTHI_WORLDBREAKER, DOOR_TYPE_PASSAGE },
    { GO_COMMAND_DOOR,       DATA_HIGH_COMMAND,         DOOR_TYPE_ROOM    },
    { GO_HASABEL_DOOR,       DATA_HASABEL,              DOOR_TYPE_ROOM    },
    { GO_EONAR_DOOR,         DATA_EONAR,                DOOR_TYPE_ROOM    },
    { GO_EONAR_DOOR_2,       DATA_EONAR,                DOOR_TYPE_ROOM    },
    { GO_ARCANE_BARRIER,     DATA_IMONAR,               DOOR_TYPE_PASSAGE },
    { GO_IMONAR_DOOR,        DATA_IMONAR,               DOOR_TYPE_PASSAGE },
    { GO_KINGAROTH_DOOR,     DATA_KINGAROTH,            DOOR_TYPE_ROOM    },
    { GO_VARIMATHRAS_DOOR_1, DATA_VARIMATHRAS,          DOOR_TYPE_ROOM    },
    { GO_VARIMATHRAS_DOOR_2, DATA_VARIMATHRAS,          DOOR_TYPE_PASSAGE },
    { GO_COVEN_DOOR_1,       DATA_VARIMATHRAS,          DOOR_TYPE_PASSAGE },
    { GO_COVEN_DOOR_2,       DATA_VARIMATHRAS,          DOOR_TYPE_PASSAGE },
    { GO_COVEN_DOOR_1,       DATA_COVEN,                DOOR_TYPE_ROOM    },
    { GO_COVEN_DOOR_2,       DATA_COVEN,                DOOR_TYPE_ROOM    },
    { GO_AGGRAMAR_DOOR,      DATA_AGGRAMAR,             DOOR_TYPE_ROOM    },
    { 0,                     0,                         DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { NPC_GAROTHI_WORLDBREAKER, DATA_GAROTHI_WORLDBREAKER },
    { NPC_FHARG,                DATA_FELHOUNDS            },
    { NPC_SHATUG,               DATA_SHATUG               },
    { NPC_HIGH_COMMAND,         DATA_HIGH_COMMAND         },
    { NPC_ADMIRAL_SVIRAX,       DATA_ADMIRAL_SVIRAX       },
    { NPC_ENGINEER_ISHKAR,      DATA_ENGINEER_ISHKAR      },
    { NPC_GENERAL_ERODUS,       DATA_GENERAL_ERODUS       },
    { NPC_HASABEL,              DATA_HASABEL              },
    { NPC_ESSENCE_OF_EONAR,     DATA_EONAR                },
    { NPC_IMONAR,               DATA_IMONAR               },
    { NPC_KINGAROTH,            DATA_KINGAROTH            },
    { NPC_VARIMATHRAS,          DATA_VARIMATHRAS          },
    { NPC_COVEN_OF_SHIVARRA,    DATA_COVEN                },
    { NPC_ASARA,                DATA_ASARA                },
    { NPC_NOURA,                DATA_NOURA                },
    { NPC_DIIMA,                DATA_DIIMA                },
    { NPC_AGGRAMAR,             DATA_AGGRAMAR             },
    { NPC_ARGUS,                DATA_ARGUS                },
    { 0,                        0                         }
};

ObjectData const gameObjectData[] =
{
    { GO_ELEVATOR,        DATA_ELEVATOR        },
    { GO_PORTAL_TO_EONAR, DATA_PORTAL_TO_EONAR },
    { GO_PARAXIS,         DATA_PARAXIS         },
    { 0,                  0                    }
};

constexpr uint32 Bosses(uint32 first, uint32 last)
{
    return (2u << last) - (1u << first);
}

uint32 const FirstFive          = Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_EONAR);
uint32 const UpToHighCommand    = Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_HIGH_COMMAND);

// The bosses that have to be dead before one can be fought.
uint32 const Required[EncounterCount] =
{
    0,
    Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_GAROTHI_WORLDBREAKER),
    Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_FELHOUNDS),
    UpToHighCommand,
    UpToHighCommand,
    FirstFive,
    Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_IMONAR),
    Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_KINGAROTH),
    Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_VARIMATHRAS),
    Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_COVEN),
    Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_AGGRAMAR)
};

Position const ArrivalPos       = { -3412.46f, 9527.83f, 7.56f, 0.23f };
Position const FarSidePos       = { -3086.26f, 10495.80f, -113.32f, 0.90f };
Position const LiftTopPos       = { -2853.80f, 10820.30f, 139.50f, 0.95f };
Position const HubPos           = { -3703.09f, -1587.67f, 634.63f, 1.57f };
Position const BeforeEonarPos   = { -4299.96f, -11165.00f, 770.48f, 0.20f };
Position const EonarGardenPos   = { -3909.02f, -10842.39f, 706.56f, 2.50f };
Position const CellDoorPos      = { -12634.00f, -2888.00f, 2440.60f, 1.57f };
Position const CovenDoorPos     = { -12580.00f, -2819.80f, 2476.00f, 3.14f };
Position const BehindCovenPos   = { -12634.00f, -2588.50f, 2498.62f, 1.57f };

// Where a raid that comes back starts: index = the first boss that still lives.
Position const Entrances[EncounterCount + 1] =
{
    ArrivalPos, EntrancePos, FarSidePos, HubPos, HubPos, ImonarPos, KingarothPos, ThronePos, ThronePos, BehindCovenPos,
    ArgusPos, ArgusPos
};
float const EntranceRadius      = 40.0f;

struct Box
{
    float MinX, MaxX, MinY, MaxY, MinZ, MaxZ;

    bool Contains(Position const& pos) const
    {
        return pos.GetPositionX() >= MinX && pos.GetPositionX() <= MaxX
            && pos.GetPositionY() >= MinY && pos.GetPositionY() <= MaxY
            && pos.GetPositionZ() >= MinZ && pos.GetPositionZ() <= MaxZ;
    }
};

// The places of the raid.
Box const Battlefield           = { -3700.0f, -2600.0f,   9300.0f,  11200.0f, -260.0f,  300.0f };
Box const HoundsRoom            = { -3420.0f, -3150.0f,  10060.0f,  10560.0f, -230.0f,  -90.0f };
Box const FarSide               = { -3140.0f, -2600.0f,  10340.0f,  11200.0f, -200.0f,  300.0f };
Box const LiftBottom            = { -2915.0f, -2840.0f,  10745.0f,  10830.0f, -130.0f,  -60.0f };
Box const CommandRoom           = { -2960.0f, -2700.0f,  10740.0f,  10980.0f,  120.0f,  220.0f };
Box const Nexus                 = { -4100.0f, -3300.0f,  -1900.0f,   -900.0f,  500.0f, 1100.0f };
Box const Elunaria              = { -4600.0f, -3400.0f, -11400.0f, -10100.0f,  500.0f, 1200.0f };
Box const SoulhuntersBridge     = { -10900.0f, -10250.0f, 8300.0f,   9200.0f, 1700.0f, 2100.0f };
Box const Forge                 = { -10900.0f, -10250.0f, 7700.0f,   8230.0f, 1700.0f, 2100.0f };
Box const Throne                = { -12900.0f, -12400.0f, -3700.0f, -2100.0f, 2350.0f, 2700.0f };
Box const UpperFloor            = { -12900.0f, -12400.0f, -3700.0f, -2885.0f, 2470.0f, 2700.0f };
Box const BeforeCell            = { -12700.0f, -12560.0f, -2930.0f, -2760.0f, 2400.0f, 2460.0f };
Box const Cell                  = { -12700.0f, -12560.0f, -2880.0f, -2760.0f, 2400.0f, 2460.0f };
Box const CovenRoom             = { -12700.0f, -12560.0f, -2880.0f, -2760.0f, 2470.0f, 2530.0f };
Box const SeatOfThePantheon     = { 2600.0f,    3150.0f, -4850.0f,  -4300.0f,  200.0f,  400.0f };

// Where the raid leaves a part of the map. The goal is the way in of the next part.
struct Crossing
{
    uint32 Done;                // these bosses are dead
    Box Behind;
    Box Beyond;
    Position const* Goal;
};
uint32 const CrossingAloneSeconds = 30;

Crossing const Crossings[] =
{
    { Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_FELHOUNDS),  HoundsRoom,        FarSide,           &FarSidePos     },
    { Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_FELHOUNDS),  LiftBottom,        CommandRoom,       &LiftTopPos     },
    { UpToHighCommand,                                    Battlefield,       Nexus,             &HubPos         },
    { Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_HASABEL),    Nexus,             Elunaria,          &BeforeEonarPos },
    // Back again, if a player wants to see Eonar before Hasabel. Bots alone never do.
    { Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_ARGUS),      Elunaria,          Nexus,             &HubPos         },
    { FirstFive,                                          Elunaria,          SoulhuntersBridge, &ImonarPos      },
    { FirstFive,                                          Nexus,             SoulhuntersBridge, &ImonarPos      },
    { Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_IMONAR),     SoulhuntersBridge, Forge,             &KingarothPos   },
    { Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_KINGAROTH),  Forge,             Throne,            &ThronePos      },
    // Down to Varimathras players jump; the leader of a raid of bots has a way of his own.
    { Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_ARGUS),      UpperFloor,        BeforeCell,        &CellDoorPos    },
    { Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_VARIMATHRAS), Cell,             CovenRoom,         &CovenDoorPos   },
    { Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_AGGRAMAR),   Throne,            SeatOfThePantheon, &ArgusPos       }
};

// From the end of the upper floor down to the cell of Varimathras, 55 yd. Whoever jumps there lands softly.
Box const CellJump              = { -12700.0f, -12560.0f, -2960.0f, -2860.0f, 2435.0f, 2500.0f };

// Whoever is in one of these has lost the ground under the feet.
struct Fall
{
    Box Area;
    uint32 Boss;                // while this one fights the first goal holds, else the second
    Position const* Goal;
    Position const* Otherwise;
};

Fall const Falls[] =
{
    { { -5500.0f, -2000.0f, 9000.0f, 11500.0f, -900.0f, -240.0f },
        DATA_FELHOUNDS, &EntrancePos, &EntrancePos },
    { { -4600.0f, -2900.0f, -2300.0f, -500.0f, 200.0f, 590.0f },
        DATA_HASABEL, &HasabelPos, &HubPos },
    { { -4700.0f, -3300.0f, -11600.0f, -10000.0f, 200.0f, 672.0f },
        DATA_EONAR, &EonarGardenPos, &EonarGardenPos },
    { { -11000.0f, -10200.0f, 8420.0f, 9300.0f, 1000.0f, 1820.0f },
        DATA_IMONAR, &ImonarPos, &ImonarPos },
    { { -11000.0f, -10200.0f, 7500.0f, 8420.0f, 1000.0f, 1835.0f },
        DATA_KINGAROTH, &KingarothPos, &KingarothPos },
    { { -13000.0f, -12200.0f, -3800.0f, -2600.0f, 1800.0f, 2400.0f },
        DATA_COVEN, &CovenDoorPos, &ThronePos },
    { { -13000.0f, -12200.0f, -2600.0f, -1900.0f, 1800.0f, 2470.0f },
        DATA_AGGRAMAR, &BehindCovenPos, &BehindCovenPos },
    { { 2400.0f, 3300.0f, -5100.0f, -4100.0f, -100.0f, 270.0f },
        DATA_ARGUS, &ArgusPos, &ArgusPos }
};

// The army of the Light comes after the raid: who stands in one of these is seen once the bosses are dead.
struct Rearguard
{
    uint32 Done;
    Position Center;
    float Radius;
    float MinZ, MaxZ;
};

Rearguard const Rearguards[] =
{
    { Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_GAROTHI_WORLDBREAKER), { -3296.24f, 9763.55f, 0.0f }, 50.0f,
        -120.0f, 0.0f },
    { Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_FELHOUNDS), { -3293.42f, 10340.64f, 0.0f }, 25.0f, -200.0f, 0.0f },
    { Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_FELHOUNDS), { -3186.41f, 10345.27f, 0.0f }, 25.0f, -200.0f, 0.0f },
    { FirstFive, { -3430.0f, 10165.0f, 0.0f }, 120.0f, -200.0f, -133.0f },
    { Bosses(DATA_GAROTHI_WORLDBREAKER, DATA_KINGAROTH), { -10575.48f, 8211.12f, 0.0f }, 10.0f, 1850.0f, 1890.0f }
};

// They come to the Burning Throne when Aggramar has fallen. Magni shows the way to Argus.
struct Guest
{
    uint32 Entry;
    Position Place;
};

Guest const ThroneGuests[] =
{
    { NPC_MAGNI_THRONE, { -12646.00f, -2292.10f, 2514.26f, 1.44f } },
    { 129876,           { -12639.39f, -2293.25f, 2514.26f, 1.50f } },       // Grand Artificer Romuul
    { 125683,           { -12630.38f, -2293.25f, 2514.26f, 1.60f } },       // Illidan Stormrage
    { 125682,           { -12621.95f, -2293.79f, 2514.26f, 1.66f } }        // Prophet Velen
};

Position const EonarChestPos    = { -3968.91f, -10754.70f, 696.66f, 5.58f };
Position const ArgusChestPos    = { 2867.12f, -4567.54f, 292.00f, 3.14f };

// A chest and its copies: 10, 25, 10 heroic, 25 heroic (d_raid.py).
uint32 const ChestOfDifficulty[4] = { 0, 1400000, 1500000, 1600000 };

// Nobody carries a state of the fights out of the raid. All of its spells have ids of patch 7.3, heroic + 300,000.
bool IsRaidSpell(uint32 spellId)
{
    uint32 const id = spellId > 500000 ? spellId - 300000 : spellId;
    return (id >= 243000 && id < 262000) || spellId == 22650;
}
}

class instance_antorus : public InstanceMapScript
{
public:
    instance_antorus() : InstanceMapScript(AntorusScriptName, MapAntorus) { }

    struct instance_antorus_InstanceMapScript : public InstanceScript
    {
        instance_antorus_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);

            scheduler.Schedule(1s, [this](TaskContext context)
            {
                WatchPlayers();
                context.Repeat(1s);
            });
        }

        void Update(uint32 diff) override
        {
            InstanceScript::Update(diff);

            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->IsInWorld() && player->IsFalling() && CellJump.Contains(player->GetPosition()))
                        player->GetMovementMgr().SetFallInformation(uint32(GameTime::GetGameTime().count()),
                            player->GetPositionZ());
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);
            RemoveRaidStates(player);
            if (player->IsGameMaster() || !player->IsWithinDist3d(&ArrivalPos, EntranceRadius) || !GetEntrance())
                return;

            // The player is not in the map's lists yet, so the step in waits for the next update.
            scheduler.Schedule(1s, [this, guid = player->GetGUID()](TaskContext const& /*context*/)
            {
                if (Player* entered = ObjectAccessor::GetPlayer(instance, guid))
                    if (entered->IsWithinDist3d(&ArrivalPos, EntranceRadius))
                        BringTo(entered, Entrances[GetEntrance()]);
            });
        }

        void OnPlayerLeave(Player* player) override
        {
            InstanceScript::OnPlayerLeave(player);
            RemoveRaidStates(player);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);
            if (creature->IsSummon() || creature->GetFactionTemplateEntry()->IsHostileToPlayers())
                return;

            for (std::size_t i = 0; i < std::size(Rearguards); ++i)
            {
                Rearguard const& group = Rearguards[i];
                if (!creature->IsWithinDist2d(&group.Center, group.Radius) || creature->GetPositionZ() < group.MinZ
                    || creature->GetPositionZ() > group.MaxZ)
                    continue;

                _rearguards[i].push_back(creature->GetGUID());
                SetShown(creature, AreDone(group.Done));
                break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);
            uint32 const entry = go->GetEntry();
            // The script opens every door, none answers to a click.
            if (go->GetGoType() == GAMEOBJECT_TYPE_DOOR)
                go->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);

            if (entry >= GO_TORMENT_FIRST && entry <= GO_TORMENT_LAST)
                _torments.push_back(go->GetGUID());
            else if (entry == GO_PORTAL_TO_EONAR && !IsBossDone(DATA_HIGH_COMMAND))
                go->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
            else if (entry == GO_PARAXIS && IsBossDone(DATA_EONAR))
                go->SetPhaseMask(HiddenPhase, true);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (state != DONE)
                return true;

            for (std::size_t i = 0; i < std::size(Rearguards); ++i)
                if (AreDone(Rearguards[i].Done))
                    for (ObjectGuid const& guid : _rearguards[i])
                        if (Creature* creature = instance->GetCreature(guid))
                            SetShown(creature, true);

            switch (type)
            {
                case DATA_HIGH_COMMAND:
                    if (GameObject* portal = FindObject(this, DATA_PORTAL_TO_EONAR))
                        portal->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
                    break;
                case DATA_EONAR:
                    if (GameObject* paraxis = FindObject(this, DATA_PARAXIS))
                        paraxis->SetPhaseMask(HiddenPhase, true);
                    PlaceChest(GO_EONAR_CHEST, EonarChestPos);
                    break;
                case DATA_ARGUS:
                    PlaceChest(GO_ARGUS_CHEST, ArgusChestPos);
                    break;
                default:
                    break;
            }

            return true;
        }

        bool CheckRequiredBosses(uint32 bossId, Player const* player) const override
        {
            return _SkipCheckRequiredBosses(player) || bossId >= EncounterCount || AreDone(Required[bossId]);
        }

        // The torment that burns around Varimathras' cell: its fires go up and come down again after ten seconds.
        void SetData(uint32 type, uint32 data) override
        {
            if (type != DATA_TORMENT)
                return;

            ShowTorments(data != 5);
            if (data != 5)
                scheduler.Schedule(10s, [this](TaskContext const& /*context*/) { ShowTorments(false); });
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_WAY_TO_IMONAR)
                return AreDone(FirstFive) ? DONE : NOT_STARTED;

            return 0;
        }

    private:
        bool AreDone(uint32 bosses) const
        {
            for (uint32 i = 0; i < EncounterCount; ++i)
                if ((bosses & (1 << i)) && GetBossState(i) != DONE)
                    return false;

            return true;
        }

        static void RemoveRaidStates(Player* player)
        {
            player->RemoveAppliedAuras([](AuraApplication const* application)
            {
                return IsRaidSpell(application->GetBase()->GetId());
            });
        }

        void ShowTorments(bool shown)
        {
            for (ObjectGuid const& guid : _torments)
                HandleGameObject(guid, shown);
        }

        void PlaceChest(uint32 entry, Position const& place)
        {
            uint32 const mode = std::min<uint32>(instance->GetDifficulty(), 3);
            instance->SummonGameObject(entry + ChestOfDifficulty[mode], place, 0.0f, 0.0f,
                std::sin(place.GetOrientation() / 2.0f), std::cos(place.GetOrientation() / 2.0f), 7 * DAY);
        }

        // The first boss that still lives.
        uint32 GetEntrance() const
        {
            uint32 done = 0;
            while (done < EncounterCount && IsBossDone(done))
                ++done;

            return done;
        }

        void WatchPlayers()
        {
            for (std::size_t i = 0; i < std::size(Crossings); ++i)
                WatchCrossing(i);

            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || !player->IsInWorld() || player->IsGameMaster() ||
                    player->GetMovementMgr().IsBeingTeleported())
                    continue;

                WatchFall(player);

                // A ghost wakes at the way in, far from the body.
                if (!player->IsAlive() && player->HasPlayerFlag(PLAYER_FLAGS_GHOST) && GetEntrance()
                    && player->IsWithinDist3d(&ArrivalPos, 2.0f * EntranceRadius))
                    BringTo(player, Entrances[GetEntrance()]);

                if (!_areGuestsHere && IsBossDone(DATA_AGGRAMAR) && Throne.Contains(player->GetPosition()))
                    PlaceGuests();
            }
        }

        void PlaceGuests()
        {
            _areGuestsHere = true;
            for (Guest const& guest : ThroneGuests)
                instance->SummonCreature(guest.Entry, guest.Place);
        }

        // The dead as well: a body nobody can reach cannot be brought back to life.
        void WatchFall(Player* player)
        {
            for (Fall const& fall : Falls)
                if (fall.Area.Contains(player->GetPosition()))
                {
                    BringTo(player, GetBossState(fall.Boss) == IN_PROGRESS ? *fall.Goal : *fall.Otherwise);
                    return;
                }
        }

        void WatchCrossing(std::size_t index)
        {
            Crossing const& crossing = Crossings[index];
            std::vector<Player*> left;
            uint32 playersBeyond = 0;
            uint32 playersBehind = 0;
            bool isPlayerHere = false;
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || !player->IsInWorld() || player->IsGameMaster() ||
                    player->GetMovementMgr().IsBeingTeleported())
                    continue;

                bool const isBehind = crossing.Behind.Contains(player->GetPosition())
                    && !crossing.Beyond.Contains(player->GetPosition());
                if (!IsBot(player))
                {
                    isPlayerHere = true;
                    if (player->IsAlive() && crossing.Beyond.Contains(player->GetPosition()))
                        ++playersBeyond;
                    else if (player->IsAlive() && isBehind)
                        ++playersBehind;
                }

                if (isBehind)
                    left.push_back(player);
            }

            // Bots alone go when the place is won, and get the time to look at the loot first. With players they stay
            // where most of them are, whatever is dead.
            bool const isTime = isPlayerHere ? playersBeyond > playersBehind
                : AreDone(crossing.Done) && !IsEncounterInProgress();
            if (left.empty() || !isTime)
            {
                _aloneSeconds[index] = 0;
                return;
            }

            if (!isPlayerHere && ++_aloneSeconds[index] < CrossingAloneSeconds)
                return;

            for (Player* player : left)
            {
                if (player->IsAlive())
                {
                    if (IsBot(player) && !player->IsInCombat())
                        BringTo(player, *crossing.Goal);
                }
                // Only bodies: a released ghost finds its way.
                else if (!playersBehind && !player->HasPlayerFlag(PLAYER_FLAGS_GHOST))
                    BringTo(player, *crossing.Goal);
            }
        }

        std::array<GuidVector, std::size(Rearguards)> _rearguards;
        std::array<uint32, std::size(Crossings)> _aloneSeconds = { };
        GuidVector _torments;
        bool _areGuestsHere = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_antorus_InstanceMapScript(map);
    }
};

void AddSC_instance_antorus_dc()
{
    new instance_antorus();
}
