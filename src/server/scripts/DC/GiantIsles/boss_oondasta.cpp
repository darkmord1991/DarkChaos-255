/*
 * Giant Isles - Boss: Oondasta
 * ============================================================================
 * King of Dinosaurs - The apex predator of Giant Isles
 * Based on MoP world boss mechanics adapted for WotLK 3.3.5a
 *
 * ABILITIES:
 *   - Crushing Charge: Charges a random target, dealing massive damage
 *   - Frill Blast: Frontal cone attack dealing shadow damage
 *   - Growing Fury: Enrage stacking buff the longer the fight goes
 *   - Piercing Roar: Fear effect on all nearby players
 *   - Alpha Predator: Summons Young Oondasta adds periodically
 * ============================================================================
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "Player.h"
#include "World.h"
#include "Chat.h"
#include "GameTime.h"
#include "DC/CrossSystem/CrossSystemWorldBossMgr.h"
#include "dc_giant_isles_boss_health.h"

#include <cmath>

// Stock spells with fitting amounts for level 80; the name behind each number is the name in Spell.dbc.
enum OondastaSpells
{
    // Main abilities
    SPELL_CRUSHING_CHARGE       = 55220,  // Stampede: charge, 5,000 damage and knockback
    SPELL_FRILL_BLAST           = 57570,  // Shadow Breath: 7,500 shadow damage in a cone
    SPELL_PIERCING_ROAR         = 36629,  // Terrifying Roar: 5 s fear around him
    SPELL_GROWING_FURY          = 63391,  // Increased Physical Damage: 10%, 60 s, stacks

    // Visual effects
    SPELL_BERSERK               = 26662,  // Hard enrage
    SPELL_CHAOS_AURA            = 28126,  // Chaos visual effect

    // Add spells
    SPELL_YOUNG_BITE            = 55602,  // Vicious Bite: 3,500 damage
};

// SPELL_CRUSHING_CHARGE has no range limit of its own; without one he would run across the whole island
constexpr float CRUSHING_CHARGE_RANGE = 45.0f;

// Radius of the two spells in Spell.dbc
constexpr float FRILL_BLAST_RADIUS = 15.0f;
constexpr float PIERCING_ROAR_RADIUS = 20.0f;

enum OondastaEvents
{
    EVENT_CRUSHING_CHARGE       = 1,
    EVENT_FRILL_BLAST           = 2,
    EVENT_PIERCING_ROAR         = 3,
    EVENT_GROWING_FURY          = 4,
    EVENT_SUMMON_ADDS           = 5,
    EVENT_BERSERK               = 6,
    EVENT_HP_CHECK              = 7,
    EVENT_HEADCOUNT             = 8,
};

enum OondastaTexts
{
    SAY_AGGRO                   = 0,
    SAY_CHARGE                  = 1,
    SAY_SUMMON                  = 2,
    SAY_FRILL_BLAST             = 3,
    SAY_BERSERK                 = 4,
    SAY_DEATH                   = 5,
    SAY_KILL                    = 6,
};

enum OondastaData
{
    NPC_OONDASTA                = 400100,
    NPC_YOUNG_OONDASTA          = 400400,

    // Timers (in milliseconds)
    TIMER_CRUSHING_CHARGE       = 25000,
    TIMER_FRILL_BLAST           = 15000,
    TIMER_PIERCING_ROAR         = 45000,
    TIMER_GROWING_FURY          = 20000,
    TIMER_SUMMON_ADDS           = 60000,
    TIMER_BERSERK               = 600000, // 10 minutes enrage
};

// ============================================================================
// BOSS AI: OONDASTA
// ============================================================================

class boss_oondasta : public CreatureScript
{
public:
    boss_oondasta() : CreatureScript("boss_oondasta") { }

    struct boss_oondastaAI : public ScriptedAI
    {
        boss_oondastaAI(Creature* creature) : ScriptedAI(creature), summons(me), headcountHealth("Oondasta")
        {
            furyStacks = 0;
            isEnraged = false;
        }

        EventMap events;
        SummonList summons;
        DCGiantIsles::HeadcountHealth headcountHealth;
        uint8 furyStacks;
        bool isEnraged;
        bool hpTriggered[3];

        void Reset() override
        {

            events.Reset();
            summons.DespawnAll();
            furyStacks = 0;
            isEnraged = false;

            me->RemoveAllAuras();
            me->SetReactState(REACT_AGGRESSIVE);
            hpTriggered[0] = hpTriggered[1] = hpTriggered[2] = false;
            headcountHealth.Restore(me);
        }

        void JustRespawned() override
        {
            ScriptedAI::JustRespawned();

            // Notify addon clients via centralized WorldBossMgr
            sWorldBossMgr->OnBossSpawned(me);
        }

        void JustEngagedWith(Unit* who) override
        {
            Talk(SAY_AGGRO);

            // Schedule abilities
            events.ScheduleEvent(EVENT_CRUSHING_CHARGE, 10s);
            events.ScheduleEvent(EVENT_FRILL_BLAST, 8s);
            events.ScheduleEvent(EVENT_PIERCING_ROAR, 30s);
            events.ScheduleEvent(EVENT_GROWING_FURY, 20s);
            events.ScheduleEvent(EVENT_SUMMON_ADDS, 60s);
            events.ScheduleEvent(EVENT_BERSERK, 10min);
            events.ScheduleEvent(EVENT_HP_CHECK, 5s);

            // Notify addon clients via centralized WorldBossMgr
            sWorldBossMgr->OnBossEngaged(me, who);

            // After the engage hook: with DC.WorldBoss.Phase.OnEngage the count must see the fight's phase.
            headcountHealth.OnEngage(me);
            if (headcountHealth.IsActive())
                events.ScheduleEvent(EVENT_HEADCOUNT, headcountHealth.RecountInterval());
        }

        void JustReachedHome() override
        {
            ScriptedAI::JustReachedHome();

            // Release the anti-grief combat phase when the encounter resets (wipe/evade).
            sWorldBossMgr->RestoreBossPhase(me);
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(SAY_DEATH);
            summons.DespawnAll();

            // Notify addon clients via centralized WorldBossMgr
            sWorldBossMgr->OnBossDied(me);
        }

        void KilledUnit(Unit* victim) override
        {
            if (victim->IsPlayer())
            {
                if (urand(0, 100) < 30)
                    Talk(SAY_KILL);
            }
        }

        void JustSummoned(Creature* summon) override
        {
            summons.Summon(summon);

            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                summon->AI()->AttackStart(target);
        }

        void SummonedCreatureDespawn(Creature* summon) override
        {
            summons.Despawn(summon);
        }

        Unit* GetChargeTarget()
        {
            // Get a random ranged target for charge
            std::vector<Unit*> targets;
            for (ThreatReference const* ref : me->GetThreatMgr().GetUnsortedThreatList())
            {
                if (Unit* target = ref->GetVictim())
                {
                    float const distance = me->GetDistance(target);
                    if (target->IsPlayer() && distance > 15.0f && distance < CRUSHING_CHARGE_RANGE)
                        targets.push_back(target);
                }
            }

            if (targets.empty())
                return SelectTarget(SelectTargetMethod::Random, 0, CRUSHING_CHARGE_RANGE, true);

            return targets[urand(0, targets.size() - 1)];
        }

        void DoCrushingCharge()
        {
            if (Unit* target = GetChargeTarget())
            {
                Talk(SAY_CHARGE);

                // Face target and charge; the spell also does the damage
                me->SetFacingToObject(target);
                DoCast(target, SPELL_CRUSHING_CHARGE);
            }
        }

        // The core measures areas and cones from the middle of the caster. His body alone reaches 72 yards, so
        // hardly anybody would stand within 15 or 20 yards of it. Count the radius from the edge of his body.
        void CastFromBodyEdge(uint32 spellId, float radius, Unit* target = nullptr)
        {
            float const radiusFactor = (radius + me->GetCombatReach()) / radius;
            me->CastCustomSpell(spellId, SPELLVALUE_RADIUS_MOD, static_cast<int32>(radiusFactor * 10000.0f), target);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            while (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_CRUSHING_CHARGE:
                        DoCrushingCharge();
                        events.ScheduleEvent(EVENT_CRUSHING_CHARGE, 25s);
                        break;

                    case EVENT_FRILL_BLAST:
                        Talk(SAY_FRILL_BLAST);
                        CastFromBodyEdge(SPELL_FRILL_BLAST, FRILL_BLAST_RADIUS, me->GetVictim());
                        events.ScheduleEvent(EVENT_FRILL_BLAST, 15s);
                        break;

                    case EVENT_PIERCING_ROAR:
                        CastFromBodyEdge(SPELL_PIERCING_ROAR, PIERCING_ROAR_RADIUS);
                        events.ScheduleEvent(EVENT_PIERCING_ROAR, 45s);
                        break;

                    case EVENT_GROWING_FURY:
                        DoCastSelf(SPELL_GROWING_FURY);
                        furyStacks++;

                        // Announce at dangerous stacks
                        if (furyStacks == 5)
                        {
                            me->Yell("Oondasta's fury grows!", LANG_UNIVERSAL);
                        }
                        else if (furyStacks == 10)
                        {
                            me->Yell("Oondasta enters a primal rage!", LANG_UNIVERSAL);
                        }

                        events.ScheduleEvent(EVENT_GROWING_FURY, 20s);
                        break;

                    case EVENT_SUMMON_ADDS:
                        Talk(SAY_SUMMON);

                        // Summon 2-3 Young Oondasta adds
                        for (uint8 i = 0; i < urand(2, 3); ++i)
                        {
                            float angle = frand(0, 2 * M_PI);
                            float dist = frand(10.0f, 20.0f);
                            float x = me->GetPositionX() + dist * cos(angle);
                            float y = me->GetPositionY() + dist * sin(angle);

                            me->SummonCreature(NPC_YOUNG_OONDASTA, x, y, me->GetPositionZ(),
                                me->GetOrientation(), TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 120000);
                        }

                        events.ScheduleEvent(EVENT_SUMMON_ADDS, 60s);
                        break;

                    case EVENT_HP_CHECK:
                    {
                        int hpPct = me->GetHealthPct();
                        const int thresholds[3] = {75, 50, 25};
                        for (int i = 0; i < 3; ++i)
                        {
                            if (!hpTriggered[i] && hpPct <= thresholds[i])
                            {
                                hpTriggered[i] = true;
                                sWorldBossMgr->OnBossHPUpdate(me, static_cast<uint8>(hpPct), static_cast<uint8>(thresholds[i]));
                            }
                        }
                        if (!me->isDead()) events.ScheduleEvent(EVENT_HP_CHECK, 5s);
                    }
                    break;

                    case EVENT_HEADCOUNT:
                        headcountHealth.OnRecount(me);
                        events.ScheduleEvent(EVENT_HEADCOUNT, headcountHealth.RecountInterval());
                        break;

                    case EVENT_BERSERK:
                        if (!isEnraged)
                        {
                            Talk(SAY_BERSERK);
                            DoCastSelf(SPELL_BERSERK);
                            isEnraged = true;
                        }
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_oondastaAI(creature);
    }
};

// ============================================================================
// ADD AI: YOUNG OONDASTA
// ============================================================================

class npc_young_oondasta : public CreatureScript
{
public:
    npc_young_oondasta() : CreatureScript("npc_young_oondasta") { }

    struct npc_young_oondastaAI : public ScriptedAI
    {
        npc_young_oondastaAI(Creature* creature) : ScriptedAI(creature) { }

        uint32 biteTimer;

        void Reset() override
        {
            biteTimer = 3000;
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (biteTimer <= diff)
            {
                DoCastVictim(SPELL_YOUNG_BITE);
                biteTimer = 5000;
            }
            else
                biteTimer -= diff;

            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_young_oondastaAI(creature);
    }
};

// ============================================================================
// REGISTER SCRIPTS
// ============================================================================

void AddSC_boss_oondasta()
{
    new boss_oondasta();
    new npc_young_oondasta();
}
