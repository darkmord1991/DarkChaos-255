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

// DarkChaos downport of the Cataclysm raid The Bastion of Twilight (map 671, directory GrimBatolRaid).
// Ported from the Cataclysm Preservation Project "CataTC" 4.3.4 tree (EasternKingdoms/BastionOfTwilight), Sinestra
// from Project-Neltharion (CataTC has no Sinestra script), and adapted to AzerothCore 3.3.5a idioms. ScriptNames,
// map / NPC / spell ids and the DataTypes values are CataTC's, so the cata_world rows
// (Custom/Custom feature SQLs/worlddb/BastionOfTwilight) bind as-is.
// The encounters are simplified where 3.3.5 lacks the Cata systems (spawn groups, phase ids, alternate power,
// vehicles, the Cata area triggers); every file header lists its "AC deltas".

#ifndef DEF_BASTION_OF_TWILIGHT_H
#define DEF_BASTION_OF_TWILIGHT_H

#include "CreatureAIImpl.h"
#include "Position.h"

class Map;
class Unit;

namespace BastionOfTwilight
{
#define BoTScriptName "instance_bastion_of_twilight"
constexpr char const* DataHeader = "BoT";

uint32 const EncounterCount = 5; // Sinestra (4) only exists on the heroic difficulties
uint32 const MapBastionOfTwilight = 671;

enum BoTDataTypes
{
    // Encounters
    DATA_HALFUS_WYRMBREAKER             = 0,
    DATA_THERALION_AND_VALIONA          = 1,
    DATA_ASCENDANT_COUNCIL              = 2,
    DATA_CHOGALL                        = 3,
    DATA_SINESTRA                       = 4,

    // Creatures
    DATA_PROTO_BEHEMOTH                 = 5,
    DATA_THERALION                      = 6,
    DATA_VALIONA                        = 7,
    DATA_IGNACIOUS                      = 8,
    DATA_FELUDIUS                       = 9,
    DATA_TERRASTRA                      = 10,
    DATA_ARION                          = 11,
    DATA_ELEMENTIUM_MONSTROSITY         = 12,
    DATA_ASCENDANT_COUNCIL_CONTROLLER   = 13,
    DATA_CORRUPTION                     = 14,
    DATA_CHOGALL_EVENT                  = 15,
    DATA_CALEN                          = 16,

    // GameObjects
    DATA_GRIM_BATOL_RAID_TRAP_DOOR      = 17,
    DATA_WHELP_CAGE                     = 18,
    DATA_CACHE_OF_THE_BROODMOTHER       = 19,

    // Halfus Wyrmbreaker
    DATA_ACTIVE_DRAGON_FLAGS            = 20,
    DATA_SLATE_DRAGON                   = 21,
    DATA_NETHER_SCION                   = 22,
    DATA_STORM_RIDER                    = 23,
    DATA_TIME_WARDEN                    = 24
};

enum BoTCreatures
{
    // Bosses
    BOSS_HALFUS_WYRMBREAKER             = 44600,
    BOSS_THERALION                      = 45993,
    BOSS_VALIONA                        = 45992,
    BOSS_IGNACIOUS                      = 43686,
    BOSS_FELUDIUS                       = 43687,
    BOSS_ARION                          = 43688,
    BOSS_TERRASTRA                      = 43689,
    BOSS_ELEMENTIUM_MONSTROSITY         = 43735,
    BOSS_CHOGALL                        = 43324,
    BOSS_SINESTRA                       = 45213,

    // Halfus Wyrmbreaker
    NPC_PROTO_BEHEMOTH                  = 44687,
    NPC_NETHER_SCION                    = 44645,
    NPC_NETHER_SCION_ENCOUNTER          = 44828,
    NPC_SLATE_DRAGON                    = 44652,
    NPC_SLATE_DRAGON_ENCOUNTER          = 44829,
    NPC_STORM_RIDER                     = 44650,
    NPC_STORM_RIDER_ENCOUNTER           = 44826,
    NPC_TIME_WARDEN                     = 44797,
    NPC_TIME_WARDEN_ENCOUNTER           = 44653,
    NPC_ORPHANED_EMERALD_WHELP          = 44641,

    // Theralion and Valiona
    NPC_THERALION_FLIGHT_TARGET_STALKER = 46364,
    NPC_CONVECTIVE_FLAMES               = 46588,
    NPC_VALIONA_DUMMY                   = 46147,
    NPC_UNSTABLE_TWILIGHT               = 46304,
    NPC_COLLAPSING_TWILIGHT_PORTAL      = 46301,

    // Ascendant Council
    NPC_ASCENDANT_COUNCIL_CONTROLLER    = 43691,

    // Cho'gall
    NPC_FIRE_PORTAL                     = 43393,
    NPC_FIRE_ELEMENTAL                  = 43406,
    NPC_SHADOW_PORTAL                   = 43603,
    NPC_SHADOW_LORD                     = 43592,
    NPC_CORRUPTING_ADHERENT             = 43622,
    NPC_BLOOD_OF_THE_OLD_GOD            = 43707,
    NPC_DARKENED_CREATION               = 44045,
    NPC_CORRUPTION                      = 43999,
    NPC_CHOGALL_EVENT                   = 46965,

    // Sinestra
    NPC_CALEN                           = 46277,
    NPC_PULSING_TWILIGHT_EGG            = 46842,
    NPC_WHELP_SPAWNER                   = 48052,
    NPC_TWILIGHT_WHELP                  = 47265,
    NPC_TWILIGHT_DRAKE                  = 48436,
    NPC_TWILIGHT_SPITECALLER            = 48415,

    // Generic
    NPC_INVISIBLE_STALKER               = 42098,
    NPC_TWILIGHT_PHASE_TWISTER          = 45267
};

enum BoTGameObjects
{
    GO_HALFUS_ENTRANCE                  = 205222,
    GO_HALFUS_EXIT                      = 205223,
    GO_DRAGON_SIBLINGS_DOOR_ENTRANCE    = 205224,
    GO_DRAGON_SIBLINGS_DOOR_EXIT        = 205225,
    GO_ASCENDANT_COUNCIL_ENTRANCE       = 205226,
    GO_ASCENDANT_COUNCIL_EXIT           = 205227,
    GO_CHOGALL_ENTRANCE                 = 205228,
    GO_WHELP_CAGE                       = 205087,
    GO_GRIM_BATOL_RAID_TRAP_DOOR        = 205898,
    GO_TWILIGHTS_HAMMER_PORTAL_1        = 205950,
    GO_TWILIGHTS_HAMMER_PORTAL_2        = 205951,
    GO_CACHE_OF_THE_BROODMOTHER         = 208045
};

enum BoTActions
{
    // Halfus Wyrmbreaker
    ACTION_DRAGON_FREED                     = 1,
    ACTION_ORPHANED_WHELP_KILLED            = 2,

    // Theralion and Valiona
    ACTION_START_ARGUMENT_INTRO             = 10,
    ACTION_LIFTOFF                          = 11,

    // Cho'gall (event NPC and boss)
    ACTION_TALK_HALFUS_WYRMBREAKER_INTRO    = 20,
    ACTION_TALK_HALFUS_WYRMBREAKER_DEAD     = 21,
    ACTION_TALK_THERALION_AND_VALIONA_INTRO = 22,
    ACTION_TALK_THERALION_AND_VALIONA_DEAD  = 23,
    ACTION_TALK_ASCENDANT_COUNCIL_INTRO_1   = 24,
    ACTION_TALK_ASCENDANT_COUNCIL_INTRO_2   = 25,
    ACTION_TALK_ASCENDANT_COUNCIL_INTRO_3   = 26,
    ACTION_TALK_CHOGALL_INTRO               = 27
};

enum BoTSharedSpells
{
    SPELL_BERSERK                       = 26662
};

enum BoTHalfusDragonFlags : uint8
{
    DRAGON_FLAG_NETHER_SCION    = 0x01,
    DRAGON_FLAG_SLATE_DRAGON    = 0x02,
    DRAGON_FLAG_STORM_RIDER     = 0x04,
    DRAGON_FLAG_TIME_WARDEN     = 0x08,
    DRAGON_FLAG_EMERALD_WHELPS  = 0x10,
    DRAGON_FLAG_ALL_ACTIVE      = 0x1F
};

// Valiona's Twilight Realm. Cata uses phase id 290; here it is phase mask 32 (as Halion's Twilight Realm). The phase
// auras 86202 / 93064 / 86210 carry it as their misc value (patched in 01_spell_dbc.sql), the Unstable Twilight spawns
// carry it in creature.phaseMask, and both dragons live in 1 | 32 so the realm sees them too.
uint32 const PHASEMASK_TWILIGHT_REALM = 32;
uint32 const PHASEMASK_BOTH_REALMS = 1 | PHASEMASK_TWILIGHT_REALM;
uint32 const TwilightRealmSeconds = 30; // the instance sends a player back after this long (no Collapsing Portals)
uint32 const TwilightRealmSecondsBots = 10; // the same for a raid of bots alone: they do not look for a way out

// Defined in instance_bastion_of_twilight.cpp.
bool IsInTwilightRealm(Unit const* unit);
void LeaveTwilightRealm(Unit* unit);     // the unit and its pets / guardians
void LeaveTwilightRealm(Map* map);       // every player on the map
bool IsRaidOfBots(Map* map);             // true if no player on the map sits at a keyboard, alive or dead

// Where the Cho'gall portals (205950 / 205951) put heroic raids once Cho'gall is dead: Sinestra's ledge.
Position const SinestraLedgePos = { -984.27f, -776.49f, 438.68f, 1.0f };

template <class AI, class T>
inline AI* GetBastionOfTwilightAI(T* obj)
{
    return GetInstanceAI<AI>(obj, BoTScriptName);
}

#define RegisterBastionOfTwilightCreatureAI(ai_name) \
    RegisterCreatureAIWithFactory(ai_name, GetBastionOfTwilightAI)
}

#endif
