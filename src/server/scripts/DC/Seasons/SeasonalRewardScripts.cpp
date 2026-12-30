/*
 * Seasonal Reward System - Script Hooks
 *
 * Player scripts and world update hooks for seasonal reward system
 *
 * Author: DarkChaos Development Team
 * Date: November 22, 2025
 */

#include "SeasonalRewardSystem.h"
#include "SeasonalSystem.h"
#include "ScriptMgr.h"
#include "Player.h"
#include "Creature.h"
#include "QuestDef.h"
#include "Group.h"
#include "dc_update_profiler.h"
#include "WorldSession.h"

using namespace DarkChaos::SeasonalRewards;

// Seasonal credit for one creature kill: the credited player, or the members of
// their group near the kill. Each kill reaches this once, from one of the two
// hooks below (a player's killing blow, or one by something a player owns).
static void CreditCreatureKill(Player* player, Creature* creature)
{
    if (Group* group = player->GetGroup())
    {
        // Award to all group members in range
        for (GroupReference* itr = group->GetFirstMember(); itr != nullptr; itr = itr->next())
        {
            // 100 yard range, on the kill's map: IsInRange compares coordinates only.
            Player* member = itr->GetSource();
            if (member && member->IsInMap(creature) && member->IsInRange(creature, 100.0f, true))
                sSeasonalRewards->ProcessCreatureKill(member, creature);
        }
    }
    else
        sSeasonalRewards->ProcessCreatureKill(player, creature); // Solo kill
}

// =====================================================================
// Player Script Hooks
// =====================================================================

class SeasonalRewardPlayerScript : public PlayerScript
{
public:
    SeasonalRewardPlayerScript() : PlayerScript("SeasonalRewardPlayerScript",
    {
        PLAYERHOOK_ON_CREATURE_KILL, PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_LOGOUT,
        PLAYERHOOK_ON_PLAYER_COMPLETE_QUEST
    }) {}

    // Check weekly reset on login
    void OnPlayerLogin(Player* player) override
    {
        // A bot has no use for the chest notice and its query. The week still rolls with its next reward.
        if (!sSeasonalRewards->GetConfig().enabled || player->GetSession()->IsBot())
            return;

        if (sSeasonalRewards->IsNewWeek(player))
        {
            sSeasonalRewards->ResetWeeklyStats(player);

            // Check if player has an uncollected chest with something in it
            // (empty chests are no longer stored). The claim goes through the
            // DC-Welcome season tracker; `.season chest` only lists the chest.
            WeeklyChest* chest = sSeasonalRewards->GetWeeklyChest(player);
            if (chest && !chest->collected)
            {
                ChatHandler(player->GetSession()).PSendSysMessage(
                    "|cff00ff00[Seasonal Rewards]|r You have an uncollected weekly chest! "
                    "Type |cffffcc00/seasonal claim|r or open |cffffcc00/seasonal|r to claim it.");
            }
        }
    }

    // Drop cached per-player season data so the cache stays bounded by
    // online players (it previously grew for the whole server uptime).
    void OnPlayerLogout(Player* player) override
    {
        if (!player)
            return;

        if (auto* manager = DarkChaos::Seasonal::GetSeasonalManager())
            manager->InvalidatePlayerData(player->GetGUID().GetCounter());
    }

    // Process quest rewards
    void OnPlayerCompleteQuest(Player* player, Quest const* quest) override
    {
        if (!sSeasonalRewards->GetConfig().enabled || !player || !quest)
            return;

        sSeasonalRewards->ProcessQuestReward(player, quest);
    }

    // Process creature kills. Fires only when a player lands the killing blow;
    // SeasonalRewardUnitScript takes the kills by pets, guardians and totems.
    void OnPlayerCreatureKill(Player* player, Creature* creature) override
    {
        if (!sSeasonalRewards->GetConfig().enabled || !player || !creature)
            return;

        CreditCreatureKill(player, creature);
    }
};

// =====================================================================
// Unit Script: kills by something a player owns
// =====================================================================

// A boss finished by a hunter's pet, a guardian (treants, ghouls, feral spirits),
// a totem, a charmed creature or a vehicle never reaches OnPlayerCreatureKill, so
// it did not count for the seasonal chest. Unit::Kill passes every death through
// here with its killer, and the owning player gets the credit.
class SeasonalRewardUnitScript : public UnitScript
{
public:
    SeasonalRewardUnitScript() : UnitScript("SeasonalRewardUnitScript", true, { UNITHOOK_ON_UNIT_DEATH }) { }

    void OnUnitDeath(Unit* unit, Unit* killer) override
    {
        // A player's killing blow is OnPlayerCreatureKill's. Unit::Kill fires that hook
        // for exactly these kills, so skipping them here is what keeps a kill from
        // counting twice.
        if (!killer || killer->IsPlayer() || !sSeasonalRewards->GetConfig().enabled)
            return;

        // killer == unit is a creature killing itself (KillSelf), no one's kill.
        Creature* creature = unit ? unit->ToCreature() : nullptr;
        if (!creature || killer == unit)
            return;

        // Owner or charmer, looked up on the kill's map; nullptr for an NPC's kill.
        if (Player* owner = killer->GetCharmerOrOwnerPlayerOrPlayerItself())
            CreditCreatureKill(owner, creature);
    }
};

// =====================================================================
// World Script for periodic updates
// =====================================================================

class SeasonalRewardWorldScript : public WorldScript
{
public:
    SeasonalRewardWorldScript() : WorldScript("SeasonalRewardWorldScript") {}

    void OnAfterConfigLoad(bool reload) override
    {
        // `.reload config` re-reads the settings and the reward tables, nothing more.
        // The startup registration below is still in place (registering again is
        // refused as a duplicate name), and the stats in memory are at least as new
        // as the table, since every save is an async Execute a fresh read can beat.
        if (reload)
        {
            sSeasonalRewards->ReloadConfiguration();
            return;
        }

        sSeasonalRewards->LoadConfiguration();
        sSeasonalRewards->LoadPlayerStats();
        sSeasonalRewards->Initialize();

        // Register with generic seasonal system if available
        if (DarkChaos::Seasonal::GetSeasonalManager())
        {
            DarkChaos::Seasonal::SystemRegistration registration;
            registration.system_name = sSeasonalRewards->GetSystemName();
            registration.system_version = std::to_string(sSeasonalRewards->GetSystemVersion());
            registration.priority = 100; // Standard priority

            // Bind callbacks to SeasonalRewardManager methods
            registration.on_season_event = [](uint32 season_id, DarkChaos::Seasonal::SeasonEventType event_type) {
                if (event_type == DarkChaos::Seasonal::SEASON_EVENT_START)
                    sSeasonalRewards->OnSeasonStart(season_id);
                else if (event_type == DarkChaos::Seasonal::SEASON_EVENT_END)
                    sSeasonalRewards->OnSeasonEnd(season_id);
            };

            registration.on_player_season_change = [](uint32 player_guid, uint32 old_season, uint32 new_season) {
                sSeasonalRewards->OnPlayerSeasonChange(player_guid, old_season, new_season);
            };

            registration.validate_season_transition = [](uint32 player_guid, uint32 season_id) {
                return sSeasonalRewards->ValidateSeasonTransition(player_guid, season_id);
            };

            registration.initialize_player_data = [](uint32 /*player_guid*/, uint32 /*season_id*/) {
                // Player stats are auto-initialized on first access
            };

            registration.cleanup_season_data = [](uint32 season_id) {
                sSeasonalRewards->CleanupFromSeason(season_id);
            };

            if (DarkChaos::Seasonal::GetSeasonalManager()->RegisterSystem(registration))
            {
                LOG_INFO("module.dc", ">> [SeasonalRewards] Registered with SeasonalManager");
            }
            else
            {
                LOG_ERROR("module.dc", ">> [SeasonalRewards] Failed to register with SeasonalManager!");
            }
        }
        else
        {
            LOG_WARN("module.dc", ">> [SeasonalRewards] SeasonalManager not available - running in standalone mode");
        }
    }

    void OnUpdate(uint32 diff) override
    {
        DarkChaos::ScopedUpdateProfiler _prof("SeasonalRewards");
        sSeasonalRewards->Update(diff);
    }

    void OnShutdown() override
    {
        sSeasonalRewards->FlushPlayerStats();
    }
};

// =====================================================================
// Registration
// =====================================================================

void AddSC_SeasonalRewardScripts()
{
    new SeasonalRewardPlayerScript();
    new SeasonalRewardUnitScript();
    new SeasonalRewardWorldScript();
}
