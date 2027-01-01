/*
 * Dagger in the Dark (map 1095): ids the files of the scenario share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/Scenarios/DaggerInTheDark at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 */

#ifndef DEF_DAGGER_IN_THE_DARK_DC_H
#define DEF_DAGGER_IN_THE_DARK_DC_H

#include "CreatureAIImpl.h"

namespace DaggerInTheDark
{
#define DIDScriptName "instance_dagger_in_the_dark"
constexpr char const* DataHeader = "DID";

uint32 const MapDaggerInTheDark = 1095;

enum DIDStages
{
    STAGE_RIDE                  = 0,
    STAGE_GUARDS                = 1,
    STAGE_RIVER                 = 2,
    STAGE_NEST                  = 3,
    STAGE_TABLETS               = 4,
    STAGE_RAKGOR                = 5
};

enum DIDDataTypes
{
    // Encounters
    DATA_LIZARD_LORD            = 0,
    DATA_BROODMASTER            = 1,
    DATA_RAKGOR                 = 2,
    ENCOUNTER_COUNT             = 3,

    // Creatures
    DATA_VOLJIN                 = 20,
    DATA_GRIZZLE                = 21,
    DATA_BOAT                   = 22,

    // Messages to the instance
    DATA_READY                  = 40,           // set: a player says so. get: 1 while Vol'jin waits for it
    DATA_DOME                   = 41,           // the Broodmaster: 1 before her nova, 0 after it
    DATA_ROOF_FALLS             = 42
};

enum DIDActions
{
    ACTION_BEGIN                = 1,            // the bosses: from now on they can be attacked
    ACTION_STASIS               = 2,            // a sorcerer: hold the boat
    ACTION_DOME                 = 3,            // Vol'jin
    ACTION_DOME_END             = 4
};

enum DIDCreatures
{
    NPC_SHAMAN                  = 67255,
    NPC_ORACLE                  = 67256,
    NPC_SKULKER                 = 67257,
    NPC_SKINFLAYER              = 67258,
    NPC_FLESH_HUNTER            = 67259,
    NPC_LIZARD_LORD             = 67263,
    NPC_BROODMASTER             = 67264,
    NPC_RAKGOR                  = 67266,        // the quest (32251) wants him
    NPC_VOLJIN                  = 67414,
    NPC_HEALING_WARD            = 67415,
    NPC_SWARMLING               = 67590,
    NPC_BODYGUARD               = 67681,
    NPC_MOGU_RUNE               = 67686,
    NPC_BOAT                    = 67706,
    NPC_SORCERER                = 67748,
    NPC_STALACTITE              = 67755,
    NPC_MATURE_EGG              = 67779,
    NPC_GRIZZLE                 = 67782,
    NPC_BOAT_WITHOUT_GUN        = 67783,
    NPC_SLAYER                  = 67832,
    NPC_TABLET                  = 67862,
    NPC_TABLET_2                = 67863,
    NPC_DARKSPEAR_MESSENGER     = 872500        // the quest giver at the Shrine of Two Moons
};

template <class AI, class T>
inline AI* GetDIDAI(T* obj)
{
    return GetInstanceAI<AI>(obj, DIDScriptName);
}

#define RegisterDIDCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetDIDAI)
}

#endif
