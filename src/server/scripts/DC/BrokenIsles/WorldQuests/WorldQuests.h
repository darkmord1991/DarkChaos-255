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

#ifndef DARKCHAOS_WORLD_QUESTS_H
#define DARKCHAOS_WORLD_QUESTS_H

#include "Define.h"
#include <vector>

class Player;

// World quests of the Broken Isles and Pandaria, in two parts:
//   world_quests_broken_isles_dc.cpp   which quests there are, what happens when their time is over (all players)
//   dc_addon_world_quests.cpp          the world quest window: list, fields, reward on the spot (module WQST)
// The quests of a Legion Assault (events 247-250) take part in both; what an assault is lies in its own scripts.
namespace DarkChaos::WorldQuests
{
    constexpr uint32 NPC_WORLD_QUEST_FINISHED = 8450010;    // the weekly quest counts these
    constexpr uint16 FIRST_EVENT = 232;
    constexpr uint16 LAST_EVENT = 246;
    constexpr uint16 FIRST_ASSAULT_EVENT = 247;             // Legion Assaults, one zone each, outside the daily round
    constexpr uint16 LAST_ASSAULT_EVENT = 250;
    constexpr uint16 MAP_PANDARIA = 870;                    // its world quests are no part of the weekly quest

    enum WorldQuestKind : uint8
    {
        KIND_FIELD          = 0,
        KIND_WANTED         = 1,
        KIND_DANGER         = 2,
        KIND_ASSAULT_FIELD  = 3,
        KIND_ASSAULT_ELITE  = 4,
        KIND_ASSAULT_BATTLE = 5,                            // listed only for who can take it, has it or did it
        KIND_ASSAULT        = 6                             // "Assault on <zone>", counts the others: it has no field
    };

    struct WorldQuest
    {
        uint32 questId = 0;
        uint16 eventId = 0;         // brings its enemies, two days long
        uint16 nextEventId = 0;     // when this one starts, the quest is no longer offered; 0: when its own ends
        uint8 kind = KIND_FIELD;
        uint8 players = 1;
        uint16 mapId = 0;
        float x = 0.0f;             // middle and radius of its field (dc_world_quest), radius 0: it has none
        float y = 0.0f;
        float z = 0.0f;
        float radius = 0.0f;
    };

    // Filled at startup, read only afterwards. In the order of their events.
    std::vector<WorldQuest> const& All();
    WorldQuest const* Find(uint32 questId);
    std::vector<uint32> const& Weekly();                    // "The World Awaits", one of them is offered at a time
    bool IsWeekly(uint32 questId);
    bool IsAssault(WorldQuest const& worldQuest);
    bool CountsForWeekly(WorldQuest const& worldQuest);

    bool IsInLog(Player const* player, uint32 questId);
    bool IsOffered(Player* player, uint32 questId);         // by its conditions: the day of the round

    // The same steps as when a player gives a quest up.
    void TakeQuestAway(Player* player, uint32 questId);

    // The world quest window
    bool HasWindow(Player const* player);                   // this player's client has asked for the list
    bool HoldPopup(Player* player, uint32 questId);         // the old turn-in popup must not open (now)
    bool TellOver(Player* player, uint32 questId);          // false: no window, tell it another way
    void ForgetEnded(uint16 eventId);
    void TellRoundChanged();
}

// dc_addon_questflow.cpp: the old turn-in popup of the world quests that HoldPopup() kept back
namespace DCAddon
{
    void SendHeldQuestPopups(Player* player);
}

#endif
