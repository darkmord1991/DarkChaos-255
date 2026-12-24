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
 * Darkheart Thicket (map 1466): ids, places and the instance AI factory.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/DarkHeartThicket/). LegionCore is GPL-2.0-or-later.
 */

#ifndef DEF_DARKHEART_THICKET_DC_H
#define DEF_DARKHEART_THICKET_DC_H

#include "CreatureAIImpl.h"
#include "GameObject.h"
#include "MotionMaster.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "legion_fight_helpers.h"

namespace DarkheartThicket
{
#define DHTScriptName "instance_darkheart_thicket"
constexpr char const* DataHeader = "DHT";

uint32 const EncounterCount = 4;
uint32 const MapDarkheartThicket = 1466;

enum DHTDataTypes
{
    // Encounters. Also the ObjectData types of the four bosses.
    DATA_GLAIDALIS              = 0,
    DATA_OAKHEART               = 1,
    DATA_DRESARON               = 2,
    DATA_XAVIUS                 = 3,

    // GetData and SetData
    DATA_GLAIDALIS_INTRO        = 10,           // an EncounterState: the druids in his grove die
    DATA_OAKHEART_AWAKE         = 11,           // GetData: 1 once the five Nightmare Dwellers are dead

    // Objects
    DATA_GLAIDALIS_DOME         = 20
};

enum DHTPersistentData
{
    PERSISTENT_GLAIDALIS_INTRO  = 0,
    PERSISTENT_DWELLER_FIRST    = 1,            // the spawn ids of the dead Nightmare Dwellers
    PERSISTENT_COUNT            = 6
};

uint32 const DwellerCount = PERSISTENT_COUNT - PERSISTENT_DWELLER_FIRST;

enum DHTCreatures
{
    // Archdruid Glaidalis
    NPC_GLAIDALIS               = 96512,
    NPC_DRUIDIC_PRESERVER       = 100403,
    NPC_DRUIDIC_PRESERVER_2     = 107638,
    NPC_RAY_STALKER             = 100404,
    NPC_SHIELD_STALKER          = 102851,
    NPC_NIGHTMARE_ABOMINATION   = 102962,

    // Oakheart
    NPC_OAKHEART                = 103344,
    NPC_NIGHTMARE_DWELLER       = 101991,
    NPC_STRANGLING_ROOTS        = 100991,
    NPC_VILETHORN_SAPLING       = 107288,

    // Dresaron
    NPC_DRESARON                = 99200,
    NPC_CORRUPTED_DRAGON_EGG    = 101072,       // in his nest
    NPC_HATESPAWN_WHELPLING     = 101074,
    NPC_CORRUPTED_EGG           = 100533,       // in the corridor before it
    NPC_CORRIDOR_WHELPLING      = 100528,

    // Shade of Xavius
    NPC_SHADE_OF_XAVIUS         = 99192,
    NPC_NIGHTMARE_BINDINGS      = 101329,
    NPC_MALFURION               = 100652,

    // On the way
    NPC_ROTHEART_KEEPER         = 99359,
    NPC_VILETHORN_BLOSSOM       = 99360,
    NPC_ROOT_BURST_STALKER      = 101958,
    NPC_BLOODTAINTED_BURSTER    = 100532
};

enum DHTGameObjects
{
    GO_GLAIDALIS_THORNS_FIRST   = 254984,       // sixteen pieces, one entry each
    GO_GLAIDALIS_THORNS_LAST    = 254999,
    GO_GLAIDALIS_DOME           = 254851,
    GO_DRESARON_ENTRANCE        = 254849,
    GO_DRESARON_EXIT            = 254850,
    GO_XAVIUS_ENTRANCE          = 254855
};

enum DHTActions
{
    ACTION_AWAKEN_OAKHEART      = 1,
    ACTION_FREE_MALFURION       = 2
};

enum DHTSharedSpells
{
    SPELL_GIANT_SHIELD          = 203257,       // the druids' shield over the grove
    SPELL_TORMENTING_FEAR       = 204246
};

Position const GlaidalisCenter  = { 2896.79f, 1966.86f, 189.08f, 0.0f };
Position const OakheartCenter   = { 3005.0f, 1738.0f, 141.9f, 0.0f };
Position const DresaronCenter   = { 3019.95f, 1508.34f, 138.5f, 0.0f };
Position const XaviusCenter     = { 2711.70f, 1322.85f, 128.36f, 0.0f };

template <class AI, class T>
inline AI* GetDHTAI(T* obj)
{
    return GetInstanceAI<AI>(obj, DHTScriptName);
}

#define RegisterDHTCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetDHTAI)
}

#endif // DEF_DARKHEART_THICKET_DC_H
