/*
 * Isle of Thunder: the five solo story scenarios of patch 5.2 on one map (1126). What their files share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/Scenarios/IsleOfThunder at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   isle_of_thunder_story_dc.cpp               the copy of the map, its people, the talking
 *   instance_isle_of_thunder_story_dc.cpp      the instance script and the ways in
 *   isle_of_thunder_assault_dc.cpp             story 1: the assault on Shaol'mara / Zeb'tula
 *   isle_of_thunder_wall_dc.cpp                story 2: Tear Down This Wall!
 *   isle_of_thunder_mine_dc.cpp                story 3: To the Skies!
 *   isle_of_thunder_harbour_dc.cpp             story 4: Stormsea Landing
 *   isle_of_thunder_shan_bu_dc.cpp             story 5: The Fall of Shan Bu
 *
 * A copy of the map tells one story for one faction: the chapter of the scenario frame is 2 x story - 1 for the
 * Alliance and 2 x story for the Horde. Its creatures are spawn groups (spawn_group, manual) that only this story
 * spawns. Each story is a StoryChapter: what happens at the start of a stage (also after a restart of the server in
 * the middle of one), and twice a second a look at whether the stage is done.
 */

#ifndef DEF_ISLE_OF_THUNDER_STORY_DC_H
#define DEF_ISLE_OF_THUNDER_STORY_DC_H

#include "CreatureAIImpl.h"
#include "EventMap.h"
#include "Position.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include "pandaria_scenario.h"
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

class GameObject;

namespace IsleOfThunder
{
#define IOTScriptName "instance_isle_of_thunder_story"
constexpr char const* DataHeader = "IOT";

uint32 const MapIsleOfThunderStory = 1126;

enum IOTStories
{
    STORY_ASSAULT               = 1,
    STORY_WALL                  = 2,
    STORY_MINE                  = 3,
    STORY_HARBOUR               = 4,
    STORY_SHAN_BU               = 5
};

constexpr uint32 GetChapterOf(uint32 story, bool isHorde)
{
    return story * 2 - (isHorde ? 0 : 1);
}

enum IOTDataTypes
{
    // Encounters: every story has one at its end, some have one on the way
    DATA_LAST_BOSS              = 0,
    DATA_LIEUTENANT             = 1,
    ENCOUNTER_COUNT             = 2,

    // Messages to the instance
    DATA_READY                  = 20            // set: a player says so. get: 1 while somebody waits for that
};

// Rows of WorldStateUI.dbc
enum IOTWorldStates
{
    WORLD_STATE_STARTS_IN       = 10000,        // seconds
    WORLD_STATE_ENEMIES_LEFT    = 10001,
    WORLD_STATE_FINISHED        = 10002,
    WORLD_STATE_SHAN_BU         = 10003,        // the first stage of the story, the others follow
    WORLD_STATE_ASSAULT         = 10008,
    WORLD_STATE_WALL            = 10012,
    WORLD_STATE_MINE            = 10016,
    WORLD_STATE_HARBOUR         = 10020
};

// The credit of the daily quest, whatever the story
uint32 const NPC_STORY_CREDIT = 873500;

// The dump's spawn ids moved up when the map was imported.
constexpr uint32 SpawnOf(uint32 dumpGuid)
{
    return dumpGuid + 3200000;
}

// One line of a conversation: how long after the one before, who, and the group in creature_text
struct StoryLine
{
    Milliseconds Delay;
    uint32 Speaker;
    uint8 Text;
};

// An enemy who comes when the story wants him. With a landing place he jumps down to it.
struct StoryEnemy
{
    uint32 Entry;
    Position From;
    Position Landing = { };
};

class StoryChapter;

class StoryInstance : public DCPandaria::ScenarioInstance
{
public:
    explicit StoryInstance(Map* map);
    ~StoryInstance() override;

    using ScenarioInstance::Announce;
    using ScenarioInstance::FinishScenario;
    using ScenarioInstance::GetAnyPlayer;
    using ScenarioInstance::IsCountdownRunning;
    using ScenarioInstance::SetCheckpoint;
    using ScenarioInstance::SetStory;
    using ScenarioInstance::ShowWorldState;
    using ScenarioInstance::SkipCountdown;
    using ScenarioInstance::StartCountdown;
    using ScenarioInstance::StopCountdown;

    void Update(uint32 diff) override;
    void OnPlayerEnter(Player* player) override;
    void OnCreatureCreate(Creature* creature) override;
    void OnGameObjectCreate(GameObject* go) override;
    uint32 GetData(uint32 type) const override;
    void SetData(uint32 type, uint32 data) override;

    // Starts the next stage and tells the story so.
    void Advance();

    // The story is over: the credits of its quest and of the daily.
    void Complete();

    // The one with this entry who came last. For people of whom there is one.
    Creature* GetPerson(uint32 entry) const;

    void Say(std::vector<StoryLine> const& lines);
    void Talk(uint32 speaker, uint8 text);

    // Runs only while a living player is there. A new stage keeps what is planned.
    void Schedule(Milliseconds time, std::function<void()> const& action);

    void SpawnGroup(uint32 groupId);

    // The enemies of the group who are still to be beaten, no matter whether their part of the map is loaded
    uint32 CountGroup(uint32 groupId) const;

    // The same, and shows the number. The flag on the map leads to the last ones.
    uint32 WatchGroup(uint32 groupId);

    // The flag on the map for the way ahead
    void ShowWay(std::vector<Position> const& places, std::string const& name);

    void SetDoor(uint32 dumpGuid, bool isOpen);

    // They come back into the fight by themselves after a defeat of the players.
    void SummonEnemies(std::vector<StoryEnemy> const& enemies);
    uint32 CountSummoned() const;

    // Somebody of the story comes to a place and stays there.
    void SummonPerson(uint32 entry, Position const& where);

    // Somebody shows himself, says a line and is gone. Nobody can fight him.
    void ShowSpeaker(uint32 entry, Position const& where, uint8 text, Milliseconds stay = 6s);

    void KillGroup(uint32 groupId);

    // An object of the story that is not there from the beginning
    ObjectGuid SummonObject(uint32 entry, Position const& where);
    void RemoveObject(ObjectGuid const& guid);

    // The nearest player starts the fight.
    void Attack(Creature* creature) const;

    bool IsPlayerNear(Position const& place, float range) const;

protected:
    void OnChapter(uint32 chapter) override;

private:
    void RouseSummoned();
    std::vector<Position> FindGroup(uint32 groupId) const;

    std::unique_ptr<StoryChapter> _chapter;
    std::unordered_map<uint32, ObjectGuid> _people;
    std::unordered_map<uint32, ObjectGuid> _objects;    // by spawn id
    std::vector<ObjectGuid> _summoned;
    std::vector<Position> _way;
    std::string _wayName;
    TaskScheduler _plans;
    bool _stagePending;
    uint32 _lookTimer;
    uint32 _rouseTimer;
};

class StoryChapter
{
public:
    StoryChapter(StoryInstance& story, bool isHorde) : _story(story), _isHorde(isHorde) { }
    virtual ~StoryChapter() = default;

    // Called once: SetStory and the creatures who are there from the beginning.
    virtual void Open() = 0;

    // A stage begins, or the first player is back in the middle of it after a restart of the server.
    virtual void OnStage(uint32 stage) = 0;

    // Twice a second while a living player is there: is the stage done?
    virtual void OnLook(uint32 stage) = 0;

protected:
    StoryInstance& _story;
    bool const _isHorde;
};

// Leaders, scouts and soldiers of the two sides and of the Shado-Pan. They cannot die, do next to no damage, and stay
// out of a fight until the story lets them in. Never let one into a boss fight: he would keep it going after the last
// player has fallen.
class StoryPersonAI : public ScriptedAI
{
public:
    explicit StoryPersonAI(Creature* creature);

    // Walks from point to point, waits for the players on the way, and is at home where the way ends.
    void Walk(std::vector<Position> const& way, bool isRunning = true, std::function<void()> const& then = nullptr);
    bool IsWalking() const { return _nextPoint < _way.size(); }

    // Is there at once.
    void Place(Position const& where);

    void SetFighting(bool isFighting);

    void InitializeAI() override;
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override;
    void AttackStart(Unit* target) override;
    void MovementInform(uint32 type, uint32 id) override;
    void JustEngagedWith(Unit* who) override;
    void EnterEvadeMode(EvadeReason why) override;
    void UpdateAI(uint32 diff) override;

private:
    bool CatchUp(StoryInstance const& story);
    void WalkOn();

    std::vector<Position> _way;
    std::function<void()> _then;
    std::size_t _nextPoint;
    bool _isRunning;
    bool _isFighting;
    bool _isUnderWay;
    uint32 _walkTimer;
    EventMap _events;
};

// An enemy who does one thing after the other, and hits in between
class StoryFighterAI : public ScriptedAI
{
public:
    explicit StoryFighterAI(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override { _events.Reset(); }
    void UpdateAI(uint32 diff) override;

protected:
    virtual void ExecuteEvent(uint32 eventId) = 0;

    // Somebody else than the one it is fighting, if there is anybody
    Unit* SomebodyElse(float range);

    EventMap _events;
};

// What a boss does besides hitting, for those who need no script of their own. The table is in the .cpp.
enum StoryTarget
{
    ON_VICTIM                   = 0,
    ON_SOMEBODY                 = 1,
    ON_SELF                     = 2
};

struct StoryAbility
{
    uint32 Entry;
    uint32 Spell;
    Milliseconds First;
    Milliseconds Again;
    StoryTarget Target;
    int8 Text = -1;                             // a group in creature_text, said with every cast
};

// Told to an enemy who waits for the story: he may be fought from now on.
int32 const ACTION_WAKE_UP = 1;

// Neither fights nor can be fought, by nobody
void SetWaiting(Creature* creature, bool isWaiting);

StoryPersonAI* GetPersonAI(StoryInstance const& story, uint32 entry);

std::unique_ptr<StoryChapter> CreateAssaultChapter(StoryInstance& story, bool isHorde);
std::unique_ptr<StoryChapter> CreateWallChapter(StoryInstance& story, bool isHorde);
std::unique_ptr<StoryChapter> CreateMineChapter(StoryInstance& story, bool isHorde);
std::unique_ptr<StoryChapter> CreateHarbourChapter(StoryInstance& story, bool isHorde);
std::unique_ptr<StoryChapter> CreateShanBuChapter(StoryInstance& story, bool isHorde);

template <class AI, class T>
inline AI* GetIOTAI(T* obj)
{
    return GetInstanceAI<AI>(obj, IOTScriptName);
}

#define RegisterIOTCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, IsleOfThunder::GetIOTAI)
}

#endif
