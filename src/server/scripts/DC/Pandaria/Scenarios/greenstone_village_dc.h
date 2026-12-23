/*
 * Greenstone Village (map 1024): ids and places the files of the scenario share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/GreenstoneVillage at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 */

#ifndef DEF_GREENSTONE_VILLAGE_DC_H
#define DEF_GREENSTONE_VILLAGE_DC_H

#include "CreatureAIImpl.h"

namespace GreenstoneVillage
{
#define GSVScriptName "instance_greenstone_village"
constexpr char const* DataHeader = "GSV";

uint32 const MapGreenstoneVillage = 1024;

enum GSVStages
{
    STAGE_VILLAGERS             = 0,
    STAGE_DOJO                  = 1,
    STAGE_BARRELS               = 2,
    STAGE_MASONS                = 3,
    STAGE_HUI                   = 4
};

enum GSVDataTypes
{
    // Encounters
    DATA_JADE_MONSTER           = 0,            // the Jade Destroyer or the Beast of Jade
    DATA_HUI                    = 1,
    ENCOUNTER_COUNT             = 2,

    // Creatures
    DATA_ZUE                    = 20,
    DATA_TZU                    = 21
};

enum GSVCreatures
{
    // Those to rescue
    NPC_WOODCARVER_LIUPO        = 61342,
    NPC_LA_THE_GENTLE           = 61343,
    NPC_SCRIBE_RINJI            = 61346,
    NPC_GRACEFUL_SWAN           = 61350,
    NPC_PORTLY_SHUNG            = 61461,
    NPC_MEILA                   = 61462,
    NPC_MAYOR_LIN               = 65271,
    NPC_BARREL_CHEST_HUO        = 62988,
    NPC_STONECUTTER_LON         = 62989,
    NPC_KIRI_JADE_EYES          = 62990,

    NPC_COWARDLY_ZUE            = 62706,
    NPC_BREWMASTER_TZU          = 61203,
    NPC_BURGLED_BARREL          = 62682,

    // The spirits
    NPC_WILY_WOODLING           = 61155,
    NPC_SASSY_SEEDLING          = 61157,
    NPC_GREENSTONE_TERROR       = 61159,
    NPC_CURSED_JADE             = 61174,
    NPC_BELLIGERENT_BLOSSOM     = 61183,
    NPC_CURSED_BREW             = 62637,
    NPC_JADE_DESTROYER          = 62619,
    NPC_BEAST_OF_JADE           = 66772,
    NPC_VENGEFUL_HUI            = 61156,        // the quest (31613) wants him
    NPC_JADE_BLAZE              = 62623,
    NPC_WOOD_TARGET             = 61223         // what the spirits hit while nobody fights them
};

template <class AI, class T>
inline AI* GetGSVAI(T* obj)
{
    return GetInstanceAI<AI>(obj, GSVScriptName);
}

#define RegisterGSVCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetGSVAI)
}

#endif
