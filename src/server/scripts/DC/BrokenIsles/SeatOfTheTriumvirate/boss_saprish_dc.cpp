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
 * Seat of the Triumvirate (map 1753): Saprish, second boss, his pets and traps, and the void tears before him.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheSeatOfTheTriumvirate/boss_saprish.cpp at d107da614).
 *
 *   boss_saprish                       122316
 *   npc_sott_darkfang                  122319
 *   npc_sott_shadewing                 125340
 *   npc_sott_void_trap                 124427
 *   npc_sott_void_tear_portal          123767
 *   npc_sott_rift_warden               122571
 *   spell_sott_darkened_remnant        248128
 *
 * What a bot has to do: kill the Rift Warden at each of the three void tears (when nobody but bots is there, Saprish
 * also comes without that, see the instance script), then fight Saprish. Damage on a pet is damage on him.
 *
 * DC deltas vs LegionCore:
 *   * Saprish brings his pets himself, so they come, reset and go with him. Every hit on a pet goes to Saprish, and the
 *     pets show his health. Legion shares it through a spell that 3.3.5 does not have.
 *   * A trap is a creature that looks who comes near; 3.3.5 has no area that goes with a unit.
 *   * Umbral Flanking: he runs to one marked player after the other, and the core deals the damage of 247246 instead of
 *     fixed numbers.
 *   * Ravaging Darkness is a teleport to a player and the cone Legion's text names. LegionCore also put a second spell
 *     (245806) on everybody each second; its numbers would kill in six seconds.
 */

#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "ThreatManager.h"
#include "seat_of_the_triumvirate_dc.h"
#include <algorithm>
#include <vector>

namespace SeatOfTheTriumvirate::Saprish
{
enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_DEATH                       = 1,
    SAY_KILL                        = 2,
    SAY_FLANKING                    = 3,
    SAY_FLANKING_WARNING            = 4,        // whispered to each marked player

    SAY_LOCUS_WALKER                = 0
};

enum Spells
{
    // Saprish
    SPELL_HUNTERS_RUSH              = 247145,
    SPELL_UMBRAL_FLANKING_MARK      = 247245,
    SPELL_UMBRAL_FLANKING           = 247246,

    // Darkfang
    SPELL_SHADOW_POUNCE             = 245742,
    SPELL_RAVAGING_DARKNESS         = 245802,
    SPELL_RAVAGING_DARKNESS_CONE    = 245803,

    // Shadewing, Mythic
    SPELL_SWOOP                     = 248829,
    SPELL_DREAD_SCREECH             = 248831,

    // Void Trap
    SPELL_VOID_TRAP                 = 245903,
    SPELL_VOID_TRAP_STUN            = 246026,
    SPELL_OVERLOAD                  = 247207,

    // Void tears
    SPELL_TEAR_MARKER               = 246258,
    SPELL_TEAR_MARKER_TALL          = 248144,
    SPELL_DARKENED_REMNANT          = 248128,
    SPELL_DARKENED_REMNANT_MISSILE  = 248129,
    SPELL_STYGIAN_BLAST             = 248133,
    SPELL_VOID_FRAGMENT             = 250188
};

enum Events
{
    EVENT_TRAPS                     = 1,
    EVENT_OVERLOAD,
    EVENT_FLANKING_MARK,
    EVENT_FLANKING,
    EVENT_ROOM_CHECK,

    // Pets
    EVENT_POUNCE                    = 1,
    EVENT_POUNCE_LANDS,
    EVENT_RAVAGING_DARKNESS,
    EVENT_SWOOP,
    EVENT_SWOOP_LANDS,
    EVENT_DREAD_SCREECH,

    // Rift Warden
    EVENT_DARKENED_REMNANT          = 1,
    EVENT_STYGIAN_BLAST,
    EVENT_VOID_FRAGMENT
};

Position const DarkfangPosition = { 5910.95f, 10697.99f, 13.66f, 4.0f };
Position const ShadewingPosition = { 5918.35f, 10693.65f, 13.66f, 4.0f };

float const FightRadius = 70.0f;
float const TrapRadius = 3.0f;

// 122316 - Saprish
struct boss_saprish : public BossAI
{
    boss_saprish(Creature* creature) : BossAI(creature, DATA_SAPRISH) { }

    void Reset() override
    {
        _Reset();
        me->RemoveAurasDueToSpell(SPELL_HUNTERS_RUSH);
        DCLegionFight::RemoveAurasFromPlayers(instance, { SPELL_UMBRAL_FLANKING_MARK });

        if (instance->GetData(DATA_PORTALS_CLOSED))
            Appear();
        else
        {
            MakePicture(me);
            me->SetVisible(false);
        }
    }

    void DoAction(int32 action) override
    {
        // Hidden and in combat: a bot struck before he was there. He has to come out all the same.
        if (action == ACTION_APPEAR && (!me->IsInCombat() || !me->IsVisible()))
        {
            summons.DespawnAll();
            Appear();
            if (me->IsInCombat())
                summons.DoZoneInCombat();
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        DCLegionFight::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        summons.DoZoneInCombat();

        events.ScheduleEvent(EVENT_TRAPS, 8s);
        events.ScheduleEvent(EVENT_OVERLOAD, 15s);
        events.ScheduleEvent(EVENT_FLANKING_MARK, 20s);
        events.ScheduleEvent(EVENT_ROOM_CHECK, 5s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCLegionFight::SayIfText(me, SAY_KILL);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        DCLegionFight::SayIfText(me, SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        DCLegionFight::RemoveAurasFromPlayers(instance, { SPELL_UMBRAL_FLANKING_MARK });

        // He comes for the staff.
        if (Creature* walker = me->GetMap()->SummonCreature(NPC_LOCUS_WALKER_STAFF, PlaceAround(me, me->GetPosition(),
            4.0f, frand(0.0f, 2.0f * float(M_PI))), nullptr, 20 * IN_MILLISECONDS))
        {
            MakePicture(walker);
            DCLegionFight::SayIfText(walker, SAY_LOCUS_WALKER, nullptr, 2s);
        }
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
            switch (eventId)
            {
                case EVENT_TRAPS:
                    ThrowTraps();
                    events.Repeat(16s);
                    break;
                case EVENT_OVERLOAD:
                    for (ObjectGuid const& guid : summons)
                        if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                            if (summon->GetEntry() == NPC_VOID_TRAP)
                                DCLegionFight::SendAction(summon, ACTION_OVERLOAD);
                    events.Repeat(20s);
                    break;
                case EVENT_FLANKING_MARK:
                    MarkPlayers();
                    events.ScheduleEvent(EVENT_FLANKING, 6s);
                    events.Repeat(35s);
                    break;
                case EVENT_FLANKING:
                    if (StrikeNextPlayer())
                        events.Repeat(1s);
                    break;
                case EVENT_ROOM_CHECK:
                    if (!me->IsWithinDist2d(&me->GetHomePosition(), FightRadius))
                    {
                        EnterEvadeMode(EVADE_REASON_BOUNDARY);
                        return;
                    }
                    events.Repeat(2500ms);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    void Appear()
    {
        me->SetVisible(true);
        UnmakePicture(me, REACT_AGGRESSIVE);
        me->SummonCreature(NPC_DARKFANG, DarkfangPosition, TEMPSUMMON_MANUAL_DESPAWN);
        if (GetDifficulty() == DUNGEON_DIFFICULTY_EPIC)
            me->SummonCreature(NPC_SHADEWING, ShadewingPosition, TEMPSUMMON_MANUAL_DESPAWN);
    }

    void ThrowTraps()
    {
        Unit* victim = me->GetVictim();
        if (!victim)
            return;

        for (uint32 i = urand(3, 6); i > 0; --i)
            me->SummonCreature(NPC_VOID_TRAP, PlaceAround(me, victim->GetPosition(), frand(4.0f, 9.0f),
                frand(0.0f, 2.0f * float(M_PI))), TEMPSUMMON_TIMED_DESPAWN, 45 * IN_MILLISECONDS);
    }

    void MarkPlayers()
    {
        DoCastAOE(SPELL_UMBRAL_FLANKING_MARK, true);
        for (Player* player : DCLegionFight::LivingPlayers(me->GetMap()))
            if (player->HasAura(SPELL_UMBRAL_FLANKING_MARK))
                DCLegionFight::SayIfText(me, SAY_FLANKING_WARNING, player);
    }

    // False when no marked player is left.
    bool StrikeNextPlayer()
    {
        for (Player* player : DCLegionFight::LivingPlayers(me->GetMap()))
        {
            if (!player->HasAura(SPELL_UMBRAL_FLANKING_MARK))
                continue;

            player->RemoveAurasDueToSpell(SPELL_UMBRAL_FLANKING_MARK);
            if (!me->IsWithinDist2d(player, FightRadius))
                continue;

            if (urand(0, 2) == 0)
                DCLegionFight::SayIfText(me, SAY_FLANKING);

            float x, y, z;
            player->GetClosePoint(x, y, z, me->GetObjectSize(), 1.0f, player->GetAngle(me) - player->GetOrientation());
            me->GetMotionMaster()->MoveCharge(x, y, z);
            DoCast(player, SPELL_UMBRAL_FLANKING, true);
            me->AddAura(SPELL_HUNTERS_RUSH, me);
            return true;
        }

        return false;
    }
};

// Darkfang and Shadewing have no health of their own.
struct SaprishPetAI : public ScriptedAI
{
    SaprishPetAI(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (summoner)
            _saprish = summoner->GetGUID();
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damageType, SpellSchoolMask schoolMask) override
    {
        uint32 const amount = damage;
        damage = 0;
        if (!amount || !attacker || attacker == me)
            return;

        // A hit without damage makes no threat.
        if (me->CanHaveThreatList())
            me->GetThreatMgr().AddThreat(attacker, float(amount), nullptr, true);

        Creature* saprish = GetSaprish();
        if (saprish && saprish->IsAlive() && !saprish->IsInEvadeMode())
            Unit::DealDamage(attacker, saprish, amount, nullptr, damageType, schoolMask, nullptr, false);
    }

protected:
    Creature* GetSaprish() const { return ObjectAccessor::GetCreature(*me, _saprish); }

    // False when there is nothing to fight for.
    bool FollowSaprish(uint32 diff)
    {
        _healthTimer += diff;
        if (_healthTimer < 500)
            return true;

        _healthTimer = 0;
        Creature* saprish = GetSaprish();
        if (!saprish || !saprish->IsAlive() || !saprish->IsInCombat())
            return false;

        me->SetHealth(std::max<uint32>(1, me->CountPctFromMaxHealth(int32(saprish->GetHealthPct()))));
        return true;
    }

    Unit* AnyPlayer()
    {
        return SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true);
    }

    // Whoever attacks a pet attacks him.
    void CallSaprish(Unit* who)
    {
        Creature* saprish = GetSaprish();
        if (who && saprish && saprish->IsAlive() && !saprish->IsInCombat() && !saprish->IsInEvadeMode())
            saprish->AI()->AttackStart(who);
    }

    // Leaps at a random player; the spell that hurts there follows when it lands.
    bool LeapAtAnyone(float speed, float height)
    {
        Unit* target = AnyPlayer();
        if (!target)
            return false;

        me->GetMotionMaster()->MoveJump(target->GetPosition(), speed, height);
        return true;
    }

    EventMap _events;

private:
    ObjectGuid _saprish;
    uint32 _healthTimer = 0;
};

// 122319 - Darkfang
struct npc_sott_darkfang : public SaprishPetAI
{
    npc_sott_darkfang(Creature* creature) : SaprishPetAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        SetRavaging(false);
    }

    void JustEngagedWith(Unit* who) override
    {
        CallSaprish(who);
        _events.ScheduleEvent(EVENT_POUNCE, 1500ms);
        _events.ScheduleEvent(EVENT_RAVAGING_DARKNESS, 4s);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_RAVAGING_DARKNESS_CONE || !target->IsPlayer())
            return;

        if (Creature* saprish = GetSaprish())
            saprish->AddAura(SPELL_HUNTERS_RUSH, saprish);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (!FollowSaprish(diff))
        {
            EnterEvadeMode(EVADE_REASON_OTHER);
            return;
        }

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_ravaging)
            SetRavaging(false);

        if (uint32 const eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_POUNCE:
                    if (LeapAtAnyone(24.0f, 8.0f))
                        _events.ScheduleEvent(EVENT_POUNCE_LANDS, 1200ms);
                    _events.Repeat(11s);
                    break;
                case EVENT_POUNCE_LANDS:
                    DoCastAOE(SPELL_SHADOW_POUNCE, true);
                    break;
                case EVENT_RAVAGING_DARKNESS:
                    if (Unit* target = AnyPlayer())
                    {
                        float x, y, z;
                        target->GetClosePoint(x, y, z, me->GetObjectSize(), 2.0f, frand(0.0f, 2.0f * float(M_PI)));
                        me->NearTeleportTo(x, y, z, target->GetAngle(x, y) + float(M_PI));
                        SetRavaging(true);
                        DCLegionFight::FaceNow(me, target);
                        DoCastAOE(SPELL_RAVAGING_DARKNESS);
                    }
                    _events.Repeat(11s);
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
    void SetRavaging(bool apply)
    {
        _ravaging = apply;
        me->SetControlled(apply, UNIT_STATE_ROOT);
    }

    bool _ravaging = false;
};

// 125340 - Shadewing (Mythic)
struct npc_sott_shadewing : public SaprishPetAI
{
    npc_sott_shadewing(Creature* creature) : SaprishPetAI(creature) { }

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* who) override
    {
        CallSaprish(who);
        _events.ScheduleEvent(EVENT_SWOOP, 6s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (!FollowSaprish(diff))
        {
            EnterEvadeMode(EVADE_REASON_OTHER);
            return;
        }

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 const eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SWOOP:
                    if (LeapAtAnyone(20.0f, 12.0f))
                        _events.ScheduleEvent(EVENT_SWOOP_LANDS, 1500ms);
                    _events.Repeat(13s, 15s);
                    break;
                case EVENT_SWOOP_LANDS:
                    DoCastAOE(SPELL_SWOOP, true);
                    _events.ScheduleEvent(EVENT_DREAD_SCREECH, 1s);
                    break;
                case EVENT_DREAD_SCREECH:
                    DoCastAOE(SPELL_DREAD_SCREECH);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }
};

// 124427 - Void Trap: holds the first player who comes too near, or bursts when Saprish overloads it.
struct npc_sott_void_trap : public ScriptedAI
{
    npc_sott_void_trap(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void AttackStart(Unit* /*who*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        scheduler.Schedule(1500ms, [this](TaskContext const& /*context*/)
        {
            DoCastSelf(SPELL_VOID_TRAP, true);
        });

        scheduler.Schedule(4s, [this](TaskContext context)
        {
            for (Player* player : DCLegionFight::LivingPlayersNear(me, TrapRadius + 2.0f))
                if (player->IsWithinDist2d(me, TrapRadius))
                {
                    DoCast(player, SPELL_VOID_TRAP_STUN, true);
                    me->RemoveAurasDueToSpell(SPELL_VOID_TRAP);
                    me->DespawnOrUnsummon(500ms);
                    return;
                }

            context.Repeat(300ms);
        });
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_OVERLOAD)
            return;

        scheduler.CancelAll();
        me->RemoveAurasDueToSpell(SPELL_VOID_TRAP);
        DoCastAOE(SPELL_OVERLOAD);
        me->DespawnOrUnsummon(3s);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// 123767 - a void tear, open as long as its Rift Warden lives.
struct npc_sott_void_tear_portal : public ScriptedAI
{
    npc_sott_void_tear_portal(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        scheduler.CancelAll();
        MakePicture(me);
        DoCastSelf(SPELL_TEAR_MARKER, true);
        DoCastSelf(SPELL_TEAR_MARKER_TALL, true);

        scheduler.Schedule(1s, [this](TaskContext const& /*context*/)
        {
            me->SummonCreature(NPC_RIFT_WARDEN, PlaceAround(me, me->GetPosition(), 5.0f,
                frand(0.0f, 2.0f * float(M_PI))), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30 * IN_MILLISECONDS);
        });
    }

    void AttackStart(Unit* /*who*/) override { }

    void SummonedCreatureDies(Creature* /*summon*/, Unit* /*killer*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_PORTALS_CLOSED, 1);
        me->DespawnOrUnsummon(1s);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// 122571 - Rift Warden
struct npc_sott_rift_warden : public ScriptedAI
{
    npc_sott_rift_warden(Creature* creature) : ScriptedAI(creature), _summons(creature) { }

    void Reset() override
    {
        _events.Reset();
        _summons.DespawnAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_DARKENED_REMNANT, 8s, 12s);
        _events.ScheduleEvent(EVENT_STYGIAN_BLAST, 13s, 16s);
        _events.ScheduleEvent(EVENT_VOID_FRAGMENT, 8s, 12s);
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
                case EVENT_DARKENED_REMNANT:
                    DoCastAOE(SPELL_DARKENED_REMNANT);
                    _events.Repeat(25s, 30s);
                    break;
                case EVENT_STYGIAN_BLAST:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 30.0f, true, false))
                        DoCast(target, SPELL_STYGIAN_BLAST);
                    _events.Repeat(20s, 25s);
                    break;
                case EVENT_VOID_FRAGMENT:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true))
                        me->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
                            SPELL_VOID_FRAGMENT, true);
                    _events.Repeat(12s);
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

// 248128 - Darkened Remnant only chooses its two targets; the missile flies to the place where they stand.
class spell_sott_darkened_remnant : public SpellScript
{
    PrepareSpellScript(spell_sott_darkened_remnant);

    void HandleHit(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            GetCaster()->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
                SPELL_DARKENED_REMNANT_MISSILE, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_sott_darkened_remnant::HandleHit, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};
}

using namespace SeatOfTheTriumvirate;
using namespace SeatOfTheTriumvirate::Saprish;

void AddSC_boss_saprish_dc()
{
    RegisterSOTTCreatureAI(boss_saprish);
    RegisterSOTTCreatureAI(npc_sott_darkfang);
    RegisterSOTTCreatureAI(npc_sott_shadewing);
    RegisterSOTTCreatureAI(npc_sott_void_trap);
    RegisterSOTTCreatureAI(npc_sott_void_tear_portal);
    RegisterSOTTCreatureAI(npc_sott_rift_warden);
    RegisterSpellScript(spell_sott_darkened_remnant);
}
