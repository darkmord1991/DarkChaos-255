/*
 * Isle of Thunder (map 1126), story 4: Stormsea Landing (Decisive Action for the Horde, A Bold Idea for the Alliance).
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/Scenarios/IsleOfThunder at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_iot_halukal                creature 69482
 *   npc_iot_huseng                 creature 69483
 *   npc_iot_chains                 creature 70581
 *
 * Four stages, the same for both sides:
 *   The ship           Taoshi and the players clear the deck of the wingriders.
 *   Captain Halu'kal   He sleeps below decks. His drunken riders wake up one after the other.
 *   The harbour        From the ship through the docks and up the hill.
 *   Hu'seng            Shan Bu wakes the gatekeeper.
 *
 * DC deltas vs LoA:
 *   * MoP begins with a ride on a pterrorwing that drops smoke bombs, which playerbots cannot take. The story begins
 *     on the deck of the ship.
 *   * MoP goes through the ship and the docks by stealth. Here they are a fight: playerbots do not sneak.
 *   * Cease chains one player instead of all.
 */

#include "isle_of_thunder_story_dc.h"
#include "../pandaria_script_helpers.h"
#include "Creature.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "PassiveAI.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TemporarySummon.h"
#include <functional>
#include <memory>
#include <vector>

namespace IsleOfThunder
{
namespace
{
enum Stages
{
    STAGE_SHIP                  = 0,
    STAGE_CAPTAIN               = 1,
    STAGE_HARBOUR               = 2,
    STAGE_HUSENG                = 3
};

enum SpawnGroups
{
    GROUP_TAOSHI                = 112641,
    GROUP_WINGRIDERS            = 112642,
    GROUP_CAPTAIN               = 112643,
    GROUP_HARBOUR               = 112644,
    GROUP_HUSENG                = 112645
};

enum Creatures
{
    NPC_TAOSHI                  = 69544,
    NPC_CAPTAIN_HALUKAL         = 69482,
    NPC_DRUNKEN_WINGRIDER       = 70566,
    NPC_HUSENG                  = 69483,
    NPC_SHAN_BU                 = 69743,
    NPC_CHAINS                  = 70581,
    NPC_GATE_CREDIT             = 70211
};

enum Texts
{
    SAY_TAOSHI_SABOTAGE         = 0,
    SAY_TAOSHI_EASY_NOW         = 1,
    SAY_TAOSHI_SURPRISE         = 3,
    EMOTE_TAOSHI_CAPTAIN        = 4,
    SAY_TAOSHI_NOT_QUIET        = 5,
    SAY_TAOSHI_UP_THAT_HILL     = 6,
    SAY_TAOSHI_THROUGH_YOU      = 9,
    SAY_TAOSHI_WELL_FOUGHT      = 11,
    SAY_TAOSHI_LEGENDARY        = 12,

    SAY_HALUKAL_STOWAWAYS       = 0,
    SAY_HALUKAL_DONE_PLAYING    = 1,
    EMOTE_HALUKAL_HANGOVER      = 2,
    SAY_HALUKAL_DEATH           = 3,

    SAY_HUSENG_IT_SHALL_BE      = 0,
    SAY_HUSENG_ENOUGH_HIDING    = 1,
    SAY_HUSENG_NO_ESCAPE        = 2,
    EMOTE_HUSENG_AXE            = 3,
    SAY_HUSENG_FINISHED         = 4,
    EMOTE_HUSENG_DESIST         = 5,
    SAY_HUSENG_TRESPASSERS      = 6,
    SAY_HUSENG_MAJESTY          = 7,
    EMOTE_HUSENG_STORM          = 8,
    SAY_HUSENG_DEATH            = 9,

    SAY_SHAN_BU_AWAKEN          = 0
};

enum Spells
{
    SPELL_SLEEP                 = 55474,
    SPELL_WELL_FED              = 140410,
    SPELL_WALLOP                = 140398,
    SPELL_KEG_TOSS              = 140391,

    SPELL_ASLEEP                = 139538,
    SPELL_EMPOWER_AXE           = 140543,
    SPELL_DESIST                = 140531,
    SPELL_LIGHTNING_STORM       = 137301,
    SPELL_CEASE                 = 140519
};

// Spawns of the dump
uint32 const CourtyardGate = 537221;

Position const Checkpoint = { 6902.0f, 4802.0f, 28.4f, 2.0f };
Position const TaoshiStart = { 6904.5f, 4800.5f, 29.1f, 2.6f };

std::vector<Position> const WayOverDeck =
{
    { 6897.4f, 4810.8f, 23.6f }, { 6905.0f, 4821.0f, 23.4f }, { 6910.0f, 4841.0f, 22.4f }, { 6896.0f, 4850.0f, 22.5f },
    { 6887.0f, 4864.0f, 22.4f }, { 6874.0f, 4858.0f, 22.5f }, { 6868.0f, 4835.0f, 22.2f, 0.4f }
};

std::vector<Position> const WayBelowDecks =
{
    { 6878.1f, 4830.1f, 22.3f }, { 6887.4f, 4813.5f, 22.3f }, { 6886.4f, 4821.3f, 14.6f }, { 6875.2f, 4833.9f, 7.8f },
    { 6861.4f, 4847.8f, 7.8f }, { 6853.0f, 4860.0f, 7.8f, 2.2f }
};

std::vector<Position> const WayOffTheShip =
{
    { 6855.6f, 4882.7f, 7.8f }, { 6880.1f, 4869.7f, 7.8f }, { 6896.1f, 4873.6f, 8.6f }, { 6911.1f, 4884.0f, 8.0f },
    { 6939.1f, 4894.1f, 8.2f, 1.5f }
};

std::vector<Position> const WayUpTheHill =
{
    { 6943.7f, 4906.7f, 9.9f }, { 6914.2f, 4918.1f, 8.2f }, { 6901.9f, 4945.1f, 9.7f }, { 6897.0f, 4956.0f, 10.5f },
    { 6910.9f, 4973.5f, 11.6f }, { 6926.9f, 4998.1f, 11.8f }, { 6941.0f, 5024.0f, 12.3f }, { 6961.0f, 5045.0f, 17.4f },
    { 6950.0f, 5069.0f, 27.6f }, { 6942.3f, 5102.1f, 44.1f }, { 6934.0f, 5119.0f, 53.2f },
    { 6922.7f, 5147.7f, 57.1f, 1.5f }
};

std::vector<Position> const WayToGate = { { 6929.0f, 5168.0f, 61.4f }, { 6930.0f, 5181.0f, 64.9f, 2.0f } };

Position const HusengLands = { 6910.0f, 5209.0f, 66.2f, 5.4f };

// The beds of those who wake up while their captain fights
Position const Beds[] =
{
    { 6861.0f, 4883.0f, 7.8f, 4.0f },
    { 6845.0f, 4887.0f, 7.8f, 5.3f },
    { 6855.0f, 4899.0f, 7.8f, 4.6f }
};
}

class HarbourChapter : public StoryChapter
{
public:
    HarbourChapter(StoryInstance& story, bool isHorde)
        : StoryChapter(story, isHorde), _isTaoshiThere(false), _hasAnswered(false)
    {
    }

    void Open() override
    {
        _story.SetStory(
            {
                { WORLD_STATE_HARBOUR,      "Clear the deck of the wingriders!"                                 },
                { WORLD_STATE_HARBOUR + 1,  "Find Captain Halu'kal below decks and silence him!"                },
                { WORLD_STATE_HARBOUR + 2,  "Through the harbour and up the hill, to the gate of the courtyard!" },
                { WORLD_STATE_HARBOUR + 3,  "Defeat Hu'seng the Gatekeeper!"                                    },
                { WORLD_STATE_FINISHED,     "The gate of the courtyard is open!"                                }
            }, NPC_GATE_CREDIT, Checkpoint);

        for (uint32 group : { GROUP_TAOSHI, GROUP_WINGRIDERS, GROUP_CAPTAIN, GROUP_HARBOUR, GROUP_HUSENG })
            _story.SpawnGroup(group);
    }

    void OnStage(uint32 stage) override
    {
        _isTaoshiThere = false;
        switch (stage)
        {
            case STAGE_SHIP:
                PlaceTaoshi(TaoshiStart);
                _story.Say(
                    {
                        { 3s, NPC_TAOSHI, SAY_TAOSHI_SABOTAGE },
                        { 7s, NPC_TAOSHI, SAY_TAOSHI_EASY_NOW }
                    });
                _story.Schedule(13s, [this] { Lead(WayOverDeck, "The deck"); });
                break;
            case STAGE_CAPTAIN:
                _story.SetCheckpoint(WayOverDeck.back());
                PlaceTaoshi(WayOverDeck.back());
                _story.Talk(NPC_TAOSHI, SAY_TAOSHI_SURPRISE);
                _story.ShowWay({ WayBelowDecks.back() }, "Captain Halu'kal");
                _story.Schedule(5s, [this] { Walk(WayBelowDecks, [this] { WakeCaptain(); }); });
                break;
            case STAGE_HARBOUR:
                _story.SetCheckpoint(WayBelowDecks.back());
                PlaceTaoshi(WayBelowDecks.back());
                _story.Talk(NPC_TAOSHI, SAY_TAOSHI_NOT_QUIET);
                _story.ShowWay({ WayOffTheShip.back() }, "The harbour");
                Walk(WayOffTheShip, [this]
                {
                    _story.Talk(NPC_TAOSHI, SAY_TAOSHI_UP_THAT_HILL);
                    _story.SetCheckpoint(WayOffTheShip.back());
                    Lead(WayUpTheHill, "The hill");
                });
                break;
            case STAGE_HUSENG:
                _story.SetCheckpoint(WayUpTheHill.back());
                PlaceTaoshi(WayUpTheHill.back());
                Lead(WayToGate, "The gate");
                _story.Say(
                    {
                        { 5s, NPC_SHAN_BU, SAY_SHAN_BU_AWAKEN       },
                        { 7s, NPC_HUSENG,  SAY_HUSENG_IT_SHALL_BE   },
                        { 5s, NPC_HUSENG,  SAY_HUSENG_ENOUGH_HIDING }
                    });
                _story.Schedule(15s, [this] { HusengJumps(); });
                break;
            default:
                break;
        }
    }

    void OnLook(uint32 stage) override
    {
        switch (stage)
        {
            case STAGE_SHIP:
                if (IsBeaten(GROUP_WINGRIDERS) && _isTaoshiThere)
                    _story.Advance();
                break;
            case STAGE_CAPTAIN:
                if (IsBeaten(GROUP_CAPTAIN))
                    _story.Advance();
                break;
            case STAGE_HARBOUR:
                if (IsBeaten(GROUP_HARBOUR) && _isTaoshiThere)
                    _story.Advance();
                break;
            case STAGE_HUSENG:
                _story.ShowWorldState(WORLD_STATE_ENEMIES_LEFT, 0);
                if (!_hasAnswered && _story.GetBossState(DATA_LAST_BOSS) == IN_PROGRESS)
                {
                    _hasAnswered = true;
                    _story.Say({ { 4s, NPC_TAOSHI, SAY_TAOSHI_THROUGH_YOU } });
                }

                if (_story.GetBossState(DATA_LAST_BOSS) == DONE)
                {
                    _story.Complete();
                    _story.SetDoor(CourtyardGate, true);
                    _story.Say(
                        {
                            { 3s, NPC_TAOSHI, SAY_TAOSHI_WELL_FOUGHT },
                            { 8s, NPC_TAOSHI, SAY_TAOSHI_LEGENDARY   }
                        });
                }
                break;
            default:
                break;
        }
    }

private:
    bool IsBeaten(uint32 group)
    {
        return !_story.WatchGroup(group);
    }

    void PlaceTaoshi(Position const& where)
    {
        if (StoryPersonAI* taoshi = GetPersonAI(_story, NPC_TAOSHI))
            taoshi->Place(where);
    }

    void Walk(std::vector<Position> const& way, std::function<void()> const& then)
    {
        if (StoryPersonAI* taoshi = GetPersonAI(_story, NPC_TAOSHI))
            taoshi->Walk(way, true, then);
    }

    void Lead(std::vector<Position> const& way, char const* goal)
    {
        _story.ShowWay({ way.back() }, goal);
        Walk(way, [this] { _isTaoshiThere = true; });
    }

    void WakeCaptain()
    {
        _story.Say(
            {
                { 0ms,    NPC_TAOSHI,          EMOTE_TAOSHI_CAPTAIN     },
                { 2500ms, NPC_CAPTAIN_HALUKAL, SAY_HALUKAL_STOWAWAYS    },
                { 3s,     NPC_CAPTAIN_HALUKAL, SAY_HALUKAL_DONE_PLAYING }
            });
        _story.Schedule(6s, [this] { WakeUp(NPC_CAPTAIN_HALUKAL, SPELL_SLEEP); });
    }

    void WakeUp(uint32 entry, uint32 sleep)
    {
        Creature* sleeper = _story.GetPerson(entry);
        if (!sleeper)
            return;

        sleeper->RemoveAurasDueToSpell(sleep);
        SetWaiting(sleeper, false);
        _story.Attack(sleeper);
    }

    // Shan Bu leaves, the gatekeeper comes down from his pedestal.
    void HusengJumps()
    {
        if (Creature* shanBu = _story.GetPerson(NPC_SHAN_BU))
            shanBu->DespawnOrUnsummon();

        if (Creature* huseng = _story.GetPerson(NPC_HUSENG))
        {
            huseng->RemoveAurasDueToSpell(SPELL_ASLEEP);
            huseng->SetHomePosition(HusengLands);
            huseng->GetMotionMaster()->MoveJump(HusengLands, 18.0f, 8.0f);
        }

        _story.Schedule(3s, [this] { WakeUp(NPC_HUSENG, SPELL_ASLEEP); });
    }

    bool _isTaoshiThere;
    bool _hasAnswered;
};

std::unique_ptr<StoryChapter> CreateHarbourChapter(StoryInstance& story, bool isHorde)
{
    return std::make_unique<HarbourChapter>(story, isHorde);
}

// 69482 - Captain Halu'kal
struct npc_iot_halukal : public BossAI
{
    enum Events
    {
        EVENT_WELL_FED              = 1,
        EVENT_WALLOP,
        EVENT_KEG_TOSS
    };

    npc_iot_halukal(Creature* creature) : BossAI(creature, DATA_LIEUTENANT) { }

    void InitializeAI() override
    {
        BossAI::InitializeAI();
        SetWaiting(me, true);                           // the story wakes him
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        me->RemoveAurasDueToSpell(SPELL_SLEEP);
        events.ScheduleEvent(EVENT_KEG_TOSS, 3s);
        events.ScheduleEvent(EVENT_WALLOP, 6s);
        events.ScheduleEvent(EVENT_WELL_FED, 11s);
        ScheduleHealthCheckEvent({ 80, 55, 30 }, [this] { WakeRiders(); });
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_WELL_FED:
                DoCastSelf(SPELL_WELL_FED);
                events.ScheduleEvent(EVENT_WELL_FED, 22s);
                break;
            case EVENT_WALLOP:
                DoCastVictim(SPELL_WALLOP);
                events.ScheduleEvent(EVENT_WALLOP, 12s);
                break;
            case EVENT_KEG_TOSS:
                DoCastRandomTarget(SPELL_KEG_TOSS, 0, 40.0f);
                events.ScheduleEvent(EVENT_KEG_TOSS, 8s, 10s);
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_HALUKAL_DEATH);
        BossAI::JustDied(killer);
    }

private:
    void WakeRiders()
    {
        Creature* rider = nullptr;
        for (Position const& bed : Beds)
        {
            rider = me->SummonCreature(NPC_DRUNKEN_WINGRIDER, bed, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                10 * IN_MILLISECONDS);
            if (rider && me->GetVictim())
                rider->AI()->AttackStart(me->GetVictim());
        }

        if (rider)
            rider->AI()->Talk(0);
    }
};

// 69483 - Hu'seng the Gatekeeper
struct npc_iot_huseng : public BossAI
{
    enum Events
    {
        EVENT_EMPOWER_AXE           = 1,
        EVENT_CEASE,
        EVENT_DESIST,
        EVENT_STORM
    };

    npc_iot_huseng(Creature* creature) : BossAI(creature, DATA_LAST_BOSS) { }

    void InitializeAI() override
    {
        BossAI::InitializeAI();
        SetWaiting(me, true);                           // the story wakes him
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        me->RemoveAurasDueToSpell(SPELL_ASLEEP);        // back again after a defeat of the players
        Talk(SAY_HUSENG_NO_ESCAPE);
        events.ScheduleEvent(EVENT_EMPOWER_AXE, 6s);
        events.ScheduleEvent(EVENT_CEASE, 15s);
        ScheduleHealthCheckEvent(35, [this]
        {
            Talk(SAY_HUSENG_MAJESTY);
            Talk(EMOTE_HUSENG_STORM);
            events.ScheduleEvent(EVENT_STORM, 2s);
        });
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_EMPOWER_AXE:
                Talk(SAY_HUSENG_TRESPASSERS);
                Talk(EMOTE_HUSENG_AXE);
                DoCastSelf(SPELL_EMPOWER_AXE);
                events.ScheduleEvent(EVENT_EMPOWER_AXE, 26s);
                break;
            // One player is chained where he stands, and then everybody has to be out of reach.
            case EVENT_CEASE:
                Talk(SAY_HUSENG_FINISHED);
                Talk(EMOTE_HUSENG_DESIST);
                if (Unit* prisoner = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                    me->SummonCreature(NPC_CHAINS, *prisoner, TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, ChainsStay);
                events.ScheduleEvent(EVENT_DESIST, 1s);
                events.ScheduleEvent(EVENT_CEASE, 26s);
                break;
            case EVENT_DESIST:
                DoCastSelf(SPELL_DESIST);
                break;
            case EVENT_STORM:
                DoCastRandomTarget(SPELL_LIGHTNING_STORM, 0, 50.0f, true, true);
                events.ScheduleEvent(EVENT_STORM, 3s);
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_HUSENG_DEATH);
        BossAI::JustDied(killer);
    }

private:
    static uint32 const ChainsStay = 9 * IN_MILLISECONDS;
};

// 70581 - Chains. They hold the player on whom they have fallen until they break.
struct npc_iot_chains : public NullCreatureAI
{
    npc_iot_chains(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override
    {
        NullCreatureAI::InitializeAI();
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        if (Player* prisoner = me->SelectNearestPlayer(5.0f))
            DoCast(prisoner, SPELL_CEASE);
    }
};
}

void AddSC_isle_of_thunder_harbour()
{
    using namespace IsleOfThunder;

    RegisterIOTCreatureAI(npc_iot_halukal);
    RegisterIOTCreatureAI(npc_iot_huseng);
    RegisterIOTCreatureAI(npc_iot_chains);
}
