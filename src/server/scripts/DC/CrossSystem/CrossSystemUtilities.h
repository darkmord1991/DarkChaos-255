/*
 * DarkChaos-255 Shared Utilities (currency layer)
 * ==============================================
 *
 * Currency Management:
 * The CurrencyUtils namespace adds and removes the physical currency items
 * (tokens/essence) and sends the client its new balances. The items in the bags
 * ARE the currency; no database copy is kept.
 *
 * LAYERING: this header sits ABOVE the leaf layer -- it depends on Player and on
 * the ItemUpgrades subsystem, so including it creates an edge to ItemUpgrades.
 * The dependency-free string/format/parse helpers that used to live here now
 * live in CrossSystemCommon.h, which is included below so every existing
 * `DCUtils::` caller keeps compiling unchanged.
 *
 * >>> If you only need string/JSON/parse/format helpers, include
 * >>> "CrossSystemCommon.h" directly instead of this header. <<<
 *
 * Copyright (C) 2025 DarkChaos Development Team
 */

#ifndef DC_UTILITIES_H
#define DC_UTILITIES_H

// Leaf helpers (DCUtils::) -- kept included here for source compatibility with the
// existing call sites that reach them through this header.
#include "CrossSystemCommon.h"

// =========================================================================
// Currency Management Utilities
// =========================================================================

#include "Player.h"
#include "ObjectAccessor.h"
#include "ObjectGuid.h"
#include "DC/ItemUpgrades/ItemUpgradeManager.h"
#include "SeasonResolver.h"

// Forward declaration for SendCurrencyUpdate
namespace DCAddon { namespace Upgrade { void SendCurrencyUpdate(Player*); } }

namespace DarkChaos
{
namespace CrossSystem
{
namespace CurrencyUtils
{
    /**
     * Add currency - AzerothCore Standard
     *
     * Simple wrapper around UpgradeManager::AddCurrency which now directly adds items.
     * No DB sync needed since inventory items ARE the currency.
     */
    inline bool AddCurrencyAndSync(
        uint32 playerGuid,
        DarkChaos::ItemUpgrade::CurrencyType currency,
        uint32 amount,
        uint32 season = 1,
        Player* player = nullptr,
        bool /*autoSync*/ = true)
    {
        using namespace DarkChaos::ItemUpgrade;

        if (playerGuid == 0 || amount == 0)
            return false;

        // Cap at reasonable max to prevent exploits
        constexpr uint32 MAX_ADD_AMOUNT = 100000;
        if (amount > MAX_ADD_AMOUNT)
            amount = MAX_ADD_AMOUNT;

        auto* mgr = GetUpgradeManager();
        if (!mgr)
            return false;

        bool success = mgr->AddCurrency(playerGuid, currency, amount, season);

        // Send addon UI update if player is online
        if (success && player && player->GetSession())
            DCAddon::Upgrade::SendCurrencyUpdate(player);

        return success;
    }

    /**
     * Remove currency - AzerothCore Standard
     *
     * Simple wrapper around UpgradeManager::RemoveCurrency which now directly removes items.
     * No DB sync needed since inventory items ARE the currency.
     */
    inline bool RemoveCurrencyAndSync(
        uint32 playerGuid,
        DarkChaos::ItemUpgrade::CurrencyType currency,
        uint32 amount,
        uint32 season = 1,
        Player* player = nullptr,
        bool /*autoSync*/ = true)
    {
        using namespace DarkChaos::ItemUpgrade;

        if (playerGuid == 0 || amount == 0)
            return false;

        auto* mgr = GetUpgradeManager();
        if (!mgr)
            return false;

        bool success = mgr->RemoveCurrency(playerGuid, currency, amount, season);

        // Send addon UI update if player is online
        if (success && player && player->GetSession())
            DCAddon::Upgrade::SendCurrencyUpdate(player);

        return success;
    }

} // namespace CurrencyUtils
} // namespace CrossSystem
} // namespace DarkChaos

#endif // DC_UTILITIES_H
