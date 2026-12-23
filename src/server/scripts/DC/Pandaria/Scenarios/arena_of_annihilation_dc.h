/*
 * Arena of Annihilation (map 1031): ids and places the files of the scenario share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/ArenaOfAnnihiliation at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 */

#ifndef DEF_ARENA_OF_ANNIHILATION_DC_H
#define DEF_ARENA_OF_ANNIHILATION_DC_H

#include "CreatureAIImpl.h"
#include "Position.h"

namespace ArenaOfAnnihilation
{
#define AoAScriptName "instance_arena_of_annihilation"
constexpr char const* DataHeader = "AOA";

uint32 const MapArenaOfAnnihilation = 1031;

enum AoADataTypes
{
    // Encounters, in the order of the rounds
    DATA_SCAR_SHELL             = 0,
    DATA_JOL_GRUM               = 1,
    DATA_LITTLE_LIUYANG         = 2,
    DATA_CHAGAN_FIREHOOF        = 3,
    DATA_FINAL_CHALLENGER       = 4,
    ENCOUNTER_COUNT             = 5,

    // SetData: somebody has rung the gong
    DATA_GONG                   = 10,

    // Creatures and objects
    DATA_GURGTHOCK              = 20,
    DATA_WODIN                  = 21,
    DATA_DOOR                   = 22,
    DATA_GONG_OBJECT            = 23
};

enum AoACreatures
{
    NPC_GURGTHOCK               = 63315,
    NPC_WODIN                   = 63314,
    NPC_SCAR_SHELL              = 63311,
    NPC_JOL_GRUM                = 63312,
    NPC_LITTLE_LIUYANG          = 63313,
    NPC_CHAGAN_FIREHOOF         = 63318,
    NPC_BATU                    = 63872,
    // One of these three is the final challenger
    NPC_CLOUDBENDER_KOBO        = 63316,
    NPC_MAKI_WATERBLADE         = 64280,
    NPC_SATAY_BYU               = 64281,

    NPC_FLAMECOAXING_SPIRIT     = 63539,
    NPC_FLAME_WALL              = 63534,
    NPC_TRAILBLAZE              = 63544,
    NPC_TWISTER                 = 66991,

    NPC_QUEST_CREDIT            = 64894         // The Arena of Annihilation (31207)
};

enum AoAGameObjects
{
    GO_GONG                     = 212974,
    GO_DOOR                     = 211693
};

enum AoAActions
{
    ACTION_ENTER                = 1             // the fighter comes in through the door
};

Position const ArenaCenter = { 3795.57f, 533.56f, 639.7f, 6.13f };
Position const FighterDoor = { 3716.46f, 543.177f, 639.774f, 6.1625f };
float const ArenaRadius = 48.0f;

template <class AI, class T>
inline AI* GetAoAAI(T* obj)
{
    return GetInstanceAI<AI>(obj, AoAScriptName);
}

#define RegisterAoACreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetAoAAI)
}

#endif
