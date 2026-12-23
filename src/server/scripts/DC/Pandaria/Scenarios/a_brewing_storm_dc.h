/*
 * A Brewing Storm (map 1005): ids and places the files of the scenario share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/BrewingStorm at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 */

#ifndef DEF_A_BREWING_STORM_DC_H
#define DEF_A_BREWING_STORM_DC_H

#include "CreatureAIImpl.h"
#include "Position.h"

namespace ABrewingStorm
{
#define BSTScriptName "instance_a_brewing_storm"
constexpr char const* DataHeader = "BST";

uint32 const MapABrewingStorm = 1005;
uint32 const ZoneABrewingStorm = 17090;         // MoP's 6101 is a place of another map here

enum BSTStages
{
    STAGE_BREW                  = 0,
    STAGE_ROAD                  = 1,
    STAGE_REFUGE                = 2
};

enum BSTDataTypes
{
    // Encounter
    DATA_BOROKHULA              = 0,
    ENCOUNTER_COUNT             = 1,

    // GetData: the stage whose countdown is running + 1, 0 if none is. SetData: a player is ready before its end
    DATA_READY                  = 10,
    // SetData: Blanche has reached this point of her way
    DATA_BLANCHE_ARRIVED        = 11,
    // SetData: somebody has put out the fire of a keg
    DATA_KEG_PUT_OUT            = 12,
    // SetData: Borokhula says how the fight goes
    DATA_BOROKHULA_LANDED       = 13,
    DATA_BOROKHULA_LOW          = 14,

    // Creatures
    DATA_BLANCHE                = 20
};

enum BSTCreatures
{
    NPC_BLANCHE                 = 58740,
    NPC_BREWKEG                 = 58916,
    NPC_LIGHTNING_ROD           = 58869,
    NPC_SKY_BUNNY               = 38821,        // high above every rod
    NPC_RAIDER                  = 58737,
    NPC_SKIRMISHER              = 58738,
    NPC_DECIMATOR               = 71353,
    NPC_BOROKHULA               = 58739,
    NPC_WIND_SLASH              = 66962,
    NPC_GUARDIAN                = 870775,       // 59779 of level 230

    NPC_QUEST_CREDIT            = 59575         // Blanche's Boomer Brew (30567)
};

enum BSTSpells
{
    SPELL_ON_FIRE               = 111995,       // a keg burns
    SPELL_EXTINGUISHING         = 111961,       // a player clicks on it
    SPELL_BOOMER_BREW_STRIKE    = 115058        // stuns a saurok
};

enum BSTActions
{
    ACTION_JUMPED_IN            = 1             // the instance has thrown the creature into the fight
};

enum BSTPoints
{
    POINT_LANDED                = 100           // above the numbers of Blanche's way
};

template <class AI, class T>
inline AI* GetBSTAI(T* obj)
{
    return GetInstanceAI<AI>(obj, BSTScriptName);
}

#define RegisterBSTCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetBSTAI)
}

#endif
