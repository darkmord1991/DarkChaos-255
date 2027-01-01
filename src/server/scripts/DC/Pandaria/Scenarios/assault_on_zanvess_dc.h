/*
 * Assault on Zan'vess (map 1050): ids and places the files of the scenario share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/Scenarios/AssaultOnZanvess at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 */

#ifndef DEF_ASSAULT_ON_ZANVESS_DC_H
#define DEF_ASSAULT_ON_ZANVESS_DC_H

#include "CreatureAIImpl.h"

namespace AssaultOnZanvess
{
#define AZVScriptName "instance_assault_on_zanvess"
constexpr char const* DataHeader = "AZV";

uint32 const MapZanvess = 1050;

enum AZVStages
{
    STAGE_REPORT                = 0,            // on the gunship
    STAGE_QUARRY                = 1,
    STAGE_STONES                = 2,
    STAGE_PITS                  = 3,
    STAGE_HEART                 = 4,
    STAGE_COMMANDER             = 5
};

enum AZVDataTypes
{
    // Encounters
    DATA_COMMANDER              = 0,
    DATA_SQUAD_LEADER           = 1,
    ENCOUNTER_COUNT             = 2,

    // Messages to the instance
    DATA_READY                  = 40            // set: a player says so. get: 1 while the gunship waits
};

enum AZVCreatures
{
    NPC_KLAXXIVA_VOR            = 62519,        // on map 870: the quest giver
    NPC_ZANTHIK_AMBERMANCER     = 62838,
    NPC_KILL_CREDIT             = 65268,        // the quest (31604) wants it
    NPC_KORKRON_GUNSHIP         = 67275,
    NPC_CONTROL_TOWER_QUARRY    = 67279,
    NPC_ZANTHIK_GUARDIAN        = 67710,
    NPC_YAUNGOL_BRUTE           = 67711,
    NPC_WILD_SCORPID            = 67712,
    NPC_ZANTHIK_SLAVER          = 67714,
    NPC_ZANTHIK_DRONE           = 67720,
    NPC_ALLIANCE_INFILTRATOR    = 67727,
    NPC_AMBER_BOMB              = 67746,
    NPC_ZANTHIK_BRUTALIZER      = 67774,
    NPC_SCORPID_RELOCATOR       = 67784,
    NPC_CONTROL_TOWER_STONES    = 67788,
    NPC_ADMIRAL_ZIGG            = 67799,
    NPC_ZANTHIK_SLASHER         = 67809,
    NPC_TEAM_LEADER_SCOOTER     = 67810,        // the Alliance's
    NPC_COMMANDER_TELVRAK       = 67879,
    NPC_ZANTHIK_SWARMER         = 67887,
    NPC_ALLIANCE_PRIEST         = 67892,
    NPC_HORDE_INFILTRATOR       = 68141,
    NPC_HORDE_PRIEST            = 68142,
    NPC_SQUAD_LEADER_BOSH       = 68143,        // the Horde's
    NPC_ADMIRAL_ROGERS          = 68828,
    NPC_NALLEY                  = 68831,
    NPC_SKYFIRE_GYROCOPTER      = 68849
};

enum AZVSharedSpells
{
    SPELL_BOMBARD               = 133556,       // a shell with nothing in it: the instance script counts the damage
    SPELL_EXPLOSION             = 133557        // the look alone
};

template <class AI, class T>
inline AI* GetAZVAI(T* obj)
{
    return GetInstanceAI<AI>(obj, AZVScriptName);
}

#define RegisterAZVCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetAZVAI)
}

#endif
