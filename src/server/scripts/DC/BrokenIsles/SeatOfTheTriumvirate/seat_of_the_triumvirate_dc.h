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
 * Seat of the Triumvirate (map 1753): ids, the instance AI factory and the few helpers its files share.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheSeatOfTheTriumvirate/ at d107da614).
 */

#ifndef DEF_SEAT_OF_THE_TRIUMVIRATE_DC_H
#define DEF_SEAT_OF_THE_TRIUMVIRATE_DC_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "Position.h"
#include "SpellAuras.h"
#include "../DarkheartThicket/legion_fight_helpers.h"
#include <algorithm>
#include <cmath>
#include <vector>

namespace SeatOfTheTriumvirate
{
#define SOTTScriptName "instance_seat_of_the_triumvirate"
constexpr char const* DataHeader = "SOTT";

uint32 const EncounterCount = 4;
uint32 const MapSeatOfTheTriumvirate = 1753;

enum SOTTDataTypes
{
    // Encounters (instance_encounters 2065, 2066, 2067, 2068). Also the ObjectData types of the four bosses.
    DATA_ZURAAL                 = 0,
    DATA_SAPRISH                = 1,
    DATA_NEZHAR                 = 2,
    DATA_LURA                   = 3,

    // GetData
    DATA_PORTALS_CLOSED         = 4,            // true: Saprish shows himself
    DATA_LURA_WARDENS           = 5,            // the bits of the dead ones. SetData adds a bit

    // Gameobjects
    DATA_VOID_WALL              = 20,
    DATA_LURA_GATE              = 21,
    DATA_ARMORY_SEAL            = 22,
    DATA_ARMORY_WALL            = 23
};

enum SOTTPersistentData
{
    PERSISTENT_PORTALS          = 0,            // how many of the void tears are closed
    PERSISTENT_LURA_WARDENS     = 1,
    PERSISTENT_ARMORY           = 2,

    PERSISTENT_COUNT
};

uint32 const PortalCount = 3;
uint32 const AllLuraWardens = 3;                // both bits

enum SOTTCreatures
{
    // Zuraal the Ascended
    NPC_ZURAAL                  = 122313,
    NPC_SUBJUGATOR              = 124171,
    NPC_COALESCED_VOID          = 122716,
    NPC_DARK_ABERRATION         = 122482,

    // Saprish
    NPC_SAPRISH                 = 122316,
    NPC_DARKFANG                = 122319,
    NPC_SHADEWING               = 125340,
    NPC_VOID_TRAP               = 124427,
    NPC_VOID_TEAR_PORTAL        = 123767,
    NPC_RIFT_WARDEN             = 122571,
    NPC_FRAGMENTED_VOIDLING     = 125981,

    // Viceroy Nezhar
    NPC_NEZHAR                  = 122056,
    NPC_UMBRAL_TENTACLE         = 122827,
    NPC_SHADOWGUARD_VOIDTENDER  = 125615,       // Mythic
    NPC_COLLAPSING_VOID         = 122832,

    // L'ura
    NPC_LURA                    = 124729,
    NPC_GATE_OF_THE_ABYSS       = 125102,
    NPC_LURA_RIFT_WARDEN        = 125860,
    NPC_LASHING_VOIDLING        = 125857,
    NPC_VOID_PORTAL             = 124734,
    NPC_GREATER_RIFT_WARDEN     = 124745,
    NPC_WANING_VOID             = 123050,
    NPC_REMNANT_OF_ANGUISH      = 123054,
    NPC_DESPAIR_MARKER          = 123008,

    // Scenes
    NPC_ALLERIA_WALL            = 123743,
    NPC_LOCUS_WALKER_WALL       = 123744,
    NPC_LOCUS_WALKER_STAFF      = 125840,
    NPC_ALLERIA_LURA            = 123187,
    NPC_LOCUS_WALKER_LURA       = 125099,
    NPC_ALLERIA_OUTRO           = 125871,
    NPC_ALLERIA_VOID            = 125873,
    NPC_LOCUS_WALKER_OUTRO      = 125872,
    NPC_ARMORY_CREDIT           = 125606,

    // Trash
    NPC_UNSTABLE_DARK_MATTER    = 124964,
    NPC_SHADOW_WEAVER_ESSENCE   = 124967,
    NPC_VOID_FLAYER             = 124947,
    NPC_VOID_DISCHARGE          = 122478,
    NPC_VOIDBENDER              = 122404,
    NPC_GRAND_SHADOW_WEAVER     = 122423
};

enum SOTTGameObjects
{
    GO_VOID_WALL                = 273789,       // Alleria breaks it after Zuraal
    GO_LURA_GATE                = 272062,       // behind Nezhar
    GO_LURA_DOOR                = 273661,       // shut while L'ura fights
    GO_ARMORY_WALL              = 272950,
    GO_ARMORY_SEAL              = 272954
};

enum SOTTActions
{
    ACTION_APPEAR               = 1,            // Saprish and his pets step out of the shadows
    ACTION_OVERLOAD             = 2,            // a Void Trap goes off
    ACTION_GRAND_SHIFT          = 3             // Mythic: a Remnant of Anguish jumps at somebody
};

template <class AI, class T>
inline AI* GetSOTTAI(T* obj)
{
    return GetInstanceAI<AI>(obj, SOTTScriptName);
}

#define RegisterSOTTCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetSOTTAI)

// True while a living player who is neither a bot nor a game master is on the map.
inline bool HasHuman(Map* map)
{
    std::vector<Player*> const players = DCLegionFight::LivingPlayers(map);
    return std::any_of(players.begin(), players.end(), [](Player const* player)
    {
        return !DCLegionFight::IsBot(player);
    });
}

// Puts an aura on for a time of our own.
inline void AddTimedAura(Unit* caster, Unit* target, uint32 spellId, int32 duration)
{
    if (Aura* aura = caster->AddAura(spellId, target))
    {
        aura->SetMaxDuration(duration);
        aura->SetDuration(duration);
    }
}

// A place that far from the center, on the floor.
inline Position PlaceAround(WorldObject const* searcher, Position const& center, float distance, float angle)
{
    Position place = center;
    place.m_positionX += std::cos(angle) * distance;
    place.m_positionY += std::sin(angle) * distance;
    place.SetOrientation(Position::NormalizeOrientation(angle + float(M_PI)));
    searcher->UpdateAllowedPositionZ(place.m_positionX, place.m_positionY, place.m_positionZ);
    return place;
}

// Holds a creature that is a picture: it neither fights nor is fought.
inline void MakePicture(Creature* creature)
{
    creature->SetReactState(REACT_PASSIVE);
    creature->SetImmuneToAll(true);
    creature->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
}

inline void UnmakePicture(Creature* creature, ReactStates reactState)
{
    creature->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    creature->SetImmuneToAll(false);
    creature->SetReactState(reactState);
}
}

#endif // DEF_SEAT_OF_THE_TRIUMVIRATE_DC_H
