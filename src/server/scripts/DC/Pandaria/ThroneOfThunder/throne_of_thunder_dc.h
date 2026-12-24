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
 * Throne of Thunder (map 1098): ids, the instance AI factory and the small helpers the files of the raid share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/ThroneOfThunder/throne_of_thunder.h at
 * 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 * Four difficulties: 10, 25, 10 heroic, 25 heroic. The Raid Finder, Flex and achievement parts are not ported.
 *
 * Spells whose numbers differ between the difficulties have one id per difficulty here (spelldifficulty_dbc). A cast of
 * the MoP id picks the right one by itself; everything that looks at an aura has to ask for the running id. That is
 * what DCPandariaToT::SpellFor and the functions built on it are for.
 */

#ifndef DEF_THRONE_OF_THUNDER_DC_H
#define DEF_THRONE_OF_THUNDER_DC_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "EventProcessor.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "Position.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "WorldSession.h"
#include <algorithm>
#include <cmath>
#include <functional>
#include <vector>

namespace ThroneOfThunder
{
#define ToTScriptName "instance_throne_of_thunder"
constexpr char const* DataHeader = "TOT";

uint32 const EncounterCount = 13;
uint32 const MapThroneOfThunder = 1098;

enum ToTDataTypes
{
    // Encounters, in the order of the raid
    DATA_JINROKH                = 0,
    DATA_HORRIDON               = 1,
    DATA_COUNCIL_OF_ELDERS      = 2,
    DATA_TORTOS                 = 3,
    DATA_MEGAERA                = 4,
    DATA_JI_KUN                 = 5,
    DATA_DURUMU                 = 6,
    DATA_PRIMORDIUS             = 7,
    DATA_DARK_ANIMUS            = 8,
    DATA_IRON_QON               = 9,
    DATA_TWIN_CONSORTS          = 10,
    DATA_LEI_SHEN               = 11,
    DATA_RA_DEN                 = 12,

    // Events between the bosses: SetData / GetData, saved with the instance (see ToTPersistentData). 0 or an
    // EncounterState, unless something else is written beside them.
    DATA_EVENT_FIRST            = 20,
    DATA_JINROKH_EVENT          = 20,           // the storm-caller at the door is dead: opens the way to Jin'rokh
    DATA_HORRIDON_EVENT         = 21,           // Draz'kil is dead: opens the way to Horridon
    DATA_HORRIDON_INTRO         = 22,           // Jalak has said his piece
    DATA_COUNCIL_EVENT_1        = 23,           // the first Zandalari behind Horridon are dead: opens their door
    DATA_COUNCIL_EVENT_2        = 24,           // the warlord is dead: opens the way to the council
    DATA_COUNCIL_INTRO          = 25,           // Gara'jal has greeted the raid
    DATA_TORTOS_EVENT           = 26,           // Lei Shen has destroyed the bridge
    DATA_MEGAERA_EVENT          = 27,           // how many of the three eternal guardians have fallen (0 to 3)
    DATA_JI_KUN_EVENT           = 28,           // Ji-Kun has shown herself
    DATA_DURUMU_EVENT           = 29,
    DATA_PRIMORDIUS_EVENT       = 30,
    DATA_ANIMUS_EVENT           = 31,
    DATA_TWIN_CONSORTS_EVENT    = 32,
    DATA_LEI_SHEN_EVENT         = 33,
    DATA_RA_DEN_EVENT           = 34,
    DATA_RA_DEN_ATTEMPTS        = 35,           // attempts used up
    DATA_SPARE_EVENT_1          = 36,           // free, for the second half
    DATA_SPARE_EVENT_2          = 37,
    DATA_SPARE_EVENT_3          = 38,
    DATA_SPARE_EVENT_4          = 39,
    DATA_EVENT_END              = 40,

    // Creatures: GetCreature / GetGuidData. The bosses answer to the number of their encounter; for the council that is
    // Gara'jal, for the Twin Consorts Suen.
    DATA_JALAK                  = 50,
    DATA_KAZRAJIN               = 51,
    DATA_SUL                    = 52,
    DATA_MALAKK                 = 53,
    DATA_MARLI                  = 54,
    DATA_GARAJALS_SOUL          = 55,
    DATA_LEI_SHEN_TRIGGER       = 56,           // Lei Shen at the bridge over Tortos
    DATA_EXIT_CHAMBER           = 57,           // the way out of Ji-Kun's nest
    DATA_LULIN                  = 58,
    DATA_ROSHAK                 = 59,
    DATA_QUETZAL                = 60,
    DATA_DAMREN                 = 61,
    DATA_ANIMA_ORB              = 62,
    DATA_RUSHING_WINDS          = 63,
    DATA_CONSORTS_CONTROLLER    = 64,           // the one above z 150
    DATA_FADED_XUEN             = 65,
    DATA_FADED_CHI_JI           = 66,
    DATA_FADED_NIUZAO           = 67,
    DATA_FADED_YULON            = 68,
    DATA_STATIC_SHOCK_CONDUIT   = 69,
    DATA_DIFFUSION_CONDUIT      = 70,
    DATA_OVERCHARGE_CONDUIT     = 71,
    DATA_BOUNCING_BOLT_CONDUIT  = 72,

    // Gameobjects: GetGameObject / GetGuidData
    DATA_DOOR_JINROKH           = 100,          // opened by events, not by the state of a boss
    DATA_DOOR_HORRIDON          = 101,
    DATA_DOOR_COUNCIL_1         = 102,
    DATA_DOOR_COUNCIL_2         = 103,
    DATA_TRIBAL_DOOR_FARRAKI    = 104,
    DATA_TRIBAL_DOOR_GURUBASHI  = 105,
    DATA_TRIBAL_DOOR_DRAKKARI   = 106,
    DATA_TRIBAL_DOOR_AMANI      = 107,
    DATA_HORRIDON_GATE          = 108,          // the big gate Horridon breaks out of
    DATA_MOGU_STATUE_1          = 109,          // the four statues around Jin'rokh
    DATA_MOGU_STATUE_2          = 110,
    DATA_MOGU_STATUE_3          = 111,
    DATA_MOGU_STATUE_4          = 112,
    DATA_TORTOS_BRIDGE          = 113,
    DATA_TORTOS_COLLISION       = 114,          // the body of the dead Tortos as a way
    DATA_CHARGING_STATION       = 115,
    DATA_DISC_COLLISION         = 116,
    DATA_PILLAR_NORTH           = 117,
    DATA_PILLAR_EAST            = 118,
    DATA_PILLAR_SOUTH           = 119,
    DATA_PILLAR_WEST            = 120,
    DATA_WINDOW_SW              = 121,
    DATA_WINDOW_NW              = 122,
    DATA_WINDOW_SE              = 123,
    DATA_WINDOW_NE              = 124,
    DATA_WIND_FX_NE             = 125,
    DATA_WIND_FX_SE             = 126,
    DATA_WIND_FX_SW             = 127,
    DATA_WIND_FX_NW             = 128,
    DATA_FLOOR_FX_SOUTH         = 129,
    DATA_FLOOR_FX_NORTH         = 130,
    DATA_FLOOR_FX_WEST          = 131,
    DATA_FLOOR_FX_EAST          = 132,
    DATA_PAD_BALCONY            = 133,
    DATA_PAD_PLATFORM           = 134,
    DATA_MEGAERA_CHEST          = 135
};

// The events lie in the save in this order. The number must not change once an instance has been saved with it.
enum ToTPersistentData
{
    PERSIST_DATA_COUNT          = DATA_EVENT_END - DATA_EVENT_FIRST
};

// MoP ids. None of them is held by an older creature of this server.
enum ToTCreatures : uint32
{
    // Jin'rokh the Breaker
    NPC_JINROKH                 = 69465,
    NPC_JINROKH_STATUE          = 69467,
    NPC_CONDUCTIVE_WATER        = 69469,
    NPC_FOCUSED_LIGHTNING       = 69593,
    NPC_LIGHTNING_FISSURE       = 69609,
    NPC_CALL_DA_STORM_STALKER   = 69676,
    NPC_LIGHTNING_STRIKE_CHARGE = 69344,
    NPC_STORM_CALLER_DOOR       = 70236,
    NPC_STORM_CALLER_CRAZED     = 70491,
    NPC_FOCUSED_LIGHTNING_WAY   = 70174,        // on the way to Jin'rokh; 69593 is his own

    // Horridon
    NPC_HORRIDON                = 68476,
    NPC_WAR_GOD_JALAK           = 69374,
    NPC_SULLITHUZ_STONEGAZER    = 69172,
    NPC_FARRAKI_SKIRMISHER      = 69173,
    NPC_FARRAKI_WASTEWALKER     = 69175,
    NPC_GURUBASHI_BLOODLORD     = 69167,
    NPC_GURUBASHI_VENOM_PRIEST  = 69164,
    NPC_DRAKKARI_WARRIOR        = 69184,
    NPC_DRAKKARI_CHAMPION       = 69185,
    NPC_DRAKKARI_FROZEN_WARLORD = 69178,
    NPC_AMANI_PROTECTOR         = 69169,
    NPC_AMANI_FLAME_CASTER      = 69168,
    NPC_AMANI_WARBEAR           = 69177,
    NPC_AMANI_BEAST_SHAMAN      = 69176,
    NPC_ZANDALARI_DINOMANCER    = 69221,
    NPC_DIREHORN_SPIRIT         = 70688,
    NPC_SAND_TRAP               = 69346,
    NPC_VENOMOUS_EFFUSION       = 69314,
    NPC_LIVING_POISON           = 69313,
    NPC_FROZEN_ORB              = 69268,
    NPC_LIGHTNING_NOVA_TOTEM    = 69215,
    NPC_FLYING_BUNNY            = 54020,

    // Council of Elders
    NPC_KAZRAJIN                = 69134,
    NPC_SUL                     = 69078,
    NPC_MALAKK                  = 69131,
    NPC_MARLI                   = 69132,
    NPC_GARAJAL                 = 69135,
    NPC_GARAJALS_SOUL           = 69182,
    NPC_LIVING_SAND             = 69153,
    NPC_BLESSED_LOA_SPIRIT      = 69480,
    NPC_SHADOWED_LOA_SPIRIT     = 69548,
    NPC_TWISTED_FATE_1          = 69740,
    NPC_TWISTED_FATE_2          = 69746,
    NPC_RECKLESS_CHARGE         = 69453,

    // Tortos
    NPC_TORTOS                  = 67977,
    NPC_LEI_SHEN_TRIGGER        = 70437,
    NPC_WHIRL_TURTLE            = 67966,
    NPC_VAMPIRIC_CAVE_BAT       = 68497,
    NPC_ROCKFALL                = 68219,
    NPC_HUMMING_CRYSTAL         = 69639,
    NPC_WATERSPOUT              = 70147,

    // Megaera
    NPC_MEGAERA                 = 68065,
    NPC_FLAMING_HEAD            = 70212,
    NPC_FROZEN_HEAD             = 70235,
    NPC_VENOMOUS_HEAD           = 70247,
    NPC_ARCANE_HEAD             = 70252,
    NPC_BACK_HEAD_SPAWNER       = 68136,
    NPC_CINDERS                 = 70432,
    NPC_TORRENT_OF_ICE          = 70439,
    NPC_ICY_GROUND              = 70446,
    NPC_ACID_RAIN               = 70435,
    NPC_NETHER_TEAR             = 70506,
    NPC_NETHER_WYRM             = 70507,
    NPC_ETERNAL_GUARDIAN        = 70586,
    NPC_BELL_ANNOUNCER          = 63420,

    // Ji-Kun
    NPC_JI_KUN                  = 69712,
    NPC_YOUNG_EGG               = 68194,
    NPC_FLEDGLING_EGG           = 68202,
    NPC_MATURE_EGG              = 69628,
    NPC_HATCHLING               = 68192,
    NPC_FLEDGLING               = 68193,
    NPC_JUVENILE                = 70095,
    NPC_NEST_GUARDIAN           = 70134,
    NPC_FEED                    = 68178,
    NPC_FEED_HATCHLING          = 70130,
    NPC_FEED_POOL               = 68188,
    NPC_FEED_POOL_HATCHLING     = 70216,
    NPC_INCUBATOR               = 69626,
    NPC_FALL_CATCHER            = 69839,
    NPC_JUMP_TO_PLATFORM        = 69885,
    NPC_EXIT_CHAMBER            = 70734,
    NPC_GOLDEN_EGG              = 69816,

    // Durumu the Forgotten
    NPC_DURUMU                  = 68036,
    NPC_YELLOW_EYE              = 67856,
    NPC_BLUE_EYE                = 67854,
    NPC_RED_EYE                 = 67855,
    NPC_YELLOW_EYE_MOVER        = 67829,
    NPC_MIND_EYE                = 67875,
    NPC_HUNGRY_EYE              = 67859,
    NPC_APPRAISING_EYE          = 67858,
    NPC_RED_FOG                 = 69050,
    NPC_BLUE_FOG                = 69052,
    NPC_YELLOW_FOG              = 69051,
    NPC_ICE_WALL                = 69582,
    NPC_WANDERING_EYE           = 68024,
    NPC_ORANGE_FOG_BEAST        = 70142,
    NPC_PURPLE_FOG_BEAST        = 70151,
    NPC_GREEN_FOG_BEAST         = 70152,

    // Primordius
    NPC_PRIMORDIUS              = 69017,
    NPC_LIVING_FLUID            = 69069,
    NPC_VISCOUS_HORROR          = 69070,
    NPC_PRIMORDIUS_STALKER      = 69081,

    // Dark Animus
    NPC_DARK_ANIMUS             = 69427,
    NPC_ANIMA_GOLEM             = 69701,
    NPC_LARGE_ANIMA_GOLEM       = 69700,
    NPC_MASSIVE_ANIMA_GOLEM     = 69699,
    NPC_ANIMA_ORB               = 69756,
    NPC_CRIMSON_WAKE            = 69951,

    // Iron Qon
    NPC_IRON_QON                = 68078,
    NPC_ROSHAK                  = 68079,
    NPC_QUETZAL                 = 68080,
    NPC_DAMREN                  = 68081,
    NPC_IRON_SPEAR              = 68480,
    NPC_RUSHING_WINDS_1         = 69703,
    NPC_RUSHING_WINDS_2         = 68852,
    NPC_RUSHING_WINDS_CONTROL   = 64693,
    NPC_LIGHTNING_CLOUD         = 70660,

    // Twin Consorts
    NPC_LULIN                   = 68905,
    NPC_SUEN                    = 68904,
    NPC_MOON_LOTUS              = 69456,
    NPC_MOON_LOTUS_WAVE         = 69340,
    NPC_WORLD_TRIGGER           = 59481,        // two of them at x > 6000 carry the day and the night
    NPC_SUN                     = 69460,
    NPC_MOON_TRIGGER            = 64188,
    NPC_CONSORTS_CONTROLLER     = 64367,
    NPC_FADED_IMAGE_XUEN        = 69771,
    NPC_FADED_IMAGE_CHI_JI      = 69774,
    NPC_FADED_IMAGE_NIUZAO      = 69777,
    NPC_FADED_IMAGE_YULON       = 69779,
    NPC_CRASHING_STAR           = 69365,
    NPC_CRASHING_STAR_SLOW      = 69477,
    NPC_BEAST_OF_NIGHTMARES     = 69479,
    NPC_ICE_COMET               = 69596,
    NPC_DEEP_SUBMERGE           = 69629,
    NPC_LURKER_IN_THE_NIGHT     = 69591,
    NPC_CELESTIAL_STAR          = 70124,

    // Lei Shen
    NPC_LEI_SHEN                = 68397,
    NPC_STATIC_SHOCK_CONDUIT    = 68398,
    NPC_BOUNCING_BOLT_CONDUIT   = 68698,
    NPC_OVERCHARGE_CONDUIT      = 68697,
    NPC_DIFFUSION_CONDUIT       = 68696,
    NPC_QUADRANT_STALKER        = 69024,
    NPC_OVERWHELMING_POWER      = 69645,
    NPC_THUNDERSTRUCK           = 68574,
    NPC_UNHARNESSED_POWER       = 69133,
    NPC_BALL_LIGHTNING          = 69232,
    NPC_LESSER_DIFFUSED         = 69012,
    NPC_DIFFUSED_LIGHTNING      = 69013,
    NPC_GREATER_DIFFUSED        = 69014,
    NPC_LIGHTNING_VISUAL_1      = 69920,
    NPC_LIGHTNING_VISUAL_2      = 69921,

    // Ra-den
    NPC_RA_DEN                  = 69473,
    NPC_ESSENCE_OF_VITA         = 69870,
    NPC_ESSENCE_OF_ANIMA        = 69869,
    NPC_SANGUINE_HORROR         = 69871,
    NPC_CRACKLING_STALKER       = 69872,
    NPC_CORRUPTED_ANIMA         = 69957,
    NPC_CORRUPTED_VITA          = 69958,

    // Between the bosses, first half
    NPC_GENERAL_BUNNY           = 45979,
    NPC_WIND_BUNNY              = 59394,
    NPC_SPEAR_SHAPER            = 69388,
    NPC_SPEAR                   = 69438,
    NPC_STORM_CALLER            = 69390,
    NPC_WATER_BINDER            = 69455,
    NPC_BLADE_INITIATE          = 70230,
    NPC_SPIRIT_FLAYER           = 70246,
    NPC_ANCIENT_PYTHON          = 70448,
    NPC_TORMENTED_SPIRIT        = 70341,
    NPC_LOST_SOUL               = 70441,
    NPC_SOUL_FED_CONSTRUCT      = 70308,
    NPC_DRAZKIL                 = 70445,
    NPC_FLAME_CHANTER           = 69909,
    NPC_FROST_WARDEN            = 69910,
    NPC_GLACIAL_FREEZE_TOTEM    = 70047,
    NPC_SAND_CONJURER           = 69899,
    NPC_GURUBASHI_BERSERKER     = 69905,
    NPC_GURUBASHI_BERSERKER_2   = 69916,
    NPC_HIGH_PRIEST             = 69906,
    NPC_ZANDALARI_WARLORD       = 69911,
    NPC_GARAJAL_ON_THE_WAY      = 70056,
    NPC_SHADOWED_VOODOO_SPIRIT  = 70060,
    NPC_ZANDALARI_PROPHET       = 70557,
    NPC_ZANDALARI_PRELATE       = 69927,
    NPC_GREATER_CAVE_BAT        = 69351,
    NPC_CAVE_BAT                = 69352,
    NPC_SHALE_STALKER           = 70587,
    NPC_FUNGAL_GROWTH           = 70153,
    NPC_MIST_LURKER             = 70594,
    NPC_CAVERN_BURROWER         = 70589,
    NPC_CAVE_MUSHROOM           = 70545,
    NPC_CORPSE_SPIDER           = 68248,
    NPC_CORPSE_SPIDER_WEB       = 68249,
    NPC_BOW_FLY_SWARM           = 68222,
    NPC_BOW_FLY_SWARM_2         = 70294,
    NPC_GASTROPOD               = 68220,
    NPC_BORE_WORM               = 68221,
    NPC_CHOKING_GAS             = 70306,
    NPC_TORTOS_CAVE_BUNNY       = 55091,

    // Between the bosses, second half
    NPC_ROAMING_FOG             = 68313,
    NPC_QUIVERING_BLOB          = 69383,
    NPC_ERUPTION                = 70029,
    NPC_HIDDEN_FOG              = 69375,
    NPC_THUNDER_LORD            = 69821,
    NPC_LIGHTNING_GUARDIAN      = 69834,
    NPC_THUNDER_TRAP            = 69825,
    NPC_MANCHU                  = 70202,
    NPC_WEISHEN                 = 70205,
    NPC_UNTRAINED_QUILEN        = 70206,
    NPC_UNTRAINED_QUILEN_2      = 70209,
    NPC_CELESTIAL_SHAPER        = 70240,
    NPC_RITUAL_GUARD            = 70179,
    NPC_MUCKBAT                 = 70232,
    NPC_SPIDERLING              = 70227,
    NPC_PUTRID_WASTE            = 70219,
    NPC_ROTTING_SCAVENGER       = 70224,
    NPC_SPLASH_GRATE            = 69494,
    NPC_GARAJAL_TRASH_SOUL      = 70137,
    NPC_INVISIBLE_STALKER       = 70633,

    // The dark ritualists: 69702 is spawned, the others only lend their names and looks
    NPC_DARK_RITUALIST          = 69702,
    NPC_RITUALIST_THAL          = 69709,
    NPC_RITUALIST_KROLL         = 69710,
    NPC_RITUALIST_KITLING       = 69716,
    NPC_RITUALIST_AUTON         = 69718,
    NPC_RITUALIST_MEGARA        = 69719,
    NPC_RITUALIST_SIRIAN        = 69720,
    NPC_RITUALIST_JAGAROTH      = 69721,
    NPC_RITUALIST_MOROK         = 69722,
    NPC_RITUALIST_VOORD         = 69723,
    NPC_RITUALIST_XERON         = 69724,
    NPC_RITUALIST_RILL          = 69725,
    NPC_RITUALIST_ARIDIAN       = 69726,
    NPC_RITUALIST_DRAHVIN       = 69727,
    NPC_RITUALIST_BANDRIL       = 69728,
    NPC_RITUALIST_GOND          = 69729,
    NPC_RITUALIST_OGRON         = 69730,
    NPC_RITUALIST_DRASHIG       = 69731,
    NPC_RITUALIST_WIRRN         = 69732,
    NPC_RITUALIST_MALUS         = 69733,
    NPC_RITUALIST_FENDAHL       = 69734,
    NPC_RITUALIST_OGRI          = 69735,
    NPC_RITUALIST_RUTAN         = 69736,
    NPC_RITUALIST_MANDREL       = 69737,
    NPC_RITUALIST_TETRAP        = 69738
};

enum ToTGameObjects : uint32
{
    // Jin'rokh
    GO_JINROKH_APPROACH         = 218665,
    GO_JINROKH_ENTRANCE         = 218664,
    GO_JINROKH_EXIT             = 218663,
    GO_MOGU_STATUE_1            = 218675,
    GO_MOGU_STATUE_2            = 218676,
    GO_MOGU_STATUE_3            = 218677,
    GO_MOGU_STATUE_4            = 218678,

    // Horridon
    GO_HORRIDON_ENTRANCE        = 218667,
    GO_HORRIDON_EXIT            = 218666,
    GO_HORRIDON_GATE            = 218674,
    GO_TRIBAL_DOOR_GURUBASHI    = 218670,
    GO_TRIBAL_DOOR_DRAKKARI     = 218671,
    GO_TRIBAL_DOOR_FARRAKI      = 218672,
    GO_TRIBAL_DOOR_AMANI        = 218673,
    GO_ORB_OF_CONTROL_FARRAKI   = 218193,
    GO_ORB_OF_CONTROL_GURUBASHI = 218374,
    GO_ORB_OF_CONTROL_DRAKKARI  = 218375,
    GO_ORB_OF_CONTROL_AMANI     = 218376,

    // Council of Elders
    GO_COUNCIL_APPROACH_1       = 218658,
    GO_COUNCIL_APPROACH_2       = 218660,
    GO_COUNCIL_ENTRANCE_1       = 218655,
    GO_COUNCIL_ENTRANCE_2       = 218656,
    GO_COUNCIL_EXIT             = 218657,
    GO_BRIDGE_DOOR              = 218469,       // between the council and the bridge over Tortos

    // Tortos and Megaera
    GO_TORTOS_BRIDGE            = 218869,
    GO_TORTOS_COLLISION         = 218987,
    GO_TORTOS_EXIT              = 218980,
    GO_MOGU_BELL                = 218723,       // three of them, one at each eternal guardian
    GO_MEGAERA_EXIT             = 218746,
    GO_MEGAERA_CHEST            = 218805,       // one for each difficulty, spawned only by the instance script
    GO_MEGAERA_CHEST_25         = 618805,
    GO_MEGAERA_CHEST_HEROIC     = 218806,
    GO_MEGAERA_CHEST_HEROIC_25  = 818806,

    // Ji-Kun
    GO_JI_KUN_EXIT              = 218888,
    GO_JI_KUN_FEATHER           = 218543,
    GO_JI_KUN_QUILL_TARGET      = 218625,
    GO_JI_KUN_EGG               = 218382,

    // Durumu
    GO_DURUMU_ENTRANCE          = 218396,
    GO_DURUMU_GRATE_EXIT        = 218395,
    GO_DURUMU_EXIT              = 218390,
    GO_DURUMU_WALL              = 218114,
    GO_ICE_WALL                 = 216606,

    // Primordius
    GO_PRIMORDIUS_ENTRANCE      = 218584,
    GO_PRIMORDIUS_EXIT          = 218585,
    GO_MOGU_BLOOD_VAT           = 218866,

    // Dark Animus and Iron Qon
    GO_ANIMUS_ENTRANCE          = 218392,
    GO_ANIMUS_EXIT              = 218393,
    GO_IRON_QON_SEWER_GATE      = 218388,
    GO_IRON_QON_ENTRANCE        = 218699,
    GO_IRON_QON_EXIT_1          = 218588,
    GO_IRON_QON_EXIT_2          = 218589,
    GO_IRON_QON_EXIT_3          = 218781,
    GO_ICE_TOMB                 = 218627,

    // Twin Consorts
    GO_CONSORTS_ENTRANCE        = 218712,
    GO_CONSORTS_EXIT_1          = 218711,
    GO_CONSORTS_EXIT_2          = 218394,
    GO_CONSORTS_EXIT_3          = 218389,
    GO_CELESTIAL_PILLAR         = 218720,

    // Lei Shen
    GO_CHARGING_STATION         = 218397,
    GO_NORTH_PILLAR             = 218398,
    GO_EAST_PILLAR              = 218399,
    GO_SOUTH_PILLAR             = 218400,
    GO_WEST_PILLAR              = 218401,
    GO_SW_WINDOW                = 218408,
    GO_NW_WINDOW                = 218409,
    GO_SE_WINDOW                = 218410,
    GO_NE_WINDOW                = 218411,
    GO_WIND_FX_NE               = 218412,
    GO_WIND_FX_SE               = 218413,
    GO_WIND_FX_SW               = 218414,
    GO_WIND_FX_NW               = 218415,
    GO_PAD_BALCONY              = 218417,
    GO_PAD_PLATFORM             = 218418,
    GO_FLOOR_FX_SOUTH           = 218419,
    GO_FLOOR_FX_NORTH           = 218420,
    GO_FLOOR_FX_WEST            = 218421,
    GO_FLOOR_FX_EAST            = 218422,
    GO_DISC_COLLISION           = 218488,       // summoned by the script
    GO_CONDUIT_COLLISION        = 218540,       // four of them, one at each pillar

    // Ra-den
    GO_RA_DEN_IRIS              = 218553,
    GO_RA_DEN_DOOR_1            = 218554,
    GO_RA_DEN_DOOR_2            = 218555,
    GO_RA_DEN_CHEST             = 218997,       // 10 and 25 players, heroic; summoned
    GO_RA_DEN_CHEST_25          = 818997
};

enum ToTSharedSpells : uint32
{
    SPELL_BERSERK               = 26662,        // MoP: 144369
    SPELL_LIGHTNING_FIXATE      = 137422,       // focused lightning, in Jin'rokh's room and on the way to him
    SPELL_LIGHTNING_VISUAL      = 137425
};

// DoAction. Numbers from 100 on are free for the second half.
enum ToTActions
{
    ACTION_ENCOUNTER_START      = 1,
    ACTION_ENCOUNTER_RESET,
    ACTION_ENCOUNTER_WON,
    ACTION_START_INTRO,

    ACTION_SECOND_HALF          = 100
};

template <class AI, class T>
inline AI* GetToTAI(T* obj)
{
    return GetInstanceAI<AI>(obj, ToTScriptName);
}

#define RegisterToTCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetToTAI)
#define RegisterToTGameObjectAI(ai_name) RegisterGameObjectAIWithFactory(ai_name, GetToTAI)
}

namespace DCPandariaToT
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

// Every living player of the raid is a bot, stands within the radius of the centre and fights nobody.
inline bool IsRaidOfBotsWaiting(Map* map, Position const& center, float radius)
{
    std::vector<Player*> const fighters = GetFighters(map, center, radius);
    return !fighters.empty() && !HasHuman(map, center) && fighters.size() >= GetFighters(map, center).size()
        && std::ranges::none_of(fighters, [](Player* player) { return player->IsInCombat(); });
}

inline bool IsWipe(Map* map, Position const& center, float radius)
{
    return GetFighters(map, center, radius).empty();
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
// over. UpdateVictim would turn it with its victim, so UpdateAI has to return while IsRunning says so.
class AimedCast
{
public:
    bool Start(Creature* caster, float angle, uint32 spellId)
    {
        FaceNow(caster, angle);
        caster->SetTarget();
        _running = caster->CastSpell(caster, spellId, false) == SPELL_CAST_OK;
        if (!_running)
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

// The time a raid has for a fight that ends by the clock. Bots hit less hard than players: if at least half of the
// raid are bots, half as long again.
inline Milliseconds GetTimeLimit(Map* map, Milliseconds limit)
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

    return players && bots * 2 >= players ? limit * 3 / 2 : limit;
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
inline void HoldAura(Unit* caster, Unit* target, uint32 spellId, Milliseconds time)
{
    uint32 const id = SpellFor(caster, spellId);
    Aura* aura = target->GetAura(id);
    if (!aura)
        aura = caster->AddAura(id, target);

    if (aura)
        aura->SetDuration(int32(time.count()));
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
// botHealthPct: a bot loses at most this part of its health, whatever makes the damage grow.
inline void StrikeFor(Unit* caster, Unit* victim, uint32 spellId, int32 amount, int32 botHealthPct = 100)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SpellFor(caster, spellId));
    if (!spellInfo || amount <= 0 || !victim->IsAlive() || victim->IsImmunedToDamage(caster, spellInfo))
        return;

    uint32 damage = caster->SpellDamageBonusDone(victim, spellInfo, uint32(amount), SPELL_DIRECT_DAMAGE, EFFECT_0);
    damage = victim->SpellDamageBonusTaken(caster, spellInfo, damage, SPELL_DIRECT_DAMAGE);
    if (botHealthPct < 100)
        damage = uint32(SpareBot(victim, int32(damage), botHealthPct));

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
    StrikeFor(caster, victim, spellId, int32(ValueOf(caster, spellId) * factor), botHealthPct);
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

// A pool on the ground that is only a picture; it stays as long as the prop. The looks for it draw a pool of 4.72 yards
// on a creature of scale 1. It is drawn a little larger than it hurts.
inline void ShowPool(Creature* prop, uint32 look, float radius)
{
    prop->SetObjectScale(radius * 1.08f / 4.72f);
    prop->AddAura(look, prop);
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
}

#endif // DEF_THRONE_OF_THUNDER_DC_H
