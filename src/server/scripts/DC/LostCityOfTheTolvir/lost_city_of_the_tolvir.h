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

// DarkChaos downport of the Cataclysm dungeon Lost City of the Tol'vir (map 755).
// Ported from the Cataclysm Preservation Project "CataTC" 4.3.4 tree
// (Kalimdor/LostCityOfTheTolvir) and adapted to AzerothCore 3.3.5a idioms.
// ScriptNames, map/NPC/GO/spell ids are unchanged so the cata_world rows
// (Custom/Custom feature SQLs/worlddb/LostCityOfTheTolvir) bind as-is.

#ifndef DEF_LOST_CITY_OF_THE_TOLVIR_H
#define DEF_LOST_CITY_OF_THE_TOLVIR_H

#include "CreatureAIImpl.h"
#include "Position.h"

namespace LostCityOfTheTolvir
{
#define LCTScriptName "instance_lost_city_of_the_tolvir"
constexpr char const* DataHeader = "LCT";

uint32 const EncounterCount = 6;
uint32 const MapLostCity = 755;

enum LCTDataTypes
{
    // Encounter States
    DATA_GENERAL_HUSAM              = 0,
    DATA_LOCKMAW_AND_AUGH           = 1,
    DATA_HIGH_PROPHET_BARIM         = 2,
    DATA_SIAMAT                     = 3,
    DATA_LOCKMAW                    = 4,
    DATA_AUGH                       = 5,

    // Additional Data
    DATA_SIAMAT_PLATFORM            = 6,
    DATA_BLAZE_OF_THE_HEAVENS       = 7,
    DATA_HARBINGER_OF_DARKNESS      = 8,
    DATA_LOCKMAW_COMBAT_ASSISTANCE  = 9,
    DATA_SERVANT_OF_SIAMAT_1        = 10,
    DATA_SERVANT_OF_SIAMAT_2        = 11,
    DATA_SERVANT_OF_SIAMAT_3        = 12,
    DATA_SIAMAT_ENABLED             = 13
};

enum LCTCreatureIds
{
    // Bosses
    BOSS_GENERAL_HUSAM                  = 44577,
    BOSS_LOCKMAW                        = 43614,
    BOSS_AUGH                           = 49045,
    BOSS_HIGH_PROPHET_BARIM             = 43612,
    BOSS_SIAMAT                         = 44819,

    // General Husam
    NPC_BAD_INTENTIONS_TARGET           = 44586,
    NPC_SHOCKWAVE_STALKER               = 44711,
    NPC_SHOCKWAVE_VISUAL                = 44712,
    NPC_TOLVIR_LAND_MINE                = 44840,

    // High Prophet Barim
    NPC_REPENTANCE                      = 43817,
    NPC_BLAZE_OF_THE_HEAVENS            = 48906,
    NPC_BLAZE_OF_THE_HEAVENS_FIRE       = 48907,
    NPC_BLAZE_OF_THE_HEAVENS_SUMMONER   = 48904,
    NPC_SOUL_FRAGMENT                   = 43934,
    NPC_HARBINGER_OF_DARKNESS           = 43927,

    NPC_DUST_FLAIL_FRONT_STALKER        = 43655,
    NPC_ADD_STALKER                     = 45124,
    NPC_AUGH_DART                       = 45379,
    NPC_SERVANT_OF_SIAMAT_1             = 45259,
    NPC_SERVANT_OF_SIAMAT_2             = 45268,
    NPC_SERVANT_OF_SIAMAT_3             = 45269,
    NPC_MINION_OF_SIAMAT                = 44704,
    NPC_MINION_OF_SIAMAT_STORM          = 44713,
    NPC_CLOUD_BURST                     = 44541,

    // Misc
    NPC_WIND_TUNNEL                     = 48092
};

enum LCTGameObjectIds
{
    GO_SIAMATS_PLATFORM = 205365
};

enum LCTSpells
{
    SPELL_SUMMON_CROCOLISK      = 84242,
    SPELL_SUMMON_AUGH_DART      = 84809,
    SPELL_SUMMON_AUGH_WHIRLWIND = 84808
};

enum LCTMisc
{
    ZONE_ID_LOST_CITY                   = 5396,

    ASSISTANCE_NONE                     = 0,
    ASSISTANCE_SUMMON_AUGH_DART         = 1,
    ASSISTANCE_SUMMON_AUGH_WHIRLWIND    = 2,
    ASSISTANCE_SUMMON_CROCOLISKS        = 3,

    // Cata phases 169 (normal) / 173 (Barim's spirit realm) become phase masks here: the spirit realm is mask 2
    // (aura 82139, SPELL_AURA_PHASE misc 2), phase group 391 (both) is mask 3.
    PHASEMASK_LCT_SPIRIT_REALM          = 2,
    PHASEMASK_LCT_BOTH                  = 3
};

// The two landings on Siamat's platform (the Wind Tunnel Landing Zones 48097 at z ~35.5; navmesh 35.6), each facing
// Siamat. Slipstream 85016 is a Cata spline ride that 3.3.5 does not fly reliably, so the instance carries a player
// who steps into a wind tunnel to the landing nearer that tunnel, and a tunnel's rider the ride did not move is set
// down there too.
Position const SiamatLandingSouth = { -10910.6f, -1432.01f, 36.0f, 2.437f };
Position const SiamatLandingNorth = { -10940.9f, -1350.92f, 36.0f, 4.558f };

inline Position const& GetNearestSiamatLanding(float x, float y)
{
    return SiamatLandingSouth.GetExactDist2d(x, y) <= SiamatLandingNorth.GetExactDist2d(x, y) ? SiamatLandingSouth
        : SiamatLandingNorth;
}

template <class AI, class T>
inline AI* GetLostCityOfTheTolvirAI(T* obj)
{
    return GetInstanceAI<AI>(obj, LCTScriptName);
}

#define RegisterLostCityOfTheTolvirAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetLostCityOfTheTolvirAI)
}

#endif // DEF_LOST_CITY_OF_THE_TOLVIR_H
