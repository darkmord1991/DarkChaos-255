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
 * Assault on Violet Hold (map 1544): Mindflayer Kaahrj.
 *
 * Follows boss_mindflayer_kaahrj.cpp of LegionCore Reforged (GPL-2.0-or-later like its bases).
 *
 *   boss_mindflayer_kaahrj             creature 101950
 *   npc_vhl_faceless_tendril           creature 101994
 *
 * DC deltas vs Reforged:
 *   * Shadow Crash falls two seconds after its target was chosen, by the script: 201920 carries its flight time as a
 *     speed.
 *   * Heroic: the Collapsing Shadows at the end of a crash come from the script, not from the end of an area object.
 *   * Three tendrils a time, summoned by the script and gone with the channel.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "violet_hold_legion_dc.h"

namespace VioletHoldLegion::Kaahrj
{
enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_RANDOM_1                    = 2,
    SAY_ETERNAL_1                   = 4,
    SAY_ETERNAL_2                   = 6,
    SAY_RANDOM_2                    = 8,
    SAY_ETERNAL_3                   = 10,
    SAY_DEATH                       = 18
};

enum Spells
{
    SPELL_SHADOW_CRASH              = 201120,
    SPELL_DOOM                      = 201148,
    SPELL_HYSTERIA                  = 201146,
    SPELL_ETERNAL_DARKNESS          = 201153,
    SPELL_ETERNAL_DARKNESS_TENDRIL  = 201172,
    SPELL_COLLAPSING_SHADOWS        = 201256
};

enum Events
{
    EVENT_SHADOW_CRASH              = 1,
    EVENT_DOOM,
    EVENT_HYSTERIA,
    EVENT_ETERNAL_DARKNESS,
    EVENT_TALK
};

uint32 const NPC_FACELESS_TENDRIL   = 101994;

struct boss_mindflayer_kaahrj : public VHLBossAI
{
    boss_mindflayer_kaahrj(Creature* creature) : VHLBossAI(creature, DATA_KAAHRJ) { }

    void StartFight(Unit* /*who*/) override
    {
        SayToMap(me, SAY_AGGRO);
        events.ScheduleEvent(EVENT_SHADOW_CRASH, 4s);
        events.ScheduleEvent(EVENT_DOOM, 8s);
        events.ScheduleEvent(EVENT_HYSTERIA, 13s);
        events.ScheduleEvent(EVENT_ETERNAL_DARKNESS, 30s);
        events.ScheduleEvent(EVENT_TALK, 18s);
    }

    void EndFight() override
    {
        SayToMap(me, SAY_DEATH);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() == NPC_FACELESS_TENDRIL)
            DoZoneInCombat(summon);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SHADOW_CRASH:
                ShadowCrash();
                events.ScheduleEvent(EVENT_SHADOW_CRASH, 12s);
                break;
            case EVENT_DOOM:
                DoCastVictim(SPELL_DOOM);
                events.ScheduleEvent(EVENT_DOOM, 12s);
                break;
            case EVENT_HYSTERIA:
                if (Unit* target = RandomTarget(60.0f))
                    DoCast(target, SPELL_HYSTERIA);
                events.ScheduleEvent(EVENT_HYSTERIA, 12s);
                break;
            case EVENT_ETERNAL_DARKNESS:
                SayToMap(me, RAND(SAY_ETERNAL_1, SAY_ETERNAL_2, SAY_ETERNAL_3));
                DoCastSelf(SPELL_ETERNAL_DARKNESS);
                for (uint8 i = 0; i < 3; ++i)
                    me->SummonCreature(NPC_FACELESS_TENDRIL, FloorSpotNear(me, 8.0f, 16.0f), TEMPSUMMON_TIMED_DESPAWN,
                        31000);
                events.ScheduleEvent(EVENT_ETERNAL_DARKNESS, 36s);
                break;
            case EVENT_TALK:
                SayToMap(me, RAND(SAY_RANDOM_1, SAY_RANDOM_2));
                events.ScheduleEvent(EVENT_TALK, 26s);
                break;
            default:
                break;
        }
    }

private:
    // It falls where two players stood two seconds ago: whoever has moved on by then is out of it.
    void ShadowCrash()
    {
        std::list<Unit*> targets;
        SelectTargetList(targets, 2, SelectTargetMethod::Random, 0, 60.0f, true);
        for (Unit* target : targets)
        {
            Position const spot = target->GetPosition();
            scheduler.Schedule(2s, [this, spot](TaskContext /*context*/)
            {
                me->CastSpell(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), SPELL_SHADOW_CRASH, true);
            });

            if (IsHeroic())
                scheduler.Schedule(17s, [this, spot](TaskContext /*context*/)
                {
                    me->CastSpell(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(),
                        SPELL_COLLAPSING_SHADOWS, true);
                });
        }

        me->HandleEmoteCommand(EMOTE_ONESHOT_SPELL_CAST_OMNI);
    }
};

struct npc_vhl_faceless_tendril : public ScriptedAI
{
    npc_vhl_faceless_tendril(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_wait > diff)
        {
            _wait -= diff;
            return;
        }

        _wait = 1000;
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoCastSelf(SPELL_ETERNAL_DARKNESS_TENDRIL);
    }

private:
    uint32 _wait = 1000;
};
}

void AddSC_boss_mindflayer_kaahrj_dc()
{
    using namespace VioletHoldLegion;
    using namespace VioletHoldLegion::Kaahrj;

    RegisterVHLCreatureAI(boss_mindflayer_kaahrj);
    RegisterVHLCreatureAI(npc_vhl_faceless_tendril);
}
