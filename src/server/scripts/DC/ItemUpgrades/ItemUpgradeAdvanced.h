/*
 * DarkChaos Item Upgrade - Advanced Features (Phase 4D)
 *
 * This header defines advanced features including:
 * - Respec costs and mechanics
 * - Guild upgrade statistics
 *
 * Author: DarkChaos Development Team
 * Date: November 4, 2025
 */

#pragma once

#include "Define.h"
#include <string>

namespace DarkChaos
{
    namespace ItemUpgrade
    {
        // =====================================================================
        // Respec System
        // =====================================================================

        /**
         * Respec configuration
         */
        struct RespecConfig
        {
            bool allow_full_respec;              // Can player reset all upgrades?
            uint32 respec_cost_tokens;           // Cost to respec
            uint32 respec_cost_essence;          // Cost to respec
            uint32 partial_respec_cost;          // Cost per item respec
            uint32 daily_respec_limit;           // How many respecs per day?
            bool refund_on_respec;               // Get resources back?
            uint32 refund_percent;               // How much refunded (%)

            RespecConfig() :
                allow_full_respec(true), respec_cost_tokens(1000),
                respec_cost_essence(500), partial_respec_cost(100),
                daily_respec_limit(3), refund_on_respec(true),
                refund_percent(50) {}
        };

        /**
         * Manages respec/reset mechanics
         */
        class RespecManager
        {
        private:
            RespecConfig config;

        public:
            RespecManager() = default;

            /**
             * Can player respec?
             */
            virtual bool CanRespec(uint32 player_guid) = 0;

            /**
             * Respec a single item
             */
            virtual bool RespecItem(uint32 player_guid, uint32 item_guid) = 0;

            /**
             * Full respec - reset all items
             */
            virtual bool RespecAll(uint32 player_guid) = 0;

            /**
             * Get respec cooldown
             */
            virtual uint32 GetRespecCooldown(uint32 player_guid) = 0;

            /**
             * Get respec count today
             */
            virtual uint32 GetRespecCountToday(uint32 player_guid) = 0;

            /**
             * Calculate respec cost
             */
            virtual void CalculateRespecCost(uint32 player_guid, bool full_respec,
                                            uint32& out_tokens, uint32& out_essence) = 0;

            /**
             * Get configuration
             */
            RespecConfig const& GetConfig() const { return config; }
        };

        // =====================================================================
        // Guild Progression
        // =====================================================================

        /**
         * Guild-wide upgrade statistics
         */
        struct GuildUpgradeStats
        {
            uint32 guild_id;
            std::string guild_name;
            uint32 total_members;
            uint32 members_with_upgrades;        // Members who have upgraded items
            uint32 total_guild_upgrades;         // Total upgrades across guild
            uint32 total_items_upgraded;         // Total items across guild
            float average_ilvl_increase;         // Average ilvl gain
            uint32 total_essence_invested;       // Guild-wide essence spent
            uint32 total_tokens_invested;        // Guild-wide tokens spent
            uint64 last_updated;

            GuildUpgradeStats() :
                guild_id(0), total_members(0), members_with_upgrades(0),
                total_guild_upgrades(0), total_items_upgraded(0),
                average_ilvl_increase(0.0f), total_essence_invested(0),
                total_tokens_invested(0), last_updated(0) {}
        };

        /**
         * Manages guild progression
         */
        class GuildProgressionManager
        {
        public:
            virtual ~GuildProgressionManager() = default;

            /**
             * Get guild statistics
             */
            virtual GuildUpgradeStats GetGuildStats(uint32 guild_id) = 0;

            /**
             * Get guild progression tier
             */
            virtual uint8 GetGuildTier(uint32 guild_id) = 0;
        };

        // =====================================================================
        // Factory Functions
        // =====================================================================

        RespecManager* GetRespecManager();
        GuildProgressionManager* GetGuildProgressionManager();

    } // namespace ItemUpgrade
} // namespace DarkChaos
