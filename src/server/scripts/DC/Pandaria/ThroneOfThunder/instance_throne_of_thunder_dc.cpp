/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for
 * more details.
 *
 * You should have received a copy of the GNU Affero General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * Throne of Thunder (map 1098) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/ThroneOfThunder/instance_throne_of_thunder.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_throne_of_thunder         map 1098
 *
 * DC deltas vs LoA:
 *   * No Raid Finder quarters, Determination, world states of achievements or cinematics.
 *   * Doors and objects are registered in tables; the fights ask for them by the DATA_ numbers of the header.
 *   * MoP let players click some doors open. Bots cannot do that, so the script opens every door by itself and no door
 *     answers to a click: the one before Horridon hangs on Draz'kil's death, the one before the bridge on the council.
 *   * The events between the bosses lie in the persistent data. All thirteen bosses have a slot.
 *   * MoP's area triggers that start a scene are boxes in a table (IntroZones), watched once a second. The same watch
 *     brings back who falls off a way (FallZones) and takes players on where the way is a jump (Passages).
 *   * Bosses go in the order of the raid. LoA had that check, but commented it out.
 *   * Whoever enters after the first victories is set down further in, as in LoA, but only at the way in, so that a
 *     login or a summon never moves anyone.
 *   * A player who leaves loses every state of the fights that must not go along (RaidStates).
 */

#include "Creature.h"
#include "GameObject.h"
#include "GameTime.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include "throne_of_thunder_dc.h"
#include <unordered_map>
#include <vector>

using namespace ThroneOfThunder;

namespace
{
DoorData const doorData[] =
{
    { GO_JINROKH_ENTRANCE,    DATA_JINROKH,           DOOR_TYPE_ROOM       },
    { GO_JINROKH_EXIT,        DATA_JINROKH,           DOOR_TYPE_PASSAGE    },
    { GO_HORRIDON_EXIT,       DATA_HORRIDON,          DOOR_TYPE_PASSAGE    },
    { GO_COUNCIL_ENTRANCE_1,  DATA_COUNCIL_OF_ELDERS, DOOR_TYPE_ROOM       },
    { GO_COUNCIL_ENTRANCE_2,  DATA_COUNCIL_OF_ELDERS, DOOR_TYPE_ROOM       },
    { GO_COUNCIL_EXIT,        DATA_COUNCIL_OF_ELDERS, DOOR_TYPE_PASSAGE    },
    { GO_BRIDGE_DOOR,         DATA_COUNCIL_OF_ELDERS, DOOR_TYPE_PASSAGE    },
    { GO_TORTOS_EXIT,         DATA_TORTOS,            DOOR_TYPE_PASSAGE    },
    { GO_MEGAERA_EXIT,        DATA_MEGAERA,           DOOR_TYPE_PASSAGE    },
    { GO_JI_KUN_EXIT,         DATA_JI_KUN,            DOOR_TYPE_PASSAGE    },
    { GO_DURUMU_ENTRANCE,     DATA_DURUMU,            DOOR_TYPE_SPAWN_HOLE },
    { GO_DURUMU_GRATE_EXIT,   DATA_DURUMU,            DOOR_TYPE_SPAWN_HOLE },
    { GO_DURUMU_EXIT,         DATA_DURUMU,            DOOR_TYPE_PASSAGE    },
    { GO_DURUMU_WALL,         DATA_DURUMU,            DOOR_TYPE_PASSAGE    },
    { GO_PRIMORDIUS_ENTRANCE, DATA_PRIMORDIUS,        DOOR_TYPE_ROOM       },
    { GO_PRIMORDIUS_EXIT,     DATA_PRIMORDIUS,        DOOR_TYPE_PASSAGE    },
    { GO_ANIMUS_ENTRANCE,     DATA_PRIMORDIUS,        DOOR_TYPE_PASSAGE    },
    { GO_ANIMUS_ENTRANCE,     DATA_DARK_ANIMUS,       DOOR_TYPE_ROOM       },
    { GO_ANIMUS_EXIT,         DATA_DARK_ANIMUS,       DOOR_TYPE_PASSAGE    },
    { GO_IRON_QON_SEWER_GATE, DATA_DARK_ANIMUS,       DOOR_TYPE_PASSAGE    },
    { GO_IRON_QON_SEWER_GATE, DATA_IRON_QON,          DOOR_TYPE_ROOM       },
    { GO_IRON_QON_ENTRANCE,   DATA_IRON_QON,          DOOR_TYPE_ROOM       },
    { GO_IRON_QON_EXIT_1,     DATA_IRON_QON,          DOOR_TYPE_PASSAGE    },
    { GO_IRON_QON_EXIT_2,     DATA_IRON_QON,          DOOR_TYPE_PASSAGE    },
    { GO_IRON_QON_EXIT_3,     DATA_IRON_QON,          DOOR_TYPE_PASSAGE    },
    { GO_CONSORTS_ENTRANCE,   DATA_TWIN_CONSORTS,     DOOR_TYPE_ROOM       },
    { GO_CONSORTS_EXIT_1,     DATA_TWIN_CONSORTS,     DOOR_TYPE_PASSAGE    },
    { GO_CONSORTS_EXIT_2,     DATA_TWIN_CONSORTS,     DOOR_TYPE_PASSAGE    },
    { GO_CONSORTS_EXIT_3,     DATA_TWIN_CONSORTS,     DOOR_TYPE_PASSAGE    },
    { GO_RA_DEN_DOOR_1,       DATA_LEI_SHEN,          DOOR_TYPE_PASSAGE    },
    { GO_RA_DEN_DOOR_1,       DATA_RA_DEN,            DOOR_TYPE_ROOM       },
    { GO_RA_DEN_DOOR_2,       DATA_LEI_SHEN,          DOOR_TYPE_PASSAGE    },
    { GO_RA_DEN_DOOR_2,       DATA_RA_DEN,            DOOR_TYPE_ROOM       },
    { 0,                      0,                      DOOR_TYPE_ROOM       }
};

ObjectData const creatureData[] =
{
    { NPC_JINROKH,               DATA_JINROKH               },
    { NPC_HORRIDON,              DATA_HORRIDON              },
    { NPC_GARAJAL,               DATA_COUNCIL_OF_ELDERS     },
    { NPC_TORTOS,                DATA_TORTOS                },
    { NPC_MEGAERA,               DATA_MEGAERA               },
    { NPC_JI_KUN,                DATA_JI_KUN                },
    { NPC_DURUMU,                DATA_DURUMU                },
    { NPC_PRIMORDIUS,            DATA_PRIMORDIUS            },
    { NPC_DARK_ANIMUS,           DATA_DARK_ANIMUS           },
    { NPC_IRON_QON,              DATA_IRON_QON              },
    { NPC_SUEN,                  DATA_TWIN_CONSORTS         },
    { NPC_LEI_SHEN,              DATA_LEI_SHEN              },
    { NPC_RA_DEN,                DATA_RA_DEN                },
    { NPC_WAR_GOD_JALAK,         DATA_JALAK                 },
    { NPC_KAZRAJIN,              DATA_KAZRAJIN              },
    { NPC_SUL,                   DATA_SUL                   },
    { NPC_MALAKK,                DATA_MALAKK                },
    { NPC_MARLI,                 DATA_MARLI                 },
    { NPC_GARAJALS_SOUL,         DATA_GARAJALS_SOUL         },
    { NPC_LEI_SHEN_TRIGGER,      DATA_LEI_SHEN_TRIGGER      },
    { NPC_EXIT_CHAMBER,          DATA_EXIT_CHAMBER          },
    { NPC_LULIN,                 DATA_LULIN                 },
    { NPC_ROSHAK,                DATA_ROSHAK                },
    { NPC_QUETZAL,               DATA_QUETZAL               },
    { NPC_DAMREN,                DATA_DAMREN                },
    { NPC_ANIMA_ORB,             DATA_ANIMA_ORB             },
    { NPC_RUSHING_WINDS_CONTROL, DATA_RUSHING_WINDS         },
    { NPC_FADED_IMAGE_XUEN,      DATA_FADED_XUEN            },
    { NPC_FADED_IMAGE_CHI_JI,    DATA_FADED_CHI_JI          },
    { NPC_FADED_IMAGE_NIUZAO,    DATA_FADED_NIUZAO          },
    { NPC_FADED_IMAGE_YULON,     DATA_FADED_YULON           },
    { NPC_STATIC_SHOCK_CONDUIT,  DATA_STATIC_SHOCK_CONDUIT  },
    { NPC_DIFFUSION_CONDUIT,     DATA_DIFFUSION_CONDUIT     },
    { NPC_OVERCHARGE_CONDUIT,    DATA_OVERCHARGE_CONDUIT    },
    { NPC_BOUNCING_BOLT_CONDUIT, DATA_BOUNCING_BOLT_CONDUIT },
    { 0,                         0                          }
};

ObjectData const gameObjectData[] =
{
    { GO_JINROKH_APPROACH,     DATA_DOOR_JINROKH          },
    { GO_HORRIDON_ENTRANCE,    DATA_DOOR_HORRIDON         },
    { GO_COUNCIL_APPROACH_1,   DATA_DOOR_COUNCIL_1        },
    { GO_COUNCIL_APPROACH_2,   DATA_DOOR_COUNCIL_2        },
    { GO_TRIBAL_DOOR_FARRAKI,  DATA_TRIBAL_DOOR_FARRAKI   },
    { GO_TRIBAL_DOOR_GURUBASHI, DATA_TRIBAL_DOOR_GURUBASHI },
    { GO_TRIBAL_DOOR_DRAKKARI, DATA_TRIBAL_DOOR_DRAKKARI  },
    { GO_TRIBAL_DOOR_AMANI,    DATA_TRIBAL_DOOR_AMANI     },
    { GO_HORRIDON_GATE,        DATA_HORRIDON_GATE         },
    { GO_MOGU_STATUE_1,        DATA_MOGU_STATUE_1         },
    { GO_MOGU_STATUE_2,        DATA_MOGU_STATUE_2         },
    { GO_MOGU_STATUE_3,        DATA_MOGU_STATUE_3         },
    { GO_MOGU_STATUE_4,        DATA_MOGU_STATUE_4         },
    { GO_TORTOS_BRIDGE,        DATA_TORTOS_BRIDGE         },
    { GO_TORTOS_COLLISION,     DATA_TORTOS_COLLISION      },
    { GO_CHARGING_STATION,     DATA_CHARGING_STATION      },
    { GO_DISC_COLLISION,       DATA_DISC_COLLISION        },
    { GO_NORTH_PILLAR,         DATA_PILLAR_NORTH          },
    { GO_EAST_PILLAR,          DATA_PILLAR_EAST           },
    { GO_SOUTH_PILLAR,         DATA_PILLAR_SOUTH          },
    { GO_WEST_PILLAR,          DATA_PILLAR_WEST           },
    { GO_SW_WINDOW,            DATA_WINDOW_SW             },
    { GO_NW_WINDOW,            DATA_WINDOW_NW             },
    { GO_SE_WINDOW,            DATA_WINDOW_SE             },
    { GO_NE_WINDOW,            DATA_WINDOW_NE             },
    { GO_WIND_FX_NE,           DATA_WIND_FX_NE            },
    { GO_WIND_FX_SE,           DATA_WIND_FX_SE            },
    { GO_WIND_FX_SW,           DATA_WIND_FX_SW            },
    { GO_WIND_FX_NW,           DATA_WIND_FX_NW            },
    { GO_FLOOR_FX_SOUTH,       DATA_FLOOR_FX_SOUTH        },
    { GO_FLOOR_FX_NORTH,       DATA_FLOOR_FX_NORTH        },
    { GO_FLOOR_FX_WEST,        DATA_FLOOR_FX_WEST         },
    { GO_FLOOR_FX_EAST,        DATA_FLOOR_FX_EAST         },
    // One of them for each difficulty
    { GO_MEGAERA_CHEST,           DATA_MEGAERA_CHEST      },
    { GO_MEGAERA_CHEST_25,        DATA_MEGAERA_CHEST      },
    { GO_MEGAERA_CHEST_HEROIC,    DATA_MEGAERA_CHEST      },
    { GO_MEGAERA_CHEST_HEROIC_25, DATA_MEGAERA_CHEST      },
    { GO_PAD_BALCONY,          DATA_PAD_BALCONY           },
    { GO_PAD_PLATFORM,         DATA_PAD_PLATFORM          },
    { 0,                       0                          }
};

// Where a raid that comes back starts: index = number of the last boss it has beaten + 1.
Position const Entrances[EncounterCount] =
{
    { 5892.08f, 6615.74f, 106.109f,  4.687f },      // the way in
    { 5855.56f, 6263.36f, 124.034f,  3.149f },      // Jin'rokh's hall
    { 5518.97f, 5753.58f, 130.041f,  6.281f },      // Horridon's arena
    { 6046.07f, 5403.06f, 136.087f,  4.702f },      // the council's ring
    { 6042.37f, 5084.21f, -43.377f,  4.685f },      // under the bridge
    { 6244.06f, 4499.00f, -189.943f, 3.996f },      // behind Megaera
    { 6061.84f, 4443.76f, -12.120f,  2.072f },      // behind Ji-Kun
    { 5803.96f, 4512.60f, -6.276f,   3.136f },      // behind Durumu
    { 5592.28f, 4526.03f, 55.760f,   1.565f },      // before Primordius' hall
    { 5790.03f, 4766.43f, 77.611f,   2.621f },      // behind the Dark Animus
    { 6045.63f, 4835.95f, 148.780f,  4.702f },      // before Iron Qon
    { 6230.33f, 4297.56f, 146.472f,  3.960f },      // the Twin Consorts' hall
    { 6230.33f, 4297.56f, 146.472f,  3.960f }       // the same after Lei Shen
};
float const EntranceRadius = 40.0f;

Position const MegaeraIsland = { 6400.00f, 4535.00f, -209.18f, 5.60f };

// On Ji-Kun's platform, below the ledge one jumps from
Position const JiKunLanding = { 6121.00f, 4294.50f, -31.60f, 0.77f };

// At the foot of the last ramp before Ji-Kun
Position const SewerRamp = { 5992.00f, 4238.00f, -36.20f, 5.20f };

// In Durumu's room, behind the grate one comes over
Position const DurumuRoom = { 5945.00f, 4512.60f, -6.276f, 3.142f };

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

// A living player in the box sends ACTION_START_INTRO to the creature, again and again, until its event is DONE. The
// boss before it has to be beaten. The creature sees to it that it starts once only.
struct IntroZone
{
    uint32 Creature;
    uint32 Event;
    uint32 RequiredBoss;
    Box Area;
    Box Bots = {};              // for a raid of bots only
};

IntroZone const IntroZones[] =
{
    // Area triggers 8870, 8986 and 8937
    { DATA_JALAK,             DATA_HORRIDON_INTRO, DATA_JINROKH,
        { 5354.0f, 5511.0f, 5820.0f, 5854.0f, 120.0f, 145.0f } },
    { DATA_COUNCIL_OF_ELDERS, DATA_COUNCIL_INTRO,  DATA_HORRIDON,
        { 6036.0f, 6058.0f, 5480.0f, 5648.0f, 120.0f, 145.0f } },
    // Bots stop where the bridge begins: they find no way over it.
    { DATA_LEI_SHEN_TRIGGER,  DATA_TORTOS_EVENT,   DATA_COUNCIL_OF_ELDERS,
        { 6028.0f, 6064.0f, 5040.0f, 5182.0f, 135.0f, 170.0f },
        { 6028.0f, 6064.0f, 5040.0f, 5225.0f, 135.0f, 170.0f } },
    { DATA_PRIMORDIUS,        DATA_PRIMORDIUS_EVENT, DATA_DURUMU,
        { 5528.0f, 5658.0f, 4589.0f, 4719.0f, 45.0f, 70.0f } }
};

// Who falls below a way without solid ground under it is brought back: to the goal, or to the last safe place he had
// in the area above.
struct FallZone
{
    Box Area;
    float SafeAbove;            // from this height on a place on solid ground is kept as the last safe one
    Position const* Goal;       // nullptr: the last safe place
    uint32 Event;               // only once this event is DONE, 0 = always
};

FallZone const FallZones[] =
{
    // The ghosts' bridge between Jin'rokh and Horridon.
    { { 5340.0f, 5800.0f, 5940.0f, 6350.0f, -450.0f, 95.0f }, 105.0f, nullptr,                      0                 },
    // The shaft under the destroyed bridge.
    { { 5995.0f, 6095.0f, 5005.0f, 5195.0f, -35.0f, 140.0f }, 200.0f, &Entrances[DATA_TORTOS + 1],  DATA_TORTOS_EVENT },
    // The lake around Megaera's island (area triggers 8943, 8944, 8953 and 8954).
    { { 6290.0f, 6580.0f, 4370.0f, 4690.0f, -420.0f, -211.5f }, 0.0f, &MegaeraIsland,               0                 },
    // The pit under Ji-Kun (area trigger 8848).
    { { 6018.0f, 6268.0f, 4189.0f, 4440.0f, -250.0f, -128.0f }, 0.0f, &JiKunLanding,                0                 },
    // The pit under Durumu's grates (area trigger 8936).
    { { 5786.0f, 6006.0f, 4402.0f, 4622.0f, -70.0f, -18.0f }, 0.0f, &DurumuRoom,                    0                 }
};

// Between Ji-Kun's platform and the bottom of the pit there are only nests. The dead and the bots cannot get out of
// them, so they are brought back as well. The way to her runs along the wall, further out.
Position const JiKunCenter  = { 6147.18f, 4318.77f, -31.86f, 0.23f };
float const JiKunPitRadius  = 100.0f;
float const JiKunPitTop     = -40.0f;
float const JiKunPitBottom  = -140.0f;

// Her whole hall. Nobody is hurt by a fall in it (MoP: 139265), and nobody flies out of it.
Box const JiKunHall         = { 5990.0f, 6300.0f, 4170.0f, 4465.0f, -250.0f, 160.0f };
uint32 const JiKunWings[]   = { 133755, 134339, 140013, 140014 };

// Where the way goes on with a jump or a flight in MoP: who enters the box is set down at the goal. Bots take neither,
// so they follow from the larger box as soon as a player is at the goal, or if there are only bots in the raid.
struct Passage
{
    uint32 Event;               // only once this event is DONE, 0 = always
    Box Area;
    Position const* Goal;
    Box Bots;
};
float const PassageGoalRadius = 60.0f;

// So long the bots stay in the hall of a dead boss: for his loot, and to bring their dead back to life.
Seconds const TimeForTheLoot = 25s;

// The first one that fits counts.
Passage const Passages[] =
{
    // The stump of the bridge, for those who come after it has fallen (area trigger 8937).
    { DATA_TORTOS_EVENT, { 6028.0f, 6064.0f, 5100.0f, 5180.0f, 140.0f, 170.0f }, &Entrances[DATA_TORTOS + 1],
        { 5995.0f, 6095.0f, 5100.0f, 5235.0f, 140.0f, 170.0f } },
    // The basin under the ramp before Ji-Kun: a player jumps out of it, a bot finds no way. For bots only.
    { 0,                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },                 &SewerRamp,
        { 5971.0f, 6016.0f, 4183.0f, 4225.5f, -37.0f, -31.9f } },
    // The ledge over Ji-Kun's platform (creature 69885), after her death straight on to the way out.
    { DATA_JI_KUN_EVENT, { 6089.0f, 6101.0f, 4222.0f, 4235.0f, -14.0f, 0.0f },   &Entrances[DATA_JI_KUN + 1],
        { 6055.0f, 6115.0f, 4185.0f, 4240.0f, -18.0f, 0.0f } },
    { 0,                 { 6089.0f, 6101.0f, 4222.0f, 4235.0f, -14.0f, 0.0f },   &JiKunLanding,
        { 6055.0f, 6115.0f, 4185.0f, 4240.0f, -18.0f, 0.0f } },
    // Off her platform to the way out, for those who do not take one of the feathers.
    { DATA_JI_KUN_EVENT, { 6106.0f, 6116.0f, 4314.0f, 4324.0f, -34.0f, -25.0f }, &Entrances[DATA_JI_KUN + 1],
        { 6095.0f, 6200.0f, 4265.0f, 4372.0f, -36.0f, -20.0f } },
    // Durumu's two grates, for bots only: into his room, and out of it when he is dead.
    { 0,                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },                 &DurumuRoom,
        { 5960.0f, 6016.0f, 4478.0f, 4547.0f, -12.0f, 5.0f } },
    { DATA_DURUMU_EVENT, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },                 &Entrances[DATA_DURUMU + 1],
        { 5830.0f, 5962.0f, 4447.0f, 4578.0f, -12.0f, 5.0f } }
};

// States of the fights nobody may carry out of the raid.
uint32 const RaidStates[] =
{
    136889,     // auras of area triggers that LoA takes off as well
    140208,
    137176,
    134821,
    135153,
    138372,
    // Jin'rokh
    137161, 137162, 137371, 137422, 137507, 138002, 138006, 138349, 138470, 138732,
    // Horridon
    136512, 136573, 136587, 136654, 136670, 136708, 136710, 136719, 136767, 137433, 137442, 137443, 137444,
    // Council of Elders
    136857, 136860, 136878, 136903, 136910, 136922, 136926, 136992, 137084, 137085, 137359, 137579, 137641, 137650,
    // Tortos
    134011, 134030, 134920, 136431, 137633, 137648, 140701,
    // Megaera
    137731, 139822, 139840, 139843, 139844, 139857, 139909, 139922, 139993, 140179,
    // Ji-Kun
    133755, 134256, 134339, 134366, 138309, 140013, 140014, 140092, 140741,
    // Between the bosses
    112844, 134415, 139470, 139900, 140629,
    // Durumu
    133597, 133598, 133677, 133732, 133738, 133767, 133768, 133798, 134626, 134755, 136932, 137727, 139202, 139204,
    // Primordius
    136050, 136180, 136181, 136182, 136183, 136184, 136185, 136186, 136187, 136228, 137000, 140546,
    // The Dark Animus
    136962, 138569, 138609, 138659, 138691, 138978,
    // Iron Qon
    134647, 134691, 135145, 135147, 136192, 136193, 136260, 136261, 136577, 136591, 136615, 136892, 137664, 137668,
    137669,
    // Between these bosses
    122962, 139310, 139314, 139317,
    // Twin Consorts
    136722, 137341, 137360, 137382, 137408, 137440, 138189, 138254, 138264, 138267, 138300, 138306, 138855, 139041,
    // Lei Shen
    134912, 134916, 135695, 136295, 136326, 136478, 136914, 137446, 139011, 140210,
    // Ra-den
    138288, 138294, 138295, 138297, 138329, 138333, 139318
};
}

class instance_throne_of_thunder : public InstanceMapScript
{
public:
    instance_throne_of_thunder() : InstanceMapScript(ToTScriptName, MapThroneOfThunder) { }

    struct instance_throne_of_thunder_InstanceMapScript : public InstanceScript
    {
        instance_throne_of_thunder_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSIST_DATA_COUNT);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);

            scheduler.Schedule(1s, [this](TaskContext context)
            {
                WatchPlayers();
                context.Repeat(1s);
            });
            scheduler.Schedule(1s, [this](TaskContext context)
            {
                SoftenFalls();
                context.Repeat(250ms);
            });
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);

            // After a crash the states of the last fight are still in the character's save.
            RemoveRaidStates(player);

            if (player->IsGameMaster() || !player->IsWithinDist3d(&Entrances[0], EntranceRadius))
                return;

            uint32 const entrance = GetEntrance();
            if (!entrance)
                return;

            // The player is not in the map's lists yet, so the step in waits for the next update.
            ObjectGuid const guid = player->GetGUID();
            scheduler.Schedule(1s, [this, guid, entrance](TaskContext const& /*context*/)
            {
                if (Player* entered = ObjectAccessor::GetPlayer(instance, guid))
                    if (entered->IsWithinDist3d(&Entrances[0], EntranceRadius))
                        SetDown(entered, Entrances[entrance]);
            });
        }

        void OnPlayerLeave(Player* player) override
        {
            InstanceScript::OnPlayerLeave(player);

            RemoveRaidStates(player);
            _safePlaces.erase(player->GetGUID());
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_CONSORTS_CONTROLLER:
                    // Five of them stand around; the one over the Twin Consorts' hall is meant.
                    if (creature->GetPositionZ() > 150.0f)
                        _consortsController = creature->GetGUID();
                    break;
                default:
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            // No door of the raid answers to a click.
            if (go->GetGoType() == GAMEOBJECT_TYPE_DOOR)
                go->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);

            // The object is not in the map's store yet, so it is handed over instead of looked up.
            switch (go->GetEntry())
            {
                case GO_JINROKH_APPROACH:
                    HandleGameObject(ObjectGuid::Empty, GetData(DATA_JINROKH_EVENT) == DONE, go);
                    break;
                case GO_HORRIDON_ENTRANCE:
                    HandleGameObject(ObjectGuid::Empty, IsHorridonDoorOpen(), go);
                    break;
                case GO_COUNCIL_APPROACH_1:
                    HandleGameObject(ObjectGuid::Empty, GetData(DATA_COUNCIL_EVENT_1) == DONE, go);
                    break;
                case GO_COUNCIL_APPROACH_2:
                    HandleGameObject(ObjectGuid::Empty, GetData(DATA_COUNCIL_EVENT_2) == DONE, go);
                    break;
                case GO_TORTOS_BRIDGE:
                    if (GetData(DATA_TORTOS_EVENT) == DONE)
                        go->SetDestructibleState(GO_DESTRUCTIBLE_DESTROYED);
                    break;
                case GO_TORTOS_COLLISION:
                    // His body as an obstacle in front of the way out. Bots would walk through it, players would not.
                    go->SetPhaseMask(HiddenPhase, true);
                    break;
                case GO_JI_KUN_FEATHER:
                    // They carry the raid out of the hall, not through the fight.
                    _feathers.push_back(go->GetGUID());
                    // Their spawns are hidden ones; the object is not on the map yet.
                    if (!IsBossDone(DATA_JI_KUN))
                        go->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
                    else
                        scheduler.Schedule(1s, [this, guid = go->GetGUID()](TaskContext const& /*context*/)
                        {
                            DoRespawnGameObject(guid, 7 * DAY);
                        });
                    break;
                case GO_RA_DEN_IRIS:
                    HandleGameObject(ObjectGuid::Empty, instance->IsHeroic() && IsBossDone(DATA_LEI_SHEN), go);
                    break;
                default:
                    break;
            }

            if (go->GetEntry() == GO_RA_DEN_IRIS)
                _raDenIris = go->GetGUID();
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            switch (type)
            {
                case DATA_HORRIDON:
                    HandleGameObject(DATA_DOOR_HORRIDON, IsHorridonDoorOpen());
                    break;
                case DATA_MEGAERA:
                    if (state == DONE)
                        DoRespawnGameObject(GetGuidData(DATA_MEGAERA_CHEST), 7 * DAY);
                    break;
                case DATA_JI_KUN:
                    if (state != DONE)
                        break;

                    SetData(DATA_JI_KUN_EVENT, DONE);
                    for (ObjectGuid const& guid : _feathers)
                        if (GameObject* feather = instance->GetGameObject(guid))
                        {
                            feather->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
                            DoRespawnGameObject(guid, 7 * DAY);
                        }
                    break;
                case DATA_LEI_SHEN:
                    if (state == DONE && instance->IsHeroic())
                        HandleGameObject(_raDenIris, true);
                    break;
                default:
                    break;
            }

            return true;
        }

        bool CheckRequiredBosses(uint32 bossId, Player const* player) const override
        {
            if (_SkipCheckRequiredBosses(player))
                return true;

            if (bossId == DATA_RA_DEN && !instance->IsHeroic())
                return false;

            return bossId == DATA_JINROKH || GetBossState(bossId - 1) == DONE;
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type < DATA_EVENT_FIRST || type >= DATA_EVENT_END || GetData(type) == data)
                return;

            StorePersistentData(type - DATA_EVENT_FIRST, data);

            switch (type)
            {
                case DATA_JINROKH_EVENT:
                    HandleGameObject(DATA_DOOR_JINROKH, data == DONE);
                    break;
                case DATA_HORRIDON_EVENT:
                    HandleGameObject(DATA_DOOR_HORRIDON, IsHorridonDoorOpen());
                    break;
                case DATA_COUNCIL_EVENT_1:
                    HandleGameObject(DATA_DOOR_COUNCIL_1, data == DONE);
                    break;
                case DATA_COUNCIL_EVENT_2:
                    HandleGameObject(DATA_DOOR_COUNCIL_2, data == DONE);
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            if (type >= DATA_EVENT_FIRST && type < DATA_EVENT_END)
                return GetPersistentData(type - DATA_EVENT_FIRST);

            return 0;
        }

        ObjectGuid GetGuidData(uint32 type) const override
        {
            if (type == DATA_CONSORTS_CONTROLLER)
                return _consortsController;

            return InstanceScript::GetGuidData(type);
        }

    private:
        static uint32 const HiddenPhase = 0x8000;

        static void RemoveRaidStates(Player* player)
        {
            for (uint32 spellId : RaidStates)
                DCPandariaToT::RemoveAuraFor(player, spellId);
        }

        static void SetDown(Player* player, Position const& goal)
        {
            // Not all on one spot, or the bots stand in each other.
            float const angle = frand(0.0f, 2.0f * float(M_PI));
            Position const spot = DCPandariaToT::PointFrom(goal, frand(0.0f, 2.5f), angle);
            player->NearTeleportTo(spot.GetPositionX(), spot.GetPositionY(), goal.GetPositionZ() + 0.5f,
                goal.GetOrientation());
        }

        // Index into Entrances for a player who comes in now.
        uint32 GetEntrance() const
        {
            uint32 done = 0;
            while (done < EncounterCount && IsBossDone(done))
                ++done;

            // The first three moves need the event behind the boss as well, as long as the way there has enemies.
            switch (done)
            {
                case DATA_JINROKH + 1:
                    return GetData(DATA_HORRIDON_EVENT) == DONE ? done : done - 1;
                case DATA_HORRIDON + 1:
                    return GetData(DATA_COUNCIL_EVENT_1) == DONE ? done : done - 1;
                case DATA_LEI_SHEN + 1:
                case DATA_RA_DEN + 1:
                    // Ra-den lies under Primordius' hall.
                    return instance->IsHeroic() ? DATA_DURUMU + 2 : DATA_TWIN_CONSORTS + 1;
                default:
                    return done;
            }
        }

        bool IsHorridonDoorOpen() const
        {
            return GetData(DATA_HORRIDON_EVENT) == DONE && GetBossState(DATA_HORRIDON) != IN_PROGRESS;
        }

        void WatchPlayers()
        {
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || !player->IsInWorld() || player->IsGameMaster() ||
                    player->GetMovementMgr().IsBeingTeleported())
                    continue;

                if (player->IsAlive())
                    WatchIntros(player);

                // Dead bots go the same way as the living: nobody can walk back to them.
                if ((player->IsAlive() || DCPandariaToT::IsBot(player)) && WatchPassages(player))
                    continue;

                // The dead as well: a body nobody can reach cannot be brought back to life.
                WatchFall(player);
                WatchWings(player);
            }
        }

        // Whoever falls in Ji-Kun's hall lands softly.
        void SoftenFalls()
        {
            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->IsInWorld() && player->IsFalling() && JiKunHall.Contains(player->GetPosition()))
                        player->GetMovementMgr().SetFallInformation(uint32(GameTime::GetGameTime().count()),
                            player->GetPositionZ());
        }

        static void WatchWings(Player* player)
        {
            if (JiKunHall.Contains(player->GetPosition()))
                return;

            for (uint32 spellId : JiKunWings)
                player->RemoveAurasDueToSpell(spellId);
        }

        void WatchIntros(Player* player)
        {
            for (IntroZone const& zone : IntroZones)
                if ((zone.Area.Contains(player->GetPosition())
                    || (zone.Bots.Contains(player->GetPosition())
                        && !DCPandariaToT::HasHuman(instance, player->GetPosition())))
                    && GetData(zone.Event) != DONE && IsBossDone(zone.RequiredBoss))
                    DCPandariaToT::SendAction(GetCreature(zone.Creature), ACTION_START_INTRO);
        }

        bool WatchPassages(Player* player)
        {
            for (Passage const& passage : Passages)
            {
                if (passage.Event && GetData(passage.Event) != DONE)
                    continue;

                if (passage.Area.Contains(player->GetPosition())
                    || (DCPandariaToT::IsBot(player) && passage.Bots.Contains(player->GetPosition())
                        && !player->IsInCombat() && IsTimeToLeave(passage.Event) && LeadsTheWay(*passage.Goal)))
                {
                    SetDown(player, *passage.Goal);
                    return true;
                }
            }

            return false;
        }

        // Ji-Kun and Durumu: the way out opens with the death of the boss, and nobody comes back.
        bool IsTimeToLeave(uint32 event)
        {
            if (event != DATA_JI_KUN_EVENT && event != DATA_DURUMU_EVENT)
                return true;

            Seconds const now = GameTime::GetGameTime();
            Seconds& leaving = event == DATA_JI_KUN_EVENT ? _leavingJiKun : _leavingDurumu;
            if (leaving == 0s)
                leaving = now + TimeForTheLoot;

            return now >= leaving;
        }

        // True if a player who is no bot is at the goal, or if there is none in the raid.
        bool LeadsTheWay(Position const& goal) const
        {
            bool isAnybodyHere = false;
            for (auto const& ref : instance->GetPlayers())
            {
                Player const* player = ref.GetSource();
                if (!player || DCPandariaToT::IsBot(player) || player->IsGameMaster())
                    continue;

                isAnybodyHere = true;
                if (player->IsAlive() && player->IsWithinDist3d(&goal, PassageGoalRadius))
                    return true;
            }

            return !isAnybodyHere;
        }

        void WatchFall(Player* player)
        {
            for (FallZone const& zone : FallZones)
            {
                if (zone.Event && GetData(zone.Event) != DONE)
                    continue;

                if (zone.Area.Contains(player->GetPosition()))
                {
                    if (zone.Goal)
                        SetDown(player, *zone.Goal);
                    else if (auto const place = _safePlaces.find(player->GetGUID()); place != _safePlaces.end())
                        player->NearTeleportTo(place->second.GetPositionX(), place->second.GetPositionY(),
                            place->second.GetPositionZ() + 0.5f, place->second.GetOrientation());
                    else
                        SetDown(player, Entrances[DATA_JINROKH + 1]);

                    return;
                }

                if (!zone.Goal && player->GetPositionX() >= zone.Area.MinX && player->GetPositionX() <= zone.Area.MaxX
                    && player->GetPositionY() >= zone.Area.MinY && player->GetPositionY() <= zone.Area.MaxY
                    && player->GetPositionZ() >= zone.SafeAbove && StandsOnGround(player))
                    _safePlaces[player->GetGUID()] = player->GetPosition();
            }

            if ((!player->IsAlive() || DCPandariaToT::IsBot(player)) && player->GetPositionZ() < JiKunPitTop
                && player->GetPositionZ() > JiKunPitBottom && player->IsWithinDist2d(&JiKunCenter, JiKunPitRadius))
                SetDown(player, JiKunLanding);
        }

        static bool StandsOnGround(Player const* player)
        {
            float const ground = player->GetMapHeight(player->GetPositionX(), player->GetPositionY(),
                player->GetPositionZ() + 1.0f);
            return ground > INVALID_HEIGHT && std::abs(player->GetPositionZ() - ground) < 1.0f;
        }

        ObjectGuid _consortsController;
        ObjectGuid _raDenIris;
        std::vector<ObjectGuid> _feathers;
        std::unordered_map<ObjectGuid, Position> _safePlaces;
        Seconds _leavingJiKun = 0s;
        Seconds _leavingDurumu = 0s;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_throne_of_thunder_InstanceMapScript(map);
    }
};

void AddSC_instance_throne_of_thunder_dc()
{
    new instance_throne_of_thunder();
}
