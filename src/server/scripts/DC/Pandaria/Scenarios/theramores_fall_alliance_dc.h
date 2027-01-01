/*
 * Theramore's Fall, the Alliance's side (map 1000): ids the files of the scenario share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/Scenarios/FallOfTheramoreAlliance at
 * 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 */

#ifndef DEF_THERAMORES_FALL_ALLIANCE_DC_H
#define DEF_THERAMORES_FALL_ALLIANCE_DC_H

#include "CreatureAIImpl.h"
#include "theramores_fall_dc.h"

namespace TheramoresFall
{
#define TFAScriptName "instance_theramores_fall_alliance"

uint32 const MapTheramoreRuins = 1000;

enum TFADataTypes
{
    DATA_TORGOLEY               = 20,
    DATA_ANDERSON               = 21,
    DATA_HALTERS                = 22,
    DATA_GRUD                   = 23,
    DATA_ZULGA                  = 24,
    DATA_JAINA                  = 25
};

enum TFACreatures
{
    NPC_JAINA_PROUDMOORE        = 64727,
    NPC_ROKNAH_RAIDER           = 64729,
    NPC_ROKNAH_GRUNT            = 64732,
    NPC_ROKNAH_LOA_SINGER       = 64733,
    NPC_ROKNAH_HAG              = 64734,
    NPC_ROKNAH_HEADHUNTER       = 64735,
    NPC_VICIOUS_WYVERN          = 64957,
    NPC_CAPTAIN_KORTHOK         = 65152,
    NPC_WARLORD_ROKNAH          = 65442,        // the quest (306010) wants him
    NPC_CAPTAIN_MOUSSON         = 65444,
    NPC_ROKNAH_SKIRMISHER       = 65494,
    NPC_ROKNAH_FELCASTER        = 65507,
    NPC_ROKNAH_WAVE_CALLER      = 65510,
    NPC_MARINE_ANDERSON         = 65548,
    NPC_MARINE_HALTERS          = 65549,
    NPC_LEAKING_OIL_DRUM        = 65571,
    NPC_SKY_CAPTAIN_DAZRIP      = 65609,
    NPC_AIRSHIP_CREWMAN         = 65610,
    NPC_AIRSHIP_MARINE          = 65611,
    NPC_SERGEANT_GRUD           = 65785,
    NPC_WAVE_CALLER_ZULGA       = 65786,
    NPC_OVERSEER_LURGUK         = 65807,
    NPC_CAPTAIN_TORGOLEY        = 872100,
    NPC_FOCUSING_IRIS           = 872101,
    NPC_THERAMORE_SURVIVOR      = 872102        // outside, gives the quest
};

enum TFAObjects
{
    GO_STOLEN_STANDARD          = 214672
};

template <class AI, class T>
inline AI* GetTFAAI(T* obj)
{
    return GetInstanceAI<AI>(obj, TFAScriptName);
}

#define RegisterTFACreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetTFAAI)
}

#endif
