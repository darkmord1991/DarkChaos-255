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

// DarkChaos downport of the Cataclysm raid Throne of the Four Winds (map 754).
// Ported from the Cataclysm Preservation Project "CataTC" 4.3.4 tree (Kalimdor/ThroneOfTheFourWinds) and adapted to
// AzerothCore 3.3.5a idioms. ScriptNames, map / NPC / spell ids and the DataTypes values are unchanged, so the
// cata_world rows (Custom/Custom feature SQLs/worlddb/ThroneOfTheFourWinds) bind as-is.
// The Cata vehicle chains (jet streams, catch fall, slipstreams, Hurricane, Squall Line, Relentless Storm) do not exist
// on 3.3.5: the instance script and the boss scripts replace them (see the "AC deltas" comment of each file).

#ifndef DEF_THRONE_OF_THE_FOUR_WINDS_H
#define DEF_THRONE_OF_THE_FOUR_WINDS_H

#include "CreatureAIImpl.h"
#include "Map.h"
#include "Player.h"
#include "Position.h"
#include "Random.h"
#include "WorldSession.h"
#include <cmath>

namespace ThroneOfTheFourWinds
{
#define TotFWScriptName "instance_throne_of_the_four_winds"
constexpr char const* DataHeader = "TOTFW";

uint32 const EncounterCount = 2;
uint32 const MapThroneOfTheFourWinds = 754;

enum TFWDataTypes
{
    // Encounter states
    DATA_CONCLAVE_OF_WIND               = 0,
    DATA_ALAKIR                         = 1,

    // Additional data
    DATA_ANSHAL                         = 2,
    DATA_NEZIR                          = 3,
    DATA_ROHASH                         = 4,
    DATA_SKYWALL_DJIN_TORNADO           = 6,
    DATA_SKYWALL_DJIN_FROST             = 7,
    DATA_SKYWALL_DJIN_HEALING           = 8,
    DATA_SKYWALL_WIND_DRAFT_EFFECT      = 9,
    DATA_ACID_RAIN_WEATHER              = 11,
    DATA_WORLD_TRIGGER_INFINITE_AOI     = 13,

    // DarkChaos additions (no CataTC counterpart)
    DATA_ALAKIR_PHASE                   = 20,   // SetData / GetData: Al'Akir's phase (0 when not engaged)
    DATA_LIGHTNING_STRIKE_TRIGGER       = 21,   // GetGuidData: the Lightning Strike Trigger (48977)
    // GetData: entry of the councillor whose turn it is while a raid of bots alone fights the Conclave, else 0
    DATA_CONCLAVE_BOT_TARGET            = 22
};

// GetData of a Conclave councillor: 1 while he is down to 1 % and out of the fight
uint32 const DATA_IS_GATHERING_STRENGTH = 1;

enum TFWCreatureIds
{
    // Bosses
    BOSS_ANSHAL                                         = 45870,
    BOSS_NEZIR                                          = 45871,
    BOSS_ROHASH                                         = 45872,
    BOSS_ALAKIR                                         = 46753,

    // Creatures
    NPC_WORLD_TRIGGER                                   = 21252,

    // Conclave of Wind
    NPC_RAVENOUS_CREEPER                                = 45812,
    NPC_RAVENOUS_CREEPER_TRIGGER                        = 45813,
    NPC_SOOTHING_BREEZE                                 = 46246,
    NPC_TORNADO                                         = 46207,

    // Al'Akir
    NPC_SLIPSTREAM                                      = 47066,
    NPC_LIGHTNING_STRIKE_TRIGGER                        = 48977,
    NPC_LIGHTNING_STRIKE_TRIGGER_HEROIC_CHAIN_CASTER    = 50254,
    NPC_ICE_STORM_MOVER                                 = 46734,
    NPC_ICE_STORM                                       = 46973,
    NPC_SQUALL_LINE_SW                                  = 48854,
    NPC_SQUALL_LINE_SE                                  = 48855,
    NPC_STORMLING_PRE_EFFECT                            = 47177,
    NPC_STORMLING                                       = 47175,
    NPC_WORLD_TRIGGER_INFINITE_AOI                      = 36171,
    NPC_LIGHTNING_CLOUDS_BOTTOM                         = 51597,
    NPC_LIGHTNING_CLOUDS_EXTRA_VISUALS_BOTTOM           = 51598,
    NPC_LIGHTNING_CLOUDS                                = 48190,
    NPC_LIGHTNING_CLOUDS_EXTRA_VISUALS                  = 48196
};

enum TFWSpells
{
    // Players
    SPELL_JET_STREAM_TRIGGERED      = 84610,    // safe fall during a jet-stream throw (only its aura effect is used)
    SPELL_SLIPSTREAM_SAFE_FALL      = 87740,
    SPELL_EYE_OF_THE_STORM          = 82724,    // SPELL_AURA_FLY (Al'Akir phase 3)
    SPELL_SERENITY                  = 89750,    // SPELL_AURA_FLY + speed (after Al'Akir)

    // Bosses
    SPELL_BERSERK                   = 26662
};

enum TFWGameObjectIds
{
    GO_SKYWALL_WIND_DRAFT_EFFECT_CENTER = 207922,
    GO_SKYWALL_DJIN_TORNADO             = 206701,
    GO_SKYWALL_DJIN_FROST               = 206700,
    GO_SKYWALL_DJIN_HEALING             = 206699
};

enum TFWActions
{
    ACTION_CONCLAVE_DEFEATED            = 1,
    ACTION_CONCLAVE_AT_FULL_STRENGTH    = 3,
    ACTION_CONCLAVE_ENERGY              = 4     // DarkChaos: the instance pushes the shared energy to the councillors
};

enum TFWMisc
{
    ZONE_ID_THRONE_OF_THE_FOUR_WINDS    = 5638,
    CONCLAVE_MAX_ENERGY                 = 90
};

enum TFWAlakirPhases
{
    ALAKIR_PHASE_NONE   = 0,
    ALAKIR_PHASE_ONE    = 1,
    ALAKIR_PHASE_TWO    = 2,
    ALAKIR_PHASE_THREE  = 3
};

// Platform centres (the outer platforms' floor is the WMO's groups 001-004 at z 199.5; Al'Akir's is group 000 at 191).
Position const EntrancePlatformPos  = { -288.0f,   816.5f,   199.6f };
Position const AnshalPlatformPos    = { -47.953f,  1053.439f, 199.6f };
Position const NezirPlatformPos     = { 189.39f,   812.57f,  199.6f };
Position const RohashPlatformPos    = { -51.46f,   576.25f,  199.6f };
Position const AlakirPlatformPos    = { -49.65f,   815.08f,  191.1f };
Position const EntranceLandingPos   = { -305.42f,  816.58f,  199.489f, 0.0f };

// Al'Akir phase 3: where the storm holds the players (CataTC RelentlessStormTeleportReferencePos, +-15 yd each axis).
Position const RelentlessStormTeleportReferencePos = { -126.0f, 838.0f, 316.0f };

inline Position GetRelentlessStormPosition()
{
    return { RelentlessStormTeleportReferencePos.GetPositionX() + frand(-15.0f, 15.0f),
        RelentlessStormTeleportReferencePos.GetPositionY() + frand(-15.0f, 15.0f),
        RelentlessStormTeleportReferencePos.GetPositionZ() + frand(-15.0f, 15.0f),
        RelentlessStormTeleportReferencePos.GetAngle(&AlakirPlatformPos) };
}

// The four slipstreams to Al'Akir (his summon group 0): each hangs 10 yd over the centre of an outer platform.
Position const SlipstreamPositions[] =
{
    { -51.0972f,  576.807f, 209.706f },
    { -287.604f,  816.51f,  209.706f },
    { -47.9531f,  1053.3f,  209.706f },
    { 188.823f,   813.54f,  209.706f }
};

// Where a slipstream sets a player down: CataTC's throw lands Al'Akir's combat reach + 10 yd from his home, on the
// slipstream's side (the outer ring of his platform), facing him.
float const SlipstreamLandingExtraDistance = 10.0f;

inline Position GetSlipstreamLanding(Position const& alakirHome, float alakirCombatReach, Position const& slipstream)
{
    float const angle = alakirHome.GetAngle(&slipstream);
    float const distance = alakirCombatReach + SlipstreamLandingExtraDistance;
    return { alakirHome.GetPositionX() + distance * std::cos(angle),
        alakirHome.GetPositionY() + distance * std::sin(angle), AlakirPlatformPos.GetPositionZ() + 1.0f,
        angle + float(M_PI) };
}

// A Conclave councillor only fights players on his own platform (CataTC's MAX_HOME_POSITION_DISTANCE).
float const ConclavePlatformRadius = 65.0f;
// Al'Akir's platform (CataTC boss_alakir.cpp MAX_HOME_POSITION_DISTANCE).
float const AlakirPlatformRadius = 70.0f;

// True if no player on the map sits at a keyboard, alive or dead.
inline bool IsRaidOfBots(Map* map)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (!player->IsGameMaster() && !(player->GetSession() && player->GetSession()->IsBot()))
                return false;

    return true;
}

template <class AI, class T>
inline AI* GetThroneOfTheFourWindsAI(T* obj)
{
    return GetInstanceAI<AI>(obj, TotFWScriptName);
}

#define RegisterThroneOfTheFourWindsCreatureAI(ai_name) \
    RegisterCreatureAIWithFactory(ai_name, GetThroneOfTheFourWindsAI)
}

#endif
