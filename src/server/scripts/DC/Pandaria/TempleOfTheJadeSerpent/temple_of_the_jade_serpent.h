/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for
 * more details.
 *
 * You should have received a copy of the GNU Affero General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * Temple of the Jade Serpent (map 960): ids, positions and the instance AI factory shared by the five TJS files.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/TempleOfTheJadeSerpent/ at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md. Normal mode only: the challenge mode,
 * scenario, scene, AnimKit and world-state parts of the source are not ported.
 *
 * Creature names follow our world DB. It swaps two of LoA's names: 59051 is Strife and 59726 is Peril (LoA calls
 * 59726 NPC_STRIFE). Every place that summons or looks them up keeps LoA's entry, not LoA's name.
 */

#ifndef DEF_TEMPLE_OF_THE_JADE_SERPENT_H
#define DEF_TEMPLE_OF_THE_JADE_SERPENT_H

#include "CreatureAIImpl.h"
#include "Position.h"

namespace TempleOfTheJadeSerpent
{
#define TJSScriptName "instance_temple_of_jade_serpent"
constexpr char const* DataHeader = "TJS";

uint32 const EncounterCount = 4;
uint32 const MapTempleOfTheJadeSerpent = 960;

enum TJSDataTypes
{
    // Encounters (instance_encounters 1664-1675). Also the ObjectData types of the four bosses.
    DATA_WISE_MARI              = 0,
    DATA_LOREWALKER             = 1,
    DATA_LIU_FLAMEHEART         = 2,
    DATA_SHA_OF_DOUBT           = 3,

    // Other creatures the instance tracks (ObjectData)
    DATA_ZAO                    = 4,
    DATA_STRIFE                 = 5,
    DATA_PERIL                  = 6,
    DATA_CORRUPTED_SCROLL       = 7,
    DATA_WISE_STALKER           = 8,

    // SetData
    DATA_SUN_EVENT              = 10,   // the Lorewalker finished the suns story: the suns turn hostile
    DATA_HAUNTING_SHA_DIED      = 11,   // a Haunting Sha from a sun died
    DATA_TRIAL_DIED             = 12,   // Strife or Peril died
    DATA_ZAO_DIED               = 13,   // Zao Sunseeker died
    DATA_LOREWALKER_WIPE        = 14,   // the group wiped during the Lorewalker event
    DATA_LIU_RESTORE            = 15,   // the twin dragons door asks for Liu after a reload

    // GetData
    DATA_LIU_SUMMONED           = 16    // the courtyard is clear and Liu was summoned (kept in the save data)
};

enum TJSCreatureIds
{
    // Bosses
    NPC_WISE_MARI                   = 56448,
    NPC_LOREWALKER_STONESTEP        = 56843,
    NPC_LIU_FLAMEHEART              = 56732,
    NPC_SHA_OF_DOUBT                = 56439,

    // Wise Mari
    NPC_CORRUPT_LIVING_WATER        = 56511,
    NPC_CORRUPT_LIVING_WATER_TRASH  = 59873,
    NPC_CORRUPT_DROPLET             = 56658,
    NPC_CORRUPT_DROPLET_2           = 62358,
    NPC_SPLASH_STALKER              = 56542,    // LoA NPC_HYDROCALINE_TRIGGER
    NPC_FOUNTAIN_STALKER            = 56586,    // LoA NPC_FOUNTAIN_TRIGGER
    NPC_WISE_STALKER                = 65393,

    // Lorewalker Stonestep
    NPC_CORRUPTED_SCROLL            = 57080,
    NPC_SUN                         = 56915,
    NPC_SUN_TRIGGER                 = 56861,
    NPC_ZAO_SUNSEEKER               = 58826,
    NPC_HAUNTING_SHA                = 58856,
    NPC_HAUNTING_SHA_ZAO            = 58865,
    NPC_HAUNTING_SHA_LIBRARY        = 59555,
    NPC_STRIFE                      = 59051,
    NPC_PERIL                       = 59726,
    NPC_OSONG                       = 56872,
    NPC_WISE_DRAGON                 = 59149,
    NPC_WELL                        = 56882,
    NPC_STRIFE_PAINTING             = 56871,    // LoA NPC_STRIF, a decor creature, not the trial's Strife
    NPC_HEROINE                     = 56873,
    NPC_MOON                        = 56874,
    NPC_NODDING_TIGER               = 59544,
    NPC_GOLDEN_BEETLE               = 59545,
    NPC_TALKING_FISH                = 59546,
    NPC_JIANG                       = 59547,
    NPC_CRYBABY_HOZEN               = 59552,
    NPC_SONGBIRD_QUEEN              = 59553,
    NPC_XIANG                       = 65317,

    // Liu Flameheart
    NPC_YU_LON                      = 56762,
    NPC_DRAGON_WAVE                 = 56789,
    NPC_JADE_FIRE                   = 56893,
    NPC_MINION_OF_DOUBT             = 57109,
    NPC_LESSER_SHA                  = 58319,
    NPC_SERPENT_WARRIOR             = 62171,

    // Sha of Doubt
    NPC_FIGMENT_OF_DOUBT            = 56792
};

enum TJSGameObjectIds
{
    GO_DOOR_TO_COURTYARD            = 213544,   // the twin dragons door, go_tjs_twin_dragons_door
    GO_DOOR_TO_SCROLLKEEPERS_SANCTUM = 213545,
    GO_DOOR_TO_FOUNTAIN             = 213547,
    GO_DOOR_TO_SHA_OF_DOUBT         = 213548,
    GO_SCROLLKEEPERS_SANCTUM_EXIT   = 213549,
    GO_FOUNTAIN_EXIT                = 213550,
    GO_SEED_OF_DOUBT                = 213183
};

enum TJSSharedSpells
{
    SPELL_SHA_CORRUPTION            = 107034,
    SPELL_SHA_CORRUPTION_2          = 120000,
    SPELL_ROOT_SELF                 = 106822,
    SPELL_LOREWALKERS_ALACRITY      = 122714,
    SPELL_MEDITATION                = 122715,
    SPELL_DRAW_SHA                  = 111393,
    SPELL_DRAW_SHA_JUMP             = 111431,
    SPELL_EXTRACT_SHA               = 111768,
    SPELL_HAUNTING_GAZE_HOVER       = 114650,
    SPELL_SINGING_SONGBIRD          = 114789,
    SPELL_WATER_BUBBLE_FISH         = 114549,
    SPELL_SUNFIRE_EXPLOSION         = 111737,
    SPELL_POSSESSED_BY_SHA          = 110164,
    SPELL_JADE_ESSENCE              = 106797,
    SPELL_TRANSFORM_VISUAL          = 74620,
    SPELL_JADE_FIRE_PERIODIC        = 107108,
    SPELL_QUIET_SUICIDE             = 115372,
    SPELL_CORRUPTED_WATERS          = 115165
};

enum TJSActions
{
    // Wise Mari
    ACTION_LIVING_WATER_DIED        = 1,
    ACTION_HYDROLANCE               = 2,
    ACTION_WASH_AWAY                = 3,
    ACTION_STALKER_START            = 4,
    ACTION_STALKER_STOP             = 5,

    // Lorewalker Stonestep
    ACTION_LOREWALKER_SUNS          = 10,
    ACTION_LOREWALKER_TRIAL         = 11,
    ACTION_LOREWALKER_DONE          = 12,
    ACTION_LOREWALKER_RESET         = 13,
    ACTION_SUN_ACTIVATE             = 14,
    ACTION_ZAO_TALK                 = 15,
    ACTION_ZAO_COMBAT               = 16,
    ACTION_ZAO_CORRUPT              = 17,
    ACTION_HAUNT_ZAO                = 18,
    ACTION_TRIAL_IN_COMBAT          = 19,

    // Liu Flameheart
    ACTION_SERPENT_WAVE             = 20,
    ACTION_JADE_WAVE                = 21,

    // Sha of Doubt
    ACTION_FIGMENT_DIED             = 30
};

enum TJSMisc
{
    QUEST_RESTORE_JADE_PURITY       = 31355,
    CREDIT_LOREWALKER_STONESTEP     = 56843,
    PERSIST_LIU_SUMMONED            = 0,
    PERSIST_DATA_COUNT              = 1
};

Position const LiuSpawnPosition     = { 929.787f, -2561.016f, 185.070f, 1.181f };
Position const MariRoomCenter       = { 1046.941f, -2560.606f, 174.9552f, 4.33f };
Position const ZaoSpawnPosition     = { 846.877f, -2449.110f, 175.044f, 4.450f };
Position const TrialSpawnPosition59726 = { 847.530f, -2469.184f, 174.960f, 1.525f };  // Peril
Position const TrialSpawnPosition59051 = { 836.906f, -2465.859f, 174.960f, 1.014f };  // Strife
Position const OsongSpawnPosition   = { 842.752f, -2468.911f, 174.959f, 0.0f };

Position const ShaSummonPosition[3] =
{
    { 900.559f, -2620.396f, 185.125f, 1.195f },
    { 917.999f, -2626.064f, 185.125f, 1.274f },
    { 909.022f, -2623.146f, 185.125f, 1.451f }
};

Position const SunsSummonPosition[5] =
{
    { 830.067f, -2466.660f, 179.240f, 0.0f },
    { 836.632f, -2467.159f, 178.139f, 0.0f },
    { 839.659f, -2469.159f, 182.496f, 0.0f },
    { 845.263f, -2469.179f, 178.209f, 0.0f },
    { 850.361f, -2474.320f, 178.196f, 0.0f }
};

Position const SunTriggerSummonPosition[5] =
{
    { 830.067f, -2466.660f, 176.320f, 0.0f },
    { 836.632f, -2467.159f, 176.320f, 0.0f },
    { 839.659f, -2469.159f, 176.320f, 0.0f },
    { 845.263f, -2469.179f, 176.320f, 0.0f },
    { 850.361f, -2474.320f, 176.320f, 0.0f }
};

Position const FountainTriggerPosition[4] =
{
    { 1059.94f, -2581.65f, 176.14f, 0.0f },
    { 1023.31f, -2569.70f, 176.034f, 0.0f },
    { 1022.74f, -2544.29f, 173.776f, 0.0f },
    { 1075.23f, -2561.33f, 173.876f, 0.0f }
};

template <class AI, class T>
inline AI* GetTJSAI(T* obj)
{
    return GetInstanceAI<AI>(obj, TJSScriptName);
}

#define RegisterTJSCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetTJSAI)
#define RegisterTJSGameObjectAI(ai_name) RegisterGameObjectAIWithFactory(ai_name, GetTJSAI)
}

#endif // DEF_TEMPLE_OF_THE_JADE_SERPENT_H
