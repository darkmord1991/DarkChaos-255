/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// DarkChaos downport of the Cataclysm dungeon Halls of Origination (map 644).
// Ported from the Cataclysm Preservation Project "CataTC" 4.3.4 tree
// (Kalimdor/HallsOfOrigination) and adapted to AzerothCore 3.3.5a idioms.
// ScriptNames, map/NPC/GO/spell ids are unchanged so the cata_world rows
// (Custom/Custom feature SQLs/worlddb/HallsOfOrigination) bind as-is.

#ifndef DEF_HALLS_OF_ORIGINATION_H
#define DEF_HALLS_OF_ORIGINATION_H

#include "CreatureAIImpl.h"
#include "Position.h"

namespace HallsOfOrigination
{
#define HoOScriptName "instance_halls_of_origination"
constexpr char const* DataHeader = "HOO";

uint32 const EncounterCount = 7;
uint32 const MapHallsOfOrigination = 644;

enum HOOData
{
    // Bosses
    DATA_TEMPLE_GUARDIAN_ANHUUR = 0,
    DATA_EARTHRAGER_PTAH        = 1,
    DATA_ANRAPHET               = 2,
    DATA_ISISET                 = 3,
    DATA_AMMUNAE                = 4,
    DATA_SETESH                 = 5,
    DATA_RAJH                   = 6,

    // Temple Guardian Anhuur
    DATA_ANHUUR_DOOR,
    DATA_HANDLE_SHIELD_VISUAL,
    DATA_HANDLE_BEAM_OF_LIGHT,

    // Anraphet
    DATA_BRANN_0,
    DATA_VAULT_OF_LIGHTS_ENTRANCE_DOOR,
    DATA_LIGHT_MACHINE_1,
    DATA_LIGHT_MACHINE_2,
    DATA_LIGHT_MACHINE_3,
    DATA_LIGHT_MACHINE_4,
    DATA_LASER_BEAMS_1,
    DATA_LASER_BEAMS_2,
    DATA_LASER_BEAMS_3,
    DATA_LASER_BEAMS_4,
    DATA_SUN_MIRROR,
    DATA_VAULT_OF_LIGHTS_BOSS_DOOR,
    DATA_WARDEN_1_DIED,
    DATA_WARDEN_2_DIED,
    DATA_WARDEN_3_DIED,
    DATA_WARDEN_4_DIED,
    DATA_WARDEN_NUMBER,
    DATA_VAULT_OF_LIGHTS,

    // Earthrager Ptah
    DATA_SUMMON_SANDSTORM_ADDS,

    // Isiset
    DATA_ISISET_PHASE,
    DATA_ISISET_ASTRAL_RAIN_ALIVE,
    DATA_ISISET_CELESTIAL_CALL_ALIVE,
    DATA_ISISET_VEIL_OF_SKY_ALIVE,

    // Setesh
    DATA_SETESH_ADD_STALKER,

    // Misc
    DATA_LIFT_OF_THE_MAKERS,
    DATA_LIFT_OF_THE_MAKERS_UPPER,
    DATA_LIFT_UPPER_DESCENT // SetData: send the upper car down after a delay; GetData: 1 while that is pending
};

enum HOOCreatures
{
    // Bosses
    BOSS_TEMPLE_GUARDIAN_ANHUUR     = 39425,
    BOSS_EARTHRAGER_PTAH            = 39428,
    BOSS_ANRAPHET                   = 39788,
    BOSS_ISISET                     = 39587,
    BOSS_AMMUNAE                    = 39731,
    BOSS_SETESH                     = 39732,
    BOSS_RAJH                       = 39378,

    // Temple Guardian Anhuur
    NPC_CAVE_IN_STALKER             = 40183,
    NPC_SEARING_LIGHT               = 40283,
    NPC_PIT_VIPER                   = 39444,

    // Earthrager Ptah
    NPC_BEETLE_STALKER              = 40459, // Summons both Jeweled Scarab and Dustbone Horror
    NPC_JEWELED_SCARAB              = 40458,
    NPC_DUSTBONE_HORROR             = 40450,
    NPC_QUICKSAND                   = 40503,
    NPC_HOO_CAMEL                   = 39443,
    NPC_TUMULTOUS_EARTHSTORM        = 40406,

    // Anraphet
    NPC_FIRE_WARDEN                 = 39800,
    NPC_EARTH_WARDEN                = 39801,
    NPC_WATER_WARDEN                = 39802,
    NPC_AIR_WARDEN                  = 39803,
    NPC_BRANN_BRONZEBEARD_0         = 39908,
    NPC_OMEGA_STANCE                = 41194,
    NPC_ALPHA_BEAM                  = 41144,
    NPC_STONE_TROGG_PILLAGER        = 39804,
    NPC_STONE_TROGG_BRUTE           = 40251,
    NPC_STONE_TROGG_ROCK_FLINGER    = 40252,
    NPC_WHIRLING_WINDS              = 41245,
    NPC_AQUA_BUBBLE                 = 41257,

    // Isiset
    NPC_SPATIAL_FLUX_TRASH          = 39612,
    NPC_ENERGY_FLUX_TRASH           = 44015,
    NPC_SPATIAL_ANOMALY             = 40170,
    NPC_FLUX_ANIMATOR               = 40033,
    NPC_STAR_SHARD                  = 40106,

    // Ammunae
    NPC_SEEDLING_POD_VISUAL         = 40592,
    NPC_BLOODPETAL_BLOSSOM          = 40620,
    NPC_BLOODPETAL_BLOSSOM_VISUAL   = 40622,
    NPC_BLOODPETAL_SPROUT           = 40630,

    // Setesh
    NPC_SETESH_CHAOS_SEED           = 41126,
    NPC_SETESH_CHAOS_BLAST          = 41041,
    NPC_SETESH_CHAOS_PORTAL         = 41055,
    NPC_SETESH_ADD_STALKER          = 41479,
    NPC_SETESH_VOID_RIFT            = 39266,

    // Rajh
    NPC_INFERNO_LEAP                = 47040,
    NPC_BLAZING_INFERNO             = 40927,
    NPC_SUN_TOUCHED_SERVANT         = 39366,
    NPC_SUN_TOUCHED_SPRITE          = 39369,
    NPC_SUN_TOUCHED_SPRITELING      = 39370
};

enum HOOGameObjects
{
    GO_ANHUURS_BRIDGE                   = 206506,
    GO_BEACON_OF_LIGHT_NORMAL_1         = 203136,
    GO_BEACON_OF_LIGHT_NORMAL_2         = 203133,
    GO_BEACON_OF_LIGHT_HEROIC_1         = 207219,
    GO_BEACON_OF_LIGHT_HEROIC_2         = 207218,

    GO_DOODAD_ULDUM_ELEVATOR_COL01      = 207725,
    GO_DOODAD_ULDUM_DOOR_14             = 202306,
    GO_DOODAD_ULDUM_DOOR_15             = 202307,

    GO_VAULT_OF_LIGHTS_ENTRANCE_DOOR    = 202313,
    GO_SUN_MIRROR                       = 207726,
    GO_VAULT_OF_LIGHTS_BOSS_DOOR        = 202314,

    GO_DOODAD_ULDUM_LIGHTMACHINE_02     = 207374, // South-West
    GO_DOODAD_ULDUM_LIGHTMACHINE_01     = 207375, // South-East
    GO_DOODAD_ULDUM_LIGHTMACHINE_04     = 207376, // North-West
    GO_DOODAD_ULDUM_LIGHTMACHINE_03     = 207377, // North-East

    GO_DOODAD_ULDUM_LASERBEAMS01        = 207662, // South-West
    GO_DOODAD_ULDUM_LASERBEAMS_01       = 207663, // South-East
    GO_DOODAD_ULDUM_LASERBEAMS_02       = 207664, // North-West
    GO_DOODAD_ULDUM_LASERBEAMS_03       = 207665, // North-East

    GO_ULDUM_TEMPLE                     = 207802,
    GO_REORIGINATION_MECHANISM_1        = 207445,
    GO_REORIGINATION_MECHANISM_2        = 207449,
    GO_REORIGINATION_MECHANISM_3        = 207452,
    GO_REORIGINATION_MECHANISM_4        = 207454,
    GO_REORIGINATION_MECHANISM_5        = 207456,

    // The Cata teleport spells 82916 / 82900 are not in this Spell.dbc: go_hoo_transit_device teleports instead.
    GO_HOO_TRANSIT_DEVICE               = 204979,
    GO_HOO_TRANSIT_DEVICE_2             = 204972,
    // Cata ran one lift through three stops; a 3.3.5 transport has only two, so the shaft has two cars:
    // 207547 bottom <-> middle and the DC entry 207548 middle <-> top (TransportAnimation rows 192544-192613).
    GO_LIFT_OF_THE_MAKERS               = 207547,
    GO_LIFT_OF_THE_MAKERS_UPPER         = 207548,
    GO_LIFT_CONTROLLER                  = 207669,
    GO_LIFT_GLASS_STAR                  = 207673,
    GO_LIFT_GLASS_STAR_2                = 207674
};

enum HOOMisc
{
    AREA_TOMB_OF_THE_EARTHRAGER         = 4945,
    SPELL_ZERO_ENERGY_NO_REGEN_AURA     = 72242,

    // Cave In Stalker (beacons)
    SPELL_SHIELD_VISUAL_LEFT            = 83697,
    SPELL_SHIELD_VISUAL_RIGHT           = 83698,
    SPELL_BEAM_OF_LIGHT_LEFT            = 74930,
    SPELL_BEAM_OF_LIGHT_RIGHT           = 76573,

    // Beetle Stalker
    SPELL_BEETLE_BURROW                 = 75463,
    SPELL_SUMMON_JEWELED_SCARAB         = 75462,
    SPELL_SUMMON_DUSTBONE_HORROR        = 75521
};

enum HOOActions
{
    ACTION_PTAH_ADD_DIED,
    ACTION_ANRAPHET_INTRO,
    ACTION_ANRAPHET_DIED,
    ACTION_OMEGA_TRIGGER
};

enum HoODataStates
{
    ACTIVATE_SHIELD_OF_LIGHT = 0,
    DISABLE_SHIELD_OF_LIGHT
};

enum HoOWorldStates
{
    WORLD_STATE_ID_I_HATE_THAT_SONG                 = 5638,
    WORLD_STATE_ID_FASTER_THAN_THE_SPEED_OF_LIGHT   = 5653,
    WORLD_STATE_ID_SUN_OF_A                         = 5639
};

Position const AnraphetSpawnPos     = { -90.2726f, 366.339f, 89.8639f,  3.14159f  };
Position const AnraphetRespawnPos   = { -193.656f, 366.689f, 75.91001f, 3.138207f };

// Head start of the lower lift car leaving the middle floor before the upper car may come down, so the upper car's
// long underside stays clear of the lower car's roof.
constexpr uint32 LiftUpperDescentDelayMs = 2500;

// The 82916 target: the transit hub on the lower floor, where the five outer transit devices send players.
Position const TransitHubPos        = { -536.371f, 193.255f, 79.8388f, 6.24432f };

template <class AI, class T>
inline AI* GetHallsOfOriginationAI(T* obj)
{
    return GetInstanceAI<AI>(obj, HoOScriptName);
}

#define RegisterHallsOfOriginationCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetHallsOfOriginationAI)
}

#endif // DEF_HALLS_OF_ORIGINATION_H
