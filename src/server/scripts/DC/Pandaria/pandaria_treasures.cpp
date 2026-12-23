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
 * Pandaria treasures (map 870), shared by every zone.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 at 02665d9f: go_pandaria_rare_chests (World/go_scripts.cpp) and
 * npc_pandaria_treasures (World/npcs_special.cpp). LoA is GPL-2.0-or-later; its copyright holders are listed in its
 * THANKS.md. Each treasure belongs to a hidden tracking quest (flag 0x400) that
 * is rewarded when it is found, so a character finds each treasure once.
 *
 * The tables hold every zone's treasures; a zone's entries only get the ScriptName once that zone is imported. A
 * treasure whose tracking quest is not imported behaves like a plain chest or a plain gossip NPC.
 */

#include "CreatureScript.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "GameObjectScript.h"
#include "GameTime.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedGossip.h"
#include <unordered_map>

namespace DCPandaria
{
// Treasure chest gameobject -> its tracking quest. LoA's rareChestsMap; every pair checked against the 5.4.8 dump,
// where the chest's name matches the quest's "FLAG - ..." title.
std::unordered_map<uint32, uint32> const RareChestQuests =
{
    // The Jade Forest
    { 213741, 31402 }, { 213364, 31399 }, { 213742, 31403 }, { 213363, 31397 }, { 213366, 31400 },
    { 213368, 31401 }, { 214338, 31865 }, { 213748, 31404 }, { 213362, 31396 }, { 214337, 31866 },
    { 214339, 31864 },
    // Valley of the Four Winds (LoA lists 213750 under Krasarang; its spawn is in the Four Winds import)
    { 213749, 31407 }, { 213649, 31406 }, { 214340, 31869 }, { 213650, 31405 }, { 213750, 31408 },
    // Krasarang Wilds
    { 213651, 31410 }, { 213653, 31409 }, { 214439, 31411 }, { 214403, 31863 },
    // Dread Wastes
    { 213962, 31666 }, { 213964, 31430 }, { 213966, 31431 }, { 213967, 31433 }, { 213968, 31434 },
    { 213969, 31435 }, { 213970, 31436 }, { 213971, 31437 }, { 213972, 31438 },
    // The Veiled Stair
    { 214325, 31867 }, { 213845, 31428 },
    // Townlong Steppes
    { 213960, 31425 }, { 213961, 31427 }, { 213844, 31426 }, { 213956, 31423 }, { 213959, 31424 },
    { 214175, 31466 },
    // Kun-Lai Summit
    { 213768, 31413 }, { 213842, 31421 }, { 213751, 31412 }, { 213765, 31417 }, { 214438, 31420 },
    { 213769, 31414 }, { 213774, 31418 }, { 214407, 31868 }, { 213793, 31419 }, { 213771, 31416 },
    { 213770, 31415 }, { 213782, 31422 }
};

// How long a player who just found the treasure can open the chest again while it is not mid-loot: the open-lock
// spell asks this script a second time after the click, and a full bag sends the player back to it.
Seconds const CHEST_REOPEN_GRACE = 60s;

// 213362-213750, 214337-214340 and the other chests above - the Pandaria treasure chests.
struct go_pandaria_rare_chests : public GameObjectAI
{
    go_pandaria_rare_chests(GameObject* go) : GameObjectAI(go) { }

    // Called when the chest is used and again when the open-lock spell asks for its loot (reportUse false), and for
    // the client's use report (reportUse true). Returning true keeps the loot window shut.
    bool GossipHello(Player* player, bool reportUse) override
    {
        if (reportUse)
            return false;

        auto const itr = RareChestQuests.find(me->GetEntry());
        Quest const* quest = itr != RareChestQuests.end() ? sObjectMgr->GetQuestTemplate(itr->second) : nullptr;
        if (!quest)
            return false;

        Seconds const now = GameTime::GetGameTime();
        ForgetOldFinders(now);

        ObjectGuid const playerGuid = player->GetGUID();
        if (!player->GetQuestRewardStatus(quest->GetQuestId()))
        {
            player->RewardQuest(quest, 0, me, false);
            _finders[playerGuid] = now;
        }
        else if (!_finders.count(playerGuid))
        {
            // DC: LoA despawned the chest for everyone when a player who had already found it clicked it.
            // DC: LoA also cast 131924 Chastified on whoever took the Offering of Remembrance (214338); that spell is
            // not in our Spell.dbc.
            player->SendEquipError(EQUIP_ERR_ALREADY_LOOTED, nullptr);
            return true;
        }

        // As in LoA: a chest without a lock gets no loot from the core on use, so open it here.
        if (!me->GetGOInfo()->GetLockId())
        {
            player->SendLoot(me->GetGUID(), LOOT_CORPSE);
            return true;
        }

        return false;
    }

private:
    // A finder may come back for what is left while the chest is mid-loot, and for a short while after finding it.
    void ForgetOldFinders(Seconds now)
    {
        if (me->getLootState() == GO_ACTIVATED)
            return;

        for (auto itr = _finders.begin(); itr != _finders.end();)
        {
            if (now - itr->second > CHEST_REOPEN_GRACE)
                itr = _finders.erase(itr);
            else
                ++itr;
        }
    }

    std::unordered_map<ObjectGuid, Seconds> _finders;
};

struct PandariaTreasureNpc
{
    uint32 questId;
    uint32 itemId;
};

// Treasure NPC -> its tracking quest and the item it hands out. LoA's pandariaTreasuresMap.
std::unordered_map<uint32, PandariaTreasureNpc> const TreasureNpcs =
{
    { 64004, { 31284, 85973 } },    // Ghostly Pandaren Fisherman, Valley of the Four Winds
    { 64191, { 31292, 86079 } },    // Ghostly Pandaren Craftsman, Valley of the Four Winds
    { 64272, { 31307, 86199 } },    // Jade Warrior Statue, The Jade Forest
    { 65552, { 31432, 86529 } },    // Glinting Rapana Whelk, Krasarang Wilds
    { 64227, { 31304, 86125 } }     // Frozen Trail Packer, Kun-Lai Summit
};

// 64004 Ghostly Pandaren Fisherman, 64191 Ghostly Pandaren Craftsman, 64272 Jade Warrior Statue and the others above -
// the Pandaria treasure NPCs: one gossip option hands out the item once per character.
class npc_pandaria_treasures : public CreatureScript
{
public:
    npc_pandaria_treasures() : CreatureScript("npc_pandaria_treasures") { }

    static PandariaTreasureNpc const* GetTreasure(Player const* player, Creature const* creature)
    {
        auto const itr = TreasureNpcs.find(creature->GetEntry());
        if (itr == TreasureNpcs.end())
            return nullptr;

        PandariaTreasureNpc const& treasure = itr->second;
        if (!sObjectMgr->GetQuestTemplate(treasure.questId) || !sObjectMgr->GetItemTemplate(treasure.itemId))
            return nullptr;

        return player->GetQuestRewardStatus(treasure.questId) ? nullptr : &treasure;
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        ClearGossipMenuFor(player);

        if (GetTreasure(player, creature))
            AddGossipItemFor(player, creature->GetGossipMenuId(), 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        SendGossipMenuFor(player, player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override
    {
        if (sender != GOSSIP_SENDER_MAIN || action != GOSSIP_ACTION_INFO_DEF + 1)
            return false;

        CloseGossipMenuFor(player);

        PandariaTreasureNpc const* treasure = GetTreasure(player, creature);
        if (!treasure)
            return true;

        // DC: LoA rewarded the quest first and then added the item, so a full bag lost the treasure for good. It also
        // despawned the NPC for everyone. AddItem tells the player when the bag is full.
        if (!player->AddItem(treasure->itemId, 1))
            return true;

        if (Quest const* quest = sObjectMgr->GetQuestTemplate(treasure->questId))
            player->RewardQuest(quest, 0, creature, false);

        return true;
    }
};
}

void AddSC_dc_pandaria_treasures()
{
    using namespace DCPandaria;

    RegisterGameObjectAI(go_pandaria_rare_chests);
    new npc_pandaria_treasures();
}
