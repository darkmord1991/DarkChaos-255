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
 * Siege of Orgrimmar - the inner sanctum: from the Siegecrafter to the Paragons and on to Garrosh
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfOrgrimmar/siege_of_orgrimmar.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_soo_srathik_amber_master       creature 72929
 *   npc_soo_resonating_amber           creature 72966
 *   npc_soo_korthik_honor_guard        creature 72954
 *   npc_soo_kovok                      creature 72927
 *   npc_soo_alchemist_kixen            creature 73696
 *   npc_soo_overlord_saurfang          creature 73716
 *   npc_soo_blood_of_yshaarj           creature 73411
 *   npc_soo_ichor_of_yshaarj           creature 73415
 *   npc_soo_harbinger_of_yshaarj       creature 73452
 *   npc_soo_korkron_reaper             creature 73414
 *
 * The Klaxxi Skirmishers (73012) only fight with their weapons and need no script.
 *
 * DC deltas vs LoA:
 *   * The amber and the pools of blood were area triggers: the creature looks once a second who stands in it.
 *   * A pool also dries up when bots have stood around it for five seconds: they do not step into it.
 *   * Saurfang speaks once per visit; his words need nobody's click and hold nobody up.
 */

#include "PassiveAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "siege_of_orgrimmar_dc.h"
#include "../pandaria_script_helpers.h"

using namespace SiegeOfOrgrimmar;
using namespace DCPandariaSoO;

namespace
{
enum InnerSanctumSpells
{
    SPELL_AMBER_BLAST               = 146511,
    SPELL_RESONATING_AMBER_SUMMON   = 146455,
    SPELL_RESONATING_AMBER          = 146452,
    SPELL_RESONATING_AMBER_AREA     = 146454,
    SPELL_FRENZIED_ASSAULT          = 146536,
    SPELL_PIERCE                    = 146556,
    SPELL_MIGHTY_CLEAVE             = 146605,
    SPELL_GROUND_SLAM               = 146621,
    SPELL_POISON_BLAST              = 146606,
    SPELL_ALCHEMICAL_MASTERY        = 148451,

    SPELL_SUMMON_ICHOR              = 147567,
    SPELL_BLOOD_OF_YSHAARJ          = 147554,
    SPELL_BLOOD_OF_YSHAARJ_POOL     = 147437,
    SPELL_EMPOWERING_CORRUPTION     = 147564,
    SPELL_YSHAARJ_TOUCHED           = 147553,
    SPELL_GRASP_OF_YSHAARJ          = 147647,
    SPELL_REAPER                    = 147644,
    SPELL_REAPER_CHARGE             = 147640
};

enum InnerSanctumEvents
{
    EVENT_AMBER_BLAST               = 1,
    EVENT_RESONATING_AMBER,
    EVENT_FRENZIED_ASSAULT,
    EVENT_PIERCE,
    EVENT_MIGHTY_CLEAVE,
    EVENT_GROUND_SLAM,
    EVENT_POISON_BLAST,
    EVENT_ALCHEMICAL_MASTERY,
    EVENT_YSHAARJ_TOUCHED,
    EVENT_GRASP_OF_YSHAARJ,
    EVENT_REAPER,
    EVENT_CHARGE
};

float const AmberRadius             = 6.0f;
float const BloodRadius             = 5.0f;
float const BloodRadiusForBots      = 15.0f;
float const WatchRadius             = 60.0f;
uint32 const MaxIchors              = 4;

// What the fighters of these rooms have in common.
struct InnerSanctumAI : public ScriptedAI
{
    InnerSanctumAI(Creature* creature) : ScriptedAI(creature), summons(creature) { }

    void Reset() override
    {
        events.Reset();
        summons.DespawnAll();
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
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            Execute(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    virtual void Execute(uint32 eventId) = 0;

    Player* PickFar(float radius) const
    {
        return PickFarFighter(me, me->GetPosition(), radius);
    }

    SummonList summons;
};

// 72929 - Sra'thik Amber-Master
struct npc_soo_srathik_amber_master : public InnerSanctumAI
{
    npc_soo_srathik_amber_master(Creature* creature) : InnerSanctumAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_AMBER_BLAST, 1500ms);
        events.ScheduleEvent(EVENT_RESONATING_AMBER, 8500ms);
    }

protected:
    void Execute(uint32 eventId) override
    {
        if (eventId == EVENT_AMBER_BLAST)
        {
            if (Player* player = PickFar(60.0f))
                DoCast(player, SPELL_AMBER_BLAST);
            events.ScheduleEvent(EVENT_AMBER_BLAST, 3100ms, 3500ms);
        }
        else if (eventId == EVENT_RESONATING_AMBER)
        {
            if (Player* player = PickFar(60.0f))
                DoCast(player, SPELL_RESONATING_AMBER_SUMMON, true);
            events.ScheduleEvent(EVENT_RESONATING_AMBER, 18s, 26s);
        }
    }
};

// 72966 - Resonating Amber: hurts whoever stands near it until its master is dead.
struct npc_soo_resonating_amber : public NullCreatureAI
{
    npc_soo_resonating_amber(Creature* creature) : NullCreatureAI(creature)
    {
        MakeProp(me);
        ShowLook(me, SPELL_RESONATING_AMBER_AREA);
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 1000)
            return;

        _timer = 0;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), AmberRadius))
            if (std::abs(player->GetPositionZ() - me->GetPositionZ()) < 10.0f)
                HoldDamage(me, player, SPELL_RESONATING_AMBER, 2s, 5);
    }

private:
    uint32 _timer = 0;
};

// 72954 - Kor'thik Honor Guard
struct npc_soo_korthik_honor_guard : public InnerSanctumAI
{
    npc_soo_korthik_honor_guard(Creature* creature) : InnerSanctumAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_PIERCE, 5s);
        events.ScheduleEvent(EVENT_FRENZIED_ASSAULT, 9s);
    }

protected:
    void Execute(uint32 eventId) override
    {
        if (eventId == EVENT_PIERCE)
        {
            DoCastVictim(SPELL_PIERCE);
            events.ScheduleEvent(EVENT_PIERCE, 9s);
        }
        else if (eventId == EVENT_FRENZIED_ASSAULT)
        {
            DoCastSelf(SPELL_FRENZIED_ASSAULT);
            events.ScheduleEvent(EVENT_FRENZIED_ASSAULT, 12s);
        }
    }
};

// 72927 - Kovok, in the middle of the Paragons' chamber
struct npc_soo_kovok : public InnerSanctumAI
{
    npc_soo_kovok(Creature* creature) : InnerSanctumAI(creature)
    {
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_MIGHTY_CLEAVE, 3500ms);
        events.ScheduleEvent(EVENT_GROUND_SLAM, 10s);
        events.ScheduleEvent(EVENT_POISON_BLAST, 13s);
    }

protected:
    void Execute(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_MIGHTY_CLEAVE:
                DoCastVictim(SPELL_MIGHTY_CLEAVE);
                events.ScheduleEvent(EVENT_MIGHTY_CLEAVE, 6s);
                break;
            case EVENT_GROUND_SLAM:
                DoCastSelf(SPELL_GROUND_SLAM);
                events.ScheduleEvent(EVENT_GROUND_SLAM, 10s);
                break;
            case EVENT_POISON_BLAST:
                DoCastSelf(SPELL_POISON_BLAST);
                events.ScheduleEvent(EVENT_POISON_BLAST, 8s, 10s);
                break;
            default:
                break;
        }
    }
};

// 73696 - Grand Master Alchemist Ki'xen
struct npc_soo_alchemist_kixen : public InnerSanctumAI
{
    npc_soo_alchemist_kixen(Creature* creature) : InnerSanctumAI(creature)
    {
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_ALCHEMICAL_MASTERY, 2500ms);
    }

protected:
    void Execute(uint32 eventId) override
    {
        if (eventId != EVENT_ALCHEMICAL_MASTERY)
            return;

        if (Player* player = PickFar(60.0f))
            DoCast(player, SPELL_ALCHEMICAL_MASTERY);
        events.ScheduleEvent(EVENT_ALCHEMICAL_MASTERY, 7s);
    }
};

// 73716 - High Overlord Saurfang, wounded at the way to the Paragons. He speaks once somebody is near (IntroZones of
// the instance script).
struct npc_soo_overlord_saurfang : public ScriptedAI
{
    npc_soo_overlord_saurfang(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_START_INTRO || _hasSpoken)
            return;

        _hasSpoken = true;
        Milliseconds time = 0ms;
        uint8 group = 0;
        for (Milliseconds pause : { 0ms, 6800ms, 5500ms, 6000ms, 8500ms, 11300ms, 5000ms })
        {
            time += pause;
            DCPandaria::SayIfText(me, group++, nullptr, time);
        }
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    bool _hasSpoken = false;
};

// 73411 - Blood of Y'Shaarj: a pool Ichors rise from. It dries up when somebody has stood in it for five seconds; every
// second in it makes him stronger and weaker at once.
struct npc_soo_blood_of_yshaarj : public NullCreatureAI
{
    npc_soo_blood_of_yshaarj(Creature* creature) : NullCreatureAI(creature), _ichors(creature)
    {
        MakeProp(me);
    }

    void Reset() override
    {
        _risen = 0;
    }

    void JustSummoned(Creature* summon) override
    {
        _ichors.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _ichors.Despawn(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        _ichors.Despawn(summon);
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 1000)
            return;

        _timer = 0;
        if (!me->GetDynObject(SPELL_BLOOD_OF_YSHAARJ_POOL))
            ShowLook(me, SPELL_BLOOD_OF_YSHAARJ_POOL);

        bool isStoodIn = false;
        bool isWatched = false;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), WatchRadius))
        {
            if (std::abs(player->GetPositionZ() - me->GetPositionZ()) > 15.0f)
                continue;

            isWatched = true;
            bool const isInside = me->GetExactDist2d(player) <= BloodRadius;
            isStoodIn = isStoodIn || isInside
                || (IsBot(player) && me->GetExactDist2d(player) <= BloodRadiusForBots);
            if (isInside)
                me->AddAura(SPELL_BLOOD_OF_YSHAARJ, player);
        }

        // Bots pull every Ichor back to their camp and never come to the pool: for them alone it dries up by itself.
        _stoodIn = isStoodIn ? _stoodIn + 1 : 0;
        if (_stoodIn >= 5
            || (_risen >= MaxIchors && isWatched && !HasHuman(me->GetMap(), me->GetPosition(), WatchRadius)))
        {
            // Those that have risen already stay.
            HideLook(me, SPELL_BLOOD_OF_YSHAARJ_POOL);
            me->DespawnOrUnsummon(1ms);
            return;
        }

        _riseTime = isWatched ? _riseTime + 1 : 0;
        if (_riseTime >= 5)
        {
            _riseTime = 0;
            if (_ichors.size() < MaxIchors)
            {
                ++_risen;
                DoCastSelf(SPELL_SUMMON_ICHOR, true);
            }
        }
    }

private:
    SummonList _ichors;
    uint32 _timer = 0;
    uint32 _stoodIn = 0;
    uint32 _riseTime = 0;
    uint32 _risen = 0;
};

// 73415 - Ichor of Y'Shaarj: its death strengthens those near it.
struct npc_soo_ichor_of_yshaarj : public ScriptedAI
{
    npc_soo_ichor_of_yshaarj(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->GetMotionMaster()->MoveRandom(5.0f);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DoCastSelf(SPELL_EMPOWERING_CORRUPTION, true);
        me->DespawnOrUnsummon(2500ms);
    }
};

// 73452 - Harbinger of Y'Shaarj
struct npc_soo_harbinger_of_yshaarj : public InnerSanctumAI
{
    npc_soo_harbinger_of_yshaarj(Creature* creature) : InnerSanctumAI(creature)
    {
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->CallForHelp(15.0f);
        events.ScheduleEvent(EVENT_YSHAARJ_TOUCHED, 10s, 15s);
        events.ScheduleEvent(EVENT_GRASP_OF_YSHAARJ, 8s, 14s);
    }

protected:
    void Execute(uint32 eventId) override
    {
        if (eventId == EVENT_YSHAARJ_TOUCHED)
        {
            DoCast(GetWeakestFriend(), SPELL_YSHAARJ_TOUCHED);
            events.ScheduleEvent(EVENT_YSHAARJ_TOUCHED, 12s);
        }
        else if (eventId == EVENT_GRASP_OF_YSHAARJ)
        {
            DoCastSelf(SPELL_GRASP_OF_YSHAARJ);
            events.ScheduleEvent(EVENT_GRASP_OF_YSHAARJ, 18s);
        }
    }

private:
    Creature* GetWeakestFriend() const
    {
        Creature* weakest = me;
        for (uint32 entry : { NPC_HARBINGER_OF_YSHAARJ, NPC_KORKRON_REAPER })
        {
            std::list<Creature*> friends;
            me->GetCreatureListWithEntryInGrid(friends, entry, 40.0f);
            for (Creature* other : friends)
                if (other->IsAlive() && other->GetHealthPct() < weakest->GetHealthPct())
                    weakest = other;
        }

        return weakest;
    }
};

// 73414 - Kor'kron Reaper
struct npc_soo_korkron_reaper : public InnerSanctumAI
{
    npc_soo_korkron_reaper(Creature* creature) : InnerSanctumAI(creature)
    {
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->CallForHelp(15.0f);
        events.ScheduleEvent(EVENT_REAPER, 6500ms);
        events.ScheduleEvent(EVENT_CHARGE, 7s);
    }

protected:
    void Execute(uint32 eventId) override
    {
        if (eventId == EVENT_REAPER)
        {
            DoCastVictim(SPELL_REAPER);
            events.ScheduleEvent(EVENT_REAPER, 14500ms);
        }
        else if (eventId == EVENT_CHARGE)
        {
            if (Player* player = PickFar(40.0f))
                DoCast(player, SPELL_REAPER_CHARGE);
            events.ScheduleEvent(EVENT_CHARGE, 15s);
        }
    }
};
}

void AddSC_soo_inner_sanctum_dc()
{
    RegisterSoOCreatureAI(npc_soo_srathik_amber_master);
    RegisterSoOCreatureAI(npc_soo_resonating_amber);
    RegisterSoOCreatureAI(npc_soo_korthik_honor_guard);
    RegisterSoOCreatureAI(npc_soo_kovok);
    RegisterSoOCreatureAI(npc_soo_alchemist_kixen);
    RegisterSoOCreatureAI(npc_soo_overlord_saurfang);
    RegisterSoOCreatureAI(npc_soo_blood_of_yshaarj);
    RegisterSoOCreatureAI(npc_soo_ichor_of_yshaarj);
    RegisterSoOCreatureAI(npc_soo_harbinger_of_yshaarj);
    RegisterSoOCreatureAI(npc_soo_korkron_reaper);
}
