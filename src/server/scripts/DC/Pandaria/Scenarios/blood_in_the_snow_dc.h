/*
 * Blood in the Snow (map 1130): ids and places the files of the scenario share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/Scenarios/BloodInTheSnow at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 */

#ifndef DEF_BLOOD_IN_THE_SNOW_DC_H
#define DEF_BLOOD_IN_THE_SNOW_DC_H

#include "CreatureAIImpl.h"

namespace BloodInTheSnow
{
#define BISScriptName "instance_blood_in_the_snow"
constexpr char const* DataHeader = "BIS";

uint32 const MapBloodInTheSnow = 1130;
uint32 const ZoneShimmerRidge = 6678;

enum BISStages
{
    STAGE_CLIMB                 = 0,
    STAGE_STONEBEARD            = 1,
    STAGE_BOLDBREW              = 2,
    STAGE_FORGEFELLOW           = 3,
    STAGE_CAVE                  = 4,
    STAGE_VILLAGE               = 5
};

enum BISDataTypes
{
    // Encounters
    DATA_BARAFU                 = 0,
    DATA_FARASTU                = 1,
    DATA_HEKIMA                 = 2,
    ENCOUNTER_COUNT             = 3
};

enum BISCreatures
{
    NPC_GRIMBOLT                = 70801,
    NPC_STONEBEARD              = 70602,
    NPC_BOLDBREW                = 70744,
    NPC_FORGEFELLOW             = 70745,
    NPC_FORGEGUARD              = 70275,
    NPC_DOOMBROW                = 70708,
    NPC_FLAMEHEARTH             = 70709,
    NPC_VARIAN                  = 70799,
    NPC_MOIRA                   = 872801,       // a copy of 70279, which stands in the Siege of Orgrimmar
    NPC_ENVOY                   = 872805,       // ours: quest giver and the way in and out

    NPC_SNOWSTALKER             = 70463,
    NPC_WITCH_DOCTOR            = 70464,
    NPC_BONECHILLER             = 70465,
    NPC_BERSERKER               = 70471,
    NPC_HEADHUNTER              = 70473,
    NPC_PROWLER                 = 70595,
    NPC_MAULER                  = 70684,
    NPC_FLESH_EATER             = 70746,
    NPC_RAGE_BANNER             = 70789,

    NPC_BARAFU                  = 70468,
    NPC_WATER_ELEMENTAL         = 70979,
    NPC_FARASTU                 = 70474,
    NPC_SOLID_ICE               = 70987,
    NPC_HEKIMA                  = 70544         // the quest (306080) wants him
};

template <class AI, class T>
inline AI* GetBISAI(T* obj)
{
    return GetInstanceAI<AI>(obj, BISScriptName);
}

#define RegisterBISCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetBISAI)
}

#endif
