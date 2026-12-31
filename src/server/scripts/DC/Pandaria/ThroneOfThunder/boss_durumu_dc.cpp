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
 * Throne of Thunder (map 1098): Durumu the Forgotten.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/ThroneOfThunder/boss_durumu.cpp at
 * 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_durumu                        creature 68036
 *   npc_durumu_fog                     creatures 69050, 69051, 69052
 *   npc_durumu_wandering_eye           creature 68024 (heroic)
 *   npc_durumu_ice_wall                creature 69582 (heroic)
 *   spell_durumu_arterial_cut          spell 133768
 *   spell_durumu_force_of_will         spell 136413
 *   spell_durumu_life_drain            spell 133795
 *   spell_durumu_life_drain_hit        spell 133798
 *   spell_durumu_life_drain_heal       spell 133807
 *   spell_durumu_mind_daggers          spell 139107
 *   spell_durumu_dark_parasite         spell 133597 (heroic)
 *   spell_durumu_dark_plague           spell 133598 (heroic)
 *
 * The fight: Durumu floats in the middle of his room and does not move. Three eyes of his fly around him: one throws
 * players back, one drains their life, one leaves pools on the ground.
 *   * Light Spectrum: three more eyes send out a red, a blue and a yellow beam. The players have to stand in all three
 *     and share the damage. The red one follows a player and reveals the crimson fogs; three of them have to die. The
 *     blue one follows a player as well and had better not find the azure fog. The yellow one moves by itself.
 *   * Disintegration Beam: his beam sweeps around the room, and dark fog fills it. Only a winding way in front of the
 *     beam is free of the fog.
 *
 * DC deltas vs LoA:
 *   * The beams, their cones, the fog and the way through it are worked out by this script: there are no area triggers.
 *     The way is a lane that winds between 20 and 42 yards from him; at most seven lights on the ground show it, with a
 *     look of 3.3.5, because MoP shows the fog and not the way.
 *   * The Disintegration Beam does heavy damage instead of killing at once.
 *   * Bots do not run through the maze and do not walk into beams. They lose a small part of their health in the fog.
 *     In the Light Spectrum the ones outside of all beams count for the beam with the fewest players and take their
 *     share of its damage. If a bot has the red beam, the fogs come to it, and nobody else has to look for them.
 *   * Life Drain: from the third hit on the same player on a bot steps into its way by itself, if there is one.
 *   * Lingering Gaze bursts where the marked player is when the mark ends; the missile 133792, which would strike a
 *     second time, is left out. Its pools last 40 seconds and are gone when the maze begins.
 *   * Force of Will pushes about 40 yards, and no bots. Whoever falls through the open grates is set down in the room
 *     again. Bots who are shut out when the fight begins are brought in.
 *   * Heroic: an ice wall also breaks when his beam reaches it, and with bots in the raid as soon as the free way
 *     comes to it. Dark Parasite, which LoA left out, is in. The amber fog shows itself in the yellow beam.
 *   * Icy Grasp has no damage in the data and is left out, as are the achievement fogs.
 */

#include "Containers.h"
#include "Creature.h"
#include "EventMap.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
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
enum DurumuSpells
{
    SPELL_HARD_STARE                = 133765,
    SPELL_SERIOUS_WOUND             = 133767,
    SPELL_ARTERIAL_CUT              = 133768,
    SPELL_GAZE                      = 134029,       // if nobody is in his reach
    SPELL_OBLITERATE                = 137747,       // kills everybody

    // The eyes around him
    SPELL_FORCE_OF_WILL             = 136932,
    SPELL_FORCE_OF_WILL_PUSH        = 136413,
    SPELL_LINGERING_GAZE            = 138467,
    SPELL_LINGERING_GAZE_MARK       = 134626,
    SPELL_LINGERING_GAZE_BURST      = 133793,       // effect 1 = the damage around the spot
    SPELL_LINGERING_GAZE_POOL       = 134044,
    SPELL_LIFE_DRAIN                = 133795,
    SPELL_LIFE_DRAIN_TICKS          = 133796,       // on the eye
    SPELL_LIFE_DRAIN_HIT            = 133798,
    SPELL_LIFE_DRAIN_STUN           = 137727,
    SPELL_LIFE_DRAIN_HEAL           = 133807,

    // Light Spectrum
    SPELL_RED_BEAM_HIT              = 133732,       // effect 0 is shared, effect 1 makes the next hit worse
    SPELL_BLUE_BEAM_HIT             = 133677,
    SPELL_YELLOW_BEAM_HIT           = 133738,
    SPELL_RED_BEAM_ALL              = 133733,       // nobody in the beam
    SPELL_BLUE_BEAM_ALL             = 133678,
    SPELL_YELLOW_BEAM_ALL           = 133739,
    SPELL_RED_BEAM_TRACKING         = 139204,
    SPELL_BLUE_BEAM_TRACKING        = 139202,
    SPELL_CAUSTIC_SPIKE             = 136154,
    SPELL_CRIMSON_BLOOM             = 136122,
    SPELL_FLASH_FREEZE              = 136124,
    SPELL_BURST_OF_AMBER            = 136123,
    SPELL_AMBER_RETALIATION         = 136175,

    // Disintegration Beam
    SPELL_DISINTEGRATION_BEAM       = 133776,       // only its looks
    SPELL_DISINTEGRATION_HIT        = 133778,
    SPELL_EYE_SORE                  = 134755,
    SPELL_MIND_DAGGERS_HIT          = 139107,

    // Heroic
    SPELL_DARK_PARASITE             = 133597,
    SPELL_DARK_PLAGUE               = 133598,
    SPELL_DEVOUR_HIT                = 134010,

    // Only their looks
    SPELL_INFRARED_LIGHT            = 134123,
    SPELL_BLUE_RAYS                 = 134122,
    SPELL_BRIGHT_LIGHT              = 134124,
    SPELL_LOOK_POOL                 = 140506,       // Primordius' Volatile Pool, the same slime as his own
    SPELL_LOOK_SPOTLIGHT            = 25824         // of 3.3.5
};

enum DurumuTexts
{
    TALK_INTRO                      = 0,
    TALK_AGGRO                      = 1,
    TALK_DEATH                      = 2,
    TALK_BERSERK                    = 3,
    TALK_KILL_1                     = 4,
    TALK_KILL_2                     = 5,
    TALK_FORCE_OF_WILL              = 6,
    TALK_SPECTRUM                   = 7,
    TALK_LINGERING_GAZE             = 8,
    TALK_BEAM                       = 9
};

enum DurumuActions
{
    ACTION_FOG_REVEAL               = 100,
    ACTION_FOG_HIDE
};

enum DurumuMisc
{
    BEAM_RED                        = 0,
    BEAM_BLUE,
    BEAM_YELLOW,
    BEAM_COUNT,

    CRIMSON_FOGS                    = 3,
    LIFE_DRAIN_HEAL_FACTOR          = 25,
    LIFE_DRAIN_HEAL_FACTOR_BOT      = 6,            // bots do not step into the beam for each other
    LIFE_DRAIN_PCT_PER_STACK        = 60,
    MAX_WANDERING_EYES              = 6,

    // In steps of half a second
    SPECTRUM_FIRST_HIT              = 20,
    SPECTRUM_DRAWS_FOGS             = 120,          // the fogs come to the red beam if they are not found by then
    SPECTRUM_FOG_PAUSE              = 8,
    MAZE_FIRST_FOG                  = 16
};

Position const Center               = { 5895.83f, 4512.63f, -6.276f, 0.259f };
float const RoomRadius              = 75.0f;
float const FloorRadius             = 61.0f;        // solid ground up to the wall

// Under the two grates lies a pit, 47 yards deep.
float const PitTop                  = -18.0f;
float const PitBottom               = -70.0f;
float const PitRadius               = 110.0f;

// As far out as the ledges behind the grates, where bots may wait when they open
float const LedgeRadius             = 130.0f;

float const PoolRadius              = 5.0f;
float const BeamHalfAngle           = 0.27f;
float const FogHalfAngle            = 0.24f;
float const YellowBeamSpeed         = 0.07f;        // radians per second

struct Beam
{
    uint32 Eye;
    uint32 Fog;
    uint32 Look;
    uint32 Hit;
    uint32 HitAll;
    uint32 Tracking;
};

std::array<Beam, BEAM_COUNT> const Beams =
{{
    { NPC_RED_EYE,    NPC_RED_FOG,    SPELL_INFRARED_LIGHT, SPELL_RED_BEAM_HIT,    SPELL_RED_BEAM_ALL,
        SPELL_RED_BEAM_TRACKING  },
    { NPC_BLUE_EYE,   NPC_BLUE_FOG,   SPELL_BLUE_RAYS,      SPELL_BLUE_BEAM_HIT,   SPELL_BLUE_BEAM_ALL,
        SPELL_BLUE_BEAM_TRACKING },
    { NPC_YELLOW_EYE, NPC_YELLOW_FOG, SPELL_BRIGHT_LIGHT,   SPELL_YELLOW_BEAM_HIT, SPELL_YELLOW_BEAM_ALL, 0 }
}};

// The angle between two directions, 0 to pi.
float GetSpread(float one, float other)
{
    float const turn = Position::NormalizeOrientation(one - other);
    return std::min(turn, 2.0f * float(M_PI) - turn);
}

bool IsInCone(WorldObject const* object, float angle, float halfAngle)
{
    return GetSpread(Center.GetAngle(object), angle) <= halfAngle;
}

float AnyAngle()
{
    return frand(0.0f, 2.0f * float(M_PI));
}

// A beam between two units that is only a picture.
void ShowBeam(Unit* unit, ObjectGuid target, uint32 spellId)
{
    unit->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, target);
    unit->SetUInt32Value(UNIT_CHANNEL_SPELL, spellId);
}

// The way through the dark fog. It lies in front of the sweeping beam and winds towards him and away from him.
class Maze
{
public:
    static constexpr float BeamSpeed      = 0.1244f;    // radians per second; not quite a full turn in his time
    static constexpr float BeamLength     = 45.0f;
    static constexpr uint32 LightCount    = 28;         // the lights stand at the bends of the way

    // The beam starts so that the free way lies in the given direction.
    void Prepare(float direction)
    {
        _isClockwise = roll_chance_i(50);
        _swept = 0.0f;
        _start = direction + (_isClockwise ? 1.0f : -1.0f) * (LaneFrom + LaneTo) / 2.0f;

        float radius = frand(25.0f, 33.0f);
        for (float& bend : _bends)
        {
            bend = radius;
            radius = std::clamp(radius + BendSize * float(irand(-1, 1)), LaneMin, LaneMax);
        }
    }

    void Sweep(float seconds)
    {
        _swept += BeamSpeed * seconds;
    }

    float GetBeam(float secondsAhead = 0.0f) const
    {
        return GetDirection(_swept + BeamSpeed * secondsAhead);
    }

    bool IsSafe(WorldObject const* object) const
    {
        float const lead = GetLead(object);
        return lead >= LaneFrom && lead <= LaneTo
            && std::abs(object->GetExactDist2d(&Center) - GetLane(_swept + lead)) <= LaneHalfWidth;
    }

    bool IsInBeam(WorldObject const* object) const
    {
        float const spread = GetSpread(Center.GetAngle(object), GetBeam());
        return spread < float(M_PI) / 2.0f
            && object->GetExactDist2d(&Center) * std::sin(spread) <= BeamHalfWidth;
    }

    // True once the free way has reached the object's direction.
    bool HasReached(WorldObject const* object) const
    {
        return GetLead(object) <= LaneTo;
    }

    // The middle of the free way
    Position GetRefuge() const
    {
        float const way = _swept + (LaneFrom + LaneTo) / 2.0f;
        return PointFrom(Center, GetLane(way), GetDirection(way));
    }

    bool IsLightDue(uint32 light) const
    {
        return light * StepSize <= _swept + LaneTo + StepSize;
    }

    bool IsLightOver(uint32 light) const
    {
        return light * StepSize < _swept + LaneFrom;
    }

    Position GetLight(uint32 light) const
    {
        return PointFrom(Center, _bends[light], GetDirection(light * StepSize));
    }

private:
    static constexpr float StepSize       = float(M_PI) / 12.0f;
    static constexpr float LaneFrom       = 0.26f;      // in front of the beam
    static constexpr float LaneTo         = 1.40f;
    static constexpr float LaneMin        = 20.0f;      // from Durumu
    static constexpr float LaneMax        = 42.0f;
    static constexpr float LaneHalfWidth  = 7.0f;
    static constexpr float BendSize       = 6.0f;
    static constexpr float BeamHalfWidth  = 2.5f;

    // How far the object is in front of the beam, 0 to 2 pi
    float GetLead(WorldObject const* object) const
    {
        float const turn = Center.GetAngle(object) - GetBeam();
        return Position::NormalizeOrientation(_isClockwise ? -turn : turn);
    }

    float GetDirection(float way) const
    {
        return Position::NormalizeOrientation(_start + (_isClockwise ? -way : way));
    }

    float GetLane(float way) const
    {
        float const step = std::clamp(way / StepSize, 0.0f, float(LightCount - 1));
        uint32 const before = std::min<uint32>(uint32(step), LightCount - 2);
        return _bends[before] + (_bends[before + 1] - _bends[before]) * (step - float(before));
    }

    std::array<float, LightCount> _bends = { };
    float _start = 0.0f;
    float _swept = 0.0f;
    bool _isClockwise = false;
};
}

struct boss_durumu : public BossAI
{
    boss_durumu(Creature* creature) : BossAI(creature, DATA_DURUMU)
    {
        me->SetCombatMovement(false);
    }

    enum Events
    {
        EVENT_HARD_STARE = 1,
        EVENT_GAZE,

        // They go on during a cast
        EVENT_CHECK_ROOM,
        EVENT_CATCH_FALLERS,
        EVENT_BERSERK,
        EVENT_EYES_ROAM,
        EVENT_FORCE_OF_WILL,
        EVENT_FORCE_PUSH,
        EVENT_LINGERING_GAZE,
        EVENT_GAZE_MARK,
        EVENT_GAZE_LAND,
        EVENT_POOLS,
        EVENT_LIFE_DRAIN,
        EVENT_LIFE_DRAIN_END,
        EVENT_SPECTRUM,
        EVENT_SPECTRUM_EYES,
        EVENT_SPECTRUM_STEP,
        EVENT_SPECTRUM_LIMIT,
        EVENT_MAZE,
        EVENT_MAZE_BEAM,
        EVENT_MAZE_STEP,
        EVENT_MAZE_END,
        EVENT_ICE_WALLS,
        EVENT_DARK_PARASITE
    };

    enum Phases
    {
        PHASE_FIGHT,
        PHASE_SPECTRUM,
        PHASE_MAZE
    };

    void Reset() override
    {
        // His spawn lies high above the room.
        me->SetHomePosition(Center);
        if (me->GetExactDist(&Center) > 1.0f)
            me->NearTeleportTo(Center.GetPositionX(), Center.GetPositionY(), Center.GetPositionZ(),
                Center.GetOrientation());

        _Reset();
        Forget();
        ClearPlayers();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_START_INTRO && !me->IsEngaged())
            DCPandaria::SayIfText(me, TALK_INTRO);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        if (!me->IsEngaged())
            return;

        DCPandaria::SayIfText(me, TALK_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        for (uint32 entry : { NPC_MIND_EYE, NPC_HUNGRY_EYE, NPC_APPRAISING_EYE })
            SummonEye(entry, AnyAngle());

        events.ScheduleEvent(EVENT_HARD_STARE, 5s);
        events.ScheduleEvent(EVENT_GAZE, 2s);
        _roomEvents.ScheduleEvent(EVENT_CHECK_ROOM, 2s);
        _roomEvents.ScheduleEvent(EVENT_CATCH_FALLERS, 500ms);
        _roomEvents.ScheduleEvent(EVENT_BERSERK, 10min);
        _roomEvents.ScheduleEvent(EVENT_EYES_ROAM, 2s);
        _roomEvents.ScheduleEvent(EVENT_FORCE_OF_WILL, 32s);
        _roomEvents.ScheduleEvent(EVENT_LINGERING_GAZE, 15s);
        _roomEvents.ScheduleEvent(EVENT_POOLS, 1s);
        _roomEvents.ScheduleEvent(EVENT_SPECTRUM, 40s);
        _roomEvents.ScheduleEvent(EVENT_MAZE, 135s);
        if (IsHeroic())
        {
            _roomEvents.ScheduleEvent(EVENT_ICE_WALLS, 128s);
            _roomEvents.ScheduleEvent(EVENT_DARK_PARASITE, 25s);
        }
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, roll_chance_i(50) ? TALK_KILL_1 : TALK_KILL_2);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DCPandaria::SayIfText(me, TALK_DEATH);
        CatchFallers();
        _JustDied();
        Forget();
        ClearPlayers();
        instance->SetData(DATA_DURUMU_EVENT, DONE);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (_phase == PHASE_SPECTRUM && summon->GetEntry() == NPC_RED_FOG && ++_fogsKilled >= CRIMSON_FOGS)
            EndSpectrum();
    }

    void UpdateAI(uint32 diff) override
    {
        // In the maze the beam gives his direction, not his victim.
        if (_phase == PHASE_MAZE ? !me->IsEngaged() : !UpdateVictim())
            return;

        _roomEvents.Update(diff);
        while (uint32 eventId = _roomEvents.ExecuteEvent())
        {
            ExecuteRoomEvent(eventId);
            if (!me->IsEngaged())
                return;
        }

        if (_phase == PHASE_MAZE)
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_HARD_STARE:
                DoCastVictim(SPELL_HARD_STARE);
                events.Repeat(13s);
                break;
            case EVENT_GAZE:
                if (!IsAnybodyInReach())
                    DoCastSelf(SPELL_GAZE);

                events.Repeat(2s);
                break;
            default:
                break;
        }
    }

    // For the scripts of his spells

    // Whom the life drain hits next: whoever stands closest to the eye in its way to the one it has.
    Player* GetNextDrained(Unit* eye)
    {
        Player* drained = ObjectAccessor::GetPlayer(*me, _drained);
        if (drained && !drained->IsAlive())
            drained = nullptr;

        Player* next = drained;
        for (Player* player : GetFighters(me->GetMap(), Center, RoomRadius))
        {
            if (player == next || (drained && !player->IsInBetween(eye, drained, 3.0f)))
                continue;

            if (!next || player->GetExactDist2dSq(eye) < next->GetExactDist2dSq(eye))
                next = player;
        }

        // Bots do not see to that by themselves.
        if (next && next == drained && GetDrainStacks(next) >= 2)
            if (Player* bot = GetFreshBot(next))
                next = bot;

        if (drained && drained != next)
            drained->RemoveAurasDueToSpell(SPELL_LIFE_DRAIN_STUN);

        _drained.Clear();
        if (next)
            HoldDrained(eye, next);

        return next;
    }

    // Whom it has cannot move. That ends soon after the last hit, whoever it is by then.
    void HoldDrained(Unit* eye, Unit* target)
    {
        _drained = target->GetGUID();
        HoldAura(eye, target, SPELL_LIFE_DRAIN_STUN, 3s);
    }

    static uint32 GetDrainStacks(Unit* target)
    {
        Aura const* aura = GetAuraFor(target, SPELL_LIFE_DRAIN_HIT);
        return aura ? aura->GetStackAmount() : 0;
    }

    void SummonWanderingEye(Unit* host)
    {
        if (GetSummons(NPC_WANDERING_EYE).size() < MAX_WANDERING_EYES)
            me->SummonCreature(NPC_WANDERING_EYE, PointFrom(host->GetPosition(), 3.0f, AnyAngle()),
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3000);
    }

private:
    struct BeamState
    {
        ObjectGuid Eye;
        ObjectGuid Target;
        float Angle = 0.0f;
    };

    void ExecuteRoomEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_CHECK_ROOM:
                if (IsWipe(me->GetMap(), Center, RoomRadius))
                {
                    EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                    return;
                }

                FetchBots();
                _roomEvents.Repeat(2s);
                break;
            case EVENT_CATCH_FALLERS:
                CatchFallers();
                _roomEvents.Repeat(500ms);
                break;
            case EVENT_BERSERK:
            case EVENT_SPECTRUM_LIMIT:
                if (_phase != PHASE_MAZE && DoCastSelf(SPELL_OBLITERATE) == SPELL_CAST_OK)
                    DCPandaria::SayIfText(me, TALK_BERSERK);

                _roomEvents.Repeat(5s);
                break;
            case EVENT_EYES_ROAM:
                for (uint32 entry : { NPC_MIND_EYE, NPC_HUNGRY_EYE, NPC_APPRAISING_EYE })
                    if (Creature* eye = GetEye(entry))
                        if (!eye->HasUnitState(UNIT_STATE_CASTING) && roll_chance_i(50))
                            eye->GetMotionMaster()->MovePoint(0, GetEyePlace(AnyAngle()), FORCED_MOVEMENT_NONE, 0.0f,
                                false);

                _roomEvents.Repeat(4s);
                break;
            case EVENT_FORCE_OF_WILL:
                if (_phase == PHASE_FIGHT)
                {
                    StartForceOfWill();
                    _roomEvents.Repeat(20s);
                }
                else
                    _roomEvents.Repeat(3s, 6s);
                break;
            case EVENT_FORCE_PUSH:
                // The direction stays the one the eye has announced.
                if (Creature* eye = GetEye(NPC_MIND_EYE))
                {
                    FaceNow(eye, _forceAngle);
                    eye->CastSpell(eye->GetPositionX(), eye->GetPositionY(), eye->GetPositionZ(),
                        SPELL_FORCE_OF_WILL_PUSH, true);
                }
                break;
            case EVENT_LINGERING_GAZE:
                if (_phase != PHASE_MAZE)
                {
                    if (Creature* eye = GetEye(NPC_APPRAISING_EYE))
                        eye->CastSpell(eye, SPELL_LINGERING_GAZE, false);

                    DCPandaria::SayIfText(me, TALK_LINGERING_GAZE);
                    _roomEvents.RescheduleEvent(EVENT_GAZE_MARK, IsHeroic() ? 2s : 3s);
                    _roomEvents.Repeat(45s);
                }
                else
                    _roomEvents.Repeat(3s, 6s);
                break;
            case EVENT_GAZE_MARK:
                MarkForGaze();
                break;
            case EVENT_GAZE_LAND:
                LandGaze();
                break;
            case EVENT_POOLS:
                BurnInPools();
                _roomEvents.Repeat(1s);
                break;
            case EVENT_LIFE_DRAIN:
                if (_phase != PHASE_MAZE)
                {
                    StartLifeDrain();
                    _roomEvents.Repeat(45s, 50s);
                }
                else
                    _roomEvents.Repeat(3s, 6s);
                break;
            case EVENT_LIFE_DRAIN_END:
                StopLifeDrain();
                break;
            case EVENT_SPECTRUM:
                StartSpectrum();
                break;
            case EVENT_SPECTRUM_EYES:
                OpenSpectrumEyes();
                break;
            case EVENT_SPECTRUM_STEP:
                _roomEvents.Repeat(500ms);
                StepSpectrum();
                break;
            case EVENT_MAZE:
                if (_phase == PHASE_SPECTRUM)
                    _roomEvents.Repeat(5s);
                else if (me->HasUnitState(UNIT_STATE_CASTING))
                    _roomEvents.Repeat(500ms);
                else
                    StartMaze();
                break;
            case EVENT_MAZE_BEAM:
                _isBeamSweeping = true;
                ShowBeam(me, _beamTarget, SPELL_DISINTEGRATION_BEAM);
                break;
            case EVENT_MAZE_STEP:
                _roomEvents.Repeat(500ms);
                StepMaze();
                break;
            case EVENT_MAZE_END:
                EndMaze();
                break;
            case EVENT_ICE_WALLS:
                for (float angle : { 0.25f, 1.0f, 1.75f })
                    me->SummonCreature(NPC_ICE_WALL, PointFrom(Center, 35.0f, angle * float(M_PI)),
                        TEMPSUMMON_TIMED_DESPAWN, 70000);
                break;
            case EVENT_DARK_PARASITE:
                if (_phase != PHASE_MAZE)
                    InfectPlayers();

                _roomEvents.Repeat(60s);
                break;
            default:
                break;
        }
    }

    // What the script itself remembers of a fight
    void Forget()
    {
        _roomEvents.Reset();
        _phase = PHASE_FIGHT;
        _steps = 0;
        _beams.fill(BeamState());
        _fogsKilled = 0;
        _lights.fill(ObjectGuid::Empty);
        _beamTarget.Clear();
        _isBeamSweeping = false;
        _hadMaze = false;
        _drained.Clear();
        _gazed.clear();
        _pools.clear();
        ShowBeam(me, ObjectGuid::Empty, 0);
    }

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_SERIOUS_WOUND, SPELL_ARTERIAL_CUT, SPELL_RED_BEAM_HIT, SPELL_BLUE_BEAM_HIT,
            SPELL_YELLOW_BEAM_HIT, SPELL_RED_BEAM_TRACKING, SPELL_BLUE_BEAM_TRACKING, SPELL_LIFE_DRAIN_HIT,
            SPELL_LIFE_DRAIN_STUN, SPELL_LINGERING_GAZE_MARK, SPELL_FORCE_OF_WILL, SPELL_EYE_SORE,
            SPELL_DARK_PARASITE, SPELL_DARK_PLAGUE })
            RemoveAuraFromPlayers(me, spellId);
    }

    bool IsAnybodyInReach() const
    {
        for (Player* player : GetFighters(me->GetMap(), Center, RoomRadius))
            if (me->IsWithinMeleeRange(player))
                return true;

        return false;
    }

    std::list<Creature*> GetSummons(uint32 entry) const
    {
        std::list<Creature*> found;
        for (ObjectGuid const& guid : summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->GetEntry() == entry && summon->IsAlive())
                    found.push_back(summon);

        return found;
    }

    // Nobody gets lost

    // On solid ground, and in the maze where the fog is not.
    void BringIn(Player* player)
    {
        Position const spot = _phase == PHASE_MAZE ? _maze.GetRefuge()
            : PointFrom(Center, frand(30.0f, 45.0f), Center.GetAngle(player));
        player->NearTeleportTo(spot.GetPositionX(), spot.GetPositionY(), Center.GetPositionZ() + 0.5f,
            player->GetOrientation());
    }

    // The grates are open as long as he fights. The dead as well: nobody could reach a body down there.
    void CatchFallers()
    {
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsInWorld() && !player->IsGameMaster() && !player->GetMovementMgr().IsBeingTeleported()
                    && player->GetPositionZ() < PitTop && player->GetPositionZ() > PitBottom
                    && player->IsWithinDist2d(&Center, PitRadius))
                    BringIn(player);
    }

    void FetchBots()
    {
        for (Player* player : GetFighters(me->GetMap(), Center, LedgeRadius))
            if (IsBot(player) && !player->GetMovementMgr().IsBeingTeleported()
                && player->GetExactDist2d(&Center) > FloorRadius + 3.0f
                && std::abs(player->GetPositionZ() - Center.GetPositionZ()) < 8.0f)
                BringIn(player);
    }

    // The eyes around him

    static Position GetEyePlace(float angle)
    {
        Position place = PointFrom(Center, 6.0f, angle);
        place.m_positionZ += 7.0f;
        return place;
    }

    Creature* SummonEye(uint32 entry, float angle)
    {
        Creature* eye = me->SummonCreature(entry, GetEyePlace(angle), TEMPSUMMON_MANUAL_DESPAWN);
        if (!eye)
            return nullptr;

        MakeProp(eye);
        // It comes with the mark that no player can hurt it. With that it could hurt no player either.
        eye->RemoveUnitFlag(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        eye->SetDisableGravity(true);
        return eye;
    }

    Creature* GetEye(uint32 entry) const
    {
        std::list<Creature*> const eyes = GetSummons(entry);
        return eyes.empty() ? nullptr : eyes.front();
    }

    void StartForceOfWill()
    {
        Creature* eye = GetEye(NPC_MIND_EYE);
        Player* target = PickFarFighter(me, Center, RoomRadius);
        if (!eye || !target)
            return;

        eye->StopMoving();
        FaceNow(eye, target);
        _forceAngle = eye->GetOrientation();
        eye->CastSpell(target, SPELL_FORCE_OF_WILL, false);
        DCPandaria::SayIfText(me, TALK_FORCE_OF_WILL);
        _roomEvents.RescheduleEvent(EVENT_FORCE_PUSH, 3200ms);
    }

    void MarkForGaze()
    {
        _gazed.clear();
        for (uint32 i = me->GetMap()->Is25ManRaid() ? 5 : 2; i > 0; --i)
            if (Player* target = PickFighter(me->GetMap(), Center, RoomRadius, [this](Player* player)
            {
                return !IsTank(player) && std::find(_gazed.begin(), _gazed.end(), player->GetGUID()) == _gazed.end();
            }))
            {
                _gazed.push_back(target->GetGUID());
                me->AddAura(SPELL_LINGERING_GAZE_MARK, target);
            }

        _roomEvents.RescheduleEvent(EVENT_GAZE_LAND, 3500ms);
    }

    // It hits everybody around the marked players, and a pool stays.
    void LandGaze()
    {
        std::vector<Position> spots;
        for (ObjectGuid const& guid : _gazed)
            if (Player* target = ObjectAccessor::GetPlayer(*me, guid))
                if (target->IsAlive() && target->IsWithinDist2d(&Center, RoomRadius))
                    spots.push_back(target->GetPosition());

        _gazed.clear();
        for (Position const& spot : spots)
        {
            for (Player* player : GetFighters(me->GetMap(), spot, 15.0f))
                StrikeWith(me, player, SPELL_LINGERING_GAZE_BURST, 1.0f, EFFECT_1);

            if (_phase == PHASE_MAZE)
                continue;

            if (Creature* pool = me->SummonCreature(NPC_GENERAL_BUNNY, spot.GetPositionX(), spot.GetPositionY(),
                Center.GetPositionZ(), 0.0f, TEMPSUMMON_TIMED_DESPAWN, 40000))
            {
                MakeProp(pool);
                ShowPool(pool, SPELL_LOOK_POOL, PoolRadius);
                _pools.push_back(pool->GetGUID());
            }
        }
    }

    void BurnInPools()
    {
        std::erase_if(_pools, [this](ObjectGuid const& guid) { return !ObjectAccessor::GetCreature(*me, guid); });
        if (_pools.empty())
            return;

        for (Player* player : GetFighters(me->GetMap(), Center, RoomRadius))
            if (std::any_of(_pools.begin(), _pools.end(), [this, player](ObjectGuid const& guid)
            {
                Creature* pool = ObjectAccessor::GetCreature(*me, guid);
                return pool && player->IsWithinDist2d(pool, PoolRadius);
            }))
                StrikeSparing(me, player, SPELL_LINGERING_GAZE_POOL, 4);
    }

    void DryPools()
    {
        for (ObjectGuid const& guid : _pools)
            if (Creature* pool = ObjectAccessor::GetCreature(*me, guid))
                pool->DespawnOrUnsummon();

        _pools.clear();
    }

    void StartLifeDrain()
    {
        Creature* eye = GetEye(NPC_HUNGRY_EYE);
        Player* target = PickFarFighter(me, Center, RoomRadius);
        if (!eye || !target)
            return;

        eye->StopMoving();
        FaceNow(eye, target);
        if (eye->CastSpell(target, SPELL_LIFE_DRAIN, false) == SPELL_CAST_OK)
            _roomEvents.RescheduleEvent(EVENT_LIFE_DRAIN_END, 18500ms);
    }

    void StopLifeDrain()
    {
        _drained.Clear();
        _roomEvents.CancelEvent(EVENT_LIFE_DRAIN_END);
        if (Creature* eye = GetEye(NPC_HUNGRY_EYE))
        {
            eye->InterruptNonMeleeSpells(true);
            eye->RemoveAurasDueToSpell(SPELL_LIFE_DRAIN_TICKS);
        }

        RemoveAuraFromPlayers(me, SPELL_LIFE_DRAIN_STUN);
        RemoveAuraFromPlayers(me, SPELL_LIFE_DRAIN_HIT);
    }

    Player* GetFreshBot(Player const* drained) const
    {
        Player* fresh = nullptr;
        for (Player* player : GetFighters(me->GetMap(), Center, RoomRadius))
            if (player != drained && IsBot(player) && !IsTank(player)
                && (!fresh || GetDrainStacks(player) < GetDrainStacks(fresh)))
                fresh = player;

        return fresh;
    }

    // Light Spectrum

    void StartSpectrum()
    {
        _phase = PHASE_SPECTRUM;
        _fogsKilled = 0;
        _steps = 0;
        DCPandaria::SayIfText(me, TALK_SPECTRUM);

        // The red ones a third of the room apart, the others in between
        float const start = AnyAngle();
        for (uint32 i = 0; i < CRIMSON_FOGS; ++i)
            SummonFog(NPC_RED_FOG, start + float(i) * 2.0f * float(M_PI) / 3.0f);

        SummonFog(NPC_BLUE_FOG, start + float(M_PI) / 3.0f);
        if (IsHeroic())
        {
            SummonFog(NPC_YELLOW_FOG, start + float(M_PI));
            _roomEvents.RescheduleEvent(EVENT_SPECTRUM_LIMIT, 80s);
        }

        _roomEvents.RescheduleEvent(EVENT_SPECTRUM_EYES, 3s);
    }

    void SummonFog(uint32 entry, float angle)
    {
        me->SummonCreature(entry, PointFrom(Center, frand(28.0f, 50.0f), angle + frand(-0.3f, 0.3f)),
            TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2500);
    }

    void OpenSpectrumEyes()
    {
        for (uint32 i = 0; i < BEAM_COUNT; ++i)
        {
            _beams[i] = BeamState();
            _beams[i].Angle = AnyAngle();
            if (Creature* eye = SummonEye(Beams[i].Eye, float(i) * 2.0f * float(M_PI) / 3.0f))
                _beams[i].Eye = eye->GetGUID();
        }

        _isYellowClockwise = roll_chance_i(50);
        if (Creature* target = SummonBeamTarget(_beams[BEAM_YELLOW].Angle))
            _beams[BEAM_YELLOW].Target = target->GetGUID();

        _roomEvents.RescheduleEvent(EVENT_SPECTRUM_STEP, 500ms);
    }

    static Position GetBeamTargetPlace(float angle)
    {
        Position place = PointFrom(Center, Maze::BeamLength, angle);
        place.m_positionZ += 3.0f;
        return place;
    }

    Creature* SummonBeamTarget(float angle)
    {
        Creature* target = me->SummonCreature(NPC_YELLOW_EYE_MOVER, GetBeamTargetPlace(angle),
            TEMPSUMMON_MANUAL_DESPAWN);
        if (!target)
            return nullptr;

        MakeProp(target);
        target->SetDisableGravity(true);
        return target;
    }

    static void MoveBeamTarget(Creature* target, float angle, float turnSpeed)
    {
        target->GetMotionMaster()->MovePoint(0, GetBeamTargetPlace(angle), FORCED_MOVEMENT_RUN,
            turnSpeed * Maze::BeamLength, false);
    }

    void StepSpectrum()
    {
        ++_steps;
        for (uint32 i = 0; i < BEAM_COUNT; ++i)
        {
            TurnBeam(i);
            SearchFogs(i);
        }

        if (_steps >= SPECTRUM_FIRST_HIT && _steps % 4 == 0)
            StrikeWithBeams();
    }

    void TurnBeam(uint32 index)
    {
        BeamState& beam = _beams[index];
        if (index == BEAM_YELLOW)
        {
            float const turn = 0.5f * YellowBeamSpeed * (_isYellowClockwise ? -1.0f : 1.0f);
            beam.Angle = Position::NormalizeOrientation(beam.Angle + turn);
            if (Creature* target = ObjectAccessor::GetCreature(*me, beam.Target))
                MoveBeamTarget(target, beam.Angle + turn, YellowBeamSpeed);
        }
        else
        {
            Player* target = ObjectAccessor::GetPlayer(*me, beam.Target);
            if (!target || !target->IsAlive() || !target->IsWithinDist2d(&Center, RoomRadius))
            {
                if (target)
                    target->RemoveAurasDueToSpell(Beams[index].Tracking);

                target = PickBeamTarget(index);
                beam.Target = target ? target->GetGUID() : ObjectGuid::Empty;
            }

            if (target)
            {
                HoldAura(me, target, Beams[index].Tracking, 2s);
                beam.Angle = Center.GetAngle(target);
            }
        }

        if (Creature* eye = ObjectAccessor::GetCreature(*me, beam.Eye))
        {
            FaceNow(eye, beam.Angle);
            if (eye->GetGuidValue(UNIT_FIELD_CHANNEL_OBJECT) != beam.Target)
                ShowBeam(eye, beam.Target, beam.Target ? Beams[index].Look : 0);
        }
    }

    // The red one goes to a player who can look for the fogs with it, if there is one.
    Player* PickBeamTarget(uint32 index) const
    {
        ObjectGuid const other = _beams[index == BEAM_RED ? BEAM_BLUE : BEAM_RED].Target;
        auto const isFree = [other](Player* player) { return player->GetGUID() != other && !IsTank(player); };
        if (index == BEAM_RED)
            if (Player* target = PickFighter(me->GetMap(), Center, RoomRadius,
                [&isFree](Player* player) { return isFree(player) && !IsBot(player); }))
                return target;

        if (Player* target = PickFighter(me->GetMap(), Center, RoomRadius, isFree))
            return target;

        return PickFighter(me->GetMap(), Center, RoomRadius);
    }

    void SearchFogs(uint32 index)
    {
        BeamState const& beam = _beams[index];
        Player const* holder = index == BEAM_YELLOW ? nullptr : ObjectAccessor::GetPlayer(*me, beam.Target);
        bool const isHeldByBot = holder && IsBot(holder);

        // A bot cannot know that it should not find this one.
        if (index == BEAM_BLUE && isHeldByBot)
            return;

        std::list<Creature*> const fogs = GetSummons(Beams[index].Fog);
        if (index == BEAM_RED && (isHeldByBot || _steps >= SPECTRUM_DRAWS_FOGS))
        {
            DrawFog(fogs, beam.Angle);
            return;
        }

        for (Creature* fog : fogs)
            SendAction(fog, IsInCone(fog, beam.Angle, FogHalfAngle) ? ACTION_FOG_REVEAL : ACTION_FOG_HIDE);
    }

    // One after the other comes into the red beam and stays in sight from then on.
    void DrawFog(std::list<Creature*> const& fogs, float angle)
    {
        if (fogs.empty() || _steps % SPECTRUM_FOG_PAUSE != 0)
            return;

        for (Creature* fog : fogs)
            if (!fog->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE))
                return;

        Creature* fog = fogs.front();
        Position const place = PointFrom(Center, 25.0f, angle);
        fog->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), angle);
        SendAction(fog, ACTION_FOG_REVEAL);
    }

    // Each beam wants to be shared. If nobody stands in it, it hurts the whole raid.
    void StrikeWithBeams()
    {
        std::array<std::vector<Player*>, BEAM_COUNT> sharers;
        std::vector<Player*> idleBots;
        for (Player* player : GetFighters(me->GetMap(), Center, RoomRadius))
        {
            bool isInBeam = false;
            for (uint32 i = 0; i < BEAM_COUNT; ++i)
                if (IsInCone(player, _beams[i].Angle, BeamHalfAngle))
                {
                    sharers[i].push_back(player);
                    isInBeam = true;
                }

            if (!isInBeam && IsBot(player))
                idleBots.push_back(player);
        }

        for (Player* bot : idleBots)
            std::min_element(sharers.begin(), sharers.end(), [](auto const& left, auto const& right)
            {
                return left.size() < right.size();
            })->push_back(bot);

        for (uint32 i = 0; i < BEAM_COUNT; ++i)
        {
            if (sharers[i].empty())
            {
                DoCastSelf(Beams[i].HitAll, true);
                continue;
            }

            for (Player* player : sharers[i])
            {
                StrikeWith(me, player, Beams[i].Hit, 1.0f / float(sharers[i].size()));
                if (player->IsAlive() && !IsBot(player))
                    if (Aura* aura = me->AddAura(SpellFor(me, Beams[i].Hit), player))
                        aura->SetDuration(7000);
            }
        }
    }

    void EndSpectrum()
    {
        _phase = PHASE_FIGHT;
        _roomEvents.CancelEvent(EVENT_SPECTRUM_EYES);
        _roomEvents.CancelEvent(EVENT_SPECTRUM_STEP);
        _roomEvents.CancelEvent(EVENT_SPECTRUM_LIMIT);
        _beams.fill(BeamState());

        for (uint32 entry : { NPC_RED_EYE, NPC_BLUE_EYE, NPC_YELLOW_EYE, NPC_YELLOW_EYE_MOVER, NPC_BLUE_FOG,
            NPC_YELLOW_FOG })
            summons.DespawnEntry(entry);

        for (uint32 spellId : { SPELL_RED_BEAM_TRACKING, SPELL_BLUE_BEAM_TRACKING, SPELL_RED_BEAM_HIT,
            SPELL_BLUE_BEAM_HIT, SPELL_YELLOW_BEAM_HIT })
            RemoveAuraFromPlayers(me, spellId);
    }

    // Disintegration Beam

    void StartMaze()
    {
        _phase = PHASE_MAZE;
        _steps = 0;
        _isBeamSweeping = false;
        StopLifeDrain();
        DryPools();
        _roomEvents.CancelEvent(EVENT_FORCE_PUSH);
        DCPandaria::SayIfText(me, TALK_BEAM);

        // The way opens where the one who holds him stands, so nobody has far to go.
        _maze.Prepare(me->GetVictim() ? Center.GetAngle(me->GetVictim()) : AnyAngle());
        me->AttackStop();
        me->SetTarget();
        FaceNow(me, _maze.GetBeam());
        if (Creature* target = SummonBeamTarget(_maze.GetBeam()))
            _beamTarget = target->GetGUID();

        ShowLights();
        _roomEvents.RescheduleEvent(EVENT_MAZE_BEAM, 5s);
        _roomEvents.RescheduleEvent(EVENT_MAZE_STEP, 500ms);
        _roomEvents.RescheduleEvent(EVENT_MAZE_END, 47s);
    }

    void StepMaze()
    {
        ++_steps;
        if (_isBeamSweeping)
        {
            _maze.Sweep(0.5f);
            FaceNow(me, _maze.GetBeam());
            if (Creature* target = ObjectAccessor::GetCreature(*me, _beamTarget))
                MoveBeamTarget(target, _maze.GetBeam(0.5f), Maze::BeamSpeed);

            BreakIceWalls();
        }

        ShowLights();
        if (_steps % 4 == 0)
            DoCastSelf(SPELL_MIND_DAGGERS_HIT, true);

        bool const isFogThick = _steps >= MAZE_FIRST_FOG;
        bool const isFullSecond = _steps % 2 == 0;
        for (Player* player : GetFighters(me->GetMap(), Center, RoomRadius))
        {
            if (_isBeamSweeping && _maze.IsInBeam(player) && (isFullSecond || !IsBot(player)))
                StrikeSparing(me, player, SPELL_DISINTEGRATION_HIT, 3);

            if (!player->IsAlive())
                continue;

            if (!isFogThick || _maze.IsSafe(player))
                RemoveAuraFor(player, SPELL_EYE_SORE);
            else if (!IsBot(player))
                HoldAura(me, player, SPELL_EYE_SORE, 1600ms);
            else if (isFullSecond)
                StrikeSparing(me, player, SPELL_EYE_SORE, 2);
        }
    }

    // A new light at the front end of the way, and the last one goes out behind.
    void ShowLights()
    {
        for (uint32 i = 0; i < Maze::LightCount; ++i)
        {
            if (_maze.IsLightOver(i))
                PutOut(_lights[i]);
            else if (!_lights[i] && _maze.IsLightDue(i))
                if (Creature* light = me->SummonCreature(NPC_GENERAL_BUNNY, _maze.GetLight(i),
                    TEMPSUMMON_TIMED_DESPAWN, 60000))
                {
                    MakeProp(light);
                    light->AddAura(SPELL_LOOK_SPOTLIGHT, light);
                    _lights[i] = light->GetGUID();
                }
        }
    }

    void PutOut(ObjectGuid& guid)
    {
        if (!guid)
            return;

        if (Creature* light = ObjectAccessor::GetCreature(*me, guid))
            light->DespawnOrUnsummon();

        guid.Clear();
    }

    void BreakIceWalls()
    {
        std::list<Creature*> const walls = GetSummons(NPC_ICE_WALL);
        if (walls.empty())
            return;

        // Bots do not think of hitting a wall.
        bool const hasBots = PickFighter(me->GetMap(), Center, RoomRadius,
            [](Player* player) { return IsBot(player); }) != nullptr;
        for (Creature* wall : walls)
            if (_maze.IsInBeam(wall) || (hasBots && _maze.HasReached(wall)))
                wall->KillSelf();
    }

    void EndMaze()
    {
        _phase = PHASE_FIGHT;
        _isBeamSweeping = false;
        _roomEvents.CancelEvent(EVENT_MAZE_STEP);
        _roomEvents.CancelEvent(EVENT_MAZE_BEAM);
        ShowBeam(me, ObjectGuid::Empty, 0);
        _beamTarget.Clear();
        for (ObjectGuid& guid : _lights)
            PutOut(guid);

        summons.DespawnEntry(NPC_YELLOW_EYE_MOVER);
        summons.DespawnEntry(NPC_ICE_WALL);
        RemoveAuraFromPlayers(me, SPELL_EYE_SORE);

        events.RescheduleEvent(EVENT_HARD_STARE, 2s);
        events.RescheduleEvent(EVENT_GAZE, 4s);
        _roomEvents.RescheduleEvent(EVENT_SPECTRUM, 40s);
        _roomEvents.RescheduleEvent(EVENT_MAZE, 135s);
        _roomEvents.RescheduleEvent(EVENT_FORCE_OF_WILL, 25s);
        _roomEvents.RescheduleEvent(EVENT_LINGERING_GAZE, 19s);
        if (IsHeroic())
            _roomEvents.RescheduleEvent(EVENT_ICE_WALLS, 128s);

        if (!_hadMaze)
        {
            _hadMaze = true;
            _roomEvents.RescheduleEvent(EVENT_LIFE_DRAIN, 12s);
        }
    }

    // Heroic

    void InfectPlayers()
    {
        for (uint32 i = me->GetMap()->Is25ManRaid() ? 3 : 1; i > 0; --i)
            if (Player* target = PickFighter(me->GetMap(), Center, RoomRadius, [](Player* player)
            {
                return !IsTank(player) && !HasAuraFor(player, SPELL_DARK_PARASITE);
            }))
                DoCast(target, SPELL_DARK_PARASITE, true);
    }

    EventMap _roomEvents;
    Phases _phase = PHASE_FIGHT;
    uint32 _steps = 0;

    std::array<BeamState, BEAM_COUNT> _beams;
    uint32 _fogsKilled = 0;
    bool _isYellowClockwise = false;

    Maze _maze;
    std::array<ObjectGuid, Maze::LightCount> _lights;
    ObjectGuid _beamTarget;
    bool _isBeamSweeping = false;
    bool _hadMaze = false;

    ObjectGuid _drained;
    float _forceAngle = 0.0f;
    std::vector<ObjectGuid> _gazed;
    std::vector<ObjectGuid> _pools;
};

namespace
{
// His script, as long as he fights
boss_durumu* GetDurumu(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    Creature* durumu = instance ? instance->GetCreature(DATA_DURUMU) : nullptr;
    return durumu && durumu->IsEngaged() ? CAST_AI(boss_durumu, durumu->AI()) : nullptr;
}
}

// 69050, 69051, 69052 - out of sight until its beam finds it
struct npc_durumu_fog : public ScriptedAI
{
    npc_durumu_fog(Creature* creature) : ScriptedAI(creature) { }

    enum Events
    {
        EVENT_SPIKE = 1,
        EVENT_VANISH
    };

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetVisible(false);
    }

    // Durumu clears it away.
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        if (action == ACTION_FOG_REVEAL && !_isRevealed)
        {
            _isRevealed = true;
            _events.Reset();
            me->SetVisible(true);
            me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
            DoZoneInCombat();
            if (me->GetEntry() == NPC_RED_FOG)
                _events.ScheduleEvent(EVENT_SPIKE, 500ms);
        }
        else if (action == ACTION_FOG_HIDE && _isRevealed)
        {
            _isRevealed = false;
            _events.Reset();
            me->InterruptNonMeleeSpells(true);
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
            Burst();
            // The burst has to be seen.
            _events.ScheduleEvent(EVENT_VANISH, 1500ms);
        }
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (me->GetEntry() != NPC_YELLOW_FOG)
            return;

        while (_nextRetaliation > 0 && me->HealthBelowPctDamaged(_nextRetaliation, damage))
        {
            _nextRetaliation -= 10;
            DoCastSelf(SPELL_AMBER_RETALIATION, true);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (me->GetEntry() == NPC_BLUE_FOG)
            Burst();
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (_events.ExecuteEvent())
        {
            case EVENT_SPIKE:
                DoCastSelf(SPELL_CAUSTIC_SPIKE);
                _events.Repeat(2500ms);
                break;
            case EVENT_VANISH:
                me->SetVisible(false);
                break;
            default:
                break;
        }
    }

private:
    void Burst()
    {
        switch (me->GetEntry())
        {
            case NPC_RED_FOG:
                DoCastSelf(SPELL_CRIMSON_BLOOM, true);
                break;
            case NPC_BLUE_FOG:
                DoCastSelf(SPELL_FLASH_FREEZE, true);
                break;
            case NPC_YELLOW_FOG:
                // Bots alone would not know that it is urgent.
                if (HasHuman(me->GetMap(), Center, RoomRadius))
                    DoCastSelf(SPELL_BURST_OF_AMBER, true);
                break;
            default:
                break;
        }
    }

    EventMap _events;
    bool _isRevealed = false;
    int32 _nextRetaliation = 90;
};

// 68024 - what crawls out of somebody who has the plague
struct npc_durumu_wandering_eye : public ScriptedAI
{
    npc_durumu_wandering_eye(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        DoZoneInCombat();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_devourTimer <= diff)
        {
            _devourTimer = 2000;
            if (me->IsWithinMeleeRange(me->GetVictim()))
                StrikeWith(me, me->GetVictim(), SPELL_DEVOUR_HIT);

            // It may have been the last blow.
            if (!me->GetVictim())
                return;
        }
        else
            _devourTimer -= diff;

        DoMeleeAttackIfReady();
    }

private:
    uint32 _devourTimer = 2000;
};

// 69582 - the creature is what one hits, the gameobject the wall one sees and cannot walk through
struct npc_durumu_ice_wall : public ScriptedAI
{
    npc_durumu_ice_wall(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        // It is 66 yards long.
        me->SetFloatValue(UNIT_FIELD_COMBATREACH, 25.0f);
        // The object goes with its creature, if that does not die before.
        float const angle = me->GetOrientation();
        if (GameObject* wall = me->SummonGameObject(GO_ICE_WALL, me->GetPositionX(), me->GetPositionY(),
            me->GetPositionZ(), angle, 0.0f, 0.0f, std::sin(angle / 2.0f), std::cos(angle / 2.0f), 0))
            _wall = wall->GetGUID();

        DoZoneInCombat();
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 /*diff*/) override { }

    void JustDied(Unit* /*killer*/) override
    {
        if (GameObject* wall = ObjectAccessor::GetGameObject(*me, _wall))
            wall->Delete();

        me->DespawnOrUnsummon(1s);
    }

private:
    ObjectGuid _wall;
};

// 133768 - Arterial Cut: bleeds until the wounded one is back at full health. Healer bots stop at 85 %.
class spell_durumu_arterial_cut : public AuraScript
{
    PrepareAuraScript(spell_durumu_arterial_cut);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* target = GetTarget();
        if (!target->IsFullHealth() && !(IsBot(target) && target->GetHealthPct() >= 85.0f))
            return;

        PreventDefaultAction();
        Remove();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_durumu_arterial_cut::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};

// 136413 - Force of Will, the push: a narrower cone, not as far as in MoP, and no bots
class spell_durumu_force_of_will : public SpellScript
{
    PrepareSpellScript(spell_durumu_force_of_will);

    void KeepTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject* target)
        {
            return !target->IsPlayer() || IsBot(target->ToPlayer()) || !caster->HasInArc(float(M_PI) / 3.0f, target);
        });
    }

    void HandlePush(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        if (Player* player = GetHitPlayer())
            player->KnockbackFrom(GetCaster()->GetPositionX(), GetCaster()->GetPositionY(), 35.0f, 12.0f);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_durumu_force_of_will::KeepTargets, EFFECT_0,
            TARGET_UNIT_CONE_ENEMY_104);
        OnEffectHitTarget += SpellEffectFn(spell_durumu_force_of_will::HandlePush, EFFECT_0,
            SPELL_EFFECT_KNOCK_BACK_DEST);
    }
};

// 133795 - Life Drain: holds its target from the first moment on
class spell_durumu_life_drain : public SpellScript
{
    PrepareSpellScript(spell_durumu_life_drain);

    void HandleHit(SpellEffIndex /*effIndex*/)
    {
        if (boss_durumu* durumu = GetDurumu(GetCaster()))
            if (Player* target = GetHitPlayer())
                durumu->HoldDrained(GetCaster(), target);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_durumu_life_drain::HandleHit, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 133798 - Life Drain, each hit: one player, more for each time he had it before, and Durumu gets it back many times
class spell_durumu_life_drain_hit : public SpellScript
{
    PrepareSpellScript(spell_durumu_life_drain_hit);

    void KeepOne(std::list<WorldObject*>& targets)
    {
        // Both effects ask, and both have to hit the same one.
        if (!_isChosen)
        {
            _isChosen = true;
            if (boss_durumu* durumu = GetDurumu(GetCaster()))
                _chosen = durumu->GetNextDrained(GetCaster());
        }

        targets.clear();
        if (_chosen)
            targets.push_back(_chosen);
    }

    void HandleDamage(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        boss_durumu* durumu = GetDurumu(GetCaster());
        if (!target || !durumu)
            return;

        // This hit is counted already.
        uint32 const before = std::max<uint32>(boss_durumu::GetDrainStacks(target), 1) - 1;
        int32 damage = GetHitDamage();
        damage += CalculatePct(damage, int32(before * LIFE_DRAIN_PCT_PER_STACK));
        damage = SpareBot(target, damage, 10);
        SetHitDamage(damage);

        int32 const factor = IsBot(target) ? LIFE_DRAIN_HEAL_FACTOR_BOT : LIFE_DRAIN_HEAL_FACTOR;
        durumu->me->CastCustomSpell(SPELL_LIFE_DRAIN_HEAL, SPELLVALUE_BASE_POINT0, damage * factor, durumu->me, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_durumu_life_drain_hit::KeepOne, EFFECT_0,
            TARGET_UNIT_CONE_ENEMY_104);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_durumu_life_drain_hit::KeepOne, EFFECT_1,
            TARGET_UNIT_CONE_ENEMY_104);
        OnEffectHitTarget += SpellEffectFn(spell_durumu_life_drain_hit::HandleDamage, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }

private:
    Player* _chosen = nullptr;      // only while the targets are chosen
    bool _isChosen = false;
};

// 133807 - Life Drain, the heal: Durumu alone
class spell_durumu_life_drain_heal : public SpellScript
{
    PrepareSpellScript(spell_durumu_life_drain_heal);

    void KeepDurumu(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target) { return target->GetEntry() != NPC_DURUMU; });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_durumu_life_drain_heal::KeepDurumu, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// 139107 - Mind Daggers: one player, three of 25
class spell_durumu_mind_daggers : public SpellScript
{
    PrepareSpellScript(spell_durumu_mind_daggers);

    void KeepSome(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });
        Acore::Containers::RandomResize(targets, GetCaster()->GetMap()->Is25ManRaid() ? 3 : 1);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_durumu_mind_daggers::KeepSome, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// 133597 - Dark Parasite: who dispels it gets the plague for the time that was left
class spell_durumu_dark_parasite : public AuraScript
{
    PrepareAuraScript(spell_durumu_dark_parasite);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_ENEMY_SPELL || GetDuration() <= 0
            || !GetDurumu(GetTarget()))
            return;

        int32 const left = GetDuration();
        if (Aura* plague = GetTarget()->AddAura(SPELL_DARK_PLAGUE, GetTarget()))
            plague->SetDuration(left);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_durumu_dark_parasite::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 133598 - Dark Plague: an eye crawls out of its victim with every tick, out of a bot with every second one
class spell_durumu_dark_plague : public AuraScript
{
    PrepareAuraScript(spell_durumu_dark_plague);

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        PreventDefaultAction();
        if (IsBot(GetTarget()) && aurEff->GetTickNumber() % 2 == 0)
            return;

        if (boss_durumu* durumu = GetDurumu(GetTarget()))
            durumu->SummonWanderingEye(GetTarget());
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_durumu_dark_plague::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

void AddSC_boss_durumu_dc()
{
    RegisterToTCreatureAI(boss_durumu);
    RegisterToTCreatureAI(npc_durumu_fog);
    RegisterToTCreatureAI(npc_durumu_wandering_eye);
    RegisterToTCreatureAI(npc_durumu_ice_wall);
    RegisterSpellScript(spell_durumu_arterial_cut);
    RegisterSpellScript(spell_durumu_force_of_will);
    RegisterSpellScript(spell_durumu_life_drain);
    RegisterSpellScript(spell_durumu_life_drain_hit);
    RegisterSpellScript(spell_durumu_life_drain_heal);
    RegisterSpellScript(spell_durumu_mind_daggers);
    RegisterSpellScript(spell_durumu_dark_parasite);
    RegisterSpellScript(spell_durumu_dark_plague);
}
