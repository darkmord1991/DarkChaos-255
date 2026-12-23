#include "GreatVault.h"
#include "DC/CrossSystem/CrossSystemItemClassFilter.h"
#include "DC/CrossSystem/CrossSystemVaultUtils.h"
#include "DC/MythicPlus/dc_mythicplus_difficulty_scaling.h"
#include "DC/MythicPlus/dc_mythicplus_run_manager.h"
#include "DC/Seasons/DCWeeklyResetHub.h"
#include "Config.h"
#include "DatabaseEnv.h"
#include "AllBattlegroundScript.h"
#include "Battleground.h"
#include "Chat.h"
#include "DBCStores.h"
#include "GameTime.h"
#include "GlobalScript.h"
#include "Item.h"
#include "ItemTemplate.h"
#include "Log.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "Random.h"
#include "SharedDefines.h"
#include "StringFormat.h"
#include "ScriptMgr.h"
#include "DC/ItemUpgrades/ItemUpgradeManager.h"
#include "DC/CrossSystem/CrossSystemDbSchema.h"
#include "DC/CrossSystem/EventBus.h"
#include "DC/CrossSystem/RewardDistributor.h"
#include "DC/CrossSystem/CrossSystemCommon.h"
#include "ObjectGuid.h"
#include <algorithm>
#include <mutex>
#include <set>
#include <unordered_set>

// Universal token that players can exchange for class/spec-appropriate items
// Resolved from ItemUpgrade/CrossSystem config helpers.
// uint32 GetMythicVaultTokenId() - Removed, using shared function

namespace
{
    enum VaultTrack : uint8
    {
        TRACK_RAID  = 0,
        TRACK_MPLUS = 1,
        TRACK_PVP   = 2
    };

    // Chat needs a real |Hitem:...|h link, not coloured plain text, or the
    // player cannot shift-click or hover what the vault just handed them.
    std::string BuildVaultItemLink(ItemTemplate const* itemTemplate)
    {
        if (!itemTemplate)
            return "[unknown item]";

        uint32 color = ItemQualityColors[std::min<uint32>(itemTemplate->Quality, MAX_ITEM_QUALITY - 1)];
        return Acore::StringFormat("|c{:08x}|Hitem:{}:0:0:0:0:0:0:0:0|h[{}]|h|r",
                                   color, itemTemplate->ItemId, itemTemplate->Name1);
    }

    void DecodeGlobalSlotIndex(uint8 globalSlot, uint8& outTrackId, uint8& outSlotInTrack)
    {
        // 1-3: Raid (Track 0)
        // 4-6: M+ (Track 1)
        // 7-9: PvP (Track 2)
        if (globalSlot >= 1 && globalSlot <= 3)
        {
            outTrackId = TRACK_RAID;
            outSlotInTrack = globalSlot;
        }
        else if (globalSlot >= 4 && globalSlot <= 6)
        {
            outTrackId = TRACK_MPLUS;
            outSlotInTrack = globalSlot - 3;
        }
        else if (globalSlot >= 7 && globalSlot <= 9)
        {
            outTrackId = TRACK_PVP;
            outSlotInTrack = globalSlot - 6;
        }
        else
        {
            outTrackId = 0xFF;
            outSlotInTrack = 0;
        }
    }

    // Weekly progress tables for the raid and PvP rows. They come from
    // data/sql/updates/pending_db_characters; until that file is applied the
    // readers count 0 and the writers skip, with one error per table in the log.
    constexpr char const* RAID_KILLS_TABLE = "dc_vault_raid_kills";
    constexpr char const* PVP_WINS_TABLE = "dc_vault_pvp_wins";

    bool HasVaultProgressTable(char const* table)
    {
        if (DC::DbSchema::CharacterTableExists(table))
            return true;

        static std::mutex s_warnedMutex;
        static std::set<std::string> s_warned;
        std::lock_guard<std::mutex> lock(s_warnedMutex);
        if (s_warned.insert(table).second)
            LOG_ERROR("mythic.vault", "GreatVault: table `{}` is missing, so this vault row stays at 0. "
                "Apply the pending characters SQL that creates it.", table);

        return false;
    }
}

namespace DarkChaos
{
namespace GreatVault
{
    std::string RaidBossCountSql(uint32 guidLow, uint32 weekStart)
    {
        if (!HasVaultProgressTable(RAID_KILLS_TABLE))
            return "0";

        return Acore::StringFormat(
            "(SELECT COUNT(*) FROM dc_vault_raid_kills WHERE character_guid = {} AND week_start = {})",
            guidLow, weekStart);
    }

    std::string PvpWinCountSql(uint32 guidLow, uint32 weekStart)
    {
        if (!HasVaultProgressTable(PVP_WINS_TABLE))
            return "0";

        return Acore::StringFormat(
            "(SELECT COALESCE(SUM(wins), 0) FROM dc_vault_pvp_wins WHERE character_guid = {} AND week_start = {})",
            guidLow, weekStart);
    }

    // The week alone selects the runs. Filtering on the current season as well dropped every run of the week
    // before a season change, which is the claim week right after it.
    std::string FinishedKeyRowsSql(uint32 guidLow, uint32 weekStart, uint32 weekEnd)
    {
        return Acore::StringFormat(
            "map_id, keystone_level, COUNT(*) FROM dc_mplus_runs WHERE character_guid = {} AND success = 1 "
            "AND completed_at >= FROM_UNIXTIME({}) AND completed_at < FROM_UNIXTIME({}) "
            "GROUP BY map_id, keystone_level",
            guidLow, weekStart, weekEnd);
    }

    std::string RaidBossRowsSql(uint32 guidLow, uint32 weekStart)
    {
        if (!HasVaultProgressTable(RAID_KILLS_TABLE))
            return "";

        return Acore::StringFormat(
            "map_id, difficulty, COUNT(*) FROM dc_vault_raid_kills WHERE character_guid = {} AND week_start = {} "
            "GROUP BY map_id, difficulty",
            guidLow, weekStart);
    }

    void AddFinishedKeys(std::vector<WeekReward>& rewards, uint32 mapId, uint8 keystoneLevel, uint32 count)
    {
        // More of one kind than the vault looks at cannot change a slot.
        count = std::min<uint32>(count, MAX_VAULT_KEYS);
        uint32 const itemLevel = sMythicScaling->GetMythicItemLevel(mapId, keystoneLevel);
        rewards.insert(rewards.end(), count, { itemLevel, keystoneLevel });
    }

    void AddRaidBosses(std::vector<WeekReward>& rewards, uint32 mapId, uint8 difficulty, uint32 count)
    {
        uint32 const fallback = sConfigMgr->GetOption<uint32>("MythicPlus.Vault.Raid.ItemLevel", 264);
        uint32 const itemLevel = sMythicScaling->GetRaidVaultItemLevel(mapId, difficulty, fallback);
        rewards.insert(rewards.end(), count, { itemLevel, 0 });
    }

    void SortBestFirst(std::vector<WeekReward>& rewards)
    {
        std::sort(rewards.begin(), rewards.end(), [](WeekReward const& left, WeekReward const& right)
        {
            if (left.itemLevel != right.itemLevel)
                return left.itemLevel > right.itemLevel;

            return left.keystoneLevel > right.keystoneLevel;
        });
    }

    WeekReward const* GetSlotReward(std::vector<WeekReward> const& sortedRewards, uint32 needed)
    {
        std::size_t const index = needed ? needed - 1 : 0;
        return index < sortedRewards.size() ? &sortedRewards[index] : nullptr;
    }

    std::string ClaimWeekSql(uint32 weekStart)
    {
        constexpr uint32 TOLERANCE_SECONDS = 2u * 60u * 60u;
        return Acore::StringFormat("week_start BETWEEN {} AND {}",
            weekStart > TOLERANCE_SECONDS ? weekStart - TOLERANCE_SECONDS : 0u, weekStart + TOLERANCE_SECONDS);
    }
}
}

// Vault reward mode configuration
enum VaultRewardMode
{
    VAULT_MODE_TOKENS = 0,  // Give tokens (current behavior)
    VAULT_MODE_GEAR = 1,    // Give actual gear based on spec (Blizzlike)
    VAULT_MODE_BOTH = 2     // Give both tokens AND gear choices
};

GreatVaultMgr* GreatVaultMgr::instance()
{
    static GreatVaultMgr instance;
    return &instance;
}

uint8 GreatVaultMgr::GetVaultThreshold(uint8 slotIndex) const
{
    switch (slotIndex)
    {
        case 1: return sConfigMgr->GetOption<uint32>("MythicPlus.Vault.Threshold1", 1);
        case 2: return sConfigMgr->GetOption<uint32>("MythicPlus.Vault.Threshold2", 4);
        case 3: return sConfigMgr->GetOption<uint32>("MythicPlus.Vault.Threshold3", 8);
        default: return 255;
    }
}

// Unique raid bosses the character killed in the week, best reward first. The old reader took
// instance.completedEncounters for saves whose resettime fell inside the week,
// but the core stores resettime 0 for every raid save
// (InstanceSave::GetResetTimeForDB), and a stored value would be the next reset,
// not the kill time - so the raid row never unlocked.
static std::vector<DarkChaos::GreatVault::WeekReward> GetRaidBossesForWeek(ObjectGuid::LowType playerGuid,
    uint32 weekStart)
{
    std::vector<DarkChaos::GreatVault::WeekReward> bosses;
    std::string const rowsSql = DarkChaos::GreatVault::RaidBossRowsSql(playerGuid, weekStart);
    if (rowsSql.empty())
        return bosses;

    if (QueryResult result = CharacterDatabase.Query("SELECT " + rowsSql))
    {
        do
        {
            Field* fields = result->Fetch();
            DarkChaos::GreatVault::AddRaidBosses(bosses, fields[0].Get<uint32>(), fields[1].Get<uint8>(),
                fields[2].Get<uint32>());
        } while (result->NextRow());
    }

    DarkChaos::GreatVault::SortBestFirst(bosses);
    return bosses;
}

// Battleground, arena and HLBG wins in the week. pvpstats_* is only filled
// with Battleground.StoreStatistics.Enable = 1 and never holds arenas or HLBG.
static uint32 GetPvpWinsForWeek(ObjectGuid::LowType playerGuid, uint32 weekStart)
{
    QueryResult result = CharacterDatabase.Query("SELECT " +
        DarkChaos::GreatVault::PvpWinCountSql(playerGuid, weekStart));

    if (!result)
        return 0;

    return (*result)[0].Get<uint32>();
}

// The best finished keys of the week, best reward first.
static std::vector<DarkChaos::GreatVault::WeekReward> GetFinishedKeysForWeek(ObjectGuid::LowType playerGuid,
    uint32 weekStart)
{
    std::vector<DarkChaos::GreatVault::WeekReward> keys;
    if (QueryResult result = CharacterDatabase.Query("SELECT " + DarkChaos::GreatVault::FinishedKeyRowsSql(playerGuid,
            weekStart, DarkChaos::Seasons::GetNextVaultWeekStart(weekStart))))
    {
        do
        {
            Field* fields = result->Fetch();
            DarkChaos::GreatVault::AddFinishedKeys(keys, fields[0].Get<uint32>(), fields[1].Get<uint8>(),
                fields[2].Get<uint32>());
        } while (result->NextRow());
    }

    DarkChaos::GreatVault::SortBestFirst(keys);
    if (keys.size() > DarkChaos::GreatVault::MAX_VAULT_KEYS)
        keys.resize(DarkChaos::GreatVault::MAX_VAULT_KEYS);

    return keys;
}

bool GreatVaultMgr::GenerateVaultRewardPool(ObjectGuid::LowType playerGuid, uint32 seasonId, uint32 weekStart)
{
    // Compute weekly progress for all 3 tracks
    using DarkChaos::GreatVault::WeekReward;
    std::vector<WeekReward> const finishedKeys = GetFinishedKeysForWeek(playerGuid, weekStart);
    std::vector<WeekReward> const raidBosses = GetRaidBossesForWeek(playerGuid, weekStart);
    uint32 pvpWins = GetPvpWinsForWeek(playerGuid, weekStart);

    // Get config for vault reward mode
    VaultRewardMode rewardMode = static_cast<VaultRewardMode>(sConfigMgr->GetOption<uint32>("MythicPlus.Vault.RewardMode", VAULT_MODE_TOKENS));

    // IMPORTANT (retail-like behavior): do NOT reroll existing rewards.
    // Only generate missing rewards for newly-unlocked slots.

    // Get player info for spec-based loot. If the player is offline, fall back
    // to tokens-only to avoid null-dependent spec/class logic.
    Player* player = ObjectAccessor::FindPlayerByLowGUID(playerGuid);
    if (!player && rewardMode != VAULT_MODE_TOKENS)
    {
        LOG_WARN("mythic.vault", "GreatVault: Player {} is offline; forcing tokens-only reward mode for pool generation", playerGuid);
        rewardMode = VAULT_MODE_TOKENS;
    }

    uint32 classMask = DarkChaos::CrossSystem::VaultUtils::GetPlayerClassMask(player);
    uint8 roleMask = DarkChaos::CrossSystem::VaultUtils::GetPlayerRoleMask(player);
    std::string playerSpec = DarkChaos::CrossSystem::VaultUtils::GetPlayerSpec(player);
    std::string armorType = DarkChaos::CrossSystem::VaultUtils::GetPlayerArmorType(player);

    uint8 mplusThresholds[4] = { 0, GetVaultThreshold(1), GetVaultThreshold(2), GetVaultThreshold(3) };
    uint8 raidThresholds[4] =
    {
        0,
        static_cast<uint8>(sConfigMgr->GetOption<uint32>("MythicPlus.Vault.Raid.Threshold1", 2)),
        static_cast<uint8>(sConfigMgr->GetOption<uint32>("MythicPlus.Vault.Raid.Threshold2", 4)),
        static_cast<uint8>(sConfigMgr->GetOption<uint32>("MythicPlus.Vault.Raid.Threshold3", 6))
    };

    uint8 pvpThresholds[4] =
    {
        0,
        static_cast<uint8>(sConfigMgr->GetOption<uint32>("MythicPlus.Vault.PvP.Threshold1", 1)),
        static_cast<uint8>(sConfigMgr->GetOption<uint32>("MythicPlus.Vault.PvP.Threshold2", 4)),
        static_cast<uint8>(sConfigMgr->GetOption<uint32>("MythicPlus.Vault.PvP.Threshold3", 8))
    };

    uint32 pvpItemLevel = sConfigMgr->GetOption<uint32>("MythicPlus.Vault.PvP.ItemLevel", 264);

    struct Candidate
    {
        uint32 itemId;
        uint16 weight;
    };

    auto fetchCandidates = [&](uint32 targetIlvl) -> std::vector<Candidate>
    {
        std::vector<Candidate> candidates;
        // Query DB for items matching spec/armor/role and ilvl
        // Note: We use a range for ilvl to allow some variance, or exact match
        std::string sql = Acore::StringFormat(
            "SELECT item_id FROM dc_vault_loot_table "
            "WHERE item_level_min <= {} AND item_level_max >= {} "
            "AND ((class_mask & {}) OR class_mask = 1023) "
            "AND (spec_name = '{}' OR spec_name IS NULL) "
            "AND (armor_type = '{}' OR armor_type = 'Misc') "
            "AND ((role_mask & {}) OR role_mask = 7)",
            targetIlvl, targetIlvl, classMask, playerSpec, armorType, roleMask);

        if (QueryResult result = WorldDatabase.Query(sql))
        {
            do
            {
                uint32 candidateId = (*result)[0].Get<uint32>();

                // dc_vault_loot_table is hand-maintained and holds entries that
                // no longer exist in item_template. Dropping them here keeps a
                // reward the player can never receive out of the pool.
                ItemTemplate const* candidateTemplate = sObjectMgr->GetItemTemplate(candidateId);
                if (!candidateTemplate)
                {
                    LOG_ERROR("mythic.vault", "dc_vault_loot_table references unknown item {}; skipped", candidateId);
                    continue;
                }

                // The query above filters on class_mask and armor_type, and
                // neither separates classes: most of the pool carries an "all
                // classes" mask, and leather/cloth/mail/plate are each shared
                // by two or three classes while 'Misc' (jewellery, cloaks,
                // weapons) is shared by all of them. Decide from the item
                // instead, or the vault offers a rogue intellect leather.
                if (player && !DarkChaos::CrossSystem::ItemClassFilter::IsItemForPlayer(player, candidateTemplate))
                    continue;

                candidates.push_back({ candidateId, 100 });
            } while (result->NextRow());
        }
        return candidates;
    };

    // Skips what the other vault slots already hold, and steers away from gear
    // the player already owns - otherwise the vault happily offers back a piece
    // that dropped in one of the very runs that filled it.
    //
    // Owned gear is a last resort rather than a hard exclusion: if the player
    // holds everything their spec's pool can offer, an owned piece is still a
    // better slot than falling through to a token.
    //
    // Unlike the run-loot roll this tests every candidate instead of drawing a
    // few times. It can afford to: at most nine picks per player per week, off
    // the map thread, next to the synchronous world query above.
    //
    // Reading the inventory beats persisting a run ledger - it catches gear
    // from every source (drops, vendors, crafting, an earlier vault claim), not
    // just this week's dungeons.
    auto pickWeighted = [&](std::vector<Candidate> const& candidates, std::unordered_set<uint32>& used) -> uint32
    {
        std::vector<Candidate> available;
        std::vector<Candidate> owned;

        for (auto const& c : candidates)
        {
            if (used.find(c.itemId) != used.end())
                continue;

            // player is never null here: an offline player is forced into
            // tokens-only mode above, and only the gear branches call this.
            // inBankAlso = true - a copy sitting in the bank is still a duplicate.
            if (player && player->GetItemCount(c.itemId, true) > 0)
                owned.push_back(c);
            else
                available.push_back(c);
        }

        std::vector<Candidate> const& pool = available.empty() ? owned : available;
        if (pool.empty()) return 0;

        return pool[urand(0, static_cast<uint32>(pool.size() - 1))].itemId;
    };

    std::unordered_set<uint32> usedItems;

    // Slots already rolled for this week under any season id, so a season
    // change mid-claim-window never rolls a slot a second time.
    std::unordered_set<uint8> existingSlots;
    if (QueryResult existing = CharacterDatabase.Query(
        "SELECT slot_index, item_id FROM dc_vault_reward_pool WHERE character_guid = {} AND week_start = {}",
        playerGuid, weekStart))
    {
        do
        {
            uint8 slotIndex = (*existing)[0].Get<uint8>();
            uint32 itemId = (*existing)[1].Get<uint32>();
            existingSlots.insert(slotIndex);
            if (itemId)
                usedItems.insert(itemId);
        } while (existing->NextRow());
    }

    auto insertReward = [&](uint8 slotIndex, uint32 itemId, uint32 tierIlvl)
    {
        // Store the item's own level, not the tier target. dc_vault_loot_table's
        // item_level_min is a tier label rather than a real item level (the
        // "239" tier holds ilvl 213 gear), and the panel shows whatever is
        // stored here - so using the target makes the vault advertise a level
        // the reward does not have. Rewards with no meaningful level of their
        // own (upgrade tokens) keep the tier figure.
        uint32 ilvl = tierIlvl;
        if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(itemId))
        {
            if ((proto->Class == ITEM_CLASS_ARMOR || proto->Class == ITEM_CLASS_WEAPON) && proto->ItemLevel > 0)
                ilvl = proto->ItemLevel;
        }

        CharacterDatabase.DirectExecute(
            "INSERT INTO dc_vault_reward_pool (character_guid, season_id, week_start, slot_index, item_id, item_level) "
            "VALUES ({}, {}, {}, {}, {}, {})",
            playerGuid, seasonId, weekStart, slotIndex, itemId, ilvl);
    };

    // Insert up to 9 vault choices (3 tracks x 3 slots), each slot yields ONE reward.
    // Slot indices: 1-3 Raid, 4-6 Mythic+, 7-9 PvP.
    for (uint8 slotInTrack = 1; slotInTrack <= 3; ++slotInTrack)
    {
        // --- RAID TRACK ---
        if (WeekReward const* boss = DarkChaos::GreatVault::GetSlotReward(raidBosses, raidThresholds[slotInTrack]))
        {
            uint8 globalSlot = slotInTrack;
            if (existingSlots.find(globalSlot) != existingSlots.end())
                goto mythic_track;

            uint32 itemId = 0;
            if (rewardMode == VAULT_MODE_TOKENS)
                itemId = DarkChaos::ItemUpgrade::GetUpgradeTokenItemId();
            else
            {
                auto candidates = fetchCandidates(boss->itemLevel);
                itemId = pickWeighted(candidates, usedItems);
                if (!itemId)
                    itemId = DarkChaos::ItemUpgrade::GetUpgradeTokenItemId();
            }

            if (itemId)
            {
                usedItems.insert(itemId);
                insertReward(globalSlot, itemId, boss->itemLevel);
            }
        }

mythic_track:
        // --- MYTHIC+ TRACK ---
        if (WeekReward const* key = DarkChaos::GreatVault::GetSlotReward(finishedKeys, mplusThresholds[slotInTrack]))
        {
            uint8 globalSlot = static_cast<uint8>(3 + slotInTrack);
            if (existingSlots.find(globalSlot) != existingSlots.end())
                goto pvp_track;

            // The item level the run itself paid (MythicDifficultyScaling::GetMythicItemLevel).
            // The old placeholder (200 + key * 3) landed below dc_vault_loot_table's
            // lowest band for every key under +13, so every M+ slot silently fell
            // back to a token.
            uint32 const mplusIlvl = key->itemLevel;

            uint32 itemId = 0;
            if (rewardMode == VAULT_MODE_TOKENS)
                itemId = DarkChaos::ItemUpgrade::GetUpgradeTokenItemId();
            else
            {
                auto candidates = fetchCandidates(mplusIlvl);
                itemId = pickWeighted(candidates, usedItems);
                if (!itemId)
                {
                    LOG_WARN("mythic.vault", "GreatVault: no M+ loot candidate for player {} at ilvl {} (key {}, spec '{}', armor '{}'); falling back to a token",
                        playerGuid, mplusIlvl, key->keystoneLevel, playerSpec, armorType);
                    itemId = DarkChaos::ItemUpgrade::GetUpgradeTokenItemId();
                }
            }

            if (itemId)
            {
                usedItems.insert(itemId);
                insertReward(globalSlot, itemId, mplusIlvl);
            }
        }

pvp_track:
        // --- PVP TRACK ---
        if (pvpWins >= pvpThresholds[slotInTrack])
        {
            uint8 globalSlot = static_cast<uint8>(6 + slotInTrack);
            if (existingSlots.find(globalSlot) != existingSlots.end())
                continue;

            uint32 itemId = 0;
            if (rewardMode == VAULT_MODE_TOKENS)
                itemId = DarkChaos::ItemUpgrade::GetUpgradeTokenItemId();
            else
            {
                auto candidates = fetchCandidates(pvpItemLevel);
                itemId = pickWeighted(candidates, usedItems);
                if (!itemId)
                    itemId = DarkChaos::ItemUpgrade::GetUpgradeTokenItemId();
            }

            if (itemId)
            {
                usedItems.insert(itemId);
                insertReward(globalSlot, itemId, pvpItemLevel);
            }
        }
    }

    LOG_INFO("mythic.vault", "Generated weekly vault pool for player {} (season {}, week {}): raidBosses={}, mplusRuns={}, pvpWins={}, rewardMode={}",
        playerGuid, seasonId, weekStart, raidBosses.size(), finishedKeys.size(), pvpWins, uint32(rewardMode));

    return true;
}

std::vector<std::tuple<uint8, uint32, uint32>> GreatVaultMgr::GetVaultRewardPool(ObjectGuid::LowType playerGuid, uint32 /*seasonId*/, uint32 weekStart)
{
    std::vector<std::tuple<uint8, uint32, uint32>> rewards; // tuple<slotIndex, itemId, itemLevel>

    // Keyed by week alone, like the generator (see GenerateVaultRewardPool).
    QueryResult result = CharacterDatabase.Query(
        "SELECT slot_index, item_id, item_level FROM dc_vault_reward_pool "
        "WHERE character_guid = {} AND week_start = {}",
        playerGuid, weekStart);

    if (result)
    {
        do
        {
            rewards.emplace_back(
                (*result)[0].Get<uint8>(),
                (*result)[1].Get<uint32>(),
                (*result)[2].Get<uint32>()
            );
        } while (result->NextRow());
    }

    return rewards;
}

bool GreatVaultMgr::ClaimVaultItemReward(Player* player, uint8 slot, uint32 itemId)
{
    if (!player)
        return false;

    if (slot < 1 || slot > 9)
        return false;

    uint32 guidLow = player->GetGUID().GetCounter();
    uint32 seasonId = sMythicRuns->GetCurrentSeasonId();
    // Retail-like grace window: claim LAST week's rewards during the current week.
    uint32 currentWeekStart = sMythicRuns->GetWeekStartTimestamp();
    uint32 weekStart = DarkChaos::Seasons::GetPreviousVaultWeekStart(currentWeekStart);
    if (weekStart == 0)
        return false;

    // Ensure weekly vault row exists so claim state is consistent even if player only does Raid/PvP.
    CharacterDatabase.DirectExecute(
        "INSERT IGNORE INTO dc_weekly_vault (character_guid, season_id, week_start) VALUES ({}, {}, {})",
        guidLow, seasonId, weekStart);

    // Check claim state. The week is the key: after a season change the claim
    // week's rows carry the previous season id, and a claim recorded under
    // either id must count.
    QueryResult claimRow = CharacterDatabase.Query(
        "SELECT COALESCE(MAX(reward_claimed), 0) FROM dc_weekly_vault WHERE character_guid = {} AND {}",
        guidLow, DarkChaos::GreatVault::ClaimWeekSql(weekStart));
    if (claimRow && (*claimRow)[0].Get<uint8>() != 0)
    {
        ChatHandler(player->GetSession()).SendSysMessage("You have already claimed your Great Vault reward.");
        return false;
    }

    // Validate slot is unlocked right now
    [[maybe_unused]] uint8 trackId = 0;
    [[maybe_unused]] uint8 slotInTrack = 0;
    DecodeGlobalSlotIndex(slot, trackId, slotInTrack);

    // Verify the item is actually in the pool for this slot
    QueryResult poolCheck = CharacterDatabase.Query(
        "SELECT item_id FROM dc_vault_reward_pool WHERE character_guid = {} AND week_start = {} AND slot_index = {}",
        guidLow, weekStart, slot);

    if (!poolCheck || (*poolCheck)[0].Get<uint32>() != itemId)
    {
        ChatHandler(player->GetSession()).SendSysMessage("Invalid reward selection.");
        return false;
    }

    ItemTemplate const* itemTemplate = sObjectMgr->GetItemTemplate(itemId);
    if (!itemTemplate)
    {
        // The pool holds an entry that no longer exists in item_template.
        // Refuse rather than burning the player's one claim on nothing.
        LOG_ERROR("mythic.vault", "Vault slot {} for player {} holds unknown item {}; claim refused",
            slot, guidLow, itemId);
        ChatHandler(player->GetSession()).SendSysMessage("That reward is no longer available. Please contact a game master.");
        return false;
    }

    // Give item; DistributeItem mails it if bags are full (no silent data loss).
    if (!DarkChaos::CrossSystem::GetRewardDistributor()->DistributeItem(
            player, itemId, 1, DarkChaos::CrossSystem::SystemId::None, "vault_claim"))
    {
        ChatHandler(player->GetSession()).SendSysMessage("Could not deliver your Great Vault reward. Please try again.");
        return false;
    }

    // Name what was handed over. A stackable reward (upgrade tokens) merges
    // into an existing stack, so without this the player sees no visible
    // change and assumes the claim failed.
    ChatHandler(player->GetSession()).PSendSysMessage("Great Vault reward: {} received.",
        BuildVaultItemLink(itemTemplate));

    // Mark as claimed regardless of whether the item was stored or mailed.
    uint64 now = static_cast<uint64>(GameTime::GetGameTime().count());
    CharacterDatabase.DirectExecute(
        "UPDATE dc_weekly_vault SET reward_claimed = 1, claimed_slot = {}, claimed_item_id = {}, claimed_at = NOW() "
        "WHERE character_guid = {} AND week_start = {}",
        slot, itemId, guidLow, weekStart);

    CharacterDatabase.DirectExecute(
        "UPDATE dc_vault_reward_pool SET claimed = 1, claimed_at = {} "
        "WHERE character_guid = {} AND week_start = {} AND slot_index = {}",
        now, guidLow, weekStart, slot);

    LOG_INFO("mythic.vault", "Player {} claimed vault reward item {} from slot {}", player->GetName(), itemId, slot);

    DarkChaos::CrossSystem::EventBus::instance()->PublishVaultClaim(player, seasonId, slot, itemId, 0, 0);
    return true;
}

// ============================================================================
// Weekly raid and PvP progress writers
// ============================================================================

// Records every raid encounter credit for each character in the raid map.
// A row is one boss (map + encounter index) per character per week; the 10-
// and 25-player versions of a boss share an index, so a boss counts once a
// week, as the retail vault counts it. A second kill only raises the difficulty
// (heroic pays more than normal in the vault), so credit is not tied to
// `updated` (a raid without an instance script never sets it).
class GreatVaultRaidProgressScript : public GlobalScript
{
public:
    GreatVaultRaidProgressScript() : GlobalScript("GreatVaultRaidProgressScript", {
        GLOBALHOOK_ON_AFTER_UPDATE_ENCOUNTER_STATE
    }) { }

    void OnAfterUpdateEncounterState(Map* map, EncounterCreditType type, uint32 creditEntry,
        Unit* /*source*/, Difficulty /*difficulty_fixed*/, DungeonEncounterList const* encounters,
        uint32 /*dungeonCompleted*/, bool /*updated*/) override
    {
        if (!map || !encounters || !map->IsRaid())
            return;

        if (!sConfigMgr->GetOption<bool>("MythicPlus.Vault.Enabled", true))
            return;

        DungeonEncounter const* killed = nullptr;
        for (DungeonEncounter const* encounter : *encounters)
        {
            if (encounter && encounter->dbcEntry
                && encounter->creditType == type && encounter->creditEntry == creditEntry)
            {
                killed = encounter;
                break;
            }
        }

        if (!killed || !HasVaultProgressTable(RAID_KILLS_TABLE))
            return;

        uint32 const weekStart = DarkChaos::Seasons::GetVaultWeekStartTimestamp();
        uint32 const encounterIndex = killed->dbcEntry->encounterIndex;
        uint32 const difficulty = static_cast<uint32>(map->GetDifficulty());

        std::string values;
        for (auto const& ref : map->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player)
                continue;

            if (!values.empty())
                values += ", ";
            values += Acore::StringFormat("({}, {}, {}, {}, {})",
                player->GetGUID().GetCounter(), weekStart, map->GetId(), encounterIndex, difficulty);
        }

        if (values.empty())
            return;

        CharacterDatabase.Execute("INSERT INTO dc_vault_raid_kills "
            "(character_guid, week_start, map_id, encounter_index, difficulty) VALUES " + values +
            " ON DUPLICATE KEY UPDATE difficulty = GREATEST(difficulty, VALUES(difficulty))");
    }
};

// Counts one win per character for every battleground, arena (rated or
// skirmish) and HLBG match its team wins. HLBG is a Battleground subclass and
// ends through Battleground::EndBattleground, so this one hook covers it. A
// draw (TEAM_NEUTRAL) is nobody's win.
class GreatVaultPvpProgressScript : public AllBattlegroundScript
{
public:
    GreatVaultPvpProgressScript() : AllBattlegroundScript("GreatVaultPvpProgressScript", {
        ALLBATTLEGROUNDHOOK_ON_BATTLEGROUND_END_REWARD
    }) { }

    void OnBattlegroundEndReward(Battleground* bg, Player* player, TeamId winnerTeamId) override
    {
        if (!bg || !player || winnerTeamId == TEAM_NEUTRAL || player->GetBgTeamId() != winnerTeamId)
            return;

        if (!sConfigMgr->GetOption<bool>("MythicPlus.Vault.Enabled", true))
            return;

        if (!HasVaultProgressTable(PVP_WINS_TABLE))
            return;

        CharacterDatabase.Execute(
            "INSERT INTO dc_vault_pvp_wins (character_guid, week_start, wins) VALUES ({}, {}, 1) "
            "ON DUPLICATE KEY UPDATE wins = wins + 1",
            player->GetGUID().GetCounter(), DarkChaos::Seasons::GetVaultWeekStartTimestamp());
    }
};

void AddSC_great_vault_progress()
{
    new GreatVaultRaidProgressScript();
    new GreatVaultPvpProgressScript();
}
