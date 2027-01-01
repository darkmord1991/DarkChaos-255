/*
 * Dark Heart of Pandaria (map 1144): ids the files of the scenario share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/Scenarios/DarkHeartOfPandaria at
 * 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 */

#ifndef DEF_DARK_HEART_OF_PANDARIA_DC_H
#define DEF_DARK_HEART_OF_PANDARIA_DC_H

#include "CreatureAIImpl.h"

namespace DarkHeartOfPandaria
{
#define DHPScriptName "instance_dark_heart_of_pandaria"
constexpr char const* DataHeader = "DHP";

uint32 const MapDarkHeart = 1144;

enum DHPStages
{
    STAGE_URTHARGES             = 0,
    STAGE_ARTIFACTS             = 1,
    STAGE_MINE                  = 2,
    STAGE_ECHO                  = 3
};

enum DHPDataTypes
{
    // Encounters
    DATA_URTHARGES              = 0,
    DATA_ECHO                   = 1,
    ENCOUNTER_COUNT             = 2,

    // Creatures and objects
    DATA_CRAFTY                 = 20,           // 71358
    DATA_NORUSHEN               = 21,           // 71246
    DATA_BOULDERS               = 22,           // 219351, in front of the mine
    DATA_STRANGE_WALL           = 23,           // 220194, in front of the heart

    // GetData
    DATA_SHIELD                 = 30            // what is left of Urtharges' Shield, 0 to 20
};

enum DHPActions
{
    ACTION_SHIELD_CHANGED       = 1             // for Urtharges
};

enum DHPCreatures
{
    NPC_BLOOD_OF_YSHAARJ        = 70690,
    NPC_MOUTH_OF_TERROR         = 70691,
    NPC_VASE_ARTIFACT           = 70788,
    NPC_BOOK_ARTIFACT           = 70791,
    NPC_SCROLL_ARTIFACT         = 70792,
    NPC_CRATE_OF_ARTIFACTS      = 70797,
    NPC_EARTHBORN_HATRED        = 70822,
    NPC_FIERY_ANGER             = 70824,
    NPC_GRIZZLE_GEARSLIP        = 70956,
    NPC_URTHARGES               = 70959,
    NPC_QUIVERING_BLOOD         = 71112,
    NPC_ECHO_OF_YSHAARJ         = 71123,        // the quest (32807) wants him
    NPC_MALKOROK                = 71177,
    NPC_NORUSHEN                = 71246,
    NPC_CRAFTY                  = 71358,
    NPC_MALEVOLENT_FORCE        = 873000
};

enum DHPObjects
{
    GO_BOULDERS                 = 219351,
    GO_STRANGE_WALL             = 220194,
    GO_BIG_ONE                  = 220201,       // the bomb and what lies around it
    GO_SMALL_BARREL             = 220202,
    GO_EXPLOSIVE_CRATE          = 220203,
    GO_VASE_ARTIFACT            = 873010,
    GO_BOOK_ARTIFACT            = 873011,
    GO_SCROLL_ARTIFACT          = 873012
};

template <class AI, class T>
inline AI* GetDHPAI(T* obj)
{
    return GetInstanceAI<AI>(obj, DHPScriptName);
}

#define RegisterDHPCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetDHPAI)
}

#endif
