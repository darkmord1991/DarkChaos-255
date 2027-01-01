/*
 * Isle of Thunder (map 1126): the instance script and the ways in.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (instance_isle_of_thunder.cpp of src/server/scripts/Pandaria/Scenarios/IsleOfThunder at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_isle_of_thunder_story     map 1126
 *
 * Lady Jaina Proudmoore and Lor'themar Theron on the open island (map 1064) offer the five stories to their factions,
 * see AddScenarioGuide. The stories themselves are in the files isle_of_thunder_*_dc.cpp.
 */

#include "InstanceMapScript.h"
#include "Map.h"
#include "ScriptMgr.h"
#include "isle_of_thunder_story_dc.h"

using namespace IsleOfThunder;

namespace
{
uint32 const NPC_JAINA_OUTSIDE = 67992;
uint32 const NPC_LORTHEMAR_OUTSIDE = 67990;
uint32 const MapIsleOfThunder = 1064;
uint8 const StoryLevel = 230;

struct StoryWay
{
    uint32 Story;
    char const* OfferAlliance;
    Position InsideAlliance;
    char const* OfferHorde;
    Position InsideHorde;
};

StoryWay const StoryWays[] =
{
    { STORY_ASSAULT,
        "Take us to Shaol'mara. (Scenario \"The Assault on Shaol'mara\", 1 to 3 players)",
        { 6509.0f, 5494.0f, 9.5f, 4.2f },
        "Take us to Zeb'tula. (Scenario \"The Assault on Zeb'tula\", 1 to 3 players)",
        { 6743.0f, 5825.0f, 10.9f, 1.3f } },
    { STORY_WALL,
        "Take us to the wall. (Scenario \"Tear Down This Wall!\", 1 to 3 players)",
        { 6515.0f, 5765.0f, 28.6f, 5.1f },
        "Take us to the wall. (Scenario \"Tear Down This Wall!\", 1 to 3 players)",
        { 6515.0f, 5765.0f, 28.6f, 5.1f } },
    { STORY_MINE,
        "Take us to the Lightning Vein Mine. (Scenario \"To the Skies!\", 1 to 3 players)",
        { 7428.0f, 5628.0f, 50.0f, 1.3f },
        "Take us to the Lightning Vein Mine. (Scenario \"To the Skies!\", 1 to 3 players)",
        { 7428.0f, 5628.0f, 50.0f, 1.3f } },
    { STORY_HARBOUR,
        "Take us to the ship in Stormsea Landing. (Scenario \"A Bold Idea\", 1 to 3 players)",
        { 6902.0f, 4802.0f, 28.4f, 2.0f },
        "Take us to the ship in Stormsea Landing. (Scenario \"Decisive Action\", 1 to 3 players)",
        { 6902.0f, 4802.0f, 28.4f, 2.0f } },
    { STORY_SHAN_BU,
        "Take us to the Thunder King's palace. (Scenario \"The Fall of Shan Bu\", 1 to 3 players)",
        { 6934.0f, 5211.0f, 66.4f, 0.83f },
        "Take us to the Thunder King's palace. (Scenario \"The Fall of Shan Bu\", 1 to 3 players)",
        { 7067.0f, 5345.0f, 66.6f, 3.97f } }
};

Position const BesideJaina = { 6157.7f, 5044.0f, 37.8f, 4.6f };
Position const BesideLorthemar = { 7170.6f, 6306.3f, 13.12f, 2.34f };
}

class instance_isle_of_thunder_story : public InstanceMapScript
{
public:
    instance_isle_of_thunder_story() : InstanceMapScript(IOTScriptName, MapIsleOfThunderStory) { }

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new StoryInstance(map);
    }
};

void AddSC_instance_isle_of_thunder_story()
{
    new instance_isle_of_thunder_story();

    for (StoryWay const& way : StoryWays)
    {
        DCPandaria::AddScenarioGuide({ NPC_JAINA_OUTSIDE, MapIsleOfThunderStory, StoryLevel, way.OfferAlliance,
            way.InsideAlliance, WorldLocation(MapIsleOfThunder, BesideJaina), TEAM_ALLIANCE,
            GetChapterOf(way.Story, false) });
        DCPandaria::AddScenarioGuide({ NPC_LORTHEMAR_OUTSIDE, MapIsleOfThunderStory, StoryLevel, way.OfferHorde,
            way.InsideHorde, WorldLocation(MapIsleOfThunder, BesideLorthemar), TEAM_HORDE,
            GetChapterOf(way.Story, true) });
    }
}
