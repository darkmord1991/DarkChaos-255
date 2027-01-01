/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// DarkChaos downport of Anraphet (Halls of Origination) from CataTC 4.3.4. AC deltas vs the source:
//   * MoveSmoothPath to the arena -> MovePoint chain over the same six points
//   * the idle Anraphet the instance summons carries IMMUNE_TO_NPC as well as NOT_SELECTABLE: both go when he is ready
//   * Alpha Beams: Anraphet summons the beam himself (see spell_anraphet_alpha_beams)

#include "Containers.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "halls_of_origination.h"

namespace HallsOfOrigination::Anraphet
{
enum Texts
{
    ANRAPHET_SAY_INTRO              = 0,
    ANRAPHET_SAY_AGGRO              = 1,
    ANRAPHET_SAY_OMEGA_STANCE       = 2,
    ANRAPHET_SAY_KILL               = 3,
    ANRAPHET_SAY_DEATH              = 4
};

enum Events
{
    EVENT_LEAVE_CONTROL_ROOM = 1,
    EVENT_ANRAPHET_ACTIVATE,
    EVENT_ANRAPHET_DESTRUCTION,
    EVENT_ANRAPHET_READY,
    EVENT_ANRAPHET_NEMESIS_STRIKE,
    EVENT_ANRAPHET_ALPHA_BEAMS,
    EVENT_ANRAPHET_OMEGA_STANCE,
    EVENT_ANRAPHET_CRUMBLING_RUIN
};

enum Spells
{
    // Anraphet
    SPELL_DESTRUCTION_PROTOCOL          = 77437,
    SPELL_ALPHA_BEAMS                   = 76184,
    SPELL_ALPHA_BEAMS_BACK_CAST         = 76912,
    SPELL_CRUMBLING_RUIN                = 75609,
    SPELL_NEMESIS_STRIKE                = 75604,

    // Omega Stance
    SPELL_OMEGA_STANCE_SUMMON           = 77106,
    SPELL_OMEGA_STANCE                  = 75622,
    SPELL_OMEGA_STANCE_SPIDER_TRIGGER   = 77121
};

enum Phases
{
    PHASE_INTRO         = 1,
    PHASE_COMBAT        = 2
};

enum Points
{
    POINT_ANRAPHET_PATH_FIRST = 100
};

// 76907's duration (index 35)
uint32 const AlphaBeamDuration = 4 * IN_MILLISECONDS;

uint32 const AnraphetPathSize = 6;
Position const AnraphetPath[AnraphetPathSize] =
{
    { -125.4643f, 366.5138f, 89.88697f, 0.0f },
    { -132.7143f, 366.5138f, 89.88697f, 0.0f },
    { -143.9643f, 366.5138f, 89.88697f, 0.0f },
    { -159.2143f, 366.5138f, 85.38697f, 0.0f },
    { -188.2143f, 366.7638f, 76.38697f, 0.0f },
    { -193.656f,  366.689f,  75.91001f, 0.0f }
};

struct boss_anraphet : public BossAI
{
    boss_anraphet(Creature* creature) : BossAI(creature, DATA_ANRAPHET) { }

    void Reset() override
    {
        _Reset();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(ANRAPHET_SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.SetPhase(PHASE_COMBAT);
        events.ScheduleEvent(EVENT_ANRAPHET_NEMESIS_STRIKE, 8s, 0, PHASE_COMBAT);
        events.ScheduleEvent(EVENT_ANRAPHET_ALPHA_BEAMS, 10s, 0, PHASE_COMBAT);
        events.ScheduleEvent(EVENT_ANRAPHET_OMEGA_STANCE, 35s, 0, PHASE_COMBAT);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        summons.DespawnAll();
        _EnterEvadeMode(why);
        // The instance summons him again at the arena entrance after 30 seconds
        instance->SetBossState(DATA_ANRAPHET, FAIL);
        me->DespawnOrUnsummon();
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        Talk(ANRAPHET_SAY_DEATH);
        _JustDied();

        if (Creature* brann = instance->GetCreature(DATA_BRANN_0))
            if (brann->IsAIEnabled)
                brann->AI()->DoAction(ACTION_ANRAPHET_DIED);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(ANRAPHET_SAY_KILL);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_ANRAPHET_INTRO)
        {
            events.SetPhase(PHASE_INTRO);
            events.ScheduleEvent(EVENT_LEAVE_CONTROL_ROOM, 10s, 0, PHASE_INTRO);
        }
    }

    void MovementInform(uint32 type, uint32 point) override
    {
        if (type != POINT_MOTION_TYPE || point < POINT_ANRAPHET_PATH_FIRST)
            return;

        uint32 const next = point - POINT_ANRAPHET_PATH_FIRST + 1;
        if (next < AnraphetPathSize)
        {
            // A step that starts inside this call is stopped at once: the MotionMaster resets it after the arrival.
            me->m_Events.AddEventAtOffset([this, next]()
            {
                me->GetMotionMaster()->MovePoint(POINT_ANRAPHET_PATH_FIRST + next, AnraphetPath[next],
                    FORCED_MOVEMENT_NONE, 0.0f, false);
            }, 1ms);
            return;
        }

        me->SetHomePosition(me->GetPosition());
        events.ScheduleEvent(EVENT_ANRAPHET_ACTIVATE, 1s, 0, PHASE_INTRO);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim() && !events.IsInPhase(PHASE_INTRO))
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_LEAVE_CONTROL_ROOM:
                    me->GetMotionMaster()->MovePoint(POINT_ANRAPHET_PATH_FIRST, AnraphetPath[0], FORCED_MOVEMENT_NONE,
                        0.0f, false);
                    break;
                case EVENT_ANRAPHET_ACTIVATE:
                    Talk(ANRAPHET_SAY_INTRO);
                    events.ScheduleEvent(EVENT_ANRAPHET_DESTRUCTION, 10s, 0, PHASE_INTRO);
                    break;
                case EVENT_ANRAPHET_DESTRUCTION:
                    DoCastAOE(SPELL_DESTRUCTION_PROTOCOL);
                    events.ScheduleEvent(EVENT_ANRAPHET_READY, 6s, 0, PHASE_INTRO);
                    break;
                case EVENT_ANRAPHET_READY:
                    // The protocol put everybody it hit in combat without a fight: nobody could rest or resurrect.
                    me->GetCombatManager().EndAllPvECombat();
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_NPC);
                    events.SetPhase(0);
                    break;
                case EVENT_ANRAPHET_NEMESIS_STRIKE:
                    DoCastVictim(SPELL_NEMESIS_STRIKE);
                    events.ScheduleEvent(EVENT_ANRAPHET_NEMESIS_STRIKE, 21s, 0, PHASE_COMBAT);
                    break;
                case EVENT_ANRAPHET_ALPHA_BEAMS:
                    DoCastSelf(SPELL_ALPHA_BEAMS);
                    events.ScheduleEvent(EVENT_ANRAPHET_CRUMBLING_RUIN, 12s, 0, PHASE_COMBAT);
                    events.ScheduleEvent(EVENT_ANRAPHET_ALPHA_BEAMS, 40s, 45s, 0, PHASE_COMBAT);
                    break;
                case EVENT_ANRAPHET_OMEGA_STANCE:
                    DoCastSelf(SPELL_OMEGA_STANCE);
                    Talk(ANRAPHET_SAY_OMEGA_STANCE);
                    events.ScheduleEvent(EVENT_ANRAPHET_OMEGA_STANCE, 45s, 50s, 0, PHASE_COMBAT);
                    events.ScheduleEvent(EVENT_ANRAPHET_CRUMBLING_RUIN, 13s, 0, PHASE_COMBAT);
                    break;
                case EVENT_ANRAPHET_CRUMBLING_RUIN:
                    DoCastSelf(SPELL_CRUMBLING_RUIN);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }
};

struct npc_alpha_beam : public ScriptedAI
{
    npc_alpha_beam(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        if (!_instance)
            return;

        if (Creature* anraphet = _instance->GetCreature(DATA_ANRAPHET))
            anraphet->CastSpell(me, SPELL_ALPHA_BEAMS_BACK_CAST);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { } // Never evade

private:
    InstanceScript* _instance;
};

struct npc_omega_stance : public ScriptedAI
{
    npc_omega_stance(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_OMEGA_STANCE_SPIDER_TRIGGER, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
};

// 77437 - Destruction Protocol
class spell_anraphet_destruction_protocol : public SpellScript
{
    PrepareSpellScript(spell_anraphet_destruction_protocol);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* object) { return !object->IsPlayer(); });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (Creature* trogg = GetHitCreature())
        {
            trogg->SetCorpseDelay(4);
            trogg->SetRespawnDelay(DAY);
        }
    }

    void HandlePlayerDamage(SpellEffIndex /*effIndex*/)
    {
        if (Player* player = GetHitPlayer())
            SetHitDamage(int32(CalculatePct(player->GetHealth(), 50)));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_anraphet_destruction_protocol::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_anraphet_destruction_protocol::HandlePlayerDamage, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
        OnEffectHitTarget += SpellEffectFn(spell_anraphet_destruction_protocol::HandleDummy, EFFECT_1,
            SPELL_EFFECT_DUMMY);
    }
};

// 76904 - Alpha Beams. Cata force-casts 76907 on the player, which summons the beam; on this core the player would
// own the beam (Spell::EffectForceCast has the target cast), so Anraphet summons it at the player's feet instead.
class spell_anraphet_alpha_beams : public SpellScript
{
    PrepareSpellScript(spell_anraphet_alpha_beams);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        Acore::Containers::RandomResize(targets, 1);
    }

    void HandleForceCast(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);

        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target)
            return;

        caster->SummonCreature(NPC_ALPHA_BEAM, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, AlphaBeamDuration);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_anraphet_alpha_beams::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_anraphet_alpha_beams::HandleForceCast, EFFECT_0,
            SPELL_EFFECT_FORCE_CAST);
    }
};

// 75622, 91208 - Omega Stance
class spell_anraphet_omega_stance : public AuraScript
{
    PrepareAuraScript(spell_anraphet_omega_stance);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->CastSpell(GetTarget(), SPELL_OMEGA_STANCE_SUMMON, true);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Creature* omegaStanceDummy = GetTarget()->FindNearestCreature(NPC_OMEGA_STANCE, 50.0f, true))
            omegaStanceDummy->DespawnOrUnsummon();
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_anraphet_omega_stance::HandleApply, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        OnEffectRemove += AuraEffectRemoveFn(spell_anraphet_omega_stance::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 77106, 91176 - Omega Stance (Summon): the spider hangs 30 yards above Anraphet
class spell_anraphet_omega_stance_summon : public SpellScript
{
    PrepareSpellScript(spell_anraphet_omega_stance_summon);

    void SetDestPosition(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        WorldLocation* dest = GetHitDest();
        if (!caster || !dest)
            return;

        dest->Relocate(caster->GetPositionX(), caster->GetPositionY(), caster->GetPositionZ() + 30.0f);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_anraphet_omega_stance_summon::SetDestPosition, EFFECT_0,
            SPELL_EFFECT_SUMMON);
    }
};
}

void AddSC_boss_anraphet()
{
    using namespace HallsOfOrigination;
    using namespace HallsOfOrigination::Anraphet;
    RegisterHallsOfOriginationCreatureAI(boss_anraphet);
    RegisterHallsOfOriginationCreatureAI(npc_alpha_beam);
    RegisterHallsOfOriginationCreatureAI(npc_omega_stance);
    RegisterSpellScript(spell_anraphet_destruction_protocol);
    RegisterSpellScript(spell_anraphet_alpha_beams);
    RegisterSpellScript(spell_anraphet_omega_stance);
    RegisterSpellScript(spell_anraphet_omega_stance_summon);
}
