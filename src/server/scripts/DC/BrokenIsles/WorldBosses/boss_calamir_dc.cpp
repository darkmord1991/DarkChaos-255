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
 * Calamir (109331), the elemental of three powers at the southern shore of Azsuna. Journal encounter 1774, quest 43193.
 *
 * Ported from the LegionCore 7.3.5 scripts (zone_azsuna.cpp and world_boss_calamir.cpp, TrinityCore based), whose
 * arcane phase had lost its pulses.
 *
 * Every 25 seconds he takes on another power for 20 seconds, one after the other:
 *   fire      Burning Bomb: two players explode after eight seconds, to be carried away from the others; Wrathful
 *             Flames: up to ten flames wander about for a minute
 *   frost     Howling Gale: six seconds of cold around him; Icy Comet: comets on players and between them, each leaves
 *             frozen ground for a minute
 *   arcane    Arcanopulse: four pulses circle around his place, too far out for those who fight at his feet; who is
 *             touched is hurt, stunned and thrown to another place; Arcane Desolation: a wave over everybody
 *
 *   boss_calamir_dc                 109331
 *   npc_calamir_wandering_flame_dc  109456
 *   npc_calamir_arcanopulse_dc      8600001
 */

#include "CreatureScript.h"
#include "legion_world_bosses_dc.h"

using namespace DCLegionWB;

namespace
{
enum CalamirSpells
{
    SPELL_ANCIENT_RAGE_FIRE     = 217563,
    SPELL_ANCIENT_RAGE_FROST    = 217831,
    SPELL_ANCIENT_RAGE_ARCANE   = 217834,

    SPELL_BURNING_BOMB          = 217874,
    SPELL_BURNING_BOMB_FUSE     = 217877,
    SPELL_WRATHFUL_FLAMES       = 217893,
    SPELL_WRATHFUL_FLAMES_BURN  = 217907,

    SPELL_HOWLING_GALE          = 217966,
    SPELL_ICY_COMET_FALL        = 217928,
    SPELL_ICY_COMET_HIT         = 217922,
    SPELL_ICY_COMET_MARK        = 217920,

    SPELL_ARCANOPULSE_LOOK      = 218003,
    SPELL_ARCANOPULSE_HIT       = 218012,
    SPELL_ARCANE_DESOLATION     = 217986,
    SPELL_ARCANE_DESOLATION_HIT = 217995
};

enum CalamirEvents
{
    EVENT_NEXT_POWER            = 1,
    EVENT_FIRST_ABILITY,
    EVENT_SECOND_ABILITY
};

enum CalamirPowers : uint8
{
    POWER_FIRE,
    POWER_FROST,
    POWER_ARCANE
};

constexpr std::array<uint32, 3> PowerSpells =
{
    SPELL_ANCIENT_RAGE_FIRE, SPELL_ANCIENT_RAGE_FROST, SPELL_ANCIENT_RAGE_ARCANE
};
constexpr float FightRange = 100.0f;

constexpr std::size_t FlamesAtMost = 10;
constexpr Milliseconds FlameTime = 60s;

constexpr std::size_t CometsOnPlayers = 6;
constexpr uint32 CometsBetween = 4;
constexpr float CometRadius = 5.0f;
constexpr Milliseconds CometTime = 2200ms;
constexpr Milliseconds CometFallStart = 1s;

constexpr uint32 Pulses = 4;
constexpr Milliseconds PulseTime = 30s;
constexpr float PulseFirstCircle = 17.0f;
constexpr float PulseNextCircle = 4.0f;
constexpr float PulseSpeed = 5.0f;
constexpr float PulseThrow = 15.0f;
}

struct boss_calamir_dc : public LegionBossAI
{
    boss_calamir_dc(Creature* creature) : LegionBossAI(creature) { }

    void StartBoss() override
    {
        _power = uint8(urand(POWER_FIRE, POWER_ARCANE));
        events.ScheduleEvent(EVENT_NEXT_POWER, 5s);
    }

    void RunEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_NEXT_POWER:
                _power = (_power + 1) % PowerSpells.size();
                _again = _power != POWER_ARCANE;
                DoCastSelf(PowerSpells[_power], true);
                events.ScheduleEvent(EVENT_FIRST_ABILITY, 2s);
                events.ScheduleEvent(EVENT_SECOND_ABILITY, 9s);
                events.ScheduleEvent(EVENT_NEXT_POWER, 25s);
                break;
            case EVENT_FIRST_ABILITY:
                FirstAbility();
                if (_again)
                    events.ScheduleEvent(EVENT_FIRST_ABILITY, 12s);

                _again = false;
                break;
            case EVENT_SECOND_ABILITY:
                SecondAbility();
                break;
            default:
                break;
        }
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        switch (spell->Id)
        {
            case SPELL_BURNING_BOMB:
                for (Player* player : PickFighters(me, FightRange, 2))
                    DoCast(player, SPELL_BURNING_BOMB_FUSE, true);
                break;
            case SPELL_WRATHFUL_FLAMES:
                for (Player* player : PickFighters(me, FightRange, FlamesAtMost))
                    SummonHelper(me, NPC_CALAMIR_FLAMES,
                        GroundPoint(player, frand(4.0f, 9.0f), RandomAngle()), FlameTime);
                break;
            case SPELL_ARCANE_DESOLATION:
                for (Player* player : FightersNear(me, me, FightRange))
                    DoCast(player, SPELL_ARCANE_DESOLATION_HIT, true);
                break;
            default:
                break;
        }
    }

private:
    void FirstAbility()
    {
        switch (_power)
        {
            case POWER_FIRE:
                DoCastSelf(SPELL_BURNING_BOMB);
                break;
            case POWER_FROST:
                DoCastSelf(SPELL_HOWLING_GALE);
                break;
            default:
                Arcanopulse();
                break;
        }
    }

    void SecondAbility()
    {
        switch (_power)
        {
            case POWER_FIRE:
                DoCastSelf(SPELL_WRATHFUL_FLAMES);
                break;
            case POWER_FROST:
                for (Player* player : PickFighters(me, 60.0f, CometsOnPlayers))
                    Comet(player->GetPosition());

                for (uint32 i = 0; i < CometsBetween; ++i)
                    Comet(GroundPoint(me, frand(12.0f, 40.0f), RandomAngle()));
                break;
            default:
                DoCastSelf(SPELL_ARCANE_DESOLATION);
                break;
        }
    }

    void Comet(Position const& where)
    {
        StrikeAt(me, where, CometRadius, CometTime, SPELL_ICY_COMET_MARK, SPELL_ICY_COMET_HIT);
        LaterInFight(me, CometFallStart, [where](Creature* calamir) { CastAt(calamir, where, SPELL_ICY_COMET_FALL); });
    }

    void Arcanopulse()
    {
        float const angle = RandomAngle();
        Position const center = me->GetPosition();
        for (uint32 i = 0; i < Pulses; ++i)
        {
            float const radius = PulseFirstCircle + PulseNextCircle * float(i);
            Position const start = GroundPoint(me, radius, angle + float(i) * float(M_PI) / 2.0f);
            if (Creature* pulse = SummonHelper(me, NPC_CALAMIR_PULSE, start, PulseTime))
                pulse->GetMotionMaster()->MoveCirclePath(center.GetPositionX(), center.GetPositionY(),
                    center.GetPositionZ(), radius, i % 2 != 0, 24, FORCED_MOVEMENT_NONE, PulseSpeed);
        }
    }

    uint8 _power = POWER_FIRE;
    bool _again = false;
};

// Burns those around it every two seconds; the spell is its look as well.
struct npc_calamir_wandering_flame_dc : public AreaAI
{
    npc_calamir_wandering_flame_dc(Creature* creature) : AreaAI(creature, SPELL_WRATHFUL_FLAMES_BURN, 0.0f, 2s) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        AreaAI::IsSummonedBy(summoner);
        me->GetMotionMaster()->MoveRandom(8.0f);
    }

    void Tick(Creature* /*boss*/) override
    {
        DoCastSelf(SPELL_WRATHFUL_FLAMES_BURN, true);
    }
};

struct npc_calamir_arcanopulse_dc : public AreaAI
{
    npc_calamir_arcanopulse_dc(Creature* creature) : AreaAI(creature, SPELL_ARCANOPULSE_LOOK, 4.0f, 250ms) { }

    void Touch(Player* player, Creature* /*boss*/) override
    {
        if (player->HasAura(SPELL_ARCANOPULSE_HIT))
            return;

        DoCast(player, SPELL_ARCANOPULSE_HIT, true);
        Position where = GroundPoint(player, PulseThrow, RandomAngle());
        player->NearTeleportTo(where);
    }
};

void AddSC_boss_calamir_dc()
{
    RegisterCreatureAI(boss_calamir_dc);
    RegisterCreatureAI(npc_calamir_wandering_flame_dc);
    RegisterCreatureAI(npc_calamir_arcanopulse_dc);
}
