/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for
 * more details.
 *
 * You should have received a copy of the GNU Affero General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * World quests of the Broken Isles (map 1220, level 255) and of Pandaria (map 870, level 230). The rotation itself is
 * data: fifteen game events, one per day of the round, each two days long. A quest is offered on the first day of its
 * event, and its enemies stay for both, so whoever takes it in the evening can still finish it.
 *
 * What data cannot do is here:
 *   - when an event ends, its unfinished quests leave the quest logs, because their enemies are gone. A finished one
 *     stays and can still be handed in. Players who were away are checked at their login.
 *   - every world quest of the Broken Isles that is handed in counts for the weekly quest "The World Awaits".
 *
 * The quests of a Legion Assault are known here too: the condition that offers them names one of the events 247-250.
 * They are ordinary quests, not dailies; their own scripts open them again for the next assault.
 *
 * Which quest belongs to which event is read from the conditions that offer it, so there is no second list of that. The
 * table dc_world_quest only adds where the quest is: its field. What a player with the world quest window gets on top
 * is in dc_addon_world_quests.cpp.
 */

#include "Chat.h"
#include "ConditionMgr.h"
#include "DatabaseEnv.h"
#include "GameEventMgr.h"
#include "GameEventScript.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PlayerScript.h"
#include "ScriptMgr.h"
#include "WorldQuests.h"
#include "WorldScript.h"
#include <algorithm>
#include <shared_mutex>
#include <tuple>
#include <unordered_map>
#include <vector>

namespace DarkChaos::WorldQuests
{
namespace
{
std::vector<WorldQuest> Quests;
std::unordered_map<uint32, std::size_t> QuestIndex;         // quest -> its place in Quests
std::vector<uint32> WeeklyQuests;

bool IsRoundEvent(uint32 eventId)
{
    return eventId >= FIRST_EVENT && eventId <= LAST_EVENT;
}

bool IsAssaultEvent(uint32 eventId)
{
    return eventId >= FIRST_ASSAULT_EVENT && eventId <= LAST_ASSAULT_EVENT;
}

bool CountsWorldQuests(Quest const* quest)
{
    return std::ranges::any_of(quest->RequiredNpcOrGo, [](int32 goal)
    {
        return goal == int32(NPC_WORLD_QUEST_FINISHED);
    });
}

void LoadWorldQuests()
{
    Quests.clear();
    QuestIndex.clear();
    WeeklyQuests.clear();

    for (auto const& [questId, quest] : sObjectMgr->GetQuestTemplates())
    {
        if (quest->IsWeekly() && CountsWorldQuests(quest))
            WeeklyQuests.push_back(questId);

        WorldQuest worldQuest;
        worldQuest.questId = questId;
        for (Condition const* condition :
            sConditionMgr->GetConditionsForNotGroupedEntry(CONDITION_SOURCE_TYPE_QUEST_AVAILABLE, questId))
            if (condition->ConditionType == CONDITION_ACTIVE_EVENT && (IsAssaultEvent(condition->ConditionValue1) ||
                (IsRoundEvent(condition->ConditionValue1) && quest->IsDaily())))
                (condition->NegativeCondition ? worldQuest.nextEventId : worldQuest.eventId) =
                    uint16(condition->ConditionValue1);

        if (worldQuest.eventId)
            Quests.push_back(worldQuest);
    }

    std::ranges::sort(WeeklyQuests);
    std::ranges::sort(Quests, [](WorldQuest const& left, WorldQuest const& right)
    {
        return std::tie(left.eventId, left.questId) < std::tie(right.eventId, right.questId);
    });

    for (std::size_t i = 0; i < Quests.size(); ++i)
        QuestIndex[Quests[i].questId] = i;
}

void LoadFields()
{
    if (Quests.empty())
        return;

    if (QueryResult result = WorldDatabase.Query(
        "SELECT quest, kind, map, x, y, z, radius, players FROM dc_world_quest"))
    {
        do
        {
            Field* fields = result->Fetch();
            uint32 const questId = fields[0].Get<uint32>();
            auto const itr = QuestIndex.find(questId);
            if (itr == QuestIndex.end())
            {
                LOG_ERROR("sql.sql", "Table `dc_world_quest` has quest {}, which no game event of the world quests "
                    "offers, skipped.", questId);
                continue;
            }

            WorldQuest& worldQuest = Quests[itr->second];
            worldQuest.kind = fields[1].Get<uint8>();
            worldQuest.mapId = fields[2].Get<uint16>();
            worldQuest.x = fields[3].Get<float>();
            worldQuest.y = fields[4].Get<float>();
            worldQuest.z = fields[5].Get<float>();
            worldQuest.radius = fields[6].Get<float>();
            worldQuest.players = fields[7].Get<uint8>();
        } while (result->NextRow());
    }

    for (WorldQuest const& worldQuest : Quests)
        if (worldQuest.radius <= 0.0f && worldQuest.kind != KIND_ASSAULT)
            LOG_ERROR("sql.sql", "World quest {} has no field in table `dc_world_quest`: only the scouts give it.",
                worldQuest.questId);
}

// Unfinished world quests whose event is over. `endedEvent`: the one that ends right now, 0 at a login.
void RemoveEndedWorldQuests(Player* player, uint16 endedEvent)
{
    for (uint8 slot = 0; slot < MAX_QUEST_LOG_SIZE; ++slot)
    {
        uint32 const questId = player->GetQuestSlotQuestId(slot);
        WorldQuest const* worldQuest = Find(questId);
        if (!worldQuest)
            continue;

        bool const ended = endedEvent ? worldQuest->eventId == endedEvent :
            !sGameEventMgr->IsActiveEvent(worldQuest->eventId);
        if (!ended || player->GetQuestStatus(questId) == QUEST_STATUS_COMPLETE)
            continue;

        TakeQuestAway(player, questId);

        Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
        if (TellOver(player, questId) || !quest)
            continue;

        if (IsAssault(*worldQuest))
            ChatHandler(player->GetSession()).PSendSysMessage("The Legion Assault is over, and with it the quest "
                "\"{}\".", quest->GetTitle());
        else
            ChatHandler(player->GetSession()).PSendSysMessage("The world quest \"{}\" is over. "
                "The scouts have new ones.", quest->GetTitle());
    }
}

// Collected first: taking a quest away runs hooks that look players up themselves.
std::vector<Player*> PlayersInWorld()
{
    std::vector<Player*> players;
    std::shared_lock<std::shared_mutex> lock(*HashMapHolder<Player>::GetLock());
    for (auto const& [guid, player] : ObjectAccessor::GetPlayers())
        if (player && player->IsInWorld())
            players.push_back(player);

    return players;
}

class world_quests_broken_isles_world : public WorldScript
{
public:
    world_quests_broken_isles_world() : WorldScript("world_quests_broken_isles_world", { WORLDHOOK_ON_STARTUP }) { }

    void OnStartup() override
    {
        LoadWorldQuests();
        LoadFields();
        LOG_INFO("server.loading", ">> Loaded {} world quests", Quests.size());
    }
};

class world_quests_broken_isles_event : public GameEventScript
{
public:
    world_quests_broken_isles_event() : GameEventScript("world_quests_broken_isles_event",
        { GAMEEVENTHOOK_ON_START, GAMEEVENTHOOK_ON_STOP }) { }

    void OnStart(uint16 eventId) override
    {
        if (IsRoundEvent(eventId) || IsAssaultEvent(eventId))
            TellRoundChanged();
    }

    void OnStop(uint16 eventId) override
    {
        if (!IsRoundEvent(eventId) && !IsAssaultEvent(eventId))
            return;

        for (Player* player : PlayersInWorld())
            RemoveEndedWorldQuests(player, eventId);

        ForgetEnded(eventId);
        TellRoundChanged();
    }
};

class world_quests_broken_isles_player : public PlayerScript
{
public:
    world_quests_broken_isles_player() : PlayerScript("world_quests_broken_isles_player",
        { PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_PLAYER_COMPLETE_QUEST }) { }

    void OnPlayerLogin(Player* player) override
    {
        RemoveEndedWorldQuests(player, 0);
    }

    // Called when the reward is given, not when the last goal is met.
    void OnPlayerCompleteQuest(Player* player, Quest const* quest) override
    {
        WorldQuest const* worldQuest = Find(quest->GetQuestId());
        if (worldQuest && CountsForWeekly(*worldQuest))
            player->KilledMonsterCredit(NPC_WORLD_QUEST_FINISHED);
    }
};
}

std::vector<WorldQuest> const& All()
{
    return Quests;
}

WorldQuest const* Find(uint32 questId)
{
    auto const itr = questId ? QuestIndex.find(questId) : QuestIndex.end();
    return itr != QuestIndex.end() ? &Quests[itr->second] : nullptr;
}

std::vector<uint32> const& Weekly()
{
    return WeeklyQuests;
}

bool IsWeekly(uint32 questId)
{
    return std::ranges::find(WeeklyQuests, questId) != WeeklyQuests.end();
}

bool IsAssault(WorldQuest const& worldQuest)
{
    return IsAssaultEvent(worldQuest.eventId);
}

bool CountsForWeekly(WorldQuest const& worldQuest)
{
    return worldQuest.kind != KIND_ASSAULT && worldQuest.mapId != MAP_PANDARIA;
}

bool IsInLog(Player const* player, uint32 questId)
{
    return player->FindQuestSlot(questId) < MAX_QUEST_LOG_SIZE;
}

bool IsOffered(Player* player, uint32 questId)
{
    return sConditionMgr->IsObjectMeetToConditions(player,
        sConditionMgr->GetConditionsForNotGroupedEntry(CONDITION_SOURCE_TYPE_QUEST_AVAILABLE, questId));
}

void TakeQuestAway(Player* player, uint32 questId)
{
    uint16 const slot = player->FindQuestSlot(questId);
    if (slot >= MAX_QUEST_LOG_SIZE)
        return;

    player->TakeQuestSourceItem(questId, false);
    player->AbandonQuest(questId);
    player->RemoveActiveQuest(questId);
    player->SetQuestSlot(slot, 0);
    sScriptMgr->OnPlayerQuestAbandon(player, questId);
}
}

void AddSC_world_quests_broken_isles_dc()
{
    new DarkChaos::WorldQuests::world_quests_broken_isles_world();
    new DarkChaos::WorldQuests::world_quests_broken_isles_event();
    new DarkChaos::WorldQuests::world_quests_broken_isles_player();
}
