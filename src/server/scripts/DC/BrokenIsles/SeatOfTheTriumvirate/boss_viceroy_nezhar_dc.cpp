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
 * Seat of the Triumvirate (map 1753): Viceroy Nezhar, third boss.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheSeatOfTheTriumvirate/boss_viceroy_nezhar.cpp at
 * d107da614). His guards are in seat_of_the_triumvirate_dc.cpp.
 *
 *   boss_viceroy_nezhar                122056
 *   npc_sott_umbral_tentacle           122827
 *   npc_sott_shadowguard_voidtender    125615
 *   npc_sott_collapsing_void           122832
 *   spell_sott_void_lashing            244916
 *
 * What a bot has to do: kill the Umbral Tentacles and, on Mythic, the two Voidtenders. The ring of void around the
 * place only hurts humans, because a bot does not see it.
 *
 * DC deltas vs LegionCore:
 *   * The tentacles are gone after 28 seconds, so no more than three stand at a time.
 *   * Entropic Force pushes the group away a little every second; 3.3.5 has no wind.
 *   * Collapsing Void draws in from 55 to 30 yards within a minute, the two shapes of Legion's area.
 *   * Mythic: the Voidtenders come by the clock, as an energy of 100 at three a second gave it. Their death breaks
 *     Eternal Twilight, and their shield never lasts longer than fourteen seconds.
 *   * Call for Help only reaches guards within forty yards that he can see.
 */

#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "seat_of_the_triumvirate_dc.h"
#include <algorithm>
#include <list>

namespace SeatOfTheTriumvirate::Nezhar
{
enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_DEATH                       = 1,
    SAY_ETERNAL_TWILIGHT            = 2,
    SAY_KILL                        = 3
};

enum Spells
{
    // Nezhar
    SPELL_DARK_BLAST                = 244750,
    SPELL_CALL_FOR_HELP             = 249306,
    SPELL_HOWLING_DARK              = 244751,
    SPELL_ENTROPIC_FORCE            = 246324,
    SPELL_ETERNAL_TWILIGHT          = 248736,   // Mythic

    // Shadowguard Voidtender
    SPELL_DARK_BULWARK              = 248804,

    // Umbral Tentacle
    SPELL_TENTACLE_BASE             = 244924,
    SPELL_UNSTABLE_ENTRANCE         = 249082,
    SPELL_VOID_LASHING              = 244916,
    SPELL_VOID_LASHING_SCAR         = 248733,

    // Collapsing Void
    SPELL_COLLAPSING_VOID           = 244789,
    SPELL_COLLAPSING_VOID_DAMAGE    = 244906
};

enum Events
{
    EVENT_CALL_FOR_HELP             = 1,
    EVENT_TENTACLES,
    EVENT_HOWLING_DARK,
    EVENT_ENTROPIC_FORCE,
    EVENT_VOIDTENDERS,
    EVENT_ETERNAL_TWILIGHT,
    EVENT_ROOM_CHECK
};

Position const RoomCenter = { 6142.81f, 10388.20f, 19.87f, 0.0f };
float const RoomRadius = 60.0f;
float const CastDistance = 30.0f;
float const HelpDistance = 40.0f;

// The ring of void: the free place inside it.
float const RingStart = 55.0f;
float const RingEnd = 30.0f;
uint32 const RingSeconds = 60;

// 122056 - Viceroy Nezhar
struct boss_viceroy_nezhar : public BossAI
{
    boss_viceroy_nezhar(Creature* creature) : BossAI(creature, DATA_NEZHAR) { }

    void Reset() override
    {
        _Reset();
        _voidtenders = 0;
    }

    void AttackStart(Unit* who) override
    {
        AttackStartCaster(who, CastDistance);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        DCLegionFight::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        me->SummonCreature(NPC_COLLAPSING_VOID, RoomCenter, TEMPSUMMON_MANUAL_DESPAWN);

        events.ScheduleEvent(EVENT_CALL_FOR_HELP, 1s);
        events.ScheduleEvent(EVENT_TENTACLES, 12s);
        events.ScheduleEvent(EVENT_HOWLING_DARK, 16s);
        events.ScheduleEvent(EVENT_ENTROPIC_FORCE, 32s);
        events.ScheduleEvent(EVENT_ROOM_CHECK, 5s);
        if (GetDifficulty() == DUNGEON_DIFFICULTY_EPIC)
            events.ScheduleEvent(EVENT_VOIDTENDERS, 38s);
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
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_SHADOWGUARD_VOIDTENDER && _voidtenders && !--_voidtenders)
        {
            events.CancelEvent(EVENT_ETERNAL_TWILIGHT);
            me->RemoveAurasDueToSpell(SPELL_DARK_BULWARK);
            if (Spell const* spell = me->GetCurrentSpell(CURRENT_GENERIC_SPELL))
                if (spell->GetSpellInfo()->Id == SPELL_ETERNAL_TWILIGHT)
                    me->InterruptNonMeleeSpells(false);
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
                case EVENT_CALL_FOR_HELP:
                    DoCastAOE(SPELL_CALL_FOR_HELP);
                    CallGuards();
                    break;
                case EVENT_TENTACLES:
                    for (uint8 i = 0; i < 3; ++i)
                        me->SummonCreature(NPC_UMBRAL_TENTACLE, PlaceAround(me, RoomCenter, frand(12.0f, 24.0f),
                            frand(0.0f, 2.0f * float(M_PI))), TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN,
                            28 * IN_MILLISECONDS);
                    events.Repeat(30s);
                    break;
                case EVENT_HOWLING_DARK:
                    DoCastAOE(SPELL_HOWLING_DARK);
                    events.Repeat(33s);
                    break;
                case EVENT_ENTROPIC_FORCE:
                    DoCastSelf(SPELL_ENTROPIC_FORCE);
                    events.Repeat(61s);
                    break;
                case EVENT_VOIDTENDERS:
                    SummonVoidtenders();
                    events.ScheduleEvent(EVENT_ETERNAL_TWILIGHT, 2500ms);
                    events.Repeat(45s);
                    break;
                case EVENT_ETERNAL_TWILIGHT:
                    DCLegionFight::SayIfText(me, SAY_ETERNAL_TWILIGHT);
                    DoCastAOE(SPELL_ETERNAL_TWILIGHT);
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

        DoCastVictim(SPELL_DARK_BLAST);

        // Whoever stands beside him while the spell is not possible gets his hand.
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

private:
    void CallGuards()
    {
        Unit* victim = me->GetVictim();
        if (!victim)
            return;

        for (uint32 entry : { NPC_VOIDBENDER, NPC_GRAND_SHADOW_WEAVER, NPC_VOID_FLAYER, NPC_VOID_DISCHARGE })
        {
            std::list<Creature*> guards;
            me->GetCreatureListWithEntryInGrid(guards, entry, HelpDistance);
            for (Creature* guard : guards)
                if (guard->IsAlive() && guard->IsAIEnabled && !guard->IsInCombat() && me->IsWithinLOSInMap(guard))
                    guard->AI()->AttackStart(victim);
        }
    }

    void SummonVoidtenders()
    {
        _voidtenders = 0;
        for (float side : { float(M_PI) / 2.0f, -float(M_PI) / 2.0f })
            if (me->SummonCreature(NPC_SHADOWGUARD_VOIDTENDER, PlaceAround(me, me->GetPosition(), 10.0f,
                me->GetOrientation() + side), TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 14 * IN_MILLISECONDS))
                ++_voidtenders;
    }

    uint8 _voidtenders = 0;
};

// 122827 - Umbral Tentacle
struct npc_sott_umbral_tentacle : public ScriptedAI
{
    npc_sott_umbral_tentacle(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_TENTACLE_BASE, true);
        scheduler.Schedule(500ms, [this](TaskContext const& /*context*/)
        {
            DoCastAOE(SPELL_UNSTABLE_ENTRANCE, true);
        });

        scheduler.Schedule(3s, 5s, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                DoCast(target, SPELL_VOID_LASHING);
            context.Repeat(8s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }
};

// 125615 - Shadowguard Voidtender: holds the shield over Nezhar as long as it lives.
struct npc_sott_shadowguard_voidtender : public ScriptedAI
{
    npc_sott_shadowguard_voidtender(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void AttackStart(Unit* /*who*/) override { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (!summoner)
            return;

        scheduler.Schedule(1500ms, [this, guid = summoner->GetGUID()](TaskContext const& /*context*/)
        {
            if (Creature* nezhar = ObjectAccessor::GetCreature(*me, guid))
                DoCast(nezhar, SPELL_DARK_BULWARK);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// 122832 - Collapsing Void: the ring around the place draws in.
struct npc_sott_collapsing_void : public ScriptedAI
{
    npc_sott_collapsing_void(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        MakePicture(me);
    }

    void AttackStart(Unit* /*who*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_COLLAPSING_VOID, true);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            uint32 const seconds = std::min(context.GetRepeatCounter(), RingSeconds);
            Burn(RingStart - (RingStart - RingEnd) * seconds / RingSeconds);
            context.Repeat(1s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void Burn(float freeRadius)
    {
        for (Player* player : DCLegionFight::LivingPlayersNear(me, RoomRadius + 15.0f))
            if (!DCLegionFight::IsBot(player) && !player->IsWithinDist2d(me, freeRadius))
                AddTimedAura(me, player, SPELL_COLLAPSING_VOID_DAMAGE, 1100);
    }
};

// 244916 - Void Lashing leaves a scar with every blow.
class spell_sott_void_lashing : public AuraScript
{
    PrepareAuraScript(spell_sott_void_lashing);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        GetTarget()->CastSpell(GetTarget(), SPELL_VOID_LASHING_SCAR, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_sott_void_lashing::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};
}

using namespace SeatOfTheTriumvirate;
using namespace SeatOfTheTriumvirate::Nezhar;

void AddSC_boss_viceroy_nezhar_dc()
{
    RegisterSOTTCreatureAI(boss_viceroy_nezhar);
    RegisterSOTTCreatureAI(npc_sott_umbral_tentacle);
    RegisterSOTTCreatureAI(npc_sott_shadowguard_voidtender);
    RegisterSOTTCreatureAI(npc_sott_collapsing_void);
    RegisterSpellScript(spell_sott_void_lashing);
}
