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
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef DEF_DC_NAXX40_RAID_SIZE_H
#define DEF_DC_NAXX40_RAID_SIZE_H

// Naxxramas (map 2921) takes 10 to 40 players. DC.RaidFlex shrinks the bosses' health with the raid; everything else
// that a small raid cannot answer (how many players are caught, how many helpers come, how much health they have) is
// worked out here. Read the raid's size when it is needed, not at the pull: players may die, leave or return.

#include "Creature.h"
#include "Map.h"
#include "naxx40_defs.h"
#include <algorithm>
#include <cmath>

namespace Naxx40
{
    constexpr uint32 SMALLEST_RAID = 10;
    constexpr uint32 LARGEST_RAID = 40;

    inline uint32 RaidSize(WorldObject const* object)
    {
        return std::clamp<uint32>(object->GetMap()->GetPlayersCountExceptGMs(), SMALLEST_RAID, LARGEST_RAID);
    }

    // A number that grows evenly with the raid: `few` for 10 players, `many` for 40.
    inline uint32 ByRaidSize(WorldObject const* object, uint32 few, uint32 many)
    {
        float const share = float(RaidSize(object) - SMALLEST_RAID) / float(LARGEST_RAID - SMALLEST_RAID);
        return uint32(std::lround(float(few) + (float(many) - float(few)) * share));
    }

    // Helpers in a boss fight carry the health of ordinary trash (15 times level 60), the bosses 30 times for 40
    // players. This brings a helper in line with his boss. Where fewer of them come to a small raid, `now` and `full`
    // (how many come, how many would come for 40) keep the health of the whole group in step with the raid.
    inline void ScaleHelperHealth(Creature* helper, uint32 now = 1, uint32 full = 1)
    {
        // Rank 3 is scaled by DC.RaidFlex already.
        if (!now || helper->GetCreatureTemplate()->rank == CREATURE_ELITE_WORLDBOSS)
            return;

        float const factor = float(RaidSize(helper)) / 20.0f * float(full) / float(now);
        helper->SetCreateHealth(std::max<uint32>(1, uint32(float(helper->GetCreateHealth()) * factor)));
        helper->SetStatFlatModifier(UNIT_MOD_HEALTH, BASE_VALUE,
            helper->GetFlatModifierValue(UNIT_MOD_HEALTH, BASE_VALUE) * factor);
        helper->UpdateMaxHealth();
        helper->SetFullHealth();
    }
}

#endif
