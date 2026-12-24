// World quests, unit test: as much of the core as the two staged scripts touch, for one process without a server. q_unit.py puts this file
// behind every #include of the core. The JSON classes and the opcodes are the real ones, cut from the staged dc_addon_namespace.h (json.inc).
#pragma once
#include <algorithm>
#include <charconv>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <initializer_list>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <memory>
#include <set>
#include <shared_mutex>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using int8 = std::int8_t; using uint8 = std::uint8_t; using int16 = std::int16_t; using uint16 = std::uint16_t;
using int32 = std::int32_t; using uint32 = std::uint32_t; using int64 = std::int64_t; using uint64 = std::uint64_t;
using Seconds = std::chrono::seconds;
using namespace std::chrono_literals;

enum { QUEST_OBJECTIVES_COUNT = 4, QUEST_REWARDS_COUNT = 4, QUEST_REWARD_CHOICES_COUNT = 6, QUEST_REPUTATIONS_COUNT = 5, MAX_QUEST_LOG_SIZE = 25 };
enum QuestStatus { QUEST_STATUS_NONE = 0, QUEST_STATUS_COMPLETE = 1, QUEST_STATUS_INCOMPLETE = 3 };
enum { CONFIG_MAX_PLAYER_LEVEL = 1, CONDITION_SOURCE_TYPE_QUEST_AVAILABLE = 19, CONDITION_ACTIVE_EVENT = 12, REPUTATION_SOURCE_DAILY_QUEST = 1, REPUTATION_SOURCE_QUEST = 2, MAX_DAILY = 25 };

class Player;
struct Log_ { template<typename... A> static void Drop(A const&...) { } };
inline int Errors = 0;
#define LOG_INFO(...) Log_::Drop(__VA_ARGS__)
#define LOG_ERROR(...) (++Errors, Log_::Drop(__VA_ARGS__))

namespace Acore
{
template<typename A> std::string StringFormat(std::string text, A const& value)
{
    std::ostringstream out;
    out << value;
    return text.replace(text.find("{}"), 2, out.str());
}
}

// ---- time and events ------------------------------------------------------------------------------------------------
inline Seconds Now = 1764565200s;                              // 2025-12-01 06:00 CET, set by the test
namespace GameTime { inline Seconds GetGameTime() { return Now; } }

struct GameEventData
{
    int64 Start = 1, End = 0;
    uint32 Occurence = 0, Length = 0;                          // minutes
    bool isValid() const { return Length > 0; }
};
struct GameEventMgr
{
    std::vector<GameEventData> events;
    std::set<uint16> active;
    std::vector<GameEventData> const& GetEventMap() const { return events; }
    bool IsActiveEvent(uint16 id) const { return active.contains(id); }
    int64 Into(uint16 id) const { return (Now.count() - events[id].Start) % (int64(events[id].Occurence) * 60); }
    bool CheckOneGameEvent(uint16 id) const { return events[id].Start < Now.count() && Now.count() < events[id].End && Into(id) < events[id].Length * 60; }
    uint32 NextCheck(uint16 id) const
    {
        return events[id].Start > Now.count() ? events[id].Start - Now.count() : (Into(id) < events[id].Length * 60 ? events[id].Length : events[id].Occurence) * 60 - Into(id);
    }
};
inline GameEventMgr EventMgr;
inline GameEventMgr* sGameEventMgr = &EventMgr;

// ---- conditions, quests ---------------------------------------------------------------------------------------------
struct Condition { int ConditionType; uint32 ConditionValue1; bool NegativeCondition; uint32 ElseGroup; };
using ConditionList = std::vector<Condition const*>;
struct ConditionMgr
{
    std::map<uint32, std::vector<Condition>> of;
    ConditionList GetConditionsForNotGroupedEntry(int, uint32 entry)
    {
        ConditionList out;
        for (Condition const& c : of[entry])
            out.push_back(&c);
        return out;
    }
    bool IsObjectMeetToConditions(Player*, ConditionList const& list)
    {
        std::map<uint32, bool> groups;
        for (Condition const* c : list)
        {
            bool const met = EventMgr.IsActiveEvent(c->ConditionValue1) != c->NegativeCondition;
            groups[c->ElseGroup] = (!groups.contains(c->ElseGroup) || groups[c->ElseGroup]) && met;
        }
        return list.empty() || std::ranges::any_of(groups, [](auto const& g) { return g.second; });
    }
};
inline ConditionMgr Conditions;
inline ConditionMgr* sConditionMgr = &Conditions;

class Quest
{
public:
    uint32 id = 0, flags = 0, special = 0, minLevel = 0, after = 0; int32 sort = 0, money = 0, group = 0;
    std::string title;
    std::string ObjectiveText[QUEST_OBJECTIVES_COUNT];
    int32 RequiredNpcOrGo[QUEST_OBJECTIVES_COUNT] = {};
    uint32 RequiredNpcOrGoCount[QUEST_OBJECTIVES_COUNT] = {};
    uint32 RewardChoiceItemId[QUEST_REWARD_CHOICES_COUNT] = {}, RewardChoiceItemCount[QUEST_REWARD_CHOICES_COUNT] = {};
    uint32 RewardItemId[QUEST_REWARDS_COUNT] = {}, RewardItemIdCount[QUEST_REWARDS_COUNT] = {};
    uint32 RewardFactionId[QUEST_REPUTATIONS_COUNT] = {};
    int32 RewardFactionValueId[QUEST_REPUTATIONS_COUNT] = {}, RewardFactionValueIdOverride[QUEST_REPUTATIONS_COUNT] = {};
    uint32 GetQuestId() const { return id; }
    bool IsDaily() const { return flags & 0x1000; }
    bool IsDFQuest() const { return special & 8; }
    bool IsRepeatable() const { return special & 1; }
    bool IsWeekly() const { return flags & 0x8000; }
    std::string const& GetTitle() const { return title; }
    int32 GetZoneOrSort() const { return sort; }
    int32 GetRewOrReqMoney(uint8 = 0) const { return money; }
    uint32 GetRewMoneyMaxLevel() const { return 0; }
    uint32 GetRewChoiceItemsCount() const { return std::ranges::count_if(RewardChoiceItemId, [](uint32 i) { return i != 0; }); }
};
struct CreatureTemplate { std::string Name; };
struct GameObjectTemplate { std::string name; };
struct ObjectMgr
{
    std::map<uint32, std::unique_ptr<Quest>> quests;
    std::map<uint32, CreatureTemplate> creatures;
    std::map<uint32, Quest*> raw;
    std::map<uint32, Quest*> const& GetQuestTemplates() const { return raw; }
    Quest const* GetQuestTemplate(uint32 id) const { auto i = raw.find(id); return i == raw.end() ? nullptr : i->second; }
    CreatureTemplate const* GetCreatureTemplate(uint32 id) const { auto i = creatures.find(id); return i == creatures.end() ? nullptr : &i->second; }
    GameObjectTemplate const* GetGameObjectTemplate(uint32) const { return nullptr; }
};
inline ObjectMgr Objects;
inline ObjectMgr* sObjectMgr = &Objects;
struct QuestFactionRewEntry { int32 QuestRewFactionValue[10] = { 0, 10, 25, 75, 150, 250, 350, 500, 1000, 5 }; };
struct RewStore { QuestFactionRewEntry e; QuestFactionRewEntry const* LookupEntry(uint32) const { return &e; } };
inline RewStore sQuestFactionRewardStore;

// ---- database: the rows of dc_world_quest ---------------------------------------------------------------------------
struct Field { double v; template<typename T> T Get() const { return T(v); } };
struct ResultSet
{
    std::vector<std::vector<Field>> rows; std::size_t at = 0;
    Field* Fetch() { return rows[at].data(); }
    bool NextRow() { return ++at < rows.size(); }
};
using QueryResult = std::shared_ptr<ResultSet>;
struct Database { std::vector<std::vector<Field>> fields; int asked = 0; QueryResult Query(char const*) { ++asked; return fields.empty() ? nullptr : std::make_shared<ResultSet>(ResultSet{ fields }); } };
inline Database WorldDatabase;

// ---- player ---------------------------------------------------------------------------------------------------------
class ObjectGuid
{
public:
    uint64 raw = 0;
    bool operator==(ObjectGuid const&) const = default;
};
template<> struct std::hash<ObjectGuid> { std::size_t operator()(ObjectGuid const& g) const { return g.raw; } };

struct ReputationMgr { std::map<uint32, int32> value; int32 GetReputation(uint32 f) const { auto i = value.find(f); return i == value.end() ? 0 : i->second; } };
struct QuestStatusData { QuestStatus Status = QUEST_STATUS_NONE; uint16 CreatureOrGOCount[QUEST_OBJECTIVES_COUNT] = {}; };
struct WorldSession { };

class Player
{
public:
    ObjectGuid guid; uint8 level = 255; uint32 money = 0, map = 1220; float x = 0, y = 0, z = 0;
    bool alive = true, flight = false, combat = false, world = true, bot = false, bagsFull = false, refuses = false;
    std::array<uint32, MAX_QUEST_LOG_SIZE> log{};
    std::map<uint32, QuestStatusData> status;
    std::set<uint32> daily, slots, weekly, rewarded;            // daily: the list without a limit; slots: the 25 fields
    ReputationMgr rep; WorldSession session;
    std::vector<uint32> items;

    ObjectGuid GetGUID() const { return guid; }
    uint8 GetLevel() const { return level; }
    uint32 GetMoney() const { return money; }
    uint32 GetMapId() const { return map; }
    float GetPositionZ() const { return z; }
    float GetExactDist2dSq(float a, float b) const { return (x - a) * (x - a) + (y - b) * (y - b); }
    float GetExactDist2d(float a, float b) const { return std::sqrt(GetExactDist2dSq(a, b)); }
    bool IsAlive() const { return alive; }
    bool IsInFlight() const { return flight; }
    bool IsInCombat() const { return combat; }
    bool IsInWorld() const { return world; }
    WorldSession* GetSession() { return &session; }
    ReputationMgr& GetReputationMgr() { return rep; }
    int32 GetQuestLevel(Quest const*) const { return 255; }
    float CalculateReputationGain(int, uint32, float rep, int32, bool = false) const { return rep * 1.1f; }
    std::map<uint32, QuestStatusData>& getQuestStatusMap() { return status; }
    uint32 GetQuestSlotQuestId(uint16 slot) const { return log[slot]; }
    uint16 FindQuestSlot(uint32 id) const { return std::ranges::find(log, id) - log.begin(); }
    QuestStatus GetQuestStatus(uint32 id) const { auto i = status.find(id); return i == status.end() ? QUEST_STATUS_NONE : i->second.Status; }
    bool IsDailyQuestDone(uint32 id) const { return slots.contains(id); }
    bool IsQuestRewarded(uint32 id) const { return rewarded.contains(id); }
    bool SatisfyQuestDay(Quest const* q, bool) const { return q->IsDFQuest() ? !daily.contains(q->id) : !q->IsDaily() || (!slots.contains(q->id) && slots.size() < MAX_DAILY); }
    bool SatisfyQuestWeek(Quest const* q, bool) const { return !weekly.contains(q->id); }
    bool CanTakeQuest(Quest const* q, bool)
    {
        if (level < q->minLevel || GetQuestStatus(q->id) != QUEST_STATUS_NONE || !SatisfyQuestDay(q, false) || weekly.contains(q->id) ||
            (!q->IsRepeatable() && rewarded.contains(q->id)) || (q->after && !rewarded.contains(q->after)))
            return false;
        for (auto const& [id, other] : Objects.raw)            // one of an exclusive group
            if (q->group && other->group == q->group && id != q->id && (status.contains(id) || weekly.contains(id)))
                return false;
        return sConditionMgr->IsObjectMeetToConditions(this, sConditionMgr->GetConditionsForNotGroupedEntry(19, q->id));
    }
    bool CanAddQuest(Quest const*, bool) const { return FindQuestSlot(0) < MAX_QUEST_LOG_SIZE; }
    void AddQuestAndCheckCompletion(Quest const* q, void*) { log[FindQuestSlot(0)] = q->id; status[q->id].Status = QUEST_STATUS_INCOMPLETE; }
    void TakeQuestSourceItem(uint32, bool) { }
    void AbandonQuest(uint32) { }
    void RemoveActiveQuest(uint32 id) { status.erase(id); }
    void SetQuestSlot(uint16 slot, uint32 id) { log[slot] = id; }
    bool CanRewardQuest(Quest const* q, bool) const { return GetQuestStatus(q->id) == QUEST_STATUS_COMPLETE && SatisfyQuestDay(q, false) && !refuses; }
    bool CanRewardQuest(Quest const* q, uint32, bool msg) const { return CanRewardQuest(q, msg) && !(bagsFull && q->GetRewChoiceItemsCount()); }
    void RewardQuest(Quest const* q, uint32 choice, Player*, bool);
    void KilledMonsterCredit(uint32 entry)                     // counts for every quest that wants it, as the core does
    {
        for (auto& [id, s] : status)
            if (s.Status == QUEST_STATUS_INCOMPLETE)
                Count(id, int32(entry));
    }
    void Count(uint32 id, int32 target);
};

namespace ObjectAccessor
{
inline std::unordered_map<ObjectGuid, Player*> All;
inline std::unordered_map<ObjectGuid, Player*> const& GetPlayers() { return All; }
inline Player* FindPlayer(ObjectGuid guid) { auto i = All.find(guid); return i != All.end() && i->second->world ? i->second : nullptr; }
}
template<typename T> struct HashMapHolder { static std::shared_mutex* GetLock() { static std::shared_mutex lock; return &lock; } };
struct World
{
    uint32 getIntConfig(int) const { return 255; }
    Seconds GetNextWeeklyQuestsResetTime() const { return Now + 300000s; }
};
inline World TheWorld;
inline World* sWorld = &TheWorld;
inline std::vector<std::string> ChatLines;
struct ChatHandler
{
    ChatHandler(WorldSession*) { }
    template<typename A> void PSendSysMessage(char const* text, A const& a) { ChatLines.push_back(Acore::StringFormat(text, a)); }
};
struct ConfigMgr { std::map<std::string, bool> set; template<typename T> T GetOption(std::string const& name, T standard) { return set.contains(name) ? set[name] : standard; } };
inline ConfigMgr Settings;
inline ConfigMgr* sConfigMgr = &Settings;

// ---- scripts --------------------------------------------------------------------------------------------------------
enum { WORLDHOOK_ON_STARTUP, WORLDHOOK_ON_UPDATE, WORLDHOOK_ON_AFTER_CONFIG_LOAD, GAMEEVENTHOOK_ON_START, GAMEEVENTHOOK_ON_STOP, PLAYERHOOK_ON_LOGIN,
       PLAYERHOOK_ON_LOGOUT, PLAYERHOOK_ON_QUEST_ABANDON, PLAYERHOOK_ON_PLAYER_COMPLETE_QUEST };
struct WorldScript
{
    inline static std::vector<std::pair<std::set<int>, WorldScript*>> all;
    WorldScript(char const*, std::initializer_list<int> hooks) { all.emplace_back(hooks, this); }
    virtual ~WorldScript() = default;
    virtual void OnStartup() { }
    virtual void OnUpdate(uint32) { }
    virtual void OnAfterConfigLoad(bool) { }
};
struct GameEventScript
{
    inline static std::vector<std::pair<std::set<int>, GameEventScript*>> all;
    GameEventScript(char const*, std::initializer_list<int> hooks) { all.emplace_back(hooks, this); }
    virtual ~GameEventScript() = default;
    virtual void OnStart(uint16) { }
    virtual void OnStop(uint16) { }
};
struct PlayerScript
{
    inline static std::vector<std::pair<std::set<int>, PlayerScript*>> all;
    PlayerScript(char const*, std::initializer_list<int> hooks) { all.emplace_back(hooks, this); }
    virtual ~PlayerScript() = default;
    virtual void OnPlayerLogin(Player*) { }
    virtual void OnPlayerLogout(Player*) { }
    virtual void OnPlayerQuestAbandon(Player*, uint32) { }
    virtual void OnPlayerCompleteQuest(Player*, Quest const*) { }
};
template<typename S, typename F> void Hook(int hook, F&& call)
{
    for (auto& [hooks, script] : S::all)
        if (hooks.contains(hook))
            call(script);
}
struct ScriptMgr { void OnPlayerQuestAbandon(Player* p, uint32 id) { Hook<PlayerScript>(PLAYERHOOK_ON_QUEST_ABANDON, [&](PlayerScript* s) { s->OnPlayerQuestAbandon(p, id); }); } };
inline ScriptMgr Scripts;
inline ScriptMgr* sScriptMgr = &Scripts;

inline void Player::Count(uint32 id, int32 target)
{
    Quest const* q = Objects.GetQuestTemplate(id);
    QuestStatusData& s = status[id];
    bool all = true;
    for (int k = 0; k < QUEST_OBJECTIVES_COUNT; ++k)
    {
        if (q->RequiredNpcOrGo[k] && q->RequiredNpcOrGo[k] == target && s.CreatureOrGOCount[k] < q->RequiredNpcOrGoCount[k])
            ++s.CreatureOrGOCount[k];
        all = all && s.CreatureOrGOCount[k] >= q->RequiredNpcOrGoCount[k];
    }
    if (all)
        s.Status = QUEST_STATUS_COMPLETE;
}

inline void Player::RewardQuest(Quest const* q, uint32 choice, Player*, bool)
{
    money += q->money;
    for (int k = 0; k < QUEST_REPUTATIONS_COUNT; ++k)
        if (q->RewardFactionId[k])
            rep.value[q->RewardFactionId[k]] += int32(CalculateReputationGain(1, 255, float(sQuestFactionRewardStore.e.QuestRewFactionValue[q->RewardFactionValueId[k]]), 0));
    if (q->GetRewChoiceItemsCount())
        items.push_back(q->RewardChoiceItemId[choice]);
    log[FindQuestSlot(q->id)] = 0;
    status.erase(q->id);
    rewarded.insert(q->id);
    if (q->IsWeekly())
        weekly.insert(q->id);
    else if (q->IsDaily() || q->IsDFQuest())
        (q->IsDFQuest() ? daily : slots).insert(q->id);
    Hook<PlayerScript>(PLAYERHOOK_ON_PLAYER_COMPLETE_QUEST, [&](PlayerScript* s) { s->OnPlayerCompleteQuest(this, q); });
}

// ---- the addon protocol ---------------------------------------------------------------------------------------------
namespace DCAddon
{
constexpr uint32 MAX_SERVER_MSG_SIZE = 2560;
#include "json.inc"

struct Sent { Player* to; uint8 opcode; JsonValue body; std::size_t bytes; };
inline std::vector<Sent> Outbox;
class JsonMessage
{
public:
    JsonMessage(char const* module, uint8 opcode) : _module(module), _opcode(opcode) { _json.SetObject(); }
    template<typename T> JsonMessage& Set(char const* key, T const& v) { _json.Set(key, JsonValue(v)); return *this; }
    void Send(Player* to) const
    {
        std::string const text = _json.Encode();
        Outbox.push_back({ to, _opcode, JsonParser::Parse(text), _module.size() + 6 + text.size() });
    }
private:
    std::string _module; uint8 _opcode; JsonValue _json;
};
struct ParsedMessage { std::string text; };
inline bool IsJsonMessage(ParsedMessage const& m) { return !m.text.empty(); }
inline JsonValue GetJsonData(ParsedMessage const& m) { return JsonParser::Parse(m.text); }
inline bool IsBotRecipient(Player* p) { return p->bot; }
struct MessageRouter
{
    std::map<uint8, std::function<void(Player*, ParsedMessage const&)>> handlers; bool enabled = false;
    static MessageRouter& Instance() { static MessageRouter r; return r; }
    void SetModuleEnabled(std::string const&, bool on) { enabled = on; }
};
}
#define DC_REGISTER_HANDLER(module, opcode, handler) DCAddon::MessageRouter::Instance().handlers[opcode] = handler
