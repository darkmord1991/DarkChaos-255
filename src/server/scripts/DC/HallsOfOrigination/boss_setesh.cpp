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

// DarkChaos downport of Setesh, Construct of Destruction (Halls of Origination) from CataTC 4.3.4. AC deltas vs the
// source:
//   * Chaos Blast: Cata force-casts 76674 -> 76675 on a player, who would own the Chaos Blast npc on this core, so
//     Setesh summons 41041 at the player instead; the npc starts its aura 1.5 s later (Setesh's missile is visual)
//   * the portal is picked by distance from the five spawned portals (not from the threat list) and Setesh walks to
//     18 yards from it with MovePoint (no MoveCloserAndStop here)
//   * only the portal carrying the 94562 marker opens: 76784 has no target conditions here
//   * the void summon spells 77242 / 77271 / 77272 / 79439 are server-side: the portal summons 41208 / 41148 / 41212
//     itself; the add stalker 41479 has no spawn, so its channel visual is skipped
//   * Reign of Chaos is scheduled but never cast in CataTC; not ported
//   * texts follow this world DB's creature_text for 39732: 0 aggro, 1 portal, 2 slay, 3 death

#include "Containers.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "halls_of_origination.h"

namespace HallsOfOrigination::Setesh
{
enum Spells
{
    SPELL_CHAOS_BOLT                    = 77069,
    SPELL_CHAOS_BLAST                   = 76674,
    SPELL_SEED_OF_CHAOS                 = 76888,
    SPELL_CHANNEL_CHAOS_PORTAL          = 76784,

    // Chaos Blast
    SPELL_CHAOS_BLAST_MISSLE            = 76676,
    SPELL_CHAOS_BLAST_AURA              = 76681,

    // Seed of Chaos
    SPELL_SEED_OF_CHAOS_DUMMY           = 76865,
    SPELL_SEED_OF_CHAOS_EXPLOSION       = 76870,

    // Void Rift
    SPELL_VOID_RIFT                     = 73699,

    // Chaos Portal
    SPELL_DUMMY_AURA                    = 94562, // marks the portal Setesh walks to
    SPELL_NIGHTMARE_PORTAL_VISUAL       = 76714
};

enum Creatures
{
    NPC_VOID_SENTINEL                   = 41208,
    NPC_VOID_SEEKER                     = 41148,
    NPC_VOID_WURM                       = 41212
};

enum Events
{
    // Setesh
    EVENT_CHAOS_PORTAL = 1,
    EVENT_CHAOS_BLAST,
    EVENT_SEED_OF_CHAOS,

    // Chaos Portal
    EVENT_CAST_VISUAL,
    EVENT_SUMMON_WAVE_1,
    EVENT_SUMMON_WAVE_2,
    EVENT_SUMMON_WAVE_3,
    EVENT_SUMMON_WAVE_RANDOM
};

enum Actions
{
    ACTION_SETESH_ATTACK
};

enum Groups
{
    GROUP_PORTAL_FALLBACK = 1
};

enum Points
{
    POINT_CHANNEL_CHAOS_PORTAL = 1,
    POINT_GROUND
};

enum Texts
{
    SAY_AGGRO               = 0,
    SAY_SPECIAL             = 1,
    SAY_PLAYER_KILL         = 2,
    SAY_DEATH               = 3
};

// 76675's duration (index 245)
uint32 const ChaosBlastDuration = 50 * IN_MILLISECONDS;

// 39732 Setesh <Construct of Destruction>
struct boss_setesh : public BossAI
{
    boss_setesh(Creature* creature) : BossAI(creature, DATA_SETESH), _inPortalPhase(false) { }

    void Reset() override
    {
        _Reset();
        _inPortalPhase = false;
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_CHAOS_PORTAL, 5s);
        events.ScheduleEvent(EVENT_CHAOS_BLAST, 15s);
        events.ScheduleEvent(EVENT_SEED_OF_CHAOS, 20s);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_PLAYER_KILL);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        CleanUp();
        _EnterEvadeMode(why);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void JustDied(Unit* /*who*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        CleanUp();
        _JustDied();
        Talk(SAY_DEATH);
    }

    void JustSummoned(Creature* summon) override
    {
        BossAI::JustSummoned(summon);
        if (summon->GetEntry() == NPC_SETESH_VOID_RIFT)
            summon->CastSpell(summon, SPELL_VOID_RIFT, true);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != POINT_MOTION_TYPE || pointId != POINT_CHANNEL_CHAOS_PORTAL)
            return;

        if (Creature* portal = ObjectAccessor::GetCreature(*me, _portalGUID))
            DoCast(portal, SPELL_CHANNEL_CHAOS_PORTAL);

        // Fallback: the portal's first wave brings him back sooner
        scheduler.Schedule(10s, GROUP_PORTAL_FALLBACK, [this](TaskContext /*context*/)
        {
            ResumeFight();
        });
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_SETESH_ATTACK)
            return;

        ResumeFight();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim() || !CheckInRoom())
            return;

        scheduler.Update(diff);
        events.Update(diff);

        // While he walks to / channels the portal the timers keep running and fire once he is back
        if (_inPortalPhase || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CHAOS_PORTAL:
                    StartChaosPortalPhase();
                    events.Repeat(45s);
                    break;
                case EVENT_CHAOS_BLAST:
                    DoCastAOE(SPELL_CHAOS_BLAST);
                    events.Repeat(20s);
                    break;
                case EVENT_SEED_OF_CHAOS:
                    DoCastSelf(SPELL_SEED_OF_CHAOS);
                    events.Repeat(40s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING) || _inPortalPhase)
                return;
        }

        // Journal: Setesh casts Chaos Bolt at random players instead of performing a melee attack.
        if (!me->isAttackReady())
            return;

        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
        {
            me->SetTarget(target->GetGUID());
            DoCast(target, SPELL_CHAOS_BOLT);
            me->resetAttackTimer();
        }
    }

private:
    void ResumeFight()
    {
        if (!_inPortalPhase)
            return;

        _inPortalPhase = false;
        scheduler.CancelGroup(GROUP_PORTAL_FALLBACK);
        me->SetReactState(REACT_AGGRESSIVE);
        if (Unit* victim = me->GetVictim())
            AttackStart(victim);
    }

    void StartChaosPortalPhase()
    {
        // The farthest live portal
        std::list<Creature*> portals;
        GetCreatureListWithEntryInGrid(portals, me, NPC_SETESH_CHAOS_PORTAL, 200.0f);
        portals.remove_if([](Creature const* portal) { return !portal->IsAlive(); });
        if (portals.empty())
            return;

        portals.sort(Acore::ObjectDistanceOrderPred(me, false));
        Creature* portal = portals.front();
        _portalGUID = portal->GetGUID();

        _inPortalPhase = true;
        me->SetReactState(REACT_PASSIVE);
        me->InterruptNonMeleeSpells(true);
        me->AttackStop();
        Talk(SAY_SPECIAL);

        // Walk towards the chaos portal
        portal->CastSpell(portal, SPELL_DUMMY_AURA, true);
        me->GetMotionMaster()->MovePoint(POINT_CHANNEL_CHAOS_PORTAL,
            portal->GetNearPosition(18.0f, portal->GetRelativeAngle(me)));
    }

    void CleanUp()
    {
        for (uint32 entry : { NPC_SETESH_CHAOS_BLAST, NPC_SETESH_CHAOS_SEED })
        {
            std::list<Creature*> units;
            GetCreatureListWithEntryInGrid(units, me, entry, 200.0f);
            for (Creature* unit : units)
                unit->DespawnOrUnsummon();
        }
    }

    ObjectGuid _portalGUID;
    bool _inPortalPhase;
};

// 41041 Chaos Blast
struct npc_setesh_chaos_blast : public ScriptedAI
{
    npc_setesh_chaos_blast(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_PASSIVE);

        if (Unit* setesh = summoner->ToUnit())
            setesh->CastSpell(me, SPELL_CHAOS_BLAST_MISSLE, true);

        // The creature's own event list: the event cannot outlive it
        Creature* blast = me;
        me->m_Events.AddEventAtOffset([blast]()
        {
            blast->CastSpell(blast, SPELL_CHAOS_BLAST_AURA, true);
        }, 1500ms);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 41126 Chaos Seed
struct npc_setesh_chaos_seed : public ScriptedAI
{
    npc_setesh_chaos_seed(Creature* creature) : ScriptedAI(creature), _exploded(false) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetDisableGravity(true);
        me->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, 7.0f);
        me->SetFloatValue(UNIT_FIELD_COMBATREACH, 7.0f);
        me->SetFaction(FACTION_FRIENDLY);
        DoCastSelf(SPELL_SEED_OF_CHAOS_DUMMY, true);

        // Simulate a slow fall
        float const x = me->GetPositionX();
        float const y = me->GetPositionY();
        float const z = me->GetMapHeight(x, y, me->GetPositionZ());
        me->GetMotionMaster()->MoveLand(POINT_GROUND, x, y, z, 3.0f);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != EFFECT_MOTION_TYPE || pointId != POINT_GROUND)
            return;

        me->SetDisableGravity(false);
        me->SetFaction(FACTION_MONSTER);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (_exploded)
            return;

        _exploded = true;
        DoCastAOE(SPELL_SEED_OF_CHAOS_EXPLOSION, true);
        me->RemoveAurasDueToSpell(SPELL_SEED_OF_CHAOS_DUMMY);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_PASSIVE);
        me->DespawnOrUnsummon(15s);
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    bool _exploded;
};

// 41055 Chaos Portal - add waves:
//  - Normal: 1) 2x Void Wyrm  2) Void Seeker  3) Void Sentinel
//  - Heroic: 1) Void Sentinel 2) 2x Void Wyrm 3) Void Seeker   4+) Void Seeker or 2x Void Wyrm
struct npc_setesh_chaos_portal : public ScriptedAI
{
    npc_setesh_chaos_portal(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        _events.Reset();
        me->SetFaction(FACTION_MONSTER);
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
    }

    void SpellHit(Unit* caster, SpellInfo const* spellInfo) override
    {
        if (!caster || spellInfo->Id != SPELL_CHANNEL_CHAOS_PORTAL || !me->HasAura(SPELL_DUMMY_AURA))
            return;

        caster->InterruptNonMeleeSpells(true, SPELL_CHANNEL_CHAOS_PORTAL);
        me->RemoveAurasDueToSpell(SPELL_DUMMY_AURA);
        _events.ScheduleEvent(EVENT_CAST_VISUAL, 1s);
    }

    void JustSummoned(Creature* summon) override
    {
        // Setesh keeps the adds in his summon list (combat with his group, despawn on evade / death)
        if (Creature* setesh = GetSetesh())
            if (setesh->IsAIEnabled)
                setesh->AI()->JustSummoned(summon);
    }

    void JustDied(Unit* /*who*/) override
    {
        _events.Reset();
    }

    void UpdateAI(uint32 diff) override
    {
        if (_events.Empty())
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CAST_VISUAL:
                    DoCastSelf(SPELL_NIGHTMARE_PORTAL_VISUAL, true);
                    if (IsHeroic())
                        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                    _events.ScheduleEvent(EVENT_SUMMON_WAVE_1, 4s);
                    break;
                case EVENT_SUMMON_WAVE_1: // Also make Setesh attack.
                    if (Creature* setesh = GetSetesh())
                        if (setesh->IsAIEnabled)
                            setesh->AI()->DoAction(ACTION_SETESH_ATTACK);
                    if (!IsHeroic())
                        SummonVoidWyrms();
                    else
                        SummonAdd(NPC_VOID_SENTINEL);
                    _events.ScheduleEvent(EVENT_SUMMON_WAVE_2, !IsHeroic() ? 12s : 6s);
                    break;
                case EVENT_SUMMON_WAVE_2:
                    if (!IsHeroic())
                        SummonAdd(NPC_VOID_SEEKER);
                    else
                        SummonVoidWyrms();
                    _events.ScheduleEvent(EVENT_SUMMON_WAVE_3, !IsHeroic() ? 15s : 10s);
                    break;
                case EVENT_SUMMON_WAVE_3:
                    if (!IsHeroic())
                        SummonAdd(NPC_VOID_SENTINEL);
                    else
                        SummonAdd(NPC_VOID_SEEKER);
                    // Normal: closes after 3 waves of adds. Heroic: must be destroyed, adds every 15 s after that.
                    if (!IsHeroic())
                        me->DespawnOrUnsummon(5s, 1s);
                    else
                        _events.ScheduleEvent(EVENT_SUMMON_WAVE_RANDOM, 15s);
                    break;
                case EVENT_SUMMON_WAVE_RANDOM: // Heroic only.
                    if (urand(0, 1))
                        SummonAdd(NPC_VOID_SEEKER);
                    else
                        SummonVoidWyrms();
                    _events.Repeat(15s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    Creature* GetSetesh() const
    {
        return _instance ? _instance->GetCreature(DATA_SETESH) : nullptr;
    }

    void SummonAdd(uint32 entry)
    {
        me->SummonCreature(entry, me->GetRandomNearPosition(3.0f), TEMPSUMMON_CORPSE_TIMED_DESPAWN,
            10 * IN_MILLISECONDS);
    }

    void SummonVoidWyrms()
    {
        SummonAdd(NPC_VOID_WURM);
        SummonAdd(NPC_VOID_WURM);
    }

    EventMap _events;
    InstanceScript* _instance;
};

// 76674 Chaos Blast
class spell_setesh_chaos_blast : public SpellScript
{
    PrepareSpellScript(spell_setesh_chaos_blast);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject const* target) { return caster->IsWithinDist(target, 15.0f); });
        Acore::Containers::RandomResize(targets, 1);
    }

    void HandleForceCast(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);

        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (caster && target)
            caster->SummonCreature(NPC_SETESH_CHAOS_BLAST, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                ChaosBlastDuration);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_setesh_chaos_blast::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_setesh_chaos_blast::HandleForceCast, EFFECT_0,
            SPELL_EFFECT_FORCE_CAST);
    }
};
}

void AddSC_boss_setesh()
{
    using namespace HallsOfOrigination;
    using namespace HallsOfOrigination::Setesh;
    RegisterHallsOfOriginationCreatureAI(boss_setesh);
    RegisterHallsOfOriginationCreatureAI(npc_setesh_chaos_blast);
    RegisterHallsOfOriginationCreatureAI(npc_setesh_chaos_seed);
    RegisterHallsOfOriginationCreatureAI(npc_setesh_chaos_portal);
    RegisterSpellScript(spell_setesh_chaos_blast);
}
