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
 * The Nighthold - Chronomatic Anomaly
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheNighthold/boss_chronomatic_anomaly.cpp at 9fa16d1ff).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_chronomatic_anomaly           creature 104415
 *   npc_anomaly_time_particle          creature 104676, 114671
 *
 * It rules the flow of time: normal, slow and fast by turns, for everybody in the room. How long its debuffs last, how
 * fast its orbs fly and when what comes hangs on the flow. Chronometric Particles pile up on the one who holds it, and
 * nine of them burst. Time Release has to be healed away, or the raid takes what is left of it. A Time Bomb hurts less
 * the further away it goes off. Temporal Orbs run out of the Nightwell in two rings. Every flow ends with Power
 * Overwhelming, a channel that hits harder with every pulse and never ends by itself: a Waning Time Particle leaves a
 * Temporal Rift when it dies, and whoever has picked that up breaks the channel by coming close.
 *
 * DC deltas vs LegionCore:
 *   * Bubbles of slow and fast time drift round the Nightwell; whoever stands in one has its time and not the room's.
 *     Legion's Anomaly has none.
 *   * Orbs, bombs and what is left of a Time Release are worked out by the boss, not by area triggers and scripts of
 *     the spells.
 *   * A rift is walked into, not clicked, and the smash needs no extra button: it comes when the bearer is close. If
 *     the bearer dies, the rift opens again there. There is never more than one.
 *   * With mostly bots one of them breaks the channel after the first pulse (after the third if a player is there).
 *     Bots carry at most five Particles.
 *   * The missiles of Burst of Time for the slow and the fast flow have changed places: the slow one has the longer
 *     flight now.
 *   * A Time Bomb of the slow flow lasts 35 seconds instead of 100, so that it goes off in its own flow.
 *   * It waits at its place instead of walking round the Nightwell.
 *   * Mythic only and not ported: the flow that turns fast in the middle, two bombs and two particles at a time.
 */

#include "the_nighthold_dc.h"
#include "SpellAuraEffects.h"

using namespace Nighthold;
using namespace DCNighthold;

namespace
{
enum AnomalySpells
{
    SPELL_SPEED_SLOW                = 207011,
    SPELL_SPEED_NORMAL              = 207012,
    SPELL_SPEED_FAST                = 207013,
    SPELL_BUBBLE_SLOW               = 209881,       // the looks of the two bubbles
    SPELL_BUBBLE_FAST               = 209882,
    SPELL_BURST_OF_TIME             = 219984,       // the throw, then a missile for each flow and the blow
    SPELL_BURST_OF_TIME_NORMAL      = 206613,
    SPELL_BURST_OF_TIME_SLOW        = 214050,       // six seconds of flight
    SPELL_BURST_OF_TIME_FAST        = 214049,       // two
    SPELL_BURST_OF_TIME_HIT         = 206612,
    SPELL_CHRONOMETRIC_PARTICLES    = 206607,
    SPELL_CHRONOMETRIC_OVERLOAD     = 207491,
    SPELL_TIME_RELEASE_MISSILE      = 206610,       // knows how much healing is absorbed
    SPELL_TIME_RELEASE              = 206609,
    SPELL_TIME_RELEASE_HIT          = 206608,
    SPELL_TIME_BOMB_MISSILE         = 206618,
    SPELL_TIME_BOMB                 = 206617,
    SPELL_TIME_BOMB_HIT             = 206615,
    SPELL_TEMPORAL_ORBS             = 219815,       // on the Nightwell, until the first ring comes
    SPELL_TEMPORAL_ORB_LOOK         = 212874,
    SPELL_TEMPORAL_ORB_HIT          = 205707,
    SPELL_POWER_OVERWHELMING        = 211927,
    SPELL_POWER_OVERWHELMING_PULSE  = 219823,       // stacks on it
    SPELL_TEMPORAL_RIFT             = 212090,
    SPELL_TEMPORAL_CHARGE           = 212099,       // on the bearer of the rift
    SPELL_TEMPORAL_SMASH_LOOK       = 212115,
    SPELL_TEMPORAL_SMASH            = 222283,       // on the Anomaly: takes more damage

    // Waning Time Particle, Fragmented Time Particle
    SPELL_WARP_NIGHTWELL_BIG        = 207228,
    SPELL_WARP_NIGHTWELL_SMALL      = 228335,
    SPELL_CHRONOMATE                = 219808
};

uint32 const SpellBerserk           = 47008;        // stock

enum AnomalyTexts
{
    SAY_AGGRO                       = 0,
    SAY_TIME_NORMAL                 = 1,
    SAY_TIME_CHANGES                = 2,
    SAY_PARTICLE                    = 3,
    SAY_TEMPORAL_ORBS               = 4,
    SAY_POWER_OVERWHELMING          = 5,
    SAY_DEATH                       = 6,
    SAY_TIME_SLOW                   = 7,
    SAY_TIME_SLOW_YELL              = 8,
    SAY_TIME_FAST                   = 9,
    SAY_KILL                        = 108,
    SAY_TIME_BOMB                   = 131
};

enum AnomalyEvents
{
    EVENT_BURST                     = 1,
    EVENT_PARTICLES,
    EVENT_RELEASE,
    EVENT_BOMB,
    EVENT_ADD,
    EVENT_ORBS,
    EVENT_OVERWHELMING,

    EVENT_WARP,
    EVENT_CHRONOMATE
};

enum AnomalyFlows : uint8
{
    FLOW_NORMAL,
    FLOW_SLOW,
    FLOW_FAST,
    FLOW_COUNT
};

using Schedule = std::vector<std::pair<Seconds, AnomalyEvents>>;

struct FlowOfTime
{
    uint32 speed;                   // the aura of everybody in the room
    uint32 burst;                   // the missile of Burst of Time
    Milliseconds particles;         // how long the debuffs last
    Milliseconds release;
    Milliseconds releaseHeroic;
    Milliseconds bomb;
    Schedule normal;                // from the beginning of the flow
    Schedule heroic;
};

FlowOfTime const Flows[FLOW_COUNT] =
{
    {
        SPELL_SPEED_NORMAL, SPELL_BURST_OF_TIME_NORMAL, 30s, 20s, 18s, 20s,
        { { 8s, EVENT_RELEASE }, { 24s, EVENT_RELEASE }, { 28s, EVENT_ADD }, { 35s, EVENT_BOMB }, { 48s, EVENT_ORBS },
          { 60s, EVENT_OVERWHELMING } },
        { { 8s, EVENT_RELEASE }, { 23s, EVENT_ADD }, { 28s, EVENT_BOMB }, { 33s, EVENT_BOMB }, { 38s, EVENT_ORBS },
          { 38s, EVENT_RELEASE }, { 53s, EVENT_OVERWHELMING } }
    },
    {
        SPELL_SPEED_SLOW, SPELL_BURST_OF_TIME_SLOW, 120s, 35s, 30s, 35s,
        { { 5s, EVENT_RELEASE }, { 20s, EVENT_BOMB }, { 30s, EVENT_ORBS }, { 38s, EVENT_ADD },
          { 60s, EVENT_OVERWHELMING } },
        { { 10s, EVENT_RELEASE }, { 15s, EVENT_RELEASE }, { 15s, EVENT_BOMB }, { 20s, EVENT_ORBS },
          { 35s, EVENT_ORBS }, { 35s, EVENT_BOMB }, { 43s, EVENT_ADD }, { 53s, EVENT_OVERWHELMING } }
    },
    {
        SPELL_SPEED_FAST, SPELL_BURST_OF_TIME_FAST, 15s, 12s, 10s, 6s,
        { { 10s, EVENT_RELEASE }, { 15s, EVENT_ORBS }, { 28s, EVENT_ADD }, { 60s, EVENT_OVERWHELMING } },
        { { 5s, EVENT_RELEASE }, { 17s, EVENT_BOMB }, { 38s, EVENT_ADD }, { 47s, EVENT_BOMB },
          { 53s, EVENT_OVERWHELMING } }
    }
};

Position const ArenaCenter          = { 276.35f, 3136.08f, -236.95f };      // the Nightwell
float const ArenaRadius             = 55.0f;
float const ArenaHeight             = -236.95f;
uint32 const EnrageTime             = 10 * MINUTE * IN_MILLISECONDS;

// Where a particle can fall down
std::pair<float, float> const ParticlePlaces[] =
{
    { 236.42f, 3108.52f }, { 277.72f, 3087.88f }, { 315.29f, 3163.98f }, { 232.46f, 3156.74f },
    { 228.15f, 3132.27f }, { 248.43f, 3175.77f }, { 254.49f, 3093.32f }, { 271.78f, 3184.27f },
    { 296.25f, 3179.95f }, { 303.50f, 3097.13f }, { 319.47f, 3116.16f }, { 323.78f, 3140.63f }
};

float const BubbleRadius            = 10.0f;
float const BubbleSpeed             = 2.0f;
Milliseconds const BubbleTime       = 34s;          // the look of the fast one lasts 35 seconds
Milliseconds const BubbleStep       = 4s;           // one leg of their way round the Nightwell

uint8 const ParticlesToBurst        = 9;
uint8 const ParticlesToChange       = 4;            // then another bot takes the Anomaly
uint8 const ParticlesOnBot          = 5;

float const OrbStart                = 20.0f;        // yards from the Nightwell
float const OrbSpeed                = 5.25f;
float const OrbReach                = 2.2f;
uint8 const OrbsPerRing             = 20;
float const OrbGap                  = 2.0f * float(M_PI) / OrbsPerRing;
uint32 const OrbTime                = 7000;
uint32 const OrbStep                = 250;

float const RiftRadius              = 2.5f;
float const SmashRange              = 8.0f;
uint8 const PulsesForBots           = 6;            // the channel of a raid of bots ends with this one at the latest

// An aura whose end the boss has to see: this is its last look at it.
int32 const LastLook                = 1200;
}

// 104415 - Chronomatic Anomaly
struct boss_chronomatic_anomaly : public NightholdBossAI
{
    boss_chronomatic_anomaly(Creature* creature) : NightholdBossAI(creature, DATA_ANOMALY, ArenaCenter, ArenaRadius) { }

    void Reset() override
    {
        NightholdBossAI::Reset();
        me->SetReactState(REACT_DEFENSIVE);
        _rings.clear();
        _nightwell.Clear();
        _bearer.Clear();
        _flow = FLOW_NORMAL;
        _pulses = 0;
        _isOverwhelming = false;
        _isBerserk = false;
    }

    void JustEngagedWith(Unit* who) override
    {
        NightholdBossAI::JustEngagedWith(who);
        if (!IsFighting())
            return;

        me->SetReactState(REACT_AGGRESSIVE);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        if (Creature* nightwell = PlaceMark(me, ArenaCenter, 0ms, 0))
            _nightwell = nightwell->GetGUID();

        StartFlow(FLOW_NORMAL);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            EverySecond();
            context.Repeat(1s);
        });
        scheduler.Schedule(BubbleStep, [this](TaskContext context)
        {
            MoveBubbles();
            context.Repeat(BubbleStep);
        });
        scheduler.Schedule(Milliseconds(OrbStep), [this](TaskContext context)
        {
            MoveRings();
            context.Repeat(Milliseconds(OrbStep));
        });
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer() && roll_chance_i(30))
            DCPandaria::SayIfText(me, SAY_KILL);
    }

    void JustDied(Unit* killer) override
    {
        NightholdBossAI::JustDied(killer);
        DCPandaria::SayIfText(me, SAY_DEATH);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        NightholdBossAI::OnSpellCast(spell);
        if (spell->Id == SpellFor(me, SPELL_POWER_OVERWHELMING) && !_isOverwhelming)
            BeginOverwhelming();
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() != NPC_WANING_TIME_PARTICLE || !IsFighting())
            return;

        OpenRift(summon->GetPosition());
        std::size_t const count = OnePer(me->GetMap(), 6, 2, 4);
        for (std::size_t i = 0; i < count; ++i)
            SummonParticle(NPC_FRAGMENTED_TIME,
                GroundPoint(me, summon->GetPosition(), 6.0f, 2.0f * float(M_PI) * i / count));
    }

    void UpdateAI(uint32 diff) override
    {
        if (!RunFight(diff))
            return;

        if (!_isBerserk && IsTimeUp(EnrageTime))
        {
            _isBerserk = true;
            DoCastSelf(SpellBerserk, true);
        }

        RunEvents();
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BURST:
                events.Repeat(IsHeroic() ? 4s : 5s);
                ThrowBursts();
                break;
            case EVENT_PARTICLES:
                events.Repeat(6s);
                ThrowParticles();
                break;
            case EVENT_RELEASE:
                ReleaseTime();
                break;
            case EVENT_BOMB:
                PlantBomb();
                break;
            case EVENT_ADD:
                DropParticle();
                break;
            case EVENT_ORBS:
                DCPandaria::SayIfText(me, SAY_TEMPORAL_ORBS);
                SendOrbs();
                break;
            case EVENT_OVERWHELMING:
                // Again if something breaks the cast. When it is done, the events of the flow are over.
                events.Repeat(8s);
                DCPandaria::SayIfText(me, SAY_POWER_OVERWHELMING);
                // The flow cannot end without it: if something stands between it and the Nightwell, on itself.
                if (me->CastSpell(GetNightwell(), SPELL_POWER_OVERWHELMING, false) != SPELL_CAST_OK)
                    DoCastSelf(SPELL_POWER_OVERWHELMING);
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        for (uint32 aura : { SPELL_SPEED_SLOW, SPELL_SPEED_NORMAL, SPELL_SPEED_FAST, SPELL_CHRONOMETRIC_PARTICLES,
            SPELL_TIME_RELEASE, SPELL_TIME_BOMB, SPELL_TEMPORAL_CHARGE })
            RemoveAuraFromPlayers(me, aura);
    }

private:
    // One ring of orbs. The marks are only what is seen of it.
    struct OrbRing
    {
        float angle;                // of its first orb
        uint32 age;
        GuidSet hit;
    };

    FlowOfTime const& Flow() const { return Flows[_flow]; }

    // The mark in the middle, the target of what goes to the Nightwell.
    Unit* GetNightwell()
    {
        if (Creature* nightwell = me->GetMap()->GetCreature(_nightwell))
            return nightwell;

        return me;
    }

    void EverySecond()
    {
        for (Player* player : Fighters())
            if (!IsInZone(*player, SPELL_SPEED_SLOW) && !IsInZone(*player, SPELL_SPEED_FAST))
                SetTime(player, Flow().speed);
        SetTime(me, Flow().speed);

        EndReleases();
        EndBombs();
        WatchRift();

        // Something has broken the channel: it goes on.
        if (_isOverwhelming && !me->HasUnitState(UNIT_STATE_CASTING))
            me->CastSpell(GetNightwell(), SPELL_POWER_OVERWHELMING, true);
    }

    // ---- the flow of time ------------------------------------------------------------------------------------------
    void StartFlow(uint8 flow)
    {
        _flow = flow;
        events.Reset();
        events.ScheduleEvent(EVENT_BURST, IsHeroic() ? 8s : 14s);
        events.ScheduleEvent(EVENT_PARTICLES, 10s);
        for (auto const& [time, eventId] : IsHeroic() ? Flow().heroic : Flow().normal)
            events.ScheduleEvent(eventId, time);

        switch (_flow)
        {
            case FLOW_NORMAL:
                DCPandaria::SayIfText(me, SAY_TIME_NORMAL);
                break;
            case FLOW_SLOW:
                DCPandaria::SayIfText(me, SAY_TIME_SLOW);
                DCPandaria::SayIfText(me, SAY_TIME_SLOW_YELL);
                break;
            case FLOW_FAST:
                DCPandaria::SayIfText(me, SAY_TIME_FAST);
                break;
            default:
                break;
        }
        // At the beginning of the fight it has just said something.
        if (_flow != FLOW_SLOW && _fightTime)
            DCPandaria::SayIfText(me, SAY_TIME_CHANGES);

        PlaceBubbles();
    }

    // One of the three times for as long as nobody says it again.
    void SetTime(Unit* unit, uint32 speed)
    {
        for (uint32 other : { SPELL_SPEED_SLOW, SPELL_SPEED_NORMAL, SPELL_SPEED_FAST })
            if (other != speed)
                RemoveAuraFor(unit, other);

        HoldAura(me, unit, speed, 2500ms);
    }

    // Fast ones to run to while time is slow, slow ones to keep out of while it is fast, both while it is normal.
    void PlaceBubbles()
    {
        for (uint32 speed : { SPELL_SPEED_SLOW, SPELL_SPEED_FAST })
            RemoveZones(speed);

        std::size_t const count = OnePer(me->GetMap(), 8, 2, 3);
        float const angle = RandomAngle();
        for (std::size_t i = 0; i < count; ++i)
        {
            bool const isSlow = _flow == FLOW_FAST || (_flow == FLOW_NORMAL && i % 2);
            uint32 const speed = isSlow ? SPELL_SPEED_SLOW : SPELL_SPEED_FAST;
            Position const place = GroundPoint(me, ArenaCenter, frand(22.0f, 34.0f),
                angle + 2.0f * float(M_PI) * i / count);
            AddZone(place, BubbleRadius, BubbleTime, isSlow ? SPELL_BUBBLE_SLOW : SPELL_BUBBLE_FAST, speed,
                [this, speed](Creature* /*mark*/, Player* player) { SetTime(player, speed); });
        }
        MoveBubbles();
    }

    void MoveBubbles()
    {
        std::vector<Creature*> bubbles = GetZoneMarks(SPELL_SPEED_SLOW);
        std::vector<Creature*> const fast = GetZoneMarks(SPELL_SPEED_FAST);
        bubbles.insert(bubbles.end(), fast.begin(), fast.end());
        if (bubbles.empty())
        {
            PlaceBubbles();
            return;
        }

        for (Creature* bubble : bubbles)
        {
            float const distance = ArenaCenter.GetExactDist2d(bubble);
            // Half a second more than a leg takes, so that they never stand still.
            float const way = BubbleSpeed * (float(BubbleStep.count()) / IN_MILLISECONDS + 0.5f);
            Position const goal = GroundPoint(me, ArenaCenter, distance, ArenaCenter.GetAngle(bubble) + way / distance);
            FlyTo(bubble, goal, BubbleSpeed);
        }
    }

    // ---- its attacks -----------------------------------------------------------------------------------------------
    // Orbs that fly to the places where some players stand now: the slower time runs, the longer they take.
    void ThrowBursts()
    {
        SpellInfo const* missile = sSpellMgr->GetSpellInfo(Flow().burst);
        if (!missile)
            return;

        DoCastSelf(SPELL_BURST_OF_TIME, true);
        for (Player* player : PickVictims(me, 2.0f * ArenaRadius, OnePer(me->GetMap(), 6, 3, 5)))
        {
            Position const place = player->GetPosition();
            me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), missile->Id, true);
            float const flight = me->GetExactDist(&place) / std::max(missile->Speed, 1.0f);
            scheduler.Schedule(Milliseconds(uint32(flight * IN_MILLISECONDS)), [this, place](TaskContext /*context*/)
            {
                if (IsFighting())
                    me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                        SPELL_BURST_OF_TIME_HIT, true);
            });
        }
    }

    void ThrowParticles()
    {
        Unit* victim = me->GetVictim();
        if (!victim || !me->IsWithinDistInMap(victim, 20.0f))
            return;

        me->CastSpell(victim, SPELL_CHRONOMETRIC_PARTICLES, true);
        Aura* particles = GetAuraFor(victim, SPELL_CHRONOMETRIC_PARTICLES);
        if (!particles)
            return;

        SetTimeLeft(particles, Flow().particles);
        if (!IsBot(victim))
        {
            if (particles->GetStackAmount() >= ParticlesToBurst)
                me->CastSpell(victim, SPELL_CHRONOMETRIC_OVERLOAD, true);
        }
        else if (particles->GetStackAmount() > ParticlesOnBot)
            particles->SetStackAmount(ParticlesOnBot);

        RelieveTank(me, SPELL_CHRONOMETRIC_PARTICLES, ParticlesToChange, ArenaRadius);
    }

    static void SetTimeLeft(Aura* aura, Milliseconds time)
    {
        aura->SetMaxDuration(int32(time.count()));
        aura->SetDuration(int32(time.count()));
    }

    // Everybody while time is slow; on heroic that is two halves of the raid.
    std::size_t ReleaseCount() const
    {
        switch (_flow)
        {
            case FLOW_NORMAL:
                return OnePer(me->GetMap(), 5, 2, 5);
            case FLOW_FAST:
                return OnePer(me->GetMap(), 8, 1, 3);
            default:
                return IsHeroic() ? (RaidSize(me->GetMap()) + 1) / 2 : RaidSize(me->GetMap());
        }
    }

    void ReleaseTime()
    {
        int32 const amount = LegionAmount(float(ValueOf(me, SPELL_TIME_RELEASE_MISSILE)));
        for (Player* player : PickVictims(me, 2.0f * ArenaRadius, ReleaseCount(), SPELL_TIME_RELEASE))
        {
            me->CastSpell(player, SPELL_TIME_RELEASE_MISSILE, true);
            Aura* release = me->AddAura(SpellFor(me, SPELL_TIME_RELEASE), player);
            if (!release)
                continue;

            SetTimeLeft(release, IsHeroic() ? Flow().releaseHeroic : Flow().release);
            if (AuraEffect* absorb = release->GetEffect(EFFECT_0))
                absorb->SetAmount(amount);
        }
    }

    // What nobody has healed away comes down on everybody, all that ends in the same second at once.
    void EndReleases()
    {
        int32 left = 0;
        for (Player* player : Fighters())
        {
            Aura* release = GetAuraFor(player, SPELL_TIME_RELEASE);
            if (!release || release->GetDuration() > LastLook)
                continue;

            if (AuraEffect const* absorb = release->GetEffect(EFFECT_0))
                left += absorb->GetAmount();
            me->CastSpell(player, SPELL_TIME_RELEASE_HIT, true);
            RemoveAuraFor(player, SPELL_TIME_RELEASE);
        }

        if (left <= 0)
            return;

        for (Player* player : Fighters())
        {
            int32 const damage = std::min<int32>(left, int32(player->CountPctFromMaxHealth(45)));
            StrikeFor(me, player, SPELL_TIME_RELEASE_HIT, SpareBot(player, damage, 15));
        }
    }

    void PlantBomb()
    {
        Player* player = PickFarFighter(me, ArenaCenter, ArenaRadius);
        if (!player)
            return;

        DCPandaria::SayIfText(me, SAY_TIME_BOMB, player);
        me->CastSpell(player, SPELL_TIME_BOMB_MISSILE, true);
        if (Aura* bomb = me->AddAura(SpellFor(me, SPELL_TIME_BOMB), player))
            SetTimeLeft(bomb, Flow().bomb);
    }

    // The whole amount beside it, less than a third at the other end of the room.
    void EndBombs()
    {
        for (Player* bearer : Fighters())
        {
            Aura* bomb = GetAuraFor(bearer, SPELL_TIME_BOMB);
            if (!bomb || bomb->GetDuration() > LastLook)
                continue;

            RemoveAuraFor(bearer, SPELL_TIME_BOMB);
            me->CastSpell(bearer, SPELL_TIME_BOMB_HIT, true);
            Position const place = bearer->GetPosition();
            float const amount = float(ValueOf(me, SPELL_TIME_BOMB_HIT));
            for (Player* player : Fighters())
            {
                float const share = std::max(1.0f - 0.7f * player->GetExactDist2d(&place) / 100.0f, 0.3f);
                StrikeFor(me, player, SPELL_TIME_BOMB_HIT, SpareBot(player, LegionAmount(amount * share), 12));
            }
        }
    }

    // ---- Temporal Orbs ---------------------------------------------------------------------------------------------
    // The second ring runs through the gaps of the first.
    void SendOrbs()
    {
        me->CastSpell(GetNightwell(), SPELL_TEMPORAL_ORBS, true);
        float const angle = RandomAngle();
        scheduler.Schedule(6s, [this, angle](TaskContext /*context*/) { SendRing(angle); });
        scheduler.Schedule(8s, [this, angle](TaskContext /*context*/) { SendRing(angle + OrbGap / 2.0f); });
    }

    void SendRing(float angle)
    {
        _rings.push_back({ angle, 0, {} });
        float const end = OrbStart + OrbSpeed * OrbTime / IN_MILLISECONDS;
        for (uint8 i = 0; i < OrbsPerRing; ++i)
        {
            Position const start = PointFrom(ArenaCenter, OrbStart, angle + i * OrbGap);
            if (Creature* orb = PlaceMark(me, start, Milliseconds(OrbTime), SPELL_TEMPORAL_ORB_LOOK))
                FlyTo(orb, PointFrom(ArenaCenter, end, angle + i * OrbGap), OrbSpeed);
        }
    }

    // A ring hits a player once.
    void MoveRings()
    {
        for (OrbRing& ring : _rings)
        {
            ring.age += OrbStep;
            float const radius = OrbStart + OrbSpeed * ring.age / IN_MILLISECONDS;
            for (Player* player : Fighters())
            {
                float const distance = ArenaCenter.GetExactDist2d(player);
                float const beside = distance * std::remainder(ArenaCenter.GetAngle(player) - ring.angle, OrbGap);
                if (std::abs(distance - radius) <= OrbReach && std::abs(beside) <= OrbReach
                    && ring.hit.insert(player->GetGUID()).second)
                    Strike(me, player, SPELL_TEMPORAL_ORB_HIT, 7);
            }
        }

        std::erase_if(_rings, [](OrbRing const& ring) { return ring.age >= OrbTime; });
    }

    // ---- the particles and their rift ------------------------------------------------------------------------------
    void SummonParticle(uint32 entry, Position place)
    {
        place.SetOrientation(place.GetAngle(&ArenaCenter));
        me->SummonCreature(entry, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3 * IN_MILLISECONDS);
    }

    // Neither beside the Anomaly nor at the other end of the room. A raid that leaves two of them alive gets no third.
    void DropParticle()
    {
        if (CountAlive(NPC_WANING_TIME_PARTICLE) >= 2)
            return;

        std::vector<Position> places;
        for (auto const& [x, y] : ParticlePlaces)
            places.emplace_back(x, y, ArenaHeight);
        std::sort(places.begin(), places.end(), [this](Position const& left, Position const& right)
        {
            return me->GetExactDist2d(&left) < me->GetExactDist2d(&right);
        });

        DCPandaria::SayIfText(me, SAY_PARTICLE);
        SummonParticle(NPC_WANING_TIME_PARTICLE, places[urand(5, 6)]);
    }

    bool HasRift() const { return !_bearer.IsEmpty() || !GetZoneMarks(SPELL_TEMPORAL_RIFT).empty(); }

    void OpenRift(Position const& place)
    {
        if (HasRift())
            return;

        AddZone(place, RiftRadius, 10min, SPELL_TEMPORAL_RIFT, SPELL_TEMPORAL_RIFT,
            [this](Creature* /*mark*/, Player* player)
            {
                if (_bearer.IsEmpty() && !IsBot(player))
                    TakeRift(player);
            });
    }

    void TakeRift(Player* player)
    {
        if (!me->AddAura(SpellFor(me, SPELL_TEMPORAL_CHARGE), player))
            return;

        _bearer = player->GetGUID();
        _bearerPlace = player->GetPosition();
        RemoveZones(SPELL_TEMPORAL_RIFT);
    }

    void WatchRift()
    {
        if (!_bearer.IsEmpty())
        {
            Player* bearer = ObjectAccessor::GetPlayer(*me, _bearer);
            if (!bearer || !bearer->IsAlive() || !HasAuraFor(bearer, SPELL_TEMPORAL_CHARGE))
            {
                _bearer.Clear();
                OpenRift(_bearerPlace);
                return;
            }

            // Never where the raid cannot come to
            if (bearer->IsWithinDist2d(&ArenaCenter, ArenaRadius - 5.0f))
                _bearerPlace = bearer->GetPosition();
            if (_isOverwhelming && me->IsWithinDistInMap(bearer, SmashRange))
                Smash(bearer);
            return;
        }

        // Bots neither take a rift nor know what it is good for.
        uint32 const patience = HasHuman(me->GetMap(), ArenaCenter, ArenaRadius) ? 3 : 1;
        if (!_isOverwhelming || _pulses < patience || !HasRift() || !IsMostlyBots(me->GetMap()))
            return;

        if (Player* bot = PickFighter(me->GetMap(), ArenaCenter, ArenaRadius, [this](Player* player)
            { return IsBot(player) && player != me->GetVictim(); }))
            Smash(bot);
    }

    // ---- Power Overwhelming ----------------------------------------------------------------------------------------
    void BeginOverwhelming()
    {
        _isOverwhelming = true;
        _pulses = 0;
        events.Reset();
        // There is always a way to end it.
        if (!HasRift() && !CountAlive(NPC_WANING_TIME_PARTICLE))
            DropParticle();

        scheduler.Schedule(5s, [this](TaskContext context)
        {
            if (!_isOverwhelming)
                return;

            PulseOverwhelming();
            context.Repeat(5s);
        });
    }

    // Each pulse hits by 15 percent of the first one harder than the last.
    void PulseOverwhelming()
    {
        int32 const amount = LegionAmount(ValueOf(me, SPELL_POWER_OVERWHELMING_PULSE, EFFECT_1)
            * (1.0f + 0.15f * _pulses));
        ++_pulses;
        DoCastSelf(SPELL_POWER_OVERWHELMING_PULSE, true);
        for (Player* player : Fighters())
            StrikeFor(me, player, SPELL_POWER_OVERWHELMING_PULSE, SpareBot(player, amount, 12));

        if (_pulses >= PulsesForBots && IsMostlyBots(me->GetMap()))
            Smash(me);
    }

    // The end of the channel and of the flow.
    void Smash(Unit* smasher)
    {
        _isOverwhelming = false;
        me->InterruptNonMeleeSpells(false);
        RemoveAuraFor(me, SPELL_POWER_OVERWHELMING_PULSE);
        smasher->CastSpell(me, SPELL_TEMPORAL_SMASH_LOOK, true);
        DoCastSelf(SPELL_TEMPORAL_SMASH, true);

        // Who has smashed it has used up the rift.
        _bearer.Clear();
        RemoveAuraFromPlayers(me, SPELL_TEMPORAL_CHARGE);
        RemoveZones(SPELL_TEMPORAL_RIFT);
        scheduler.Schedule(1s, [this](TaskContext /*context*/) { StartFlow((_flow + 1) % FLOW_COUNT); });
    }

    std::vector<OrbRing> _rings;
    ObjectGuid _nightwell;
    ObjectGuid _bearer;
    Position _bearerPlace;
    uint32 _pulses = 0;
    uint8 _flow = FLOW_NORMAL;
    bool _isOverwhelming = false;
    bool _isBerserk = false;
};

// 104676 - Waning Time Particle, 114671 - Fragmented Time Particle
// They stand where they have come down and warp the Nightwell, stronger every time, until somebody kills them.
struct npc_anomaly_time_particle : public ScriptedAI
{
    npc_anomaly_time_particle(Creature* creature) : ScriptedAI(creature),
        _warp(creature->GetEntry() == NPC_WANING_TIME_PARTICLE ? SPELL_WARP_NIGHTWELL_BIG : SPELL_WARP_NIGHTWELL_SMALL)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        MakeSteadfast(me);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        // The second model of the big one is that of another creature.
        if (CreatureModel const* model = me->GetCreatureTemplate()->GetModelByIdx(0))
            me->SetDisplayId(model->CreatureDisplayID, model->DisplayScale);

        me->SetControlled(true, UNIT_STATE_ROOT);
        DoZoneInCombat(me, 120.0f);
        events.ScheduleEvent(EVENT_WARP, _warp == SPELL_WARP_NIGHTWELL_BIG ? 2s : 1s);
    }

    // The data of the warps lacks the flag that lets a kick break them. The big one strikes back at who has done it.
    void SpellHit(Unit* caster, SpellInfo const* spell) override
    {
        if (!spell->HasEffect(SPELL_EFFECT_INTERRUPT_CAST) || !me->HasUnitState(UNIT_STATE_CASTING) || IsSteady())
            return;

        me->InterruptNonMeleeSpells(false);
        if (_warp != SPELL_WARP_NIGHTWELL_BIG)
            return;

        _disturber = caster->GetGUID();
        events.RescheduleEvent(EVENT_CHRONOMATE, 1s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SpellFor(me, _warp))
            return;

        // 20 percent more each time on normal and 5 on heroic, up to four times as much
        float const factor = std::min(1.0f + (IsHeroic() ? 0.05f : 0.2f) * _warps, 4.0f);
        ++_warps;
        int32 const amount = LegionAmount(ValueOf(me, _warp, EFFECT_1) * factor);
        for (Player* player : GetFighters(me->GetMap(), ArenaCenter, ArenaRadius))
            StrikeFor(me, player, _warp, amount);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (events.ExecuteEvent())
        {
            case EVENT_WARP:
                events.Repeat(5s);
                if (IsSteady())
                {
                    me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_INTERRUPT_CAST, true);
                    me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_STUN, true);
                }
                FaceNow(me, me->GetAngle(&ArenaCenter));
                DoCastSelf(_warp);
                break;
            case EVENT_CHRONOMATE:
                if (Unit* disturber = ObjectAccessor::GetUnit(*me, _disturber))
                    if (disturber->IsAlive() && HealthAbovePct(30))
                        DoCast(disturber, SPELL_CHRONOMATE);
                break;
            default:
                break;
        }
    }

private:
    // A big one on heroic with less than a third of its health cannot be disturbed any more.
    bool IsSteady() const
    {
        return IsHeroic() && _warp == SPELL_WARP_NIGHTWELL_BIG && !HealthAbovePct(30);
    }

    EventMap events;
    ObjectGuid _disturber;
    uint32 const _warp;
    uint32 _warps = 0;
};

void AddSC_dc_boss_chronomatic_anomaly()
{
    RegisterNightholdCreatureAI(boss_chronomatic_anomaly);
    RegisterNightholdCreatureAI(npc_anomaly_time_particle);
}
