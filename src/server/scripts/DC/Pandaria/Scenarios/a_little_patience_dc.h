/*
 * A Little Patience (map 1104): ids the files of the scenario share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/Scenarios/LittlePatience at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 */

#ifndef DEF_A_LITTLE_PATIENCE_DC_H
#define DEF_A_LITTLE_PATIENCE_DC_H

#include "CreatureAIImpl.h"

namespace ALittlePatience
{
#define ALPScriptName "instance_a_little_patience"
constexpr char const* DataHeader = "ALP";

uint32 const MapALittlePatience = 1104;

enum ALPStages
{
    STAGE_CAMP                  = 0,
    STAGE_GNOMES                = 1,
    STAGE_NIGHT_ELVES           = 2,
    STAGE_JINYU                 = 3,
    STAGE_ASSAULT               = 4,
    STAGE_SCARGASH              = 5
};

enum ALPDataTypes
{
    // Encounters
    DATA_SCARGASH               = 0,
    ENCOUNTER_COUNT             = 1,

    // Creatures
    DATA_VARIAN                 = 20,
    DATA_TYRANDE                = 21,
    DATA_CHI_JI                 = 22,

    // Messages to the instance
    DATA_READY                  = 40,           // set: a player says so. get: 1 while Varian waits for it
    DATA_UNDER_ATTACK           = 41,           // get: 1 while a construction site is under attack
    DATA_GRUNTS                 = 42            // set: Scargash calls for help
};

enum ALPActions
{
    ACTION_BEGIN                = 1             // Scargash: from now on he can be attacked
};

enum ALPCreatures
{
    NPC_ELDER_ADLER             = 67569,
    NPC_ASSASSIN                = 67647,
    NPC_COMMANDO                = 67688,
    NPC_PARATROOPER             = 67708,
    NPC_CHI_JI                  = 67761,
    NPC_ASSAILANT               = 67818,
    NPC_ROSEY_AXLEROD           = 67883,
    NPC_CROCOLISK               = 67922,
    NPC_BOGROT                  = 67974,
    NPC_WAKENED_MOGU            = 68102,
    NPC_SPIRIT_BOMB             = 68296,
    NPC_STALKER                 = 68348,
    NPC_STOMPER                 = 68351,
    NPC_SCAVENGER               = 68409,
    NPC_SCARGASH                = 68474,        // the quest (32248) wants him
    NPC_SENTRY                  = 68477,
    NPC_FERRA_PEARL             = 68599,
    NPC_ELITE                   = 68739,
    NPC_MARAUDER                = 68775,
    NPC_ANCIENT_DEFENDER        = 68787,
    NPC_GLAIVE_THROWER          = 68788,
    NPC_SWAMP_GAS               = 68816,
    NPC_TYRANDE                 = 68842,
    NPC_VARIAN                  = 69026,
    NPC_SHIELDWALL_MESSENGER    = 872700        // the quest giver at the Shrine of Seven Stars
};

enum ALPGameObjects
{
    GO_BRITTLE_ROOT             = 216227,
    GO_WOODEN_SPIKES            = 216232,
    GO_BOILING_BUBBLES          = 216233,
    GO_CACKLEBERRY_TRAP         = 216313,
    GO_KRASARI_IRON             = 216610,
    GO_GLAIVE_THROWER_BASE      = 216722
};

template <class AI, class T>
inline AI* GetALPAI(T* obj)
{
    return GetInstanceAI<AI>(obj, ALPScriptName);
}

#define RegisterALPCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetALPAI)
}

#endif
