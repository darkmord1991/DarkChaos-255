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
 * Seat of the Triumvirate (map 1753): the guards of Viceroy Nezhar and the spells of the other enemies. Enemies who
 * only cast one spell after another have rows in smart_scripts.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheSeatOfTheTriumvirate/boss_viceroy_nezhar.cpp at
 * d107da614).
 *
 *   npc_sott_grand_shadow_weaver       122423
 *   npc_sott_unstable_dark_matter      124964
 *   spell_sott_second_spell            245774
 *                                      245584
 *   spell_sott_suppression_field       246677
 *
 * DC deltas vs LegionCore:
 *   * What a Grand Shadow-Weaver calls goes with it. Unstable Dark Matter is gone by itself after 23 seconds, four
 *     Collapses.
 *   * Dark Break and Void Diffusion only mark players; the spell that hurts is cast by a script here.
 *   * Suppression Field asks twice a second if its player moves; in Legion a spell that 3.3.5 does not know does it.
 */

#include "EventProcessor.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "seat_of_the_triumvirate_dc.h"

namespace SeatOfTheTriumvirate::Trash
{
enum Spells
{
    // Grand Shadow-Weaver
    SPELL_DARK_MATTER               = 248227,
    SPELL_DARK_SPLICE               = 248239,
    SPELL_ESSENCE_SPLIT             = 248232,

    // Unstable Dark Matter
    SPELL_COLLAPSE                  = 248228,

    // Sapped Voidlord, Darkguard Wizard
    SPELL_DARK_BREAK                = 245774,
    SPELL_DARK_BREAK_DAMAGE         = 245775,
    SPELL_VOID_DIFFUSION            = 245584,
    SPELL_VOID_DIFFUSION_DAMAGE     = 245585,

    // Shadowguard Subjugator
    SPELL_SUPPRESSION_FIELD_DAMAGE  = 246688
};

enum Events
{
    EVENT_DARK_MATTER               = 1,
    EVENT_DARK_SPLICE,
    EVENT_ESSENCE_SPLIT
};

// 122423 - Grand Shadow-Weaver
struct npc_sott_grand_shadow_weaver : public ScriptedAI
{
    npc_sott_grand_shadow_weaver(Creature* creature) : ScriptedAI(creature), _summons(creature) { }

    void Reset() override
    {
        _events.Reset();
        _summons.DespawnAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_DARK_MATTER, 4s);
        _events.ScheduleEvent(EVENT_DARK_SPLICE, 10s);
        _events.ScheduleEvent(EVENT_ESSENCE_SPLIT, 12s);
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
        DoZoneInCombat(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _summons.DespawnAll();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 const eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_DARK_MATTER:
                    DoCastSelf(SPELL_DARK_MATTER);
                    _events.Repeat(16s);
                    break;
                case EVENT_DARK_SPLICE:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                        DoCast(target, SPELL_DARK_SPLICE);
                    _events.Repeat(20s);
                    break;
                case EVENT_ESSENCE_SPLIT:
                    DoCastSelf(SPELL_ESSENCE_SPLIT);
                    _events.Repeat(25s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    SummonList _summons;
};

// 124964 - Unstable Dark Matter collapses again and again until somebody destroys it.
struct npc_sott_unstable_dark_matter : public ScriptedAI
{
    npc_sott_unstable_dark_matter(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void AttackStart(Unit* /*who*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->DespawnOrUnsummon(23s);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            DoCastAOE(SPELL_COLLAPSE);
            context.Repeat(5500ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// 245774, 245584 - the first spell only chooses its targets, the second one hurts them.
class spell_sott_second_spell : public SpellScript
{
    PrepareSpellScript(spell_sott_second_spell);

    void HandleHit(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!target)
            return;

        if (GetSpellInfo()->Id == SPELL_DARK_BREAK)
        {
            caster->CastSpell(target, SPELL_DARK_BREAK_DAMAGE, true);
            return;
        }

        // Void Diffusion has a cast time of its own and goes off where the player stands now.
        caster->m_Events.AddEventAtOffset([caster, place = target->GetPosition()]
        {
            if (caster->IsAlive() && caster->IsInCombat())
                caster->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                    SPELL_VOID_DIFFUSION_DAMAGE, false);
        }, 100ms);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_sott_second_spell::HandleHit, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 246677 - Suppression Field: whoever moves in it is hurt, together with the friends around.
class spell_sott_suppression_field : public AuraScript
{
    PrepareAuraScript(spell_sott_suppression_field);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* caster = GetCaster();
        if (caster && caster->IsAlive() && GetTarget()->isMoving())
            caster->CastSpell(GetTarget(), SPELL_SUPPRESSION_FIELD_DAMAGE, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_sott_suppression_field::HandlePeriodic, EFFECT_1,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};
}

using namespace SeatOfTheTriumvirate;
using namespace SeatOfTheTriumvirate::Trash;

void AddSC_seat_of_the_triumvirate_dc()
{
    RegisterSOTTCreatureAI(npc_sott_grand_shadow_weaver);
    RegisterSOTTCreatureAI(npc_sott_unstable_dark_matter);
    RegisterSpellScript(spell_sott_second_spell);
    RegisterSpellScript(spell_sott_suppression_field);
}
