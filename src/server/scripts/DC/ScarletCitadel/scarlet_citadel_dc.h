/*
 * This file is part of the AzerothCore Project. See AUTHORS file for
 * Copyright information.
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
 * for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Scarlet Citadel (map 816) -- shared names and numbers of the instance, boss and portal scripts.
//
// The dungeon uses the building of the stock map 44 (the unused first Monastery). The names of the bosses come from
// Turtle WoW's database; the fights, the lines and the places are ours. No code of Turtle's scripts is used: their
// files are marked as private software.

#ifndef DEF_SCARLET_CITADEL_DC_H
#define DEF_SCARLET_CITADEL_DC_H

#include "CreatureAIImpl.h"

namespace ScarletCitadelDC
{
#define ScarletCitadelScriptName "instance_scarlet_citadel_dc"
#define ScarletCitadelDataHeader "SCIT"

uint32 const MapScarletCitadel = 816;
uint32 const MapFoyer = 751;
uint32 const EncounterCount = 5;

// In the order of the DungeonEncounter.dbc rows.
enum DataTypes
{
    DATA_DAELUS        = 0,
    DATA_RAYN          = 1,
    DATA_ARDAEUS       = 2,
    DATA_MARIELLA      = 3,
    DATA_ABBENDIS      = 4,

    // GetData only: 1 when Daelus, Ardaeus and Mariella are dead. Until then nobody can attack Abbendis.
    DATA_CAPTAINS_DOWN = 10
};

enum CreatureIds
{
    NPC_DAELUS            = 5842000,
    NPC_RAYN              = 5842001,
    NPC_ARDAEUS           = 5842002,
    NPC_MARIELLA          = 5842003,
    NPC_ABBENDIS          = 5842004,

    NPC_DISCIPLE          = 5842010,
    NPC_CITADEL_FELHUNTER = 5842011,
    NPC_STATUE_KNIGHT     = 5842012,
    NPC_STATUE_MAGISTER   = 5842013,
    NPC_GUARD             = 5842014,
    NPC_CHAPLAIN          = 5842015,

    NPC_PORTAL_IN         = 5842090,
    NPC_PORTAL_OUT        = 5842091
};

enum Actions
{
    ACTION_CAPTAINS_DOWN = 1
};

template <class AI, class T>
inline AI* GetScarletCitadelAI(T* obj)
{
    return GetInstanceAI<AI>(obj, ScarletCitadelScriptName);
}

#define RegisterScarletCitadelCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetScarletCitadelAI)
}

#endif // DEF_SCARLET_CITADEL_DC_H
