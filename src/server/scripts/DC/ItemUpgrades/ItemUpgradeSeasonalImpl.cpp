/*
 * DarkChaos Item Upgrade - registration with the seasonal system
 *
 * Author: DarkChaos Development Team
 * Date: November 5, 2025
 */

#include "ItemUpgradeProcScaling.h"
#include "DC/Seasons/SeasonalSystem.h"

void AddSC_ItemUpgradeSeasonal()
{
    using namespace DarkChaos::Seasonal;

    SystemRegistration reg;
    reg.system_name = "item_upgrades";
    reg.system_version = "4.0";
    reg.priority = 100;

    // The season decides which tier an item level maps to, so the set of upgrade-eligible items, and therefore
    // which procs scale, can change without any item data moving. Re-index instead of leaving the startup
    // snapshot in place for the rest of the uptime.
    reg.on_season_event = [](uint32 /*season_id*/, SeasonEventType event_type)
    {
        if (event_type == SEASON_EVENT_START)
            DarkChaos::ItemUpgrade::RebuildProcSpellRegistry();
    };

    if (GetSeasonalManager())
        GetSeasonalManager()->RegisterSystem(reg);
}
