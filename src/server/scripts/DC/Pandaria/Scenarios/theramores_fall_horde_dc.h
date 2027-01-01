/*
 * Theramore's Fall, the Horde's side (map 999): ids the files of the scenario share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/Scenarios/FallOfTheramoreHorde at
 * 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 */

#ifndef DEF_THERAMORES_FALL_HORDE_DC_H
#define DEF_THERAMORES_FALL_HORDE_DC_H

#include "CreatureAIImpl.h"
#include "theramores_fall_dc.h"

namespace TheramoresFall
{
#define TFHScriptName "instance_theramores_fall_horde"

uint32 const MapTheramoreCity = 999;

enum TFHDataTypes
{
    DATA_DROK                   = 20,
    DATA_SPARKFUSE              = 21,
    DATA_THALEN                 = 22,
    DATA_BALDRUC                = 23
};

enum TFHCreatures
{
    NPC_THERAMORE_FOOTMAN       = 58612,
    NPC_POWDER_BARREL           = 58665,
    NPC_BLASTMASTER_SPARKFUSE   = 58765,
    NPC_THERAMORE_GRYPHON       = 58782,
    NPC_UNMANNED_TANK           = 58788,
    NPC_THALEN_SONGWEAVER       = 58816,        // the quest (306020) wants him
    NPC_HEDRIC_EVENCANE         = 58840,
    NPC_CAPTAIN_DROK            = 58870,
    NPC_THERAMORE_OFFICER       = 58913,
    NPC_FLEET_MARINE            = 58929,
    NPC_FLEET_SAILOR            = 58934,
    NPC_FLEET_SQUALLSHAPER      = 58939,
    NPC_SQUALLSHAPER_LANARA     = 58948,
    NPC_CAPTAIN_TELLERN         = 59088,
    NPC_CAPTAIN_DASHING         = 59089,
    NPC_THERAMORE_MARKSMAN      = 59317,
    NPC_THERAMORE_FAITHFUL      = 59595,
    NPC_THERAMORE_ARCANIST      = 59596,
    NPC_KNIGHT_OF_THERAMORE     = 59654,
    NPC_CAPTAIN_DROK_OUTSIDE    = 872200        // gives the quest
};

enum TFHObjects
{
    GO_THALENS_PORTAL           = 215852
};

enum TFHSpells
{
    SPELL_ARCANE_SHACKLES       = 84368,
    SPELL_SLOW                  = 79880,
    SPELL_ARCANE_BLAST          = 114683,
    SPELL_ARCANE_EXPLOSION      = 948200        // a copy, this server has the id with a stock amount
};

template <class AI, class T>
inline AI* GetTFHAI(T* obj)
{
    return GetInstanceAI<AI>(obj, TFHScriptName);
}

#define RegisterTFHCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetTFHAI)
}

#endif
