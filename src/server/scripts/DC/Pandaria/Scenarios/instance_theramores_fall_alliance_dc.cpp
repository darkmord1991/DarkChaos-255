/*
 * Theramore's Fall, the Alliance's side (map 1000): the instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (instance_fall_of_theramore_alliance.cpp and
 * fall_of_theramore_alliance.cpp of src/server/scripts/Pandaria/Scenarios/FallOfTheramoreAlliance at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_theramores_fall_alliance      map 1000
 *
 * Six stages, after the mana bomb has fallen on the city:
 *   Defend the Lady Mehley     the ship at the pier. The nearest orcs come for it.
 *   Retake the harbor          three captains, their three ships and ten of their soldiers.
 *   Into the ruins             Gash'nul and his two wyverns.
 *   Find Lady Jaina            at the bottom of the crater. She turns to the Focusing Iris.
 *   The stolen standards       three of them, and the Gatecrusher.
 *   The last stand             two waves and Warlord Rok'nah.
 *
 * DC deltas vs LoA:
 *   * Nobody has to click. A countdown brings the attack and the warlord (whoever is ready can cut it short at Captain
 *     Torgoley or at Jaina). An oil drum burns when a player stands next to it after its captain's death, or after
 *     45 seconds. Whoever goes to a standard takes it.
 *   * All the enemies are there from the start (LoA hides those behind the harbor until the second stage is done).
 *   * Somebody who has been to the harbor early has his kills counted.
 *   * After a wipe the attack on the ship and the last stand start again.
 */

#include "../pandaria_script_helpers.h"
#include "Creature.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "pandaria_scenario.h"
#include "theramores_fall_alliance_dc.h"
#include <algorithm>
#include <iterator>
#include <vector>

using namespace TheramoresFall;

namespace
{
enum Stages
{
    STAGE_SHIP                  = 0,
    STAGE_HARBOR                = 1,
    STAGE_RUINS                 = 2,
    STAGE_JAINA                 = 3,
    STAGE_STANDARDS             = 4,
    STAGE_LAST_STAND            = 5
};

enum Texts
{
    // Captain Torgoley
    SAY_WHAT_HAPPENED           = 0,
    SAY_BE_READY                = 1,
    SAY_SHIP_STAYS              = 2,

    // The marines
    SAY_STAY_ON_BOARD           = 0,
    SAY_HERE_THEY_COME          = 1,
    SAY_FOR_THERAMORE           = 0,

    // The orcs at the pier
    SAY_A_SHIP                  = 0,
    SAY_MOVE_IT                 = 1,
    SAY_MERELY_A_TRANSPORT      = 0,

    // Jaina
    SAY_SECURE_THE_IRIS         = 0,
    SAY_PROTECT_ME              = 1,
    SAY_COWARDS                 = 2,
    SAY_NO_MERCY                = 3,
    SAY_ABERRATION              = 4,
    SAY_THANKS                  = 5,
    SAY_FAREWELL                = 6,

    // Warlord Rok'nah
    SAY_KILL_HER                = 0,
    SAY_BRAVE_WORDS             = 1,
    SAY_YOUR_HEAD               = 2
};

enum WorldStates
{
    WORLD_STATE_STAGE_SHIP      = 9720,
    WORLD_STATE_STAGE_HARBOR    = 9721,
    WORLD_STATE_STAGE_RUINS     = 9722,
    WORLD_STATE_STAGE_JAINA     = 9723,
    WORLD_STATE_STAGE_STANDARDS = 9724,
    WORLD_STATE_STAGE_LAST      = 9725,
    WORLD_STATE_FINISHED        = 9726,
    WORLD_STATE_ATTACK_IN       = 9727,
    WORLD_STATE_CAPTAINS        = 9728,
    WORLD_STATE_SHIPS           = 9729,
    WORLD_STATE_INVADERS        = 9730,
    WORLD_STATE_GASHNUL         = 9731,
    WORLD_STATE_STANDARDS       = 9732,
    WORLD_STATE_WARLORD_IN      = 9733,
    WORLD_STATE_EXPLOSION_IN    = 9734
};

ObjectData const creatureData[] =
{
    { NPC_CAPTAIN_TORGOLEY,  DATA_TORGOLEY },
    { NPC_MARINE_ANDERSON,   DATA_ANDERSON },
    { NPC_MARINE_HALTERS,    DATA_HALTERS  },
    { NPC_SERGEANT_GRUD,     DATA_GRUD     },
    { NPC_WAVE_CALLER_ZULGA, DATA_ZULGA    },
    { NPC_JAINA_PROUDMOORE,  DATA_JAINA    },
    { 0,                     0             }
};

// A captain's ship: his oil drum, and where it burns afterwards
struct Ship
{
    uint32 Captain;
    Position Drum;
    Position Fires[3];
};

Ship const Ships[] =
{
    { DATA_FIRST_CAPTAIN,
        { -4068.4f, -4515.6f, 11.21f },
        {
            { -4068.4f, -4515.6f, 11.3f, 4.6f },
            { -4078.4f, -4519.1f, 10.0f, 1.3f },
            { -4074.8f, -4561.3f, 8.8f,  3.4f }
        } },
    { DATA_SECOND_CAPTAIN,
        { -3827.96f, -4802.88f, 11.54f },
        {
            { -3828.0f, -4802.9f, 11.6f, 3.8f },
            { -3821.2f, -4803.7f, 11.0f, 4.8f },
            { -3793.9f, -4773.2f, 6.4f,  3.3f }
        } },
    { DATA_THIRD_CAPTAIN,
        { -3926.48f, -4607.91f, 10.42f },
        {
            { -3926.5f, -4607.9f, 10.4f, 0.7f },
            { -3921.2f, -4615.3f, 10.5f, 4.0f },
            { -3927.0f, -4611.0f, 40.7f, 4.0f }
        } }
};

uint32 const ShipCount = uint32(std::size(Ships));

struct Standard
{
    Position Place;
    float RotationZ;
    float RotationW;
};

// Rotation: sine and cosine of half the orientation
Standard const Standards[] =
{
    { { -3739.89f, -4381.48f, 11.14f, 1.97f }, 0.83323f, 0.55292f },
    { { -3787.95f, -4327.24f, 9.57f,  0.40f }, 0.19867f, 0.98007f },
    { { -3744.97f, -4291.65f, 8.68f,  3.51f }, 0.98308f, -0.18315f }
};

uint32 const StandardCount = uint32(std::size(Standards));

Position const Pier = { -4009.0f, -4733.0f, 5.3f, 0.8f };
Position const OrcCamp = { -3964.0f, -4685.0f, 6.0f, 3.9f };
Position const HarborSquare = { -3964.0f, -4680.0f, 7.3f, 0.8f };
Position const RuinsStreet = { -3880.0f, -4600.0f, 9.0f, 0.8f };
Position const AtGashnul = { -3827.5f, -4539.5f, 9.2f, 3.9f };
Position const AtJaina = { -3714.0f, -4470.0f, -18.4f, 0.1f };
Position const IrisPlace = { -3703.17f, -4468.28f, -18.62f, 2.98f };
Position const GatecrusherPlace = { -3783.61f, -4268.7f, 7.5f, 4.96f };
Position const CraterRim = { -3653.44f, -4449.49f, -5.3f, 3.44f };
Position const InTheCrater = { -3681.0f, -4469.3f, -17.3f, 3.1f };

uint32 const AttackerCount = 7;
uint32 const InvadersWanted = 10;
uint32 const GashnulGroup = 3;                  // he and two wyverns
float const OrcCampRange = 20.0f;
float const DrumRange = 10.0f;
float const StandardRange = 5.0f;
float const CraterFloor = -15.0f;               // the grunts below it are caught in ice
uint32 const StepInterval = 1 * IN_MILLISECONDS;
uint32 const DrumWaits = 45 * IN_MILLISECONDS;

Seconds const AttackWait = 45s;
Seconds const FuseTime = 5s;
Seconds const WarlordWait = 45s;
Seconds const WarlordWaitAgain = 15s;

uint32 const FirstWave[] = { NPC_ROKNAH_GRUNT, NPC_ROKNAH_SKIRMISHER, NPC_ROKNAH_LOA_SINGER };
uint32 const SecondWave[] = { NPC_ROKNAH_GRUNT, NPC_ROKNAH_SKIRMISHER, NPC_ROKNAH_FELCASTER };

// The harbor and the ships, against the ruins behind it
bool IsInHarbor(Position const& where)
{
    return where.GetPositionX() < -3861.92f || where.GetPositionY() < -4700.0f;
}

bool IsSoldier(uint32 entry)
{
    switch (entry)
    {
        case NPC_ROKNAH_RAIDER:
        case NPC_ROKNAH_GRUNT:
        case NPC_ROKNAH_LOA_SINGER:
        case NPC_ROKNAH_HAG:
        case NPC_ROKNAH_HEADHUNTER:
        case NPC_ROKNAH_SKIRMISHER:
        case NPC_ROKNAH_FELCASTER:
        case NPC_ROKNAH_WAVE_CALLER:
        case NPC_AIRSHIP_CREWMAN:
        case NPC_AIRSHIP_MARINE:
        case NPC_SERGEANT_GRUD:
        case NPC_WAVE_CALLER_ZULGA:
        case NPC_OVERSEER_LURGUK:
            return true;
        default:
            return false;
    }
}
}

class instance_theramores_fall_alliance : public InstanceMapScript
{
public:
    instance_theramores_fall_alliance() : InstanceMapScript(TFAScriptName, MapTheramoreRuins) { }

    struct instance_theramores_fall_alliance_InstanceMapScript : public FallInstance
    {
        instance_theramores_fall_alliance_InstanceMapScript(Map* map) : FallInstance(map,
            {
                { WORLD_STATE_STAGE_SHIP,      "Theramore is gone. Defend the Lady Mehley!"                         },
                { WORLD_STATE_STAGE_HARBOR,    "Slay the captains, burn their ships and clear the harbor!"          },
                { WORLD_STATE_STAGE_RUINS,     "Slay Gash'nul and his wyverns in the ruins!"                        },
                { WORLD_STATE_STAGE_JAINA,     "Find Lady Jaina Proudmoore at the bottom of the crater!"            },
                { WORLD_STATE_STAGE_STANDARDS, "Take back Theramore's standards and destroy the Gatecrusher!"       },
                { WORLD_STATE_STAGE_LAST,      "Go back to Jaina and protect her!"                                  },
                { WORLD_STATE_FINISHED,        "Warlord Rok'nah is dead. The Focusing Iris is safe!"                }
            }, NPC_WARLORD_ROKNAH, Pier)
        {
            SetHeaders("TFA");
            SetBossNumber(ENCOUNTER_COUNT);
            SetPersistentDataCount(PERSISTENT_COUNT);
            LoadObjectData(creatureData, nullptr);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            FallInstance::OnCreatureCreate(creature);

            uint32 const entry = creature->GetEntry();
            if (entry == NPC_VICIOUS_WYVERN)
                _gashnulsWyverns.push_back(creature->GetGUID());
            else if (entry == NPC_LEAKING_OIL_DRUM)
                _drums.push_back(creature->GetGUID());
            else if (!IsSoldier(entry) || !creature->GetSpawnId())
                return;
            else if (creature->GetPositionZ() < CraterFloor)
                _frozen.push_back(creature->GetGUID());
            else if (creature->GetExactDist2d(&OrcCamp) < OrcCampRange)
                _attackers.push_back(creature->GetGUID());
            else if (IsInHarbor(creature->GetPosition()))
                _invaders.push_back(creature->GetGUID());
        }

        void OnUnitDeath(Unit* unit) override
        {
            FallInstance::OnUnitDeath(unit);
            if (GetStage() <= STAGE_HARBOR && std::ranges::find(_invaders, unit->GetGUID()) != _invaders.end())
                StorePersistentData(PERSISTENT_INVADERS, GetPersistentData(PERSISTENT_INVADERS) + 1);
        }

        void OnPlayerLeave(Player* player) override
        {
            FallInstance::OnPlayerLeave(player);
            player->RemoveAurasDueToSpell(SPELL_STANDARD_OF_THERAMORE);
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_READY)
                return IsCountdownRunning() && (GetStage() == STAGE_SHIP || GetStage() == STAGE_LAST_STAND) ? 1 : 0;

            return FallInstance::GetData(type);
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type != DATA_READY)
                FallInstance::SetData(type, data);
            else if (GetData(DATA_READY))
                SkipCountdown();
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!FallInstance::SetBossState(type, state))
                return false;

            if (type == DATA_LAST_FOE && state == DONE && !IsFinished())
                Celebrate();

            return true;
        }

        void Update(uint32 diff) override
        {
            FallInstance::Update(diff);
            if (_stepTimer > diff)
            {
                _stepTimer -= diff;
                return;
            }

            _stepTimer = StepInterval;
            Prepare();
            if (IsFinished())
                return;

            std::erase_if(_raiders, [this](ObjectGuid const& guid) { return !IsAlive(guid); });
            if (!GetAnyPlayer())
            {
                GiveUp();
                return;
            }

            switch (GetStage())
            {
                case STAGE_SHIP:
                    UpdateShip();
                    break;
                case STAGE_HARBOR:
                    UpdateHarbor();
                    break;
                case STAGE_RUINS:
                    UpdateRuins();
                    break;
                case STAGE_JAINA:
                    UpdateJaina();
                    break;
                case STAGE_STANDARDS:
                    UpdateStandards();
                    break;
                case STAGE_LAST_STAND:
                    UpdateLastStand();
                    break;
                default:
                    break;
            }
        }

    private:
        enum PersistentData
        {
            PERSISTENT_SHIPS            = PERSISTENT_SCENARIO_COUNT,    // a bit for each that burns
            PERSISTENT_INVADERS,
            PERSISTENT_STANDARDS,                                       // a bit for each that is taken
            PERSISTENT_COUNT
        };

        // Once, with the first player: the places the script looks at from afar. After a restart also what has
        // changed there. Then the ice, which a respawned grunt needs again.
        void Prepare()
        {
            if (!_isPrepared)
            {
                if (!GetAnyPlayer())
                    return;

                _isPrepared = true;
                for (Position const& place : { OrcCamp, AtGashnul, AtJaina, GatecrusherPlace, CraterRim })
                    instance->LoadGrid(place.GetPositionX(), place.GetPositionY());

                for (Ship const& ship : Ships)
                    instance->LoadGrid(ship.Drum.GetPositionX(), ship.Drum.GetPositionY());

                for (uint32 i = 0; i < ShipCount; ++i)
                    if (HasBit(PERSISTENT_SHIPS, i))
                        SetOnFire(i);

                if (IsFinished())
                    return;

                if (TempSummon* iris = instance->SummonCreature(NPC_FOCUSING_IRIS, IrisPlace))
                    _iris = iris->GetGUID();
            }

            for (ObjectGuid const& guid : _frozen)
            {
                Creature* grunt = instance->GetCreature(guid);
                if (!grunt || !grunt->IsAlive())
                    continue;

                if (!grunt->IsImmuneToPC())
                {
                    grunt->SetReactState(REACT_PASSIVE);
                    grunt->SetImmuneToAll(true);
                }

                if (!grunt->HasAura(SPELL_ICE_BLOCK))
                    grunt->AddAura(SPELL_ICE_BLOCK, grunt);
            }

            if (GetStage() > STAGE_JAINA && !IsFinished())
                TurnToIris();
        }

        void TurnToIris()
        {
            Creature* jaina = GetCreature(DATA_JAINA);
            Creature* iris = instance->GetCreature(_iris);
            if (jaina && iris && !jaina->HasUnitState(UNIT_STATE_CASTING))
                jaina->CastSpell(iris, SPELL_ARCANE_BEAM, false);
        }

        // Everybody is dead or gone. Whom the script has brought leaves, the others go home by themselves.
        void GiveUp()
        {
            if (GetStage() == STAGE_SHIP)
                _hasAttackBegun = false;

            if (GetStage() != STAGE_LAST_STAND || !_hasStandBegun)
                return;

            _hasStandBegun = false;
            _isSecondTry = true;
            StopCountdown();
            scheduler.CancelAll();
            for (ObjectGuid const& guid : _raiders)
                if (Creature* raider = instance->GetCreature(guid))
                    raider->DespawnOrUnsummon();

            _raiders.clear();
            if (Creature* warlord = instance->GetCreature(_warlord))
                warlord->DespawnOrUnsummon();

            _warlord.Clear();
            if (GetBossState(DATA_LAST_FOE) == IN_PROGRESS)
                SetBossState(DATA_LAST_FOE, NOT_STARTED);
        }

        // ---------------------------------------------------------------------------------- stage 1

        void UpdateShip()
        {
            if (!_introSaid)
            {
                _introSaid = true;
                Say(DATA_TORGOLEY, SAY_WHAT_HAPPENED, 3s);
                Say(DATA_TORGOLEY, SAY_BE_READY, 9s);
                Say(DATA_TORGOLEY, SAY_SHIP_STAYS, 16s);
                Say(DATA_ANDERSON, SAY_STAY_ON_BOARD, 23s);
            }

            uint32 const living = uint32(std::ranges::count_if(_attackers,
                [this](ObjectGuid const& guid) { return IsAlive(guid); }));
            if (!living)
            {
                StopCountdown();
                SetCheckpoint(HarborSquare);
                StartStage(STAGE_HARBOR);
                return;
            }

            if (_hasAttackBegun)
            {
                for (ObjectGuid const& guid : _attackers)
                    SendAtPlayers(instance->GetCreature(guid));
                return;
            }

            // Somebody goes to them, or has struck one of them.
            if (living < AttackerCount || FindNearestPlayer(OrcCamp, 30.0f))
            {
                StopCountdown();
                BeginAttack();
            }
            else if (!IsCountdownRunning())
                StartCountdown(WORLD_STATE_ATTACK_IN, AttackWait, [this] { BeginAttack(); });
        }

        void BeginAttack()
        {
            _hasAttackBegun = true;
            Say(DATA_GRUD, SAY_A_SHIP);
            Say(DATA_ZULGA, SAY_MERELY_A_TRANSPORT, 2s);
            Say(DATA_GRUD, SAY_MOVE_IT, 5s);
            Say(DATA_ANDERSON, SAY_HERE_THEY_COME, 1s);
            Say(DATA_HALTERS, SAY_FOR_THERAMORE, 3s);
        }

        // ---------------------------------------------------------------------------------- stage 2

        void UpdateHarbor()
        {
            uint32 captains = 0;
            std::vector<Position> captainPlaces;
            std::vector<Position> drumPlaces;
            for (uint32 i = 0; i < ShipCount; ++i)
            {
                Ship const& ship = Ships[i];
                if (GetBossState(ship.Captain) != DONE)
                {
                    captainPlaces.push_back(ship.Drum);
                    continue;
                }

                ++captains;
                if (HasBit(PERSISTENT_SHIPS, i))
                    continue;

                drumPlaces.push_back(ship.Drum);
                _drumTime[i] += StepInterval;
                if (!IsCountdownRunning() && (_drumTime[i] > DrumWaits || FindNearestPlayer(ship.Drum, DrumRange)))
                {
                    Announce("The oil burns! Get away from the drum!");
                    StartCountdown(WORLD_STATE_EXPLOSION_IN, FuseTime, [this, i] { BlowUp(i); });
                }
            }

            uint32 const ships = CountBits(PERSISTENT_SHIPS, ShipCount);
            uint32 const invaders = std::min(GetPersistentData(PERSISTENT_INVADERS), InvadersWanted);
            ShowWorldState(WORLD_STATE_CAPTAINS, captains);
            ShowWorldState(WORLD_STATE_SHIPS, ships);
            ShowWorldState(WORLD_STATE_INVADERS, invaders);
            if (!drumPlaces.empty())
                ShowWay(drumPlaces, "Oil drum");
            else if (!captainPlaces.empty())
                ShowWay(captainPlaces, "Captain of the Horde");
            else if (invaders < InvadersWanted)
                ShowWay(GetPlacesOfLiving(_invaders), "Invaders");

            if (captains < ShipCount || ships < ShipCount || (invaders < InvadersWanted && IsAnyAlive(_invaders)))
                return;

            ShowWorldState(WORLD_STATE_CAPTAINS, 0);
            ShowWorldState(WORLD_STATE_SHIPS, 0);
            ShowWorldState(WORLD_STATE_INVADERS, 0);
            SetCheckpoint(RuinsStreet);
            StartStage(STAGE_RUINS);
        }

        void BlowUp(uint32 ship)
        {
            SetBit(PERSISTENT_SHIPS, ship);
            if (Creature* drum = FindNear(_drums, Ships[ship].Drum, DrumRange))
                drum->CastSpell(drum, SPELL_CANNON_EXPLOSION, true);

            SetOnFire(ship);
        }

        void SetOnFire(uint32 ship)
        {
            if (Creature* drum = FindNear(_drums, Ships[ship].Drum, DrumRange))
                drum->DespawnOrUnsummon(1s);

            for (Position const& fire : Ships[ship].Fires)
                PlaceObject(GO_LARGE_FIRE, fire);
        }

        // ---------------------------------------------------------------------------------- stage 3

        void UpdateRuins()
        {
            uint32 slain = GetBossState(DATA_STORM_CALLER) == DONE ? 1 : 0;
            for (ObjectGuid const& guid : _gashnulsWyverns)
                if (!IsAlive(guid))
                    ++slain;

            if (slain < GashnulGroup)
            {
                ShowWorldState(WORLD_STATE_GASHNUL, slain);
                ShowWay({ AtGashnul }, "Gash'nul");
                return;
            }

            ShowWorldState(WORLD_STATE_GASHNUL, 0);
            SetCheckpoint(AtGashnul);
            StartStage(STAGE_JAINA);
        }

        // ---------------------------------------------------------------------------------- stage 4

        void UpdateJaina()
        {
            Creature* jaina = GetCreature(DATA_JAINA);
            if (!jaina)
                return;

            ShowWay({ AtJaina }, "Lady Jaina Proudmoore");
            if (_talkTime)
            {
                --_talkTime;
                if (!_talkTime)
                {
                    TurnToIris();
                    StartStage(STAGE_STANDARDS);
                }
                return;
            }

            if (!FindNearestPlayer(jaina->GetPosition(), 20.0f))
                return;

            SetCheckpoint(AtJaina);
            Say(DATA_JAINA, SAY_ABERRATION);
            Say(DATA_JAINA, SAY_SECURE_THE_IRIS, 6s);
            _talkTime = 12;
        }

        // ---------------------------------------------------------------------------------- stage 5

        void UpdateStandards()
        {
            BringStandards();

            std::vector<Position> places;
            for (uint32 i = 0; i < StandardCount; ++i)
            {
                if (HasBit(PERSISTENT_STANDARDS, i))
                    continue;

                Position const& place = Standards[i].Place;
                if (FindNearestPlayer(place, StandardRange))
                    TakeStandard(i);
                else
                    places.push_back(place);
            }

            uint32 const taken = CountBits(PERSISTENT_STANDARDS, StandardCount);
            ShowWorldState(WORLD_STATE_STANDARDS, taken);
            if (places.empty())
                ShowWay({ GatecrusherPlace }, "Gatecrusher");
            else
                ShowWay(places, "Stolen standard");

            if (taken < StandardCount || GetBossState(DATA_WAR_ENGINE) != DONE)
                return;

            ShowWorldState(WORLD_STATE_STANDARDS, 0);
            StartStage(STAGE_LAST_STAND);
        }

        void BringStandards()
        {
            if (_hasBroughtStandards)
                return;

            _hasBroughtStandards = true;
            for (uint32 i = 0; i < StandardCount; ++i)
            {
                if (HasBit(PERSISTENT_STANDARDS, i))
                    continue;

                Standard const& standard = Standards[i];
                if (GameObject* go = instance->SummonGameObject(GO_STOLEN_STANDARD, standard.Place, 0.0f, 0.0f,
                    standard.RotationZ, standard.RotationW, 0))
                    _standards[i] = go->GetGUID();
            }

            if (GetBossState(DATA_WAR_ENGINE) != DONE)
                instance->SummonCreature(NPC_GATECRUSHER, GatecrusherPlace);
        }

        void TakeStandard(uint32 index)
        {
            SetBit(PERSISTENT_STANDARDS, index);
            if (GameObject* go = instance->GetGameObject(_standards[index]))
                go->DespawnOrUnsummon();

            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->IsAlive())
                        player->CastSpell(player, SPELL_STANDARD_OF_THERAMORE, true);
        }

        // ---------------------------------------------------------------------------------- stage 6

        void UpdateLastStand()
        {
            // the copy was left between the last foe's death and the end
            if (GetBossState(DATA_LAST_FOE) == DONE)
            {
                Celebrate();
                return;
            }

            if (_hasStandBegun)
            {
                for (ObjectGuid const& guid : _raiders)
                    SendAtPlayers(instance->GetCreature(guid));

                if (_isWarlordFree)
                    SendAtPlayers(instance->GetCreature(_warlord));
                return;
            }

            ShowWay({ AtJaina }, "Lady Jaina Proudmoore");
            if (!FindNearestPlayer(AtJaina, 25.0f))
                return;

            _hasStandBegun = true;
            _isWarlordFree = false;
            SetCheckpoint(AtJaina);
            Say(DATA_JAINA, SAY_PROTECT_ME, 1s);
            StartCountdown(WORLD_STATE_WARLORD_IN, _isSecondTry ? WarlordWaitAgain : WarlordWait,
                [this] { BringWarlord(); });
            if (_isSecondTry)
                return;

            scheduler.Schedule(4s, [this](TaskContext const& /*context*/) { SendWave(FirstWave); });
            scheduler.Schedule(24s, [this](TaskContext const& /*context*/) { SendWave(SecondWave); });
        }

        template <std::size_t N>
        void SendWave(uint32 const (&wave)[N])
        {
            float side = -3.0f;
            for (uint32 entry : wave)
            {
                Position where = CraterRim;
                where.m_positionY += side;
                side += 3.0f;
                TempSummon* raider = instance->SummonCreature(entry, where);
                if (!raider)
                    continue;

                raider->setActive(true);
                raider->SetWalk(false);
                raider->SetHomePosition(InTheCrater);
                _raiders.push_back(raider->GetGUID());
            }
        }

        // He comes down, he and Jaina have words, then he fights.
        void BringWarlord()
        {
            TempSummon* warlord = instance->SummonCreature(NPC_WARLORD_ROKNAH, CraterRim);
            if (!warlord)
                return;

            _warlord = warlord->GetGUID();
            warlord->setActive(true);
            warlord->SetWalk(false);
            warlord->SetReactState(REACT_PASSIVE);
            warlord->SetImmuneToAll(true);
            warlord->SetHomePosition(InTheCrater);
            warlord->GetMotionMaster()->MovePoint(0, InTheCrater);
            DCPandaria::SayIfText(warlord, SAY_KILL_HER, nullptr, 1s);
            Say(DATA_JAINA, SAY_COWARDS, 7s);
            DCPandaria::SayIfText(warlord, SAY_BRAVE_WORDS, nullptr, 14s);
            Say(DATA_JAINA, SAY_NO_MERCY, 20s);
            scheduler.Schedule(27s, [this](TaskContext const& /*context*/)
            {
                Creature* creature = instance->GetCreature(_warlord);
                if (!creature || !creature->IsAlive())
                    return;

                _isWarlordFree = true;
                creature->SetImmuneToAll(false);
                creature->SetReactState(REACT_AGGRESSIVE);
                DCPandaria::SayIfText(creature, SAY_YOUR_HEAD);
                SendAtPlayers(creature);
            });
        }

        void Celebrate()
        {
            StopCountdown();
            scheduler.CancelAll();
            for (ObjectGuid const& guid : _raiders)
                if (Creature* raider = instance->GetCreature(guid))
                    raider->DespawnOrUnsummon(2s);

            if (Creature* jaina = GetCreature(DATA_JAINA))
                jaina->InterruptNonMeleeSpells(false);

            if (Creature* iris = instance->GetCreature(_iris))
                iris->DespawnOrUnsummon(1s);

            Say(DATA_JAINA, SAY_THANKS, 3s);
            Say(DATA_JAINA, SAY_FAREWELL, 15s);
            FinishScenario();
        }

        uint32 _stepTimer = StepInterval;
        bool _isPrepared = false;
        ObjectGuid _iris;
        GuidVector _frozen;
        GuidVector _drums;

        bool _introSaid = false;
        bool _hasAttackBegun = false;
        GuidVector _attackers;

        GuidVector _invaders;
        uint32 _drumTime[ShipCount] = { };      // since the captain's death

        GuidVector _gashnulsWyverns;
        uint32 _talkTime = 0;                   // steps until Jaina has said what she wants

        bool _hasBroughtStandards = false;
        ObjectGuid _standards[StandardCount];

        bool _hasStandBegun = false;
        bool _isSecondTry = false;
        bool _isWarlordFree = false;
        ObjectGuid _warlord;
        GuidVector _raiders;                    // whom this script has brought
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_theramores_fall_alliance_InstanceMapScript(map);
    }
};

void AddSC_instance_theramores_fall_alliance()
{
    new instance_theramores_fall_alliance();

    // The Theramore Survivor at the Shrine of Seven Stars
    DCPandaria::AddScenarioGuide({ NPC_THERAMORE_SURVIVOR, MapTheramoreRuins, 230,
        "Take us to the ruins of Theramore. (Scenario \"Theramore's Fall\", 1 to 3 players)",
        { -4023.08f, -4748.8f, 5.3f, 0.781f }, WorldLocation(870, 963.0f, 344.0f, 452.1f, 5.695f), TEAM_ALLIANCE });
}
