/*
 * DarkChaos Item Upgrade - Enhanced NPC UI Helpers
 *
 * This header provides utility functions for creating beautiful,
 * informative gossip menus with progress bars, transaction history,
 * and professional formatting.
 *
 * Phase 3C.3 Enhancement
 * Author: DarkChaos Development Team
 * Date: November 4, 2025
 */

#ifndef DARKCHAOS_ITEMUPGRADE_UI_HELPERS_H
#define DARKCHAOS_ITEMUPGRADE_UI_HELPERS_H

#include "Common.h"
#include "DBCStores.h"
#include "DC/ItemUpgrades/ItemUpgradeManager.h"
#include "Item.h"
#include "Player.h"
#include <sstream>
#include <iomanip>
#include <string>
#include <map>
#include <mutex>
#include <utility>
#include "DatabaseEnv.h"

namespace DarkChaos
{
    namespace ItemUpgrade
    {
        namespace UI
        {
            // =====================================================================
            // HEIRLOOM CONSTANTS
            // =====================================================================
            constexpr uint32 HEIRLOOM_MAX_PACKAGE_ID = 12;
            constexpr uint32 HEIRLOOM_MAX_LEVEL = 15;  // stat-package budget table has 15 entries; per-item max comes from the tier definition
            constexpr uint32 HEIRLOOM_ENCHANT_BASE_ID = 900000;
            // Frontier Heirlooms (tier 10, 5-level zone drops) use a separate enchant
            // range so their budget is independent of the shirt's 1–15 scale.
            constexpr uint32 FRONTIER_HEIRLOOM_ENCHANT_BASE_ID = 920000;

            // =====================================================================
            // COLOR CODES FOR WoW CHAT
            // =====================================================================

            static constexpr char const* COLOR_TITLE     = "|cff99ccff";  // Cyan (titles)
            static constexpr char const* COLOR_POSITIVE  = "|cff00ff00";  // Green (positive)
            static constexpr char const* COLOR_NEGATIVE  = "|cffff0000";  // Red (negative)
            static constexpr char const* COLOR_NEUTRAL   = "|cffffffff";  // White (neutral)
            static constexpr char const* COLOR_GOLD      = "|cffd0ad00";  // Gold (currency)
            static constexpr char const* COLOR_WARNING   = "|cffff8000";  // Orange (warning)
            static constexpr char const* COLOR_RESET     = "|r";

            // =====================================================================
            // PROGRESS BAR VISUALIZATION
            // =====================================================================

            /**
             * Creates a visual progress bar for displaying token progress
             * @param current Current token amount
             * @param maximum Maximum token amount (weekly cap)
             * @param barLength Length of progress bar (default 20 characters)
             * @return Formatted progress bar string
             */
            inline std::string CreateProgressBar(uint32 current, uint32 maximum, uint32 barLength = 20)
            {
                if (maximum == 0) return "[ERROR: Zero maximum]";

                float percentage = (float)current / (float)maximum;
                uint32 filledBars = (uint32)(barLength * percentage);
                uint32 emptyBars = barLength - filledBars;

                std::ostringstream ss;
                ss << "[";

                // Filled portion
                for (uint32 i = 0; i < filledBars; ++i)
                    ss << COLOR_POSITIVE << "█" << COLOR_RESET;

                // Empty portion
                for (uint32 i = 0; i < emptyBars; ++i)
                    ss << COLOR_NEGATIVE << "░" << COLOR_RESET;

                ss << "] " << std::setw(3) << (int)(percentage * 100) << "%";

                return ss.str();
            }

            /**
             * Creates a weekly progress display
             * @param earned Tokens earned this week
             * @param cap Weekly cap (default 500)
             * @return Formatted weekly progress string
             */
            inline std::string CreateWeeklyProgressDisplay(uint32 earned, uint32 cap = 500)
            {
                std::ostringstream ss;
                ss << COLOR_TITLE << "Weekly Progress:" << COLOR_RESET << "\n";
                ss << COLOR_POSITIVE << earned << "/" << cap << COLOR_RESET << " tokens\n";
                ss << CreateProgressBar(earned, cap);
                return ss.str();
            }

            /**
             * Formats a currency amount with thousands separator
             * @param amount Currency amount
             * @return Formatted string with commas
             */
            inline std::string FormatCurrency(uint32 amount)
            {
                std::ostringstream ss;
                std::string numStr = std::to_string(amount);
                int numDigits = numStr.length();

                for (int i = 0; i < numDigits; ++i)
                {
                    if (i > 0 && (numDigits - i) % 3 == 0)
                        ss << ",";
                    ss << numStr[i];
                }

                return ss.str();
            }

            /**
             * Creates a fancy header for gossip menus
             * @param title Title text
             * @param width Width of header (default 35)
             * @return Formatted header string
             */
            inline std::string CreateHeader(std::string const& title, uint32 width = 35)
            {
                std::ostringstream ss;
                ss << COLOR_TITLE;
                ss << "╔";
                for (uint32 i = 0; i < width; ++i)
                    ss << "═";
                ss << "╗\n";

                int padding = (width - (int)title.length()) / 2;
                ss << "║";
                for (int i = 0; i < padding; ++i)
                    ss << " ";
                ss << title;
                int fill = (int)width - padding - (int)title.length();
                if (fill > 0)
                    for (int i = 0; i < fill; ++i)
                        ss << " ";
                ss << "║\n";

                ss << "╚";
                for (uint32 i = 0; i < width; ++i)
                    ss << "═";
                ss << "╝" << COLOR_RESET;

                return ss.str();
            }

            /**
             * Creates a stat row for display
             * @param label Label text
             * @param value Value (right-aligned)
             * @param width Width of line (default 35)
             * @return Formatted stat row
             */
            inline std::string CreateStatRow(std::string const& label, std::string const& value, uint32 width = 35)
            {
                std::ostringstream ss;
                int spacingNeeded = width - label.length() - value.length() - 2;

                ss << COLOR_NEUTRAL << label;
                for (int i = 0; i < spacingNeeded; ++i)
                    ss << " ";
                ss << value << COLOR_RESET;

                return ss.str();
            }

            /**
             * Creates reward tier indicator
             * @param amount Token amount
             * @param cap Weekly cap
             * @return Status indicator string
             */
            inline std::string CreateTierIndicator(uint32 amount, uint32 cap)
            {
                float percentage = (float)amount / (float)cap;

                if (percentage >= 1.0f)
                    return COLOR_GOLD + std::string("★ CAPPED") + COLOR_RESET;
                else if (percentage >= 0.8f)
                    return COLOR_WARNING + std::string("⚠ Nearly Capped") + COLOR_RESET;
                else if (percentage >= 0.5f)
                    return COLOR_POSITIVE + std::string("✓ Good Progress") + COLOR_RESET;
                else if (percentage > 0.0f)
                    return COLOR_POSITIVE + std::string("✓ Earning") + COLOR_RESET;
                else
                    return COLOR_NEUTRAL + std::string("○ Not Started") + COLOR_RESET;
            }

            // =====================================================================
            // TRANSACTION HISTORY FORMATTING
            // =====================================================================

            /**
             * Formats event type name for display
             * @param eventType Event type (quest, creature, pvp, achievement, battleground)
             * @return Human-readable event type
             */
            inline std::string FormatEventType(std::string const& eventType)
            {
                if (eventType == "quest")
                    return COLOR_POSITIVE + std::string("Quest") + COLOR_RESET;
                else if (eventType == "creature")
                    return COLOR_POSITIVE + std::string("Creature Kill") + COLOR_RESET;
                else if (eventType == "pvp")
                    return COLOR_WARNING + std::string("PvP Kill") + COLOR_RESET;
                else if (eventType == "achievement")
                    return COLOR_GOLD + std::string("Achievement") + COLOR_RESET;
                else if (eventType == "battleground")
                    return COLOR_POSITIVE + std::string("Battleground") + COLOR_RESET;
                else if (eventType == "admin")
                    return COLOR_WARNING + std::string("Admin") + COLOR_RESET;
                else
                    return COLOR_NEUTRAL + eventType + COLOR_RESET;
            }

            /**
             * Formats a time difference as readable string
             * @param secondsAgo Seconds since event
             * @return Human-readable time string
             */
            inline std::string FormatTimeDifference(time_t secondsAgo)
            {
                std::ostringstream ss;

                if (secondsAgo < 60)
                    ss << secondsAgo << "s ago";
                else if (secondsAgo < 3600)
                    ss << (secondsAgo / 60) << "m ago";
                else if (secondsAgo < 86400)
                    ss << (secondsAgo / 3600) << "h ago";
                else
                    ss << (secondsAgo / 86400) << "d ago";

                return ss.str();
            }

            /**
             * Creates a currency description
             * @param isUpgradeToken True for upgrade token, false for essence
             * @return Description string
             */
            inline std::string CreateCurrencyDescription(bool isUpgradeToken)
            {
                std::ostringstream ss;

                if (isUpgradeToken)
                {
                    ss << COLOR_POSITIVE << "Upgrade Tokens" << COLOR_RESET << "\n";
                    ss << "  Used to upgrade items from T1 to T4\n";
                    ss << "  Weekly Limit: " << COLOR_WARNING << "500" << COLOR_RESET << "\n";
                    ss << "  Earned from: Quests, Creatures, PvP\n";
                }
                else
                {
                    ss << COLOR_GOLD << "Artifact Essence" << COLOR_RESET << "\n";
                    ss << "  Used to upgrade artifacts and T5 items\n";
                    ss << "  Weekly Limit: " << COLOR_POSITIVE << "Unlimited" << COLOR_RESET << "\n";
                    ss << "  Earned from: Achievements, Raid Bosses\n";
                }

                return ss.str();
            }

            /**
             * Creates a price display for item costs
             * @param tokenCost Token cost
             * @param essenceCost Essence cost
             * @return Formatted price display
             */
            inline std::string CreatePriceDisplay(uint32 tokenCost, uint32 essenceCost)
            {
                std::ostringstream ss;
                ss << COLOR_TITLE << "Upgrade Cost:" << COLOR_RESET << "\n";
                if (tokenCost > 0)
                    ss << "  " << COLOR_POSITIVE << "Tokens: " << FormatCurrency(tokenCost) << COLOR_RESET << "\n";
                if (essenceCost > 0)
                    ss << "  " << COLOR_GOLD << "Essence: " << FormatCurrency(essenceCost) << COLOR_RESET;

                return ss.str();
            }

            /**
             * Translates addon-specific bag/slot IDs to server-side bag/slot.
             * @param extBag Bag ID from addon (0-11, where 0=backpack, 1-4=bags, 5-11=bank)
             * @param extSlot Slot ID from addon (0-indexed)
             * @param bagOut Server bag ID
             * @param slotOut Server slot ID
             * @return True if translation was successful
             */
            inline bool TranslateAddonBagSlot(uint32 extBag, uint32 extSlot, uint8& bagOut, uint8& slotOut)
            {
                if (extSlot > 255)
                    return false;

                // Handle server-side bag constants passed directly
                if (extBag == 255 /*INVENTORY_SLOT_BAG_0*/ ||
                    (extBag >= 19 && extBag < 23) /*INVENTORY_SLOT_BAG_START..END*/ ||
                    (extBag >= 67 && extBag < 74) /*BANK_SLOT_BAG_START..END*/)
                {
                    bagOut = static_cast<uint8>(extBag);
                    slotOut = static_cast<uint8>(extSlot);
                    return true;
                }

                if (extBag == 0)
                {
                    // Backpack
                    uint32 const backpackSlots = 16; // INVENTORY_SLOT_ITEM_END - INVENTORY_SLOT_ITEM_START
                    if (extSlot >= backpackSlots)
                        return false;
                    bagOut = 255; // INVENTORY_SLOT_BAG_0
                    slotOut = static_cast<uint8>(23 + extSlot); // INVENTORY_SLOT_ITEM_START + extSlot
                    return true;
                }

                if (extBag >= 1 && extBag <= 4)
                {
                    // Bags 1-4
                    bagOut = static_cast<uint8>(19 + (extBag - 1)); // INVENTORY_SLOT_BAG_START + (extBag - 1)
                    slotOut = static_cast<uint8>(extSlot);
                    return true;
                }

                if (extBag >= 5 && extBag <= 11)
                {
                    // Bank bags 1-7 (addon uses 5-11)
                    bagOut = static_cast<uint8>(67 + (extBag - 5)); // BANK_SLOT_BAG_START + (extBag - 5)
                    slotOut = static_cast<uint8>(extSlot);
                    return true;
                }

                return false;
            }

            // Returns true if itemEntry belongs to an is_artifact=1 tier (heirloom upgrade path).
            inline bool IsHeirloomEntry(uint32 itemEntry)
            {
                UpgradeManager* mgr = GetUpgradeManager();
                if (!mgr)
                    return false;
                uint8 tier = static_cast<uint8>(mgr->GetItemTier(itemEntry));
                TierDefinition const* def = mgr->GetTierDefinition(tier);
                return def && def->is_artifact;
            }

            // Sums heirloom token/essence costs over upgrade levels [fromLevel,
            // toLevel] inclusive, from dc_heirloom_upgrade_costs.
            //
            // Shared rather than per-caller: the addon handler and the server-side
            // façade (ItemUpgradeApiProvider.cpp, which is what drives playerbots)
            // must price a heirloom identically, and two private caches of the same
            // immutable table is exactly how they would come to disagree.
            //
            // Levels with no cost row contribute nothing, matching the SQL SUM this
            // replaced; an empty range (fromLevel > toLevel) yields 0, like BETWEEN
            // with lo > hi. The table is static config, so it is read once.
            inline void SumHeirloomUpgradeCosts(uint32 tierId, uint32 fromLevel, uint32 toLevel,
                uint32& outTokens, uint32& outEssence)
            {
                outTokens = 0;
                outEssence = 0;

                // Function-local statics in an inline function are one instance
                // across every TU that includes this, so the cache really is shared.
                static std::mutex s_mutex;
                static bool s_loaded = false;
                static std::map<std::pair<uint32, uint32>, std::pair<uint32, uint32>> s_costs;

                std::lock_guard<std::mutex> lock(s_mutex);
                if (!s_loaded)
                {
                    s_loaded = true;
                    if (QueryResult result = WorldDatabase.Query(
                        "SELECT tier_id, upgrade_level, token_cost, essence_cost FROM dc_heirloom_upgrade_costs"))
                    {
                        do
                        {
                            Field* fields = result->Fetch();
                            s_costs[{ fields[0].Get<uint32>(), fields[1].Get<uint32>() }] =
                                { fields[2].Get<uint32>(), fields[3].Get<uint32>() };
                        } while (result->NextRow());
                    }

                    LOG_INFO("scripts.dc", "Cached {} rows from dc_heirloom_upgrade_costs; restart to reload",
                        s_costs.size());
                }

                for (uint32 level = fromLevel; level <= toLevel; ++level)
                {
                    auto it = s_costs.find({ tierId, level });
                    if (it != s_costs.end())
                    {
                        outTokens += it->second.first;
                        outEssence += it->second.second;
                    }
                }
            }

            // The stat enchant a heirloom carries at a package and level:
            //   standard (tier 3)  900000 + package*100 + level
            //   frontier (tier 10) 920000 + package*100 + level
            inline uint32 GetHeirloomEnchantId(uint32 tier, uint32 packageId, uint32 level)
            {
                uint32 const base = (tier == 10) ? FRONTIER_HEIRLOOM_ENCHANT_BASE_ID : HEIRLOOM_ENCHANT_BASE_ID;
                return base + packageId * 100 + level;
            }

            // The heirloom stat package lives in this slot, so the permanent-enchant slot
            // stays free for profession enchants. Heirlooms never roll random properties
            // or DC random enchants (those stop at Legendary and use slots 0-2), so it is
            // free on them. Items upgraded before the move carry the package in
            // PERM_ENCHANTMENT_SLOT until MoveHeirloomPackage runs for them at login.
            constexpr EnchantmentSlot HEIRLOOM_PACKAGE_SLOT = PROP_ENCHANTMENT_SLOT_4;

            // Whether enchantId is a heirloom stat package (either range).
            inline bool IsHeirloomPackageEnchant(uint32 enchantId)
            {
                for (uint32 base : { HEIRLOOM_ENCHANT_BASE_ID, FRONTIER_HEIRLOOM_ENCHANT_BASE_ID })
                {
                    if (enchantId <= base || enchantId >= base + (HEIRLOOM_MAX_PACKAGE_ID + 1) * 100)
                        continue;

                    uint32 const packageId = (enchantId - base) / 100;
                    uint32 const level = (enchantId - base) % 100;
                    return packageId >= 1 && level >= 1 && level <= HEIRLOOM_MAX_LEVEL;
                }
                return false;
            }

            // The item's heirloom stat package, from its slot or from the old one.
            inline uint32 GetHeirloomPackageEnchant(Item const* item)
            {
                if (!item)
                    return 0;

                for (EnchantmentSlot slot : { HEIRLOOM_PACKAGE_SLOT, PERM_ENCHANTMENT_SLOT })
                {
                    uint32 const enchantId = item->GetEnchantmentId(slot);
                    if (IsHeirloomPackageEnchant(enchantId))
                        return enchantId;
                }
                return 0;
            }

            // Puts enchantId into HEIRLOOM_PACKAGE_SLOT, and takes a package out of the old
            // slot. ApplyEnchantment does nothing for an item that is not equipped.
            inline void SetHeirloomPackageEnchant(Player* owner, Item* item, uint32 enchantId)
            {
                if (IsHeirloomPackageEnchant(item->GetEnchantmentId(PERM_ENCHANTMENT_SLOT)))
                {
                    owner->ApplyEnchantment(item, PERM_ENCHANTMENT_SLOT, false);
                    item->ClearEnchantment(PERM_ENCHANTMENT_SLOT);
                }

                owner->ApplyEnchantment(item, HEIRLOOM_PACKAGE_SLOT, false);
                item->SetEnchantment(HEIRLOOM_PACKAGE_SLOT, enchantId, 0, 0, owner->GetGUID());
                owner->ApplyEnchantment(item, HEIRLOOM_PACKAGE_SLOT, true);
            }

            // Moves a package still in the permanent-enchant slot to HEIRLOOM_PACKAGE_SLOT.
            // False when there is nothing to move, or the new slot holds something else.
            inline bool MoveHeirloomPackage(Player* owner, Item* item)
            {
                uint32 const enchantId = item ? item->GetEnchantmentId(PERM_ENCHANTMENT_SLOT) : 0;
                if (!IsHeirloomPackageEnchant(enchantId))
                    return false;

                uint32 const occupant = item->GetEnchantmentId(HEIRLOOM_PACKAGE_SLOT);
                if (occupant && !IsHeirloomPackageEnchant(occupant))
                    return false;

                SetHeirloomPackageEnchant(owner, item, enchantId);
                return true;
            }

            // Highest level L (up to upTo) such that every level 1..L has a stat
            // enchant in SpellItemEnchantment.dbc for at least one package of
            // this tier's range. 0 when the range is absent altogether.
            inline uint32 GetHeirloomEnchantLevelCap(uint32 tier, uint32 upTo)
            {
                uint32 cap = 0;
                for (uint32 level = 1; level <= upTo && level < 100; ++level)
                {
                    bool found = false;
                    for (uint32 pkg = 1; pkg <= HEIRLOOM_MAX_PACKAGE_ID && !found; ++pkg)
                        found = sSpellItemEnchantmentStore.LookupEntry(GetHeirloomEnchantId(tier, pkg, level)) != nullptr;

                    if (!found)
                        break;

                    cap = level;
                }
                return cap;
            }

            // Returns the max upgrade level for a heirloom item: its tier
            // definition's max_upgrade_level (HEIRLOOM_MAX_LEVEL when the tier is
            // unknown), capped at the last level whose stat enchant exists. The
            // Frontier range (920xxx) only has levels 1-5 while tier 10 says 15,
            // and an upgrade past 5 took the currency and applied an enchant id
            // the server does not have, which strips the item's package stats.
            inline uint32 GetHeirloomMaxLevel(uint32 itemEntry)
            {
                UpgradeManager* mgr = GetUpgradeManager();
                if (!mgr)
                    return HEIRLOOM_MAX_LEVEL;
                uint8 tier = static_cast<uint8>(mgr->GetItemTier(itemEntry));
                uint8 tierMax = mgr->GetTierMaxLevel(tier);
                uint32 maxLevel = tierMax > 0 ? tierMax : HEIRLOOM_MAX_LEVEL;

                uint32 const enchantCap = GetHeirloomEnchantLevelCap(tier, maxLevel);
                if (enchantCap > 0 && enchantCap < maxLevel)
                    maxLevel = enchantCap;

                return maxLevel;
            }

        } // namespace UI
    } // namespace ItemUpgrade
} // namespace DarkChaos

#endif // DARKCHAOS_ITEMUPGRADE_UI_HELPERS_H
