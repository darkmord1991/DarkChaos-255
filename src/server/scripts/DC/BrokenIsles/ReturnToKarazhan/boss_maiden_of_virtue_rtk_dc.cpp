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
 * Return to Karazhan: Maiden of Virtue (map 1651).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/ReturnToKarazhan/boss_maiden_of_virtue.cpp).
 *
 *   boss_maiden_of_virtue_rtk                creature 113971
 *
 * DC deltas vs the source:
 *   * Mass Repentance is broken by the damage of Sacred Ground in Legion. Bots do not step into it on purpose, so the
 *     stun ends by itself after six seconds. It stays a real one: Holy Wrath is on its way meanwhile.
 *   * Holy Wrath must be interrupted once Holy Bulwark is broken. If nobody has done it four seconds after that, the
 *     cast breaks by itself. If the Bulwark holds for the whole cast, the Wrath comes.
 *   * The first Mass Repentance comes after 35 instead of 50 seconds: the fight is shorter than in Legion.
 *   * The vision of Lothar, Llane and Medivh after the fight is a scene of the newer client and is left out.
 *
 * What a bot has to do: step out of Sacred Ground, hit the Bulwark, interrupt Holy Wrath if it can.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "return_to_karazhan_dc.h"

using namespace ReturnToKarazhan;

namespace
{
enum MaidenTexts
{
    SAY_AGGRO                       = 0,
    SAY_HOLY_BOLT                   = 1,
    SAY_SACRED_GROUND               = 2,
    SAY_HOLY_SHOCK                  = 3,
    SAY_MASS_REPENTANCE             = 4,
    EMOTE_MASS_REPENTANCE           = 5,
    SAY_HOLY_BULWARK                = 6,
    SAY_HOLY_WRATH                  = 7,
    SAY_DEATH                       = 8
};

enum MaidenSpells
{
    SPELL_HOLY_BOLT                 = 227809,
    SPELL_SACRED_GROUND             = 227789,
    SPELL_HOLY_SHOCK                = 227800,
    SPELL_MASS_REPENTANCE           = 227508,
    SPELL_HOLY_BULWARK              = 227817,
    SPELL_HOLY_WRATH                = 227823
};
}

struct boss_maiden_of_virtue_rtk : public BossAI
{
    boss_maiden_of_virtue_rtk(Creature* creature) : BossAI(creature, DATA_MAIDEN) { }

    void Reset() override
    {
        _Reset();
        _prayer.CancelAll();
        ClearTraces();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
    }

    void ScheduleTasks() override
    {
        ScheduleTimedEvent(9s, [this]
        {
            if (roll_chance_i(50))
                Talk(SAY_HOLY_BOLT);
            DoCastRandomTarget(SPELL_HOLY_BOLT, 0, 60.0f);
        }, 14s);
        ScheduleTimedEvent(11s, [this]
        {
            if (roll_chance_i(50))
                Talk(SAY_SACRED_GROUND);
            DoCastRandomTarget(SPELL_SACRED_GROUND, 0, 60.0f);
        }, 23s);
        ScheduleTimedEvent(16s, [this]
        {
            if (roll_chance_i(50))
                Talk(SAY_HOLY_SHOCK);
            DoCastVictim(SPELL_HOLY_SHOCK);
        }, 13s);
        ScheduleTimedEvent(35s, [this]
        {
            Talk(SAY_MASS_REPENTANCE);
            Talk(EMOTE_MASS_REPENTANCE);
            scheduler.DelayAll(6s);
            DoCastAOE(SPELL_MASS_REPENTANCE);
        }, 50s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        BossAI::OnSpellCast(spell);
        switch (spell->Id)
        {
            case SPELL_MASS_REPENTANCE:
                _prayer.Schedule(100ms, [this](TaskContext /*context*/)
                {
                    Talk(SAY_HOLY_BULWARK);
                    DoCastSelf(SPELL_HOLY_BULWARK);
                }).Schedule(6s, [this](TaskContext /*context*/)
                {
                    RemoveAurasFromPlayers(instance, { SPELL_MASS_REPENTANCE });
                });
                break;
            case SPELL_HOLY_BULWARK:
                _prayer.Schedule(1s, [this](TaskContext /*context*/)
                {
                    Talk(SAY_HOLY_WRATH);
                    DoCastAOE(SPELL_HOLY_WRATH);
                }).Schedule(1500ms, [this](TaskContext context)
                {
                    if (me->HasAura(SPELL_HOLY_BULWARK))
                    {
                        context.Repeat(500ms);
                        return;
                    }

                    // The Bulwark is broken: somebody has four seconds for the interrupt.
                    context.Schedule(4s, [this](TaskContext /*context*/)
                    {
                        if (me->FindCurrentSpellBySpellId(SPELL_HOLY_WRATH))
                            me->InterruptNonMeleeSpells(false);
                    });
                });
                break;
            case SPELL_HOLY_WRATH:
                // She prays on until the Bulwark is broken.
                if (me->HasAura(SPELL_HOLY_BULWARK))
                    _prayer.Schedule(1s, [this](TaskContext /*context*/)
                    {
                        if (me->HasAura(SPELL_HOLY_BULWARK))
                            DoCastAOE(SPELL_HOLY_WRATH);
                    });
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        _JustDied();
        _prayer.CancelAll();
        ClearTraces();
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsEngaged())
            _prayer.Update(diff);
        BossAI::UpdateAI(diff);
    }

private:
    void ClearTraces()
    {
        me->RemoveDynObject(SPELL_SACRED_GROUND);
        RemoveAurasFromPlayers(instance, { SPELL_HOLY_SHOCK, SPELL_MASS_REPENTANCE, SPELL_HOLY_WRATH });
    }

    TaskScheduler _prayer;                          // runs beside the casts, unlike the timers of BossAI
};

void AddSC_boss_maiden_of_virtue_rtk_dc()
{
    RegisterRTKCreatureAI(boss_maiden_of_virtue_rtk);
}
