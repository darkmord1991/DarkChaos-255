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
 * Drugon the Frostblood (110378), a frost giant of Highmountain. Journal encounter 1789, quest 43448.
 *
 * Ported from the LegionCore 7.3.5 scripts (zone_highmountain.cpp and world_boss_drugon.cpp, TrinityCore based).
 *
 * Snow Crash strikes the ground in front of him. Avalanche throws a lump of ice at one player: whoever stays where it
 * lands is frozen, and it bursts into shards that fly on. Then something shiny catches his eye: he ploughs through the
 * field after one player for ten seconds, rams everybody aside, and shakes the player if he gets a hold of him.
 *
 *   boss_drugon_dc                  110378
 *   npc_drugon_avalanche_dc         110452
 */

#include "CreatureScript.h"
#include "legion_world_bosses_dc.h"

using namespace DCLegionWB;

namespace
{
enum DrugonSpells
{
    SPELL_ICE_HURL              = 219803,
    SPELL_SNOW_CRASH            = 219493,
    SPELL_SNOW_CRASH_HIT        = 219497,
    SPELL_AVALANCHE             = 219542,
    SPELL_AVALANCHE_HIT         = 219553,
    SPELL_FROZEN                = 219812,
    SPELL_SHARD                 = 219687,
    SPELL_SHARD_HIT             = 219691,
    SPELL_SNOW_PLOW             = 219601,
    SPELL_SNOW_PLOW_CHASED      = 219602,
    SPELL_SNOW_PLOW_RUN         = 219612,
    SPELL_SNOW_PLOW_RAM         = 219625,
    SPELL_SNOW_PLOW_SHAKE       = 219610,
    SPELL_FROST_MARK            = 217920       // the ring of Calamir's comets
};

enum DrugonEvents
{
    EVENT_ICE_HURL              = 1,
    EVENT_SNOW_CRASH,
    EVENT_AVALANCHE,
    EVENT_SNOW_PLOW
};

enum DrugonTexts : uint8
{
    SAY_SHINY                   = 0,
    SAY_BORED                   = 1
};

constexpr float FightRange = 60.0f;

constexpr float CrashDistance = 14.0f;
constexpr float CrashRadius = 12.0f;
constexpr Milliseconds CrashCastTime = 3500ms;

constexpr float AvalancheRadius = 8.0f;
constexpr float AvalancheSpeed = 24.0f;             // yards in a second
constexpr Milliseconds AvalancheCastTime = 2s;
constexpr Milliseconds BotFrozenTime = 3s;          // a bot does not walk out of the ring

constexpr float ShardRange = 30.0f;
constexpr float ShardRadius = 5.0f;
constexpr float ShardSpeed = 20.0f;
constexpr Milliseconds ShardTime = 2s;
constexpr std::size_t ShardsOnPlayers = 8;

constexpr uint32 PlowTime = 10 * IN_MILLISECONDS;
constexpr uint32 PlowFirstCatch = 1 * IN_MILLISECONDS;
constexpr uint32 PlowTurnTime = 1500;               // so long the threat list may need to turn him
constexpr float PlowRange = 50.0f;                   // from home; at 60 yards the fight would end
constexpr uint32 PlowRamInterval = 250;
constexpr float PlowRamRadius = 10.0f;
constexpr int32 PlowShakeBotPct = 8;
constexpr float PlowFlingSpeed = 18.0f;
constexpr float PlowFlingHeight = 8.0f;
}

struct boss_drugon_dc : public LegionBossAI
{
    boss_drugon_dc(Creature* creature) : LegionBossAI(creature) { }

    void StartBoss() override
    {
        events.ScheduleEvent(EVENT_ICE_HURL, 6s);
        events.ScheduleEvent(EVENT_SNOW_CRASH, 11s);
        events.ScheduleEvent(EVENT_AVALANCHE, 20s);
        events.ScheduleEvent(EVENT_SNOW_PLOW, 33s);
    }

    void EndFight(bool /*won*/) override
    {
        EndPlow();
    }

    void RunEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ICE_HURL:
                if (Player* player = PickFighter(me, FightRange))
                    DoCast(player, SPELL_ICE_HURL);

                events.ScheduleEvent(EVENT_ICE_HURL, 10s);
                break;
            case EVENT_SNOW_CRASH:
                if (Unit* victim = me->GetVictim())
                {
                    _crashAt = GroundPoint(me, CrashDistance, me->GetAngle(victim));
                    if (aimed.Start(me, victim, SPELL_SNOW_CRASH))
                        MarkAt(me, _crashAt, CrashRadius, CrashCastTime, SPELL_FROST_MARK);
                }
                events.ScheduleEvent(EVENT_SNOW_CRASH, 11s);
                break;
            case EVENT_AVALANCHE:
                if (Player* player = PickFighter(me, FightRange))
                {
                    _avalancheAt = player->GetPosition();
                    if (me->CastSpell(_avalancheAt.GetPositionX(), _avalancheAt.GetPositionY(),
                        _avalancheAt.GetPositionZ(), SPELL_AVALANCHE, false) == SPELL_CAST_OK)
                        MarkAt(me, _avalancheAt, AvalancheRadius,
                            AvalancheCastTime + FlightTime(me, _avalancheAt, AvalancheSpeed), SPELL_FROST_MARK);
                }
                events.ScheduleEvent(EVENT_AVALANCHE, 20s);
                break;
            case EVENT_SNOW_PLOW:
                if (Player* player = PickFighter(me, FightRange))
                {
                    Talk(SAY_SHINY);
                    DoCast(player, SPELL_SNOW_PLOW);
                }
                events.ScheduleEvent(EVENT_SNOW_PLOW, 34s);
                break;
            default:
                break;
        }
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_SNOW_CRASH)
            CastAt(me, _crashAt, SPELL_SNOW_CRASH_HIT);
        else if (spell->Id == SPELL_AVALANCHE)
            LaterInFight(me, FlightTime(me, _avalancheAt, AvalancheSpeed), [where = _avalancheAt](Creature* drugon)
            {
                CastAt(drugon, where, SPELL_AVALANCHE_HIT);
                SummonHelper(drugon, NPC_DRUGON_AVALANCHE, where, 2 * ShardTime);
            });
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_SNOW_PLOW)
            StartPlow(target);
        else if (Player const* player = target->ToPlayer(); player && spell->Id == SPELL_SNOW_PLOW_SHAKE)
            SpareBotBurning(player, SPELL_SNOW_PLOW_SHAKE, PlowShakeBotPct);
    }

    // He runs after his prey: nothing else until he has it or gives up.
    bool IsBusy(uint32 diff) override
    {
        if (_prey.IsEmpty())
            return false;

        Player* prey = ObjectAccessor::GetPlayer(*me, _prey);
        if (_isShaking)
        {
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return true;

            if (prey && prey->IsAlive() && me->IsWithinMeleeRange(prey))
                prey->KnockbackFrom(me->GetPositionX(), me->GetPositionY(), PlowFlingSpeed, PlowFlingHeight);

            EndPlow();
            return false;
        }

        _plowTime += diff;
        if (!prey || !prey->IsAlive() || _plowTime >= PlowTime ||
            me->GetExactDist2d(me->GetHomePosition()) > PlowRange ||
            (_plowTime >= PlowTurnTime && me->GetVictim() != prey))
        {
            EndPlow();
            return false;
        }

        RamAside(diff);
        if (_plowTime >= PlowFirstCatch && me->IsWithinMeleeRange(prey))
        {
            Talk(SAY_BORED);
            DoCast(prey, SPELL_SNOW_PLOW_SHAKE);
            _isShaking = true;
        }

        return true;
    }

private:
    void StartPlow(Unit* prey)
    {
        _prey = prey->GetGUID();
        _plowTime = 0;
        _ramIn = 0;
        _isShaking = false;
        _rammed.clear();
        me->GetThreatMgr().AddThreat(prey, 1.0f);           // a healer may not be on the list yet
        me->GetThreatMgr().FixateTarget(prey);
        DoCast(prey, SPELL_SNOW_PLOW_CHASED, true);
        DoCastSelf(SPELL_SNOW_PLOW_RUN, true);
    }

    void EndPlow()
    {
        if (_prey.IsEmpty())
            return;

        if (Player* prey = ObjectAccessor::GetPlayer(*me, _prey))
            prey->RemoveAurasDueToSpell(SPELL_SNOW_PLOW_CHASED);

        me->RemoveAurasDueToSpell(SPELL_SNOW_PLOW_RUN);
        me->GetThreatMgr().ClearFixate();
        _prey.Clear();
        _isShaking = false;
    }

    // everybody in his way but the prey, each once
    void RamAside(uint32 diff)
    {
        _ramIn -= int32(diff);
        if (_ramIn > 0)
            return;

        _ramIn = PlowRamInterval;
        for (Player* player : FightersNear(me, me, PlowRamRadius))
            if (player->GetGUID() != _prey && _rammed.insert(player->GetGUID()).second)
                DoCast(player, SPELL_SNOW_PLOW_RAM, true);
    }

    Position _crashAt;
    Position _avalancheAt;
    ObjectGuid _prey;
    GuidUnorderedSet _rammed;
    uint32 _plowTime = 0;
    int32 _ramIn = 0;
    bool _isShaking = false;
};

// The lump of ice that has come down. It freezes who is under it and sends its shards on.
struct npc_drugon_avalanche_dc : public PropAI
{
    npc_drugon_avalanche_dc(Creature* creature) : PropAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        Creature* boss = BossOf(me);
        if (!boss || boss == me)
            return;

        for (Player* player : FightersNear(me, boss, AvalancheRadius))
        {
            boss->CastSpell(player, SPELL_FROZEN, true);
            if (Aura* frozen = IsBot(player) ? player->GetAura(SPELL_FROZEN) : nullptr)
                frozen->SetDuration(int32(BotFrozenTime.count()));
        }

        for (uint32 i = urand(3, 5); i > 0; --i)
            Shard(boss, GroundPoint(me, frand(ShardRadius, ShardRange), RandomAngle()));

        std::vector<Player*> players = FightersNear(me, boss, ShardRange);
        Acore::Containers::RandomShuffle(players);
        players.resize(std::min(players.size() / 2, ShardsOnPlayers));
        for (Player* player : players)
            Shard(boss, player->GetPosition());
    }

private:
    void Shard(Creature* boss, Position const& where)
    {
        StrikeAt(boss, where, ShardRadius, ShardTime, SPELL_FROST_MARK, SPELL_SHARD_HIT);

        Pulse(me, std::max(ShardTime - FlightTime(me, where, ShardSpeed), 1ms), [where](Unit* ice)
        {
            CastAt(ice, where, SPELL_SHARD);
            return false;
        });
    }
};

void AddSC_boss_drugon_dc()
{
    RegisterCreatureAI(boss_drugon_dc);
    RegisterCreatureAI(npc_drugon_avalanche_dc);
}
