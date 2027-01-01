/*
 * Scenarios of Mists of Pandaria as short instances for one to three players: what all of them share.
 *
 * MoP has its own interface for scenarios (stages, criteria, bonus goals) and its own finder. This client has neither:
 *
 *   * Stages: a saved number in the instance. The client shows it in the frame of the world states (rows of
 *     WorldStateUI.dbc, one per stage) and as a boss emote in the middle of the screen when it changes.
 *   * Group size: the health of the enemies follows the number of players (playerbots count). MoP's scenarios are made
 *     for three without tank and healer.
 *   * Death: whoever is dead when no fight is going on gets up at the checkpoint. Nobody has to run or to release.
 *   * Waiting: a countdown starts what a player would have to click, because playerbots do not click.
 *   * Reward: MoP's own quest, made daily. The instance gives the credit to everybody who is there at the end.
 *   * Way to go: a flag on the map and the minimap (the points of interest of city guards), where a stage has places to
 *     find. Playerbots follow their group.
 *   * Way in and out: a gossip option of the quest giver, npc_dc_scenario_guide. The group's playerbots come along.
 *     A scenario tells its way in with AddScenarioGuide in its AddSC function.
 *   * Several stories on one map: chapters. The first one who enters a new copy brings the chapter with him.
 */

#ifndef DC_PANDARIA_SCENARIO_H
#define DC_PANDARIA_SCENARIO_H

#include "InstanceScript.h"
#include "Position.h"
#include "SharedDefines.h"
#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <vector>

class Creature;
class Map;
class Player;
class Unit;

namespace DCPandaria
{
// WorldState is the StateVariable of the stage's row in WorldStateUI.dbc: the client shows a row while it is not 0.
struct ScenarioStage
{
    uint32 WorldState;
    char const* Announcement;
};

uint32 const ScenarioMaxPlayers = 3;

// One way into a scenario and out again. A creature with several rows shows one gossip option for each.
struct ScenarioGuide
{
    uint32 Entry;                               // the creature with npc_dc_scenario_guide
    uint32 Map;
    uint8 MinLevel;
    char const* Offer;                          // the text of the option
    Position Inside;
    WorldLocation Outside;
    TeamId Team = TEAM_NEUTRAL;                 // TEAM_NEUTRAL: both factions
    uint32 Chapter = 0;                         // 1 to 255 on a map with several stories, see OnChapter
    bool IsForOne = false;                      // the playerbots of the group stay outside
};

// Call it at the start of the server (AddSC functions) only.
void AddScenarioGuide(ScenarioGuide const& guide);

// True for a playerbot: it neither clicks what it has to click nor walks out of what it has to walk out of.
bool IsBot(Unit const* unit);

// Takes the player and the playerbots of the group who stand near back to the quest giver of the scenario they are in.
void LeaveScenario(Player* player);

class ScenarioInstance : public InstanceScript
{
public:
    // The last entry of the stages is the finished scenario. questCredit is the creature the quest wants.
    ScenarioInstance(Map* map, std::vector<ScenarioStage> stages, uint32 questCredit, Position const& checkpoint);

    void Update(uint32 diff) override;
    void OnPlayerEnter(Player* player) override;
    void OnCreatureCreate(Creature* creature) override;
    void OnCreatureRemove(Creature* creature) override;
    void FillInitialWorldStates(WorldPackets::WorldState::InitWorldStates& packet) override;

    uint32 GetStage() const { return GetPersistentData(PERSISTENT_STAGE); }
    bool IsFinished() const { return GetStage() + 1 >= _stages.size(); }

    // The story of this copy on a map with several, 0 if nobody chose one
    uint32 GetChapter() const;

protected:
    enum ScenarioPersistentData
    {
        PERSISTENT_STAGE            = 0,
        PERSISTENT_SCENARIO_COUNT   = 1         // the first index a scenario can use for itself
    };

    void ReadSaveDataMore(std::istringstream& data) override;

    // Called once: when a saved copy is loaded, or in a new one when the first player enters (the creatures around the
    // entrance are there already). chapter is 0 when he came without a guide. The place to call SetStory, SetChapter
    // and to spawn the groups of the chapter (spawn_group with the manual flag).
    virtual void OnChapter(uint32 /*chapter*/) { }

    // Replaces what the constructor was given.
    void SetStory(std::vector<ScenarioStage> stages, uint32 questCredit, Position const& checkpoint);
    void SetChapter(uint32 chapter);

    // Moves the display to the stage and tells everybody. A scenario starts in stage 0.
    void StartStage(uint32 stage);

    // Shows the last stage and gives the quest credit to everybody who is here.
    void FinishScenario(bool withCredit = true);

    // Sends a world state and keeps it for players who come later. 0 hides its row.
    void ShowWorldState(uint32 worldState, uint32 value);

    // The big text in the middle of the screen
    void Announce(std::string_view text);

    // Puts a flag on every player's map at the nearest of the places. The client takes it away when he gets there.
    void ShowWay(std::vector<Position> const& places, std::string const& name);

    // Runs the action when the time is up. The world state shows the seconds. The time stands still while a player is
    // dead or nobody is there. A second call replaces the first.
    void StartCountdown(uint32 worldState, Seconds time, std::function<void()> action);
    void SkipCountdown();
    void StopCountdown();
    bool IsCountdownRunning() const { return bool(_countdownAction); }

    void SetCheckpoint(Position const& checkpoint) { _checkpoint = checkpoint; }

    // False keeps the dead on the ground. By default they get up when no encounter is in progress.
    virtual bool CanRevive() const { return !IsEncounterInProgress(); }

    // Health for the group's size. Hostile creatures get it by themselves, friendly ones that turn by this call.
    void AddGroupSizeHealth(Creature* creature);

    // A living player who is no game master, nullptr if there is none
    Player* GetAnyPlayer() const;
    bool IsEverybodyAlive() const;

private:
    void ShowStage();
    void TellChapter();
    void ReviveFallen();
    void UpdateGroupSizeHealth();
    void ApplyGroupSizeHealth(Creature* creature, float fullHealth) const;
    void UpdateCountdown(uint32 diff);

    std::vector<ScenarioStage> _stages;
    uint32 _questCredit;
    Position _checkpoint;
    bool _chapterTold;

    std::map<uint32, uint32> _worldStates;
    std::map<ObjectGuid, float> _fullHealth;    // the health a group of three meets
    std::map<ObjectGuid, Position> _shownWays;

    uint32 _checkTimer;
    uint32 _fallenTime;                         // how long somebody has been dead outside a fight

    std::function<void()> _countdownAction;
    uint32 _countdownWorldState;
    uint32 _countdownTime;
};
}

#endif
