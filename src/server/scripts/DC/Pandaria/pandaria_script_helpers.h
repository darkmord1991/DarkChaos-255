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

#ifndef DC_PANDARIA_SCRIPT_HELPERS_H
#define DC_PANDARIA_SCRIPT_HELPERS_H

#include "Creature.h"
#include "CreatureAI.h"
#include "CreatureTextMgr.h"
#include "Player.h"
#include "ScriptedGossip.h"
#include "TemporarySummon.h"
#include <algorithm>
#include <list>

namespace DCPandaria
{
// Talk() only when the speaker has a non-empty first line in that group.
//
// The 5.4.8 dump keeps a female speaker's line in creature_text.text_female and leaves text empty. The zone import
// copies text only, so such groups arrive as empty strings, and the dump has no line at all for some NPCs that the
// LoA scripts still Talk() with. Either way an empty bubble or a "no text" error is worse than silence.
// A delayed line goes through CreatureAI::Talk, which looks the target up again by GUID when it fires.
inline void SayIfText(Creature* speaker, uint8 group, WorldObject const* target = nullptr, Milliseconds delay = 0ms)
{
    if (!speaker || !speaker->IsAIEnabled)
        return;

    if (sCreatureTextMgr->GetLocalizedChatString(speaker->GetEntry(), GENDER_MALE, group, 0, DEFAULT_LOCALE).empty())
        return;

    speaker->AI()->Talk(group, target, delay);
}

// Sends the gossip menu a script prepared, quests included.
//
// Player::SendPreparedGossip shows a creature without UNIT_NPC_FLAG_GOSSIP its quest list instead of the menu as soon
// as it has a quest to show, and an option the script added is lost with the menu. Several of the quest NPCs these
// scripts give an option carry UNIT_NPC_FLAG_QUESTGIVER only.
inline void SendGossipMenuWithQuests(Player* player, Creature* creature)
{
    uint32 textId = player->GetGossipTextId(creature);
    if (uint32 menuId = player->PlayerTalkClass->GetGossipMenu().GetMenuId())
        textId = player->GetGossipTextId(menuId, creature);

    SendGossipMenuFor(player, textId, creature->GetGUID());
}

// True while the player has a living summon of this entry within range.
inline bool HasOwnSummonNear(Player* player, uint32 entry, float range)
{
    std::list<Creature*> creatures;
    player->GetCreatureListWithEntryInGrid(creatures, entry, range);
    return std::any_of(creatures.begin(), creatures.end(), [player](Creature* creature)
    {
        TempSummon const* summon = creature->ToTempSummon();
        return summon && creature->IsAlive() && summon->GetSummonerGUID() == player->GetGUID();
    });
}
}

#endif
