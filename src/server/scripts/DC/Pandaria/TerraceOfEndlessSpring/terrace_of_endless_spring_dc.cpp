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
 * Terrace of Endless Spring: the four apparitions before the Protectors.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/TerraceOfEndlessSpring/terrace_of_endless_spring.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_apparition_of_fear             creature 64368
 *   npc_apparition_of_terror           creature 66100
 *   npc_night_terrors                  creature 64390
 *   npc_night_terror_summon            creature 64393
 *
 * DC deltas vs LoA:
 *   * The instance script counts the deaths; the apparitions only fight.
 *   * Night Terrors: the spell's hit is a dummy here, so the Apparition of Fear puts the pool under a player itself.
 */

#include "Creature.h"
#include "InstanceScript.h"
#include "PassiveAI.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "terrace_of_endless_spring_dc.h"

using namespace TerraceOfEndlessSpring;

namespace
{
enum ApparitionSpells
{
    SPELL_CHANNELING_CORRUPTION     = 125706,
    SPELL_CORRUPTION_BOLT           = 125713,

    // Fear
    SPELL_OVERWHELMING_FEAR         = 125758,
    SPELL_NIGHT_TERRORS             = 125736,
    SPELL_ENVELOPING_DARKNESS       = 125760,

    // Terror
    SPELL_GRIP_OF_FEAR              = 130115,
    SPELL_UNLEASHED_TERROR          = 130120
};

enum ApparitionEvents
{
    EVENT_CORRUPT = 1,
    EVENT_FIRST_SPELL,
    EVENT_SECOND_SPELL,
    EVENT_SPAWN
};
}

// What both apparitions do while nobody disturbs them: they pour the Sha into the Protectors.
struct npc_apparition_base : public ScriptedAI
{
    npc_apparition_base(Creature* creature) : ScriptedAI(creature), summons(me) { }

    // The way to the Protectors stays open.
    bool CanRespawn() override
    {
        InstanceScript* instance = me->GetInstanceScript();
        return !instance || instance->GetData(DATA_APPARITIONS) != DONE;
    }

    void Reset() override
    {
        events.Reset();
        summons.DespawnAll();
        DoCastSelf(SPELL_CHANNELING_CORRUPTION, true);
        _corruptTimer = 3000;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->InterruptNonMeleeSpells(true);
        me->RemoveAurasDueToSpell(SPELL_CHANNELING_CORRUPTION);
        ScheduleSpells();
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        summons.Despawn(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        summons.DespawnAll();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            Corrupt(diff);
            return;
        }

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    virtual void ScheduleSpells() = 0;
    virtual void ExecuteEvent(uint32 eventId) = 0;

    SummonList summons;

private:
    void Corrupt(uint32 diff)
    {
        if (_corruptTimer > diff)
        {
            _corruptTimer -= diff;
            return;
        }

        _corruptTimer = 3000;
        if (me->IsInEvadeMode())
            return;

        InstanceScript* instance = me->GetInstanceScript();
        if (Creature* protector = instance ? instance->GetCreature(urand(DATA_KAOLAN, DATA_ASANI)) : nullptr)
            DoCast(protector, SPELL_CORRUPTION_BOLT, true);
    }

    uint32 _corruptTimer = 3000;
};

// 64368 - Apparition of Fear
struct npc_apparition_of_fear : public npc_apparition_base
{
    npc_apparition_of_fear(Creature* creature) : npc_apparition_base(creature) { }

protected:
    void ScheduleSpells() override
    {
        events.ScheduleEvent(EVENT_FIRST_SPELL, 8s);
        events.ScheduleEvent(EVENT_SECOND_SPELL, 13s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_FIRST_SPELL)
        {
            DoCastSelf(SPELL_OVERWHELMING_FEAR);
            events.Repeat(12s);
            return;
        }

        DoCastSelf(SPELL_NIGHT_TERRORS);
        for (Player* player : DCPandariaTES::PickVictims(me, 50.0f, 1))
            me->SummonCreature(NPC_NIGHT_TERRORS, player->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 15000);
        events.Repeat(20s);
    }
};

// 66100 - Apparition of Terror
struct npc_apparition_of_terror : public npc_apparition_base
{
    npc_apparition_of_terror(Creature* creature) : npc_apparition_base(creature) { }

protected:
    void ScheduleSpells() override
    {
        events.ScheduleEvent(EVENT_FIRST_SPELL, 5s);
        events.ScheduleEvent(EVENT_SECOND_SPELL, 9s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_FIRST_SPELL)
        {
            DoCastSelf(SPELL_GRIP_OF_FEAR);
            events.Repeat(12s);
            return;
        }

        DoCastSelf(SPELL_UNLEASHED_TERROR);
        events.Repeat(18s);
    }
};

// 64390 - Night Terrors: the dark pool the small ones come out of.
struct npc_night_terrors : public NullCreatureAI
{
    npc_night_terrors(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override
    {
        DCPandariaTES::MakeProp(me);
        events.ScheduleEvent(EVENT_SPAWN, 1s);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        if (events.ExecuteEvent() != EVENT_SPAWN)
            return;

        // The apparition is the summoner, so its list clears them away.
        if (TempSummon* self = me->ToTempSummon())
            if (Unit* apparition = self->GetSummonerUnit())
                apparition->SummonCreature(NPC_NIGHT_TERROR_SUMMON, me->GetPosition(),
                    TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 60000);
        events.Repeat(5s);
    }
};

// 64393 - Night Terror
struct npc_night_terror_summon : public ScriptedAI
{
    npc_night_terror_summon(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        DoZoneInCombat();
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        me->DespawnOrUnsummon(1s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.RescheduleEvent(EVENT_FIRST_SPELL, 2s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (events.ExecuteEvent() == EVENT_FIRST_SPELL)
        {
            for (Player* player : DCPandariaTES::PickVictims(me, 40.0f, 1))
                DoCast(player, SPELL_ENVELOPING_DARKNESS);
            events.Repeat(8s);
        }

        DoMeleeAttackIfReady();
    }
};

void AddSC_terrace_of_endless_spring_dc()
{
    RegisterTESCreatureAI(npc_apparition_of_fear);
    RegisterTESCreatureAI(npc_apparition_of_terror);
    RegisterTESCreatureAI(npc_night_terrors);
    RegisterTESCreatureAI(npc_night_terror_summon);
}
