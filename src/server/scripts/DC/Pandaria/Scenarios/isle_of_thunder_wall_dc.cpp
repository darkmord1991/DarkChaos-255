/*
 * Isle of Thunder (map 1126), story 2: Tear Down This Wall!
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/Scenarios/IsleOfThunder at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_iot_alchukla               creature 69755
 *
 * Four stages:
 *   The explosives     They were lost on the way. The Zandalari who guard them have to go.
 *   The siege          The stoneshields in front of the wall, with the soldiers of the own side.
 *   The lower city     The scout lays the charge; behind the breach bloodguards, seers and stone sentries.
 *   The war-god        Al'chukla on his platform. He calls his bloodguard twice.
 *
 * DC deltas vs LoA:
 *   * The scout takes the explosives and lays the charge; nobody has to carry or to click anything.
 *   * MoP's wall is a destructible building that this client cannot show. Barricades close the breach instead.
 *   * Lightning Pole is a pool on the ground for eight seconds instead of an area trigger.
 */

#include "isle_of_thunder_story_dc.h"
#include "../pandaria_script_helpers.h"
#include "Creature.h"
#include "InstanceScript.h"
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
    STAGE_EXPLOSIVES            = 0,
    STAGE_SIEGE                 = 1,
    STAGE_LOWER_CITY            = 2,
    STAGE_WAR_GOD               = 3
};

enum SpawnGroups
{
    GROUP_ALLIANCE              = 112621,
    GROUP_HORDE                 = 112622,
    GROUP_THIEVES               = 112623,
    GROUP_SIEGE                 = 112624,
    GROUP_BARRICADE             = 112625,
    GROUP_LOWER_CITY            = 112626,
    GROUP_WAR_GOD               = 112627
};

enum Creatures
{
    NPC_VEREESA                 = 69949,
    NPC_JAINA                   = 70092,
    NPC_ELSIA                   = 69565,
    NPC_LORTHEMAR               = 70055,
    NPC_ALCHUKLA                = 69755,        // the credit of the quest too
    NPC_BARRICADE               = 69515,
    NPC_BLOODGUARD              = 873510
};

enum Objects
{
    GO_HEAVY_EXPLOSIVES         = 218377
};

enum Texts
{
    SAY_SCOUT_NO_EXPLOSIVES     = 0,
    SAY_SCOUT_GATHER            = 1,
    SAY_SCOUT_PLACED            = 2,
    SAY_SCOUT_THIS_WAY          = 3,
    SAY_SCOUT_THAT_TROLL        = 4,
    SAY_SCOUT_AT_THE_END        = 5,

    SAY_LEADER_STAND            = 0,
    SAY_LEADER_WALL_IS_DOWN     = 1,
    SAY_LEADER_BEATEN           = 2,
    SAY_LEADER_TO_SCOUT         = 3,
    SAY_LEADER_THANKS           = 4,
    SAY_LEADER_REGROUP          = 5,

    SAY_ALCHUKLA_CRUSH_THEM     = 0,
    SAY_ALCHUKLA_SPIRITS        = 1,
    SAY_ALCHUKLA_STEP_FORWARD   = 2,
    SAY_ALCHUKLA_CHOSEN         = 3,
    SAY_ALCHUKLA_PUNISHED       = 4,
    SAY_ALCHUKLA_DEATH          = 5
};

enum Spells
{
    SPELL_WALL_EXPLOSION        = 137525,
    SPELL_LIGHTNING_POLE        = 139187,
    SPELL_LIGHTNING_BALL        = 139562,
    SPELL_THUNDERCLEAVE         = 139035
};

Position const Checkpoint = { 6515.0f, 5765.0f, 28.6f, 5.1f };
Position const ScoutStart = { 6532.1f, 5732.0f, 28.7f, 1.9f };
Position const Crate = { 6742.9f, 5652.9f, 10.5f, 0.0f };
Position const Charge = { 6614.0f, 5330.0f, 17.9f, 0.0f };

std::vector<Position> const WayToCrate =
{
    { 6554.7f, 5722.7f, 21.3f }, { 6598.5f, 5696.0f, 15.8f }, { 6640.8f, 5666.0f, 11.0f }, { 6700.4f, 5662.6f, 9.7f },
    { 6735.0f, 5653.0f, 10.3f, 0.0f }
};

std::vector<Position> const WayToSiege =
{
    { 6752.0f, 5629.9f, 12.5f }, { 6752.0f, 5591.5f, 8.6f }, { 6729.8f, 5562.3f, 11.0f },
    { 6741.3f, 5554.1f, 11.9f, 5.3f }
};

std::vector<Position> const WayToWall =
{
    { 6753.1f, 5530.5f, 11.5f }, { 6732.0f, 5500.9f, 6.1f }, { 6696.2f, 5488.7f, 5.7f }, { 6659.0f, 5453.7f, 10.2f },
    { 6624.1f, 5418.7f, 5.9f }, { 6587.4f, 5382.1f, 10.8f }, { 6581.3f, 5358.9f, 13.6f, 5.3f }
};

std::vector<Position> const WayToBreach = { { 6594.8f, 5338.2f, 14.4f }, { 6611.0f, 5331.0f, 17.3f, 0.0f } };
std::vector<Position> const WayToCover = { { 6587.0f, 5349.0f, 13.6f, 5.7f } };

std::vector<Position> const WayThroughCity =
{
    { 6609.6f, 5329.6f, 17.1f }, { 6634.7f, 5321.2f, 22.5f }, { 6672.1f, 5322.7f, 27.0f }, { 6711.5f, 5325.0f, 27.3f },
    { 6757.9f, 5337.9f, 28.3f }, { 6785.0f, 5346.0f, 30.0f }, { 6810.0f, 5375.0f, 31.1f }, { 6796.0f, 5420.0f, 29.8f },
    { 6828.9f, 5435.3f, 30.0f, 0.0f }
};

std::vector<Position> const WayToPlatform =
{
    { 6843.0f, 5432.0f, 30.7f }, { 6858.7f, 5418.7f, 44.7f, 5.5f }
};

Position const LeaderAtTheEnd = { 6862.0f, 5415.0f, 45.9f, 5.5f };

Position const BloodguardPlaces[] =
{
    { 6866.0f, 5411.0f, 47.1f, 5.5f },
    { 6893.0f, 5383.0f, 48.3f, 2.4f }
};

Seconds const BlastIn = 8s;

struct Side
{
    uint32 Scout;
    uint32 Leader;
    uint32 People;
};

Side const AllianceSide = { NPC_VEREESA, NPC_JAINA, GROUP_ALLIANCE };
Side const HordeSide = { NPC_ELSIA, NPC_LORTHEMAR, GROUP_HORDE };
}

class WallChapter : public StoryChapter
{
public:
    WallChapter(StoryInstance& story, bool isHorde)
        : StoryChapter(story, isHorde), _side(isHorde ? HordeSide : AllianceSide), _isScoutThere(false),
          _isWarGodSeen(false)
    {
    }

    void Open() override
    {
        _story.SetStory(
            {
                { WORLD_STATE_WALL,         "Our explosives are lost. Take them back from the Zandalari!"       },
                { WORLD_STATE_WALL + 1,     "Bring the explosives to the wall and break the siege line!"        },
                { WORLD_STATE_WALL + 2,     "Through the breach, before they close it again!"                   },
                { WORLD_STATE_WALL + 3,     "Defeat War-God Al'chukla!"                                         },
                { WORLD_STATE_FINISHED,     "The lower city is ours!"                                           }
            }, NPC_ALCHUKLA, Checkpoint);

        _story.SpawnGroup(_side.People);
        for (uint32 group : { GROUP_THIEVES, GROUP_SIEGE, GROUP_BARRICADE, GROUP_LOWER_CITY, GROUP_WAR_GOD })
            _story.SpawnGroup(group);
    }

    void OnStage(uint32 stage) override
    {
        _isScoutThere = false;
        switch (stage)
        {
            case STAGE_EXPLOSIVES:
                _story.SummonObject(GO_HEAVY_EXPLOSIVES, Crate);
                PlaceScout(ScoutStart);
                _story.Say(
                    {
                        { 4s, _side.Scout, SAY_SCOUT_NO_EXPLOSIVES },
                        { 6s, _side.Scout, SAY_SCOUT_GATHER        }
                    });
                _story.Schedule(12s, [this] { Lead(WayToCrate, "The explosives"); });
                break;
            case STAGE_SIEGE:
                _story.SetCheckpoint(WayToCrate.back());
                PlaceScout(WayToCrate.back());
                _story.Say({ { 25s, _side.Leader, SAY_LEADER_STAND } });
                LeadToTheWall();
                break;
            case STAGE_LOWER_CITY:
                _story.SetCheckpoint(WayToWall.back());
                PlaceScout(WayToWall.back());
                if (_story.CountGroup(GROUP_BARRICADE))
                    LayCharge();
                else
                    Breach();
                break;
            case STAGE_WAR_GOD:
                _story.SetCheckpoint(WayThroughCity.back());
                PlaceScout(WayThroughCity.back());
                Lead(WayToPlatform, "War-God Al'chukla");
                break;
            default:
                break;
        }
    }

    void OnLook(uint32 stage) override
    {
        switch (stage)
        {
            case STAGE_EXPLOSIVES:
                if (IsBeaten(GROUP_THIEVES) && _isScoutThere)
                    _story.Advance();
                break;
            case STAGE_SIEGE:
                if (IsBeaten(GROUP_SIEGE) && _isScoutThere)
                    _story.Advance();
                break;
            case STAGE_LOWER_CITY:
                if (IsBeaten(GROUP_LOWER_CITY) && _isScoutThere)
                    _story.Advance();
                break;
            case STAGE_WAR_GOD:
                _story.ShowWorldState(WORLD_STATE_ENEMIES_LEFT, 0);
                if (!_isWarGodSeen && _story.GetBossState(DATA_LAST_BOSS) == IN_PROGRESS)
                {
                    _isWarGodSeen = true;
                    _story.Say({ { 5s, _side.Scout, SAY_SCOUT_THAT_TROLL } });
                }

                if (_story.GetBossState(DATA_LAST_BOSS) == DONE)
                {
                    _story.Complete();
                    LastWords();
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

    // She is there already, unless the server has been restarted in the middle of the story.
    void PlaceScout(Position const& where)
    {
        if (StoryPersonAI* scout = GetPersonAI(_story, _side.Scout))
            scout->Place(where);
    }

    void Walk(std::vector<Position> const& way, std::function<void()> const& then)
    {
        if (StoryPersonAI* scout = GetPersonAI(_story, _side.Scout))
            scout->Walk(way, true, then);
    }

    void Lead(std::vector<Position> const& way, char const* goal)
    {
        _story.ShowWay({ way.back() }, goal);
        Walk(way, [this] { _isScoutThere = true; });
    }

    // Once around the ruins, where half of the enemies are, and then down to the wall
    void LeadToTheWall()
    {
        _story.ShowWay({ WayToSiege.back() }, "The siege line");
        Walk(WayToSiege, [this] { Lead(WayToWall, "The wall"); });
    }

    void LayCharge()
    {
        Walk(WayToBreach, [this]
        {
            _charge = _story.SummonObject(GO_HEAVY_EXPLOSIVES, Charge);
            _story.Talk(_side.Scout, SAY_SCOUT_PLACED);
            Walk(WayToCover, nullptr);
            _story.StartCountdown(WORLD_STATE_STARTS_IN, BlastIn, [this]
            {
                if (Creature* barricade = _story.GetPerson(NPC_BARRICADE))
                    barricade->CastSpell(barricade, SPELL_WALL_EXPLOSION, true);

                _story.Schedule(500ms, [this]
                {
                    _story.RemoveObject(_charge);
                    _story.KillGroup(GROUP_BARRICADE);
                    _story.Talk(_side.Leader, SAY_LEADER_WALL_IS_DOWN);
                });
                _story.Schedule(4s, [this] { Breach(); });
            });
        });
    }

    void Breach()
    {
        _story.Talk(_side.Scout, SAY_SCOUT_THIS_WAY);
        _story.Say(
            {
                { 5s,  NPC_ALCHUKLA, SAY_ALCHUKLA_CRUSH_THEM },
                { 40s, NPC_ALCHUKLA, SAY_ALCHUKLA_SPIRITS    }
            });
        Lead(WayThroughCity, "The lower city");
    }

    void LastWords()
    {
        if (StoryPersonAI* leader = GetPersonAI(_story, _side.Leader))
            leader->Place(LeaderAtTheEnd);

        _story.Say(
            {
                { 3s,     _side.Leader, SAY_LEADER_BEATEN    },
                { 5s,     _side.Scout,  SAY_SCOUT_AT_THE_END },
                { 4s,     _side.Leader, SAY_LEADER_TO_SCOUT  },
                { 5s,     _side.Leader, SAY_LEADER_THANKS    },
                { 7s,     _side.Leader, SAY_LEADER_REGROUP   }
            });
    }

    Side const& _side;
    ObjectGuid _charge;
    bool _isScoutThere;
    bool _isWarGodSeen;
};

std::unique_ptr<StoryChapter> CreateWallChapter(StoryInstance& story, bool isHorde)
{
    return std::make_unique<WallChapter>(story, isHorde);
}

// 69755 - War-God Al'chukla
struct npc_iot_alchukla : public BossAI
{
    enum Events
    {
        EVENT_POLE                  = 1,
        EVENT_BALL,
        EVENT_CLEAVE
    };

    npc_iot_alchukla(Creature* creature) : BossAI(creature, DATA_LAST_BOSS) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_ALCHUKLA_STEP_FORWARD);
        events.ScheduleEvent(EVENT_BALL, 2s, 4s);
        events.ScheduleEvent(EVENT_POLE, 6s);
        events.ScheduleEvent(EVENT_CLEAVE, 9s);
        ScheduleHealthCheckEvent({ 65, 35 }, [this]
        {
            Talk(HealthBelowPct(50) ? SAY_ALCHUKLA_PUNISHED : SAY_ALCHUKLA_CHOSEN);
            CallBloodguard();
        });
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BALL:
                DoCastRandomTarget(SPELL_LIGHTNING_BALL, 0, 40.0f);
                events.ScheduleEvent(EVENT_BALL, 6s, 9s);
                break;
            case EVENT_POLE:
                DoCastRandomTarget(SPELL_LIGHTNING_POLE, 0, 40.0f);
                events.ScheduleEvent(EVENT_POLE, 10s, 12s);
                break;
            case EVENT_CLEAVE:
                DoCastVictim(SPELL_THUNDERCLEAVE);
                events.ScheduleEvent(EVENT_CLEAVE, 8s, 10s);
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_ALCHUKLA_DEATH);
        BossAI::JustDied(killer);
    }

private:
    void CallBloodguard()
    {
        for (Position const& place : BloodguardPlaces)
            if (Creature* guard = me->SummonCreature(NPC_BLOODGUARD, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                10 * IN_MILLISECONDS))
                if (Unit* victim = me->GetVictim())
                    guard->AI()->AttackStart(victim);
    }
};
}

void AddSC_isle_of_thunder_wall()
{
    using namespace IsleOfThunder;

    RegisterIOTCreatureAI(npc_iot_alchukla);
}
