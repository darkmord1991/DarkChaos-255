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
 * Nithogg (107023), a storm dragon of Stormheim. Journal encounter 1749, quest 42270.
 *
 * Ported from the LegionCore 7.3.5 scripts (zone_stormheim.cpp and world_boss_nithogg.cpp, TrinityCore based).
 *
 * His breath doubles the next one for half a minute, so two tanks take turns. Lightning storms wander over the field.
 * Static Charge bursts after five seconds and leaves an orb behind, which makes a Lightning Rod of a player and
 * follows until it arrives or the rod is over. Each time he has lost a fifth of his health, lightning strikes where
 * everybody stands.
 *
 *   boss_nithogg_dc                 107023
 *   npc_nithogg_storm_dc            107338
 *   npc_nithogg_orb_dc              107353
 */

#include "CreatureScript.h"
#include "legion_world_bosses_dc.h"

using namespace DCLegionWB;

namespace
{
enum NithoggSpells
{
    SPELL_TAIL_LASH             = 212836,
    SPELL_STORM_BREATH          = 212852,
    SPELL_ELECTRICAL_STORM      = 212867,
    SPELL_ELECTRICAL_STORM_BOLT = 212872,
    SPELL_ELECTRICAL_STORM_LOOK = 212877,
    SPELL_ELECTRICAL_STORM_BURN = 212884,
    SPELL_STATIC_CHARGE         = 212887,
    SPELL_STATIC_ORB_LOOK       = 212915,
    SPELL_LIGHTNING_ROD         = 212943,
    SPELL_UNSTABLE_EXPLOSION    = 212948,
    SPELL_CRACKLING_JOLT        = 212841,
    SPELL_LIGHTNING_MARK        = 212889
};

enum NithoggEvents
{
    EVENT_TAIL_LASH             = 1,
    EVENT_STORM_BREATH,
    EVENT_ELECTRICAL_STORM,
    EVENT_STATIC_CHARGE,
    EVENT_CRACKLING_JOLT
};

enum NithoggTexts : uint8
{
    WARN_CRACKLING_JOLT         = 0
};

constexpr float FightRange = 100.0f;

constexpr std::size_t StormsAtOnce = 3;
constexpr float StormRadius = 9.0f;                 // so wide is its look
constexpr float StormBoltSpeed = 20.0f;             // yards in a second
constexpr Milliseconds StormTime = 20s;
constexpr float StormWalk = 7.0f;

constexpr std::size_t ChargesAtOnce = 5;
constexpr Milliseconds ChargeTime = 5s;

constexpr Milliseconds OrbTime = 20s;
constexpr Milliseconds OrbRest = 2s;
constexpr float OrbSight = 70.0f;
constexpr float OrbReach = 4.0f;
constexpr float OrbSpeed = 0.7f;

constexpr int32 JoltStep = 20;                      // per cent of his health
constexpr float JoltRadius = 4.0f;
constexpr Milliseconds JoltTime = 2500ms;
}

struct boss_nithogg_dc : public LegionBossAI
{
    boss_nithogg_dc(Creature* creature) : LegionBossAI(creature) { }

    void StartBoss() override
    {
        _joltBelow = 100 - JoltStep;
        events.ScheduleEvent(EVENT_TAIL_LASH, 5s);
        events.ScheduleEvent(EVENT_STORM_BREATH, 20s, 21s);
        events.ScheduleEvent(EVENT_ELECTRICAL_STORM, 30s);
        events.ScheduleEvent(EVENT_STATIC_CHARGE, 41s);
        events.ScheduleEvent(EVENT_CRACKLING_JOLT, 1s);
    }

    void RunEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_TAIL_LASH:
                DoCastSelf(SPELL_TAIL_LASH);
                events.ScheduleEvent(EVENT_TAIL_LASH, 7s, 10s);
                break;
            case EVENT_STORM_BREATH:
                if (Unit* victim = me->GetVictim())
                    aimed.Start(me, victim, SPELL_STORM_BREATH);

                events.ScheduleEvent(EVENT_STORM_BREATH, 20s, 21s);
                break;
            case EVENT_ELECTRICAL_STORM:
                DoCastSelf(SPELL_ELECTRICAL_STORM);
                events.ScheduleEvent(EVENT_ELECTRICAL_STORM, 30s);
                break;
            case EVENT_STATIC_CHARGE:
                for (Player* player : PickFighters(me, FightRange, ChargesAtOnce))
                    Charge(player);

                events.ScheduleEvent(EVENT_STATIC_CHARGE, 41s);
                break;
            case EVENT_CRACKLING_JOLT:
                if (_joltBelow > 0 && me->HealthBelowPct(_joltBelow))
                {
                    _joltBelow -= JoltStep;
                    CracklingJolt();
                }
                events.ScheduleEvent(EVENT_CRACKLING_JOLT, 1s);
                break;
            default:
                break;
        }
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_ELECTRICAL_STORM)
            return;

        for (Player* player : PickFighters(me, FightRange, StormsAtOnce))
        {
            Position const where = GroundPoint(player, frand(2.0f, 8.0f), RandomAngle());
            CastAt(me, where, SPELL_ELECTRICAL_STORM_BOLT);
            LaterInFight(me, FlightTime(me, where, StormBoltSpeed), [where](Creature* nithogg)
            {
                SummonHelper(nithogg, NPC_NITHOGG_STORM, where, StormTime);
            });
        }
    }

private:
    // The blow around the bearer comes with the end of the charge, by the spell itself.
    void Charge(Player* player)
    {
        DoCast(player, SPELL_STATIC_CHARGE, true);
        LaterInFight(me, ChargeTime, [guid = player->GetGUID()](Creature* nithogg)
        {
            if (Player* bearer = ObjectAccessor::GetPlayer(*nithogg, guid))
                SummonHelper(nithogg, NPC_NITHOGG_ORB, bearer->GetPosition(), OrbTime);
        });
    }

    void CracklingJolt()
    {
        Talk(WARN_CRACKLING_JOLT);
        for (Player* player : FightersNear(me, me, FightRange))
            StrikeAt(me, player->GetPosition(), JoltRadius, JoltTime, SPELL_LIGHTNING_MARK, SPELL_CRACKLING_JOLT);
    }

    int32 _joltBelow = 0;
};

struct npc_nithogg_storm_dc : public AreaAI
{
    npc_nithogg_storm_dc(Creature* creature) : AreaAI(creature, SPELL_ELECTRICAL_STORM_LOOK, StormRadius, 1s) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        AreaAI::IsSummonedBy(summoner);
        me->GetMotionMaster()->MoveRandom(StormWalk);
    }

    void Touch(Player* player, Creature* /*boss*/) override
    {
        HoldBurning(me, player, SPELL_ELECTRICAL_STORM_BURN, 2200ms);
    }
};

// A ball of lightning. It rests for a moment, then makes a Lightning Rod of a player and goes there.
struct npc_nithogg_orb_dc : public PropAI
{
    npc_nithogg_orb_dc(Creature* creature) : PropAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_STATIC_ORB_LOOK, true);
        me->SetSpeedRate(MOVE_RUN, OrbSpeed);
        _next = int32(OrbRest.count());
    }

    void UpdateAI(uint32 diff) override
    {
        _next -= int32(diff);
        if (_next > 0)
            return;

        _next = Interval;
        Creature* boss = BossOf(me);
        if (!boss || boss == me || !boss->IsAlive() || !boss->IsInCombat())
        {
            me->DespawnOrUnsummon();
            return;
        }

        if (_rod.IsEmpty())
            FindRod(boss);
        else if (Player* rod = ObjectAccessor::GetPlayer(*me, _rod);
            !rod || !rod->HasAura(SPELL_LIGHTNING_ROD) || me->GetExactDist(rod) <= OrbReach)
            Burst(rod);
    }

private:
    static constexpr int32 Interval = 300;

    void FindRod(Creature* boss)
    {
        std::vector<Player*> players = FightersNear(me, boss, OrbSight);
        std::erase_if(players, [](Player* player) { return player->HasAura(SPELL_LIGHTNING_ROD); });
        if (players.empty())
            return;

        Player* player = Acore::Containers::SelectRandomContainerElement(players);
        _rod = player->GetGUID();
        DoCast(player, SPELL_LIGHTNING_ROD, true);
        me->GetMotionMaster()->MoveFollow(player, 0.0f, 0.0f);
    }

    void Burst(Player* rod)
    {
        if (rod)
            rod->RemoveAurasDueToSpell(SPELL_LIGHTNING_ROD, me->GetGUID());

        me->GetMotionMaster()->Clear();
        me->StopMoving();
        DoCastSelf(SPELL_UNSTABLE_EXPLOSION, true);
        me->RemoveAurasDueToSpell(SPELL_STATIC_ORB_LOOK);
        me->DespawnOrUnsummon(1s);
        _next = std::numeric_limits<int32>::max();
    }

    ObjectGuid _rod;
    int32 _next = 0;
};

void AddSC_boss_nithogg_dc()
{
    RegisterCreatureAI(boss_nithogg_dc);
    RegisterCreatureAI(npc_nithogg_storm_dc);
    RegisterCreatureAI(npc_nithogg_orb_dc);
}
