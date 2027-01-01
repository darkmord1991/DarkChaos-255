/*
 * Theramore's Fall, the Horde's side (map 999): the instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (instance_fall_of_theramore_horde.cpp and
 * fall_of_theramore_horde.cpp of src/server/scripts/Pandaria/Scenarios/FallOfTheramoreHorde at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_theramores_fall_horde         map 999
 *
 * Five stages, the evening before the mana bomb falls:
 *   To the waterline           six powder barrels on the ships and piers, and three captains.
 *   The Blastmaster            Sparkfuse needs half a minute for his charges, and the garrison has noticed.
 *   Gryphon down               Baldruc and his two gryphons.
 *   Tanks for nothing          Big Bessa and three tanks without a crew.
 *   Fly, spy                   Thalen Songweaver sits in the cellar, the key is upstairs with Hedric Evencane.
 *
 * DC deltas vs LoA:
 *   * Nobody has to click. A barrel or a tank burns when a player stands next to it, five seconds later it blows up.
 *     Thalen is free when a player comes back to him after Hedric Evencane's death.
 *   * LoA has nothing between the harbor and the gryphons but a talk with Sparkfuse; here two groups attack him.
 *   * All the enemies are there from the start.
 *   * The closed gates of the city are not here: no client of this server has their model, and nothing is behind them.
 *   * After a wipe the attack on Sparkfuse starts again. Everything else stays as it was.
 */

#include "../pandaria_script_helpers.h"
#include "Creature.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "pandaria_scenario.h"
#include "theramores_fall_horde_dc.h"
#include <iterator>
#include <vector>

using namespace TheramoresFall;

namespace
{
enum Stages
{
    STAGE_WATERLINE             = 0,
    STAGE_BLASTMASTER           = 1,
    STAGE_GRYPHONS              = 2,
    STAGE_TANKS                 = 3,
    STAGE_SPY                   = 4
};

enum Texts
{
    // Captain Drok
    SAY_SIEGE_HAS_FAILED        = 0,
    SAY_CONTINGENCY_PLAN        = 1,
    SAY_YOUR_ORDERS             = 2,

    // Blastmaster Sparkfuse
    SAY_SINKHOLE                = 0,

    // Baldruc
    SAY_SHIPS_ARE_AFLAME        = 0,

    // Thalen Songweaver
    SAY_ABOUT_TIME              = 0,
    SAY_HEDRIC_HAS_THE_KEY      = 1,
    SAY_MY_THANKS               = 2,
    SAY_MERELY_A_FEINT          = 3,
    SAY_AIRSHIP_DRAWS_NEAR      = 4,
    SAY_FAREWELL                = 5
};

enum WorldStates
{
    WORLD_STATE_STAGE_WATERLINE = 9740,
    WORLD_STATE_STAGE_BLASTER   = 9741,
    WORLD_STATE_STAGE_GRYPHONS  = 9742,
    WORLD_STATE_STAGE_TANKS     = 9743,
    WORLD_STATE_STAGE_SPY       = 9744,
    WORLD_STATE_FINISHED        = 9745,
    WORLD_STATE_BARRELS         = 9746,
    WORLD_STATE_CAPTAINS        = 9747,
    WORLD_STATE_EXPLOSION_IN    = 9748,
    WORLD_STATE_CHARGES_IN      = 9749,
    WORLD_STATE_GRYPHONS        = 9750,
    WORLD_STATE_TANKS           = 9751,
    WORLD_STATE_KEY             = 9752
};

ObjectData const creatureData[] =
{
    { NPC_CAPTAIN_DROK,          DATA_DROK      },
    { NPC_BLASTMASTER_SPARKFUSE, DATA_SPARKFUSE },
    { NPC_THALEN_SONGWEAVER,     DATA_THALEN    },
    { NPC_BALDRUC,               DATA_BALDRUC   },
    { 0,                         0              }
};

// What blows up, and where it burns afterwards
struct Charge
{
    Position Place;
    std::vector<Position> Fires;
};

std::vector<Charge> const Barrels =
{
    { { -3907.83f, -4753.79f, 13.67f },
        {
            { -3911.6f, -4752.5f, 13.7f, 0.4f },
            { -3908.3f, -4762.0f, 13.3f, 2.1f },
            { -3924.5f, -4753.9f, 13.2f, 3.6f },
            { -3917.8f, -4769.6f, 13.2f, 5.0f },
            { -3932.8f, -4767.7f, 13.2f, 1.2f },
            { -3932.2f, -4782.9f, 17.9f, 4.3f }
        } },
    { { -3921.81f, -4679.49f, 17.73f },
        {
            { -3922.0f, -4679.9f, 17.8f, 0.9f },
            { -3925.7f, -4689.0f, 18.9f, 2.7f },
            { -3912.9f, -4673.3f, 13.2f, 4.1f },
            { -3917.8f, -4665.3f, 13.1f, 5.5f },
            { -3905.2f, -4660.2f, 13.3f, 1.8f },
            { -3895.9f, -4654.9f, 19.3f, 3.2f }
        } },
    { { -3954.05f, -4633.54f, 17.71f },
        {
            { -3954.2f, -4633.5f, 17.7f, 0.6f },
            { -3948.0f, -4628.3f, 13.2f, 2.3f },
            { -3957.5f, -4643.2f, 18.9f, 3.9f },
            { -3934.9f, -4625.5f, 13.1f, 5.2f },
            { -3937.7f, -4607.3f, 13.3f, 1.5f },
            { -3927.1f, -4605.6f, 20.3f, 4.6f }
        } },
    { { -3987.94f, -4599.69f, 17.69f },
        {
            { -3988.5f, -4600.1f, 17.8f, 0.2f },
            { -3987.7f, -4589.7f, 13.2f, 2.0f },
            { -3997.6f, -4593.6f, 18.0f, 3.4f },
            { -3977.1f, -4587.5f, 13.2f, 4.9f },
            { -3980.2f, -4572.0f, 13.2f, 1.1f },
            { -3966.4f, -4571.5f, 19.5f, 5.8f }
        } },
    { { -4008.68f, -4754.33f, 13.15f },
        {
            { -4009.5f, -4753.2f, 13.2f, 0.7f },
            { -4005.0f, -4745.4f, 13.1f, 2.5f },
            { -4000.6f, -4761.9f, 18.4f, 4.0f },
            { -4012.0f, -4736.5f, 13.1f, 5.4f },
            { -3991.4f, -4760.0f, 19.2f, 1.6f },
            { -4026.6f, -4740.4f, 13.3f, 3.1f }
        } },
    { { -4076.49f, -4511.3f, 13.66f },
        {
            { -4077.3f, -4511.5f, 13.7f, 0.3f },
            { -4085.8f, -4519.6f, 13.3f, 2.2f },
            { -4075.4f, -4527.8f, 13.2f, 3.7f },
            { -4086.8f, -4536.2f, 13.2f, 5.1f },
            { -4098.0f, -4532.0f, 13.1f, 1.3f }
        } }
};

std::vector<Charge> const Tanks =
{
    { { -3728.96f, -4326.44f, 10.51f }, { { -3728.96f, -4326.44f, 10.51f, 3.2f } } },
    { { -3791.8f, -4297.25f, 9.34f },   { { -3791.8f, -4297.25f, 9.34f, 0.5f }   } },
    { { -3736.83f, -4286.5f, 8.77f },   { { -3736.83f, -4286.5f, 8.77f, 3.8f }   } }
};

struct Captain
{
    uint32 Encounter;
    Position Place;
};

Captain const Captains[] =
{
    { DATA_FIRST_CAPTAIN,  { -3914.1f, -4679.64f, 13.1f }    },
    { DATA_SECOND_CAPTAIN, { -3906.73f, -4758.04f, 13.52f }  },
    { DATA_THIRD_CAPTAIN,  { -4089.94f, -4537.42f, 13.09f }  }
};

uint32 const CaptainCount = uint32(std::size(Captains));

Position const DeckOfTheSeaWolf = { -3800.0f, -4776.0f, 7.5f, 0.95f };
Position const AtSparkfuse = { -3879.5f, -4594.0f, 8.75f, 0.75f };
Position const CityStreet = { -3836.0f, -4556.0f, 9.5f, 3.85f };
Position const AtBaldruc = { -3803.0f, -4516.0f, 11.63f, 0.75f };
Position const AtBigBessa = { -3771.0f, -4320.0f, 9.73f, 1.95f };
Position const AtHedric = { -3729.5f, -4548.0f, 27.2f, 3.56f };
Position const AtThalen = { -3728.8f, -4555.0f, 4.83f, 6.0f };
Position const PortalPlace = { -3727.5f, -4558.4f, 4.83f, 0.9f };

uint32 const GryphonGroup = 3;                  // Baldruc and two gryphons
float const ChargeRange = 8.0f;
float const SparkfuseRange = 12.0f;
float const ThalenRange = 6.5f;                 // the hall above him is seven yards higher
uint32 const StepInterval = 1 * IN_MILLISECONDS;

Seconds const FuseTime = 5s;
Seconds const ChargesTime = 30s;

uint32 const FirstPatrol[] = { NPC_THERAMORE_FOOTMAN, NPC_THERAMORE_FOOTMAN, NPC_THERAMORE_MARKSMAN };
uint32 const SecondPatrol[] = { NPC_THERAMORE_FOOTMAN, NPC_THERAMORE_ARCANIST, NPC_THERAMORE_FAITHFUL };
}

class instance_theramores_fall_horde : public InstanceMapScript
{
public:
    instance_theramores_fall_horde() : InstanceMapScript(TFHScriptName, MapTheramoreCity) { }

    struct instance_theramores_fall_horde_InstanceMapScript : public FallInstance
    {
        instance_theramores_fall_horde_InstanceMapScript(Map* map) : FallInstance(map,
            {
                { WORLD_STATE_STAGE_WATERLINE, "Slay the captains and blow up the powder barrels on their ships!"   },
                { WORLD_STATE_STAGE_BLASTER,   "Find Blastmaster Sparkfuse and protect him while he works!"         },
                { WORLD_STATE_STAGE_GRYPHONS,  "Slay the gryphon master Baldruc and his gryphons!"                  },
                { WORLD_STATE_STAGE_TANKS,     "Destroy Big Bessa and the unmanned tanks!"                          },
                { WORLD_STATE_STAGE_SPY,       "Find Thalen Songweaver in the cellar of the citadel!"               },
                { WORLD_STATE_FINISHED,        "Thalen Songweaver is free!"                                         }
            }, NPC_THALEN_SONGWEAVER, DeckOfTheSeaWolf)
        {
            SetHeaders("TFH");
            SetBossNumber(ENCOUNTER_COUNT);
            SetPersistentDataCount(PERSISTENT_COUNT);
            LoadObjectData(creatureData, nullptr);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            FallInstance::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_POWDER_BARREL:
                    _barrels.push_back(creature->GetGUID());
                    break;
                case NPC_UNMANNED_TANK:
                    _tanks.push_back(creature->GetGUID());
                    break;
                case NPC_THERAMORE_GRYPHON:
                    _gryphons.push_back(creature->GetGUID());
                    break;
                default:
                    break;
            }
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

            std::erase_if(_patrol, [this](ObjectGuid const& guid) { return !IsAlive(guid); });
            if (!GetAnyPlayer())
            {
                GiveUp();
                return;
            }

            switch (GetStage())
            {
                case STAGE_WATERLINE:
                    UpdateWaterline();
                    break;
                case STAGE_BLASTMASTER:
                    UpdateBlastmaster();
                    break;
                case STAGE_GRYPHONS:
                    UpdateGryphons();
                    break;
                case STAGE_TANKS:
                    UpdateTanks();
                    break;
                case STAGE_SPY:
                    UpdateSpy();
                    break;
                default:
                    break;
            }
        }

    private:
        enum PersistentData
        {
            PERSISTENT_BARRELS          = PERSISTENT_SCENARIO_COUNT,    // a bit for each that has blown up
            PERSISTENT_TANKS,                                           // the same
            PERSISTENT_COUNT
        };

        // Once, with the first player: the places the script looks at from afar, and after a restart what has changed.
        void Prepare()
        {
            if (_isPrepared || !GetAnyPlayer())
                return;

            _isPrepared = true;
            for (Position const& place : { AtSparkfuse, AtBaldruc, AtBigBessa, AtThalen })
                instance->LoadGrid(place.GetPositionX(), place.GetPositionY());

            PrepareCharges(Barrels, _barrels, PERSISTENT_BARRELS);
            PrepareCharges(Tanks, _tanks, PERSISTENT_TANKS);

            // The checkpoint is not saved.
            if (GetStage() == STAGE_GRYPHONS)
                SetCheckpoint(AtSparkfuse);
            else if (GetStage() == STAGE_TANKS)
                SetCheckpoint(AtBaldruc);
            else if (GetStage() == STAGE_SPY)
                SetCheckpoint(AtBigBessa);

            if (IsFinished())
                if (Creature* thalen = GetCreature(DATA_THALEN))
                    thalen->RemoveAurasDueToSpell(SPELL_ARCANE_SHACKLES);
        }

        void PrepareCharges(std::vector<Charge> const& charges, GuidVector const& creatures, uint32 persistent)
        {
            for (uint32 i = 0; i < charges.size(); ++i)
            {
                instance->LoadGrid(charges[i].Place.GetPositionX(), charges[i].Place.GetPositionY());
                if (HasBit(persistent, i))
                    SetOnFire(charges[i], creatures);
            }
        }

        // Everybody is dead or gone.
        void GiveUp()
        {
            if (!_isSparkfuseBusy)
                return;

            _isSparkfuseBusy = false;
            StopCountdown();
            scheduler.CancelAll();
            for (ObjectGuid const& guid : _patrol)
                if (Creature* soldier = instance->GetCreature(guid))
                    soldier->DespawnOrUnsummon();

            _patrol.clear();
        }

        // ---------------------------------------------------------------------------------- barrels and tanks

        // Returns the places that are left.
        std::vector<Position> UpdateCharges(std::vector<Charge> const& charges, GuidVector const& creatures,
            uint32 persistent, char const* warning)
        {
            std::vector<Position> places;
            for (uint32 i = 0; i < charges.size(); ++i)
            {
                if (HasBit(persistent, i))
                    continue;

                places.push_back(charges[i].Place);
                if (IsCountdownRunning() || !FindNearestPlayer(charges[i].Place, ChargeRange))
                    continue;

                Announce(warning);
                Charge const& charge = charges[i];
                StartCountdown(WORLD_STATE_EXPLOSION_IN, FuseTime, [this, &charge, &creatures, persistent, i]
                {
                    SetBit(persistent, i);
                    if (Creature* creature = FindNear(creatures, charge.Place, ChargeRange))
                        creature->CastSpell(creature, SPELL_CANNON_EXPLOSION, true);

                    SetOnFire(charge, creatures);
                });
            }

            return places;
        }

        // A barrel is gone, a tank stands there in flames.
        void SetOnFire(Charge const& charge, GuidVector const& creatures)
        {
            if (Creature* creature = FindNear(creatures, charge.Place, ChargeRange))
                if (creature->GetEntry() == NPC_POWDER_BARREL)
                    creature->DespawnOrUnsummon(1s);

            for (Position const& fire : charge.Fires)
                PlaceObject(GO_LARGE_FIRE, fire);
        }

        // ---------------------------------------------------------------------------------- stage 1

        void UpdateWaterline()
        {
            if (!_introSaid)
            {
                _introSaid = true;
                Say(DATA_DROK, SAY_SIEGE_HAS_FAILED, 3s);
                Say(DATA_DROK, SAY_CONTINGENCY_PLAN, 9s);
                Say(DATA_DROK, SAY_YOUR_ORDERS, 15s);
            }

            std::vector<Position> const barrels = UpdateCharges(Barrels, _barrels, PERSISTENT_BARRELS,
                "The fuse burns! Get away from the powder!");

            uint32 captains = 0;
            std::vector<Position> captainPlaces;
            for (Captain const& captain : Captains)
            {
                if (GetBossState(captain.Encounter) == DONE)
                    ++captains;
                else
                    captainPlaces.push_back(captain.Place);
            }

            ShowWorldState(WORLD_STATE_BARRELS, uint32(Barrels.size() - barrels.size()));
            ShowWorldState(WORLD_STATE_CAPTAINS, captains);
            if (!barrels.empty())
                ShowWay(barrels, "Powder barrel");
            else if (!captainPlaces.empty())
                ShowWay(captainPlaces, "Captain of the Alliance");

            if (captains < CaptainCount || !barrels.empty())
                return;

            ShowWorldState(WORLD_STATE_BARRELS, 0);
            ShowWorldState(WORLD_STATE_CAPTAINS, 0);
            StartStage(STAGE_BLASTMASTER);
        }

        // ---------------------------------------------------------------------------------- stage 2

        void UpdateBlastmaster()
        {
            ShowWay({ AtSparkfuse }, "Blastmaster Sparkfuse");
            if (_isSparkfuseBusy)
            {
                for (ObjectGuid const& guid : _patrol)
                    SendAtPlayers(instance->GetCreature(guid));

                if (IsCountdownRunning() || !_patrol.empty())
                    return;

                _isSparkfuseBusy = false;
                StartStage(STAGE_GRYPHONS);
                if (GetBossState(DATA_STORM_CALLER) != DONE)
                    Say(DATA_BALDRUC, SAY_SHIPS_ARE_AFLAME, 4s);
                return;
            }

            if (!FindNearestPlayer(AtSparkfuse, SparkfuseRange))
                return;

            _isSparkfuseBusy = true;
            SetCheckpoint(AtSparkfuse);
            Say(DATA_SPARKFUSE, SAY_SINKHOLE);
            StartCountdown(WORLD_STATE_CHARGES_IN, ChargesTime, [this] { Announce("The charges are ready!"); });
            scheduler.Schedule(3s, [this](TaskContext const& /*context*/) { SendPatrol(FirstPatrol); });
            scheduler.Schedule(20s, [this](TaskContext const& /*context*/) { SendPatrol(SecondPatrol); });
        }

        template <std::size_t N>
        void SendPatrol(uint32 const (&patrol)[N])
        {
            float side = -3.0f;
            for (uint32 entry : patrol)
            {
                Position where = CityStreet;
                where.m_positionX += side;
                where.m_positionY -= side;
                side += 3.0f;
                TempSummon* soldier = instance->SummonCreature(entry, where);
                if (!soldier)
                    continue;

                soldier->setActive(true);
                soldier->SetWalk(false);
                soldier->SetHomePosition(AtSparkfuse);
                _patrol.push_back(soldier->GetGUID());
            }
        }

        // ---------------------------------------------------------------------------------- stage 3

        void UpdateGryphons()
        {
            uint32 slain = GetBossState(DATA_STORM_CALLER) == DONE ? 1 : 0;
            for (ObjectGuid const& guid : _gryphons)
                if (!IsAlive(guid))
                    ++slain;

            if (slain < GryphonGroup)
            {
                ShowWorldState(WORLD_STATE_GRYPHONS, slain);
                ShowWay({ AtBaldruc }, "Baldruc");
                return;
            }

            ShowWorldState(WORLD_STATE_GRYPHONS, 0);
            SetCheckpoint(AtBaldruc);
            StartStage(STAGE_TANKS);
        }

        // ---------------------------------------------------------------------------------- stage 4

        void UpdateTanks()
        {
            std::vector<Position> const tanks = UpdateCharges(Tanks, _tanks, PERSISTENT_TANKS,
                "Get away from the sabotaged tank before it blows!");

            ShowWorldState(WORLD_STATE_TANKS, uint32(Tanks.size() - tanks.size()));
            bool const isBessaDestroyed = GetBossState(DATA_WAR_ENGINE) == DONE;
            if (!isBessaDestroyed)
                ShowWay({ AtBigBessa }, "Big Bessa");
            else if (!tanks.empty())
                ShowWay(tanks, "Unmanned tank");

            if (!isBessaDestroyed || !tanks.empty())
                return;

            ShowWorldState(WORLD_STATE_TANKS, 0);
            SetCheckpoint(AtBigBessa);
            StartStage(STAGE_SPY);
        }

        // ---------------------------------------------------------------------------------- stage 5

        void UpdateSpy()
        {
            bool const isHedricDead = GetBossState(DATA_LAST_FOE) == DONE;
            ShowWorldState(WORLD_STATE_KEY, _isThalenFound && !isHedricDead ? 1 : 0);
            if (_isThalenFound && !isHedricDead)
            {
                ShowWay({ AtHedric }, "Hedric Evencane");
                return;
            }

            ShowWay({ AtThalen }, "Thalen Songweaver");
            if (!FindNearestPlayer(AtThalen, ThalenRange))
                return;

            if (isHedricDead)
            {
                FreeThalen();
                return;
            }

            _isThalenFound = true;
            SetCheckpoint(AtThalen);
            Say(DATA_THALEN, SAY_ABOUT_TIME);
            Say(DATA_THALEN, SAY_HEDRIC_HAS_THE_KEY, 6s);
        }

        void FreeThalen()
        {
            if (Creature* thalen = GetCreature(DATA_THALEN))
                thalen->RemoveAurasDueToSpell(SPELL_ARCANE_SHACKLES);

            Say(DATA_THALEN, SAY_MY_THANKS, 1s);
            Say(DATA_THALEN, SAY_MERELY_A_FEINT, 7s);
            Say(DATA_THALEN, SAY_AIRSHIP_DRAWS_NEAR, 14s);
            Say(DATA_THALEN, SAY_FAREWELL, 23s);
            scheduler.Schedule(21s, [this](TaskContext const& /*context*/)
            {
                PlaceObject(GO_THALENS_PORTAL, PortalPlace);
            });
            FinishScenario();
        }

        uint32 _stepTimer = StepInterval;
        bool _isPrepared = false;
        bool _introSaid = false;
        GuidVector _barrels;
        GuidVector _tanks;
        GuidVector _gryphons;

        bool _isSparkfuseBusy = false;
        GuidVector _patrol;                     // the soldiers this script has brought

        bool _isThalenFound = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_theramores_fall_horde_InstanceMapScript(map);
    }
};

void AddSC_instance_theramores_fall_horde()
{
    DCPandaria::AddScenarioGuide({ NPC_CAPTAIN_DROK_OUTSIDE, MapTheramoreCity, 230,
        "Take us to Theramore. (Scenario \"Theramore's Fall\", 1 to 3 players)", DeckOfTheSeaWolf,
        WorldLocation(870, 1595.0f, 929.4f, 424.1f, 0.15f), TEAM_HORDE });
    new instance_theramores_fall_horde();
}
