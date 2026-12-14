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

// DarkChaos downport of the Cataclysm dungeon The Vortex Pinnacle (map 657).
// Ported from the Cataclysm Preservation Project "CataTC" 4.3.4 tree
// (Kalimdor/VortexPinnacle) and adapted to AzerothCore 3.3.5a idioms.
// ScriptNames, map/NPC/spell ids and the DataTypes values are unchanged, so the
// cata_world rows (Custom/Custom feature SQLs/worlddb/VortexPinnacle) bind as-is;
// the Golden Orb SmartAI sets instance data 14 (DATA_COLLECTED_GOLDEN_ORB).

#ifndef DEF_VORTEX_PINNACLE_H
#define DEF_VORTEX_PINNACLE_H

#include "CreatureAIImpl.h"
#include "Position.h"

namespace VortexPinnacle
{
#define VPScriptName "instance_vortex_pinnacle"
constexpr char const* DataHeader = "VP";

uint32 const EncounterCount = 3;
uint32 const MapVortexPinnacle = 657;

enum VPDataTypes
{
    // Encounters
    DATA_GRAND_VIZIER_ERTAN     = 0,
    DATA_ALTAIRUS               = 1,
    DATA_ASAAD                  = 2,

    // Slipstreams (identified by their spawn position)
    DATA_SLIPSTREAM_ERTAN_1     = 3,
    DATA_SLIPSTREAM_ERTAN_2     = 4,
    DATA_SLIPSTREAM_ERTAN_3     = 5,
    DATA_SLIPSTREAM_ALTAIRUS_1  = 6,
    DATA_SLIPSTREAM_ALTAIRUS_2  = 7,
    DATA_SLIPSTREAM_ALTAIRUS_3  = 8,
    DATA_SLIPSTREAM_ALTAIRUS_4  = 9,
    DATA_SLIPSTREAM_ALTAIRUS_5  = 10,
    DATA_SLIPSTREAM_ASAAD_1     = 11,
    DATA_SLIPSTREAM_ENTRANCE_1  = 12,
    DATA_SLIPSTREAM_ENTRANCE_2  = 13,

    // Misc
    DATA_COLLECTED_GOLDEN_ORB   = 14
};

enum VPCreatureIds
{
    // Bosses
    BOSS_GRAND_VIZIER_ERTAN         = 43878,
    BOSS_ALTAIRUS                   = 43873,
    BOSS_ASAAD                      = 43875,

    // Encounter related creatures
    NPC_ERTANS_VORTEX               = 46007,
    NPC_INVISIBLE_STALKER           = 42844,
    NPC_AIR_CURRENT                 = 47305,
    NPC_TWISTER                     = 47342,
    NPC_STORM_TARGET                = 46387,
    NPC_UNSTABLE_GROUNDING_FIELD    = 46492,
    NPC_GROUNDING_FIELD_ASAAD       = 47000,
    NPC_SKYFALL_STAR                = 52019,

    // Trash and environment
    NPC_SLIPSTREAM                  = 45455,
    NPC_SLIPSTREAM_LANDING_ZONE     = 45504,
    NPC_HOWLING_GALE                = 45572,
    NPC_ZEPHYR                      = 45991,
    NPC_SKYFALL                     = 45981,
    NPC_GOLDEN_ORB                  = 51157,
    NPC_GROUNDING_FIELD             = 47085
};

enum VPSharedSpells
{
    SPELL_BEAM_A                    = 87721,
    SPELL_BEAM_B                    = 87722,
    SPELL_BEAM_C                    = 87723
};

enum VPSharedActions
{
    ACTION_GROUNDING_FIELD_TOP      = 1,
    ACTION_SKYFALL_STAR_DEAD        = 2
};

enum VPPaths
{
    PATH_ZEPHYR_SOUTH               = 4599100,
    PATH_ZEPHYR_NORTH               = 4599101
};

enum VPWorldStates
{
    WS_GOLDEN_ORBS_COLLECTED        = 5649
};

uint8 const PrismGroundingFieldPoints = 3;

// Where a slipstream (and the fall catch) puts a player. CataTC's catch-fall teleport targets.
Position const EntranceTeleportPos = { -361.0174f,  -6.359375f, 632.7807f, 0.0f };
Position const AltairusTeleportPos = { -906.08f,    -176.514f,  664.5053f, 2.86234f };
Position const AsaadTeleportPos    = { -1193.67f,    472.835f,  634.8653f, 0.506145f };

// Below this height a player has fallen off the platforms (the lowest spawn stands at 619.8; Cata's catch-fall
// trigger boxes reach up to 615).
float const FallCatchZ = 605.0f;

template <class AI, class T>
inline AI* GetVortexPinnacleAI(T* obj)
{
    return GetInstanceAI<AI>(obj, VPScriptName);
}

#define RegisterVortexPinnacleCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetVortexPinnacleAI)
}

#endif
