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
 * Seat of the Triumvirate (map 1753): Zuraal the Ascended, first boss, and the Shadowguard Subjugators who hold him.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheSeatOfTheTriumvirate/boss_zuraal_the_ascended.cpp at
 * d107da614).
 *
 *   boss_zuraal_the_ascended           122313
 *   npc_sott_coalesced_void            122716
 *   npc_sott_dark_aberration           122482
 *   npc_sott_shadowguard_subjugator    124171
 *
 * What a bot has to do: kill the four Subjugators around him, then him, and the Coalesced Voids before they reach him.
 * During Umbra Shift it kills the five Dark Aberrations; if it does not, the phase ends by itself after 45 seconds.
 *
 * DC deltas vs LegionCore:
 *   * No phases. Legion sent one player into the Void Realm, where only this player saw the Dark Aberrations. Here the
 *     player is hit and marked, and the five Aberrations come to everybody at the edge of the room. All else stays:
 *     Zuraal runs slowly after one player at a time and knocks back with every blow, taunts do nothing, and when the
 *     last Aberration is dead, Void Tear stuns him for twenty seconds and triples the damage he takes.
 *   * The four Subjugators of the spawn list hold him; LegionCore summoned four more. He is free when none of them
 *     lives, also after a restart.
 *   * While only playerbots are in the dungeon, four Coalesced Voids come instead of eight.
 */

#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "TemporarySummon.h"
#include "ThreatManager.h"
#include "seat_of_the_triumvirate_dc.h"
#include <algorithm>
#include <list>

namespace SeatOfTheTriumvirate::Zuraal
{
enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_VOID_REALM                  = 1,
    SAY_DEATH                       = 2,
    SAY_KILL                        = 3
};

enum Spells
{
    // Before the fight
    SPELL_PHYSICAL_REALM_COSMETIC   = 244087,
    SPELL_VOID_PHASED               = 246913,

    // Fight
    SPELL_NULL_PALM                 = 246134,
    SPELL_NULL_PALM_MISSILE         = 246135,
    SPELL_DECIMATE                  = 244579,
    SPELL_UMBRA_SHIFT               = 244433,
    SPELL_VOID_REALM                = 244061,
    SPELL_FIXATE                    = 244653,
    SPELL_MADDENED_FRENZY           = 247038,
    SPELL_MADDENED_STRIKE           = 249298,
    SPELL_VOID_TEAR                 = 244621,

    // Coalesced Void
    SPELL_COALESCED_VOID_SPAWN      = 244603,
    SPELL_UMBRAL_EJECTION           = 244731,   // Mythic
    SPELL_DARK_EXPULSION            = 244599,

    // Dark Aberration
    SPELL_RELEASE_VOID_ENERGY       = 244618,

    // Shadowguard Subjugator
    SPELL_VOID_CONTAINMENT          = 246922,
    SPELL_NEGATING_BRAND            = 246697,
    SPELL_SUPPRESSION_FIELD         = 246677
};

enum Events
{
    EVENT_NULL_PALM                 = 1,
    EVENT_DECIMATE,
    EVENT_COALESCED_VOID,
    EVENT_UMBRA_SHIFT,
    EVENT_FIXATE,
    EVENT_SHIFT_ENDS,
    EVENT_ROOM_CHECK,

    // Shadowguard Subjugator
    EVENT_NEGATING_BRAND            = 1,
    EVENT_SUPPRESSION_FIELD
};

Position const RoomCenter = { 5510.40f, 10800.15f, 17.16f, 1.27f };
float const RoomRadius = 60.0f;
float const GuardDistance = 22.0f;
float const AberrationDistance = 18.0f;
uint8 const AberrationCount = 5;

Position const VoidPositions[] =
{
    { 5483.56f, 10765.00f, 18.26f, 1.21f },
    { 5537.28f, 10821.35f, 17.16f, 4.52f },
    { 5502.32f, 10760.47f, 17.20f, 1.34f },
    { 5510.59f, 10827.11f, 17.16f, 4.54f },
    { 5494.43f, 10762.32f, 17.16f, 1.39f },
    { 5522.23f, 10824.61f, 17.16f, 4.53f },
    { 5519.31f, 10756.85f, 17.83f, 1.41f },
    { 5497.86f, 10829.84f, 17.24f, 4.51f }
};

bool HasLivingGuard(Creature const* zuraal)
{
    std::list<Creature*> guards;
    zuraal->GetCreatureListWithEntryInGrid(guards, NPC_SUBJUGATOR, 40.0f);
    return std::any_of(guards.begin(), guards.end(), [](Creature const* guard)
    {
        return guard->IsAlive() && guard->IsWithinDist2d(&RoomCenter, GuardDistance);
    });
}

// 122313 - Zuraal the Ascended
struct boss_zuraal_the_ascended : public BossAI
{
    boss_zuraal_the_ascended(Creature* creature) : BossAI(creature, DATA_ZURAAL) { }

    void Reset() override
    {
        _Reset();
        _shifted = false;
        _aberrations = 0;
        SetTauntImmune(false);
        ClearPlayers();

        if (_free)
        {
            me->SetReactState(REACT_DEFENSIVE);
            return;
        }

        MakePicture(me);
        me->SetDisableGravity(true);
        me->AddAura(SPELL_PHYSICAL_REALM_COSMETIC, me);
        me->AddAura(SPELL_VOID_PHASED, me);

        // The guards of the same grid may come into the world after him.
        scheduler.Schedule(5s, [this](TaskContext context)
        {
            if (HasLivingGuard(me))
                context.Repeat(2s);
            else
                SetFree();
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        DCLegionFight::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_ROOM_CHECK, 5s);
        ScheduleSpells();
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
        ClearPlayers();
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_DARK_ABERRATION && _shifted && _aberrations && !--_aberrations)
            EndShift(true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            if (!me->IsInEvadeMode())
                scheduler.Update(diff);
            return;
        }

        // Void Tear: his spells wait until he stands again.
        if (me->HasUnitState(UNIT_STATE_STUNNED))
            return;

        scheduler.Update(diff);
        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_NULL_PALM:
                    NullPalm();
                    events.Repeat(55s);
                    break;
                case EVENT_DECIMATE:
                    DoCastVictim(SPELL_DECIMATE);
                    events.Repeat(12s);
                    break;
                case EVENT_COALESCED_VOID:
                    SummonVoids();
                    events.Repeat(55s);
                    break;
                case EVENT_UMBRA_SHIFT:
                    if (!BeginShift())
                        events.Repeat(15s);
                    break;
                case EVENT_FIXATE:
                    Fixate();
                    events.Repeat(10s);
                    break;
                case EVENT_SHIFT_ENDS:
                    EndShift(false);
                    break;
                case EVENT_ROOM_CHECK:
                    if (!me->IsWithinDist2d(&RoomCenter, RoomRadius))
                    {
                        EnterEvadeMode(EVADE_REASON_BOUNDARY);
                        return;
                    }
                    events.Repeat(2500ms);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (!_shifted)
        {
            DoMeleeAttackIfReady();
            return;
        }

        // Maddened Frenzy: 3.3.5 knows no aura that puts a spell in the place of the swing.
        Unit* victim = me->GetVictim();
        if (victim && me->isAttackReady() && me->IsWithinMeleeRange(victim))
        {
            DoCast(victim, SPELL_MADDENED_STRIKE, true);
            me->resetAttackTimer();
        }
    }

private:
    void SetFree()
    {
        _free = true;
        me->RemoveAurasDueToSpell(SPELL_PHYSICAL_REALM_COSMETIC);
        me->RemoveAurasDueToSpell(SPELL_VOID_PHASED);
        me->SetHomePosition(RoomCenter);
        me->SetDisableGravity(false);
        me->GetMotionMaster()->MoveLand(0, RoomCenter, 6.0f);

        scheduler.Schedule(2500ms, [this](TaskContext const& /*context*/)
        {
            UnmakePicture(me, REACT_DEFENSIVE);
        });
    }

    void ScheduleSpells()
    {
        events.ScheduleEvent(EVENT_NULL_PALM, 11s);
        events.ScheduleEvent(EVENT_DECIMATE, 18s);
        events.ScheduleEvent(EVENT_COALESCED_VOID, 20s);
        events.ScheduleEvent(EVENT_UMBRA_SHIFT, 41s);
    }

    void SetTauntImmune(bool apply)
    {
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, apply);
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, apply);
    }

    void ClearPlayers()
    {
        DCLegionFight::RemoveAurasFromPlayers(instance, { SPELL_VOID_REALM, SPELL_FIXATE });
    }

    // Twelve impacts run away from him, between two and twenty-four yards.
    void NullPalm()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 39.0f, true);
        if (!target)
            return;

        DCLegionFight::FaceNow(me, target);
        float const angle = me->GetOrientation();
        DoCast(target, SPELL_NULL_PALM);

        scheduler.Schedule(2500ms, [this, angle](TaskContext context)
        {
            uint32 const number = context.GetRepeatCounter() + 1;
            Position const place = PlaceAround(me, me->GetPosition(), 2.0f * number, angle + frand(-0.7f, 0.7f));
            me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_NULL_PALM_MISSILE,
                true);
            if (number < 12)
                context.Repeat(100ms);
        });
    }

    void SummonVoids()
    {
        std::size_t const count = HasHuman(me->GetMap()) ? std::size(VoidPositions) : 4;
        for (std::size_t i = 0; i < count; ++i)
            me->SummonCreature(NPC_COALESCED_VOID, VoidPositions[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                2 * IN_MILLISECONDS);
    }

    // One player who is not his victim. Without such a player he goes on as before.
    bool BeginShift()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, RoomRadius, true, false);
        if (!target)
            return false;

        _shifted = true;
        _target = target->GetGUID();
        events.CancelEvent(EVENT_NULL_PALM);
        events.CancelEvent(EVENT_DECIMATE);
        events.CancelEvent(EVENT_COALESCED_VOID);
        events.ScheduleEvent(EVENT_FIXATE, 1s);
        events.ScheduleEvent(EVENT_SHIFT_ENDS, 45s);

        DCLegionFight::SayIfText(me, SAY_VOID_REALM);
        DoCast(target, SPELL_UMBRA_SHIFT, true);
        AddTimedAura(me, target, SPELL_VOID_REALM, 45 * IN_MILLISECONDS);
        DoCastSelf(SPELL_MADDENED_FRENZY, true);
        SetTauntImmune(true);

        _aberrations = 0;
        float const angle = frand(0.0f, 2.0f * float(M_PI));
        for (uint8 i = 0; i < AberrationCount; ++i)
            if (Creature* aberration = me->SummonCreature(NPC_DARK_ABERRATION, PlaceAround(me, RoomCenter,
                AberrationDistance, angle + 2.0f * float(M_PI) * i / AberrationCount), TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                2 * IN_MILLISECONDS))
            {
                ++_aberrations;
                aberration->AI()->AttackStart(target);
            }

        return true;
    }

    // He runs after somebody else for ten seconds. The marked player has the Aberrations.
    void Fixate()
    {
        DCLegionFight::RemoveAurasFromPlayers(instance, { SPELL_FIXATE });

        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, [this](Unit* unit)
        {
            return unit->IsPlayer() && unit->GetGUID() != _target && unit != me->GetVictim()
                && me->IsWithinDist2d(unit, RoomRadius);
        });
        if (!target)
            target = me->GetVictim();
        if (!target)
            return;

        me->GetThreatMgr().FixateTarget(target);
        AddTimedAura(me, target, SPELL_FIXATE, 10 * IN_MILLISECONDS);
    }

    void EndShift(bool won)
    {
        if (!_shifted)
            return;

        _shifted = false;
        _aberrations = 0;
        events.CancelEvent(EVENT_FIXATE);
        events.CancelEvent(EVENT_SHIFT_ENDS);
        me->GetThreatMgr().ClearFixate();
        me->RemoveAurasDueToSpell(SPELL_MADDENED_FRENZY);
        SetTauntImmune(false);
        ClearPlayers();
        summons.DespawnEntry(NPC_DARK_ABERRATION);

        if (won)
            DoCastSelf(SPELL_VOID_TEAR, true);

        ScheduleSpells();
    }

    bool _free = false;
    bool _shifted = false;
    uint8 _aberrations = 0;
    ObjectGuid _target;
};

// 122716 - Coalesced Void: creeps to Zuraal and bursts when it reaches him.
struct npc_sott_coalesced_void : public ScriptedAI
{
    npc_sott_coalesced_void(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Creature* zuraal = summoner ? summoner->ToCreature() : nullptr;
        if (!zuraal)
            return;

        _zuraal = zuraal->GetGUID();
        me->SetSpeed(MOVE_RUN, 0.3f);
        me->SetSpeed(MOVE_WALK, 0.3f);
        DoCastSelf(SPELL_COALESCED_VOID_SPAWN, true);
        if (GetDifficulty() == DUNGEON_DIFFICULTY_EPIC)
            DoCastSelf(SPELL_UMBRAL_EJECTION, true);

        me->GetMotionMaster()->MoveFollow(zuraal, 0.5f, 0.0f, MOTION_SLOT_ACTIVE, false, false);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            Creature* zuraal = ObjectAccessor::GetCreature(*me, _zuraal);
            if (!zuraal || !zuraal->IsAlive())
            {
                me->DespawnOrUnsummon();
                return;
            }

            if (!me->IsWithinCombatRange(zuraal, 2.0f))
            {
                context.Repeat(500ms);
                return;
            }

            me->GetMotionMaster()->MoveIdle();
            me->RemoveAurasDueToSpell(SPELL_UMBRAL_EJECTION);
            DoCastAOE(SPELL_DARK_EXPULSION, true);
            me->DespawnOrUnsummon(500ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    ObjectGuid _zuraal;
};

// 122482 - Dark Aberration: its death lets the void energy out.
struct npc_sott_dark_aberration : public ScriptedAI
{
    npc_sott_dark_aberration(Creature* creature) : ScriptedAI(creature) { }

    void JustDied(Unit* /*killer*/) override
    {
        DoCastAOE(SPELL_RELEASE_VOID_ENERGY, true);
    }
};

// 124171 - Shadowguard Subjugator. The four around Zuraal hold him until they are attacked.
struct npc_sott_shadowguard_subjugator : public ScriptedAI
{
    npc_sott_shadowguard_subjugator(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        scheduler.CancelAll();
        if (!me->GetHomePosition().IsInDist2d(&RoomCenter, GuardDistance))
            return;

        scheduler.Schedule(3s, [this](TaskContext const& /*context*/)
        {
            Creature* zuraal = me->FindNearestCreature(NPC_ZURAAL, 40.0f);
            if (zuraal && zuraal->HasAura(SPELL_VOID_PHASED))
                DoCast(zuraal, SPELL_VOID_CONTAINMENT, true);
        });
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        scheduler.CancelAll();
        me->InterruptNonMeleeSpells(true);
        _events.ScheduleEvent(EVENT_NEGATING_BRAND, 10s, 15s);
        _events.ScheduleEvent(EVENT_SUPPRESSION_FIELD, 20s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            scheduler.Update(diff);
            return;
        }

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 const eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_NEGATING_BRAND:
                    DoCastVictim(SPELL_NEGATING_BRAND);
                    _events.Repeat(10s, 15s);
                    break;
                case EVENT_SUPPRESSION_FIELD:
                    DoCastAOE(SPELL_SUPPRESSION_FIELD);
                    _events.Repeat(20s, 25s);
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
};
}

using namespace SeatOfTheTriumvirate;
using namespace SeatOfTheTriumvirate::Zuraal;

void AddSC_boss_zuraal_the_ascended_dc()
{
    RegisterSOTTCreatureAI(boss_zuraal_the_ascended);
    RegisterSOTTCreatureAI(npc_sott_coalesced_void);
    RegisterSOTTCreatureAI(npc_sott_dark_aberration);
    RegisterSOTTCreatureAI(npc_sott_shadowguard_subjugator);
}
