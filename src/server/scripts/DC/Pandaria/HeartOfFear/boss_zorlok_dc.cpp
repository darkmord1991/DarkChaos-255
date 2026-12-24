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
 * Heart of Fear (map 1009): Imperial Vizier Zor'lok.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/HeartOfFear/boss_zorlok.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_zorlok                        creature 62980
 *   npc_zorlok_echo_of_power           creatures 65173, 65174
 *   npc_sonic_ring                     creatures 62689, 63836
 *   npc_zorlok_noise_zone              creature 62746
 *   spell_force_verve                  spell 122718
 *   spell_sonic_ring                   spells 122336, 124673
 *   spell_zorlok_exhale                spell 122761
 *   spell_zorlok_convert               spell 122740
 *
 * The fight: he hovers from place to place over the oratium while the raid clears it, then he fights on its three
 * platforms (Force and Verve, Attenuation, Convert), 20 % of his health on each, with a cloud of pheromones on the
 * floor between them. At 40 % he breathes the cloud in and fights in the middle with all three abilities. Inhale makes
 * the next Exhale stronger; it hits the first player between him and its target. In heroic mode an echo of his voice
 * stays on the first two platforms and a third one rises at 20 %.
 *
 * DC deltas vs LoA:
 *   * The cloud (area trigger 363) and the noise cancelling zones (351, 428 to 431) are worked out here: the cloud by
 *     the height of the players, the zones by a creature that gives the aura to the nearest 3 (25 players: 9).
 *   * Four discs every second that live eight seconds. LoA sent five every 0.8 seconds that lived for ten.
 *   * Playerbots: they count as standing in a noise cancelling zone, a disc takes 15 % of their health at most, and
 *     who is left behind on the floor or in the hall is set down beside the boss.
 *   * Convert ends at half health as before and after 30 seconds at the latest (12 for a bot or if only bots
 *     fight), because bots do not raise a hand against a converted friend. LoA's lasted for ever and killed the
 *     converted when the fight was lost; here they are freed.
 *   * The Song of the Empress rises when nobody at all is in his reach for four seconds (LoA: when his victim is not),
 *     twelve after a landing.
 *   * He inhales and exhales in the last phase as well; LoA cancelled that and never took it up again.
 *   * The walls of the last phase are the spawned doors, not summoned ones. Players outside are set down inside.
 *   * The channel 124018 marks every unit of the map; he takes its gain (123833) when he lands in the middle.
 *   * MoP's 4th and 5th effect of Convert (size, health) are not there. No zealous bugs (achievement).
 */

#include "Creature.h"
#include "EventMap.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "heart_of_fear_dc.h"
#include <array>
#include <list>
#include <unordered_map>
#include <vector>

using namespace HeartOfFear;

namespace
{
enum ZorlokSpells
{
    SPELL_ATTENUATION               = 122440,
    SPELL_SONIC_RING_VISUAL         = 122334,
    SPELL_SONIC_PULSE_VISUAL        = 124668,
    SPELL_FORCE_AND_VERVE           = 122713,
    SPELL_NOISE_CANCELLING          = 122706,
    SPELL_CONVERT                   = 122740,
    SPELL_INHALE                    = 122852,
    SPELL_EXHALE                    = 122761,
    SPELL_EXHALE_DAMAGE             = 122760,
    SPELL_SONG_OF_THE_EMPRESS       = 132236,
    SPELL_PHEROMONES_OF_ZEAL        = 123812,
    SPELL_PHEROMONES_BUFF           = 123833,
    SPELL_ECHO_OF_ZORLOK            = 127496,

    // Stock pictures
    SPELL_CLOUD_VISUAL              = 54942,        // Cosmetic Orange Cloud
    SPELL_ZONE_VISUAL               = 72628         // Anti-Magic Zone (Small)
};

enum ZorlokEvents
{
    // The names of the platforms
    EVENT_FORCE_AND_VERVE           = 1,
    EVENT_ATTENUATION,
    EVENT_CONVERT,

    EVENT_CAST_FORCE_AND_VERVE,
    EVENT_INHALE,

    // They run on while he casts and flies
    EVENT_CHECK_ROOM,
    EVENT_LAND_IN_THE_MIDDLE,
    EVENT_ARRIVE,
    EVENT_BRING_BOTS,
    EVENT_BERSERK
};

enum ZorlokTexts
{
    TALK_AGGRO                      = 1,
    TALK_DEATH                      = 2,
    TALK_ORATIUM_FIRST              = 3,            // 3 to 6, one at each place
    TALK_PLATFORM                   = 9,
    TALK_MIDDLE                     = 10,
    TALK_SLAY_FIRST                 = 18,           // 18, 19
    TALK_EXHALE                     = 20,
    TALK_INHALE                     = 21,
    TALK_CONVERT                    = 22,
    TALK_ECHO                       = 23,
    TALK_FLY_EMOTE                  = 24,
    TALK_INHALE_ZEAL_EMOTE          = 25,
    TALK_INHALE_EMOTE               = 26,
    TALK_CONVERT_EMOTE              = 27,
    TALK_FORCE_AND_VERVE_EMOTE      = 28
};

enum ZorlokMisc
{
    POINT_HALL                      = 1,
    POINT_PLATFORM,
    POINT_MIDDLE,
    POINT_GROUND
};

Position const OratiumCenter = { -2275.27f, 258.48f, 406.38f, 0.0f };
Position const OratiumAir = { -2274.80f, 259.19f, 420.0f, 0.318f };
Position const OratiumGround = { -2274.80f, 259.19f, 406.5f, 0.318f };
float const OratiumRadius = 95.0f;
// Below this height one stands on the floor of the oratium, above it on a platform or a gallery.
float const FloorZ = 408.5f;
float const FlightSpeed = 20.0f;
// The noise cancelling zones
float const ZoneRadius = 4.5f;
uint32 const ZoneSeconds = 16;

// Where he hovers while the raid clears the oratium. The first is his spawn point.
std::array<Position, 5> const HallPlaces =
{{
    { -2262.33f, 308.20f, 432.31f, 1.31f },
    { -2238.86f, 222.48f, 427.52f, 2.37f },
    { -2315.28f, 298.20f, 427.52f, 5.50f },
    { -2276.06f, 259.36f, 427.52f, 3.96f },
    { -2300.39f, 233.56f, 427.52f, 0.78f }
}};

struct ZorlokPlatform
{
    Position Place;
    uint32 Ability;
    uint32 Echo;
};

// In the order of the heroic fight
std::array<ZorlokPlatform, 3> const Platforms =
{{
    { { -2317.21f, 300.67f, 409.98f, 5.50f }, EVENT_FORCE_AND_VERVE, NPC_ECHO_OF_FORCE_AND_VERVE },
    { { -2234.36f, 216.88f, 409.98f, 2.36f }, EVENT_ATTENUATION,     NPC_ECHO_OF_ATTENUATION     },
    { { -2315.77f, 218.20f, 409.98f, 0.78f }, EVENT_CONVERT,         0                           }
}};

std::array<uint32, 8> const Wardens =
{
    NPC_SRATHIK_SHIELD_MASTER, NPC_ZARTHIK_ZEALOT, NPC_SETTHIK_FANATIC, NPC_ENSLAVED_BONESMASHER,
    NPC_KORTHIK_EXTREMIST, NPC_ZARTHIK_SUPPLICANT, NPC_ZARTHIK_SUPPLICANT_2, NPC_ZARTHIK_SUPPLICANT_3
};

// The discs of Attenuation, for the boss and for his echo.
class SonicStorm
{
public:
    void Update(Creature* caster, uint32 diff)
    {
        if (!caster->HasAura(SPELL_ATTENUATION))
        {
            _running = false;
            return;
        }

        if (!_running)
        {
            _running = true;
            _clockwise = !_clockwise;
            _angle = DCPandariaHOF::RandomAngle();
            _pulseAngle = _angle;
            _ringTimer = 0;
            _pulseTimer = 700;
        }

        float const turn = (_clockwise ? -1.0f : 1.0f) * float(M_PI);
        if (_ringTimer <= diff)
        {
            _ringTimer += 1 * IN_MILLISECONDS;
            for (uint8 i = 0; i < 4; ++i)
                Send(caster, NPC_SONIC_RING, _angle + i * float(M_PI) / 2.0f);

            _angle += turn / 8.0f;
        }
        _ringTimer -= std::min(_ringTimer, diff);

        if (!caster->GetMap()->IsHeroic())
            return;

        if (_pulseTimer <= diff)
        {
            _pulseTimer += 1400;
            Send(caster, NPC_SONIC_PULSE, _pulseAngle);
            Send(caster, NPC_SONIC_PULSE, _pulseAngle + float(M_PI));
            _pulseAngle += turn / 6.0f;
        }
        _pulseTimer -= std::min(_pulseTimer, diff);
    }

private:
    static void Send(Creature* caster, uint32 entry, float angle)
    {
        caster->SummonCreature(entry, DCPandariaHOF::PointFrom(*caster, 2.0f, Position::NormalizeOrientation(angle)),
            TEMPSUMMON_TIMED_DESPAWN, 8 * IN_MILLISECONDS);
    }

    bool _running = false;
    bool _clockwise = false;
    float _angle = 0.0f;
    float _pulseAngle = 0.0f;
    uint32 _ringTimer = 0;
    uint32 _pulseTimer = 0;
};

// One zone at his feet, the others around him.
void MakeNoiseZones(Creature* caster, uint8 count)
{
    float const start = DCPandariaHOF::RandomAngle();
    for (uint8 i = 0; i < count; ++i)
    {
        Position const place = i
            ? DCPandariaHOF::PointFrom(*caster, frand(8.0f, 9.5f), start + i * 2.0f * float(M_PI) / (count - 1))
            : DCPandariaHOF::PointFrom(*caster, 3.0f, start);
        caster->SummonCreature(NPC_NOISE_ZONE, place, TEMPSUMMON_TIMED_DESPAWN, ZoneSeconds * IN_MILLISECONDS);
    }
}

// Somebody he can strike, whether it is the one he looks at or not.
bool HasPlayerInReach(Creature* creature)
{
    for (Player* player : DCPandariaHOF::GetFighters(creature->GetMap(), *creature, 15.0f))
        if (!player->IsCharmed() && creature->IsWithinMeleeRange(player))
            return true;

    return false;
}
}

// 62980 - Imperial Vizier Zor'lok
struct boss_zorlok : public DCPandariaHOF::HOFBossAI
{
    enum ZorlokState
    {
        STATE_HALL,                                 // he hovers over the wardens
        STATE_WAITING,                              // they are dead, he can be attacked
        STATE_FLYING,
        STATE_FIGHTING
    };

    boss_zorlok(Creature* creature) : HOFBossAI(creature, DATA_ZORLOK, OratiumCenter, OratiumRadius)
    {
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        _Reset();
        _roomEvents.Reset();
        _secondsInCloud.clear();
        _platform = nullptr;
        _platformsDone = 0;
        _places.clear();
        _exhaleTarget.Clear();
        _lastEcho = false;
        _leaves = false;
        _arrived = false;
        _loneTime = 0;
        _lastAbility = 0;
        _abilityCount = 0;
        SetInAir(true);
        ClearRoom();
        ShowFrame(false);

        if (_state == STATE_HALL)
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        }
        else
            WaitForRaid();
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        if (!me->IsEngaged())
            return;

        ShowFrame(true);
        DCPandaria::SayIfText(me, TALK_AGGRO);
        SetCloud(true);
        for (ZorlokPlatform const& platform : Platforms)
            _places.push_back(&platform);

        _roomEvents.ScheduleEvent(EVENT_CHECK_ROOM, 1s);
        _roomEvents.ScheduleEvent(EVENT_BERSERK, 10min);
        FlyToNextPlatform();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // He flies home, whether he has been on the ground or not.
        SetInAir(true);
        _state = STATE_WAITING;
        HOFBossAI::EnterEvadeMode(why);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, TALK_SLAY_FIRST + urand(0, 1));
    }

    void JustDied(Unit* /*killer*/) override
    {
        DCPandaria::SayIfText(me, TALK_DEATH);
        _JustDied();
        _roomEvents.Reset();
        SetInAir(false);
        ClearRoom();
        ShowFrame(false);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        BossAI::DamageTaken(attacker, damage, type, school);

        if (!me->IsEngaged() || damage >= me->GetHealth())
            return;

        if (_platform && me->HealthBelowPctDamaged(100 - 20 * _platformsDone, damage))
            _leaves = true;

        if (!_lastEcho && IsHeroic() && me->HealthBelowPctDamaged(20, damage))
            _lastEcho = true;
    }

    ObjectGuid GetGUID(int32 /*id*/) const override
    {
        return _exhaleTarget;
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == _point)
            _arrived = true;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_state == STATE_HALL)
        {
            UpdateHall(diff);
            return;
        }

        if (_state == STATE_WAITING && !me->IsEngaged())
        {
            UpdateWaiting(diff);
            return;
        }

        if (!UpdateVictim())
            return;

        if (IsAbandoned(diff))
        {
            EndFight();
            return;
        }

        UpdateFlight(diff);
        _roomEvents.Update(diff);
        while (uint32 eventId = _roomEvents.ExecuteEvent())
            ExecuteRoomEvent(eventId);

        _storm.Update(me, diff);
        if (_state != STATE_FIGHTING)
            return;

        UpdateSong(diff);
        if (_beam.IsRunning(me))
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
        {
            // The song has no end of its own.
            if (_leaves && me->HasAura(SPELL_SONG_OF_THE_EMPRESS))
                LeavePlatform();

            return;
        }

        if (_leaves)
        {
            LeavePlatform();
            return;
        }

        if (_lastEcho && !_lastEchoSent)
        {
            _lastEchoSent = true;
            SummonEcho(NPC_ECHO_OF_ATTENUATION, DCPandariaHOF::PointFrom(OratiumGround, 15.0f,
                DCPandariaHOF::RandomAngle()), true);
        }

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
            case EVENT_FORCE_AND_VERVE:
                MakeNoiseZones(me, IsHeroic() ? 4 : 3);
                events.ScheduleEvent(EVENT_CAST_FORCE_AND_VERVE, 2s);
                break;
            case EVENT_CAST_FORCE_AND_VERVE:
                DCPandaria::SayIfText(me, TALK_FORCE_AND_VERVE_EMOTE);
                DoCastSelf(SPELL_FORCE_AND_VERVE);
                ScheduleAbility(38s);
                break;
            case EVENT_ATTENUATION:
                DoCastSelf(SPELL_ATTENUATION);
                ScheduleAbility(40s);
                break;
            case EVENT_CONVERT:
                DCPandaria::SayIfText(me, TALK_CONVERT);
                DCPandaria::SayIfText(me, TALK_CONVERT_EMOTE);
                DoCastSelf(SPELL_CONVERT);
                ScheduleAbility(40s);
                break;
            case EVENT_INHALE:
                InhaleOrExhale();
                break;
            default:
                break;
        }
    }

private:
    // Before the fight

    void UpdateHall(uint32 diff)
    {
        _hallTimer += diff;
        if (_flying)
        {
            if (!_arrived && _hallTimer < 15 * IN_MILLISECONDS)
                return;

            _flying = false;
            ArriveInHall();
            return;
        }

        if (_hallTimer < 2 * IN_MILLISECONDS)
            return;

        _hallTimer = 0;
        if (instance && instance->GetData(DATA_ZORLOK_EVENT) == DONE)
        {
            // Everything before the fight has happened in an earlier session.
            _place = HallPlaces.size() - 1;
            Position const& last = HallPlaces[_place];
            me->NearTeleportTo(last.GetPositionX(), last.GetPositionY(), last.GetPositionZ(), last.GetOrientation());
            WaitForRaid();
            return;
        }

        // He leaves when nobody is left to guard the place under him, and only while somebody looks on.
        if (HasWarden() || DCPandariaHOF::GetFighters(me->GetMap(), *me, 120.0f).empty())
            return;

        ++_place;
        _flying = true;
        Fly(POINT_HALL, HallPlaces[_place]);
    }

    void ArriveInHall()
    {
        FinishFlight(HallPlaces[_place]);
        me->SetFacingTo(HallPlaces[_place].GetOrientation());
        if (_place + 1 < HallPlaces.size())
        {
            DCPandaria::SayIfText(me, uint8(TALK_ORATIUM_FIRST + _place - 1));
            return;
        }

        DCPandaria::SayIfText(me, TALK_ORATIUM_FIRST + 3);
        if (instance)
            instance->SetData(DATA_ZORLOK_EVENT, DONE);

        WaitForRaid();
    }

    bool HasWarden()
    {
        std::list<Creature*> wardens;
        me->GetCreatureListWithEntryInGrid(wardens, std::vector<uint32>(Wardens.begin(), Wardens.end()), 50.0f);
        return std::any_of(wardens.begin(), wardens.end(), [this](Creature const* warden)
        {
            return warden->IsAlive() && warden->IsWithinDist2d(me, 25.0f);
        });
    }

    void WaitForRaid()
    {
        _state = STATE_WAITING;
        me->SetHomePosition(HallPlaces.back());
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    // He hovers higher than he looks for enemies.
    void UpdateWaiting(uint32 diff)
    {
        _hallTimer += diff;
        if (_hallTimer < 1 * IN_MILLISECONDS || me->IsInEvadeMode())
            return;

        _hallTimer = 0;
        for (Player* player : DCPandariaHOF::GetFighters(me->GetMap(), *me, 25.0f))
            if (player->GetPositionZ() < me->GetPositionZ() && me->CanSeeOrDetect(player))
            {
                AttackStart(player);
                me->EngageWithTarget(player);
                return;
            }
    }

    // Flights

    void SetInAir(bool inAir)
    {
        me->SetCanFly(inAir);
        me->SetDisableGravity(inAir);
    }

    void Fly(uint32 point, Position const& place)
    {
        SetInAir(true);
        _arrived = false;
        _point = point;
        me->GetMotionMaster()->MovePoint(point, place, FORCED_MOVEMENT_NONE, FlightSpeed, false);
    }

    // Sets him down at the end of the flight if it did not get him there.
    void FinishFlight(Position const& place)
    {
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        if (me->GetExactDist(&place) > 2.0f)
            me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                place.GetOrientation());
    }

    void StartFlight(uint32 point, Position const& place)
    {
        _state = STATE_FLYING;
        _flightTimer = 0;
        me->InterruptNonMeleeSpells(false);
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        Fly(point, place);
    }

    void UpdateFlight(uint32 diff)
    {
        if (_state != STATE_FLYING)
            return;

        _flightTimer += diff;
        if (!_arrived && _flightTimer < 12 * IN_MILLISECONDS)
            return;

        _arrived = false;
        _flightTimer = 0;
        switch (_point)
        {
            case POINT_PLATFORM:
                FinishFlight(_platform->Place);
                Land();
                events.ScheduleEvent(_platform->Ability, 15s, 25s);
                events.ScheduleEvent(EVENT_INHALE, 15s);
                break;
            case POINT_MIDDLE:
                FinishFlight(OratiumAir);
                DCPandaria::SayIfText(me, TALK_INHALE_ZEAL_EMOTE);
                SetCloud(false);
                _roomEvents.ScheduleEvent(EVENT_LAND_IN_THE_MIDDLE, 5s);
                _point = 0;
                break;
            case POINT_GROUND:
                FinishFlight(OratiumGround);
                Land();
                DoCastSelf(SPELL_PHEROMONES_BUFF, true);
                DCPandaria::SayIfText(me, TALK_MIDDLE);
                CloseMiddle();
                events.ScheduleEvent(NextAbility(), 15s, 20s);
                events.ScheduleEvent(EVENT_INHALE, 25s, 35s);
                break;
            default:
                // He hangs in the air and breathes in.
                _flightTimer = 0;
                break;
        }
    }

    void Land()
    {
        _state = STATE_FIGHTING;
        _loneTime = -8 * IN_MILLISECONDS;
        SetInAir(false);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        _roomEvents.RescheduleEvent(EVENT_BRING_BOTS, 7s);
    }

    void FlyToNextPlatform()
    {
        events.Reset();
        _leaves = false;
        auto next = _places.begin();
        if (!IsHeroic())
            std::advance(next, urand(0, uint32(_places.size()) - 1));

        _platform = *next;
        _places.erase(next);
        ++_platformsDone;
        DCPandaria::SayIfText(me, TALK_FLY_EMOTE);
        if (_platformsDone > 1)
            DCPandaria::SayIfText(me, TALK_PLATFORM);

        StartFlight(POINT_PLATFORM, _platform->Place);
    }

    void LeavePlatform()
    {
        me->InterruptNonMeleeSpells(false);
        // Bots go with him to the next platform and leave the echo alone, so a raid of bots gets none.
        if (IsHeroic() && _platform && _platform->Echo && DCPandariaHOF::HasHuman(me->GetMap(), OratiumGround, 150.0f))
            SummonEcho(_platform->Echo, _platform->Place, false);

        if (!_places.empty())
        {
            FlyToNextPlatform();
            return;
        }

        events.Reset();
        _leaves = false;
        _platform = nullptr;
        StartFlight(POINT_MIDDLE, OratiumAir);
    }

    void SummonEcho(uint32 entry, Position const& place, bool walks)
    {
        DCPandaria::SayIfText(me, TALK_ECHO);
        if (Creature* echo = me->SummonCreature(entry, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS))
            echo->SetCombatMovement(walks);
    }

    // The room

    void ExecuteRoomEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_CHECK_ROOM:
                if (_cloud)
                    UpdateCloud();

                _roomEvents.Repeat(1s);
                break;
            case EVENT_LAND_IN_THE_MIDDLE:
                StartFlight(POINT_GROUND, OratiumGround);
                break;
            case EVENT_BRING_BOTS:
                if (_state == STATE_FIGHTING)
                    for (Player* player : Fighters())
                        if (DCPandariaHOF::IsBot(player) && !player->IsWithinDist3d(me, 22.0f))
                            DCPandariaHOF::SetDownNear(player, *me, 4.0f, 8.0f);
                break;
            case EVENT_BERSERK:
                DoCastSelf(SPELL_BERSERK, true);
                break;
            default:
                break;
        }
    }

    void SetCloud(bool there)
    {
        _cloud = there;
        std::list<Creature*> points;
        me->GetCreatureListWithEntryInGrid(points, NPC_INHALE_POINT, 150.0f);
        for (Creature* point : points)
            if (there)
                point->AddAura(SPELL_CLOUD_VISUAL, point);
            else
                point->RemoveAurasDueToSpell(SPELL_CLOUD_VISUAL);

        if (!there)
            DCPandariaHOF::RemoveAuraFromPlayers(me, SPELL_PHEROMONES_OF_ZEAL);
    }

    void UpdateCloud()
    {
        for (Player* player : Fighters(80.0f))
        {
            if (player->GetPositionZ() > FloorZ)
            {
                DCPandariaHOF::RemoveAuraFor(player, SPELL_PHEROMONES_OF_ZEAL);
                _secondsInCloud.erase(player->GetGUID());
                continue;
            }

            DCPandariaHOF::HoldAura(me, player, SPELL_PHEROMONES_OF_ZEAL, 2500ms);
            if (DCPandariaHOF::IsBot(player) && _state == STATE_FIGHTING && _platform && !player->IsCharmed()
                && ++_secondsInCloud[player->GetGUID()] >= 4)
            {
                _secondsInCloud.erase(player->GetGUID());
                DCPandariaHOF::SetDownNear(player, _platform->Place, 4.0f, 8.0f);
            }
        }
    }

    void ClearRoom()
    {
        SetCloud(false);
        for (uint32 spellId : std::array<uint32, 3>{ SPELL_INHALE, SPELL_PHEROMONES_BUFF, SPELL_BERSERK })
            me->RemoveAurasDueToSpell(spellId);

        for (uint32 spellId : { SPELL_CONVERT, SPELL_NOISE_CANCELLING })
            DCPandariaHOF::RemoveAuraFromPlayers(me, spellId);

        if (instance)
            instance->SetData(DATA_ZORLOK_WALLS, 0);

        _lastEchoSent = false;
    }

    // The way to the platforms and to the hall closes. Whoever stands beyond is set down inside.
    void CloseMiddle()
    {
        if (instance)
            instance->SetData(DATA_ZORLOK_WALLS, 1);

        for (Player* player : Fighters())
            if (!player->IsWithinDist2d(&OratiumCenter, 30.0f) || player->GetPositionZ() > FloorZ)
                DCPandariaHOF::SetDownNear(player, OratiumGround, 10.0f, 18.0f);
    }

    // His abilities

    void ScheduleAbility(Milliseconds time)
    {
        events.ScheduleEvent(_platform ? _platform->Ability : NextAbility(), time);
    }

    // Any of the three, but none more than twice in a row
    uint32 NextAbility()
    {
        uint32 ability = 0;
        do
            ability = RAND(EVENT_FORCE_AND_VERVE, EVENT_ATTENUATION, EVENT_CONVERT);
        while (ability == _lastAbility && _abilityCount >= 2);

        _abilityCount = ability == _lastAbility ? _abilityCount + 1 : 1;
        _lastAbility = ability;
        return ability;
    }

    void InhaleOrExhale()
    {
        Aura const* inhale = me->GetAura(SPELL_INHALE);
        uint8 const stacks = inhale ? inhale->GetStackAmount() : 0;
        events.Repeat(25s, 40s);
        if (stacks < 3 || (stacks == 3 && roll_chance_i(50)))
        {
            DCPandaria::SayIfText(me, TALK_INHALE);
            DCPandaria::SayIfText(me, TALK_INHALE_EMOTE);
            DoCastSelf(SPELL_INHALE);
            return;
        }

        Player* target = DCPandariaHOF::PickVictim(me, 60.0f);
        if (!target)
            return;

        DCPandaria::SayIfText(me, TALK_EXHALE);
        _exhaleTarget = target->GetGUID();
        _beam.Start(me, target, SPELL_EXHALE);
    }

    void UpdateSong(uint32 diff)
    {
        if (me->HasUnitState(UNIT_STATE_CASTING))
        {
            if (me->HasAura(SPELL_SONG_OF_THE_EMPRESS) && HasPlayerInReach(me))
            {
                me->InterruptNonMeleeSpells(false);
                me->RemoveAurasDueToSpell(SPELL_SONG_OF_THE_EMPRESS);
                _loneTime = 0;
            }

            return;
        }

        if (HasPlayerInReach(me))
        {
            _loneTime = std::min(_loneTime, 0);
            return;
        }

        _loneTime += int32(diff);
        if (_loneTime < 4 * IN_MILLISECONDS)
            return;

        _loneTime = 0;
        DoCastSelf(SPELL_SONG_OF_THE_EMPRESS);
    }

    EventMap _roomEvents;
    SonicStorm _storm;
    DCPandariaHOF::AimedCast _beam;
    std::vector<ZorlokPlatform const*> _places;     // the platforms he has not been on
    std::unordered_map<ObjectGuid, uint8> _secondsInCloud;
    ObjectGuid _exhaleTarget;
    ZorlokPlatform const* _platform = nullptr;
    ZorlokState _state = STATE_HALL;
    std::size_t _place = 0;
    uint32 _hallTimer = 0;
    uint32 _flightTimer = 0;
    uint32 _point = 0;
    uint32 _lastAbility = 0;
    uint32 _abilityCount = 0;
    int32 _loneTime = 0;
    uint8 _platformsDone = 0;
    bool _flying = false;
    bool _arrived = false;
    bool _cloud = false;
    bool _leaves = false;
    bool _lastEcho = false;
    bool _lastEchoSent = false;
};

// 65173 - Echo of Attenuation, 65174 - Echo of Force and Verve
struct npc_zorlok_echo_of_power : public ScriptedAI
{
    npc_zorlok_echo_of_power(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
        DoCastSelf(SPELL_ECHO_OF_ZORLOK, true);
        DoZoneInCombat();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(me->GetEntry() == NPC_ECHO_OF_ATTENUATION ? EVENT_ATTENUATION : EVENT_FORCE_AND_VERVE,
            25s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _storm.Update(me, diff);
        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (events.ExecuteEvent())
        {
            case EVENT_ATTENUATION:
                DoCastSelf(SPELL_ATTENUATION);
                events.ScheduleEvent(EVENT_ATTENUATION, 40s);
                break;
            case EVENT_FORCE_AND_VERVE:
                MakeNoiseZones(me, 3);
                // His voice is heard in the whole oratium, so there is shelter where the boss is as well.
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* zorlok = instance->GetCreature(DATA_ZORLOK_BOSS))
                        if (!zorlok->IsWithinDist2d(me, 15.0f))
                            MakeNoiseZones(zorlok, 3);
                events.ScheduleEvent(EVENT_CAST_FORCE_AND_VERVE, 2s);
                break;
            case EVENT_CAST_FORCE_AND_VERVE:
                DoCastSelf(SPELL_FORCE_AND_VERVE);
                events.ScheduleEvent(EVENT_FORCE_AND_VERVE, 40s);
                break;
            default:
                break;
        }

        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

private:
    SonicStorm _storm;
};

// 62689 - Sonic Ring, 63836 - Sonic Pulse
struct npc_sonic_ring : public ScriptedAI
{
    npc_sonic_ring(Creature* creature) : ScriptedAI(creature)
    {
        DCPandariaHOF::MakeProp(me);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        bool const pulse = me->GetEntry() == NPC_SONIC_PULSE;
        DoCastSelf(pulse ? SPELL_SONIC_PULSE_VISUAL : SPELL_SONIC_RING_VISUAL, true);
        me->GetMotionMaster()->MovePoint(1, DCPandariaHOF::PointFrom(*me, 60.0f, me->GetOrientation()),
            FORCED_MOVEMENT_NONE, pulse ? 3.2f : 5.5f, false);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 62746 - Sonic Ring in MoP, here the noise cancelling zone
struct npc_zorlok_noise_zone : public ScriptedAI
{
    npc_zorlok_noise_zone(Creature* creature) : ScriptedAI(creature)
    {
        DCPandariaHOF::MakeProp(me);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        // The dome reaches 1.5 yards and lasts 8 seconds by itself.
        me->SetObjectScale(ZoneRadius / 1.4f);
        DCPandariaHOF::HoldAura(me, me, SPELL_ZONE_VISUAL, Seconds(ZoneSeconds));
    }

    void UpdateAI(uint32 diff) override
    {
        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        _timer = 500;
        std::vector<Player*> players = DCPandariaHOF::GetFighters(me->GetMap(), *me, ZoneRadius);
        std::sort(players.begin(), players.end(), [this](Player const* a, Player const* b)
        {
            return me->GetExactDist2dSq(a) < me->GetExactDist2dSq(b);
        });

        std::size_t const places = me->GetMap()->Is25ManRaid() ? 9 : 3;
        if (players.size() > places)
            players.resize(places);

        for (Player* player : players)
            DCPandariaHOF::HoldAura(player, player, SPELL_NOISE_CANCELLING, 1100ms);
    }

private:
    uint32 _timer = 0;
};

// 122718 - Force and Verve, the damage
class spell_force_verve : public SpellScript
{
    PrepareSpellScript(spell_force_verve);

    void HandleHit()
    {
        // Bots do not look for the zones.
        Unit* target = GetHitUnit();
        if (target && (target->HasAura(SPELL_NOISE_CANCELLING) || DCPandariaHOF::IsBot(target)))
            SetHitDamage(CalculatePct(GetHitDamage(), 40));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_force_verve::HandleHit);
    }
};

// 122336 - Sonic Ring, 124673 - Sonic Pulse, the damage
class spell_sonic_ring : public SpellScript
{
    PrepareSpellScript(spell_sonic_ring);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            Player* player = target->ToPlayer();
            return !player || !player->IsAlive() || player->IsGameMaster() || player->IsCharmed();
        });
    }

    void HandleHit()
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        int32 damage = GetHitDamage();
        if (target->HasAura(SPELL_NOISE_CANCELLING))
            damage = CalculatePct(damage, 40);

        SetHitDamage(DCPandariaHOF::SpareBot(target, damage, 15));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sonic_ring::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENTRY);
        OnHit += SpellHitFn(spell_sonic_ring::HandleHit);
    }
};

// 122761 - Exhale
class spell_zorlok_exhale : public SpellScript
{
    PrepareSpellScript(spell_zorlok_exhale);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Creature* caster = GetCaster()->ToCreature();
        ObjectGuid const chosen = caster && caster->IsAIEnabled ? caster->AI()->GetGUID() : ObjectGuid::Empty;
        targets.remove_if([chosen](WorldObject* target) { return target->GetGUID() != chosen; });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_zorlok_exhale::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_zorlok_exhale::FilterTargets, EFFECT_2,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

class spell_zorlok_exhale_aura : public AuraScript
{
    PrepareAuraScript(spell_zorlok_exhale_aura);

    // The first one in the way takes it all, his friend behind him nothing.
    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        Unit* caster = GetCaster();
        Unit* victim = GetTarget();
        if (!caster || !victim)
            return;

        if (Aura const* inhale = caster->GetAura(SPELL_INHALE))
            _stacks = inhale->GetStackAmount();

        float nearest = caster->GetExactDist2dSq(victim);
        Unit* const target = victim;
        for (Player* player : DCPandariaHOF::GetFighters(caster->GetMap(), *caster, 60.0f))
            if (player != target && !player->IsCharmed() && player->IsInBetween(caster, target, 1.5f)
                && caster->GetExactDist2dSq(player) < nearest)
            {
                nearest = caster->GetExactDist2dSq(player);
                victim = player;
            }

        DCPandariaHOF::StrikeWith(caster, victim, SPELL_EXHALE_DAMAGE, std::max(1.0f, _stacks * 0.5f));
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Unit* caster = GetCaster())
            caster->RemoveAurasDueToSpell(SPELL_INHALE);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_zorlok_exhale_aura::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_zorlok_exhale_aura::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }

    uint8 _stacks = 0;
};

// 122740 - Convert
class spell_zorlok_convert : public SpellScript
{
    PrepareSpellScript(spell_zorlok_convert);

    // Two players (25 players: five), no tanks if possible, and never the last who are left
    void SelectTargets(std::list<WorldObject*>& targets)
    {
        targets.clear();
        _chosen.clear();
        Creature* caster = GetCaster()->ToCreature();
        if (!caster)
            return;

        std::size_t const count = caster->GetMap()->Is25ManRaid() ? 5 : 2;
        std::size_t const present = DCPandariaHOF::PickVictims(caster, 60.0f, 40, SPELL_CONVERT).size();
        if (present > count)
            for (Player* player : DCPandariaHOF::PickVictims(caster, 60.0f, count, SPELL_CONVERT))
                _chosen.push_back(player);

        targets = _chosen;
    }

    void CopyTargets(std::list<WorldObject*>& targets)
    {
        targets = _chosen;
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_zorlok_convert::SelectTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_zorlok_convert::CopyTargets, EFFECT_1,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_zorlok_convert::CopyTargets, EFFECT_2,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }

    std::list<WorldObject*> _chosen;
};

class spell_zorlok_convert_aura : public AuraScript
{
    PrepareAuraScript(spell_zorlok_convert_aura);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* target = GetTarget();
        _time += 500;
        uint32 const limit = !DCPandariaHOF::IsBot(target)
            && DCPandariaHOF::HasHuman(target->GetMap(), *target, 100.0f) ? 30000 : 12000;
        if (target->HealthBelowPct(51) || _time >= limit)
            Remove();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_zorlok_convert_aura::HandlePeriodic, EFFECT_1,
            SPELL_AURA_PERIODIC_DUMMY);
    }

    uint32 _time = 0;
};

void AddSC_boss_zorlok_dc()
{
    RegisterHOFCreatureAI(boss_zorlok);
    RegisterHOFCreatureAI(npc_zorlok_echo_of_power);
    RegisterHOFCreatureAI(npc_sonic_ring);
    RegisterHOFCreatureAI(npc_zorlok_noise_zone);
    RegisterSpellScript(spell_force_verve);
    RegisterSpellScript(spell_sonic_ring);
    RegisterSpellAndAuraScriptPair(spell_zorlok_exhale, spell_zorlok_exhale_aura);
    RegisterSpellAndAuraScriptPair(spell_zorlok_convert, spell_zorlok_convert_aura);
}
