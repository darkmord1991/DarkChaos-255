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

// Emerald Sanctum -- Erennius plus the four rotating Wakeners.
//
// The Wakeners keep the CLASSIC EMERALD DRAGON KITS, which is what made them nearly free:
// Ysondre's Lightning Wave and summoned druid spirits, Lethon's Shadow Bolt Whirl and Draw
// Spirit, Emeriss's Volatile Infection and Corruption of the Earth, Taerar's Arcane Blast.
// Every one of those spells was verified present in the live Spell.dbc.
//
// One substitution: Shades of Taerar (24810) is NOT in this client's Spell.dbc -- it was the
// only id in the whole set that came back missing -- so Taerar uses Sleep (24777) for his
// third ability instead. Everything else is the original kit.
//
// All four share DATA_WAKENER, so whichever the week rolled credits the same encounter.
//
// Damage: one swing of a Wakener is about 44,000 before armor, a caster of level 130 has about 65,000 health. Every
// amount of a spell is a fraction of that swing, see EmeraldSanctumScaledDamage.

#include "CreatureScript.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "emerald_sanctum.h"
#include <array>

enum EMSASpells
{
    // shared dragon kit
    SPELL_NOXIOUS_BREATH     = 24818,
    SPELL_TAIL_SWEEP         = 15847,
    SPELL_MARK_OF_NATURE     = 25040,
    SPELL_SEEPING_FOG        = 24814,
    SPELL_CREATURE_NIGHTMARE = 25806,

    // per-dragon signatures
    SPELL_LIGHTNING_WAVE     = 24819,   // Ysondre
    SPELL_SUMMON_DRUIDS      = 24795,   // Ysondre
    SPELL_DRAW_SPIRIT        = 24811,   // Lethon
    SPELL_VOLATILE_INFECTION = 24928,   // Emeriss
    SPELL_VOLATILE_BURST     = 24929,   // Emeriss -- what the infection does to everybody near its carrier
    SPELL_CORRUPTION_EARTH   = 24910,   // Emeriss
    SPELL_ARCANE_BLAST       = 24857,   // Taerar
    SPELL_SLEEP              = 24777,   // Taerar -- stands in for the absent Shades of Taerar

    // Erennius
    SPELL_SHADOW_BOLT_VOLLEY = 40721,   // not 27383: that one multiplies the amount by the level again
    SPELL_CURSE_OF_TONGUES   = 12889,
    SPELL_FEAR               = 26070
};

// Lethon's whirl, one direction after the other. The aura 24834 that casts them cannot carry an amount.
constexpr std::array<uint32, 8> SHADOW_BOLT_WHIRL = { 24820, 24821, 24822, 24823, 24835, 24836, 24837, 24838 };

// Fractions of the caster's melee swing.
constexpr float DAMAGE_NOXIOUS_BREATH    = 0.05f;   // every 3 s and for each of up to six stacks
constexpr float DAMAGE_TAIL_SWEEP        = 0.30f;
constexpr float DAMAGE_LIGHTNING_WAVE    = 0.25f;   // jumps to ten players
constexpr float DAMAGE_SHADOW_BOLT_WHIRL = 0.15f;
constexpr float DAMAGE_DRAW_SPIRIT       = 0.10f;   // every 2 s
constexpr float DAMAGE_VOLATILE_BURST    = 0.12f;   // every 5 s, within 10 yd of the carrier
constexpr float DAMAGE_ARCANE_BLAST      = 0.35f;
constexpr float DAMAGE_SHADOW_VOLLEY     = 0.25f;

// Percent of the victim's health every 2 s, five times. The spell's own 20 would kill the raid every 30 s.
constexpr int32 PERCENT_CORRUPTION_EARTH = 10;

enum EMSAEvents
{
    EVENT_BREATH = 1,
    EVENT_SWEEP,
    EVENT_MARK,
    EVENT_SIGNATURE_1,
    EVENT_SIGNATURE_2,
    EVENT_WHIRL
};

enum EMSASays
{
    SAY_AGGRO    = 0,
    SAY_HALF_HP,
    SAY_SLAY,
    SAY_DEATH
};

// Every encounter in this instance shares one creature_text layout, so the four universal lines
// are wired once here instead of being repeated in each boss. The GroupID IS the Talk()
// argument, and the rows themselves live in 16_creature_text.sql.
//
// SAY_HALF_HP fires ONCE below 50% health rather than off an ability: an ability-triggered line
// would repeat on every cooldown and become spam. Any boss that overrides DamageTaken for its
// own enrage must therefore forward to EmeraldSanctumBossAI::DamageTaken, or it hides this and silently
// loses its half-health line.
//
// Every `Sound` in creature_text is 0 -- the source packs' voice-over sound ids are NOT in our
// SoundEntries.dbc (verified, all missing), so referencing them would only spam the boot log.
struct EmeraldSanctumBossAI : public BossAI
{
    EmeraldSanctumBossAI(Creature* creature, uint32 bossId) : BossAI(creature, bossId) { }

    void Reset() override
    {
        BossAI::Reset();
        _saidHalfHealth = false;
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* killer) override
    {
        BossAI::JustDied(killer);
        Talk(SAY_DEATH);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType, SpellSchoolMask) override
    {
        if (!_saidHalfHealth && me->HealthBelowPct(50))
        {
            _saidHalfHealth = true;
            Talk(SAY_HALF_HP);
        }
    }

protected:
    // bp0/bp1 as a fraction of this creature's melee swing; 0 leaves that effect's own value.
    void CastScaled(Unit* target, uint32 spellId, float bp0Fraction, float bp1Fraction = 0.0f, bool triggered = false)
    {
        if (!target)
            return;

        int32 const bp0 = EmeraldSanctumScaledDamage(me, bp0Fraction);
        int32 const bp1 = EmeraldSanctumScaledDamage(me, bp1Fraction);
        me->CastCustomSpell(target, spellId, bp0Fraction > 0.0f ? &bp0 : nullptr,
            bp1Fraction > 0.0f ? &bp1 : nullptr, nullptr, triggered);
    }

    Unit* RandomTarget(float range = 45.0f)
    {
        return SelectTarget(SelectTargetMethod::Random, 0, range, true);
    }

private:
    bool _saidHalfHealth = false;
};

// ---------------------------------------------------------------- Erennius (mini-boss)
struct boss_erennius : public EmeraldSanctumBossAI
{
    boss_erennius(Creature* creature) : EmeraldSanctumBossAI(creature, DATA_ERENNIUS) { }

    void JustEngagedWith(Unit* who) override
    {
        EmeraldSanctumBossAI::JustEngagedWith(who);
        events.ScheduleEvent(EVENT_SIGNATURE_1, 6s);
        events.ScheduleEvent(EVENT_SIGNATURE_2, 13s);
        events.ScheduleEvent(EVENT_MARK, 22s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SIGNATURE_1:
                CastScaled(me, SPELL_SHADOW_BOLT_VOLLEY, DAMAGE_SHADOW_VOLLEY);
                events.ScheduleEvent(EVENT_SIGNATURE_1, 12s);
                break;
            case EVENT_SIGNATURE_2:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                    DoCast(target, SPELL_CURSE_OF_TONGUES);
                events.ScheduleEvent(EVENT_SIGNATURE_2, 20s);
                break;
            case EVENT_MARK:
                DoCastAOE(SPELL_FEAR);
                events.ScheduleEvent(EVENT_MARK, 26s);
                break;
            default:
                break;
        }
    }
};

namespace
{
    /// Shared body of the four Wakeners: the classic dragon kit. Only the two signature
    /// abilities differ, which is exactly the distinction the rotation is meant to deliver.
    struct WakenerAI : public EmeraldSanctumBossAI
    {
        WakenerAI(Creature* creature) : EmeraldSanctumBossAI(creature, DATA_WAKENER) { }

        virtual void CastFirstSignature() = 0;
        virtual void CastSecondSignature() = 0;

        void JustEngagedWith(Unit* who) override
        {
            EmeraldSanctumBossAI::JustEngagedWith(who);
            events.ScheduleEvent(EVENT_BREATH, 8s);
            events.ScheduleEvent(EVENT_SWEEP, 12s);
            events.ScheduleEvent(EVENT_MARK, 18s);
            events.ScheduleEvent(EVENT_SIGNATURE_1, 15s);
            events.ScheduleEvent(EVENT_SIGNATURE_2, 27s);
        }

        void JustDied(Unit* killer) override
        {
            EmeraldSanctumBossAI::JustDied(killer);
            // The three rows of the encounter (one per mode) know Ysondre only, whichever dragon the week has brought.
            if (me->GetEntry() != NPC_YSONDRE)
                me->GetMap()->UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, NPC_YSONDRE, me);
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_BREATH:
                    CastScaled(me->GetVictim(), SPELL_NOXIOUS_BREATH, 0.0f, DAMAGE_NOXIOUS_BREATH);
                    events.ScheduleEvent(EVENT_BREATH, 16s);
                    break;
                case EVENT_SWEEP:
                    CastScaled(me, SPELL_TAIL_SWEEP, DAMAGE_TAIL_SWEEP);
                    events.ScheduleEvent(EVENT_SWEEP, 14s);
                    break;
                case EVENT_MARK:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 45.0f, true))
                        DoCast(target, SPELL_MARK_OF_NATURE);
                    events.ScheduleEvent(EVENT_MARK, 24s);
                    break;
                case EVENT_SIGNATURE_1:
                    CastFirstSignature();
                    events.ScheduleEvent(EVENT_SIGNATURE_1, 20s);
                    break;
                case EVENT_SIGNATURE_2:
                    CastSecondSignature();
                    events.ScheduleEvent(EVENT_SIGNATURE_2, 30s);
                    break;
                default:
                    break;
            }
        }
    };
}

struct boss_wakener_ysondre : public WakenerAI
{
    boss_wakener_ysondre(Creature* creature) : WakenerAI(creature) { }

    void CastFirstSignature() override
    {
        CastScaled(RandomTarget(), SPELL_LIGHTNING_WAVE, DAMAGE_LIGHTNING_WAVE);
    }

    void CastSecondSignature() override
    {
        DoCastAOE(SPELL_SUMMON_DRUIDS);
    }
};

struct boss_wakener_lethon : public WakenerAI
{
    boss_wakener_lethon(Creature* creature) : WakenerAI(creature) { }

    void Reset() override
    {
        WakenerAI::Reset();
        _whirl = 0;
    }

    // The first signature starts the whirl, from then on a bolt flies every 5 s.
    void CastFirstSignature() override
    {
        events.RescheduleEvent(EVENT_WHIRL, 0s);
    }

    void CastSecondSignature() override
    {
        CastScaled(me, SPELL_DRAW_SPIRIT, DAMAGE_DRAW_SPIRIT);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId != EVENT_WHIRL)
        {
            WakenerAI::ExecuteEvent(eventId);
            return;
        }

        // The bolts strike in a wide cone in front of their caster: four to the left, four to the right.
        uint32 const step = _whirl++ % SHADOW_BOLT_WHIRL.size();
        float const forward = me->GetOrientation();
        float const turn = step < 4 ? 0.75f - step / 8.0f : (8 - step) / 8.0f - 0.75f;
        me->SetOrientation(forward + turn * float(M_PI));
        CastScaled(me, SHADOW_BOLT_WHIRL[step], DAMAGE_SHADOW_BOLT_WHIRL, 0.0f, true);
        me->SetOrientation(forward);
        events.RescheduleEvent(EVENT_WHIRL, 5s);
    }

private:
    uint32 _whirl = 0;
};

struct boss_wakener_emeriss : public WakenerAI
{
    boss_wakener_emeriss(Creature* creature) : WakenerAI(creature) { }

    void CastFirstSignature() override
    {
        if (Unit* target = RandomTarget())
            DoCast(target, SPELL_VOLATILE_INFECTION);
    }

    void CastSecondSignature() override
    {
        me->CastCustomSpell(me, SPELL_CORRUPTION_EARTH, &PERCENT_CORRUPTION_EARTH, nullptr, nullptr, false);
    }
};

// 24928 -- Volatile Infection. Only Emeriss of this raid is meant, the world boss keeps the spell as it is.
class spell_emerald_sanctum_volatile_infection : public AuraScript
{
    PrepareAuraScript(spell_emerald_sanctum_volatile_infection);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_VOLATILE_BURST });
    }

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        Unit* caster = GetCaster();
        Unit* target = GetTarget();
        if (!caster || !target || caster->GetEntry() != NPC_EMERISS)
            return;

        PreventDefaultAction();
        int32 const damage = EmeraldSanctumScaledDamage(caster, DAMAGE_VOLATILE_BURST);
        target->CastCustomSpell(target, SPELL_VOLATILE_BURST, &damage, nullptr, nullptr, true, nullptr, aurEff);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_emerald_sanctum_volatile_infection::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

struct boss_wakener_taerar : public WakenerAI
{
    boss_wakener_taerar(Creature* creature) : WakenerAI(creature) { }

    void CastFirstSignature() override
    {
        CastScaled(RandomTarget(), SPELL_ARCANE_BLAST, 0.0f, DAMAGE_ARCANE_BLAST);
    }

    void CastSecondSignature() override
    {
        DoCastAOE(SPELL_SLEEP);
    }
};

void AddSC_boss_emerald_sanctum()
{
    RegisterEmeraldSanctumCreatureAI(boss_erennius);
    RegisterEmeraldSanctumCreatureAI(boss_wakener_ysondre);
    RegisterEmeraldSanctumCreatureAI(boss_wakener_lethon);
    RegisterEmeraldSanctumCreatureAI(boss_wakener_emeriss);
    RegisterEmeraldSanctumCreatureAI(boss_wakener_taerar);
    RegisterSpellScript(spell_emerald_sanctum_volatile_infection);
}
