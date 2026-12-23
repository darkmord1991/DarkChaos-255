/*
 * Arena of Annihilation (map 1031) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/ArenaOfAnnihiliation/instance_arena_of_annihiliation.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_arena_of_annihilation    map 1031
 *   go_tiger_temple_gong              gameobject 212974
 *
 * Five rounds: Scar-Shell, Jol'Grum, Little Liuyang, Chagan Firehoof and one of three final challengers. The gong calls
 * the next fighter; without the gong he comes when the countdown is over.
 *
 * DC deltas vs LoA:
 *   * The fighters are summoned for their round (LoA: spawned from the start and hidden). A fighter who wins is gone,
 *     and the countdown for the same round starts again.
 *   * The countdown: playerbots do not ring gongs.
 *   * The scenario packets of MoP are replaced by the shared frame, see pandaria_scenario.h.
 */

#include "Creature.h"
#include "GameObject.h"
#include "GameObjectScript.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "StringFormat.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "arena_of_annihilation_dc.h"
#include "pandaria_scenario.h"

using namespace ArenaOfAnnihilation;

namespace
{
enum Texts
{
    // Gurgthock
    SAY_INTRO_1                 = 0,
    SAY_INTRO_2                 = 1,
    SAY_INTRO_3                 = 2,
    SAY_RING_THE_GONG           = 5,
    SAY_SATAY_BYU               = 12,
    SAY_SATAY_BYU_DEFEAT        = 13,
    SAY_ALL_DONE                = 14
};

enum WorldStates
{
    WORLD_STATE_ROUND_1         = 9600,
    WORLD_STATE_ROUND_2         = 9601,
    WORLD_STATE_ROUND_3         = 9602,
    WORLD_STATE_ROUND_4         = 9603,
    WORLD_STATE_ROUND_5         = 9604,
    WORLD_STATE_FINISHED        = 9605,
    WORLD_STATE_NEXT_FIGHTER    = 9606          // seconds until he comes in
};

enum Misc
{
    SOUND_GONG                  = 12827
};

struct Round
{
    uint32 Fighter;
    uint8 SayEnter;                             // Gurgthock's lines
    uint8 SayDefeat;
};

Round const Rounds[ENCOUNTER_COUNT] =
{
    { NPC_SCAR_SHELL,       3,             4                    },
    { NPC_JOL_GRUM,         6,             7                    },
    { NPC_LITTLE_LIUYANG,   8,             9                    },
    { NPC_CHAGAN_FIREHOOF,  10,            11                   },
    { 0,                    SAY_SATAY_BYU, SAY_SATAY_BYU_DEFEAT }
};

ObjectData const creatureData[] =
{
    { NPC_GURGTHOCK, DATA_GURGTHOCK },
    { NPC_WODIN,     DATA_WODIN     },
    { 0,             0              }
};

ObjectData const gameObjectData[] =
{
    { GO_DOOR, DATA_DOOR        },
    { GO_GONG, DATA_GONG_OBJECT },
    { 0,       0                }
};

// Where Wodin lands when he comes down to pay
Position const WodinPos = { 3843.0f, 527.5f, 639.7f, 3.03f };

Seconds const FirstWait = 60s;
Seconds const NextWait = 30s;
}

class instance_arena_of_annihilation : public InstanceMapScript
{
public:
    instance_arena_of_annihilation() : InstanceMapScript(AoAScriptName, MapArenaOfAnnihilation) { }

    struct instance_arena_of_annihilation_InstanceMapScript : public DCPandaria::ScenarioInstance
    {
        instance_arena_of_annihilation_InstanceMapScript(Map* map) : ScenarioInstance(map,
            {
                { WORLD_STATE_ROUND_1,  "Round 1 of 5: Scar-Shell. Ring the gong when you are ready!"      },
                { WORLD_STATE_ROUND_2,  "Round 2 of 5: Jol'Grum. Ring the gong when you are ready!"        },
                { WORLD_STATE_ROUND_3,  "Round 3 of 5: Little Liuyang. Ring the gong when you are ready!"  },
                { WORLD_STATE_ROUND_4,  "Round 4 of 5: Chagan Firehoof. Ring the gong when you are ready!" },
                { WORLD_STATE_ROUND_5,  "Final round: a secret challenger. Ring the gong when you are ready!" },
                { WORLD_STATE_FINISHED, "You are the champions of the Arena of Annihilation!"              }
            }, NPC_QUEST_CREDIT, Position(3820.0f, 530.4f, 639.7f, 3.1f))
        {
            SetHeaders(DataHeader);
            SetBossNumber(ENCOUNTER_COUNT);
            LoadObjectData(creatureData, gameObjectData);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            ScenarioInstance::OnCreatureCreate(creature);

            // The scenario was finished before a restart: he waits below.
            if (creature->GetEntry() == NPC_WODIN && IsFinished())
                scheduler.Schedule(2s, [this](TaskContext const& /*context*/) { BringWodinDown(); });
        }

        void OnPlayerEnter(Player* player) override
        {
            ScenarioInstance::OnPlayerEnter(player);

            if (_introDone || GetStage() || IsFinished())
                return;

            _introDone = true;
            scheduler.Schedule(6s, [this](TaskContext const& /*context*/) { GurgthockSays(SAY_INTRO_1); })
                .Schedule(9500ms, [this](TaskContext const& /*context*/) { GurgthockSays(SAY_INTRO_2); })
                .Schedule(12500ms, [this](TaskContext const& /*context*/) { GurgthockSays(SAY_INTRO_3); });
        }

        void SetData(uint32 type, uint32 /*data*/) override
        {
            if (type == DATA_GONG)
                SkipCountdown();
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!ScenarioInstance::SetBossState(type, state))
                return false;

            if (state != DONE || type != GetStage())
                return true;

            if (KnowsLines(type))
                GurgthockSays(Rounds[type].SayDefeat);

            if (type + 1 < ENCOUNTER_COUNT)
            {
                StartStage(type + 1);
                scheduler.Schedule(5s, [this](TaskContext const& /*context*/) { GurgthockSays(SAY_RING_THE_GONG); });
                return true;
            }

            FinishScenario();
            scheduler.Schedule(5s, [this](TaskContext const& /*context*/)
            {
                GurgthockSays(SAY_ALL_DONE);
                BringWodinDown();
            });
            return true;
        }

        void Update(uint32 diff) override
        {
            ScenarioInstance::Update(diff);

            // One rule for the first round, the next one and one more try after a defeat
            if (IsFinished() || IsCountdownRunning() || IsFighterHere() || !GetAnyPlayer())
                return;

            StartCountdown(WORLD_STATE_NEXT_FIGHTER, _firstCall ? FirstWait : NextWait, [this] { CallFighter(); });
            _firstCall = false;
            ShowGong(true);
        }

    private:
        void GurgthockSays(uint8 text)
        {
            DCPandaria::SayIfText(GetCreature(DATA_GURGTHOCK), text);
        }

        // MoP has lines for only one of the final challengers.
        bool KnowsLines(uint32 round) const
        {
            return Rounds[round].Fighter || _finalChallenger == NPC_SATAY_BYU;
        }

        bool IsFighterHere() const
        {
            Creature const* fighter = instance->GetCreature(_fighter);
            return fighter && fighter->IsAlive();
        }

        void ShowGong(bool usable)
        {
            if (GameObject* gong = GetGameObject(DATA_GONG_OBJECT))
            {
                if (usable)
                    gong->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
                else
                    gong->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
            }
        }

        void CallFighter()
        {
            uint32 const round = GetStage();
            uint32 entry = Rounds[round].Fighter;
            if (!entry)
            {
                // The same one again after a defeat
                if (!_finalChallenger)
                    _finalChallenger = RAND(uint32(NPC_CLOUDBENDER_KOBO), uint32(NPC_MAKI_WATERBLADE),
                        uint32(NPC_SATAY_BYU));
                entry = _finalChallenger;
            }

            ShowGong(false);
            HandleGameObject(DATA_DOOR, true);
            scheduler.Schedule(8s, [this](TaskContext const& /*context*/) { HandleGameObject(DATA_DOOR, false); });

            TempSummon* fighter = instance->SummonCreature(entry, FighterDoor);
            if (!fighter)
                return;

            _fighter = fighter->GetGUID();
            fighter->AI()->DoAction(ACTION_ENTER);
            if (KnowsLines(round))
                GurgthockSays(Rounds[round].SayEnter);
            else
                Announce(Acore::StringFormat("{} enters the arena!", fighter->GetName()));
        }

        void BringWodinDown()
        {
            Creature* wodin = GetCreature(DATA_WODIN);
            if (!wodin || wodin->GetPositionZ() < WodinPos.GetPositionZ() + 1.0f)
                return;

            wodin->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
            wodin->SetHomePosition(WodinPos);
            wodin->GetMotionMaster()->MoveJump(WodinPos, 5.0f, 5.0f);
        }

        ObjectGuid _fighter;
        uint32 _finalChallenger = 0;
        bool _introDone = false;
        bool _firstCall = true;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_arena_of_annihilation_InstanceMapScript(map);
    }
};

// 212974 - Tiger Temple Gong
class go_tiger_temple_gong : public GameObjectScript
{
public:
    go_tiger_temple_gong() : GameObjectScript("go_tiger_temple_gong") { }

    bool OnGossipHello(Player* player, GameObject* go) override
    {
        if (InstanceScript* instance = go->GetInstanceScript())
        {
            go->SendCustomAnim(0);
            go->PlayDirectSound(SOUND_GONG);
            instance->SetData(DATA_GONG, 0);
        }

        CloseGossipMenuFor(player);
        return true;
    }
};

void AddSC_instance_arena_of_annihilation()
{
    new instance_arena_of_annihilation();
    new go_tiger_temple_gong();
}
