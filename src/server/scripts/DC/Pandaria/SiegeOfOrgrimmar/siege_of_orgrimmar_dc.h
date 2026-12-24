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
 * Siege of Orgrimmar (map 1136): ids, the instance AI factory and the small helpers the files of the raid share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/SiegeOfOrgrimmar/siege_of_orgrimmar.h at
 * 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 * Four difficulties: 10, 25, 10 heroic, 25 heroic. The Raid Finder, Flex and achievement parts are not ported.
 *
 * Spells whose numbers differ between the difficulties have one id per difficulty here (spelldifficulty_dbc). A cast of
 * the MoP id picks the right one by itself; everything that looks at an aura has to ask for the running id. That is
 * what DCPandariaSoO::SpellFor and the functions built on it are for.
 */

#ifndef DEF_SIEGE_OF_ORGRIMMAR_DC_H
#define DEF_SIEGE_OF_ORGRIMMAR_DC_H

#include "Containers.h"
#include "Creature.h"
#include "CreatureAIImpl.h"
#include "DC/CrossSystem/PhaseLayers.h"
#include "EventProcessor.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "Position.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "WorldSession.h"
#include <algorithm>
#include <cmath>
#include <functional>
#include <vector>

namespace SiegeOfOrgrimmar
{
#define SoOScriptName "instance_siege_of_orgrimmar"
constexpr char const* DataHeader = "SOO";

uint32 const EncounterCount = 14;
uint32 const MapSiegeOfOrgrimmar = 1136;

enum SoODataTypes
{
    // Encounters, in the order of the raid
    DATA_IMMERSEUS              = 0,
    DATA_FALLEN_PROTECTORS      = 1,            // the creature: Rook Stonetoe, who leads the fight
    DATA_NORUSHEN               = 2,            // the creature: the Amalgam of Corruption (summoned)
    DATA_SHA_OF_PRIDE           = 3,
    DATA_GALAKRAS               = 4,
    DATA_IRON_JUGGERNAUT        = 5,
    DATA_KORKRON_DARK_SHAMANS   = 6,            // the creature: Earthbreaker Haromm
    DATA_GENERAL_NAZGRIM        = 7,
    DATA_MALKOROK               = 8,
    DATA_SPOILS_OF_PANDARIA     = 9,
    DATA_THOK                   = 10,
    DATA_SIEGECRAFTER_BLACKFUSE = 11,
    DATA_PARAGONS_OF_THE_KLAXXI = 12,           // the creature: the helper 71592, not one of the nine
    DATA_GARROSH_HELLSCREAM     = 13,

    // GetData / SetData, saved. NOT_STARTED, IN_PROGRESS or DONE where nothing else is said. Ten places per part; a new
    // event takes a free number of its part and never moves the others, or the saves of running raids turn wrong.
    DATA_EVENT_FIRST            = 100,

    DATA_AQUEOUS_DEFENDERS      = 100,          // DONE: the three defenders are dead, Immerseus can be fought
    DATA_CHO_IMMERSEUS_EVENT    = 101,          // DONE: Cho has gone up the waters to Immerseus
    DATA_PROTECTORS_PRE_EVENT   = 102,          // DONE: the plate has broken the Massive Ancient Door
    DATA_NORUSHEN_PRE_EVENT_1   = 103,          // DONE: Zeal is dead, the wall and the Ornate Door are open
    DATA_NORUSHEN_PRE_EVENT_2   = 104,          // DONE: Norushen and Cho have spoken, he can be asked to start
    DATA_SHA_OF_PRIDE_PRE_EVENT = 105,          // DONE: the Lingering Corruption is dead, the Sha of Pride comes out
    DATA_SHA_OF_PRIDE_PAST_EVENT = 106,         // DONE: the portals to Orgrimmar stand
    DATA_GROUP_TEAM             = 107,          // 0 = not known yet, else TeamId + 1. Read it with GetTeam()

    DATA_EVENT_PART_2           = 110,
    DATA_GALAKRAS_PRE_EVENT     = 110,          // DONE: the cannons on the beach are silent
    DATA_IRON_JUGGERNAUT_PAST_EVENT = 111,      // DONE: the Gates of Orgrimmar are open
    DATA_SHAMANS_PRISON         = 112,
    DATA_MOJKA_PRISONERS_COMBAT = 113,
    DATA_MOJKA_PRISONERS_LEAVE  = 114,
    DATA_THATUNG_PRISONERS_LEAVE = 115,
    DATA_PRISONERS_COUNT        = 116,          // a number
    DATA_BEACH_CANNONS_COUNT    = 117,          // a number

    DATA_EVENT_PART_3           = 120,
    DATA_KORKRON_BARRACKS_EVENT = 120,
    DATA_THOK_PRE_EVENT         = 121,          // DONE: the Rex Door is open
    DATA_SIEGECRAFTER_PRE_EVENT = 122,

    DATA_EVENT_PART_4           = 130,
    DATA_PARAGON_PRE_EVENT      = 130,
    DATA_GARROSH_PRE_EVENT      = 131,

    DATA_EVENT_END              = 140,

    // GetData / SetData, not saved
    DATA_SHA_VORTEX             = 150,          // the collision around the realms of Garrosh: DONE opens it

    // Creatures: DCPandariaSoO::FindCreature(instance, DATA_...). Only those who stand there once.
    DATA_HE_SOFTFOOT            = 200,
    DATA_SUN_TENDERHEART        = 201,
    DATA_EMBODIED_ANGUISH       = 202,
    DATA_NORUSHEN_NPC           = 203,          // 71965, who starts the fight against the Amalgam
    DATA_NORUSHEN_SHA_ROOM      = 204,          // 71967, who helps against the Sha of Pride
    DATA_QUARANTINE_MEASURES    = 205,          // the middle of Norushen's room
    DATA_ZEAL                   = 206,
    DATA_CHO                    = 207,          // 73330, the one on the way in
    DATA_CHO_NORUSHEN           = 208,          // 72872 (summoned)
    DATA_OOZE_CONTROLLER        = 209,
    DATA_PRESSURE_PLATE         = 210,
    DATA_JAINA_SHA_ROOM         = 211,
    DATA_LORTHEMAR_SHA_ROOM     = 212,
    DATA_TARAN_ZHU              = 213,
    DATA_POOL_STALKER           = 214,          // the Invisible Stalker over the lower waters

    DATA_ZAELA                  = 230,
    DATA_LORTHEMAR              = 231,
    DATA_SYLVANAS               = 232,
    DATA_AETHAS                 = 233,
    DATA_VARIAN                 = 234,
    DATA_JAINA                  = 235,
    DATA_VEREESA                = 236,
    DATA_CANNON_SOUTH           = 237,          // the turrets and ropes of the two towers
    DATA_CANNON_NORTH           = 238,
    DATA_ROPE_SOUTH             = 239,
    DATA_ROPE_NORTH             = 240,
    DATA_VOLJIN                 = 241,
    DATA_BAINE                  = 242,
    DATA_NAZGRIM_GATE           = 243,          // 73939, on the wall over the gates
    DATA_TYRANDE                = 244,
    DATA_GLAIVE_THROWER         = 245,
    DATA_KARDRIS                = 246,
    DATA_AYSA                   = 247,
    DATA_JI                     = 248,
    DATA_KOMAK                  = 249,
    DATA_EITRIGG                = 250,
    DATA_DOYODA                 = 251,
    DATA_WILDHAMMER_SHAMAN      = 252,
    DATA_RUNTHAK                = 253,
    DATA_GROLDAR                = 254,
    DATA_GAMON                  = 255,

    DATA_MALKOROK_CONTROLLER    = 270,
    DATA_ANCIENT_MIASMA         = 271,
    DATA_MANTID_SPOILS_1        = 272,
    DATA_MANTID_SPOILS_2        = 273,
    DATA_MOGU_SPOILS_1          = 274,
    DATA_MOGU_SPOILS_2          = 275,
    DATA_AKOLIK                 = 276,
    DATA_GORAI                  = 277,
    DATA_MONTAK                 = 278,
    DATA_GASTROPOD              = 279,
    DATA_AGGRON                 = 280,
    DATA_GORODAN                = 281,
    DATA_SHANNA                 = 282,
    DATA_SIEGECRAFTER_HELPER    = 283,
    DATA_SIEGECRAFTER_VEHICLE   = 284,
    DATA_GUNNER_1               = 285,
    DATA_GUNNER_2               = 286,

    DATA_KILRUK                 = 300,
    DATA_XARIL                  = 301,
    DATA_KAZTIK                 = 302,
    DATA_KORVEN                 = 303,
    DATA_IYYOKUK                = 304,
    DATA_KAROZ                  = 305,
    DATA_SKEER                  = 306,
    DATA_RIKKAL                 = 307,
    DATA_HISEK                  = 308,
    DATA_MANTID_AMBER           = 309,
    DATA_HEART_OF_YSHAARJ       = 310,
    DATA_THRALL                 = 311,
    DATA_SAURFANG               = 312,
    DATA_GUNSHIP_MAIN_CANNON    = 313,

    // Gameobjects: DCPandariaSoO::FindObject(instance, DATA_...)
    DATA_DOOR_ANCIENT           = 400,
    DATA_WALL_SHA_ENERGY        = 401,
    DATA_DOOR_ORNATE            = 402,
    DATA_PRISON_FLOOR_FIRST     = 403,          // + number of the prison (see SoOPrisons)
    DATA_PRISON_FLOOR_SOUTH     = 403,
    DATA_PRISON_FLOOR_WEST      = 404,
    DATA_PRISON_FLOOR_NORTH     = 405,
    DATA_PRISON_FLOOR_EAST      = 406,
    DATA_PRISON_PART_FIRST      = 407,          // + 3 * number of the prison + part (A, B, C)
    DATA_PRISON_PART_LAST       = 418,
    DATA_CHEST_IMMERSEUS        = 419,          // the chests: one object per difficulty, all of them have this number
    DATA_CHEST_SHA_OF_PRIDE     = 420,

    DATA_GATES_OF_ORGRIMMAR     = 440,
    DATA_PORTCULLIS_SOUTH       = 441,
    DATA_PORTCULLIS_NORTH       = 442,

    DATA_SPOILS_STOCKPILE       = 460,
    DATA_SPOILS_CHEST           = 461,
    DATA_SPOILS_ACCESS_LOW_LEFT = 463,
    DATA_SPOILS_ACCESS_LOW_RIGHT = 464,
    DATA_SPOILS_ACCESS_HIGH_RIGHT = 465,
    DATA_SPOILS_ACCESS_HIGH_LEFT = 466,
    DATA_SPOILS_CROSS_RIGHT     = 467,
    DATA_SPOILS_CROSS_LEFT      = 468,
    DATA_SPOILS_LEVER_LOW_RIGHT = 469,
    DATA_SPOILS_LEVER_UP_RIGHT  = 470,
    DATA_SPOILS_LEVER_UP_LEFT   = 471,
    DATA_SPOILS_LEVER_LOW_LEFT  = 472,
    DATA_DOOR_REX               = 473,
    DATA_CAGE_THRICE_LOCKED     = 474,
    DATA_DOOR_BLACKFUSE         = 475,

    DATA_DOOR_PARAGONS          = 490,
    DATA_AMBER_PARAGONS         = 491,
    DATA_DOOR_GARROSH_SW        = 492,
    DATA_DOOR_GARROSH_SE        = 493,
    DATA_HEART_CACHE            = 494
};

uint32 const PERSIST_DATA_COUNT = DATA_EVENT_END - DATA_EVENT_FIRST;

// Creatures no data numbers exist for (more than one of them, or summoned) are asked for by their entry.
enum SoOCreatures : uint32
{
    // Immerseus
    NPC_IMMERSEUS                        = 71543,
    NPC_SHA_PUDDLE                       = 71603,
    NPC_CONTAMINATED_PUDDLE              = 71604,
    NPC_SHA_BOLT                         = 71544,
    NPC_SWIRL                            = 71548,
    NPC_SWIRL_TARGET                     = 71550,
    NPC_CONGEALED_SHA                    = 71642,
    NPC_SHA_POOL                         = 71611,

    // Fallen Protectors
    NPC_ROOK_STONETOE                    = 71475,
    NPC_HE_SOFTFOOT                      = 71479,
    NPC_SUN_TENDERHEART                  = 71480,
    NPC_EMBODIED_MISERY                  = 71476,
    NPC_EMBODIED_SORROW                  = 71481,
    NPC_EMBODIED_GLOOM                   = 71477,
    NPC_EMBODIED_ANGUISH                 = 71478,
    NPC_EMBODIED_DESPAIR                 = 71474,
    NPC_EMBODIED_DESPERATION             = 71482,
    NPC_DESPAIR_SPAWN                    = 71712,
    NPC_DESPERATION_SPAWN                = 71993,
    NPC_GOLDEN_LOTUS_TRIGGER_1           = 71711,
    NPC_GOLDEN_LOTUS_TRIGGER_2           = 71684,
    NPC_GOLDEN_LOTUS_TRIGGER_3           = 71686,

    // Norushen
    NPC_NORUSHEN                         = 71965,
    NPC_NORUSHEN_SHA_ROOM                = 71967,
    NPC_AMALGAM_OF_CORRUPTION            = 72276,
    NPC_QUARANTINE_MEASURES              = 72669,

    // Amalgam of Corruption.
    NPC_BLIND_HATRED                     = 72565,
    NPC_PURIFYING_LIGHT                  = 72065,
    NPC_GREATER_CORRUPTION               = 72001,
    NPC_TITANIC_CORRUPTION               = 72051,
    NPC_MANIFESTATION_TRIAL              = 71977,
    NPC_MANIFESTATION                    = 72264,
    NPC_ESSENCE_TRIAL                    = 71976,
    NPC_ESSENCE                          = 72263,
    NPC_RESIDUAL_CORRUPTION              = 72550,

    // Greater Corruption fight NPC's.
    NPC_TRIAL_LEVEN                      = 71995,
    NPC_TRIAL_ROOK                       = 71996,
    NPC_TRIAL_SUN                        = 72000,

    // Sha of Pride
    NPC_SHA_OF_PRIDE                     = 71734,
    NPC_REFLECTION                       = 72172,
    NPC_MANIFESTATION_OF_PRIDE           = 71946,
    NPC_RIFT_OF_CORRUPTION               = 72846,
    NPC_SHADOW_PRISON                    = 72017,

    // Galakras
    NPC_GALAKRAS                         = 72249,
    NPC_ZAELA                            = 72248,
    NPC_MASTER_CANNONEER_DAGRYN          = 72356,
    NPC_HIGH_ENFORCER_THRANOK            = 72355,
    NPC_LIEUTENANT_KRUGRUK               = 72357,
    NPC_KORGRA_THE_SNAKE                 = 72456,
    NPC_DEMOLITIONS_EXPERT               = 73550,
    NPC_DEMOLITIONS_ASSISTANT            = 73551,
    NPC_DRAGONMAW_FLAMESLINGER           = 72353,
    NPC_GALAKRAS_DRAGONMAW_BONECRUSHER   = 72945,
    NPC_GALAKRAS_DRAGONMAW_TIDAL_SHAMAN  = 72958,
    NPC_GALAKRAS_DRAGONMAW_GRUNT         = 72941,
    NPC_GALAKRAS_DRAGONMAW_GRUNT_H       = 73530,
    NPC_GALAKRAS_DRAGONMAW_FLAGBEARER    = 72942,
    NPC_GALAKRAS_DRAGONMAW_EBON_STALKER  = 72352,
    NPC_GALAKRAS_DRAGONMAW_PROTO_DRAKE   = 72943,
    NPC_GALAKRAS_KORKRON_DEMOLISHER      = 72947,
    NPC_ARCHMAGE_AETHAS_SUNREAVER        = 73909,
    NPC_LORTHEMAR_THERON                 = 72560,
    NPC_LADY_SYLVANAS_WINDRUNNER         = 72561,
    NPC_SUNREAVER_MAGUS                  = 72581,
    NPC_SUNREAVER_SENTINEL               = 72579,
    NPC_SUNREAVER_CONSTRUCT              = 72580,
    NPC_ALLIANCE_VANGUARD                = 72549,
    NPC_ALLIANCE_VANGUARD_1              = 72548,
    NPC_ALLIANCE_VANGUARD_2              = 72534,
    NPC_KING_VARIAN_WRYNN                = 72311,
    NPC_LADY_JAINA_PROUDMOORE            = 72302,
    NPC_VEREESA_WINDRUNNER               = 73910,
    NPC_ROPE                             = 73920,
    NPC_ANTI_AIR_CANNON                  = 72408,

    // Iron Juggernaut
    NPC_IRON_JUGGERNAUT                  = 71466,
    NPC_CRAWLER_MINE                     = 72050,
    NPC_BORER_DRILL                      = 71906,
    NPC_IJ_SAWBLADE                      = 71469,
    NPC_IJ_CANNON_1                      = 71468,
    NPC_IJ_CANNON_2                      = 71913,
    NPC_IJ_TOP_CANNON                    = 71484,
    NPC_IJ_TAIL_GUN                      = 71914,
    NPC_CUTTER_BEAM_STALKER_TARGET       = 73891,
    NPC_CUTTER_LASER                     = 72026,
    NPC_EXPLOSIVE_TAR                    = 71950,

    // Kor'Kron Dark Shamans
    NPC_EARTHBREAKER_HAROMM              = 71859,
    NPC_WAVEBINDER_KARDRIS               = 71858,
    NPC_DARKFANG                         = 71921,
    NPC_BLOODCLAW                        = 71923,
    NPC_FOULSTREAM_TOTEM                 = 71916,
    NPC_ASHFLARE_TOTEM                   = 71917,
    NPC_FOUL_SLIME                       = 71825,
    NPC_ASHEN_ELEMENTAL                  = 71827,
    NPC_TOXIC_STORM                      = 71801,
    NPC_TOXIC_TORNADO                    = 71817,
    NPC_FALLING_ASH                      = 71789,
    NPC_RUSTED_IRON_TOTEM                = 71918,
    NPC_IRON_TOMB                        = 71941,

    // General Nazgrim
    NPC_GENERAL_NAZGRIM                  = 71515,
    NPC_ORGRIMMAR_FAITHFUL               = 71715,
    NPC_KORKRON_IRONBLADE                = 71770,
    NPC_KORKRON_ARCWEAVER                = 71771,
    NPC_KORKRON_ASSASSIN                 = 71772,
    NPC_KORKRON_WARSHAMAN                = 71773,
    NPC_KORKRON_BANNER                   = 71626,
    NPC_RAVAGER                          = 71762,
    NPC_HEROIC_SHOCKWAVE                 = 71697,
    NPC_KORKRON_SNIPER                   = 71656,

    // Malkorok
    NPC_MALKOROK                         = 71454,
    NPC_IMPLOSION                        = 71470,
    NPC_ANCIENT_MIASMA                   = 71513,
    NPC_ARCING_SMASH                     = 71455,
    NPC_MALKOROK_CONTROLLER              = 71459,
    NPC_LIVING_CORRUPTION                = 71644,

    // Spoils ofPandaria
    NPC_SPOILS_OF_PANDARIA               = 71889,
    NPC_MODIFIED_ANIMA_GOLEM             = 71395,
    NPC_MOGU_SHADOW_RITUALIST            = 71393,
    NPC_SHADOW_RITUALIST_PHYLACTERY      = 71392,
    NPC_ZARTHIK_AMBER_PRIEST             = 71397,
    NPC_SETTHIK_WIELDER                  = 71405,
    NPC_ANIMATED_STONE_MOGU              = 71380,
    NPC_BURIAL_URN                       = 71382,
    NPC_SPARK_OF_LIFE                    = 71433,
    NPC_STONE_STATUE                     = 72535,
    NPC_QUILEN_GUARDIANS                 = 72223,
    NPC_QUILEN_GUARDIANS_MAIN            = 71378,
    NPC_SRITHIK_BOMBARDIER               = 71385,
    NPC_KORTHIK_WARCALLER                = 71383,
    NPC_AMBER_ENCASED_KUNCHONG           = 71388,
    NPC_ANCIENT_BREWMASTER_SPIRIT        = 71427,
    NPC_WISE_MISTWEAVER_SPIRIT           = 71428,
    NPC_NAMELESS_WINDWALKER_SPIRIT       = 71430,
    NPC_JUN_WEI                          = 73723,
    NPC_KUN_DA                           = 71408,
    NPC_XIANG_LIN                        = 73725,
    NPC_ZU_YIN                           = 73724,
    NPC_COMMANDER_TIK                    = 73951,
    NPC_COMMANDER_IKTAL                  = 73948,
    NPC_COMMANDER_NAKAZ                  = 73949,
    NPC_SPOILS_LEVER                     = 72281,
    NPC_MANTID_SPOILS_1                  = 73721,
    NPC_MOGU_SPOILS_1                    = 73720,
    NPC_MOGU_SPOILS_2                    = 73722,
    NPC_MANTID_SPOILS_2                  = 71512,
    NPC_STAFF_OF_RESONATING_WATER        = 72810,
    NPC_BLADE_OF_HUNDRED_STEPS           = 72787,
    NPC_CLAW_OF_BURNING_ANGER            = 72828,
    NPC_UNSTABLE_SPARK                   = 73104,

    // Thok the Bloothirsty
    NPC_THOK_THE_BLOODTHIRSTY            = 71529,
    NPC_KORKRON_JAILER                   = 71658,
    NPC_AKOLIK                           = 71742,
    NPC_WATERSPEAKER_GORAI               = 71749,
    NPC_MONTAK                           = 71763,
    NPC_TESLA_COIL                       = 73198,
    NPC_THOK_INVISIBLE_MAN               = 69595,
    NPC_SHOCK_COLLAR                     = 71645,
    NPC_FOOTS_COLLAR                     = 73200,
    NPC_BODY_STALKER                     = 71787,
    NPC_INKGILL_CAPTIVE                  = 71753,
    NPC_SKUMBLADE_CAPTIVE                = 71744,
    NPC_GAI_CHO_REFUGEE                  = 71764,
    NPC_ICE_TOMB                         = 69398,
    NPC_CAPTIVE_CAVE_BAT                 = 73522,
    NPC_STARVED_YETI                     = 73526,
    NPC_MONSTROUS_GASTROPOD              = 73164,

    // Siegecrafter Blackfuse
    NPC_SIEGECRAFTER_BLACKFUSE           = 71504,
    NPC_SIEGECRAFTER_BLACKFUSE_1         = 72694,
    NPC_AUTOMATED_SHREDDER               = 71591,
    NPC_SHOCKWAVE_MISSILE_CASTER_STALKER = 72710,
    NPC_SHOCKWAVE_MISSILE                = 72052,
    NPC_SIEGECRAFTER_HELPER              = 71520,
    NPC_LASER_ARRAY_TARGET_VEHICLE       = 71912,
    NPC_LASER_ARRAY                      = 71910,
    NPC_LASER_TARGET_BUNNY               = 71740,
    NPC_DISASSEMBLED_CRAWLER_MINES       = 71790,
    NPC_DEACTIVATED_MISSILE_TURRET       = 71606,
    NPC_DEACTIVATED_LASER_TURRET         = 71751,
    NPC_DEACTIVATED_ELECTROMAGNET        = 71694,
    NPC_ACTIVATED_LASER_TURRET_BASE      = 72015,
    NPC_ACTIVATED_LASER_TURRET           = 71752,
    NPC_ACTIVATED_ELECTROMAGNET          = 71696,
    NPC_ACTIVATED_MISSILE_TURRET         = 71638,
    NPC_ACTIVATED_MISSILE_TURRET_BASE    = 72027,
    NPC_SIEGECRAFTER_CRAWLER_MINE        = 71788,
    NPC_ACTIVATED_CRAWLER_MINE_VEHICLE   = 71795,
    NPC_SAWBLADE                         = 71532,
    NPC_DEACTIVATED_DEATHDEALER_TURRET   = 72904,
    NPC_ACTIVATED_DEATHDEALER_TURRET     = 72905,
    NPC_OVERCHARGED_CRAWLER_MINE         = 72668,
    NPC_OVERCHARGED_LASER_TURRET         = 72773,
    NPC_OVERCHARGED_MISSILE_TURRET       = 72831,
    NPC_OVERCHARGED_ELECTROMAGNET        = 73387,
    NPC_SHOCKWAVE_MISSILE_HC             = 72832,

    // Paragons of the Klaxxi
    NPC_KILRUK_THE_WIND_REAVER           = 71161,
    NPC_XARIL_THE_POISONED_MIND          = 71157,
    NPC_KAZTIK_THE_MANIPULATOR           = 71156,
    NPC_KORVEN_THE_PRIME                 = 71155,
    NPC_IYYOKUK_THE_LUCID                = 71160,
    NPC_KAROZ_THE_LOCUST                 = 71154,
    NPC_SKEER_THE_BLOODSEEKER            = 71152,
    NPC_RIKKAL_THE_DISSECTOR             = 71158,
    NPC_HISEK_THE_SWARMKEEPER            = 71153,
    NPC_PARAGON_OF_THE_KLAXXI            = 71592,
    NPC_MANTID_AMBER                     = 71628,
    NPC_IMPACT_JUMP_TARGET               = 71309,
    NPC_AMBER                            = 71407,
    NPC_BLOOD                            = 71542,
    NPC_AMBER_BOMB                       = 71691,
    NPC_HUNGRY_KUNCHONG                  = 71420,
    NPC_AMBER_PARASITE                   = 71578,

    // Garrosh Hellscream
    NPC_GARROSH_HELLSCREAM               = 71865,
    NPC_SIEGE_ENGINEER                   = 71984,
    NPC_WARBRINGER_KORKRON               = 71979,
    NPC_WOLF_RIDER_FARSEER               = 71983,
    NPC_DESECRATED_WEAPON                = 72154,
    NPC_DESECRATED_WEAPON_EMPOWERED      = 72198,
    NPC_IRON_STAR                        = 71985,
    NPC_HEART_OF_YSHAARJ                 = 72215,
    NPC_SHA_VORTEX                       = 72239,
    NPC_EMBODIED_DESPAIR_GARROSH         = 72238,
    NPC_EMBODIED_FEAR                    = 72237,
    NPC_EMBODIED_DOUBT                   = 72236,
    NPC_MINION_OF_YSHAARJ                = 72272,
    NPC_HEART_OF_YSHAARJ_REALM           = 72228,
    NPC_UNSTABLE_IRON_STAR               = 73059,
    NPC_GUNSHIP_MAIN_CANNON              = 73258,
    NPC_GUNSHIP_SMALL_CANNON             = 73262,
    NPC_MANIFESTATION_OF_RAGE            = 73253,

    // Misc
    NPC_TORMENTED_INITIATE               = 73349,
    NPC_INVISIBLE_STALKER                = 73192,
    NPC_FALLEN_POOL_TENDER               = 73342,
    NPC_AQUEOUS_DEFENDER                 = 73191,
    NPC_LESSER_SHA_PUDDLE                = 73197,
    NPC_LESSER_CONTAMINATED_PUDDLE       = 73260,
    NPC_VORTEX                           = 73409,
    NPC_LOREWALKER_CHO                   = 73330,
    NPC_CHO_NORUSHEN                     = 72872,
    NPC_FRAGMENT_OF_PRIDE                = 72655,
    NPC_AMALGAMATED_HUBRIS               = 72658,
    NPC_LINGERING_CORRUPTION             = 72791,
    NPC_OOZE_CONTROLLER                  = 73222,
    NPC_PRESSURE_PLATE                   = 73124,
    NPC_KLAXXI_SKIRMISHER                = 73012,
    NPC_KORTHIK_HONOR_GUARD              = 72954,
    NPC_SRATHIK_AMBER_MASTER             = 72929,
    NPC_KOVOK                            = 72927,
    NPC_RESONATING_AMBER                 = 72966,
    NPC_LORTHEMAR_PRIDE_ROOM             = 73605,
    NPC_JAINA_PRIDE_ROOM                 = 73598,
    NPC_TARAN_ZHU_PRIDE                  = 72779,
    NPC_AYSA_CLOUDSINGER                 = 72438,
    NPC_JI_FIREPAW                       = 72454,
    NPC_EITRIGG                          = 72432,
    NPC_OVERSEER_KOMAK                   = 72455,
    NPC_DRAGONMAW_TIDAL_SHAMAN           = 72367,
    NPC_DRAGONMAW_CANNONEER              = 72365,
    NPC_DRAGONMAW_BONECRUSHER            = 72354,
    NPC_DRAGONMAW_ELITE_GRUNT            = 72350,
    NPC_DRAGONMAW_FLAGBEARER             = 72351,
    NPC_ZEAL                             = 72661,
    NPC_VANITY                           = 72662,
    NPC_PORTAL_TO_ORGRIMMAR              = 73536,
    NPC_KORKRON_ELITE_SNIPER             = 72261,
    NPC_BAINE_BLOODHOOF                  = 73941,
    NPC_VOLJIN                           = 73942,
    NPC_NAZGRIM_PRE_EVENT                = 73939,
    NPC_TYRANDE_WHISPERWIND              = 73962,
    NPC_OVERLORD_RUNTHAK                 = 72191,
    NPC_GROLDAR                          = 72145,
    NPC_BLOOD_POOL                       = 72781,
    NPC_DARKSPEAR_WARRIOR                = 73859,
    NPC_NIGHT_ELF_SENTINEL               = 73963,
    NPC_GLAIVE_THROWER                   = 73961,
    NPC_GENERAL_FLY_BUNNY                = 67237,
    NPC_KORKRON_GRUNT                    = 73964,
    NPC_BLIND_BLADEMASTER                = 72131,
    NPC_KORKRON_DARK_SHAMAN              = 72451,
    NPC_KORKRON_SHADOWMAGE               = 72150,
    NPC_KORKRON_OVERSEER                 = 72421,
    NPC_OVERSEER_MOJKA                   = 72490,
    NPC_OVERSEER_THATUNG                 = 72496,
    NPC_TREASURE_GUARD                   = 72434,
    NPC_KORKRON_DIRE_WOLF                = 72452,
    NPC_MOKVAR_THE_TREASURER             = 72433,
    NPC_POISON_BOLT_TOTEM                = 72562,
    NPC_DOYODA                           = 72486,
    NPC_WILDHAMMER_SHAMAN                = 72640,
    NPC_HELLSCREAM_DEMOLISHER            = 72194,
    NPC_GAMON                            = 72192,
    NPC_DOOMLORD                         = 72564,
    NPC_KORKRON_BLOOD_AXE                = 72728,
    NPC_KORKRON_GUNNER                   = 72784,
    NPC_KORKRON_DARK_FARSEER             = 72770,
    NPC_KORKRON_WAR_WOLF                 = 72768,
    NPC_KORKRON_SIEGEMASTER              = 72903,
    NPC_HELLSCREAM_ANNIHILATOR           = 72847,
    NPC_KORKRON_SKULL_SPLITTER           = 72744,
    NPC_ORGRIMMAR_PEON_2                 = 72893,
    NPC_CORRUPTED_SKULLSPLITTER          = 72983,
    NPC_KORKRON_IRON_SCORPION            = 73194,
    NPC_KORKRON_WILD_GUN                 = 73250,
    NPC_SLG_GENERIC_MOP                  = 68553,
    NPC_KORKRON_JAILER_TRASH             = 73195,
    NPC_RESISTANCE_TOTEM                 = 72643,
    NPC_ARCWEAVER_REINFORCEMENTS         = 73153,
    NPC_BRUTE_REINFORCEMENTS             = 73155,
    NPC_STOREROOM_GUARD                  = 73152,
    NPC_BLACKFUSE_SELLSWORD              = 73091,
    NPC_BLACKFUSE_ENGINEER               = 73095,
    NPC_AGGRON                           = 72981,
    NPC_BLACKFUSE_KORKRON_OVERSEER       = 73098,
    NPC_SHANNA_SPARKFIZZ                 = 72986,
    NPC_GORODAN                          = 72964,
    NPC_BEACH_CANNON                     = 72358,
    NPC_LEVER_KORKRON_BARRACKS           = 73461,
    NPC_KORKRON_IRON_SENTINEL            = 73904,
    NPC_WAR_MASTER_KRAGG                 = 73775,
    NPC_THRESHER_TURRET                  = 73742,
    NPC_BOMB_SPAWNER                     = 74028,
    NPC_THRALL_GARROSH_EVENT             = 73483,
    NPC_BLOOD_OF_YSHAARJ_TRIGGER         = 73411,
    NPC_HARBINGER_OF_YSHAARJ             = 73452,
    NPC_KORKRON_REAPER                   = 73414,
    NPC_ICHOR_OF_YSHAARJ                 = 73415,
    NPC_KORKRON_GUNNER_RP                = 74158,
    NPC_GAMON_CHAINS_BUNNY               = 54020,
    NPC_OVERLORD_SAURFANG                = 73716,
    NPC_KORKRON_TRAINING_DUMMY           = 32666,
    NPC_DANCING_FLAME                    = 61795,
    NPC_ENRAGED_MUSHAN_BEAST             = 73185,
    NPC_STARVED_YETI_TRASH               = 73184,
    NPC_SHA_CLOUD                        = 72588,
    NPC_SPIKE_MINE                       = 72656,
    NPC_SHIMRA                           = 72492,
    NPC_TRAK_GEN                         = 72493,
    NPC_ZAZO                             = 72484,
    NPC_GOMA                             = 72485,
    NPC_SAROK                            = 72483,
    NPC_THERAMORE_CITIZEN                = 72498,
    NPC_TEARS_OF_THE_VALE                = 73638,
    NPC_CHO_SHA_ROOM                     = 61348,

    // Garrosh Outro
    NPC_STORMWIND_ROYAL_GUARD            = 73600,
    NPC_ORGRIMMAR_GRUNT                  = 73602,
    NPC_IRONFORGE_GUARD                  = 74218,
    NPC_DARNASSUS_SENTINEL               = 74219,
    NPC_TYRANDE_WHISPERWIND_GARROSH      = 74216,
    NPC_ANDUIN_WRYNN_GARROSH             = 73607,
    NPC_TINKER_MEKKATORQUE_GARROSH       = 74217,
    NPC_LOREWALKER_CHO_GARROSH           = 73318,
    NPC_TARAN_ZHU_GARROSH                = 73593,
    NPC_GALLYWIX_GARROSH                 = 73604,
    NPC_SYLVANAS_GARROSH                 = 73606,
    NPC_THRALL_GARROSH                   = 73591,
    NPC_VOLJIN_GARROSH                   = 73597,
    NPC_BAINE_GARROSH                    = 73603,
    NPC_MOIRA_GARROSH                    = 70279,
    NPC_VARIAN_GARROSH                   = 73592,
    NPC_FADING_BREATH                    = 73335
};

enum SoOGameObjects : uint32
{
    GO_SHA_FIELD                       = 221611,
    GO_IMMERSEUS_DOOR                  = 221245,
    GO_MASSIVE_ANCIENT_DOOR            = 221663,
    GO_SHA_ENERGY_WALL                 = 221602,
    GO_GARROSH_SOUTH_WEST_DOOR         = 221440,
    GO_GARROSH_SOUTH_EAST_DOOR         = 221439,
    GO_GARROSH_SHA_VORTEX              = 221132,
    GO_WAY_OUT                         = 223227,
    GO_MYSTERIOUS_ORNATE_DOOR          = 221620,
    GO_TEARS_OF_THE_VALE               = 232092,
    GO_TEARS_OF_THE_VALE_25            = 632092,
    GO_TEARS_OF_THE_VALE_HC            = 233028,
    GO_TEARS_OF_THE_VALE_25HC          = 633028,

    // Norushen - Quarantine Zone
    GO_LIGHT_CONTAINMENT_WALL1         = 223142,
    GO_LIGHT_CONTAINMENT_WALL2         = 223143,
    GO_LIGHT_CONTAINMENT_WALL3         = 223144,
    GO_LIGHT_CONTAINMENT_WALL4         = 223145,
    GO_LIGHT_CONTAINMENT_CEIL          = 223146,
    GO_LIGHT_CONTAINMENT_FLOOR         = 223147,
    GO_NORUSHEN_EXIT                   = 221447,
    GO_PRIDE_ENTRANCE                  = 221446,

    // Sha of Pride - Prisons
    GO_N_PRISON_FLOOR                  = 221677,
    GO_S_PRISON_FLOOR                  = 221679,
    GO_E_PRISON_FLOOR                  = 221678,
    GO_W_PRISON_FLOOR                  = 221676,
    GO_SKYROOM_FLOOR                   = 222679,

    // North
    GO_NORTH_PRISON_A                  = 221755,
    GO_NORTH_PRISON_B                  = 221750,
    GO_NORTH_PRISON_C                  = 221754,

    // South
    GO_SOUTH_PRISON_A                  = 221761,
    GO_SOUTH_PRISON_B                  = 221760,
    GO_SOUTH_PRISON_C                  = 221756,

    // East
    GO_EAST_PRISON_A                   = 221753,
    GO_EAST_PRISON_B                   = 221751,
    GO_EAST_PRISON_C                   = 221752,

    // West
    GO_WEST_PRISON_A                   = 221758,
    GO_WEST_PRISON_B                   = 221759,
    GO_WEST_PRISON_C                   = 221757,
    GO_VAULT_OF_FORBIDDEN_TREASURES    = 232164,
    GO_VAULT_OF_FORBIDDEN_TREASURES_25 = 632164,
    GO_VAULT_OF_FORBIDDEN_TREASURES_HC = 233029,
    GO_VAULT_OF_FORBIDDEN_TREASURES_25HC = 633029,

    // Galakras
    GO_PORTCULLIS                      = 223044,

    // Iron Juggernaut
    GO_THE_GATES_OF_ORGRIMMAR          = 223739,
    GO_JUGGERNAUT_WIND_DOOR            = 223219,
    GO_NAZGRIM_ENTRY_DOOR              = 223276,
    GO_NAZGRIM_EXIT_DOOR               = 221793,
    GO_RUSTED_IRON_PORTCULLIS          = 223231,
    GO_DARK_SHAMANS_FRONTGATE          = 223814,
    GO_KORKRON_CAGE                    = 221563,
    GO_KORKRON_CAGE_2                  = 221564,
    GO_IRON_TOMB                       = 220864,

    // Malkorok
    GO_JAGGED_IRON_GATE_ENTRANCE       = 221784,
    GO_JAGGED_IRON_GATE_EXIT           = 221785,
    GO_UNDERHOLD_DOOR_1                = 221622,
    GO_UNDERHOLD_DOOR_2                = 221911,
    GO_UNDERHOLD_DOOR_3                = 223056,

    // Spoils of Pandaria
    GO_SECURED_STOCKPILE_OF_SPOILS     = 220823,
    GO_SPOILS_CHEST                    = 232166,
    GO_SPOILS_CHEST_25                 = 632166,
    GO_SPOILS_CHEST_HC                 = 233030,
    GO_SPOILS_CHEST_25HC               = 633030,
    GO_SPOILS_IRON_GATE_1              = 221800,
    GO_SPOILS_IRON_GATE_2              = 221801,
    GO_SPOILS_IRON_GATE_3              = 221798,
    GO_SPOILS_IRON_GATE_4              = 221799,
    GO_MASSIVE_IRONBOUND_DOOR          = 223058,
    GO_SPOILS_ACCESS_LOW_LEFT          = 221796,
    GO_SPOILS_ACCESS_LOW_RIGHT         = 221797,
    GO_SPOILS_ACCESS_HIGH_RIGHT        = 221794,
    GO_SPOILS_ACCESS_HIGH_LEFT         = 221795,
    GO_SPOILS_CROSS_RIGHT              = 223032,
    GO_SPOILS_CROSS_LEFT               = 223033,
    GO_DEFENSE_SYSTEM_LEVER_LOW_RIGHT  = 221771,
    GO_DEFENSE_SYSTEM_LEVER_UP_RIGHT   = 221772,
    GO_DEFENSE_SYSTEM_LEVER_UP_LEFT    = 221773,
    GO_DEFENSE_SYSTEM_LEVER_LOW_LEFT   = 221774,
    GO_CRATE_OF_PANDAREN_RELIC_1       = 222694,
    GO_CRATE_OF_PANDAREN_RELIC_2       = 221881,
    GO_CRATE_OF_PANDAREN_RELIC_3       = 222691,
    GO_CRATE_OF_PANDAREN_RELIC_4       = 221880,
    GO_CRATE_OF_PANDAREN_RELIC_5       = 221879,
    GO_CRATE_OF_PANDAREN_RELIC_6       = 222693,
    GO_CRATE_OF_PANDAREN_RELIC_7       = 222692,
    GO_CRATE_OF_PANDAREN_RELIC_8       = 221878,

    // Thok Bloodthirsty
    GO_REX_DOOR                        = 223222,
    GO_THOK_ENTRANCE                   = 223805,
    GO_JINYU_PRISON                    = 222011,
    GO_JINYU_PRISON_2                  = 222010,
    GO_SAUROK_PRISON                   = 222047,
    GO_SAUROK_PRISON_2                 = 222046,
    GO_YAUNGOL_PRISON                  = 223005,
    GO_YAUNGOL_PRISON_2                = 223006,
    GO_THOK_ICE_TOMB                   = 218627,
    GO_YETI_CAGE                       = 222041,
    GO_BAT_CAGE_1                      = 222042,
    GO_BAT_CAGE_2                      = 222045,
    GO_BAT_CAGE_3                      = 222044,
    GO_BAT_CAGE_4                      = 222043,
    GO_THRICE_LOCKED_CAGE              = 222030,

    // Siegecrafter Blackfuse
    GO_MASSIVE_IRON_DOOR_BLACKFUSE     = 223057,

    // Paragon of the Klaxxi
    GO_PARAGON_ENTRANCE                = 221912,
    GO_PARAGON_ARENA_WALL              = 221264,
    GO_PARAGON_EXIT                    = 223235,
    GO_SANCTUM_DOOR                    = 221792,
    GO_ENCASE_IN_AMBER                 = 220348,

    // Garrosh Hellscream
    GO_ENTRANCE_RIGHT                  = 221441,
    GO_ENTRANCE_LEFT                   = 221438,
    GO_HEART_OF_YSHAARJ                = 221995
};

// The boxes of the Spoils of Pandaria by side and weight (LoA opens them by their entry).
uint32 const MantidLowBoxes[] =
{
    221806, 221808, 221809, 221810, 221812, 221813, 221814, 221815, 221818, 221819, 221822, 221823, 221824, 221826,
    221827, 221828, 221829, 221854, 221856, 221858, 221861, 221862, 221863, 221864, 221865, 221866, 221868, 221869,
    221870, 221871, 221872, 221873, 221876, 221877, 223224, 223245
};

uint32 const MantidMiddleBoxes[] =
{
    221802, 221811, 221816, 221817, 221820, 221821, 221853, 221857, 221860, 221867, 221874, 221875
};

uint32 const MantidHighBoxes[] =
{
    221804, 221825, 221855, 221859
};

uint32 const MoguLowBoxes[] =
{
    221807, 221832, 221833, 221835, 221836, 221837, 221839, 221840, 221841, 221842, 221843, 221844, 221845, 221846,
    221847, 221848, 221851, 221852, 221882, 221883, 221884, 221886, 221894, 221896, 221898, 221900, 221901, 221902,
    221903, 221904, 221905, 221906, 221907, 221908, 221909, 221910
};

uint32 const MoguMiddleBoxes[] =
{
    221805, 221830, 221834, 221838, 221849, 221850, 221887, 221888, 221889, 221890, 221892, 221893
};

uint32 const MoguHighBoxes[] =
{
    221803, 221831, 221885, 221891
};

// The four shadow prisons of the Sha of Pride. The numbers are the places in the tables of data types and objects.
enum SoOPrisons : uint8
{
    PRISON_SOUTH    = 0,
    PRISON_WEST     = 1,
    PRISON_NORTH    = 2,
    PRISON_EAST     = 3,
    PRISON_COUNT    = 4
};

// DoAction. 1-99 belong to the whole raid and part 1.
enum SoOActions
{
    ACTION_ENCOUNTER_START      = 1,
    ACTION_ENCOUNTER_RESET,
    ACTION_ENCOUNTER_WON,
    ACTION_START_INTRO,                         // sent once a second by the instance (IntroZones), see there

    ACTION_CHO_UP_THE_WATERS    = 10,
    ACTION_CHO_PAST_IMMERSEUS,
    ACTION_CHO_SCARRED_VALE,
    ACTION_CHO_PAST_PROTECTORS,

    ACTION_PART_2               = 100,
    ACTION_PART_3               = 200,
    ACTION_PART_4               = 300
};

// The middle of the arenas, for wipe checks and everything that looks for players.
Position const ImmerseusCenter  = { 1440.79f,  751.55f, 245.93f, 4.71f };
Position const ProtectorsCenter = { 1213.10f, 1028.70f, 418.08f, 1.49f };
Position const NorushenCenter   = {  777.51f,  974.27f, 356.34f, 1.76f };
Position const PrideCenter      = {  748.10f, 1112.60f, 356.10f, 4.84f };

// Where Norushen helps against the Sha of Pride.
Position const NorushenShaRoom  = {  759.13f, 1060.50f, 356.07f, 1.76f };

// Where the portals out of the Vale end (148032).
Position const OrgrimmarArrival = { 1440.35f, -5016.03f, 12.09f, 1.65f };

template <class AI, class T>
inline AI* GetSoOAI(T* obj)
{
    return GetInstanceAI<AI>(obj, SoOScriptName);
}

#define RegisterSoOCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetSoOAI)
#define RegisterSoOGameObjectAI(ai_name) RegisterGameObjectAIWithFactory(ai_name, GetSoOAI)
}

namespace DCPandariaSoO
{
// The id a spell has on the difficulty of the object's map. The same id for spells without own numbers per difficulty.
inline uint32 SpellFor(WorldObject const* object, uint32 spellId)
{
    return sSpellMgr->GetSpellIdForDifficulty(spellId, object);
}

inline bool HasAuraFor(Unit const* unit, uint32 spellId)
{
    return unit->HasAura(SpellFor(unit, spellId));
}

inline Aura* GetAuraFor(Unit* unit, uint32 spellId, ObjectGuid casterGuid = ObjectGuid::Empty)
{
    return unit->GetAura(SpellFor(unit, spellId), casterGuid);
}

inline void RemoveAuraFor(Unit* unit, uint32 spellId, ObjectGuid casterGuid = ObjectGuid::Empty)
{
    unit->RemoveAurasDueToSpell(SpellFor(unit, spellId), casterGuid);
}

// Takes the aura off everybody on the object's map.
inline void RemoveAuraFromPlayers(WorldObject const* object, uint32 spellId)
{
    uint32 const id = SpellFor(object, spellId);
    for (auto const& ref : object->GetMap()->GetPlayers())
        if (Player* player = ref.GetSource())
            player->RemoveAurasDueToSpell(id);
}

// True for a playerbot: it neither clicks what it has to click nor gathers where it should.
inline bool IsBot(Unit const* unit)
{
    Player const* player = unit->ToPlayer();
    return player && player->GetSession() && player->GetSession()->IsBot();
}

// Players who take part: alive, no game master, within the radius (0 = anywhere on the map) of the centre.
// The list is for the current call only.
inline std::vector<Player*> GetFighters(Map* map, Position const& center, float radius = 0.0f)
{
    std::vector<Player*> fighters;
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsInWorld() && player->IsAlive() && !player->IsGameMaster()
                && (radius <= 0.0f || player->IsWithinDist2d(&center, radius)))
                fighters.push_back(player);

    return fighters;
}

// True while a player who is no bot fights around the centre.
inline bool HasHuman(Map* map, Position const& center, float radius = 0.0f)
{
    for (Player* player : GetFighters(map, center, radius))
        if (!IsBot(player))
            return true;

    return false;
}

// Nobody is left who fights: those a boss has charmed fight for it.
inline bool IsWipe(Map* map, Position const& center, float radius)
{
    for (Player* player : GetFighters(map, center, radius))
        if (!player->IsCharmed())
            return false;

    return true;
}

// Turns the unit on the client and on the server at once; cones and front destinations read the server's angle.
inline void FaceNow(Unit* unit, float angle)
{
    unit->SetOrientation(angle);
    unit->SetFacingTo(angle);
}

inline void FaceNow(Unit* unit, WorldObject const* target)
{
    FaceNow(unit, unit->GetAngle(target));
}

// A cast straight ahead (cone, beam): the creature turns to its aim once and keeps the direction until the cast is
// over. UpdateVictim would turn it with its victim on the server, so the state holds its direction; UpdateAI has to ask
// IsRunning in every fight, this is where the state ends.
class AimedCast
{
public:
    bool Start(Creature* caster, float angle, uint32 spellId)
    {
        FaceNow(caster, angle);
        caster->SetTarget();
        _running = caster->CastSpell(caster, spellId, false) == SPELL_CAST_OK;
        if (_running)
            caster->AddUnitState(UNIT_STATE_ROTATING);
        else
            Release(caster);

        return _running;
    }

    bool Start(Creature* caster, WorldObject const* target, uint32 spellId)
    {
        return Start(caster, caster->GetAngle(target), spellId);
    }

    bool IsRunning(Creature* caster)
    {
        if (_running && !caster->HasUnitState(UNIT_STATE_CASTING))
        {
            _running = false;
            caster->ClearUnitState(UNIT_STATE_ROTATING);
            Release(caster);
        }

        return _running;
    }

private:
    static void Release(Creature* caster)
    {
        if (Unit* victim = caster->GetVictim())
            caster->SetTarget(victim->GetGUID());
    }

    bool _running = false;
};

// Bots do not step out of a cone or a circle. What a player has to walk out of takes at most a part of a bot's health.
inline int32 SpareBot(Unit const* target, int32 damage, int32 maxHealthPct = 30)
{
    return IsBot(target) ? std::min<int32>(damage, int32(target->CountPctFromMaxHealth(maxHealthPct))) : damage;
}

// DoAction of a creature, if it is there and has its AI.
inline void SendAction(Creature* creature, int32 action)
{
    if (creature && creature->IsAlive() && creature->IsAIEnabled)
        creature->AI()->DoAction(action);
}

// The point dist yards from the origin along the angle, on the origin's height.
inline Position PointFrom(Position const& origin, float dist, float angle)
{
    return Position(origin.GetPositionX() + dist * std::cos(angle), origin.GetPositionY() + dist * std::sin(angle),
        origin.GetPositionZ(), angle);
}

// Keeps an aura on the target for the given time from now on. For ground effects that were area triggers in MoP:
// whoever stands in them gets this again and again, and the aura runs out by itself once the ground effect is gone.
inline Aura* HoldAura(Unit* caster, Unit* target, uint32 spellId, Milliseconds time)
{
    uint32 const id = SpellFor(caster, spellId);
    Aura* aura = target->GetAura(id);
    if (!aura)
        aura = caster->AddAura(id, target);

    if (aura)
    {
        // Without an end of its own it would stay for good.
        if (aura->IsPermanent())
            aura->SetMaxDuration(int32(time.count()));
        aura->SetDuration(int32(time.count()));
    }

    return aura;
}

// The numbers of MoP's spells were made for level 93. The data scales direct and periodic damage with this factor;
// numbers that lie in dummy effects or in the script are scaled here.
float const DamageScale = 0.2294f;

inline int32 Scaled(float mopValue)
{
    return int32(mopValue * DamageScale);
}

// The number of a spell's effect on the running difficulty.
inline int32 ValueOf(Unit const* caster, uint32 spellId, SpellEffIndex effect = EFFECT_0)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SpellFor(caster, spellId));
    return spellInfo ? spellInfo->Effects[effect].CalcValue(caster) : 0;
}

// Damage of a script on one unit in the name of a spell, without a cast. For spells a player would cast on his own raid
// (they would put the raid in combat with itself) and for damage whose targets and share a script works out.
inline void StrikeFor(Unit* caster, Unit* victim, uint32 spellId, int32 amount)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SpellFor(caster, spellId));
    if (!spellInfo || amount <= 0 || !victim->IsAlive() || victim->IsImmunedToDamage(caster, spellInfo))
        return;

    uint32 damage = caster->SpellDamageBonusDone(victim, spellInfo, uint32(amount), SPELL_DIRECT_DAMAGE, EFFECT_0);
    damage = victim->SpellDamageBonusTaken(caster, spellInfo, damage, SPELL_DIRECT_DAMAGE);

    SpellNonMeleeDamage log(caster, victim, spellInfo, spellInfo->GetSchoolMask());
    caster->CalculateSpellDamageTaken(&log, int32(damage), spellInfo);
    Unit::DealDamageMods(victim, log.damage, &log.absorb);
    caster->SendSpellNonMeleeDamageLog(&log);
    caster->DealSpellDamage(&log, true);
}

// The same with the number of the spell's own effect.
inline void StrikeWith(Unit* caster, Unit* victim, uint32 spellId, float factor = 1.0f, SpellEffIndex effect = EFFECT_0)
{
    StrikeFor(caster, victim, spellId, int32(ValueOf(caster, spellId, effect) * factor));
}

// The same for what a player has to walk out of: a bot loses at most a part of its health.
inline void StrikeSparing(Unit* caster, Unit* victim, uint32 spellId, int32 botHealthPct = 30, float factor = 1.0f)
{
    StrikeFor(caster, victim, spellId, SpareBot(victim, int32(ValueOf(caster, spellId) * factor), botHealthPct));
}

inline bool IsTank(Unit* unit)
{
    Player* player = unit->ToPlayer();
    return player && player->HasTankSpec();
}

// One of the fighters around the centre who fulfils the condition; nobody if there is none.
inline Player* PickFighter(Map* map, Position const& center, float radius,
    std::function<bool(Player*)> const& condition = nullptr)
{
    std::vector<Player*> fighters = GetFighters(map, center, radius);
    if (condition)
        fighters.erase(std::remove_if(fighters.begin(), fighters.end(), [&condition](Player* player)
        {
            return !condition(player);
        }), fighters.end());

    return fighters.empty() ? nullptr : fighters[urand(0, uint32(fighters.size()) - 1)];
}

// Somebody other than the one who holds the creature, and no tank if there is anybody else.
inline Player* PickFarFighter(Creature* creature, Position const& center, float radius)
{
    if (Player* player = PickFighter(creature->GetMap(), center, radius, [creature](Player* fighter)
        { return fighter != creature->GetVictim() && !IsTank(fighter); }))
        return player;

    if (Player* player = PickFighter(creature->GetMap(), center, radius, [creature](Player* fighter)
        { return fighter != creature->GetVictim(); }))
        return player;

    return PickFighter(creature->GetMap(), center, radius);
}

// A summon that is only scenery or a carrier of effects: nobody can pick or fight it, and it runs after nobody.
inline void MakeProp(Creature* creature)
{
    creature->SetReactState(REACT_PASSIVE);
    creature->SetCombatMovement(false);
    creature->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
}

// Calls the function on the unit every interval until it returns false. The event dies with the unit, so the
// function needs no pointer of its own. For auras whose MoP effect (area trigger, 4th effect) has no tick here.
class PulseEvent : public BasicEvent
{
public:
    PulseEvent(Unit* owner, Milliseconds interval, std::function<bool(Unit*)>&& pulse) :
        _owner(owner), _interval(interval), _pulse(std::move(pulse)) { }

    bool Execute(uint64 /*time*/, uint32 /*diff*/) override
    {
        if (!_pulse(_owner))
            return true;

        _owner->m_Events.AddEventAtOffset(this, _interval);
        return false;
    }

private:
    Unit* _owner;
    Milliseconds _interval;
    std::function<bool(Unit*)> _pulse;
};

inline void Pulse(Unit* owner, Milliseconds interval, std::function<bool(Unit*)>&& pulse)
{
    owner->m_Events.AddEventAtOffset(new PulseEvent(owner, interval, std::move(pulse)), interval);
}

// For creatures that share their health: takes a blow on one of them off another. It counts as the players' damage
// there too. Without that the one who is hit last can fall without loot and credit, because the core asks for half
// its health.
inline void ShareDamage(Creature* creature, uint32 damage)
{
    creature->SetHealth(creature->GetHealth() > damage ? creature->GetHealth() - damage : 1);
    creature->LowerPlayerDamageReq(damage);
}

// Kills a creature the players have fought through a shared health pool: the reward must not depend on who hit it. With
// a centre the loot goes to the group of somebody who is there at the end, not of whoever has tapped it at some time.
inline void KillForPlayers(Creature* creature, Position const* center = nullptr, float radius = 0.0f)
{
    if (!creature->IsAlive())
        return;

    if (center)
    {
        std::vector<Player*> const fighters = GetFighters(creature->GetMap(), *center, radius);
        if (!fighters.empty())
            creature->SetLootRecipient(fighters.front());
        else if (!creature->hasLootRecipient())
            // The last blow was an effect of a player who is dead by now.
            for (auto const& ref : creature->GetMap()->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (!player->IsGameMaster())
                    {
                        creature->SetLootRecipient(player);
                        break;
                    }
    }

    creature->LowerPlayerDamageReq(creature->GetMaxHealth());

    // By a player's hand when there is one: the seasonal chest does not count a creature that kills itself.
    Player* killer = creature->GetLootRecipient();
    if (killer && killer->IsInMap(creature))
        Unit::Kill(killer, creature);
    else
        Unit::Kill(creature, creature);
}

// Hidden creatures wait in a phase of their own: nobody sees, hits or wakes them there.
uint32 const HiddenPhase = 0x8000;

inline void SetShown(Creature* creature, bool shown)
{
    creature->SetPhaseMask(shown ? uint32(PHASEMASK_NORMAL) : HiddenPhase, true);
}

inline bool IsShown(Creature const* creature)
{
    return (creature->GetPhaseMask() & PHASEMASK_NORMAL) != 0;
}

// Phases of their own for players taken out of the fight: Norushen's trials use the bits 16 to 27 of this map (part 4
// can have 28 to 30 for the realms of Garrosh). A player's phase hangs on a layer (PhaseLayers.h): it is not saved and
// falls off at logout; the instance takes it off everybody who enters or leaves.
uint32 const TrialPhaseFirst = 0x00010000;
uint8 const TrialPhaseCount = 12;

inline void EnterOwnPhase(Player* player, uint32 phaseMask)
{
    player->SetPhaseLayer(DarkChaos::PhaseLayers::ZoneScript, phaseMask, true);
}

inline void LeaveOwnPhase(Player* player)
{
    if (player->HasPhaseLayer(DarkChaos::PhaseLayers::ZoneScript))
        player->ClearPhaseLayer(DarkChaos::PhaseLayers::ZoneScript);
}

// The side whose allies help the raid: that of the raid's leader when the first player came in (groups can be mixed).
inline TeamId GetTeam(InstanceScript const* instance)
{
    uint32 const team = instance->GetData(SiegeOfOrgrimmar::DATA_GROUP_TEAM);
    return team ? TeamId(team - 1) : TEAM_ALLIANCE;
}

// A creature or object of the raid by its DATA_ number. Works for all of them, also for those the instance keeps by
// their place (GetCreature and GetGameObject of the instance script do not know these).
inline Creature* FindCreature(InstanceScript const* instance, uint32 type)
{
    return instance->instance->GetCreature(instance->GetGuidData(type));
}

inline GameObject* FindObject(InstanceScript const* instance, uint32 type)
{
    return instance->instance->GetGameObject(instance->GetGuidData(type));
}

// Out of combat for good and friendly: the end of a fight that nobody dies in.
inline void YieldFight(Creature* creature)
{
    creature->InterruptNonMeleeSpells(false);
    creature->RemoveAllAuras();
    // After the auras: the scripts of some of them hand the unit back to the fight when they end.
    creature->SetReactState(REACT_PASSIVE);
    creature->AttackStop();
    creature->CombatStop(true);
    creature->GetThreatMgr().ClearAllThreat();
    creature->GetThreatMgr().RemoveMeFromThreatLists();
    if (creature->IsAIEnabled)
        creature->AI()->EngagementOver();
    creature->GetMotionMaster()->Clear();
    creature->GetMotionMaster()->MoveIdle();
    creature->StopMoving();
    creature->SetFaction(FACTION_FRIENDLY);
}

// The reward of an encounter without a corpse of its own: the credit of instance_encounters (once; a second call finds
// it done) and the lockout. It does not ask how much damage the players did, unlike the loot and the credit of a kill
// (Creature::IsDamageEnoughForLootingAndReward).
inline void CreditEncounter(Creature* source, uint32 creditEntry)
{
    Map* map = source->GetMap();
    map->UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, creditEntry, source);
    if (InstanceMap* instanceMap = map->ToInstanceMap())
        instanceMap->PermBindAllPlayers();
}

// Nobody kills Immerseus and the Spoils, so no kill hook runs: the seasonal chest and the other counters of
// slain bosses hear it from here. Call it as long as the boss knows who has a right to the loot.
inline void ReportKill(Creature* boss)
{
    Player* victor = boss->GetLootRecipient();
    if (!victor || !victor->IsInMap(boss))
    {
        std::vector<Player*> const fighters = GetFighters(boss->GetMap(), boss->GetPosition());
        if (fighters.empty())
            return;

        victor = fighters.front();
    }

    sScriptMgr->OnPlayerCreatureKill(victor, boss);
}

// Players in random order, those with a tank's talents last. For abilities MoP does not aim at tanks; bots have the
// talents of their role as well.
inline std::vector<Player*> PickVictims(Creature* source, float radius, std::size_t count, uint32 excludeAura = 0)
{
    std::vector<Player*> players = GetFighters(source->GetMap(), source->GetPosition(), radius);
    uint32 const id = excludeAura ? SpellFor(source, excludeAura) : 0;
    std::erase_if(players, [source, id](Player* player)
    {
        return !player->InSamePhase(source) || (id && player->HasAura(id));
    });

    Acore::Containers::RandomShuffle(players);
    std::stable_partition(players.begin(), players.end(), [source](Player* player)
    {
        return player != source->GetVictim() && !player->HasTankSpec();
    });
    if (players.size() > count)
        players.resize(count);

    return players;
}

inline bool IsHealer(Unit* unit)
{
    Player* player = unit->ToPlayer();
    return player && player->HasHealSpec();
}

// The damage of a ground effect for as long as somebody stands in it: the aura of the spell for players, a blow of the
// same size that spares its health for a bot, which does not step out. Call it once per tick of the spell or less.
inline void HoldDamage(Unit* caster, Player* victim, uint32 spellId, Milliseconds time, int32 botHealthPct = 10)
{
    if (IsBot(victim))
        StrikeSparing(caster, victim, spellId, botHealthPct);
    else
        HoldAura(caster, victim, spellId, time);
}

// A bar of 100 the script fills by itself: the energy of a creature would come back on its own otherwise.
uint32 const SpellNoPowerRegeneration = 72242;      // stock

inline void SetEnergy(Creature* creature, int32 energy)
{
    if (!creature->HasAura(SpellNoPowerRegeneration))
        creature->AddAura(SpellNoPowerRegeneration, creature);
    if (creature->getPowerType() != POWER_ENERGY)
        creature->setPowerType(POWER_ENERGY);
    if (creature->GetMaxPower(POWER_ENERGY) != 100)
        creature->SetMaxPower(POWER_ENERGY, 100);

    creature->SetPower(POWER_ENERGY, std::clamp<int32>(energy, 0, 100));
}

// Nothing a player does to a puddle, a shade or a totem of a fight moves it or takes it out of the fight.
inline void MakeSteadfast(Creature* creature)
{
    creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
    creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK_DEST, true);
    for (Mechanics mechanic : { MECHANIC_CHARM, MECHANIC_DISORIENTED, MECHANIC_FEAR, MECHANIC_GRIP, MECHANIC_SLEEP,
        MECHANIC_FREEZE, MECHANIC_POLYMORPH, MECHANIC_BANISH, MECHANIC_SHACKLE, MECHANIC_TURN, MECHANIC_HORROR,
        MECHANIC_SAPPED })
        creature->ApplySpellImmune(0, IMMUNITY_MECHANIC, mechanic, true);
}

// How far a place lies beside the ray from the origin along the angle; a huge number for a place behind the origin.
inline float DistanceToRay(Position const& origin, float angle, Position const& place)
{
    float const x = place.GetPositionX() - origin.GetPositionX();
    float const y = place.GetPositionY() - origin.GetPositionY();
    if (x * std::cos(angle) + y * std::sin(angle) < 0.0f)
        return 1000.0f;

    return std::abs(y * std::cos(angle) - x * std::sin(angle));
}

// Stock auras that draw something, for the few places where MoP's own spell has nothing the client can show.
enum StockVisuals : uint32
{
    VISUAL_DARK_ZONE            = 64469,        // Void Zone Visual (46265 leaves a Dark Fiend behind)
    VISUAL_POISON_CLOUD         = 41290,        // Disease Cloud
    VISUAL_BEAM                 = 60857         // Drain Soul Visual, for SetBeam
};

// Shows the picture of a spell that does nothing else. MoP drew its area triggers that way. The spell lies on the
// creature and goes along with it; one with an area (effect 27) stays where the creature stands now. Bots walk out of
// an area against players. The picture ends with the creature, with the time of the spell or with HideLook.
inline void ShowLook(Creature* creature, uint32 spellId)
{
    uint32 const id = SpellFor(creature, spellId);
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(id);
    if (spellInfo && spellInfo->HasEffect(SPELL_EFFECT_PERSISTENT_AREA_AURA))
        creature->CastSpell(creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ(), id, true);
    else
        creature->AddAura(id, creature);
}

inline void HideLook(Creature* creature, uint32 spellId)
{
    uint32 const id = SpellFor(creature, spellId);
    creature->RemoveAurasDueToSpell(id);
    creature->RemoveDynObject(id);
}

// An invisible trigger where a ground effect lies, with the look of a spell (0 = none). It is a summon of the owner
// and goes with the others.
inline Creature* PlaceMark(Creature* owner, Position const& place, Milliseconds time, uint32 look)
{
    Creature* mark = owner->SummonTrigger(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
        place.GetOrientation(), uint32(time.count()), true);
    if (mark && look)
        ShowLook(mark, look);

    return mark;
}

// The warning before something comes down. MoP hangs it on a missile without a model: the client draws the mark at the
// goal for as long as the missile flies. The spell itself does nothing here. The missile starts straight above the
// place, so high that it needs the given time, and is gone with whoever has sent it.
inline void MarkTarget(Creature* owner, Position const& place, Milliseconds time, uint32 spellId)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SpellFor(owner, spellId));
    if (!spellInfo || spellInfo->Speed <= 0.0f)
        return;

    Position above = place;
    above.m_positionZ += spellInfo->Speed * float(time.count()) / 1000.0f;
    Creature* sender = PlaceMark(owner, above, time + 1s, 0);
    if (!sender)
        return;

    sender->SetDisableGravity(true);
    sender->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), spellInfo->Id, true);
}

// True if one of the creatures is within the radius.
inline bool IsNearAny(WorldObject const* object, GuidVector const& guids, float radius)
{
    for (ObjectGuid const& guid : guids)
        if (Creature* creature = object->GetMap()->GetCreature(guid))
            if (object->IsWithinDist2d(creature, radius))
                return true;

    return false;
}

// True if no player on the map sits at a keyboard, alive or dead: nobody will click what starts a fight.
inline bool IsRaidOfBots(Map* map)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (!player->IsGameMaster() && !IsBot(player))
                return false;

    return true;
}

// True if at least half of the players on the map are bots, whoever else is with them.
inline bool IsMostlyBots(Map* map)
{
    uint32 bots = 0;
    uint32 players = 0;
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (!player->IsGameMaster())
            {
                ++players;
                if (IsBot(player))
                    ++bots;
            }

    return players && bots * 2 >= players;
}

// The time a raid has for a fight that ends by the clock. Bots hit less hard than players: half as long again.
inline uint32 GetTimeLimit(Map* map, uint32 limit)
{
    return IsMostlyBots(map) ? limit * 3 / 2 : limit;
}

// A number per player that MoP shows on a bar of its own (alternate power): an aura of the script with that many
// charges. The client writes the number on the icon of the aura; at 0 there is only the icon.
inline uint32 GetCounter(Unit const* unit, uint32 spellId)
{
    Aura const* aura = unit->GetAura(SpellFor(unit, spellId));
    return aura ? aura->GetCharges() : 0;
}

inline void SetCounter(Unit* unit, uint32 spellId, uint32 value)
{
    uint32 const id = SpellFor(unit, spellId);
    Aura* aura = unit->GetAura(id);
    if (!aura)
        aura = unit->AddAura(id, unit);
    if (aura)
        aura->SetCharges(uint8(std::min<uint32>(value, 100)));
}

// The beam of a channelled spell from the creature to its target; 0 ends it. No cast, so the creature can go on with
// whatever it does.
inline void SetBeam(Creature* creature, ObjectGuid const& target, uint32 spellId)
{
    creature->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, target);
    creature->SetUInt32Value(UNIT_CHANNEL_SPELL, spellId ? SpellFor(creature, spellId) : 0);
}

// Bots do not take a boss off each other. If a debuff of his tank has grown to the given number, another tank with less
// of it gets him. Two players do that by themselves.
inline void RelieveTank(Creature* boss, uint32 debuff, uint8 stacks, float radius)
{
    Player* tank = boss->GetVictim() ? boss->GetVictim()->ToPlayer() : nullptr;
    if (!tank)
        return;

    Aura const* own = GetAuraFor(tank, debuff);
    if (!own || own->GetStackAmount() < stacks)
        return;

    for (Player* other : GetFighters(boss->GetMap(), boss->GetPosition(), radius))
    {
        if (other == tank || other->IsCharmed() || !other->InSamePhase(boss) || !other->HasTankSpec()
            || (!IsBot(other) && !IsBot(tank)))
            continue;

        Aura const* aura = GetAuraFor(other, debuff);
        if (aura && aura->GetStackAmount() >= own->GetStackAmount())
            continue;

        ThreatManager& threat = boss->GetThreatMgr();
        threat.AddThreat(other, threat.GetThreat(tank) * 1.5f + 1.0f, nullptr, true, true);
        threat.ModifyThreatByPercent(tank, -50);
        return;
    }
}

// For a boss that does not move: if its victim is out of its reach, one of those who are not becomes its victim.
// False if there is nobody.
inline bool TurnToSomebodyInReach(Creature* boss, Position const& center, float radius)
{
    for (Player* player : GetFighters(boss->GetMap(), center, radius))
        if (player->InSamePhase(boss) && !player->IsCharmed() && boss->IsWithinMeleeRange(player))
        {
            boss->GetThreatMgr().AddThreat(player, 1.0f, nullptr, true, true);
            boss->GetThreatMgr().MatchUnitThreatToHighestThreat(player);
            boss->AI()->AttackStart(player);
            return true;
        }

    return false;
}

// Lorewalker Cho comes to the place where he speaks next (siege_of_orgrimmar_dc.cpp).
void SendCho(Map* map, int32 action);

// The base of the raid's bosses: a fight nobody is left to fight in ends by itself.
struct SoOBossAI : public BossAI
{
    SoOBossAI(Creature* creature, uint32 bossId, Position const& center, float radius) :
        BossAI(creature, bossId), _center(center), _radius(radius) { }

protected:
    // The living summons of one kind.
    uint32 CountAlive(uint32 entry) const
    {
        uint32 count = 0;
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == entry)
                if (Creature* creature = me->GetMap()->GetCreature(guid))
                    if (creature->IsAlive())
                        ++count;

        return count;
    }

    // True once every two seconds while the fight runs and nobody alive is near the centre of the arena.
    bool IsAbandoned(uint32 diff)
    {
        _wipeTimer += diff;
        if (_wipeTimer < 2000)
            return false;

        _wipeTimer = 0;
        return IsWipe(me->GetMap(), _center, _radius);
    }

    Position const _center;
    float const _radius;

private:
    uint32 _wipeTimer = 0;
};
}

#endif // DEF_SIEGE_OF_ORGRIMMAR_DC_H
