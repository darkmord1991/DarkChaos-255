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
 * Withered J'im (102075), a nightborne in a cave of southern Azsuna who drinks from a manashard. Journal encounter
 * 1796, quest 44287.
 *
 * Ported from the LegionCore 7.3.5 scripts (zone_azsuna.cpp and world_boss_withered_jim.cpp, TrinityCore based). Their
 * event numbers were mixed up, so that each ability came only once; here every one has its own timer.
 *
 * Nightshifted Bolts fall on two players a second for three seconds. Resonance makes him tougher for a while and lets
 * Unstable Resonances rise: whoever is near one that is not killed within twenty seconds is struck hard. Orbs of
 * Nightstable Energy beat every three seconds. Every half minute, five times in all, he draws a copy of himself out of
 * the shard: small and weak, but with the same bolts and orbs, and in number they are a danger.
 *
 *   boss_withered_jim_dc                102075
 *   npc_withered_jim_clone_dc           112350
 *   npc_withered_jim_resonance_dc       112313
 *   npc_withered_jim_nightstable_dc     112342
 */

#include "CreatureScript.h"
#include "legion_world_bosses_dc.h"

using namespace DCLegionWB;

namespace
{
enum JimSpells
{
    SPELL_WITHERED_PRESENCE     = 223599,
    SPELL_NIGHTSHIFTED_BOLTS    = 223623,
    SPELL_BOLT_MARK             = 223634,
    SPELL_BOLT_MISSILE          = 223628,
    SPELL_BOLT_HIT              = 223708,
    SPELL_RESONANCE             = 223614,
    SPELL_RESONANCE_BURST       = 223652,
    SPELL_NIGHTSTABLE_ENERGY    = 223689,
    SPELL_NIGHTSTABLE_LOOK      = 223686,
    SPELL_NIGHTSTABLE_BEAT      = 223685,
    SPELL_MORE                  = 223715,
    SPELL_MORE_ARRIVAL          = 223723
};

enum JimEvents
{
    EVENT_BOLTS                 = 1,
    EVENT_RESONANCE,
    EVENT_UNSTABLE_RESONANCE,
    EVENT_NIGHTSTABLE,
    EVENT_MORE,
    EVENT_BURST
};

constexpr float FightRange = 60.0f;

constexpr uint32 BoltRounds = 3;
constexpr float BoltRadius = 4.0f;
constexpr Milliseconds BoltTime = 2s;

constexpr uint32 ResonancesAtMost = 4;
constexpr Milliseconds ResonanceFuse = 20s;
constexpr Milliseconds NightstableTime = 9500ms;
constexpr uint32 ClonesAtMost = 5;

// Three rounds of bolts, a second apart: each at some players and at a place between them.
void ThrowBolts(Creature* caster, std::size_t players)
{
    Pulse(caster, 1s, [players, round = 0u](Unit* unit) mutable
    {
        Creature* caster = unit->ToCreature();
        Creature* boss = BossOf(caster);
        if (!boss || !boss->IsInCombat() || !caster->IsAlive() || !caster->IsInCombat())
            return false;

        std::vector<Position> places;
        for (Player* player : PickFighters(boss, FightRange, players))
            places.push_back(player->GetPosition());

        places.push_back(GroundPoint(boss, frand(8.0f, 25.0f), RandomAngle()));
        for (Position const& where : places)
        {
            StrikeAt(caster, where, BoltRadius, BoltTime, SPELL_BOLT_MARK, SPELL_BOLT_HIT);
            CastAt(caster, where, SPELL_BOLT_MISSILE);
        }

        return ++round < BoltRounds;
    });
}

void SummonOrbs(Creature* caster, std::size_t count)
{
    Creature* boss = BossOf(caster);
    if (!boss)
        return;

    for (Player* player : PickFighters(boss, FightRange, count))
        SummonHelper(caster, NPC_JIM_NIGHTSTABLE, player->GetPosition(), NightstableTime);
}
}

struct boss_withered_jim_dc : public LegionBossAI
{
    boss_withered_jim_dc(Creature* creature) : LegionBossAI(creature, 45.0f) { }

    void StartBoss() override
    {
        _clones = 0;
        events.ScheduleEvent(EVENT_BOLTS, 10s);
        events.ScheduleEvent(EVENT_NIGHTSTABLE, 17s);
        events.ScheduleEvent(EVENT_RESONANCE, 24s);
        events.ScheduleEvent(EVENT_MORE, 30s);
    }

    void RunEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BOLTS:
                DoCastSelf(SPELL_NIGHTSHIFTED_BOLTS);
                events.ScheduleEvent(EVENT_BOLTS, 25s, 30s);
                break;
            case EVENT_NIGHTSTABLE:
                DoCastSelf(SPELL_NIGHTSTABLE_ENERGY);
                events.ScheduleEvent(EVENT_NIGHTSTABLE, 29s, 34s);
                break;
            case EVENT_RESONANCE:
                DoCastSelf(SPELL_RESONANCE);
                for (uint32 i = 0; i < ResonancesAtMost; ++i)
                    events.ScheduleEvent(EVENT_UNSTABLE_RESONANCE, Milliseconds(3000 + 3500 * i));

                events.ScheduleEvent(EVENT_RESONANCE, 34s, 40s);
                break;
            case EVENT_UNSTABLE_RESONANCE:
                if (me->HasAura(SPELL_RESONANCE))
                    SummonHelper(me, NPC_JIM_RESONANCE, GroundPoint(me, frand(6.0f, 16.0f), RandomAngle()),
                        ResonanceFuse + 2s);
                break;
            case EVENT_MORE:
                DoCastSelf(SPELL_MORE);
                if (++_clones < ClonesAtMost)
                    events.ScheduleEvent(EVENT_MORE, 30s);
                break;
            default:
                break;
        }
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_NIGHTSHIFTED_BOLTS)
            ThrowBolts(me, 3);
        else if (spell->Id == SPELL_NIGHTSTABLE_ENERGY)
            SummonOrbs(me, 3);
    }

    void OnChannelFinished(SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_MORE || !me->IsAlive() || !me->IsInCombat())
            return;

        Position const where = GroundPoint(me, 5.0f, RandomAngle());
        CastAt(me, where, SPELL_MORE_ARRIVAL);
        me->SummonCreature(NPC_WITHERED_JIM_CLONE, where, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10 * IN_MILLISECONDS);
    }

private:
    uint32 _clones = 0;
};

struct npc_withered_jim_clone_dc : public BossAddAI
{
    npc_withered_jim_clone_dc(Creature* creature) : BossAddAI(creature) { }

    void StartAdd(Creature* /*boss*/) override
    {
        DoCastSelf(SPELL_WITHERED_PRESENCE, true);
        events.ScheduleEvent(EVENT_BOLTS, 8s, 18s);
        events.ScheduleEvent(EVENT_NIGHTSTABLE, 12s, 22s);
    }

    void RunEvent(uint32 eventId, Creature* /*boss*/) override
    {
        if (eventId == EVENT_BOLTS)
        {
            DoCastSelf(SPELL_NIGHTSHIFTED_BOLTS);
            events.ScheduleEvent(EVENT_BOLTS, 25s, 30s);
        }
        else if (eventId == EVENT_NIGHTSTABLE)
        {
            DoCastSelf(SPELL_NIGHTSTABLE_ENERGY);
            events.ScheduleEvent(EVENT_NIGHTSTABLE, 29s, 34s);
        }
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_NIGHTSHIFTED_BOLTS)
            ThrowBolts(me, 1);
        else if (spell->Id == SPELL_NIGHTSTABLE_ENERGY)
            SummonOrbs(me, 1);
    }
};

// Stands still and does nothing until its time is over. Killed before, it never bursts.
struct npc_withered_jim_resonance_dc : public BossAddAI
{
    npc_withered_jim_resonance_dc(Creature* creature) : BossAddAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void StartAdd(Creature* /*boss*/) override
    {
        events.ScheduleEvent(EVENT_BURST, ResonanceFuse);
    }

    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void RunEvent(uint32 eventId, Creature* /*boss*/) override
    {
        if (eventId != EVENT_BURST)
            return;

        DoCastSelf(SPELL_RESONANCE_BURST, true);
        me->DespawnOrUnsummon(500ms);
    }
};

struct npc_withered_jim_nightstable_dc : public AreaAI
{
    npc_withered_jim_nightstable_dc(Creature* creature) : AreaAI(creature, SPELL_NIGHTSTABLE_LOOK, 0.0f, 2s) { }

    // A second of cast, then the beat: every three seconds one.
    void Tick(Creature* /*boss*/) override
    {
        DoCastSelf(SPELL_NIGHTSTABLE_BEAT);
        SetInterval(3s);
    }
};

void AddSC_boss_withered_jim_dc()
{
    RegisterCreatureAI(boss_withered_jim_dc);
    RegisterCreatureAI(npc_withered_jim_clone_dc);
    RegisterCreatureAI(npc_withered_jim_resonance_dc);
    RegisterCreatureAI(npc_withered_jim_nightstable_dc);
}
