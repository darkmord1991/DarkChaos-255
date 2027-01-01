/*
 * Battle on the High Seas (map 1099): ids the files of the scenario share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8, which has no script for this scenario: its creatures, texts and spells
 * come from LoA's world database at 02665d9f, the course of the battle is our own after MoP's stages.
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 */

#ifndef DEF_BATTLE_ON_THE_HIGH_SEAS_DC_H
#define DEF_BATTLE_ON_THE_HIGH_SEAS_DC_H

#include "CreatureAIImpl.h"
#include "Position.h"
#include "SharedDefines.h"

namespace BattleOnTheHighSeas
{
#define BHSScriptName "instance_battle_on_the_high_seas"
constexpr char const* DataHeader = "BHS";

uint32 const MapHighSeas = 1099;

enum BHSStages
{
    STAGE_BOARDERS              = 0,            // on the group's own flagship
    STAGE_SECOND_SHIP           = 1,
    STAGE_STEAL                 = 2,            // on the enemy's ship
    STAGE_PLANT                 = 3,
    STAGE_ADMIRAL               = 4             // on the enemy's flagship
};

enum BHSChapters
{
    CHAPTER_HORDE               = 1,
    CHAPTER_ALLIANCE            = 2
};

enum BHSDataTypes
{
    // Encounters
    DATA_FIRST_MATE             = 0,
    DATA_FUSE                   = 1,            // the three demolitionists
    DATA_FLASKS                 = 2,
    DATA_SHOTGUN                = 3,
    DATA_ADMIRAL                = 4,
    ENCOUNTER_COUNT             = 5,

    // Messages to the instance
    DATA_READY                  = 40            // set: a player says so. get: 1 while a cannon or a rope waits
};

enum BHSCreatures
{
    NPC_CANNON_EXPLODER         = 67341,
    NPC_HORDE_CANNONEER         = 67360,
    NPC_HORDE_SWASHBUCKLER      = 67361,
    NPC_LIEUTENANT_DRAKON       = 67391,
    NPC_FIRE                    = 67392,
    NPC_PLANTED_EXPLOSIVES      = 67394,
    NPC_BOMB                    = 67403,
    NPC_HORDE_OFFICER           = 67405,
    NPC_ADMIRAL_HAGMAN          = 67426,        // the Alliance fights him
    NPC_ALLIANCE_CANNONEER      = 69194,
    NPC_ALLIANCE_SWASHBUCKLER   = 69196,
    NPC_ALLIANCE_OFFICER        = 69197,
    NPC_ALLIANCE_SQUALLSHAPER   = 69202,
    NPC_ADMIRAL_HODGSON_CREW    = 69211,        // he sails with the Alliance
    NPC_ALLIANCE_CAPTAIN        = 69231,
    NPC_BOMBS_AWAY              = 70754,        // a place where a cannonball comes down
    NPC_LIEUTENANT_SPARKLIGHTER = 70762,
    NPC_HORDE_DECKHAND          = 70775,
    NPC_LIEUTENANT_BLASTHAMMER  = 70893,
    NPC_LIEUTENANT_FIZZEL       = 70963,
    NPC_STOLEN_EXPLOSIVES       = 71106,
    NPC_EXPLOSIVE_BARREL        = 71311,
    NPC_ALLIANCE_DECKHAND       = 71312,
    NPC_LIEUTENANT_PARKER       = 71326,
    NPC_ADMIRAL_HODGSON         = 71327,        // the Horde fights him
    NPC_LIEUTENANT_FUSEBLAST    = 71328,
    NPC_LIEUTENANT_BOLTBLASTER  = 71329,
    NPC_LIEUTENANT_FIZZBOIL     = 71330,
    NPC_HORDE_SQUALLSHAPER      = 71367,
    NPC_ADMIRAL_HAGMAN_CREW     = 71436,        // he sails with the Horde
    NPC_HORDE_CAPTAIN           = 71445,
    NPC_KILL_CREDIT             = 71452,        // both quests want it
    NPC_ADMIRAL_HAGMAN_OUTSIDE  = 872600,       // on map 870: the quest givers
    NPC_ADMIRAL_HODGSON_OUTSIDE = 872601
};

enum BHSSharedSpells
{
    SPELL_CANNON_EXPLOSION      = 132807,       // the look alone
    SPELL_LANDING_MARK          = 132935        // the ring under what is about to explode
};

enum BHSFactions
{
    FACTION_CREW                = 250,          // friendly to every player, fights the monsters
    FACTION_BOARDERS            = 16
};

enum BHSActions
{
    ACTION_BOARD                = 1,            // jump from the rope to the home position and fight
    ACTION_CHARGE               = 2             // no waiting: at the group
};

enum Rank : uint32
{
    RANK_NONE,
    RANK_SWASHBUCKLER,
    RANK_CANNONEER,
    RANK_OFFICER,
    RANK_SQUALLSHAPER,
    RANK_DECKHAND,
    RANK_COUNT,

    RANK_FIRST_MATE                             // in the waves of the boarding party
};

// By TeamId
uint32 const Sailors[2][RANK_COUNT] =
{
    { 0, NPC_ALLIANCE_SWASHBUCKLER, NPC_ALLIANCE_CANNONEER, NPC_ALLIANCE_OFFICER, NPC_ALLIANCE_SQUALLSHAPER,
        NPC_ALLIANCE_DECKHAND },
    { 0, NPC_HORDE_SWASHBUCKLER, NPC_HORDE_CANNONEER, NPC_HORDE_OFFICER, NPC_HORDE_SQUALLSHAPER, NPC_HORDE_DECKHAND }
};

inline Rank GetRank(uint32 entry)
{
    for (auto const& crew : Sailors)
        for (uint32 rank = RANK_SWASHBUCKLER; rank < RANK_COUNT; ++rank)
            if (crew[rank] == entry)
                return Rank(rank);

    return RANK_NONE;
}

template <class AI, class T>
inline AI* GetBHSAI(T* obj)
{
    return GetInstanceAI<AI>(obj, BHSScriptName);
}

#define RegisterBHSCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetBHSAI)
}

#endif
