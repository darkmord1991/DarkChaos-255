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

// DarkChaos downport of Temple Guardian Anhuur (Halls of Origination) from CataTC 4.3.4. AC deltas vs the source:
//   * MakeInterruptable: the downported spells carry no interrupt flags (Cata keeps them in SpellInterrupts.db2), so
//     Reverberating Hymn cannot be kicked here. Once both beacons are off, any interrupt effect that hits Anhuur
//     stops the hymn (SpellHit).
//   * OnSpellCastFinished -> OnSpellFailed (hymn interrupted) / OnChannelFinished (hymn ran out). Both end the shield
//     phase; in CataTC an expired hymn left him in the shield phase with no events.
//   * MOVEMENTFLAG_ROOT -> SetControlled(UNIT_STATE_ROOT), released when the shield phase ends
//   * _DespawnAtEvade -> FAIL + despawn with a 30 s respawn (the instance despawns the encounter objects on FAIL)
//   * Burning Light: Cata force-casts 75115 -> 75114 on a player, who would then own the Searing Light on this core
//     (Spell::EffectForceCast has the target cast), so Anhuur summons it at the player's feet instead.
//   * A group of bots only: nobody pulls the two levers, so the shield ends by itself after BotsShieldTime.

#include "Containers.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "InstanceScript.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "WorldSession.h"
#include "halls_of_origination.h"

namespace HallsOfOrigination::TempleGuardianAnhuur
{
enum Texts
{
    SAY_AGGRO                    = 0,
    SAY_SHIELD                   = 1,
    EMOTE_SHIELD                 = 2,
    EMOTE_SHIELD_REMOVED         = 3,
    SAY_KILL                     = 4,
    SAY_DEATH                    = 5
};

enum Events
{
    EVENT_BURNING_LIGHT = 1,
    EVENT_SEARING_LIGHT,
    EVENT_DIVINE_RECKONING,
    EVENT_CAST_SHIELD,
    EVENT_ACTIVATE_BEACONS,
    EVENT_CAST_BEAMS,
    EVENT_ACHIEVEMENT_FAILED,
    EVENT_BOTS_BEACONS
};

enum Spells
{
    // Fight phase
    SPELL_DIVINE_RECKONING       = 75592,
    SPELL_BURNING_LIGHT          = 75115,
    SPELL_TELEPORT               = 74969,
    SPELL_SHIELD_OF_LIGHT        = 74938,
    SPELL_REVERBERATING_HYMN     = 75322,
    SPELL_ACTIVATE_BEACONS       = 76599,
    SPELL_DEACTIVATE_BEACONS     = 76600,

    // Cave In Stalker (eyes)
    SPELL_BURNING_LIGHT_SEAR     = 75194
};

enum Phases
{
    PHASE_FIGHT  = 1,
    PHASE_SHIELD = 2
};

enum Actions
{
    ACTION_DISABLE_BEACON_L,
    ACTION_DISABLE_BEACON_R,
    ACTION_HYMN_EXPIRED
};

// 75114's duration (index 1)
uint32 const SearingLightDuration = 10 * IN_MILLISECONDS;
constexpr Milliseconds BotsShieldTime = 20s;

struct boss_temple_guardian_anhuur : public BossAI
{
    boss_temple_guardian_anhuur(Creature* creature) : BossAI(creature, DATA_TEMPLE_GUARDIAN_ANHUUR)
    {
        Initialize();
    }

    void Initialize()
    {
        _countShield = 0;
        _leftBeaconDisabled = false;
        _rightBeaconDisabled = false;
        _hymnInterruptible = false;
    }

    void Reset() override
    {
        Initialize();
        _Reset();
        me->SetControlled(false, UNIT_STATE_ROOT);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        instance->DoUpdateWorldState(WORLD_STATE_ID_I_HATE_THAT_SONG, 0);
        Talk(SAY_AGGRO);
        ScheduleFightEvents();
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        Talk(SAY_DEATH);
        _JustDied();
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_KILL);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->SetControlled(false, UNIT_STATE_ROOT);
        _EnterEvadeMode(why);
        instance->SetBossState(DATA_TEMPLE_GUARDIAN_ANHUUR, FAIL);
        me->DespawnOrUnsummon(0ms, 30s);
    }

    void OnSpellFailed(SpellInfo const* spell) override
    {
        BossAI::OnSpellFailed(spell);
        if (spell->Id == SPELL_REVERBERATING_HYMN)
            EndShieldPhase();
    }

    void OnChannelFinished(SpellInfo const* spell) override
    {
        BossAI::OnChannelFinished(spell);
        if (spell->Id == SPELL_REVERBERATING_HYMN)
            EndShieldPhase();
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (!_hymnInterruptible || !spell->HasEffect(SPELL_EFFECT_INTERRUPT_CAST))
            return;

        if (me->FindCurrentSpellBySpellId(SPELL_REVERBERATING_HYMN))
            me->InterruptNonMeleeSpells(false);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        // One-hit cases
        if (damage >= me->GetHealth())
            return;

        // Already in shield phase? 2 shields are enough.
        if (events.IsInPhase(PHASE_SHIELD) || _countShield == 2)
            return;

        // Shield phase happens at 66% and 33% health remaining.
        if ((me->HealthBelowPctDamaged(66, damage) && _countShield == 0) ||
            (me->HealthBelowPctDamaged(33, damage) && _countShield == 1))
            EnterShieldPhase();
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_DISABLE_BEACON_L:
                _leftBeaconDisabled = true;
                break;
            case ACTION_DISABLE_BEACON_R:
                _rightBeaconDisabled = true;
                break;
            case ACTION_HYMN_EXPIRED:
                RemoveShieldOfLight();
                DoCastAOE(SPELL_DEACTIVATE_BEACONS, true);
                EndShieldPhase();
                break;
            default:
                break;
        }

        // Both beacons off: the shield drops and the hymn can be interrupted
        if (_leftBeaconDisabled && _rightBeaconDisabled && !_hymnInterruptible && events.IsInPhase(PHASE_SHIELD))
            RemoveShieldOfLight();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim() || !CheckInRoom())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING) && !events.IsInPhase(PHASE_SHIELD))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BURNING_LIGHT:
                    SummonSearingLight();
                    events.ScheduleEvent(EVENT_SEARING_LIGHT, 2s);
                    break;
                case EVENT_SEARING_LIGHT:
                    HandleSearingLight();
                    events.ScheduleEvent(EVENT_BURNING_LIGHT, 10s, 0, PHASE_FIGHT);
                    break;
                case EVENT_DIVINE_RECKONING:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true, false))
                        DoCast(target, SPELL_DIVINE_RECKONING);
                    else
                        DoCastVictim(SPELL_DIVINE_RECKONING);
                    events.ScheduleEvent(EVENT_DIVINE_RECKONING, 10s, 0, PHASE_FIGHT);
                    break;
                case EVENT_CAST_SHIELD:
                    me->SetControlled(true, UNIT_STATE_ROOT);
                    me->SetFacingTo(1.5708f);
                    DoCastSelf(SPELL_SHIELD_OF_LIGHT);
                    events.ScheduleEvent(EVENT_ACTIVATE_BEACONS, 2s, 0, PHASE_SHIELD);
                    break;
                case EVENT_ACTIVATE_BEACONS:
                    Talk(EMOTE_SHIELD);
                    DoCastAOE(SPELL_ACTIVATE_BEACONS, true);
                    DoCastSelf(SPELL_REVERBERATING_HYMN);
                    instance->SetData(DATA_HANDLE_SHIELD_VISUAL, IN_PROGRESS);
                    events.ScheduleEvent(EVENT_CAST_BEAMS, 1s, 0, PHASE_SHIELD);
                    events.ScheduleEvent(EVENT_ACHIEVEMENT_FAILED, 15s, 0, PHASE_SHIELD);
                    break;
                case EVENT_CAST_BEAMS:
                    instance->SetData(DATA_HANDLE_BEAM_OF_LIGHT, IN_PROGRESS);
                    if (HasOnlyBots())
                        events.ScheduleEvent(EVENT_BOTS_BEACONS, BotsShieldTime, 0, PHASE_SHIELD);
                    break;
                case EVENT_BOTS_BEACONS:
                    // Without this they stand through the whole hymn, three minutes, twice in a fight.
                    RemoveShieldOfLight();
                    DoCastAOE(SPELL_DEACTIVATE_BEACONS, true);
                    me->InterruptNonMeleeSpells(false);
                    break;
                case EVENT_ACHIEVEMENT_FAILED:
                    instance->DoUpdateWorldState(WORLD_STATE_ID_I_HATE_THAT_SONG, 1);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (!events.IsInPhase(PHASE_SHIELD))
            DoMeleeAttackIfReady();
    }

private:
    bool HasOnlyBots() const
    {
        bool hasBots = false;
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
            {
                if (!player->GetSession()->IsBot())
                    return false;

                hasBots = true;
            }

        return hasBots;
    }

    void ScheduleFightEvents()
    {
        events.SetPhase(PHASE_FIGHT);
        events.ScheduleEvent(EVENT_DIVINE_RECKONING, 10s, 0, PHASE_FIGHT);
        events.ScheduleEvent(EVENT_BURNING_LIGHT, 12s, 0, PHASE_FIGHT);
    }

    // 75115 picks a random player other than the tank (spell_anhuur_burning_light_forcecast)
    void SummonSearingLight()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true, false);
        if (!target)
            target = me->GetVictim();
        if (!target)
            return;

        me->SummonCreature(NPC_SEARING_LIGHT, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, SearingLightDuration);
    }

    void HandleSearingLight()
    {
        Creature* target = me->FindNearestCreature(NPC_SEARING_LIGHT, 100.0f);
        GameObject* door = instance->GetGameObject(DATA_ANHUUR_DOOR);
        if (!target || !door)
            return;

        // The statue eyes are the stalkers more than 5 yards above the door
        std::list<Creature*> stalkers;
        GetCreatureListWithEntryInGrid(stalkers, me, NPC_CAVE_IN_STALKER, 100.0f);
        stalkers.remove_if([door](Creature const* stalker)
        {
            return stalker->GetPositionZ() - door->GetPositionZ() <= 5.0f;
        });
        if (stalkers.size() < 2)
            return;

        stalkers.sort(Acore::ObjectDistanceOrderPred(target));

        // Get the closest statue face (any of its eyes), then its second eye
        Creature* eye1 = stalkers.front();
        stalkers.remove(eye1);
        stalkers.sort(Acore::ObjectDistanceOrderPred(eye1));
        Creature* eye2 = stalkers.front();

        eye1->CastSpell(eye1, SPELL_BURNING_LIGHT_SEAR, true);
        eye2->CastSpell(eye2, SPELL_BURNING_LIGHT_SEAR, true);
    }

    void EnterShieldPhase()
    {
        events.SetPhase(PHASE_SHIELD);
        _countShield++;
        _leftBeaconDisabled = false;
        _rightBeaconDisabled = false;
        _hymnInterruptible = false;

        me->SetReactState(REACT_PASSIVE);
        me->InterruptNonMeleeSpells(true);
        me->AttackStop();
        me->StopMoving();
        DoCastSelf(SPELL_TELEPORT);
        me->SetFacingTo(1.5708f);
        Talk(SAY_SHIELD);

        events.ScheduleEvent(EVENT_CAST_SHIELD, 1s, 0, PHASE_SHIELD);
    }

    void RemoveShieldOfLight()
    {
        instance->SetData(DATA_HANDLE_BEAM_OF_LIGHT, NOT_STARTED);
        _hymnInterruptible = true;
        me->RemoveAurasDueToSpell(SPELL_SHIELD_OF_LIGHT);
        me->SetReactState(REACT_AGGRESSIVE);
        Talk(EMOTE_SHIELD_REMOVED);
    }

    void EndShieldPhase()
    {
        if (!events.IsInPhase(PHASE_SHIELD))
            return;

        _hymnInterruptible = false;
        me->SetControlled(false, UNIT_STATE_ROOT);
        me->RemoveAurasDueToSpell(SPELL_SHIELD_OF_LIGHT);
        me->SetReactState(REACT_AGGRESSIVE);
        events.CancelEvent(EVENT_ACHIEVEMENT_FAILED);
        ScheduleFightEvents();
    }

    uint8 _countShield;
    bool _leftBeaconDisabled;
    bool _rightBeaconDisabled;
    bool _hymnInterruptible;
};

struct go_anhuur_beacon_of_light : public GameObjectAI
{
    go_anhuur_beacon_of_light(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* /*player*/, bool /*reportUse*/) override
    {
        if (me->HasGameObjectFlag(GO_FLAG_IN_USE))
            return true;

        me->SendCustomAnim(0);
        me->SetGameObjectFlag(GO_FLAG_IN_USE);
        me->DespawnOrUnsummon(1200ms, 5s);
        me->CastSpell(nullptr, me->GetGOInfo()->goober.spellId);
        return true;
    }
};

// 75592, 94949 - Divine Reckoning
class spell_anhuur_divine_reckoning : public AuraScript
{
    PrepareAuraScript(spell_anhuur_divine_reckoning);

    void OnPeriodic(AuraEffect const* aurEff)
    {
        Unit* caster = GetCaster();
        if (!caster || caster->isDead())
            return;

        caster->CastCustomSpell(GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, SPELLVALUE_BASE_POINT0,
            aurEff->GetAmount(), GetTarget(), true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_anhuur_divine_reckoning::OnPeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 74930 - Shield of Light (left)
// 76573 - Shield of Light (right)
class spell_anhuur_shield_of_light : public SpellScript
{
    PrepareSpellScript(spell_anhuur_shield_of_light);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        targets.remove(GetCaster());
        targets.sort(Acore::ObjectDistanceOrderPred(GetCaster()));

        if (targets.size() > 2)
            targets.resize(2);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_anhuur_shield_of_light::FilterTargets, EFFECT_1,
            TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// 75322 - Reverberating Hymn
class spell_anhuur_reverberating_hymn : public AuraScript
{
    PrepareAuraScript(spell_anhuur_reverberating_hymn);

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        if (Unit* caster = GetCaster())
            if (Creature* anhuur = caster->ToCreature())
                if (anhuur->IsAIEnabled)
                    anhuur->AI()->DoAction(ACTION_HYMN_EXPIRED);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_anhuur_reverberating_hymn::AfterRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 76606 - Disable Beacon Beams L
// 76608 - Disable Beacon Beams R
// The effect value is the beam spell id; the downported rows carry Cata's raw base points, so read those directly.
class spell_anhuur_disable_beacon_beams : public SpellScript
{
    PrepareSpellScript(spell_anhuur_disable_beacon_beams);

    uint32 GetBeamSpellId()
    {
        return uint32(GetSpellInfo()->Effects[EFFECT_0].BasePoints);
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            target->InterruptNonMeleeSpells(true, GetBeamSpellId());
    }

    void Notify(SpellEffIndex /*effIndex*/)
    {
        GameObject* caster = GetGObjCaster();
        if (!caster)
            return;

        if (InstanceScript* instance = caster->GetInstanceScript())
            if (Creature* anhuur = instance->GetCreature(DATA_TEMPLE_GUARDIAN_ANHUUR))
                if (anhuur->IsAIEnabled)
                    anhuur->AI()->DoAction(GetBeamSpellId() == SPELL_BEAM_OF_LIGHT_LEFT ? ACTION_DISABLE_BEACON_L
                        : ACTION_DISABLE_BEACON_R);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_anhuur_disable_beacon_beams::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
        OnEffectHit += SpellEffectFn(spell_anhuur_disable_beacon_beams::Notify, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 75115 - Burning Light. Anhuur no longer casts it (see the header); the binding stays for the target rule.
class spell_anhuur_burning_light_forcecast : public SpellScript
{
    PrepareSpellScript(spell_anhuur_burning_light_forcecast);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        if (targets.size() > 1)
            targets.remove_if([caster](WorldObject const* obj) { return caster->GetVictim() == obj; });

        if (targets.empty())
            return;

        Acore::Containers::RandomResize(targets, 1);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_anhuur_burning_light_forcecast::FilterTargets,
            EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};
}

void AddSC_boss_temple_guardian_anhuur()
{
    using namespace HallsOfOrigination;
    using namespace HallsOfOrigination::TempleGuardianAnhuur;
    RegisterHallsOfOriginationCreatureAI(boss_temple_guardian_anhuur);
    RegisterGameObjectAI(go_anhuur_beacon_of_light);
    RegisterSpellScript(spell_anhuur_divine_reckoning);
    RegisterSpellScript(spell_anhuur_shield_of_light);
    RegisterSpellScript(spell_anhuur_reverberating_hymn);
    RegisterSpellScript(spell_anhuur_disable_beacon_beams);
    RegisterSpellScript(spell_anhuur_burning_light_forcecast);
}
