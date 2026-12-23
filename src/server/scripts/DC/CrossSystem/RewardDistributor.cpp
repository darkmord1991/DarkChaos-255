/*
 * DarkChaos Cross-System Reward Distributor Implementation
 *
 * Author: DarkChaos Development Team
 * Date: January 2026
 */

#include "RewardDistributor.h"
#include "CrossSystemCommon.h"
#include "DC/CollectionSystem/CollectionGrant.h"
#include "DC/CrossSystem/CrossSystemSeasonHelper.h"
#include "DatabaseEnv.h"
#include "Item.h"
#include "Log.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "Timer.h"
#include "DC/Seasons/SeasonalRewardSystem.h"

namespace DarkChaos
{
namespace CrossSystem
{
    // =========================================================================
    // RewardDistributor Implementation
    // =========================================================================

    RewardDistributor* RewardDistributor::instance()
    {
        static RewardDistributor instance;
        return &instance;
    }

    // =========================================================================
    // Configuration
    // =========================================================================

    void RewardDistributor::LoadConfiguration()
    {
        // Load from database
        QueryResult result = WorldDatabase.Query(
            "SELECT config_key, config_value FROM dc_seasonal_reward_config WHERE config_key LIKE 'reward_%'"
        );

        if (result)
        {
            do
            {
                Field* fields = result->Fetch();
                std::string key = fields[0].Get<std::string>();
                std::string value = fields[1].Get<std::string>();

                // dc_seasonal_reward_config.config_value is a free-form string column.
                // Parsing it with std::stoul/std::stof threw on any non-numeric or
                // out-of-range row, and LoadConfiguration is called from
                // CrossSystemManager init with no catch anywhere up the stack -- one
                // bad row edit killed the worldserver at startup. Reject the row and
                // keep the compiled-in default instead.
                auto applyUInt32 = [&key, &value](uint32& target)
                {
                    uint32 parsed = 0;
                    if (DCUtils::TryParseUInt32(value, parsed))
                        target = parsed;
                    else
                        LOG_ERROR("dc.crosssystem.rewards",
                            "dc_seasonal_reward_config: ignoring row '{}' -- '{}' is not a valid unsigned integer (keeping default {}).",
                            key, value, target);
                };

                auto applyFloat = [&key, &value](float& target)
                {
                    float parsed = 0.0f;
                    if (DCUtils::TryParseFloat(value, parsed))
                        target = parsed;
                    else
                        LOG_ERROR("dc.crosssystem.rewards",
                            "dc_seasonal_reward_config: ignoring row '{}' -- '{}' is not a valid number (keeping default {}).",
                            key, value, target);
                };

                if (key == "reward_weekly_token_cap")
                    applyUInt32(weeklyTokenCap_);
                else if (key == "reward_weekly_essence_cap")
                    applyUInt32(weeklyEssenceCap_);
                else if (key == "reward_base_token_multiplier")
                    applyFloat(multiplierConfig_.baseTokenMultiplier);
                else if (key == "reward_base_essence_multiplier")
                    applyFloat(multiplierConfig_.baseEssenceMultiplier);
                else if (key == "reward_mythic_plus_level_bonus")
                    applyFloat(multiplierConfig_.mythicPlusLevelBonus);
            }
            while (result->NextRow());
        }

        // Set default content type multipliers
        multiplierConfig_.contentTypeMultipliers[ContentType::OpenWorld] = 1.0f;
        multiplierConfig_.contentTypeMultipliers[ContentType::Dungeon] = 1.2f;
        multiplierConfig_.contentTypeMultipliers[ContentType::Raid] = 1.5f;
        multiplierConfig_.contentTypeMultipliers[ContentType::Battleground] = 1.1f;
        multiplierConfig_.contentTypeMultipliers[ContentType::HLBG] = 1.3f;

        // Set default difficulty multipliers
        multiplierConfig_.difficultyMultipliers[ContentDifficulty::Normal] = 1.0f;
        multiplierConfig_.difficultyMultipliers[ContentDifficulty::Heroic] = 1.3f;
        multiplierConfig_.difficultyMultipliers[ContentDifficulty::Mythic] = 1.6f;
        multiplierConfig_.difficultyMultipliers[ContentDifficulty::MythicPlus] = 2.0f;
        multiplierConfig_.difficultyMultipliers[ContentDifficulty::Raid10H] = 1.5f;
        multiplierConfig_.difficultyMultipliers[ContentDifficulty::Raid25H] = 1.8f;

        LOG_INFO("dc.crosssystem.rewards", "Reward configuration loaded. Token cap: {}, Essence cap: {}",
                 weeklyTokenCap_, weeklyEssenceCap_);
    }

    // =========================================================================
    // Multiplier Calculation
    // =========================================================================

    RewardCalculation RewardDistributor::CalculateReward(RewardContext const& context,
                                                         RewardType type, uint32 baseAmount)
    {
        RewardCalculation calc;

        // Get base multiplier
        calc.baseMultiplier = (type == RewardType::Tokens)
            ? multiplierConfig_.baseTokenMultiplier
            : multiplierConfig_.baseEssenceMultiplier;

        // Difficulty multiplier
        calc.difficultyMultiplier = GetDifficultyMultiplier(context.difficulty);

        // Content type multiplier
        calc.contentMultiplier = GetContentTypeMultiplier(context.contentType);

        // Keystone level multiplier
        calc.keystoneMultiplier = GetKeystoneMultiplier(context.keystoneLevel);

        // Seasonal multiplier
        calc.seasonalMultiplier = GetSeasonalMultiplier(context.seasonId);

        // Calculate final multiplier
        calc.finalMultiplier = calc.baseMultiplier
                             * calc.difficultyMultiplier
                             * calc.contentMultiplier
                             * calc.keystoneMultiplier
                             * calc.seasonalMultiplier;

        // Calculate final amount
        calc.finalAmount = static_cast<uint32>(baseAmount * calc.finalMultiplier);

        calc.cappedAmount = calc.finalAmount;

        return calc;
    }

    float RewardDistributor::GetDifficultyMultiplier(ContentDifficulty difficulty) const
    {
        auto it = multiplierConfig_.difficultyMultipliers.find(difficulty);
        if (it != multiplierConfig_.difficultyMultipliers.end())
            return it->second;
        return 1.0f;
    }

    float RewardDistributor::GetContentTypeMultiplier(ContentType type) const
    {
        auto it = multiplierConfig_.contentTypeMultipliers.find(type);
        if (it != multiplierConfig_.contentTypeMultipliers.end())
            return it->second;
        return 1.0f;
    }

    float RewardDistributor::GetKeystoneMultiplier(uint8 keystoneLevel) const
    {
        if (keystoneLevel == 0)
            return 1.0f;

        // +5% per keystone level
        return 1.0f + (keystoneLevel * multiplierConfig_.mythicPlusLevelBonus);
    }

    float RewardDistributor::GetSeasonalMultiplier([[maybe_unused]] uint32 seasonId) const
    {
        // Could load from dc_seasonal_reward_multipliers
        return 1.0f;
    }

    // =========================================================================
    // Reward Distribution
    // =========================================================================

    DistributionResult RewardDistributor::Distribute(Player* player, RewardContext const& context,
                                                     std::vector<RewardDefinition> const& rewards)
    {
        DistributionResult result;

        if (!player)
        {
            result.success = false;
            result.error = "Invalid player";
            return result;
        }

        std::lock_guard<std::mutex> lock(mutex_);

        for (auto const& reward : rewards)
        {
            switch (reward.type)
            {
                case RewardType::Tokens:
                {
                    auto calc = CalculateReward(context, RewardType::Tokens, reward.amount);

                    // Apply cap
                    if (weeklyTokenCap_ > 0 && calc.finalAmount > weeklyTokenCap_)
                        calc.cappedAmount = weeklyTokenCap_;

                    if (calc.cappedAmount > 0 && DoDistributeTokens(player, calc.cappedAmount, context))
                        result.tokensAwarded += calc.cappedAmount;
                    break;
                }

                case RewardType::Essence:
                {
                    auto calc = CalculateReward(context, RewardType::Essence, reward.amount);

                    // Apply cap
                    if (weeklyEssenceCap_ > 0 && calc.finalAmount > weeklyEssenceCap_)
                        calc.cappedAmount = weeklyEssenceCap_;

                    if (calc.cappedAmount > 0 && DoDistributeEssence(player, calc.cappedAmount, context))
                        result.essenceAwarded += calc.cappedAmount;
                    break;
                }

                case RewardType::Item:
                {
                    if (DistributeItem(player, reward.itemId, reward.amount,
                                      context.sourceSystem, context.sourceName))
                        result.itemsAwarded.push_back({reward.itemId, reward.amount});
                    break;
                }

                case RewardType::Collectible:
                {
                    if (DistributeCollectible(player, reward.collectionType, reward.collectionEntry,
                                             context.sourceSystem, context.sourceName))
                    {
                        result.collectiblesAwarded.push_back({reward.collectionType, reward.collectionEntry});
                    }
                    break;
                }

                default:
                    break;
            }
        }

        // Callers tell the player what arrived, so a refused or capped award must not count as one.
        result.success = result.tokensAwarded > 0 || result.essenceAwarded > 0
            || !result.itemsAwarded.empty() || !result.collectiblesAwarded.empty();

        return result;
    }

    DistributionResult RewardDistributor::DistributeTokens(Player* player, RewardContext const& context,
                                                           uint32 baseAmount)
    {
        return Distribute(player, context, {RewardDefinition::Tokens(baseAmount)});
    }

    DistributionResult RewardDistributor::DistributeEssence(Player* player, RewardContext const& context,
                                                            uint32 baseAmount)
    {
        return Distribute(player, context, {RewardDefinition::Essence(baseAmount)});
    }

    bool RewardDistributor::DistributeItem(Player* player, uint32 itemId, uint32 count,
                                           SystemId source, std::string const& reason)
    {
        if (!player || itemId == 0 || count == 0)
            return false;

        // Reject unknown entries up front. Without this an itemId that has no
        // template falls through CanStoreNewItem into the mail path below,
        // which reports success while SendItemRetrievalMail silently drops it.
        if (!sObjectMgr->GetItemTemplate(itemId))
        {
            LOG_ERROR("dc.crosssystem.rewards", "Refusing to distribute unknown item {} x{} to player {} from {} ({})",
                      itemId, count, player->GetName(), SystemIdToString(source), reason);
            return false;
        }

        ItemPosCountVec dest;
        InventoryResult msg = player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, itemId, count);

        // Any other refusal (a unique item already owned, for one) would fail again when the mail is opened.
        if (msg != EQUIP_ERR_OK && msg != EQUIP_ERR_INVENTORY_FULL && msg != EQUIP_ERR_BAG_FULL)
        {
            LOG_DEBUG("dc.crosssystem.rewards", "Item {} x{} refused for player {} from {} ({}): inventory result {}",
                      itemId, count, player->GetName(), SystemIdToString(source), reason, static_cast<uint32>(msg));
            return false;
        }

        if (msg != EQUIP_ERR_OK)
        {
            // Bags are full: mail the item via The Postmaster instead of dropping it.
            player->SendItemRetrievalMail(itemId, count);

            LOG_DEBUG("dc.crosssystem.rewards", "Mailed item {} x{} to player {} from {} ({}): inventory full",
                      itemId, count, player->GetName(), SystemIdToString(source), reason);

            return true;
        }

        Item* item = player->StoreNewItem(dest, itemId, true);
        if (!item)
            return false;

        player->SendNewItem(item, count, true, false);

        LOG_DEBUG("dc.crosssystem.rewards", "Distributed item {} x{} to player {} from {} ({})",
                  itemId, count, player->GetName(), SystemIdToString(source), reason);

        return true;
    }

    bool RewardDistributor::DistributeCollectible(Player* player, uint8 collectionType, uint32 entry,
                                                   SystemId source, std::string const& reason)
    {
        if (!player || collectionType == 0 || entry == 0)
            return false;

        DCCollection::GrantOptions options;
        options.sourceType = SystemIdToString(source);
        options.sourceText = reason;

        DCCollection::GrantResult const result = DCCollection::GrantCollectible(
            player, static_cast<DCCollection::CollectionType>(collectionType), entry, options);

        if (!DCCollection::OwnsAfterGrant(result))
        {
            LOG_ERROR("dc.crosssystem.rewards", "Could not grant collectible type {} entry {} to player {} from {} ({}): {}",
                      collectionType, entry, player->GetName(), SystemIdToString(source), reason,
                      DCCollection::GrantResultToString(result));
            return false;
        }

        LOG_DEBUG("dc.crosssystem.rewards", "Distributed collectible type {} entry {} to player {} from {} ({}): {}",
                  collectionType, entry, player->GetName(), SystemIdToString(source), reason,
                  DCCollection::GrantResultToString(result));

        return true;
    }

    // =========================================================================
    // Internal Distribution
    // =========================================================================

    bool RewardDistributor::DoDistributeTokens(Player* player, uint32 amount, RewardContext const& context)
    {
        if (!player || amount == 0)
            return false;

        // Central delivery path: SeasonalRewardManager (items + caps + notifications).
        std::string source = context.sourceName.empty() ? "crosssystem" : context.sourceName;
        uint32 sourceId = context.sourceId;

        if (auto* mgr = DarkChaos::SeasonalRewards::SeasonalRewardManager::instance())
        {
            if (mgr->AwardTokens(player, amount, source, sourceId))
            {
                LOG_DEBUG("dc.crosssystem.rewards", "Distributed {} tokens to player {} (source={}, sourceId={})",
                          amount, player->GetName(), source, sourceId);
                return true;
            }
        }

        // No direct item grant here: the manager also refuses at the weekly cap.
        LOG_DEBUG("dc.crosssystem.rewards", "No tokens distributed to player {} (amount={}, source={})",
                  player->GetName(), amount, source);
        return false;
    }

    bool RewardDistributor::DoDistributeEssence(Player* player, uint32 amount, RewardContext const& context)
    {
        if (!player || amount == 0)
            return false;

        std::string source = context.sourceName.empty() ? "crosssystem" : context.sourceName;
        uint32 sourceId = context.sourceId;

        if (auto* mgr = DarkChaos::SeasonalRewards::SeasonalRewardManager::instance())
        {
            if (mgr->AwardEssence(player, amount, source, sourceId))
            {
                LOG_DEBUG("dc.crosssystem.rewards", "Distributed {} essence to player {} (source={}, sourceId={})",
                          amount, player->GetName(), source, sourceId);
                return true;
            }
        }

        LOG_DEBUG("dc.crosssystem.rewards", "No essence distributed to player {} (amount={}, source={})",
                  player->GetName(), amount, source);
        return false;
    }

} // namespace CrossSystem
} // namespace DarkChaos
