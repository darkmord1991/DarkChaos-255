/*
 * DarkChaos Item Upgrade System - C++ Implementation
 *
 * Core implementation of the item upgrade manager.
 * Handles upgrade logic, token economy, and state persistence.
 *
 * Author: DarkChaos Development Team
 * Date: November 4, 2025
 */

#include "ItemUpgradeManager.h"
#include "ItemUpgradeMechanics.h"
#include "Bag.h"
#include "DC/AddonExtension/dc_addon_namespace.h"
#include "DC/CrossSystem/SeasonResolver.h"
#include "DC/CrossSystem/CrossSystemUtilities.h"
#include "DatabaseEnv.h"
#include "GameTime.h"
#include "Item.h"
#include "Log.h"
#include "MapMgr.h"
#include "ObjectAccessor.h"
#include "ObjectGuid.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "StringFormat.h"
#include "Config.h"
#include "TradeData.h"
#include "World.h"
#include "WorldSession.h"
#include "WorldSessionMgr.h"
#include <algorithm>
#include <mutex>
#include <unordered_map>
#include <unordered_set>
#include <sstream>
#include <cmath>

namespace
{
    std::string GetTierMaxStatBonusPctConfigKey(uint8 tierId)
    {
        return Acore::StringFormat("ItemUpgrade.Tier{}.MaxStatBonusPct", tierId);
    }

    bool TryGetConfiguredTierMaxStatBonusPct(uint8 tierId, float& outBonusPct)
    {
        outBonusPct = sConfigMgr->GetOption<float>(
            GetTierMaxStatBonusPctConfigKey(tierId), 0.0f);
        return outBonusPct > 0.0f;
    }

    float StatBonusPctToMultiplier(float bonusPct)
    {
        return 1.0f + (bonusPct / 100.0f);
    }
}

namespace DarkChaos
{
    namespace ItemUpgrade
    {
        // Also finds a player between two maps, so a reward or refund landing then is not lost.
        Player* FindPlayerWithContext(uint32 player_guid)
        {
            if (player_guid == 0)
                return nullptr;

            return ObjectAccessor::FindConnectedPlayer(ObjectGuid::Create<HighGuid::Player>(player_guid));
        }

        uint32 GetUpgradeTokenItemId()
        {
            uint32 seasonalToken = sConfigMgr->GetOption<uint32>(
                "DarkChaos.Seasonal.TokenItemID",
                sConfigMgr->GetOption<uint32>("ItemUpgrade.Currency.TokenId", 0));

            if (sConfigMgr->GetOption<bool>("ItemUpgrade.Currency.UseSeasonalCurrency", false))
                return seasonalToken;

            return sConfigMgr->GetOption<uint32>("ItemUpgrade.Currency.TokenId", seasonalToken);
        }

        uint32 GetArtifactEssenceItemId()
        {
            uint32 seasonalEssence = sConfigMgr->GetOption<uint32>(
                "DarkChaos.Seasonal.EssenceItemID",
                sConfigMgr->GetOption<uint32>("ItemUpgrade.Currency.EssenceId", 0));

            if (sConfigMgr->GetOption<bool>("ItemUpgrade.Currency.UseSeasonalCurrency", false))
                return seasonalEssence;

            return sConfigMgr->GetOption<uint32>("ItemUpgrade.Currency.EssenceId", seasonalEssence);
        }

        uint32 GetFrontierSapItemId()
        {
            // Emberwood Sap is a ZONE currency, not a seasonal one -- it is earned
            // and spent on the Hyjal Frontier continents and deliberately does not
            // follow UseSeasonalCurrency the way the token and essence do.
            return sConfigMgr->GetOption<uint32>("ItemUpgrade.Currency.SapId", 400000);
        }

        uint32 GetCurrencyItemId(CurrencyType currency)
        {
            switch (currency)
            {
                case CURRENCY_ARTIFACT_ESSENCE:
                    return GetArtifactEssenceItemId();
                case CURRENCY_FRONTIER_SAP:
                    return GetFrontierSapItemId();
                case CURRENCY_UPGRADE_TOKEN:
                default:
                    return GetUpgradeTokenItemId();
            }
        }

        CurrencyType GetTierCurrency(uint8 tier)
        {
            switch (tier)
            {
                case TIER_HEIRLOOM:
                    return CURRENCY_ARTIFACT_ESSENCE;
                case TIER_HYJAL_PROGRESSION:
                case TIER_HYJAL_ENDGAME:
                    return CURRENCY_FRONTIER_SAP;
                default:
                    return CURRENCY_UPGRADE_TOKEN;
            }
        }

        // Unified currency access - returns DB-backed balances (single source of truth)
        // Fallbacks to item counts only if the UpgradeManager is unavailable.
        uint32 GetPlayerTokens(Player* player)
        {
            if (!player)
                return 0;
            if (UpgradeManager* mgr = GetUpgradeManager())
            {
                uint32 season = DarkChaos::ItemUpgrade::GetCurrentSeasonId();
                return mgr->GetCurrency(player->GetGUID().GetCounter(), CURRENCY_UPGRADE_TOKEN, season);
            }
            return player->GetItemCount(GetUpgradeTokenItemId());
        }

        uint32 GetPlayerEssence(Player* player)
        {
            if (!player)
                return 0;
            if (UpgradeManager* mgr = GetUpgradeManager())
            {
                uint32 season = DarkChaos::ItemUpgrade::GetCurrentSeasonId();
                return mgr->GetCurrency(player->GetGUID().GetCounter(), CURRENCY_ARTIFACT_ESSENCE, season);
            }
            return player->GetItemCount(GetArtifactEssenceItemId());
        }

        uint32 GetPlayerFrontierSap(Player* player)
        {
            if (!player)
                return 0;
            if (UpgradeManager* mgr = GetUpgradeManager())
            {
                uint32 season = DarkChaos::ItemUpgrade::GetCurrentSeasonId();
                return mgr->GetCurrency(player->GetGUID().GetCounter(), CURRENCY_FRONTIER_SAP, season);
            }
            return player->GetItemCount(GetFrontierSapItemId());
        }

        uint32 GetSpendableItemCount(Player const* player, uint32 itemId, bool inBankAlso)
        {
            if (!player || !itemId)
                return 0;

            uint32 count = player->GetItemCount(itemId, inBankAlso);
            if (TradeData const* trade = player->GetTradeData())
            {
                for (uint8 slot = 0; slot < TRADE_SLOT_COUNT; ++slot)
                {
                    Item const* tradeItem = trade->GetItem(TradeSlots(slot));
                    if (tradeItem && tradeItem->GetEntry() == itemId)
                        count -= std::min(count, tradeItem->GetCount());
                }
            }

            return count;
        }

        // =====================================================================
        // Upgrade Manager Implementation
        // =====================================================================

        class UpgradeManagerImpl : public UpgradeManager
        {
        private:
            // Cache maps for fast lookup
            std::unordered_map<uint16, UpgradeCost> upgrade_costs;          // (tier_id << 8) | upgrade_level -> cost
            std::unordered_map<uint8, TierDefinition> tier_definitions;     // tier_id -> definition
            std::unordered_map<uint32, uint8> item_overrides;              // item_id -> pinned tier_id (dc_item_upgrade_item_overrides)
            std::unordered_map<uint32, ChaosArtifact> artifacts;            // artifact_id -> artifact

            // Caches
            // One entry per equipped item of every online character, bots included (5,000 characters x 17
            // slots), items without an upgrade too. The stat hooks only read this cache, so an evicted entry
            // means the item is re-applied at its base stats.
            LRUCache<uint32, ItemUpgradeState> item_state_cache{150000};
            LRUCache<uint32, ItemUpgradeTooltipSnapshot> tooltip_snapshot_cache{20000};
            // Read by tooltip requests and bumped by upgrades and owner level-ups
            // (heirloom_scaling_255), from whichever map thread the player is on.
            // The LRU caches lock themselves; this map needs its own.
            std::unordered_map<uint32, uint32> tooltip_revision_by_item;
            std::mutex tooltip_revision_mutex;
            // Currency Cache: Key is (High: PlayerGUID, Low: Type|Season) or similar.
            // Simplified: We don't cache currency heavily yet as it's critical to be fresh,
            // but we could. For now, let's stick to Item State caching as that's the heavy lifter.

            UpgradeStatistics stats;

            bool PersistItemUpgradeState(ItemUpgradeState& state, bool synchronous = false)
            {
                if (state.item_guid == 0)
                    return false;

                std::string baseName = state.base_item_name;
                CharacterDatabase.EscapeString(baseName);
                baseName = DCUtils::EscapeFmtBraces(baseName);

                std::string const sql = Acore::StringFormat(
                    "INSERT INTO {} (item_guid, player_guid, base_item_name, tier_id, upgrade_level, "
                    "tokens_invested, essence_invested, stat_multiplier, first_upgraded_at, last_upgraded_at, season) "
                    "VALUES ({}, {}, '{}', {}, {}, {}, {}, {}, {}, {}, {}) "
                    "ON DUPLICATE KEY UPDATE "
                    "player_guid = {}, base_item_name = '{}', tier_id = {}, upgrade_level = {}, "
                    "tokens_invested = {}, essence_invested = {}, stat_multiplier = {}, "
                    "first_upgraded_at = {}, last_upgraded_at = {}, season = {}",
                    ITEM_UPGRADES_TABLE,
                    state.item_guid, state.player_guid, baseName,
                    static_cast<uint32>(state.tier_id),
                    static_cast<uint32>(state.upgrade_level),
                    state.tokens_invested,
                    state.essence_invested,
                    state.stat_multiplier,
                    static_cast<uint32>(state.first_upgraded_at),
                    static_cast<uint32>(state.last_upgraded_at),
                    state.season,
                    state.player_guid,
                    baseName,
                    static_cast<uint32>(state.tier_id),
                    static_cast<uint32>(state.upgrade_level),
                    state.tokens_invested,
                    state.essence_invested,
                    state.stat_multiplier,
                    static_cast<uint32>(state.first_upgraded_at),
                    static_cast<uint32>(state.last_upgraded_at),
                    state.season);

                if (synchronous)
                    CharacterDatabase.DirectExecute(sql);
                else
                    CharacterDatabase.Execute(sql);

                state.has_persisted_state = true;
                ++stats.db_writes;
                return true;
            }
            // Per-process base for tooltip revisions.
            //
            // `tooltip_revision_by_item` is in-memory only, so without this every item
            // restarts at revision 1 after a worldserver restart. The client caches its
            // tooltip snapshot together with the revision and that cache survives the
            // restart, so it re-asks with knownRevision = 1, the server sees 1 == 1 and
            // answers NOT_MODIFIED -- and the client keeps rendering a snapshot built by
            // the PREVIOUS build, forever. Symptom: an upgraded item shows its base
            // stats and no upgrade lines, with the protocol log full of
            // `status=1|rows=0` for that item guid.
            //
            // Seeding from the start time makes a value from an older process
            // unreachable: a collision would need this process to bump one item more
            // times than the seconds elapsed since the previous start, and an item can
            // only be bumped a handful of times (max upgrade level is 15).
            static uint32 GetTooltipRevisionEpoch()
            {
                static uint32 const epoch = []
                {
                    uint32 const seconds =
                        static_cast<uint32>(GameTime::GetGameTime().count());
                    // Never 0 -- the protocol treats knownRevision 0 as "no cache".
                    return seconds != 0 ? seconds : 1u;
                }();

                return epoch;
            }

            uint32 EnsureTooltipRevision(uint32 item_guid)
            {
                if (item_guid == 0)
                    return 0;

                std::lock_guard<std::mutex> lock(tooltip_revision_mutex);
                uint32& revision = tooltip_revision_by_item[item_guid];
                if (revision == 0)
                    revision = GetTooltipRevisionEpoch();

                return revision;
            }

            uint32 BumpTooltipRevision(uint32 item_guid)
            {
                if (item_guid == 0)
                    return 0;

                std::lock_guard<std::mutex> lock(tooltip_revision_mutex);
                uint32& revision = tooltip_revision_by_item[item_guid];
                if (revision == 0)
                    revision = GetTooltipRevisionEpoch();
                else
                    ++revision;

                return revision;
            }

            bool BuildTooltipSnapshotUncached(Item* item,
                ItemUpgradeTooltipSnapshot& snapshot)
            {
                snapshot = ItemUpgradeTooltipSnapshot{};

                if (!item)
                    return false;

                uint32 item_guid = item->GetGUID().GetCounter();
                snapshot.item_guid = item_guid;
                snapshot.revision = EnsureTooltipRevision(item_guid);
                snapshot.item_entry = item->GetEntry();
                snapshot.base_entry = snapshot.item_entry;
                snapshot.current_entry = snapshot.item_entry;

                ItemTemplate const* item_template = item->GetTemplate();
                if (item_template)
                    snapshot.base_ilvl = item_template->ItemLevel;

                if (ItemUpgradeState* state = GetItemUpgradeState(item_guid))
                {
                    snapshot.has_persisted_state = state->has_persisted_state;
                    if (snapshot.has_persisted_state)
                    {
                        snapshot.tier_id = state->tier_id;
                        snapshot.upgrade_level = state->upgrade_level;
                        snapshot.max_upgrade = GetTierMaxLevel(state->tier_id);
                        if (snapshot.max_upgrade == 0)
                            snapshot.max_upgrade = 15;

                        float stat_multiplier =
                            StatScalingCalculator::GetFinalMultiplier(
                                state->upgrade_level, state->tier_id);

                        snapshot.stat_multiplier_basis_points = static_cast<uint32>(
                            std::lround(stat_multiplier * 10000.0f));

                        if (state->base_item_level != 0)
                            snapshot.base_ilvl = state->base_item_level;

                        snapshot.upgraded_ilvl = state->upgraded_item_level != 0
                            ? state->upgraded_item_level
                            : GetUpgradedItemLevel(item_guid,
                                static_cast<uint16>(snapshot.base_ilvl));
                        snapshot.can_upgrade = snapshot.max_upgrade > 0 &&
                            snapshot.upgrade_level < snapshot.max_upgrade;
                    }
                }

                if (!snapshot.has_persisted_state && item_template)
                {
                    snapshot.can_upgrade =
                        (item_template->Class == ITEM_CLASS_WEAPON ||
                            item_template->Class == ITEM_CLASS_ARMOR) &&
                        (item_template->Quality >= ITEM_QUALITY_UNCOMMON);

                    snapshot.max_upgrade = snapshot.can_upgrade ? 15 : 0;
                    snapshot.base_ilvl = 0;
                    snapshot.upgraded_ilvl = 0;
                }

                return true;
            }

            void EnsureStateMetadata(ItemUpgradeState& state, uint32 owner_hint = 0)
            {
                if (state.item_guid == 0)
                    return;

                if (owner_hint != 0 && state.player_guid == 0)
                    state.player_guid = owner_hint;

                bool needsOwner = state.player_guid == 0;
                bool needsTier = state.tier_id == 0 || state.tier_id == TIER_INVALID;
                bool needsBase = state.base_item_level == 0;
                bool needsName = state.base_item_name.empty();

                if (needsOwner || needsTier || needsBase)
                {
                    QueryResult itemInfo = CharacterDatabase.Query(
                        "SELECT owner_guid, itemEntry FROM item_instance WHERE guid = {}",
                        state.item_guid);

                    if (itemInfo)
                    {
                        Field* infoFields = itemInfo->Fetch();

                        if (needsOwner)
                            state.player_guid = infoFields[0].Get<uint32>();

                        uint32 itemEntry = infoFields[1].Get<uint32>();

                        if (state.item_entry == 0)
                            state.item_entry = itemEntry;

                        if (needsTier)
                        {
                            uint8 mappedTier = GetItemTier(itemEntry);
                            if (mappedTier == TIER_INVALID)
                                mappedTier = TIER_LEVELING;
                            state.tier_id = mappedTier;
                        }

                            if (needsBase || needsName)
                        {
                            if (ItemTemplate const* itemTemplate = sObjectMgr->GetItemTemplate(itemEntry))
                            {
                                    if (state.item_entry == 0)
                                        state.item_entry = itemTemplate->ItemId;
                                if (needsBase)
                                    state.base_item_level = itemTemplate->ItemLevel;
                                if (needsName && !itemTemplate->Name1.empty())
                                    state.base_item_name = itemTemplate->Name1;
                            }
                        }
                    }
                }

                if ((state.tier_id == 0 || state.tier_id == TIER_INVALID || state.base_item_level == 0 || state.base_item_name.empty()) && state.player_guid != 0)
                {
                    if (Player* owner = FindPlayerWithContext(state.player_guid))
                    {
                        if (Item* ownedItem = owner->GetItemByGuid(ObjectGuid::Create<HighGuid::Item>(state.item_guid)))
                        {
                            if (state.item_entry == 0)
                                state.item_entry = ownedItem->GetEntry();
                            if (state.tier_id == 0 || state.tier_id == TIER_INVALID)
                            {
                                uint8 mappedTier = GetItemTier(ownedItem->GetEntry());
                                if (mappedTier == TIER_INVALID)
                                    mappedTier = TIER_LEVELING;
                                state.tier_id = mappedTier;
                            }

                            if (state.base_item_level == 0 || state.base_item_name.empty())
                            {
                                if (ItemTemplate const* itemTemplate = ownedItem->GetTemplate())
                                {
                                    if (state.base_item_level == 0)
                                        state.base_item_level = itemTemplate->ItemLevel;
                                    if (state.base_item_name.empty() && !itemTemplate->Name1.empty())
                                        state.base_item_name = itemTemplate->Name1;
                                }
                            }
                        }
                    }
                }

                if (state.tier_id == 0 || state.tier_id == TIER_INVALID)
                    state.tier_id = TIER_LEVELING;

                if (state.base_item_name.empty())
                    state.base_item_name = "Unknown Item";

                if (state.base_item_level != 0)
                {
                    uint16 upgraded = state.base_item_level;
                    if (state.upgrade_level > 0)
                    {
                        upgraded = state.base_item_level;
                        for (uint8 level = 1; level <= state.upgrade_level; ++level)
                            upgraded += GetIlvlIncrease(state.tier_id, level);
                    }

                    state.upgraded_item_level = upgraded;
                }

                if (state.upgrade_level > 0)
                    state.stat_multiplier = StatScalingCalculator::GetFinalMultiplier(
                        state.upgrade_level, state.tier_id);
                else
                    state.stat_multiplier = 1.0f;
            }

        public:
            UpgradeManagerImpl() = default;
            virtual ~UpgradeManagerImpl() = default;

            // ====================================================================
            // Core Upgrade Functions
            // ====================================================================

            UpgradeStatistics GetStatistics() const override
            {
                return stats;
            }

            void ClearCache() override
            {
                item_state_cache.Clear();
                tooltip_snapshot_cache.Clear();
                std::lock_guard<std::mutex> lock(tooltip_revision_mutex);
                tooltip_revision_by_item.clear();
            }
            bool UpgradeItem(uint32 player_guid, uint32 item_guid) override
            {
                if (player_guid == 0 || item_guid == 0)
                {
                    LOG_ERROR("scripts.dc", "ItemUpgrade: Invalid parameters - player_guid: {}, item_guid: {}", player_guid, item_guid);
                    return false;
                }

                try
                {
                    // Get current item upgrade state
                    ItemUpgradeState* state = GetItemUpgradeState(item_guid);
                    if (!state)
                    {
                        LOG_ERROR("scripts.dc", "ItemUpgrade: Item {} not found for upgrade", item_guid);
                        return false;
                    }

                    EnsureStateMetadata(*state, player_guid);

                    uint8 old_level = state->upgrade_level;
                    float old_multiplier = state->stat_multiplier;
                    uint16 base_ilvl = state->base_item_level;
                    uint16 old_ilvl = base_ilvl;
                    if (old_level > 0)
                    {
                        old_ilvl = base_ilvl;
                        for (uint8 level = 1; level <= old_level; ++level)
                            old_ilvl += GetIlvlIncrease(state->tier_id, level);
                    }
                    else if (state->upgraded_item_level > 0)
                    {
                        old_ilvl = state->upgraded_item_level;
                    }

                    uint32 item_entry = state->item_entry;

                    uint8 tier = state->tier_id;
                    if (!GetTierDefinition(tier))
                    {
                        LOG_DEBUG("scripts.dc", "ItemUpgrade: Item {} has no configured tier (tier {})", item_guid, tier);
                        return false;
                    }

                    uint8 max_level = GetTierMaxLevel(tier);
                    if (state->upgrade_level >= max_level)
                    {
                        LOG_INFO("scripts.dc", "ItemUpgrade: Item {} already at max level {}", item_guid, max_level);
                        return false;
                    }

                    uint8 next_level = state->upgrade_level + 1;
                    if (next_level > max_level)
                        next_level = max_level;

                    // Get upgrade cost
                    uint32 token_cost = GetUpgradeCost(tier, next_level);
                    uint32 essence_cost = GetEssenceCost(tier, next_level);

                    // Which currency this tier is paid in, and how much of it.
                    // T4/T5 are PRICED in the `token_cost` column but PAID in
                    // Emberwood Sap: the column carries the amount, GetTierCurrency
                    // decides the item. Adding a `sap_cost` column would have split
                    // one number across two places for no gain.
                    CurrencyType const currency = GetTierCurrency(tier);
                    uint32 const cost = (currency == CURRENCY_ARTIFACT_ESSENCE) ? essence_cost : token_cost;

                    // A level without a cost row is a misconfigured tier, not a free upgrade.
                    if (cost == 0)
                    {
                        LOG_DEBUG("scripts.dc", "ItemUpgrade: No cost configured for tier {} level {}", tier, next_level);
                        return false;
                    }

                    uint32 const balance = GetCurrency(player_guid, currency, state->season);
                    if (balance < cost)
                    {
                        LOG_DEBUG("scripts.dc", "ItemUpgrade: Player {} insufficient currency {} for tier {} (need {}, have {})",
                                 player_guid, static_cast<uint32>(currency), tier, cost, balance);
                        return false;
                    }

                    // Perform upgrade
                    if (!RemoveCurrency(player_guid, currency, cost, state->season))
                        return false;

                    // `tokens_invested` is the generic non-essence ledger. An item
                    // has exactly one tier, so the refund path recovers WHICH item
                    // to hand back from tier_id -- see RespecItem. Do not read it
                    // as "DC Item Upgrade Tokens" without consulting the tier.
                    state->TakeOwnershipForUpgrade(player_guid);
                    if (currency == CURRENCY_ARTIFACT_ESSENCE)
                        state->essence_invested += cost;
                    else
                        state->tokens_invested += cost;

                    // Update item state
                    state->upgrade_level = next_level;
                    state->last_upgraded_at = time(nullptr);
                    if (state->first_upgraded_at == 0)
                        state->first_upgraded_at = state->last_upgraded_at;

                    // Calculate new stat multiplier
                    state->stat_multiplier = StatScalingCalculator::GetFinalMultiplier(
                        next_level, tier);

                    if (state->base_item_level == 0)
                        EnsureStateMetadata(*state, player_guid);

                    if (state->base_item_level != 0)
                    {
                        uint16 upgraded = state->base_item_level;
                        for (uint8 level = 1; level <= state->upgrade_level; ++level)
                            upgraded += GetIlvlIncrease(state->tier_id, level);
                        state->upgraded_item_level = upgraded;
                    }

                    // Save to database
                    SaveItemUpgrade(item_guid);

                    if (item_entry == 0)
                    {
                        QueryResult itemEntryResult = CharacterDatabase.Query(
                            "SELECT itemEntry FROM item_instance WHERE guid = {}", item_guid);
                        if (itemEntryResult)
                            item_entry = itemEntryResult->Fetch()[0].Get<uint32>();
                    }

                    Player* onlinePlayer = FindPlayerWithContext(player_guid);

                    // The log answers questions about a real player's upgrades. Bots wrote 99.9% of it, about
                    // 21,000 rows a day, and nothing reads those.
                    if (!onlinePlayer || !onlinePlayer->GetSession() || !onlinePlayer->GetSession()->IsBot())
                    {
                        uint16 new_ilvl = state->upgraded_item_level;
                        if (new_ilvl == 0 && state->base_item_level != 0)
                        {
                            new_ilvl = state->base_item_level;
                            for (uint8 level = 1; level <= state->upgrade_level; ++level)
                                new_ilvl += GetIlvlIncrease(state->tier_id, level);
                        }

                        CharacterDatabase.Execute(
                            "INSERT INTO {} (player_guid, item_guid, item_id, upgrade_from, upgrade_to, essence_cost, "
                            "token_cost, base_ilvl, old_ilvl, new_ilvl, old_stat_multiplier, new_stat_multiplier, "
                            "timestamp, season_id) "
                            "VALUES ({}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {:.6f}, {:.6f}, {}, {})",
                            ITEM_UPGRADE_LOG_TABLE,
                            state->player_guid, state->item_guid, item_entry,
                            static_cast<uint32>(old_level), static_cast<uint32>(state->upgrade_level),
                            essence_cost, token_cost, base_ilvl, old_ilvl, new_ilvl,
                            static_cast<double>(old_multiplier), static_cast<double>(state->stat_multiplier),
                            static_cast<uint32>(state->last_upgraded_at), state->season);
                    }

                    if (onlinePlayer)
                        ForcePlayerStatUpdate(onlinePlayer);

                    // Award artifact mastery points for Phase 4B progression system
                    uint32 mastery_points = 0;
                    switch (tier)
                    {
                        case TIER_LEVELING:           mastery_points = 1; break;
                        case TIER_HEROIC:             mastery_points = 2; break;
                        case TIER_HEIRLOOM:           mastery_points = 6; break;
                        case TIER_HYJAL_PROGRESSION:  mastery_points = 3; break;
                        case TIER_HYJAL_ENDGAME:      mastery_points = 4; break;
                        case TIER_PANDARIA_ENDGAME:   mastery_points = 5; break;
                        default:                      mastery_points = 1; break;
                    }

                    // Award bonus points for reaching certain upgrade milestones
                    if (next_level % 5 == 0)
                        mastery_points *= 2; // Double points at levels 5, 10, 15

                    CharacterDatabase.Execute(
                        "INSERT INTO dc_player_artifact_mastery (player_guid, artifact_id, mastery_points) "
                        "VALUES ({}, {}, {}) "
                        "ON DUPLICATE KEY UPDATE mastery_points = mastery_points + {}",
                        player_guid, item_entry, mastery_points, mastery_points);

                    LOG_DEBUG("scripts.dc", "ItemUpgrade: Player {} upgraded item {} to level {} and earned {} mastery points",
                            player_guid, item_guid, next_level, mastery_points);

                    stats.upgrades_performed++;
                    stats.db_writes++; // For the logs and mastery
                    return true;
                }
                catch (std::exception const& e)
                {
                    LOG_ERROR("scripts.dc", "ItemUpgrade: Failed to upgrade item {} for player {}: {}", item_guid, player_guid, e.what());
                    return false;
                }
            }

            bool AddCurrency(uint32 player_guid, CurrencyType currency, uint32 amount, uint32 /*season*/) override
            {
                if (amount == 0)
                    return true;

                if (player_guid == 0)
                    return false;

                // AzerothCore Standard: Use inventory items directly as currency
                Player* player = FindPlayerWithContext(player_guid);
                if (!player)
                    return false;

                uint32 itemId = GetCurrencyItemId(currency);

                // Check inventory space
                ItemPosCountVec dest;
                InventoryResult msg = player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, itemId, amount);
                if (msg != EQUIP_ERR_OK)
                {
                    player->SendEquipError(msg, nullptr, nullptr, itemId);
                    return false;
                }

                player->AddItem(itemId, amount);
                LOG_DEBUG("scripts.dc", "ItemUpgrade: Added {} items ({}) to player {}", amount, itemId, player_guid);
                return true;
            }

            bool RemoveCurrency(uint32 player_guid, CurrencyType currency, uint32 amount, uint32 /*season*/) override
            {
                if (player_guid == 0 || amount == 0)
                    return amount == 0;

                // AzerothCore Standard: Use inventory items directly as currency
                Player* player = FindPlayerWithContext(player_guid);
                if (!player)
                    return false;

                uint32 itemId = GetCurrencyItemId(currency);

                // Check if player has enough that the destroy below can actually take
                if (GetSpendableItemCount(player, itemId) < amount)
                    return false;

                player->DestroyItemCount(itemId, amount, true);
                LOG_DEBUG("scripts.dc", "ItemUpgrade: Removed {} items ({}) from player {}", amount, itemId, player_guid);
                return true;
            }

            uint32 GetCurrency(uint32 player_guid, CurrencyType currency, uint32 /*season*/) override
            {
                if (player_guid == 0)
                    return 0;

                // AzerothCore Standard: Use inventory items directly as currency
                Player* player = FindPlayerWithContext(player_guid);
                if (!player)
                    return 0;

                uint32 itemId = GetCurrencyItemId(currency);
                return player->GetItemCount(itemId);
            }

            // ====================================================================
            // Item State Functions
            // ====================================================================

            ItemUpgradeState* GetCachedItemUpgradeState(uint32 item_guid) override
            {
                if (ItemUpgradeState* cached = item_state_cache.Get(item_guid))
                {
                    stats.cache_hits++;
                    return cached;
                }

                stats.cache_misses++;
                return nullptr;
            }

            ItemUpgradeState* GetItemUpgradeState(uint32 item_guid) override
            {
                // Check cache first
                if (ItemUpgradeState* cached = item_state_cache.Get(item_guid))
                {
                    stats.cache_hits++;
                    return cached;
                }

                stats.cache_misses++;
                stats.db_reads++;

                // Load from database
                QueryResult result = CharacterDatabase.Query(
                    "SELECT item_guid, player_guid, base_item_name, tier_id, upgrade_level, tokens_invested, essence_invested, "
                    "stat_multiplier, first_upgraded_at, last_upgraded_at, season "
                    "FROM {} WHERE item_guid = {}",
                    ITEM_UPGRADES_TABLE, item_guid);

                if (!result)
                {
                    LOG_DEBUG("scripts.dc", "ItemUpgrade: Item {} not in upgrade database - creating default state", item_guid);

                    ItemUpgradeState default_state;
                    default_state.item_guid = item_guid;
                    default_state.has_persisted_state = false;
                    EnsureStateMetadata(default_state);
                    if (default_state.tier_id == 0 || default_state.tier_id == TIER_INVALID)
                        default_state.tier_id = TIER_LEVELING;

                    item_state_cache.Set(item_guid, default_state);
                    return item_state_cache.Get(item_guid);
                }

                ItemUpgradeState state;
                Field* fields = result->Fetch();
                state.item_guid = fields[0].Get<uint32>();
                state.player_guid = fields[1].Get<uint32>();
                state.base_item_name = fields[2].Get<std::string>();
                state.tier_id = fields[3].Get<uint8>();
                state.upgrade_level = fields[4].Get<uint8>();
                state.tokens_invested = fields[5].Get<uint32>();
                state.essence_invested = fields[6].Get<uint32>();
                state.stat_multiplier = fields[7].Get<float>();
                state.first_upgraded_at = fields[8].Get<time_t>();
                state.last_upgraded_at = fields[9].Get<time_t>();
                state.season = fields[10].Get<uint32>();
                state.has_persisted_state = true;

                EnsureStateMetadata(state, state.player_guid);

                // Cache and return
                item_state_cache.Set(item_guid, state);
                return item_state_cache.Get(item_guid);
            }

            void PrefetchPlayerItemStatesAsync(uint32 player_guid) override
            {
                if (!player_guid)
                    return;

                // Keyed by player_guid rather than by a list of item guids, so this can run
                // from OnPlayerLoadFromDB -- before _LoadInventory exists to enumerate.
                // item_instance is joined in to supply item_entry directly; without it the
                // continuation's EnsureStateMetadata would fall back to a blocking
                // per-item item_instance SELECT on the world thread, which is the very
                // cost this prefetch exists to remove. An INNER JOIN: a row whose item is gone
                // has no entry to supply and took exactly that fallback, one query per row.
                std::string sql = Acore::StringFormat(
                    "SELECT u.item_guid, u.player_guid, u.base_item_name, u.tier_id, u.upgrade_level, "
                    "u.tokens_invested, u.essence_invested, u.stat_multiplier, u.first_upgraded_at, "
                    "u.last_upgraded_at, u.season, ii.itemEntry "
                    "FROM {} u INNER JOIN item_instance ii ON ii.guid = u.item_guid "
                    "WHERE u.player_guid = {}",
                    ITEM_UPGRADES_TABLE, player_guid);

                DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(sql)
                    .WithCallback([this, player_guid](QueryResult result)
                {
                    if (!result)
                        return;

                    bool warmed = false;
                    do
                    {
                        Field* fields = result->Fetch();
                        ItemUpgradeState state;
                        state.item_guid = fields[0].Get<uint32>();
                        state.player_guid = fields[1].Get<uint32>();
                        state.base_item_name = fields[2].Get<std::string>();
                        state.tier_id = fields[3].Get<uint8>();
                        state.upgrade_level = fields[4].Get<uint8>();
                        state.tokens_invested = fields[5].Get<uint32>();
                        state.essence_invested = fields[6].Get<uint32>();
                        state.stat_multiplier = fields[7].Get<float>();
                        state.first_upgraded_at = fields[8].Get<time_t>();
                        state.last_upgraded_at = fields[9].Get<time_t>();
                        state.season = fields[10].Get<uint32>();
                        state.item_entry = fields[11].Get<uint32>();
                        state.has_persisted_state = true;

                        if (state.player_guid == 0)
                            state.player_guid = player_guid;

                        if ((state.tier_id == 0 || state.tier_id == TIER_INVALID) && state.item_entry)
                        {
                            uint8 mappedTier = GetItemTier(state.item_entry);
                            state.tier_id = (mappedTier == TIER_INVALID) ? static_cast<uint8>(TIER_LEVELING) : mappedTier;
                        }

                        if (state.item_entry)
                        {
                            if (ItemTemplate const* itemTemplate = sObjectMgr->GetItemTemplate(state.item_entry))
                            {
                                if (state.base_item_level == 0)
                                    state.base_item_level = itemTemplate->ItemLevel;
                                if (state.base_item_name.empty() && !itemTemplate->Name1.empty())
                                    state.base_item_name = itemTemplate->Name1;
                            }
                        }

                        EnsureStateMetadata(state, state.player_guid);

                        // Don't clobber a state that appeared meanwhile (e.g. an upgrade
                        // committed between the query going out and landing).
                        if (!item_state_cache.Get(state.item_guid))
                        {
                            item_state_cache.Set(state.item_guid, state);
                            warmed = true;
                        }
                    } while (result->NextRow());

                    if (!warmed)
                        return;

                    // The stat hooks ran cache-cold during LoadFromDB and applied base
                    // stats. Now that the multipliers are resident, recompute so the
                    // player actually sees their upgrades.
                    if (Player* onlinePlayer = FindPlayerWithContext(player_guid))
                        ForcePlayerStatUpdate(onlinePlayer);
                }));
            }

            void PrefetchItemStatesAsync(std::vector<std::pair<uint32, uint32>> items, uint32 owner_guid) override
            {
                std::vector<std::pair<uint32, uint32>> missing;
                missing.reserve(items.size());
                for (auto const& [itemGuid, itemEntry] : items)
                    if (itemGuid && !item_state_cache.Get(itemGuid))
                        missing.emplace_back(itemGuid, itemEntry);

                if (missing.empty())
                    return;

                std::ostringstream guidList;
                for (size_t i = 0; i < missing.size(); ++i)
                {
                    if (i)
                        guidList << ",";
                    guidList << missing[i].first;
                }

                std::string sql = Acore::StringFormat(
                    "SELECT item_guid, player_guid, base_item_name, tier_id, upgrade_level, tokens_invested, essence_invested, "
                    "stat_multiplier, first_upgraded_at, last_upgraded_at, season "
                    "FROM {} WHERE item_guid IN ({})",
                    ITEM_UPGRADES_TABLE, guidList.str());

                // Continuation runs on the world thread (DC addon query
                // processor). Known entry/owner are pre-filled so
                // EnsureStateMetadata never falls back to its blocking
                // item_instance lookup.
                DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(sql)
                    .WithCallback([this, missing, owner_guid](QueryResult result)
                {
                    std::unordered_map<uint32, uint32> entryByGuid;
                    for (auto const& [itemGuid, itemEntry] : missing)
                        entryByGuid[itemGuid] = itemEntry;

                    auto prefill = [&](ItemUpgradeState& state)
                    {
                        if (state.player_guid == 0)
                            state.player_guid = owner_guid;

                        auto it = entryByGuid.find(state.item_guid);
                        uint32 itemEntry = it != entryByGuid.end() ? it->second : 0;
                        if (state.item_entry == 0)
                            state.item_entry = itemEntry;

                        if ((state.tier_id == 0 || state.tier_id == TIER_INVALID) && itemEntry)
                        {
                            uint8 mappedTier = GetItemTier(itemEntry);
                            if (mappedTier == TIER_INVALID)
                                mappedTier = TIER_LEVELING;
                            state.tier_id = mappedTier;
                        }

                        if (itemEntry)
                        {
                            if (ItemTemplate const* itemTemplate = sObjectMgr->GetItemTemplate(itemEntry))
                            {
                                if (state.base_item_level == 0)
                                    state.base_item_level = itemTemplate->ItemLevel;
                                if (state.base_item_name.empty() && !itemTemplate->Name1.empty())
                                    state.base_item_name = itemTemplate->Name1;
                            }
                        }
                    };

                    std::unordered_set<uint32> seen;
                    bool warmedUpgrade = false;
                    if (result)
                    {
                        do
                        {
                            Field* fields = result->Fetch();
                            ItemUpgradeState state;
                            state.item_guid = fields[0].Get<uint32>();
                            state.player_guid = fields[1].Get<uint32>();
                            state.base_item_name = fields[2].Get<std::string>();
                            state.tier_id = fields[3].Get<uint8>();
                            state.upgrade_level = fields[4].Get<uint8>();
                            state.tokens_invested = fields[5].Get<uint32>();
                            state.essence_invested = fields[6].Get<uint32>();
                            state.stat_multiplier = fields[7].Get<float>();
                            state.first_upgraded_at = fields[8].Get<time_t>();
                            state.last_upgraded_at = fields[9].Get<time_t>();
                            state.season = fields[10].Get<uint32>();
                            state.has_persisted_state = true;

                            seen.insert(state.item_guid);
                            prefill(state);
                            EnsureStateMetadata(state, state.player_guid);

                            // Don't clobber a state that appeared meanwhile
                            // (e.g. an upgrade committed since the query).
                            if (!item_state_cache.Get(state.item_guid))
                            {
                                item_state_cache.Set(state.item_guid, state);
                                warmedUpgrade |= state.upgrade_level > 0 && state.stat_multiplier > 1.0f;
                            }
                        } while (result->NextRow());
                    }

                    for (auto const& [itemGuid, itemEntry] : missing)
                    {
                        (void)itemEntry;
                        if (seen.count(itemGuid) || item_state_cache.Get(itemGuid))
                            continue;

                        ItemUpgradeState state;
                        state.item_guid = itemGuid;
                        state.has_persisted_state = false;
                        prefill(state);
                        EnsureStateMetadata(state);
                        if (state.tier_id == 0 || state.tier_id == TIER_INVALID)
                            state.tier_id = TIER_LEVELING;

                        item_state_cache.Set(itemGuid, state);
                    }

                    // The item was equipped cache-cold and applied at its base stats: recompute now
                    // that the multiplier is resident, as PrefetchPlayerItemStatesAsync does.
                    if (warmedUpgrade)
                        if (Player* onlinePlayer = FindPlayerWithContext(owner_guid))
                            ForcePlayerStatUpdate(onlinePlayer);
                }));
            }

            bool BuildTooltipSnapshot(Item* item,
                ItemUpgradeTooltipSnapshot& out) override
            {
                out = ItemUpgradeTooltipSnapshot{};

                if (!item)
                    return false;

                uint32 item_guid = item->GetGUID().GetCounter();
                if (ItemUpgradeTooltipSnapshot* cached =
                        tooltip_snapshot_cache.Get(item_guid))
                {
                    out = *cached;
                    return true;
                }

                if (!BuildTooltipSnapshotUncached(item, out))
                    return false;

                tooltip_snapshot_cache.Set(item_guid, out);
                return true;
            }

            uint32 GetTooltipRevision(uint32 item_guid) override
            {
                return EnsureTooltipRevision(item_guid);
            }

            void InvalidateTooltipSnapshot(uint32 item_guid) override
            {
                if (item_guid == 0)
                    return;

                BumpTooltipRevision(item_guid);
                tooltip_snapshot_cache.Invalidate(item_guid);
            }

            void InvalidateItemCaches(uint32 item_guid) override
            {
                if (item_guid == 0)
                    return;

                item_state_cache.Invalidate(item_guid);
                InvalidateTooltipSnapshot(item_guid);
            }

            bool SetItemUpgradeLevel(uint32 item_guid, uint8 level) override
            {
                ItemUpgradeState* state = GetItemUpgradeState(item_guid);
                if (!state)
                    return false;

                EnsureStateMetadata(*state, state->player_guid);

                uint8 max_level = GetTierMaxLevel(state->tier_id);
                if (level > max_level)
                    return false;

                state->upgrade_level = level;
                state->stat_multiplier = StatScalingCalculator::GetFinalMultiplier(
                    level, state->tier_id);

                if (state->base_item_level != 0)
                {
                    uint16 upgraded = state->base_item_level;
                    for (uint8 i = 1; i <= state->upgrade_level; ++i)
                        upgraded += GetIlvlIncrease(state->tier_id, i);
                    state->upgraded_item_level = upgraded;
                }

                SaveItemUpgrade(item_guid);
                return true;
            }

            float GetStatMultiplier(uint32 item_guid) override
            {
                ItemUpgradeState* state = GetItemUpgradeState(item_guid);
                if (!state)
                    return 1.0f;

                return state->stat_multiplier;
            }

            uint16 GetIlvlIncrease(uint8 tier_id, uint8 upgrade_level) override
            {
                if (upgrade_level > MAX_UPGRADE_LEVEL || upgrade_level == 0)
                    return 0;

                uint16 key = (static_cast<uint16>(tier_id) << 8) | upgrade_level;
                auto it = upgrade_costs.find(key);
                if (it != upgrade_costs.end())
                    return it->second.ilvl_increase;

                // Not in dc_item_upgrade_costs → no ilvl increase for this step.
                return 0;
            }

            uint16 GetUpgradedItemLevel(uint32 item_guid, uint16 base_ilvl) override
            {
                ItemUpgradeState* state = GetItemUpgradeState(item_guid);
                if (!state || state->upgrade_level == 0)
                    return base_ilvl;

                EnsureStateMetadata(*state, state->player_guid);
                if (state->base_item_level == 0)
                    state->base_item_level = base_ilvl;

                // Get iLvL increase per upgrade using database values
                uint16 total_ilvl_increase = 0;
                for (uint8 i = 1; i <= state->upgrade_level; ++i)
                {
                    total_ilvl_increase += GetIlvlIncrease(state->tier_id, i);
                }
                uint16 baseLevel = state->base_item_level != 0 ? state->base_item_level : base_ilvl;
                uint16 upgradedLevel = baseLevel + total_ilvl_increase;
                state->upgraded_item_level = upgradedLevel;
                return upgradedLevel;
            }

            bool GetNextUpgradeCost(uint32 item_guid, uint32& out_essence, uint32& out_tokens) override
            {
                ItemUpgradeState* state = GetItemUpgradeState(item_guid);
                if (!state)
                    return false;

                EnsureStateMetadata(*state, state->player_guid);

                uint8 tier = state->tier_id;
                uint8 max_level = GetTierMaxLevel(tier);

                if (state->upgrade_level >= max_level)
                {
                    out_essence = 0;
                    out_tokens = 0;
                    return false;
                }

                uint8 next_level = state->upgrade_level + 1;
                out_essence = GetEssenceCost(tier, next_level);
                out_tokens = GetUpgradeCost(tier, next_level);
                return true;
            }

            std::string GetUpgradeDisplay(uint32 item_guid) override
            {
                ItemUpgradeState* state = GetItemUpgradeState(item_guid);
                if (!state)
                {
                    std::ostringstream oss;
                    oss << "|cffffd700===== Item Upgrade Status =====|r\n";
                    uint8 default_max = GetTierMaxLevel(TIER_LEVELING);
                    oss << "|cff00ff00Upgrade Level: 0/" << static_cast<int>(default_max) << " (New)|r\n";
                    oss << "|cff00ff00Stat Bonus: +0%|r\n";
                    oss << "|cff00ff00Total Investment: 0 Essence, 0 Tokens|r\n";
                    return oss.str();
                }

                EnsureStateMetadata(*state, state->player_guid);

                uint8 tier = state->tier_id;
                uint8 max_level = GetTierMaxLevel(tier);

                // Calculate stat multiplier
                float multiplier = 1.0f;
                if (state->upgrade_level > 0)
                {
                    multiplier = StatScalingCalculator::GetFinalMultiplier(state->upgrade_level, tier);
                }
                float bonus_percent = (multiplier - 1.0f) * 100.0f;

                // Build display using mechanics helpers
                std::ostringstream oss;
                oss << "|cffffd700===== Item Upgrade Status =====|r\n";
                oss << "|cff00ff00Upgrade Level: " << static_cast<int>(state->upgrade_level) << "/" << static_cast<int>(max_level) << "|r\n";
                oss << "|cff00ff00Stat Bonus: +" << static_cast<int>(std::round(bonus_percent)) << "%|r\n";
                oss << "|cff00ff00Item Level: " << ItemLevelCalculator::GetItemLevelDisplay(state->base_item_level, state->upgraded_item_level) << "|r\n";
                oss << "|cff00ff00Total Investment: " << state->essence_invested << " Essence, " << state->tokens_invested << " Tokens|r\n";

                if (state->upgrade_level < max_level)
                {
                    uint32 next_ess = GetEssenceCost(tier, state->upgrade_level + 1);
                    uint32 next_tok = GetUpgradeCost(tier, state->upgrade_level + 1);
                    oss << "\n|cffffd700Next Upgrade Cost:|r\n";
                    oss << "|cff00ff00Essence: " << next_ess << "|r\n";
                    oss << "|cff00ff00Tokens: " << next_tok << "|r\n";
                }
                else
                {
                    oss << "\n|cffff0000This item is fully upgraded!|r\n";
                }

                return oss.str();
            }

            bool CanUpgradeItem(uint32 item_guid, uint32 player_guid) override
            {
                ItemUpgradeState* state = GetItemUpgradeState(item_guid);
                if (!state)
                    return false; // This should never happen now with default state creation

                EnsureStateMetadata(*state, player_guid);

                // NEW: If this is a newly seen item (player_guid not set), assign ownership
                if (state->player_guid == 0)
                {
                    state->player_guid = player_guid;
                    LOG_DEBUG("scripts.dc", "ItemUpgrade: Assigned item {} to player {}", item_guid, player_guid);
                }

                // Ensure the item belongs to the player
                if (state->player_guid != player_guid)
                {
                    LOG_WARN("scripts.dc", "ItemUpgrade: Item {} belongs to player {}, not {}",
                             item_guid, state->player_guid, player_guid);
                    return false;
                }

                return state->upgrade_level < GetTierMaxLevel(state->tier_id);
            }

            // ====================================================================
            // Tier Functions
            // ====================================================================

            uint8 GetItemTier(uint32 item_id) override
            {
                // 1. Per-item override (dc_item_upgrade_item_overrides).
                //    Pinned tier is authoritative — no ilvl promotion.
                auto it = item_overrides.find(item_id);
                if (it != item_overrides.end())
                    return it->second;

                // 2. ilvl-based tier assignment from dc_item_upgrade_tiers.
                //    Picks the highest tier_id whose [min_ilvl, max_ilvl] range
                //    contains the item's base item level.  Returns TIER_INVALID
                //    (item not upgradeable) if no range matches.
                if (ItemTemplate const* itemTemplate = sObjectMgr->GetItemTemplate(item_id))
                {
                    uint16 itemLevel = itemTemplate->ItemLevel;
                    uint8 matchedTier = TIER_INVALID;
                    for (auto const& [tierId, def] : tier_definitions)
                    {
                        if (def.is_artifact)
                            continue;
                        if (def.min_ilvl == 0 && def.max_ilvl == 0)
                            continue;

                        bool withinMin = itemLevel >= def.min_ilvl;
                        bool withinMax = (def.max_ilvl == 0) || (itemLevel <= def.max_ilvl);
                        if (withinMin && withinMax && tierId > matchedTier)
                            matchedTier = tierId;
                    }
                    return matchedTier;
                }

                return TIER_INVALID;
            }

            uint32 GetUpgradeCost(uint8 tier_id, uint8 upgrade_level) override
            {
                uint8 max_level = GetTierMaxLevel(tier_id);
                if (upgrade_level > max_level || upgrade_level == 0)
                    return 0;

                uint16 key = (static_cast<uint16>(tier_id) << 8) | upgrade_level;
                auto it = upgrade_costs.find(key);
                if (it != upgrade_costs.end())
                    return it->second.token_cost;

                return 0;
            }

            uint32 GetEssenceCost(uint8 tier_id, uint8 upgrade_level) override
            {
                uint8 max_level = GetTierMaxLevel(tier_id);
                if (upgrade_level > max_level || upgrade_level == 0)
                    return 0;

                uint16 key = (static_cast<uint16>(tier_id) << 8) | upgrade_level;
                auto it = upgrade_costs.find(key);
                if (it != upgrade_costs.end())
                    return it->second.essence_cost;

                return 0;
            }

            uint8 GetPlayerHighestTier(uint32 player_guid) override
            {
                if (player_guid == 0)
                    return TIER_LEVELING;

                try
                {
                    // Query for the highest tier among player's upgraded items
                    QueryResult result = CharacterDatabase.Query(
                        "SELECT MAX(tier_id) FROM {} WHERE player_guid = {}",
                        ITEM_UPGRADES_TABLE, player_guid);

                    if (result && result->GetRowCount() > 0)
                    {
                        uint8 highest_tier = result->Fetch()[0].Get<uint8>();
                        return highest_tier > 0 ? highest_tier : static_cast<uint8>(TIER_LEVELING);
                    }

                    // If no upgraded items found, return default tier
                    return TIER_LEVELING;
                }
                catch (std::exception const& e)
                {
                    LOG_ERROR("scripts.dc", "ItemUpgrade: Failed to get highest tier for player {}: {}", player_guid, e.what());
                    return TIER_LEVELING;
                }
            }

            uint8 GetTierMaxLevel(uint8 tier_id) override
            {
                auto it = tier_definitions.find(tier_id);
                if (it != tier_definitions.end())
                    return it->second.max_upgrade_level;

                return MAX_UPGRADE_LEVEL;
            }

            TierDefinition const* GetTierDefinition(uint8 tier_id) override
            {
                auto it = tier_definitions.find(tier_id);
                if (it != tier_definitions.end())
                    return &it->second;

                return nullptr;
            }

            // ====================================================================
            // Artifact Functions
            // ====================================================================

            ChaosArtifact* GetArtifact(uint32 artifact_id) override
            {
                auto it = artifacts.find(artifact_id);
                if (it != artifacts.end())
                    return &it->second;

                return nullptr;
            }

            std::vector<ChaosArtifact*> GetArtifactsByLocation(std::string const& location) override
            {
                std::vector<ChaosArtifact*> result;
                for (auto& [id, artifact] : artifacts)
                {
                    if (artifact.location_name == location)
                        result.push_back(&artifact);
                }
                return result;
            }

            bool DiscoverArtifact(uint32 player_guid, uint32 artifact_id) override
            {
                try
                {
                    CharacterDatabase.Execute(
                        "INSERT IGNORE INTO dc_player_artifact_discoveries (player_guid, artifact_id) "
                        "VALUES ({}, {})",
                        player_guid, artifact_id);
                }
                catch (...)
                {
                    LOG_DEBUG("scripts.dc", "ItemUpgrade: dc_player_artifact_discoveries table not found");
                    return false;
                }

                return true;
            }

            // ====================================================================
            // Database Functions
            // ====================================================================

            void LoadUpgradeData(uint32 season) override
            {
                LOG_INFO("scripts.dc", "ItemUpgrade: Loading upgrade data for season {}", season);

                // Initialize Schema Checks (Performance Optimization)
                // Check if critical indexes exist
                QueryResult indexCheck = CharacterDatabase.Query("SHOW INDEX FROM " + std::string(ITEM_UPGRADES_TABLE) + " WHERE Key_name = 'idx_tier'");
                if (!indexCheck)
                {
                    LOG_WARN("scripts.dc", "ItemUpgrade: [PERFORMANCE] Missing index 'idx_tier' on table '{}'. Recommend: ALTER TABLE {} ADD INDEX idx_tier (tier_id);", ITEM_UPGRADES_TABLE, ITEM_UPGRADES_TABLE);
                }

                // NOTE: dc_player_upgrade_tokens table deprecated - using item-based currency

                tier_definitions.clear();
                upgrade_costs.clear();
                item_overrides.clear();
                artifacts.clear();

                // Load tier definitions
                QueryResult result = WorldDatabase.Query(
                    "SELECT tier_id, tier_name, min_ilvl, max_ilvl, max_upgrade_level, stat_multiplier_max, "
                    "upgrade_cost_per_level, source_content, is_artifact FROM dc_item_upgrade_tiers WHERE season = {}",
                    season);
                if (result)
                {
                    uint32 count = 0;
                    do
                    {
                        Field* fields = result->Fetch();
                        uint8 tier_id = fields[0].Get<uint8>();
                        uint16 min_ilvl = fields[2].Get<uint16>();
                        uint16 max_ilvl = fields[3].Get<uint16>();
                        uint8 max_upgrade_level = fields[4].Get<uint8>();
                        float stat_multiplier_max = fields[5].Get<float>();
                        float configuredBonusPct = 0.0f;
                        bool is_artifact = fields[8].Get<bool>();

                        if (TryGetConfiguredTierMaxStatBonusPct(
                                tier_id, configuredBonusPct))
                        {
                            stat_multiplier_max = StatBonusPctToMultiplier(
                                configuredBonusPct);
                            LOG_INFO(
                                "scripts.dc",
                                "ItemUpgrade: Tier {} stat cap overridden by config to +{}% (x{})",
                                tier_id,
                                configuredBonusPct,
                                stat_multiplier_max);
                        }

                        TierDefinition def;
                        def.tier_id = tier_id;
                        def.min_ilvl = min_ilvl;
                        def.max_ilvl = max_ilvl;
                        def.max_upgrade_level = max_upgrade_level;
                        def.stat_multiplier_max = stat_multiplier_max;
                        def.is_artifact = is_artifact;

                        tier_definitions[tier_id] = def;
                        count++;
                    } while (result->NextRow());

                    LOG_INFO("scripts.dc", "ItemUpgrade: Loaded {} tier definitions", count);
                }
                else
                {
                    LOG_ERROR("scripts.dc", "ItemUpgrade: No tier definitions found. Check table 'dc_item_upgrade_tiers' and season {}", season);
                }

                // Load upgrade costs
                result = WorldDatabase.Query(
                    "SELECT tier_id, upgrade_level, token_cost, essence_cost, ilvl_increase, stat_increase_percent FROM dc_item_upgrade_costs WHERE season = {}",
                    season);
                if (result)
                {
                    uint32 count = 0;
                    do
                    {
                        Field* fields = result->Fetch();
                        uint8 tier_id = fields[0].Get<uint8>();
                        uint8 upgrade_level = fields[1].Get<uint8>();
                        uint32 token_cost = fields[2].Get<uint32>();
                        uint32 essence_cost = fields[3].Get<uint32>();
                        uint16 ilvl_increase = fields[4].Get<uint16>();
                        float stat_increase = fields[5].Get<float>();

                        // Store in upgrade_costs map
                        uint16 key = (static_cast<uint16>(tier_id) << 8) | upgrade_level;
                        upgrade_costs[key] = UpgradeCost{tier_id, upgrade_level, token_cost, essence_cost, ilvl_increase, stat_increase, season};

                        count++;
                    } while (result->NextRow());

                    LOG_INFO("scripts.dc", "ItemUpgrade: Loaded {} upgrade cost entries", count);
                }
                else
                {
                    LOG_ERROR("scripts.dc", "ItemUpgrade: No upgrade costs found. Check table 'dc_item_upgrade_costs' and season {}", season);
                }

                // Load per-item tier pins (overrides ilvl-based assignment; pinned tier is final).
                // Table: dc_item_upgrade_item_overrides (replaces dc_item_templates_upgrade).
                result = WorldDatabase.Query(
                    "SELECT item_id, tier_id FROM dc_item_upgrade_item_overrides "
                    "WHERE is_active = 1 AND season = {}",
                    season);
                if (result)
                {
                    uint32 count = 0;
                    do
                    {
                        Field* fields = result->Fetch();
                        uint32 item_id = fields[0].Get<uint32>();
                        uint8 tier_id  = fields[1].Get<uint8>();

                        item_overrides[item_id] = tier_id;
                        count++;
                    } while (result->NextRow());

                    LOG_INFO("scripts.dc", "ItemUpgrade: Loaded {} item tier overrides", count);
                }
                else
                {
                    LOG_INFO("scripts.dc", "ItemUpgrade: No item tier overrides found in 'dc_item_upgrade_item_overrides' (season {}). Items will be tiered by ilvl only.", season);
                }

                // Load artifacts
                result = WorldDatabase.Query(
                    "SELECT item_id, artifact_name, artifact_rarity, power_level, is_active "
                    "FROM dc_chaos_artifact_items WHERE is_active = 1");
                if (result)
                {
                    uint32 count = 0;
                    do
                    {
                        Field* fields = result->Fetch();
                        uint32 item_id = fields[0].Get<uint32>();
                        std::string artifact_name = fields[1].Get<std::string>();
                        std::string artifact_rarity = fields[2].Get<std::string>();
                        uint8 power_level = fields[3].Get<uint8>();
                        bool is_active = fields[4].Get<bool>();

                        // Deployed schema uses item_id as the primary key; core uses artifact_id as an identifier.
                        // Treat the item_id as the artifact_id.
                        uint32 artifact_id = item_id;

                        // Map enum rarity string to a numeric quality-like value.
                        uint8 rarity = 3; // rare
                        if (artifact_rarity == "common")
                            rarity = 1;
                        else if (artifact_rarity == "uncommon")
                            rarity = 2;
                        else if (artifact_rarity == "rare")
                            rarity = 3;
                        else if (artifact_rarity == "epic")
                            rarity = 4;
                        else if (artifact_rarity == "legendary")
                            rarity = 5;

                        ChaosArtifact artifact;
                        artifact.artifact_id = artifact_id;
                        artifact.artifact_name = artifact_name;
                        artifact.item_id = item_id;
                        artifact.rarity = rarity;
                        artifact.is_active = is_active;
                        artifact.season = season;

                        // Fields not present in the deployed world schema. Keep safe defaults.
                        artifact.cosmetic_variant = 0;
                        artifact.location_name.clear();
                        artifact.location_type.clear();
                        artifact.essence_cost = 250u * std::max<uint32>(1u, power_level);

                        artifacts[artifact_id] = artifact;
                        count++;
                    } while (result->NextRow());

                    LOG_INFO("scripts.dc", "ItemUpgrade: Loaded {} chaos artifacts", count);
                }
                else
                {
                    LOG_WARN("scripts.dc", "ItemUpgrade: No chaos artifacts found. Check table 'dc_chaos_artifact_items'");
                }

                LOG_INFO("scripts.dc", "ItemUpgrade: Data loading complete for season {}", season);
            }

            void SaveItemUpgrade(uint32 item_guid) override
            {
                SaveItemUpgradeState(item_guid, false);
            }

            void SaveItemUpgradeSync(uint32 item_guid) override
            {
                SaveItemUpgradeState(item_guid, true);
            }

            void SaveItemUpgradeState(uint32 item_guid, bool synchronous)
            {
                ItemUpgradeState* state = GetItemUpgradeState(item_guid);
                if (!state)
                    return;

                if (state->base_item_name.empty())
                    EnsureStateMetadata(*state, state->player_guid);

                if (PersistItemUpgradeState(*state, synchronous))
                    InvalidateTooltipSnapshot(item_guid);
            }

            void SavePlayerCurrency(uint32 player_guid, uint32 season) override
            {
                // Currency is already auto-saved by AddCurrency/RemoveCurrency
                // This function is here for manual flush if needed
                LOG_DEBUG("scripts.dc", "ItemUpgrade: Currency flush for player {} season {}", player_guid, season);
            }

            // =================================================================
            // Cache Management
            // =================================================================

            void InvalidatePlayerItems(uint32 player_guid)
            {
                // Remove all cached item states for this player
                // Using shared InvalidateIf capability
                item_state_cache.InvalidateIf([player_guid](uint32 const& /*key*/, ItemUpgradeState const& state) {
                    return state.player_guid == player_guid;
                });
            }

            size_t GetCacheSize() const { return item_state_cache.Size(); }
        };

        // =====================================================================
        // Singleton Implementation
        // =====================================================================

        static UpgradeManagerImpl* _upgrade_manager = nullptr;

        UpgradeManager* sUpgradeManager()
        {
            if (!_upgrade_manager)
                _upgrade_manager = new UpgradeManagerImpl();

            return _upgrade_manager;
        }

        // Backwards-compatible wrapper to match header declaration
        UpgradeManager* GetUpgradeManager()
        {
            return sUpgradeManager();
        }
        void AddSC_ItemUpgradeManager()
        {
        }

    } // namespace ItemUpgrade
} // namespace DarkChaos

void AddSC_ItemUpgradeManager()
{
    DarkChaos::ItemUpgrade::AddSC_ItemUpgradeManager();
}
