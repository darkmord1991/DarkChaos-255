/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license
 * Copyright (C) 2025+ DarkChaos-255 Custom Scripts
 *
 * In-process gameplay scenario harness (.dca test ...), version 1.
 *
 * A run loads a JSON scenario, brings characters of ONE configured lab account
 * into the world (headless sessions built the way mod-playerbots builds them, or
 * a lab character that is already online with a client), puts them in a private
 * phase, executes the steps and writes a JSON report. Off unless
 * DC.GameplayTest.Enable = 1. Apps side: apps/gameplay-test/ (runner + README).
 *
 * Threading: every entry point here runs on the world thread - the command
 * handlers (chat commands are PROCESS_THREADUNSAFE, console/SOAP commands go
 * through World::ProcessCliCommands) and WorldScript::OnUpdate/OnShutdown. The
 * world thread only does this work outside MapMgr::Update, while the map
 * workers are parked, so touching players, creatures and maps from here is the
 * same as any GM command doing it. No locks; nothing here may be called from a
 * map thread. Nothing stores a Player/Creature pointer across ticks: actors and
 * spawns are kept as guids and resolved every time.
 */

#ifndef DC_GAMEPLAY_TEST_RUNNER_H
#define DC_GAMEPLAY_TEST_RUNNER_H

#include "AsyncCallbackProcessor.h"
#include "DatabaseEnvFwd.h"
#include "GameplayTestJson.h"
#include "LogCommon.h"
#include "ObjectGuid.h"
#include "QueryCallback.h"
#include <atomic>
#include <chrono>
#include <ctime>
#include <deque>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <string_view>
#include <vector>

class Creature;
class GameObject;
class Player;
class Unit;
class WorldObject;
class WorldSession;

namespace DC::GameplayTest
{
    // Spawn "scale_stats": the level the next SelectLevel of this creature takes. Set and cleared around
    // Creature::UpdateEntry on the world thread; read by the OnBeforeCreatureSelectLevel hook in dc_gameplay_test.cpp.
    void SetSpawnLevelOverride(Creature const* creature, uint8 level);
    bool FindSpawnLevelOverride(Creature const* creature, uint8& level);

    constexpr char const* LOG_CATEGORY = "scripts.dc.test";
    // What a scenario's `log` steps write to. Unlike LOG_CATEGORY it is captured with the server's lines, so a
    // scenario's markers show between them in the report.
    constexpr char const* LOG_MARK_CATEGORY = "scripts.dc.test.mark";

    // Player::SetPhaseLayer id owned by the harness. DC systems use ids 1-5
    // (DC/CrossSystem/PhaseLayers.h); 100 stays clear of that range.
    constexpr uint32 PHASE_LAYER_GAMEPLAY_TEST = 100;

    // "<actor>.pet" stands for the pet that actor has out. A dot is no part of an identifier.
    constexpr std::string_view PET_REFERENCE = ".pet";

    // "<actor>.lured" is the beast that came to the lure of this hunter's quest (go_dc_pet_lure)
    constexpr std::string_view LURED_REFERENCE = ".lured";

    constexpr uint32 SCENARIO_SCHEMA = 1;
    constexpr uint32 REPORT_SCHEMA = 1;
    constexpr uint32 MAX_STEPS = 500;
    constexpr uint32 MAX_HISTORY = 10;

    struct Config
    {
        bool enabled = false;
        std::string account;
        std::string scenarioDir;
        std::string outputDir;
        uint32 phaseMask = 0x80000000;
        uint32 maxRunMs = 600000;
        uint32 maxActors = 5;
        uint32 maxSpawns = 50;
        bool allowCreateCharacters = true;
        bool allowDestructive = false;
        bool logCapture = true;
        uint32 logReportLines = 200;

        // Read on every command: sConfigMgr lookups are cheap and commands are rare.
        static Config Load();
    };

    // "fatal", "error", "warn", "info" or "debug" to the core's LogLevel number (1-5), and back.
    bool ParseLogLevel(std::string const& name, uint8& level);
    char const* LogLevelName(uint8 level);

    // The severity a run of this scenario captures ("log_capture", default "error"): a LogLevel number, or 0
    // when the scenario or DC.GameplayTest.LogCapture turns the capture off. The scenario must be valid.
    uint8 ScenarioLogLevel(JsonValue const& scenario, Config const& config);

    // Where a captured line fell in the run: one of these, or the index of the step that was current.
    constexpr int32 LOG_STAGE_SETUP = -1;
    constexpr int32 LOG_STAGE_CLEANUP = -2;

    struct CapturedLine
    {
        uint64 ms = 0;                          // since run start
        int32 stage = LOG_STAGE_SETUP;
        uint8 level = 0;                        // LogLevel
        std::string category;
        std::string text;
    };

    // The server's own log lines during a run (core hook: common/Logging/LogObserver.h). The observer runs on
    // whichever thread logs, so everything here that it touches is atomic or under _lock; Begin, End and SetStage
    // are called from the world thread only. The harness's own lines (LOG_CATEGORY) are left out: the report has
    // them as steps already. A scenario's `log` markers (LOG_MARK_CATEGORY) are kept.
    class LogCapture
    {
    public:
        struct Tally
        {
            uint32 matched = 0;
            uint32 dropped = 0;                 // lines past the limit: seen, counted, not kept
        };

        static LogCapture& Instance();

        // level: the least severe LogLevel kept. Begin forgets what an earlier run captured.
        void Begin(uint8 level, std::chrono::steady_clock::time_point origin);
        // Stops capturing; the lines stay readable until the next Begin.
        void End();
        void SetStage(int32 stage) { _stage.store(stage, std::memory_order_relaxed); }

        // Kept lines of this severity or worse. category: that category or one below it ("sql" covers
        // "sql.sql"). text and mention: substrings. Empty filters match everything.
        [[nodiscard]] Tally Count(uint8 severity, std::string_view category, std::string_view text,
            std::string_view mention) const;
        [[nodiscard]] std::vector<CapturedLine> Lines() const;

    private:
        LogCapture() = default;

        static void Observe(LogLevel level, std::string_view type, std::string_view text);

        mutable std::mutex _lock;
        std::vector<CapturedLine> _lines;       // under _lock
        uint32 _dropped = 0;                    // under _lock
        bool _active = false;                   // under _lock
        std::chrono::steady_clock::time_point _origin; // under _lock
        std::atomic<uint8> _level{0};           // 0: nothing is captured
        std::atomic<int32> _stage{LOG_STAGE_SETUP};
    };

    struct Value
    {
        enum class Kind : uint8
        {
            None,
            Number,
            Text
        };

        Kind kind = Kind::None;
        double number = 0.0;
        std::string text;

        static Value Number(double v);
        static Value Text(std::string v);
        [[nodiscard]] JsonValue ToJson() const;
        [[nodiscard]] std::string ToString() const;
    };

    enum class Eval : uint8
    {
        Ok,
        Pending,        // not known yet (cold cache, unit mid-teleport): retry
        Error           // bad spec: never retried
    };

    struct MetricResult
    {
        Eval status = Eval::Error;
        Value value;
        std::string detail;     // error text, or extra context (e.g. an activation refusal)
    };

    enum class Outcome : uint8
    {
        Running,
        Pass,
        Fail,
        Error
    };

    enum class RunState : uint8
    {
        Preparing,
        Running,
        CleaningUp,
        Finished
    };

    enum class SessionMode : uint8
    {
        Auto,
        Headless,
        Online
    };

    enum class ActorStage : uint8
    {
        Resolve,
        AwaitFlush,
        LoggingIn,
        Normalize,
        Arriving,
        Ready,
        Failed
    };

    struct Location
    {
        uint32 mapId = 0;
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
        float o = 0.0f;
    };

    struct SkillSnapshot
    {
        uint16 step = 0;
        uint16 value = 0;                       // 0: the actor did not have the skill
        uint16 max = 0;
    };

    struct ActorState
    {
        std::string id;
        std::string name;
        JsonValue def;
        SessionMode mode = SessionMode::Auto;
        ObjectGuid guid;
        WorldSession* session = nullptr;    // owned (created by the run) when headless
        bool headless = false;
        bool created = false;
        ActorStage stage = ActorStage::Resolve;
        bool loginCallbackDone = false;
        bool flushProbeInFlight = false;
        bool flushLanded = false;
        uint64 nextFlushProbeMs = 0;
        uint64 flushDeadlineMs = 0;
        bool teleportIssued = false;
        uint64 stageStartMs = 0;
        std::string failure;

        // What cleanup puts back.
        bool captured = false;
        uint8 originalLevel = 0;
        uint32 originalMoney = 0;
        uint32 originalXp = 0;                  // put back with the level (restore_level)
        float originalRestBonus = 0.0f;
        bool restBonusTouched = false;          // set_rest_bonus ran: cleanup puts the rested XP pool back
        bool originalNoXpGain = false;          // PLAYER_FLAGS_NO_XP_GAIN; reaching the max level sets it
        Location originalLocation;
        bool prestigeTouched = false;
        uint32 originalPrestige = 0;
        std::map<uint32, uint32> addedItems;    // entry -> count the run added
        std::set<uint32> learnedSpells;         // learned by the run, unknown before
        std::set<uint32> unlearnedSpells;       // known before, unlearned by the run
        std::map<uint16, SkillSnapshot> originalSkills; // skills set_skill or a learned skill spell changed
        std::set<uint32> addedAuras;            // auras the run put on this actor
        std::set<uint32> addedQuests;           // quests the run added, completed or rewarded
        std::vector<std::pair<uint8, ObjectGuid>> displacedItems; // worn pieces unequip/equip moved to the bags
        std::vector<uint32> originalTitles;     // PLAYER__FIELD_KNOWN_TITLES words: titles the run grants go again
        std::set<uint32> originalMails;         // mail ids held at capture: cleanup deletes the run's letters
        bool mailTouched = false;               // an order step or clear_mail ran on this actor
        bool petsTouched = false;               // pet_create ran: cleanup deletes the actor's pets
        bool ordersTouched = false;             // an order step ran: cleanup discards the actor's open orders
    };

    struct SpawnRecord
    {
        std::string id;
        bool gameObject = false;
        uint32 entry = 0;
        ObjectGuid guid;
        uint32 mapId = 0;
        uint32 instanceId = 0;
        bool found = false;                     // stands in the world anyway ("find"): the run never removes it
    };

    struct StepRecord
    {
        uint32 index = 0;
        std::string action;
        std::string label;
        std::string result = "pending";     // pending, pass, fail, error, skipped
        uint64 startedMs = 0;               // since run start
        uint64 durationMs = 0;
        JsonValue values = JsonValue::MakeObject();
        std::string message;
    };

    // Per-step scratch, reset before each step.
    struct StepScratch
    {
        bool started = false;
        uint64 startMs = 0;
        uint64 deadlineMs = 0;
        bool issued = false;
        Location destination;
        uint32 attempts = 0;
        uint64 nextAttemptMs = 0;
    };

    constexpr uint32 MAX_FIGHT_BOSS_IDS = 64;   // InstanceScript boss ids the fight step looks at
    constexpr uint32 FIGHT_STAGE_MS = 15000;    // default length of a health step
    constexpr uint32 FIGHT_FIND_MS = 3000;      // for the grid around a fresh arrival
    constexpr uint32 FIGHT_SAMPLE_MS = 500;     // auras and attackers of the actor
    constexpr uint32 FIGHT_CLOSED_MS = 30000;   // extra time while nothing can be attacked
    constexpr uint32 FIGHT_IDLE_MS = 5000;      // nobody in combat for this long: the fight is over
    constexpr uint32 FIGHT_END_MS = 4000;       // after the last blow

    // What the fight step saw so far.
    struct FightState
    {
        std::vector<ObjectGuid> targets;
        std::map<ObjectGuid, uint32> lastCast;
        std::map<uint32, uint32> casts;         // spell -> times seen
        std::map<uint32, uint32> auras;         // spell on the actor -> samples
        std::map<uint32, uint32> attackers;     // creature entry -> samples
        uint64 damage = 0;
        uint64 stageStartMs = 0;
        uint64 nextSampleMs = 0;
        uint64 idleSinceMs = 0;
        uint32 largestTick = 0;
        uint32 deaths = 0;
        uint32 evades = 0;
        uint32 refused = 0;                     // health steps a script did not let through
        uint32 closed = 0;                      // targets that could not be attacked at the start
        std::size_t stage = 0;
        bool evading = false;
    };

    struct CleanupPolicy
    {
        bool removeItems = true;
        bool removeAuras = true;
        bool removeQuests = true;
        bool restoreSpells = true;
        bool restoreLevel = false;
        bool restoreMoney = true;
        bool restorePrestige = true;
        bool restoreEquipment = true;       // pieces unequip/equip moved to the bags go back on
        bool restorePosition = true;        // online: back where they were; headless: parked at the run location
    };

    struct Run
    {
        Config config;
        std::string runId;
        std::string file;
        std::string path;
        std::string name;
        JsonValue scenario;
        ObjectGuid issuer;
        uint32 accountId = 0;
        std::string accountName;

        RunState state = RunState::Preparing;
        std::chrono::steady_clock::time_point started;
        std::time_t startedWall = 0;
        uint64 setupDoneMs = 0;
        uint64 stepsDoneMs = 0;
        uint32 timeoutMs = 0;
        uint32 setupTimeoutMs = 0;
        bool stopOnFailure = true;
        bool destructive = false;
        Location location;
        CleanupPolicy cleanup;

        std::vector<ActorState> actors;
        std::vector<SpawnRecord> spawns;
        std::vector<StepRecord> steps;
        std::size_t current = 0;
        StepScratch scratch;
        std::map<std::string, Value> vars;

        JsonValue cleanupLog = JsonValue::MakeArray();
        JsonValue warnings = JsonValue::MakeArray();
        std::string result;             // pass, fail, error, aborted
        std::string error;
        bool abortRequested = false;
        std::string abortReason;
        uint32 cleanupStage = 0;
        uint64 cleanupStageMs = 0;
        std::string reportPath;
        bool phaseWarned = false;
        bool worldPhase = false;        // world_phase: the actors are in the world's phase for now
        FightState fight;

        uint8 logLevel = 0;             // LogLevel the run captures, 0: capture off
        JsonValue logReport;            // the report's "log" object, built once the capture ended
        uint32 logLines = 0;
        uint32 logActorLines = 0;       // captured lines that name one of the run's characters

        QueryCallbackProcessor queries;

        [[nodiscard]] uint64 NowMs() const;
    };

    struct RunSummary
    {
        std::string runId;
        std::string name;
        std::string result;
        std::string error;
        std::string reportPath;
        uint32 passed = 0;
        uint32 failed = 0;
        uint32 errors = 0;
        uint32 skipped = 0;
        uint64 durationMs = 0;
        bool logCaptured = false;
        uint32 logLines = 0;
        uint32 logActorLines = 0;
        std::vector<std::string> stepLines;
    };

    // Scenario validation shared by `.dca test validate` and `.dca test run`.
    bool ValidateScenario(JsonValue const& scenario, Config const& config, std::string& error);

    // The core's `.quest remove` sequence, shared by the quest_remove step and cleanup.
    void RemoveQuestFromPlayer(Player* player, uint32 questId);

    // Deletes the player's letters (items and money with them) as the mailbox's delete button does, except the ids
    // in keep; the database follows at the player's next save. Shared by the clear_mail step and cleanup.
    uint32 DeleteMail(Player* player, std::set<uint32> const& keep);

    // The mail ids the player holds now (not deleted).
    std::set<uint32> MailIds(Player const* player);

    // Deletes every pet of a lab character: the one that is out, the one it can call and those in the stable. For
    // headless actors only. Shared by the pet_create step and cleanup.
    uint32 DeletePets(Player* player);

    class Runner
    {
    public:
        static Runner& Instance();

        bool Validate(Config const& config, std::string const& file, std::string& outName, uint32& outSteps,
            std::string& error) const;
        bool Start(Config const& config, std::string const& file, ObjectGuid issuer, std::string& outRunId,
            std::string& error);
        bool Abort(std::string const& reason);
        [[nodiscard]] bool IsActive() const { return _run != nullptr; }
        // True while the active run drives this character through a headless session.
        [[nodiscard]] bool HoldsHeadless(ObjectGuid guid) const;
        [[nodiscard]] std::vector<std::string> Status(std::string const& runId) const;
        [[nodiscard]] std::vector<std::string> ListScenarios(Config const& config, std::string& error) const;

        void Update();
        void Shutdown();

    private:
        Runner() = default;

        // Lifecycle (GameplayTestRunner.cpp)
        bool LoadScenario(Config const& config, std::string const& file, JsonValue& out, std::string& path,
            std::string& error) const;
        void UpdatePreparing(Run& run);
        void UpdateRunning(Run& run);
        void UpdateCleanup(Run& run);
        void AdvanceActor(Run& run, std::size_t index);
        bool CreateCharacter(Run& run, ActorState& actor, std::string& error);
        void IssueLogin(Run& run, std::size_t index);
        void NormalizeActor(Run& run, ActorState& actor, Player* player);
        void PumpHeadless(ActorState& actor);
        void EnforcePhase(Run& run, Player* player);
        void CleanupWorldState(Run& run);
        void LogoutActors(Run& run);
        void RestoreDisplacedItem(Run& run, ActorState const& actor, Player* player, uint8 slot, ObjectGuid itemGuid);
        void Finish(Run& run);
        void CollectLog(Run& run);
        void WriteReport(Run& run);
        void Fail(Run& run, std::string const& error);
        void CleanupNote(Run& run, std::string const& what, bool ok, std::string const& detail = {});
        static std::string StepLine(StepRecord const& record);

        // References (GameplayTestRunner.cpp)
        ActorState* FindActor(Run& run, std::string const& id);
        SpawnRecord* FindSpawn(Run& run, std::string const& id);
        Player* ActorPlayer(ActorState const& actor) const;
        Player* ResolvePlayer(Run& run, std::string const& ref);
        Unit* ResolveUnit(Run& run, std::string const& ref);
        GameObject* ResolveGameObject(Run& run, std::string const& ref);
        WorldObject* ResolveObject(Run& run, std::string const& ref);
        std::string DefaultActorId(Run const& run) const;

        // Steps and metrics (GameplayTestSteps.cpp)
        Outcome ExecuteStep(Run& run, JsonValue const& step, StepRecord& record);
        MetricResult EvaluateMetric(Run& run, JsonValue const& spec);
        MetricResult LogCountMetric(Run& run, JsonValue const& spec);
        Outcome EvaluateAssertion(Run& run, JsonValue const& spec, StepRecord& record, bool lastChance);

        Outcome StepTeleport(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepWorldPhase(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepSetDifficulty(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepClearInstances(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepFight(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepSetLevel(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepLearn(Run& run, JsonValue const& step, StepRecord& record, bool learn);
        Outcome StepSetSkill(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepAddItem(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepRemoveItem(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepEquip(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepUnequip(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepSetRestBonus(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepSetXpGain(Run& run, JsonValue const& step, StepRecord& record);
        bool ApplyBaselines(Run& run, JsonValue const& spec, Value& value, StepRecord& record, std::string& error);
        Outcome StepCast(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepAddAura(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepRemoveAura(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepSpawn(Run& run, JsonValue const& step, StepRecord& record, bool gameObject);
        Outcome StepDespawn(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepKill(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepFind(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepTalk(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepUseObject(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepRevive(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepAcceptResurrect(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepSetHealth(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepSetPower(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepSetMoney(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepQuest(Run& run, JsonValue const& step, StepRecord& record, std::string const& action);
        Outcome StepItemUpgrade(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepPrestige(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepSkillUp(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepOrder(Run& run, JsonValue const& step, StepRecord& record, std::string const& action);
        Outcome StepForceMasterwork(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepForceKit(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepClearMail(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepResetAchievements(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepPetCreate(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepPetTame(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepPetDismiss(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepPetCall(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepPetAttack(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepPetStable(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepPetTraits(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepPetAutocast(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepPetFeed(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepShip(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepWait(Run& run, JsonValue const& step, StepRecord& record);
        Outcome StepSnapshot(Run& run, JsonValue const& step, StepRecord& record);

        std::unique_ptr<Run> _run;
        std::deque<RunSummary> _history;
        uint32 _runCounter = 0;
    };
}

#endif // DC_GAMEPLAY_TEST_RUNNER_H
