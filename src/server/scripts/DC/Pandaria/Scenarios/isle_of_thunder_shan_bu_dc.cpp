/*
 * Isle of Thunder (map 1126), story 5: The Fall of Shan Bu.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/Scenarios/IsleOfThunder at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_iot_palace_gatekeeper      creature 69510
 *   npc_iot_shan_bu                creature 69530
 *
 * Five stages:
 *   The gate           The scout reports, the gate opens (a countdown, or a word to the scout).
 *   The courtyard      Alliance and Horde stand face to face; Zandalari jump down from the walls, wave after wave.
 *   The gatekeepers    Two statues wake up, the second one a while after the first.
 *   The stairs         Taran Zhu opens the way down; quilen and shan'ze guard the ritual, and Shan Bu calls more.
 *   Shan Bu            The storm dragon rises and throws lightning; Shan Bu falls. Then the leaders talk.
 *
 * DC deltas vs LoA:
 *   * Ten small waves in the courtyard, and guards who are called to the stairs, so that the story takes its time.
 *   * The statues wake one after the other, for a group of one.
 *   * Nobody fights Shan Bu but the players: Taran Zhu would keep the fight going without them.
 *   * The scenario is over with Shan Bu's death. The long talk of the leaders comes after it, nobody has to wait.
 */

#include "isle_of_thunder_story_dc.h"
#include "../pandaria_script_helpers.h"
#include "Creature.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include <iterator>
#include <list>
#include <memory>
#include <vector>

namespace IsleOfThunder
{
namespace
{
enum Stages
{
    STAGE_GATE                  = 0,
    STAGE_COURTYARD             = 1,
    STAGE_GATEKEEPERS           = 2,
    STAGE_STAIRS                = 3,
    STAGE_SHAN_BU               = 4
};

enum SpawnGroups
{
    GROUP_PEOPLE                = 112651,       // people, Shan Bu and Nalak
    GROUP_GATEKEEPERS           = 112652,
    GROUP_STAIRS                = 112653
};

enum Creatures
{
    NPC_VEREESA                 = 69615,
    NPC_JAINA                   = 69616,
    NPC_LORTHEMAR               = 69617,
    NPC_ELSIA                   = 69620,
    NPC_TARAN_ZHU               = 69501,
    NPC_TAOSHI                  = 69621,
    NPC_PALACE_GATEKEEPER       = 69510,
    NPC_STONESHIELD             = 69527,
    NPC_SPEARANGER              = 69518,
    NPC_QUILEN_GUARDIAN         = 69506,
    NPC_ELECTROCUTIONER         = 69525,
    NPC_SHAN_BU                 = 69530,
    NPC_NALAK                   = 69562,
    NPC_SHAN_BU_CREDIT          = 69534
};

enum Texts
{
    SAY_SCOUT_READY             = 0,
    SAY_SCOUT_REPORT            = 1,
    SAY_SCOUT_OTHERS            = 2,
    SAY_VEREESA_DOCKS           = 3,
    SAY_VEREESA_HUSBAND         = 4,

    SAY_LEADER_WHAT             = 0,
    SAY_JAINA_ONE_PROBLEM       = 1,
    SAY_LEADER_ADVANCE          = 2,
    SAY_LEADER_TRAITOR          = 3,
    SAY_LEADER_ZANDALARI        = 4,
    SAY_JAINA_FLANK             = 5,
    SAY_JAINA_HAND_OVER         = 6,
    SAY_JAINA_PRISONERS         = 7,
    SAY_JAINA_UNDERMINED        = 8,
    SAY_JAINA_VERY_WELL         = 9,
    SAY_JAINA_WONT_BRING        = 10,
    SAY_JAINA_KNOW_THIS         = 11,
    SAY_JAINA_LORD              = 12,
    SAY_JAINA_WITHDRAW          = 13,
    SAY_LORTHEMAR_RELEASE       = 5,
    SAY_LORTHEMAR_NOTHING       = 6,
    SAY_LORTHEMAR_PROTECT       = 7,
    SAY_LORTHEMAR_LOWER         = 8,
    SAY_LORTHEMAR_CONSERVE      = 9,
    SAY_LORTHEMAR_LADY          = 10,
    SAY_LORTHEMAR_REGROUP       = 11,

    SAY_TARAN_KNEEL             = 0,
    SAY_TARAN_STATUES           = 1,
    SAY_TARAN_DOORS             = 2,
    SAY_TARAN_WITH_ME           = 3,
    SAY_TARAN_AGAIN             = 4,
    SAY_TARAN_REINFORCEMENTS    = 5,
    SAY_TARAN_HEALING           = 6,
    SAY_TARAN_FACE_ME           = 7,
    SAY_TARAN_DANCE             = 8,
    SAY_TARAN_KILL_HIM          = 9,
    SAY_TARAN_YOU_SEE           = 10,
    SAY_TARAN_CHILDREN          = 11,
    SAY_TARAN_HAND_ME           = 12,
    SAY_TARAN_WEAPON            = 13,
    SAY_TARAN_ENOUGH            = 14,
    SAY_TARAN_CANNOT_STOP       = 15,
    SAY_TARAN_REPRISAL          = 16,
    SAY_TARAN_SILENCE           = 17,
    SAY_TARAN_IT_ENDS           = 18,
    SAY_TARAN_REMEMBER          = 19,
    SAY_TARAN_MONSTROSITY       = 20,

    SAY_TAOSHI_CHAOS            = 0,
    SAY_TAOSHI_WOUNDED          = 1,
    SAY_TAOSHI_LORD_ZHU         = 2,
    SAY_TAOSHI_MONASTERY        = 3,
    SAY_TAOSHI_YALIA            = 4,
    SAY_TAOSHI_UP_TO_YOU        = 5,
    SAY_TAOSHI_FAITH            = 6,
    SAY_TAOSHI_HONOR            = 7,

    SAY_SHAN_BU_INTRO           = 0,
    SAY_SHAN_BU_WHO_NEEDS       = 1,
    SAY_SHAN_BU_TROLLS          = 2,
    SAY_SHAN_BU_ARISE           = 3,
    SAY_SHAN_BU_HEAD            = 4,
    SAY_SHAN_BU_SHADOWS         = 5,
    SAY_SHAN_BU_CHOKE           = 6,
    SAY_SHAN_BU_DEATH           = 7,

    SAY_NALAK_BORN              = 0
};

enum Spells
{
    SPELL_STONE                 = 138155,
    SPELL_CRUSHING_STOMP        = 139378,
    SPELL_THUNDERING_SLAM       = 139379,
    SPELL_BOULDER_THROW         = 139280,
    SPELL_LIGHTNING_BARRIER     = 137546,
    SPELL_RESURRECT_NALAK       = 138648,
    SPELL_SHADOW_CRASH          = 138862,
    SPELL_DRAW_SHADOWS          = 138868,
    SPELL_ELECTRICAL_STORM      = 137301
};

// Spawns of the dump
uint32 const GateAlliance = 537221;
uint32 const GateHorde = 537219;
uint32 const GateCenter = 537227;
uint32 const SpiritWallStairs = 537524;

Position const Courtyard = { 7015.0f, 5255.0f, 84.4f, 5.5f };
float const CourtyardRange = 42.0f;
Position const StairsFoot = { 7075.0f, 5200.0f, 66.2f, 5.5f };

Position const TaranAtGate = { 7046.07f, 5233.27f, 83.0f, 5.45f };
Position const TaranInCourtyard = { 7020.8f, 5258.4f, 84.4f, 5.48f };
Position const TaranLands = { 7087.02f, 5191.83f, 66.2f, 5.46f };
Position const TaranHome = { 7015.89f, 5263.24f, 84.7f, 2.31f };

Position const ShanBuAltar = { 7118.0f, 5160.0f, 66.2f, 2.31f };
Position const NalakRises = { 7111.07f, 5205.05f, 112.0f, 2.39f };

std::vector<Position> const ShanBuWay =
{
    { 7063.84f, 5206.0f, 66.4f, 5.56f },
    { 7118.0f, 5160.0f, 66.2f, 2.31f }
};

std::vector<Position> const TaoshiWay =
{
    { 7042.27f, 5230.0f, 84.3f, 5.56f },
    { 7063.84f, 5206.0f, 66.4f, 5.56f },
    { 7082.96f, 5194.0f, 66.2f, 5.9f }
};

std::vector<Position> const WayHome =
{
    { 7068.44f, 5210.67f, 66.5f, 2.33f },
    { 7047.73f, 5230.67f, 84.1f, 2.33f },
    { 7015.89f, 5263.24f, 84.7f, 2.31f }
};

std::vector<Position> const TaoshiHome =
{
    { 7068.44f, 5210.67f, 66.5f, 2.33f },
    { 7047.73f, 5230.67f, 84.1f, 2.33f },
    { 7019.5f, 5260.5f, 84.5f, 2.31f }
};

struct Side
{
    uint32 Leader;
    uint32 Scout;
    uint32 Gate;
    Position Checkpoint;
    Position LeaderStart;
    Position ScoutStart;
    std::vector<Position> Way;                  // through the gate
    Position LeaderPlace;
    Position ScoutPlace;
};

Side const AllianceSide =
{
    NPC_JAINA, NPC_VEREESA, GateAlliance,
    { 6934.0f, 5211.0f, 66.4f, 0.83f },
    { 6940.65f, 5218.09f, 66.4f, 3.97f },
    { 6945.18f, 5213.17f, 66.4f, 3.97f },
    { { 6961.64f, 5232.72f, 84.6f }, { 6978.0f, 5249.0f, 84.5f }, { 6991.15f, 5262.04f, 84.4f } },
    { 7000.8f, 5271.2f, 84.7f, 0.75f },
    { 7000.9f, 5269.1f, 84.7f, 0.8f }
};

Side const HordeSide =
{
    NPC_LORTHEMAR, NPC_ELSIA, GateHorde,
    { 7067.0f, 5345.0f, 66.6f, 3.97f },
    { 7059.84f, 5338.99f, 66.2f, 0.87f },
    { 7063.78f, 5335.42f, 66.2f, 0.76f },
    { { 7047.56f, 5318.69f, 84.5f }, { 7031.0f, 5302.0f, 84.5f }, { 7016.78f, 5287.56f, 84.5f } },
    { 7007.9f, 5278.4f, 84.9f, 3.91f },
    { 7006.3f, 5280.8f, 84.9f, 3.99f }
};

// Where they stand on the walls, and where they land
struct Jump
{
    Position From;
    Position Landing;
};

Jump const Jumps[] =
{
    { { 7031.3f, 5220.8f, 104.0f, 2.39f }, { 7026.5f, 5233.5f, 84.4f, 2.3f } },
    { { 7057.9f, 5251.1f, 103.9f, 2.69f }, { 7045.5f, 5252.0f, 84.4f, 2.4f } },
    { { 7020.8f, 5211.3f, 104.0f, 2.31f }, { 7021.5f, 5230.0f, 84.4f, 2.3f } },
    { { 7063.5f, 5255.9f, 103.9f, 3.19f }, { 7049.0f, 5256.5f, 84.4f, 2.4f } },
    { { 7027.9f, 5221.0f, 103.9f, 2.27f }, { 7033.0f, 5240.0f, 84.4f, 2.3f } },
    { { 7056.7f, 5248.9f, 103.9f, 2.33f }, { 7036.0f, 5243.0f, 84.4f, 2.4f } }
};

// Stoneshields and spearangers in each wave, together not more than there are places to land
struct Wave
{
    uint32 Stoneshields;
    uint32 Spearangers;
};

Wave const Waves[] =
{
    { 4, 0 }, { 3, 1 }, { 4, 0 }, { 3, 2 }, { 4, 1 }, { 5, 0 }, { 3, 2 }, { 4, 1 }, { 4, 2 }, { 4, 2 }
};

// Shan Bu calls them from the altar when the guards of the stairs are dead, one group after the other.
std::vector<StoryEnemy> const AltarGuards =
{
    { NPC_QUILEN_GUARDIAN, { 7113.0f, 5169.0f, 66.3f, 2.3f } },
    { NPC_QUILEN_GUARDIAN, { 7108.0f, 5165.0f, 66.3f, 2.3f } },
    { NPC_ELECTROCUTIONER, { 7116.0f, 5172.0f, 66.3f, 2.3f } },
    { NPC_ELECTROCUTIONER, { 7105.0f, 5161.0f, 66.3f, 2.3f } }
};

uint32 const AltarGuardGroups = 2;

Seconds const GateOpensIn = 25s;
uint32 const LooksUntilNextWave = 50;           // two a second
uint32 const LooksUntilSecondStatue = 60;
}

class ShanBuChapter : public StoryChapter
{
public:
    ShanBuChapter(StoryInstance& story, bool isHorde)
        : StoryChapter(story, isHorde), _side(isHorde ? HordeSide : AllianceSide), _waves(0), _altarGuards(0),
          _looks(0), _isGateOpen(false), _isWayOpen(false)
    {
    }

    void Open() override
    {
        _story.SetStory(
            {
                { WORLD_STATE_SHAN_BU,      "Reach the courtyard in front of the Thunder King's palace!"        },
                { WORLD_STATE_SHAN_BU + 1,  "Zandalari are jumping down from the walls!"                        },
                { WORLD_STATE_SHAN_BU + 2,  "The statues at the gate are waking up!"                            },
                { WORLD_STATE_SHAN_BU + 3,  "Follow Taran Zhu down the stairs and defeat Shan Bu's guards!"     },
                { WORLD_STATE_SHAN_BU + 4,  "Shan Bu has raised the storm dragon. Defeat him!"                  },
                { WORLD_STATE_FINISHED,     "Shan Bu is dead, but Nalak, the Storm Lord, is loose!"             }
            }, NPC_SHAN_BU_CREDIT, _side.Checkpoint);

        _story.SpawnGroup(GROUP_PEOPLE);
        _story.SpawnGroup(GROUP_GATEKEEPERS);
        _story.SpawnGroup(GROUP_STAIRS);
    }

    void OnStage(uint32 stage) override
    {
        _looks = 0;
        if (stage != STAGE_GATE)
        {
            _story.SetDoor(_side.Gate, true);
            _story.SetCheckpoint(_side.LeaderPlace);
        }

        switch (stage)
        {
            case STAGE_GATE:
                Report();
                break;
            case STAGE_COURTYARD:
                _waves = 0;
                _story.Say(
                    {
                        { 500ms,  NPC_SHAN_BU,   SAY_SHAN_BU_INTRO    },
                        { 5500ms, NPC_TARAN_ZHU, SAY_TARAN_KNEEL      },
                        { 3000ms, NPC_LORTHEMAR, SAY_LEADER_ZANDALARI },
                        { 3000ms, NPC_JAINA,     SAY_LEADER_ZANDALARI }
                    });
                _story.Schedule(3s, [this] { NextWave(); });
                _story.Schedule(7s, [this]
                {
                    _story.SetDoor(GateCenter, false);
                    if (Creature* shanBu = _story.GetPerson(NPC_SHAN_BU))
                        shanBu->AI()->DoAction(ActionGoToAltar);
                });
                break;
            case STAGE_GATEKEEPERS:
                _story.SetDoor(GateCenter, false);
                _story.Talk(NPC_TARAN_ZHU, SAY_TARAN_STATUES);
                PutShanBuToAltar();
                _story.Schedule(2500ms, [this] { WakeGatekeeper(); });
                break;
            case STAGE_STAIRS:
                _altarGuards = 0;
                PutShanBuToAltar();
                OpenStairs();
                break;
            case STAGE_SHAN_BU:
                PutShanBuToAltar();
                OpenWayDown();
                Resurrect();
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
            case STAGE_GATE:
                if (_isGateOpen && _story.IsPlayerNear(Courtyard, CourtyardRange))
                    _story.Advance();
                break;
            case STAGE_COURTYARD:
            {
                if (!_waves)
                    break;

                uint32 const left = _story.CountSummoned();
                uint32 toCome = 0;
                for (uint32 i = _waves; i < std::size(Waves); ++i)
                    toCome += Waves[i].Stoneshields + Waves[i].Spearangers;

                _story.ShowWorldState(WORLD_STATE_ENEMIES_LEFT, left + toCome);
                if (toCome && (left <= 1 || _looks > LooksUntilNextWave))
                    NextWave();
                else if (!left)
                    _story.Advance();
                break;
            }
            case STAGE_GATEKEEPERS:
            {
                uint32 const left = _story.CountGroup(GROUP_GATEKEEPERS);
                _story.ShowWorldState(WORLD_STATE_ENEMIES_LEFT, left);
                if (!left)
                    _story.Advance();
                else if (left == 1 || _looks > LooksUntilSecondStatue)
                    WakeGatekeeper();
                break;
            }
            case STAGE_STAIRS:
            {
                uint32 const left = _story.CountGroup(GROUP_STAIRS) + _story.CountSummoned();
                uint32 const toCome = (AltarGuardGroups - _altarGuards) * uint32(AltarGuards.size());
                _story.ShowWorldState(WORLD_STATE_ENEMIES_LEFT, left + toCome);
                if (left || !_isWayOpen)
                    break;

                if (!toCome)
                    _story.Advance();
                else
                {
                    ++_altarGuards;
                    _story.SummonEnemies(AltarGuards);
                }
                break;
            }
            case STAGE_SHAN_BU:
                _story.ShowWorldState(WORLD_STATE_ENEMIES_LEFT, 0);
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

    static int32 const ActionGoToAltar = 10;

private:
    void Report()
    {
        _isGateOpen = false;
        _story.SetDoor(_side.Gate, false);
        Place(_side.Leader, _side.LeaderStart);
        Place(_side.Scout, _side.ScoutStart);
        _story.Say(
            {
                { 3s,     _side.Scout,  SAY_SCOUT_READY       },
                { 3s,     _side.Scout,  SAY_SCOUT_REPORT      },
                { 5500ms, _side.Leader, SAY_LEADER_WHAT       },
                { 2s,     _side.Scout,  SAY_SCOUT_OTHERS      },
                { 4s,     _side.Leader, SAY_JAINA_ONE_PROBLEM }
            });
        _story.StartCountdown(WORLD_STATE_STARTS_IN, GateOpensIn, [this] { OpenGate(); });
    }

    void OpenGate()
    {
        _isGateOpen = true;
        _story.SetDoor(_side.Gate, true);
        _story.Say({ { 0ms, _side.Leader, SAY_LEADER_ADVANCE }, { 4s, _side.Leader, SAY_LEADER_TRAITOR } });
        WalkTo(_side.Leader, _side.LeaderPlace);
        WalkTo(_side.Scout, _side.ScoutPlace);
        _story.ShowWay({ Courtyard }, "The courtyard");
    }

    void NextWave()
    {
        Wave const& wave = Waves[_waves];
        std::vector<StoryEnemy> enemies;
        for (uint32 i = 0; i < wave.Stoneshields + wave.Spearangers; ++i)
            enemies.push_back({ i < wave.Stoneshields ? NPC_STONESHIELD : NPC_SPEARANGER, Jumps[i].From,
                Jumps[i].Landing });

        _story.SummonEnemies(enemies);
        ++_waves;
        _looks = 0;
    }

    // The next one who still sleeps
    void WakeGatekeeper()
    {
        std::list<Creature*> statues;
        if (Creature* taran = _story.GetPerson(NPC_TARAN_ZHU))
            taran->GetCreatureListWithEntryInGrid(statues, NPC_PALACE_GATEKEEPER, 120.0f);

        for (Creature* statue : statues)
            if (statue->IsAlive() && statue->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE))
            {
                statue->AI()->DoAction(ACTION_WAKE_UP);
                _story.Attack(statue);
                return;
            }
    }

    void OpenStairs()
    {
        _isWayOpen = false;
        SetGuardsWaiting(true);
        Place(NPC_TARAN_ZHU, TaranInCourtyard);
        _story.Say(
            {
                { 3s,     NPC_VEREESA,   SAY_VEREESA_DOCKS },
                { 4500ms, NPC_JAINA,     SAY_JAINA_FLANK   },
                { 4500ms, NPC_TARAN_ZHU, SAY_TARAN_DOORS   },
                { 4s,     NPC_TARAN_ZHU, SAY_TARAN_WITH_ME }
            });
        _story.Schedule(15s, [this]
        {
            _story.SetDoor(GateCenter, true);
            if (StoryPersonAI* taran = GetPersonAI(_story, NPC_TARAN_ZHU))
                taran->Walk({ TaranAtGate }, true, [this] { Challenge(); });
        });
    }

    void Challenge()
    {
        _story.Say(
            {
                { 500ms,  NPC_TARAN_ZHU, SAY_TARAN_AGAIN          },
                { 5s,     NPC_SHAN_BU,   SAY_SHAN_BU_WHO_NEEDS    },
                { 4s,     NPC_SHAN_BU,   SAY_SHAN_BU_TROLLS       },
                { 2500ms, NPC_TARAN_ZHU, SAY_TARAN_REINFORCEMENTS }
            });
        _story.Schedule(10s, [this]
        {
            OpenWayDown();
            if (StoryPersonAI* taran = GetPersonAI(_story, NPC_TARAN_ZHU))
                taran->Walk({ { 7063.84f, 5206.0f, 66.4f, 5.56f }, TaranLands }, true, [this]
                {
                    if (_story.GetStage() != STAGE_STAIRS)
                        return;

                    _story.Talk(NPC_TARAN_ZHU, SAY_TARAN_HEALING);
                    if (StoryPersonAI* fighter = GetPersonAI(_story, NPC_TARAN_ZHU))
                        fighter->SetFighting(true);
                });
        });
    }

    void OpenWayDown()
    {
        _isWayOpen = true;
        _story.SetDoor(GateCenter, true);
        _story.SetDoor(SpiritWallStairs, true);
        SetGuardsWaiting(false);
        _story.ShowWay({ StairsFoot }, "Shan Bu");
    }

    void SetGuardsWaiting(bool isWaiting)
    {
        Creature* shanBu = _story.GetPerson(NPC_SHAN_BU);
        if (!shanBu)
            return;

        for (uint32 const entry : { uint32(NPC_QUILEN_GUARDIAN), uint32(NPC_ELECTROCUTIONER) })
        {
            std::list<Creature*> guards;
            shanBu->GetCreatureListWithEntryInGrid(guards, entry, 80.0f);
            for (Creature* guard : guards)
                if (guard->IsAlive())
                    SetWaiting(guard, isWaiting);
        }
    }

    void Resurrect()
    {
        Place(NPC_TARAN_ZHU, TaranLands);
        if (StoryPersonAI* taran = GetPersonAI(_story, NPC_TARAN_ZHU))
            taran->SetFighting(false);

        _story.Say(
            {
                { 1s,     NPC_SHAN_BU,   SAY_SHAN_BU_ARISE },
                { 5s,     NPC_NALAK,     SAY_NALAK_BORN    },
                { 3s,     NPC_TARAN_ZHU, SAY_TARAN_FACE_ME },
                { 5s,     NPC_SHAN_BU,   SAY_SHAN_BU_HEAD  }
            });
        _story.Schedule(3s, [this]
        {
            if (Creature* nalak = _story.GetPerson(NPC_NALAK))
            {
                nalak->RemoveAurasDueToSpell(SPELL_STONE);
                nalak->SetDisableGravity(true);
                nalak->GetMotionMaster()->MovePoint(0, NalakRises, FORCED_MOVEMENT_NONE, 12.0f, false);
            }
        });
        _story.Schedule(16s, [this]
        {
            if (Creature* shanBu = _story.GetPerson(NPC_SHAN_BU))
            {
                shanBu->AI()->DoAction(ACTION_WAKE_UP);
                _story.Attack(shanBu);
            }
        });
    }

    void PutShanBuToAltar()
    {
        Creature* shanBu = _story.GetPerson(NPC_SHAN_BU);
        if (!shanBu || !shanBu->IsAlive())
            return;

        shanBu->SetHomePosition(ShanBuAltar);
        if (shanBu->GetExactDist(&ShanBuAltar) > 10.0f)
        {
            shanBu->GetMotionMaster()->Clear();
            shanBu->NearTeleportTo(ShanBuAltar.GetPositionX(), ShanBuAltar.GetPositionY(), ShanBuAltar.GetPositionZ(),
                ShanBuAltar.GetOrientation());
        }
    }

    // What the leaders have to say to each other. The players have their reward by now.
    void LastWords()
    {
        if (Creature* nalak = _story.GetPerson(NPC_NALAK))
            nalak->DespawnOrUnsummon(4s);

        _story.Say(
            {
                { 4s,     NPC_TARAN_ZHU, SAY_TARAN_YOU_SEE    },
                { 5s,     NPC_TAOSHI,    SAY_TAOSHI_CHAOS     }
            });
        if (StoryPersonAI* taoshi = GetPersonAI(_story, NPC_TAOSHI))
            taoshi->Walk(TaoshiWay);

        _story.Say(
            {
                { 16s,    NPC_TAOSHI,    SAY_TAOSHI_WOUNDED   },
                { 3s,     NPC_TARAN_ZHU, SAY_TARAN_CHILDREN   },
                { 2500ms, NPC_TARAN_ZHU, SAY_TARAN_HAND_ME    },
                { 3500ms, NPC_TAOSHI,    SAY_TAOSHI_LORD_ZHU  },
                { 3s,     NPC_TARAN_ZHU, SAY_TARAN_WEAPON     }
            });
        _story.Schedule(29s, [this]
        {
            if (StoryPersonAI* taran = GetPersonAI(_story, NPC_TARAN_ZHU))
                taran->Walk(WayHome, true, [this] { Reconcile(); });
            if (StoryPersonAI* taoshi = GetPersonAI(_story, NPC_TAOSHI))
                taoshi->Walk(TaoshiHome);
        });
    }

    void Reconcile()
    {
        _story.Say(
            {
                { 0ms,    NPC_JAINA,     SAY_JAINA_HAND_OVER      },
                { 5s,     NPC_LORTHEMAR, SAY_LORTHEMAR_RELEASE    },
                { 6s,     NPC_JAINA,     SAY_JAINA_PRISONERS      },
                { 6s,     NPC_LORTHEMAR, SAY_LORTHEMAR_NOTHING    },
                { 4s,     NPC_TARAN_ZHU, SAY_TARAN_ENOUGH         },
                { 5s,     NPC_TARAN_ZHU, SAY_TARAN_CANNOT_STOP    },
                { 5500ms, NPC_TARAN_ZHU, SAY_TARAN_REPRISAL       },
                { 7500ms, NPC_JAINA,     SAY_JAINA_UNDERMINED     },
                { 200ms,  NPC_LORTHEMAR, SAY_LORTHEMAR_PROTECT    },
                { 300ms,  NPC_VEREESA,   SAY_VEREESA_HUSBAND      },
                { 2500ms, NPC_TARAN_ZHU, SAY_TARAN_SILENCE        },
                { 4500ms, NPC_TARAN_ZHU, SAY_TARAN_IT_ENDS        },
                { 11s,    NPC_LORTHEMAR, SAY_LORTHEMAR_LOWER      },
                { 4s,     NPC_JAINA,     SAY_JAINA_VERY_WELL      },
                { 3s,     NPC_JAINA,     SAY_JAINA_WONT_BRING     },
                { 3s,     NPC_JAINA,     SAY_JAINA_KNOW_THIS      },
                { 7s,     NPC_LORTHEMAR, SAY_LORTHEMAR_CONSERVE   },
                { 4s,     NPC_JAINA,     SAY_JAINA_LORD           },
                { 2s,     NPC_LORTHEMAR, SAY_LORTHEMAR_LADY       },
                { 2s,     NPC_JAINA,     SAY_JAINA_WITHDRAW       },
                { 2500ms, NPC_LORTHEMAR, SAY_LORTHEMAR_REGROUP    },
                { 4s,     NPC_TARAN_ZHU, SAY_TARAN_REMEMBER       },
                { 6s,     NPC_TARAN_ZHU, SAY_TARAN_MONSTROSITY    },
                { 6s,     NPC_TAOSHI,    SAY_TAOSHI_MONASTERY     },
                { 3500ms, NPC_TAOSHI,    SAY_TAOSHI_YALIA         },
                { 4s,     NPC_TAOSHI,    SAY_TAOSHI_UP_TO_YOU     },
                { 6s,     NPC_TAOSHI,    SAY_TAOSHI_FAITH         },
                { 4s,     NPC_TAOSHI,    SAY_TAOSHI_HONOR         }
            });
    }

    void Place(uint32 entry, Position const& where)
    {
        if (StoryPersonAI* person = GetPersonAI(_story, entry))
            person->Place(where);
    }

    void WalkTo(uint32 entry, Position const& place)
    {
        std::vector<Position> way = _side.Way;
        way.push_back(place);
        if (StoryPersonAI* person = GetPersonAI(_story, entry))
            person->Walk(way);
    }

    Side const& _side;
    uint32 _waves;
    uint32 _altarGuards;
    uint32 _looks;                              // since the stage or the last wave began
    bool _isGateOpen;
    bool _isWayOpen;
};

std::unique_ptr<StoryChapter> CreateShanBuChapter(StoryInstance& story, bool isHorde)
{
    return std::make_unique<ShanBuChapter>(story, isHorde);
}

// 69510 - Palace Gatekeeper
struct npc_iot_palace_gatekeeper : public StoryFighterAI
{
    enum Events
    {
        EVENT_STOMP                 = 1,
        EVENT_SLAM,
        EVENT_BOULDER
    };

    npc_iot_palace_gatekeeper(Creature* creature) : StoryFighterAI(creature) { }

    void InitializeAI() override
    {
        StoryFighterAI::InitializeAI();
        SetWaiting(me, true);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_WAKE_UP)
            return;

        me->RemoveAurasDueToSpell(SPELL_STONE);
        SetWaiting(me, false);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->RemoveAurasDueToSpell(SPELL_STONE);         // back again after a defeat of the players
        _events.ScheduleEvent(EVENT_STOMP, 5s, 8s);
        _events.ScheduleEvent(EVENT_SLAM, 8s, 10s);
        _events.ScheduleEvent(EVENT_BOULDER, 3s, 5s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_STOMP:
                DoCastSelf(SPELL_CRUSHING_STOMP);
                _events.ScheduleEvent(EVENT_STOMP, 12s, 15s);
                break;
            case EVENT_SLAM:
                DoCastVictim(SPELL_THUNDERING_SLAM);
                _events.ScheduleEvent(EVENT_SLAM, 12s, 15s);
                break;
            case EVENT_BOULDER:
                if (Unit* target = SomebodyElse(60.0f))
                    DoCast(target, SPELL_BOULDER_THROW);
                _events.ScheduleEvent(EVENT_BOULDER, 10s, 13s);
                break;
            default:
                break;
        }
    }
};

// 69530 - Shan Bu
struct npc_iot_shan_bu : public BossAI
{
    enum Events
    {
        EVENT_SHADOW_CRASH          = 1,
        EVENT_DRAW_SHADOWS,
        EVENT_ELECTRICAL_STORM
    };

    npc_iot_shan_bu(Creature* creature) : BossAI(creature, DATA_LAST_BOSS), _isAwake(false) { }

    void InitializeAI() override
    {
        BossAI::InitializeAI();
        SetWaiting(me, true);
    }

    void DoAction(int32 action) override
    {
        if (action == ShanBuChapter::ActionGoToAltar)
        {
            me->SetHomePosition(ShanBuAltar);
            me->GetMotionMaster()->MovePoint(1, ShanBuWay.front());
        }
        else if (action == ACTION_WAKE_UP)
        {
            _isAwake = true;
            me->InterruptNonMeleeSpells(false);
            me->RemoveAurasDueToSpell(SPELL_LIGHTNING_BARRIER);
            SetWaiting(me, false);
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || _isAwake)
            return;

        // The rest of the way in the next update: this movement is not over yet.
        if (id == 1)
            _walk.Schedule(1ms, [this](TaskContext const& /*context*/)
            {
                me->GetMotionMaster()->MovePoint(2, ShanBuWay.back());
            });
        else if (id == 2)
            _walk.Schedule(500ms, [this](TaskContext const& /*context*/)
            {
                if (Creature* nalak = me->FindNearestCreature(NPC_NALAK, 100.0f))
                {
                    me->SetFacingToObject(nalak);
                    DoCast(nalak, SPELL_RESURRECT_NALAK, true);
                }
            });
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        me->RemoveAurasDueToSpell(SPELL_LIGHTNING_BARRIER);     // back again after a defeat of the players
        events.ScheduleEvent(EVENT_SHADOW_CRASH, 3s);
        events.ScheduleEvent(EVENT_DRAW_SHADOWS, 10s);
        events.ScheduleEvent(EVENT_ELECTRICAL_STORM, 6s);

        if (Creature* taran = me->FindNearestCreature(NPC_TARAN_ZHU, 100.0f))
            DCPandaria::SayIfText(taran, SAY_TARAN_DANCE, who, 4s);

        ScheduleHealthCheckEvent(25, [this]
        {
            Talk(SAY_SHAN_BU_CHOKE);
            if (Creature* taran = me->FindNearestCreature(NPC_TARAN_ZHU, 100.0f))
            {
                taran->SetStandState(UNIT_STAND_STATE_KNEEL);
                DCPandaria::SayIfText(taran, SAY_TARAN_KILL_HIM, nullptr, 3s);
            }
        });
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        BossAI::EnterEvadeMode(why);
        if (Creature* taran = me->FindNearestCreature(NPC_TARAN_ZHU, 100.0f))
            taran->SetStandState(UNIT_STAND_STATE_STAND);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SHADOW_CRASH:
                DoCastRandomTarget(SPELL_SHADOW_CRASH, 0, 50.0f);
                events.ScheduleEvent(EVENT_SHADOW_CRASH, HealthBelowPct(25) ? 4s : 7s);
                break;
            case EVENT_DRAW_SHADOWS:
                Talk(SAY_SHAN_BU_SHADOWS);
                DoCastSelf(SPELL_DRAW_SHADOWS);
                events.ScheduleEvent(EVENT_DRAW_SHADOWS, 15s);
                break;
            case EVENT_ELECTRICAL_STORM:
                // Nalak's, but Nalak is immune to players and so could not hurt one.
                DoCastRandomTarget(SPELL_ELECTRICAL_STORM, 0, 100.0f, true, true);
                events.ScheduleEvent(EVENT_ELECTRICAL_STORM, 8s);
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_SHAN_BU_DEATH);
        BossAI::JustDied(killer);
        if (Creature* taran = me->FindNearestCreature(NPC_TARAN_ZHU, 100.0f))
            taran->SetStandState(UNIT_STAND_STATE_STAND);
    }

    void UpdateAI(uint32 diff) override
    {
        _walk.Update(diff);
        BossAI::UpdateAI(diff);
    }

private:
    TaskScheduler _walk;
    bool _isAwake;
};
}

void AddSC_isle_of_thunder_shan_bu()
{
    using namespace IsleOfThunder;

    RegisterIOTCreatureAI(npc_iot_palace_gatekeeper);
    RegisterIOTCreatureAI(npc_iot_shan_bu);
}
