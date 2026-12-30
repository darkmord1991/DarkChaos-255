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

// DarkChaos downport of The Stonecore (map 725) boss Corborus, from CataTC 4.3.4.
// AC deltas vs the source:
//   * CreatureScript wrappers           -> RegisterStonecoreCreatureAI structs
//   * TC Register() syntax              -> AC "+= SpellEffectFn(...)" hook macros
//   * SetFlag(UNIT_FIELD_FLAGS, ...)    -> SetUnitFlag / SetImmuneToPC
//   * IsSummonedBy(Unit*)/SpellHitTarget(WorldObject*) -> AC WorldObject*/Unit* signatures
//   * BossAI _EnterEvadeMode()          -> CreatureAI::_EnterEvadeMode(why): AC's BossAI version
//                                          runs a full evade + Reset(); the source wants the bare
//                                          cleanup because Corborus despawns and is re-summoned

#include "Containers.h"
#include "CreatureScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "stonecore.h"

namespace Stonecore::Corborus
{
enum Spells
{
    // Corborus Intro
    SPELL_TWILIGHT_DOCUMENTS            = 93167,
    SPELL_RING_WYRM_CHARGE              = 81237,
    SPELL_DOOR_BREAK                    = 81232,

    // Corborus
    SPELL_DAMPENING_WAVE                = 82415,
    SPELL_CRYSTAL_BARRAGE_TARGETING     = 81634,
    SPELL_CRYSTAL_BARRAGE               = 86881,
    SPELL_CRYSTAL_BARRAGE_SHARD         = 92012,
    SPELL_CLEAR_ALL_DEBUFFS             = 34098,
    SPELL_SUBMERGE                      = 81629,
    SPELL_TRASHING_CHARGE_TELEPORT      = 81839,
    SPELL_TRASHING_CHARGE_TELEPORT_2    = 81838,
    SPELL_SUMMON_TRASHING_CHARGE        = 81816,
    SPELL_TRASHING_CHARGE_VISUAL        = 81801,
    SPELL_TRASHING_CHARGE_EFFECT        = 81828,
    SPELL_EMERGE                        = 81948,

    // Rock Borer
    SPELL_ROCK_BORER_EMERGE             = 82185,
    SPELL_ROCK_BORE                     = 80028,

    // Crystal Shard
    SPELL_RANDOM_AGGRO                  = 92112,
    SPELL_CRYSTAL_SHARDS                = 92117,
    SPELL_CRYSTAL_SHARDS_TARGET         = 92116,
    SPELL_CRYSTAL_SHARDS_DAMAGE         = 92122,
    SPELL_SHRINK                        = 92079,
    SPELL_PERMANENT_FEIGN_DEATH         = 70628
};

enum Events
{
    // Corborus Intro
    EVENT_CORBORUS_CHARGE = 1,
    EVENT_CORBORUS_KNOCKBACK,
    EVENT_CORBORUS_FACE_PLAYERS,

    // Corborus boss
    EVENT_DAMPENING_WAVE,
    EVENT_CRYSTAL_BARRAGE,
    EVENT_SUBMERGE,
    EVENT_TELEPORT,
    EVENT_TRASHING_CHARGE,
    EVENT_SUMMON_BEETLE,
    EVENT_EMERGE,
    EVENT_ATTACK,

    // Rock Borer
    EVENT_EMERGED,
    EVENT_ROCK_BORE,

    // Crystal Shard
    EVENT_REMOVE_SHRINK_AURA
};

enum Phases
{
    // Corborus
    PHASE_INTRO     = 0,
    PHASE_COMBAT    = 1,

    // Crystal Shards
    PHASE_ACTIVE    = 1
};

// 43438 - Corborus
struct boss_corborus : public BossAI
{
    boss_corborus(Creature* creature) : BossAI(creature, DATA_CORBORUS), _countTrashingCharge(0) { }

    void Reset() override
    {
        _Reset();
        _countTrashingCharge = 0;
        events.SetPhase(PHASE_INTRO);

        if (instance->GetData(DATA_EVENT_PROGRESS) < EVENT_INDEX_CORBORUS_INTRO)
        {
            me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
            me->SetImmuneToPC(true);
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_DAMPENING_WAVE, 10s);
        events.ScheduleEvent(EVENT_CRYSTAL_BARRAGE, 15s);
        events.ScheduleEvent(EVENT_SUBMERGE, 30s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        CreatureAI::_EnterEvadeMode(why);
        summons.DespawnAll();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        instance->SetBossState(DATA_CORBORUS, FAIL);
        me->DespawnOrUnsummon();
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _JustDied();
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_CORBORUS_INTRO: // Executes Corborus intro event
                if (Creature* millhouse = instance->GetCreature(DATA_MILLHOUSE_MANASTORM))
                {
                    millhouse->InterruptNonMeleeSpells(true);
                    millhouse->RemoveAllAuras();
                    millhouse->HandleEmoteCommand(EMOTE_ONESHOT_KNOCKDOWN_CATA);
                }

                events.ScheduleEvent(EVENT_CORBORUS_CHARGE, 1s);
                break;
            default:
                break;
        }
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);

        if (summon->GetEntry() == NPC_TRASHING_CHARGE)
            summon->CastSpell(summon, SPELL_TRASHING_CHARGE_EFFECT);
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
                case EVENT_CORBORUS_CHARGE:
                    // Face Millhouse and other mobs
                    instance->SetData(DATA_MILLHOUSE_EVENT_FACE, 0);

                    // Open rock gate and cast visual from nearby worldtrigger
                    instance->SetData(DATA_HANDLE_CORBORUS_ROCKDOOR, 0);
                    if (Creature* worldtrigger = me->FindNearestCreature(NPC_WORLDTRIGGER, 60.0f))
                        worldtrigger->CastSpell(worldtrigger, SPELL_DOOR_BREAK, true);

                    // Make Corborus charge
                    DoCast(me, SPELL_RING_WYRM_CHARGE, true);

                    events.ScheduleEvent(EVENT_CORBORUS_KNOCKBACK, 1s);
                    break;
                case EVENT_CORBORUS_KNOCKBACK:
                    // Spawn Twilight Documents (quest gameobject)
                    if (Creature* millhouse = instance->GetCreature(DATA_MILLHOUSE_MANASTORM))
                        millhouse->CastSpell(millhouse, SPELL_TWILIGHT_DOCUMENTS, true);

                    // Knockback Millhouse and other mobs
                    instance->SetData(DATA_MILLHOUSE_EVENT_KNOCKBACK, 0);
                    events.ScheduleEvent(EVENT_CORBORUS_FACE_PLAYERS, 2s);
                    break;
                case EVENT_CORBORUS_FACE_PLAYERS:
                    me->SetFacingTo(3.176499f);
                    me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                    me->SetImmuneToPC(false);

                    // Despawn Millhouse and all trash
                    instance->SetData(DATA_MILLHOUSE_EVENT_DESPAWN, 0);
                    break;
                case EVENT_DAMPENING_WAVE:
                    DoCastAOE(SPELL_DAMPENING_WAVE);
                    events.Repeat(15s);
                    break;
                case EVENT_CRYSTAL_BARRAGE:
                    DoCastAOE(SPELL_CRYSTAL_BARRAGE_TARGETING, true);
                    events.Repeat(10s);
                    break;
                case EVENT_SUBMERGE:
                    events.RescheduleEvent(EVENT_DAMPENING_WAVE, 35s);
                    events.RescheduleEvent(EVENT_CRYSTAL_BARRAGE, 30s);
                    events.Repeat(100s);

                    me->SetReactState(REACT_PASSIVE);
                    me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                    DoCast(me, SPELL_CLEAR_ALL_DEBUFFS);
                    me->AttackStop();

                    DoCast(me, SPELL_SUBMERGE);

                    _countTrashingCharge = 0;
                    events.ScheduleEvent(EVENT_TELEPORT, 500ms);
                    break;
                case EVENT_TELEPORT:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                        DoCast(target, SPELL_TRASHING_CHARGE_TELEPORT);
                    _countTrashingCharge++;

                    if (_countTrashingCharge <= 4)
                        events.ScheduleEvent(EVENT_TRASHING_CHARGE, 1s);
                    else
                        events.ScheduleEvent(EVENT_EMERGE, 2500ms);
                    break;
                case EVENT_TRASHING_CHARGE:
                    DoCast(me, SPELL_SUMMON_TRASHING_CHARGE);
                    DoCast(me, SPELL_TRASHING_CHARGE_VISUAL);
                    events.ScheduleEvent(EVENT_TELEPORT, 5s);
                    break;
                case EVENT_EMERGE:
                    me->RemoveAllAuras();
                    me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                    DoCast(me, SPELL_EMERGE);
                    events.ScheduleEvent(EVENT_ATTACK, 2500ms);
                    break;
                case EVENT_ATTACK:
                    me->SetReactState(REACT_AGGRESSIVE);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    uint32 _countTrashingCharge;
};

// 43917 - Rock Borer
struct npc_rock_borer : public ScriptedAI
{
    npc_rock_borer(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetDisableGravity(true);
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        if (Creature* corborus = _instance->GetCreature(DATA_CORBORUS))
            corborus->AI()->JustSummoned(me);

        _events.ScheduleEvent(EVENT_EMERGED, 1200ms);
        _events.ScheduleEvent(EVENT_ROCK_BORE, 4500ms, 6s);
        DoZoneInCombat();
        DoCast(me, SPELL_ROCK_BORER_EMERGE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim() && me->GetReactState() != REACT_PASSIVE)
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_EMERGED:
                    me->RemoveAurasDueToSpell(SPELL_ROCK_BORER_EMERGE);
                    me->SetReactState(REACT_AGGRESSIVE);
                    break;
                case EVENT_ROCK_BORE:
                    DoCastVictim(SPELL_ROCK_BORE);
                    _events.Repeat(18s + 500ms, 22s);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    InstanceScript* _instance;
};

// 49267 - Crystal Shard
struct npc_crystal_shard : public ScriptedAI
{
    npc_crystal_shard(Creature* creature) : ScriptedAI(creature)
    {
        me->SetCombatMovement(false);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        if (Unit* target = me->SelectNearestPlayer(80.0f))
            target->CastSpell(me, SPELL_RANDOM_AGGRO, true);

        DoCastSelf(SPELL_CRYSTAL_SHARDS, true);
        _events.ScheduleEvent(EVENT_REMOVE_SHRINK_AURA, 1200ms);
    }

    void SpellHitTarget(Unit* /*target*/, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_CRYSTAL_SHARDS_TARGET)
        {
            DoCastAOE(SPELL_CRYSTAL_SHARDS_DAMAGE, true);
            DoCastSelf(SPELL_PERMANENT_FEIGN_DEATH, true);
            me->DespawnOrUnsummon(3500ms);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        UpdateVictim();

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_REMOVE_SHRINK_AURA:
                    me->RemoveAurasDueToSpell(SPELL_SHRINK);
                    _events.ScheduleEvent(EVENT_ATTACK, 2s);
                    break;
                case EVENT_ATTACK:
                    _events.SetPhase(PHASE_ACTIVE);
                    me->SetCombatMovement(true);
                    if (Unit* victim = me->GetVictim())
                        me->GetMotionMaster()->MoveChase(victim);
                    break;
                default:
                    break;
            }
        }

        if (_events.IsInPhase(PHASE_ACTIVE))
            DoSpellAttackIfReady(SPELL_CRYSTAL_SHARDS_TARGET);
    }

private:
    EventMap _events;
};

// 81634 - Crystal Barrage (targeting)
class spell_corborus_crystal_barrage_targeting : public SpellScript
{
    PrepareSpellScript(spell_corborus_crystal_barrage_targeting);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_CRYSTAL_BARRAGE });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        Acore::Containers::RandomResize(targets, 1);
    }

    void HandleEffect(SpellEffIndex /*effIndex*/)
    {
        if (Unit* caster = GetCaster())
        {
            caster->StopMoving();
            caster->CastSpell(GetHitUnit(), SPELL_CRYSTAL_BARRAGE);
        }
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(
            spell_corborus_crystal_barrage_targeting::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_corborus_crystal_barrage_targeting::HandleEffect, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 81638 - Crystal Barrage
class spell_corborus_crystal_barrage : public AuraScript
{
    PrepareAuraScript(spell_corborus_crystal_barrage);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_CRYSTAL_BARRAGE_SHARD });
    }

    // The shards fall around the target of the channel (86881). The core clears a finished channel before it ends the aura,
    // so shards cast from OnRemove would all stand around Corborus: throw them a moment earlier, while he still channels.
    void HandlePeriodic(AuraEffect const* aurEff)
    {
        if (aurEff->GetTickNumber() < ShardTick)
            return;

        if (Unit* caster = GetCaster())
            if (caster->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
                SummonShards(caster);
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        if (Unit* caster = GetCaster())
            SummonShards(caster);
    }

    void SummonShards(Unit* caster)
    {
        if (_shardsDone || !caster->GetMap()->IsHeroic())
            return;

        _shardsDone = true;
        for (uint8 i = 0; i < 9; ++i)
            caster->CastSpell(caster, SPELL_CRYSTAL_BARRAGE_SHARD, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_corborus_crystal_barrage::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        OnEffectRemove += AuraEffectRemoveFn(spell_corborus_crystal_barrage::OnRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }

private:
    static constexpr uint32 ShardTick = 36; // of 40, one every 100 ms
    bool _shardsDone = false;
};
}

void AddSC_boss_corborus()
{
    using namespace Stonecore;
    using namespace Stonecore::Corborus;
    RegisterStonecoreCreatureAI(boss_corborus);
    RegisterStonecoreCreatureAI(npc_rock_borer);
    RegisterStonecoreCreatureAI(npc_crystal_shard);
    RegisterSpellScript(spell_corborus_crystal_barrage_targeting);
    RegisterSpellScript(spell_corborus_crystal_barrage);
}
