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
 * The Nighthold - Grand Magistrix Elisande
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheNighthold/boss_elisande.cpp at 9fa16d1ff). LegionCore is
 * GPL-2.0-or-later.
 *
 *   boss_elisande                      creature 106643
 *   npc_elisande_elemental             creature 105299, 105301
 *
 * She hovers in the Nightwell until the guards of her room are dead. The fight goes through three passes. At 10 percent
 * of her health she stops the time, turns it back to the beginning and has all her health again, twice; in the third
 * pass she dies. In each pass she has other attacks, and what she did in the passes before comes again: an echo of
 * her stands where she cast it and casts it at the same moment on the same places. A pass that ends early leaves few
 * echoes. Spanning Singularities stay where they opened until players have stood in them often enough. Arcanetic Rings
 * close in on the place where she cast them, with gaps between their orbs. An Epocheric Orb hurts everybody if nobody
 * stands where it falls. A dead elemental leaves a field of slow or fast time, which works on players, on the orbs of
 * a ring and on the time a Conflexive Burst has left.
 *
 * DC deltas vs LegionCore:
 *   * The boss remembers her casts and works out rings, orbs, singularities, beams and bursts, not scripts of spells.
 *   * Echoes of ring and orbs come on normal too. LegionCore shows a singularity's echo on Mythic only and lets it open
 *     without one; here one stands there. Echoes of the beam are Mythic only and not ported.
 *   * What LegionCore has no more times for comes once a minute. A raid that is mostly bots has half as long again.
 *   * The end of a pass's time takes a fifth of everybody's health every two seconds instead of killing at a touch.
 *   * Bots do not soak: their singularities close after 45 seconds, and one of them near an orb runs to catch it.
 *   * Bots change the tank at three Ablations and at four stacks of Ablated. Their torment grows only once.
 *   * Mythic only and not ported: Recursion, Expedite, Epocheric Vulnerability, rings that run out again.
 */

#include "the_nighthold_dc.h"
#include "SpellAuraEffects.h"
#include <unordered_map>

using namespace Nighthold;
using namespace DCNighthold;

namespace
{
enum ElisandeSpells
{
    // Between the Nightwell and the raid
    SPELL_ETCHED_IN_TIME            = 208861,       // nothing hurts her as long as she is in the Nightwell
    SPELL_LEAVE_NIGHTWELL           = 208866,       // flies to the place where she comes down
    SPELL_LEAVE_NIGHTWELL_HIT       = 208865,
    SPELL_TIME_STOP                 = 208944,       // the cast
    SPELL_TIME_STOP_FROZEN          = 209136,       // on the players
    SPELL_TIME_LAYER_CHANGE         = 209030,
    SPELL_TERMINATE                 = 229886,
    SPELL_TERMINATE_LOOK            = 229889,

    // In every pass
    SPELL_SEND_RECURSIVE            = 209005,
    SPELL_SEND_EXPEDIENT            = 209007,

    // First pass
    SPELL_SPANNING_SINGULARITY      = 209168,       // her gesture
    SPELL_SINGULARITY_MISSILE       = 233010,
    SPELL_SINGULARITY_EXPLOSION     = 209174,
    SPELL_SINGULARITY_LOOK          = 209500,
    SPELL_SINGULARITY_HIT           = 209433,
    SPELL_ARCANETIC_RING            = 228877,       // the cast
    SPELL_ARCANETIC_RING_LOOK       = 208666,
    SPELL_ARCANETIC_RING_HIT        = 208659,
    SPELL_CASCADENT_STAR            = 229738,
    SPELL_CASCADENT_STAR_CHAIN      = 229740,       // flies on to others
    SPELL_CASCADENT_STAR_HIT        = 229741,
    SPELL_ABLATION                  = 209615,

    // Second pass
    SPELL_EPOCHERIC_ORB             = 210022,       // the cast
    SPELL_EPOCHERIC_ORB_MISSILE     = 210588,
    SPELL_EPOCHERIC_ORB_LOOK        = 213955,
    SPELL_EPOCHERIC_ORB_MARK        = 213956,       // on the ground below it
    SPELL_EPOCHERIC_ORB_CAUGHT      = 210024,
    SPELL_EPOCHERIC_ORB_MISSED      = 210546,       // only the look
    SPELL_DELPHURIC_BEAM            = 214278,       // the cast
    SPELL_DELPHURIC_BEAM_MARK       = 209244,
    SPELL_DELPHURIC_BEAM_HIT        = 209248,
    SPELL_ABLATING_EXPLOSION        = 209973,       // on the tank, 8 seconds
    SPELL_ABLATING_EXPLOSION_HIT    = 211799,

    // Third pass
    SPELL_ABLATIVE_PULSE            = 209971,       // puts 211887 on the tank
    SPELL_ABLATED                   = 211887,
    SPELL_PERMELIATIVE_TORMENT      = 225653,       // the cast
    SPELL_PERMELIATIVE_TORMENT_DOT  = 211261,
    SPELL_CONFLEXIVE_BURST          = 209597,       // her gesture
    SPELL_CONFLEXIVE_BURST_FUSE     = 209598,
    SPELL_CONFLEXIVE_BURST_HIT      = 209599,

    // The elementals and what they leave
    SPELL_BLAST                     = 221864,
    SPELL_EXOTHERMIC_RELEASE        = 209568,
    SPELL_SLOW_FIELD_LOOK           = 209881,
    SPELL_FAST_FIELD_LOOK           = 209882,
    SPELL_SLOW_TIME                 = 209165,
    SPELL_FAST_TIME                 = 209166
};

enum ElisandeTexts
{
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    SAY_RING                        = 2,
    SAY_WARN_RING                   = 3,
    SAY_SINGULARITY                 = 4,
    SAY_SECOND_PASS                 = 5,
    SAY_THIRD_PASS                  = 6,
    SAY_ORB                         = 7,
    SAY_WARN_ORB                    = 8,
    SAY_BEAM                        = 9,
    SAY_WARN_BEAM                   = 10,
    SAY_BURST                       = 11,
    SAY_WARN_BURST                  = 12,
    SAY_KILL                        = 13,
    SAY_DEATH                       = 14,
    SAY_EVADE                       = 15,

    // Her echoes. The one of a singularity has only the first.
    SAY_ECHO                        = 0,
    SAY_ECHO_WARN                   = 1
};

enum ElisandeEvents
{
    EVENT_RECURSIVE_ELEMENTAL       = 1,
    EVENT_EXPEDIENT_ELEMENTAL,
    EVENT_SINGULARITY,
    EVENT_RING,
    EVENT_CASCADENT_STAR,
    EVENT_ABLATION,
    EVENT_ORBS,
    EVENT_BEAM,
    EVENT_ABLATING_EXPLOSION,
    EVENT_ABLATIVE_PULSE,
    EVENT_TORMENT,
    EVENT_BURST,

    EVENT_ELEMENTAL_CAST
};

uint8 const LastPass                = 3;

// When she casts what: the passes in which she does it herself, the seconds from one cast to the next on normal and on
// heroic, and the seconds between all later ones.
struct Timetable
{
    uint32 Event;
    uint8 FromPass;
    uint8 ToPass;
    std::vector<uint8> Normal;
    std::vector<uint8> Heroic;
    uint8 Later;
};

Timetable const Timetables[] =
{
    { EVENT_RECURSIVE_ELEMENTAL, 1, 3, { 5, 49, 41, 60 }, { 5, 49, 52, 60 }, 60 },
    { EVENT_EXPEDIENT_ELEMENTAL, 1, 3, { 8, 71, 101 }, { 8, 88, 95, 20 }, 60 },
    { EVENT_SINGULARITY, 1, 1, { 23, 36, 46, 65 }, { 25, 36, 57, 65 }, 60 },
    { EVENT_RING, 1, 1, { 34, 31, 76, 50, 40, 15, 30 }, { 35, 40, 10, 63, 10 }, 60 },
    { EVENT_CASCADENT_STAR, 1, 1, { 12 }, { 12 }, 5 },
    { EVENT_ABLATION, 1, 1, { 13 }, { 13 }, 5 },
    { EVENT_ORBS, 2, 2, { 18, 56, 31, 85, 15 }, { 18, 76, 37, 70, 15, 15, 30, 15 }, 60 },
    { EVENT_BEAM, 2, 2, { 59, 26, 40, 110 }, { 59, 57, 60, 70 }, 60 },
    { EVENT_ABLATING_EXPLOSION, 2, 2, { 24 }, { 24 }, 21 },
    { EVENT_ABLATIVE_PULSE, 3, 3, { 24 }, { 24 }, 6 },
    { EVENT_TORMENT, 3, 3, { 23, 41, 106 }, { 23, 61, 37, 60 }, 60 },
    { EVENT_BURST, 3, 3, { 48, 67, 50, 45, 10 }, { 48, 52, 56, 65, 10 }, 60 }
};

// The entries of the guards in her room. There are more of them elsewhere in the palace.
std::vector<uint32> const GuardEntries = { 111151, 111164, 111166, 111170 };

Position const ArenaCenter          = { 282.31f, 3135.51f, 226.84f };
float const ArenaRadius             = 62.0f;
float const LeashRadius             = 66.0f;
float const FloorHeight             = 30.0f;        // the chamber of the Nightwell lies far below the same place
float const PullRadius              = 15.0f;

int32 const RewindHealthPct         = 10;
uint32 const PassTimeNormal         = 259 * IN_MILLISECONDS;
uint32 const PassTimeHeroic         = 229 * IN_MILLISECONDS;

// A later pass, counted from the moment when she stops the time
Milliseconds const FreezeStart      = 1s;
Milliseconds const LayerChange      = 4s;
Milliseconds const ReturnToWell     = 6s;
Milliseconds const NextLeap         = 11s;
Milliseconds const LeapTime         = 3s;
Seconds const OnTheGround           = 14s;

float const SingularityRadius       = 8.0f;
float const SingularityLoss         = 0.07f;        // of its size, with every blow it deals
float const SingularityEnd          = 0.3f;
Milliseconds const SingularityDelay = 3s;

uint8 const RingOrbs                = 25;
float const RingRadius              = 57.7f;
float const RingCasterDistance      = 30.0f;        // she stands so far from the middle
float const RingOrbSpeed            = 7.0f;
float const RingOrbRadius           = 3.0f;         // shrinks on the way, or there were no gaps in the end
uint32 const RingStep               = 200;
int32 const RingDelay               = 3 * IN_MILLISECONDS;
Milliseconds const RingPause        = 6s;           // until she fights on

float const EpochericHeight         = 18.0f;
float const EpochericCatchRadius    = 3.0f;
float const EpochericHitRadius      = 5.0f;
float const HelperReach             = 12.0f;        // how far a bot runs to catch an orb
Milliseconds const EpochericDelay   = 2s;
Milliseconds const EpochericFall    = 13s;

float const BeamHalfWidth           = 2.0f;
int32 const FuseTime                = 30 * IN_MILLISECONDS;
float const FieldRadius             = 10.0f;

// How fast time goes in the fields
float const FastRate                = 1.3f;
float const SlowRate                = 0.7f;
float const SlowRingRate            = 0.3f;

// What she has cast and will cast again as an echo at the same moment of the next passes.
struct Deed
{
    uint32 moment;                  // milliseconds since the beginning of the pass
    uint32 event;
    Position stand;                 // where she stood
    std::vector<Position> goals;
    ObjectGuid echo;
};

struct RingOrb
{
    ObjectGuid guid;
    float angle;                    // seen from the goal
    float way;                      // yards from its start to the goal
    float left;                     // yards it still has to go
    float rate;                     // 1 = as fast as normal
    float scale;
};

struct Ring
{
    Position goal;
    int32 wait;
    std::vector<RingOrb> orbs;
    GuidVector hurt;                // a ring hurts each player once
};

struct Fuse
{
    ObjectGuid player;
    int32 left;
};

bool IsInArena(Unit const* unit)
{
    return std::abs(unit->GetPositionZ() - ArenaCenter.GetPositionZ()) < FloorHeight;
}

void SetFlying(Creature* creature, bool isFlying)
{
    creature->SetCanFly(isFlying);
    creature->SetDisableGravity(isFlying);
}

void CastAt(Unit* caster, Position const& place, uint32 spellId)
{
    caster->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), spellId, true);
}

// Bots go on with what they do: a stack that would kill them grows no further.
void LimitStacks(Unit* unit, uint32 spellId, uint8 limit)
{
    if (!unit || !IsBot(unit))
        return;

    Aura* aura = GetAuraFor(unit, spellId);
    if (aura && aura->GetStackAmount() > limit)
        aura->SetStackAmount(limit);
}
}

// 106643 - Grand Magistrix Elisande
struct boss_elisande : public NightholdBossAI
{
    boss_elisande(Creature* creature) : NightholdBossAI(creature, DATA_ELISANDE, ArenaCenter, ArenaRadius) { }

    void Reset() override
    {
        NightholdBossAI::Reset();
        _rings.clear();
        _fuses.clear();
        _past.clear();
        _echoes.clear();
        _landings.clear();
        _casts.clear();
        _nextEcho = 0;
        _pass = 1;
        _passTime = 0;
        _ringTimer = 0;
        _lastKill = 0;
        _mustRewind = false;
        _isTerminating = false;
        _hadGuards = false;
        me->SetImmuneToAll(true);
        EnterWell();
        scheduler.Schedule(1s, [this](TaskContext context) { WatchGuards(context); });
    }

    bool CanAIAttack(Unit const* target) const override
    {
        return NightholdBossAI::CanAIAttack(target) && IsInArena(target);
    }

    void JustEngagedWith(Unit* who) override
    {
        NightholdBossAI::JustEngagedWith(who);
        if (!IsFighting())
            return;

        DCPandaria::SayIfText(me, SAY_AGGRO);
        StartPass();
        Leap();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (me->IsAlive() && !me->IsInEvadeMode())
        {
            // On foot she would never come back into the air.
            DCPandaria::SayIfText(me, SAY_EVADE);
            GoHome();
        }

        NightholdBossAI::EnterEvadeMode(why);
    }

    void KilledUnit(Unit* victim) override
    {
        if (!victim->IsPlayer() || _fightTime < _lastKill + 3 * IN_MILLISECONDS)
            return;

        _lastKill = _fightTime;
        DCPandaria::SayIfText(me, SAY_KILL);
    }

    void JustDied(Unit* killer) override
    {
        DCPandaria::SayIfText(me, SAY_DEATH);
        NightholdBossAI::JustDied(killer);
    }

    // The first two passes end at 10 percent, however hard the last blow was.
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        NightholdBossAI::DamageTaken(attacker, damage, type, school);
        if (_isAway || _mustRewind)
        {
            damage = 0;
            return;
        }

        if (!IsFighting() || _pass >= LastPass || !me->HealthBelowPctDamaged(RewindHealthPct, damage))
            return;

        uint32 const rest = me->CountPctFromMaxHealth(RewindHealthPct);
        damage = me->GetHealth() > rest ? me->GetHealth() - rest : 0;
        _mustRewind = true;
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        NightholdBossAI::OnSpellCast(spell);
        if (spell->Id == SpellFor(me, SPELL_DELPHURIC_BEAM))
            AimBeams();
        else if (spell->Id == SpellFor(me, SPELL_PERMELIATIVE_TORMENT))
            Torment();
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SpellFor(me, SPELL_CASCADENT_STAR))
            ChainStar(target);
        else if (spell->Id == SpellFor(me, SPELL_ABLATIVE_PULSE))
            LimitStacks(target, SPELL_ABLATED, 8);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_RECURSIVE_ELEMENTAL)
            LeaveField(summon->GetPosition(), 70s, SPELL_SLOW_FIELD_LOOK, SPELL_SLOW_TIME);
        else if (summon->GetEntry() == NPC_EXPEDIENT_ELEMENTAL)
            LeaveField(summon->GetPosition(), 35s, SPELL_FAST_FIELD_LOOK, SPELL_FAST_TIME);

        summon->DespawnOrUnsummon(3s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!RunFight(diff))
            return;

        if (me->GetExactDist2d(ArenaCenter) > LeashRadius || RoomFighters().empty())
        {
            EnterEvadeMode(EVADE_REASON_BOUNDARY);
            return;
        }

        if (_mustRewind)
        {
            Rewind();
            return;
        }

        _passTime += diff;
        PlayEchoes();
        if (!_isAway && !_isTerminating)
        {
            if (_passTime >= _passLimit)
                Terminate();
            else
                RunEvents();

            if (!me->HasUnitState(UNIT_STATE_CASTING))
                DoMeleeAttackIfReady();
        }

        BurnFuses(diff);
        MoveRings(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        ScheduleNext(eventId);
        switch (eventId)
        {
            case EVENT_RECURSIVE_ELEMENTAL:
                SendElemental(NPC_RECURSIVE_ELEMENTAL, SPELL_SEND_RECURSIVE, frand(30.0f, 40.0f));
                break;
            case EVENT_EXPEDIENT_ELEMENTAL:
                SendElemental(NPC_EXPEDIENT_ELEMENTAL, SPELL_SEND_EXPEDIENT, frand(20.0f, 35.0f));
                break;
            case EVENT_SINGULARITY:
                CastSingularities();
                break;
            case EVENT_RING:
                CastRing();
                break;
            case EVENT_CASCADENT_STAR:
                DoCastVictim(SPELL_CASCADENT_STAR);
                break;
            case EVENT_ABLATION:
                RelieveTank(me, SPELL_ABLATION, 3, ArenaRadius);
                DoCastVictim(SPELL_ABLATION);
                LimitStacks(me->GetVictim(), SPELL_ABLATION, 4);
                break;
            case EVENT_ORBS:
                CastOrbs();
                break;
            case EVENT_BEAM:
                DCPandaria::SayIfText(me, SAY_BEAM);
                DoCastSelf(SPELL_DELPHURIC_BEAM);
                break;
            case EVENT_ABLATING_EXPLOSION:
                PlaceExplosion();
                break;
            case EVENT_ABLATIVE_PULSE:
                Pulse();
                break;
            case EVENT_TORMENT:
                DoCastSelf(SPELL_PERMELIATIVE_TORMENT);
                break;
            case EVENT_BURST:
                LightFuses();
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        _rings.clear();
        _fuses.clear();
        for (uint32 aura : { SPELL_TIME_STOP_FROZEN, SPELL_TIME_LAYER_CHANGE, SPELL_ABLATION, SPELL_ABLATING_EXPLOSION,
            SPELL_ABLATED, SPELL_DELPHURIC_BEAM_MARK, SPELL_PERMELIATIVE_TORMENT_DOT, SPELL_CONFLEXIVE_BURST_FUSE,
            SPELL_SLOW_TIME, SPELL_FAST_TIME })
            RemoveAuraFromPlayers(me, aura);
    }

private:
    // The players of the fight around a place. GetFighters does not look at the height.
    std::vector<Player*> FightersNear(Position const& place, float radius) const
    {
        std::vector<Player*> fighters = GetFighters(me->GetMap(), place, radius);
        std::erase_if(fighters, [](Player* player) { return !IsInArena(player); });
        return fighters;
    }

    std::vector<Player*> RoomFighters() const { return FightersNear(ArenaCenter, ArenaRadius); }

    // Some of them, tanks last.
    std::vector<Player*> PickTargets(std::size_t count) const
    {
        std::vector<Player*> targets = PickVictims(me, 2.0f * ArenaRadius, RaidSize(me->GetMap()));
        std::erase_if(targets, [](Player* player)
        {
            return !IsInArena(player) || !player->IsWithinDist2d(&ArenaCenter, ArenaRadius);
        });
        if (targets.size() > count)
            targets.resize(count);

        return targets;
    }

    Creature* SummonProp(uint32 entry, Position const& place, Milliseconds time)
    {
        Creature* prop = me->SummonCreature(entry, place, TEMPSUMMON_TIMED_DESPAWN, uint32(time.count()));
        if (prop)
            MakeProp(prop);

        return prop;
    }

    // ---- before the fight ------------------------------------------------------------------------------------------
    // Nobody can fight her while one of her guards is alive. What counts is who stands in the room now and not what was
    // saved, so a raid that comes back after a restart finds her ready.
    void WatchGuards(TaskContext context)
    {
        if (me->IsEngaged())
            return;

        Milliseconds next = 2s;
        std::list<Creature*> guards;
        me->GetCreatureListWithEntryInGrid(guards, GuardEntries, ArenaRadius);
        bool const isGuarded = std::any_of(guards.begin(), guards.end(), [](Creature const* guard)
        {
            return guard->IsAlive() && IsInArena(guard);
        });

        if (isGuarded || !instance->CheckRequiredBosses(DATA_ELISANDE))
        {
            _hadGuards = isGuarded;
            me->SetImmuneToAll(true);
        }
        else if (_hadGuards)
        {
            // The raid has just killed the last one: a moment to get ready.
            _hadGuards = false;
            DCPandaria::SayIfText(me, SAY_INTRO);
            next = 15s;
        }
        else
        {
            // She hovers out of reach of a sword, so coming close is enough.
            me->SetImmuneToAll(false);
            std::vector<Player*> const visitors = FightersNear(ArenaCenter, PullRadius);
            if (!visitors.empty())
                me->EngageWithTarget(visitors.front());
        }

        if (!me->IsEngaged())
            context.Repeat(next);
    }

    // ---- the passes ------------------------------------------------------------------------------------------------
    void StandStill()
    {
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->StopMoving();
    }

    void TeleportTo(Position const& place)
    {
        me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), place.GetOrientation());
    }

    void GoHome()
    {
        SetFlying(me, true);
        TeleportTo(me->GetHomePosition());
    }

    // Also a part of Reset, which runs while she is still on her way home: nothing here may stop her movement.
    void EnterWell()
    {
        _isAway = true;
        me->SetReactState(REACT_PASSIVE);
        SetFlying(me, true);
        SetEnergy(me, 100 - 50 * (_pass - 1));
        me->AddAura(SpellFor(me, SPELL_ETCHED_IN_TIME), me);
    }

    void StartPass()
    {
        _passTime = 0;
        _passLimit = GetTimeLimit(me->GetMap(), IsHeroic() ? PassTimeHeroic : PassTimeNormal);
        _nextEcho = 0;
        _casts.clear();
        for (Timetable const& table : Timetables)
            if (_pass >= table.FromPass && _pass <= table.ToPass)
                ScheduleNext(table.Event);
    }

    void ScheduleNext(uint32 eventId)
    {
        for (Timetable const& table : Timetables)
        {
            if (table.Event != eventId)
                continue;

            std::vector<uint8> const& times = IsHeroic() ? table.Heroic : table.Normal;
            uint8 const number = _casts[eventId]++;
            Seconds time(number < times.size() ? times[number] : table.Later);
            // In the later passes she is not back yet when the first elementals are due.
            if (!number && _pass > 1 && time < OnTheGround)
                time += 10s;
            events.ScheduleEvent(eventId, time);
        }
    }

    // Down to the raid. Her old landing places break open again; on heroic the new one does so too.
    void Leap()
    {
        std::vector<Player*> const targets = PickTargets(1);
        Position const place = targets.empty() ? ArenaCenter
            : GroundPoint(me, targets.front()->GetPosition(), 0.0f, 0.0f);
        CastAt(me, place, SPELL_LEAVE_NIGHTWELL);
        OpenSingularities(me, _landings);
        _landings.push_back(place);
        scheduler.Schedule(LeapTime, [this, place](TaskContext /*context*/)
        {
            _isAway = false;
            RemoveAuraFor(me, SPELL_ETCHED_IN_TIME);
            SetFlying(me, false);
            TeleportTo(place);
            me->SetReactState(REACT_AGGRESSIVE);
            CastAt(me, place, SPELL_LEAVE_NIGHTWELL_HIT);
            if (IsHeroic())
                KeepSingularity(place);
        });
    }

    // Everything of the pass that is over goes at once, and the next one begins to count.
    void Rewind()
    {
        _mustRewind = false;
        _isTerminating = false;
        _isAway = true;
        ++_pass;
        events.Reset();
        scheduler.CancelAll();
        me->InterruptNonMeleeSpells(true);
        StandStill();
        RemoveZones();
        summons.DespawnAll();
        CleanUp();

        _echoes = _past;
        std::stable_sort(_echoes.begin(), _echoes.end(), [](Deed const& left, Deed const& right)
        {
            return left.moment < right.moment;
        });
        StartPass();
        DCPandaria::SayIfText(me, _pass == LastPass ? SAY_THIRD_PASS : SAY_SECOND_PASS);
        DoCastSelf(SPELL_TIME_STOP);

        scheduler.Schedule(FreezeStart, [this](TaskContext /*context*/)
        {
            for (Player* player : RoomFighters())
                HoldAura(me, player, SPELL_TIME_STOP_FROZEN, ReturnToWell - FreezeStart);
        });
        scheduler.Schedule(LayerChange, [this](TaskContext /*context*/)
        {
            for (Player* player : RoomFighters())
                HoldAura(me, player, SPELL_TIME_LAYER_CHANGE, 5s);
        });
        scheduler.Schedule(ReturnToWell, [this](TaskContext /*context*/)
        {
            // Whatever the raid has put on her was never there.
            me->RemoveEvadeAuras();
            me->SetFullHealth();
            GoHome();
            EnterWell();
            PlaceEchoes();
        });
        scheduler.Schedule(NextLeap, [this](TaskContext /*context*/) { Leap(); });
    }

    // The time of the pass is up. Only turning it back saves the raid.
    void Terminate()
    {
        _isTerminating = true;
        events.Reset();
        scheduler.CancelAll();
        me->InterruptNonMeleeSpells(false);
        StandStill();
        PlaceMark(me, me->GetPosition(), 60s, SPELL_TERMINATE_LOOK);
        DoCastSelf(SPELL_TERMINATE);
        scheduler.Schedule(2s, [this](TaskContext context)
        {
            context.Repeat(2s);
            for (Player* player : RoomFighters())
                StrikeFor(me, player, SPELL_TERMINATE, int32(player->CountPctFromMaxHealth(20)));
        });
    }

    // ---- the echoes ------------------------------------------------------------------------------------------------
    void Remember(uint32 eventId, std::vector<Position> const& goals)
    {
        _past.push_back({ _passTime, eventId, me->GetPosition(), goals, ObjectGuid::Empty });
    }

    static uint32 EchoOf(uint32 eventId)
    {
        return eventId == EVENT_RING ? NPC_ECHO_RING : eventId == EVENT_ORBS ? NPC_ECHO_ORB : NPC_ECHO_SINGULARITY;
    }

    // They stand there from the beginning, so the raid sees what comes where.
    void PlaceEchoes()
    {
        for (Deed& deed : _echoes)
            if (Creature* echo = SummonProp(EchoOf(deed.event), deed.stand, Milliseconds(_passLimit)))
                deed.echo = echo->GetGUID();
    }

    void PlayEchoes()
    {
        while (_nextEcho < _echoes.size() && _echoes[_nextEcho].moment <= _passTime)
            PlayEcho(_echoes[_nextEcho++]);
    }

    void PlayEcho(Deed const& deed)
    {
        // Without its echo, the deed comes from her.
        Creature* echo = me->GetMap()->GetCreature(deed.echo);
        Creature* caster = echo ? echo : me;
        if (echo)
        {
            DCPandaria::SayIfText(echo, SAY_ECHO);
            if (deed.event != EVENT_SINGULARITY)
                DCPandaria::SayIfText(echo, SAY_ECHO_WARN);
            echo->DespawnOrUnsummon(4s);
        }

        switch (deed.event)
        {
            case EVENT_SINGULARITY:
                caster->CastSpell(caster, SPELL_SPANNING_SINGULARITY, true);
                OpenSingularities(caster, deed.goals);
                break;
            case EVENT_RING:
                if (echo)
                    echo->CastSpell(echo, SPELL_ARCANETIC_RING, false);
                StartRing(deed.goals.front());
                break;
            case EVENT_ORBS:
                caster->CastSpell(caster, SPELL_EPOCHERIC_ORB, true);
                for (Position const& goal : deed.goals)
                    ThrowOrb(caster, goal);
                break;
            default:
                break;
        }
    }

    // ---- the elementals and their fields ---------------------------------------------------------------------------
    void SendElemental(uint32 entry, uint32 look, float distance)
    {
        Position const place = GroundPoint(me, ArenaCenter, distance, RandomAngle());
        CastAt(me, place, look);
        scheduler.Schedule(2500ms, [this, entry, place](TaskContext /*context*/)
        {
            if (Creature* elemental = me->SummonCreature(entry, place, TEMPSUMMON_MANUAL_DESPAWN))
                DoZoneInCombat(elemental, 2.0f * ArenaRadius);
        });
    }

    // A bot would stand in slow time to the end and lose by it.
    void LeaveField(Position const& place, Milliseconds time, uint32 look, uint32 spellId)
    {
        AddZone(place, FieldRadius, time, look, spellId, [this, spellId](Creature* /*mark*/, Player* player)
        {
            if (spellId == SPELL_FAST_TIME || !IsBot(player))
                HoldAura(me, player, spellId, 1500ms);
        });
    }

    float TimeRate(Position const& place, float slowRate) const
    {
        return IsInZone(place, SPELL_SLOW_TIME) ? slowRate : IsInZone(place, SPELL_FAST_TIME) ? FastRate : 1.0f;
    }

    // ---- first pass ------------------------------------------------------------------------------------------------
    void CastSingularities()
    {
        DCPandaria::SayIfText(me, SAY_SINGULARITY);
        DoCastSelf(SPELL_SPANNING_SINGULARITY, true);
        std::vector<Position> goals;
        for (Player* player : PickTargets(OnePer(me->GetMap(), 8, 1, 3)))
            goals.push_back(GroundPoint(me, player->GetPosition(), 0.0f, 0.0f));

        Remember(EVENT_SINGULARITY, goals);
        OpenSingularities(me, goals);
    }

    void OpenSingularities(Creature* caster, std::vector<Position> const& goals)
    {
        for (Position const& goal : goals)
        {
            CastAt(caster, goal, SPELL_SINGULARITY_MISSILE);
            scheduler.Schedule(SingularityDelay, [this, goal](TaskContext /*context*/)
            {
                CastAt(me, goal, SPELL_SINGULARITY_EXPLOSION);
                KeepSingularity(goal);
            });
        }
    }

    // It stays until somebody has stood in it: it gets smaller with every blow it deals.
    void KeepSingularity(Position const& place)
    {
        Milliseconds const time = IsMostlyBots(me->GetMap()) ? 45s : 600s;
        AddZone(place, SingularityRadius, time, SPELL_SINGULARITY_LOOK, SPELL_SINGULARITY_HIT,
            [this](Creature* mark, Player* player)
            {
                float const scale = mark->GetObjectScale();
                if (scale <= SingularityEnd || mark->GetExactDist2d(player) > SingularityRadius * scale)
                    return;

                mark->SetObjectScale(scale - SingularityLoss);
                if (mark->GetObjectScale() <= SingularityEnd)
                    mark->DespawnOrUnsummon();
                Strike(me, player, SPELL_SINGULARITY_HIT, 8);
            });
    }

    void CastRing()
    {
        // A field of slow time at the goal would hold the orbs there.
        Position place = GroundPoint(me, ArenaCenter, RingCasterDistance, RandomAngle());
        for (uint8 attempt = 0; attempt < 10 && IsInZone(place, SPELL_SLOW_TIME); ++attempt)
            place = GroundPoint(me, ArenaCenter, RingCasterDistance, RandomAngle());

        place.SetOrientation(place.GetAngle(&ArenaCenter));
        StandStill();
        TeleportTo(place);
        DCPandaria::SayIfText(me, SAY_RING);
        DCPandaria::SayIfText(me, SAY_WARN_RING);
        DoCastSelf(SPELL_ARCANETIC_RING);
        Remember(EVENT_RING, { place });
        StartRing(place);
        scheduler.Schedule(RingPause, [this](TaskContext /*context*/) { me->SetReactState(REACT_AGGRESSIVE); });
    }

    void StartRing(Position const& goal)
    {
        Ring ring{ goal, RingDelay, { }, { } };
        for (uint8 number = 0; number < RingOrbs; ++number)
        {
            Position const place = PointFrom(ArenaCenter, RingRadius, 2.0f * float(M_PI) * number / RingOrbs);
            Creature* orb = SummonProp(NPC_ARCANETIC_RING, place, 60s);
            if (!orb)
                continue;

            ShowLook(orb, SPELL_ARCANETIC_RING_LOOK);
            float const way = goal.GetExactDist2d(place);
            ring.orbs.push_back({ orb->GetGUID(), goal.GetAngle(&place), way, way, 0.0f, 1.0f });
        }
        _rings.push_back(ring);
    }

    void MoveRings(uint32 diff)
    {
        _ringTimer += diff;
        if (_rings.empty() || _ringTimer < RingStep)
            return;

        uint32 const step = std::min(_ringTimer, 2 * RingStep);
        _ringTimer = 0;
        std::vector<Player*> const fighters = RoomFighters();
        std::vector<Player*> struck;
        for (Ring& ring : _rings)
        {
            ring.wait -= int32(step);
            if (ring.wait > 0)
                continue;

            for (RingOrb& orb : ring.orbs)
            {
                Position const place = MoveOrb(ring, orb, float(step) / IN_MILLISECONDS);
                for (Player* player : fighters)
                    if (player->GetExactDist2d(place) <= RingOrbRadius * orb.scale
                        && std::find(ring.hurt.begin(), ring.hurt.end(), player->GetGUID()) == ring.hurt.end())
                    {
                        ring.hurt.push_back(player->GetGUID());
                        struck.push_back(player);
                    }
            }
            std::erase_if(ring.orbs, [](RingOrb const& orb) { return orb.left <= 0.0f; });
        }
        std::erase_if(_rings, [](Ring const& ring) { return ring.orbs.empty(); });

        for (Player* player : struck)
            Strike(me, player, SPELL_ARCANETIC_RING_HIT, 12);
    }

    // Brings an orb on by some seconds and says where it is now. The creature only follows.
    Position MoveOrb(Ring const& ring, RingOrb& orb, float seconds)
    {
        Creature* creature = me->GetMap()->GetCreature(orb.guid);
        float const rate = TimeRate(PointFrom(ring.goal, orb.left, orb.angle), SlowRingRate);
        if (creature && rate != orb.rate)
            FlyTo(creature, ring.goal, RingOrbSpeed * rate);

        orb.rate = rate;
        orb.left = std::max(orb.left - RingOrbSpeed * rate * seconds, 0.0f);
        orb.scale = std::clamp(1.5f * orb.left / orb.way, 0.4f, 1.0f);
        if (creature && std::abs(creature->GetObjectScale() - orb.scale) >= 0.1f)
            creature->SetObjectScale(orb.scale);
        if (creature && orb.left <= 0.0f)
            creature->DespawnOrUnsummon();

        return PointFrom(ring.goal, orb.left, orb.angle);
    }

    // The star that has hit the tank strikes out at most of the others.
    void ChainStar(Unit* target)
    {
        std::vector<Player*> others = RoomFighters();
        std::erase(others, target->ToPlayer());
        Acore::Containers::RandomShuffle(others);
        others.resize(others.size() * 7 / 10);

        Creature* mark = PlaceMark(me, target->GetPosition(), 2s, 0);
        for (Player* player : others)
        {
            if (mark)
                mark->CastSpell(player, SPELL_CASCADENT_STAR_CHAIN, true);
            Strike(me, player, SPELL_CASCADENT_STAR_HIT, 5);
        }
    }

    // ---- second pass -----------------------------------------------------------------------------------------------
    void CastOrbs()
    {
        DCPandaria::SayIfText(me, SAY_ORB);
        DCPandaria::SayIfText(me, SAY_WARN_ORB);
        DoCastSelf(SPELL_EPOCHERIC_ORB);

        std::size_t const count = OnePer(me->GetMap(), 6, 2, 4);
        float angle = RandomAngle();
        std::vector<Position> goals;
        for (std::size_t number = 0; number < count; ++number)
        {
            goals.push_back(GroundPoint(me, ArenaCenter, frand(25.0f, 35.0f), angle));
            angle += 2.0f * float(M_PI) / float(count);
        }

        Remember(EVENT_ORBS, goals);
        for (Position const& goal : goals)
            ThrowOrb(me, goal);
    }

    void ThrowOrb(Creature* caster, Position const& goal)
    {
        CastAt(caster, goal, SPELL_EPOCHERIC_ORB_MISSILE);
        PlaceMark(me, goal, EpochericDelay + EpochericFall, SPELL_EPOCHERIC_ORB_MARK);

        Position above = goal;
        above.m_positionZ += EpochericHeight;
        if (Creature* orb = SummonProp(NPC_EPOCHERIC_ORB, above, EpochericDelay + EpochericFall))
        {
            SetFlying(orb, true);
            scheduler.Schedule(EpochericDelay, [this, goal, guid = orb->GetGUID()](TaskContext /*context*/)
            {
                Creature* falling = me->GetMap()->GetCreature(guid);
                if (!falling)
                    return;

                ShowLook(falling, SPELL_EPOCHERIC_ORB_LOOK);
                falling->GetMotionMaster()->MovePoint(0, goal, FORCED_MOVEMENT_NONE,
                    EpochericHeight * IN_MILLISECONDS / float(EpochericFall.count()), false);
            });
        }

        scheduler.Schedule(EpochericDelay + EpochericFall, [this, goal](TaskContext /*context*/) { DropOrb(goal); });
    }

    void DropOrb(Position const& goal)
    {
        if (!FightersNear(goal, EpochericCatchRadius).empty())
        {
            CastAt(me, goal, SPELL_EPOCHERIC_ORB_CAUGHT);
            return;
        }

        if (Player* helper = FindHelper(goal))
        {
            CastAt(me, goal, SPELL_EPOCHERIC_ORB_CAUGHT);
            if (helper->GetExactDist2d(goal) > EpochericHitRadius)
                Strike(me, helper, SPELL_EPOCHERIC_ORB_CAUGHT, 15);
            return;
        }

        CastAt(me, goal, SPELL_EPOCHERIC_ORB_MISSED);
        for (Player* player : RoomFighters())
            Strike(me, player, SPELL_EPOCHERIC_ORB_CAUGHT, 8);
    }

    // The bot next to the place, in a raid that is mostly bots.
    Player* FindHelper(Position const& place) const
    {
        if (!IsMostlyBots(me->GetMap()))
            return nullptr;

        Player* helper = nullptr;
        for (Player* player : FightersNear(place, HelperReach))
            if (IsBot(player) && player != me->GetVictim()
                && (!helper || player->GetExactDist2d(place) < helper->GetExactDist2d(place)))
                helper = player;

        return helper;
    }

    void AimBeams()
    {
        DCPandaria::SayIfText(me, SAY_WARN_BEAM);
        GuidVector targets;
        for (Player* player : PickTargets(OnePer(me->GetMap(), 6, 2, 4)))
        {
            me->CastSpell(player, SPELL_DELPHURIC_BEAM_MARK, true);
            targets.push_back(player->GetGUID());
        }

        scheduler.Schedule(3s, [this, targets](TaskContext /*context*/)
        {
            for (ObjectGuid const& guid : targets)
                if (Player* target = ObjectAccessor::GetPlayer(*me, guid))
                    if (target->IsAlive())
                        FireBeam(target);
        });
    }

    // Hits the marked player and who stands between them.
    void FireBeam(Player* target)
    {
        float const angle = me->GetAngle(target);
        float const length = me->GetExactDist2d(target);
        for (Player* player : RoomFighters())
            if (player != target && me->GetExactDist2d(player) < length
                && DistanceToRay(me->GetPosition(), angle, player->GetPosition()) <= BeamHalfWidth)
                Strike(me, player, SPELL_DELPHURIC_BEAM_HIT, 8);

        me->CastSpell(target, SPELL_DELPHURIC_BEAM_HIT, true);
    }

    // The tank has eight seconds to get away from the others.
    void PlaceExplosion()
    {
        Unit* victim = me->GetVictim();
        if (!victim || !victim->IsPlayer())
            return;

        DoCastVictim(SPELL_ABLATING_EXPLOSION);
        scheduler.Schedule(8s, [this, guid = victim->GetGUID()](TaskContext /*context*/)
        {
            Player* tank = ObjectAccessor::GetPlayer(*me, guid);
            if (tank && tank->IsAlive())
                Explode(tank, SPELL_ABLATING_EXPLOSION_HIT, 0.02f, 12);
        });
    }

    // The spell hits the player in the middle, the script everybody else, less with every yard.
    void Explode(Player* middle, uint32 spellId, float lossPerYard, int32 botHealthPct)
    {
        for (Player* player : RoomFighters())
            if (player != middle)
                Strike(me, player, spellId, botHealthPct,
                    std::max(1.0f - lossPerYard * player->GetExactDist2d(middle), 0.1f));

        me->CastSpell(middle, spellId, true);
    }

    // ---- third pass ------------------------------------------------------------------------------------------------
    // Every pulse a tank has taken makes the next one a tenth stronger.
    void Pulse()
    {
        RelieveTank(me, SPELL_ABLATED, 4, ArenaRadius);
        Unit* victim = me->GetVictim();
        if (!victim)
            return;

        Aura const* ablated = GetAuraFor(victim, SPELL_ABLATED);
        float const factor = 1.0f + 0.1f * (ablated ? ablated->GetStackAmount() : 0);
        me->CastCustomSpell(SPELL_ABLATIVE_PULSE, SPELLVALUE_BASE_POINT0,
            int32(AmountOf(me, SPELL_ABLATIVE_PULSE) * factor), victim, false);
    }

    // The second of the five blows is twice as strong as the first, the third three times. On a bot it stops at twice.
    void Torment()
    {
        for (Player* player : PickTargets(OnePer(me->GetMap(), 6, 2, 4)))
        {
            me->CastSpell(player, SPELL_PERMELIATIVE_TORMENT_DOT, true);
            uint8 const last = IsBot(player) ? 2 : 5;
            for (uint8 blow = 2; blow <= last; ++blow)
                scheduler.Schedule(Milliseconds(3000 * (blow - 1) + 500), [this, blow, guid = player->GetGUID()]
                    (TaskContext /*context*/)
                {
                    Player* victim = ObjectAccessor::GetPlayer(*me, guid);
                    Aura* torment = victim ? GetAuraFor(victim, SPELL_PERMELIATIVE_TORMENT_DOT) : nullptr;
                    if (AuraEffect* effect = torment ? torment->GetEffect(EFFECT_0) : nullptr)
                        effect->SetAmount(AmountOf(me, SPELL_PERMELIATIVE_TORMENT_DOT) * blow);
                });
        }
    }

    // Two players burst after half a minute. In slow and fast time they can see to it that it is not at once.
    void LightFuses()
    {
        DCPandaria::SayIfText(me, SAY_BURST);
        DCPandaria::SayIfText(me, SAY_WARN_BURST);
        DoCastSelf(SPELL_CONFLEXIVE_BURST, true);
        int32 time = FuseTime;
        for (Player* player : PickTargets(2))
        {
            me->CastSpell(player, SPELL_CONFLEXIVE_BURST_FUSE, true);
            _fuses.push_back({ player->GetGUID(), time });
            // Bots know nothing of that.
            if (IsBot(player))
                time -= 5 * IN_MILLISECONDS;
        }
    }

    void BurnFuses(uint32 diff)
    {
        GuidVector burnt;
        for (Fuse& fuse : _fuses)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, fuse.player);
            if (!player || !player->IsAlive())
            {
                fuse.left = 0;
                continue;
            }

            fuse.left -= int32(diff * TimeRate(player->GetPosition(), SlowRate));
            if (fuse.left <= 0)
                burnt.push_back(fuse.player);
            else if (Aura* aura = GetAuraFor(player, SPELL_CONFLEXIVE_BURST_FUSE))
                if (std::abs(aura->GetDuration() - fuse.left) > 500)
                    aura->SetDuration(fuse.left);
        }
        std::erase_if(_fuses, [](Fuse const& fuse) { return fuse.left <= 0; });

        for (ObjectGuid const& guid : burnt)
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
            {
                RemoveAuraFor(player, SPELL_CONFLEXIVE_BURST_FUSE);
                Explode(player, SPELL_CONFLEXIVE_BURST_HIT, 0.0f, 12);
            }
    }

    std::vector<Deed> _past;                        // what she has cast herself
    std::vector<Deed> _echoes;                      // what comes again in this pass, in order
    std::vector<Position> _landings;
    std::vector<Ring> _rings;
    std::vector<Fuse> _fuses;
    std::unordered_map<uint32, uint8> _casts;       // event, how often in this pass
    std::size_t _nextEcho = 0;
    uint32 _passTime = 0;
    uint32 _passLimit = 0;
    uint32 _ringTimer = 0;
    uint32 _lastKill = 0;
    uint8 _pass = 1;
    bool _isAway = true;                            // in the Nightwell or on the way there
    bool _mustRewind = false;
    bool _isTerminating = false;
    bool _hadGuards = false;
};

// 105299 - Recursive Elemental, 105301 - Expedient Elemental
struct npc_elisande_elemental : public NightholdAddAI
{
    npc_elisande_elemental(Creature* creature) : NightholdAddAI(creature)
    {
        // The slow one stands where it has come out.
        if (IsRecursive())
            me->SetCombatMovement(false);
    }

    void JustEngagedWith(Unit* /*who*/) override { events.ScheduleEvent(EVENT_ELEMENTAL_CAST, 1s); }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId != EVENT_ELEMENTAL_CAST)
            return;

        events.Repeat(IsRecursive() ? 4000ms : 4500ms);
        if (IsRecursive())
            CastStronger(SPELL_BLAST, me->GetVictim());
        else
            CastStronger(SPELL_EXOTHERMIC_RELEASE, me);
    }

private:
    bool IsRecursive() const { return me->GetEntry() == NPC_RECURSIVE_ELEMENTAL; }

    // Every cast leaves a stack that makes the next one 5 percent stronger. A raid of bots may be slow to kill it.
    void CastStronger(uint32 spellId, Unit* target)
    {
        Aura const* growth = GetAuraFor(me, spellId);
        uint32 stacks = growth ? growth->GetStackAmount() : 0;
        if (IsMostlyBots(me->GetMap()))
            stacks = std::min<uint32>(stacks, 5);

        me->CastCustomSpell(spellId, SPELLVALUE_BASE_POINT0, int32(AmountOf(me, spellId) * (1.0f + 0.05f * stacks)),
            target, false);
    }
};

void AddSC_dc_boss_elisande()
{
    RegisterNightholdCreatureAI(boss_elisande);
    RegisterNightholdCreatureAI(npc_elisande_elemental);
}
