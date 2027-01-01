/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Ported from ArgusCore (Kalimdor/Firelands/boss_alysrazor.cpp); the low pass of her flight and the rings of the
// tornadoes from the Legends-of-Azeroth family (same path). Timers: BigWigs_Cataclysm / DBM-Cataclysm. The trash in
// her arena and the scene that frees her are in boss_alysrazor_event.cpp.
//
// The fight goes round: flight (initiates, eggs, worms; normal: she molts in a low pass; heroic: meteors and
// Firestorm) -> Fiery Vortex -> Burnout -> Re-ignited -> flight ... The third time she cannot rise again.
//
// AC deltas against ArgusCore:
//   * One plan of times per mode and flight (FlightPlans) instead of events that call each other.
//   * She flies one smooth circle (MoveCirclePath) and never searches a path in the air. In the air she is passive,
//     without a victim and without a threat list, so she cannot go home because nobody can be reached.
//   * Her power is mana from 0 to 100: Spark, Ignited and Ignition give it, the core's own regeneration is off.
//   * Feathers: stacks of 97128 instead of the feather bar (3.3.5 has no alternate power). The third one gives the
//     wings. 98734 and its class auras (cast while moving, aura 330) do nothing here and are left out.
//   * Wings of Flame: a ring gives them their full time again. If the fight takes them away (vortex, end of a
//     Firestorm, wipe, her death) the player floats down; who lets them run out falls, as in Cata.
//   * Bots stay on the ground: they cannot click a feather, and the adds do not hunt a flier.
//   * Molten Ground breaks when the tornadoes come, and is whole again after a wipe. The core moves neither bots nor
//     bodies with it, so the script does.
//   * Heights are looked up on the floor as it is; Argus has two lists of places.
//   * Gushing Wound ends below 50 % health. Hatchlings are fed as soon as they are no longer satiated and a worm is
//     near; they are fixed on the imprinted player and look for another one when he dies.
//   * Herald: his Cataclysm calls the meteor by a Meteor Caller (53487) high above him, and he dies in the impact.
//     The boulders 53496-53498 are left out (their spells are not in our data).
//   * Tornadoes: three rings, alternating, instead of ten single ones up to 125 yd away.
//   * The volcano fires (53158, in the creature table) burn during the fight only and never hold anybody in combat.
//
// Raid of bots alone (nobody at a keyboard on the map, IsRaidOfBots). Nobody flies there, so the damage of the fliers
// is missing and nobody steers anything. Only there:
//   * Spark gives SparkPowerForBots instead of 3 per tick: the Burnout lasts 50 s instead of 33 s.
//   * The Berserk comes after BerserkAfterForBots: the first raid (12-31) needed 15:12 min and lost six to it.
//   * The outer ring of tornadoes is further out, so that a belt between 36 and 47 yd stays free.
//   * Hatchlings imprint on tanks first and run to the next worm themselves.
//   * In a heroic Firestorm any boulder that stands protects everybody.
// In every raid: a bot who strikes a rolling meteor is not burnt by it (people can stand at the edge of their reach).

#include "AchievementCriteriaScript.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "firelands.h"
#include <array>
#include <cmath>
#include <list>
#include <vector>

namespace Firelands::Alysrazor
{
// Numbers to calibrate
Milliseconds constexpr BerserkAfter         = 15min;
Milliseconds constexpr BerserkAfterForBots  = 18min;
Milliseconds constexpr VortexLasts          = 33500ms;
Milliseconds constexpr FloorBreaksAfter     = 5s;       // the cast of Fiery Vortex
Milliseconds constexpr FirestormLasts       = 11s;      // 5 s cast, 5 s channel
Milliseconds constexpr DiveLead             = 6s;       // so long before the molting she leaves her circle
Milliseconds constexpr CallRaidEvery        = 3s;
Milliseconds constexpr HarshWindsEvery      = 1500ms;   // more than its tick of 1 s, or it would never tick
Milliseconds constexpr WormTurnsEvery       = 500ms;
uint32 constexpr FullPower                  = 100;
uint32 constexpr HalfPower                  = 50;
int32 constexpr SparkPowerForBots           = 2;
uint8 constexpr LastBurnout                 = 3;
uint8 constexpr FeathersForWings            = 3;
uint8 constexpr RingsForRazor               = 25;

float constexpr CircleRadius                = 55.0f;
float constexpr CircleSpeed                 = 14.0f;
float constexpr TransitSpeed                = 20.0f;
float constexpr DiveSpeed                   = 25.0f;
float constexpr MoltingSpeed                = 10.0f;
float constexpr VortexFlightRadius          = 20.0f;
float constexpr VortexFlightHeight          = 110.0f;
float constexpr VortexFlightSpeed           = 40.0f;
float constexpr ReleaseSpeed                = 30.0f;
float constexpr RingSideStep                = 8.0f;     // rings and clouds lie to the left and right of her way
Milliseconds constexpr RingLasts            = 5s;

float constexpr ArenaRadius                 = 80.0f;
float constexpr GroundSearchHeight          = 62.0f;
float constexpr HarshWindsBeyond            = 60.0f;
float constexpr BoulderShadow               = 12.0f;
float constexpr TornadoSpeed                = 8.0f;
float constexpr BrushfireSpeed              = 8.0f;
float constexpr BrushfireRolls              = 45.0f;
float constexpr MeteorSpeed                 = 2.5f;
float constexpr MeteorCallerHeight          = 45.0f;
float constexpr AddFlightSpeed              = 18.0f;
float constexpr BroodmotherSpeed            = 22.0f;
float constexpr WormReach                   = 5.0f;
float constexpr WormReachForBots            = 40.0f;
float constexpr WormTurnSpeed               = 0.4f;     // radians per second
float constexpr WormTargetDistance          = 5.0f;

enum Spells
{
    SPELL_FIRESTORM_PULL            = 99605,
    SPELL_FIRESTORM_HEROIC          = 100744,
    SPELL_BLAZING_CLAW              = 99843,
    SPELL_MOLTING                   = 99464,
    SPELL_MOLTING_FULL_POWER        = 99504,    // triggers Full Power (99925), damage and knock back
    SPELL_BURNOUT                   = 99432,
    SPELL_SPARK                     = 99921,
    SPELL_IGNITED                   = 99922,

    // Players
    SPELL_MOLTEN_FEATHER            = 97128,
    SPELL_WINGS_OF_FLAME            = 98624,
    SPELL_WINGS_OF_FLAME_AURA       = 98619,
    SPELL_BLAZING_POWER_AURA        = 99461,
    SPELL_ALYSRAS_RAZOR             = 100029,
    SPELL_IMPRINTED                 = 99389,
    SPELL_SMOULDERING_ROOTS         = 100556,
    SPELL_SLOW_FALL                 = 130,

    // What lies about
    SPELL_BLAZING_POWER             = 99462,
    SPELL_INCENDIARY_CLOUD          = 99426,
    SPELL_FIERY_VORTEX              = 99793,
    SPELL_HARSH_WINDS               = 100640,
    SPELL_FIERY_TORNADO             = 99817,
    SPELL_VOLCANIC_FIRE             = 98462,

    // Blazing Talon Initiate and Clawshaper
    SPELL_BRUSHFIRE                 = 98868,
    SPELL_BRUSHFIRE_AURA            = 98884,
    SPELL_FIEROBLAST                = 101223,
    SPELL_BLAZING_SHIELD            = 101484,
    SPELL_IGNITION                  = 99919,
    SPELL_TRANSFORM_INITIATE_1      = 99550,
    SPELL_TRANSFORM_INITIATE_2      = 100350,
    SPELL_TRANSFORM_CLAWSHAPER      = 99923,
    SPELL_TRANSFORM_REMOVAL         = 99924,

    // Eggs, hatchlings and worms
    SPELL_BROODMOTHER_COSMETIC      = 99734,
    SPELL_EGG_EXPLOSION             = 99943,
    SPELL_SATIATED                  = 99359,
    SPELL_HUNGRY                    = 99361,
    SPELL_TANTRUM                   = 99362,
    SPELL_GUSHING_WOUND             = 99308,
    SPELL_LAVA_SPEW                 = 99335,

    // Herald of the Burning End and Molten Meteor
    SPELL_RITUAL_OF_THE_FLAME       = 99199,
    SPELL_CATACLYSM                 = 102111,
    SPELL_MOLTEN_METEOR_MISSILE     = 99553,
    SPELL_METEORIC_IMPACT           = 99558,
    SPELL_MOLTEN_METEOR_ROLLS       = 99215,
    SPELL_MOLTEN_METEOR_DEATH       = 100055,
    SPELL_MOLTEN_METEOR_RESTS       = 100059
};

enum Creatures
{
    NPC_MOLTEN_FEATHER              = 53089,
    NPC_VOLCANO_FIRE_BUNNY          = 53158,
    NPC_BLAZING_TALON_INITIATE_1    = 53369,
    NPC_BRUSHFIRE                   = 53372,
    NPC_HERALD_OF_THE_BURNING_END   = 53375,
    NPC_METEOR_CALLER               = 53487,
    NPC_MOLTEN_METEOR               = 53489,
    NPC_VORACIOUS_HATCHLING_1       = 53509,
    NPC_PLUMP_LAVA_WORM             = 53520,
    NPC_LAVA_WORM_TARGET            = 53521,
    NPC_INCENDIARY_CLOUD            = 53541,
    NPC_BLAZING_POWER               = 53554,
    NPC_BLAZING_BROODMOTHER_1       = 53680,
    NPC_MOLTEN_EGG_1                = 53681,
    NPC_FIERY_VORTEX                = 53693,
    NPC_FIERY_TORNADO               = 53698,
    NPC_BLAZING_TALON_CLAWSHAPER    = 53734,
    NPC_MOLTEN_METEOR_AT_REST       = 53784,
    NPC_MOLTEN_BARRAGE_LEFT         = 53787,
    NPC_MOLTEN_BARRAGE_RIGHT        = 53788,
    NPC_BLAZING_TALON_INITIATE_2    = 53896,
    NPC_VORACIOUS_HATCHLING_2       = 53898,
    NPC_MOLTEN_EGG_2                = 53899,
    NPC_BLAZING_BROODMOTHER_2       = 53900
};

enum Displays
{
    MODEL_INVISIBLE_STALKER         = 11686
};

enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_VORTEX                      = 1,
    SAY_BURNOUT                     = 3,
    SAY_FULL_POWER                  = 4,
    SAY_SLAY                        = 5,
    SAY_DEATH                       = 6,
    EMOTE_FIRESTORM                 = 7,
    EMOTE_BURNOUT                   = 8,
    EMOTE_REIGNITED                 = 9,
    EMOTE_FULL_POWER                = 10,
    EMOTE_LAST_STAND                = 11,
    EMOTE_EGGS                      = 12,
    EMOTE_WORMS                     = 13,
    EMOTE_VORTEX                    = 14,

    SAY_CLAWSHAPER                  = 0,
    SAY_INITIATE_COUNT              = 3
};

enum Events
{
    EVENT_TAKE_OFF                  = 1,
    EVENT_INITIATES                 = 2,
    EVENT_BROODMOTHERS              = 3,
    EVENT_WORMS                     = 4,
    EVENT_MOLTING                   = 5,
    EVENT_HERALD                    = 6,
    EVENT_FIRESTORM                 = 7,
    EVENT_FIRESTORM_CAST            = 8,
    EVENT_FIRESTORM_END             = 9,
    EVENT_START_RINGS               = 10,
    EVENT_BLAZING_POWER             = 11,
    EVENT_INCENDIARY_CLOUD          = 12,
    EVENT_VORTEX                    = 13,
    EVENT_REMOVE_WINGS              = 14,
    EVENT_BREAK_FLOOR               = 15,
    EVENT_TORNADOES                 = 16,
    EVENT_VORTEX_END                = 17,
    EVENT_BURNOUT                   = 18,
    EVENT_CLAWSHAPERS               = 19,
    EVENT_CHECK_POWER               = 20,
    EVENT_CALL_RAID                 = 21,

    // Blazing Talon Initiate and Clawshaper
    EVENT_FIEROBLAST                = 30,
    EVENT_BRUSHFIRE                 = 31,
    EVENT_IGNITION                  = 32,

    // Voracious Hatchling
    EVENT_HUNGER                    = 40,
    EVENT_GUSHING_WOUND             = 41,
    EVENT_IMPRINT                   = 42
};

enum Points
{
    POINT_RELEASED                  = 1,
    POINT_ABOVE_THE_RAID            = 2,
    POINT_HOME                      = 3,
    POINT_HIGH                      = 4,
    POINT_DIVE_HIGH                 = 5,
    POINT_DIVE_LOW                  = 6,
    POINT_DIVE_END                  = 7,
    POINT_CLIMBED                   = 8,
    POINT_VORTEX                    = 9,

    // Adds
    POINT_LANDED                    = 20,
    POINT_GONE                      = 21,
    POINT_EGG                       = 22,
    POINT_WORM                      = 23,
    POINT_WALL                      = 24
};

enum Actions
{
    ACTION_FIRESTORM                = 100,  // Initiates: put up your shields
    ACTION_REIGNITED                = 101,  // Clawshapers: your work is done
    ACTION_EATEN                    = 102   // Worm
};

enum Data
{
    DATA_LANDING_PLACE              = 100,
    DATA_BARREL_ROLL                = 5813  // the achievement: nobody was hit by what can be avoided
};

enum Phases : uint8
{
    PHASE_NONE,
    PHASE_FLIGHT,
    PHASE_VORTEX,
    PHASE_BURNOUT,
    PHASE_REIGNITED
};

// Height 132 is far out of reach for everybody on the ground
Position const CenterPosition           = { -42.06f, -276.10f, 55.71f, 3.22f };
Position const CircleCenter             = { -34.0f, -284.0f, 132.0f, 0.0f };
Position const HomePosition             = { 10.62f, -317.29f, 52.95f, 2.45f };

// From the volcano over the heads of the raid; from there her first Firestorm throws everybody into the arena
Position const ReleasedPosition         = { 75.339f, -381.828f, 133.884f, 0.0f };
Position const AboveTheRaidPosition     = { 48.0f, -352.0f, 80.0f, 0.0f };

Position const DiveHighPosition         = { 9.61f, -310.33f, 132.0f, 0.0f };
Position const DiveLowPosition          = { 9.61f, -310.33f, 62.6f, 0.0f };
Position const DiveEndPosition          = { -81.54f, -284.82f, 61.0f, 0.0f };
Position const ClimbedPosition          = { -81.54f, -284.82f, 132.0f, 0.0f };

// 0 and 1 come from the east, 2 and 3 from the west
struct LandingPlace
{
    Position Start;
    Position Landing;
};

LandingPlace const LandingPlaces[] =
{
    { {  11.34f, -239.26f, 73.21f, 3.80f }, { -17.45f, -260.86f, 54.76f, 3.70f } },
    { { -39.70f, -351.33f, 69.51f, 1.67f }, { -38.51f, -320.45f, 55.75f, 1.67f } },
    { { -86.34f, -330.48f, 71.04f, 0.89f }, { -67.34f, -304.72f, 56.90f, 0.94f } },
    { { -90.80f, -237.90f, 73.95f, 5.72f }, { -71.76f, -256.38f, 56.90f, 5.72f } }
};

struct Brood
{
    uint32 Broodmother;
    uint32 Egg;
    uint32 Hatchling;
    Position Start;
    Position EggPlace;
};

Brood const Broods[] =
{
    {
        NPC_BLAZING_BROODMOTHER_1, NPC_MOLTEN_EGG_1, NPC_VORACIOUS_HATCHLING_1,
        { -28.813f, -378.088f, 107.371f, 1.697f }, { -48.13f, -307.20f, 55.9f, 5.76f }
    },
    {
        NPC_BLAZING_BROODMOTHER_2, NPC_MOLTEN_EGG_2, NPC_VORACIOUS_HATCHLING_2,
        { 46.93f, -207.56f, 105.0f, 3.951f }, { -28.709f, -280.05f, 55.0f, 5.52f }
    }
};

float constexpr BroodmotherDropHeight = 14.0f;

Position const WormPositions[] =
{
    { -24.179f, -311.185f, 56.0f, 1.0f },
    { -75.952f, -296.170f, 58.0f, 4.0f },
    { -71.017f, -255.195f, 58.0f, 0.2f },
    { -17.180f, -257.636f, 56.0f, 2.0f }
};

Position const MeteorWallPositions[] =
{
    {  11.45f, -278.35f, 53.0f, 0.0f },
    {  11.41f, -230.67f, 58.0f, 0.0f },
    { -32.60f, -217.37f, 57.0f, 0.0f },
    { -72.04f, -231.57f, 56.5f, 0.0f },
    { -82.40f, -321.66f, 58.5f, 0.0f },
    { -63.90f, -332.92f, 56.5f, 0.0f },
    { -35.87f, -337.06f, 54.0f, 0.0f }
};

struct TornadoRing
{
    float Radius;
    uint8 Count;    // heroic: one more
};

// A tornado reaches 10 yd, the vortex 15 yd, and beyond 60 yd blow the harsh winds
TornadoRing const TornadoRings[]        = { { 25.0f, 1 }, { 38.0f, 2 }, { 51.0f, 3 } };
TornadoRing const TornadoRingsForBots[] = { { 25.0f, 2 }, { 58.0f, 3 } };

// Times from the start of a flight. Broodmothers need about 13 s until their eggs hatch.
struct FlightPlan
{
    std::vector<Milliseconds> Initiates;
    std::vector<Milliseconds> Broodmothers;
    std::vector<Milliseconds> Worms;
    std::vector<Milliseconds> Moltings;     // heroic: feathers that simply fall
    std::vector<Milliseconds> Heralds;
    std::vector<Milliseconds> Firestorms;
    Milliseconds Rings;                     // 0: after the first molting
    Milliseconds Vortex;
};

std::array<FlightPlan, 4> const FlightPlans =
{{
    // Normal, first flight
    {
        { 27s, 58s, 89s, 110s, 131s, 152s }, { 31s }, { 44500ms }, { 12500ms, 72500ms, 132500ms }, { }, { },
        0ms, 188500ms
    },
    // Normal, after Full Power (which brings feathers itself)
    {
        { 13500ms, 44500ms, 75500ms, 96500ms, 117500ms, 138500ms }, { 18500ms }, { 32s }, { 55s, 115s }, { }, { },
        5s, 165s
    },
    // Heroic, first flight
    {
        { 27s, 49s, 112s, 133s, 154s, 194s }, { 26s, 110500ms, 192500ms }, { 39500ms, 124s, 206s }, { 12500ms },
        { 30s, 62s, 126500ms, 158500ms, 198500ms }, { 93500ms, 176s }, 10s, 250s
    },
    // Heroic, after Full Power
    {
        { 13500ms, 35500ms, 98500ms, 119500ms, 140500ms, 180500ms }, { 12500ms, 86500ms, 168500ms },
        { 26s, 100s, 182s }, { }, { 18500ms, 50500ms, 102500ms, 134500ms, 174500ms }, { 69500ms, 152s }, 5s, 225s
    }
}};

static Creature* GetAlysrazor(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    return instance ? instance->GetCreature(DATA_ALYSRAZOR) : nullptr;
}

static bool IsFightOn(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    return instance && instance->GetBossState(DATA_ALYSRAZOR) == IN_PROGRESS;
}

// The floor as it is now, whole or broken
static float GetGround(WorldObject const* object, float x, float y, float otherwise)
{
    float const ground = object->GetMapHeight(x, y, GroundSearchHeight);
    return ground > INVALID_HEIGHT ? ground : otherwise;
}

static Position OnGround(WorldObject const* object, Position const& position)
{
    return { position.GetPositionX(), position.GetPositionY(), GetGround(object, position.GetPositionX(),
        position.GetPositionY(), position.GetPositionZ()), position.GetOrientation() };
}

static void SetFlying(Creature* creature, bool flying)
{
    creature->SetCanFly(flying);
    creature->SetDisableGravity(flying);
}

// Straight through the air: the path mesh knows the floor only
static void FlyTo(Creature* creature, uint32 point, Position const& position, float speed)
{
    creature->GetMotionMaster()->MovePoint(point, position.GetPositionX(), position.GetPositionY(),
        position.GetPositionZ(), FORCED_MOVEMENT_NONE, speed, 0.0f, false, false);
}

// Children of her children: she keeps the list, so that a wipe takes them all
static void AddToFight(Creature* summon)
{
    Creature* alysrazor = GetAlysrazor(summon);
    if (alysrazor && alysrazor->IsAIEnabled && IsFightOn(summon))
        alysrazor->AI()->JustSummoned(summon);
    else
        summon->DespawnOrUnsummon(1ms);
}

// 52530 - Alysrazor
struct boss_alysrazor : public FirelandsBossAI
{
    boss_alysrazor(Creature* creature) : FirelandsBossAI(creature, DATA_ALYSRAZOR)
    {
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
        me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_GRIP, true);
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_DECREASE_SPEED, true);
        // Her power is the clock of the fight
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_POWER_BURN, true);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_POWER_DRAIN, true);
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_PERIODIC_MANA_LEECH, true);
        me->setActive(true);
    }

    void Reset() override
    {
        _Reset();
        _phase = PHASE_NONE;
        _flights = 0;
        _burnouts = 0;
        _initiateWaves = 0;
        _ringOnTheLeft = false;
        _barrelRoll = true;
        ShowPower(FullPower);
        me->SetReactState(REACT_PASSIVE);

        // The volcano has already burst: she waits at her place for the raid
        if (instance->GetData(DATA_MAJORDOMO_ALYSRAZOR) == DONE)
            MakeAttackable();
    }

    // Majordomo has just freed her
    void SetData(uint32 id, uint32 value) override
    {
        if (id == DATA_MAJORDOMO_ALYSRAZOR && value == DONE)
        {
            SetFlying(me, true);
            FlyTo(me, POINT_RELEASED, ReleasedPosition, ReleaseSpeed);
        }
        else if (id == DATA_BARREL_ROLL)
            _barrelRoll = value != 0;
    }

    uint32 GetData(uint32 id) const override
    {
        return id == DATA_BARREL_ROLL && _barrelRoll ? 1 : 0;
    }

    void JustEngagedWith(Unit* who) override
    {
        me->SetHomePosition(HomePosition);
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        SendArenaTrashAway();
        SetVolcanoFires(true);
        FreePlayers();
        scheduler.Schedule(IsRaidOfBots(me->GetMap()) ? BerserkAfterForBots : BerserkAfter,
            [this](TaskContext /*context*/) { DoCastSelf(SPELL_BERSERK, true); });

        DoCastSelf(SPELL_FIRESTORM_PULL, true);
        StartFlight();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // Asked first: the way back takes her out of the world, and what comes after must run only once
        bool const wipe = me->IsAlive() && !me->IsInEvadeMode();
        FirelandsBossAI::EnterEvadeMode(why);
        if (!wipe)
            return;

        SetVolcanoFires(false);
        RemoveBoulders();
        FreePlayers();
        RepairFloor();
    }

    void JustDied(Unit* killer) override
    {
        FirelandsBossAI::JustDied(killer);
        Talk(SAY_DEATH);
        SetVolcanoFires(false);
        RemoveBoulders();
        FreePlayers();
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY);
    }

    // Who fights calls the raid itself; what only lies about must not hold anybody in combat
    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        // Not from within the movement that has just ended
        me->m_Events.AddEventAtOffset([this, id] { Arrived(id); }, 1ms);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_TAKE_OFF:
                me->AttackStop();
                SetFlying(me, true);
                FlyTo(me, POINT_HIGH, DiveHighPosition, TransitSpeed);
                CallRaid();
                break;
            case EVENT_CALL_RAID:
                CallRaid();
                break;
            case EVENT_INITIATES:
                SendInitiates();
                break;
            case EVENT_BROODMOTHERS:
                for (Brood const& brood : Broods)
                    me->SummonCreature(brood.Broodmother, brood.Start, TEMPSUMMON_TIMED_DESPAWN, 60000);
                break;
            case EVENT_WORMS:
                Talk(EMOTE_WORMS);
                summons.DespawnEntry(NPC_PLUMP_LAVA_WORM);
                summons.DespawnEntry(NPC_LAVA_WORM_TARGET);
                for (Position const& position : WormPositions)
                    me->SummonCreature(NPC_PLUMP_LAVA_WORM, OnGround(me, position));
                break;
            case EVENT_MOLTING:
                if (IsHeroic())
                    DropFeathers();
                else
                {
                    StopRings();
                    FlyTo(me, POINT_DIVE_HIGH, DiveHighPosition, TransitSpeed);
                }
                break;
            case EVENT_HERALD:
                me->SummonCreature(NPC_HERALD_OF_THE_BURNING_END, OnGround(me, CenterPosition),
                    TEMPSUMMON_TIMED_DESPAWN, 20000);
                break;
            case EVENT_FIRESTORM:
                Talk(EMOTE_FIRESTORM);
                StopRings();
                me->StopMoving();
                me->SetFacingTo(me->GetAngle(&CenterPosition));
                summons.DoAction(ACTION_FIRESTORM);
                events.ScheduleEvent(EVENT_FIRESTORM_CAST, 1s);
                break;
            case EVENT_FIRESTORM_CAST:
                DoCastSelf(SPELL_FIRESTORM_HEROIC);
                events.ScheduleEvent(EVENT_FIRESTORM_END, FirestormLasts);
                break;
            case EVENT_FIRESTORM_END:
                RemoveWings();
                DropFeathers();
                StartCircle();
                StartRings();
                break;
            case EVENT_START_RINGS:
                StartRings();
                break;
            case EVENT_BLAZING_POWER:
                LeaveBehind(NPC_BLAZING_POWER);
                events.ScheduleEvent(EVENT_BLAZING_POWER, 2s, 4s);
                break;
            case EVENT_INCENDIARY_CLOUD:
                LeaveBehind(NPC_INCENDIARY_CLOUD);
                events.ScheduleEvent(EVENT_INCENDIARY_CLOUD, 2s, 4s);
                break;
            case EVENT_VORTEX:
                StartVortex();
                break;
            case EVENT_REMOVE_WINGS:
                RemoveWings();
                break;
            case EVENT_BREAK_FLOOR:
                SetBuildingState(instance->GetGameObject(DATA_MOLTEN_GROUND), GO_DESTRUCTIBLE_DESTROYED);
                PutBotsOnFloor();
                break;
            case EVENT_TORNADOES:
                SummonTornadoes();
                break;
            case EVENT_VORTEX_END:
                summons.DespawnEntry(NPC_FIERY_TORNADO);
                summons.DespawnEntry(NPC_FIERY_VORTEX);
                FlyTo(me, 0, OnGround(me, CenterPosition), VortexFlightSpeed);
                events.ScheduleEvent(EVENT_BURNOUT, 1800ms);
                break;
            case EVENT_BURNOUT:
                StartBurnout();
                break;
            case EVENT_CLAWSHAPERS:
                for (uint8 place : { 0, 1 })
                    if (Creature* clawshaper = me->SummonCreature(NPC_BLAZING_TALON_CLAWSHAPER,
                        LandingPlaces[place].Start))
                        clawshaper->AI()->SetData(DATA_LANDING_PLACE, place);
                break;
            case EVENT_CHECK_POWER:
                CheckPower();
                break;
            default:
                break;
        }
    }

private:
    void ShowPower(uint32 power)
    {
        me->SetRegeneratingPower(false);
        me->SetMaxPower(POWER_MANA, FullPower);
        me->SetPower(POWER_MANA, power);
    }

    void MakeAttackable()
    {
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetImmuneToPC(false);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void Arrived(uint32 point)
    {
        switch (point)
        {
            case POINT_RELEASED:
                if (_phase == PHASE_NONE)
                    FlyTo(me, POINT_ABOVE_THE_RAID, AboveTheRaidPosition, ReleaseSpeed);
                break;
            case POINT_ABOVE_THE_RAID:
                if (_phase != PHASE_NONE)
                    break;
                MakeAttackable();
                DoZoneInCombat();
                // Nobody there: she waits at the place where she comes back after a wipe
                if (!me->IsEngaged())
                {
                    me->SetHomePosition(HomePosition);
                    FlyTo(me, POINT_HOME, HomePosition, ReleaseSpeed);
                }
                break;
            case POINT_HOME:
                if (_phase == PHASE_NONE)
                {
                    SetFlying(me, false);
                    me->SetFacingTo(HomePosition.GetOrientation());
                }
                break;
            case POINT_HIGH:
                if (_phase == PHASE_FLIGHT)
                    StartCircle();
                break;
            case POINT_DIVE_HIGH:
                if (_phase == PHASE_FLIGHT)
                    FlyTo(me, POINT_DIVE_LOW, DiveLowPosition, DiveSpeed);
                break;
            case POINT_DIVE_LOW:
                if (_phase != PHASE_FLIGHT)
                    break;
                DoCastSelf(SPELL_BLAZING_CLAW, true);
                DoCastSelf(SPELL_MOLTING, true);
                FlyTo(me, POINT_DIVE_END, DiveEndPosition, MoltingSpeed);
                break;
            case POINT_DIVE_END:
                if (_phase != PHASE_FLIGHT)
                    break;
                me->RemoveAurasDueToSpell(SPELL_BLAZING_CLAW);
                FlyTo(me, POINT_CLIMBED, ClimbedPosition, DiveSpeed);
                break;
            case POINT_CLIMBED:
                if (_phase != PHASE_FLIGHT)
                    break;
                StartCircle();
                StartRings();
                break;
            case POINT_VORTEX:
                if (_phase == PHASE_VORTEX)
                    me->GetMotionMaster()->MoveCirclePath(CenterPosition.GetPositionX(),
                        CenterPosition.GetPositionY(), VortexFlightHeight, VortexFlightRadius, true, 16,
                        FORCED_MOVEMENT_FLY, VortexFlightSpeed);
                break;
            default:
                break;
        }
    }

    // In the air: everybody alive stays in combat with her, also who was raised since then. But nobody stays on her
    // threat list (a last dot puts him there), or the bots would see an enemy they can reach.
    void CallRaid()
    {
        DoZoneInCombat();
        me->GetThreatMgr().ClearAllThreat();
        events.RescheduleEvent(EVENT_CALL_RAID, CallRaidEvery);
    }

    void Schedule(uint32 eventId, std::vector<Milliseconds> const& times, Milliseconds earlier = 0ms)
    {
        for (Milliseconds time : times)
            events.ScheduleEvent(eventId, time - earlier);
    }

    void StartFlight()
    {
        ++_flights;
        _phase = PHASE_FLIGHT;
        _initiateWaves = 0;
        me->SetReactState(REACT_PASSIVE);
        // The pulse would put everybody on her threat list again
        me->SetCombatPulseDelay(0);
        ShowPower(FullPower);

        FlightPlan const& plan = FlightPlans[(IsHeroic() ? 2 : 0) + (_flights > 1 ? 1 : 0)];
        events.Reset();
        events.ScheduleEvent(EVENT_TAKE_OFF, 500ms);
        Schedule(EVENT_INITIATES, plan.Initiates);
        Schedule(EVENT_BROODMOTHERS, plan.Broodmothers);
        Schedule(EVENT_WORMS, plan.Worms);
        Schedule(EVENT_MOLTING, plan.Moltings, IsHeroic() ? 0ms : DiveLead);
        Schedule(EVENT_HERALD, plan.Heralds);
        Schedule(EVENT_FIRESTORM, plan.Firestorms);
        if (plan.Rings > 0ms)
            events.ScheduleEvent(EVENT_START_RINGS, plan.Rings);
        events.ScheduleEvent(EVENT_VORTEX, plan.Vortex);
    }

    void StartCircle()
    {
        me->GetMotionMaster()->MoveCirclePath(CircleCenter.GetPositionX(), CircleCenter.GetPositionY(),
            CircleCenter.GetPositionZ(), CircleRadius, true, 24, FORCED_MOVEMENT_FLY, CircleSpeed);
    }

    void StartRings()
    {
        events.RescheduleEvent(EVENT_BLAZING_POWER, 2s, 4s);
        events.RescheduleEvent(EVENT_INCENDIARY_CLOUD, 3s, 5s);
    }

    void StopRings()
    {
        events.CancelEvent(EVENT_START_RINGS);
        events.CancelEvent(EVENT_BLAZING_POWER);
        events.CancelEvent(EVENT_INCENDIARY_CLOUD);
    }

    void LeaveBehind(uint32 entry)
    {
        _ringOnTheLeft = !_ringOnTheLeft;
        float const angle = me->GetOrientation() + (_ringOnTheLeft ? 0.5f : -0.5f) * float(M_PI);
        Position const position = { me->GetPositionX() + std::cos(angle) * RingSideStep,
            me->GetPositionY() + std::sin(angle) * RingSideStep, me->GetPositionZ(), me->GetOrientation() };
        me->SummonCreature(entry, position, TEMPSUMMON_TIMED_DESPAWN, RingLasts.count());
    }

    void SendInitiates()
    {
        // The first two waves come from both sides, then east and west take turns
        uint8 const wave = _initiateWaves++;
        if (wave < 2 || wave % 2 == 0)
            SendInitiate(NPC_BLAZING_TALON_INITIATE_1, urand(0, 1));
        if (wave < 2 || wave % 2 == 1)
            SendInitiate(NPC_BLAZING_TALON_INITIATE_2, urand(2, 3));
    }

    void SendInitiate(uint32 entry, uint32 place)
    {
        if (Creature* initiate = me->SummonCreature(entry, LandingPlaces[place].Start))
            initiate->AI()->SetData(DATA_LANDING_PLACE, place);
    }

    void DropFeathers()
    {
        // As many as Molting drops in 10 and 25 player mode
        for (uint32 i = 0; i < (Is25ManRaid() ? 22u : 9u); ++i)
        {
            float const angle = frand(0.0f, 2.0f * float(M_PI));
            float const distance = frand(8.0f, 24.0f);
            Position const position = { CenterPosition.GetPositionX() + std::cos(angle) * distance,
                CenterPosition.GetPositionY() + std::sin(angle) * distance, CenterPosition.GetPositionZ(), angle };
            me->SummonCreature(NPC_MOLTEN_FEATHER, OnGround(me, position), TEMPSUMMON_TIMED_DESPAWN, 35000);
        }
    }

    void StartVortex()
    {
        _phase = PHASE_VORTEX;
        events.Reset();
        Talk(SAY_VORTEX);
        Talk(EMOTE_VORTEX);
        me->RemoveAurasDueToSpell(SPELL_BLAZING_CLAW);
        RemoveDifficultyAura(me, SPELL_MOLTING);

        for (uint32 entry : { NPC_PLUMP_LAVA_WORM, NPC_LAVA_WORM_TARGET, NPC_BLAZING_BROODMOTHER_1,
            NPC_BLAZING_BROODMOTHER_2, NPC_MOLTEN_EGG_1, NPC_MOLTEN_EGG_2, NPC_MOLTEN_FEATHER, NPC_BLAZING_POWER,
            NPC_INCENDIARY_CLOUD, NPC_BRUSHFIRE, NPC_HERALD_OF_THE_BURNING_END, NPC_METEOR_CALLER,
            NPC_MOLTEN_METEOR, NPC_MOLTEN_METEOR_AT_REST })
            summons.DespawnEntry(entry);
        RemoveBoulders();

        me->SummonCreature(NPC_FIERY_VORTEX, OnGround(me, CenterPosition));
        FlyTo(me, POINT_VORTEX, { CenterPosition.GetPositionX() + VortexFlightRadius, CenterPosition.GetPositionY(),
            VortexFlightHeight, 0.0f }, VortexFlightSpeed);

        events.ScheduleEvent(EVENT_CALL_RAID, CallRaidEvery);
        events.ScheduleEvent(EVENT_REMOVE_WINGS, 2s);
        events.ScheduleEvent(EVENT_BREAK_FLOOR, FloorBreaksAfter);
        events.ScheduleEvent(EVENT_TORNADOES, FloorBreaksAfter + 500ms);
        events.ScheduleEvent(EVENT_VORTEX_END, VortexLasts);
    }

    void SummonTornadoes()
    {
        bool clockwise = roll_chance_i(50);
        auto summonRing = [&](TornadoRing const& ring)
        {
            uint8 const count = ring.Count + (IsHeroic() ? 1 : 0);
            float const first = frand(0.0f, 2.0f * float(M_PI));
            for (uint8 i = 0; i < count; ++i)
            {
                float const angle = first + 2.0f * float(M_PI) * i / count;
                Position const position = { CenterPosition.GetPositionX() + std::cos(angle) * ring.Radius,
                    CenterPosition.GetPositionY() + std::sin(angle) * ring.Radius, CenterPosition.GetPositionZ(),
                    0.0f };
                if (Creature* tornado = me->SummonCreature(NPC_FIERY_TORNADO, OnGround(me, position)))
                    tornado->GetMotionMaster()->MoveCirclePath(CenterPosition.GetPositionX(),
                        CenterPosition.GetPositionY(), GroundSearchHeight, ring.Radius, clockwise, 24,
                        FORCED_MOVEMENT_RUN, TornadoSpeed);
            }
            clockwise = !clockwise;
        };

        if (IsRaidOfBots(me->GetMap()))
        {
            for (TornadoRing const& ring : TornadoRingsForBots)
                summonRing(ring);
        }
        else
        {
            for (TornadoRing const& ring : TornadoRings)
                summonRing(ring);
        }
    }

    void StartBurnout()
    {
        ++_burnouts;
        _phase = PHASE_BURNOUT;
        events.Reset();

        Position const ground = OnGround(me, CenterPosition);
        if (me->GetExactDist(&ground) > 2.0f)
            me->NearTeleportTo(ground.GetPositionX(), ground.GetPositionY(), ground.GetPositionZ(),
                me->GetOrientation());
        me->GetMotionMaster()->Clear();
        SetFlying(me, false);

        Talk(SAY_BURNOUT);
        Talk(EMOTE_BURNOUT);
        ShowPower(0);
        DoCastSelf(SPELL_BURNOUT, true);
        DoCastSelf(SPELL_SPARK, true);
        // Nobody of them has flown, so give them more time at her
        if (IsRaidOfBots(me->GetMap()))
            if (AuraEffect* spark = me->GetAuraEffect(SPELL_SPARK, EFFECT_0))
                spark->ChangeAmount(SparkPowerForBots);

        me->SetCombatPulseDelay(5);
        DoZoneInCombat();

        events.ScheduleEvent(EVENT_CLAWSHAPERS, 2s);
        events.ScheduleEvent(EVENT_CHECK_POWER, 500ms);
    }

    void CheckPower()
    {
        uint32 const power = me->GetPower(POWER_MANA);
        if (_phase == PHASE_BURNOUT && power >= HalfPower)
            Reignite();
        else if (_phase == PHASE_REIGNITED && power >= FullPower && _burnouts < LastBurnout)
        {
            RiseAgain();
            return;
        }

        events.ScheduleEvent(EVENT_CHECK_POWER, 500ms);
    }

    void Reignite()
    {
        _phase = PHASE_REIGNITED;
        Talk(EMOTE_REIGNITED);
        if (_burnouts >= LastBurnout)
            Talk(EMOTE_LAST_STAND);

        summons.DoAction(ACTION_REIGNITED);
        me->RemoveAurasDueToSpell(SPELL_BURNOUT);
        me->RemoveAurasDueToSpell(SPELL_SPARK);
        DoCastSelf(SPELL_IGNITED, true);
        DoCastSelf(SPELL_BLAZING_CLAW, true);

        // She did not fight back so far: the tanks get a fair start
        me->GetThreatMgr().ResetAllThreat();
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void RiseAgain()
    {
        Talk(SAY_FULL_POWER);
        Talk(EMOTE_FULL_POWER);
        me->RemoveAurasDueToSpell(SPELL_IGNITED);
        me->RemoveAurasDueToSpell(SPELL_BLAZING_CLAW);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        DoCastSelf(SPELL_MOLTING_FULL_POWER, true);
        StartFlight();
    }

    // The aura script of the wings lets the fliers float down
    void RemoveWings()
    {
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_WINGS_OF_FLAME);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_WINGS_OF_FLAME_AURA);
    }

    // Nothing of this fight stays on anybody
    void FreePlayers()
    {
        RemoveWings();
        for (uint32 spellId : { SPELL_MOLTEN_FEATHER, SPELL_BLAZING_POWER_AURA, SPELL_ALYSRAS_RAZOR, SPELL_IMPRINTED,
            SPELL_GUSHING_WOUND, SPELL_SMOULDERING_ROOTS })
            instance->DoRemoveAurasDueToSpellOnPlayers(GetDifficultySpell(spellId, me));
    }

    void RemoveBoulders()
    {
        std::list<GameObject*> boulders;
        me->GetGameObjectListWithEntryInGrid(boulders, GO_MOLTEN_METEOR, 2.0f * ArenaRadius);
        for (GameObject* boulder : boulders)
            boulder->DespawnOrUnsummon();
    }

    // The bunnies stand in the creature table with a friendly faction, and as friends they would burn nobody
    void SetVolcanoFires(bool burning)
    {
        std::list<Creature*> bunnies;
        me->GetCreatureListWithEntryInGrid(bunnies, NPC_VOLCANO_FIRE_BUNNY, 200.0f);
        for (Creature* bunny : bunnies)
        {
            if (burning)
            {
                bunny->SetFaction(FACTION_MONSTER);
                bunny->CastSpell(bunny, SPELL_VOLCANIC_FIRE, true);
            }
            else
            {
                bunny->RemoveAurasDueToSpell(SPELL_VOLCANIC_FIRE);
                bunny->RestoreFaction();
                bunny->CombatStop(true);
            }
        }
    }

    void SendArenaTrashAway()
    {
        static std::vector<uint32> const entries =
        {
            NPC_BLAZING_MONSTROSITY_LEFT, NPC_BLAZING_MONSTROSITY_RIGHT, NPC_EGG_PILE, NPC_HARBINGER_OF_FLAME,
            NPC_MOLTEN_EGG_TRASH, NPC_SMOULDERING_HATCHLING, NPC_MOLTEN_BARRAGE_LEFT, NPC_MOLTEN_BARRAGE_RIGHT
        };

        std::list<Creature*> trash;
        me->GetCreatureListWithEntryInGrid(trash, entries, 250.0f);
        for (Creature* creature : trash)
            if (creature->IsAlive())
                creature->DespawnOrUnsummon(0ms, 7 * 24h);
    }

    // The floor sinks up to 7 yd in the middle. The core lets no bot fall, it would stand in the air.
    void PutBotsOnFloor()
    {
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || !IsBot(player) || player->GetExactDist2d(&CenterPosition) > ArenaRadius)
                continue;

            float const ground = GetGround(me, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ());
            if (player->GetPositionZ() > ground + 1.0f)
                player->NearTeleportTo(player->GetPositionX(), player->GetPositionY(), ground + 0.5f,
                    player->GetOrientation());
        }
    }

    // Whoever lies or stands in the hollow would be under the floor when it is whole again
    void RepairFloor()
    {
        GameObject* floor = instance->GetGameObject(DATA_MOLTEN_GROUND);
        if (!floor || floor->GetDestructibleState() == GO_DESTRUCTIBLE_INTACT)
            return;

        SetBuildingState(floor, GO_DESTRUCTIBLE_INTACT);
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || player->GetExactDist2d(&CenterPosition) > ArenaRadius)
                continue;

            float const ground = GetGround(me, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ());
            if (player->GetPositionZ() < ground - 1.0f)
                player->NearTeleportTo(player->GetPositionX(), player->GetPositionY(), ground + 0.5f,
                    player->GetOrientation());
        }
    }

    Phases _phase = PHASE_NONE;
    uint8 _flights = 0;
    uint8 _burnouts = 0;
    uint8 _initiateWaves = 0;
    bool _ringOnTheLeft = false;
    bool _barrelRoll = true;
};

// Things that burn and cannot be fought. Not selectable: that is also what makes the bots keep away from them.
struct AlysrazorHazardAI : public NullCreatureAI
{
    AlysrazorHazardAI(Creature* creature) : NullCreatureAI(creature)
    {
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* /*spellInfo*/) override
    {
        if (target->IsPlayer())
            if (Creature* alysrazor = GetAlysrazor(me))
                if (alysrazor->IsAIEnabled)
                    alysrazor->AI()->SetData(DATA_BARREL_ROLL, 0);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// 53554 - Blazing Power
struct npc_alysrazor_blazing_power : public NullCreatureAI
{
    npc_alysrazor_blazing_power(Creature* creature) : NullCreatureAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        SetFlying(me, true);
        DoCastSelf(SPELL_BLAZING_POWER, true);
    }
};

// 53541 - Incendiary Cloud
struct npc_alysrazor_incindiary_cloud : public AlysrazorHazardAI
{
    npc_alysrazor_incindiary_cloud(Creature* creature) : AlysrazorHazardAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        SetFlying(me, true);
        DoCastSelf(SPELL_INCENDIARY_CLOUD, true);
    }
};

// 53693 - Fiery Vortex
struct npc_alysrazor_fiery_vortex : public NullCreatureAI
{
    npc_alysrazor_fiery_vortex(Creature* creature) : NullCreatureAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        DoCastSelf(SPELL_FIERY_VORTEX);
        // The floor has gone from under it
        scheduler.Schedule(FloorBreaksAfter + 500ms, [this](TaskContext /*context*/)
        {
            Position const ground = OnGround(me, me->GetPosition());
            me->NearTeleportTo(ground.GetPositionX(), ground.GetPositionY(), ground.GetPositionZ(),
                ground.GetOrientation());
        });
        scheduler.Schedule(FloorBreaksAfter + 1s, [this](TaskContext context)
        {
            DoCastAOE(SPELL_HARSH_WINDS, true);
            context.Repeat(HarshWindsEvery);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// 53698 - Fiery Tornado
struct npc_alysrazor_fiery_tornado : public AlysrazorHazardAI
{
    npc_alysrazor_fiery_tornado(Creature* creature) : AlysrazorHazardAI(creature) { }

    // It moves already while it grows (3 s)
    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_FIERY_TORNADO);
    }
};

// 53372 - Brushfire
struct npc_alysrazor_brushfire : public AlysrazorHazardAI
{
    npc_alysrazor_brushfire(Creature* creature) : AlysrazorHazardAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        AddToFight(me);
        me->SetDisplayId(MODEL_INVISIBLE_STALKER);
        DoCastSelf(SPELL_BRUSHFIRE_AURA, true);

        // It rolls on in the direction it was thrown
        float const angle = summoner ? summoner->GetOrientation() : me->GetOrientation();
        Position const goal = OnGround(me, { me->GetPositionX() + std::cos(angle) * BrushfireRolls,
            me->GetPositionY() + std::sin(angle) * BrushfireRolls, me->GetPositionZ(), angle });
        scheduler.Schedule(500ms, [this, goal](TaskContext /*context*/)
        {
            me->GetMotionMaster()->MovePoint(0, goal, FORCED_MOVEMENT_RUN, BrushfireSpeed);
        });
        me->DespawnOrUnsummon(12s);
    }
};

// What all her helpers have in common: they come through the air, and they do not hunt a flier
struct AlysrazorAddAI : public ScriptedAI
{
    AlysrazorAddAI(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        me->DespawnOrUnsummon(1ms);
    }

    bool CanAIAttack(Unit const* target) const override
    {
        return !target->HasAura(SPELL_WINGS_OF_FLAME_AURA);
    }

    void SetData(uint32 id, uint32 value) override
    {
        if (id != DATA_LANDING_PLACE || value >= std::size(LandingPlaces))
            return;

        _place = value;
        SetFlying(me, true);
        FlyTo(me, POINT_LANDED, OnGround(me, LandingPlaces[_place].Landing), AddFlightSpeed);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        if (id == POINT_GONE)
            me->DespawnOrUnsummon(1ms);
        else if (id == POINT_LANDED)
            me->m_Events.AddEventAtOffset([this] { Land(); }, 1ms);
    }

protected:
    virtual void Landed() = 0;

    void FlyAway()
    {
        _events.Reset();
        me->InterruptNonMeleeSpells(false);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->GetMotionMaster()->Clear();
        SetFlying(me, true);
        FlyTo(me, POINT_GONE, LandingPlaces[_place].Start, AddFlightSpeed);
        me->DespawnOrUnsummon(10s);
    }

    EventMap _events;
    uint32 _place = 0;

private:
    void Land()
    {
        if (!me->IsAlive())
            return;

        SetFlying(me, false);
        me->SetImmuneToPC(false);
        me->SetReactState(REACT_AGGRESSIVE);
        Landed();
        DoZoneInCombat();
    }
};

// 53369, 53896 - Blazing Talon Initiate
struct npc_alysrazor_blazing_talon_initiate : public AlysrazorAddAI
{
    npc_alysrazor_blazing_talon_initiate(Creature* creature) : AlysrazorAddAI(creature) { }

    void AttackStart(Unit* who) override
    {
        AttackStartCaster(who, 30.0f);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_FIRESTORM || !me->IsAlive())
            return;

        me->InterruptNonMeleeSpells(false);
        DoCastSelf(SPELL_BLAZING_SHIELD, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING | UNIT_STATE_STUNNED))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            // Neither of the two goes at a flier
            Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true, true, -SPELL_WINGS_OF_FLAME_AURA);
            switch (eventId)
            {
                case EVENT_FIEROBLAST:
                    _events.ScheduleEvent(EVENT_FIEROBLAST, 1s);
                    if (target)
                        DoCast(target, SPELL_FIEROBLAST);
                    break;
                case EVENT_BRUSHFIRE:
                    _events.ScheduleEvent(EVENT_BRUSHFIRE, 16s, 20s);
                    if (target)
                        DoCast(target, SPELL_BRUSHFIRE);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    void Landed() override
    {
        bool const first = me->GetEntry() == NPC_BLAZING_TALON_INITIATE_1;
        DoCastSelf(first ? SPELL_TRANSFORM_INITIATE_1 : SPELL_TRANSFORM_INITIATE_2, true);
        // Only this one has texts
        if (!first)
            Talk(urand(0, SAY_INITIATE_COUNT - 1));

        _events.ScheduleEvent(EVENT_BRUSHFIRE, 1500ms);
        _events.ScheduleEvent(EVENT_FIEROBLAST, 2s);
    }
};

// 53734 - Blazing Talon Clawshaper
struct npc_alysrazor_blazing_talon_clawshaper : public AlysrazorAddAI
{
    npc_alysrazor_blazing_talon_clawshaper(Creature* creature) : AlysrazorAddAI(creature) { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_REIGNITED || !me->IsAlive())
            return;

        DoCastSelf(SPELL_TRANSFORM_REMOVAL, true);
        FlyAway();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        // The channel has no end, so this comes again only after somebody has broken it
        if (_events.ExecuteEvent() == EVENT_IGNITION)
        {
            _events.ScheduleEvent(EVENT_IGNITION, 2s);
            if (Creature* alysrazor = GetAlysrazor(me))
                if (alysrazor->HasAura(SPELL_BURNOUT))
                    DoCast(alysrazor, SPELL_IGNITION);
            return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    void Landed() override
    {
        DoCastSelf(SPELL_TRANSFORM_CLAWSHAPER, true);
        if (_place == 0)
            Talk(SAY_CLAWSHAPER);
        _events.ScheduleEvent(EVENT_IGNITION, 2s);
    }
};

// 53680, 53900 - Blazing Broodmother: brings an egg
struct npc_alysrazor_blazing_broodmother : public NullCreatureAI
{
    npc_alysrazor_blazing_broodmother(Creature* creature) : NullCreatureAI(creature),
        _brood(Broods[creature->GetEntry() == NPC_BLAZING_BROODMOTHER_1 ? 0 : 1]) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        SetFlying(me, true);
        DoCastSelf(SPELL_BROODMOTHER_COSMETIC, true);
        Position above = OnGround(me, _brood.EggPlace);
        above.m_positionZ += BroodmotherDropHeight;
        FlyTo(me, POINT_EGG, above, BroodmotherSpeed);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        if (id == POINT_GONE)
            me->DespawnOrUnsummon(1ms);
        else if (id == POINT_EGG)
            me->m_Events.AddEventAtOffset([this] { DropEgg(); }, 1ms);
    }

private:
    void DropEgg()
    {
        me->RemoveAurasDueToSpell(SPELL_BROODMOTHER_COSMETIC);
        if (IsFightOn(me))
            if (Creature* alysrazor = GetAlysrazor(me))
                alysrazor->SummonCreature(_brood.Egg, OnGround(me, _brood.EggPlace));
        FlyTo(me, POINT_GONE, _brood.Start, BroodmotherSpeed);
    }

    Brood const& _brood;
};

// 53681, 53899 - Molten Egg
struct npc_alysrazor_molten_egg : public NullCreatureAI
{
    npc_alysrazor_molten_egg(Creature* creature) : NullCreatureAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        scheduler.Schedule(3500ms, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_EGG_EXPLOSION);
            if (me->GetEntry() == NPC_MOLTEN_EGG_1)
                if (Creature* alysrazor = GetAlysrazor(me))
                    alysrazor->AI()->Talk(EMOTE_EGGS);
        });
        scheduler.Schedule(8500ms, [this](TaskContext /*context*/)
        {
            if (IsFightOn(me))
                if (Creature* alysrazor = GetAlysrazor(me))
                    alysrazor->SummonCreature(Broods[me->GetEntry() == NPC_MOLTEN_EGG_1 ? 0 : 1].Hatchling,
                        me->GetPosition());
            me->DespawnOrUnsummon(500ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// 53509, 53898 - Voracious Hatchling
struct npc_alysrazor_voracious_hatchling : public AlysrazorAddAI
{
    npc_alysrazor_voracious_hatchling(Creature* creature) : AlysrazorAddAI(creature)
    {
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
        for (uint32 mechanic : { MECHANIC_GRIP, MECHANIC_STUN, MECHANIC_FEAR, MECHANIC_ROOT, MECHANIC_FREEZE,
            MECHANIC_POLYMORPH, MECHANIC_HORROR, MECHANIC_SAPPED, MECHANIC_CHARM, MECHANIC_DISORIENTED })
            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, mechanic, true);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        // What Imprinted looks for: the imprinted player does eleven times the damage to it
        me->ModifyAuraState(AURA_STATE_UNKNOWN22, true);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
        Imprint();
        DoCastSelf(SPELL_SATIATED, true);

        _events.ScheduleEvent(EVENT_HUNGER, 1s);
        _events.ScheduleEvent(EVENT_IMPRINT, 2s);
        _events.ScheduleEvent(EVENT_GUSHING_WOUND, 15s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, _imprinted))
            player->RemoveAurasDueToSpell(SPELL_IMPRINTED, me->GetGUID());
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_WORM)
            _events.RescheduleEvent(EVENT_HUNGER, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_HUNGER:
                    _events.ScheduleEvent(EVENT_HUNGER, 1s);
                    if (!HasDifficultyAura(me, SPELL_SATIATED))
                        LookForFood();
                    break;
                case EVENT_IMPRINT:
                {
                    _events.ScheduleEvent(EVENT_IMPRINT, 2s);
                    Player* player = ObjectAccessor::GetPlayer(*me, _imprinted);
                    if (!player || !player->IsAlive())
                        Imprint();
                    break;
                }
                case EVENT_GUSHING_WOUND:
                    // Not during a Tantrum
                    _events.ScheduleEvent(EVENT_GUSHING_WOUND,
                        DoCastVictim(SPELL_GUSHING_WOUND) == SPELL_CAST_OK ? 60s : 1s);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

protected:
    void Landed() override { }

private:
    // On the nearest player; a raid of bots alone sends its tanks
    void Imprint()
    {
        bool const bots = IsRaidOfBots(me->GetMap());
        Player* chosen = nullptr;
        float best = 0.0f;
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || !player->IsAlive() || player->IsGameMaster() || !CanAIAttack(player) ||
                !me->IsWithinDist(player, 2.0f * ArenaRadius))
                continue;

            float distance = me->GetExactDist(player);
            if (player->HasAura(SPELL_IMPRINTED))
                distance += 2000.0f;
            if (bots && !player->HasTankSpec())
                distance += 1000.0f;
            if (!chosen || distance < best)
            {
                chosen = player;
                best = distance;
            }
        }

        if (!chosen)
            return;

        _imprinted = chosen->GetGUID();
        DoCast(chosen, SPELL_IMPRINTED, true);
        // Only somebody on the threat list can be fixed
        me->GetThreatMgr().AddThreat(chosen, 1000.0f, nullptr, true, true);
        me->GetThreatMgr().FixateTarget(chosen);
    }

    void LookForFood()
    {
        if (Creature* worm = me->FindNearestCreature(NPC_PLUMP_LAVA_WORM, WormReach))
        {
            worm->AI()->DoAction(ACTION_EATEN);
            me->RemoveAurasDueToSpell(SPELL_HUNGRY);
            me->RemoveAurasDueToSpell(SPELL_TANTRUM);
            DoCastSelf(SPELL_SATIATED, true);
            return;
        }

        if (!me->HasAura(SPELL_HUNGRY))
            DoCastSelf(SPELL_HUNGRY, true);

        // Nobody there who would lead it to its food
        if (IsRaidOfBots(me->GetMap()))
            if (Creature* worm = me->FindNearestCreature(NPC_PLUMP_LAVA_WORM, WormReachForBots))
                me->GetMotionMaster()->MoveCharge(worm->GetPositionX(), worm->GetPositionY(), worm->GetPositionZ(),
                    AddFlightSpeed, POINT_WORM);
    }

    ObjectGuid _imprinted;
};

// 53520 - Plump Lava Worm: turns round and round and spews lava at an invisible target that circles it
struct npc_alysrazor_plump_lava_worm : public AlysrazorHazardAI
{
    npc_alysrazor_plump_lava_worm(Creature* creature) : AlysrazorHazardAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            // Its cosmetic aura may have brought the target already
            if (!_target)
                me->SummonCreature(NPC_LAVA_WORM_TARGET, me->GetPosition());

            Spew();
            context.Schedule(WormTurnsEvery, [this](TaskContext turn)
            {
                Turn();
                turn.Repeat();
            });
        });
    }

    void JustSummoned(Creature* summon) override
    {
        _target = summon->GetGUID();
        AddToFight(summon);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_EATEN)
            return;

        if (Creature* target = ObjectAccessor::GetCreature(*me, _target))
            target->DespawnOrUnsummon();
        me->DespawnOrUnsummon();
    }

private:
    void Spew()
    {
        Turn();
        DoCastSelf(SPELL_LAVA_SPEW);
    }

    void Turn()
    {
        Creature* target = ObjectAccessor::GetCreature(*me, _target);
        if (!target)
            return;

        // The client turns the worm to the target of its channel, the server needs the same direction for the cone
        _angle = Position::NormalizeOrientation(_angle + WormTurnSpeed * WormTurnsEvery.count() / 1000.0f);
        target->NearTeleportTo(me->GetPositionX() + std::cos(_angle) * WormTargetDistance,
            me->GetPositionY() + std::sin(_angle) * WormTargetDistance, me->GetPositionZ(), _angle);
        me->SetOrientation(_angle);
    }

    ObjectGuid _target;
    float _angle = frand(0.0f, 6.0f);
};

// 53089 - Molten Feather
struct npc_alysrazor_molten_feather : public NullCreatureAI
{
    npc_alysrazor_molten_feather(Creature* creature) : NullCreatureAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        // She loses them in flight
        me->m_Events.AddEventAtOffset([this] { me->GetMotionMaster()->MoveFall(); }, 1ms);
    }

    void OnSpellClick(Unit* clicker, bool& result) override
    {
        Player* player = clicker->ToPlayer();
        if (_taken || !player || !player->IsAlive() || IsBot(player) || !IsFightOn(me))
            return;

        // Who has wings, or gets them at this moment, needs no more
        if (player->HasAura(SPELL_WINGS_OF_FLAME) || player->HasAura(SPELL_WINGS_OF_FLAME_AURA))
            return;

        _taken = true;
        result = true;
        player->CastSpell(player, SPELL_MOLTEN_FEATHER, true);
        if (player->GetAuraCount(SPELL_MOLTEN_FEATHER) >= FeathersForWings)
            player->CastSpell(player, SPELL_WINGS_OF_FLAME, true);

        me->DespawnOrUnsummon(1ms);
    }

private:
    bool _taken = false;
};

// 53375 - Herald of the Burning End
struct npc_alysrazor_herald_of_the_burning_end : public NullCreatureAI
{
    npc_alysrazor_herald_of_the_burning_end(Creature* creature) : NullCreatureAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        DoCastSelf(SPELL_RITUAL_OF_THE_FLAME, true);
        DoCastSelf(SPELL_CATACLYSM);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_CATACLYSM)
            return;

        Position const above = { me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + MeteorCallerHeight,
            me->GetOrientation() };
        if (Creature* caller = me->SummonCreature(NPC_METEOR_CALLER, above, TEMPSUMMON_TIMED_DESPAWN, 10000))
        {
            AddToFight(caller);
            caller->SetDisableGravity(true);
            caller->CastSpell(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), SPELL_MOLTEN_METEOR_MISSILE,
                true);
        }
    }
};

// 53489 - Molten Meteor, rolling; 53784 - what is left of it if somebody destroys it
struct npc_alysrazor_molten_meteor : public ScriptedAI
{
    npc_alysrazor_molten_meteor(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
        for (uint32 mechanic : { MECHANIC_GRIP, MECHANIC_STUN, MECHANIC_FEAR, MECHANIC_ROOT, MECHANIC_FREEZE,
            MECHANIC_POLYMORPH, MECHANIC_HORROR, MECHANIC_SAPPED, MECHANIC_CHARM, MECHANIC_DISORIENTED,
            MECHANIC_SNARE })
            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, mechanic, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        AddToFight(me);
        if (me->GetEntry() == NPC_MOLTEN_METEOR_AT_REST)
        {
            me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
            DoCastSelf(SPELL_MOLTEN_METEOR_RESTS, true);
            return;
        }

        DoCastSelf(SPELL_METEORIC_IMPACT, true);
        if (Creature* herald = me->FindNearestCreature(NPC_HERALD_OF_THE_BURNING_END, 15.0f))
            herald->KillSelf();

        DoCastSelf(SPELL_MOLTEN_METEOR_ROLLS, true);
        DoZoneInCombat();
        Position const wall = OnGround(me, MeteorWallPositions[urand(0, std::size(MeteorWallPositions) - 1)]);
        me->m_Events.AddEventAtOffset([this, wall]
        {
            if (me->IsAlive())
                me->GetMotionMaster()->MovePoint(POINT_WALL, wall, FORCED_MOVEMENT_RUN, MeteorSpeed);
        }, 500ms);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        // Nobody has stopped it: it bursts and gives no shelter
        if (type == POINT_MOTION_TYPE && id == POINT_WALL)
            me->DespawnOrUnsummon(500ms);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (me->GetEntry() != NPC_MOLTEN_METEOR || !IsFightOn(me))
            return;

        DoCastSelf(SPELL_MOLTEN_METEOR_DEATH, true);
        me->DespawnOrUnsummon(500ms);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 99605, 101658, 101659, 101660 - Firestorm at the start: throws everybody away from her
class spell_alysrazor_firestorm_pull : public SpellScript
{
    PrepareSpellScript(spell_alysrazor_firestorm_pull);

    // Whoever stands on the other side of her would be thrown out of the arena, into the lava
    void HandleKnockBack(SpellEffIndex effIndex)
    {
        if (GetHitUnit()->GetExactDist2d(&CenterPosition) > GetCaster()->GetExactDist2d(&CenterPosition))
            PreventHitEffect(effIndex);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_alysrazor_firestorm_pull::HandleKnockBack, EFFECT_2,
            SPELL_EFFECT_KNOCK_BACK);
    }
};

// 100745, 101664, 101665, 101666 - Firestorm, heroic: a boulder shields whoever stands behind it
class spell_alysrazor_firestorm : public SpellScript
{
    PrepareSpellScript(spell_alysrazor_firestorm);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        std::list<GameObject*> boulders;
        caster->GetGameObjectListWithEntryInGrid(boulders, GO_MOLTEN_METEOR, 2.0f * ArenaRadius);
        boulders.remove_if([](GameObject* boulder) { return !boulder->isSpawned(); });
        if (boulders.empty())
            return;

        if (IsRaidOfBots(caster->GetMap()))
        {
            targets.clear();
            return;
        }

        targets.remove_if([caster, &boulders](WorldObject* target)
        {
            for (GameObject* boulder : boulders)
                if (boulder->IsInBetween(caster, target, BoulderShadow))
                    return true;

            return false;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_alysrazor_firestorm::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 100640 - Harsh Winds
class spell_alysrazor_harsh_winds : public SpellScript
{
    PrepareSpellScript(spell_alysrazor_harsh_winds);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject* target)
        {
            return caster->GetExactDist2d(target) <= HarshWindsBeyond;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_alysrazor_harsh_winds::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 99461 - Blazing Power: one ring more
class spell_alysrazor_blazing_power : public SpellScript
{
    PrepareSpellScript(spell_alysrazor_blazing_power);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WINGS_OF_FLAME_AURA, SPELL_ALYSRAS_RAZOR });
    }

    void HandleAfterHit()
    {
        Player* player = GetHitPlayer();
        if (!player)
            return;

        if (Aura* wings = player->GetAura(SPELL_WINGS_OF_FLAME_AURA))
            wings->RefreshDuration();

        if (player->GetAuraCount(SPELL_BLAZING_POWER_AURA) >= RingsForRazor)
            player->CastSpell(player, SPELL_ALYSRAS_RAZOR, true);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_alysrazor_blazing_power::HandleAfterHit);
    }
};

// 98619 - Wings of Flame
class spell_alysrazor_wings_of_flame : public AuraScript
{
    PrepareAuraScript(spell_alysrazor_wings_of_flame);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SLOW_FALL });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        // The feathers were the wings: the next pair needs three new ones
        Unit* flier = GetTarget();
        flier->RemoveAurasDueToSpell(SPELL_MOLTEN_FEATHER);

        // The fight has taken them
        if (flier->IsAlive() && GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            flier->CastSpell(flier, SPELL_SLOW_FALL, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_alysrazor_wings_of_flame::HandleRemove, EFFECT_0,
            SPELL_AURA_FLY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 99308, 100718, 100719, 100720 - Gushing Wound: bleeds until the victim is below half its health
class spell_alysrazor_gushing_wound : public AuraScript
{
    PrepareAuraScript(spell_alysrazor_gushing_wound);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        if (!GetTarget()->HealthBelowPct(50))
            return;

        PreventDefaultAction();
        Remove();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_alysrazor_gushing_wound::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};

// 99274 - Molten Meteor: burns everybody near it. People strike it from the edge of their reach, a bot cannot.
class spell_alysrazor_molten_meteor : public SpellScript
{
    PrepareSpellScript(spell_alysrazor_molten_meteor);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* meteor = GetCaster();
        targets.remove_if([meteor](WorldObject* target)
        {
            Player* player = target->ToPlayer();
            return player && IsBot(player) && player->GetVictim() == meteor;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_alysrazor_molten_meteor::FilterTargets,
            EFFECT_ALL, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// Achievement 5813
class achievement_do_a_barrel_roll : public AchievementCriteriaScript
{
public:
    achievement_do_a_barrel_roll() : AchievementCriteriaScript("achievement_do_a_barrel_roll") { }

    bool OnCheck(Player* /*source*/, Unit* target, uint32 /*criteriaId*/) override
    {
        Creature* alysrazor = target ? target->ToCreature() : nullptr;
        return alysrazor && alysrazor->IsAIEnabled && alysrazor->AI()->GetData(DATA_BARREL_ROLL) != 0;
    }
};
}

void AddSC_boss_alysrazor()
{
    using namespace Firelands;
    using namespace Firelands::Alysrazor;
    RegisterFirelandsCreatureAI(boss_alysrazor);
    RegisterFirelandsCreatureAI(npc_alysrazor_blazing_power);
    RegisterFirelandsCreatureAI(npc_alysrazor_incindiary_cloud);
    RegisterFirelandsCreatureAI(npc_alysrazor_fiery_vortex);
    RegisterFirelandsCreatureAI(npc_alysrazor_fiery_tornado);
    RegisterFirelandsCreatureAI(npc_alysrazor_brushfire);
    RegisterFirelandsCreatureAI(npc_alysrazor_blazing_talon_initiate);
    RegisterFirelandsCreatureAI(npc_alysrazor_blazing_talon_clawshaper);
    RegisterFirelandsCreatureAI(npc_alysrazor_blazing_broodmother);
    RegisterFirelandsCreatureAI(npc_alysrazor_molten_egg);
    RegisterFirelandsCreatureAI(npc_alysrazor_voracious_hatchling);
    RegisterFirelandsCreatureAI(npc_alysrazor_plump_lava_worm);
    RegisterFirelandsCreatureAI(npc_alysrazor_molten_feather);
    RegisterFirelandsCreatureAI(npc_alysrazor_herald_of_the_burning_end);
    RegisterFirelandsCreatureAI(npc_alysrazor_molten_meteor);

    RegisterSpellScript(spell_alysrazor_firestorm_pull);
    RegisterSpellScript(spell_alysrazor_firestorm);
    RegisterSpellScript(spell_alysrazor_harsh_winds);
    RegisterSpellScript(spell_alysrazor_blazing_power);
    RegisterSpellScript(spell_alysrazor_wings_of_flame);
    RegisterSpellScript(spell_alysrazor_gushing_wound);
    RegisterSpellScript(spell_alysrazor_molten_meteor);

    new achievement_do_a_barrel_roll();
}
