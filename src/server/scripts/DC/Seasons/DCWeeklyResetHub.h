#pragma once

#include "Define.h"

namespace DarkChaos
{
namespace Seasons
{
    // Canonical seconds-per-week constant shared by all DC systems.
    inline constexpr uint32 SECONDS_PER_WEEK = 604800;

    // Uses the same week boundary logic as Great Vault/Mythic+ (week_start columns).
    uint32 GetVaultWeekStartTimestamp();

    // The week start before / after the given one. Week starts are local calendar instants, so a
    // neighbouring week is 7 calendar days away, not always SECONDS_PER_WEEK: across a DST change
    // the plain subtraction gives a key no row was ever stored under. Use these for week_start keys.
    uint32 GetPreviousVaultWeekStart(uint32 weekStart);
    uint32 GetNextVaultWeekStart(uint32 weekStart);

    // Runs the global weekly reset tasks if the stored week_start differs from current.
    // Safe to call periodically; persisted via `dc_weekly_reset_state`.
    void RunWeeklyResetIfNeeded();

    // Runs Great Vault table cleanup (keeps last week reward pool; keeps 52 weeks of history rows).
    void CleanupGreatVaultTables(uint32 currentWeekStart);

    // Resets ItemUpgrades weekly-earned counters.
    void ResetItemUpgradeWeeklyEarned();

    // Deletes one batch of dc_token_transaction_log rows older than
    // DarkChaos.Seasonal.TokenLogRetentionWeeks (default 4, 0 = keep all). Called every
    // 10 minutes by the weekly reset world script, so a backlog drains over several passes.
    void PruneTokenTransactionLog();
}
}
