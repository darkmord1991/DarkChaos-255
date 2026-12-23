#ifndef DC_GREAT_VAULT_H
#define DC_GREAT_VAULT_H

#include "Common.h"
#include "ObjectGuid.h"
#include <string>
#include <vector>
#include <tuple>

class Player;

namespace DarkChaos
{
namespace GreatVault
{
    // Weekly raid and PvP progress for the vault, as parenthesised scalar
    // subqueries over the week that starts at weekStart. Both rows are written
    // by the vault's own hooks (GreatVault.cpp): unique raid bosses per week in
    // dc_vault_raid_kills, battleground/arena/HLBG wins in dc_vault_pvp_wins.
    // While a table is missing (its pending SQL not applied yet) the fragment
    // is the literal 0, so the rest of the vault query still runs.
    std::string RaidBossCountSql(uint32 guidLow, uint32 weekStart);
    // Condition for the dc_weekly_vault rows whose claim state counts for the week. Read claims through this:
    // a clock or time zone change moves the week start, and must not open a claimed week a second time.
    std::string ClaimWeekSql(uint32 weekStart);
    std::string PvpWinCountSql(uint32 guidLow, uint32 weekStart);

    // What one finished key or one raid boss of the week is worth in the vault.
    struct WeekReward
    {
        uint32 itemLevel = 0;
        uint8 keystoneLevel = 0; // 0 for a raid boss
    };

    // The week's finished keys and raid bosses, grouped: select list and source of {map, keystone level or raid
    // difficulty, how often}, to be put behind a SELECT. The raid one is empty while its table is missing.
    std::string FinishedKeyRowsSql(uint32 guidLow, uint32 weekStart, uint32 weekEnd);
    std::string RaidBossRowsSql(uint32 guidLow, uint32 weekStart);

    // One such row, as `count` rewards at the item level the dungeon or raid pays.
    void AddFinishedKeys(std::vector<WeekReward>& rewards, uint32 mapId, uint8 keystoneLevel, uint32 count);
    void AddRaidBosses(std::vector<WeekReward>& rewards, uint32 mapId, uint8 difficulty, uint32 count);

    // Best reward first. By item level, not by keystone level: a +2 in a level 230 dungeon pays more than a +20
    // in a WotLK one.
    void SortBestFirst(std::vector<WeekReward>& rewards);

    // The reward of the slot that `needed` keys or bosses unlock: the needed-th best. nullptr while locked.
    WeekReward const* GetSlotReward(std::vector<WeekReward> const& sortedRewards, uint32 needed);

    // Finished keys the vault looks at per week.
    constexpr std::size_t MAX_VAULT_KEYS = 8;
}
}

class GreatVaultMgr
{
public:
    static GreatVaultMgr* instance();

    // Generates the weekly reward pool for a player based on their progress.
    // seasonId only tags the rows it inserts; progress and existing slots are
    // read by week_start, whatever season they were written under.
    bool GenerateVaultRewardPool(ObjectGuid::LowType playerGuid, uint32 seasonId, uint32 weekStart);

    // Retrieves the current reward pool (slot, itemId, itemLevel)
    std::vector<std::tuple<uint8, uint32, uint32>> GetVaultRewardPool(ObjectGuid::LowType playerGuid, uint32 seasonId, uint32 weekStart);

    // Claims a reward from the vault. The claim week is last week; its pool,
    // claim state and runs are matched by week_start alone, so a week that
    // ran under the previous season stays claimable after a season change.
    bool ClaimVaultItemReward(Player* player, uint8 slot, uint32 itemId);

    // Helper to get threshold for a specific slot (1, 2, 3)
    uint8 GetVaultThreshold(uint8 slotIndex) const;

private:
    GreatVaultMgr() = default;
    ~GreatVaultMgr() = default;
};

#define sGreatVault GreatVaultMgr::instance()

#endif // DC_GREAT_VAULT_H
