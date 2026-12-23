/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for
 * more details.
 *
 * You should have received a copy of the GNU Affero General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * Throne of Thunder (map 1098): Lei Shen, the Thunder King.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/ThroneOfThunder/boss_lei_shen.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_lei_shen                      creature 68397
 *   npc_lei_shen_diffused_lightning    creatures 69012, 69013, 69014
 *   npc_lei_shen_unharnessed_power     creature 69133
 *   npc_lei_shen_ball_lightning        creature 69232
 *   spell_lei_shen_thunderstruck       spell 135096
 *   spell_lei_shen_lightning_whip      spell 136850
 *   spell_lei_shen_bouncing_bolt       spell 136366
 *
 * The fight: four conduits stand around the platform, and the one Lei Shen stands at lends him its power: Static Shock
 * in the north, Diffusion Chain in the east, Overcharge in the south, Bouncing Bolt in the west. The longer he stands
 * there, the stronger it gets; away from all of them he strikes the whole raid. At 65 and at 30 percent he goes to the
 * middle and uses all four at once; the strongest one burns out, and its quarter of the platform is deadly from then
 * on. In the last phase he needs no conduit, but the storm blows in through the windows.
 *
 * DC deltas vs LoA:
 *   * The boss runs the conduits, the quarters and everything that lies on the floor; no scripts on the conduits.
 *   * MoP's area triggers (Crashing Thunder, the line of the whip, the ring of Overcharge, winds, dark quarters) are
 *     checks of the script. Nobody keeps a state of them: each runs out within two seconds.
 *   * This client has no alternate power bar. The charge of the conduit in use is the energy on Lei Shen's own bar.
 *   * Bouncing Bolts always need six seconds from the call to the floor. A ball falls down on the place to stand in.
 *   * MoP's movement force does not exist here: winds and Helm of Command push once a second instead.
 *   * Bots: if a bot holds Lei Shen, he walks to the weakest conduit himself and strikes nobody on the way. A bot near
 *     a bolt soaks it. Winds, Helm and knock backs do not move bots, and what lies on the floor takes little from them.
 *   * Out of combat he stays at the southern conduit (LoA lets him jump from one to the next; no visuals here).
 *   * His weapons do not change from phase to phase.
 */

#include "Containers.h"
#include "Creature.h"
#include "EventMap.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "throne_of_thunder_dc.h"
#include <array>
#include <list>

using namespace ThroneOfThunder;
using namespace DCPandariaToT;

namespace
{
enum LeiShenSpells
{
    // First phase
    SPELL_DECAPITATE                = 134912,
    SPELL_DECAPITATE_HIT            = 134916,
    SPELL_THUNDERSTRUCK             = 135095,
    SPELL_CRASHING_THUNDER          = 135150,
    SPELL_CRASHING_THUNDER_FLOOR    = 135153,

    // Second phase
    SPELL_FUSION_SLASH              = 136478,
    SPELL_LIGHTNING_WHIP            = 136850,
    SPELL_LIGHTNING_WHIP_FLOOR      = 136853,
    SPELL_SUMMON_BALL_LIGHTNING     = 136543,
    SPELL_BALL_LIGHTNING_HIT        = 136620,

    // Last phase
    SPELL_OVERWHELMING_POWER        = 136913,
    SPELL_ELECTRICAL_SHOCK          = 136914,
    SPELL_VIOLENT_GALE_WINDS        = 136889,
    SPELL_VIOLENT_GALE_WINDS_STACK  = 140208,

    // Conduits
    SPELL_DISCHARGED_ENERGY         = 134821,
    SPELL_DISCHARGED_ENERGY_STACK   = 137446,
    SPELL_STATIC_SHOCK              = 135695,
    SPELL_STATIC_SHOCK_HIT          = 135703,
    SPELL_DIFFUSION_CHAIN           = 135991,
    SPELL_CHAIN_LIGHTNING_1         = 136018,
    SPELL_CHAIN_LIGHTNING_2         = 136019,
    SPELL_CHAIN_LIGHTNING_3         = 136021,
    SPELL_OVERCHARGED               = 136295,
    SPELL_OVERCHARGED_HIT           = 136326,
    SPELL_BOUNCING_BOLT             = 136366,
    SPELL_AMPLIFIER                 = 138070,       // heroic

    // In the middle
    SPELL_SUPERCHARGE               = 137045,
    SPELL_SUPERCHARGE_KNOCK_BACK    = 138032,
    SPELL_HELM_OF_COMMAND           = 139011,       // heroic
    SPELL_OVERLOADED_CIRCUITS       = 137176,
    SPELL_OVERLOADED_CIRCUITS_STACK = 140210
};

enum LeiShenTexts
{
    TALK_INTRO                      = 0,
    TALK_AGGRO,
    TALK_THUNDERSTRUCK,
    TALK_FIRST_CHARGE,
    TALK_FIRST_CHARGE_ENDS,
    TALK_LIGHTNING_WHIP,
    TALK_SECOND_CHARGE,
    TALK_SECOND_CHARGE_ENDS,
    TALK_DEATH,
    TALK_THUNDERSTRUCK_WARNING,
    TALK_SUPERCHARGE_WARNING,
    TALK_LIGHTNING_WHIP_WARNING,
    TALK_NW_WINDOW,
    TALK_NE_WINDOW,
    TALK_SE_WINDOW,
    TALK_SW_WINDOW,

    TALK_CONDUIT_BURNS_OUT          = 0             // the conduits' own
};

// Looks of this client for things MoP drew with spell visuals.
enum LeiShenLooks
{
    DISPLAY_LIGHTNING_BALL          = 48108,
    DISPLAY_RUNE                    = 27879,
    DISPLAY_LIGHTNING_CLOUD         = 23310,
    DISPLAY_STORM                   = 18402
};

enum LeiShenMisc
{
    // Invisible, without a script and without the trigger flag, which would keep every other look from the players.
    NPC_SCENERY                     = 69147,

    DATA_BOLT_PERCENT               = 1,
    POINT_CONDUIT                   = 1098,

    FULL_CHARGE                     = 100,
    MAX_CONDUIT_LEVEL               = 3,
    MAX_BOUNCES                     = 5
};

enum LeiShenEvents
{
    // What he has to stand still for
    EVENT_DECAPITATE                = 1,
    EVENT_THUNDERSTRUCK,
    EVENT_CRASHING_THUNDER,
    EVENT_LIGHTNING_WHIP,
    EVENT_BALL_LIGHTNING,
    EVENT_FUSION_SLASH,
    EVENT_GALE_WINDS,
    EVENT_STATIC_SHOCK,
    EVENT_DIFFUSION_CHAIN,
    EVENT_OVERCHARGE,
    EVENT_BOUNCING_BOLT,
    EVENT_HELM_OF_COMMAND,

    // What goes on while he casts
    EVENT_CHECK_ROOM,
    EVENT_BERSERK,
    EVENT_CHECK_CONDUIT,
    EVENT_CHARGE_CONDUIT,
    EVENT_FLOOR,
    EVENT_CHASE,
    EVENT_DECAPITATE_HITS,
    EVENT_WHIP_LANDS,
    EVENT_WHIP_LINE,
    EVENT_WINDS_END,
    EVENT_STATIC_SHOCK_HITS,
    EVENT_OVERCHARGE_BURSTS,
    EVENT_RINGS,
    EVENT_BOLTS,
    EVENT_HELM_PUSHES,
    EVENT_SUPERCHARGE,
    EVENT_DISC,
    EVENT_SUPERCHARGE_ENDS,
    EVENT_NEXT_PHASE
};

enum Quadrants : uint8
{
    QUADRANT_NORTH                  = 0,
    QUADRANT_EAST,
    QUADRANT_SOUTH,
    QUADRANT_WEST,
    QUADRANT_COUNT,
    NO_QUADRANT                     = QUADRANT_COUNT
};

struct ConduitPlace
{
    uint32 Conduit;
    uint32 Pillar;
    uint32 Floor;
    uint32 Event;
    float Angle;                                    // seen from the middle
};

// In the order of the quadrants.
std::array<ConduitPlace, QUADRANT_COUNT> const Conduits =
{{
    { DATA_STATIC_SHOCK_CONDUIT,  DATA_PILLAR_NORTH, DATA_FLOOR_FX_NORTH, EVENT_STATIC_SHOCK,    0.0f },
    { DATA_DIFFUSION_CONDUIT,     DATA_PILLAR_EAST,  DATA_FLOOR_FX_EAST,  EVENT_DIFFUSION_CHAIN, -float(M_PI_2) },
    { DATA_OVERCHARGE_CONDUIT,    DATA_PILLAR_SOUTH, DATA_FLOOR_FX_SOUTH, EVENT_OVERCHARGE,      float(M_PI) },
    { DATA_BOUNCING_BOLT_CONDUIT, DATA_PILLAR_WEST,  DATA_FLOOR_FX_WEST,  EVENT_BOUNCING_BOLT,   float(M_PI_2) }
}};

struct WindPlace
{
    uint32 Window;
    uint32 Wind;
    uint8 Text;
    float Angle;                                    // where the wind blows to
};

std::array<WindPlace, 4> const Winds =
{{
    { DATA_WINDOW_NW, DATA_WIND_FX_NW, TALK_NW_WINDOW, 3.91f },
    { DATA_WINDOW_NE, DATA_WIND_FX_NE, TALK_NE_WINDOW, 2.34f },
    { DATA_WINDOW_SE, DATA_WIND_FX_SE, TALK_SE_WINDOW, 0.77f },
    { DATA_WINDOW_SW, DATA_WIND_FX_SW, TALK_SW_WINDOW, 5.46f }
}};
uint8 const NoWind                  = 4;

Position const PlatformCenter       = { 5710.45f, 4094.19f, 156.70f, 0.0f };
float const PlatformRadius          = 95.0f;
float const PillarDistance          = 83.0f;
float const QuadrantDistance        = 49.0f;
float const ConduitReach            = 30.0f;

bool IsFightOn(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    return instance && instance->GetBossState(DATA_LEI_SHEN) == IN_PROGRESS;
}

// The quarter of the platform a place lies in: north is +x, west is +y.
uint8 GetQuadrant(Position const& place)
{
    float const x = place.GetPositionX() - PlatformCenter.GetPositionX();
    float const y = place.GetPositionY() - PlatformCenter.GetPositionY();
    if (std::abs(x) >= std::abs(y))
        return x > 0.0f ? QUADRANT_NORTH : QUADRANT_SOUTH;

    return y > 0.0f ? QUADRANT_WEST : QUADRANT_EAST;
}

// True if the place lies ahead of the origin on a line of the given half width.
bool IsOnLine(Position const& origin, float angle, float length, float halfWidth, Position const& place)
{
    float const x = place.GetPositionX() - origin.GetPositionX();
    float const y = place.GetPositionY() - origin.GetPositionY();
    float const ahead = x * std::cos(angle) + y * std::sin(angle);
    float const aside = std::abs(y * std::cos(angle) - x * std::sin(angle));
    return ahead > 0.0f && ahead < length && aside < halfWidth;
}

// Somebody at range, if there is anybody.
bool IsAtRange(Player* player)
{
    return !IsTank(player) && !player->HasMeleeSpec();
}
}

struct boss_lei_shen : public BossAI
{
    boss_lei_shen(Creature* creature) : BossAI(creature, DATA_LEI_SHEN) { }

    void Reset() override
    {
        _Reset();
        _platform.Reset();
        _phase = PHASE_ONE;
        _charges = 0;
        _active = NO_QUADRANT;
        _wind = NoWind;
        _lastWind = NoWind;
        _conduits.fill(Conduit());
        ClearLists();

        me->SetReactState(REACT_AGGRESSIVE);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetRegeneratingPower(false);
        me->setPowerType(POWER_ENERGY);
        me->SetMaxPower(POWER_ENERGY, FULL_CHARGE);
        me->SetPower(POWER_ENERGY, 0);
        ResetPlatform();
        ClearPlayers();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        if (!me->IsEngaged())
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DCPandaria::SayIfText(me, TALK_AGGRO);
        _introDone = true;
        events.ScheduleEvent(EVENT_CRASHING_THUNDER, 7500ms);
        events.ScheduleEvent(EVENT_THUNDERSTRUCK, 25s);
        events.ScheduleEvent(EVENT_DECAPITATE, 40s);

        _platform.ScheduleEvent(EVENT_CHECK_ROOM, 2s);
        _platform.ScheduleEvent(EVENT_CHECK_CONDUIT, 500ms);
        _platform.ScheduleEvent(EVENT_CHARGE_CONDUIT, 900ms);
        _platform.ScheduleEvent(EVENT_FLOOR, 1s);
        _platform.ScheduleEvent(EVENT_BERSERK, 15min);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        switch (summon->GetEntry())
        {
            case NPC_LESSER_DIFFUSED:
            case NPC_DIFFUSED_LIGHTNING:
            case NPC_GREATER_DIFFUSED:
            case NPC_UNHARNESSED_POWER:
            case NPC_BALL_LIGHTNING:
                DoZoneInCombat(summon);
                break;
            default:
                break;
        }
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        summons.Despawn(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DCPandaria::SayIfText(me, TALK_DEATH);
        _JustDied();
        _platform.Reset();
        ClearLists();
        ResetPlatform();
        ClearPlayers();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    // Everybody the chain has hit gets a visitor, stronger with the level of the conduit.
    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SpellFor(me, SPELL_DIFFUSION_CHAIN) && target->IsPlayer())
            SummonDiffusedLightning(target);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == POINT_CONDUIT)
            _platform.RescheduleEvent(EVENT_CHASE, 1ms);
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_BOLT_PERCENT ? uint32(GetStrength(QUADRANT_WEST) * 100.0f) : 0;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_introDone)
            WatchPlatform(diff);

        // While he aims, the victim must not turn him.
        bool const isAiming = _aim.IsRunning(me);
        if (isAiming ? !me->IsEngaged() : !UpdateVictim())
            return;

        _platform.Update(diff);
        while (uint32 eventId = _platform.ExecuteEvent())
        {
            ExecutePlatformEvent(eventId);
            if (!me->IsEngaged())
                return;
        }

        if (isAiming)
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if ((_phase == PHASE_ONE && HealthBelowPct(65)) || (_phase == PHASE_TWO && HealthBelowPct(30)))
        {
            GoToTheMiddle();
            return;
        }

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteBossEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    enum Phases
    {
        PHASE_ONE                   = 1,
        PHASE_TWO,
        PHASE_LAST,
        PHASE_MIDDLE
    };

    struct Conduit
    {
        uint8 Level = 1;
        uint8 Charge = 0;
        bool Dark = false;
    };

    struct Puddle
    {
        Position Place;
        uint32 Seconds;
    };

    struct Line
    {
        Position Origin;
        float Angle;
        uint32 Ticks;
    };

    struct Ring
    {
        Position Center;
        float Radius;
    };

    struct Bolt
    {
        Position Place;
        int32 Time;                                 // in milliseconds
        uint8 Bounces;
    };

    void WatchPlatform(uint32 diff)
    {
        _introTimer += diff;
        if (_introTimer < 1000)
            return;

        _introTimer = 0;
        for (Player* player : GetFighters(me->GetMap(), PlatformCenter, PlatformRadius))
            if (player->GetPositionZ() > PlatformCenter.GetPositionZ() - 5.0f)
            {
                _introDone = true;
                DCPandaria::SayIfText(me, TALK_INTRO, player, 3s);
                return;
            }
    }

    void ExecuteBossEvent(uint32 eventId)
    {
        bool const isInTheMiddle = _phase == PHASE_MIDDLE;
        switch (eventId)
        {
            case EVENT_DECAPITATE:
                if (Unit* victim = me->GetVictim())
                {
                    DoCast(victim, SPELL_DECAPITATE);
                    _decapitatedGuid = victim->GetGUID();
                    _platform.RescheduleEvent(EVENT_DECAPITATE_HITS, 5s);
                }

                events.Repeat(48s, 50s);
                break;
            case EVENT_THUNDERSTRUCK:
                Thunderstruck();
                events.Repeat(45s);
                break;
            case EVENT_CRASHING_THUNDER:
                CrashingThunder();
                events.Repeat(30500ms, 31500ms);
                break;
            case EVENT_LIGHTNING_WHIP:
                LightningWhip();
                events.Repeat(43s, 45s);
                break;
            case EVENT_BALL_LIGHTNING:
                BallLightning();
                events.Repeat(45s);
                break;
            case EVENT_FUSION_SLASH:
                DoCastVictim(SPELL_FUSION_SLASH);
                events.Repeat(42s);
                break;
            case EVENT_GALE_WINDS:
                OpenWindow();
                events.Repeat(30s);
                break;
            case EVENT_STATIC_SHOCK:
                StaticShock();
                events.Repeat(isInTheMiddle ? 18500ms : 40000ms);
                break;
            case EVENT_DIFFUSION_CHAIN:
                DiffusionChain();
                events.Repeat(isInTheMiddle ? 23400ms : 40000ms);
                break;
            case EVENT_OVERCHARGE:
                Overcharge();
                events.Repeat(isInTheMiddle ? 23300ms : 40000ms);
                break;
            case EVENT_BOUNCING_BOLT:
                BouncingBolt();
                events.Repeat(isInTheMiddle ? 17500ms : 40000ms);
                break;
            case EVENT_HELM_OF_COMMAND:
                HelmOfCommand();
                events.Repeat(22500ms);
                break;
            default:
                break;
        }
    }

    void ExecutePlatformEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_CHECK_ROOM:
                if (IsWipe(me->GetMap(), PlatformCenter, PlatformRadius)
                    || !me->IsWithinDist2d(&PlatformCenter, PlatformRadius)
                    || me->GetPositionZ() < PlatformCenter.GetPositionZ() - 10.0f)
                {
                    EnterEvadeMode(EVADE_REASON_BOUNDARY);
                    return;
                }

                _platform.Repeat(2s);
                break;
            case EVENT_BERSERK:
                DoCastSelf(SPELL_BERSERK, true);
                break;
            case EVENT_CHECK_CONDUIT:
                CheckConduit();
                _platform.Repeat(500ms);
                break;
            case EVENT_CHARGE_CONDUIT:
                ChargeConduit();
                _platform.Repeat(900ms);
                break;
            case EVENT_FLOOR:
                CheckFloor();
                _platform.Repeat(1s);
                break;
            case EVENT_CHASE:
                if (_phase != PHASE_MIDDLE)
                    if (Unit* victim = me->GetVictim())
                        me->GetMotionMaster()->MoveChase(victim);
                break;
            case EVENT_DECAPITATE_HITS:
                Decapitate();
                break;
            case EVENT_WHIP_LANDS:
                DrawLine();
                break;
            case EVENT_WHIP_LINE:
                CheckLines();
                break;
            case EVENT_WINDS_END:
                SetWind(NoWind);
                break;
            case EVENT_STATIC_SHOCK_HITS:
                DischargeStaticShock();
                break;
            case EVENT_OVERCHARGE_BURSTS:
                StartRings();
                break;
            case EVENT_RINGS:
                CheckRings();
                break;
            case EVENT_BOLTS:
                CheckBolts();
                break;
            case EVENT_HELM_PUSHES:
                PushHelmed();
                break;
            case EVENT_SUPERCHARGE:
                Supercharge();
                break;
            case EVENT_DISC:
                // Keeps the players out of the station.
                if (GameObject* disc = me->SummonGameObject(GO_DISC_COLLISION, PlatformCenter.GetPositionX(),
                    PlatformCenter.GetPositionY(), PlatformCenter.GetPositionZ(), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0))
                    _discGuid = disc->GetGUID();
                break;
            case EVENT_SUPERCHARGE_ENDS:
                EndSupercharge();
                break;
            case EVENT_NEXT_PHASE:
                StartNextPhase();
                break;
            default:
                break;
        }
    }

    // The conduits

    float GetStrength(uint8 quadrant) const
    {
        Conduit const& conduit = _conduits[quadrant];
        return float(conduit.Level) + float(conduit.Charge) / float(FULL_CHARGE);
    }

    static Position GetPillar(uint8 quadrant)
    {
        return PointFrom(PlatformCenter, PillarDistance, Conduits[quadrant].Angle);
    }

    void SetObject(uint32 type, bool on)
    {
        if (GameObject* object = instance->GetGameObject(type))
            object->SetGoState(on ? GO_STATE_ACTIVE : GO_STATE_READY);
    }

    void SetLit(uint8 quadrant, bool on)
    {
        SetObject(Conduits[quadrant].Pillar, on);
        SetObject(Conduits[quadrant].Floor, on);
    }

    void CheckConduit()
    {
        if (_phase == PHASE_MIDDLE || _phase == PHASE_LAST)
            return;

        uint8 reached = NO_QUADRANT;
        for (uint8 i = 0; i < QUADRANT_COUNT; ++i)
        {
            Position const pillar = GetPillar(i);
            if (!_conduits[i].Dark && me->IsWithinDist2d(&pillar, ConduitReach))
                reached = i;
        }

        if (reached != _active)
        {
            LeaveConduit();
            _active = reached;
            if (_active != NO_QUADRANT)
            {
                SetLit(_active, true);
                events.RescheduleEvent(Conduits[_active].Event, 9500ms);
            }
        }

        me->SetPower(POWER_ENERGY, _active != NO_QUADRANT ? _conduits[_active].Charge : 0);
        Unit* victim = me->GetVictim();
        if (victim && IsBot(victim))
        {
            WalkToConduit();
            return;
        }

        if (_active == NO_QUADRANT)
            for (Player* player : GetFighters(me->GetMap(), PlatformCenter, PlatformRadius))
                HoldAura(me, player, SPELL_DISCHARGED_ENERGY, 1200ms);
    }

    void LeaveConduit()
    {
        if (_active == NO_QUADRANT)
            return;

        SetLit(_active, false);
        events.CancelEvent(Conduits[_active].Event);
        _active = NO_QUADRANT;
    }

    void ChargeConduit()
    {
        if (_active == NO_QUADRANT)
            return;

        Conduit& conduit = _conduits[_active];
        conduit.Charge += 2;
        if (conduit.Charge >= FULL_CHARGE)
        {
            conduit.Charge -= FULL_CHARGE;
            conduit.Level = std::min<uint8>(conduit.Level + 1, MAX_CONDUIT_LEVEL);
        }
    }

    // A bot does not pull him anywhere. He goes on just before the conduit gains a level.
    void WalkToConduit()
    {
        if (me->HasUnitState(UNIT_STATE_CASTING)
            || me->GetMotionMaster()->GetCurrentMovementGeneratorType() == POINT_MOTION_TYPE
            || (_active != NO_QUADRANT && _conduits[_active].Charge < FULL_CHARGE - 10))
            return;

        uint8 weakest = NO_QUADRANT;
        for (uint8 i = 0; i < QUADRANT_COUNT; ++i)
            if (i != _active && !_conduits[i].Dark
                && (weakest == NO_QUADRANT || GetStrength(i) < GetStrength(weakest)))
                weakest = i;

        if (weakest != NO_QUADRANT)
            me->GetMotionMaster()->MovePoint(POINT_CONDUIT,
                PointFrom(PlatformCenter, PillarDistance - 21.0f, Conduits[weakest].Angle));
    }

    // His own strikes

    // Up to count fighters who fulfil the condition; if nobody does, anybody but the one who holds him.
    std::vector<Player*> PickFighters(std::size_t count, std::function<bool(Player*)> const& condition)
    {
        std::vector<Player*> const fighters = GetFighters(me->GetMap(), PlatformCenter, PlatformRadius);
        std::vector<Player*> picked;
        for (Player* player : fighters)
            if (condition(player))
                picked.push_back(player);

        if (picked.empty())
            for (Player* player : fighters)
                if (player != me->GetVictim())
                    picked.push_back(player);

        if (picked.empty())
            picked = fighters;

        if (picked.size() > count)
            Acore::Containers::RandomResize(picked, count);

        return picked;
    }

    static bool IsNoTank(Player* player)
    {
        return !IsTank(player);
    }

    Creature* PlaceScenery(Position const& place, uint32 display, Milliseconds time, float scale = 1.0f)
    {
        Creature* scenery = me->SummonCreature(NPC_SCENERY, place,
            time > 0ms ? TEMPSUMMON_TIMED_DESPAWN : TEMPSUMMON_MANUAL_DESPAWN, uint32(time.count()));
        if (!scenery)
            return nullptr;

        MakeProp(scenery);
        scenery->SetDisplayId(display);
        scenery->SetObjectScale(scale);
        return scenery;
    }

    // Less for every yard between them, three quarters at 30 yards.
    void Decapitate()
    {
        Player* player = ObjectAccessor::GetPlayer(*me, _decapitatedGuid);
        _decapitatedGuid.Clear();
        if (!player || !player->IsAlive())
            return;

        float const distance = std::min(me->GetExactDist2d(player), 30.0f);
        int32 const damage = int32(ValueOf(me, SPELL_DECAPITATE_HIT) * (1.0f - distance * 0.025f));
        me->CastCustomSpell(SPELL_DECAPITATE_HIT, SPELLVALUE_BASE_POINT0, SpareBot(player, damage, 60), player, true);
    }

    void Thunderstruck()
    {
        std::vector<Player*> const targets = PickFighters(1, IsAtRange);
        if (targets.empty())
            return;

        DCPandaria::SayIfText(me, TALK_THUNDERSTRUCK);
        DCPandaria::SayIfText(me, TALK_THUNDERSTRUCK_WARNING);
        // The spell takes its place from a unit, a bare place would be dropped for his victim's.
        if (Creature* storm = PlaceScenery(targets.front()->GetPosition(), DISPLAY_STORM, 6s))
            me->CastSpell(storm, SPELL_THUNDERSTRUCK, false);
    }

    void CrashingThunder()
    {
        std::vector<Player*> const targets = PickFighters(3, [this](Player* player)
        {
            return me->IsWithinDist2d(player, 15.0f) && !IsAtRange(player);
        });

        for (Player* player : targets)
        {
            if (!me->IsWithinDist2d(player, 15.0f))
                continue;

            me->CastSpell(player, SPELL_CRASHING_THUNDER, true);
            Position const place = player->GetPosition();
            _puddles.push_back({ place, 45 });
            PlaceScenery(place, DISPLAY_LIGHTNING_CLOUD, 45s);
        }
    }

    void LightningWhip()
    {
        std::vector<Player*> const targets = PickFighters(1, IsAtRange);
        if (targets.empty())
            return;

        DCPandaria::SayIfText(me, TALK_LIGHTNING_WHIP);
        DCPandaria::SayIfText(me, TALK_LIGHTNING_WHIP_WARNING);
        if (!_aim.Start(me, targets.front(), SPELL_LIGHTNING_WHIP))
            return;

        _whip = { me->GetPosition(), me->GetOrientation(), 32 };
        _platform.RescheduleEvent(EVENT_WHIP_LANDS, 4200ms);
    }

    void DrawLine()
    {
        _lines.push_back(_whip);
        for (uint8 i = 0; i < 10; ++i)
        {
            Position const place = PointFrom(_whip.Origin, 5.0f + 8.0f * float(i), _whip.Angle);
            if (place.GetExactDist2d(&PlatformCenter) < PillarDistance)
                PlaceScenery(place, DISPLAY_LIGHTNING_BALL, 16s, 0.5f);
        }

        _platform.RescheduleEvent(EVENT_WHIP_LINE, 500ms);
    }

    // One can jump over it.
    void CheckLines()
    {
        for (Player* player : GetFighters(me->GetMap(), PlatformCenter, PlatformRadius))
            for (Line const& line : _lines)
                if (!player->IsFalling() && IsOnLine(line.Origin, line.Angle, 80.0f, 2.0f, player->GetPosition()))
                {
                    // The spell strikes four times a second.
                    StrikeSparing(me, player, SPELL_LIGHTNING_WHIP_FLOOR, 2, 2.0f);
                    break;
                }

        for (Line& line : _lines)
            --line.Ticks;

        std::erase_if(_lines, [](Line const& line) { return !line.Ticks; });
        if (!_lines.empty())
            _platform.Repeat(500ms);
    }

    uint32 CountSummons(uint32 entry)
    {
        uint32 count = 0;
        summons.DoForAllSummons([&count, entry](WorldObject* summon)
        {
            Creature* creature = summon->ToCreature();
            if (creature && creature->GetEntry() == entry && creature->IsAlive())
                ++count;
        });

        return count;
    }

    void BallLightning()
    {
        uint32 const present = CountSummons(NPC_BALL_LIGHTNING);
        uint32 const most = Is25ManRaid() ? 20 : 10;
        if (present >= most)
            return;

        for (Player* player : PickFighters(std::min<uint32>(Is25ManRaid() ? 8 : 4, most - present), IsAtRange))
            me->CastSpell(player, SPELL_SUMMON_BALL_LIGHTNING, true);
    }

    // What the conduits give him

    void StaticShock()
    {
        uint32 const count = _conduits[QUADRANT_NORTH].Level + (_phase == PHASE_MIDDLE ? 1 : 0);
        for (Player* player : PickFighters(count, IsNoTank))
        {
            // A little less than the spell's own eight seconds: its last tick would strike the player's own raid.
            HoldAura(me, player, SPELL_STATIC_SHOCK, 7800ms);
            _shocked.push_back(player->GetGUID());
        }

        _platform.RescheduleEvent(EVENT_STATIC_SHOCK_HITS, 8s);
    }

    // The players around the marked one share it.
    void DischargeStaticShock()
    {
        GuidVector const shocked = std::move(_shocked);
        _shocked.clear();
        float const strength = float(_conduits[QUADRANT_NORTH].Level);
        for (ObjectGuid const& guid : shocked)
        {
            Player* marked = ObjectAccessor::GetPlayer(*me, guid);
            if (!marked || !marked->IsAlive())
                continue;

            std::vector<Player*> const around = GetFighters(me->GetMap(), marked->GetPosition(), 8.0f);
            for (Player* player : around)
                StrikeSparing(me, player, SPELL_STATIC_SHOCK_HIT, 30, strength / float(around.size()));
        }
    }

    void DiffusionChain()
    {
        _diffusedBots = 0;
        std::vector<Player*> const targets = PickFighters(1, IsAtRange);
        if (!targets.empty())
            me->CastSpell(targets.front(), SPELL_DIFFUSION_CHAIN, true);
    }

    void SummonDiffusedLightning(Unit* target)
    {
        // Bots stand together, so the chain would call one for each of them.
        if (IsBot(target) && ++_diffusedBots > (Is25ManRaid() ? 4 : 2))
            return;

        uint32 const present = CountSummons(NPC_LESSER_DIFFUSED) + CountSummons(NPC_DIFFUSED_LIGHTNING)
            + CountSummons(NPC_GREATER_DIFFUSED);
        if (present >= (Is25ManRaid() ? 20u : 10u))
            return;

        static uint32 const Entries[MAX_CONDUIT_LEVEL] =
            { NPC_LESSER_DIFFUSED, NPC_DIFFUSED_LIGHTNING, NPC_GREATER_DIFFUSED };
        Position const place = target->GetPosition();
        me->SummonCreature(Entries[_conduits[QUADRANT_EAST].Level - 1], place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3000);
    }

    void Overcharge()
    {
        uint32 const count = (Is25ManRaid() ? 1 : 0) + _conduits[QUADRANT_SOUTH].Level
            + (_phase == PHASE_MIDDLE ? 1 : 0);
        for (Player* player : PickFighters(count, IsNoTank))
        {
            me->AddAura(SpellFor(me, SPELL_OVERCHARGED), player);
            _overcharged.push_back(player->GetGUID());
        }

        _platform.RescheduleEvent(EVENT_OVERCHARGE_BURSTS, 6s);
    }

    void StartRings()
    {
        for (ObjectGuid const& guid : _overcharged)
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                if (player->IsAlive())
                    _rings.push_back({ player->GetPosition(), 0.0f });

        _overcharged.clear();
        if (!_rings.empty())
            _platform.RescheduleEvent(EVENT_RINGS, 200ms);
    }

    // The ring runs 35 yards in 2.8 seconds. Six yards around the player are safe.
    void CheckRings()
    {
        int32 const damage = int32(ValueOf(me, SPELL_OVERCHARGED_HIT) * GetStrength(QUADRANT_SOUTH));
        std::vector<Player*> const fighters = GetFighters(me->GetMap(), PlatformCenter, PlatformRadius);
        for (Ring& ring : _rings)
        {
            float const inner = std::max(ring.Radius, 6.0f);
            ring.Radius += 2.5f;
            for (Player* player : fighters)
            {
                float const distance = player->GetExactDist2d(&ring.Center);
                if (distance > inner && distance <= ring.Radius && player->IsAlive())
                    me->CastCustomSpell(SPELL_OVERCHARGED_HIT, SPELLVALUE_BASE_POINT0, SpareBot(player, damage, 15),
                        player, true);
            }
        }

        std::erase_if(_rings, [](Ring const& ring) { return ring.Radius >= 35.0f; });
        if (!_rings.empty())
            _platform.Repeat(200ms);
    }

    void BouncingBolt()
    {
        std::vector<uint8> quadrants;
        for (uint8 i = 0; i < QUADRANT_COUNT; ++i)
            if (!_conduits[i].Dark)
                quadrants.push_back(i);

        if (_phase != PHASE_MIDDLE)
        {
            // Heroic: the western conduit may have burnt out, but he still has its power.
            if (!_conduits[QUADRANT_WEST].Dark)
                quadrants = { QUADRANT_WEST };
            else if (quadrants.size() > 1)
                Acore::Containers::RandomResize(quadrants, 1);
        }

        uint32 const count = (Is25ManRaid() ? 3 : 1) + _conduits[QUADRANT_WEST].Level;
        for (uint8 quadrant : quadrants)
            for (uint32 i = 0; i < count; ++i)
                ThrowBolt(quadrant, 0);
    }

    void ThrowBolt(uint8 quadrant, uint8 bounces)
    {
        if (_bolts.size() >= (Is25ManRaid() ? 24u : 12u))
            return;

        float const spread = _conduits[QUADRANT_WEST].Level > 1 ? 18.0f : 12.0f;
        Position const place = PointFrom(PointFrom(PlatformCenter, QuadrantDistance, Conduits[quadrant].Angle),
            frand(0.0f, spread), frand(0.0f, 2.0f * float(M_PI)));
        _bolts.push_back({ place, 6000, bounces });
        PlaceScenery(place, DISPLAY_RUNE, 6s);

        Position above = place;
        above.m_positionZ += 30.0f;
        if (Creature* ball = PlaceScenery(above, DISPLAY_LIGHTNING_BALL, 6s))
        {
            ball->SetDisableGravity(true);
            ball->GetMotionMaster()->MovePoint(0, place, FORCED_MOVEMENT_NONE, 5.0f, false);
        }

        if (!_platform.HasTimeUntilEvent(EVENT_BOLTS))
            _platform.ScheduleEvent(EVENT_BOLTS, 250ms);
    }

    void CheckBolts()
    {
        std::vector<Bolt> landed;
        for (Bolt& bolt : _bolts)
        {
            bolt.Time -= 250;
            if (bolt.Time <= 0)
                landed.push_back(bolt);
        }

        std::erase_if(_bolts, [](Bolt const& bolt) { return bolt.Time <= 0; });
        for (Bolt const& bolt : landed)
            LandBolt(bolt);

        if (!_bolts.empty())
            _platform.RescheduleEvent(EVENT_BOLTS, 250ms);
    }

    // Whoever stands there shares it. If nobody does, a creature comes out of it and it bounces on.
    void LandBolt(Bolt const& bolt)
    {
        Position const& place = bolt.Place;
        bool const isSoaked = !GetFighters(me->GetMap(), place, 6.0f).empty();
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_BOUNCING_BOLT, true);
        if (isSoaked)
            return;

        if (Player* bot = PickFighter(me->GetMap(), place, 18.0f, IsBot))
        {
            StrikeSparing(me, bot, SPELL_BOUNCING_BOLT, 30, GetStrength(QUADRANT_WEST));
            return;
        }

        if (CountSummons(NPC_UNHARNESSED_POWER) < (Is25ManRaid() ? 12u : 6u))
            me->SummonCreature(NPC_UNHARNESSED_POWER, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3000);

        if (bolt.Bounces < MAX_BOUNCES)
            ThrowBolt(GetQuadrant(place), bolt.Bounces + 1);
    }

    // In the middle

    void GoToTheMiddle()
    {
        ++_charges;
        _phase = PHASE_MIDDLE;
        DCPandaria::SayIfText(me, _charges == 1 ? TALK_FIRST_CHARGE : TALK_SECOND_CHARGE);
        LeaveConduit();
        events.Reset();
        me->SetPower(POWER_ENERGY, 0);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->NearTeleportTo(PlatformCenter.GetPositionX(), PlatformCenter.GetPositionY(),
            PlatformCenter.GetPositionZ() + 0.5f, me->GetOrientation());
        SetObject(DATA_CHARGING_STATION, true);
        _platform.CancelEvent(EVENT_CHASE);
        _platform.RescheduleEvent(EVENT_SUPERCHARGE, 1s);
    }

    void Supercharge()
    {
        DoCastSelf(SPELL_SUPERCHARGE_KNOCK_BACK, true);
        DoCastSelf(SPELL_SUPERCHARGE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        for (uint8 i = 0; i < QUADRANT_COUNT; ++i)
            SetLit(i, true);

        events.ScheduleEvent(EVENT_DIFFUSION_CHAIN, 5800ms);
        events.ScheduleEvent(EVENT_OVERCHARGE, 5900ms);
        events.ScheduleEvent(EVENT_BOUNCING_BOLT, 17500ms);
        events.ScheduleEvent(EVENT_STATIC_SHOCK, 18500ms);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_HELM_OF_COMMAND, 7500ms);

        _platform.RescheduleEvent(EVENT_DISC, 2s);
        _platform.RescheduleEvent(EVENT_SUPERCHARGE_ENDS, 47s);
    }

    void EndSupercharge()
    {
        DCPandaria::SayIfText(me, TALK_SUPERCHARGE_WARNING);
        events.Reset();
        me->InterruptNonMeleeSpells(true);
        me->RemoveAurasDueToSpell(SPELL_SUPERCHARGE);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        SetObject(DATA_CHARGING_STATION, false);
        RemoveDisc();

        uint8 strongest = NO_QUADRANT;
        for (uint8 i = 0; i < QUADRANT_COUNT; ++i)
            if (!_conduits[i].Dark && (strongest == NO_QUADRANT || GetStrength(i) > GetStrength(strongest)))
                strongest = i;

        if (strongest != NO_QUADRANT)
            BurnOut(strongest);

        for (uint8 i = 0; i < QUADRANT_COUNT; ++i)
        {
            Conduit& conduit = _conduits[i];
            conduit.Charge = 0;
            if (!conduit.Dark)
                conduit.Level = std::min<uint8>(conduit.Level + 1, MAX_CONDUIT_LEVEL);

            // The floor of a dark quarter stays as a warning.
            SetObject(Conduits[i].Pillar, false);
            SetObject(Conduits[i].Floor, conduit.Dark);

            // Heroic: he keeps what the dark ones could do.
            if (conduit.Dark && IsHeroic())
                events.ScheduleEvent(Conduits[i].Event, 25s, 55s);
        }

        _platform.RescheduleEvent(EVENT_NEXT_PHASE, 3s);
    }

    void BurnOut(uint8 quadrant)
    {
        _conduits[quadrant].Dark = true;
        if (Creature* conduit = instance->GetCreature(Conduits[quadrant].Conduit))
            DCPandaria::SayIfText(conduit, TALK_CONDUIT_BURNS_OUT);

        Position const middle = PointFrom(PlatformCenter, QuadrantDistance, Conduits[quadrant].Angle);
        for (uint8 i = 0; i < 6; ++i)
            PlaceScenery(PointFrom(middle, 17.0f, float(M_PI) / 3.0f * float(i)), DISPLAY_LIGHTNING_CLOUD, 0ms, 1.5f);
    }

    void StartNextPhase()
    {
        _phase = _charges == 1 ? PHASE_TWO : PHASE_LAST;
        DCPandaria::SayIfText(me, _charges == 1 ? TALK_FIRST_CHARGE_ENDS : TALK_SECOND_CHARGE_ENDS);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
        if (_phase == PHASE_TWO)
        {
            events.ScheduleEvent(EVENT_BALL_LIGHTNING, 14500ms);
            events.ScheduleEvent(EVENT_LIGHTNING_WHIP, 29500ms);
            events.ScheduleEvent(EVENT_FUSION_SLASH, 43500ms);
            return;
        }

        DoCastSelf(SPELL_OVERWHELMING_POWER);
        events.ScheduleEvent(EVENT_GALE_WINDS, 19s);
        events.ScheduleEvent(EVENT_LIGHTNING_WHIP, 20500ms);
        events.ScheduleEvent(EVENT_THUNDERSTRUCK, 35s);
        events.ScheduleEvent(EVENT_BALL_LIGHTNING, 40500ms);
    }

    // Heroic: pushes its victims away from the middle for eight seconds; they have to run against it.
    void HelmOfCommand()
    {
        for (Player* player : PickFighters(Is25ManRaid() ? 2 : 1, IsNoTank))
        {
            if (!IsBot(player))
                me->AddAura(SpellFor(me, SPELL_HELM_OF_COMMAND), player);

            _helmed.push_back(player->GetGUID());
        }

        _helmPushes = 8;
        _platform.RescheduleEvent(EVENT_HELM_PUSHES, 1s);
    }

    void PushHelmed()
    {
        for (ObjectGuid const& guid : _helmed)
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
            {
                if (IsBot(player))
                    StrikeSparing(me, player, SPELL_HELM_OF_COMMAND, 4);
                else if (HasAuraFor(player, SPELL_HELM_OF_COMMAND))
                    player->KnockbackFrom(PlatformCenter.GetPositionX(), PlatformCenter.GetPositionY(), 13.0f, 4.0f);
            }

        if (--_helmPushes)
            _platform.Repeat(1s);
        else
            _helmed.clear();
    }

    // The floor

    void OpenWindow()
    {
        uint8 wind = urand(0, NoWind - 2);
        if (_lastWind != NoWind && wind >= _lastWind)
            ++wind;

        SetWind(wind);
        DCPandaria::SayIfText(me, Winds[wind].Text);
        _platform.RescheduleEvent(EVENT_WINDS_END, 15s);
    }

    void SetWind(uint8 wind)
    {
        if (_wind != NoWind)
        {
            SetObject(Winds[_wind].Window, false);
            SetObject(Winds[_wind].Wind, false);
        }

        _wind = wind;
        if (_wind != NoWind)
        {
            _lastWind = _wind;
            SetObject(Winds[_wind].Window, true);
            SetObject(Winds[_wind].Wind, true);
        }
    }

    void CheckFloor()
    {
        for (Player* player : GetFighters(me->GetMap(), PlatformCenter, PlatformRadius))
        {
            Position const place = player->GetPosition();
            for (Puddle const& puddle : _puddles)
                if (player->IsWithinDist2d(&puddle.Place, 5.0f))
                {
                    StrikeSparing(me, player, SPELL_CRASHING_THUNDER_FLOOR, 2);
                    break;
                }

            if (_conduits[GetQuadrant(place)].Dark && !player->IsWithinDist2d(&PlatformCenter, 12.0f))
                HoldOrSpare(player, SPELL_OVERLOADED_CIRCUITS);

            // From the window to a little beyond the middle.
            if (_wind != NoWind)
            {
                float const angle = Winds[_wind].Angle;
                Position const window = PointFrom(PlatformCenter, 90.0f, angle + float(M_PI));
                if (IsOnLine(window, angle, 100.0f, 35.0f, place))
                {
                    HoldOrSpare(player, SPELL_VIOLENT_GALE_WINDS);
                    if (!IsBot(player) && !player->IsFalling())
                        player->KnockbackFrom(place.GetPositionX() - std::cos(angle),
                            place.GetPositionY() - std::sin(angle), 9.0f, 3.0f);
                }
            }
        }

        for (Puddle& puddle : _puddles)
            --puddle.Seconds;

        std::erase_if(_puddles, [](Puddle const& puddle) { return !puddle.Seconds; });
    }

    // A player gets the aura of the floor as long as he stands there, a bot a small part of the damage.
    void HoldOrSpare(Player* player, uint32 spellId)
    {
        if (IsBot(player))
            StrikeSparing(me, player, spellId, 2);
        else
            HoldAura(me, player, spellId, 1500ms);
    }

    // The end

    void RemoveDisc()
    {
        if (GameObject* disc = ObjectAccessor::GetGameObject(*me, _discGuid))
            disc->DespawnOrUnsummon();

        _discGuid.Clear();
    }

    void ClearLists()
    {
        _puddles.clear();
        _lines.clear();
        _rings.clear();
        _bolts.clear();
        _shocked.clear();
        _overcharged.clear();
        _helmed.clear();
        _decapitatedGuid.Clear();
        _helmPushes = 0;
    }

    void ResetPlatform()
    {
        RemoveDisc();
        SetWind(NoWind);
        SetObject(DATA_CHARGING_STATION, false);
        for (uint8 i = 0; i < QUADRANT_COUNT; ++i)
            SetLit(i, false);

        for (WindPlace const& place : Winds)
        {
            SetObject(place.Window, false);
            SetObject(place.Wind, false);
        }
    }

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_DECAPITATE, SPELL_DECAPITATE_HIT, SPELL_FUSION_SLASH, SPELL_ELECTRICAL_SHOCK,
            SPELL_VIOLENT_GALE_WINDS, SPELL_VIOLENT_GALE_WINDS_STACK, SPELL_DISCHARGED_ENERGY,
            SPELL_DISCHARGED_ENERGY_STACK, SPELL_STATIC_SHOCK, SPELL_OVERCHARGED, SPELL_OVERCHARGED_HIT,
            SPELL_HELM_OF_COMMAND, SPELL_OVERLOADED_CIRCUITS, SPELL_OVERLOADED_CIRCUITS_STACK })
            RemoveAuraFromPlayers(me, spellId);
    }

    EventMap _platform;
    AimedCast _aim;
    std::array<Conduit, QUADRANT_COUNT> _conduits;
    std::vector<Puddle> _puddles;
    std::vector<Line> _lines;
    std::vector<Ring> _rings;
    std::vector<Bolt> _bolts;
    GuidVector _shocked;
    GuidVector _overcharged;
    GuidVector _helmed;
    Line _whip = { };
    ObjectGuid _decapitatedGuid;
    ObjectGuid _discGuid;
    uint32 _introTimer = 0;
    int32 _diffusedBots = 0;
    uint8 _phase = PHASE_ONE;
    uint8 _charges = 0;
    uint8 _active = NO_QUADRANT;
    uint8 _wind = NoWind;
    uint8 _lastWind = NoWind;
    uint8 _helmPushes = 0;
    bool _introDone = false;
};

// What the creatures of the fight have in common: they last as long as it does and never run home.
struct LeiShenCreatureAI : public ScriptedAI
{
    LeiShenCreatureAI(Creature* creature) : ScriptedAI(creature) { }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        Player* target = IsFightOn(me) ? PickFighter(me->GetMap(), PlatformCenter, PlatformRadius) : nullptr;
        if (!target)
        {
            me->DespawnOrUnsummon();
            return;
        }

        DoZoneInCombat();
        if (!me->HasReactState(REACT_PASSIVE))
            AttackStart(target);
    }

protected:
    EventMap _events;
};

struct npc_lei_shen_diffused_lightning : public LeiShenCreatureAI
{
    npc_lei_shen_diffused_lightning(Creature* creature) : LeiShenCreatureAI(creature)
    {
        _events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 3s, 9s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_events.ExecuteEvent() == EVENT_CHAIN_LIGHTNING)
        {
            DoCastVictim(GetChainLightning());
            _events.Repeat(5s, 15s);
        }

        DoMeleeAttackIfReady();
    }

private:
    enum Events
    {
        EVENT_CHAIN_LIGHTNING       = 1
    };

    uint32 GetChainLightning() const
    {
        switch (me->GetEntry())
        {
            case NPC_GREATER_DIFFUSED:
                return SPELL_CHAIN_LIGHTNING_3;
            case NPC_DIFFUSED_LIGHTNING:
                return SPELL_CHAIN_LIGHTNING_2;
            default:
                return SPELL_CHAIN_LIGHTNING_1;
        }
    }
};

struct npc_lei_shen_unharnessed_power : public LeiShenCreatureAI
{
    npc_lei_shen_unharnessed_power(Creature* creature) : LeiShenCreatureAI(creature)
    {
        if (IsHeroic())
            _events.ScheduleEvent(EVENT_AMPLIFIER, 15s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (_events.ExecuteEvent() == EVENT_AMPLIFIER)
        {
            DoCastSelf(SPELL_AMPLIFIER);
            _events.Repeat(15s);
        }

        DoMeleeAttackIfReady();
    }

private:
    enum Events
    {
        EVENT_AMPLIFIER             = 1
    };
};

// Ball Lightning lies where it has landed and jumps at somebody else every few seconds.
struct npc_lei_shen_ball_lightning : public LeiShenCreatureAI
{
    npc_lei_shen_ball_lightning(Creature* creature) : LeiShenCreatureAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        me->SetDisplayId(DISPLAY_LIGHTNING_BALL);
        _events.ScheduleEvent(EVENT_JUMP, 1500ms);
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->DespawnOrUnsummon(1s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!IsFightOn(me))
        {
            me->DespawnOrUnsummon();
            return;
        }

        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_JUMP:
                    Jump();
                    _events.Repeat(4500ms);
                    break;
                case EVENT_LAND:
                    if (Player* target = ObjectAccessor::GetPlayer(*me, _targetGuid))
                        if (target->IsAlive() && me->IsWithinDist2d(target, 5.0f))
                            DoCast(target, SPELL_BALL_LIGHTNING_HIT, true);
                    break;
                default:
                    break;
            }
        }
    }

private:
    enum Events
    {
        EVENT_JUMP                  = 1,
        EVENT_LAND
    };

    void Jump()
    {
        // Not after somebody who falls off the platform.
        Player* target = PickFighter(me->GetMap(), PlatformCenter, PlatformRadius, [](Player* player)
        {
            return !IsTank(player) && player->GetPositionZ() > PlatformCenter.GetPositionZ() - 2.0f;
        });

        if (!target)
            return;

        _targetGuid = target->GetGUID();
        me->GetMotionMaster()->MoveJump(target->GetPosition(), std::max(5.0f, me->GetExactDist2d(target)), 10.0f);
        _events.ScheduleEvent(EVENT_LAND, 1100ms);
    }

    ObjectGuid _targetGuid;
};

// 135096 - Thunderstruck: 2.8 percent less for every yard, 85 percent less from 30 yards on
class spell_lei_shen_thunderstruck : public SpellScript
{
    PrepareSpellScript(spell_lei_shen_thunderstruck);

    void WeakenWithDistance(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        WorldLocation const* place = GetExplTargetDest();
        if (!target || !place)
            return;

        float const distance = target->GetExactDist2d(place);
        float const factor = distance >= 30.0f ? 0.15f : 1.0f - distance * 0.028f;
        SetHitDamage(SpareBot(target, int32(GetHitDamage() * factor)));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_lei_shen_thunderstruck::WeakenWithDistance, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 136850 - Lightning Whip: a line, not a cone
class spell_lei_shen_lightning_whip : public SpellScript
{
    PrepareSpellScript(spell_lei_shen_lightning_whip);

    void KeepLine(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject* target)
        {
            return !IsOnLine(caster->GetPosition(), caster->GetOrientation(), 80.0f, 3.0f, target->GetPosition());
        });
    }

    void Spare(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage()));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_lei_shen_lightning_whip::KeepLine, EFFECT_0,
            TARGET_UNIT_CONE_ENEMY_104);
        OnEffectHitTarget += SpellEffectFn(spell_lei_shen_lightning_whip::Spare, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 136366 - Bouncing Bolt: stronger with its conduit, and shared by those who stand there
class spell_lei_shen_bouncing_bolt : public SpellScript
{
    PrepareSpellScript(spell_lei_shen_bouncing_bolt);

    bool Load() override
    {
        return GetCaster()->IsCreature();
    }

    void CountTargets(std::list<WorldObject*>& targets)
    {
        _count = std::max<uint32>(1, uint32(targets.size()));
    }

    void Share(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        Creature* caster = GetCaster()->ToCreature();
        if (!target || !caster || !caster->IsAIEnabled)
            return;

        float const strength = float(std::max<uint32>(100, caster->AI()->GetData(DATA_BOLT_PERCENT))) / 100.0f;
        SetHitDamage(SpareBot(target, int32(GetHitDamage() * strength / float(_count))));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_lei_shen_bouncing_bolt::CountTargets, EFFECT_0,
            TARGET_UNIT_DEST_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_lei_shen_bouncing_bolt::Share, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }

    uint32 _count = 1;
};

void AddSC_boss_lei_shen_dc()
{
    RegisterToTCreatureAI(boss_lei_shen);
    RegisterToTCreatureAI(npc_lei_shen_diffused_lightning);
    RegisterToTCreatureAI(npc_lei_shen_unharnessed_power);
    RegisterToTCreatureAI(npc_lei_shen_ball_lightning);
    RegisterSpellScript(spell_lei_shen_thunderstruck);
    RegisterSpellScript(spell_lei_shen_lightning_whip);
    RegisterSpellScript(spell_lei_shen_bouncing_bolt);
}
