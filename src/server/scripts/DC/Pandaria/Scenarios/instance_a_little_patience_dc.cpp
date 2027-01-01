/*
 * A Little Patience (map 1104) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (instance_little_patience.cpp and little_patience.cpp of src/server/scripts/Pandaria/Scenarios/LittlePatience
 * at 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_a_little_patience     map 1104
 *
 * Six stages:
 *   The camp                   King Varian, Tyrande and Chi-Ji talk about patience.
 *   The site of the gnomes     The workers build chicken traps. Beasts and bandits attack three times.
 *   The site of the elves      Glaive throwers and ancients.
 *   The site of the Jinyu      Wooden spikes and boiling bubbles, in front of the temple.
 *   The wolves come out        Varian provokes the orcs in the temple: four attacks through what was built.
 *   Commander Scargash         comes himself.
 *
 * DC deltas vs LoA:
 *   * The workers build by themselves as long as somebody guards them and nobody attacks. In MoP players carry
 *     supplies, and nothing is built without them. Here supplies are found by walking there and make the work faster.
 *   * One site after the other. MoP has five at the same time; those of the dwarves and the pandaren are far away and
 *     not here. The two attacks on the temple's side became one.
 *   * What was built works in the last battle: the traps make chickens of the orcs, spikes and bubbles slow them down,
 *     ancients and glaive throwers shoot.
 *   * Attackers who find nobody to fight go away after a while: no stage can hang.
 *   * Varian, Tyrande, Chi-Ji and all attackers come with their stage. After a restart of the server the stage begins
 *     again at its start.
 */

#include "Creature.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "SharedDefines.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "a_little_patience_dc.h"
#include "pandaria_scenario.h"
#include <algorithm>
#include <iterator>
#include <vector>

using namespace ALittlePatience;

namespace
{
enum Texts
{
    // Varian
    SAY_EYES_AND_EARS           = 0,
    SAY_EVERY_RESOURCE          = 1,
    SAY_COME_OUT_EVENTUALLY     = 4,
    SAY_TERRAIN_IS_OURS         = 5,
    SAY_NOT_UNPREPARED          = 6,
    SAY_FIRST_MISTAKE           = 7,
    SAY_NOT_THROW_AWAY          = 8,
    SAY_THEY_ARE_COMING         = 9,
    SAY_COUNT_THEM              = 10,
    SAY_NO_ARMY                 = 11,
    SAY_DAY_IS_OURS             = 12,
    SAY_GARROSHS_TRICKS         = 13,
    SAY_WE_DEFINE               = 14,
    SAY_NO_POLITICIAN           = 15,
    SAY_STAND_TOGETHER          = 16,

    // Tyrande
    SAY_WASTING_TIME            = 0,
    SAY_WHY_NOT_ATTACK          = 2,
    SAY_CHARGED_IN              = 3,
    SAY_HIGH_KING               = 4,

    // Chi-Ji
    SAY_A_TEST                  = 0,
    SAY_WEAPON_OF_KINGS         = 1,
    SAY_VICTORY                 = 2,

    // Scargash
    SAY_ALLIANCE_DOGS           = 0,
    SAY_BRING_UP_THE_GRUNTS     = 1,

    // the leaders of the sites
    SAY_ROSEY_UNDER_ATTACK      = 0,
    SAY_FERRA_UNDER_ATTACK      = 1,
    SAY_ADLER_BRITTLE_ROOTS     = 1,
    SAY_ADLER_UNDER_ATTACK      = 3
};

enum WorldStates
{
    WORLD_STATE_STAGE_CAMP      = 9840,
    WORLD_STATE_STAGE_GNOMES    = 9841,
    WORLD_STATE_STAGE_ELVES     = 9842,
    WORLD_STATE_STAGE_JINYU     = 9843,
    WORLD_STATE_STAGE_ASSAULT   = 9844,
    WORLD_STATE_STAGE_SCARGASH  = 9845,
    WORLD_STATE_FINISHED        = 9846,
    WORLD_STATE_BEGINS_IN       = 9847,         // seconds
    WORLD_STATE_BUILT           = 9848,         // of 100
    WORLD_STATE_ATTACKERS       = 9849,
    WORLD_STATE_SUPPLIES        = 9850,
    WORLD_STATE_ATTACK          = 9851,         // of 4
    WORLD_STATE_ORCS            = 9852
};

ObjectData const creatureData[] =
{
    { NPC_SCARGASH, DATA_SCARGASH },
    { NPC_VARIAN,   DATA_VARIAN   },
    { NPC_TYRANDE,  DATA_TYRANDE  },
    { NPC_CHI_JI,   DATA_CHI_JI   },
    { 0,            0             }
};

Position const Camp = { -1085.80f, 1168.90f, 17.20f, 5.12f };

Position const VarianAtCamp = { -1081.20f, 1157.50f, 16.70f, 1.20f };
Position const TyrandeAtCamp = { -1075.60f, 1163.20f, 16.80f, 3.60f };
Position const ChiJiAtCamp = { -1070.90f, 1155.40f, 16.90f, 2.60f };

Position const VarianAtFront = { -1554.10f, 1016.70f, 14.20f, 2.66f };
Position const TyrandeAtFront = { -1560.10f, 1010.80f, 14.10f, 2.40f };
Position const ChiJiAtFront = { -1508.90f, 1120.50f, 14.90f, 3.47f };
Position const CheckpointAtFront = { -1548.00f, 1007.00f, 14.20f, 2.60f };

Position const VarianAtTemple = { -1621.39f, 1053.91f, 14.40f, 0.60f };
Position const TyrandeAtTemple = { -1626.27f, 1039.74f, 14.30f, 1.20f };
Position const ChiJiAtTemple = { -1608.00f, 1062.00f, 14.30f, 3.60f };

Position const ScargashOnTemple = { -1690.00f, 1052.60f, 29.40f, 6.27f };
Position const ScargashArena = { -1600.00f, 1050.00f, 14.30f, 5.80f };

Position const Stairs[] =
{
    { -1637.00f, 1045.00f, 14.40f, 6.20f },
    { -1637.00f, 1053.00f, 14.40f, 6.20f },
    { -1637.00f, 1061.00f, 14.40f, 6.20f },
    { -1643.00f, 1049.00f, 14.40f, 6.20f },
    { -1643.00f, 1057.00f, 14.40f, 6.20f },
    { -1649.00f, 1053.00f, 14.40f, 6.20f }
};

// What the night elves built is there in the last battle.
struct Helper
{
    uint32 Entry;
    Position Where;
};

Helper const Helpers[] =
{
    { NPC_ANCIENT_DEFENDER, { -1590.00f, 1088.00f, 14.20f, 4.40f } },
    { NPC_ANCIENT_DEFENDER, { -1590.00f, 1020.00f, 14.10f, 1.70f } },
    { NPC_GLAIVE_THROWER,   { -1545.00f, 1040.00f, 14.60f, 2.90f } },
    { NPC_GLAIVE_THROWER,   { -1545.00f, 1075.00f, 14.50f, 3.30f } }
};

// Three attacks on each site
uint32 const AttacksOnSite = 3;
uint32 const AttackAt[AttacksOnSite] = { 10, 40, 75 };          // how much is built

struct Site
{
    uint32 Stage;
    Position Centre;
    uint32 Leader;
    uint8 UnderAttack;                          // text of the leader
    char const* Way;
    char const* Ready;
    std::vector<Position> From;                 // where the attackers come from
    std::vector<uint32> Attackers[AttacksOnSite];
};

std::vector<Site> const Sites =
{
    {
        STAGE_GNOMES, { -1507.40f, 1174.00f, 15.20f, 2.80f }, NPC_ROSEY_AXLEROD, SAY_ROSEY_UNDER_ATTACK,
        "Site of the gnomes", "The gnomes are done: the orcs will not like these chickens.",
        {
            { -1508.50f, 1222.00f, 15.00f, 4.70f }, { -1480.00f, 1215.00f, 14.30f, 4.20f },
            { -1470.00f, 1185.00f, 16.50f, 3.40f }, { -1520.00f, 1140.00f, 15.20f, 1.20f }
        },
        {
            { NPC_CROCOLISK, NPC_CROCOLISK, NPC_CROCOLISK },
            { NPC_SCAVENGER, NPC_SCAVENGER, NPC_SCAVENGER },
            { NPC_MARAUDER, NPC_SCAVENGER, NPC_SCAVENGER }
        }
    },
    {
        STAGE_NIGHT_ELVES, { -1588.70f, 1326.60f, 16.00f, 4.70f }, NPC_FERRA_PEARL, SAY_FERRA_UNDER_ATTACK,
        "Site of the night elves", "The night elves are done: glaive throwers and ancients stand ready.",
        {
            { -1630.00f, 1310.00f, 15.90f, 0.40f }, { -1600.00f, 1290.00f, 13.20f, 1.30f },
            { -1560.00f, 1290.00f, 15.10f, 2.20f }, { -1620.00f, 1350.00f, 15.10f, 5.70f }
        },
        {
            { NPC_STALKER, NPC_STALKER, NPC_STALKER },
            { NPC_STOMPER, NPC_STOMPER },
            { NPC_WAKENED_MOGU }
        }
    },
    {
        STAGE_JINYU, { -1561.00f, 1061.40f, 14.10f, 3.00f }, NPC_ELDER_ADLER, SAY_ADLER_UNDER_ATTACK,
        "Site of the Jinyu", "The Jinyu are done: nobody gets over these spikes in a hurry.",
        {
            { -1595.00f, 1000.00f, 15.30f, 1.10f }, { -1600.00f, 1110.00f, 15.20f, 5.40f },
            { -1530.00f, 1000.00f, 14.20f, 2.00f }, { -1600.00f, 1030.00f, 14.30f, 0.60f }
        },
        {
            { NPC_ASSASSIN, NPC_ASSASSIN, NPC_ASSASSIN },
            { NPC_BOGROT, NPC_ASSASSIN },
            { NPC_COMMANDO, NPC_PARATROOPER, NPC_PARATROOPER }
        }
    }
};

// The Kor'kron who come by air land here.
Position const LandingPlaces[] =
{
    { -1561.20f, 1062.00f, 14.10f, 5.30f },
    { -1570.00f, 1076.40f, 14.10f, 5.30f },
    { -1558.20f, 1036.70f, 14.20f, 2.00f }
};

// Assailants and elites in the four attacks from the temple
struct Attack
{
    uint32 Assailants;
    uint32 Elites;
};

Attack const Attacks[] = { { 4, 0 }, { 4, 1 }, { 5, 1 }, { 3, 2 } };

uint32 const SpellChicken = 228;                // stock: a chicken for ten seconds, it hardly hurts anybody
uint32 const SpellSlowed = 1715;                // stock: Hamstring
uint32 const SpellParachute = 44795;            // stock

uint32 const PhaseSeen = 1;
uint32 const PhaseHidden = 2;

uint32 const StepInterval = 1 * IN_MILLISECONDS;
uint32 const Done = 100;                        // of a site
uint32 const SupplyWorth = 12;
uint32 const AttackWait = 6 * IN_MILLISECONDS;  // between two attacks on a site, and after a defeat
uint32 const LongestAttack = 90 * IN_MILLISECONDS;
uint32 const EndOfAttack = 4 * MINUTE * IN_MILLISECONDS;
uint32 const LongestWave = 45 * IN_MILLISECONDS;

float const GuardRange = 90.0f;                 // whoever is nearer guards the site
float const SiteRange = 45.0f;
float const FightRange = 130.0f;
float const SupplyRange = 7.0f;
float const TrapRange = 3.5f;
float const DropHeight = 24.0f;

Seconds const FirstWait = 45s;
}

class instance_a_little_patience : public InstanceMapScript
{
public:
    instance_a_little_patience() : InstanceMapScript(ALPScriptName, MapALittlePatience) { }

    struct instance_a_little_patience_InstanceMapScript : public DCPandaria::ScenarioInstance
    {
        instance_a_little_patience_InstanceMapScript(Map* map) : ScenarioInstance(map,
            {
                { WORLD_STATE_STAGE_CAMP,     "King Varian wants the orcs out of their temple. Hear his plan!" },
                { WORLD_STATE_STAGE_GNOMES,   "Ride to the gnomes and guard them while they build their traps!" },
                { WORLD_STATE_STAGE_ELVES,    "Go to the night elves and guard them while they work!" },
                { WORLD_STATE_STAGE_JINYU,    "Go to the Jinyu at the temple and guard them while they work!" },
                { WORLD_STATE_STAGE_ASSAULT,  "The wolves come out! Fight beside King Varian, behind the defenses!" },
                { WORLD_STATE_STAGE_SCARGASH, "Commander Scargash has lost his patience. Kill him!" },
                { WORLD_STATE_FINISHED,       "The day is ours, and not a drop of blood was shed on holy ground." }
            }, NPC_SCARGASH, Camp)
        {
            SetHeaders(DataHeader);
            SetBossNumber(ENCOUNTER_COUNT);
            LoadObjectData(creatureData, nullptr);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            ScenarioInstance::OnCreatureCreate(creature);
            switch (creature->GetEntry())
            {
                case NPC_ANCIENT_DEFENDER:
                case NPC_GLAIVE_THROWER:
                    if (creature->GetSpawnId())
                        _built[STAGE_NIGHT_ELVES - STAGE_GNOMES].push_back(creature->GetGUID());
                    break;
                case NPC_ELITE:
                case NPC_SENTRY:
                    if (creature->GetSpawnId())
                        _temple.push_back(creature->GetGUID());
                    break;
                default:
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            ScenarioInstance::OnGameObjectCreate(go);
            switch (go->GetEntry())
            {
                case GO_CACKLEBERRY_TRAP:
                    _built[0].push_back(go->GetGUID());
                    break;
                case GO_GLAIVE_THROWER_BASE:
                    _built[STAGE_NIGHT_ELVES - STAGE_GNOMES].push_back(go->GetGUID());
                    break;
                case GO_WOODEN_SPIKES:
                case GO_BOILING_BUBBLES:
                    _built[STAGE_JINYU - STAGE_GNOMES].push_back(go->GetGUID());
                    break;
                case GO_BRITTLE_ROOT:
                case GO_KRASARI_IRON:
                    _supplies.push_back(go->GetGUID());
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_READY)
                return GetStage() == STAGE_CAMP && IsCountdownRunning() ? 1 : 0;

            if (type == DATA_UNDER_ATTACK)
                return GetSite() && !_attackers.empty() ? 1 : 0;

            return ScenarioInstance::GetData(type);
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_READY:
                    if (GetData(DATA_READY))
                        SkipCountdown();
                    break;
                case DATA_GRUNTS:
                    SendOrcs({ 2, 0 });
                    break;
                default:
                    ScenarioInstance::SetData(type, data);
                    break;
            }
        }

        void Update(uint32 diff) override
        {
            ScenarioInstance::Update(diff);

            if (_stepTimer > diff)
            {
                _stepTimer -= diff;
                return;
            }

            _stepTimer = StepInterval;
            if (!GetAnyPlayer())
            {
                // Everybody is dead, or gone: the attackers leave. The same attack comes again.
                if (!_attackers.empty() && GetBossState(DATA_SCARGASH) != IN_PROGRESS)
                    CallOffAttack();
                return;
            }

            _stepTime += StepInterval;
            _attackTime += StepInterval;
            if (!_isSetUp)
            {
                _isSetUp = true;
                SetUpStage();
            }

            UpdateAttackers();
            UpdateBuilt();
            if (IsFinished())
                EmptyTemple();

            switch (GetStage())
            {
                case STAGE_CAMP:
                    UpdateCamp();
                    break;
                case STAGE_GNOMES:
                case STAGE_NIGHT_ELVES:
                case STAGE_JINYU:
                    UpdateSite();
                    break;
                case STAGE_ASSAULT:
                    UpdateAssault();
                    break;
                case STAGE_SCARGASH:
                    UpdateScargash();
                    break;
                default:
                    break;
            }
        }

    private:
        // ---------------------------------------------------------------------------------- what all stages share

        void Say(uint32 who, uint8 text, Milliseconds delay = 0ms)
        {
            DCPandaria::SayIfText(GetCreature(who), text, nullptr, delay);
        }

        // Who should be there: the one who is, or a new one at the place
        Creature* Bring(uint32 type, uint32 entry, Position const& where)
        {
            Creature* creature = GetCreature(type);
            return creature && creature->IsAlive() ? creature : instance->SummonCreature(entry, where);
        }

        // The same, and he stands there now. Nobody is near enough to see it.
        void Place(uint32 type, uint32 entry, Position const& where)
        {
            Creature* creature = Bring(type, entry, where);
            if (!creature || creature->GetExactDist2d(&where) < 3.0f)
                return;

            creature->GetMotionMaster()->Clear();
            creature->NearTeleportTo(where.GetPositionX(), where.GetPositionY(), where.GetPositionZ(),
                where.GetOrientation());
        }

        void NextStep()
        {
            ++_step;
            _stepTime = 0;
            _isStepBegun = false;
        }

        // True once in each step
        bool IsStepNew()
        {
            bool const isNew = !_isStepBegun;
            _isStepBegun = true;
            return isNew;
        }

        void EnterStage(uint32 stage)
        {
            StartStage(stage);
            SetUpStage();
        }

        // At the beginning of a stage and after a restart of the server: brings whoever is missing.
        void SetUpStage()
        {
            uint32 const stage = GetStage();
            _step = 0;
            _stepTime = 0;
            _isStepBegun = false;
            _attack = 0;
            _progress = 0;
            _suppliesFound = 0;
            for (uint32 const worldState : { WORLD_STATE_BUILT, WORLD_STATE_ATTACKERS, WORLD_STATE_SUPPLIES,
                WORLD_STATE_ATTACK, WORLD_STATE_ORCS })
                ShowWorldState(worldState, 0);

            if (stage < STAGE_JINYU)
            {
                Place(DATA_VARIAN, NPC_VARIAN, VarianAtCamp);
                Place(DATA_TYRANDE, NPC_TYRANDE, TyrandeAtCamp);
                Place(DATA_CHI_JI, NPC_CHI_JI, ChiJiAtCamp);
            }
            else if (stage <= STAGE_SCARGASH)
            {
                Place(DATA_VARIAN, NPC_VARIAN, VarianAtFront);
                Place(DATA_TYRANDE, NPC_TYRANDE, TyrandeAtFront);
                Place(DATA_CHI_JI, NPC_CHI_JI, ChiJiAtFront);
            }
            else
            {
                Place(DATA_VARIAN, NPC_VARIAN, VarianAtTemple);
                Place(DATA_TYRANDE, NPC_TYRANDE, TyrandeAtTemple);
                Place(DATA_CHI_JI, NPC_CHI_JI, ChiJiAtTemple);
                SetCheckpoint(VarianAtTemple);
            }

            switch (stage)
            {
                case STAGE_CAMP:
                case STAGE_GNOMES:
                    SetCheckpoint(Camp);
                    break;
                case STAGE_NIGHT_ELVES:
                case STAGE_JINYU:
                    SetCheckpoint(Sites[stage - STAGE_GNOMES - 1].Centre);
                    break;
                case STAGE_ASSAULT:
                case STAGE_SCARGASH:
                    SetCheckpoint(CheckpointAtFront);
                    Bring(DATA_SCARGASH, NPC_SCARGASH, ScargashOnTemple);
                    BringHelpers();
                    break;
                default:
                    break;
            }
        }

        void BringHelpers()
        {
            if (!_helpers.empty())
                return;

            for (Helper const& helper : Helpers)
                if (Creature* creature = instance->SummonCreature(helper.Entry, helper.Where))
                    _helpers.push_back(creature->GetGUID());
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
                    if (player->IsAlive() && !player->IsGameMaster() && player->IsInCombat())
                        return true;

            return false;
        }

        // The site that is built in this stage, nullptr in the others
        Site const* GetSite() const
        {
            uint32 const stage = GetStage();
            return stage >= STAGE_GNOMES && stage <= STAGE_JINYU ? &Sites[stage - STAGE_GNOMES] : nullptr;
        }

        // ---------------------------------------------------------------------------------- attackers

        Creature* SendAttacker(uint32 entry, Position const& from)
        {
            Creature* attacker = instance->SummonCreature(entry, from);
            if (attacker)
            {
                attacker->setActive(true);
                _attackers.push_back(attacker->GetGUID());
            }

            return attacker;
        }

        // Whoever is up and fights nobody goes for the nearest player. The dead are taken off the list.
        void UpdateAttackers()
        {
            std::erase_if(_attackers, [this](ObjectGuid const& guid)
            {
                Creature const* attacker = instance->GetCreature(guid);
                return !attacker || !attacker->IsAlive();
            });

            // They have to land first.
            if (_attackTime < 3 * IN_MILLISECONDS)
                return;

            for (ObjectGuid const& guid : _attackers)
            {
                Creature* attacker = instance->GetCreature(guid);
                if (!attacker || attacker->IsEngaged() || attacker->IsInEvadeMode())
                    continue;

                attacker->SetHomePosition(attacker->GetPosition());
                if (Player* player = attacker->SelectNearestPlayer(FightRange))
                    if (player->IsAlive() && attacker->IsValidAttackTarget(player))
                        attacker->EngageWithTarget(player);
            }
        }

        void SendAttackersAway()
        {
            for (ObjectGuid const& guid : _attackers)
                if (Creature* attacker = instance->GetCreature(guid))
                    attacker->DespawnOrUnsummon();

            _attackers.clear();
        }

        // Nobody fights them any more, or somebody cannot be reached for ever.
        bool IsAttackOver() const
        {
            return _attackTime > EndOfAttack || (_attackTime > LongestAttack && !IsAnybodyFighting());
        }

        void CallOffAttack()
        {
            SendAttackersAway();
            _attackTime = 0;
            if (_attack)
                --_attack;
        }

        // Orcs from the temple
        void SendOrcs(Attack const& attack)
        {
            _attackTime = 0;
            for (uint32 i = 0; i < attack.Assailants + attack.Elites; ++i)
                SendAttacker(i < attack.Elites ? NPC_ELITE : NPC_ASSAILANT, Stairs[i % std::size(Stairs)]);
        }

        // ---------------------------------------------------------------------------------- what the workers build

        // The first pieces are there early, the last ones when the site is done.
        void UpdateBuilt()
        {
            uint32 const stage = GetStage();
            for (uint32 i = 0; i < std::size(_built); ++i)
            {
                uint32 const progress = stage > STAGE_GNOMES + i ? Done : stage == STAGE_GNOMES + i ? _progress : 0;
                uint32 const count = uint32(_built[i].size());
                for (uint32 k = 0; k < count; ++k)
                {
                    ObjectGuid const& guid = _built[i][k];
                    bool const isUsed = std::find(_usedTraps.begin(), _usedTraps.end(), guid) != _usedTraps.end();
                    Show(guid, progress * count >= (k + 1) * Done && !isUsed);
                }
            }
        }

        void Show(ObjectGuid const& guid, bool isSeen)
        {
            WorldObject* object = nullptr;
            if (guid.IsGameObject())
                object = instance->GetGameObject(guid);
            else
                object = instance->GetCreature(guid);

            uint32 const phase = isSeen ? PhaseSeen : PhaseHidden;
            if (object && object->GetPhaseMask() != phase)
                object->SetPhaseMask(phase, true);
        }

        // In the last battles: a trap makes a chicken of one orc, spikes and bubbles slow everybody down.
        void UpdateTraps()
        {
            for (ObjectGuid const& guid : _attackers)
            {
                Creature* orc = instance->GetCreature(guid);
                if (!orc || !orc->IsAlive())
                    continue;

                if (orc->GetEntry() == NPC_ASSAILANT && !orc->HasAura(SpellChicken))
                    if (GameObject* trap = FindBuilt(0, orc))
                    {
                        _usedTraps.push_back(trap->GetGUID());
                        orc->Dismount();
                        orc->AddAura(SpellChicken, orc);
                    }

                if (!orc->HasAura(SpellSlowed) && FindBuilt(STAGE_JINYU - STAGE_GNOMES, orc))
                    orc->AddAura(SpellSlowed, orc);
            }
        }

        GameObject* FindBuilt(uint32 site, Creature const* orc)
        {
            for (ObjectGuid const& guid : _built[site])
                if (GameObject* go = instance->GetGameObject(guid))
                    if (go->GetPhaseMask() == PhaseSeen && go->GetExactDist2d(orc) < TrapRange)
                        return go;

            return nullptr;
        }

        // ---------------------------------------------------------------------------------- stage 1

        void UpdateCamp()
        {
            if (!IsStepNew())
                return;

            Say(DATA_TYRANDE, SAY_WASTING_TIME, 4s);
            Say(DATA_VARIAN, SAY_NOT_UNPREPARED, 9s);
            Say(DATA_TYRANDE, SAY_WHY_NOT_ATTACK, 17s);
            Say(DATA_VARIAN, SAY_NOT_THROW_AWAY, 22s);
            Say(DATA_CHI_JI, SAY_A_TEST, 32s);
            StartCountdown(WORLD_STATE_BEGINS_IN, FirstWait, [this]
            {
                Say(DATA_VARIAN, SAY_EYES_AND_EARS);
                Say(DATA_VARIAN, SAY_EVERY_RESOURCE, 7s);
                EnterStage(STAGE_GNOMES);
            });
        }

        // ---------------------------------------------------------------------------------- stages 2 to 4

        void UpdateSite()
        {
            Site const& site = *GetSite();
            switch (_step)
            {
                case 0:                         // on the way
                    if (IsStepNew())
                        ShowWay({ site.Centre }, site.Way);

                    if (!IsPlayerNear(site.Centre, SiteRange))
                        break;

                    SetCheckpoint(site.Centre);
                    if (site.Leader == NPC_ELDER_ADLER)
                    {
                        SayLeader(site, SAY_ADLER_BRITTLE_ROOTS);
                        Say(DATA_VARIAN, SAY_COME_OUT_EVENTUALLY, 6s);
                    }
                    NextStep();
                    break;
                case 1:
                    Build(site);
                    break;
                default:
                    if (_stepTime > 6 * IN_MILLISECONDS)
                        EnterStage(GetStage() + 1);
                    break;
            }
        }

        void Build(Site const& site)
        {
            if (IsStepNew())
                _attackTime = AttackWait;

            ShowWorldState(WORLD_STATE_ATTACKERS, uint32(_attackers.size()));
            ShowWorldState(WORLD_STATE_SUPPLIES, _suppliesFound);
            if (!_attackers.empty())
            {
                // Nobody to fight with, or somebody who hangs somewhere
                if (IsAttackOver())
                    SendAttackersAway();
                return;
            }

            if (_attackTime >= AttackWait && _attack < AttacksOnSite && _progress >= AttackAt[_attack]
                && IsPlayerNear(site.Centre, GuardRange))
            {
                SendToSite(site, site.Attackers[_attack]);
                ++_attack;
                return;
            }

            // The way to supplies, the picking up and the work itself
            FindSupplies(site);
            if (_progress < Done && IsPlayerNear(site.Centre, GuardRange))
                ++_progress;

            // The last attack has to come before the end.
            if (_attack < AttacksOnSite)
                _progress = std::min(_progress, Done - 1);

            _progress = std::min(_progress, Done);
            ShowWorldState(WORLD_STATE_BUILT, _progress);
            if (_progress < Done)
                return;

            Announce(site.Ready);
            if (GetStage() == STAGE_JINYU)
                Say(DATA_VARIAN, SAY_TERRAIN_IS_OURS, 2s);
            NextStep();
        }

        void SayLeader(Site const& site, uint8 text)
        {
            Player* player = GetAnyPlayer();
            DCPandaria::SayIfText(player ? player->FindNearestCreature(site.Leader, 200.0f) : nullptr, text);
        }

        void SendToSite(Site const& site, std::vector<uint32> const& entries)
        {
            _attackTime = 0;
            SayLeader(site, site.UnderAttack);
            uint32 landing = 0;
            for (std::size_t i = 0; i < entries.size(); ++i)
            {
                if (entries[i] != NPC_COMMANDO && entries[i] != NPC_PARATROOPER)
                {
                    SendAttacker(entries[i], site.From[i % site.From.size()]);
                    continue;
                }

                Position from = LandingPlaces[landing++ % std::size(LandingPlaces)];
                from.m_positionZ += DropHeight;
                if (Creature* orc = SendAttacker(entries[i], from))
                {
                    orc->CastSpell(orc, SpellParachute, true);
                    orc->GetMotionMaster()->MoveFall(0, true);
                    ObjectGuid const guid = orc->GetGUID();
                    scheduler.Schedule(3s, [this, guid](TaskContext const& /*context*/)
                    {
                        if (Creature* landed = instance->GetCreature(guid))
                            landed->RemoveAurasDueToSpell(SpellParachute);
                    });
                }
            }
        }

        void FindSupplies(Site const& site)
        {
            std::vector<Position> left;
            std::erase_if(_supplies, [&](ObjectGuid const& guid)
            {
                GameObject* supply = instance->GetGameObject(guid);
                if (!supply)
                    return true;

                if (supply->GetExactDist2d(&site.Centre) > GuardRange)
                    return false;

                if (!IsPlayerNear(supply->GetPosition(), SupplyRange))
                {
                    left.push_back(supply->GetPosition());
                    return false;
                }

                supply->SetPhaseMask(PhaseHidden, true);
                ++_suppliesFound;
                _progress += SupplyWorth;
                Announce("Supplies found: the work goes faster.");
                return true;
            });

            if (!left.empty())
                ShowWay(left, "Supplies");
        }

        // ---------------------------------------------------------------------------------- stage 5

        void UpdateAssault()
        {
            UpdateTraps();
            switch (_step)
            {
                case 0:
                    if (!IsPlayerNear(VarianAtFront, SiteRange))
                    {
                        if (IsStepNew())
                            ShowWay({ VarianAtFront }, "King Varian Wrynn");
                        break;
                    }

                    Say(DATA_VARIAN, SAY_FIRST_MISTAKE, 1s);
                    Say(DATA_SCARGASH, SAY_ALLIANCE_DOGS, 6s);
                    Say(DATA_VARIAN, SAY_COUNT_THEM, 10s);
                    Say(DATA_VARIAN, SAY_NO_ARMY, 14s);
                    Say(DATA_SCARGASH, SAY_BRING_UP_THE_GRUNTS, 22s);
                    Say(DATA_VARIAN, SAY_THEY_ARE_COMING, 25s);
                    NextStep();
                    break;
                case 1:
                    if (_stepTime < 25 * IN_MILLISECONDS)
                        break;

                    _attackTime = LongestWave;
                    NextStep();
                    break;
                default:
                {
                    uint32 const up = uint32(_attackers.size());
                    ShowWorldState(WORLD_STATE_ATTACK, _attack);
                    ShowWorldState(WORLD_STATE_ORCS, up);
                    if (_attack < std::size(Attacks))
                    {
                        // The next ones do not wait for ever, but they come at least eight seconds later.
                        bool const isTime = up <= 1 ? _attackTime >= 8 * IN_MILLISECONDS : _attackTime >= LongestWave;
                        if (isTime)
                            SendOrcs(Attacks[_attack++]);
                        break;
                    }

                    if (up && !IsAttackOver())
                        break;

                    SendAttackersAway();
                    EnterStage(STAGE_SCARGASH);
                    break;
                }
            }
        }

        // ---------------------------------------------------------------------------------- stage 6

        void UpdateScargash()
        {
            if (GetBossState(DATA_SCARGASH) == DONE)
            {
                SendAttackersAway();
                FinishScenario();
                SayGoodbye();
                return;
            }

            UpdateTraps();
            Creature* scargash = Bring(DATA_SCARGASH, NPC_SCARGASH, ScargashOnTemple);
            if (!scargash)
                return;

            switch (_step)
            {
                case 0:                         // down the stairs
                    if (IsStepNew())
                    {
                        scargash->SetWalk(false);
                        scargash->SetSpeed(MOVE_RUN, 1.8f);
                        scargash->GetMotionMaster()->MovePoint(0, ScargashArena);
                    }

                    if (scargash->GetExactDist2d(&ScargashArena) > 3.0f)
                    {
                        if (_stepTime < 20 * IN_MILLISECONDS)
                            break;

                        // He hangs somewhere.
                        scargash->GetMotionMaster()->Clear();
                        scargash->NearTeleportTo(ScargashArena.GetPositionX(), ScargashArena.GetPositionY(),
                            ScargashArena.GetPositionZ(), ScargashArena.GetOrientation());
                    }

                    NextStep();
                    break;
                case 1:
                    scargash->AI()->DoAction(ACTION_BEGIN);
                    NextStep();
                    break;
                default:                        // the fight
                    if (scargash->IsImmuneToPC())           // a new one: somebody had him respawned
                    {
                        _step = 0;
                        _isStepBegun = false;
                        _stepTime = 0;
                        break;
                    }

                    if (GetBossState(DATA_SCARGASH) != IN_PROGRESS)
                        SendAttackersAway();
                    break;
            }
        }

        void EmptyTemple()
        {
            for (ObjectGuid const& guid : _temple)
                if (Creature* guard = instance->GetCreature(guid))
                    guard->DespawnOrUnsummon();

            _temple.clear();
        }

        void SayGoodbye()
        {
            Walk(DATA_VARIAN, VarianAtTemple);
            Walk(DATA_TYRANDE, TyrandeAtTemple);
            Walk(DATA_CHI_JI, ChiJiAtTemple);
            SetCheckpoint(CheckpointAtFront);
            ShowWay({ VarianAtTemple }, "King Varian Wrynn");

            Say(DATA_VARIAN, SAY_DAY_IS_OURS, 4s);
            Say(DATA_TYRANDE, SAY_CHARGED_IN, 11s);
            Say(DATA_VARIAN, SAY_GARROSHS_TRICKS, 19s);
            Say(DATA_VARIAN, SAY_WE_DEFINE, 28s);
            Say(DATA_VARIAN, SAY_NO_POLITICIAN, 33s);
            Say(DATA_VARIAN, SAY_STAND_TOGETHER, 40s);
            Say(DATA_TYRANDE, SAY_HIGH_KING, 49s);
            Say(DATA_CHI_JI, SAY_WEAPON_OF_KINGS, 57s);
            Say(DATA_CHI_JI, SAY_VICTORY, 63s);
        }

        void Walk(uint32 type, Position const& where)
        {
            Creature* creature = GetCreature(type);
            if (!creature)
                return;

            creature->SetWalk(false);
            creature->SetHomePosition(where);
            creature->GetMotionMaster()->MovePoint(0, where);
        }

        std::vector<ObjectGuid> _built[3];      // by site: traps; glaive throwers and ancients; spikes and bubbles
        std::vector<ObjectGuid> _usedTraps;
        std::vector<ObjectGuid> _supplies;
        std::vector<ObjectGuid> _temple;        // the guard on the temple, only to look at
        std::vector<ObjectGuid> _helpers;
        std::vector<ObjectGuid> _attackers;

        bool _isSetUp = false;
        uint32 _stepTimer = StepInterval;
        uint32 _step = 0;                       // of the stage; not saved, the stage begins again after a restart
        uint32 _stepTime = 0;
        bool _isStepBegun = false;

        uint32 _progress = 0;                   // of the site, of 100
        uint32 _suppliesFound = 0;
        uint32 _attack = 0;                     // the next one
        uint32 _attackTime = 0;                 // since the last one came
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_a_little_patience_InstanceMapScript(map);
    }
};

void AddSC_instance_a_little_patience()
{
    // The Shieldwall Messenger at the Shrine of Seven Stars, for everybody. The first row is the way out as well.
    DCPandaria::AddScenarioGuide({ NPC_SHIELDWALL_MESSENGER, MapALittlePatience, 230,
        "Take us to King Varian. (Scenario \"A Little Patience\", 1 to 3 players)", Camp,
        WorldLocation(870, 974.4f, 341.1f, 448.55f, 3.69f), TEAM_ALLIANCE });
    // Admiral Taylor at Lion's Landing, for those who play the landfall (phase 8192)
    DCPandaria::AddScenarioGuide({ 67940, MapALittlePatience, 230,
        "Take us to King Varian. (Scenario \"A Little Patience\", 1 to 3 players)", Camp,
        WorldLocation(870, -1131.5f, -1250.3f, 28.7f, 6.2f), TEAM_ALLIANCE });

    new instance_a_little_patience();
}
