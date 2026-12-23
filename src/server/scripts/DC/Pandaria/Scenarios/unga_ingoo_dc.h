/*
 * Unga Ingoo (map 1048): ids and places the files of the scenario share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/Scenarios/UngaIngoo at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 */

#ifndef DEF_UNGA_INGOO_DC_H
#define DEF_UNGA_INGOO_DC_H

#include "CreatureAIImpl.h"

namespace UngaIngoo
{
#define UNIScriptName "instance_unga_ingoo"
constexpr char const* DataHeader = "UNI";

uint32 const MapUngaIngoo = 1048;

enum UNIStages
{
    STAGE_ROAD                  = 0,
    STAGE_BREW                  = 1,
    STAGE_CAPTAIN               = 2
};

enum UNIDataTypes
{
    // Encounters
    DATA_CAPTAIN_OOK            = 0,
    ENCOUNTER_COUNT             = 1,

    // Creatures
    DATA_BO                     = 20,           // 62467 on the road
    DATA_BO_AT_CAULDRON         = 21,           // 62491
    DATA_BIRD_HAVER             = 22,
    DATA_OKU_OKU                = 23,
    DATA_GAGOON                 = 24,

    // Messages to the instance
    DATA_READY                  = 40,           // set: a player says so. get: the stage it is about + 1, 0 for none
    DATA_BO_ARRIVED             = 41,           // the point of his way
    DATA_BREW_STOLEN            = 42            // how much
};

enum UNICreatures
{
    NPC_BO                      = 62467,
    NPC_BO_AT_CAULDRON          = 62491,
    NPC_UNGA_SPEARSCAMP         = 62474,
    NPC_UNGA_BIRD_HAVER         = 62475,
    NPC_JUNGLE_LORY             = 62476,
    NPC_GAGOON                  = 62485,        // the axes
    NPC_OKU_OKU                 = 62486,
    NPC_OOKIE                   = 62468,
    NPC_CHIHOZEN_BINONO         = 62498,
    NPC_CAPTAIN_OOK             = 62465,        // the quest (31058) wants him
    NPC_HOZEN_PIRATE_SHIP       = 62506,
    NPC_UNGA_SCALLYWAG          = 62590,
    NPC_UNGA_HOZEKATEER         = 63256,
    NPC_JUNGLE_BREWSTEALER      = 67027
};

enum UNIObjects
{
    GO_UNGA_KEG                 = 212248,
    GO_UNGA_KEG_2               = 212252,
    GO_UNGA_MUG                 = 212253,
    GO_UNGA_MUG_2               = 212254,
    GO_UNGA_MUG_3               = 212255,
    GO_UNGA_MUG_4               = 212256,
    GO_BIGGA_UNGA_KEG           = 212273,
    GO_BIGGA_UNGA_KEG_2         = 215165
};

template <class AI, class T>
inline AI* GetUNIAI(T* obj)
{
    return GetInstanceAI<AI>(obj, UNIScriptName);
}

#define RegisterUNICreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetUNIAI)
}

#endif
