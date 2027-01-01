/*
 * Isle of Thunder (map 1126), story 3: To the Skies!
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/Scenarios/IsleOfThunder at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_iot_shiaxu                 creature 69923
 *
 * Four stages, the same for both sides:
 *   Beastmaster Horaki     He waits on the ledge above the mine.
 *   The mine               Taoshi blows up the cave-in and leads the way past the Shan'ze.
 *   The gate               Taoshi works on the lock of the forge, the slavers come in six waves.
 *   Slavemaster Shiaxu     He has heard the noise.
 *
 * DC deltas vs LoA:
 *   * MoP's first half is a ride on a pterrorwing with a lasso. Playerbots cannot take it: the story begins where the
 *     ride ends.
 *   * The gate is a stage of its own: in MoP it is what Taoshi does during the last fight.
 */

#include "isle_of_thunder_story_dc.h"
#include "../pandaria_script_helpers.h"
#include "Creature.h"
#include "InstanceScript.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TemporarySummon.h"
#include <functional>
#include <iterator>
#include <memory>
#include <vector>

namespace IsleOfThunder
{
namespace
{
enum Stages
{
    STAGE_HORAKI                = 0,
    STAGE_MINE                  = 1,
    STAGE_GATE                  = 2,
    STAGE_SHIAXU                = 3
};

enum SpawnGroups
{
    GROUP_TAOSHI                = 112631,
    GROUP_HORAKI                = 112632,
    GROUP_MINE                  = 112633,
    GROUP_SHIAXU                = 112634
};

enum Creatures
{
    NPC_TAOSHI                  = 69810,
    NPC_HORAKI                  = 69559,
    NPC_SHIAXU                  = 69923,        // the credit of the quest too
    NPC_LORTHEMAR               = 69481,
    NPC_JAINA                   = 69741,
    NPC_SUNREAVER_RANGER        = 70122,
    NPC_COVENANT_RANGER         = 70237,
    NPC_SLAVER                  = 873514,
    NPC_ELECTROCUTIONER         = 873515
};

enum Texts
{
    SAY_TAOSHI_TO_BUSINESS      = 0,
    SAY_TAOSHI_NO_PLACE_SAFE    = 1,
    SAY_TAOSHI_IN_STYLE         = 2,
    SAY_TAOSHI_SLAVE_MASTER     = 3,
    SAY_TAOSHI_KEEP_HIM_BUSY    = 4,
    SAY_TAOSHI_I_HAVE_IT        = 5,
    SAY_TAOSHI_REGENT_LORD      = 6,
    SAY_TAOSHI_WITH_RESPECT     = 7,
    SAY_TAOSHI_LADY_PROUDMOORE  = 8,
    SAY_TAOSHI_MY_LADY          = 9,

    SAY_HORAKI_FLY_OVER         = 1,
    SAY_HORAKI_TOO_BAD          = 2,
    SAY_HORAKI_PREPARE          = 3,

    SAY_SHIAXU_UPRISING         = 0,
    SAY_SHIAXU_BEND             = 1,
    SAY_SHIAXU_DEATH            = 2,

    SAY_LEADER_SECURE           = 1,
    SAY_LEADER_ALLIES           = 2,
    SAY_LEADER_BLOW             = 3,
    SAY_LORTHEMAR_IN_TIME       = 4,
    SAY_JAINA_GATHER            = 4,
    SAY_JAINA_THANK_YOU         = 5,
    SAY_JAINA_HERO              = 6
};

enum Spells
{
    SPELL_CAPTURE               = 138627,
    SPELL_DEADLY_KICK           = 138632,
    SPELL_ELECTRIFIED_CHAINS    = 949504
};

// Spawns of the dump
uint32 const CaveIn = 537371;
uint32 const ForgeGate = 537372;

Position const Checkpoint = { 7428.0f, 5628.0f, 50.0f, 1.3f };
Position const TaoshiStart = { 7425.5f, 5623.5f, 49.9f, 1.1f };

std::vector<Position> const WayToCaveIn = { { 7433.5f, 5613.7f, 49.6f }, { 7443.5f, 5602.0f, 50.8f, 4.49f } };

std::vector<Position> const WayThroughMine =
{
    { 7442.0f, 5590.0f, 52.0f }, { 7445.3f, 5565.0f, 52.0f }, { 7416.0f, 5562.3f, 48.3f }, { 7393.2f, 5549.3f, 49.2f },
    { 7392.6f, 5523.7f, 52.0f }, { 7386.0f, 5497.0f, 51.9f }, { 7362.8f, 5501.9f, 51.5f }, { 7341.1f, 5518.5f, 44.3f },
    { 7343.7f, 5537.5f, 40.5f }, { 7346.3f, 5551.8f, 31.4f }, { 7354.0f, 5572.0f, 30.5f }, { 7326.0f, 5577.7f, 30.6f },
    { 7321.8f, 5598.0f, 31.4f, 2.0f }
};

std::vector<Position> const WayToGate =
{
    { 7306.8f, 5610.7f, 32.0f }, { 7289.4f, 5622.3f, 33.4f }, { 7264.5f, 5620.6f, 35.3f, 3.14f }
};

Position const GatePlace = { 7300.0f, 5622.0f, 33.2f, 0.3f };
Position const LeaderPlace = { 7290.0f, 5623.0f, 33.5f, 0.1f };
Position const RangerPlaces[] =
{
    { 7288.0f, 5627.0f, 33.4f, 0.2f },
    { 7287.0f, 5619.0f, 33.5f, 0.0f },
    { 7284.0f, 5624.5f, 33.7f, 0.1f }
};

// They come down from the mine behind the players.
Position const WavePlaces[] =
{
    { 7324.0f, 5580.0f, 30.8f, 1.9f },
    { 7328.0f, 5574.0f, 30.6f, 1.9f },
    { 7355.0f, 5585.0f, 46.2f, 1.6f },
    { 7351.0f, 5583.0f, 47.0f, 1.6f },
    { 7326.0f, 5577.0f, 30.7f, 1.9f }
};

struct Wave
{
    uint32 Slavers;
    uint32 Electrocutioners;
};

Wave const Waves[] = { { 2, 1 }, { 2, 2 }, { 3, 1 }, { 2, 2 }, { 3, 2 }, { 4, 1 } };

Seconds const BlastIn = 6s;
uint32 const LooksUntilNextWave = 60;           // two a second
}

class MineChapter : public StoryChapter
{
public:
    MineChapter(StoryInstance& story, bool isHorde)
        : StoryChapter(story, isHorde), _waves(0), _looks(0), _isTaoshiThere(false), _isShiaxuWeak(false)
    {
    }

    void Open() override
    {
        _story.SetStory(
            {
                { WORLD_STATE_MINE,         "Beastmaster Horaki guards the entrance of the mine. Defeat him!"   },
                { WORLD_STATE_MINE + 1,     "Follow Taoshi through the Lightning Vein Mine!"                    },
                { WORLD_STATE_MINE + 2,     "Cover Taoshi while she works on the lock of the gate!"             },
                { WORLD_STATE_MINE + 3,     "Defeat Slavemaster Shiaxu!"                                        },
                { WORLD_STATE_FINISHED,     "The Thunder Forge is open!"                                        }
            }, NPC_SHIAXU, Checkpoint);

        for (uint32 group : { GROUP_TAOSHI, GROUP_HORAKI, GROUP_MINE })
            _story.SpawnGroup(group);
    }

    void OnStage(uint32 stage) override
    {
        _looks = 0;
        _isTaoshiThere = false;
        switch (stage)
        {
            case STAGE_HORAKI:
                PlaceTaoshi(TaoshiStart);
                if (Creature* horaki = _story.GetPerson(NPC_HORAKI))
                    SetWaiting(horaki, true);
                _story.Say(
                    {
                        { 3s,     NPC_TAOSHI, SAY_TAOSHI_IN_STYLE    },
                        { 3500ms, NPC_HORAKI, SAY_HORAKI_FLY_OVER    },
                        { 4s,     NPC_HORAKI, SAY_HORAKI_TOO_BAD     },
                        { 3500ms, NPC_TAOSHI, SAY_TAOSHI_TO_BUSINESS },
                        { 2s,     NPC_HORAKI, SAY_HORAKI_PREPARE     }
                    });
                _story.Schedule(16s, [this]
                {
                    if (Creature* horaki = _story.GetPerson(NPC_HORAKI))
                    {
                        SetWaiting(horaki, false);
                        _story.Attack(horaki);
                    }
                });
                break;
            case STAGE_MINE:
                _story.SetCheckpoint(WayToCaveIn.front());
                _story.Schedule(3s, [this] { BlowUpCaveIn(); });
                break;
            case STAGE_GATE:
                _waves = 0;
                _story.SetDoor(CaveIn, true);
                _story.SetCheckpoint(WayToGate.front());            // the waves go home beside the end of the mine
                _story.ShowWay({ GatePlace }, "The gate of the forge");
                PlaceTaoshi(WayThroughMine.back());
                Walk(WayToGate, nullptr);
                _story.Schedule(6s, [this] { NextWave(); });
                break;
            case STAGE_SHIAXU:
                _story.SetDoor(CaveIn, true);
                _story.SetCheckpoint(WayThroughMine.back());        // the gate itself is too near to him
                PlaceTaoshi(WayToGate.back());
                _story.SpawnGroup(GROUP_SHIAXU);
                _story.ShowWay({ GatePlace }, "Slavemaster Shiaxu");
                _story.Talk(NPC_TAOSHI, SAY_TAOSHI_SLAVE_MASTER);
                break;
            default:
                break;
        }
    }

    void OnLook(uint32 stage) override
    {
        ++_looks;
        switch (stage)
        {
            case STAGE_HORAKI:
                if (!_story.CountGroup(GROUP_HORAKI))
                    _story.Advance();
                break;
            case STAGE_MINE:
                if (!_story.WatchGroup(GROUP_MINE) && _isTaoshiThere)
                    _story.Advance();
                break;
            case STAGE_GATE:
                LookAtWaves();
                break;
            case STAGE_SHIAXU:
                LookAtShiaxu();
                break;
            default:
                break;
        }
    }

private:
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

    void BlowUpCaveIn()
    {
        _story.ShowWay({ WayToCaveIn.back() }, "The cave-in");
        Walk(WayToCaveIn, [this]
        {
            _story.StartCountdown(WORLD_STATE_STARTS_IN, BlastIn, [this]
            {
                _story.SetDoor(CaveIn, true);
                _story.Talk(NPC_TAOSHI, SAY_TAOSHI_NO_PLACE_SAFE);
                _story.ShowWay({ WayThroughMine.back() }, "Through the mine");
                Walk(WayThroughMine, [this] { _isTaoshiThere = true; });
            });
        });
    }

    void NextWave()
    {
        if (_waves >= std::size(Waves))
            return;

        Wave const& wave = Waves[_waves++];
        std::vector<StoryEnemy> enemies;
        for (uint32 i = 0; i < wave.Slavers + wave.Electrocutioners; ++i)
            enemies.push_back({ i < wave.Slavers ? NPC_SLAVER : NPC_ELECTROCUTIONER, WavePlaces[i] });

        _looks = 0;
        _story.SummonEnemies(enemies);
    }

    void LookAtWaves()
    {
        if (!_waves)
            return;

        uint32 const left = _story.CountSummoned();
        uint32 toCome = 0;
        for (uint32 i = _waves; i < std::size(Waves); ++i)
            toCome += Waves[i].Slavers + Waves[i].Electrocutioners;

        _story.ShowWorldState(WORLD_STATE_ENEMIES_LEFT, left + toCome);
        if (toCome && (left <= 1 || _looks > LooksUntilNextWave))
            NextWave();
        else if (!left && !toCome)
            _story.Advance();
    }

    void LookAtShiaxu()
    {
        _story.ShowWorldState(WORLD_STATE_ENEMIES_LEFT, 0);
        Creature* shiaxu = _story.GetPerson(NPC_SHIAXU);
        if (shiaxu && shiaxu->IsInCombat() && shiaxu->HealthBelowPct(35) && !_isShiaxuWeak)
        {
            _isShiaxuWeak = true;
            _story.Talk(NPC_TAOSHI, SAY_TAOSHI_KEEP_HIM_BUSY);
        }

        if (_story.GetBossState(DATA_LAST_BOSS) != DONE)
            return;

        _story.Complete();
        _story.SetDoor(ForgeGate, true);
        _story.Talk(NPC_TAOSHI, SAY_TAOSHI_I_HAVE_IT);
        _story.Schedule(4s, [this] { LeaderComes(); });
    }

    void LeaderComes()
    {
        _story.SummonPerson(_isHorde ? NPC_LORTHEMAR : NPC_JAINA, LeaderPlace);
        for (Position const& place : RangerPlaces)
            _story.SummonPerson(_isHorde ? NPC_SUNREAVER_RANGER : NPC_COVENANT_RANGER, place);

        if (_isHorde)
            _story.Say(
                {
                    { 1s, NPC_LORTHEMAR, SAY_LEADER_SECURE       },
                    { 5s, NPC_LORTHEMAR, SAY_LEADER_ALLIES       },
                    { 4s, NPC_TAOSHI,    SAY_TAOSHI_REGENT_LORD  },
                    { 4s, NPC_LORTHEMAR, SAY_LEADER_BLOW         },
                    { 7s, NPC_TAOSHI,    SAY_TAOSHI_WITH_RESPECT },
                    { 4s, NPC_LORTHEMAR, SAY_LORTHEMAR_IN_TIME   }
                });
        else
            _story.Say(
                {
                    { 1s, NPC_JAINA,  SAY_LEADER_SECURE          },
                    { 5s, NPC_JAINA,  SAY_LEADER_ALLIES          },
                    { 4s, NPC_TAOSHI, SAY_TAOSHI_LADY_PROUDMOORE },
                    { 4s, NPC_JAINA,  SAY_LEADER_BLOW            },
                    { 4s, NPC_JAINA,  SAY_JAINA_GATHER           },
                    { 5s, NPC_TAOSHI, SAY_TAOSHI_MY_LADY         },
                    { 5s, NPC_JAINA,  SAY_JAINA_THANK_YOU        },
                    { 7s, NPC_JAINA,  SAY_JAINA_HERO             }
                });
    }

    uint32 _waves;
    uint32 _looks;
    bool _isTaoshiThere;
    bool _isShiaxuWeak;
};

std::unique_ptr<StoryChapter> CreateMineChapter(StoryInstance& story, bool isHorde)
{
    return std::make_unique<MineChapter>(story, isHorde);
}

// 69923 - Slavemaster Shiaxu
struct npc_iot_shiaxu : public BossAI
{
    enum Events
    {
        EVENT_CHAINS                = 1,
        EVENT_CAPTURE,
        EVENT_KICK
    };

    npc_iot_shiaxu(Creature* creature) : BossAI(creature, DATA_LAST_BOSS) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_SHIAXU_UPRISING);
        events.ScheduleEvent(EVENT_CAPTURE, 4s);
        events.ScheduleEvent(EVENT_KICK, 9s);
        events.ScheduleEvent(EVENT_CHAINS, 13s);
        ScheduleHealthCheckEvent({ 60, 30 }, [this] { CallSlavers(); });
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CAPTURE:
                DoCastVictim(SPELL_CAPTURE);
                events.ScheduleEvent(EVENT_CAPTURE, 16s);
                break;
            // Never while somebody still stands in his net: it is over before the kick begins.
            case EVENT_KICK:
                Talk(SAY_SHIAXU_BEND);
                DoCastVictim(SPELL_DEADLY_KICK);
                events.ScheduleEvent(EVENT_KICK, 16s);
                break;
            case EVENT_CHAINS:
                DoCastRandomTarget(SPELL_ELECTRIFIED_CHAINS, 0, 25.0f);
                events.ScheduleEvent(EVENT_CHAINS, 16s);
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_SHIAXU_DEATH);
        BossAI::JustDied(killer);
    }

private:
    void CallSlavers()
    {
        for (uint32 i = 0; i < 2; ++i)
            if (Creature* slaver = me->SummonCreature(NPC_SLAVER, WavePlaces[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                10 * IN_MILLISECONDS))
                if (Unit* victim = me->GetVictim())
                    slaver->AI()->AttackStart(victim);
    }
};
}

void AddSC_isle_of_thunder_mine()
{
    using namespace IsleOfThunder;

    RegisterIOTCreatureAI(npc_iot_shiaxu);
}
