/*
 * DarkChaos Item Upgrade - Advanced Features Implementation (Phase 4D)
 *
 * Implements:
 * - Respec system (reset upgrades)
 * - Spec-based loadouts
 * - Achievement system
 * - Guild progression tracking
 *
 * Author: DarkChaos Development Team
 * Date: November 5, 2025
 */

#include "ScriptMgr.h"
#include "Player.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "DatabaseEnv.h"
#include "Guild.h"
#include "ItemUpgradeAdvanced.h"
#include "ItemUpgradeManager.h"
#include "Item.h"
#include "ObjectAccessor.h"
#include "Timer.h"
#include "DC/CrossSystem/SeasonResolver.h"
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <vector>

namespace DarkChaos { namespace ItemUpgrade {

using namespace Acore::ChatCommands;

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
                if (essence_refund > 0)
                    mgr->AddCurrency(player_guid, CURRENCY_ARTIFACT_ESSENCE, essence_refund, season);
                if (tokens_refund > 0 && refund_currency != CURRENCY_ARTIFACT_ESSENCE)
                    mgr->AddCurrency(player_guid, refund_currency, tokens_refund, season);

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
// Missing Manager Implementations (Stubs)
// =====================================================================

class TradingManagerImpl : public TradingManager
{
public:
    bool CanTradeItem(uint32 /*player_guid*/, uint32 /*item_guid*/) override { return false; }
    bool ExecuteTrade(uint32 /*player_from*/, uint32 /*item_from_guid*/, uint32 /*player_to*/, uint32 /*item_to_guid*/) override { return false; }
    std::vector<TradeRecord> GetTradeHistory(uint32 /*player_guid*/, uint32 /*limit*/) override { return {}; }
    bool CanTradeAgain(uint32 /*player_guid*/) override { return true; }
};

class TransmogManagerImpl : public TransmogManager
{
public:
    uint32 CreateTransmogPreset(UpgradeTransmogPreset const& /*preset*/) override { return 0; }
    std::vector<UpgradeTransmogPreset> GetTransmogPresets(uint32 /*player_guid*/) override { return {}; }
    bool ApplyTransmogPreset(uint32 /*player_guid*/, uint32 /*preset_id*/) override { return false; }
    bool WillUpgradesTransmog(uint32 /*source_item*/, uint32 /*target_item*/) override { return true; }
    bool TransferUpgrades(uint32 /*source_item_guid*/, uint32 /*target_item_guid*/) override { return false; }
};

class OptimizationManagerImpl : public OptimizationManager
{
public:
    uint32 CreateLoadout(StatLoadout const& /*loadout*/) override { return 0; }
    std::vector<StatLoadout> GetPlayerLoadouts(uint32 /*player_guid*/) override { return {}; }
    StatLoadout* GetActiveLoadout(uint32 /*player_guid*/) override { return nullptr; }
    bool SwitchLoadout(uint32 /*player_guid*/, uint32 /*loadout_id*/) override { return false; }
    void AutoOptimizeLoadout(uint32 /*loadout_id*/) override {}
    float CalculateTotalStatBonus(StatLoadout const& /*loadout*/) override { return 0.0f; }
    void SaveLoadout(StatLoadout const& /*loadout*/) override {}
};

// =====================================================================
// Achievement Manager Implementation
// =====================================================================

class AchievementManagerImpl : public AchievementManager
{
private:
    std::vector<UpgradeAchievement> achievements;

public:
    AchievementManagerImpl()
    {
        InitializeAchievements();
    }

    void InitializeAchievements()
    {
        // Load from database or define hardcoded
        UpgradeAchievement ach;

        // First Blood
        ach.achievement_id = 1;
        ach.name = "First Blood";
        ach.description = "Perform your first item upgrade";
        ach.reward_prestige_points = 10;
        ach.reward_tokens = 50;
        ach.is_hidden = false;
        ach.unlock_type = "UPGRADE_COUNT";
        ach.unlock_requirement = 1;
        achievements.push_back(ach);

        // Dedicated Upgrader
        ach.achievement_id = 2;
        ach.name = "Dedicated Upgrader";
        ach.description = "Perform 100 upgrades";
        ach.reward_prestige_points = 100;
        ach.reward_tokens = 500;
        ach.unlock_type = "UPGRADE_COUNT";
        ach.unlock_requirement = 100;
        achievements.push_back(ach);

        // Maxed Out
        ach.achievement_id = 3;
        ach.name = "Maxed Out";
        ach.description = "Fully upgrade an item (reach its tier max level)";
        ach.reward_prestige_points = 50;
        ach.reward_tokens = 250;
        ach.unlock_type = "MAX_LEVEL";
        ach.unlock_requirement = 1;
        achievements.push_back(ach);

        // Legendary Ascension
        ach.achievement_id = 4;
        ach.name = "Legendary Ascension";
        ach.description = "Fully upgrade a top-tier item (highest tier in this season)";
        ach.reward_prestige_points = 200;
        ach.reward_tokens = 1000;
        ach.unlock_type = "MAX_LEGENDARY";
        ach.unlock_requirement = 1;
        achievements.push_back(ach);
    }

    std::vector<UpgradeAchievement> GetAllAchievements() override
    {
        return achievements;
    }

    bool PlayerHasAchievement(uint32 player_guid, uint32 achievement_id) override
    {
        QueryResult result = CharacterDatabase.Query(
            "SELECT 1 FROM dc_player_achievements "
            "WHERE player_guid = {} AND achievement_id = {}",
            player_guid, achievement_id);

        return result != nullptr;
    }

    void AwardAchievement(uint32 player_guid, uint32 achievement_id) override
    {
        if (PlayerHasAchievement(player_guid, achievement_id))
            return;

        // Find achievement
        UpgradeAchievement* ach = nullptr;
        for (auto& a : achievements)
        {
            if (a.achievement_id == achievement_id)
            {
                ach = &a;
                break;
            }
        }

        if (!ach)
            return;

        // Award achievement
        CharacterDatabase.Execute(
            "INSERT INTO dc_player_achievements "
            "(player_guid, achievement_id, earned_timestamp) "
            "VALUES ({}, {}, UNIX_TIMESTAMP())",
            player_guid, achievement_id);

        // Award rewards
        if (ach->reward_prestige_points > 0)
        {
            CharacterDatabase.Execute(
                "UPDATE dc_player_artifact_mastery "
                "SET total_mastery_points = total_mastery_points + {}, "
                "mastery_points_this_rank = mastery_points_this_rank + {} "
                "WHERE player_guid = {}",
                ach->reward_prestige_points, ach->reward_prestige_points, player_guid);
        }

        if (ach->reward_tokens > 0)
        {
            // Award tokens using item-based currency system
            uint32 season = GetCurrentSeasonId();
            auto mgr = GetUpgradeManager();
            if (mgr)
                mgr->AddCurrency(player_guid, CURRENCY_UPGRADE_TOKEN, ach->reward_tokens, season);
        }
    }

    std::vector<UpgradeAchievement> GetPlayerAchievements(uint32 player_guid) override
    {
        std::vector<UpgradeAchievement> player_achievements;

        QueryResult result = CharacterDatabase.Query(
            "SELECT achievement_id FROM dc_player_achievements WHERE player_guid = {}",
            player_guid);

        if (!result)
            return player_achievements;

        do
        {
            uint32 ach_id = result->Fetch()[0].Get<uint32>();
            for (auto const& ach : achievements)
            {
                if (ach.achievement_id == ach_id)
                {
                    player_achievements.push_back(ach);
                    break;
                }
            }
        } while (result->NextRow());

        return player_achievements;
    }

    uint32 GetAchievementProgress(uint32 player_guid, uint32 achievement_id) override
    {
        // Find achievement to check type
        UpgradeAchievement* ach = nullptr;
        for (auto& a : achievements)
        {
            if (a.achievement_id == achievement_id)
            {
                ach = &a;
                break;
            }
        }

        if (!ach)
            return 0;

        if (ach->unlock_type == "UPGRADE_COUNT")
        {
            QueryResult result = CharacterDatabase.Query(
                "SELECT total_upgrades_applied FROM dc_player_artifact_mastery WHERE player_guid = {}",
                player_guid);
            return result ? result->Fetch()[0].Get<uint32>() : 0;
        }
        else if (ach->unlock_type == "MAX_LEVEL")
        {
            uint32 fullyUpgradedCount = 0;

            auto* mgr = DarkChaos::ItemUpgrade::GetUpgradeManager();
            if (!mgr)
                return 0;

            QueryResult result = CharacterDatabase.Query(
                "SELECT tier_id, upgrade_level FROM {} WHERE player_guid = {}",
                ITEM_UPGRADES_TABLE, player_guid);

            if (!result)
                return 0;

            do
            {
                Field* fields = result->Fetch();
                uint8 tierId = fields[0].Get<uint8>();
                uint8 upgradeLevel = fields[1].Get<uint8>();

                uint8 maxLevel = mgr->GetTierMaxLevel(tierId);
                if (maxLevel > 0 && upgradeLevel >= maxLevel)
                    ++fullyUpgradedCount;

            } while (result->NextRow());

            return fullyUpgradedCount;
        }
        else if (ach->unlock_type == "MAX_LEGENDARY")
        {
            auto* mgr = DarkChaos::ItemUpgrade::GetUpgradeManager();
            if (!mgr)
                return 0;

            // Resolve the highest tier configured for the current season.
            uint8 highestTierId = 0;
            for (uint16 tierId = 1; tierId <= 255; ++tierId)
            {
                if (mgr->GetTierDefinition(static_cast<uint8>(tierId)))
                    highestTierId = static_cast<uint8>(tierId);
            }

            if (highestTierId == 0)
                return 0;

            uint8 highestTierMax = mgr->GetTierMaxLevel(highestTierId);
            if (highestTierMax == 0)
                return 0;

            uint32 fullyUpgradedTopTierCount = 0;
            QueryResult result = CharacterDatabase.Query(
                "SELECT tier_id, upgrade_level FROM {} WHERE player_guid = {} AND tier_id = {}",
                ITEM_UPGRADES_TABLE, player_guid, static_cast<uint32>(highestTierId));

            if (!result)
                return 0;

            do
            {
                Field* fields = result->Fetch();
                uint8 upgradeLevel = fields[1].Get<uint8>();

                if (upgradeLevel >= highestTierMax)
                    ++fullyUpgradedTopTierCount;

            } while (result->NextRow());

            return fullyUpgradedTopTierCount;
        }

        return 0;
    }

    void DefineAchievement(UpgradeAchievement const& achievement) override
    {
        achievements.push_back(achievement);
    }

    void CheckAndAwardAchievements(uint32 player_guid) override
    {
        for (auto const& ach : achievements)
        {
            if (PlayerHasAchievement(player_guid, ach.achievement_id))
                continue;

            uint32 progress = GetAchievementProgress(player_guid, ach.achievement_id);
            if (progress >= ach.unlock_requirement)
            {
                AwardAchievement(player_guid, ach.achievement_id);
            }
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

    void UpdateGuildStats(uint32 guild_id) override
    {
        GuildUpgradeStats stats = GetGuildStats(guild_id);

        CharacterDatabase.Execute(
            "REPLACE INTO dc_guild_upgrade_stats "
            "(guild_id, total_members, members_with_upgrades, total_guild_upgrades, "
            "total_items_upgraded, average_ilvl_increase, total_essence_invested, "
            "total_tokens_invested, last_updated) "
            "VALUES ({}, {}, {}, {}, {}, {}, {}, {}, {})",
            stats.guild_id, stats.total_members, stats.members_with_upgrades,
            stats.total_guild_upgrades, stats.total_items_upgraded,
            stats.average_ilvl_increase, stats.total_essence_invested,
            stats.total_tokens_invested, stats.last_updated);
    }

    std::vector<GuildUpgradeStats> GetGuildLeaderboard(uint32 limit = 10) override
    {
        std::vector<GuildUpgradeStats> leaderboard;

        QueryResult result = CharacterDatabase.Query(
            "SELECT guild_id, total_members, members_with_upgrades, total_guild_upgrades, "
            "total_items_upgraded, average_ilvl_increase, total_essence_invested, "
            "total_tokens_invested, last_updated "
            "FROM dc_guild_upgrade_stats "
            "ORDER BY total_guild_upgrades DESC "
            "LIMIT {}",
            limit);

        if (!result)
            return leaderboard;

        do
        {
            GuildUpgradeStats stats;
            Field* fields = result->Fetch();
            stats.guild_id = fields[0].Get<uint32>();
            stats.total_members = fields[1].Get<uint32>();
            stats.members_with_upgrades = fields[2].Get<uint32>();
            stats.total_guild_upgrades = fields[3].Get<uint32>();
            stats.total_items_upgraded = fields[4].Get<uint32>();
            stats.average_ilvl_increase = fields[5].Get<float>();
            stats.total_essence_invested = fields[6].Get<uint32>();
            stats.total_tokens_invested = fields[7].Get<uint32>();
            stats.last_updated = fields[8].Get<uint64>();

            leaderboard.push_back(stats);
        } while (result->NextRow());

        return leaderboard;
    }

    void AwardGuildBonuses(uint32 guild_id) override
    {
        uint8 tier = GetGuildTier(guild_id);

        // Award bonus tokens to all guild members based on tier
        uint32 bonus_tokens = tier * 10;  // 10 tokens per tier

        // NOTE: With item-based currency, guild bonuses must be awarded to online members
        // or queued for delivery via in-game mail. For now, get online guild members.
        uint32 season = GetCurrentSeasonId();
        auto mgr = GetUpgradeManager();
        if (!mgr)
            return;

        // Query guild members
        QueryResult result = CharacterDatabase.Query(
            "SELECT guid FROM guild_member WHERE guildid = {}", guild_id);

        if (!result)
            return;

        uint32 awarded_count = 0;
        do
        {
            uint32 member_guid = result->Fetch()[0].Get<uint32>();
            // Award tokens - AddCurrency will add items if player online, otherwise queued
            mgr->AddCurrency(member_guid, CURRENCY_UPGRADE_TOKEN, bonus_tokens, season);
            awarded_count++;
        } while (result->NextRow());

        LOG_INFO("scripts.dc", "ItemUpgrade: Guild {} (tier {}) awarded {} tokens to {} members",
            guild_id, tier, bonus_tokens, awarded_count);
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

class ItemUpgradeAdvancedCommands : public CommandScript
{
public:
    ItemUpgradeAdvancedCommands() : CommandScript("ItemUpgradeAdvancedCommands") { }

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable upgradeAdvCommandTable =
        {
            { "respec",       HandleRespecCommand,        SEC_PLAYER, Console::No },
            { "achievements", HandleAchievementsCommand,  SEC_PLAYER, Console::No },
            { "guildstats",   HandleGuildStatsCommand,    SEC_PLAYER, Console::No },
        };

        static ChatCommandTable commandTable =
        {
            { "upgradeadv", upgradeAdvCommandTable }
        };

        return commandTable;
    }

    static bool HandleRespecCommand(ChatHandler* handler, char const* args)
    {
        Player* player = handler->GetSession()->GetPlayer();
        if (!player)
            return false;

        RespecManager& respecMgr = *GetRespecManager();
        uint32 cooldown = respecMgr.GetRespecCooldown(player->GetGUID().GetCounter());
        uint32 count_today = respecMgr.GetRespecCountToday(player->GetGUID().GetCounter());

        if (!*args)
        {
            handler->PSendSysMessage("|cffffd700===== Respec Information =====|r");
            handler->PSendSysMessage("|cff00ff00Respecs Today:|r {} / {}",
                count_today, respecMgr.GetConfig().daily_respec_limit);
            handler->PSendSysMessage("|cff00ff00Cooldown:|r {} seconds", cooldown);
            handler->PSendSysMessage("|cff00ff00Refund Rate:|r {}%", respecMgr.GetConfig().refund_percent);
            handler->PSendSysMessage("");
            handler->PSendSysMessage("Usage: .upgradeadv respec <all|item_guid>");
            return true;
        }

        std::string arg = args;
        if (arg == "all")
        {
            if (!respecMgr.CanRespec(player->GetGUID().GetCounter()))
            {
                handler->PSendSysMessage("|cffff0000Cannot respec: daily limit reached or on cooldown.|r");
                return false;
            }

            if (respecMgr.RespecAll(player->GetGUID().GetCounter()))
            {
                handler->PSendSysMessage("|cff00ff00Successfully reset all upgrades!|r");
                handler->PSendSysMessage("Currencies have been refunded at {}% rate.",
                    respecMgr.GetConfig().refund_percent);
            }
            else
            {
                handler->PSendSysMessage("|cffff0000Respec failed.|r");
            }
        }
        else
        {
            uint32 item_guid = static_cast<uint32>(std::strtoul(args, nullptr, 10));
            if (respecMgr.RespecItem(player->GetGUID().GetCounter(), item_guid))
            {
                handler->PSendSysMessage("|cff00ff00Successfully reset item upgrade!|r");
            }
            else
            {
                handler->PSendSysMessage("|cffff0000Respec failed. Item not found or not upgraded.|r");
            }
        }

        return true;
    }

    static bool HandleAchievementsCommand(ChatHandler* handler, char const* /*args*/)
    {
        Player* player = handler->GetSession()->GetPlayer();
        if (!player)
            return false;

        AchievementManagerImpl achMgr;
        auto player_achievements = achMgr.GetPlayerAchievements(player->GetGUID().GetCounter());

        handler->PSendSysMessage("|cffffd700===== Your Upgrade Achievements =====|r");
        handler->PSendSysMessage("Earned: {} achievements", static_cast<uint32>(player_achievements.size()));
        handler->PSendSysMessage("");

        for (auto const& ach : player_achievements)
        {
            handler->PSendSysMessage("|cff00ff00{}|r - {} (Reward: {} prestige, {} tokens)",
                ach.name.c_str(), ach.description.c_str(),
                ach.reward_prestige_points, ach.reward_tokens);
        }

        handler->PSendSysMessage("");
        handler->PSendSysMessage("|cffffd700Available Achievements:|r");

        auto all_achievements = achMgr.GetAllAchievements();
        for (auto const& ach : all_achievements)
        {
            if (achMgr.PlayerHasAchievement(player->GetGUID().GetCounter(), ach.achievement_id))
                continue;

            uint32 progress = achMgr.GetAchievementProgress(player->GetGUID().GetCounter(), ach.achievement_id);
            handler->PSendSysMessage("|cffaaaaaa{}|r - {} / {}",
                ach.name.c_str(), progress, ach.unlock_requirement);
        }

        return true;
    }

    static bool HandleGuildStatsCommand(ChatHandler* handler, char const* /*args*/)
    {
        Player* player = handler->GetSession()->GetPlayer();
        if (!player)
            return false;

        Guild* guild = player->GetGuild();
        if (!guild)
        {
            handler->PSendSysMessage("You are not in a guild.");
            return false;
        }

        GuildProgressionManagerImpl guildMgr;
        GuildUpgradeStats stats = guildMgr.GetGuildStats(guild->GetId());

        handler->PSendSysMessage("|cffffd700===== Guild Upgrade Statistics =====|r");
        handler->PSendSysMessage("|cff00ff00Guild:|r {}", guild->GetName().c_str());
        handler->PSendSysMessage("|cff00ff00Total Members:|r {}", stats.total_members);
        handler->PSendSysMessage("|cff00ff00Members with Upgrades:|r {}", stats.members_with_upgrades);
        handler->PSendSysMessage("|cff00ff00Total Guild Upgrades:|r {}", stats.total_guild_upgrades);
        handler->PSendSysMessage("|cff00ff00Total Items Upgraded:|r {}", stats.total_items_upgraded);
        handler->PSendSysMessage("|cff00ff00Average iLvL Gain:|r {:.1f}", stats.average_ilvl_increase);
        handler->PSendSysMessage("|cff00ff00Total Essence Invested:|r {}", stats.total_essence_invested);
        handler->PSendSysMessage("|cff00ff00Total Tokens Invested:|r {}", stats.total_tokens_invested);
        handler->PSendSysMessage("|cff00ff00Guild Tier:|r {}", guildMgr.GetGuildTier(guild->GetId()));

        return true;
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

AchievementManager* GetAchievementManager()
{
    static AchievementManagerImpl instance;
    return &instance;
}

GuildProgressionManager* GetGuildProgressionManager()
{
    static GuildProgressionManagerImpl instance;
    return &instance;
}

TradingManager* GetTradingManager()
{
    static TradingManagerImpl instance;
    return &instance;
}

TransmogManager* GetTransmogManager()
{
    static TransmogManagerImpl instance;
    return &instance;
}

OptimizationManager* GetOptimizationManager()
{
    static OptimizationManagerImpl instance;
    return &instance;
}

} } // namespace DarkChaos::ItemUpgrade
