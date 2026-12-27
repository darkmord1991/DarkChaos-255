/*
 * This file is part of the AzerothCore Project. See AUTHORS file for
 * Copyright information.
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
 * for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Regent-Lady Celia Harlow and Regent-Lord Mortimer Harlow, fought together. Each one drops the
// human shape at half health and only burns the room from then on.

#include "CreatureScript.h"
#include "gilneas_city_dc.h"

namespace GilneasCityDC
{
enum HarlowSpells
{
    SPELL_IMMOLATE         = 29928,
    SPELL_SHADOW_WORD_PAIN = 30854,
    SPELL_CORRUPTION       = 60016,
    SPELL_HOLY_STRIKE      = 17284,
    SPELL_CONSECRATION     = 69930,
    SPELL_BLAST_WAVE       = 20229
};

enum HarlowEvents
{
    EVENT_IMMOLATE = 1,
    EVENT_SHADOW_WORD_PAIN,
    EVENT_CORRUPTION,
    EVENT_HOLY_STRIKE,
    EVENT_CONSECRATION,
    EVENT_BLAST_WAVE
};

// Damage per cast or per tick. Players had about 65,000 health at level 134 (December 2026).
enum HarlowAmounts
{
    AMOUNT_IMMOLATE_TICK    = 900,
    AMOUNT_IMMOLATE_HIT     = 4000,
    AMOUNT_SHADOW_WORD_PAIN = 1200,
    AMOUNT_CORRUPTION       = 800,
    AMOUNT_CONSECRATION     = 1800,
    AMOUNT_BLAST_WAVE       = 10000
};

enum HarlowDisplays
{
    DISPLAY_CELIA_DRAGONKIN    = 8249,
    DISPLAY_MORTIMER_DRAGONKIN = 143
};

float const HarlowSpellRange = 30.0f;

struct HarlowAI : public BossAI
{
    HarlowAI(Creature* creature, uint32 bossId, uint32 partnerId, uint32 dragonDisplay)
        : BossAI(creature, bossId), _partnerId(partnerId), _dragonDisplay(dragonDisplay) { }

    void Reset() override
    {
        BossAI::Reset();
        me->RestoreDisplayId();

        ScheduleHealthCheckEvent(50, [this]
        {
            me->InterruptNonMeleeSpells(false);
            me->SetDisplayId(_dragonDisplay);
            events.Reset();
            events.ScheduleEvent(EVENT_BLAST_WAVE, 1s);
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);

        if (Creature* partner = instance->GetCreature(_partnerId))
            if (partner->IsAlive() && !partner->IsEngaged())
                partner->AI()->AttackStart(who);
    }

    void JustDied(Unit* killer) override
    {
        BossAI::JustDied(killer);
        Talk(SAY_DEATH);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId != EVENT_BLAST_WAVE)
            return;

        CastWithAmount(me, me, SPELL_BLAST_WAVE, AMOUNT_BLAST_WAVE);
        events.ScheduleEvent(EVENT_BLAST_WAVE, 25s);
    }

private:
    uint32 const _partnerId;
    uint32 const _dragonDisplay;
};
}

struct boss_celia_harlow_dc : public GilneasCityDC::HarlowAI
{
    boss_celia_harlow_dc(Creature* creature) : HarlowAI(creature, GilneasCityDC::DATA_CELIA,
        GilneasCityDC::DATA_MORTIMER, GilneasCityDC::DISPLAY_CELIA_DRAGONKIN) { }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(GilneasCityDC::EVENT_CORRUPTION, 3s);
        events.ScheduleEvent(GilneasCityDC::EVENT_IMMOLATE, 5s);
        events.ScheduleEvent(GilneasCityDC::EVENT_SHADOW_WORD_PAIN, 7s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case GilneasCityDC::EVENT_IMMOLATE:
                CastAtRandom(GilneasCityDC::SPELL_IMMOLATE, GilneasCityDC::AMOUNT_IMMOLATE_TICK,
                    GilneasCityDC::AMOUNT_IMMOLATE_HIT);
                events.ScheduleEvent(eventId, 8s);
                break;
            case GilneasCityDC::EVENT_SHADOW_WORD_PAIN:
                CastAtRandom(GilneasCityDC::SPELL_SHADOW_WORD_PAIN, GilneasCityDC::AMOUNT_SHADOW_WORD_PAIN);
                events.ScheduleEvent(eventId, 11s);
                break;
            case GilneasCityDC::EVENT_CORRUPTION:
                CastAtRandom(GilneasCityDC::SPELL_CORRUPTION, GilneasCityDC::AMOUNT_CORRUPTION);
                events.ScheduleEvent(eventId, 6s);
                break;
            default:
                HarlowAI::ExecuteEvent(eventId);
                break;
        }
    }

private:
    void CastAtRandom(uint32 spellId, int32 first, int32 second = 0)
    {
        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, GilneasCityDC::HarlowSpellRange, true))
            GilneasCityDC::CastWithAmount(me, target, spellId, first, second);
    }
};

struct boss_mortimer_harlow_dc : public GilneasCityDC::HarlowAI
{
    boss_mortimer_harlow_dc(Creature* creature) : HarlowAI(creature, GilneasCityDC::DATA_MORTIMER,
        GilneasCityDC::DATA_CELIA, GilneasCityDC::DISPLAY_MORTIMER_DRAGONKIN) { }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(GilneasCityDC::EVENT_HOLY_STRIKE, 4s);
        events.ScheduleEvent(GilneasCityDC::EVENT_CONSECRATION, 7s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case GilneasCityDC::EVENT_HOLY_STRIKE:
                DoCastVictim(GilneasCityDC::SPELL_HOLY_STRIKE);
                events.ScheduleEvent(eventId, 9s);
                break;
            case GilneasCityDC::EVENT_CONSECRATION:
                GilneasCityDC::CastWithAmount(me, me, GilneasCityDC::SPELL_CONSECRATION,
                    GilneasCityDC::AMOUNT_CONSECRATION);
                events.ScheduleEvent(eventId, 12s);
                break;
            default:
                HarlowAI::ExecuteEvent(eventId);
                break;
        }
    }
};

void AddSC_boss_harlows_dc()
{
    RegisterGilneasCityCreatureAI(boss_celia_harlow_dc);
    RegisterGilneasCityCreatureAI(boss_mortimer_harlow_dc);
}
