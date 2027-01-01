/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license
 * Copyright (C) 2025+ DarkChaos-255 Custom Scripts
 *
 * Dungeon QoL: shared config snapshot, combat helpers, the last player's stay
 * in a 5-player dungeon and the single script entry point AddSC_dc_dungeon_qol().
 */

#include "dc_dungeon_qol.h"
#include "Config.h"
#include "Group.h"
#include "InstanceSaveMgr.h"
#include "InstanceScript.h"
#include "Log.h"
#include "Map.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "StringConvert.h"
#include "Tokenize.h"
#include "WorldSession.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <mutex>
#include <string>
#include <string_view>
#include <unordered_map>

namespace
{
    // The DC custom raids (Map.dbc InstanceType 2): Blackwing Descent, Timbermaw Hold,
    // Emerald Sanctum, Castle Nathria, Naxxramas 40.
    constexpr char const* DEFAULT_RAID_MAPS = "669,819,824,2296,2921";

    // The DC 5-player dungeons with no DungeonEncounter.dbc rows: Stratholme 821 (Baron Rivendare,
    // and Balnazzar - Dathrohan becomes entry 5500066 mid-fight), Scholomance 822 (Darkmaster
    // Gandling), Shadowfang Keep Cata 825 (Lord Godfrey).
    constexpr char const* DEFAULT_FINAL_BOSSES = "821:5500038,821:5500066,822:5700000,825:5046964";

    std::mutex g_settingsLock;
    std::shared_ptr<DC::DungeonQoL::Settings const> g_settings;

    std::string_view TrimToken(std::string_view token)
    {
        while (!token.empty() && std::isspace(static_cast<unsigned char>(token.front())))
            token.remove_prefix(1);

        while (!token.empty() && std::isspace(static_cast<unsigned char>(token.back())))
            token.remove_suffix(1);

        return token;
    }

    std::unordered_set<uint32> ParseMapList(std::string const& text, char const* key)
    {
        std::unordered_set<uint32> maps;
        for (std::string_view token : Acore::Tokenize(text, ',', false))
        {
            token = TrimToken(token);
            if (token.empty())
                continue;

            if (Optional<uint32> mapId = Acore::StringTo<uint32>(token))
                maps.insert(*mapId);
            else
                LOG_ERROR("scripts.dc", "{}: '{}' is not a map id, ignored.", key, token);
        }

        return maps;
    }

    // "map:creatureEntry" pairs, comma-separated.
    std::unordered_set<uint64> ParseBossList(std::string const& text, char const* key)
    {
        std::unordered_set<uint64> bosses;
        for (std::string_view token : Acore::Tokenize(text, ',', false))
        {
            token = TrimToken(token);
            if (token.empty())
                continue;

            Optional<uint32> mapId;
            Optional<uint32> entry;
            std::size_t const colon = token.find(':');
            if (colon != std::string_view::npos)
            {
                mapId = Acore::StringTo<uint32>(TrimToken(token.substr(0, colon)));
                entry = Acore::StringTo<uint32>(TrimToken(token.substr(colon + 1)));
            }

            if (mapId && entry)
                bosses.insert(DC::DungeonQoL::FinalBossKey(*mapId, *entry));
            else
                LOG_ERROR("scripts.dc", "{}: '{}' is not a map:creature pair, ignored.", key, token);
        }

        return bosses;
    }

    class dc_dungeon_qol_world : public WorldScript
    {
    public:
        dc_dungeon_qol_world() : WorldScript("dc_dungeon_qol_world", { WORLDHOOK_ON_AFTER_CONFIG_LOAD }) { }

        void OnAfterConfigLoad(bool /*reload*/) override
        {
            DC::DungeonQoL::LoadSettings();
        }
    };

    // ------------------------------------------------------------------------------------------------------------
    // The last player keeps the instance. Port of the PlayerScript part of Ascension CoA 87b43e8dc1.
    //
    // Leaving a group inside a dungeon, or the group disbanding there, clears m_InstanceValid
    // (Group::_homebindIfInstance), and Player::UpdateHomebindTime sends the player to the graveyard 60 s later. That
    // is right for someone who stayed behind in a group's instance, wrong for the one player left in a run whose group
    // is gone, who could still loot or finish a quest. Such a player keeps a 5-player dungeon (CoA's conditions: no
    // group, nobody else there but GMs), and only when the core's bind rules would let them in on their own:
    //   - their bind for this map and difficulty is to this very instance, the one
    //     InstanceSaveMgr::PlayerGetDestinationInstanceId would send an ungrouped player to;
    //   - their group disbanded while they were in it. A player who left or was kicked from a group that goes on is
    //     booted as before: that group still enters this instance through its leader's bind, and the core drops the
    //     leaver's temporary bind as they leave (WorldSession::HandleMoveWorldportAck), so staying would hold the
    //     group's own instance against it.
    // Raids keep the stock boot, and so do bots, so an ungrouped bot is never left standing in an instance.
    // ------------------------------------------------------------------------------------------------------------

    // Players whose group disbanded while they were in a 5-player dungeon, with that instance's id. The group hooks
    // write it on whichever thread handles the group change; the player's map thread reads it.
    std::mutex g_disbandedLock;
    std::unordered_map<ObjectGuid, uint32> g_disbandedIn;
    // Lets the frequent hooks (map change, logout) skip the lock while the table is empty.
    std::atomic<bool> g_anyDisbanded{false};

    void ForgetDisband(ObjectGuid guid)
    {
        if (!g_anyDisbanded.load(std::memory_order_acquire))
            return;

        std::lock_guard<std::mutex> guard(g_disbandedLock);
        g_disbandedIn.erase(guid);
        g_anyDisbanded.store(!g_disbandedIn.empty(), std::memory_order_release);
    }

    // Consumes the entry: true when the player's group disbanded in this instance.
    bool TakeDisband(ObjectGuid guid, uint32 instanceId)
    {
        std::lock_guard<std::mutex> guard(g_disbandedLock);
        auto const itr = g_disbandedIn.find(guid);
        if (itr == g_disbandedIn.end())
            return false;

        bool const sameInstance = itr->second == instanceId;
        g_disbandedIn.erase(itr);
        g_anyDisbanded.store(!g_disbandedIn.empty(), std::memory_order_release);
        return sameInstance;
    }

    class dc_dungeon_qol_last_player_group : public GroupScript
    {
    public:
        dc_dungeon_qol_last_player_group() : GroupScript("dc_dungeon_qol_last_player_group",
            { GROUPHOOK_ON_ADD_MEMBER, GROUPHOOK_ON_CREATE, GROUPHOOK_ON_DISBAND }) { }

        // In a new group, whatever the old one left behind no longer applies.
        void OnAddMember(Group* /*group*/, ObjectGuid guid) override
        {
            ForgetDisband(guid);
        }

        void OnCreate(Group* /*group*/, Player* leader) override
        {
            if (leader)
                ForgetDisband(leader->GetGUID());
        }

        // Group::ForcedDisband calls this before it removes anyone, so the members are still listed.
        void OnDisband(Group* group) override
        {
            if (!group || group->isBGGroup() || group->isBFGroup()
                || !DC::DungeonQoL::GetSettings()->lastPlayerKeepsInstance)
                return;

            std::lock_guard<std::mutex> guard(g_disbandedLock);
            for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
            {
                Player* member = itr->GetSource();
                Map* map = member ? member->FindMap() : nullptr;
                if (!map || !map->IsNonRaidDungeon() || member->IsGameMaster() || member->GetSession()->IsBot())
                    continue;

                g_disbandedIn[member->GetGUID()] = map->GetInstanceId();
            }

            g_anyDisbanded.store(!g_disbandedIn.empty(), std::memory_order_release);
        }
    };

    class dc_dungeon_qol_last_player : public PlayerScript
    {
    public:
        dc_dungeon_qol_last_player() : PlayerScript("dc_dungeon_qol_last_player",
            { PLAYERHOOK_ON_UPDATE, PLAYERHOOK_ON_MAP_CHANGED, PLAYERHOOK_ON_LOGOUT }) { }

        // Player::Update runs this before UpdateHomebindTime, so the boot notice is not even shown.
        void OnPlayerUpdate(Player* player, uint32 /*diff*/) override
        {
            // Every player passes here on every update: the common case leaves on the first test.
            if (player->m_InstanceValid || player->GetGroup() || player->IsGameMaster() ||
                player->GetMovementMgr().IsBeingTeleported())
                return;

            if (player->GetSession()->IsBot())
                return;

            Map* map = player->FindMap();
            if (!map || !map->IsNonRaidDungeon() || map->GetPlayersCountExceptGMs() != 1)
                return;

            if (!DC::DungeonQoL::GetSettings()->lastPlayerKeepsInstance)
                return;

            InstancePlayerBind const* bind =
                sInstanceSaveMgr->PlayerGetBoundInstance(player->GetGUID(), map->GetId(), map->GetDifficulty());
            if (!bind || !bind->save || bind->save->GetInstanceId() != map->GetInstanceId())
                return;

            // Last, because it consumes the entry: it is only read once the player is alone.
            if (!TakeDisband(player->GetGUID(), map->GetInstanceId()))
                return;

            player->m_InstanceValid = true;
            LOG_DEBUG("scripts.dc", "Dungeon QoL: {} is the last player in map {} instance {} ({} bind) and keeps it.",
                player->GetName(), map->GetId(), map->GetInstanceId(), bind->perm ? "permanent" : "temporary");
        }

        // Out of the instance, or out of the game: the entry has served its purpose or never will.
        void OnPlayerMapChanged(Player* player) override
        {
            ForgetDisband(player->GetGUID());
        }

        void OnPlayerLogout(Player* player) override
        {
            ForgetDisband(player->GetGUID());
        }
    };
}

namespace DC::DungeonQoL
{
    void LoadSettings()
    {
        auto settings = std::make_shared<Settings>();
        settings->battleResEnable = sConfigMgr->GetOption<bool>("DC.BattleRes.Enable", true);
        settings->battleResRechargeMinutes =
            sConfigMgr->GetOption<uint32>("DC.BattleRes.MythicPlusRechargeMinutes", 10);
        settings->battleResRaidMaps = ParseMapList(
            sConfigMgr->GetOption<std::string>("DC.BattleRes.RaidMaps", DEFAULT_RAID_MAPS), "DC.BattleRes.RaidMaps");
        settings->checkpointMaps = ParseMapList(
            sConfigMgr->GetOption<std::string>("DC.CheckpointRelease.Maps", ""), "DC.CheckpointRelease.Maps");
        settings->checkpointMythicPlus = sConfigMgr->GetOption<bool>("DC.CheckpointRelease.MythicPlus", true);
        settings->finalBossReviveEnable = sConfigMgr->GetOption<bool>("DC.FinalBossRevive.Enable", true);
        uint32 const restorePct =
            std::clamp<uint32>(sConfigMgr->GetOption<uint32>("DC.FinalBossRevive.RestorePct", 100), 1, 100);
        settings->finalBossReviveRestore = restorePct / 100.0f;
        settings->finalBossReviveExtraBosses = ParseBossList(
            sConfigMgr->GetOption<std::string>("DC.FinalBossRevive.ExtraBosses", DEFAULT_FINAL_BOSSES),
            "DC.FinalBossRevive.ExtraBosses");
        settings->completedCombatEnable = sConfigMgr->GetOption<bool>("DC.CompletedDungeonCombat.Enable", true);
        settings->completedCombatQuietMs = std::clamp<uint32>(
            sConfigMgr->GetOption<uint32>("DC.CompletedDungeonCombat.QuietMs", 3000), 1000, 60000);
        settings->lastPlayerKeepsInstance = sConfigMgr->GetOption<bool>("DC.LastPlayerKeepsInstance.Enable", true);

        LOG_INFO("scripts.dc", "Dungeon QoL: battle res {} ({} raid maps, Mythic+ recharge {} min), "
            "checkpoint release on {} listed maps, Mythic+ checkpoints {}, "
            "final boss revive {} ({}%, {} extra bosses), combat end after a cleared dungeon {} ({} ms quiet), "
            "last player keeps the instance {}.",
            settings->battleResEnable ? "on" : "off", settings->battleResRaidMaps.size(),
            settings->battleResRechargeMinutes, settings->checkpointMaps.size(),
            settings->checkpointMythicPlus ? "on" : "off", settings->finalBossReviveEnable ? "on" : "off",
            restorePct, settings->finalBossReviveExtraBosses.size(), settings->completedCombatEnable ? "on" : "off",
            settings->completedCombatQuietMs, settings->lastPlayerKeepsInstance ? "on" : "off");

        std::lock_guard<std::mutex> guard(g_settingsLock);
        g_settings = std::move(settings);
    }

    std::shared_ptr<Settings const> GetSettings()
    {
        {
            std::lock_guard<std::mutex> guard(g_settingsLock);
            if (g_settings)
                return g_settings;
        }

        // Only reached if a hook fires before the first OnAfterConfigLoad.
        LoadSettings();
        std::lock_guard<std::mutex> guard(g_settingsLock);
        return g_settings;
    }

    bool IsEncounterInProgress(Map* map)
    {
        InstanceMap* instanceMap = map ? map->ToInstanceMap() : nullptr;
        InstanceScript* script = instanceMap ? instanceMap->GetInstanceScript() : nullptr;
        return script && script->IsEncounterInProgress();
    }

    bool IsAnyPlayerInCombat(Map* map)
    {
        if (!map)
            return false;

        for (auto const& ref : map->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (player && player->IsAlive() && !player->IsGameMaster() && player->IsInCombat())
                return true;
        }

        return false;
    }

    bool IsInstanceInCombat(Map* map)
    {
        return IsEncounterInProgress(map) || IsAnyPlayerInCombat(map);
    }
}

void AddSC_dc_dungeon_qol()
{
    new dc_dungeon_qol_world();
    new dc_dungeon_qol_last_player_group();
    new dc_dungeon_qol_last_player();
    DC::DungeonQoL::RegisterBattleResurrectionScripts();
    DC::DungeonQoL::RegisterCheckpointReleaseScripts();
    DC::DungeonQoL::RegisterFinalBossReviveScripts();
    DC::DungeonQoL::RegisterVolazjImageScript();
}
