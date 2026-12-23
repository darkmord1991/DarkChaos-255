/*
 * DarkChaos Item Upgrade System - Currency Exchange
 *
 * Currency Exchange allows players to convert between Upgrade Tokens and
 * Artifact Essence. Synthesis system removed (Jan 2026).
 *
 * Author: DarkChaos Development Team
 * Date: November 5, 2025
 * Updated: January 2026 - Renamed from Transmutation to Exchange
 */

#ifndef ITEM_UPGRADE_EXCHANGE_H
#define ITEM_UPGRADE_EXCHANGE_H

#include "ItemUpgradeManager.h"
#include <vector>

namespace DarkChaos
{
    namespace ItemUpgrade
    {
        // =====================================================================
        // Exchange Types
        // =====================================================================

        /**
         * One supported currency conversion, as a give/get ratio.
         *
         * A ratio pair rather than a single "cost per unit" scalar because the
         * currencies are not ordered by value: Emberwood Sap is worth more than
         * an Artifact Essence, so "sap per 1 essence" would be a fraction and
         * cannot be expressed as an integer. `from_units` of `from` buys exactly
         * `to_units` of `to`, and both sides stay whole numbers in every
         * direction.
         */
        struct CurrencyExchangeRate
        {
            CurrencyType from;
            CurrencyType to;
            uint32 from_units;  // spend this many of `from`
            uint32 to_units;    // to receive this many of `to`

            CurrencyExchangeRate() :
                from(CURRENCY_UPGRADE_TOKEN), to(CURRENCY_ARTIFACT_ESSENCE),
                from_units(1), to_units(1) {}

            CurrencyExchangeRate(CurrencyType f, CurrencyType t, uint32 fu, uint32 tu) :
                from(f), to(t), from_units(fu), to_units(tu) {}
        };

        // =====================================================================
        // Transmutation Manager Interface
        // =====================================================================

        /**
         * Manages the currency exchange (the name dates from the removed transmutation system)
         */
        class TransmutationManager
        {
        public:
            virtual ~TransmutationManager() = default;

            /**
             * Get every supported currency conversion.
             *
             * One row per ordered (from, to) pair; a pair with no row cannot be
             * exchanged. Read the rows, never hardcode a direction at a call
             * site -- that is how the old two-scalar API drifted from the UI.
             */
            virtual std::vector<CurrencyExchangeRate> GetExchangeRateTable() = 0;

            /**
             * Perform a currency exchange.
             *
             * @param source_amount  Units of `from` the player offers to spend.
             *                       Floored to a whole number of trades; the
             *                       remainder is left untouched, never consumed.
             */
            virtual bool ExchangeCurrency(uint32 player_guid, CurrencyType from,
                CurrencyType to, uint32 source_amount) = 0;
        };

    } // namespace ItemUpgrade
} // namespace DarkChaos

// =====================================================================
// Global Access Functions
// =====================================================================

namespace DarkChaos
{
    namespace ItemUpgrade
    {
        /**
         * Get the global exchange manager instance (currency exchange)
         * Legacy alias: GetTransmutationManager
         */
        TransmutationManager* GetTransmutationManager();

        // Alias for cleaner naming
        inline TransmutationManager* GetExchangeManager() { return GetTransmutationManager(); }
    }
}

#endif // ITEM_UPGRADE_EXCHANGE_H
