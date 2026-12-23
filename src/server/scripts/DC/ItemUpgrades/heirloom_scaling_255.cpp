/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>
 * Released under GNU AGPL v3 License
 */

#include "ScriptMgr.h"
#include "Player.h"
#include "Item.h"
#include "Bag.h"
#include "SharedDefines.h"
#include "DBCStores.h"
#include "DBCStructure.h"
#include "DatabaseEnv.h"
#include "Chat.h"
#include "HeirloomItemLevel.h"
#include "ItemUpgradeManager.h"
#include "ItemUpgradeUIHelpers.h"
#include "Log.h"

#include <vector>

/*
 * Heirloom Scaling Extension to Level 255
 *
 * This script extends heirloom item scaling beyond the default DBC cap (level 80)
 * up to level 255 for custom high-level servers.
 *
 * IMPORTANT: For Tier 3 Heirloom Upgrade System Integration:
 * - Primary stats (STR/AGI/INT/STA/SPI) scale with player level (handled here)
 * - Secondary stats (Crit/Haste/Hit/Expertise/ArmorPen) scale with upgrade level (handled by upgrade system)
 * - The template item level never changes; tooltips show the item level the scaled
 *   stats are worth at the owner's level (HeirloomItemLevel.h)
 * - Upgrade system adds secondary stats via permanent enchantments
 *
 * Features:
 * - Scales heirloom armor/weapons PRIMARY stats (Strength, Stamina, etc.) with player level
 * - Scales heirloom weapon DPS beyond the last available ScalingStatValues row
 * - Scales heirloom bag slots (containers get more slots at higher levels)
 * - Respects upgrade system for secondary stat bonuses
 *
 * How it works:
 * - Uses the nearest available ScalingStatValues row as a baseline
 * - Extrapolates scaling with a gentle progressive curve when player level exceeds that baseline
 * - Maintains proper stat scaling ratios while extending the level range
 * - For bags: increases ContainerSlots based on player level
 */

namespace {
    constexpr uint32 HEIRLOOM_SHIRT_ITEM      = 300365; // Heirloom Adventurer's Shirt (quest reward)
    constexpr float HEIRLOOM_MAX_SCALING_BOOST = 4.0f;
    constexpr float HEIRLOOM_PROGRESSIVE_CURVE = 0.08f;

    // Heirloom bag slot growth is tiered items, not a live-growing field: the 3.3.5
    // client's bag window (and its tooltip) read a container's slot count from the
    // static per-itemID item-info cache, not the live per-instance object field, so
    // resizing an existing bag in place never renders more slots client-side even
    // though the server-side field updates correctly (confirmed against the client's
    // own tooltip code and independently by TrinityCore devs - "the slots are quite
    // hardcoded", https://talk.trinitycore.org/t/how-to-get-larger-bags/30730). Each
    // tier below is a real, separate item_template row; leveling up swaps the
    // equipped bag for the next tier via UpgradeHeirloomBagIfNeeded.
    struct HeirloomBagTier
    {
        uint32 entry;
        uint32 slots;
        uint32 minLevel;
    };

    constexpr HeirloomBagTier HEIRLOOM_BAG_TIERS[] = {
        { 300366, 16,   1 },
        { 302607, 20,  26 },
        { 302608, 24,  51 },
        { 302609, 28,  76 },
        { 302610, 32, 101 },
        { 302611, 36, 126 },
    };
    constexpr size_t HEIRLOOM_BAG_TIER_COUNT = sizeof(HEIRLOOM_BAG_TIERS) / sizeof(HEIRLOOM_BAG_TIERS[0]);

    int32 FindHeirloomBagTierIndex(uint32 itemEntry)
    {
        for (size_t i = 0; i < HEIRLOOM_BAG_TIER_COUNT; ++i)
            if (HEIRLOOM_BAG_TIERS[i].entry == itemEntry)
                return static_cast<int32>(i);

        return -1;
    }

    int32 DesiredHeirloomBagTierIndex(uint32 playerLevel)
    {
        int32 tier = 0;
        for (size_t i = 0; i < HEIRLOOM_BAG_TIER_COUNT; ++i)
            if (playerLevel >= HEIRLOOM_BAG_TIERS[i].minLevel)
                tier = static_cast<int32>(i);

        return tier;
    }

    // Swaps an equipped heirloom bag for the next tier once the owner's level
    // qualifies. Only call this from contexts outside the item-equip call stack
    // (OnPlayerLevelChanged, OnPlayerLogin) - it destroys and recreates the item,
    // and Player::EquipItem() still holds/returns its own pItem pointer to its
    // caller right after firing OnPlayerEquip, so destroying that same item from
    // inside OnPlayerEquip would hand the engine a dangling pointer.
    //
    // Contents are relocated via the same CanStoreItem/StoreItem path every other
    // item move uses (not manual Bag::StoreItem surgery). The free slots elsewhere are
    // counted first, so a player with nowhere else to put their stuff just skips the
    // upgrade; it retries next trigger.
    void UpgradeHeirloomBagIfNeeded(Player* player, Bag* bag)
    {
        if (!player || !bag)
            return;

        int32 const currentTier = FindHeirloomBagTierIndex(bag->GetEntry());
        if (currentTier < 0)
            return;

        int32 const desiredTier = DesiredHeirloomBagTierIndex(player->GetLevel());
        if (desiredTier <= currentTier)
            return;

        uint8 const bagSlot = bag->GetSlot();
        if (bagSlot < INVENTORY_SLOT_BAG_START || bagSlot >= INVENTORY_SLOT_BAG_END)
            return; // equipped bag-bar slots only, never bank

        std::vector<Item*> contents;
        for (uint32 i = 0; i < bag->GetBagSize(); ++i)
            if (Item* contained = bag->GetItemByPos(static_cast<uint8>(i)))
                contents.push_back(contained);

        // The backpack and the other normal bags, named one by one: a search over all bags
        // (NULL_BAG) also offers the slots of the bag being replaced, and an item stored
        // there again was destroyed together with it.
        std::vector<uint8> targetBags = { INVENTORY_SLOT_BAG_0 };
        uint32 freeSlots = 0;
        for (uint8 slot = INVENTORY_SLOT_ITEM_START; slot < INVENTORY_SLOT_ITEM_END; ++slot)
            if (!player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot))
                ++freeSlots;

        for (uint8 slot = INVENTORY_SLOT_BAG_START; slot < INVENTORY_SLOT_BAG_END; ++slot)
        {
            Bag* other = player->GetBagByPos(slot);
            if (!other || other == bag)
                continue;

            ItemTemplate const* otherProto = other->GetTemplate();
            if (otherProto->Class != ITEM_CLASS_CONTAINER || otherProto->SubClass != ITEM_SUBCLASS_CONTAINER)
                continue;

            targetBags.push_back(slot);
            freeSlots += other->GetFreeSlots();
        }

        if (freeSlots < contents.size())
            return;

        for (Item* item : contents)
        {
            for (uint8 targetBag : targetBags)
            {
                ItemPosCountVec dest;
                if (player->CanStoreItem(targetBag, NULL_SLOT, dest, item, false) != EQUIP_ERR_OK)
                    continue;

                player->RemoveItem(bagSlot, item->GetSlot(), true);
                player->StoreItem(dest, item, true);    // may merge and free the item
                break;
            }
        }

        // Destroying a bag destroys what is still in it.
        if (!bag->IsEmpty())
            return;

        HeirloomBagTier const& nextTier = HEIRLOOM_BAG_TIERS[desiredTier];
        player->DestroyItem(INVENTORY_SLOT_BAG_0, bagSlot, true);

        uint16 const pos = static_cast<uint16>((INVENTORY_SLOT_BAG_0 << 8) | bagSlot);
        if (Item* newBag = player->EquipNewItem(pos, nextTier.entry, true))
        {
            player->SendNewItem(newBag, 1, true, false);
            ChatHandler(player->GetSession()).PSendSysMessage(
                "|cffe6cc80[Heirloom]|r Your bag grew to {} slots!", nextTier.slots);
        }
    }

    // An upgraded scaling item is drawn from a server tooltip snapshot (stats, armor,
    // damage and item level at its owner's level) that the client caches per item
    // revision. Bump the revisions of everything the player carries that scales, so
    // the next hover redraws at the new level instead of the cached one.
    void InvalidateScalingItemTooltips(Player* player)
    {
        DarkChaos::ItemUpgrade::UpgradeManager* mgr = DarkChaos::ItemUpgrade::GetUpgradeManager();
        if (!mgr)
            return;

        auto const invalidate = [mgr](Item* item)
        {
            if (item && DarkChaos::ItemUpgrade::IsLevelScalingItem(item->GetTemplate()))
                mgr->InvalidateTooltipSnapshot(item->GetGUID().GetCounter());
        };

        auto const invalidateBag = [&](uint8 bagSlot)
        {
            if (Bag* bag = player->GetBagByPos(bagSlot))
                for (uint32 i = 0; i < bag->GetBagSize(); ++i)
                    invalidate(bag->GetItemByPos(static_cast<uint8>(i)));
        };

        for (uint8 slot = EQUIPMENT_SLOT_START; slot < INVENTORY_SLOT_ITEM_END; ++slot)
            invalidate(player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot));

        for (uint8 slot = INVENTORY_SLOT_BAG_START; slot < INVENTORY_SLOT_BAG_END; ++slot)
            invalidateBag(slot);

        for (uint8 slot = BANK_SLOT_ITEM_START; slot < BANK_SLOT_ITEM_END; ++slot)
            invalidate(player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot));

        for (uint8 slot = BANK_SLOT_BAG_START; slot < BANK_SLOT_BAG_END; ++slot)
            invalidateBag(slot);
    }

    uint32 GetNearestAvailableScalingLevel(uint32 requestedLevel)
    {
        if (requestedLevel == 0)
            return 0;

        uint32 level = requestedLevel;
        uint32 const rowCount = sScalingStatValuesStore.GetNumRows();
        if (rowCount == 0)
            return 0;

        if (level >= rowCount)
            level = rowCount - 1;

        for (; level > 0; --level)
            if (ScalingStatValuesEntry const* ssv = sScalingStatValuesStore.LookupEntry(level))
                return ssv->Level;

        return 0;
    }

    float GetHeirloomScalingBoost(Player* player, ItemTemplate const* proto)
    {
        if (!player || !proto)
            return 1.0f;

        if (proto->Quality != ITEM_QUALITY_HEIRLOOM || !proto->ScalingStatDistribution)
            return 1.0f;

        ScalingStatDistributionEntry const* ssd =
            sScalingStatDistributionStore.LookupEntry(proto->ScalingStatDistribution);
        if (!ssd)
            return 1.0f;

        uint32 requestedLevel = player->GetLevel();
        if (requestedLevel > ssd->MaxLevel)
            requestedLevel = ssd->MaxLevel;

        uint32 referenceLevel = GetNearestAvailableScalingLevel(requestedLevel);
        if (referenceLevel == 0 || player->GetLevel() <= referenceLevel)
            return 1.0f;

        float normalizedDelta =
            float(player->GetLevel() - referenceLevel) / float(referenceLevel);
        float scalingBoost =
            1.0f + normalizedDelta + HEIRLOOM_PROGRESSIVE_CURVE * normalizedDelta * normalizedDelta;
        if (scalingBoost > HEIRLOOM_MAX_SCALING_BOOST)
            scalingBoost = HEIRLOOM_MAX_SCALING_BOOST;

        return scalingBoost;
    }

    // Heirlooms upgraded before the stat package moved out of the permanent-enchant
    // slot (UI::HEIRLOOM_PACKAGE_SLOT) carry it there until they pass here: at login for
    // everything the character holds, and on arrival for items from mail, trade or the
    // guild bank.
    uint32 MoveHeirloomPackages(Player* player)
    {
        uint32 moved = 0;
        auto const visit = [&](Item* item)
        {
            if (DarkChaos::ItemUpgrade::UI::MoveHeirloomPackage(player, item))
                ++moved;
        };
        auto const visitBag = [&](uint8 bagSlot)
        {
            if (Bag* bag = player->GetBagByPos(bagSlot))
                for (uint32 i = 0; i < bag->GetBagSize(); ++i)
                    visit(bag->GetItemByPos(uint8(i)));
        };

        for (uint8 slot = EQUIPMENT_SLOT_START; slot < INVENTORY_SLOT_ITEM_END; ++slot)
            visit(player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot));
        for (uint8 slot = BANK_SLOT_ITEM_START; slot < BANK_SLOT_ITEM_END; ++slot)
            visit(player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot));
        for (uint8 slot = INVENTORY_SLOT_BAG_START; slot < INVENTORY_SLOT_BAG_END; ++slot)
            visitBag(slot);
        for (uint8 slot = BANK_SLOT_BAG_START; slot < BANK_SLOT_BAG_END; ++slot)
            visitBag(slot);

        return moved;
    }
}

class heirloom_scaling_255 : public PlayerScript
{
public:
    heirloom_scaling_255() : PlayerScript("heirloom_scaling_255",
    {
        PLAYERHOOK_CAN_USE_ITEM, PLAYERHOOK_ON_APPLY_WEAPON_DAMAGE, PLAYERHOOK_ON_CUSTOM_SCALING_STAT_VALUE,
        PLAYERHOOK_ON_LEVEL_CHANGED, PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_QUEST_REWARD_ITEM,
        PLAYERHOOK_ON_AFTER_MOVE_ITEM_TO_INVENTORY
    }) { }

    // Hook during stat calculation to extend heirloom scaling past the last
    // available ScalingStatValues.dbc row.
    void OnPlayerCustomScalingStatValue(Player* player, ItemTemplate const* proto, uint32& statType, int32& val,
                                       uint8 itemProtoStatNumber, uint32 ScalingStatValue, ScalingStatValuesEntry const* ssv) override
    {
        if (!player || !proto || !ssv)
            return;

        // Only process heirloom items
        if (proto->Quality != ITEM_QUALITY_HEIRLOOM)
            return;

        if (!proto->ScalingStatDistribution || !ScalingStatValue)
            return;

        float scalingBoost = GetHeirloomScalingBoost(player, proto);
        if (scalingBoost <= 1.0f)
            return;

        ScalingStatDistributionEntry const* ssd = proto->ScalingStatDistribution ?
            sScalingStatDistributionStore.LookupEntry(proto->ScalingStatDistribution) : nullptr;

        if (!ssd)
            return;

        if (ssd->StatMod[itemProtoStatNumber] >= 0)
        {
            statType = ssd->StatMod[itemProtoStatNumber];
            val = int32(float(val) * scalingBoost);
        }
    }

    void OnPlayerApplyWeaponDamage(Player* player, uint8 /*slot*/, ItemTemplate const* proto,
        float& minDamage, float& maxDamage, uint8 /*damageIndex*/) override
    {
        float scalingBoost = GetHeirloomScalingBoost(player, proto);
        if (scalingBoost <= 1.0f)
            return;

        minDamage *= scalingBoost;
        maxDamage *= scalingBoost;
    }

    // Hook to bypass level requirements for heirloom items
    // Allows heirlooms to be equipped at any level up to 255
    bool OnPlayerCanUseItem(Player* player, ItemTemplate const* proto, InventoryResult& result) override
    {
        if (!player || !proto)
            return true;

        // Only modify behavior for heirloom items
        if (proto->Quality != ITEM_QUALITY_HEIRLOOM)
            return true;

        // Override EQUIP_ERR_CANT_EQUIP_LEVEL_I errors (RequiredLevel check)
        // The MaxLevel check in PlayerStorage.cpp:1859 has been patched to skip heirlooms
        if (result == EQUIP_ERR_CANT_EQUIP_LEVEL_I)
        {
            result = EQUIP_ERR_OK;
        }

        return true;
    }

    // Equipped heirloom bags only (never bank) - swaps each to the tier matching the
    // player's new level. Safe here (unlike OnPlayerEquip): this isn't nested inside
    // Player::EquipItem()'s own call stack, so destroying/recreating the item can't
    // hand back a dangling pointer to anything still using it.
    void OnPlayerLevelChanged(Player* player, uint8 /*oldLevel*/) override
    {
        if (!player)
            return;

        for (uint8 slot = INVENTORY_SLOT_BAG_START; slot < INVENTORY_SLOT_BAG_END; ++slot)
            if (Bag* bag = player->GetBagByPos(slot))
                UpgradeHeirloomBagIfNeeded(player, bag);

        InvalidateScalingItemTooltips(player);
    }

    // Catches the case where a bag was granted (or last logged out) below the tier
    // its owner's current level now qualifies for.
    void OnPlayerLogin(Player* player) override
    {
        if (!player)
            return;

        for (uint8 slot = INVENTORY_SLOT_BAG_START; slot < INVENTORY_SLOT_BAG_END; ++slot)
            if (Bag* bag = player->GetBagByPos(slot))
                UpgradeHeirloomBagIfNeeded(player, bag);

        if (uint32 const moved = MoveHeirloomPackages(player))
            LOG_INFO("scripts.dc", "Heirlooms: moved {} stat package(s) of {} out of the permanent-enchant slot",
                moved, player->GetGUID().ToString());
    }

    // Mail, trade and the guild bank all store through Player::MoveItemToInventory.
    void OnPlayerAfterMoveItemToInventory(Player* player, Item* item, bool /*update*/) override
    {
        if (player && item)
            DarkChaos::ItemUpgrade::UI::MoveHeirloomPackage(player, item);
    }

    // Auto-equip the Heirloom Adventurer's Shirt into the (empty) shirt slot when a
    // quest awards it, so the player wears it immediately without opening their bags.
    void OnPlayerQuestRewardItem(Player* player, Item* item, uint32 /*count*/) override
    {
        if (!player || !item || item->GetEntry() != HEIRLOOM_SHIRT_ITEM)
            return;

        uint16 dest;
        // swap=false makes CanEquipItem fail if the shirt slot is already occupied,
        // so we never displace a shirt the player is intentionally wearing.
        if (player->CanEquipItem(NULL_SLOT, dest, item, false) != EQUIP_ERR_OK)
            return;

        player->RemoveItem(item->GetBagSlot(), item->GetSlot(), true);
        player->EquipItem(dest, item, true);
    }
};

void AddSC_heirloom_scaling_255()
{
    new heirloom_scaling_255();
}
