/*
 * Troves of the Thunder King (map 1135): ids the files of the scenario share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (thunder_king_citadel of src/server/scripts/Pandaria at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 */

#ifndef DEF_TROVES_OF_THE_THUNDER_KING_DC_H
#define DEF_TROVES_OF_THE_THUNDER_KING_DC_H

#include "CreatureAIImpl.h"

namespace ThunderKingTroves
{
#define TKCScriptName "instance_troves_of_the_thunder_king"
constexpr char const* DataHeader = "TKC";

uint32 const MapThunderKingsCitadel = 1135;

enum TKCCreatures
{
    NPC_TAOSHI_OUTSIDE          = 70316,
    NPC_TAOSHI                  = 70320,
    NPC_TENWU                   = 70321,        // the way out, and what the quest wants

    NPC_STONE_SENTRY            = 70326,
    NPC_STONE_WATCHER           = 70327,
    NPC_ZANDALARI_VENOMBLADE    = 70328,
    NPC_GOD_HULK_GULKAN         = 70400,
    NPC_ZANDALARI_ARCWEAVER     = 70401,
    NPC_ASHEN_WEAVER            = 70402,

    NPC_LIGHTNING_TILE          = 70330,
    NPC_CLOUD_TILE              = 70331,
    NPC_SPEED_RUNE              = 70405,
    NPC_STASIS_RUNE             = 70406,
    NPC_LIGHTNING_PILLAR        = 70409,
    NPC_LIGHTNING_PILLAR_TARGET = 70410,
    NPC_SENTRY_BEAM             = 70412
};

enum TKCTexts
{
    // Gulkan
    SAY_GULKAN_AGGRO            = 0,
    SAY_GULKAN_DEATH            = 1
};

template <class AI, class T>
inline AI* GetTKCAI(T* obj)
{
    return GetInstanceAI<AI>(obj, TKCScriptName);
}

#define RegisterTKCCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetTKCAI)
}

#endif
