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

#ifndef DARKCHAOS_LEGION_ASSAULTS_H
#define DARKCHAOS_LEGION_ASSAULTS_H

#include "Define.h"
#include <string>
#include <vector>

class Player;

// Legion Assaults of the Broken Isles, in two parts:
//   legion_assaults_broken_isles_dc.cpp   the round of the zones, which quests are open again
//   legion_assault_battle_dc.cpp          the closing battle of a zone: npc_legion_assault_battle
// The world quest window shows their quests, too (WorldQuests.h); it reads the same rows and never these scripts.
namespace DarkChaos::LegionAssaults
{
    constexpr uint16 FIRST_EVENT = 247;         // Azsuna, Val'sharah, Highmountain, Stormheim
    constexpr uint8 MAX_ASSAULTS = 4;
    constexpr uint8 ASSAULT_LEVEL = 255;
    constexpr uint32 MAP_BROKEN_ISLES = 1220;

    constexpr uint32 NPC_FOOTHOLD_BROKEN = 8650011;         // + zone: what the quest "Assault on <zone>" counts
    constexpr uint32 NPC_LEGION_PORTAL = 8651100;           // + 2000 per zone, and so are the next two
    constexpr uint32 NPC_COMMANDER = 8651101;
    constexpr uint32 NPC_BATTLE = 8651102;
    constexpr uint32 ENTRIES_PER_ZONE = 2000;

    struct Assault
    {
        uint32 assaultQuest = 0;                // "Assault on <zone>"
        uint32 battleQuest = 0;                 // "Battle for <zone>"
        std::vector<uint32> footholds;          // the fields and the elites
    };

    // Filled at startup, read only afterwards. zone: 0 to 3, in the order of the events.
    Assault const& Get(uint8 zone);

    uint32 SecondsLeft(uint8 zone);             // of the assault that runs there now, 0: none does

    // In the middle of the screen and in the chat; bots get nothing.
    void Tell(Player* player, std::string const& text);

    // legion_assault_battle_dc.cpp: whatever the last battles of this zone called and is still there, in all layers.
    // On the world thread.
    void RemoveBattle(uint8 zone);
}

#endif
