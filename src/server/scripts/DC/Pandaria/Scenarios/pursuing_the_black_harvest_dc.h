/*
 * Pursuing the Black Harvest (map 1112): ids and places the files of the scenario share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/IsleOfThunder/pursuing_the_black_harvest.h at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 */

#ifndef DEF_PURSUING_THE_BLACK_HARVEST_DC_H
#define DEF_PURSUING_THE_BLACK_HARVEST_DC_H

#include "CreatureAIImpl.h"
#include "Map.h"
#include "Player.h"
#include "pandaria_scenario.h"

namespace BlackHarvest
{
#define PBHScriptName "instance_pursuing_the_black_harvest"
constexpr char const* DataHeader = "PBH";

uint32 const MapBlackHarvest = 1112;

enum PBHStages
{
    STAGE_ENTER                 = 0,
    STAGE_AKAMA                 = 1,
    STAGE_SHRINE                = 2,
    STAGE_ESSENCE               = 3,
    STAGE_ESCAPE                = 4,
    STAGE_DEN                   = 5,
    STAGE_SUMMIT                = 6,
    STAGE_COMPLETED             = 7
};

enum PBHDataTypes
{
    // Encounters
    DATA_ESSENCE                = 0,
    DATA_KANRETHAD              = 1,
    ENCOUNTER_COUNT             = 2,

    // Creatures
    DATA_AKAMA                  = 20,
    DATA_JUBEKA                 = 21,

    // Messages to and from the instance
    DATA_STAGE                  = 40,           // get
    DATA_AKAMA_ARRIVED          = 41,           // set: the point of his way
    DATA_JUBEKA_APPEARS         = 42            // set: she steps out, if nobody sees her yet
};

enum PBHActions
{
    ACTION_MAKE_PEACE           = 1,            // the Ashtongue: Akama has spoken
    ACTION_REVEAL,                              // the Essence of Order and the demons
    ACTION_BIND,                                // the pit lord: Jubeka holds it now
    ACTION_BREAK_CATACLYSM                      // the pit lord Jubeka holds
};

enum PBHCreatures
{
    NPC_KANRETHAD_MEMORY        = 68019,
    NPC_JUBEKA_MEMORY           = 68018,
    NPC_ASHTONGUE_PRIMALIST     = 68096,
    NPC_ASHTONGUE_SHAMAN        = 68129,
    NPC_AKAMA                   = 68137,
    NPC_SUFFERING_SOUL          = 68139,
    NPC_HUNGERING_SOUL          = 68140,
    NPC_ESSENCE_OF_ORDER        = 68151,
    NPC_FREED_IMP               = 68173,
    NPC_UNBOUND_NIGHTLORD       = 68174,
    NPC_UNBOUND_BONEMENDER      = 68175,
    NPC_UNBOUND_CENTURION       = 68176,
    NPC_UNBOUND_SUCCUBUS        = 68205,
    NPC_UNBOUND_SHIVARRA        = 68206,
    NPC_KANRETHAD               = 69964,        // the quests want him
    NPC_DEMONIC_GATEWAY         = 70028,
    NPC_WILD_IMP                = 70071,
    NPC_FELHUNTER               = 70072,
    NPC_PIT_LORD                = 70075,
    NPC_JUBEKA                  = 70166,
    NPC_CHAOS_BOLT_MARK         = 873401
};

uint32 const FactionBound = 250;                // friend of the players, enemy of monsters

// A living warlock of the group. isReal: somebody who can enslave the pit lord, no playerbot
inline Player* FindWarlock(Map const* map, bool isReal)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && !player->IsGameMaster() && player->IsClass(CLASS_WARLOCK)
                && (!isReal || !DCPandaria::IsBot(player)))
                return player;

    return nullptr;
}

template <class AI, class T>
inline AI* GetPBHAI(T* obj)
{
    return GetInstanceAI<AI>(obj, PBHScriptName);
}

#define RegisterPBHCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetPBHAI)
}

#endif
