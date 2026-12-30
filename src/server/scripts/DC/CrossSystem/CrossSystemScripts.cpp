/*
 * DarkChaos Cross-System World Script
 *
 * Hooks into AzerothCore's world events to trigger cross-system functionality.
 *
 * Author: DarkChaos Development Team
 * Date: January 2026
 */

#include "CrossSystemDbSchema.h"
#include "CrossSystemManager.h"
#include "CrossSystemWorldBossMgr.h"
#include "SeasonResolver.h"
#include "Chat.h"
#include "Config.h"
#include "Creature.h"
#include "DatabaseEnv.h"
#include "Log.h"
#include "Map.h"
#include "MapLayerMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "StringFormat.h"
#include "World.h"
#include "dc_update_profiler.h"

using namespace DarkChaos::CrossSystem;

// Forward declaration for world boss registration
static void RegisterGiantIslesWorldBosses();

// =========================================================================
// Season Source Consistency Check
// =========================================================================

// The config overrides dc_seasons (see SeasonResolver.h). A silent override is
// how the two used to drift apart unnoticed, so say so loudly at startup.
static void VerifySeasonSourcesAgree()
{
    uint32 const configured =
        sConfigMgr->GetOption<uint32>("DarkChaos.ActiveSeasonID", 0);

    if (!configured)
        return; // No override set: dc_seasons is authoritative, nothing to compare.

    uint32 contentSeason = 0;
    if (DarkChaos::Seasonal::SeasonalManager* manager = DarkChaos::Seasonal::GetSeasonalManager())
        contentSeason = manager->GetCurrentSeasonId();

    if (contentSeason && contentSeason != configured)
    {
        LOG_ERROR("dc.season",
            "Season source mismatch: worldserver.conf DarkChaos.ActiveSeasonID = {} "
            "but dc_seasons has season {} active. The config wins, so season {} is in "
            "use by every DC system. Align them, or clear DarkChaos.ActiveSeasonID to "
            "let the table decide.",
            configured, contentSeason, configured);
    }
}

// =========================================================================
// World Script - Global Hooks
// =========================================================================

class CrossSystemWorldScript : public WorldScript
{
public:
    CrossSystemWorldScript() : WorldScript("dc_cross_system_world") {}

    void OnAfterConfigLoad(bool /*reload*/) override
    {
        // Loads at startup and again on `.reload config`.
        sWorldBossMgr->LoadConfig();
    }

    void OnStartup() override
    {
        LOG_INFO("dc.crosssystem", "CrossSystemWorldScript: OnStartup");
        GetManager()->Initialize();

        // Warn if the config override and dc_seasons disagree.
        VerifySeasonSourcesAgree();

        // Register world bosses with WorldBossMgr
        RegisterGiantIslesWorldBosses();
    }

    void OnShutdown() override
    {
        LOG_INFO("dc.crosssystem", "CrossSystemWorldScript: OnShutdown");
        GetManager()->Shutdown();
    }

    void OnUpdate(uint32 diff) override
    {
        DarkChaos::ScopedUpdateProfiler _prof("CrossSystem");
        GetManager()->OnWorldUpdate(diff);
    }
};

// =========================================================================
// Player Script - Player Lifecycle Hooks
// =========================================================================

class CrossSystemPlayerScript : public PlayerScript
{
public:
    CrossSystemPlayerScript() : PlayerScript("dc_cross_system_player",
    {
        PLAYERHOOK_ON_CREATURE_KILL, PLAYERHOOK_ON_LEVEL_CHANGED, PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_LOGOUT,
        PLAYERHOOK_ON_MAP_CHANGED, PLAYERHOOK_ON_PLAYER_COMPLETE_QUEST, PLAYERHOOK_ON_PLAYER_KILLED_BY_CREATURE,
        PLAYERHOOK_ON_PVP_KILL
    }) {}

    void OnPlayerLogin(Player* player) override
    {
        GetManager()->OnPlayerLogin(player, false);  // Note: firstLogin not available in this hook
    }

    void OnPlayerLogout(Player* player) override
    {
        GetManager()->OnPlayerLogout(player);
    }

    void OnPlayerLevelChanged(Player* player, uint8 oldLevel) override
    {
        GetManager()->OnPlayerLevelChanged(player, oldLevel, player->GetLevel());
    }

    void OnPlayerKilledByCreature(Creature* /*killer*/, Player* player) override
    {
        GetManager()->OnPlayerDeath(player, nullptr);
    }

    void OnPlayerPVPKill(Player* killer, Player* killed) override
    {
        GetManager()->OnPlayerDeath(killed, killer);
    }

    void OnPlayerMapChanged(Player* player) override
    {
        if (player && player->GetMap())
        {
            GetManager()->OnPlayerEnterMap(player, player->GetMap());
        }
    }

    void OnPlayerCompleteQuest(Player* player, Quest const* quest) override
    {
        if (player && quest)
        {
            GetManager()->OnQuestComplete(player, quest->GetQuestId());
        }
    }

    void OnPlayerCreatureKill(Player* player, Creature* creature) override
    {
        if (!player || !creature)
            return;

        // Check if it's a boss
        bool isBoss = creature->IsDungeonBoss() || creature->isWorldBoss();

        if (isBoss)
        {
            GetManager()->OnBossKilled(player, creature, creature->isWorldBoss());
        }
        else
        {
            GetManager()->OnCreatureKilled(player, creature);
        }
    }
};

// =========================================================================
// World Boss Loot Lockout - Global Loot Hooks
// =========================================================================

class CrossSystemWorldBossLootScript : public GlobalScript
{
public:
    CrossSystemWorldBossLootScript() : GlobalScript("dc_world_boss_loot") {}

    // Item-level eligibility. Called many times (per item, per group viewer), so it stays SILENT.
    // Per CALL_ENABLED_BOOLEAN_HOOKS, returning true here BLOCKS the item for this player.
    bool OnAllowedForPlayerLootCheck(Player const* player, ObjectGuid source) override
    {
        return IsLockedForBoss(player, source);
    }

    // Corpse open. Fires once in Player::SendLoot; the natural place for the one-shot message.
    bool OnAllowedToLootContainerCheck(Player const* player, ObjectGuid source) override
    {
        if (!IsLockedForBoss(player, source))
            return false; // allow

        if (player)
        {
            uint32 const entry = source.GetEntry();
            std::string name = "this world boss";
            if (DarkChaos::CrossSystem::WorldBossInfo* info = sWorldBossMgr->GetBossInfo(entry))
                name = info->displayName;

            if (sWorldBossMgr->IsPlayerLockedOut(player, entry))
            {
                uint32 const remaining = sWorldBossMgr->GetLockoutRemaining(player, entry);
                ChatHandler(player->GetSession()).SendSysMessage(Acore::StringFormat(
                    "|cffff2020Loot lockout:|r you have already claimed {} this reset. Available again in {}.",
                    name, WorldBossMgr::FormatDuration(remaining)));
            }
            else
            {
                ChatHandler(player->GetSession()).SendSysMessage(Acore::StringFormat(
                    "|cffff2020Loot lockout:|r only players who were there when {} died can loot it.", name));
            }
        }
        return true; // block opening the corpse (engine also sends LOOT_ERROR_DIDNT_KILL)
    }

private:
    // True only when the source is one of our registered world bosses AND the player may not loot
    // it: locked out by an earlier kill, or not locked (credited) by the kill that left this corpse.
    static bool IsLockedForBoss(Player const* player, ObjectGuid source)
    {
        if (!sWorldBossMgr->IsLockoutEnabled() || !player)
            return false;

        uint32 const entry = source.GetEntry();
        if (!sWorldBossMgr->GetBossInfo(entry)) // not a managed world boss -> never interfere
            return false;

        // Unrecorded while the core fills the loot, which runs before the boss's JustDied.
        if (sWorldBossMgr->GetKillCredit(player, source) == WorldBossMgr::KillCredit::NotCredited)
            return true;

        return sWorldBossMgr->IsPlayerLockedOut(player, entry);
    }
};

// =========================================================================
// Registration
// =========================================================================

// =========================================================================
// Player Script - Deleted Characters
// =========================================================================

// Character guids are given out again: the generator starts at the highest guid left in `characters`, so a new
// character can get the guid of a deleted one, and with it whatever is still stored under that guid (prestige,
// keystone, vault, duel record). Every DC table keyed by one character belongs here.
//
// Not here: rows of an account (transmog collection, worldforged claims, path progress), rows of an item that may
// have changed hands (dc_item_upgrades, dc_heirloom_upgrades), logs and match history, and crafting orders, which
// their own script removes together with the board's copy in memory.
//
// Each column is the first one of an index, so a delete locks this character's rows and not the table
// (dc_mythic_weekly_best has no such index and under 2,000 rows).
struct CharacterRows
{
    char const* Table;
    char const* Column;
};

static constexpr CharacterRows DeletedCharacterRows[] =
{
    // Progression
    { "dc_character_challenge_modes",         "guid" },
    { "dc_character_prestige",                "guid" },
    { "dc_character_prestige_talents",        "guid" },
    { "dc_prestige_challenges",               "guid" },
    { "dc_prestige_challenge_rewards",        "guid" },
    { "dc_character_dungeon_progress",        "guid" },
    { "dc_character_dungeon_quests_completed", "guid" },
    { "dc_character_dungeon_statistics",      "guid" },
    { "dc_character_difficulty_completions",  "guid" },
    { "dc_character_first_craft",             "guid" },
    { "dc_character_profession_week",         "guid" },
    { "dc_pet_identity",                      "owner" },
    { "dc_player_seasonal_stats",             "player_guid" },
    { "dc_player_seasonal_chests",            "player_guid" },
    { "dc_player_season_data",                "player_guid" },
    { "dc_player_artifact_discoveries",       "player_guid" },
    { "dc_player_artifact_mastery",           "player_guid" },
    { "dc_player_weekly_cap_snapshot",        "player_guid" },

    // Mythic+ and the vault
    { "dc_player_keystones",                  "player_guid" },
    { "dc_mythic_weekly_best",                "player_guid" },
    { "dc_mplus_scores",                      "character_guid" },
    { "dc_mplus_runs",                        "character_guid" },
    { "dc_weekly_vault",                      "character_guid" },
    { "dc_vault_reward_pool",                 "character_guid" },
    { "dc_vault_pvp_wins",                    "character_guid" },
    { "dc_vault_raid_kills",                  "character_guid" },
    { "dc_spectator_settings",                "player_guid" },

    // PvP and groups
    { "dc_hlbg_player_stats",                 "player_guid" },
    { "dc_duel_statistics",                   "player_guid" },
    { "dc_group_finder_listings",             "leader_guid" },
    { "dc_group_finder_scheduled_events",     "leader_guid" },
    { "dc_group_finder_applications",         "player_guid" },
    { "dc_group_finder_event_signups",        "player_guid" },
    { "dc_group_finder_rewards",              "player_guid" },

    // Looks, settings and the account's friend pool
    { "dc_character_transmog",                "guid" },
    { "dc_character_enchant_visual",          "guid" },
    { "dc_character_shapeshift_form",         "guid" },
    { "dc_player_qos_settings",               "guid" },
    { "dc_player_welcome",                    "guid" },
    { "dc_player_seen_features",              "guid" },
    { "dc_aoeloot_preferences",               "player_guid" },
    { "dc_aoeloot_detailed_stats",            "player_guid" },
    { "dc_aoeloot_accumulated",               "player_guid" },
    { "dc_account_social_friends",            "friend_guid" }
};

class CrossSystemDeletedCharacterScript : public PlayerScript
{
public:
    CrossSystemDeletedCharacterScript() : PlayerScript("dc_cross_system_deleted_character",
        { PLAYERHOOK_ON_DELETE_FROM_DB }) {}

    // In the core's own transaction: the character and its DC rows go together or not at all. A statement on a
    // missing table would stop the server, hence the check; its answer is cached after the first deletion.
    void OnPlayerDeleteFromDB(CharacterDatabaseTransaction trans, uint32 guid) override
    {
        for (CharacterRows const& rows : DeletedCharacterRows)
            if (DC::DbSchema::CharacterColumnExists(rows.Table, rows.Column))
                trans->Append("DELETE FROM `{}` WHERE `{}` = {}", rows.Table, rows.Column, guid);
    }
};

// =========================================================================
// World bosses exist in the first layer of a map only
// =========================================================================

class CrossSystemWorldBossLayerScript : public AllCreatureScript
{
public:
    CrossSystemWorldBossLayerScript() : AllCreatureScript("dc_world_boss_first_layer",
        { ALLCREATUREHOOK_ON_CREATURE_ADD_WORLD }) {}

    // Their spawns are not loaded in the other layers (Creature::LoadCreatureFromDB). This takes away one that a script
    // or a game master summons there. The map still works with the creature when this is called, so it goes with its
    // first update.
    void OnCreatureAddWorld(Creature* creature) override
    {
        Map const* map = creature->FindMap();
        if (map && map->IsLayer() && sMapLayerMgr->IsFirstLayerCreature(creature->GetEntry()))
            creature->m_Events.AddEventAtOffset([creature]() { creature->AddObjectToRemoveList(); }, 1ms);
    }
};

void AddSC_dc_cross_system_scripts()
{
    new CrossSystemWorldScript();
    new CrossSystemPlayerScript();
    new CrossSystemDeletedCharacterScript();
    new CrossSystemWorldBossLootScript();
    new CrossSystemWorldBossLayerScript();
}

// =========================================================================
// World Boss Registration
// =========================================================================

static void RegisterGiantIslesWorldBosses()
{
    // Giant Isles world bosses
    // Format: RegisterBoss(entry, spawnId, displayName, zoneId, respawnTimeSeconds)
    // zoneId 5006 = Giant Isles
    sWorldBossMgr->RegisterBoss(400100, 9000190, "Oondasta, King of Dinosaurs", 5006, 1800);
    sWorldBossMgr->RegisterBoss(400101, 9000189, "Thok the Bloodthirsty", 5006, 1800);
    sWorldBossMgr->RegisterBoss(400102, 9000191, "Nalak the Storm Lord", 5006, 1800);

    LOG_INFO("dc.crosssystem", "WorldBossMgr: Registered 3 Giant Isles world bosses");
}
