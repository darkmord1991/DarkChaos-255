/*
 * DarkChaos Item Upgrade System - Currency Exchange Implementation
 *
 * Implementation of currency exchange between Upgrade Tokens, Artifact
 * Essence and Emberwood Sap.
 * Synthesis system removed (Jan 2026).
 *
 * Author: DarkChaos Development Team
 * Date: November 5, 2025
 * Updated: January 2026 - Renamed from Transmutation, removed synthesis
 */

#include "ItemUpgradeExchange.h"
#include "ItemUpgradeMechanics.h"
#include "ItemUpgradeManager.h"
#include "DC/CrossSystem/SeasonResolver.h"
#include "DC/CrossSystem/CrossSystemUtilities.h"
#include "DC/CrossSystem/EventBus.h"
#include "Player.h"
#include "Item.h"
#include "Config.h"
#include "DatabaseEnv.h"
#include "Log.h"
#include "World.h"
#include "ObjectAccessor.h"
#include <sstream>
#include <algorithm>

namespace DarkChaos
{
    namespace ItemUpgrade
    {
        // =====================================================================
        // Transmutation Manager Implementation
        // =====================================================================

        class TransmutationManagerImpl : public TransmutationManager
        {
        public:
            TransmutationManagerImpl()
            {
                // NOTE: Synthesis recipes removed (Jan 2026)
                // This manager now handles currency exchange only
                LOG_INFO("scripts.dc", "ItemUpgrade: Currency Exchange system initialized");
            }

            std::vector<CurrencyExchangeRate> GetExchangeRateTable() override
            {
                // Emberwood Sap is a ZONE currency: it is earned on the Hyjal
                // Frontier and pays for T4/T5. Converting *into* sap therefore
                // buys endgame upgrade progress with content the player did not
                // do, and the inbound rates are deliberately punitive to keep
                // the Frontier the cheapest way to get sap. Converting *out of*
                // sap is a surplus drain and pays a fair rate.
                //
                // Round trips are lossy on purpose: 10 essence buys 1 sap, and
                // that sap sells back for 2 essence.
                uint32 const tokensPerSap = sConfigMgr->GetOption<uint32>("ItemUpgrade.Exchange.TokensPerSap", 20);
                uint32 const essencePerSap = sConfigMgr->GetOption<uint32>("ItemUpgrade.Exchange.EssencePerSap", 10);
                uint32 const sapPayout = sConfigMgr->GetOption<uint32>("ItemUpgrade.Exchange.SapPayout", 2);

                std::vector<CurrencyExchangeRate> rates;
                rates.reserve(6);

                // Unchanged legacy pair: 2 tokens buy 1 essence, 1 essence sells
                // back for 1 token.
                rates.emplace_back(CURRENCY_UPGRADE_TOKEN, CURRENCY_ARTIFACT_ESSENCE, 2, 1);
                rates.emplace_back(CURRENCY_ARTIFACT_ESSENCE, CURRENCY_UPGRADE_TOKEN, 1, 1);

                // Into sap -- punitive.
                if (tokensPerSap > 0)
                    rates.emplace_back(CURRENCY_UPGRADE_TOKEN, CURRENCY_FRONTIER_SAP, tokensPerSap, 1);
                if (essencePerSap > 0)
                    rates.emplace_back(CURRENCY_ARTIFACT_ESSENCE, CURRENCY_FRONTIER_SAP, essencePerSap, 1);

                // Out of sap -- surplus drain.
                if (sapPayout > 0)
                {
                    rates.emplace_back(CURRENCY_FRONTIER_SAP, CURRENCY_ARTIFACT_ESSENCE, 1, sapPayout);
                    rates.emplace_back(CURRENCY_FRONTIER_SAP, CURRENCY_UPGRADE_TOKEN, 1, sapPayout);
                }

                return rates;
            }

            bool ExchangeCurrency(uint32 player_guid, CurrencyType from, CurrencyType to,
                uint32 source_amount) override
            {
                // source_amount is client input. Cap it well below the point
                // where trades * to_units could wrap a uint32; a balance this
                // large is not reachable through play anyway.
                constexpr uint32 MAX_EXCHANGE_SOURCE_AMOUNT = 10000000;

                if (source_amount == 0 || source_amount > MAX_EXCHANGE_SOURCE_AMOUNT)
                {
                    LOG_WARN("scripts.dc", "ItemUpgrade: ExchangeCurrency failed - amount {} out of range for player {}",
                             source_amount, player_guid);
                    return false;
                }

                if (from == to)
                {
                    LOG_WARN("scripts.dc", "ItemUpgrade: ExchangeCurrency failed - same currency {} for player {}",
                             static_cast<uint32>(from), player_guid);
                    return false;
                }

                // Look the pair up in the table rather than branching on it, so
                // the rates the UI was shown and the rates charged cannot drift.
                CurrencyExchangeRate rate;
                bool found = false;
                for (auto const& row : GetExchangeRateTable())
                {
                    if (row.from == from && row.to == to)
                    {
                        rate = row;
                        found = true;
                        break;
                    }
                }

                if (!found || rate.from_units == 0 || rate.to_units == 0)
                {
                    LOG_WARN("scripts.dc", "ItemUpgrade: ExchangeCurrency failed - unsupported pair {}->{} for player {}",
                             static_cast<uint32>(from), static_cast<uint32>(to), player_guid);
                    return false;
                }

                // Find the player
                Player* player = FindPlayerWithContext(player_guid);
                if (!player)
                {
                    LOG_ERROR("scripts.dc", "ItemUpgrade: ExchangeCurrency failed - player {} not found", player_guid);
                    return false;
                }

                // Use DB-backed currency (single source of truth)
                UpgradeManager* mgr = GetUpgradeManager();
                if (!mgr)
                {
                    LOG_ERROR("scripts.dc", "ItemUpgrade: ExchangeCurrency failed - UpgradeManager not available for player {}", player_guid);
                    return false;
                }

                uint32 season = DarkChaos::ItemUpgrade::GetCurrentSeasonId();

                try
                {
                    // Whole trades only. The remainder below one full trade is
                    // never spent -- charging for a partial trade that yields
                    // nothing is how currency quietly disappears.
                    uint32 trades = source_amount / rate.from_units;
                    if (trades == 0)
                    {
                        LOG_WARN("scripts.dc", "ItemUpgrade: ExchangeCurrency failed - {} is below one trade ({}) for player {}",
                                 source_amount, rate.from_units, player_guid);
                        return false;
                    }

                    uint32 spend_amount = trades * rate.from_units;
                    uint32 receive_amount = trades * rate.to_units;

                    uint32 current = mgr->GetCurrency(player_guid, from, season);

                    LOG_DEBUG("scripts.dc", "ItemUpgrade: Exchange {}->{}: current {} spend {} receive {}",
                              static_cast<uint32>(from), static_cast<uint32>(to),
                              current, spend_amount, receive_amount);

                    if (current < spend_amount)
                    {
                        LOG_WARN("scripts.dc", "ItemUpgrade: ExchangeCurrency failed - insufficient currency {} ({} < {}) for player {}",
                                 static_cast<uint32>(from), current, spend_amount, player_guid);
                        return false;
                    }

                    // The currencies ARE inventory items (UpgradeManager::Add/
                    // RemoveCurrency operate on item counts), so a full bag makes
                    // the grant fail. Check space BEFORE spending: removing first
                    // and failing to grant would destroy the player's currency.
                    // Conservative on purpose -- freeing the source stack might
                    // have made room, but refusing a trade beats deleting one.
                    uint32 targetItemId = GetCurrencyItemId(to);
                    ItemPosCountVec dest;
                    InventoryResult storeResult = player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest,
                        targetItemId, receive_amount);
                    if (storeResult != EQUIP_ERR_OK)
                    {
                        player->SendEquipError(storeResult, nullptr, nullptr, targetItemId);
                        LOG_WARN("scripts.dc", "ItemUpgrade: ExchangeCurrency failed - no room for {} of item {} for player {}",
                                 receive_amount, targetItemId, player_guid);
                        return false;
                    }

                    if (!mgr->RemoveCurrency(player_guid, from, spend_amount, season))
                    {
                        LOG_WARN("scripts.dc", "ItemUpgrade: ExchangeCurrency failed - could not spend {} of currency {} for player {}",
                                 spend_amount, static_cast<uint32>(from), player_guid);
                        return false;
                    }

                    if (!mgr->AddCurrency(player_guid, to, receive_amount, season))
                    {
                        // The space check above should have prevented this. Give
                        // the source currency back rather than leaving the player
                        // having paid for nothing.
                        mgr->AddCurrency(player_guid, from, spend_amount, season);
                        LOG_ERROR("scripts.dc", "ItemUpgrade: ExchangeCurrency could not grant {} of currency {} to player {}; refunded {} of currency {}",
                                  receive_amount, static_cast<uint32>(to), player_guid,
                                  spend_amount, static_cast<uint32>(from));
                        return false;
                    }

                    LOG_INFO("scripts.dc", "ItemUpgrade: Player {} exchanged {} of currency {} for {} of currency {}",
                            player_guid, spend_amount, static_cast<uint32>(from),
                            receive_amount, static_cast<uint32>(to));

                    DarkChaos::CrossSystem::EventBus::instance()->PublishFeatureUsed(player,
                        DarkChaos::CrossSystem::FeatureKind::Transmutation);

                    return true;
                }
                catch (std::exception const& e)
                {
                    LOG_ERROR("scripts.dc", "ItemUpgrade: ExchangeCurrency failed for player {}: {}", player_guid, e.what());
                    return false;
                }
            }
        };

        // =====================================================================
        // Singleton Implementations
        // =====================================================================

        static TransmutationManagerImpl* _transmutation_manager = nullptr;

        TransmutationManager* GetTransmutationManager()
        {
            if (!_transmutation_manager)
                _transmutation_manager = new TransmutationManagerImpl();

            return _transmutation_manager;
        }

    } // namespace ItemUpgrade
} // namespace DarkChaos
