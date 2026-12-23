/*
 * DarkChaos Item Upgrade - Advanced Features Implementation (Phase 4D)
 *
 * Implements:
 * - Respec system (reset upgrades)
 * - Guild upgrade statistics
 *
 * Author: DarkChaos Development Team
 * Date: November 5, 2025
 */

#include "Player.h"
#include "DatabaseEnv.h"
#include "Log.h"
#include "ItemUpgradeAdvanced.h"
#include "ItemUpgradeManager.h"
#include "Item.h"
#include "ObjectAccessor.h"
#include "Timer.h"
#include "DC/CrossSystem/SeasonResolver.h"
#include <ctime>
#include <vector>

namespace DarkChaos { namespace ItemUpgrade {

// =====================================================================
// Respec Manager Implementation
// =====================================================================

class RespecManagerImpl : public RespecManager
{
private:
    RespecConfig config;

public:
    RespecManagerImpl() = default;

    // `player_guid` in the upgrade table is the last upgrader, not the current owner: an
    // upgraded item that was sold, traded or mailed keeps the seller's row. Only an item the
    // player holds right now and is not offering in a trade window may be refunded and reset.
    static bool IsHeldForRespec(Player* player, uint32 item_guid)
    {
        Item* item = player ? player->GetItemByGuid(ObjectGuid::Create<HighGuid::Item>(item_guid)) : nullptr;
        return item && !item->IsInTrade();
    }

    bool CanRespec(uint32 player_guid) override
    {
        if (!config.allow_full_respec)
            return false;

        // Check cooldown
        if (GetRespecCooldown(player_guid) > 0)
            return false;

        // Check daily limit
        if (GetRespecCountToday(player_guid) >= config.daily_respec_limit)
            return false;

        return true;
    }

    bool RespecItem(uint32 player_guid, uint32 item_guid) override
    {
        if (!IsHeldForRespec(ObjectAccessor::FindPlayerByLowGUID(player_guid), item_guid))
            return false;

        // Get current upgrade level
        QueryResult result = CharacterDatabase.Query(
            "SELECT upgrade_level, essence_invested, tokens_invested, season, tier_id "
            "FROM {} WHERE player_guid = {} AND item_guid = {}",
            ITEM_UPGRADES_TABLE, player_guid, item_guid);

        if (!result)
            return false;

        Field* fields = result->Fetch();
        uint8 current_level = fields[0].Get<uint8>();
        uint32 essence_invested = fields[1].Get<uint32>();
        uint32 tokens_invested = fields[2].Get<uint32>();
        uint32 season = fields[3].Get<uint32>();
        uint8 tier_id = fields[4].Get<uint8>();
        if (season == 0)
            season = GetCurrentSeasonId();

        // Reset first and synchronously: the cache is dropped below, and the next read (another
        // respec, or an upgrade sent in the same burst) must not see the old level from the DB.
        CharacterDatabase.DirectExecute(
            "UPDATE {} "
            "SET upgrade_level = 0, stat_multiplier = 1.0, "
            "essence_invested = 0, tokens_invested = 0 "
            "WHERE player_guid = {} AND item_guid = {}",
            ITEM_UPGRADES_TABLE, player_guid, item_guid);

        if (UpgradeManager* mgr = GetUpgradeManager())
            mgr->InvalidateItemCaches(item_guid);

        // Calculate refund
        if (config.refund_on_respec)
        {
            uint32 essence_refund = (essence_invested * config.refund_percent) / 100;
            uint32 tokens_refund = (tokens_invested * config.refund_percent) / 100;

            // 🔴 `tokens_invested` is the generic non-essence ledger, NOT necessarily
            // DC Item Upgrade Tokens -- a T4/T5 item paid its cost in Emberwood Sap
            // and recorded it there. Refunding CURRENCY_UPGRADE_TOKEN unconditionally
            // would let a player pay in sap and cash out in tokens. Resolve the
            // currency from the item's own tier instead.
            CurrencyType const refund_currency = GetTierCurrency(tier_id);

            // Add currency back to player using item-based system
            auto mgr = GetUpgradeManager();
            if (mgr)
            {
                if (essence_refund > 0 &&
                    !mgr->AddCurrency(player_guid, CURRENCY_ARTIFACT_ESSENCE, essence_refund, season))
                    LOG_ERROR("scripts.dc", "ItemUpgrade: Respec refund of {} essence for player {} (item {}) failed",
                        essence_refund, player_guid, item_guid);
                if (tokens_refund > 0 && refund_currency != CURRENCY_ARTIFACT_ESSENCE &&
                    !mgr->AddCurrency(player_guid, refund_currency, tokens_refund, season))
                    LOG_ERROR("scripts.dc", "ItemUpgrade: Respec refund of {} x currency {} for player {} (item {}) failed",
                        tokens_refund, static_cast<uint32>(refund_currency), player_guid, item_guid);

                LOG_INFO("scripts.dc", "ItemUpgrade: Respec refund for player {} (tier {}) - {} of currency {}, {} essence",
                    player_guid, tier_id, tokens_refund, static_cast<uint32>(refund_currency), essence_refund);
            }
        }

        // Record respec
        CharacterDatabase.Execute(
            "INSERT INTO dc_respec_history "
            "(player_guid, item_guid, previous_level, essence_refunded, tokens_refunded, timestamp) "
            "VALUES ({}, {}, {}, {}, {}, UNIX_TIMESTAMP())",
            player_guid, item_guid, current_level,
            (essence_invested * config.refund_percent) / 100,
            (tokens_invested * config.refund_percent) / 100);

        return true;
    }

    bool RespecAll(uint32 player_guid) override
    {
        if (!CanRespec(player_guid))
            return false;

        // Get all upgraded items
        QueryResult result = CharacterDatabase.Query(
            "SELECT item_guid, essence_invested, tokens_invested "
            "FROM {} WHERE player_guid = {} AND upgrade_level > 0",
            ITEM_UPGRADES_TABLE, player_guid);

        if (!result)
            return false;

        Player* player = ObjectAccessor::FindPlayerByLowGUID(player_guid);
        if (!player)
            return false;

        struct RespecRow
        {
            uint32 itemGuid;
            uint32 essence;
            uint32 tokens;
        };

        std::vector<RespecRow> rows;
        do
        {
            Field* fields = result->Fetch();
            uint32 const item_guid = fields[0].Get<uint32>();
            if (IsHeldForRespec(player, item_guid))
                rows.push_back({ item_guid, fields[1].Get<uint32>(), fields[2].Get<uint32>() });
        } while (result->NextRow());

        if (rows.empty())
            return false;

        // The configured cost: the confirmation prompt always showed it, but it was never taken.
        // Charged before the refunds, both currencies or neither, and handed back below if no
        // item ends up reset.
        if (!ChargeRespecCost(player, player_guid))
            return false;

        uint32 total_essence = 0;
        uint32 total_tokens = 0;
        uint32 respecced = 0;

        for (RespecRow const& row : rows)
        {
            if (!RespecItem(player_guid, row.itemGuid))
                continue;

            total_essence += row.essence;
            total_tokens += row.tokens;
            ++respecced;
        }

        if (!respecced)
        {
            RefundRespecCost(player_guid);
            return false;
        }

        // The equipped items are at level 0 now: take their old bonus off the character.
        ForcePlayerStatUpdate(player);

        // Record full respec. Synchronous: CanRespec reads this log for the cooldown and the
        // daily limit, so a second command right behind this one must already see the row.
        CharacterDatabase.DirectExecute(
            "INSERT INTO dc_respec_log "
            "(player_guid, respec_type, total_essence_refunded, total_tokens_refunded, timestamp) "
            "VALUES ({}, 'FULL', {}, {}, UNIX_TIMESTAMP())",
            player_guid,
            (total_essence * config.refund_percent) / 100,
            (total_tokens * config.refund_percent) / 100);

        return true;
    }

    bool ChargeRespecCost(Player* player, uint32 player_guid)
    {
        uint32 const costTokens = config.respec_cost_tokens;
        uint32 const costEssence = config.respec_cost_essence;
        if (!costTokens && !costEssence)
            return true;

        UpgradeManager* mgr = GetUpgradeManager();
        if (!mgr)
            return false;

        if (GetSpendableItemCount(player, GetCurrencyItemId(CURRENCY_UPGRADE_TOKEN)) < costTokens
            || GetSpendableItemCount(player, GetCurrencyItemId(CURRENCY_ARTIFACT_ESSENCE)) < costEssence)
            return false;

        uint32 const season = GetCurrentSeasonId();
        if (costTokens && !mgr->RemoveCurrency(player_guid, CURRENCY_UPGRADE_TOKEN, costTokens, season))
            return false;

        if (costEssence && !mgr->RemoveCurrency(player_guid, CURRENCY_ARTIFACT_ESSENCE, costEssence, season))
        {
            if (costTokens)
                mgr->AddCurrency(player_guid, CURRENCY_UPGRADE_TOKEN, costTokens, season);
            return false;
        }

        return true;
    }

    void RefundRespecCost(uint32 player_guid)
    {
        UpgradeManager* mgr = GetUpgradeManager();
        if (!mgr)
            return;

        uint32 const season = GetCurrentSeasonId();
        if (config.respec_cost_tokens)
            mgr->AddCurrency(player_guid, CURRENCY_UPGRADE_TOKEN, config.respec_cost_tokens, season);
        if (config.respec_cost_essence)
            mgr->AddCurrency(player_guid, CURRENCY_ARTIFACT_ESSENCE, config.respec_cost_essence, season);
    }

    uint32 GetRespecCooldown(uint32 player_guid) override
    {
        QueryResult result = CharacterDatabase.Query(
            "SELECT timestamp FROM dc_respec_log "
            "WHERE player_guid = {} ORDER BY timestamp DESC LIMIT 1",
            player_guid);

        if (!result)
            return 0;

        time_t last_respec = result->Fetch()[0].Get<uint64>();
        time_t now = time(nullptr);
        time_t cooldown = 3600;  // 1 hour cooldown

        if (now - last_respec < cooldown)
            return cooldown - (now - last_respec);

        return 0;
    }

    uint32 GetRespecCountToday(uint32 player_guid) override
    {
        // A private copy (localtime_r): localtime() returns the one static buffer every thread shares, and this
        // function used to write midnight into it while other map threads read it
        std::tm dayStart = Acore::Time::TimeBreakdown(time(nullptr));
        dayStart.tm_hour = 0;
        dayStart.tm_min = 0;
        dayStart.tm_sec = 0;
        time_t day_start = mktime(&dayStart);

        QueryResult result = CharacterDatabase.Query(
            "SELECT COUNT(*) FROM dc_respec_log "
            "WHERE player_guid = {} AND timestamp >= {}",
            player_guid, day_start);

        return result ? result->Fetch()[0].Get<uint32>() : 0;
    }

    void CalculateRespecCost(uint32 /*player_guid*/, bool full_respec,
                            uint32& out_tokens, uint32& out_essence) override
    {
        if (full_respec)
        {
            out_tokens = config.respec_cost_tokens;
            out_essence = config.respec_cost_essence;
        }
        else
        {
            out_tokens = config.partial_respec_cost;
            out_essence = config.partial_respec_cost / 2;
        }
    }
};

// =====================================================================
// Guild Progression Manager Implementation
// =====================================================================

class GuildProgressionManagerImpl : public GuildProgressionManager
{
public:
    GuildUpgradeStats GetGuildStats(uint32 guild_id) override
    {
        GuildUpgradeStats stats;
        stats.guild_id = guild_id;

        // Get guild members
        QueryResult result = CharacterDatabase.Query(
            "SELECT COUNT(DISTINCT gm.guid) "
            "FROM guild_member gm WHERE gm.guildid = {}",
            guild_id);

        if (result)
            stats.total_members = result->Fetch()[0].Get<uint32>();

        // Get upgrade statistics
        result = CharacterDatabase.Query(
            "SELECT COUNT(DISTINCT u.player_guid), SUM(u.upgrade_level), "
            "COUNT(DISTINCT u.item_guid), AVG(u.stat_multiplier), "
            "SUM(u.essence_invested), SUM(u.tokens_invested) "
            "FROM {} u "
            "INNER JOIN guild_member gm ON gm.guid = u.player_guid "
            "WHERE gm.guildid = {}",
            ITEM_UPGRADES_TABLE, guild_id);

        if (result)
        {
            Field* fields = result->Fetch();
            stats.members_with_upgrades = fields[0].Get<uint32>();
            stats.total_guild_upgrades = fields[1].Get<uint32>();
            stats.total_items_upgraded = fields[2].Get<uint32>();
            stats.average_ilvl_increase = fields[3].Get<float>();
            stats.total_essence_invested = fields[4].Get<uint32>();
            stats.total_tokens_invested = fields[5].Get<uint32>();
        }

        stats.last_updated = time(nullptr);

        return stats;
    }

    uint8 GetGuildTier(uint32 guild_id) override
    {
        GuildUpgradeStats stats = GetGuildStats(guild_id);

        // Calculate tier based on total upgrades
        if (stats.total_guild_upgrades >= 10000) return 5;
        if (stats.total_guild_upgrades >= 5000) return 4;
        if (stats.total_guild_upgrades >= 2000) return 3;
        if (stats.total_guild_upgrades >= 500) return 2;
        if (stats.total_guild_upgrades >= 100) return 1;
        return 0;
    }
};

// =====================================================================
// Factory Function Implementations (Optimized for Singleton Access)
// =====================================================================

RespecManager* GetRespecManager()
{
    static RespecManagerImpl instance;
    return &instance;
}

GuildProgressionManager* GetGuildProgressionManager()
{
    static GuildProgressionManagerImpl instance;
    return &instance;
}

} } // namespace DarkChaos::ItemUpgrade
