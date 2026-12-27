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

// Scarlet Citadel (map 816) -- the five bosses.
//
// All fights are ours and built for groups with playerbots: every boss can be attacked from the first second to the
// last, helpers walk in on the floor and fight, and nothing asks a player to click or to stand on a spot.
//
// Spells are stock ones. Most of them grow with the level of the caster (the creatures have exp 0, see
// 02_templates.sql). Consecration does not, so its amount is worked out from the health of a player of that level.

#include "CreatureScript.h"
#include "DCBalanceReference.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "scarlet_citadel_dc.h"

using namespace ScarletCitadelDC;

namespace
{
enum Spells
{
    // Sacred Fist Daelus
    SPELL_UPPERCUT           = 18072,
    SPELL_GROUND_SMASH       = 12734,

    // Darkcaller Rayn
    SPELL_SHADOW_SHOCK       = 17234,

    // Rayn and High Inquisitor Mariella
    SPELL_SHADOW_WORD_PAIN   = 17146,
    SPELL_SHADOW_BOLT_VOLLEY = 17228,

    // Grand Sorcerer Ardaeus
    SPELL_ARCANE_BOLT        = 15254,
    SPELL_ARCANE_EXPLOSION   = 15253,
    SPELL_FLAMESTRIKE        = 16102,

    // High Inquisitor Mariella
    SPELL_MIND_BLAST         = 17287,
    SPELL_PSYCHIC_SCREAM     = 22884,
    SPELL_SHADOWFORM         = 22917,

    // High General Abbendis
    SPELL_CLEAVE             = 40504,
    SPELL_HOLY_FIRE          = 17142,
    SPELL_HAMMER_OF_JUSTICE  = 13005,
    SPELL_CONSECRATION       = 20922,

    // Daelus and Abbendis
    SPELL_FRENZY             = 8269
};

// The GroupID of the rows in creature_text. All bosses share the first four.
enum Texts
{
    SAY_AGGRO              = 0,
    SAY_HELPERS            = 1,
    SAY_SLAY               = 2,
    SAY_DEATH              = 3,

    EMOTE_DAELUS_GUARDED   = 4,
    SAY_MARIELLA_SHADOW    = 4,
    SAY_ABBENDIS_CHALLENGE = 4,
    SAY_ABBENDIS_NOT_YET   = 5
};

enum Events
{
    EVENT_ABILITY_1 = 1,
    EVENT_ABILITY_2,
    EVENT_ABILITY_3,
    EVENT_ABILITY_4
};

// Health of the reference player at level 80; dc_balance_reference has its growth above that.
float const ReferenceHealthAt80 = 13134.0f;
float const ConsecrationHealthPct = 3.0f;

uint32 const HelperCorpseTime = 10 * IN_MILLISECONDS;

// Checked against the floor and the path mesh of the building: SCRIPT_POINTS in tools/citadel_data.py.
Position const DisciplePositions[] =
{
    { 180.0f, -70.0f, 18.2f, 5.85f },
    { 180.0f, -90.0f, 18.2f, 0.46f }
};

Position const RaynFelhunterPositions[] =
{
    { 173.0f, -128.0f, 18.1f, 5.57f },
    { 187.0f, -128.0f, 18.3f, 3.85f }
};

Position const StatuePositions[] =
{
    { 248.6f,  -93.6f, 18.75f, 5.49f },
    { 261.4f,  -93.6f, 18.75f, 3.94f },
    { 248.6f, -106.4f, 18.75f, 0.79f },
    { 261.4f, -106.4f, 18.75f, 2.35f }
};

Position const MariellaFelhunterPositions[] =
{
    { 193.0f, 18.0f, 30.95f, 1.57f },
    { 193.0f, 34.0f, 30.95f, 4.71f }
};

Position const GuardPosition    = { 374.0f, -128.5f, 32.3f, 1.57f };
Position const ChaplainPosition = { 374.0f, -132.0f, 31.3f, 1.57f };
}

struct ScarletCitadelBossAI : public BossAI
{
    ScarletCitadelBossAI(Creature* creature, uint32 bossId) : BossAI(creature, bossId) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer() && roll_chance_i(50))
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* killer) override
    {
        BossAI::JustDied(killer);
        Talk(SAY_DEATH);
    }

protected:
    void SummonHelper(uint32 entry, Position const& position)
    {
        // BossAI::JustSummoned puts the helper into the fight and removes it when the fight ends.
        me->SummonCreature(entry, position, TEMPSUMMON_CORPSE_TIMED_DESPAWN, HelperCorpseTime);
    }
};

// 5842000 - Sacred Fist Daelus. At 70% and 35% two disciples join him; he takes half the damage while one of them
// lives.
struct boss_sacred_fist_daelus_dc : public ScarletCitadelBossAI
{
    boss_sacred_fist_daelus_dc(Creature* creature) : ScarletCitadelBossAI(creature, DATA_DAELUS) { }

    void Reset() override
    {
        ScarletCitadelBossAI::Reset();
        ScheduleHealthCheckEvent({ 70, 35 }, [&]
        {
            Talk(SAY_HELPERS);
            Talk(EMOTE_DAELUS_GUARDED);
            for (Position const& position : DisciplePositions)
                SummonHelper(NPC_DISCIPLE, position);
        });
        ScheduleHealthCheckEvent(20, [&]
        {
            DoCastSelf(SPELL_FRENZY, true);
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        ScarletCitadelBossAI::JustEngagedWith(who);
        events.ScheduleEvent(EVENT_ABILITY_1, 8s, 11s);
        events.ScheduleEvent(EVENT_ABILITY_2, 15s, 18s);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        if (summons.IsAnyCreatureWithEntryAlive(NPC_DISCIPLE))
            damage /= 2;

        ScarletCitadelBossAI::DamageTaken(attacker, damage, type, school);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ABILITY_1:
                DoCastVictim(SPELL_UPPERCUT);
                events.ScheduleEvent(EVENT_ABILITY_1, 13s, 17s);
                break;
            case EVENT_ABILITY_2:
                DoCastSelf(SPELL_GROUND_SMASH);
                events.ScheduleEvent(EVENT_ABILITY_2, 18s, 22s);
                break;
            default:
                break;
        }
    }
};

// 5842001 - Darkcaller Rayn, optional. Calls two felhunters at 60%.
struct boss_darkcaller_rayn_dc : public ScarletCitadelBossAI
{
    boss_darkcaller_rayn_dc(Creature* creature) : ScarletCitadelBossAI(creature, DATA_RAYN) { }

    void Reset() override
    {
        ScarletCitadelBossAI::Reset();
        ScheduleHealthCheckEvent(60, [&]
        {
            Talk(SAY_HELPERS);
            for (Position const& position : RaynFelhunterPositions)
                SummonHelper(NPC_CITADEL_FELHUNTER, position);
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        ScarletCitadelBossAI::JustEngagedWith(who);
        events.ScheduleEvent(EVENT_ABILITY_1, 3s, 5s);
        events.ScheduleEvent(EVENT_ABILITY_2, 7s, 9s);
        events.ScheduleEvent(EVENT_ABILITY_3, 14s, 17s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ABILITY_1:
                DoCastRandomTarget(SPELL_SHADOW_SHOCK, 0, 20.0f);
                events.ScheduleEvent(EVENT_ABILITY_1, 6s, 8s);
                break;
            case EVENT_ABILITY_2:
                DoCastRandomTarget(SPELL_SHADOW_WORD_PAIN, 0, 30.0f);
                events.ScheduleEvent(EVENT_ABILITY_2, 11s, 14s);
                break;
            case EVENT_ABILITY_3:
                DoCastSelf(SPELL_SHADOW_BOLT_VOLLEY);
                events.ScheduleEvent(EVENT_ABILITY_3, 15s, 19s);
                break;
            default:
                break;
        }
    }
};

// 5842002 - Grand Sorcerer Ardaeus. Statues of his chamber wake at 75%, 50% and 25%: a knight and a magister.
struct boss_grand_sorcerer_ardaeus_dc : public ScarletCitadelBossAI
{
    boss_grand_sorcerer_ardaeus_dc(Creature* creature) : ScarletCitadelBossAI(creature, DATA_ARDAEUS) { }

    void Reset() override
    {
        ScarletCitadelBossAI::Reset();
        ScheduleHealthCheckEvent({ 75, 50, 25 }, [&]
        {
            Talk(SAY_HELPERS);
            uint32 const first = urand(0, 1);
            SummonHelper(NPC_STATUE_KNIGHT, StatuePositions[first]);
            SummonHelper(NPC_STATUE_MAGISTER, StatuePositions[first + 2]);
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        ScarletCitadelBossAI::JustEngagedWith(who);
        events.ScheduleEvent(EVENT_ABILITY_1, 1s);
        events.ScheduleEvent(EVENT_ABILITY_2, 8s, 10s);
        events.ScheduleEvent(EVENT_ABILITY_3, 14s, 17s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ABILITY_1:
                DoCastVictim(SPELL_ARCANE_BOLT);
                events.ScheduleEvent(EVENT_ABILITY_1, 4s, 5s);
                break;
            case EVENT_ABILITY_2:
                DoCastRandomTarget(SPELL_FLAMESTRIKE, 0, 30.0f);
                events.ScheduleEvent(EVENT_ABILITY_2, 13s, 16s);
                break;
            case EVENT_ABILITY_3:
                DoCastSelf(SPELL_ARCANE_EXPLOSION);
                events.ScheduleEvent(EVENT_ABILITY_3, 14s, 18s);
                break;
            default:
                break;
        }
    }
};

// 5842003 - High Inquisitor Mariella. Two felhunters at 60%, Shadowform at 35%. Mind Blast can be interrupted.
struct boss_high_inquisitor_mariella_dc : public ScarletCitadelBossAI
{
    boss_high_inquisitor_mariella_dc(Creature* creature) : ScarletCitadelBossAI(creature, DATA_MARIELLA) { }

    void Reset() override
    {
        ScarletCitadelBossAI::Reset();
        me->RemoveAurasDueToSpell(SPELL_SHADOWFORM);
        ScheduleHealthCheckEvent(60, [&]
        {
            Talk(SAY_HELPERS);
            for (Position const& position : MariellaFelhunterPositions)
                SummonHelper(NPC_CITADEL_FELHUNTER, position);
        });
        ScheduleHealthCheckEvent(35, [&]
        {
            Talk(SAY_MARIELLA_SHADOW);
            DoCastSelf(SPELL_SHADOWFORM, true);
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        ScarletCitadelBossAI::JustEngagedWith(who);
        events.ScheduleEvent(EVENT_ABILITY_1, 3s, 5s);
        events.ScheduleEvent(EVENT_ABILITY_2, 8s, 10s);
        events.ScheduleEvent(EVENT_ABILITY_3, 16s, 20s);
        events.ScheduleEvent(EVENT_ABILITY_4, 24s, 28s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ABILITY_1:
                DoCastRandomTarget(SPELL_SHADOW_WORD_PAIN, 0, 30.0f);
                events.ScheduleEvent(EVENT_ABILITY_1, 10s, 13s);
                break;
            case EVENT_ABILITY_2:
                DoCastVictim(SPELL_MIND_BLAST);
                events.ScheduleEvent(EVENT_ABILITY_2, 11s, 14s);
                break;
            case EVENT_ABILITY_3:
                DoCastSelf(SPELL_SHADOW_BOLT_VOLLEY);
                events.ScheduleEvent(EVENT_ABILITY_3, 16s, 20s);
                break;
            case EVENT_ABILITY_4:
                DoCastSelf(SPELL_PSYCHIC_SCREAM);
                events.ScheduleEvent(EVENT_ABILITY_4, 30s, 36s);
                break;
            default:
                break;
        }
    }
};

// 5842004 - High General Abbendis. Nobody can attack her before her three captains are dead. A guard and a chaplain
// come out of the chapel behind the altar at 66% and 33%.
struct boss_high_general_abbendis_dc : public ScarletCitadelBossAI
{
    boss_high_general_abbendis_dc(Creature* creature) : ScarletCitadelBossAI(creature, DATA_ABBENDIS) { }

    void Reset() override
    {
        ScarletCitadelBossAI::Reset();
        me->SetImmuneToAll(!CaptainsDown());
        ScheduleHealthCheckEvent({ 66, 33 }, [&]
        {
            Talk(SAY_HELPERS);
            SummonHelper(NPC_GUARD, GuardPosition);
            SummonHelper(NPC_CHAPLAIN, ChaplainPosition);
        });
        ScheduleHealthCheckEvent(20, [&]
        {
            DoCastSelf(SPELL_FRENZY, true);
        });
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_CAPTAINS_DOWN)
            return;

        me->SetImmuneToAll(false);
        Talk(SAY_ABBENDIS_CHALLENGE);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (CaptainsDown())
        {
            ScarletCitadelBossAI::MoveInLineOfSight(who);
            return;
        }

        if (_saidNotYet || !who->IsPlayer() || !me->IsWithinDistInMap(who, 30.0f))
            return;

        _saidNotYet = true;
        Talk(SAY_ABBENDIS_NOT_YET);
    }

    void JustEngagedWith(Unit* who) override
    {
        ScarletCitadelBossAI::JustEngagedWith(who);
        events.ScheduleEvent(EVENT_ABILITY_1, 6s, 8s);
        events.ScheduleEvent(EVENT_ABILITY_2, 11s, 14s);
        events.ScheduleEvent(EVENT_ABILITY_3, 18s, 22s);
        events.ScheduleEvent(EVENT_ABILITY_4, 15s, 17s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ABILITY_1:
                DoCastVictim(SPELL_CLEAVE);
                events.ScheduleEvent(EVENT_ABILITY_1, 7s, 10s);
                break;
            case EVENT_ABILITY_2:
                DoCastRandomTarget(SPELL_HOLY_FIRE, 0, 30.0f);
                events.ScheduleEvent(EVENT_ABILITY_2, 14s, 18s);
                break;
            case EVENT_ABILITY_3:
                DoCastRandomTarget(SPELL_HAMMER_OF_JUSTICE, 0, 10.0f, true, false, false);     // never the tank
                events.ScheduleEvent(EVENT_ABILITY_3, 24s, 30s);
                break;
            case EVENT_ABILITY_4:
                me->CastCustomSpell(SPELL_CONSECRATION, SPELLVALUE_BASE_POINT0, GetConsecrationDamage(), me);
                events.ScheduleEvent(EVENT_ABILITY_4, 20s, 24s);
                break;
            default:
                break;
        }
    }

private:
    bool CaptainsDown() const
    {
        return !instance || instance->GetData(DATA_CAPTAINS_DOWN);
    }

    // Per second and target. The spell itself has a fixed amount for level 40.
    int32 GetConsecrationDamage() const
    {
        float health = ReferenceHealthAt80;
        if (DarkChaos::BalanceReference::Growth const* growth = DarkChaos::BalanceReference::Find(me->GetLevel()))
            health *= growth->health;

        return int32(CalculatePct(health, ConsecrationHealthPct));
    }

    bool _saidNotYet = false;
};

void AddSC_boss_scarlet_citadel_dc()
{
    RegisterScarletCitadelCreatureAI(boss_sacred_fist_daelus_dc);
    RegisterScarletCitadelCreatureAI(boss_darkcaller_rayn_dc);
    RegisterScarletCitadelCreatureAI(boss_grand_sorcerer_ardaeus_dc);
    RegisterScarletCitadelCreatureAI(boss_high_inquisitor_mariella_dc);
    RegisterScarletCitadelCreatureAI(boss_high_general_abbendis_dc);
}
