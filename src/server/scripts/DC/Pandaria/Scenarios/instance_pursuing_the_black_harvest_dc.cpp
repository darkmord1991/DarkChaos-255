/*
 * Pursuing the Black Harvest (map 1112) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (instance_pursuing_the_black_harvest.cpp and
 * pursuing_the_black_harvest.cpp of src/server/scripts/Pandaria/Scenarios/IsleOfThunder at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_pursuing_the_black_harvest    map 1112
 *
 * Seven stages:
 *   Enter the Black Temple         the Ashtongue in the courtyard. Whoever is beaten yields.
 *   Follow Akama                   to a scroll in his halls and on to the Shrine of Lost Souls. He waits for everybody.
 *   Uncover the Council's Plan     lost souls, then a memory of the two warlocks at the reliquary
 *   Defeat the Essence of Order    the boss of the shrine
 *   Escape the Shrine              it has freed the demons
 *   The Den of Mortal Delights     up to a gateway
 *   Defeat Kanrethad Ebonlocke     on the summit
 *
 * DC deltas vs LoA:
 *   * For every class and one to three players. MoP: one warlock alone, disguised among the demons.
 *   * "Search for signs" and "Follow Akama" are one stage, "Plunder the Den" and "Head for the summit" too. Akama reads
 *     the scroll; the treasures of the den, the traps and MoP's servants on patrol are not here.
 *   * The memory of the reliquary has words of its own: MoP shows it as a scene without any.
 *   * The gateway to the summit takes everybody along after a countdown, and Kanrethad comes by himself.
 *   * Whoever comes back into the temple is brought to the group's last resting place.
 */

#include "Creature.h"
#include "CreatureAI.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "pandaria_scenario.h"
#include "pursuing_the_black_harvest_dc.h"
#include <algorithm>
#include <iterator>
#include <vector>

using namespace BlackHarvest;

namespace
{
enum Texts
{
    // Akama. From 20 up for a group with a warlock, or lines of our own
    SAY_AKAMA_STOP              = 0,
    SAY_AKAMA_WAIT              = 1,
    SAY_AKAMA_MONTHS            = 2,
    SAY_AKAMA_FOLLOW_ME         = 3,
    SAY_AKAMA_TRUST             = 4,
    SAY_AKAMA_DAMAGE            = 5,
    SAY_AKAMA_SHRINE            = 6,
    SAY_AKAMA_CAUTION           = 7,
    SAY_AKAMA_MY_MEN            = 8,
    SAY_AKAMA_STOP_WARLOCK      = 20,
    SAY_AKAMA_TRUST_WARLOCK     = 21,
    SAY_AKAMA_CAUTION_WARLOCK   = 22,
    SAY_AKAMA_SCROLL            = 23,
    SAY_AKAMA_KEEP_CLOSE        = 24,

    // The memory of Kanrethad and Jubeka
    SAY_MEMORY_LOOK             = 0,
    SAY_MEMORY_SUMMIT           = 1,
    SAY_MEMORY_PROMISE          = 2,
    SAY_MEMORY_ONE_YEAR         = 0,
    SAY_MEMORY_I_KNOW           = 1,

    EMOTE_GATEWAY               = 0,

    // The end
    SAY_KANRETHAD_NOTHING       = 5,
    SAY_KANRETHAD_SAD_TALE      = 6,
    SAY_KANRETHAD_JUBEKA        = 7,
    SAY_KANRETHAD_BANISHED      = 8,
    SAY_JUBEKA_ASKED_ME         = 0,
    SAY_JUBEKA_IT_HAD_TO_END    = 1,
    SAY_JUBEKA_NOW_GO           = 2,
    SAY_JUBEKA_SMALL_TASTE      = 20
};

enum Spells
{
    SPELL_TRUSTED               = 134206,       // 40 % faster
    SPELL_GHOST_VISUAL          = 22650,
    SPELL_DEMONIC_GRASP         = 139142,
    SPELL_ETERNAL_BANISHMENT    = 139186,
    SPELL_FEL_ENERGY            = 140164
};

enum WorldStates
{
    WORLD_STATE_STAGE_ENTER     = 9980,
    WORLD_STATE_STAGE_AKAMA     = 9981,
    WORLD_STATE_STAGE_SHRINE    = 9982,
    WORLD_STATE_STAGE_ESSENCE   = 9983,
    WORLD_STATE_STAGE_ESCAPE    = 9984,
    WORLD_STATE_STAGE_DEN       = 9985,
    WORLD_STATE_STAGE_SUMMIT    = 9986,
    WORLD_STATE_COMPLETED       = 9987,
    WORLD_STATE_KANRETHAD_IN    = 9988,         // seconds
    WORLD_STATE_GATEWAY_IN      = 9989          // seconds
};

ObjectData const creatureData[] =
{
    { NPC_AKAMA,            DATA_AKAMA     },
    { NPC_ESSENCE_OF_ORDER, DATA_ESSENCE   },
    { NPC_KANRETHAD,        DATA_KANRETHAD },
    { NPC_JUBEKA,           DATA_JUBEKA    },
    { 0,                    0              }
};

Position const Entrance = { 711.2f, 990.0f, 53.55f, 4.66f };
Position const TempleGate = { 703.8f, 556.0f, 112.7f, 4.7f };

uint32 const PointScroll = 5;
uint32 const PointOnTheWay = 7;

Position const AkamaWay[] =
{
    { 747.29f, 514.64f, 112.84f, 4.99f },
    { 745.15f, 498.72f, 112.76f, 4.52f },
    { 703.29f, 462.86f, 112.74f, 3.84f },
    { 704.51f, 394.93f, 113.16f, 4.70f },
    { 704.00f, 375.43f, 125.05f, 4.68f },
    { 703.24f, 357.72f, 125.15f, 4.63f },
    { 724.33f, 354.70f, 125.16f, 6.20f },
    { 762.46f, 309.34f, 125.09f, 5.46f },
    { 781.58f, 297.84f, 112.80f, 5.77f },
    { 808.19f, 235.39f, 112.75f, 5.11f },
    { 808.52f, 220.40f, 112.76f, 4.73f }
};

uint32 const LastPoint = uint32(std::size(AkamaWay)) - 1;
uint32 const PointBasement = 20;

Position const AkamaAfterShrine = { 751.6f, 163.2f, 110.75f, 4.7f };
Position const Basement = { 751.75f, 225.62f, 67.1f, 1.53f };

Position const ShrineRest = { 808.2f, 232.0f, 112.75f, 4.7f };
Position const Reliquary = { 498.0f, 163.0f, 95.1f, 1.57f };
Position const KanrethadMemory = { 495.0f, 186.0f, 95.1f, 0.0f };
Position const JubekaMemory = { 502.0f, 186.0f, 95.1f, 3.14f };

// Through the den: where the flag leads, and where the fallen get up
Position const DenWay[] =
{
    { 811.7f, 219.7f, 113.0f, 1.57f },
    { 851.0f, 393.0f, 113.0f, 0.0f  },
    { 911.0f, 385.0f, 117.0f, 1.57f },
    { 912.0f, 464.0f, 113.0f, 1.57f },
    { 912.0f, 537.0f, 139.4f, 3.14f },
    { 838.0f, 533.0f, 166.0f, 4.4f  },
    { 809.5f, 463.8f, 193.0f, 4.7f  },
    { 827.0f, 425.0f, 193.0f, 5.9f  },
    { 928.9f, 382.0f, 193.0f, 5.1f  },
    { 949.3f, 222.0f, 192.4f, 4.7f  },
    { 945.0f, 168.0f, 195.0f, 4.7f  }
};

Position const DenGateway = { 945.0f, 158.0f, 196.4f, 1.55f };

float const SummitFloor = 353.0f;
Position const Summit = { 672.0f, 262.0f, 353.4f, 1.8f };
Position const SummitMiddle = { 660.0f, 308.0f, 354.0f, 0.0f };
Position const KanrethadGateway = { 645.96f, 305.97f, 353.67f, 6.15f };
Position const JubekaStands = { 663.5f, 284.0f, 353.7f, 1.6f };

float const AkamaWaits = 40.0f;
uint32 const LongestWalk = 25 * IN_MILLISECONDS;        // from one point to the next
uint32 const StepInterval = 1 * IN_MILLISECONDS;
uint32 const IntroTime = 25 * IN_MILLISECONDS;
uint32 const ScrollTime = 9 * IN_MILLISECONDS;
uint32 const ShrineTime = 10 * IN_MILLISECONDS;
uint32 const MemoryTime = 32 * IN_MILLISECONDS;

Seconds const GatewayWait = 10s;
Seconds const KanrethadWait = 20s;
}

class instance_pursuing_the_black_harvest : public InstanceMapScript
{
public:
    instance_pursuing_the_black_harvest() : InstanceMapScript(PBHScriptName, MapBlackHarvest) { }

    struct instance_pursuing_the_black_harvest_InstanceMapScript : public DCPandaria::ScenarioInstance
    {
        instance_pursuing_the_black_harvest_InstanceMapScript(Map* map) : ScenarioInstance(map,
            {
                { WORLD_STATE_STAGE_ENTER,   "Enter the Black Temple!"                                              },
                { WORLD_STATE_STAGE_AKAMA,   "Follow Akama through his temple!"                                     },
                { WORLD_STATE_STAGE_SHRINE,  "Search the Shrine of Lost Souls for the plan of the two warlocks!"    },
                { WORLD_STATE_STAGE_ESSENCE, "The Essence of Order has awakened!"                                   },
                { WORLD_STATE_STAGE_ESCAPE,  "The demons of the temple are free! Fight your way back to Akama!"     },
                { WORLD_STATE_STAGE_DEN,     "Find the way to the summit through the Den of Mortal Delights!"       },
                { WORLD_STATE_STAGE_SUMMIT,  "Something is drinking fel energy on the summit. Defeat it!"           },
                { WORLD_STATE_COMPLETED,     "Kanrethad Ebonlocke is banished!"                                     }
            }, NPC_KANRETHAD, Entrance), _restPlace(Entrance)
        {
            SetHeaders(DataHeader);
            SetBossNumber(ENCOUNTER_COUNT);
            LoadObjectData(creatureData, nullptr);
        }

        void OnPlayerEnter(Player* player) override
        {
            ScenarioInstance::OnPlayerEnter(player);
            _newcomers.push_back(player->GetGUID());
        }

        void OnCreatureCreate(Creature* creature) override
        {
            ScenarioInstance::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_ASHTONGUE_PRIMALIST:
                case NPC_ASHTONGUE_SHAMAN:
                    _ashtongue.push_back(creature->GetGUID());
                    break;
                case NPC_FREED_IMP:
                case NPC_UNBOUND_NIGHTLORD:
                case NPC_UNBOUND_BONEMENDER:
                case NPC_UNBOUND_CENTURION:
                case NPC_UNBOUND_SUCCUBUS:
                case NPC_UNBOUND_SHIVARRA:
                    _demons.push_back(creature->GetGUID());
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_STAGE)
                return GetStage();

            return ScenarioInstance::GetData(type);
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_AKAMA_ARRIVED:
                    AkamaArrived(data);
                    break;
                case DATA_JUBEKA_APPEARS:
                    LetJubekaAppear();
                    break;
                default:
                    ScenarioInstance::SetData(type, data);
                    break;
            }
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!ScenarioInstance::SetBossState(type, state))
                return false;

            if (state == DONE && type == DATA_ESSENCE && GetStage() == STAGE_ESSENCE)
                StartStage(STAGE_ESCAPE);
            else if (state == DONE && type == DATA_KANRETHAD && !IsFinished())
                BanishKanrethad();

            return true;
        }

        void Update(uint32 diff) override
        {
            ScenarioInstance::Update(diff);
            if (IsFinished())
                return;

            _walkTime += diff;
            if (_stepTimer > diff)
            {
                _stepTimer -= diff;
                return;
            }

            _stepTimer = StepInterval;
            if (!GetAnyPlayer())
                return;

            if (_begunStage != int32(GetStage()))
            {
                _begunStage = int32(GetStage());
                BeginStage();
            }

            BringPlayers();
            switch (GetStage())
            {
                case STAGE_ENTER:
                    UpdateCourtyard();
                    break;
                case STAGE_AKAMA:
                    UpdateAkama();
                    break;
                case STAGE_SHRINE:
                    UpdateShrine();
                    break;
                case STAGE_ESSENCE:
                    PutAkama(AkamaWay[LastPoint]);
                    if (GetBossState(DATA_ESSENCE) == DONE)
                        StartStage(STAGE_ESCAPE);
                    break;
                case STAGE_ESCAPE:
                    UpdateEscape();
                    break;
                case STAGE_DEN:
                    UpdateDen();
                    break;
                case STAGE_SUMMIT:
                    UpdateSummit();
                    break;
                default:
                    break;
            }
        }

    private:
        void SetRestPlace(Position const& where)
        {
            _restPlace = where;
            SetCheckpoint(where);
        }

        bool IsPlayerNear(Position const& where, float range) const
        {
            for (auto const& ref : instance->GetPlayers())
                if (Player const* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster() && player->GetExactDist(&where) < range)
                        return true;

            return false;
        }

        bool IsAnybodyFighting() const
        {
            for (auto const& ref : instance->GetPlayers())
                if (Player const* player = ref.GetSource())
                    if (player->IsInCombat() && !player->IsGameMaster())
                        return true;

            return false;
        }

        // What a stage needs, after the one before it and after a restart of the server alike
        void BeginStage()
        {
            switch (GetStage())
            {
                case STAGE_AKAMA:
                    SetRestPlace(TempleGate);
                    TellAll(_ashtongue, ACTION_MAKE_PEACE);
                    break;
                case STAGE_SHRINE:
                    SetRestPlace(ShrineRest);
                    break;
                case STAGE_ESSENCE:
                    SetRestPlace(Reliquary);
                    if (Creature* essence = GetCreature(DATA_ESSENCE))
                        essence->AI()->DoAction(ACTION_REVEAL);
                    break;
                case STAGE_ESCAPE:
                    SetRestPlace(Reliquary);
                    TellAll(_demons, ACTION_REVEAL);
                    break;
                case STAGE_DEN:
                    SetRestPlace(AkamaAfterShrine);
                    break;
                case STAGE_SUMMIT:
                    SetRestPlace(Summit);
                    break;
                default:
                    break;
            }
        }

        void TellAll(std::vector<ObjectGuid> const& creatures, int32 action)
        {
            for (ObjectGuid const& guid : creatures)
                if (Creature* creature = instance->GetCreature(guid))
                    if (creature->IsAlive() && creature->IsAIEnabled)
                        creature->AI()->DoAction(action);
        }

        void BringTo(Player* player, Position const& where)
        {
            // Not all of them on one spot
            player->NearTeleportTo(where.GetPositionX() + frand(-2.0f, 2.0f), where.GetPositionY() + frand(-2.0f, 2.0f),
                where.GetPositionZ() + 0.3f, where.GetOrientation());
        }

        // Akama's favour for everybody. Who has just come in goes where the others are, and on the summit is only a
        // place for those who went through the gateway or fell down.
        void BringPlayers()
        {
            if (GetStage() == STAGE_ENTER)
            {
                _newcomers.clear();
                return;
            }

            instance->DoForAllPlayers([this](Player* player)
            {
                if (!player->IsAlive() || player->IsGameMaster() || player->GetMovementMgr().IsBeingTeleported())
                    return;

                if (GetStage() < STAGE_SUMMIT && !player->HasAura(SPELL_TRUSTED))
                    player->CastSpell(player, SPELL_TRUSTED, true);

                bool const isNew = std::erase(_newcomers, player->GetGUID()) > 0;
                bool const isBelowSummit = GetStage() == STAGE_SUMMIT &&
                    player->GetPositionZ() < SummitFloor - 15.0f;
                if (isNew || isBelowSummit)
                    BringTo(player, _restPlace);
            });
        }

        // ---------------------------------------------------------------------------------- stage 1

        void UpdateCourtyard()
        {
            ShowWay({ TempleGate }, "The gate of the temple");
            if (IsPlayerNear(TempleGate, 22.0f))
                StartStage(STAGE_AKAMA);
        }

        // ---------------------------------------------------------------------------------- stage 2

        void AkamaSays(uint8 text, Milliseconds delay = 0ms, Player const* target = nullptr)
        {
            DCPandaria::SayIfText(GetCreature(DATA_AKAMA), text, target, delay);
        }

        // For the stages in which he only stands somewhere
        void PutAkama(Position const& where)
        {
            Creature* akama = GetCreature(DATA_AKAMA);
            if (!akama || akama->GetExactDist(&where) < 8.0f)
                return;

            akama->GetMotionMaster()->Clear();
            akama->SetHomePosition(where);
            akama->NearTeleportTo(where.GetPositionX(), where.GetPositionY(), where.GetPositionZ(),
                where.GetOrientation());
        }

        void UpdateAkama()
        {
            Creature* akama = GetCreature(DATA_AKAMA);
            if (!akama)
                return;

            if (!_introSaid)
            {
                ShowWay({ akama->GetPosition() }, "Akama");
                if (!IsPlayerNear(akama->GetPosition(), 35.0f))
                    return;

                _introSaid = true;
                _walkTime = 0;
                Player const* warlock = FindWarlock(instance, false);
                AkamaSays(warlock ? SAY_AKAMA_STOP_WARLOCK : SAY_AKAMA_STOP);
                AkamaSays(SAY_AKAMA_WAIT, 6s);
                AkamaSays(SAY_AKAMA_MONTHS, 11s);
                AkamaSays(SAY_AKAMA_FOLLOW_ME, 17s);
                AkamaSays(warlock ? SAY_AKAMA_TRUST_WARLOCK : SAY_AKAMA_TRUST, 22s, warlock);
                return;
            }

            if (_isWalking)
            {
                // He hangs somewhere.
                if (_walkTime > LongestWalk)
                {
                    Position const& where = AkamaWay[_nextPoint];
                    akama->NearTeleportTo(where.GetPositionX(), where.GetPositionY(), where.GetPositionZ(),
                        where.GetOrientation());
                    AkamaArrived(_nextPoint);
                }
                return;
            }

            ShowWay({ akama->GetPosition() }, "Akama");
            if (_walkTime < _stopTime || !IsPlayerNear(akama->GetPosition(), AkamaWaits))
                return;

            if (!_hasSetOut)
            {
                _hasSetOut = true;
                AkamaSays(SAY_AKAMA_KEEP_CLOSE);
                MoveAkamaTo(0);
            }
            else if (_nextPoint < LastPoint)
                MoveAkamaTo(_nextPoint + 1);
            else
                StartStage(STAGE_SHRINE);
        }

        void MoveAkamaTo(uint32 point)
        {
            Creature* akama = GetCreature(DATA_AKAMA);
            if (!akama)
                return;

            _isWalking = true;
            _walkTime = 0;
            _nextPoint = point;
            akama->SetWalk(false);
            akama->GetMotionMaster()->MovePoint(point, AkamaWay[point], FORCED_MOVEMENT_NONE, 0.0f, true);
        }

        void AkamaArrived(uint32 point)
        {
            if (!_isWalking || point != _nextPoint)
                return;

            _isWalking = false;
            _walkTime = 0;
            _stopTime = 0;
            SetRestPlace(AkamaWay[point]);

            switch (point)
            {
                case PointScroll:
                    AkamaSays(SAY_AKAMA_SCROLL);
                    _stopTime = ScrollTime;
                    break;
                case PointOnTheWay:
                    AkamaSays(SAY_AKAMA_DAMAGE);
                    break;
                case LastPoint:
                {
                    bool const hasWarlock = FindWarlock(instance, false) != nullptr;
                    AkamaSays(SAY_AKAMA_SHRINE);
                    AkamaSays(hasWarlock ? SAY_AKAMA_CAUTION_WARLOCK : SAY_AKAMA_CAUTION, 6s);
                    _stopTime = ShrineTime;
                    break;
                }
                default:
                    break;
            }
        }

        // ---------------------------------------------------------------------------------- stage 3

        void UpdateShrine()
        {
            PutAkama(AkamaWay[LastPoint]);
            if (_memory.empty())
            {
                ShowWay({ Reliquary }, "The reliquary");
                if (IsPlayerNear(Reliquary, 22.0f) && !IsAnybodyFighting())
                    BeginMemory();
                return;
            }

            if (_walkTime < MemoryTime)
                return;

            for (ObjectGuid const& guid : _memory)
                if (Creature* ghost = instance->GetCreature(guid))
                    ghost->DespawnOrUnsummon();

            _memory.clear();
            StartStage(STAGE_ESSENCE);
        }

        // What the two warlocks said here a year ago
        void BeginMemory()
        {
            _walkTime = 0;
            Creature* kanrethad = instance->SummonCreature(NPC_KANRETHAD_MEMORY, KanrethadMemory);
            Creature* jubeka = instance->SummonCreature(NPC_JUBEKA_MEMORY, JubekaMemory);
            for (Creature* ghost : { kanrethad, jubeka })
            {
                if (!ghost)
                    continue;

                ghost->CastSpell(ghost, SPELL_GHOST_VISUAL, true);
                _memory.push_back(ghost->GetGUID());
            }

            if (_memory.empty())
            {
                StartStage(STAGE_ESSENCE);
                return;
            }

            DCPandaria::SayIfText(kanrethad, SAY_MEMORY_LOOK, nullptr, 1s);
            DCPandaria::SayIfText(jubeka, SAY_MEMORY_ONE_YEAR, nullptr, 9s);
            DCPandaria::SayIfText(kanrethad, SAY_MEMORY_SUMMIT, nullptr, 16s);
            DCPandaria::SayIfText(kanrethad, SAY_MEMORY_PROMISE, nullptr, 23s);
            DCPandaria::SayIfText(jubeka, SAY_MEMORY_I_KNOW, nullptr, 28s);
        }

        // ---------------------------------------------------------------------------------- stage 5

        void UpdateEscape()
        {
            PutAkama(AkamaAfterShrine);
            ShowWay({ AkamaAfterShrine }, "Akama");

            Creature* akama = GetCreature(DATA_AKAMA);
            if (!akama || !IsPlayerNear(AkamaAfterShrine, 25.0f))
                return;

            AkamaSays(SAY_AKAMA_MY_MEN, 0ms, GetAnyPlayer());
            akama->SetWalk(false);
            akama->GetMotionMaster()->MovePoint(PointBasement, Basement, FORCED_MOVEMENT_NONE, 0.0f, true);
            _walkTime = 0;
            StartStage(STAGE_DEN);
        }

        // ---------------------------------------------------------------------------------- stage 6

        void UpdateDen()
        {
            // He is out of sight.
            if (_walkTime > 12 * IN_MILLISECONDS)
                if (Creature* akama = GetCreature(DATA_AKAMA))
                    akama->DespawnOrUnsummon();

            if (IsCountdownRunning())
            {
                if (IsPlayerNear(DenGateway, 3.0f))
                    SkipCountdown();
                return;
            }

            uint32 const last = uint32(std::size(DenWay)) - 1;
            for (uint32 point = last; point > _denPoint; --point)
                if (IsPlayerNear(DenWay[point], 14.0f))
                {
                    _denPoint = point;
                    break;
                }

            // Not before the fight there is over: the fallen would get up among the demons.
            if (_denRest < _denPoint && !IsAnybodyFighting() && IsPlayerNear(DenWay[_denPoint], 14.0f))
            {
                _denRest = _denPoint;
                SetRestPlace(DenWay[_denRest]);
            }

            ShowWay({ DenWay[std::min(_denPoint + 1, last)] }, "The way to the summit");
            if (_denPoint < last || IsAnybodyFighting())
                return;

            if (TempSummon* gateway = instance->SummonCreature(NPC_DEMONIC_GATEWAY, DenGateway))
            {
                gateway->DespawnOrUnsummon(20s);
                DCPandaria::SayIfText(gateway, EMOTE_GATEWAY, nullptr, 1s);
            }

            StartCountdown(WORLD_STATE_GATEWAY_IN, GatewayWait, [this]
            {
                StartStage(STAGE_SUMMIT);
                instance->DoForAllPlayers([this](Player* player)
                {
                    if (player->IsAlive() && !player->GetMovementMgr().IsBeingTeleported())
                        BringTo(player, Summit);
                });
            });
        }

        // ---------------------------------------------------------------------------------- stage 7

        void UpdateSummit()
        {
            // Beaten before a restart of the server, or before the last words were said
            if (GetBossState(DATA_KANRETHAD) == DONE)
            {
                if (!_isEnding)
                    BanishKanrethad();
                return;
            }

            if (GetCreature(DATA_KANRETHAD))
                return;

            ShowWay({ SummitMiddle }, "The soulwell");
            if (IsCountdownRunning())
            {
                if (IsPlayerNear(SummitMiddle, 20.0f))
                    SkipCountdown();
                return;
            }

            StartCountdown(WORLD_STATE_KANRETHAD_IN, KanrethadWait, [this]
            {
                if (TempSummon* gateway = instance->SummonCreature(NPC_DEMONIC_GATEWAY, KanrethadGateway))
                    gateway->DespawnOrUnsummon(12s);

                instance->SummonCreature(NPC_KANRETHAD, KanrethadGateway);
            });
        }

        void LetJubekaAppear()
        {
            Creature* jubeka = GetCreature(DATA_JUBEKA);
            if (!jubeka || jubeka->IsVisible())
                return;

            jubeka->SetVisible(true);
            jubeka->SetWalk(false);
            jubeka->SetHomePosition(JubekaStands);
            jubeka->GetMotionMaster()->MovePoint(0, JubekaStands);
            DCPandaria::SayIfText(GetCreature(DATA_KANRETHAD), SAY_KANRETHAD_JUBEKA, nullptr, 2s);
        }

        // He is beaten, but it takes Jubeka to make an end of it.
        void BanishKanrethad()
        {
            _isEnding = true;
            DCPandaria::SayIfText(GetCreature(DATA_KANRETHAD), SAY_KANRETHAD_NOTHING, nullptr, 1s);
            DCPandaria::SayIfText(GetCreature(DATA_KANRETHAD), SAY_KANRETHAD_SAD_TALE, nullptr, 7s);

            scheduler.Schedule(8s, [this](TaskContext const& /*context*/)
            {
                Creature* kanrethad = GetCreature(DATA_KANRETHAD);
                if (!kanrethad)
                    return;

                instance->DoForAllPlayers([kanrethad](Player* player)
                {
                    if (player->IsAlive() && !player->IsGameMaster())
                        kanrethad->AddAura(SPELL_DEMONIC_GRASP, player);
                });
            }).Schedule(10s, [this](TaskContext const& /*context*/)
            {
                LetJubekaAppear();
            }).Schedule(14s, [this](TaskContext const& /*context*/)
            {
                Creature* jubeka = GetCreature(DATA_JUBEKA);
                Creature* kanrethad = GetCreature(DATA_KANRETHAD);
                DCPandaria::SayIfText(jubeka, SAY_JUBEKA_ASKED_ME);
                if (jubeka && kanrethad)
                {
                    jubeka->SetFacingToObject(kanrethad);
                    jubeka->CastSpell(kanrethad, SPELL_ETERNAL_BANISHMENT, false);
                }
            }).Schedule(18s, [this](TaskContext const& /*context*/)
            {
                Creature* kanrethad = GetCreature(DATA_KANRETHAD);
                if (!kanrethad)
                    return;

                // The look of it, in case her spell met something in the way
                if (!kanrethad->HasAura(SPELL_ETERNAL_BANISHMENT))
                    kanrethad->AddAura(SPELL_ETERNAL_BANISHMENT, kanrethad);
                DCPandaria::SayIfText(kanrethad, SAY_KANRETHAD_BANISHED);
            }).Schedule(22s, [this](TaskContext const& /*context*/)
            {
                // Nobody is there for the credit: UpdateSummit plays the end again for whoever comes back.
                if (!instance->HavePlayers())
                {
                    _isEnding = false;
                    return;
                }

                if (Creature* kanrethad = GetCreature(DATA_KANRETHAD))
                    kanrethad->DespawnOrUnsummon();

                FinishScenario();
                PraiseGroup();
            });
        }

        void PraiseGroup()
        {
            Creature* jubeka = GetCreature(DATA_JUBEKA);
            if (!jubeka)
                return;

            bool const hasWarlock = FindWarlock(instance, false) != nullptr;
            DCPandaria::SayIfText(jubeka, hasWarlock ? SAY_JUBEKA_SMALL_TASTE : SAY_JUBEKA_IT_HAD_TO_END, nullptr, 2s);
            DCPandaria::SayIfText(jubeka, SAY_JUBEKA_NOW_GO, nullptr, 11s);
            if (!hasWarlock)
                return;

            scheduler.Schedule(6s, [this](TaskContext const& /*context*/)
            {
                Creature* jubeka = GetCreature(DATA_JUBEKA);
                if (!jubeka)
                    return;

                instance->DoForAllPlayers([jubeka](Player* player)
                {
                    if (player->IsAlive() && player->IsClass(CLASS_WARLOCK))
                        jubeka->AddAura(SPELL_FEL_ENERGY, player);
                });
            });
        }

        std::vector<ObjectGuid> _ashtongue;
        std::vector<ObjectGuid> _demons;            // of the temple, not those the bosses call
        std::vector<ObjectGuid> _memory;            // the two ghosts while they talk
        std::vector<ObjectGuid> _newcomers;

        Position _restPlace;
        int32 _begunStage = -1;
        uint32 _stepTimer = StepInterval;
        uint32 _walkTime = 0;                       // since Akama or a scene began to do something
        uint32 _stopTime = IntroTime;               // how long Akama stays where he is
        uint32 _nextPoint = 0;
        uint32 _denPoint = 0;
        uint32 _denRest = 0;                    // the last of them that is won
        bool _introSaid = false;
        bool _hasSetOut = false;
        bool _isWalking = false;
        bool _isEnding = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_pursuing_the_black_harvest_InstanceMapScript(map);
    }
};

void AddSC_instance_pursuing_the_black_harvest()
{
    // Shinfel Blightsworn in the Tavern in the Mists. She stands inside too.
    DCPandaria::AddScenarioGuide({ 873400, MapBlackHarvest, 230,
        "Take us to the Black Temple. (Scenario \"Pursuing the Black Harvest\", 1 to 3 players)",
        { 711.2f, 990.0f, 53.55f, 4.66f }, WorldLocation(870, 827.0f, -166.0f, 415.6f, 0.0f), TEAM_NEUTRAL });

    new instance_pursuing_the_black_harvest();
}
