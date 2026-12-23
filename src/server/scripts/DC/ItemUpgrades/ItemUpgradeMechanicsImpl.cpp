/*
* Phase 4A: Item Upgrade Mechanics Implementation
*
* This file implements the core item upgrade mechanics:
* - Stat scaling based on tier and level
* - Item level calculations
* - Startup: removes upgrade rows of items that no longer exist, then loads the upgrade data
*
* Date: November 4, 2025
*/

#include "ItemUpgradeMechanics.h"
#include "ItemUpgradeManager.h"
#include "DC/CrossSystem/SeasonResolver.h"
#include "DC/CrossSystem/CrossSystemDbSchema.h"
#include "ScriptMgr.h"
#include "Item.h"
#include "Player.h"
#include "DatabaseEnv.h"
#include "WorldSession.h"
#include "StringFormat.h"
#include "Log.h"
#include "Timer.h"
#include <algorithm>
#include <cmath>
#include <sstream>

namespace
{
    uint8 ResolveMaxUpgradeLevel(uint8 tier_id)
    {
        if (auto* mgr = DarkChaos::ItemUpgrade::GetUpgradeManager())
            if (DarkChaos::ItemUpgrade::TierDefinition const* def = mgr->GetTierDefinition(tier_id))
                if (def->max_upgrade_level > 0)
                    return def->max_upgrade_level;

        // Tier not found in dc_item_upgrade_tiers → treat as not upgradeable.
        return 0;
    }

    float ResolveStatMultiplierCap(uint8 tier_id)
    {
        if (auto* mgr = DarkChaos::ItemUpgrade::GetUpgradeManager())
            if (DarkChaos::ItemUpgrade::TierDefinition const* def = mgr->GetTierDefinition(tier_id))
                if (def->stat_multiplier_max > DarkChaos::ItemUpgrade::STAT_MULTIPLIER_BASE)
                    return def->stat_multiplier_max;

        // Tier not found → no stat bonus.
        return DarkChaos::ItemUpgrade::STAT_MULTIPLIER_BASE;
    }
}

using namespace DarkChaos::ItemUpgrade;

// ========== StatScalingCalculator Implementation ==========

float StatScalingCalculator::GetFinalMultiplier(uint8 upgrade_level, uint8 tier_id)
{
    if (upgrade_level == 0)
        return STAT_MULTIPLIER_BASE;

    uint8 maxLevel = ResolveMaxUpgradeLevel(tier_id);
    if (maxLevel == 0)
        return STAT_MULTIPLIER_BASE;

    uint8 clampedLevel = upgrade_level;
    if (clampedLevel > maxLevel)
        clampedLevel = maxLevel;

    float maxMultiplier = ResolveStatMultiplierCap(tier_id);
    if (maxMultiplier <= STAT_MULTIPLIER_BASE)
        return STAT_MULTIPLIER_BASE;

    float progress = static_cast<float>(clampedLevel) /
        static_cast<float>(maxLevel);
    return STAT_MULTIPLIER_BASE +
        progress * (maxMultiplier - STAT_MULTIPLIER_BASE);
}

// ========== ItemLevelCalculator Implementation ==========

uint16 ItemLevelCalculator::GetItemLevelBonus(uint8 upgrade_level, uint8 tier_id)
{
    // Sum of dc_item_upgrade_costs.ilvl_increase, the one source of truth for
    // upgraded item levels (UpgradeManagerImpl::GetIlvlIncrease).
    //
    // This used to be a third hard-coded copy of that data -- { 1, 1, 0, 2, 2.5 }
    // per level for tiers 1-5, returning 0 for any other tier. It disagreed with
    // the table for the Hyjal tiers (3 and 2 per level there) the same way the
    // addon's copy did, so the item-info response, the `.upgrade` command and the
    // tooltip could each report a different item level for the same item.
    UpgradeManager* mgr = GetUpgradeManager();
    if (!mgr)
        return 0;

    // uint32 counter on purpose: a uint8 one never exceeds upgrade_level == 255
    // and would spin forever.
    uint32 total_bonus = 0;
    for (uint32 level = 1; level <= upgrade_level; ++level)
        total_bonus += mgr->GetIlvlIncrease(tier_id, static_cast<uint8>(level));

    return static_cast<uint16>(std::min<uint32>(total_bonus, 0xFFFFu));
}

uint16 ItemLevelCalculator::GetUpgradedItemLevel(uint16 base_ilvl, uint8 upgrade_level, uint8 tier_id)
{
    uint16 bonus = GetItemLevelBonus(upgrade_level, tier_id);
    return base_ilvl + bonus;
}

std::string ItemLevelCalculator::GetItemLevelDisplay(uint16 base_ilvl, uint16 current_ilvl)
{
    std::ostringstream oss;
    oss << current_ilvl;

    if (current_ilvl > base_ilvl)
    {
        uint16 bonus = current_ilvl - base_ilvl;
        oss << "|cff00ff00 +" << static_cast<int>(bonus) << "|r";
    }

    return oss.str();
}

// (Do not define a global GetUpgradeManager here; use DarkChaos::ItemUpgrade::GetUpgradeManager())

namespace
{
    // Rows keyed by the item's guid. Nothing deletes them when the item is destroyed, and item guids are given
    // out again: the generator starts at the highest guid left in item_instance. After a crash a new item could
    // therefore meet the row of a lost one and start out upgraded.
    //
    // Only safe before players log in: an upgrade row is written at once, a new item with the character's next
    // save, so while the server runs a row without an item_instance row may belong to a real item. For the same
    // reason it blocks instead of being queued.
    void DeleteRowsOfMissingItems()
    {
        static constexpr char const* ItemTables[] =
        {
            ITEM_UPGRADES_TABLE,
            "dc_heirloom_upgrades",
            "dc_item_random_enchant_rerolls"
        };

        for (char const* table : ItemTables)
            if (DC::DbSchema::CharacterTableExists(table))
                CharacterDatabase.DirectExecute(
                    "DELETE u FROM `{}` u LEFT JOIN item_instance i ON i.guid = u.item_guid WHERE i.guid IS NULL",
                    table);
    }

    class ItemUpgradeInitWorldScript : public WorldScript
    {
    public:
        ItemUpgradeInitWorldScript() : WorldScript("ItemUpgradeInitWorldScript") {}

        void OnStartup() override
        {
            uint32 const cleanupStart = getMSTime();
            DeleteRowsOfMissingItems();
            LOG_INFO("scripts.dc", "ItemUpgrade: removed upgrade rows of missing items in {} ms",
                GetMSTimeDiffToNow(cleanupStart));

            uint32 season = DarkChaos::ItemUpgrade::GetCurrentSeasonId();
            if (UpgradeManager* mgr = DarkChaos::ItemUpgrade::GetUpgradeManager())
                mgr->LoadUpgradeData(season);
        }
    };
}

// Registration function to ensure this file is linked
void AddSC_ItemUpgradeMechanicsImpl()
{
    // This function exists solely to force the linker to include this compilation unit.
    // The static functions (StatScalingCalculator, ItemLevelCalculator) are used by other modules.

    new ItemUpgradeInitWorldScript();
}
