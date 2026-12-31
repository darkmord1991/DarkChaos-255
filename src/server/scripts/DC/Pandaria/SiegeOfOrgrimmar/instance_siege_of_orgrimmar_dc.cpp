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
 * Siege of Orgrimmar (map 1136) instance script: all fourteen bosses.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfOrgrimmar/instance_siege_of_orgrimmar.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_siege_of_orgrimmar        map 1136
 *
 * DC deltas vs LoA:
 *   * No Raid Finder quarters, Flex, Determination, world states or scenes.
 *   * Doors and objects are registered in tables; the fights ask for them by the DATA_ numbers of the header.
 *   * MoP let players click some doors open. Bots cannot do that, so the script opens every door by itself and no door
 *     answers to a click. What a player has to click for a fight (levers, boxes, crates, cages) stays clickable.
 *   * The events between the bosses lie in the persistent data, ten places per part of the raid.
 *   * MoP's area triggers that start a scene are boxes in a table (IntroZones), watched once a second. The same watch
 *     brings back who falls out of the Vale (FallZones), takes players on where they walk into a portal (Passages) and
 *     brings bots and the dead after the raid when it leaves the Vale for Orgrimmar (Crossings).
 *   * Bosses go in the order of the raid.
 *   * Whoever enters after the first victories is set down further in, as in LoA, but only at the way in, so that a
 *     login or a summon never moves anyone.
 *   * The allies on the beach are those of the raid leader's side (LoA: of the first player's). It is decided once per
 *     raid save, when the first player comes in, because groups can be mixed here.
 *   * A player who leaves loses every state of the fights that must not go along (RaidStates) and the phase of a trial.
 */

#include "CharacterCache.h"
#include "Creature.h"
#include "GameObject.h"
#include "Group.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include "siege_of_orgrimmar_dc.h"
#include <array>
#include <unordered_map>

using namespace SiegeOfOrgrimmar;

namespace
{
DoorData const doorData[] =
{
    { GO_IMMERSEUS_DOOR,            DATA_IMMERSEUS,              DOOR_TYPE_PASSAGE },
    { GO_SHA_FIELD,                 DATA_FALLEN_PROTECTORS,      DOOR_TYPE_PASSAGE },
    { GO_LIGHT_CONTAINMENT_WALL1,   DATA_NORUSHEN,               DOOR_TYPE_ROOM    },
    { GO_LIGHT_CONTAINMENT_WALL2,   DATA_NORUSHEN,               DOOR_TYPE_ROOM    },
    { GO_LIGHT_CONTAINMENT_WALL3,   DATA_NORUSHEN,               DOOR_TYPE_ROOM    },
    { GO_LIGHT_CONTAINMENT_WALL4,   DATA_NORUSHEN,               DOOR_TYPE_ROOM    },
    { GO_LIGHT_CONTAINMENT_CEIL,    DATA_NORUSHEN,               DOOR_TYPE_ROOM    },
    { GO_LIGHT_CONTAINMENT_FLOOR,   DATA_NORUSHEN,               DOOR_TYPE_ROOM    },
    { GO_NORUSHEN_EXIT,             DATA_NORUSHEN,               DOOR_TYPE_PASSAGE },
    { GO_PRIDE_ENTRANCE,            DATA_SHA_OF_PRIDE,           DOOR_TYPE_ROOM    },

    { GO_JUGGERNAUT_WIND_DOOR,      DATA_IRON_JUGGERNAUT,        DOOR_TYPE_ROOM    },
    { GO_RUSTED_IRON_PORTCULLIS,    DATA_KORKRON_DARK_SHAMANS,   DOOR_TYPE_PASSAGE },
    { GO_DARK_SHAMANS_FRONTGATE,    DATA_KORKRON_DARK_SHAMANS,   DOOR_TYPE_ROOM    },
    { GO_NAZGRIM_ENTRY_DOOR,        DATA_GENERAL_NAZGRIM,        DOOR_TYPE_ROOM    },
    { GO_NAZGRIM_EXIT_DOOR,         DATA_GENERAL_NAZGRIM,        DOOR_TYPE_PASSAGE },

    { GO_JAGGED_IRON_GATE_ENTRANCE, DATA_MALKOROK,               DOOR_TYPE_ROOM    },
    { GO_JAGGED_IRON_GATE_EXIT,     DATA_MALKOROK,               DOOR_TYPE_PASSAGE },
    // Doors on the only way to the Spoils and to the pipes, which nothing in the sources opens.
    { GO_UNDERHOLD_DOOR_1,          DATA_MALKOROK,               DOOR_TYPE_PASSAGE },
    { GO_UNDERHOLD_DOOR_2,          DATA_MALKOROK,               DOOR_TYPE_PASSAGE },
    { GO_UNDERHOLD_DOOR_3,          DATA_MALKOROK,               DOOR_TYPE_PASSAGE },
    { GO_SPOILS_IRON_GATE_1,        DATA_SPOILS_OF_PANDARIA,     DOOR_TYPE_PASSAGE },
    { GO_SPOILS_IRON_GATE_2,        DATA_SPOILS_OF_PANDARIA,     DOOR_TYPE_PASSAGE },
    { GO_SPOILS_IRON_GATE_3,        DATA_SPOILS_OF_PANDARIA,     DOOR_TYPE_PASSAGE },
    { GO_SPOILS_IRON_GATE_4,        DATA_SPOILS_OF_PANDARIA,     DOOR_TYPE_PASSAGE },
    { GO_MASSIVE_IRONBOUND_DOOR,    DATA_SPOILS_OF_PANDARIA,     DOOR_TYPE_PASSAGE },
    { GO_THOK_ENTRANCE,             DATA_THOK,                   DOOR_TYPE_ROOM    },
    { GO_MASSIVE_IRON_DOOR_BLACKFUSE, DATA_THOK,                 DOOR_TYPE_PASSAGE },

    { GO_PARAGON_ENTRANCE,          DATA_SIEGECRAFTER_BLACKFUSE, DOOR_TYPE_PASSAGE },
    { GO_PARAGON_ARENA_WALL,        DATA_PARAGONS_OF_THE_KLAXXI, DOOR_TYPE_ROOM    },
    { GO_PARAGON_EXIT,              DATA_PARAGONS_OF_THE_KLAXXI, DOOR_TYPE_PASSAGE },
    { GO_SANCTUM_DOOR,              DATA_PARAGONS_OF_THE_KLAXXI, DOOR_TYPE_PASSAGE },
    { GO_ENTRANCE_RIGHT,            DATA_GARROSH_HELLSCREAM,     DOOR_TYPE_ROOM    },
    { GO_ENTRANCE_LEFT,             DATA_GARROSH_HELLSCREAM,     DOOR_TYPE_ROOM    },
    { 0,                            0,                           DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { NPC_IMMERSEUS,              DATA_IMMERSEUS              },
    { NPC_ROOK_STONETOE,          DATA_FALLEN_PROTECTORS      },
    { NPC_AMALGAM_OF_CORRUPTION,  DATA_NORUSHEN               },
    { NPC_SHA_OF_PRIDE,           DATA_SHA_OF_PRIDE           },
    { NPC_GALAKRAS,               DATA_GALAKRAS               },
    { NPC_IRON_JUGGERNAUT,        DATA_IRON_JUGGERNAUT        },
    { NPC_EARTHBREAKER_HAROMM,    DATA_KORKRON_DARK_SHAMANS   },
    { NPC_GENERAL_NAZGRIM,        DATA_GENERAL_NAZGRIM        },
    { NPC_MALKOROK,               DATA_MALKOROK               },
    { NPC_SPOILS_OF_PANDARIA,     DATA_SPOILS_OF_PANDARIA     },
    { NPC_THOK_THE_BLOODTHIRSTY,  DATA_THOK                   },
    { NPC_SIEGECRAFTER_BLACKFUSE, DATA_SIEGECRAFTER_BLACKFUSE },
    { NPC_PARAGON_OF_THE_KLAXXI,  DATA_PARAGONS_OF_THE_KLAXXI },
    { NPC_GARROSH_HELLSCREAM,     DATA_GARROSH_HELLSCREAM     },

    { NPC_HE_SOFTFOOT,            DATA_HE_SOFTFOOT            },
    { NPC_SUN_TENDERHEART,        DATA_SUN_TENDERHEART        },
    { NPC_EMBODIED_ANGUISH,       DATA_EMBODIED_ANGUISH       },
    { NPC_NORUSHEN,               DATA_NORUSHEN_NPC           },
    { NPC_NORUSHEN_SHA_ROOM,      DATA_NORUSHEN_SHA_ROOM      },
    { NPC_QUARANTINE_MEASURES,    DATA_QUARANTINE_MEASURES    },
    { NPC_ZEAL,                   DATA_ZEAL                   },
    { NPC_CHO_NORUSHEN,           DATA_CHO_NORUSHEN           },
    { NPC_OOZE_CONTROLLER,        DATA_OOZE_CONTROLLER        },
    { NPC_PRESSURE_PLATE,         DATA_PRESSURE_PLATE         },
    { NPC_JAINA_PRIDE_ROOM,       DATA_JAINA_SHA_ROOM         },
    { NPC_LORTHEMAR_PRIDE_ROOM,   DATA_LORTHEMAR_SHA_ROOM     },
    { NPC_TARAN_ZHU_PRIDE,        DATA_TARAN_ZHU              },

    { NPC_ZAELA,                  DATA_ZAELA                  },
    { NPC_LORTHEMAR_THERON,       DATA_LORTHEMAR              },
    { NPC_LADY_SYLVANAS_WINDRUNNER, DATA_SYLVANAS             },
    { NPC_ARCHMAGE_AETHAS_SUNREAVER, DATA_AETHAS              },
    { NPC_KING_VARIAN_WRYNN,      DATA_VARIAN                 },
    { NPC_LADY_JAINA_PROUDMOORE,  DATA_JAINA                  },
    { NPC_VEREESA_WINDRUNNER,     DATA_VEREESA                },
    { NPC_VOLJIN,                 DATA_VOLJIN                 },
    { NPC_BAINE_BLOODHOOF,        DATA_BAINE                  },
    { NPC_NAZGRIM_PRE_EVENT,      DATA_NAZGRIM_GATE           },
    { NPC_TYRANDE_WHISPERWIND,    DATA_TYRANDE                },
    { NPC_GLAIVE_THROWER,         DATA_GLAIVE_THROWER         },
    { NPC_WAVEBINDER_KARDRIS,     DATA_KARDRIS                },
    { NPC_AYSA_CLOUDSINGER,       DATA_AYSA                   },
    { NPC_JI_FIREPAW,             DATA_JI                     },
    { NPC_OVERSEER_KOMAK,         DATA_KOMAK                  },
    { NPC_EITRIGG,                DATA_EITRIGG                },
    { NPC_DOYODA,                 DATA_DOYODA                 },
    { NPC_WILDHAMMER_SHAMAN,      DATA_WILDHAMMER_SHAMAN      },
    { NPC_OVERLORD_RUNTHAK,       DATA_RUNTHAK                },
    { NPC_GROLDAR,                DATA_GROLDAR                },
    { NPC_GAMON,                  DATA_GAMON                  },

    { NPC_MALKOROK_CONTROLLER,    DATA_MALKOROK_CONTROLLER    },
    { NPC_ANCIENT_MIASMA,         DATA_ANCIENT_MIASMA         },
    { NPC_MANTID_SPOILS_1,        DATA_MANTID_SPOILS_1        },
    { NPC_MANTID_SPOILS_2,        DATA_MANTID_SPOILS_2        },
    { NPC_MOGU_SPOILS_1,          DATA_MOGU_SPOILS_1          },
    { NPC_MOGU_SPOILS_2,          DATA_MOGU_SPOILS_2          },
    { NPC_AKOLIK,                 DATA_AKOLIK                 },
    { NPC_WATERSPEAKER_GORAI,     DATA_GORAI                  },
    { NPC_MONTAK,                 DATA_MONTAK                 },
    { NPC_MONSTROUS_GASTROPOD,    DATA_GASTROPOD              },
    { NPC_AGGRON,                 DATA_AGGRON                 },
    { NPC_GORODAN,                DATA_GORODAN                },
    { NPC_SHANNA_SPARKFIZZ,       DATA_SHANNA                 },
    { NPC_SIEGECRAFTER_HELPER,    DATA_SIEGECRAFTER_HELPER    },
    { NPC_SIEGECRAFTER_BLACKFUSE_1, DATA_SIEGECRAFTER_VEHICLE },

    { NPC_KILRUK_THE_WIND_REAVER, DATA_KILRUK                 },
    { NPC_XARIL_THE_POISONED_MIND, DATA_XARIL                 },
    { NPC_KAZTIK_THE_MANIPULATOR, DATA_KAZTIK                 },
    { NPC_KORVEN_THE_PRIME,       DATA_KORVEN                 },
    { NPC_IYYOKUK_THE_LUCID,      DATA_IYYOKUK                },
    { NPC_KAROZ_THE_LOCUST,       DATA_KAROZ                  },
    { NPC_SKEER_THE_BLOODSEEKER,  DATA_SKEER                  },
    { NPC_RIKKAL_THE_DISSECTOR,   DATA_RIKKAL                 },
    { NPC_HISEK_THE_SWARMKEEPER,  DATA_HISEK                  },
    { NPC_MANTID_AMBER,           DATA_MANTID_AMBER           },
    { NPC_HEART_OF_YSHAARJ,       DATA_HEART_OF_YSHAARJ       },
    { NPC_THRALL_GARROSH_EVENT,   DATA_THRALL                 },
    { NPC_OVERLORD_SAURFANG,      DATA_SAURFANG               },
    { NPC_GUNSHIP_MAIN_CANNON,    DATA_GUNSHIP_MAIN_CANNON    },
    { 0,                          0                           }
};

ObjectData const gameObjectData[] =
{
    { GO_MASSIVE_ANCIENT_DOOR,            DATA_DOOR_ANCIENT             },
    { GO_SHA_ENERGY_WALL,                 DATA_WALL_SHA_ENERGY          },
    { GO_MYSTERIOUS_ORNATE_DOOR,          DATA_DOOR_ORNATE              },
    { GO_S_PRISON_FLOOR,                  DATA_PRISON_FLOOR_SOUTH       },
    { GO_W_PRISON_FLOOR,                  DATA_PRISON_FLOOR_WEST        },
    { GO_N_PRISON_FLOOR,                  DATA_PRISON_FLOOR_NORTH       },
    { GO_E_PRISON_FLOOR,                  DATA_PRISON_FLOOR_EAST        },
    { GO_SOUTH_PRISON_A,                  DATA_PRISON_PART_FIRST        },
    { GO_SOUTH_PRISON_B,                  DATA_PRISON_PART_FIRST + 1    },
    { GO_SOUTH_PRISON_C,                  DATA_PRISON_PART_FIRST + 2    },
    { GO_WEST_PRISON_A,                   DATA_PRISON_PART_FIRST + 3    },
    { GO_WEST_PRISON_B,                   DATA_PRISON_PART_FIRST + 4    },
    { GO_WEST_PRISON_C,                   DATA_PRISON_PART_FIRST + 5    },
    { GO_NORTH_PRISON_A,                  DATA_PRISON_PART_FIRST + 6    },
    { GO_NORTH_PRISON_B,                  DATA_PRISON_PART_FIRST + 7    },
    { GO_NORTH_PRISON_C,                  DATA_PRISON_PART_FIRST + 8    },
    { GO_EAST_PRISON_A,                   DATA_PRISON_PART_FIRST + 9    },
    { GO_EAST_PRISON_B,                   DATA_PRISON_PART_FIRST + 10   },
    { GO_EAST_PRISON_C,                   DATA_PRISON_PART_LAST         },
    { GO_TEARS_OF_THE_VALE,               DATA_CHEST_IMMERSEUS          },
    { GO_TEARS_OF_THE_VALE_25,            DATA_CHEST_IMMERSEUS          },
    { GO_TEARS_OF_THE_VALE_HC,            DATA_CHEST_IMMERSEUS          },
    { GO_TEARS_OF_THE_VALE_25HC,          DATA_CHEST_IMMERSEUS          },
    { GO_VAULT_OF_FORBIDDEN_TREASURES,    DATA_CHEST_SHA_OF_PRIDE       },
    { GO_VAULT_OF_FORBIDDEN_TREASURES_25, DATA_CHEST_SHA_OF_PRIDE       },
    { GO_VAULT_OF_FORBIDDEN_TREASURES_HC, DATA_CHEST_SHA_OF_PRIDE       },
    { GO_VAULT_OF_FORBIDDEN_TREASURES_25HC, DATA_CHEST_SHA_OF_PRIDE     },

    { GO_THE_GATES_OF_ORGRIMMAR,          DATA_GATES_OF_ORGRIMMAR       },

    { GO_SECURED_STOCKPILE_OF_SPOILS,     DATA_SPOILS_STOCKPILE         },
    { GO_SPOILS_CHEST,                    DATA_SPOILS_CHEST             },
    { GO_SPOILS_CHEST_25,                 DATA_SPOILS_CHEST             },
    { GO_SPOILS_CHEST_HC,                 DATA_SPOILS_CHEST             },
    { GO_SPOILS_CHEST_25HC,               DATA_SPOILS_CHEST             },
    { GO_SPOILS_ACCESS_LOW_LEFT,          DATA_SPOILS_ACCESS_LOW_LEFT   },
    { GO_SPOILS_ACCESS_LOW_RIGHT,         DATA_SPOILS_ACCESS_LOW_RIGHT  },
    { GO_SPOILS_ACCESS_HIGH_RIGHT,        DATA_SPOILS_ACCESS_HIGH_RIGHT },
    { GO_SPOILS_ACCESS_HIGH_LEFT,         DATA_SPOILS_ACCESS_HIGH_LEFT  },
    { GO_SPOILS_CROSS_RIGHT,              DATA_SPOILS_CROSS_RIGHT       },
    { GO_SPOILS_CROSS_LEFT,               DATA_SPOILS_CROSS_LEFT        },
    { GO_DEFENSE_SYSTEM_LEVER_LOW_RIGHT,  DATA_SPOILS_LEVER_LOW_RIGHT   },
    { GO_DEFENSE_SYSTEM_LEVER_UP_RIGHT,   DATA_SPOILS_LEVER_UP_RIGHT    },
    { GO_DEFENSE_SYSTEM_LEVER_UP_LEFT,    DATA_SPOILS_LEVER_UP_LEFT     },
    { GO_DEFENSE_SYSTEM_LEVER_LOW_LEFT,   DATA_SPOILS_LEVER_LOW_LEFT    },
    { GO_REX_DOOR,                        DATA_DOOR_REX                 },
    { GO_THRICE_LOCKED_CAGE,              DATA_CAGE_THRICE_LOCKED       },
    { GO_MASSIVE_IRON_DOOR_BLACKFUSE,     DATA_DOOR_BLACKFUSE           },

    { GO_PARAGON_ENTRANCE,                DATA_DOOR_PARAGONS            },
    { GO_ENCASE_IN_AMBER,                 DATA_AMBER_PARAGONS           },
    { GO_GARROSH_SOUTH_WEST_DOOR,         DATA_DOOR_GARROSH_SW          },
    { GO_GARROSH_SOUTH_EAST_DOOR,         DATA_DOOR_GARROSH_SE          },
    { GO_HEART_OF_YSHAARJ,                DATA_HEART_CACHE              },
    { 0,                                  0                             }
};

// Doors that hang on an event of the persistent data: open once it is DONE.
struct EventDoor
{
    uint32 Entry;
    uint32 Event;
    uint32 Door;
};

EventDoor const EventDoors[] =
{
    { GO_MASSIVE_ANCIENT_DOOR,   DATA_PROTECTORS_PRE_EVENT,       DATA_DOOR_ANCIENT       },
    { GO_SHA_ENERGY_WALL,        DATA_NORUSHEN_PRE_EVENT_1,       DATA_WALL_SHA_ENERGY    },
    { GO_MYSTERIOUS_ORNATE_DOOR, DATA_NORUSHEN_PRE_EVENT_1,       DATA_DOOR_ORNATE        },
    { GO_THE_GATES_OF_ORGRIMMAR, DATA_IRON_JUGGERNAUT_PAST_EVENT, DATA_GATES_OF_ORGRIMMAR },
    { GO_REX_DOOR,               DATA_THOK_PRE_EVENT,             DATA_DOOR_REX           }
};

// Objects of the door type that are no doors: players work them in a fight or an event.
uint32 const ClickableObjects[] =
{
    GO_DEFENSE_SYSTEM_LEVER_LOW_RIGHT, GO_DEFENSE_SYSTEM_LEVER_UP_RIGHT, GO_DEFENSE_SYSTEM_LEVER_UP_LEFT,
    GO_DEFENSE_SYSTEM_LEVER_LOW_LEFT, GO_CRATE_OF_PANDAREN_RELIC_1, GO_CRATE_OF_PANDAREN_RELIC_2,
    GO_CRATE_OF_PANDAREN_RELIC_3, GO_CRATE_OF_PANDAREN_RELIC_4, GO_CRATE_OF_PANDAREN_RELIC_5,
    GO_CRATE_OF_PANDAREN_RELIC_6, GO_CRATE_OF_PANDAREN_RELIC_7, GO_CRATE_OF_PANDAREN_RELIC_8, GO_THRICE_LOCKED_CAGE,
    GO_JINYU_PRISON, GO_JINYU_PRISON_2, GO_SAUROK_PRISON, GO_SAUROK_PRISON_2, GO_YAUNGOL_PRISON, GO_YAUNGOL_PRISON_2
};

// Where a raid that comes back starts: index = number of the last boss it has beaten + 1.
Position const Entrances[EncounterCount + 1] =
{
    { 1440.83f,   306.52f,  289.19f, 1.537f },      // the way in
    { 1441.06f,   827.16f,  246.83f, 1.527f },      // behind Immerseus
    { 1213.22f,  1040.77f,  417.88f, 4.646f },      // the Protectors' terrace
    {  802.67f,   855.06f,  371.08f, 1.732f },      // over Norushen's room
    {  741.06f,  1145.15f,  356.07f, 1.763f },      // the Sha of Pride's room, between the portals
    { 1422.57f, -4867.28f,   11.79f, 1.900f },      // the beach under Galakras' towers
    { 1249.05f, -4404.78f,   26.03f, 0.200f },      // before the Gates of Orgrimmar
    { 1569.53f, -4402.74f,   16.07f, 5.883f },      // the Valley of Strength
    { 1726.47f, -4767.94f, -242.28f, 0.102f },      // the Underhold
    { 1901.00f, -4959.76f, -198.97f, 0.570f },      // Malkorok's arena
    { 1964.21f, -5190.32f, -272.25f, 3.721f },      // behind the Spoils
    { 1964.21f, -5190.32f, -272.25f, 3.721f },      // the same after Thok
    { 1710.14f, -5361.67f, -276.80f, 3.677f },      // behind Blackfuse
    { 1673.49f, -5623.99f, -306.69f, 3.709f },      // the Paragons' chamber
    { 1673.49f, -5623.99f, -306.69f, 3.709f }       // the same after Garrosh
};
float const EntranceRadius = 40.0f;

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

// A living player in the box sends the action to the creature, again and again, until its event is DONE. The boss
// before it has to be beaten. The creature sees to it that it starts once only.
uint32 const NoBoss = EncounterCount;

struct IntroZone
{
    uint32 Creature;
    int32 Action;
    uint32 Event;
    uint32 RequiredBoss;
    Box Area;
};

IntroZone const IntroZones[] =
{
    // Area triggers 9355, 9356 and 9316. The last box also covers the place where a raid that comes back stands.
    { DATA_CHO,          ACTION_START_INTRO,       DATA_CHO_IMMERSEUS_EVENT,  NoBoss,
        { 1424.0f, 1458.0f, 296.0f, 340.0f, 270.0f, 310.0f } },
    { DATA_CHO,          ACTION_CHO_UP_THE_WATERS, DATA_CHO_IMMERSEUS_EVENT,  NoBoss,
        { 1313.0f, 1563.0f, 432.0f, 480.0f, 196.0f, 296.0f } },
    { DATA_NORUSHEN_NPC, ACTION_START_INTRO,       DATA_NORUSHEN_PRE_EVENT_2, DATA_FALLEN_PROTECTORS,
        { 775.0f, 858.0f, 835.0f, 896.0f, 364.0f, 392.0f } },
    // Area triggers 9280, 9278, 9272, 9273 and 9271: Komak and Aysa, the cages, Eitrigg, Runthak, Grol'dar.
    { DATA_KOMAK,        ACTION_START_INTRO,       0,                         NoBoss,
        { 1481.0f, 1499.5f, -4441.0f, -4401.0f, 18.0f, 32.0f } },
    { DATA_DOYODA,       ACTION_START_INTRO,       DATA_SHAMANS_PRISON,       NoBoss,
        { 1556.0f, 1606.0f, -4369.5f, -4323.0f, 15.0f, 29.0f } },
    { DATA_EITRIGG,      ACTION_START_INTRO,       0,                         NoBoss,
        { 1615.0f, 1627.5f, -4376.5f, -4360.0f, 19.0f, 32.0f } },
    { DATA_RUNTHAK,      ACTION_START_INTRO,       0,                         DATA_KORKRON_DARK_SHAMANS,
        { 1799.0f, 1836.5f, -4557.0f, -4492.0f, 16.0f, 32.0f } },
    { DATA_GROLDAR,      ACTION_START_INTRO,       0,                         NoBoss,
        { 1812.0f, 1844.5f, -4403.5f, -4362.0f, -15.0f, 7.0f } },
    // Area triggers 9438 and 9440: Vol'jin before the gates, the door of General Nazgrim.
    { DATA_VOLJIN,       ACTION_START_INTRO,       DATA_IRON_JUGGERNAUT_PAST_EVENT, DATA_GALAKRAS,
        { 1149.0f, 1309.5f, -4498.5f, -4338.0f, 5.0f, 60.0f } },
    { DATA_GENERAL_NAZGRIM, ACTION_START_INTRO,    0,                         DATA_KORKRON_DARK_SHAMANS,
        { 1591.0f, 1648.0f, -4637.0f, -4569.0f, -77.0f, -56.0f } },
    // The barracks before Malkorok (LoA lets Malkorok look for players), area trigger 9347 before Thok's arena.
    { DATA_MALKOROK,     ACTION_START_INTRO,       DATA_KORKRON_BARRACKS_EVENT, DATA_GENERAL_NAZGRIM,
        { 1788.0f, 1838.0f, -4826.0f, -4776.0f, -262.0f, -235.0f } },
    { DATA_THOK,         ACTION_START_INTRO,       DATA_THOK_PRE_EVENT,       DATA_SPOILS_OF_PANDARIA,
        { 1297.0f, 1346.0f, -5062.0f, -5001.0f, -316.0f, -266.0f } },
    // Area triggers 9563, 9320 and 9374: Saurfang, the Paragons, Thrall and Garrosh.
    { DATA_SAURFANG,     ACTION_START_INTRO,       DATA_PARAGON_PRE_EVENT,    DATA_SIEGECRAFTER_BLACKFUSE,
        { 1655.0f, 1712.0f, -5515.0f, -5458.0f, -300.0f, -255.0f } },
    { DATA_PARAGONS_OF_THE_KLAXXI, ACTION_START_INTRO, DATA_PARAGON_PRE_EVENT, DATA_SIEGECRAFTER_BLACKFUSE,
        { 1651.0f, 1692.0f, -5646.0f, -5604.0f, -322.0f, -290.0f } },
    { DATA_THRALL,       ACTION_START_INTRO,       DATA_GARROSH_PRE_EVENT,    DATA_PARAGONS_OF_THE_KLAXXI,
        { 1114.0f, 1176.0f, -5742.0f, -5555.0f, -335.0f, -265.0f } }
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
    // The whole Vale side: its deepest ground is the pool of Immerseus at 245.
    { { 500.0f, 1800.0f, 0.0f, 1400.0f, -500.0f, 215.0f }, 240.0f, nullptr, 0 }
};

// Where the way goes on with a jump or a portal: who enters the box is set down at the goal.
struct Passage
{
    uint32 Event;               // only once this event is DONE
    bool BotsOnly;              // players go this way by themselves
    Box Area;
    Position const* Goal;
};

// The foot of the ledge over the Protectors' terrace, out of their sight.
Position const TerraceFoot = { 1244.0f, 1031.0f, 418.2f, 3.10f };

Passage const Passages[] =
{
    // The two portals to Orgrimmar (73536). They answer to a click as well.
    { DATA_SHA_OF_PRIDE_PAST_EVENT, false, { 689.0f, 693.0f, 1147.8f, 1151.8f, 350.0f, 364.0f }, &OrgrimmarArrival },
    { DATA_SHA_OF_PRIDE_PAST_EVENT, false, { 782.8f, 786.8f, 1167.6f, 1171.6f, 350.0f, 364.0f }, &OrgrimmarArrival },
    // The jump from the ledge down to the Fallen Protectors.
    { DATA_PROTECTORS_PRE_EVENT,    true,  { 1262.0f, 1284.0f, 1020.0f, 1048.0f, 429.0f, 445.0f }, &TerraceFoot }
};

// Where the raid leaves a part of the map for good. Bots do not look for the way: they are brought after the first
// player who is on the other side, and in a raid of bots alone after half a minute. The dead come along once nobody is
// left who could bring them back to life where they lie.
struct Crossing
{
    uint32 Event;               // only once this event is DONE, or 0
    uint32 Boss;                // only once this boss is DONE, or NoBoss
    Box Behind;
    Box Beyond;
    Position const* Goal;
};
uint32 const CrossingAloneSeconds = 30;

Crossing const Crossings[] =
{
    // From the Vale to the beach before Orgrimmar.
    { DATA_SHA_OF_PRIDE_PAST_EVENT, NoBoss, { 500.0f, 1800.0f, 0.0f, 1400.0f, 200.0f, 600.0f },
        { 700.0f, 2300.0f, -6200.0f, -3700.0f, -600.0f, 300.0f }, &OrgrimmarArrival },
    // Down the big lift, from Nazgrim's hall to the Underhold: bots do not ride on it by themselves.
    { 0, DATA_GENERAL_NAZGRIM, { 1540.0f, 1760.0f, -4730.0f, -4480.0f, -100.0f, -20.0f },
        { 1500.0f, 2200.0f, -5800.0f, -4600.0f, -400.0f, -180.0f }, &Entrances[8] }
};

// The allies on the beach. Both sides stand there in the data; one of them is shown, once the cannons are silent.
struct BeachLeader
{
    uint32 Entry;
    TeamId Team;
};

BeachLeader const BeachLeaders[] =
{
    { NPC_LORTHEMAR_THERON,          TEAM_HORDE    },
    { NPC_LADY_SYLVANAS_WINDRUNNER,  TEAM_HORDE    },
    { NPC_ARCHMAGE_AETHAS_SUNREAVER, TEAM_HORDE    },
    { NPC_KING_VARIAN_WRYNN,         TEAM_ALLIANCE },
    { NPC_LADY_JAINA_PROUDMOORE,     TEAM_ALLIANCE },
    { NPC_VEREESA_WINDRUNNER,        TEAM_ALLIANCE }
};

// Those who stand on Garrosh's platform after his fall.
uint32 const GarroshOutro[] =
{
    NPC_STORMWIND_ROYAL_GUARD, NPC_ORGRIMMAR_GRUNT, NPC_IRONFORGE_GUARD, NPC_DARNASSUS_SENTINEL,
    NPC_TYRANDE_WHISPERWIND_GARROSH, NPC_ANDUIN_WRYNN_GARROSH, NPC_TINKER_MEKKATORQUE_GARROSH,
    NPC_LOREWALKER_CHO_GARROSH, NPC_TARAN_ZHU_GARROSH, NPC_GALLYWIX_GARROSH, NPC_SYLVANAS_GARROSH,
    NPC_THRALL_GARROSH, NPC_VOLJIN_GARROSH, NPC_BAINE_GARROSH, NPC_MOIRA_GARROSH, NPC_VARIAN_GARROSH
};

// States of the fights nobody may carry out of the raid.
uint32 const RaidStates[] =
{
    // Fallen Protectors: Mark of Anguish, Debilitation, Shadow Weakness, Garrote, Shadow Word: Bane, Corrupted Brew
    143840, 147383, 144176, 143198, 143434, 143023,
    // Norushen: Corruption, Purified, the immunity after a trial, the three tests, the pit, Self Doubt
    144421, 144452, 146022, 144849, 144850, 144851, 146703, 146124,
    // Sha of Pride: Pride, Gifts and Power of the Titans, the prisons, Aura of Pride, Projection, Overcome (twice),
    // Weakened Resolve, Mark of Arrogance, Wounded Pride
    144343, 146594, 144359, 144364, 144574, 144636, 144683, 144684, 146817, 146822, 144843, 144863, 147207, 144351,
    144358,
    // The beach and Galakras: Fracture, Sniped, Flame Arrows, Poison Cloud, Flames of Galakrond (twice), Pulsing Flames
    147200, 146743, 146765, 147705, 147029, 147068, 147043,
    // Iron Juggernaut: Laser Burn, Ignite Armor, Cutter Laser (twice), Borer Drill, Explosive Tar
    144459, 144467, 144918, 146325, 144218, 144498,
    // Kor'kron Dark Shamans: Froststorm Strike, Toxic Mist, Toxicity, Iron Prison
    144215, 144089, 144107, 144330,
    // The city: Bribe, Bonecracker. Nazgrim: Bonecracker, Sundering Blow, Magistrike, the marks of assassin and hunter
    145553, 145568, 143638, 143494, 143431, 143480, 143882,
    // Malkorok: Ancient Miasma (twice), the barriers it turns healing into, Displaced Energy, Fatal Strike
    142861, 142906, 142862, 142863, 142864, 142865, 142913, 142990,
    // Spoils of Pandaria: Unstable Defense Systems, Set to Blow, Carnivorous Bite, Torment, Harden Flesh, Breath of
    // Fire, Crimson Acid, the powers of the three spirits
    148505, 145987, 144853, 142983, 145218, 146235, 149280, 146068, 146099, 146141,
    // Thok: Shock Blast, Bloodied, Panic, Fixate, the breaths and what they leave, Summon Ice Tomb, Skeleton Key, Flame
    // Coating
    143991, 143452, 143766, 143445, 143767, 143784, 143780, 143791, 143773, 143777, 143800, 136893, 146589, 144115,
    // Siegecrafter Blackfuse: Electrostatic Charge, On Conveyor, Pattern Recognition, Locked On, Superheated (twice),
    // Magnetic Crush, Crawler Mine Fixate, Deathdealer, Disintegration
    143385, 144287, 144236, 143828, 144040, 143856, 144466, 149147, 146373, 146406,
    // Paragons of the Klaxxi: the Catalysts, the powers taken from the fallen (bars and forms), the Symbols, wounds
    // and marks without an end
    142532, 142533, 142534, 142269, 142513, 142546, 142616, 142701, 143216, 143318, 143372, 143963, 141851, 141852,
    141853, 141854, 141855, 141856, 141857, 141858, 141859, 143605, 143607, 143608, 143609, 143610, 143612, 143613,
    143614, 143615, 143617, 143618, 143619, 143620, 143622, 143623, 143624, 143627, 143629, 143630, 143631, 142671,
    142797, 142803, 142877, 142929, 142931, 143240, 143275, 143279, 143576, 143735, 143768, 144216,
    // Garrosh: the ground of his weapons, the Touch and its charm, Explosive Despair, the realms and their gifts,
    // Malice, the fires of Stormwind. The amber and the blood before him
    144762, 144817, 145071, 145175, 37749, 145213, 144954, 148983, 148994, 149004, 147209, 147136, 146452, 147554
};

template <std::size_t N>
bool IsIn(uint32 const (&list)[N], uint32 entry)
{
    return std::find(std::begin(list), std::end(list), entry) != std::end(list);
}

bool IsSpoilsBox(uint32 entry)
{
    return IsIn(MantidLowBoxes, entry) || IsIn(MantidMiddleBoxes, entry) || IsIn(MantidHighBoxes, entry)
        || IsIn(MoguLowBoxes, entry) || IsIn(MoguMiddleBoxes, entry) || IsIn(MoguHighBoxes, entry);
}
}

class instance_siege_of_orgrimmar : public InstanceMapScript
{
public:
    instance_siege_of_orgrimmar() : InstanceMapScript(SoOScriptName, MapSiegeOfOrgrimmar) { }

    struct instance_siege_of_orgrimmar_InstanceMapScript : public InstanceScript
    {
        instance_siege_of_orgrimmar_InstanceMapScript(Map* map) : InstanceScript(map)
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
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);

            // After a crash the states of the last fight are still in the character's save.
            RemoveRaidStates(player);

            if (player->IsGameMaster())
                return;

            if (!GetData(DATA_GROUP_TEAM))
                SetData(DATA_GROUP_TEAM, GetLeadersTeam(player) + 1);

            if (!player->IsWithinDist3d(&Entrances[0], EntranceRadius))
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
                case NPC_AQUEOUS_DEFENDER:
                    _defenders.push_back(creature->GetGUID());
                    break;
                case NPC_LOREWALKER_CHO:
                    // The one at the way in. The same entry is summoned at three places further on.
                    if (creature->GetPositionY() < 500.0f && !creature->IsSummon())
                        _cho = creature->GetGUID();
                    break;
                case NPC_INVISIBLE_STALKER:
                    if (creature->GetPositionZ() < 250.0f)
                        _poolStalker = creature->GetGUID();
                    break;
                case NPC_PORTAL_TO_ORGRIMMAR:
                    _portals.push_back(creature->GetGUID());
                    // The Sha of Pride has fallen, but nobody was there for the end of the scene behind it.
                    if (IsBossDone(DATA_SHA_OF_PRIDE) && GetData(DATA_SHA_OF_PRIDE_PAST_EVENT) != DONE)
                        StorePersistentData(DATA_SHA_OF_PRIDE_PAST_EVENT - DATA_EVENT_FIRST, DONE);
                    DCPandariaSoO::SetShown(creature, GetData(DATA_SHA_OF_PRIDE_PAST_EVENT) == DONE);
                    break;
                case NPC_JAINA_PRIDE_ROOM:
                case NPC_LORTHEMAR_PRIDE_ROOM:
                    // Both have a double in Garrosh's last scene.
                    if (creature->GetPositionZ() < 0.0f)
                    {
                        _garroshOutro.push_back(creature->GetGUID());
                        DCPandariaSoO::SetShown(creature, IsBossDone(DATA_GARROSH_HELLSCREAM));
                        break;
                    }

                    _shaRoomLeaders[creature->GetEntry() == NPC_LORTHEMAR_PRIDE_ROOM] = creature->GetGUID();
                    DCPandariaSoO::SetShown(creature, IsBossDone(DATA_SHA_OF_PRIDE));
                    break;
                case NPC_ANCIENT_MIASMA:
                    if (IsBossDone(DATA_MALKOROK))
                        creature->RemoveAllAuras();
                    break;
                case NPC_ANTI_AIR_CANNON:
                    _cannons[creature->GetPositionX() > TowersDivide] = creature->GetGUID();
                    break;
                case NPC_ROPE:
                    _ropes[creature->GetPositionX() > TowersDivide] = creature->GetGUID();
                    break;
                case NPC_SUNREAVER_MAGUS:
                case NPC_SUNREAVER_SENTINEL:
                case NPC_SUNREAVER_CONSTRUCT:
                case NPC_ALLIANCE_VANGUARD:
                case NPC_ALLIANCE_VANGUARD_1:
                case NPC_ALLIANCE_VANGUARD_2:
                    _beachAllies.push_back(creature->GetGUID());
                    ShowBeachAlly(creature);
                    break;
                case NPC_KORKRON_ELITE_SNIPER:
                    if (IsBossDone(DATA_GALAKRAS))
                        creature->DespawnOrUnsummon(1ms);
                    else
                        _snipers.push_back(creature->GetGUID());
                    break;
                case NPC_KORKRON_GUNNER_RP:
                    _gunners[creature->GetPositionX() > 2040.0f] = creature->GetGUID();
                    break;
                case NPC_LASER_ARRAY:
                    _laserArrays.push_back(creature->GetGUID());
                    break;
                case NPC_SHA_VORTEX:
                    _shaVortexes.push_back(creature->GetGUID());
                    break;
                case NPC_THRALL_GARROSH_EVENT:
                    DCPandariaSoO::SetShown(creature, !IsBossDone(DATA_GARROSH_HELLSCREAM));
                    break;
                default:
                    if (IsBeachLeader(creature->GetEntry()))
                    {
                        _beachAllies.push_back(creature->GetGUID());
                        ShowBeachAlly(creature);
                    }
                    else if (IsIn(GarroshOutro, creature->GetEntry()) && creature->GetPositionZ() < 0.0f)
                    {
                        _garroshOutro.push_back(creature->GetGUID());
                        DCPandariaSoO::SetShown(creature, IsBossDone(DATA_GARROSH_HELLSCREAM));
                    }
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            uint32 const entry = go->GetEntry();
            if (IsSpoilsBox(entry) || IsSpoilsLever(entry))
            {
                _spoilsObjects.push_back(go->GetGUID());
                SetSpoilsObject(go, GetBossState(DATA_SPOILS_OF_PANDARIA) == IN_PROGRESS);
            }
            // No door of the raid answers to a click, nor do the parts of the shadow prisons.
            else if ((go->GetGoType() == GAMEOBJECT_TYPE_DOOR && !IsIn(ClickableObjects, entry)) || IsPrisonPart(entry))
                go->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);

            // The object is not in the map's store yet, so it is handed over instead of looked up.
            for (EventDoor const& door : EventDoors)
                if (door.Entry == entry)
                    HandleGameObject(ObjectGuid::Empty, GetData(door.Event) == DONE, go);

            switch (entry)
            {
                case GO_PORTCULLIS:
                    _portcullises[go->GetPositionX() > TowersDivide] = go->GetGUID();
                    break;
                case GO_GARROSH_SHA_VORTEX:
                    _shaVortexWalls.push_back(go->GetGUID());
                    break;
                case GO_WAY_OUT:
                    // One stands below Malkorok, the other one in Garrosh's chamber: that one opens with his fall.
                    if (go->GetPositionZ() > -280.0f)
                        break;

                    _wayOut = go->GetGUID();
                    if (!IsBossDone(DATA_GARROSH_HELLSCREAM))
                        go->SetPhaseMask(DCPandariaSoO::HiddenPhase, true);
                    break;
                default:
                    break;
            }
        }

        void OnUnitDeath(Unit* unit) override
        {
            InstanceScript::OnUnitDeath(unit);

            if (unit->GetEntry() != NPC_AQUEOUS_DEFENDER || GetData(DATA_AQUEOUS_DEFENDERS) == DONE)
                return;

            for (ObjectGuid const& guid : _defenders)
                if (guid != unit->GetGUID())
                    if (Creature* defender = instance->GetCreature(guid))
                        if (defender->IsAlive())
                            return;

            SetData(DATA_AQUEOUS_DEFENDERS, DONE);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            switch (type)
            {
                case DATA_GALAKRAS:
                    if (state == DONE)
                        for (ObjectGuid const& guid : _snipers)
                            if (Creature* sniper = instance->GetCreature(guid))
                                sniper->DespawnOrUnsummon();
                    break;
                case DATA_SPOILS_OF_PANDARIA:
                    for (ObjectGuid const& guid : _spoilsObjects)
                        if (GameObject* go = instance->GetGameObject(guid))
                            SetSpoilsObject(go, state == IN_PROGRESS);
                    break;
                case DATA_GARROSH_HELLSCREAM:
                    if (state != DONE)
                        break;

                    for (ObjectGuid const& guid : _garroshOutro)
                        if (Creature* guest = instance->GetCreature(guid))
                            DCPandariaSoO::SetShown(guest, true);
                    if (Creature* thrall = DCPandariaSoO::FindCreature(this, DATA_THRALL))
                        DCPandariaSoO::SetShown(thrall, false);
                    if (GameObject* wayOut = instance->GetGameObject(_wayOut))
                        wayOut->SetPhaseMask(PHASEMASK_NORMAL, true);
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

            return bossId == DATA_IMMERSEUS || GetBossState(bossId - 1) == DONE;
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type == DATA_SHA_VORTEX)
            {
                for (ObjectGuid const& guid : _shaVortexWalls)
                    HandleGameObject(guid, data == DONE);
                return;
            }

            if (type < DATA_EVENT_FIRST || type >= DATA_EVENT_END || GetData(type) == data)
                return;

            StorePersistentData(type - DATA_EVENT_FIRST, data);

            for (EventDoor const& door : EventDoors)
                if (door.Event == type)
                    HandleGameObject(door.Door, data == DONE);

            switch (type)
            {
                case DATA_AQUEOUS_DEFENDERS:
                    if (data == DONE)
                        DCPandariaSoO::SendAction(DCPandariaSoO::FindCreature(this, DATA_IMMERSEUS),
                            ACTION_START_INTRO);
                    break;
                case DATA_SHA_OF_PRIDE_PAST_EVENT:
                    for (ObjectGuid const& guid : _portals)
                        if (Creature* portal = instance->GetCreature(guid))
                            DCPandariaSoO::SetShown(portal, data == DONE);
                    break;
                case DATA_GALAKRAS_PRE_EVENT:
                case DATA_GROUP_TEAM:
                    for (ObjectGuid const& guid : _beachAllies)
                        if (Creature* ally = instance->GetCreature(guid))
                            ShowBeachAlly(ally);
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
            switch (type)
            {
                case DATA_CHO:
                    return _cho;
                case DATA_POOL_STALKER:
                    return _poolStalker;
                case DATA_CANNON_SOUTH:
                case DATA_CANNON_NORTH:
                    return _cannons[type - DATA_CANNON_SOUTH];
                case DATA_ROPE_SOUTH:
                case DATA_ROPE_NORTH:
                    return _ropes[type - DATA_ROPE_SOUTH];
                case DATA_GUNNER_1:
                case DATA_GUNNER_2:
                    return _gunners[type - DATA_GUNNER_1];
                case DATA_PORTCULLIS_SOUTH:
                case DATA_PORTCULLIS_NORTH:
                    return _portcullises[type - DATA_PORTCULLIS_SOUTH];
                case DATA_JAINA_SHA_ROOM:
                case DATA_LORTHEMAR_SHA_ROOM:
                    return _shaRoomLeaders[type - DATA_JAINA_SHA_ROOM];
                default:
                    return InstanceScript::GetGuidData(type);
            }
        }

        // An action for a whole group: the laser arrays of Blackfuse's conveyor, the vortexes around Garrosh's realms.
        void DoAction(int32 action) override
        {
            for (GuidVector const* group : { &_laserArrays, &_shaVortexes })
                for (ObjectGuid const& guid : *group)
                    DCPandariaSoO::SendAction(instance->GetCreature(guid), action);
        }

    private:
        // The two towers over the beach stand on both sides of this x.
        static constexpr float TowersDivide = 1400.0f;

        static void RemoveRaidStates(Player* player)
        {
            for (uint32 spellId : RaidStates)
                DCPandariaSoO::RemoveAuraFor(player, spellId);

            DCPandariaSoO::LeaveOwnPhase(player);
        }

        static void SetDown(Player* player, Position const& goal)
        {
            // Not all on one spot, or the bots stand in each other.
            float const angle = frand(0.0f, 2.0f * float(M_PI));
            Position const spot = DCPandariaSoO::PointFrom(goal, frand(0.0f, 2.5f), angle);
            player->NearTeleportTo(spot.GetPositionX(), spot.GetPositionY(), goal.GetPositionZ() + 0.5f,
                goal.GetOrientation());
        }

        // The side of the leader of the player's group, whether he is here or not; without a group his own.
        static uint32 GetLeadersTeam(Player* player)
        {
            if (Group const* group = player->GetGroup())
                if (sCharacterCache->HasCharacterCacheEntry(group->GetLeaderGUID()))
                    return sCharacterCache->GetCharacterTeamByGuid(group->GetLeaderGUID());

            return Player::TeamIdForRace(player->getRace(true));
        }

        static bool IsBeachLeader(uint32 entry)
        {
            return std::any_of(std::begin(BeachLeaders), std::end(BeachLeaders), [entry](BeachLeader const& leader)
            {
                return leader.Entry == entry;
            });
        }

        void ShowBeachAlly(Creature* ally) const
        {
            // The soldiers stand in the data as those of the Horde. The core asks GetCreatureEntry only for "none".
            if (DCPandariaSoO::GetTeam(this) == TEAM_ALLIANCE)
            {
                uint32 const entry = ally->GetEntry() == NPC_SUNREAVER_MAGUS ? uint32(NPC_ALLIANCE_VANGUARD_2)
                    : ally->GetEntry() == NPC_SUNREAVER_SENTINEL ? uint32(NPC_ALLIANCE_VANGUARD)
                    : ally->GetEntry() == NPC_SUNREAVER_CONSTRUCT ? uint32(NPC_ALLIANCE_VANGUARD_1) : 0;
                if (entry)
                {
                    ally->UpdateEntry(entry, ally->GetCreatureData(), true, true);
                    ally->SetOriginalEntry(entry);
                }
            }

            bool shown = GetData(DATA_GALAKRAS_PRE_EVENT) == DONE;
            for (BeachLeader const& leader : BeachLeaders)
                if (leader.Entry == ally->GetEntry() && leader.Team != DCPandariaSoO::GetTeam(this))
                    shown = false;

            DCPandariaSoO::SetShown(ally, shown);
        }

        static bool IsPrisonPart(uint32 entry)
        {
            return entry >= GO_NORTH_PRISON_B && entry <= GO_SOUTH_PRISON_A;
        }

        static bool IsSpoilsLever(uint32 entry)
        {
            return entry >= GO_DEFENSE_SYSTEM_LEVER_LOW_RIGHT && entry <= GO_DEFENSE_SYSTEM_LEVER_LOW_LEFT;
        }

        static void SetSpoilsObject(GameObject* go, bool usable)
        {
            if (usable)
            {
                go->RemoveGameObjectFlag(GO_FLAG_INTERACT_COND | GO_FLAG_NOT_SELECTABLE);
                return;
            }

            go->SetGoState(GO_STATE_READY);
            go->RemoveGameObjectFlag(GO_FLAG_IN_USE);
            go->SetGameObjectFlag(GO_FLAG_INTERACT_COND | GO_FLAG_NOT_SELECTABLE);
            go->SetLootState(GO_NOT_READY);
        }

        // Index into Entrances for a player who comes in now.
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

                if (player->IsAlive())
                {
                    WatchIntros(player);
                    if (WatchPassages(player))
                        continue;
                }

                // The dead as well: a body nobody can reach cannot be brought back to life.
                WatchFall(player);
            }
        }

        void WatchIntros(Player* player)
        {
            for (IntroZone const& zone : IntroZones)
                if (zone.Area.Contains(player->GetPosition()) && GetData(zone.Event) != DONE
                    && (zone.RequiredBoss == NoBoss || IsBossDone(zone.RequiredBoss)))
                    if (Creature* creature = DCPandariaSoO::FindCreature(this, zone.Creature))
                        DCPandariaSoO::SendAction(creature, zone.Action);
        }

        bool WatchPassages(Player* player)
        {
            for (Passage const& passage : Passages)
                if (passage.Area.Contains(player->GetPosition()) && GetData(passage.Event) == DONE
                    && (!passage.BotsOnly || DCPandariaSoO::IsBot(player)))
                {
                    SetDown(player, *passage.Goal);
                    return true;
                }

            return false;
        }

        void WatchCrossing(std::size_t index)
        {
            Crossing const& crossing = Crossings[index];
            if ((crossing.Event && GetData(crossing.Event) != DONE)
                || (crossing.Boss != NoBoss && GetBossState(crossing.Boss) != DONE))
                return;

            std::vector<Player*> left;
            bool isPlayerBeyond = false;
            bool isPlayerHere = false;
            bool isAnybodyUp = false;
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || !player->IsInWorld() || player->IsGameMaster() ||
                    player->GetMovementMgr().IsBeingTeleported())
                    continue;

                bool const isBehind = crossing.Behind.Contains(player->GetPosition());
                if (!DCPandariaSoO::IsBot(player))
                {
                    isPlayerHere = true;
                    if (player->IsAlive() && crossing.Beyond.Contains(player->GetPosition()))
                        isPlayerBeyond = true;
                }

                if (!isBehind)
                    continue;

                if (player->IsAlive() && !DCPandariaSoO::IsBot(player))
                    isAnybodyUp = true;
                left.push_back(player);
            }

            if (left.empty())
                return;

            // Bots alone: they get the time to look into the chest first.
            if (isPlayerHere)
                _aloneSeconds[index] = 0;
            else if (_aloneSeconds[index] < CrossingAloneSeconds)
            {
                ++_aloneSeconds[index];
                return;
            }

            if (isPlayerHere && !isPlayerBeyond)
                return;

            for (Player* player : left)
            {
                if (player->IsAlive())
                {
                    if (DCPandariaSoO::IsBot(player) && !player->IsInCombat())
                        SetDown(player, *crossing.Goal);
                }
                // Only bodies: a released ghost comes back through the way in.
                else if (!isAnybodyUp && !player->HasPlayerFlag(PLAYER_FLAGS_GHOST))
                    SetDown(player, *crossing.Goal);
            }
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
                        SetDown(player, Entrances[std::min<uint32>(GetEntrance(), DATA_SHA_OF_PRIDE + 1)]);

                    return;
                }

                if (!zone.Goal && player->GetPositionX() >= zone.Area.MinX && player->GetPositionX() <= zone.Area.MaxX
                    && player->GetPositionY() >= zone.Area.MinY && player->GetPositionY() <= zone.Area.MaxY
                    && player->GetPositionZ() >= zone.SafeAbove && StandsOnGround(player))
                    _safePlaces[player->GetGUID()] = player->GetPosition();
            }
        }

        static bool StandsOnGround(Player const* player)
        {
            float const ground = player->GetMapHeight(player->GetPositionX(), player->GetPositionY(),
                player->GetPositionZ() + 1.0f);
            return ground > INVALID_HEIGHT && std::abs(player->GetPositionZ() - ground) < 1.0f;
        }

        ObjectGuid _cho;
        ObjectGuid _poolStalker;
        std::array<ObjectGuid, 2> _cannons;         // south, north
        std::array<ObjectGuid, 2> _ropes;
        std::array<ObjectGuid, 2> _portcullises;
        std::array<ObjectGuid, 2> _gunners;
        std::array<ObjectGuid, 2> _shaRoomLeaders;  // Jaina, Lor'themar
        GuidVector _defenders;
        GuidVector _portals;
        GuidVector _beachAllies;
        GuidVector _snipers;
        GuidVector _spoilsObjects;
        GuidVector _laserArrays;
        GuidVector _shaVortexes;
        GuidVector _shaVortexWalls;
        GuidVector _garroshOutro;
        ObjectGuid _wayOut;
        std::array<uint32, std::size(Crossings)> _aloneSeconds = { };
        std::unordered_map<ObjectGuid, Position> _safePlaces;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_siege_of_orgrimmar_InstanceMapScript(map);
    }
};

void AddSC_instance_siege_of_orgrimmar_dc()
{
    new instance_siege_of_orgrimmar();
}
