/*
 * Troves of the Thunder King (map 1135) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (instance_thunder_king_citadel.cpp and thunder_king_citadel.cpp of src/server/scripts/Pandaria at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_troves_of_the_thunder_king    map 1135
 *   npc_tkc_taoshi                         creature 70320: starts the raid and ends it early
 *   go_tkc_treasure                        gameobjects 218757, 218772, 218889 (chests), 218949 (the burial troves)
 *   go_tkc_lever                           gameobjects 218885, 218886
 *
 * A raid against the clock. Taoshi opens the gate, and four halls full of chests lie behind it, each with its traps:
 *   The hall of lightning     the ground between the pillars burns, stone sentinels strike whoever walks past
 *   The guarded hall          Zandalari on patrol, totems whose beam calls them, runes and tiles in the floor
 *   The sunken hall           more pillars, and stone sentries
 *   The vault                 everything at once, and God-Hulk Gulkan
 * When the time is up everybody is brought to the burial troves, where every key opens one. Keys lie in golden chests,
 * and Gulkan has one.
 *
 * DC deltas vs LoA:
 *   * Eight minutes instead of five: the gates open by themselves when nobody pulls the lever, and playerbots do not.
 *   * One to three players share the treasure of the copy. In MoP everybody is alone.
 *   * MoP sells the way in: a Key to the Palace of Lei Shen once a week. Here a player has one share of the treasure a
 *     day. It is taken with the first chest, so who only looks around loses nothing.
 *   * MoP's golden chests give Burial Trove Keys as items. Here the instance counts them, they belong to the group.
 *   * The gate of the sunken hall opens when the sentry before it has fallen. LoA has levers for all but one gate.
 *   * After Gulkan's death Taoshi comes and ends the raid for those who have enough.
 */

#include "Chat.h"
#include "Creature.h"
#include "CreatureScript.h"
#include "GameObject.h"
#include "GameObjectScript.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "StringFormat.h"
#include "TemporarySummon.h"
#include "WorldSession.h"
#include "../pandaria_script_helpers.h"
#include "pandaria_scenario.h"
#include "troves_of_the_thunder_king_dc.h"
#include <algorithm>
#include <array>

using namespace ThunderKingTroves;

namespace
{
enum Stages
{
    STAGE_GATE                  = 0,
    STAGE_LIGHTNING             = 1,
    STAGE_GUARDED               = 2,
    STAGE_SUNKEN                = 3,
    STAGE_VAULT                 = 4,
    STAGE_COUNT                                 // without the last one, the finished raid
};

enum Texts
{
    // Taoshi
    SAY_GATE_OPEN               = 0,
    SAY_KEEP_MOVING             = 1,
    SAY_ONE_MINUTE              = 2,
    SAY_PULL_OUT                = 3,
    SAY_HULK_HAS_FALLEN         = 4,

    // Tenwu
    SAY_WITH_KEYS               = 0,
    SAY_WITHOUT_KEYS            = 1
};

enum WorldStates
{
    WORLD_STATE_GATE            = 9960,
    WORLD_STATE_LIGHTNING       = 9961,
    WORLD_STATE_GUARDED         = 9962,
    WORLD_STATE_SUNKEN          = 9963,
    WORLD_STATE_VAULT           = 9964,
    WORLD_STATE_FINISHED        = 9965,
    WORLD_STATE_RAID_BEGINS     = 9966,         // seconds
    WORLD_STATE_TIME_LEFT       = 9967,
    WORLD_STATE_NEXT_GATE       = 9968,
    WORLD_STATE_KEYS            = 9969,
    WORLD_STATE_TREASURES       = 9970
};

enum PersistentData
{
    PERSISTENT_TIME_LEFT        = 1,            // seconds
    PERSISTENT_CLOCK_RUNS,
    PERSISTENT_KEYS,
    PERSISTENT_TREASURES,
    PERSISTENT_HULK_DEAD,
    PERSISTENT_SHARES,                          // the players who have a share in this copy, one row for each
    PERSISTENT_COUNT            = PERSISTENT_SHARES + DCPandaria::ScenarioMaxPlayers
};

enum Quests
{
    QUEST_TODAYS_SHARE          = 306131        // nobody gives it: it remembers until the next day
};

enum Objects
{
    GO_TREASURE_CHEST           = 218757,
    GO_GOLDEN_CHEST             = 218772,
    GO_GOLDEN_CHEST_WITH_TRAP   = 218889,
    GO_BURIAL_TROVE             = 218949,

    GO_LEVER_LIGHTNING          = 218885,
    GO_LEVER_GUARDED            = 218886
};

struct Gate
{
    uint32 Entry;
    uint32 OpenFrom;                            // the stage
};

std::array<Gate, 6> const Gates =
{{
    { 218934, STAGE_LIGHTNING },
    { 218936, STAGE_GUARDED   },
    { 218935, STAGE_GUARDED   },
    { 218938, STAGE_SUNKEN    },
    { 218937, STAGE_SUNKEN    },
    { 218940, STAGE_VAULT     }
}};

struct Hall
{
    Position Checkpoint;                        // where the fallen get up
    uint32 GateOpensAt;                         // seconds before the end the way on opens in any case, 0: there is none
    Position WayOn;
    char const* WayOnName;
};

std::array<Hall, STAGE_COUNT> const Halls =
{{
    { { -270.0f, 1210.0f, 127.8f, 0.0f  },   0, { },                               ""                     },
    { { -270.0f, 1210.0f, 127.8f, 0.0f  }, 390, { -20.0f, 1227.2f, 127.6f, 0.0f }, "The lever of the gate" },
    { {   20.0f, 1210.0f, 133.8f, 0.0f  }, 240, { 189.4f, 1120.3f, 127.6f, 0.0f }, "The lever of the gate" },
    { {  162.0f, 1082.0f, 133.8f, 4.71f }, 120, { 106.6f, 940.0f, 127.6f, 0.0f  }, "The gate to the vault" },
    { {  107.0f, 924.0f, 139.8f, 4.71f  },   0, { 162.2f, 812.1f, 139.6f, 0.0f  }, "God-Hulk Gulkan"       }
}};

Seconds const TimeToPrepare = 60s;
uint32 const RaidTime = 480;                    // seconds, and the next two
uint32 const TimeOfKeepMoving = 300;
uint32 const TimeOfLastMinute = 60;
uint32 const SaveInterval = 15;

uint32 const MostKeys = 6;                      // as many as there are burial troves

float const RaidBeginsX = -254.0f;              // behind the first gate
float const TrovesBeginX = -330.0f;             // the hall of the burial troves lies west of it
float const GuardedHallY = 1115.0f;             // and all of it is north of this
Position const TrovesArrival = { -452.0f, 1061.0f, 133.9f, 1.58f };
Position const GateSentryPost = { 106.6f, 935.1f, 139.7f, 0.0f };
Position const TaoshiInVault = { 162.0f, 824.0f, 139.8f, 1.57f };
float const TenwuSpeaksRange = 40.0f;

struct TrovesInstance : public DCPandaria::ScenarioInstance
{
    TrovesInstance(Map* map) : ScenarioInstance(map,
        {
            { WORLD_STATE_GATE,      "Tell Taoshi when you are ready for the raid."                                 },
            { WORLD_STATE_LIGHTNING, "Eight minutes! Take all you can. A lever at the far end opens the next gate." },
            { WORLD_STATE_GUARDED,   "The guarded hall is open. Mind the red beams!"                                },
            { WORLD_STATE_SUNKEN,    "The sunken hall is open. A stone sentry guards the way to the vault."         },
            { WORLD_STATE_VAULT,     "The vault is open. God-Hulk Gulkan has a key to the burial troves!"           },
            { WORLD_STATE_FINISHED,  "The raid is over. Every key you found opens a burial trove."                  }
        }, NPC_TENWU, Halls[STAGE_GATE].Checkpoint)
    {
        SetHeaders(DataHeader);
        SetPersistentDataCount(PERSISTENT_COUNT);
    }

    void OnCreatureCreate(Creature* creature) override
    {
        ScenarioInstance::OnCreatureCreate(creature);
        switch (creature->GetEntry())
        {
            case NPC_TAOSHI:
                (creature->IsSummon() ? _taoshiInVault : _taoshi) = creature->GetGUID();
                break;
            case NPC_TENWU:
                _tenwu = creature->GetGUID();
                break;
            case NPC_GOD_HULK_GULKAN:
                _gulkan = creature->GetGUID();
                break;
            case NPC_STONE_SENTRY:
                if (creature->GetExactDist2d(&GateSentryPost) < 5.0f)
                    _gateSentry = creature->GetGUID();
                break;
            case NPC_STONE_WATCHER:
            case NPC_ZANDALARI_VENOMBLADE:
            case NPC_ZANDALARI_ARCWEAVER:
                if (creature->GetPositionX() > 0.0f && creature->GetPositionY() > GuardedHallY)
                    _hallGuards.push_back(creature->GetGUID());
                break;
            default:
                break;
        }
    }

    void OnGameObjectCreate(GameObject* go) override
    {
        ScenarioInstance::OnGameObjectCreate(go);
        for (Gate const& gate : Gates)
        {
            if (gate.Entry != go->GetEntry())
                continue;

            _gates.push_back(go->GetGUID());
            if (GetStage() >= gate.OpenFrom)
                go->SetGoState(GO_STATE_ACTIVE);
        }
    }

    void Update(uint32 diff) override
    {
        ScenarioInstance::Update(diff);

        // Nothing runs while nobody is there.
        if (!instance->GetPlayersCountExceptGMs())
            return;

        _stepTime += diff;
        if (_stepTime < IN_MILLISECONDS)
            return;

        _stepTime -= IN_MILLISECONDS;
        if (IsFinished())
            UpdateTroves();
        else if (GetStage() == STAGE_GATE)
            WaitForStart();
        else
            UpdateRaid();
    }

    // ------------------------------------------------------------------------------------------ what players do

    bool IsWaiting() const { return GetStage() == STAGE_GATE; }
    bool IsRaid() const { return !IsWaiting() && !IsFinished(); }
    bool CanCatchUp() const { return IsRaid() && GetStage() > STAGE_LIGHTNING; }
    bool CanEndEarly() const { return IsRaid() && GetPersistentData(PERSISTENT_HULK_DEAD); }

    void StartRaid()
    {
        if (!IsWaiting())
            return;

        StopCountdown();
        StorePersistentData(PERSISTENT_TIME_LEFT, RaidTime);
        _timeLeft = RaidTime;
        ShowWorldState(WORLD_STATE_TIME_LEFT, _timeLeft);
        OpenNextHall();
        Say(_taoshi, SAY_GATE_OPEN);
    }

    void PullLever(uint32 lever)
    {
        if ((lever == GO_LEVER_LIGHTNING && GetStage() == STAGE_LIGHTNING)
            || (lever == GO_LEVER_GUARDED && GetStage() == STAGE_GUARDED))
            OpenNextHall();
    }

    void BringToCheckpoint(Player* player)
    {
        if (CanCatchUp())
            Teleport(player, GetHallCheckpoint());
    }

    // The time is up, or Taoshi was asked to end it.
    void EndRaid()
    {
        if (!IsRaid())
            return;

        StorePersistentData(PERSISTENT_TIME_LEFT, 0);
        ShowWorldState(WORLD_STATE_TIME_LEFT, 0);
        ShowWorldState(WORLD_STATE_NEXT_GATE, 0);
        Say(_taoshi, SAY_PULL_OUT);
        // Nothing for whoever only stood behind the first gate.
        FinishScenario(GetPersistentData(PERSISTENT_TREASURES) || GetPersistentData(PERSISTENT_HULK_DEAD));
        BringToTroves();
    }

    // False if the chest stays closed for this player
    bool TakeTreasure(Player* player, GameObject* chest)
    {
        bool const isTrove = chest->GetEntry() == GO_BURIAL_TROVE;
        if (isTrove != IsFinished() || IsWaiting())
            return Refuse(player, isTrove ? "Not before the raid is over." : "The time for this is over.");

        if (!HasShare(player))
            return false;

        // A chest asks here for each click, and also when somebody has left something in it.
        if (_opened.count(chest->GetGUID()))
            return true;

        uint32 const keys = GetPersistentData(PERSISTENT_KEYS);
        if (isTrove)
        {
            if (!keys)
                return Refuse(player, "You have no Burial Trove Key left.");

            SetKeys(keys - 1);
        }
        else if (chest->GetEntry() != GO_TREASURE_CHEST && keys < MostKeys)
        {
            SetKeys(keys + 1);
            Announce("A Burial Trove Key lies in the golden chest!");
        }

        _opened.insert(chest->GetGUID());
        uint32 const treasures = GetPersistentData(PERSISTENT_TREASURES) + 1;
        StorePersistentData(PERSISTENT_TREASURES, treasures);
        ShowWorldState(WORLD_STATE_TREASURES, treasures);
        return true;
    }

protected:
    void ReadSaveDataMore(std::istringstream& data) override
    {
        ScenarioInstance::ReadSaveDataMore(data);

        _timeLeft = GetPersistentData(PERSISTENT_TIME_LEFT);
        ShowWorldState(WORLD_STATE_TIME_LEFT, _timeLeft);
        ShowWorldState(WORLD_STATE_KEYS, GetPersistentData(PERSISTENT_KEYS));
        ShowWorldState(WORLD_STATE_TREASURES, GetPersistentData(PERSISTENT_TREASURES));
        SetCheckpoint(IsFinished() ? TrovesArrival : GetHallCheckpoint());
    }

private:
    void Say(ObjectGuid const& guid, uint8 text)
    {
        DCPandaria::SayIfText(instance->GetCreature(guid), text);
    }

    // ------------------------------------------------------------------------------------------ the raid

    void WaitForStart()
    {
        if (!IsCountdownRunning())
            StartCountdown(WORLD_STATE_RAID_BEGINS, TimeToPrepare, [this] { StartRaid(); });
    }

    // The place in the vault is beside its sentry: not while he lives.
    Position const& GetHallCheckpoint() const
    {
        uint32 const stage = GetStage();
        return Halls[stage == STAGE_VAULT && !IsDead(_gateSentry) ? uint32(STAGE_SUNKEN) : stage].Checkpoint;
    }

    void OpenNextHall()
    {
        uint32 const stage = GetStage() + 1;
        StartStage(stage);
        SetCheckpoint(GetHallCheckpoint());
        ShowWorldState(WORLD_STATE_NEXT_GATE, 0);

        for (ObjectGuid const& guid : _gates)
            if (GameObject* go = instance->GetGameObject(guid))
                for (Gate const& gate : Gates)
                    if (gate.Entry == go->GetEntry() && gate.OpenFrom == stage)
                        go->SetGoState(GO_STATE_ACTIVE);
    }

    void UpdateRaid()
    {
        // The clock starts when the first one is through the gate: nobody gets anything for waiting in front of it.
        if (!GetPersistentData(PERSISTENT_CLOCK_RUNS))
        {
            if (!IsAnyoneInside())
                return;

            StorePersistentData(PERSISTENT_CLOCK_RUNS, 1);
        }

        if (_timeLeft <= 1)
        {
            EndRaid();
            return;
        }

        --_timeLeft;
        ShowWorldState(WORLD_STATE_TIME_LEFT, _timeLeft);
        if (_timeLeft % SaveInterval == 0)
            StorePersistentData(PERSISTENT_TIME_LEFT, _timeLeft);

        if (_timeLeft == TimeOfKeepMoving)
            Say(_taoshi, SAY_KEEP_MOVING);
        else if (_timeLeft == TimeOfLastMinute)
            Say(_taoshi, SAY_ONE_MINUTE);

        Hall const& hall = Halls[GetStage()];
        if (GetStage() == STAGE_VAULT)
            UpdateVault();
        else if (_timeLeft <= hall.GateOpensAt || IsWayOnFree())
        {
            OpenNextHall();
            return;
        }
        else
            ShowWorldState(WORLD_STATE_NEXT_GATE, _timeLeft - hall.GateOpensAt);

        if (!GetPersistentData(PERSISTENT_HULK_DEAD))
            ShowWay({ hall.WayOn }, hall.WayOnName);
    }

    bool IsAnyoneInside() const
    {
        for (auto const& ref : instance->GetPlayers())
            if (Player* player = ref.GetSource())
                if (!player->IsGameMaster() && player->GetPositionX() > RaidBeginsX)
                    return true;

        return false;
    }

    bool IsDead(ObjectGuid const& guid) const
    {
        Creature* creature = instance->GetCreature(guid);
        return creature && !creature->IsAlive();
    }

    // Without a lever: the guards of the second hall, the sentry before the gate of the third
    bool IsWayOnFree() const
    {
        switch (GetStage())
        {
            case STAGE_GUARDED:
                return !_hallGuards.empty() && std::all_of(_hallGuards.begin(), _hallGuards.end(),
                    [this](ObjectGuid const& guid) { return IsDead(guid); });
            case STAGE_SUNKEN:
                return IsDead(_gateSentry);
            default:
                return false;
        }
    }

    void UpdateVault()
    {
        SetCheckpoint(GetHallCheckpoint());
        if (!GetPersistentData(PERSISTENT_HULK_DEAD))
        {
            if (!IsDead(_gulkan))
                return;

            StorePersistentData(PERSISTENT_HULK_DEAD, 1);
            SetKeys(std::min(GetPersistentData(PERSISTENT_KEYS) + 1, MostKeys));
            Announce("God-Hulk Gulkan drops a Burial Trove Key!");
        }

        // Also in a copy that was loaded again
        if (!_taoshiInVault)
            if (TempSummon* taoshi = instance->SummonCreature(NPC_TAOSHI, TaoshiInVault))
                DCPandaria::SayIfText(taoshi, SAY_HULK_HAS_FALLEN, nullptr, 2s);
    }

    void SetKeys(uint32 keys)
    {
        StorePersistentData(PERSISTENT_KEYS, keys);
        ShowWorldState(WORLD_STATE_KEYS, keys);
    }

    // ------------------------------------------------------------------------------------------ the shares

    bool Refuse(Player* player, char const* why) const
    {
        ChatHandler(player->GetSession()).SendNotification(why);
        return false;
    }

    // One share of the treasure a day for everybody, taken with the first chest
    bool HasShare(Player* player)
    {
        if (player->IsGameMaster())
            return true;

        uint32 const guid = uint32(player->GetGUID().GetCounter());
        uint32 freeRow = 0;
        for (uint32 row = PERSISTENT_SHARES; row < PERSISTENT_COUNT; ++row)
        {
            uint32 const owner = GetPersistentData(row);
            if (owner == guid)
                return true;

            if (!owner && !freeRow)
                freeRow = row;
        }

        Quest const* share = sObjectMgr->GetQuestTemplate(QUEST_TODAYS_SHARE);
        if (share && !player->SatisfyQuestDay(share, false))
            return Refuse(player, "You have had your share of the treasure today.");

        if (!freeRow)
            return Refuse(player, "Others share the treasure of this raid.");

        StorePersistentData(freeRow, guid);
        if (share)
            player->SetDailyQuestStatus(QUEST_TODAYS_SHARE);

        return true;
    }

    // ------------------------------------------------------------------------------------------ the burial troves

    void Teleport(Player* player, Position const& where)
    {
        if (player->GetMovementMgr().IsBeingTeleported())
            return;

        if (!player->IsAlive())
        {
            player->ResurrectPlayer(1.0f);
            player->SpawnCorpseBones();
        }

        player->CombatStopWithPets(true);
        player->NearTeleportTo(where.GetPositionX(), where.GetPositionY(), where.GetPositionZ(),
            where.GetOrientation());
    }

    // Everybody who is not there yet, also who comes back to a finished copy
    void BringToTroves()
    {
        SetCheckpoint(TrovesArrival);
        instance->DoForAllPlayers([this](Player* player)
        {
            if (!player->IsGameMaster() && player->GetPositionX() > TrovesBeginX)
                Teleport(player, TrovesArrival);
        });
    }

    // Whoever had a share but was away when the raid ended
    void CreditSharers()
    {
        instance->DoForAllPlayers([this](Player* player)
        {
            uint32 const guid = uint32(player->GetGUID().GetCounter());
            for (uint32 row = PERSISTENT_SHARES; row < PERSISTENT_COUNT; ++row)
                if (GetPersistentData(row) == guid && _credited.insert(player->GetGUID()).second)
                    player->KilledMonsterCredit(NPC_TENWU);
        });
    }

    void UpdateTroves()
    {
        BringToTroves();
        CreditSharers();

        // He is there as soon as the hall around him is.
        Creature* tenwu = _hasTenwuSpoken ? nullptr : instance->GetCreature(_tenwu);
        if (!tenwu || !tenwu->SelectNearestPlayer(TenwuSpeaksRange))
            return;

        _hasTenwuSpoken = true;
        DCPandaria::SayIfText(tenwu, GetPersistentData(PERSISTENT_KEYS) ? SAY_WITH_KEYS : SAY_WITHOUT_KEYS, nullptr,
            2s);
    }

    uint32 _stepTime = 0;
    uint32 _timeLeft = 0;                       // seconds
    bool _hasTenwuSpoken = false;

    GuidSet _opened;                            // chests
    GuidSet _credited;
    GuidVector _gates;
    GuidVector _hallGuards;
    ObjectGuid _gateSentry;
    ObjectGuid _gulkan;
    ObjectGuid _taoshi;
    ObjectGuid _taoshiInVault;
    ObjectGuid _tenwu;
};

TrovesInstance* GetTroves(WorldObject* object)
{
    return dynamic_cast<TrovesInstance*>(object->GetInstanceScript());
}

// 70320 - Taoshi, before the first gate and later in the vault
class npc_tkc_taoshi : public CreatureScript
{
public:
    npc_tkc_taoshi() : CreatureScript("npc_tkc_taoshi") { }

    struct npc_tkc_taoshiAI : public ScriptedAI
    {
        npc_tkc_taoshiAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
        }

        void EnterEvadeMode(EvadeReason /*why*/) override { }
        void UpdateAI(uint32 /*diff*/) override { }
    };

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        TrovesInstance* instance = GetTroves(creature);
        if (!instance)
            return false;

        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);
        if (instance->IsWaiting())
            AddGossipItemFor(player, GOSSIP_ICON_BATTLE, "We are ready. Open the gate!", GOSSIP_SENDER_MAIN,
                ActionStart);
        else if (creature->IsSummon() && instance->CanEndEarly())
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "We have enough. Bring us to the burial troves.",
                GOSSIP_SENDER_MAIN, ActionEnd);
        else if (!creature->IsSummon() && instance->CanCatchUp())
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Bring me to the last open gate.", GOSSIP_SENDER_MAIN,
                ActionCatchUp);

        if (!creature->IsSummon())
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Take me back.", GOSSIP_SENDER_MAIN, ActionLeave);

        DCPandaria::SendGossipMenuWithQuests(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        CloseGossipMenuFor(player);
        TrovesInstance* instance = GetTroves(creature);
        if (!instance)
            return true;

        switch (action)
        {
            case ActionStart:
                instance->StartRaid();
                break;
            case ActionEnd:
                if (instance->CanEndEarly())
                    instance->EndRaid();
                break;
            case ActionCatchUp:
                if (player->IsAlive() && !player->IsInCombat())
                    instance->BringToCheckpoint(player);
                break;
            case ActionLeave:
                DCPandaria::LeaveScenario(player);
                break;
            default:
                break;
        }

        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetTKCAI<npc_tkc_taoshiAI>(creature);
    }

private:
    static uint32 const ActionStart = GOSSIP_ACTION_INFO_DEF + 1;
    static uint32 const ActionEnd = GOSSIP_ACTION_INFO_DEF + 2;
    static uint32 const ActionCatchUp = GOSSIP_ACTION_INFO_DEF + 3;
    static uint32 const ActionLeave = GOSSIP_ACTION_INFO_DEF + 4;
};

// The chests and the burial troves: true keeps them closed.
class go_tkc_treasure : public GameObjectScript
{
public:
    go_tkc_treasure() : GameObjectScript("go_tkc_treasure") { }

    bool OnGossipHello(Player* player, GameObject* go) override
    {
        TrovesInstance* instance = GetTroves(go);
        return instance && !instance->TakeTreasure(player, go);
    }
};

// The levers move by themselves, the gates follow the instance.
class go_tkc_lever : public GameObjectScript
{
public:
    go_tkc_lever() : GameObjectScript("go_tkc_lever") { }

    bool OnGossipHello(Player* /*player*/, GameObject* go) override
    {
        if (TrovesInstance* instance = GetTroves(go))
            instance->PullLever(go->GetEntry());

        return false;
    }
};
}

class instance_troves_of_the_thunder_king : public InstanceMapScript
{
public:
    instance_troves_of_the_thunder_king() : InstanceMapScript(TKCScriptName, MapThunderKingsCitadel) { }

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new TrovesInstance(map);
    }
};

void AddSC_instance_troves_of_the_thunder_king()
{
    // Taoshi in Bleak Hollow leads in, Tenwu beside the burial troves leads out.
    for (uint32 const entry : { uint32(NPC_TAOSHI_OUTSIDE), uint32(NPC_TENWU) })
        DCPandaria::AddScenarioGuide({ entry, MapThunderKingsCitadel, 230,
            "Take us into the citadel. (Scenario \"Troves of the Thunder King\", 1 to 3 players)",
            { -299.4f, 1209.9f, 127.8f, 0.03f }, WorldLocation(1064, 6871.3f, 5523.4f, 1.6f, 0.81f), TEAM_NEUTRAL });

    new instance_troves_of_the_thunder_king();
    new npc_tkc_taoshi();
    new go_tkc_treasure();
    new go_tkc_lever();
}
