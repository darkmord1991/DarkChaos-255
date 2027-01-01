/*
 * The Secrets of Ragefire (map 1131): ids and places the files of the scenario share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/Scenarios/SecretsOfRagefire at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 */

#ifndef DEF_SECRETS_OF_RAGEFIRE_DC_H
#define DEF_SECRETS_OF_RAGEFIRE_DC_H

#include "CreatureAIImpl.h"

namespace SecretsOfRagefire
{
#define SORScriptName "instance_secrets_of_ragefire"
constexpr char const* DataHeader = "SOR";

uint32 const MapSecretsOfRagefire = 1131;

enum SORStages
{
    STAGE_FOLLOW                = 0,
    STAGE_KORKRON               = 1,
    STAGE_SEARCH                = 2,
    STAGE_GATE                  = 3,
    STAGE_HOLDOUT               = 4,
    STAGE_ELAGLO                = 5
};

enum SORDataTypes
{
    // Encounters
    DATA_XORENTH                = 0,
    DATA_ELAGLO                 = 1,
    ENCOUNTER_COUNT             = 2
};

enum SORCreatures
{
    NPC_GRIT                    = 70605,        // also the quest giver and the way in and out
    NPC_NEWT                    = 70606,
    NPC_PATCH                   = 70607,
    NPC_VOLT                    = 70608,
    NPC_TICKER                  = 70609,

    NPC_DETONATOR               = 70662,
    NPC_BOMB                    = 70672,
    NPC_RAGEFIRE_PEON           = 71097,
    NPC_MANTID_BOMB             = 71174,
    NPC_POOL_PONY               = 71175,
    NPC_CANNON_BALLS            = 71176,
    NPC_BATTERY                 = 71195,
    NPC_BROKEN_EGG              = 71197,

    NPC_DIRE_SOLDIER            = 70665,
    NPC_FLAME_HOUND             = 70702,
    NPC_EMBERGUARD              = 70798,
    NPC_SHADOWBLADE             = 71244,
    NPC_DARK_SHAMAN             = 71245,
    NPC_WHELP                   = 71401,
    NPC_XORENTH                 = 70683,
    NPC_ELAGLO                  = 71030,        // the quest (306090) wants him

    NPC_RUINED_EARTH            = 71262,
    NPC_SHATTERED_EARTH         = 71446,
    NPC_GLACIAL_FREEZE_TOTEM    = 71323,
    NPC_POISON_BOLT_TOTEM       = 71334
};

enum SORActions
{
    ACTION_FIGHT                = 1             // Xorenth and Elaglo watch until the instance script lets them in
};

uint32 const SPELL_EXPLOSION = 141954;

template <class AI, class T>
inline AI* GetSORAI(T* obj)
{
    return GetInstanceAI<AI>(obj, SORScriptName);
}

#define RegisterSORCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetSORAI)
}

#endif
