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
 * Siege of Niuzao Temple (map 1011): Wing Leader Ner'onok on the bridge.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfNiuzaoTemple/boss_wing_leader_neronok.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_wing_leader_neronok           creature 62205
 *   spell_quick_dry_resin              121447 (target and aura)
 *   spell_neronok_gusting_winds        121282
 *
 * The fight: he does not move and throws bricks at whoever holds him from afar. Quick-Dry Resin hardens on one player
 * until the player has jumped it off. At 70 and at 40 % he flies to the other end of the bridge and blows everybody
 * back until somebody interrupts him.
 *
 * DC deltas vs LoA:
 *   * The resin's alternate power is kept in the aura script and shown as the number on the debuff: it starts at 50,
 *     grows by 5 a second and loses 10 with every jump. Playerbots count as jumping.
 *   * The Gusting Winds (AreaTrigger 343 with a movement force in 5.4.8) are small pushes away from him. They leave
 *     out playerbots, and whoever stands close to him.
 *   * 121447 picks one living player near him; its own target is every enemy on the map.
 *   * Each step of a flight waits for the end of the one before; LoA timed them.
 *   * He never moves after anybody, so he gives up when no living player is left within 110 yards of the bridge.
 */

#include "Containers.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "siege_of_niuzao_temple_dc.h"
#include <list>

namespace SiegeOfNiuzaoTemple::Neronok
{
enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_FLIGHT                      = 1,
    SAY_WIPE                        = 2,
    SAY_DEATH                       = 3,
    SAY_SLAY                        = 4
};

enum Spells
{
    SPELL_HURL_BRICK                = 121762,
    SPELL_CAUSTIC_PITCH             = 121443,
    SPELL_QUICK_DRY_RESIN           = 121447,
    SPELL_ENCASED_IN_RESIN          = 121448,
    SPELL_INVIGORATED               = 121449,
    SPELL_RESIN_SCREEN_EFFECT       = 122063,
    SPELL_GUSTING_WINDS             = 121282
};

enum Actions
{
    ACTION_WINDS_INTERRUPTED        = 1
};

// The two ends of the bridge, in the air. The bridge itself lies at about 131.
Position const BridgeEnds[2] =
{
    { 1888.998f, 5177.15f,  143.3173f, 2.4f },
    { 1808.063f, 5251.847f, 142.6636f, 5.5f }
};
float const BridgeHeight = 131.3f;
Position const ChumKiuPos = { 1851.226f, 5214.163f, 131.2519f, 4.03f };        // the middle of the bridge
float const BridgeRange = 110.0f;               // General Pa'valak's camp begins behind it

float const FightRange = 150.0f;
float const FlightSpeed = 25.0f;

int32 const ResinStart = 50;
int32 const ResinPerSecond = 5;
int32 const ResinPerJump = 10;
int32 const ResinHard = 100;
int32 const ResinWarning = 80;
int32 const ResinGone = 10;

// 62205 - Wing Leader Ner'onok
struct boss_wing_leader_neronok : public BossAI
{
    enum Events
    {
        EVENT_HURL_BRICK            = 1,
        EVENT_CAUSTIC_PITCH,
        EVENT_QUICK_DRY_RESIN,
        EVENT_GUSTING_WINDS,
        EVENT_FLIGHT,
        EVENT_WIPE_CHECK
    };

    enum Groups
    {
        GROUP_COMBAT                = 1
    };

    enum class FlightStep : uint8
    {
        None,
        Wanted,
        Up,
        Across,
        Down
    };

    boss_wing_leader_neronok(Creature* creature) : BossAI(creature, DATA_NERONOK)
    {
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        _flight = FlightStep::None;
        _flights = 0;
        _windsInterrupted = false;
        SetFlying(false);
        me->SetReactState(REACT_AGGRESSIVE);
        _Reset();
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        ScheduleCombat();
        events.ScheduleEvent(EVENT_WIPE_CHECK, 5s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        CleanBridge();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustReachedHome() override
    {
        DCPandaria::SayIfText(me, SAY_WIPE);
        BossAI::JustReachedHome();
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        CleanBridge();
        DCPandaria::SayIfText(me, SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->SummonCreature(NPC_CHUM_KIU, ChumKiuPos);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_WINDS_INTERRUPTED && me->IsInCombat())
            _windsInterrupted = true;
    }

    // Off to the other end at 70 and at 40 %. He does not die in the air.
    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*school*/) override
    {
        if (_flight != FlightStep::None)
        {
            if (damage >= me->GetHealth())
                damage = me->GetHealth() - 1;
            return;
        }

        if (_flights >= 2 || !me->IsInCombat() || !me->HealthBelowPctDamaged(_flights ? 40 : 70, damage))
            return;

        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
        _flight = FlightStep::Wanted;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_flight == FlightStep::Wanted)
            TakeOff();

        events.Update(diff);
        UpdateWinds(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_HURL_BRICK:
                    if (Unit* victim = me->GetVictim())
                        if (!me->IsWithinMeleeRange(victim))
                            DoCast(victim, SPELL_HURL_BRICK);
                    events.ScheduleEvent(EVENT_HURL_BRICK, 2s, GROUP_COMBAT);
                    break;
                case EVENT_CAUSTIC_PITCH:
                    // At his own height: no pool in the air under somebody who jumps.
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, FightRange, true))
                        me->CastSpell(target->GetPositionX(), target->GetPositionY(), me->GetPositionZ(),
                            SPELL_CAUSTIC_PITCH, true);
                    events.ScheduleEvent(EVENT_CAUSTIC_PITCH, 5s, GROUP_COMBAT);
                    break;
                case EVENT_QUICK_DRY_RESIN:
                    DoCastSelf(SPELL_QUICK_DRY_RESIN);
                    events.ScheduleEvent(EVENT_QUICK_DRY_RESIN, 8s, GROUP_COMBAT);
                    break;
                case EVENT_GUSTING_WINDS:
                    if (_windsInterrupted)
                        break;
                    DoCastSelf(SPELL_GUSTING_WINDS);
                    events.ScheduleEvent(EVENT_GUSTING_WINDS, 10s, GROUP_COMBAT);
                    break;
                case EVENT_FLIGHT:
                    ContinueFlight();
                    break;
                case EVENT_WIPE_CHECK:
                    if (DCPandariaNZT::IsWipe(me->GetMap(), ChumKiuPos, BridgeRange))
                    {
                        EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                        return;
                    }
                    events.ScheduleEvent(EVENT_WIPE_CHECK, 5s);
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
    void ScheduleCombat()
    {
        events.ScheduleEvent(EVENT_HURL_BRICK, 1s, GROUP_COMBAT);
        events.ScheduleEvent(EVENT_CAUSTIC_PITCH, 3s, GROUP_COMBAT);
        events.ScheduleEvent(EVENT_QUICK_DRY_RESIN, 8s, GROUP_COMBAT);
    }

    void SetFlying(bool apply)
    {
        me->SetCanFly(apply);
        me->SetDisableGravity(apply);
    }

    void TakeOff()
    {
        _flight = FlightStep::Up;
        events.CancelEventGroup(GROUP_COMBAT);
        me->InterruptNonMeleeSpells(true);
        // After the line above: winds he breaks off himself do not count as interrupted by a player.
        _windsInterrupted = false;
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        DCPandaria::SayIfText(me, SAY_FLIGHT);

        SetFlying(true);
        me->GetMotionMaster()->MoveTakeoff(0, BridgeEnds[_flights % 2], FlightSpeed);
        events.ScheduleEvent(EVENT_FLIGHT, 500ms);
    }

    void ContinueFlight()
    {
        if (!me->movespline->Finalized())
        {
            events.ScheduleEvent(EVENT_FLIGHT, 300ms);
            return;
        }

        switch (_flight)
        {
            case FlightStep::Up:
                _flight = FlightStep::Across;
                me->GetMotionMaster()->MovePoint(0, BridgeEnds[(_flights + 1) % 2], FORCED_MOVEMENT_NONE,
                    FlightSpeed, false);
                break;
            case FlightStep::Across:
            {
                _flight = FlightStep::Down;
                // Without height data: the height of the bridge.
                float ground = me->GetMapHeight(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
                if (ground < BridgeHeight - 8.0f || ground > BridgeHeight + 8.0f)
                    ground = BridgeHeight;
                me->GetMotionMaster()->MoveLand(0, me->GetPositionX(), me->GetPositionY(), ground, FlightSpeed);
                break;
            }
            case FlightStep::Down:
                _flight = FlightStep::None;
                ++_flights;
                SetFlying(false);
                me->SetReactState(REACT_AGGRESSIVE);
                ScheduleCombat();
                events.ScheduleEvent(EVENT_GUSTING_WINDS, 2s, GROUP_COMBAT);
                return;
            default:
                return;
        }

        events.ScheduleEvent(EVENT_FLIGHT, 500ms);
    }

    // The player's client moves the player, so there is no force to apply, only pushes: about as far back as
    // somebody runs forward between two of them.
    void UpdateWinds(uint32 diff)
    {
        if (!me->HasAura(SPELL_GUSTING_WINDS))
        {
            _pushTimer = 0;
            return;
        }

        if (_pushTimer > diff)
        {
            _pushTimer -= diff;
            return;
        }

        _pushTimer = 800;
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || !player->IsAlive() || player->IsGameMaster() || DCPandariaNZT::IsBot(player))
                continue;

            if (player->HasUnitState(UNIT_STATE_ROOT | UNIT_STATE_STUNNED) || player->GetVehicle())
                continue;

            if (!me->IsWithinDist2d(player, 8.0f) && me->IsWithinDist2d(player, FightRange))
                player->KnockbackFrom(me->GetPositionX(), me->GetPositionY(), 9.0f, 4.0f);
        }
    }

    void CleanBridge()
    {
        me->RemoveAllDynObjects();
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_QUICK_DRY_RESIN);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_RESIN_SCREEN_EFFECT);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_ENCASED_IN_RESIN);
    }

    FlightStep _flight = FlightStep::None;
    uint32 _flights = 0;
    uint32 _pushTimer = 0;
    bool _windsInterrupted = false;
};

// 121447 - Quick-Dry Resin: one player, the same one for both effects.
class spell_quick_dry_resin : public SpellScript
{
    PrepareSpellScript(spell_quick_dry_resin);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (!_selected)
        {
            Unit* caster = GetCaster();
            targets.remove_if([caster](WorldObject const* target)
            {
                Player const* player = target->ToPlayer();
                return !player || !player->IsAlive() || player->HasAura(SPELL_QUICK_DRY_RESIN)
                    || player->HasAura(SPELL_ENCASED_IN_RESIN) || !caster->IsWithinDistInMap(player, FightRange);
            });

            _selected = true;
            if (!targets.empty())
                _targetGUID = Acore::Containers::SelectRandomContainerElement(targets)->GetGUID();
        }

        ObjectGuid const targetGUID = _targetGUID;
        targets.remove_if([targetGUID](WorldObject const* target)
        {
            return target->GetGUID() != targetGUID;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_quick_dry_resin::FilterTargets, EFFECT_ALL,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }

    ObjectGuid _targetGUID;
    bool _selected = false;
};

// 121447 - the state of the resin on the player. The number of charges on the debuff shows it.
class spell_quick_dry_resin_aura : public AuraScript
{
    PrepareAuraScript(spell_quick_dry_resin_aura);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ENCASED_IN_RESIN, SPELL_INVIGORATED, SPELL_RESIN_SCREEN_EFFECT });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        ShowResin();
    }

    // Every second it hardens a little.
    void HandleHarden(AuraEffect const* /*aurEff*/)
    {
        Unit* target = GetTarget();
        _resin += ResinPerSecond;

        if (_resin >= ResinHard)
        {
            PreventDefaultAction();
            target->CastSpell(target, SPELL_ENCASED_IN_RESIN, true);
            Remove();
            return;
        }

        if (_resin >= ResinWarning && !target->HasAura(SPELL_RESIN_SCREEN_EFFECT))
            target->CastSpell(target, SPELL_RESIN_SCREEN_EFFECT, true);

        ShowResin();
    }

    // The second effect is a dummy: five times a second it looks whether the player has left the ground.
    void CalcPeriodic(AuraEffect const* /*aurEff*/, bool& isPeriodic, int32& amplitude)
    {
        isPeriodic = true;
        amplitude = 200;
    }

    void HandleJumpCheck(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();

        Unit* target = GetTarget();
        bool jumped = false;
        if (DCPandariaNZT::IsBot(target))
        {
            // About as fast as a player who jumps all the time
            _botJumpTimer += 200;
            if (_botJumpTimer >= 1000)
            {
                _botJumpTimer = 0;
                jumped = true;
            }
        }
        else
        {
            bool const inAir = target->HasUnitMovementFlag(MOVEMENTFLAG_FALLING);
            jumped = inAir && !_inAir;
            _inAir = inAir;
        }

        if (!jumped)
            return;

        _resin -= ResinPerJump;
        if (_resin <= ResinGone)
        {
            target->CastSpell(target, SPELL_INVIGORATED, true);
            Remove();
            return;
        }

        ShowResin();
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_RESIN_SCREEN_EFFECT);
    }

    void ShowResin()
    {
        SetCharges(uint8(_resin));
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_quick_dry_resin_aura::HandleApply, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_quick_dry_resin_aura::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_quick_dry_resin_aura::HandleHarden, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
        DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(spell_quick_dry_resin_aura::CalcPeriodic, EFFECT_1,
            SPELL_AURA_DUMMY);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_quick_dry_resin_aura::HandleJumpCheck, EFFECT_1,
            SPELL_AURA_DUMMY);
    }

    int32 _resin = ResinStart;
    uint32 _botJumpTimer = 0;
    bool _inAir = false;
};

// 121282 - Gusting Winds: taken away before the time is up means interrupted.
class spell_neronok_gusting_winds : public AuraScript
{
    PrepareAuraScript(spell_neronok_gusting_winds);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            DCPandariaNZT::SendAction(GetTarget()->ToCreature(), ACTION_WINDS_INTERRUPTED);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_neronok_gusting_winds::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }
};
}

void AddSC_boss_wing_leader_neronok_dc()
{
    using namespace SiegeOfNiuzaoTemple;
    using namespace SiegeOfNiuzaoTemple::Neronok;
    RegisterNZTCreatureAI(boss_wing_leader_neronok);
    RegisterSpellAndAuraScriptPair(spell_quick_dry_resin, spell_quick_dry_resin_aura);
    RegisterSpellScript(spell_neronok_gusting_winds);
}
