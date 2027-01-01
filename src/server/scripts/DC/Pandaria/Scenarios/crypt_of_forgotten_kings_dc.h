/*
 * Crypt of Forgotten Kings (map 1030): ids the files of the scenario share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/Scenarios/CryptOfForgottenKings at
 * 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 */

#ifndef DEF_CRYPT_OF_FORGOTTEN_KINGS_DC_H
#define DEF_CRYPT_OF_FORGOTTEN_KINGS_DC_H

#include "CreatureAIImpl.h"

namespace CryptOfForgottenKings
{
#define CFKScriptName "instance_crypt_of_forgotten_kings"
constexpr char const* DataHeader = "CFK";

uint32 const MapCrypt = 1030;

enum CFKStages
{
    STAGE_IRONFIST              = 0,
    STAGE_POOL                  = 1,
    STAGE_HALL                  = 2,
    STAGE_ABOMINATION           = 3
};

enum CFKDataTypes
{
    // Encounters
    DATA_JIN_IRONFIST           = 0,
    DATA_ABOMINATION            = 1,
    ENCOUNTER_COUNT             = 2,

    // Creatures and objects
    DATA_HALL_GUARDIAN          = 20,           // 61783
    DATA_VAULT_GUARDIAN         = 21,           // 61418
    DATA_HALL_DOOR              = 22,           // 212640
    DATA_VAULT_DOOR             = 23,           // 212638
    DATA_SHA_CORRUPTION         = 24            // 214643 in the pool
};

enum CFKCreatures
{
    NPC_CRYPT_GUARDIAN_VAULT    = 61418,
    NPC_QUILEN_STATUE           = 61565,
    NPC_SEETHING_SHA            = 61610,
    NPC_ABOMINATION_OF_ANGER    = 61707,        // the quest (306000) wants him
    NPC_SPAWN_OF_SHA            = 61709,
    NPC_CRYPT_GUARDIAN_AMBUSH   = 61766,
    NPC_CRYPT_GUARDIAN_HALL     = 61783,
    NPC_NOVICE_SNOW             = 61791,
    NPC_JIN_IRONFIST            = 61814,
    NPC_SHADOWS_OF_ANGER        = 62009,
    NPC_CLOUD_OF_ANGER          = 62055,
    NPC_QUILEN_WATCHER          = 62254,
    NPC_BALL_LIGHTNING          = 63873,
    NPC_SHADO_PAN_INITIATE      = 65225,
    NPC_SPAWN_OF_ANGER          = 65556,
    NPC_ESSENCE_OF_HATE         = 65581,
    NPC_WOUNDED_SHADO_PAN       = 66378
};

enum CFKObjects
{
    GO_VAULT_DOOR               = 212638,
    GO_HALL_DOOR                = 212640,
    GO_SHA_CORRUPTION           = 214643
};

template <class AI, class T>
inline AI* GetCFKAI(T* obj)
{
    return GetInstanceAI<AI>(obj, CFKScriptName);
}

#define RegisterCFKCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetCFKAI)
}

#endif
