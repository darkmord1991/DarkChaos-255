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
 * Levantus (108829), the kraken off the coast of Azsuna. Journal encounter 1769, quest 43192.
 *
 * Ported from the LegionCore 7.3.5 scripts (zone_azsuna.cpp and world_boss_levantus.cpp, TrinityCore based). They leave
 * the breath to an area trigger that turns with her; here it is a lane that this script moves.
 *
 * She fights in the open sea. Gusts of wind rise around her: whoever touches one flies up and walks on the water until
 * the next blow lands. That is the way past Electrify, which strikes everybody who swims. Massive Spout turns once
 * around her in twenty seconds, slower than a swimmer near her. With nobody in reach of her arms she thrashes about.
 *
 *   boss_levantus_dc                108829
 *   npc_levantus_gust_of_wind_dc    109211
 */

#include "CreatureScript.h"
#include "legion_world_bosses_dc.h"
#include <unordered_set>

using namespace DCLegionWB;

namespace
{
enum LevantusSpells
{
    SPELL_GUST_OF_WIND_LOOK     = 217198,
    SPELL_GUST_OF_WIND          = 217206,
    SPELL_RAMPAGING_TORRENT     = 217229,
    SPELL_RENDING_WHIRL         = 217235,
    SPELL_MASSIVE_SPOUT         = 217249,
    SPELL_MASSIVE_SPOUT_HIT     = 217277,
    SPELL_ELECTRIFY             = 217344,
    SPELL_ELECTRIFY_HIT         = 217352,
    SPELL_TURBULENT_VORTEX      = 217361
};

enum LevantusEvents
{
    EVENT_GUSTS                 = 1,
    EVENT_RENDING_WHIRL,
    EVENT_TURBULENT_VORTEX,
    EVENT_MASSIVE_SPOUT,
    EVENT_ELECTRIFY,
    EVENT_REACH_CHECK
};

constexpr Milliseconds GustTime = 35s;
constexpr uint32 GustsAtOnce = 3;
constexpr float SeaLevel = 0.0f;

constexpr Milliseconds SpoutPulse = 250ms;
constexpr Milliseconds SpoutTime = 24s;             // 4 s of cast, 20 s of breath
constexpr float SpoutTurn = 2.0f * float(M_PI) / 80.0f;     // once around in 20 s
constexpr float SpoutLength = 60.0f;
constexpr float SpoutHalfWidth = 5.0f;
constexpr float FightRange = 100.0f;
}

struct boss_levantus_dc : public LegionBossAI
{
    // She keeps her place: her arms reach 40 yards, and who stays out of them feels Rampaging Torrent.
    boss_levantus_dc(Creature* creature) : LegionBossAI(creature)
    {
        me->SetCombatMovement(false);
    }

    void StartBoss() override
    {
        events.ScheduleEvent(EVENT_GUSTS, 1s);
        events.ScheduleEvent(EVENT_REACH_CHECK, 5s);
        events.ScheduleEvent(EVENT_RENDING_WHIRL, 7s, 8s);
        events.ScheduleEvent(EVENT_TURBULENT_VORTEX, 11s);
        events.ScheduleEvent(EVENT_MASSIVE_SPOUT, 25s, 27s);
        events.ScheduleEvent(EVENT_ELECTRIFY, 45s, 50s);
    }

    void RunEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_GUSTS:
                for (uint32 i = 0; i < GustsAtOnce; ++i)
                {
                    Position where = PointFrom(me->GetPosition(), frand(12.0f, 30.0f), RandomAngle());
                    where.m_positionZ = SeaLevel;
                    SummonHelper(me, NPC_LEVANTUS_GUST, where, GustTime);
                }
                events.ScheduleEvent(EVENT_GUSTS, 12s);
                break;
            case EVENT_REACH_CHECK:
                if (IsAnybodyInReach())
                    events.ScheduleEvent(EVENT_REACH_CHECK, 1s);
                else
                {
                    DoCastSelf(SPELL_RAMPAGING_TORRENT);
                    events.ScheduleEvent(EVENT_REACH_CHECK, 3s);
                }
                break;
            case EVENT_RENDING_WHIRL:
                DoCastSelf(SPELL_RENDING_WHIRL);
                events.ScheduleEvent(EVENT_RENDING_WHIRL, 39s, 41s);
                break;
            case EVENT_TURBULENT_VORTEX:
                for (Player* player : PickFighters(me, 60.0f, 3))
                    DoCast(player, SPELL_TURBULENT_VORTEX, true);
                events.ScheduleEvent(EVENT_TURBULENT_VORTEX, 10s);
                break;
            case EVENT_MASSIVE_SPOUT:
                events.ScheduleEvent(EVENT_MASSIVE_SPOUT, 42s, 44s);
                events.DelayEvents(SpoutTime);
                Spout();
                break;
            case EVENT_ELECTRIFY:
                DoCastSelf(SPELL_ELECTRIFY);
                events.ScheduleEvent(EVENT_ELECTRIFY, 42s, 44s);
                break;
            default:
                break;
        }
    }

    // The blast runs along the water: only a swimmer is struck, nobody who walks on it or is in the air.
    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_ELECTRIFY)
            return;

        for (Player* player : FightersNear(me, me, FightRange))
            if (player->IsInWater() && !player->HasWaterWalkAura())
                DoCast(player, SPELL_ELECTRIFY_HIT, true);
    }

private:
    bool IsAnybodyInReach() const
    {
        Unit const* victim = me->GetVictim();
        if (victim && me->IsWithinMeleeRange(victim))
            return true;

        std::vector<Player*> const players = FightersNear(me, me, 60.0f);
        return std::any_of(players.begin(), players.end(),
            [this](Player const* player) { return me->IsWithinMeleeRange(player); });
    }

    void Spout()
    {
        Unit* target = PickFighter(me, 50.0f);
        if (!target)
            target = me->GetVictim();

        if (!target || !aimed.Start(me, target, SPELL_MASSIVE_SPOUT))
            return;

        _caught.clear();
        float const turn = roll_chance_i(50) ? SpoutTurn : -SpoutTurn;
        Pulse(me, SpoutPulse, [this, turn](Unit* /*me*/) { return TurnSpout(turn); });
    }

    // Returns false when the breath is over.
    bool TurnSpout(float turn)
    {
        if (!me->IsAlive() || !me->IsInCombat() || !me->FindCurrentSpellBySpellId(SPELL_MASSIVE_SPOUT))
            return false;

        if (!me->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
            return true;

        FaceNow(me, Position::NormalizeOrientation(me->GetOrientation() + turn));
        for (Player* player : FightersNear(me, me, SpoutLength))
            if (IsInLane(me->GetPosition(), me->GetOrientation(), player->GetPosition(), SpoutLength, SpoutHalfWidth) &&
                _caught.insert(player->GetGUID()).second)
                DoCast(player, SPELL_MASSIVE_SPOUT_HIT, true);

        return true;
    }

    std::unordered_set<ObjectGuid> _caught;         // one breath strikes a player once
};

struct npc_levantus_gust_of_wind_dc : public AreaAI
{
    npc_levantus_gust_of_wind_dc(Creature* creature) : AreaAI(creature, SPELL_GUST_OF_WIND_LOOK, 3.0f, 500ms) { }

    void Touch(Player* player, Creature* /*boss*/) override
    {
        if (!player->HasAura(SPELL_GUST_OF_WIND))
            DoCast(player, SPELL_GUST_OF_WIND, true);
    }
};

void AddSC_boss_levantus_dc()
{
    RegisterCreatureAI(boss_levantus_dc);
    RegisterCreatureAI(npc_levantus_gust_of_wind_dc);
}
