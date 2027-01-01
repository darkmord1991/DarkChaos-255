/*
 * Blood in the Snow (map 1130) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (instance_blood_in_the_snow.cpp and blood_in_the_snow.cpp of src/server/scripts/Pandaria/Scenarios/BloodInTheSnow
 * at 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_blood_in_the_snow     map 1130
 *
 * Six stages:
 *   Climb Shimmer Ridge        to Mountaineer Grimbolt, through the storm
 *   Stonebeard, Boldbrew,      three captured scouts. Each one is free when the trolls around him are dead, and tells
 *   Forgefellow                where to go next. Mountaineers give cover fire.
 *   End the storm              Farastu in his cave
 *   Victory or death           The Dark Irons storm the village. Hekima the Wise comes in when his trolls are beaten.
 *
 * DC deltas vs LoA:
 *   * Nothing here needs a click. A scout is free by himself when his guards are dead, or when somebody has stood
 *     beside him for a while without a fight.
 *   * The storm is weather, not an aura on every player.
 *   * Cover fire is a buff on every player for the three rescues (MoP: a button for one target at a time).
 *   * The village is there from the beginning, as in MoP, but nobody can fight in it before the storm is over.
 */

#include "Creature.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "Weather.h"
#include "../pandaria_script_helpers.h"
#include "blood_in_the_snow_dc.h"
#include "pandaria_scenario.h"
#include <list>
#include <vector>

using namespace BloodInTheSnow;

namespace
{
enum Texts
{
    SAY_MOIRA_TO_BATTLE         = 7,
    SAY_HEKIMA_WATCHES          = 0
};

enum WorldStates
{
    WORLD_STATE_STAGE_CLIMB     = 9860,
    WORLD_STATE_STAGE_STONEBEARD = 9861,
    WORLD_STATE_STAGE_BOLDBREW  = 9862,
    WORLD_STATE_STAGE_FORGEFELLOW = 9863,
    WORLD_STATE_STAGE_CAVE      = 9864,
    WORLD_STATE_STAGE_VILLAGE   = 9865,
    WORLD_STATE_FINISHED        = 9866,
    WORLD_STATE_TROLLS_LEFT     = 9867
};

uint32 const SPELL_COVER_FIRE = 79522;

// One line of a talk between the king and the queen regent
struct Line
{
    bool IsMoira;
    uint8 Text;
    Milliseconds Pause;                         // after the line before
};

Line const Intro[] =
{
    { false, 0, 3500ms },
    { true,  0, 4600ms },
    { false, 1, 8500ms },
    { true,  1, 4700ms },
    { false, 2, 5900ms },
    { true,  2, 3500ms },
    { false, 3, 8000ms },
    { true,  3, 6250ms },
    { false, 4, 7000ms },
    { true,  4, 6480ms },
    { true,  5, 9300ms },
    { false, 5, 7450ms },
    { true,  6, 3800ms }
};

Line const Outro[] =
{
    { false, 6, 6000ms },
    { true,  8, 4000ms },
    { false, 7, 6700ms },
    { true,  9, 7000ms },
    { false, 8, 7600ms }
};

struct Captive
{
    uint32 Entry;
    Position Lies;                              // his guards stand around it
    float GuardRange;
    Position Stands;
    Position Checkpoint;
    std::vector<Milliseconds> Talk;
};

// In the order of the stages from STAGE_STONEBEARD on
Captive const Captives[] =
{
    { NPC_STONEBEARD,  { -5239.4f, -266.8f, 436.8f, 5.58f }, 20.0f, { -5241.95f, -268.99f, 434.98f, 3.70f },
        { -5243.0f, -274.0f, 435.5f, 1.5f }, { 1500ms, 9s, 17500ms, 26s } },
    { NPC_BOLDBREW,    { -5333.5f, -227.6f, 440.4f, 1.52f }, 20.0f, { -5333.5f, -227.6f, 440.4f, 1.52f },
        { -5327.0f, -223.0f, 441.1f, 3.8f }, { 1500ms, 6s, 14s } },
    { NPC_FORGEFELLOW, { -5268.1f, -116.7f, 435.3f, 4.47f }, 28.0f, { -5270.8f, -127.2f, 434.9f, 5.13f },
        { -5266.0f, -134.0f, 435.0f, 1.8f }, { 1500ms, 6s, 14s } }
};

uint32 const CaptiveCount = uint32(std::size(Captives));

Position const Start = { -5253.9f, -422.7f, 389.6f, 2.04f };
Position const VarianAtStart = { -5252.3f, -418.1f, 390.1f, 3.71f };
Position const MoiraAtStart = { -5257.1f, -421.4f, 390.5f, 0.48f };
Position const MoiraLeaves = { -5264.0f, -426.5f, 391.5f, 3.6f };
Position const Grimbolt = { -5280.0f, -294.5f, 435.0f, 0.65f };
Position const GrimboltsCamp = { -5276.0f, -298.0f, 436.1f, 1.0f };

Position const Farastu = { -5030.7f, -216.3f, 445.1f, 4.37f };
Position const BeforeTheCave = { -5046.0f, -254.0f, 442.7f, 1.2f };

Position const Village = { -5187.0f, -250.0f, 435.1f, 0.0f };
Position const Hekima = { -5169.0f, -254.4f, 435.1f, 2.22f };
Position const MusterPlace = { -5231.0f, -257.0f, 435.1f, 0.1f };
Position const MoiraInBattle = { -5204.0f, -250.5f, 435.7f, 0.0f };
Position const VarianInVillage = { -5200.9f, -246.3f, 435.7f, 0.3f };
Position const EnvoyInVillage = { -5206.0f, -254.5f, 435.7f, 0.5f };

float const VillageRadius = 32.0f;
float const BattleRange = 75.0f;
float const StandsBeside = 8.0f;

struct Fighter
{
    uint32 Entry;
    Position Place;
};

// Where the dump has them in the middle of the battle
Fighter const DarkIrons[] =
{
    { NPC_FLAMEHEARTH, { -5186.1f, -251.4f, 435.1f, 0.07f } },
    { NPC_DOOMBROW,    { -5181.8f, -239.1f, 435.1f, 5.48f } },
    { NPC_FORGEGUARD,  { -5197.4f, -245.1f, 435.1f, 1.35f } },
    { NPC_FORGEGUARD,  { -5190.9f, -244.2f, 435.1f, 5.87f } },
    { NPC_FORGEGUARD,  { -5184.2f, -243.4f, 435.1f, 5.68f } },
    { NPC_FORGEGUARD,  { -5181.6f, -254.0f, 435.1f, 1.78f } },
    { NPC_FORGEGUARD,  { -5177.5f, -238.7f, 435.1f, 4.36f } },
    { NPC_FORGEGUARD,  { -5176.1f, -263.7f, 435.1f, 1.04f } },
    { NPC_FORGEGUARD,  { -5172.4f, -243.8f, 435.1f, 5.09f } },
    { NPC_FORGEGUARD,  { -5170.3f, -253.4f, 435.1f, 2.20f } },
    { NPC_FORGEGUARD,  { -5167.6f, -262.3f, 435.1f, 2.40f } },
    { NPC_FORGEGUARD,  { -5164.1f, -243.6f, 435.1f, 0.89f } }
};

uint32 const FewTrolls = 2;                     // so many left: Hekima comes
Milliseconds const HekimaWaits = 180s;          // or after this time
Seconds const FreeWithoutFight = 15s;
uint32 const StepInterval = 1 * IN_MILLISECONDS;

bool IsTroll(uint32 entry)
{
    switch (entry)
    {
        case NPC_SNOWSTALKER:
        case NPC_WITCH_DOCTOR:
        case NPC_BONECHILLER:
        case NPC_BERSERKER:
        case NPC_HEADHUNTER:
        case NPC_FLESH_EATER:
        case NPC_PROWLER:
        case NPC_MAULER:
        case NPC_BARAFU:
            return true;
        default:
            return false;
    }
}
}

class instance_blood_in_the_snow : public InstanceMapScript
{
public:
    instance_blood_in_the_snow() : InstanceMapScript(BISScriptName, MapBloodInTheSnow) { }

    struct instance_blood_in_the_snow_InstanceMapScript : public DCPandaria::ScenarioInstance
    {
        instance_blood_in_the_snow_InstanceMapScript(Map* map) : ScenarioInstance(map,
            {
                { WORLD_STATE_STAGE_CLIMB,       "Climb Shimmer Ridge and find Mountaineer Grimbolt!"            },
                { WORLD_STATE_STAGE_STONEBEARD,  "The trolls are roasting Scout Stonebeard. Save him!"           },
                { WORLD_STATE_STAGE_BOLDBREW,    "Save Scout Boldbrew from the flesh-eaters!"                    },
                { WORLD_STATE_STAGE_FORGEFELLOW, "Save Scout Forgefellow from the altar!"                        },
                { WORLD_STATE_STAGE_CAVE,        "Slay the elemental in the cave across the bridge!"             },
                { WORLD_STATE_STAGE_VILLAGE,     "The storm has ended. Storm the village with the Dark Irons!"   },
                { WORLD_STATE_FINISHED,          "Hekima the Wise is dead. Shimmer Ridge is free!"               }
            }, NPC_HEKIMA, Start)
        {
            SetHeaders(DataHeader);
            SetBossNumber(ENCOUNTER_COUNT);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            ScenarioInstance::OnCreatureCreate(creature);

            uint32 const entry = creature->GetEntry();
            for (uint32 i = 0; i < CaptiveCount; ++i)
                if (Captives[i].Entry == entry)
                    PrepareCaptive(creature, i);

            // What Hekima calls for is not of the village.
            if (creature->IsSummon() || (!IsTroll(entry) && entry != NPC_RAGE_BANNER))
                return;

            Position const home = creature->GetHomePosition();
            bool const isOfVillage = home.GetExactDist2d(&Village) < VillageRadius;
            if (isOfVillage && !_isBattle)
                creature->SetImmuneToAll(true);

            if (entry == NPC_RAGE_BANNER)
            {
                if (isOfVillage)
                    _villageBanners.push_back(creature->GetGUID());
                return;
            }

            if (isOfVillage)
            {
                if (!_isBattle)
                    creature->SetReactState(REACT_PASSIVE);
                _villagers.push_back(creature->GetGUID());
            }
            else
                _guards.push_back({ creature->GetGUID(), home });
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!ScenarioInstance::SetBossState(type, state))
                return false;

            if (type == DATA_HEKIMA && state == DONE && !IsFinished())
                Celebrate();

            return true;
        }

        void Update(uint32 diff) override
        {
            ScenarioInstance::Update(diff);
            if (IsFinished())
                return;

            if (_stepTimer > diff)
            {
                _stepTimer -= diff;
                return;
            }

            _stepTimer = StepInterval;
            if (!GetAnyPlayer())
                return;

            if (!_isPrepared)
                Prepare();

            switch (GetStage())
            {
                case STAGE_CLIMB:
                    UpdateClimb();
                    break;
                case STAGE_STONEBEARD:
                case STAGE_BOLDBREW:
                case STAGE_FORGEFELLOW:
                    UpdateRescue();
                    break;
                case STAGE_CAVE:
                    UpdateCave();
                    break;
                case STAGE_VILLAGE:
                    UpdateVillage();
                    break;
                default:
                    break;
            }
        }

    private:
        struct Guard
        {
            ObjectGuid Guid;
            Position Home;
        };

        bool IsPlayerNear(Position const& where, float range) const
        {
            for (auto const& ref : instance->GetPlayers())
                if (Player const* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster() && player->GetExactDist(&where) < range)
                        return true;

            return false;
        }

        // With the first player, in a new copy and after a restart of the server
        void Prepare()
        {
            _isPrepared = true;
            for (Captive const& captive : Captives)
                instance->LoadGrid(captive.Lies.GetPositionX(), captive.Lies.GetPositionY());
            instance->LoadGrid(Village.GetPositionX(), Village.GetPositionY());

            // His place on the altar and the one beside it are both in the dump: the script brings him.
            instance->SummonCreature(NPC_FORGEFELLOW, GetStage() > STAGE_FORGEFELLOW ? Captives[2].Stands
                : Captives[2].Lies);

            if (GetStage() <= STAGE_CAVE)
                instance->SetZoneWeather(ZoneShimmerRidge, WEATHER_STATE_HEAVY_SNOW, 0.8f);

            if (GetStage() == STAGE_CLIMB)
                BeginIntro();
            else
                SetCheckpoint(GetPlaceOfStage());
        }

        Position const& GetPlaceOfStage() const
        {
            switch (GetStage())
            {
                case STAGE_STONEBEARD:
                    return GrimboltsCamp;
                case STAGE_BOLDBREW:
                case STAGE_FORGEFELLOW:
                case STAGE_CAVE:
                    return Captives[GetStage() - STAGE_BOLDBREW].Checkpoint;
                case STAGE_VILLAGE:
                    return BeforeTheCave;
                default:
                    return Start;
            }
        }

        void NextStage()
        {
            StartStage(GetStage() + 1);
            SetCheckpoint(GetPlaceOfStage());
        }

        template <std::size_t N>
        void Converse(Line const (&lines)[N], ObjectGuid varian, ObjectGuid moira)
        {
            Milliseconds time = 0ms;
            for (Line const& line : lines)
            {
                time += line.Pause;
                DCPandaria::SayIfText(instance->GetCreature(line.IsMoira ? moira : varian), line.Text, nullptr, time);
            }
        }

        // ---------------------------------------------------------------------------------- the climb

        void BeginIntro()
        {
            TempSummon* varian = instance->SummonCreature(NPC_VARIAN, VarianAtStart);
            TempSummon* moira = instance->SummonCreature(NPC_MOIRA, MoiraAtStart);
            if (!varian || !moira)
                return;

            _varian = varian->GetGUID();
            Converse(Intro, _varian, moira->GetGUID());
            scheduler.Schedule(82s, [this, guid = moira->GetGUID()](TaskContext const& /*context*/)
            {
                if (Creature* leaving = instance->GetCreature(guid))
                {
                    leaving->SetWalk(true);
                    leaving->GetMotionMaster()->MovePoint(0, MoiraLeaves);
                    leaving->DespawnOrUnsummon(6s);
                }
            });
        }

        void UpdateClimb()
        {
            ShowWay({ Grimbolt }, "Mountaineer Grimbolt");

            // Whoever has missed him is already among the trolls.
            if (!IsPlayerNear(Grimbolt, 14.0f) && !IsPlayerNear(Captives[0].Stands, 25.0f))
                return;

            std::list<Creature*> mountaineers;
            GetAnyPlayer()->GetCreatureListWithEntryInGrid(mountaineers, NPC_GRIMBOLT, 100.0f);
            if (!mountaineers.empty())
            {
                DCPandaria::SayIfText(mountaineers.front(), 0, nullptr, 1500ms);
                DCPandaria::SayIfText(mountaineers.front(), 1, nullptr, 7500ms);
            }

            NextStage();
        }

        // ---------------------------------------------------------------------------------- three rescues

        // On the spit, on the ground, on the altar. After his rescue he stands.
        void PrepareCaptive(Creature* creature, uint32 index)
        {
            creature->SetReactState(REACT_PASSIVE);
            if (GetStage() > STAGE_STONEBEARD + index)
            {
                creature->SetStandState(UNIT_STAND_STATE_STAND);
                scheduler.Schedule(1s, [this, index, guid = creature->GetGUID()](TaskContext const& /*context*/)
                {
                    Position const& where = Captives[index].Stands;
                    if (Creature* scout = instance->GetCreature(guid))
                        if (scout->GetExactDist(&where) > 1.0f)
                            scout->NearTeleportTo(where.GetPositionX(), where.GetPositionY(), where.GetPositionZ(),
                                where.GetOrientation());
                });
                return;
            }

            _captives[index] = creature->GetGUID();
            creature->SetDisableGravity(true);
            creature->SetStandState(UNIT_STAND_STATE_SLEEP);
        }

        bool IsGuardOf(Guard const& guard, Captive const& captive) const
        {
            return guard.Home.GetExactDist2d(&captive.Lies) < captive.GuardRange;
        }

        void UpdateRescue()
        {
            uint32 const index = GetStage() - STAGE_STONEBEARD;
            Captive const& captive = Captives[index];
            ShowWay({ captive.Stands }, "Captured scout");

            instance->DoForAllPlayers([](Player* player)
            {
                if (player->IsAlive() && !player->HasAura(SPELL_COVER_FIRE))
                    player->CastSpell(player, SPELL_COVER_FIRE, true);
            });

            bool isAnyKnown = false;
            bool isAnyAlive = false;
            bool isAnyInCombat = false;
            for (Guard const& guard : _guards)
            {
                if (!IsGuardOf(guard, captive))
                    continue;

                isAnyKnown = true;
                Creature const* troll = instance->GetCreature(guard.Guid);
                if (!troll || !troll->IsAlive())
                    continue;

                isAnyAlive = true;
                isAnyInCombat |= troll->IsInCombat();
            }

            // Somebody is with him and nobody minds: he goes along.
            if (!isAnyInCombat && IsPlayerNear(captive.Stands, StandsBeside))
                ++_besideCaptive;
            else
                _besideCaptive = 0;

            bool const areGuardsDead = isAnyKnown && !isAnyAlive && IsPlayerNear(captive.Stands, 60.0f);
            if (!areGuardsDead && _besideCaptive < FreeWithoutFight.count())
                return;

            _besideCaptive = 0;
            Free(index);
            NextStage();
            if (GetStage() == STAGE_CAVE)
                instance->DoForAllPlayers([](Player* player) { player->RemoveAurasDueToSpell(SPELL_COVER_FIRE); });
        }

        void Free(uint32 index)
        {
            Creature* scout = instance->GetCreature(_captives[index]);
            if (!scout)
                return;

            Captive const& captive = Captives[index];
            scout->SetStandState(UNIT_STAND_STATE_STAND);
            scout->SetDisableGravity(false);
            scout->SetHomePosition(captive.Stands);
            if (scout->GetExactDist(&captive.Stands) > 1.0f)
                scout->GetMotionMaster()->MoveJump(captive.Stands, 8.0f, 5.0f);

            for (std::size_t i = 0; i < captive.Talk.size(); ++i)
                DCPandaria::SayIfText(scout, uint8(i), nullptr, captive.Talk[i]);
        }

        // ---------------------------------------------------------------------------------- the cave

        void UpdateCave()
        {
            if (GetBossState(DATA_FARASTU) == DONE)
            {
                instance->SetZoneWeather(ZoneShimmerRidge, WEATHER_STATE_FINE, 0.0f);
                NextStage();
                return;
            }

            ShowWay({ Farastu }, "Farastu's cave");
            if (!instance->GetCreature(_farastu))
                if (TempSummon* summon = instance->SummonCreature(NPC_FARASTU, Farastu))
                    _farastu = summon->GetGUID();
        }

        // ---------------------------------------------------------------------------------- the village

        void UpdateVillage()
        {
            if (!_isMustered)
            {
                Muster();
                return;
            }

            ShowWay({ Village }, "Frostmane village");
            if (!_isBattle)
            {
                if (IsPlayerNear(Village, BattleRange))
                    BeginBattle();
                return;
            }

            _battleTime += StepInterval;
            uint32 left = 0;
            for (ObjectGuid const& guid : _villagers)
                if (Creature const* troll = instance->GetCreature(guid))
                    if (troll->IsAlive())
                        ++left;

            ShowWorldState(WORLD_STATE_TROLLS_LEFT, left);
            if (_isHekimaIn || (left > FewTrolls && Milliseconds(_battleTime) < HekimaWaits))
                return;

            _isHekimaIn = true;
            Announce("Hekima the Wise joins the battle!");
            if (Creature* hekima = instance->GetCreature(_hekima))
                hekima->AI()->DoAction(0);
        }

        // They wait where the trolls have roasted the scout.
        void Muster()
        {
            _isMustered = true;
            if (TempSummon* moira = instance->SummonCreature(NPC_MOIRA, MusterPlace))
            {
                _moira = moira->GetGUID();
                DCPandaria::SayIfText(moira, SAY_MOIRA_TO_BATTLE, nullptr, 1500ms);
            }

            for (uint32 i = 0; i < std::size(DarkIrons); ++i)
            {
                Position where = MusterPlace;
                where.m_positionX -= 3.0f + 2.5f * float(i / 4);
                where.m_positionY += 2.5f * (float(i % 4) - 1.5f);
                TempSummon* soldier = instance->SummonCreature(DarkIrons[i].Entry, where);
                if (!soldier)
                    continue;

                soldier->setActive(true);
                _darkIrons.push_back({ soldier->GetGUID(), DarkIrons[i].Place });
            }
        }

        void BeginBattle()
        {
            _isBattle = true;
            SetCheckpoint(MusterPlace);

            for (ObjectGuid const& guid : _villageBanners)
                if (Creature* banner = instance->GetCreature(guid))
                    banner->SetImmuneToAll(false);

            for (ObjectGuid const& guid : _villagers)
                if (Creature* troll = instance->GetCreature(guid))
                {
                    troll->SetImmuneToAll(false);
                    troll->SetReactState(REACT_AGGRESSIVE);
                }

            for (Guard const& soldier : _darkIrons)
                if (Creature* creature = instance->GetCreature(soldier.Guid))
                    SendTo(creature, soldier.Home);

            if (Creature* moira = instance->GetCreature(_moira))
                SendTo(moira, MoiraInBattle);

            if (TempSummon* hekima = instance->SummonCreature(NPC_HEKIMA, Hekima))
            {
                _hekima = hekima->GetGUID();
                DCPandaria::SayIfText(hekima, SAY_HEKIMA_WATCHES, nullptr, 9600ms);
            }
        }

        void SendTo(Creature* creature, Position const& where)
        {
            creature->SetImmuneToNPC(false);
            creature->SetWalk(false);
            creature->SetHomePosition(where);
            creature->GetMotionMaster()->MovePoint(0, where);
        }

        void Celebrate()
        {
            FinishScenario();
            ShowWorldState(WORLD_STATE_TROLLS_LEFT, 0);

            for (ObjectGuid const& guid : _villagers)
                if (Creature* troll = instance->GetCreature(guid))
                    if (troll->IsAlive())
                        troll->KillSelf();

            for (Guard const& soldier : _darkIrons)
                if (Creature* creature = instance->GetCreature(soldier.Guid))
                    creature->HandleEmoteCommand(EMOTE_ONESHOT_CHEER);

            if (Creature* varian = instance->GetCreature(_varian))
                varian->DespawnOrUnsummon();

            // Here the quest is paid and the way leads out.
            instance->SummonCreature(NPC_ENVOY, EnvoyInVillage);
            if (TempSummon* varian = instance->SummonCreature(NPC_VARIAN, VarianInVillage))
            {
                _varian = varian->GetGUID();
                Converse(Outro, _varian, _moira);
            }
        }

        std::vector<Guard> _guards;             // trolls outside the village and where they belong
        std::vector<ObjectGuid> _villagers;
        std::vector<ObjectGuid> _villageBanners;
        std::vector<Guard> _darkIrons;          // and their places in the battle
        ObjectGuid _captives[CaptiveCount];
        ObjectGuid _varian;
        ObjectGuid _moira;
        ObjectGuid _farastu;
        ObjectGuid _hekima;

        uint32 _stepTimer = StepInterval;
        uint32 _battleTime = 0;
        uint32 _besideCaptive = 0;              // seconds
        bool _isPrepared = false;
        bool _isMustered = false;
        bool _isBattle = false;
        bool _isHekimaIn = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_blood_in_the_snow_InstanceMapScript(map);
    }
};

void AddSC_instance_blood_in_the_snow()
{
    new instance_blood_in_the_snow();

    // Envoy Emberbraid at One Keg in Kun-Lai Summit
    DCPandaria::AddScenarioGuide({ NPC_ENVOY, MapBloodInTheSnow, 230,
        "Take us to Shimmer Ridge. (Scenario \"Blood in the Snow\", 1 to 3 players)",
        { -5253.9f, -422.7f, 389.6f, 2.04f }, WorldLocation(870, 3112.5f, 1218.5f, 654.3f, 5.3f), TEAM_NEUTRAL });
}
