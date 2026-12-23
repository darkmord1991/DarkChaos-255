/*
 * DarkChaos Cross-System Reward Distributor
 *
 * Unified reward distribution system that calculates multipliers,
 * applies cross-system bonuses, and routes rewards to appropriate systems.
 *
 * Features:
 * - Centralized multiplier calculation
 * - Cross-system bonus stacking
 * - Optional cap per award
 *
 * Author: DarkChaos Development Team
 * Date: January 2026
 */

#pragma once

#include "DC/CrossSystem/CrossSystemCore.h"
#include <mutex>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class Player;

namespace DarkChaos
{
namespace CrossSystem
{
    // =========================================================================
    // Reward Types
    // =========================================================================

    enum class RewardType : uint8
    {
        None        = 0,
        Tokens      = 1,
        Essence     = 2,
        Item        = 3,
        Currency    = 4,    // Generic currency (honor, etc.)
        Experience  = 5,
        Gold        = 6,
        Collectible = 7,    // Mount/pet/toy/heirloom/title/appearance unlock
        Max
    };

    // =========================================================================
    // Reward Definition
    // =========================================================================

    struct RewardDefinition
    {
        RewardType type = RewardType::None;
        uint32 amount = 0;
        uint32 itemId = 0;          // For Item type
        uint32 currencyId = 0;      // For Currency type
        float multiplier = 1.0f;    // Applied before distribution

        // For Collectible type: DCCollection::CollectionType (1=mount, 2=pet,
        // 3=toy, 4=heirloom, 5=title, 6=transmog) and the entry it unlocks.
        uint8 collectionType = 0;
        uint32 collectionEntry = 0;

        RewardDefinition() = default;
        RewardDefinition(RewardType t, uint32 a, float m = 1.0f)
            : type(t), amount(a), multiplier(m) {}

        static RewardDefinition Tokens(uint32 amount, float mult = 1.0f)
        {
            return RewardDefinition(RewardType::Tokens, amount, mult);
        }

        static RewardDefinition Essence(uint32 amount, float mult = 1.0f)
        {
            return RewardDefinition(RewardType::Essence, amount, mult);
        }

        static RewardDefinition Item(uint32 itemId, uint32 count = 1)
        {
            RewardDefinition r(RewardType::Item, count);
            r.itemId = itemId;
            return r;
        }

        /// Account-wide collectible unlock (mount, pet, toy, heirloom, title,
        /// appearance). collectionType takes a DCCollection::CollectionType
        /// value; entry may be the spell id, teaching item id, title id or
        /// appearance id - it is normalised by the grant API.
        static RewardDefinition Collectible(uint8 collectionType, uint32 entry)
        {
            RewardDefinition r(RewardType::Collectible, 1);
            r.collectionType = collectionType;
            r.collectionEntry = entry;
            return r;
        }

        static RewardDefinition Mount(uint32 mountEntry) { return Collectible(1, mountEntry); }
        static RewardDefinition Pet(uint32 petEntry) { return Collectible(2, petEntry); }
    };

    // =========================================================================
    // Reward Calculation Result
    // =========================================================================

    struct RewardCalculation
    {
        uint32 finalAmount = 0;
        uint32 cappedAmount = 0;    // finalAmount, or the configured cap if that is lower

        // Multiplier breakdown
        float baseMultiplier = 1.0f;
        float difficultyMultiplier = 1.0f;
        float contentMultiplier = 1.0f;
        float keystoneMultiplier = 1.0f;
        float seasonalMultiplier = 1.0f;
        float finalMultiplier = 1.0f;
    };

    // =========================================================================
    // Distribution Result
    // =========================================================================

    struct DistributionResult
    {
        bool success = false;
        std::string error;

        uint32 tokensAwarded = 0;
        uint32 essenceAwarded = 0;
        std::vector<std::pair<uint32, uint32>> itemsAwarded;  // itemId, count
        std::vector<std::pair<uint8, uint32>> collectiblesAwarded;  // collectionType, entry

        operator bool() const { return success; }
    };

    // =========================================================================
    // Reward Distributor Class
    // =========================================================================

    class RewardDistributor
    {
    public:
        static RewardDistributor* instance();

        // =====================================================================
        // Configuration
        // =====================================================================

        void LoadConfiguration();

        // =====================================================================
        // Multiplier Calculation
        // =====================================================================

        // Calculate all applicable multipliers for a reward context
        RewardCalculation CalculateReward(RewardContext const& context, RewardType type, uint32 baseAmount);

        // Get multiplier for specific factors
        float GetDifficultyMultiplier(ContentDifficulty difficulty) const;
        float GetContentTypeMultiplier(ContentType type) const;
        float GetKeystoneMultiplier(uint8 keystoneLevel) const;
        float GetSeasonalMultiplier(uint32 seasonId) const;

        // =====================================================================
        // Reward Distribution
        // =====================================================================

        // Main distribution entry point
        DistributionResult Distribute(Player* player, RewardContext const& context,
                                      std::vector<RewardDefinition> const& rewards);

        // Convenience methods for common reward types
        DistributionResult DistributeTokens(Player* player, RewardContext const& context, uint32 baseAmount);
        DistributionResult DistributeEssence(Player* player, RewardContext const& context, uint32 baseAmount);

        // Item rewards (no multipliers applied)
        bool DistributeItem(Player* player, uint32 itemId, uint32 count = 1,
                           SystemId source = SystemId::None, std::string const& reason = "");

        // Account-wide collectible unlock (no multipliers applied). Returns
        // true when the account owns it afterwards, including when it already
        // did.
        bool DistributeCollectible(Player* player, uint8 collectionType, uint32 entry,
                                  SystemId source = SystemId::None, std::string const& reason = "");

    private:
        RewardDistributor() = default;

        // Internal distribution
        bool DoDistributeTokens(Player* player, uint32 amount, RewardContext const& context);
        bool DoDistributeEssence(Player* player, uint32 amount, RewardContext const& context);

        // Configuration
        MultiplierConfig multiplierConfig_;
        // Limit a single award: what the player already earned this week is not looked at here. 0 = unlimited
        uint32 weeklyTokenCap_ = 0;
        uint32 weeklyEssenceCap_ = 0;

        std::mutex mutex_;
    };

    // Convenience inline
    inline RewardDistributor* GetRewardDistributor()
    {
        return RewardDistributor::instance();
    }

} // namespace CrossSystem
} // namespace DarkChaos
