/*
 * Dark Chaos - World quest window (module WQST)
 * =============================================
 *
 * Gives a player whose client has the addon DC-WorldQuests retail's way of doing world quests:
 *
 *   - the list of the day for the map, in pages;
 *   - the quest by walking into its field, without a giver, and its removal when the player leaves again without
 *     having done anything;
 *   - the reward on the spot, or a window when there are items to choose from;
 *   - "The World Awaits" (weekly) with the first world quest of the week on the Broken Isles;
 *   - a Legion Assault while one runs: its quests in the list; its progress and the next one in the block `as`.
 *
 * Only players whose client asked for the list count. Bots never do, and neither does a client without the addon: both
 * take the quests from the scouts and hand them in as before (dc_addon_questflow.cpp has the popup for that).
 *
 * The list has the quests of every continent, the addon picks those of the shown map. Each quest has its own level: the
 * list names it in `lv` as long as the player is below it, and `lvl` is there when the player is below all of them.
 *
 * A quest with a required skill (quest_template_addon) belongs to a profession: the list names the skill in `sk`, and
 * only who has it gets the quest, by condition 7 of the quest.
 *
 * Threads: sessions are made and dropped on the world thread (addon messages, OnUpdate, logout), never while maps are
 * updated. Map threads only ask HasWindow() and note a quest that was given up, each for its own player.
 *
 * Which quests there are: BrokenIsles/WorldQuests/world_quests_broken_isles_dc.cpp. The table dc_world_quest has the
 * fields.
 */

#include "../BrokenIsles/WorldQuests/WorldQuests.h"
#include "Chat.h"
#include "Config.h"
#include "GameEventMgr.h"
#include "GameTime.h"
#include "Log.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ReputationMgr.h"
#include "ScriptMgr.h"
#include "StringFormat.h"
#include "World.h"
#include "WorldConfig.h"
#include "dc_addon_namespace.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace DarkChaos::WorldQuests
{
namespace
{
using DCAddon::JsonMessage;
using DCAddon::JsonValue;
using DCAddon::ParsedMessage;
namespace Opcode = DCAddon::Opcode::WorldQuests;

constexpr float FIELD_HEIGHT = 80.0f;               // yards above or below the middle that still count as inside
constexpr float LEFT_FACTOR = 1.3f;                 // farther than radius * 1.3 + 40 yards: left
constexpr float LEFT_MARGIN = 40.0f;
constexpr Seconds LEFT_TIME = 60s;
constexpr Seconds POPUP_WAIT = 10s;                 // after a login: does this client ask for the list?
constexpr Seconds CHANGED_WAIT = 5s;                // the daily and weekly resets come at the same hour
constexpr Seconds REFUSED_WAIT = 60s;
constexpr uint32 UPDATE_INTERVAL = 1000;
constexpr std::size_t PAGE_BYTES = DCAddon::MAX_SERVER_MSG_SIZE - 160;   // 160: the list's own fields and the header

enum QuestState : uint32
{
    STATE_OPEN     = 0,
    STATE_IN_LOG   = 1,
    STATE_FINISHED = 2,     // waits for the choice
    STATE_DONE     = 3
};

struct Session
{
    bool asked = false;                             // the client has the window
    std::unordered_map<uint32, Seconds> taken;      // given by their field and still untouched: since when the player
                                                    // is away, 0 inside. Outlives a logout.
    std::unordered_set<uint32> declined;            // given up by hand: not again before the player left the field
    std::unordered_set<uint32> toldFull;            // the log had no room, said once per visit
    std::unordered_set<uint32> toldChoice;          // the client has the choice of these
    std::unordered_map<uint32, Seconds> refused;    // the core did not let it be handed in: try again then
};

bool Enabled = false;
bool AutoTake = false;
std::unordered_map<ObjectGuid, Session> Sessions;
std::unordered_map<ObjectGuid, Seconds> HeldPopups; // when to give up waiting for the window
Seconds ChangedAt = 0s;
uint32 UpdateTimer = 0;

Session* AskedSession(ObjectGuid guid)
{
    auto const itr = Sessions.find(guid);
    return itr != Sessions.end() && itr->second.asked ? &itr->second : nullptr;
}

void LoadSettings()
{
    Enabled = sConfigMgr->GetOption<bool>("DC.WorldQuests.Enable", true);
    AutoTake = Enabled && sConfigMgr->GetOption<bool>("DC.WorldQuests.AutoTake", true);
    DCAddon::MessageRouter::Instance().SetModuleEnabled(DCAddon::Module::WORLD_QUESTS, Enabled);
    if (!Enabled)
    {
        Sessions.clear();
        HeldPopups.clear();
    }
}

// ---- time ----------------------------------------------------------------------------------------------------------

GameEventData const* FindEvent(uint16 eventId)
{
    auto const& events = sGameEventMgr->GetEventMap();
    return eventId && eventId < events.size() && events[eventId].isValid() && events[eventId].Occurence ?
        &events[eventId] : nullptr;
}

uint32 SecondsUntilEnd(uint16 eventId)
{
    return FindEvent(eventId) && sGameEventMgr->CheckOneGameEvent(eventId) ? sGameEventMgr->NextCheck(eventId) : 0;
}

uint32 SecondsUntilStart(uint16 eventId)
{
    return FindEvent(eventId) && !sGameEventMgr->CheckOneGameEvent(eventId) ? sGameEventMgr->NextCheck(eventId) : 0;
}

// An open quest: until it can no longer be taken. One in the log: until its enemies go.
uint32 SecondsLeft(WorldQuest const& worldQuest, QuestState state)
{
    bool const inLog = state == STATE_IN_LOG || state == STATE_FINISHED;
    return inLog || !worldQuest.nextEventId ? SecondsUntilEnd(worldQuest.eventId) :
        SecondsUntilStart(worldQuest.nextEventId);
}

uint32 SecondsUntilNextRound()
{
    uint32 next = 0;
    for (uint16 eventId = FIRST_EVENT; eventId <= LAST_EVENT; ++eventId)
        if (uint32 const seconds = SecondsUntilStart(eventId); seconds && (!next || seconds < next))
            next = seconds;

    return next;
}

// ---- what a quest looks like in a message --------------------------------------------------------------------------

JsonValue Pair(double first, double second)
{
    JsonValue pair;
    pair.SetArray(2);
    pair.Push(JsonValue(first));
    pair.Push(JsonValue(second));
    return pair;
}

JsonValue EmptyList()
{
    JsonValue list;
    list.SetArray();
    return list;
}

JsonValue ChoiceItems(Quest const* quest)
{
    JsonValue items = EmptyList();
    for (uint32 i = 0; i < quest->GetRewChoiceItemsCount(); ++i)
        items.Push(Pair(quest->RewardChoiceItemId[i], quest->RewardChoiceItemCount[i]));

    return items;
}

JsonValue CertainItems(Quest const* quest)
{
    JsonValue items = EmptyList();
    for (uint8 i = 0; i < QUEST_REWARDS_COUNT; ++i)
        if (quest->RewardItemId[i])
            items.Push(Pair(quest->RewardItemId[i], quest->RewardItemIdCount[i]));

    return items;
}

// The sums of Player::RewardReputation and Player::RewardQuest, asked before the quest is handed in.
JsonValue ExpectedReputation(Player* player, Quest const* quest)
{
    JsonValue reputation = EmptyList();
    for (uint8 i = 0; i < QUEST_REPUTATIONS_COUNT; ++i)
    {
        uint32 const faction = quest->RewardFactionId[i];
        if (!faction)
            continue;

        float value = quest->RewardFactionValueIdOverride[i] / 100.0f;
        int32 const field = quest->RewardFactionValueId[i];
        if (!quest->RewardFactionValueIdOverride[i])
            if (QuestFactionRewEntry const* entry = sQuestFactionRewardStore.LookupEntry(field < 0 ? 2 : 1))
                value = float(entry->QuestRewFactionValue[std::abs(field)]);

        value = player->CalculateReputationGain(quest->IsDaily() ? REPUTATION_SOURCE_DAILY_QUEST :
            REPUTATION_SOURCE_QUEST, player->GetQuestLevel(quest), value, int32(faction));
        if (int32 const amount = int32(value))
            reputation.Push(Pair(faction, amount));
    }

    return reputation;
}

int32 ExpectedMoney(Player* player, Quest const* quest)
{
    int32 money = quest->GetRewOrReqMoney(player->GetLevel());
    if (player->GetLevel() >= sWorld->getIntConfig(CONFIG_MAX_PLAYER_LEVEL))
        money += int32(quest->GetRewMoneyMaxLevel());

    return money;
}

std::string GoalLine(Quest const* quest, uint8 goal)
{
    if (!quest->ObjectiveText[goal].empty())
        return quest->ObjectiveText[goal];

    int32 const target = quest->RequiredNpcOrGo[goal];
    if (target > 0)
        if (CreatureTemplate const* creature = sObjectMgr->GetCreatureTemplate(uint32(target)))
            return Acore::StringFormat("{} slain", creature->Name);

    if (target < 0)
        if (GameObjectTemplate const* object = sObjectMgr->GetGameObjectTemplate(uint32(-target)))
            return object->name;

    return quest->GetTitle();
}

std::string ItemGoalLine(Quest const* quest, uint8 goal)
{
    ItemTemplate const* item = sObjectMgr->GetItemTemplate(quest->RequiredItemId[goal]);
    return item ? item->Name1 : quest->GetTitle();
}

// The world quests of the round are dailies on the list without a limit (SpecialFlags 8), which IsDailyQuestDone() does
// not know. Those of an assault are ordinary quests.
bool IsDone(Player* player, uint32 questId)
{
    Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
    if (!quest)
        return false;

    if (quest->IsDFQuest())
        return !player->SatisfyQuestDay(quest, false);

    return quest->IsDaily() ? player->IsDailyQuestDone(questId) : player->IsQuestRewarded(questId);
}

QuestState GetState(Player* player, uint32 questId)
{
    if (IsInLog(player, questId))
        return player->GetQuestStatus(questId) == QUEST_STATUS_COMPLETE ? STATE_FINISHED : STATE_IN_LOG;

    return IsDone(player, questId) ? STATE_DONE : STATE_OPEN;
}

bool IsTooLow(Player const* player, Quest const* quest)
{
    return player->GetLevel() < quest->GetMinLevel();
}

JsonValue DescribeQuest(Player* player, WorldQuest const& worldQuest, Quest const* quest, QuestState state)
{
    JsonValue goals = EmptyList();
    JsonValue counts = EmptyList();
    for (uint8 i = 0; i < QUEST_OBJECTIVES_COUNT; ++i)
    {
        if (!quest->RequiredNpcOrGo[i])
            continue;

        goals.Push(JsonValue(GoalLine(quest, i)));
        counts.Push(JsonValue(quest->RequiredNpcOrGoCount[i]));
    }

    for (uint8 i = 0; i < QUEST_ITEM_OBJECTIVES_COUNT; ++i)
    {
        if (!quest->RequiredItemId[i])
            continue;

        goals.Push(JsonValue(ItemGoalLine(quest, i)));
        counts.Push(JsonValue(quest->RequiredItemCount[i]));
    }

    JsonValue result;
    result.SetObject();
    result.Set("q", JsonValue(worldQuest.questId));
    result.Set("t", JsonValue(quest->GetTitle()));
    result.Set("k", JsonValue(uint32(worldQuest.kind)));
    result.Set("m", JsonValue(uint32(worldQuest.mapId)));
    result.Set("a", JsonValue(std::max<int32>(quest->GetZoneOrSort(), 0)));
    result.Set("x", JsonValue(std::round(double(worldQuest.x))));
    result.Set("y", JsonValue(std::round(double(worldQuest.y))));
    result.Set("z", JsonValue(std::round(double(worldQuest.z))));
    result.Set("r", JsonValue(std::round(double(worldQuest.radius))));
    result.Set("s", JsonValue(SecondsLeft(worldQuest, state)));
    result.Set("p", JsonValue(uint32(worldQuest.players)));
    result.Set("o", std::move(goals));
    result.Set("n", std::move(counts));
    result.Set("g", JsonValue(std::max<int32>(ExpectedMoney(player, quest), 0)));
    result.Set("rep", ExpectedReputation(player, quest));
    result.Set("it", CertainItems(quest));
    result.Set("ch", ChoiceItems(quest));
    result.Set("st", JsonValue(uint32(state)));
    if (quest->GetRequiredSkill())
        result.Set("sk", JsonValue(quest->GetRequiredSkill()));
    if (IsTooLow(player, quest))
        result.Set("lv", JsonValue(quest->GetMinLevel()));

    return result;
}

// `have` and `need` of a quest that counts other quests.
void SetProgress(JsonValue& result, Player* player, Quest const* quest, QuestState state)
{
    auto const itr = player->getQuestStatusMap().find(quest->GetQuestId());
    uint32 have = 0;
    uint32 need = 0;
    for (uint8 i = 0; i < QUEST_OBJECTIVES_COUNT; ++i)
    {
        need += quest->RequiredNpcOrGoCount[i];
        if (state == STATE_IN_LOG && itr != player->getQuestStatusMap().end())
            have += itr->second.CreatureOrGOCount[i];
    }

    result.Set("have", JsonValue(state == STATE_FINISHED || state == STATE_DONE ? need : have));
    result.Set("need", JsonValue(need));
}

// "The World Awaits": the one in the log, else the one done this week, else the one offered today. 0: none.
std::pair<uint32, QuestState> FindWeekly(Player* player)
{
    for (uint32 const questId : Weekly())
        if (IsInLog(player, questId))
            return { questId, GetState(player, questId) };

    for (uint32 const questId : Weekly())
        if (Quest const* quest = sObjectMgr->GetQuestTemplate(questId))
            if (!player->SatisfyQuestWeek(quest, false))
                return { questId, STATE_DONE };

    for (uint32 const questId : Weekly())
        if (IsOffered(player, questId))
            return { questId, STATE_OPEN };

    return { 0, STATE_OPEN };
}

JsonValue DescribeWeekly(Player* player)
{
    JsonValue result;
    auto const [questId, state] = FindWeekly(player);
    Quest const* quest = questId ? sObjectMgr->GetQuestTemplate(questId) : nullptr;
    if (!quest)
        return result;

    Seconds const reset = sWorld->GetNextWeeklyQuestsResetTime() - GameTime::GetGameTime();
    result.SetObject();
    result.Set("q", JsonValue(questId));
    result.Set("t", JsonValue(quest->GetTitle()));
    SetProgress(result, player, quest, state);
    result.Set("s", JsonValue(uint32(std::max<int64>(reset.count(), 0))));
    result.Set("ch", ChoiceItems(quest));
    result.Set("st", JsonValue(uint32(state)));
    return result;
}

// The Legion Assault that runs now and the one that comes next. No object: this server has none.
JsonValue DescribeAssault(Player* player)
{
    WorldQuest const* running = nullptr;
    WorldQuest const* next = nullptr;
    uint32 nextStart = 0;
    for (WorldQuest const& worldQuest : All())
    {
        if (worldQuest.kind != KIND_ASSAULT)
            continue;

        if (sGameEventMgr->IsActiveEvent(worldQuest.eventId))
            running = &worldQuest;
        else if (uint32 const start = SecondsUntilStart(worldQuest.eventId); start && (!next || start < nextStart))
        {
            next = &worldQuest;
            nextStart = start;
        }
    }

    auto const zoneOf = [](WorldQuest const* worldQuest) -> uint32
    {
        Quest const* quest = worldQuest ? sObjectMgr->GetQuestTemplate(worldQuest->questId) : nullptr;
        return quest ? uint32(std::max<int32>(quest->GetZoneOrSort(), 0)) : 0;
    };

    JsonValue result;
    if (!running && !next)
        return result;

    result.SetObject();
    result.Set("a", JsonValue(zoneOf(running)));
    result.Set("s", JsonValue(running ? SecondsUntilEnd(running->eventId) : 0));
    result.Set("nx", Pair(zoneOf(next), nextStart));
    if (Quest const* quest = running ? sObjectMgr->GetQuestTemplate(running->questId) : nullptr)
    {
        QuestState const state = GetState(player, running->questId);
        result.Set("q", JsonValue(running->questId));
        result.Set("t", JsonValue(quest->GetTitle()));
        SetProgress(result, player, quest, state);
        result.Set("st", JsonValue(uint32(state)));
        result.Set("g", JsonValue(std::max<int32>(ExpectedMoney(player, quest), 0)));
        result.Set("ch", ChoiceItems(quest));
    }

    return result;
}

// ---- messages ------------------------------------------------------------------------------------------------------

void SendEnter(Player* player, uint32 questId, bool full, uint32 secondsLeft)
{
    JsonMessage message(DCAddon::Module::WORLD_QUESTS, Opcode::SMSG_ENTER);
    message.Set("q", questId);
    if (full)
        message.Set("full", uint32(1));
    else
        message.Set("s", secondsLeft);

    message.Send(player);
}

void SendLeave(Player* player, uint32 questId, char const* why)
{
    JsonMessage message(DCAddon::Module::WORLD_QUESTS, Opcode::SMSG_LEAVE);
    message.Set("q", questId);
    message.Set("why", why);
    message.Send(player);
}

void SendChoose(Player* player, Quest const* quest)
{
    JsonMessage message(DCAddon::Module::WORLD_QUESTS, Opcode::SMSG_CHOOSE);
    message.Set("q", quest->GetQuestId());
    message.Set("t", quest->GetTitle());
    message.Set("ch", ChoiceItems(quest));
    message.Send(player);
}

void SendWindowError(Player* player, uint32 questId, char const* text)
{
    JsonMessage message(DCAddon::Module::WORLD_QUESTS, Opcode::SMSG_ERROR);
    message.Set("q", questId);
    message.Set("e", text);
    message.Send(player);
}

struct ListedQuest
{
    WorldQuest const* worldQuest;
    Quest const* quest;
    QuestState state;
};

// Offered today, or of an earlier day and still in this player's log. An assault's closing battle is no news for who
// cannot take it yet.
bool IsListed(Player* player, WorldQuest const& worldQuest, Quest const* quest, QuestState state)
{
    if (state == STATE_IN_LOG || state == STATE_FINISHED)
        return true;

    if (!IsOffered(player, worldQuest.questId))
        return false;

    return worldQuest.kind != KIND_ASSAULT_BATTLE || state == STATE_DONE || player->CanTakeQuest(quest, false);
}

std::vector<ListedQuest> CollectList(Player* player)
{
    std::vector<ListedQuest> list;
    for (WorldQuest const& worldQuest : All())
    {
        Quest const* quest = worldQuest.radius > 0.0f ? sObjectMgr->GetQuestTemplate(worldQuest.questId) : nullptr;
        if (!quest)
            continue;

        QuestState const state = GetState(player, worldQuest.questId);
        if (IsListed(player, worldQuest, quest, state))
            list.push_back({ &worldQuest, quest, state });
    }

    return list;
}

// The same quests in the same order, each open to the player's level or not, give the same number (FNV-1a), never 0.
uint32 ListVersion(Player* player, std::vector<ListedQuest> const& list)
{
    uint32 version = 2166136261u;
    auto const add = [&version](uint32 value) { version = (version ^ value) * 16777619u; };
    add(FindWeekly(player).first);
    for (ListedQuest const& listed : list)
    {
        add(listed.worldQuest->questId);
        add(IsTooLow(player, listed.quest) ? 1 : 2);
    }

    return version ? version : 1;
}

// The level of the first world quests, 0 when the player has reached it.
uint32 MissingLevel(Player* player, std::vector<ListedQuest> const& list)
{
    uint32 lowest = 0;
    for (ListedQuest const& listed : list)
    {
        if (!IsTooLow(player, listed.quest))
            return 0;

        lowest = lowest ? std::min(lowest, listed.quest->GetMinLevel()) : listed.quest->GetMinLevel();
    }

    return lowest;
}

void SendList(Player* player, uint32 clientVersion, uint32 offset)
{
    std::vector<ListedQuest> const list = CollectList(player);
    uint32 const version = ListVersion(player, list);
    bool const current = !offset && clientVersion == version;
    JsonValue weekly = DescribeWeekly(player);
    JsonValue assault = DescribeAssault(player);

    JsonMessage message(DCAddon::Module::WORLD_QUESTS, Opcode::SMSG_LIST);
    message.Set("v", version);
    message.Set("off", offset);
    message.Set("total", uint32(list.size()));
    message.Set("next", SecondsUntilNextRound());
    if (uint32 const level = MissingLevel(player, list))
        message.Set("lvl", level);

    bool last = true;
    if (current)
    {
        JsonValue states = EmptyList();
        for (ListedQuest const& listed : list)
        {
            JsonValue state = Pair(listed.worldQuest->questId, listed.state);
            state.Push(JsonValue(SecondsLeft(*listed.worldQuest, listed.state)));
            states.Push(std::move(state));
        }

        message.Set("up", uint32(1));
        message.Set("st", std::move(states));
    }
    else
    {
        JsonValue quests = EmptyList();
        std::size_t bytes = weekly.EstimateEncodedSize() + assault.EstimateEncodedSize();
        std::size_t index = offset;
        for (; index < list.size(); ++index)
        {
            JsonValue described = DescribeQuest(player, *list[index].worldQuest, list[index].quest, list[index].state);
            bytes += described.EstimateEncodedSize() + 1;
            if (bytes > PAGE_BYTES && quests.Size())
                break;

            quests.Push(std::move(described));
        }

        last = index >= list.size();
        message.Set("q", std::move(quests));
    }

    message.Set("done", uint32(last ? 1 : 0));
    if (last && weekly.IsObject())
        message.Set("wk", std::move(weekly));

    if (last && assault.IsObject())
        message.Set("as", std::move(assault));

    message.Send(player);
}

// ---- reward --------------------------------------------------------------------------------------------------------

// The caller has asked CanRewardQuest. What is told is what arrived, not what the quest promises.
void Reward(Player* player, Session& session, Quest const* quest, uint32 choice)
{
    uint32 const questId = quest->GetQuestId();
    uint32 const moneyBefore = player->GetMoney();
    std::array<int32, QUEST_REPUTATIONS_COUNT> reputationBefore{};
    for (uint8 i = 0; i < QUEST_REPUTATIONS_COUNT; ++i)
        if (quest->RewardFactionId[i])
            reputationBefore[i] = player->GetReputationMgr().GetReputation(quest->RewardFactionId[i]);

    player->RewardQuest(quest, choice, player, true);

    session.taken.erase(questId);
    session.refused.erase(questId);

    JsonValue reputation = EmptyList();
    for (uint8 i = 0; i < QUEST_REPUTATIONS_COUNT; ++i)
        if (uint32 const faction = quest->RewardFactionId[i])
            if (int32 const gain = player->GetReputationMgr().GetReputation(faction) - reputationBefore[i])
                reputation.Push(Pair(faction, gain));

    JsonValue items = CertainItems(quest);
    if (quest->GetRewChoiceItemsCount())
        items.Push(Pair(quest->RewardChoiceItemId[choice], quest->RewardChoiceItemCount[choice]));

    JsonMessage message(DCAddon::Module::WORLD_QUESTS, Opcode::SMSG_DONE);
    message.Set("q", questId);
    message.Set("t", quest->GetTitle());
    message.Set("g", player->GetMoney() > moneyBefore ? player->GetMoney() - moneyBefore : uint32(0));
    message.Set("rep", std::move(reputation));
    message.Set("it", std::move(items));
    if (JsonValue weekly = DescribeWeekly(player); weekly.IsObject())
        message.Set("wk", std::move(weekly));

    if (WorldQuest const* worldQuest = Find(questId); worldQuest && IsAssault(*worldQuest))
        if (JsonValue assault = DescribeAssault(player); assault.IsObject())
            message.Set("as", std::move(assault));

    message.Send(player);
}

// Finished world quests, and the finished weekly one: without a choice of items they are rewarded now.
void HandInFinished(Player* player, Session& session, Seconds now)
{
    std::erase_if(session.toldChoice, [player](uint32 questId) { return GetState(player, questId) != STATE_FINISHED; });

    for (uint8 slot = 0; slot < MAX_QUEST_LOG_SIZE; ++slot)
    {
        uint32 const questId = player->GetQuestSlotQuestId(slot);
        if (!questId || (!Find(questId) && !IsWeekly(questId)) ||
            player->GetQuestStatus(questId) != QUEST_STATUS_COMPLETE)
            continue;

        Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
        if (!quest)
            continue;

        if (quest->GetRewChoiceItemsCount())
        {
            if (session.toldChoice.insert(questId).second)
                SendChoose(player, quest);

            continue;
        }

        auto const itr = session.refused.find(questId);
        if (itr != session.refused.end() && now < itr->second)
            continue;

        if (player->CanRewardQuest(quest, 0, true))
            Reward(player, session, quest, 0);
        else
        {
            session.refused[questId] = now + REFUSED_WAIT;
            SendWindowError(player, questId, "This world quest cannot be handed in right now.");
        }
    }
}

// ---- fields --------------------------------------------------------------------------------------------------------

bool IsInField(Player const* player, WorldQuest const& worldQuest)
{
    return worldQuest.radius > 0.0f && player->GetMapId() == worldQuest.mapId &&
        std::fabs(player->GetPositionZ() - worldQuest.z) <= FIELD_HEIGHT &&
        player->GetExactDist2dSq(worldQuest.x, worldQuest.y) <= worldQuest.radius * worldQuest.radius;
}

bool IsFarFromField(Player const* player, WorldQuest const& worldQuest)
{
    return player->GetMapId() != worldQuest.mapId ||
        std::fabs(player->GetPositionZ() - worldQuest.z) > FIELD_HEIGHT * LEFT_FACTOR + LEFT_MARGIN ||
        player->GetExactDist2d(worldQuest.x, worldQuest.y) > worldQuest.radius * LEFT_FACTOR + LEFT_MARGIN;
}

// Items count when they exist for the quest alone. The goods of a work order are the player's own: with some of them in
// the bags the quest may still go away, the player keeps them, and the field gives it again.
bool HasProgress(Player* player, uint32 questId)
{
    auto const itr = player->getQuestStatusMap().find(questId);
    if (itr == player->getQuestStatusMap().end())
        return false;

    if (std::ranges::any_of(itr->second.CreatureOrGOCount, [](uint16 count) { return count > 0; }))
        return true;

    Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
    for (uint8 i = 0; quest && i < QUEST_ITEM_OBJECTIVES_COUNT; ++i)
        if (itr->second.ItemCount[i])
            if (ItemTemplate const* item = sObjectMgr->GetItemTemplate(quest->RequiredItemId[i]))
                if (item->Bonding == BIND_QUEST_ITEM)
                    return true;

    return false;
}

// The weekly quest comes with the first world quest of the week.
void TakeWeekly(Player* player, Session const& session)
{
    auto const [questId, state] = FindWeekly(player);
    Quest const* quest = questId && state == STATE_OPEN ? sObjectMgr->GetQuestTemplate(questId) : nullptr;
    if (quest && !session.declined.contains(questId) && player->CanTakeQuest(quest, false) &&
        player->CanAddQuest(quest, false))
        player->AddQuestAndCheckCompletion(quest, nullptr);
}

void EnterFields(Player* player, Session& session)
{
    if (!player->IsAlive() || player->IsInFlight())
        return;

    for (WorldQuest const& worldQuest : All())
    {
        uint32 const questId = worldQuest.questId;
        if (!IsInField(player, worldQuest))
        {
            session.declined.erase(questId);
            session.toldFull.erase(questId);
            continue;
        }

        if (session.declined.contains(questId) || !sGameEventMgr->IsActiveEvent(worldQuest.eventId) ||
            GetState(player, questId) != STATE_OPEN)
            continue;

        Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
        if (!quest || !player->CanTakeQuest(quest, false))
            continue;

        if (!player->CanAddQuest(quest, false))
        {
            if (session.toldFull.insert(questId).second)
                SendEnter(player, questId, true, 0);

            continue;
        }

        player->AddQuestAndCheckCompletion(quest, nullptr);
        if (!IsInLog(player, questId))
            continue;

        session.taken[questId] = 0s;
        session.toldFull.erase(questId);
        SendEnter(player, questId, false, SecondsLeft(worldQuest, STATE_IN_LOG));
        if (CountsForWeekly(worldQuest))
            TakeWeekly(player, session);
    }
}

// A quest that its field gave and that nobody worked on goes away again with the player.
void LeaveFields(Player* player, Session& session, Seconds now)
{
    for (auto itr = session.taken.begin(); itr != session.taken.end();)
    {
        auto& [questId, awaySince] = *itr;
        WorldQuest const* worldQuest = Find(questId);
        if (!worldQuest || GetState(player, questId) != STATE_IN_LOG || HasProgress(player, questId))
        {
            itr = session.taken.erase(itr);
            continue;
        }

        if (!IsFarFromField(player, *worldQuest))
            awaySince = 0s;
        else if (awaySince == 0s)
            awaySince = now;
        else if (now - awaySince >= LEFT_TIME && !player->IsInCombat())
        {
            uint32 const leftQuest = questId;
            itr = session.taken.erase(itr);
            TakeQuestAway(player, leftQuest);
            SendLeave(player, leftQuest, "left");
            continue;
        }

        ++itr;
    }
}

void UpdatePlayers(Seconds now)
{
    std::vector<ObjectGuid> guids;
    for (auto const& [guid, session] : Sessions)
        if (session.asked)
            guids.push_back(guid);

    bool const changed = ChangedAt != 0s && now >= ChangedAt;
    if (changed)
        ChangedAt = 0s;

    for (ObjectGuid const& guid : guids)
    {
        Player* player = ObjectAccessor::FindPlayer(guid);
        Session* session = AskedSession(guid);
        if (!player || !session)
            continue;

        HandInFinished(player, *session, now);
        LeaveFields(player, *session, now);
        if (AutoTake)
            EnterFields(player, *session);

        if (changed)
            JsonMessage(DCAddon::Module::WORLD_QUESTS, Opcode::SMSG_CHANGED).Send(player);
    }
}

// After a login the old popup of a finished world quest waits: a client with the window asks for the list meanwhile.
void UpdateHeldPopups(Seconds now)
{
    std::vector<ObjectGuid> due;
    for (auto const& [guid, until] : HeldPopups)
        if (now >= until)
            due.push_back(guid);

    for (ObjectGuid const& guid : due)
    {
        HeldPopups.erase(guid);
        if (Player* player = ObjectAccessor::FindPlayer(guid); player && !AskedSession(guid))
            DCAddon::SendHeldQuestPopups(player);
    }
}

// ---- requests ------------------------------------------------------------------------------------------------------

// A whole number a client may send, 0 when the field is missing. False: something else, the request is ignored.
bool ReadNumber(JsonValue const& request, char const* key, uint32& value)
{
    value = 0;
    if (!request.HasKey(key))
        return true;

    double const number = request[key].IsNumber() ? request[key].AsNumber() : -1.0;
    if (!std::isfinite(number) || number < 0.0 || number > double(std::numeric_limits<uint32>::max()) ||
        number != std::floor(number))
        return false;

    value = uint32(number);
    return true;
}

bool ReadRequest(Player* player, ParsedMessage const& msg, JsonValue& request)
{
    if (!Enabled || !player || !player->IsInWorld() || DCAddon::IsBotRecipient(player) || !DCAddon::IsJsonMessage(msg))
        return false;

    request = DCAddon::GetJsonData(msg);
    return request.IsObject();
}

void HandleRequestList(Player* player, ParsedMessage const& msg)
{
    JsonValue request;
    uint32 version = 0;
    uint32 offset = 0;
    if (!ReadRequest(player, msg, request) || !ReadNumber(request, "v", version) ||
        !ReadNumber(request, "off", offset))
        return;

    Session& session = Sessions[player->GetGUID()];
    session.asked = true;
    if (!version && !offset)            // the first request after a login or a reload: it has to hear the choices again
        session.toldChoice.clear();

    SendList(player, version, offset);
}

void HandleComplete(Player* player, ParsedMessage const& msg)
{
    JsonValue request;
    uint32 questId = 0;
    uint32 choice = 0;
    if (!ReadRequest(player, msg, request) || !ReadNumber(request, "q", questId) || !ReadNumber(request, "c", choice))
        return;

    // Only what this module hands out itself: a finished world quest in this player's own log.
    Session* session = AskedSession(player->GetGUID());
    Quest const* quest = Find(questId) || IsWeekly(questId) ? sObjectMgr->GetQuestTemplate(questId) : nullptr;
    if (!session || !quest || GetState(player, questId) != STATE_FINISHED)
        return;

    uint32 const choices = quest->GetRewChoiceItemsCount();
    if (choices ? choice >= choices || !quest->RewardChoiceItemId[choice] : choice != 0)
        return;

    if (player->CanRewardQuest(quest, choice, true))
    {
        Reward(player, *session, quest, choice);
        return;
    }

    SendWindowError(player, questId, player->CanRewardQuest(quest, false) ? "There is no room in your bags." :
        "This quest cannot be handed in right now.");
    if (choices)
        SendChoose(player, quest);
}

class dc_addon_world_quests_world : public WorldScript
{
public:
    dc_addon_world_quests_world() : WorldScript("dc_addon_world_quests_world",
        { WORLDHOOK_ON_AFTER_CONFIG_LOAD, WORLDHOOK_ON_UPDATE }) { }

    void OnAfterConfigLoad(bool /*reload*/) override
    {
        LoadSettings();
    }

    // The map threads are idle here.
    void OnUpdate(uint32 diff) override
    {
        UpdateTimer += diff;
        if (UpdateTimer < UPDATE_INTERVAL)
            return;

        UpdateTimer = 0;
        if (Sessions.empty() && HeldPopups.empty())
        {
            ChangedAt = 0s;             // nobody to tell
            return;
        }

        Seconds const now = GameTime::GetGameTime();
        UpdatePlayers(now);
        UpdateHeldPopups(now);
    }
};

class dc_addon_world_quests_player : public PlayerScript
{
public:
    dc_addon_world_quests_player() : PlayerScript("dc_addon_world_quests_player",
        { PLAYERHOOK_ON_LOGOUT, PLAYERHOOK_ON_QUEST_ABANDON }) { }

    void OnPlayerLogout(Player* player) override
    {
        HeldPopups.erase(player->GetGUID());
        auto const itr = Sessions.find(player->GetGUID());
        if (itr == Sessions.end())
            return;

        // Only what its fields gave is remembered: with the next login the player may be far away from them.
        auto taken = std::move(itr->second.taken);
        if (taken.empty())
        {
            Sessions.erase(itr);
            return;
        }

        itr->second = Session();
        itr->second.taken = std::move(taken);
    }

    // Can run on a map thread; it only touches the session of its own player.
    void OnPlayerQuestAbandon(Player* player, uint32 questId) override
    {
        Session* session = AskedSession(player->GetGUID());
        if (!session)
            return;

        WorldQuest const* worldQuest = Find(questId);
        if (IsWeekly(questId) || (worldQuest && IsInField(player, *worldQuest)))
            session->declined.insert(questId);
    }
};
}

bool HasWindow(Player const* player)
{
    return Enabled && AskedSession(player->GetGUID());
}

bool HoldPopup(Player* player, uint32 questId)
{
    if (!Enabled || !Find(questId))
        return false;

    if (!HasWindow(player))
        HeldPopups.try_emplace(player->GetGUID(), GameTime::GetGameTime() + POPUP_WAIT);

    return true;
}

bool TellOver(Player* player, uint32 questId)
{
    if (!HasWindow(player))
        return false;

    SendLeave(player, questId, "over");
    return true;
}

void ForgetEnded(uint16 eventId)
{
    auto const isOver = [eventId](uint32 questId)
    {
        WorldQuest const* worldQuest = Find(questId);
        return !worldQuest || worldQuest->eventId == eventId;
    };

    for (auto itr = Sessions.begin(); itr != Sessions.end();)
    {
        std::erase_if(itr->second.taken, [&isOver](auto const& taken) { return isOver(taken.first); });
        if (!itr->second.asked && itr->second.taken.empty())
            itr = Sessions.erase(itr);
        else
            ++itr;
    }
}

void TellRoundChanged()
{
    if (ChangedAt == 0s)
        ChangedAt = GameTime::GetGameTime() + CHANGED_WAIT;
}
}

void AddSC_dc_addon_world_quests()
{
    using namespace DarkChaos::WorldQuests;

    LoadSettings();
    DC_REGISTER_HANDLER(DCAddon::Module::WORLD_QUESTS, DCAddon::Opcode::WorldQuests::CMSG_REQUEST_LIST,
        HandleRequestList);
    DC_REGISTER_HANDLER(DCAddon::Module::WORLD_QUESTS, DCAddon::Opcode::WorldQuests::CMSG_COMPLETE, HandleComplete);

    new dc_addon_world_quests_world();
    new dc_addon_world_quests_player();
}
