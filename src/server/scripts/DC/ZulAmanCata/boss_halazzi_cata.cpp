/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Halazzi, the lynx: twice he sends his spirit out of his body and fights beside it as a troll.
// Follows TrinityCore's master branch (GPL version 2 or later). There he changes his entry for the troll shape; here he
// keeps it, so that the credit of the kill stays right, and only looks like the troll.

#include "CreatureScript.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "zulaman_cata.h"

namespace ZulAmanCata::Halazzi
{
enum Texts
{
    SAY_AGGRO           = 0,
    SAY_SLAY            = 1,
    SAY_SABER_LASH      = 2,
    SAY_SPLIT           = 3,
    SAY_MERGE           = 4,
    SAY_DEATH           = 5
};

enum Events
{
    // Halazzi
    EVENT_ENRAGE        = 1,
    EVENT_SABER_LASH,
    EVENT_WATER_TOTEM,
    EVENT_LIGHTNING_TOTEM,
    EVENT_FLAME_SHOCK,
    EVENT_EARTH_SHOCK,
    EVENT_SPLIT,
    EVENT_SPLIT_DONE,
    EVENT_MERGE,
    EVENT_MERGE_DONE,
    EVENT_BERSERK,

    // Spirit of the Lynx and the totem
    EVENT_SHRED_ARMOR,
    EVENT_FLURRY,
    EVENT_LIGHTNING
};

enum HalazziForm
{
    FORM_LYNX,          // one body
    FORM_CHANGING,      // a few seconds in which nothing hurts him
    FORM_TROLL          // beside his spirit
};

constexpr uint32 MAX_SPLITS = 2;

// His troll shape has half of his health, and it is over when he or his spirit has a fifth of it left
constexpr uint32 TROLL_HEALTH_PCT = 50;
constexpr uint32 MERGE_PCT = 20;

constexpr uint32 SplitPct(uint32 splits)
{
    return splits == 0 ? 60 : 30;
}

// Takes so much off the damage that the health does not fall below the percentage
void KeepAbove(Creature const* creature, uint32 pct, uint32& damage)
{
    uint32 const limit = uint32(creature->CountPctFromMaxHealth(int32(pct)));
    uint32 const health = creature->GetHealth();
    damage = health > limit ? std::min(damage, health - limit) : 0;
}

struct boss_halazzi_za826 : public ZaBossAI
{
    boss_halazzi_za826(Creature* creature) : ZaBossAI(creature, DATA_ZA_HALAZZI, SAY_SLAY, SAY_DEATH) { }

    void Reset() override
    {
        ZaBossAI::Reset();
        _splits = 0;
        _form = FORM_LYNX;
        me->SetReactState(REACT_AGGRESSIVE);
        me->RemoveAurasDueToSpell(SPELL_ZA_TRANSFIGURE_TROLL);
        if (_fullHealth)
        {
            me->SetMaxHealth(_fullHealth);
            me->SetFullHealth();
            _fullHealth = 0;
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        ScheduleLynxEvents();
        events.ScheduleEvent(EVENT_BERSERK, 10min);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damageType, SpellSchoolMask schoolMask) override
    {
        switch (_form)
        {
            case FORM_LYNX:
                if (_splits < MAX_SPLITS && me->HealthBelowPctDamaged(int32(SplitPct(_splits)), damage))
                {
                    KeepAbove(me, SplitPct(_splits), damage);
                    _form = FORM_CHANGING;
                    events.ScheduleEvent(EVENT_SPLIT, 1ms);
                }
                break;
            case FORM_CHANGING:
                damage = 0;
                break;
            case FORM_TROLL:
                if (me->HealthBelowPctDamaged(int32(MERGE_PCT), damage))
                {
                    KeepAbove(me, MERGE_PCT, damage);
                    StartMerge();
                }
                break;
        }

        ZaBossAI::DamageTaken(attacker, damage, damageType, schoolMask);
    }

    // The spirit has had enough
    void DoAction(int32 action) override
    {
        if (action == ACTION_ZA_MERGE && _form == FORM_TROLL)
            StartMerge();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ENRAGE:
                DoCastSelf(SPELL_ZA_ENRAGE_LYNX);
                events.Repeat(15s, 25s);
                break;
            case EVENT_SABER_LASH:
                Talk(SAY_SABER_LASH);
                DoCastVictim(SPELL_ZA_SABER_LASH);
                events.Repeat(20s);
                break;
            case EVENT_WATER_TOTEM:
                // Not beside him: its water heals everybody within five yards, so the tank needs room to pull him off
                PlantTotem(NPC_ZA_WATER_TOTEM, 8.0f, 20s);
                events.Repeat(19s);
                break;
            case EVENT_LIGHTNING_TOTEM:
                PlantTotem(NPC_ZA_LIGHTNING_TOTEM, 6.0f, 60s);
                events.Repeat(18s, 25s);
                break;
            case EVENT_FLAME_SHOCK:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 30.0f, true))
                    DoCast(target, SPELL_ZA_FLAME_SHOCK);
                events.Repeat(12s, 16s);
                break;
            case EVENT_EARTH_SHOCK:
                if (CastEarthShock())
                    events.Repeat(10s, 14s);
                else
                    events.Repeat(1s);
                break;
            case EVENT_SPLIT:
                Split();
                break;
            case EVENT_SPLIT_DONE:
                BecomeTroll();
                break;
            case EVENT_MERGE:
                Merge();
                break;
            case EVENT_MERGE_DONE:
                me->SetReactState(REACT_AGGRESSIVE);
                _form = FORM_LYNX;
                ScheduleLynxEvents();
                if (_splits >= MAX_SPLITS)
                    ScheduleTrollEvents();
                break;
            case EVENT_BERSERK:
                DoCastSelf(SPELL_ZA_BERSERK, true);
                break;
            default:
                break;
        }
    }

private:
    void ScheduleLynxEvents()
    {
        events.RescheduleEvent(EVENT_WATER_TOTEM, 9s);
        events.RescheduleEvent(EVENT_SABER_LASH, 10s, 15s);
        events.RescheduleEvent(EVENT_ENRAGE, 15s, 25s);
    }

    void ScheduleTrollEvents()
    {
        events.RescheduleEvent(EVENT_FLAME_SHOCK, 5s, 8s);
        events.RescheduleEvent(EVENT_EARTH_SHOCK, 8s);
        events.RescheduleEvent(EVENT_LIGHTNING_TOTEM, 8s, 12s);
    }

    void CancelAbilities()
    {
        for (uint32 const eventId : { EVENT_ENRAGE, EVENT_SABER_LASH, EVENT_WATER_TOTEM, EVENT_LIGHTNING_TOTEM,
            EVENT_FLAME_SHOCK, EVENT_EARTH_SHOCK })
            events.CancelEvent(eventId);
    }

    void Split()
    {
        ++_splits;
        CancelAbilities();
        Talk(SAY_SPLIT);
        me->RemoveAurasDueToSpell(SPELL_ZA_ENRAGE_LYNX);
        me->SetReactState(REACT_PASSIVE);
        DoCastSelf(SPELL_ZA_TRANSFIGURE, true);
        events.ScheduleEvent(EVENT_SPLIT_DONE, 3s);
    }

    void BecomeTroll()
    {
        if (!_fullHealth)
            _fullHealth = me->GetMaxHealth();

        DoCastSelf(SPELL_ZA_TRANSFIGURE_TROLL, true);
        me->SetMaxHealth(CalculatePct(_fullHealth, TROLL_HEALTH_PCT));
        me->SetFullHealth();
        me->SetReactState(REACT_AGGRESSIVE);
        _form = FORM_TROLL;
        ScheduleTrollEvents();

        me->SummonCreature(NPC_ZA_SPIRIT_OF_THE_LYNX, me->GetNearPosition(4.0f, float(M_PI) / 2.0f),
            TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3000);
    }

    // Called while damage is dealt, so the change itself waits for the next update
    void StartMerge()
    {
        _form = FORM_CHANGING;
        CancelAbilities();
        events.ScheduleEvent(EVENT_MERGE, 1ms);
    }

    void Merge()
    {
        Talk(SAY_MERGE);
        me->SetReactState(REACT_PASSIVE);
        summons.DoAction(ACTION_ZA_MERGE);
        me->RemoveAurasDueToSpell(SPELL_ZA_TRANSFIGURE_TROLL);
        if (_fullHealth)
            me->SetMaxHealth(_fullHealth);
        me->SetHealth(me->CountPctFromMaxHealth(int32(SplitPct(_splits - 1))));
        events.ScheduleEvent(EVENT_MERGE_DONE, 3s);
    }

    void PlantTotem(uint32 entry, float distance, Milliseconds duration)
    {
        Position const pos = me->GetNearPosition(distance, frand(0.0f, 2.0f * float(M_PI)));
        me->SummonCreature(entry, pos, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, uint32(duration.count()));
    }

    // It stops a spell, so he waits for somebody who is casting one
    bool CastEarthShock()
    {
        Unit* caster = SelectTarget(SelectTargetMethod::Random, 0, [this](Unit const* unit)
        {
            return unit->IsPlayer() && unit->IsWithinDist(me, 30.0f) && unit->IsNonMeleeSpellCast(false);
        });
        if (!caster)
            return false;

        DoCast(caster, SPELL_ZA_EARTH_SHOCK);
        return true;
    }

    HalazziForm _form = FORM_LYNX;
    uint32 _splits = 0;
    uint32 _fullHealth = 0;     // of the whole Halazzi, known while he is a troll and until the fight is over
};

// 7424143 - Spirit of the Lynx
struct npc_halazzi_lynx_za826 : public ScriptedAI
{
    npc_halazzi_lynx_za826(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (Unit* halazzi = summoner->ToUnit())
            DoCast(halazzi, SPELL_ZA_TRANSFORM_VISUAL, true);
        DoCastSelf(SPELL_ZA_SPIRIT_VISUAL, true);
        DoZoneInCombat();
        events.ScheduleEvent(EVENT_SHRED_ARMOR, 4s);
        events.ScheduleEvent(EVENT_FLURRY, 5s, 10s);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damageType, SpellSchoolMask schoolMask) override
    {
        ScriptedAI::DamageTaken(attacker, damage, damageType, schoolMask);

        if (_leaving)
        {
            damage = 0;
            return;
        }

        if (!me->HealthBelowPctDamaged(int32(MERGE_PCT), damage))
            return;

        KeepAbove(me, MERGE_PCT, damage);
        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* halazzi = instance->GetCreature(DATA_ZA_HALAZZI))
                halazzi->AI()->DoAction(ACTION_ZA_MERGE);
    }

    // Back into his body
    void DoAction(int32 action) override
    {
        if (action != ACTION_ZA_MERGE || _leaving)
            return;

        _leaving = true;
        events.Reset();
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* halazzi = instance->GetCreature(DATA_ZA_HALAZZI))
            {
                DoCast(halazzi, SPELL_ZA_TRANSFORM_VISUAL, true);
                me->GetMotionMaster()->MovePoint(0, halazzi->GetPosition(), FORCED_MOVEMENT_RUN);
            }
        me->DespawnOrUnsummon(2s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_leaving || !UpdateVictim())
            return;

        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SHRED_ARMOR:
                    DoCastVictim(SPELL_ZA_SHRED_ARMOR);
                    events.Repeat(4s);
                    break;
                case EVENT_FLURRY:
                    DoCastSelf(SPELL_ZA_LYNX_FLURRY);
                    events.Repeat(15s, 20s);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    bool _leaving = false;
};

// 7424224 - Corrupted Lightning Totem (Daakara plants it too)
struct npc_zulaman_lightning_totem_za826 : public ScriptedAI
{
    npc_zulaman_lightning_totem_za826(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoZoneInCombat();
        events.ScheduleEvent(EVENT_LIGHTNING, 2400ms);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        if (events.ExecuteEvent() != EVENT_LIGHTNING)
            return;

        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 30.0f, true))
            DoCast(target, SPELL_ZA_LIGHTNING);
        events.ScheduleEvent(EVENT_LIGHTNING, 2400ms);
    }
};

// 7452755 - Refreshing Water Totem: heals friend and foe within five yards
struct npc_halazzi_water_totem_za826 : public ScriptedAI
{
    npc_halazzi_water_totem_za826(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoZoneInCombat();
        DoCastSelf(SPELL_ZA_REFRESHING_STREAM, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 /*diff*/) override { }
};
}

void AddSC_boss_halazzi_za826()
{
    using namespace ZulAmanCata;
    using namespace ZulAmanCata::Halazzi;

    RegisterZulAmanCataCreatureAI(boss_halazzi_za826);
    RegisterZulAmanCataCreatureAI(npc_halazzi_lynx_za826);
    RegisterZulAmanCataCreatureAI(npc_zulaman_lightning_totem_za826);
    RegisterZulAmanCataCreatureAI(npc_halazzi_water_totem_za826);
}
