/*
 * DarkChaos-WoW Universal Dungeon Quest Master NPC
 * Copyright (C) 2025-2026 DarkChaos-WoW
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * Universal Quest Master NPC (Entry 700100):
 * - Single NPC that dynamically shows quests based on current dungeon
 * - Thread-safe cached quest mappings for performance
 * - Dynamic DisplayId per dungeon theme (set on spawn, not on proximity)
 * - Handles both quest giving and quest completion
 * - Always includes global Daily/Weekly quests
 * - Does not offer a quest whose own giver is in the same dungeon (it can still be turned in here)
 * - GM command: .reload dc_dungeon_quests
 */

#include "ScriptMgr.h"
#include "Player.h"
#include "Creature.h"
#include "Config.h"
#include "Chat.h"
#include "ObjectMgr.h"
#include "PoolMgr.h"
#include "DatabaseEnv.h"
#include "World.h"
#include "Log.h"
#include "ScriptedGossip.h"
#include "DC/CrossSystem/CrossSystemCommon.h"
#include "ObjectGuid.h"
#include "QuestDef.h"
#include "ChatCommand.h"
#include "DungeonQuestConstants.h"
#include "DungeonQuestHelpers.h"
#include "DC/QOL/dc_questgiver_status_override.h"
#include <mutex>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace DungeonQuest;
using namespace DungeonQuestHelpers;
using namespace Acore::ChatCommands;

// A quest in a quest pool (pool_quest) is only offered while its pool has it active today: PoolMgr moves its
// creature_queststarter rows in and out at the daily reset, and the accept handler refuses a quest the NPC does
// not currently start. This NPC builds its own lists, so it applies the same rule; otherwise it shows "Accept"
// for an inactive quest and the native window closes without a word. Used by the crater dungeon contracts
// (301000-301049, pools 301190-301198).
static bool IsQuestOfferedToday(uint32 questId)
{
    return !sPoolMgr->IsPartOfAPool<Quest>(questId) || sPoolMgr->IsSpawnedObject<Quest>(questId);
}

// =====================================================================
// THREAD-SAFE CACHE SYSTEM FOR QUEST-DUNGEON MAPPINGS
// =====================================================================

class UniversalQuestMasterCache
{
private:
    // Map: dungeon_id (map_id) -> vector of quest_ids for that dungeon
    static std::unordered_map<uint32, std::vector<uint32>> _dungeonQuests;
    // The part of _dungeonQuests this NPC offers: without the quests whose own giver is in that dungeon
    static std::unordered_map<uint32, std::vector<uint32>> _dungeonOffers;
    // Map: dungeon_id (map_id) -> display_id for the NPC
    static std::unordered_map<uint32, uint32> _dungeonDisplayIds;
    // Daily quest IDs (always shown)
    static std::vector<uint32> _dailyQuests;
    // Weekly quest IDs (always shown)
    static std::vector<uint32> _weeklyQuests;
    static bool _cacheLoaded;
    // Thread safety mutex
    static std::mutex _cacheMutex;

public:
    static void LoadCache()
    {
        std::lock_guard<std::mutex> lock(_cacheMutex);

        if (_cacheLoaded)
            return;

        LoadCacheInternal();
    }

    static void ReloadCache()
    {
        std::lock_guard<std::mutex> lock(_cacheMutex);

        // Clear existing data
        _dungeonQuests.clear();
        _dungeonOffers.clear();
        _dungeonDisplayIds.clear();
        _dailyQuests.clear();
        _weeklyQuests.clear();
        _cacheLoaded = false;

        LoadCacheInternal();

        LOG_INFO("scripts.dc", "UniversalQuestMaster: Cache reloaded successfully");
    }

private:
    static void LoadCacheInternal()
    {
        uint32 totalMappings = 0;
        uint32 totalNotOffered = 0;

        // Quests to leave to their own giver: a creature or object spawned in the same dungeon starts them.
        // Givers that only a script brings in have no spawn to find; their rows carry enabled = 0.
        // The difficulty of the spawn is ignored on purpose: a giver of the 10-player raid has 10-player quests.
        // Joins, not EXISTS: with EXISTS the same question takes seconds (gameobject has no index on id).
        std::unordered_map<uint32, std::unordered_set<uint32>> notOffered;
        QueryResult result = WorldDatabase.Query(
            "SELECT dungeon_id, quest_id FROM dc_dungeon_quest_mapping WHERE enabled = 0 "
            "UNION "
            "SELECT m.dungeon_id, m.quest_id FROM dc_dungeon_quest_mapping m "
            "JOIN creature_queststarter s ON s.quest = m.quest_id "
            "JOIN creature c ON c.id = s.id AND c.map = m.dungeon_id "
            "WHERE s.id <> {} AND s.id NOT BETWEEN {} AND {} "
            "UNION "
            "SELECT m.dungeon_id, m.quest_id FROM dc_dungeon_quest_mapping m "
            "JOIN gameobject_queststarter s ON s.quest = m.quest_id "
            "JOIN gameobject g ON g.id = s.id AND g.map = m.dungeon_id",
            NPC_UNIVERSAL_QUEST_MASTER, NPC_QUEST_MASTER_MIN, NPC_QUEST_MASTER_MAX
        );
        if (result)
        {
            do
            {
                Field* fields = result->Fetch();
                notOffered[fields[0].Get<uint32>()].insert(fields[1].Get<uint32>());
            } while (result->NextRow());
        }

        // Load dungeon -> quest mappings from dc_dungeon_quest_mapping
        result = WorldDatabase.Query(
            "SELECT dungeon_id, quest_id FROM dc_dungeon_quest_mapping ORDER BY dungeon_id, quest_id"
        );
        if (result)
        {
            do
            {
                Field* fields = result->Fetch();
                uint32 dungeonId = fields[0].Get<uint32>();
                uint32 questId = fields[1].Get<uint32>();

                _dungeonQuests[dungeonId].push_back(questId);
                ++totalMappings;

                auto skipped = notOffered.find(dungeonId);
                if (skipped != notOffered.end() && skipped->second.contains(questId))
                    ++totalNotOffered;
                else
                    _dungeonOffers[dungeonId].push_back(questId);

            } while (result->NextRow());
        }
        LOG_INFO("scripts.dc", "UniversalQuestMaster: Loaded {} quest mappings for {} dungeons, "
                 "{} of them left to their own giver in the dungeon",
                 totalMappings, _dungeonQuests.size(), totalNotOffered);

        // Load display IDs from dc_dungeon_npc_mapping
        result = WorldDatabase.Query(
            "SELECT map_id, display_id FROM dc_dungeon_npc_mapping WHERE display_id IS NOT NULL AND display_id > 0"
        );
        if (result)
        {
            do
            {
                Field* fields = result->Fetch();
                uint32 mapId = fields[0].Get<uint32>();
                uint32 displayId = fields[1].Get<uint32>();

                _dungeonDisplayIds[mapId] = displayId;

            } while (result->NextRow());
        }
        LOG_INFO("scripts.dc", "UniversalQuestMaster: Loaded {} display ID mappings", _dungeonDisplayIds.size());

        // Load daily quests (prefer reward table, fallback to quest_template range)
        result = WorldDatabase.Query(
            "SELECT quest_id FROM dc_daily_quest_token_rewards"
        );
        if (result)
        {
            do
            {
                _dailyQuests.push_back((*result)[0].Get<uint32>());
            } while (result->NextRow());
        }

        if (_dailyQuests.empty())
        {
            result = WorldDatabase.Query(
                "SELECT ID FROM quest_template WHERE ID BETWEEN {} AND {}",
                QUEST_DAILY_MIN, QUEST_DAILY_MAX
            );
            if (result)
            {
                do
                {
                    _dailyQuests.push_back((*result)[0].Get<uint32>());
                } while (result->NextRow());
            }
            LOG_INFO("scripts.dc", "UniversalQuestMaster: Loaded {} daily quests (fallback to quest_template)", _dailyQuests.size());
        }
        else
        {
            LOG_INFO("scripts.dc", "UniversalQuestMaster: Loaded {} daily quests (from rewards table)", _dailyQuests.size());
        }

        std::sort(_dailyQuests.begin(), _dailyQuests.end());
        _dailyQuests.erase(std::unique(_dailyQuests.begin(), _dailyQuests.end()), _dailyQuests.end());

        // Load weekly quests (prefer reward table, fallback to quest_template range)
        result = WorldDatabase.Query(
            "SELECT quest_id FROM dc_weekly_quest_token_rewards"
        );
        if (result)
        {
            do
            {
                _weeklyQuests.push_back((*result)[0].Get<uint32>());
            } while (result->NextRow());
        }

        if (_weeklyQuests.empty())
        {
            result = WorldDatabase.Query(
                "SELECT ID FROM quest_template WHERE ID BETWEEN {} AND {}",
                QUEST_WEEKLY_MIN, QUEST_WEEKLY_MAX
            );
            if (result)
            {
                do
                {
                    _weeklyQuests.push_back((*result)[0].Get<uint32>());
                } while (result->NextRow());
            }
            LOG_INFO("scripts.dc", "UniversalQuestMaster: Loaded {} weekly quests (fallback to quest_template)", _weeklyQuests.size());
        }
        else
        {
            LOG_INFO("scripts.dc", "UniversalQuestMaster: Loaded {} weekly quests (from rewards table)", _weeklyQuests.size());
        }

        std::sort(_weeklyQuests.begin(), _weeklyQuests.end());
        _weeklyQuests.erase(std::unique(_weeklyQuests.begin(), _weeklyQuests.end()), _weeklyQuests.end());

        // Audit mapping consistency (logs to scripts.dc)
        QuestMappingAuditResult audit = DungeonQuestHelpers::AuditQuestMappings(true);
        if (audit.missingQuestTemplate > 0)
            LOG_ERROR("scripts.dc", "UniversalQuestMaster: {} mapped quest entries are missing in quest_template", audit.missingQuestTemplate);
        if (audit.missingDungeons > 0)
            LOG_WARN("scripts.dc", "UniversalQuestMaster: {} enabled dungeons have no quest mappings", audit.missingDungeons);
        if (audit.duplicateMappings > 0)
            LOG_WARN("scripts.dc", "UniversalQuestMaster: {} duplicate dungeon quest mappings detected", audit.duplicateMappings);

        _cacheLoaded = true;
        LOG_INFO("scripts.dc", "UniversalQuestMaster: Cache loading complete");
    }

public:
    // Readers run on map threads (gossip, AI Reset) while `.reload dc_dungeon_quests` clears the
    // containers, so every read takes the mutex and returns a copy.

    // Every quest of the dungeon: for turning in and for the progress page.
    static std::vector<uint32> GetQuestsForDungeon(uint32 dungeonId)
    {
        std::lock_guard<std::mutex> lock(_cacheMutex);
        auto it = _dungeonQuests.find(dungeonId);
        return (it != _dungeonQuests.end()) ? it->second : std::vector<uint32>();
    }

    // Only the quests to offer: those without a giver of their own in the dungeon.
    static std::vector<uint32> GetOffersForDungeon(uint32 dungeonId)
    {
        std::lock_guard<std::mutex> lock(_cacheMutex);
        auto it = _dungeonOffers.find(dungeonId);
        return (it != _dungeonOffers.end()) ? it->second : std::vector<uint32>();
    }

    static uint32 GetDisplayIdForDungeon(uint32 dungeonId)
    {
        std::lock_guard<std::mutex> lock(_cacheMutex);
        auto it = _dungeonDisplayIds.find(dungeonId);
        // Default display: Human Male Quest Giver (like standard NPCs)
        return (it != _dungeonDisplayIds.end()) ? it->second : 16466;
    }

    static std::vector<uint32> GetDailyQuests()
    {
        std::lock_guard<std::mutex> lock(_cacheMutex);
        return _dailyQuests;
    }

    static std::vector<uint32> GetWeeklyQuests()
    {
        std::lock_guard<std::mutex> lock(_cacheMutex);
        return _weeklyQuests;
    }

    static bool IsCacheLoaded()
    {
        std::lock_guard<std::mutex> lock(_cacheMutex);
        return _cacheLoaded;
    }

    static uint32 GetTotalQuestMappings()
    {
        std::lock_guard<std::mutex> lock(_cacheMutex);
        return static_cast<uint32>(_dungeonQuests.size());
    }

    static uint32 GetTotalDisplayMappings()
    {
        std::lock_guard<std::mutex> lock(_cacheMutex);
        return static_cast<uint32>(_dungeonDisplayIds.size());
    }
};

// Static member definitions
std::unordered_map<uint32, std::vector<uint32>> UniversalQuestMasterCache::_dungeonQuests;
std::unordered_map<uint32, std::vector<uint32>> UniversalQuestMasterCache::_dungeonOffers;
std::unordered_map<uint32, uint32> UniversalQuestMasterCache::_dungeonDisplayIds;
std::vector<uint32> UniversalQuestMasterCache::_dailyQuests;
std::vector<uint32> UniversalQuestMasterCache::_weeklyQuests;
bool UniversalQuestMasterCache::_cacheLoaded = false;
std::mutex UniversalQuestMasterCache::_cacheMutex;

// =====================================================================
// GOSSIP ACTIONS
// =====================================================================

enum UniversalQuestMasterActions
{
    ACTION_SHOW_DUNGEON_QUESTS   = 2000,
    ACTION_SHOW_DAILY_QUESTS     = 2001,
    ACTION_SHOW_WEEKLY_QUESTS    = 2002,
    ACTION_SHOW_COMPLETABLE      = 2003,
    ACTION_SHOW_IN_PROGRESS      = 2004,
    ACTION_SHOW_STATS            = 2005,
    ACTION_BACK_TO_MAIN          = 2006,
    ACTION_LEAVE_ME_ALONE        = 2007,
    ACTION_PAGE_CHANGE           = 2100
};
static const uint32 GOSSIP_SENDER_QUEST_MANUAL = 5000;
static const uint32 GOSSIP_SENDER_QUEST_REWARD = 5005;
static const uint32 ITEMS_PER_PAGE             = 25;

// =====================================================================
// UNIVERSAL QUEST MASTER CREATURE SCRIPT
// =====================================================================

class npc_universal_quest_master : public CreatureScript
{
public:
    npc_universal_quest_master() : CreatureScript("npc_universal_quest_master") { }

    uint32 GetDialogStatus(Player* player, Creature* creature) override
    {
        return DCQuestgiverStatusOverride::GetDialogStatus(player, creature);
    }

    struct npc_universal_quest_masterAI : public ScriptedAI
    {
        npc_universal_quest_masterAI(Creature* creature) : ScriptedAI(creature)
        {
            // Set display immediately on creation
            InitializeDisplay();
        }

        void Reset() override
        {
            // Keep visible to players regardless of active phase bit
            me->SetPhaseMask(PHASE_ALL_VISIBLE, true);

            // Set display on reset as well (handles .npc respawn cases)
            InitializeDisplay();
        }

        void InitializeDisplay()
        {
            if (!UniversalQuestMasterCache::IsCacheLoaded())
                UniversalQuestMasterCache::LoadCache();

            // Use creature's map, not player's - this works immediately on spawn
            uint32 mapId = me->GetMapId();
            uint32 displayId = UniversalQuestMasterCache::GetDisplayIdForDungeon(mapId);

            if (me->GetDisplayId() != displayId)
            {
                me->SetNativeDisplayId(displayId);
                me->SetDisplayId(displayId);
                LOG_DEBUG("scripts.dc", "UniversalQuestMaster: Set DisplayId to {} for map {} on spawn",
                          displayId, mapId);
            }
        }

        void MoveInLineOfSight(Unit* who) override
        {
            if (!who || !who->IsPlayer())
                return;

            // Follow behavior: only follow the last player who interacted
            if (_followTargetGuid && who->GetGUID() == _followTargetGuid && me->IsWithinDistInMap(who, 20.0f))
            {
                // Only follow if we aren't already following something
                if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() != FOLLOW_MOTION_TYPE)
                {
                    me->GetMotionMaster()->MoveFollow(who, 2.0f, me->GetFollowAngle());
                }
            }
            ScriptedAI::MoveInLineOfSight(who);
        }

        void SetFollowTarget(ObjectGuid guid)
        {
            _followTargetGuid = guid;
        }

    private:
        ObjectGuid _followTargetGuid;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_universal_quest_masterAI(creature);
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (!UniversalQuestMasterCache::IsCacheLoaded())
            UniversalQuestMasterCache::LoadCache();

        if (auto* ai = creature->AI())
        {
            if (auto* uqm = dynamic_cast<npc_universal_quest_masterAI*>(ai))
                uqm->SetFollowTarget(player->GetGUID());
        }

        ClearGossipMenuFor(player);

        uint32 currentMapId = player->GetMapId();

        // Count available quests for display
        uint32 dungeonQuestCount = 0;
        uint32 dailyQuestCount = 0;
        uint32 weeklyQuestCount = 0;
        uint32 completableCount = 0;

        // Check dungeon quests to offer
        for (uint32 questId : UniversalQuestMasterCache::GetOffersForDungeon(currentMapId))
        {
            Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
            if (quest && player->GetQuestStatus(questId) == QUEST_STATUS_NONE && IsQuestOfferedToday(questId)
                && player->CanTakeQuest(quest, false))
                ++dungeonQuestCount;
        }

        // Check dungeon quests to turn in, whoever gave them
        auto const& dungeonQuests = UniversalQuestMasterCache::GetQuestsForDungeon(currentMapId);
        for (uint32 questId : dungeonQuests)
        {
            if (sObjectMgr->GetQuestTemplate(questId) && player->GetQuestStatus(questId) == QUEST_STATUS_COMPLETE)
                ++completableCount;
        }

        // Check daily/weekly completable
        for (uint32 questId : UniversalQuestMasterCache::GetDailyQuests())
        {
            QuestStatus status = player->GetQuestStatus(questId);
            if (status == QUEST_STATUS_NONE)
            {
                if (Quest const* quest = sObjectMgr->GetQuestTemplate(questId))
                {
                    if (player->CanTakeQuest(quest, false))
                        ++dailyQuestCount;
                }
            }
            else if (status == QUEST_STATUS_COMPLETE)
                ++completableCount;
        }
        for (uint32 questId : UniversalQuestMasterCache::GetWeeklyQuests())
        {
            QuestStatus status = player->GetQuestStatus(questId);
            if (status == QUEST_STATUS_NONE)
            {
                if (Quest const* quest = sObjectMgr->GetQuestTemplate(questId))
                {
                    if (player->CanTakeQuest(quest, false))
                        ++weeklyQuestCount;
                }
            }
            else if (status == QUEST_STATUS_COMPLETE)
                ++completableCount;
        }

        // Build main menu
        std::ostringstream dungeonOption;
        dungeonOption << "Dungeon Quests (" << dungeonQuestCount << " available)";
        AddGossipItemFor(player, GOSSIP_ICON_BATTLE,
            DCUtils::MakeLargeGossipText("Interface\\Icons\\Achievement_Dungeon_Heroic", dungeonOption.str()),
            GOSSIP_SENDER_MAIN, ACTION_SHOW_DUNGEON_QUESTS);

        if (completableCount > 0)
        {
            std::ostringstream completeOption;
            completeOption << "|cFF00FF00Complete Quests (" << completableCount << " ready)|r";
            AddGossipItemFor(player, GOSSIP_ICON_INTERACT_1,
                DCUtils::MakeLargeGossipText("Interface\\Icons\\Spell_Holy_ChampionsBond", completeOption.str()),
                GOSSIP_SENDER_MAIN, ACTION_SHOW_COMPLETABLE);
        }

        // Count in-progress quests
        uint32 inProgressCount = 0;
        for (uint32 questId : dungeonQuests)
        {
            if (player->GetQuestStatus(questId) == QUEST_STATUS_INCOMPLETE)
                ++inProgressCount;
        }

        if (inProgressCount > 0)
        {
            std::ostringstream inProgressOption;
            inProgressOption << "|cFFFFFF00In-Progress (" << inProgressCount << " active)|r";
            AddGossipItemFor(player, GOSSIP_ICON_INTERACT_2,
                DCUtils::MakeLargeGossipText("Interface\\Icons\\INV_Misc_PocketWatch_01", inProgressOption.str()),
                GOSSIP_SENDER_MAIN, ACTION_SHOW_IN_PROGRESS);
        }

        std::ostringstream dailyOption;
        dailyOption << "Daily Quests (" << dailyQuestCount << " available)";
        AddGossipItemFor(player, GOSSIP_ICON_CHAT,
            DCUtils::MakeLargeGossipText("Interface\\Icons\\INV_Misc_Note_01", dailyOption.str()),
            GOSSIP_SENDER_MAIN, ACTION_SHOW_DAILY_QUESTS);

        std::ostringstream weeklyOption;
        weeklyOption << "Weekly Quests (" << weeklyQuestCount << " available)";
        AddGossipItemFor(player, GOSSIP_ICON_CHAT,
            DCUtils::MakeLargeGossipText("Interface\\Icons\\INV_Misc_Note_01", weeklyOption.str()),
            GOSSIP_SENDER_MAIN, ACTION_SHOW_WEEKLY_QUESTS);
        AddGossipItemFor(player, GOSSIP_ICON_TRAINER,
            DCUtils::MakeLargeGossipText("Interface\\Icons\\INV_Misc_Statue_01", "View My Statistics"),
            GOSSIP_SENDER_MAIN, ACTION_SHOW_STATS);

        // Only the player it follows can send it away. A group shares its leader's follower,
        // and a placed (non-follower) quest master has nobody to leave alone.
        if (IsQuestMasterFollowerOf(player, creature))
        {
            AddGossipItemFor(player, GOSSIP_ICON_CHAT,
                DCUtils::MakeLargeGossipText("Interface\\Icons\\Ability_Vanish", "Leave me alone"),
                GOSSIP_SENDER_MAIN, ACTION_LEAVE_ME_ALONE);
        }

        SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override
    {
        ClearGossipMenuFor(player);

        switch (action)
        {
            case ACTION_SHOW_DUNGEON_QUESTS:
                ShowDungeonQuests(player, creature);
                break;

            case ACTION_SHOW_DAILY_QUESTS:
                ShowDailyQuests(player, creature);
                break;

            case ACTION_SHOW_WEEKLY_QUESTS:
                ShowWeeklyQuests(player, creature);
                break;

            case ACTION_SHOW_COMPLETABLE:
                ShowCompletableQuests(player, creature);
                break;

            case ACTION_SHOW_IN_PROGRESS:
                ShowInProgressQuests(player, creature);
                break;

            case ACTION_SHOW_STATS:
                ShowStatistics(player, creature);
                break;

            case ACTION_BACK_TO_MAIN:
                OnGossipHello(player, creature);
                return true;

            case ACTION_LEAVE_ME_ALONE:
                // Despawns the creature (removed at the end of the map update): nothing may
                // touch it after this call. Refused for anyone but the player it follows.
                CloseGossipMenuFor(player);
                SendQuestMasterAway(player, creature);
                return true;

            case ACTION_PAGE_CHANGE:
            {
                 // Decode Sender: (ListType << 16) | TargetPage
                 uint32 listType = (sender >> 16) & 0xFFFF;
                 uint32 page = sender & 0xFFFF;

                 if (listType == ACTION_SHOW_DUNGEON_QUESTS)
                     ShowDungeonQuests(player, creature, page);
                 else if (listType == ACTION_SHOW_DAILY_QUESTS)
                     ShowDailyQuests(player, creature, page);
                 else if (listType == ACTION_SHOW_WEEKLY_QUESTS)
                     ShowWeeklyQuests(player, creature, page);
                 break;
            }

            default:
                // Handle manual quest selection (sender 5000)
                if (sender == GOSSIP_SENDER_QUEST_MANUAL)
                {
                    uint32 questId = action;
                    Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
                    if (quest)
                    {
                        // Native Window: Now blocked by DB check, BUT we populated DB!
                        player->PlayerTalkClass->SendQuestGiverQuestDetails(quest, creature->GetGUID(), true);
                    }
                }
                else if (sender == GOSSIP_SENDER_QUEST_REWARD)
                {
                    uint32 questId = action;
                    Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
                    if (quest)
                    {
                         if (player->GetQuestStatus(questId) == QUEST_STATUS_COMPLETE)
                         {
                             // Native Window for Reward
                             // Handles choices automatically
                             player->PlayerTalkClass->SendQuestGiverOfferReward(quest, creature->GetGUID(), true);
                         }
                    }
                }
                else
                {
                    CloseGossipMenuFor(player);
                }
                break;
        }

        return true;
    }

    bool OnQuestAccept(Player* player, Creature* /*creature*/, Quest const* quest) override
    {
        if (!CanAcceptDifficultyQuest(player, quest->GetQuestId()))
        {
            QuestDifficulty difficulty = GetQuestDifficulty(quest->GetQuestId());
            std::string reason;
            switch (difficulty)
            {
                case DIFFICULTY_HEROIC:
                    reason = "You must complete this dungeon on Normal difficulty 5 times before accepting this Heroic quest.";
                    break;
                case DIFFICULTY_MYTHIC:
                    reason = "You must complete this dungeon on Heroic difficulty 10 times before accepting this Mythic quest.";
                    break;
                case DIFFICULTY_MYTHIC_PLUS:
                    reason = "You must complete this dungeon on Mythic difficulty 20 times before accepting this Mythic+ quest.";
                    break;
                default:
                    reason = "You have not met the requirements to accept this quest.";
                    break;
            }
            SendDifficultyMessage(player, difficulty, reason);
            return false;
        }

        if (quest->GetQuestId() >= QUEST_DAILY_MIN && quest->GetQuestId() <= QUEST_DUNGEON_MAX)
        {
            ChatHandler(player->GetSession()).SendNotification(
                "Quest accepted! Complete all objectives to receive rewards."
            );
        }
        return true;
    }

    bool OnQuestReward(Player* /*player*/, Creature* /*creature*/, Quest const* /*quest*/, uint32 /*opt*/) override
    {
        // Rewards handled by DungeonQuestPlayerScript in DungeonQuestSystem.cpp
        return false;
    }

private:
    void ShowDungeonQuests(Player* player, Creature* creature, uint32 page = 0)
    {
        uint32 currentMapId = player->GetMapId();
        auto const& quests = UniversalQuestMasterCache::GetOffersForDungeon(currentMapId);
        ShowQuestPage(player, creature, quests, page, ACTION_SHOW_DUNGEON_QUESTS, "dungeon quests");
    }

    void ShowDailyQuests(Player* player, Creature* creature, uint32 page = 0)
    {
        ShowQuestPage(player, creature, UniversalQuestMasterCache::GetDailyQuests(), page, ACTION_SHOW_DAILY_QUESTS, "daily quests");
    }

    void ShowWeeklyQuests(Player* player, Creature* creature, uint32 page = 0)
    {
        ShowQuestPage(player, creature, UniversalQuestMasterCache::GetWeeklyQuests(), page, ACTION_SHOW_WEEKLY_QUESTS, "weekly quests");
    }

    void ShowQuestPage(Player* player, Creature* creature, std::vector<uint32> const& quests, uint32 page, uint32 actionType, std::string const& typeName)
    {
        uint32 start = page * ITEMS_PER_PAGE;
        uint32 end = start + ITEMS_PER_PAGE;

        // Count TOTAL available first to decide if pagination needed
        std::vector<uint32> availableQuests;
        for (uint32 questId : quests)
        {
             Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
             if (!quest) continue;
             if (player->GetQuestStatus(questId) == QUEST_STATUS_NONE && IsQuestOfferedToday(questId)
                 && player->CanTakeQuest(quest, false))
             {
                 availableQuests.push_back(questId);
             }
        }

        if (availableQuests.empty())
        {
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, fmt::format("No {} available.", typeName), GOSSIP_SENDER_MAIN, ACTION_BACK_TO_MAIN);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "<< Back to Main Menu", GOSSIP_SENDER_MAIN, ACTION_BACK_TO_MAIN);
            player->SendPreparedGossip(creature);
            return;
        }

        // Add items for current page
        for (uint32 i = start; i < end && i < availableQuests.size(); ++i)
        {
            uint32 questId = availableQuests[i];
            Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
            std::string title = fmt::format("Accept: {}", quest->GetTitle());
            AddGossipItemFor(player, GOSSIP_ICON_INTERACT_1, title, GOSSIP_SENDER_QUEST_MANUAL, questId);
        }

        // Pagination Controls
        // Sender format: (ListType << 16) | TargetPage
        if (page > 0)
        {
            uint32 senderVal = (actionType << 16) | (page - 1);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Previous Page", senderVal, ACTION_PAGE_CHANGE);
        }
        if (end < availableQuests.size())
        {
            uint32 senderVal = (actionType << 16) | (page + 1);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Next Page", senderVal, ACTION_PAGE_CHANGE);
        }

        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "<< Back to Main Menu", GOSSIP_SENDER_MAIN, ACTION_BACK_TO_MAIN);
        player->SendPreparedGossip(creature);
    }

    void ShowCompletableQuests(Player* player, Creature* creature)
    {
        uint32 currentMapId = player->GetMapId();
        bool hasQuests = false;

        // Check dungeon quests
        auto const& dungeonQuests = UniversalQuestMasterCache::GetQuestsForDungeon(currentMapId);
        for (uint32 questId : dungeonQuests)
        {
            if (player->GetQuestStatus(questId) == QUEST_STATUS_COMPLETE)
            {
                Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
                if (quest)
                {
                    std::string title = fmt::format("Turn In: {}", quest->GetTitle());
                    AddGossipItemFor(player, GOSSIP_ICON_INTERACT_1, title, GOSSIP_SENDER_QUEST_REWARD, questId);
                    hasQuests = true;
                }
            }
        }

        // Check daily quests
        // Check daily quests
        for (uint32 questId : UniversalQuestMasterCache::GetDailyQuests())
        {
            if (player->GetQuestStatus(questId) == QUEST_STATUS_COMPLETE)
            {
                Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
                if (quest)
                {
                    std::string title = fmt::format("Turn In: {}", quest->GetTitle());
                    AddGossipItemFor(player, GOSSIP_ICON_INTERACT_1, title, GOSSIP_SENDER_QUEST_REWARD, questId);
                    hasQuests = true;
                }
            }
        }

        // Check weekly quests
        // Check weekly quests
        for (uint32 questId : UniversalQuestMasterCache::GetWeeklyQuests())
        {
            if (player->GetQuestStatus(questId) == QUEST_STATUS_COMPLETE)
            {
                Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
                if (quest)
                {
                    std::string title = fmt::format("Turn In: {}", quest->GetTitle());
                    AddGossipItemFor(player, GOSSIP_ICON_INTERACT_1, title, GOSSIP_SENDER_QUEST_REWARD, questId);
                    hasQuests = true;
                }
            }
        }

        if (!hasQuests)
        {
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "No quests ready to complete.", GOSSIP_SENDER_MAIN, ACTION_BACK_TO_MAIN);
        }

        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "<< Back to Main Menu", GOSSIP_SENDER_MAIN, ACTION_BACK_TO_MAIN);
        player->SendPreparedGossip(creature);
    }

    void ShowInProgressQuests(Player* player, Creature* creature)
    {
        uint32 currentMapId = player->GetMapId();
        auto const& dungeonQuests = UniversalQuestMasterCache::GetQuestsForDungeon(currentMapId);

        bool hasQuests = false;
        for (uint32 questId : dungeonQuests)
        {
            if (player->GetQuestStatus(questId) == QUEST_STATUS_INCOMPLETE)
            {
                Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
                if (!quest)
                    continue;

                uint16 slot = player->FindQuestSlot(questId);
                if (slot >= MAX_QUEST_LOG_SIZE)
                    continue;

                // Calculate progress percentage
                uint32 totalObjectives = 0;
                uint32 completedObjectives = 0;

                for (uint8 i = 0; i < QUEST_OBJECTIVES_COUNT; ++i)
                {
                    if (quest->RequiredNpcOrGo[i] != 0 || quest->RequiredItemCount[i] != 0)
                    {
                        totalObjectives++;
                        uint32 required = quest->RequiredNpcOrGoCount[i] > 0 ?
                                         quest->RequiredNpcOrGoCount[i] : quest->RequiredItemCount[i];
                        uint32 current = player->GetQuestSlotCounter(slot, i);
                        if (current >= required)
                            completedObjectives++;
                    }
                }

                uint32 progressPercent = totalObjectives > 0 ?
                                        (completedObjectives * 100 / totalObjectives) : 0;

                // Format quest with progress
                std::ostringstream oss;
                oss << "|cFFFFFF00" << quest->GetTitle() << "|r [" << progressPercent << "%]";
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, oss.str(), GOSSIP_SENDER_MAIN, ACTION_BACK_TO_MAIN);
                hasQuests = true;
            }
        }

        if (!hasQuests)
        {
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "No quests in progress.", GOSSIP_SENDER_MAIN, ACTION_BACK_TO_MAIN);
        }

        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "<< Back to Main Menu", GOSSIP_SENDER_MAIN, ACTION_BACK_TO_MAIN);
        SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
    }

    void ShowStatistics(Player* player, Creature* creature)
    {
        std::string stats = FormatQuestStatistics(player);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, stats, GOSSIP_SENDER_MAIN, ACTION_BACK_TO_MAIN);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "<< Back to Main Menu", GOSSIP_SENDER_MAIN, ACTION_BACK_TO_MAIN);
        SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
    }
};

// =====================================================================
// WORLD SCRIPT FOR CACHE INITIALIZATION
// =====================================================================

class UniversalQuestMasterWorldScript : public WorldScript
{
public:
    UniversalQuestMasterWorldScript()
        : WorldScript("UniversalQuestMasterWorldScript", { WORLDHOOK_ON_STARTUP }) { }

    void OnStartup() override
    {
        LOG_INFO("server.loading", ">> Loading Universal Quest Master Cache...");
        UniversalQuestMasterCache::LoadCache();
    }
};

// =====================================================================
// GM COMMAND SCRIPT FOR CACHE RELOAD
// =====================================================================

class UniversalQuestMasterCommandScript : public CommandScript
{
public:
    UniversalQuestMasterCommandScript() : CommandScript("UniversalQuestMasterCommandScript") { }

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable reloadSubCommands =
        {
            { "dc_dungeon_quests", HandleReloadDungeonQuestsCommand, SEC_GAMEMASTER, Console::Yes }
        };

        static ChatCommandTable reloadCommands =
        {
            { "reload", reloadSubCommands }
        };

        return reloadCommands;
    }

    static bool HandleReloadDungeonQuestsCommand(ChatHandler* handler, Optional<PlayerIdentifier> /*target*/)
    {
        handler->PSendSysMessage("Reloading Universal Quest Master cache...");

        UniversalQuestMasterCache::ReloadCache();
        // The gossip cache above only drives the menu. The model a player sees is the
        // follower's, cached separately -- drop that too or display_id edits stay invisible.
        DungeonQuestHelpers::ClearQuestMasterDisplayIdCache();

        handler->PSendSysMessage("Done! Loaded {} dungeons, {} display IDs.",
                                UniversalQuestMasterCache::GetTotalQuestMappings(),
                                UniversalQuestMasterCache::GetTotalDisplayMappings());

        LOG_INFO("scripts.dc", "GM {} reloaded Universal Quest Master cache",
                 handler->GetSession() ? handler->GetSession()->GetPlayer()->GetName() : "Console");

        return true;
    }
};

// =====================================================================
// SCRIPT REGISTRATION
// =====================================================================

void AddSC_npc_universal_quest_master()
{
    new npc_universal_quest_master();
    new UniversalQuestMasterWorldScript();
    new UniversalQuestMasterCommandScript();

    LOG_INFO("server.loading", ">> Loaded Universal Quest Master NPC (Entry {})", NPC_UNIVERSAL_QUEST_MASTER);
}
