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
 * Shar'thos (108678), a dragon of Val'sharah in the grip of the Emerald Nightmare. Journal encounter 1763, quest 42779.
 *
 * Ported from the LegionCore 7.3.5 scripts (world_bossess_legion.cpp and world_boss_shartos.cpp, TrinityCore based).
 * The skull they hand to exalted warriors belongs to the artifact weapons and is not here.
 *
 * He breathes fire at his victim, sweeps away whoever stands behind him, spits a flame that leaps between players who
 * stand together, and screams so that everybody flees. Burning Earth starts small under one player and grows to 20
 * yards in forty seconds: it has to be brought to the edge of the field.
 *
 *   boss_sharthos_dc                108678
 *   npc_sharthos_burning_earth_dc   8600003
 */

#include "CreatureScript.h"
#include "legion_world_bosses_dc.h"

using namespace DCLegionWB;

namespace
{
enum SharthosSpells
{
    SPELL_TAIL_LASH             = 215806,
    SPELL_CRY_OF_THE_TORMENTED  = 216044,
    SPELL_DREAD_FLAME           = 216043,
    SPELL_NIGHTMARE_BREATH      = 215821,
    SPELL_BURNING_EARTH         = 215860,
    SPELL_BURNING_EARTH_EDGE    = 215872,
    SPELL_BURNING_EARTH_GROUND  = 215856,
    SPELL_BURNING_EARTH_BURN    = 215876
};

enum SharthosEvents
{
    EVENT_TAIL_LASH             = 1,
    EVENT_DREAD_FLAME,
    EVENT_NIGHTMARE_BREATH,
    EVENT_BURNING_EARTH,
    EVENT_CRY_OF_THE_TORMENTED
};

constexpr std::size_t FlameLeaps = 4;
constexpr float FlameLeapRange = 12.0f;

constexpr float EarthFirstRadius = 4.0f;
constexpr float EarthLastRadius = 20.0f;
constexpr float EarthGrowth = 0.4f;                 // yards in a second
constexpr Milliseconds EarthTime = 45s;
constexpr float EarthLookRadius = 18.0f;            // so wide is the look of the ground at size 1; the ring has 4.8
}

struct boss_sharthos_dc : public LegionBossAI
{
    boss_sharthos_dc(Creature* creature) : LegionBossAI(creature) { }

    void StartBoss() override
    {
        events.ScheduleEvent(EVENT_TAIL_LASH, 5s);
        events.ScheduleEvent(EVENT_DREAD_FLAME, 20s);
        events.ScheduleEvent(EVENT_BURNING_EARTH, 24s);
        events.ScheduleEvent(EVENT_CRY_OF_THE_TORMENTED, 45s);
    }

    void RunEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_TAIL_LASH:
                DoCastSelf(SPELL_TAIL_LASH);
                events.ScheduleEvent(EVENT_TAIL_LASH, 7s, 10s);
                break;
            case EVENT_DREAD_FLAME:
                if (Player* player = PickFighter(me, 40.0f))
                    DoCast(player, SPELL_DREAD_FLAME);

                events.ScheduleEvent(EVENT_NIGHTMARE_BREATH, 10s);
                events.ScheduleEvent(EVENT_DREAD_FLAME, 20s);
                break;
            case EVENT_NIGHTMARE_BREATH:
                if (Unit* victim = me->GetVictim())
                    aimed.Start(me, victim, SPELL_NIGHTMARE_BREATH);
                break;
            case EVENT_BURNING_EARTH:
                if (Player* player = PickFighter(me, 50.0f))
                    DoCast(player, SPELL_BURNING_EARTH);

                events.ScheduleEvent(EVENT_BURNING_EARTH, 25s);
                break;
            case EVENT_CRY_OF_THE_TORMENTED:
                DoCastSelf(SPELL_CRY_OF_THE_TORMENTED);
                events.ScheduleEvent(EVENT_CRY_OF_THE_TORMENTED, 50s);
                break;
            default:
                break;
        }
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_BURNING_EARTH)
        {
            SummonHelper(me, NPC_SHARTHOS_BURNING_EARTH, target->GetPosition(), EarthTime);
            return;
        }

        if (spell->Id != SPELL_DREAD_FLAME || _isLeaping)
            return;

        _isLeaping = true;                  // the leaps themselves do not leap on
        std::size_t leaps = 0;
        for (Player* player : FightersNear(target, me, FlameLeapRange))
            if (player != target && leaps++ < FlameLeaps)
                DoCast(player, SPELL_DREAD_FLAME, true);

        LaterInFight(me, 3s, [this](Creature* /*me*/) { _isLeaping = false; });
    }

private:
    bool _isLeaping = false;
};

struct npc_sharthos_burning_earth_dc : public AreaAI
{
    npc_sharthos_burning_earth_dc(Creature* creature) :
        AreaAI(creature, SPELL_BURNING_EARTH_EDGE, EarthFirstRadius, 1s) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (Creature* boss = BossOf(me); boss && boss != me)
            if (Creature* ground = SummonHelper(boss, NPC_GROUND_MARK, me->GetPosition(), EarthTime))
            {
                ground->CastSpell(ground, SPELL_BURNING_EARTH_GROUND, true);
                _ground = ground->GetGUID();
            }

        Fit();
        AreaAI::IsSummonedBy(summoner);
    }

    void Touch(Player* player, Creature* /*boss*/) override
    {
        HoldBurning(me, player, SPELL_BURNING_EARTH_BURN, 1600ms);
    }

    void Tick(Creature* /*boss*/) override
    {
        SetRadius(std::min(Radius() + EarthGrowth, EarthLastRadius));
        Fit();
    }

private:
    // The ring is on this creature, the ground inside on a second one: the two models have different sizes.
    void Fit()
    {
        FitRing(me, Radius());
        if (Creature* ground = ObjectAccessor::GetCreature(*me, _ground))
            ground->SetObjectScale(Radius() / EarthLookRadius);
    }

    ObjectGuid _ground;
};

void AddSC_boss_sharthos_dc()
{
    RegisterCreatureAI(boss_sharthos_dc);
    RegisterCreatureAI(npc_sharthos_burning_earth_dc);
}
