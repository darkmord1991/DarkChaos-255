// Legion Assaults, unit test: as much of the core as the staged scripts touch, for one process without a server. a_unit.py puts this file behind
// every #include of the core. Real are the scripts, the staged rows (rows.inc) and the core's own code that starts and stops game events
// (events.inc: CheckOneGameEvent, NextCheck, Update, StartEvent, StopEvent, cut from GameEventMgr.cpp). The rest are the simplest stand-ins.
#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <functional>
#include <initializer_list>
#include <iostream>
#include <list>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <shared_mutex>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

using int8 = std::int8_t; using uint8 = std::uint8_t; using int16 = std::int16_t; using uint16 = std::uint16_t;
using int32 = std::int32_t; using uint32 = std::uint32_t; using int64 = std::int64_t; using uint64 = std::uint64_t;
using Milliseconds = std::chrono::milliseconds;
using Seconds = std::chrono::seconds;
using namespace std::chrono_literals;

constexpr int64 MINUTE = 60;
constexpr uint32 IN_MILLISECONDS = 1000;
constexpr uint32 max_ge_check_delay = 86400;
enum { QUEST_OBJECTIVES_COUNT = 4, MAX_QUEST_LOG_SIZE = 25, GENDER_MALE = 0, SUMMONER_TYPE_CREATURE = 0 };
enum QuestStatus { QUEST_STATUS_NONE = 0, QUEST_STATUS_COMPLETE = 1, QUEST_STATUS_INCOMPLETE = 3, QUEST_STATUS_REWARDED = 6 };
enum { CONFIG_PLAYER_SETTINGS_ENABLED = 1, CONDITION_SOURCE_TYPE_QUEST_AVAILABLE = 19, CONDITION_ACTIVE_EVENT = 12, DISABLE_TYPE_GAME_EVENT = 9 };
enum LocaleConstant { LOCALE_enUS };

class Player;
class Creature;
inline std::vector<std::string> LogLines, ErrorLines;
inline std::string Format(std::string text) { return text; }
template<typename A, typename... B> std::string Format(std::string text, A const& a, B const&... rest)
{
    std::ostringstream out;
    out << a;
    std::size_t const at = text.find("{}");
    return text.substr(0, at) + out.str() + Format(text.substr(at + 2), rest...);
}
namespace Acore
{
template<typename... A> std::string StringFormat(char const* text, A const&... a) { return Format(text, a...); }
namespace Containers { template<typename C> auto const& SelectRandomContainerElement(C const& c) { static uint32 n = 0; return c[n++ % c.size()]; } }
}
#define LOG_DEBUG(...) ((void)0)
#define LOG_INFO(where, ...) LogLines.push_back(Format(__VA_ARGS__))
#define LOG_WARN(where, ...) LogLines.push_back(Format(__VA_ARGS__))
#define LOG_ERROR(where, ...) ErrorLines.push_back(Format(__VA_ARGS__))

inline Seconds Now = 0s;
namespace GameTime { inline Seconds GetGameTime() { return Now; } }

// ---- scripts --------------------------------------------------------------------------------------------------------
enum { WORLDHOOK_ON_STARTUP, WORLDHOOK_ON_UPDATE, WORLDHOOK_ON_AFTER_CONFIG_LOAD, GAMEEVENTHOOK_ON_START, GAMEEVENTHOOK_ON_STOP,
       PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_PLAYER_COMPLETE_QUEST, PLAYERHOOK_ON_PLAYER_QUEST_ACCEPT };
class Quest;
template<typename S> struct Known { inline static std::vector<std::pair<std::set<int>, S*>> all; };
struct WorldScript : Known<WorldScript>
{
    WorldScript(char const*, std::initializer_list<int> hooks) { all.emplace_back(hooks, this); }
    virtual ~WorldScript() = default;
    virtual void OnStartup() { }
    virtual void OnUpdate(uint32) { }
    virtual void OnAfterConfigLoad(bool) { }
};
struct GameEventScript : Known<GameEventScript>
{
    GameEventScript(char const*, std::initializer_list<int> hooks) { all.emplace_back(hooks, this); }
    virtual ~GameEventScript() = default;
    virtual void OnStart(uint16) { }
    virtual void OnStop(uint16) { }
};
struct PlayerScript : Known<PlayerScript>
{
    PlayerScript(char const*, std::initializer_list<int> hooks) { all.emplace_back(hooks, this); }
    virtual ~PlayerScript() = default;
    virtual void OnPlayerLogin(Player*) { }
    virtual void OnPlayerCompleteQuest(Player*, Quest const*) { }
    virtual void OnPlayerQuestAccept(Player*, Quest const*) { }
};
template<typename S, typename F> void Hook(int hook, F&& call)
{
    for (auto& [hooks, script] : S::all)
        if (hooks.contains(hook))
            call(script);
}
struct ScriptMgr
{
    void OnGameEventStart(uint16 id) { Hook<GameEventScript>(GAMEEVENTHOOK_ON_START, [id](GameEventScript* s) { s->OnStart(id); }); }
    void OnGameEventStop(uint16 id) { Hook<GameEventScript>(GAMEEVENTHOOK_ON_STOP, [id](GameEventScript* s) { s->OnStop(id); }); }
    void OnGameEventCheck(uint16) { }
};
inline ScriptMgr Scripts;
inline ScriptMgr* sScriptMgr = &Scripts;

// ---- game events: the core's code on a stand-in of the class ----------------------------------------------------------
enum GameEventState { GAMEEVENT_NORMAL, GAMEEVENT_WORLD_INACTIVE, GAMEEVENT_WORLD_CONDITIONS, GAMEEVENT_WORLD_NEXTPHASE, GAMEEVENT_WORLD_FINISHED, GAMEEVENT_INTERNAL };
struct GameEventFinishCondition { float ReqNum = 0, Done = 0; };
using GameEventConditionMap = std::map<uint32, GameEventFinishCondition>;
struct GameEventData
{
    time_t Start = 1, End = 0, NextStart = 0;
    uint32 Occurence = 0, Length = 0;
    GameEventState State = GAMEEVENT_NORMAL;
    GameEventConditionMap Conditions;
    std::set<uint16> PrerequisiteEvents;
};
struct Statement { void SetData(int, uint8) { } };
using CharacterDatabasePreparedStatement = Statement;
struct Transaction { void Append(Statement*) { } };
using CharacterDatabaseTransaction = std::shared_ptr<Transaction>;
enum { CHAR_DEL_ALL_GAME_EVENT_CONDITION_SAVE, CHAR_DEL_GAME_EVENT_SAVE };
struct Database { Statement s; CharacterDatabaseTransaction BeginTransaction() { return std::make_shared<Transaction>(); } Statement* GetPreparedStatement(int) { return &s; } void CommitTransaction(CharacterDatabaseTransaction) { } };
inline Database CharacterDatabase;
struct DisableMgr { bool IsDisabledFor(int, uint32, void*) { return false; } };
inline DisableMgr Disables;
inline DisableMgr* sDisableMgr = &Disables;
struct WorldState { std::map<uint32, uint64> v; void setWorldState(uint32 k, uint64 x) { v[k] = x; } uint64 getWorldState(uint32 k) { return v[k]; } };
inline WorldState States;
inline WorldState* sWorldState = &States;

class GameEventMgr
{
public:
    using GameEventDataMap = std::vector<GameEventData>;
    GameEventDataMap _gameEvent;
    std::set<uint16> _activeEvents;
    std::map<uint16, std::vector<uint32>> _gameEventSeasonalQuestsMap;
    bool _isSystemInit = false;
    int spawned = 0, unspawned = 0;
    GameEventDataMap const& GetEventMap() const { return _gameEvent; }
    bool IsActiveEvent(uint16 id) { return _activeEvents.contains(id); }
    void AddActiveEvent(uint16 id) { _activeEvents.insert(id); }
    void RemoveActiveEvent(uint16 id) { _activeEvents.erase(id); }
    void ApplyNewEvent(uint16 id);
    void UnApplyEvent(uint16 id);
    void GameEventSpawn(int16) { }
    bool CheckOneGameEventConditions(uint16) { return false; }
    void SaveWorldEventStateToDB(uint16) { }
    bool CheckOneGameEvent(uint16 entry) const;
    uint32 NextCheck(uint16 entry) const;
    bool StartEvent(uint16 eventId, bool overwrite = false);
    void StopEvent(uint16 eventId, bool overwrite = false);
    uint32 Update();
};
inline GameEventMgr EventMgr;
inline GameEventMgr* sGameEventMgr = &EventMgr;

struct World
{
    bool settings = true;
    int64 nextEvents = 0;
    bool getBoolConfig(int) const { return settings; }
    void ForceGameEventUpdate() { nextEvents = Now.count() + EventMgr.Update() / IN_MILLISECONDS; }
};
inline World TheWorld;
inline World* sWorld = &TheWorld;
struct ConfigMgr { std::map<std::string, bool> set; template<typename T> T GetOption(std::string const& name, T standard) { return set.contains(name) ? set[name] : standard; } };
inline ConfigMgr Settings;
inline ConfigMgr* sConfigMgr = &Settings;

// ---- quests and conditions ------------------------------------------------------------------------------------------
struct Condition { int ConditionType; uint32 ConditionValue1; bool NegativeCondition; };
struct ConditionMgr
{
    std::map<uint32, std::vector<Condition>> of;
    std::vector<Condition const*> GetConditionsForNotGroupedEntry(int, uint32 entry)
    {
        std::vector<Condition const*> out;
        for (Condition const& c : of[entry])
            out.push_back(&c);
        return out;
    }
};
inline ConditionMgr Conditions;
inline ConditionMgr* sConditionMgr = &Conditions;
class Quest
{
public:
    uint32 id = 0; int32 prev = 0; uint8 minLevel = 0; std::string title;
    int32 RequiredNpcOrGo[QUEST_OBJECTIVES_COUNT] = {};
    uint32 RequiredNpcOrGoCount[QUEST_OBJECTIVES_COUNT] = {};
    uint32 GetQuestId() const { return id; }
    int32 GetPrevQuestId() const { return prev; }
};
struct Position { float x = 0, y = 0, z = 0; };
enum TempSummonType { TEMPSUMMON_CORPSE_TIMED_DESPAWN = 6, TEMPSUMMON_MANUAL_DESPAWN = 8 };
struct TempSummonData { uint32 entry; Position pos; TempSummonType type; uint32 time; };
struct ObjectMgr
{
    std::map<uint32, std::unique_ptr<Quest>> own;
    std::map<uint32, Quest*> quests;
    std::map<std::pair<uint32, uint8>, std::vector<TempSummonData>> groups;
    std::map<uint32, uint32> health;                           // entry -> hit points
    std::map<uint32, Quest*> const& GetQuestTemplates() const { return quests; }
    Quest const* GetQuestTemplate(uint32 id) const { auto i = quests.find(id); return i == quests.end() ? nullptr : i->second; }
    std::vector<TempSummonData> const* GetSummonGroup(uint32 entry, int, uint8 group) const { auto i = groups.find({ entry, group }); return i == groups.end() ? nullptr : &i->second; }
};
inline ObjectMgr Objects;
inline ObjectMgr* sObjectMgr = &Objects;

// ---- everybody on the map -------------------------------------------------------------------------------------------
class ObjectGuid
{
public:
    static ObjectGuid const Empty;
    uint64 raw = 0;
    void Clear() { raw = 0; }
    auto operator<=>(ObjectGuid const&) const = default;
};
struct WorldObject
{
    ObjectGuid guid; Position at; uint32 phase = 1, zone = 7334; bool alive = true;
    ObjectGuid GetGUID() const { return guid; }
    float GetExactDist(Position const& p) const { return std::sqrt((at.x - p.x) * (at.x - p.x) + (at.y - p.y) * (at.y - p.y) + (at.z - p.z) * (at.z - p.z)); }
    bool IsWithinDist(WorldObject const* o, float d) const { return GetExactDist(o->at) < d; }
    bool InSamePhase(WorldObject const* o) const { return phase & o->phase; }
    uint32 GetZoneId() const { return zone; }
    bool IsAlive() const { return alive; }
};
struct Unit : WorldObject { };
struct PlayerSetting { uint32 value = 0; };
struct WorldSession { Player* player = nullptr; bool bot = false; bool IsBot() const { return bot; } LocaleConstant GetSessionDbLocaleIndex() const { return LOCALE_enUS; } };
struct QuestStatusData { QuestStatus Status = QUEST_STATUS_INCOMPLETE; uint32 have[QUEST_OBJECTIVES_COUNT] = {}; };

class Player : public Unit
{
public:
    uint8 level = 255; uint32 map = 1220; bool world = true, gm = false;
    std::map<uint32, QuestStatusData> log;
    std::set<uint32> rewarded;
    std::map<std::string, uint32> settings;
    WorldSession session;
    std::vector<std::string> heard;
    int looked = 0, taken = 0;                                  // settings asked for, marks taken away

    uint8 GetLevel() const { return level; }
    uint32 GetMapId() const { return map; }
    bool IsInWorld() const { return world; }
    bool IsGameMaster() const { return gm; }
    WorldSession* GetSession() { session.player = this; return &session; }
    bool IsQuestRewarded(uint32 id) const { return rewarded.contains(id); }
    PlayerSetting GetPlayerSetting(std::string const& source, uint32) { ++looked; return { settings[source] }; }
    void UpdatePlayerSetting(std::string const& source, uint32, uint32 value) { settings[source] = value; }
    void RemoveRewardedQuest(uint32 id, bool) { taken += int(rewarded.erase(id)); }
    QuestStatus GetQuestStatus(uint32 id) const { auto i = log.find(id); return i != log.end() ? i->second.Status : rewarded.contains(id) ? QUEST_STATUS_REWARDED : QUEST_STATUS_NONE; }
    bool CanTakeQuest(Quest const* q, bool)
    {
        bool met = true;
        for (Condition const& c : Conditions.of[q->id])
            met = met && EventMgr.IsActiveEvent(uint16(c.ConditionValue1)) != c.NegativeCondition;
        return met && level >= q->minLevel && GetQuestStatus(q->id) == QUEST_STATUS_NONE && (!q->prev || rewarded.contains(q->prev));
    }
    bool CanAddQuest(Quest const*, bool) const { return log.size() < MAX_QUEST_LOG_SIZE; }
    void AddQuestAndCheckCompletion(Quest const* q, void*)
    {
        log[q->id] = { };
        Hook<PlayerScript>(PLAYERHOOK_ON_PLAYER_QUEST_ACCEPT, [&](PlayerScript* s) { s->OnPlayerQuestAccept(this, q); });
    }
    void KilledMonsterCredit(uint32 entry)
    {
        for (auto& [id, s] : log)
        {
            Quest const* q = Objects.GetQuestTemplate(id);
            bool all = true;
            for (int k = 0; k < QUEST_OBJECTIVES_COUNT && s.Status == QUEST_STATUS_INCOMPLETE; ++k)
            {
                if (q->RequiredNpcOrGo[k] == int32(entry) && s.have[k] < q->RequiredNpcOrGoCount[k])
                    ++s.have[k];
                all = all && s.have[k] >= q->RequiredNpcOrGoCount[k];
            }
            if (all)
                s.Status = QUEST_STATUS_COMPLETE;
        }
    }
    void RewardQuest(Quest const* q)
    {
        log.erase(q->id);
        rewarded.insert(q->id);
        Hook<PlayerScript>(PLAYERHOOK_ON_PLAYER_COMPLETE_QUEST, [&](PlayerScript* s) { s->OnPlayerCompleteQuest(this, q); });
    }
};

enum EvadeReason { EVADE_REASON_OTHER };

struct CreatureAI
{
    Creature* const me;
    explicit CreatureAI(Creature* creature) : me(creature) { }
    virtual ~CreatureAI() = default;
    virtual void MoveInLineOfSight(Unit*) { }
    virtual void AttackStart(Unit* who);
    virtual void EnterEvadeMode(EvadeReason) { }
    virtual void JustSummoned(Creature*) { }
    virtual void UpdateAI(uint32) { }
    void Talk(uint8 group);
};
using ScriptedAI = CreatureAI;
inline void AttackUnit(Creature* who, WorldObject* whom);

class Map;
class Creature : public Unit
{
public:
    uint32 entry = 0, health = 100, maxHealth = 100; Map* map = nullptr; std::unique_ptr<CreatureAI> ai; bool evading = false, damageReset = false;
    ObjectGuid victim; int64 goes = 0, died = 0; TempSummonType type = TEMPSUMMON_MANUAL_DESPAWN; uint32 corpse = 0;
    uint32 GetEntry() const { return entry; }
    Map* GetMap() const { return map; }
    CreatureAI* AI() const { return ai.get(); }
    uint32 GetMaxHealth() const { return maxHealth; }
    void SetMaxHealth(uint32 v) { maxHealth = v; }
    void SetFullHealth() { health = maxHealth; }
    float GetHealthPct() const { return 100.0f * float(health) / float(maxHealth); }
    void ResetPlayerDamageReq() { damageReset = true; }
    bool IsInEvadeMode() const { return evading; }
    void* GetVictim() const { return victim.raw ? const_cast<Creature*>(this) : nullptr; }
    void DespawnOrUnsummon(Milliseconds in = 0ms) { goes = Now.count() + in.count() / 1000 + (in.count() ? 0 : -1); }
    void SummonCreatureGroup(uint8 group, std::list<class TempSummon*>* list);
};
class TempSummon : public Creature { };

class Map
{
public:
    std::vector<Player*> players;
    std::map<ObjectGuid, std::unique_ptr<TempSummon>> creatures;
    uint64 next = 1000;
    void DoForAllPlayers(std::function<void(Player*)> const& f) { for (Player* p : players) if (p->world && p->map == 1220) f(p); }
    Creature* GetCreature(ObjectGuid guid) { auto i = creatures.find(guid); return i == creatures.end() || (i->second->goes && i->second->goes < Now.count()) ? nullptr : i->second.get(); }
    TempSummon* Add(uint32 entry, Position at, uint32 phase)
    {
        auto c = std::make_unique<TempSummon>();
        TempSummon* const out = c.get();
        c->guid.raw = ++next, c->entry = entry, c->at = at, c->phase = phase, c->map = this, c->ai = std::make_unique<CreatureAI>(out);
        c->health = c->maxHealth = Objects.health[entry];
        creatures[c->guid] = std::move(c);
        return out;
    }
    void Clear()
    {
        std::erase_if(creatures, [](auto const& i)
        {
            Creature const& c = *i.second;
            return (c.goes && c.goes < Now.count()) || (!c.alive && c.type == TEMPSUMMON_CORPSE_TIMED_DESPAWN && c.died + c.corpse / 1000 <= Now.count());
        });
    }
};
inline Map Isles;
struct MapMgr { Map* FindBaseNonInstanceMap(uint32) { return &Isles; } };
inline MapMgr Maps;
inline MapMgr* sMapMgr = &Maps;

inline void Creature::SummonCreatureGroup(uint8 group, std::list<TempSummon*>* list)
{
    if (auto const* data = Objects.GetSummonGroup(entry, 0, group))
        for (TempSummonData const& d : *data)
        {
            TempSummon* s = map->Add(d.entry, d.pos, phase);
            s->type = d.type, s->corpse = d.time;
            AI()->JustSummoned(s);
            list->push_back(s);
        }
}
inline void CreatureAI::AttackStart(Unit* who) { me->victim = who->guid; }

namespace ObjectAccessor
{
inline std::unordered_map<uint64, Player*> All;
inline std::unordered_map<uint64, Player*> const& GetPlayers() { return All; }
inline Creature* GetCreature(WorldObject const&, ObjectGuid guid) { return Isles.GetCreature(guid); }
}
template<typename T> struct HashMapHolder { static std::shared_mutex* GetLock() { static std::shared_mutex lock; return &lock; } };

struct ChatHandler
{
    Player* to;
    explicit ChatHandler(WorldSession* s) : to(s->player) { }
    void SendNotification(std::string_view) { }
    void SendSysMessage(std::string_view text) { to->heard.emplace_back(text); }
};
struct CreatureTextMgr
{
    std::map<std::pair<uint32, uint8>, std::string> text;
    std::string GetLocalizedChatString(uint32 entry, uint8, uint8 group, uint32, LocaleConstant) const { return text.at({ entry, group }); }
};
inline CreatureTextMgr Texts_;
inline CreatureTextMgr* sCreatureTextMgr = &Texts_;
inline std::vector<std::string> Said;
inline void CreatureAI::Talk(uint8 group) { Said.push_back(Texts_.text.at({ me->entry, group })); }

inline std::map<std::string, std::function<std::unique_ptr<CreatureAI>(Creature*)>> AIs;
#define RegisterCreatureAI(name) AIs[#name] = [](Creature* c) -> std::unique_ptr<CreatureAI> { return std::make_unique<name>(c); }
