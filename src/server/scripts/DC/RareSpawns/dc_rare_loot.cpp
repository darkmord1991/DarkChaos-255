/*
 * Dark Chaos - the loot of a rare, once per character and respawn time over all layers of a map
 *
 * Every layer (MapLayer.h) has its own rares. Without a rule, whoever changes the layer could loot the same rare up to
 * four times in one respawn time. So the first corpse of a rare that gives a character something is kept in memory,
 * and until its respawn time is over, the corpses of the same rare in OTHER layers give this character nothing. Kill
 * credit, experience and quest items stay.
 *
 *   respawn time   Creature::GetRespawnTime() of the corpse at that moment: the core sets it when the creature dies, to
 *                  death + spawntimesecs (shortened by the dynamic respawn of a full zone) + the time the body stays.
 *                  Of a pooled rare it is that of the spawn point where it died.
 *   same rare      the same creature_template entry, because pooled rares come back at another spawn point
 *   one layer      nothing changes. A map that cannot have layers is never looked at, and a corpse never blocks
 *                  another one of its own layer.
 *   bots           are left out. They change the layer only to make room, and one that may not open a corpse would
 *                  stand before it until it is gone.
 *
 * Like the loot lock of the world bosses (CrossSystemScripts.cpp), it uses the two loot hooks. The one for single items
 * keeps the character out of rolls and master loot. The other one keeps the corpse closed and hands out the quest items
 * instead, because the first cannot tell them from the rest.
 *
 * The rest of the group must not suffer from it: a locked master looter may open the corpse to give its items to the
 * others, and a locked member whose turn it is loses the turn when the rare dies.
 */

#include "dc_rare_loot.h"
#include "Chat.h"
#include "Creature.h"
#include "GameTime.h"
#include "Group.h"
#include "LootMgr.h"
#include "Map.h"
#include "MapLayerMgr.h"
#include "MapThread.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SharedDefines.h"
#include "StringFormat.h"
#include "WorldSession.h"
#include <algorithm>
#include <map>
#include <mutex>
#include <utility>

namespace DarkChaos::RareLoot
{
namespace
{
struct Claimed
{
    uint32 layer = 0;
    time_t until = 0;
};

// By player and creature_template entry. Maps are updated in parallel, and a player may change between them.
std::mutex ClaimsLock;
std::map<std::pair<ObjectGuid, uint32>, Claimed> Claims;    // thread-ok: guarded by ClaimsLock

// This thread hands out quest items now, so the check of single items lets them pass.
thread_local bool GivesQuestItems = false;

bool IsRare(uint32 entry)
{
    CreatureTemplate const* info = sObjectMgr->GetCreatureTemplate(entry);
    return info && (info->rank == CREATURE_ELITE_RARE || info->rank == CREATURE_ELITE_RAREELITE);
}

// The cheap questions first: the hooks below ask for every item of every loot.
bool HasRule(Player const* player, uint32 entry)
{
    return player && player->IsInWorld() && !player->GetSession()->IsBot() &&
        sMapLayerMgr->GetMaxLayers(player->GetMapId()) > 1 && IsRare(entry);
}

// Seconds until the player may loot this rare of this layer, or 0
time_t GetTimeLeft(Player const* player, uint32 entry)
{
    std::lock_guard<std::mutex> guard(ClaimsLock);
    auto const itr = Claims.find({ player->GetGUID(), entry });
    if (itr == Claims.end() || itr->second.layer == player->GetMap()->GetLayer())
        return 0;

    time_t const now = GameTime::GetGameTime().count();
    return itr->second.until > now ? itr->second.until - now : 0;
}

// The corpse if the player may not loot it. Not for picking the pocket of a living rare and not for its skin. The core
// also asks for group members on other maps, who cannot be at this corpse.
Creature* GetLockedCorpse(Player const* player, ObjectGuid source)
{
    if (!source.IsCreatureOrVehicle() || !player || !MapThread::MayReadObjects(player->FindMap()) ||
        !HasRule(player, source.GetEntry()) || !GetTimeLeft(player, source.GetEntry()))
        return nullptr;

    Creature* rare = player->GetMap()->GetCreature(source);
    return rare && !rare->IsAlive() && rare->loot.loot_type != LOOT_SKINNING ? rare : nullptr;
}

// What the character needs for a quest and has not taken yet. The core listed it when the rare died.
void GiveQuestItems(Player* player, Creature* rare)
{
    Loot& loot = rare->loot;
    auto const itr = loot.GetPlayerQuestItems().find(player->GetGUID());
    if (itr == loot.GetPlayerQuestItems().end())
        return;

    ObjectGuid const window = player->GetLootGUID();
    player->SetLootGUID(rare->GetGUID());                   // StoreLootItem and its hooks ask where the item is from
    GivesQuestItems = true;
    for (std::size_t i = 0; i < itr->second->size(); ++i)
    {
        QuestItem const& listed = itr->second->at(i);
        LootItem const& item = loot.quest_items[listed.index];
        if (listed.is_looted || item.is_looted || !player->HasQuestForItem(item.itemid))
            continue;

        InventoryResult result = EQUIP_ERR_OK;              // full bags: the core says so, and the item stays
        player->StoreLootItem(uint8(loot.items.size() + i), &loot, result);
    }
    GivesQuestItems = false;
    player->SetLootGUID(window);
}

// Somebody else could get these items only from this player.
bool MustGiveToOthers(Player const* player, Creature const* rare)
{
    Group const* group = rare->GetLootRecipientGroup();
    return group && group == player->GetGroup() && group->GetLootMethod() == MASTER_LOOT &&
        group->GetMasterLooterGuid() == player->GetGUID() &&
        std::ranges::any_of(rare->loot.items, [](LootItem const& item) { return item.is_blocked && !item.is_looted; });
}

class rare_loot_check : public GlobalScript
{
public:
    rare_loot_check() : GlobalScript("dc_rare_loot_check",
        { GLOBALHOOK_ON_ALLOWED_FOR_PLAYER_LOOT_CHECK, GLOBALHOOK_ON_ALLOWED_TO_LOOT_CONTAINER_CHECK }) { }

    // For each item and member of a group: silent. True keeps the item from the player.
    bool OnAllowedForPlayerLootCheck(Player const* player, ObjectGuid source) override
    {
        return !GivesQuestItems && GetLockedCorpse(player, source);
    }

    // Once when a corpse is opened. True keeps it closed. An open one still keeps every item from a locked player.
    bool OnAllowedToLootContainerCheck(Player const* player, ObjectGuid source) override
    {
        Creature* rare = GetLockedCorpse(player, source);
        if (!rare)
            return false;

        bool const givesToOthers = MustGiveToOthers(player, rare);
        ChatHandler(player->GetSession()).SendSysMessage(Acore::StringFormat("You have already looted {} in another "
            "layer. You can loot it again in {} min.{}", rare->GetName(), GetTimeLeft(player, rare->GetEntry()) /
                MINUTE + 1, givesToOthers ? " Until then you can only give its items to others." : ""));

        // The hook is asked by Player::SendLoot of this very player.
        GiveQuestItems(const_cast<Player*>(player), rare);
        return !givesToOthers;
    }
};

class rare_loot_player : public PlayerScript
{
public:
    rare_loot_player() : PlayerScript("dc_rare_loot_player", { PLAYERHOOK_ON_BEFORE_SEND_LOOT, PLAYERHOOK_ON_LOOT_ITEM,
        PLAYERHOOK_ON_STORE_NEW_ITEM, PLAYERHOOK_ON_GROUP_ROLL_REWARD_ITEM }) { }

    // The corpse opens: that is enough, whether something is taken or not.
    void OnPlayerBeforeSendLoot(Player* player, ObjectGuid source, Loot* /*loot*/) override
    {
        ClaimCorpse(player, source);
    }

    void OnPlayerLootItem(Player* player, Item* /*item*/, uint32 /*count*/, ObjectGuid source) override
    {
        if (!GivesQuestItems)
            ClaimCorpse(player, source);
    }

    // What a master looter gives to somebody who has not opened the corpse. This hook does not say where the item is
    // from, but the master looter has the corpse open, and the item is marked as looted only afterwards.
    void OnPlayerStoreNewItem(Player* player, Item* item, uint32 /*count*/) override
    {
        Group const* group = player->GetGroup();
        if (!item || !group || group->GetLootMethod() != MASTER_LOOT || !player->IsInWorld() ||
            group->GetMasterLooterGuid() == player->GetGUID() || player->GetSession()->IsBot())
            return;

        Player const* master = ObjectAccessor::GetPlayer(*player, group->GetMasterLooterGuid());
        if (!master || !master->GetLootGUID().IsCreatureOrVehicle() ||
            !HasRule(player, master->GetLootGUID().GetEntry()))
            return;

        Creature const* rare = player->GetMap()->GetCreature(master->GetLootGUID());
        if (rare && std::ranges::any_of(rare->loot.items, [item](LootItem const& listed)
            { return listed.is_blocked && !listed.is_looted && listed.itemid == item->GetEntry(); }))
            ClaimCorpse(player, rare->GetGUID());
    }

    void OnPlayerGroupRollRewardItem(Player* player, Item* /*item*/, uint32 /*count*/, RollVote /*vote*/,
        Roll* roll) override
    {
        if (Loot const* loot = roll ? roll->getLoot() : nullptr)
            ClaimCorpse(player, loot->sourceWorldObjectGUID);
    }

private:
    static void ClaimCorpse(Player* player, ObjectGuid source)
    {
        if (!source.IsCreatureOrVehicle() || !HasRule(player, source.GetEntry()))
            return;

        Creature const* rare = player->GetMap()->GetCreature(source);
        if (rare && !rare->IsAlive() && rare->loot.loot_type != LOOT_SKINNING)
            Claim(player, rare);
    }
};

class rare_loot_turn : public UnitScript
{
public:
    rare_loot_turn() : UnitScript("dc_rare_loot_turn", true, { UNITHOOK_ON_UNIT_DEATH }) { }

    // The core keeps the lesser items for the member whose turn it is until that player closes the corpse. One who may
    // not open it would keep them from everybody.
    void OnUnitDeath(Unit* unit, Unit* /*killer*/) override
    {
        Creature* rare = unit->ToCreature();
        if (!rare || !rare->loot.roundRobinPlayer || !IsRare(rare->GetEntry()))
            return;

        Player* player = ObjectAccessor::GetPlayer(*rare, rare->loot.roundRobinPlayer);
        if (!player || !IsLocked(player, rare))
            return;

        rare->loot.roundRobinPlayer.Clear();
        if (Group* group = player->GetGroup())
            group->SendLooter(rare, nullptr);
        rare->ForceValuesUpdateAtIndex(UNIT_DYNAMIC_FLAGS);
    }
};
}

bool IsLocked(Player const* player, Creature const* rare)
{
    return rare && GetLockedCorpse(player, rare->GetGUID());
}

bool Claim(Player* player, Creature const* rare)
{
    if (!rare || !HasRule(player, rare->GetEntry()) || !player->IsInMap(rare))
        return true;

    time_t const now = GameTime::GetGameTime().count();
    uint32 const layer = rare->GetMap()->GetLayer();

    std::lock_guard<std::mutex> guard(ClaimsLock);
    std::erase_if(Claims, [now](auto const& claim) { return claim.second.until <= now; });

    Claimed& claimed = Claims[{ player->GetGUID(), rare->GetEntry() }];
    if (claimed.until > now && claimed.layer != layer)
        return false;

    claimed.layer = layer;
    claimed.until = rare->GetRespawnTime();
    return true;
}
}

void AddSC_dc_rare_loot()
{
    using namespace DarkChaos::RareLoot;
    new rare_loot_check();
    new rare_loot_player();
    new rare_loot_turn();
}
