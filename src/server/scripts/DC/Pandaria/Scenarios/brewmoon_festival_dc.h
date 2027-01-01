/*
 * Brewmoon Festival (map 1051): ids and places the files of the scenario share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/Scenarios/BrewmoonFestival at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 */

#ifndef DEF_BREWMOON_FESTIVAL_DC_H
#define DEF_BREWMOON_FESTIVAL_DC_H

#include "CreatureAIImpl.h"
#include "Position.h"

namespace BrewmoonFestival
{
#define BMFScriptName "instance_brewmoon_festival"
constexpr char const* DataHeader = "BMF";

uint32 const MapBrewmoonFestival = 1051;

enum BMFStages
{
    STAGE_INGREDIENTS           = 0,
    STAGE_SCOUTS                = 1,
    STAGE_WAVES                 = 2,
    STAGE_QOBI                  = 3
};

enum BMFDataTypes
{
    // Encounters
    DATA_MOOF                   = 0,            // the grain
    DATA_LI_TE                  = 1,            // the pure water
    DATA_KARSAR                 = 2,            // the snapper weed
    DATA_QOBI                   = 3,
    ENCOUNTER_COUNT             = 4,

    // Creatures
    DATA_BOOF                   = 20,
    DATA_HSIEH                  = 21,
    DATA_NIAN                   = 22,
    DATA_KIEU                   = 23,
    DATA_TART                   = 24,
    DATA_BUZAKI                 = 25,
    DATA_DEN_MOTHER             = 26,
    DATA_LAKE_LORD              = 27,
    DATA_WARBRINGER             = 28,

    // Messages to the instance
    DATA_READY                  = 40            // set: a player says so. get: 1 while a countdown runs
};

enum BMFActions
{
    ACTION_COME_DOWN            = 1,            // Li Te: his spirits are dead
    ACTION_BURN                 = 2             // an oil slick beside a fire
};

enum BMFCreatures
{
    NPC_BINAN_VILLAGER          = 62783,        // sleeps
    NPC_BINAN_VILLAGER_2        = 62784,
    NPC_BINAN_VILLAGER_3        = 63985,
    NPC_KIEU                    = 62787,
    NPC_TART                    = 62793,
    NPC_BUZAKI                  = 63811,
    NPC_CHENG                   = 63812,
    NPC_BINAN_WARRIOR           = 63817,
    NPC_HSIEH                   = 63818,
    NPC_FIREWORKS_LAUNCHER      = 63819,
    NPC_ROOF_FIRE               = 64893,
    NPC_BOOF                    = 64901,
    NPC_NIAN                    = 65295,

    NPC_HUNGRY_VIRMEN           = 62807,
    NPC_DEN_MOTHER_MOOF         = 63518,
    NPC_DIRTY_VIRMEN            = 63743,
    NPC_WATER_SPIRIT            = 63519,
    NPC_LI_TE                   = 63520,
    NPC_WATERSPOUT              = 872400,       // our copy of 63823
    NPC_KARSAR                  = 63529,

    NPC_BATAARI_FLAMECALLER     = 63526,
    NPC_BATAARI_YAUNGOL         = 63527,
    NPC_BATAARI_OUTRUNNER       = 64165,
    NPC_BATAARI_WAR_YETI        = 64185,
    NPC_YAUNGOL_BOAT            = 64209,
    NPC_WARBRINGER_QOBI         = 63528,        // the quest (306040) wants him
    NPC_FIRE_LINE               = 64265,
    NPC_OIL_SLICK               = 64271
};

// The middle of the lake, on its surface
Position const LakeCenter = { 1945.8f, 322.5f, 475.9f, 2.94f };

template <class AI, class T>
inline AI* GetBMFAI(T* obj)
{
    return GetInstanceAI<AI>(obj, BMFScriptName);
}

#define RegisterBMFCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetBMFAI)
}

#endif
