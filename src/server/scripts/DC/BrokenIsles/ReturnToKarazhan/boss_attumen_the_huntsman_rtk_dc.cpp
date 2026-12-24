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
 * Return to Karazhan: Attumen the Huntsman and Midnight (map 1651).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/ReturnToKarazhan/boss_attumen_the_huntsman.cpp).
 *
 *   boss_attumen_the_huntsman_rtk            creature 114262
 *   npc_midnight_rtk                         creature 114264
 *   npc_intangible_presence_rtk              creature 114315
 *
 * DC deltas vs the source:
 *   * 3.3.5 has no vehicle for this rider: Attumen is one creature that sits on Midnight's look. At half health he gets
 *     off and Midnight stands beside him as a creature of her own. At full health she is his mount again.
 *   * Attumen is the boss: he "dies" first, his real death (loot, credit) comes with Midnight's.
 *   * Intangible Presence sits on one player only. In the source everybody carried it and a dispel of a wrong one hurt
 *     the whole group, which bots cannot tell apart. It ends by a dispel or by itself after 18 seconds.
 *   * Spectral Charge was switched off in the source and is not ported.
 *
 * What a bot has to do: fight on; the healer dispels Intangible Presence if it can.
 */

#include "ObjectMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "return_to_karazhan_dc.h"

using namespace ReturnToKarazhan;

namespace
{
enum AttumenTexts
{
    SAY_AGGRO                       = 0,
    SAY_INTANGIBLE_PRESENCE         = 1,
    SAY_RIDERLESS                   = 2,
    SAY_DEATH                       = 3,
    SAY_MIGHTY_STOMP                = 4,

    EMOTE_MIDNIGHT_ENRAGE           = 0
};

enum AttumenSpells
{
    SPELL_INTANGIBLE_PRESENCE       = 227404,
    SPELL_INTANGIBLE_PRESENCE_DMG   = 227415,
    SPELL_SHIMMERING                = 227422,
    SPELL_MIGHTY_STOMP              = 227363,
    SPELL_MORTAL_STRIKE             = 227493,
    SPELL_SHARED_SUFFERING          = 228852,
    SPELL_RIDERLESS                 = 227338,
    SPELL_MEZAIR                    = 227339,
    SPELL_ENRAGE                    = 228895
};

enum AttumenMisc
{
    ACTION_MIDNIGHT_ENRAGE          = 10,
    POINT_BACK_TO_ATTUMEN           = 1,
    HEALTH_PCT_DISMOUNT             = 50,
    HEALTH_PCT_NEXT_DISMOUNT        = 15,
    UNIT_FLAGS_UNTOUCHABLE          = UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE
};

// The spectre of one player: the debuff can be dispelled, the spectre hurts everybody until then.
void HauntPlayer(Creature* caster)
{
    Unit* target = caster->AI()->SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true, false);
    if (!target)
        target = caster->AI()->SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true);
    if (!target || !caster->AddAura(SPELL_INTANGIBLE_PRESENCE, target))
        return;

    if (Creature* spectre = caster->SummonCreature(NPC_INTANGIBLE_PRESENCE, target->GetPosition(),
        TEMPSUMMON_TIMED_DESPAWN, 25 * IN_MILLISECONDS))
        spectre->AI()->SetGUID(target->GetGUID());
}
}

struct boss_attumen_the_huntsman_rtk : public BossAI
{
    boss_attumen_the_huntsman_rtk(Creature* creature) : BossAI(creature, DATA_ATTUMEN) { }

    void Reset() override
    {
        _Reset();
        _fallen = false;
        _dismountAt = HEALTH_PCT_DISMOUNT;
        SetInvincibility(true);
        me->RemoveUnitFlag(UnitFlags(UNIT_FLAGS_UNTOUCHABLE));
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetStandState(UNIT_STAND_STATE_STAND);
        RemoveAurasFromPlayers(instance, { SPELL_INTANGIBLE_PRESENCE });
        MountMidnight();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
    }

    void ScheduleTasks() override
    {
        ScheduleTimedEvent(6s, [this]
        {
            Talk(SAY_INTANGIBLE_PRESENCE);
            HauntPlayer(me);
        }, 58s);
        ScheduleTimedEvent(14s, [this]
        {
            Talk(SAY_MIGHTY_STOMP);
            DoCastAOE(SPELL_MIGHTY_STOMP);
        }, 14s);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damagetype,
        SpellSchoolMask damageSchoolMask) override
    {
        BossAI::DamageTaken(attacker, damage, damagetype, damageSchoolMask);

        if (_fallen)
        {
            damage = 0;
            return;
        }

        if (!me->IsEngaged())
            return;

        bool const last = damage + 1 >= me->GetHealth();
        if (me->IsMounted() && (last || me->HealthBelowPctDamaged(_dismountAt, damage)))
            DismountMidnight();
        if (last)
            Fall();
    }

    void SummonedCreatureDies(Creature* summon, Unit* killer) override
    {
        if (summon->GetEntry() == NPC_MIDNIGHT && _fallen)
            Die(killer);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        RemoveAurasFromPlayers(instance, { SPELL_INTANGIBLE_PRESENCE });
    }

private:
    void MountMidnight()
    {
        if (CreatureTemplate const* midnight = sObjectMgr->GetCreatureTemplate(NPC_MIDNIGHT))
            if (CreatureModel const* model = midnight->GetFirstValidModel())
                me->Mount(model->CreatureDisplayID);
    }

    void DismountMidnight()
    {
        Talk(SAY_RIDERLESS);
        scheduler.CancelAll();
        me->Dismount();
        me->SummonCreature(NPC_MIDNIGHT, me->GetPosition(), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30 * IN_MILLISECONDS);

        ScheduleTimedEvent(8s, [this]
        {
            DoCastVictim(SPELL_MORTAL_STRIKE);
        }, 16s);
        ScheduleTimedEvent(16s, [this]
        {
            DoCastVictim(SPELL_SHARED_SUFFERING);
        }, 18s);
        // Remount cancels all timers, so this one may not be a repeating one of ScheduleTimedEvent.
        scheduler.Schedule(5s, [this](TaskContext context)
        {
            Creature* midnight = summons.GetCreatureWithEntry(NPC_MIDNIGHT);
            if (!midnight || midnight->IsFullHealth())
                Remount();
            else
                context.Repeat(1s);
        });
    }

    void Remount()
    {
        scheduler.CancelAll();
        summons.DespawnEntry(NPC_MIDNIGHT);
        MountMidnight();
        uint32 const pct = uint32(me->GetHealthPct());
        _dismountAt = pct > HEALTH_PCT_NEXT_DISMOUNT ? pct - HEALTH_PCT_NEXT_DISMOUNT : 0;
        ScheduleTasks();
    }

    void Fall()
    {
        _fallen = true;
        scheduler.CancelAll();
        me->InterruptNonMeleeSpells(false);
        me->SetUnitFlag(UnitFlags(UNIT_FLAGS_UNTOUCHABLE));
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->StopMoving();
        me->SetStandState(UNIT_STAND_STATE_DEAD);
        SendAction(summons.GetCreatureWithEntry(NPC_MIDNIGHT), ACTION_MIDNIGHT_ENRAGE);

        // Should Midnight be gone without having died, nobody has to wait for her.
        scheduler.Schedule(3s, [this](TaskContext context)
        {
            Creature* midnight = summons.GetCreatureWithEntry(NPC_MIDNIGHT);
            if (midnight && midnight->IsAlive())
                context.Repeat(3s);
            else if (_fallen)
                Die(nullptr);
        });
    }

    void Die(Unit* killer)
    {
        if (!me->IsAlive())
            return;

        SetInvincibility(false);
        Talk(SAY_DEATH);
        Unit::Kill(killer ? killer : me, me);
    }

    bool _fallen = false;
    uint32 _dismountAt = HEALTH_PCT_DISMOUNT;
};

struct npc_midnight_rtk : public ScriptedAI
{
    npc_midnight_rtk(Creature* creature) : ScriptedAI(creature), _summons(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UnitFlags(UNIT_FLAGS_UNTOUCHABLE));
        me->SetHealth(me->CountPctFromMaxHealth(50));
        DoCastSelf(SPELL_RIDERLESS, true);

        ScheduleTimedEvent(3s, [this]
        {
            Creature* attumen = GetAttumen();
            Unit* target = attumen ? attumen->AI()->SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true) : nullptr;
            if (!target)
                return;

            FaceNow(me, target);
            DoCast(target, SPELL_MEZAIR);
        }, 6s);
        ScheduleTimedEvent(7s, [this]
        {
            if (Creature* attumen = GetAttumen())
                me->GetMotionMaster()->MovePoint(POINT_BACK_TO_ATTUMEN,
                    attumen->GetNearPosition(6.0f, frand(0.0f, 6.28f)));
        }, 6s);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_MIDNIGHT_ENRAGE || _free)
            return;

        _free = true;
        scheduler.CancelAll();
        me->InterruptNonMeleeSpells(false);
        me->GetMotionMaster()->Clear();
        me->RemoveAurasDueToSpell(SPELL_RIDERLESS);
        me->RemoveUnitFlag(UnitFlags(UNIT_FLAGS_UNTOUCHABLE));
        me->SetReactState(REACT_AGGRESSIVE);
        Talk(EMOTE_MIDNIGHT_ENRAGE);
        DoCastSelf(SPELL_ENRAGE, true);
        DoZoneInCombat();

        ScheduleTimedEvent(6s, [this]
        {
            HauntPlayer(me);
        }, 40s);
        ScheduleTimedEvent(9s, [this]
        {
            DoCastAOE(SPELL_MIGHTY_STOMP);
        }, 14s);
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _summons.DespawnAll();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // As long as she only stands beside him, he alone decides about the fight.
        if (!_free)
            return;

        _summons.DespawnAll();
        if (Creature* attumen = GetAttumen())
            attumen->AI()->EnterEvadeMode(why);
        me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        if (_free && !UpdateVictim())
            return;

        scheduler.Update(diff);
        if (_free && !me->IsActionPreventedByCasting())
            DoMeleeAttackIfReady();
    }

private:
    Creature* GetAttumen()
    {
        TempSummon* summon = me->ToTempSummon();
        Creature* attumen = summon ? ObjectAccessor::GetCreature(*me, summon->GetSummonerGUID()) : nullptr;
        return attumen && attumen->IsAlive() ? attumen : nullptr;
    }

    SummonList _summons;
    bool _free = false;
};

struct npc_intangible_presence_rtk : public ScriptedAI
{
    npc_intangible_presence_rtk(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UnitFlags(UNIT_FLAGS_UNTOUCHABLE));
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _carrier = guid;
        DoCastSelf(SPELL_SHIMMERING, true);
        if (Unit* carrier = ObjectAccessor::GetUnit(*me, _carrier))
            me->GetMotionMaster()->MoveFollow(carrier, 1.5f, 3.14f);

        ScheduleTimedEvent(500ms, [this]
        {
            Unit* carrier = ObjectAccessor::GetUnit(*me, _carrier);
            if (!carrier || !carrier->IsAlive() || !carrier->HasAura(SPELL_INTANGIBLE_PRESENCE))
                me->DespawnOrUnsummon();
        }, 500ms);
        ScheduleTimedEvent(3s, [this]
        {
            DoCastAOE(SPELL_INTANGIBLE_PRESENCE_DMG, true);
        }, 3s);
        scheduler.Schedule(18s, [this](TaskContext /*context*/)
        {
            if (Unit* carrier = ObjectAccessor::GetUnit(*me, _carrier))
                carrier->RemoveAurasDueToSpell(SPELL_INTANGIBLE_PRESENCE);
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    ObjectGuid _carrier;
};

void AddSC_boss_attumen_the_huntsman_rtk_dc()
{
    RegisterRTKCreatureAI(boss_attumen_the_huntsman_rtk);
    RegisterRTKCreatureAI(npc_midnight_rtk);
    RegisterRTKCreatureAI(npc_intangible_presence_rtk);
}
