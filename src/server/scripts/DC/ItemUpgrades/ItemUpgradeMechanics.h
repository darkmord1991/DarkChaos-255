/*
 * DarkChaos Item Upgrade - Item Upgrade Mechanics (Phase 4A)
 *
 * This header defines the core item upgrade mechanics including:
 * - Stat scaling and multiplier calculations
 * - Item level recalculation
 *
 * Author: DarkChaos Development Team
 * Date: November 4, 2025
 */

#pragma once

#include "Define.h"
#include <map>
#include <vector>
#include <string>
#include <memory>
#include <cmath>
// Forward-declare CurrencyType to avoid pulling in full manager header and
// prevent duplicate type/struct definitions when both headers are included
// in the same translation unit.
enum CurrencyType : uint8;

namespace DarkChaos
{
    namespace ItemUpgrade
    {
        // =====================================================================
        // Item Upgrade State & Persistence
        // =====================================================================

        // Forward-declare ItemUpgradeState to avoid duplicate definitions across headers.
        // The canonical definition lives in ItemUpgradeManager.h.
        struct ItemUpgradeState;

        // =====================================================================
        // Stat Scaling & Multipliers
        // =====================================================================

        /**
         * Calculates stat multipliers based on upgrade level and tier
         */
        class StatScalingCalculator
        {
        public:
            // Authoritative runtime multiplier derived from tier max level +
            // stat cap definitions. Persisted state should be written from this.
            static float GetFinalMultiplier(uint8 upgrade_level, uint8 tier_id);
        };

        // =====================================================================
        // Item Level Calculations
        // =====================================================================

        /**
         * Calculates item level bonuses from upgrades
         */
        class ItemLevelCalculator
        {
        public:
            static uint16 GetItemLevelBonus(uint8 upgrade_level, uint8 tier_id);
            static uint16 GetUpgradedItemLevel(uint16 base_ilvl, uint8 upgrade_level, uint8 tier_id);
            static std::string GetItemLevelDisplay(uint16 base_ilvl, uint16 current_ilvl);
        };

        // The concrete UpgradeManager interface is declared in ItemUpgradeManager.h.
        // Forward-declare it here so mechanics code can refer to the type without
        // causing duplicate definitions when both headers are included.
        class UpgradeManager;

    } // namespace ItemUpgrade
} // namespace DarkChaos
