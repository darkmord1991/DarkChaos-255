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

// Gilneas City (map 815): five-man dungeon of the Turtle server, levels 130-136, behind the
// Greymane Wall of map 751. Own ids and names throughout; the Battle for Gilneas battleground
// in DC/Gilneas has nothing to do with it.

#ifndef DEF_GILNEAS_CITY_DC_H
#define DEF_GILNEAS_CITY_DC_H

#include "CreatureAIImpl.h"
#include "InstanceScript.h"
#include "ScriptedCreature.h"
#include "SpellDefines.h"

#define GilneasCityDCScriptName "instance_gilneas_city_dc"

namespace GilneasCityDC
{
constexpr char const* SaveHeader = "GILDC";

uint32 const MapGilneasCity = 815;
uint32 const ZoneGilneasCity = 5208;
uint32 const EncounterCount = 8;

// In the order of the proposed DungeonEncounter rows.
enum Data
{
    DATA_HOLTZ      = 0,
    DATA_RAGETOOTH  = 1,
    DATA_SUTHERLAND = 2,
    DATA_BLACKCOWL  = 3,
    DATA_GREYSTONE  = 4,
    DATA_CELIA      = 5,
    DATA_MORTIMER   = 6,
    DATA_GENN       = 7,

    DATA_CHEST      = 20
};

enum Creatures
{
    NPC_GENN       = 5840000,
    NPC_CELIA      = 5840001,
    NPC_MORTIMER   = 5840002,
    NPC_HOLTZ      = 5840003,
    NPC_RAGETOOTH  = 5840004,
    NPC_SUTHERLAND = 5840005,
    NPC_BLACKCOWL  = 5840006,
    NPC_GREYSTONE  = 5840007
};

enum GameObjects
{
    GO_HARLOW_FAMILY_CHEST = 5841134
};

// Groups in creature_text (05_text_and_smart_scripts.sql).
enum Texts
{
    SAY_AGGRO = 0,
    SAY_DEATH = 1,
    SAY_HALF  = 2
};

// The stock spells carry amounts for level 60 to 80, so every cast brings its own.
// An amount of 0 leaves that effect as it is.
inline void CastWithAmount(Creature* caster, Unit* target, uint32 spellId, int32 first, int32 second = 0)
{
    CustomSpellValues values;
    if (first)
        values.AddSpellMod(SPELLVALUE_BASE_POINT0, first);
    if (second)
        values.AddSpellMod(SPELLVALUE_BASE_POINT1, second);

    caster->CastCustomSpell(spellId, values, target);
}

template <class AI, class T>
inline AI* GetGilneasCityAI(T* obj)
{
    return GetInstanceAI<AI>(obj, GilneasCityDCScriptName);
}
}

#define RegisterGilneasCityCreatureAI(ai_name) \
    RegisterCreatureAIWithFactory(ai_name, GilneasCityDC::GetGilneasCityAI)

#endif // DEF_GILNEAS_CITY_DC_H
