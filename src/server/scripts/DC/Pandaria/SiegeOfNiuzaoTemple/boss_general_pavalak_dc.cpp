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
 * Siege of Niuzao Temple (map 1011): General Pa'valak, his reinforcements and the Siege Explosives.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfNiuzaoTemple/boss_general_pavalak.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_general_pavalak               creature 61485
 *   npc_pavalak_siege_explosive        creature 61452
 *   npc_pavalak_amber_sapper           creature 61484
 *   npc_pavalak_reinforcements_summoner creature 61483
 *   spell_general_pavalak_bulwark      119476
 *   spell_pavalak_bombardment          119512
 *
 * The fight: Blade Rush and Tempest. At 65 and at 35 % he goes back to his camp and hides behind the Bulwark, sappers
 * drop explosives and soldiers come from the north until the shield is broken. A player can pick an explosive up and
 * throw it at him (override bar 1012).
 *
 * DC deltas vs LoA:
 *   * The Bulwark takes 22 % of his health (LoA: 6 million, the same share of the health he has there).
 *   * A sapper comes every two seconds (LoA: every second) and its explosive is summoned by the boss: 119376 has only
 *     its missile here. The explosive grows while it arms, because most of its visuals are not in this client.
 *   * The blow at the end of the charge (124317) is cast by script; the charge effect of 3.3.5a does not trigger it.
 *   * The Bulwark starts and ends in his own update, not inside the damage that caused it, and it starts where he
 *     stands when he cannot reach the camp.
 *   * He gives up when no living player is left within 110 yards of the camp (LoA: an area id).
 */

#include "MotionMaster.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "siege_of_niuzao_temple_dc.h"
#include <cmath>

namespace SiegeOfNiuzaoTemple::Pavalak
{
enum Texts
{
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    SAY_BULWARK                     = 2,
    SAY_SLAY                        = 3,
    SAY_DEATH                       = 4
};

enum Spells
{
    // General Pa'valak
    SPELL_BULWARK                   = 119476,
    SPELL_BOMBARDMENT               = 119512,
    SPELL_BOMBARDMENT_PERIODIC      = 119798,
    SPELL_TEMPEST                   = 119875,
    SPELL_BLADE_RUSH                = 124283,
    SPELL_BLADE_RUSH_HIT            = 124291,
    SPELL_BLADE_RUSH_DAMAGE         = 124290,
    SPELL_BLADE_RUSH_GROUND         = 124307,
    SPELL_BLADE_RUSH_CHARGE         = 124312,
    SPELL_BLADE_RUSH_CHARGE_DAMAGE  = 124317,

    // Siege Explosives
    SPELL_ARMING_YELLOW             = 88315,
    SPELL_ARMING_ORANGE             = 88316,
    SPELL_ARMING_RED                = 88317,
    SPELL_BOMB_ARMED                = 119702,
    SPELL_BOMB_DETONATE             = 119703,

    // Sik'thik Amber-Sapper
    SPELL_CARRYING_EXPLOSIVES       = 119698,
    SPELL_DROP_EXPLOSIVE            = 119376
};

enum Actions
{
    ACTION_BULWARK_BROKEN           = 1
};

enum Points
{
    POINT_CAMP                      = 1,
    POINT_DROP
};

Position const CampPos = { 1701.693f, 5242.439f, 123.9606f, 0.0f };
Position const FightCenter = { 1720.0f, 5235.0f, 124.0f, 0.0f };
Position const SapperPos = { 1837.33f, 5235.642f, 176.60643f, 2.62f };

float const FightRange = 110.0f;
float const SapperHeight = 143.65f;
int32 const BulwarkHealthPct = 22;

Position const ReinforcementPositions[] =
{
    { 1741.793f, 5338.747f, 136.2742f, 4.686225f },
    { 1727.012f, 5342.524f, 138.5872f, 4.686225f },
    { 1733.038f, 5332.926f, 136.088f,  4.686225f },
    { 1750.8f,   5332.092f, 134.8477f, 4.686225f }
};

// 61485 - General Pa'valak
struct boss_general_pavalak : public BossAI
{
    enum Events
    {
        EVENT_BLADE_RUSH            = 1,
        EVENT_BLADE_RUSH_CAST,
        EVENT_BLADE_RUSH_CHARGE,
        EVENT_BLADE_RUSH_END,
        EVENT_TEMPEST,
        EVENT_BULWARK,
        EVENT_WIPE_CHECK
    };

    enum Groups
    {
        GROUP_COMBAT                = 1
    };

    enum class BulwarkState : uint8
    {
        None,
        Wanted,                                 // his health has reached the mark
        Walking,
        Up,
        Broken
    };

    boss_general_pavalak(Creature* creature) : BossAI(creature, DATA_PAVALAK) { }

    void Reset() override
    {
        _bulwark = BulwarkState::None;
        _bulwarkCount = 0;
        _rushing = false;
        _rushTargetGUID.Clear();
        me->SetReactState(REACT_AGGRESSIVE);
        _Reset();
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_introDone && who->IsPlayer() && me->IsWithinDistInMap(who, 50.0f))
        {
            _introDone = true;
            DCPandaria::SayIfText(me, SAY_INTRO);
        }

        BossAI::MoveInLineOfSight(who);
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
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        RemoveBulwarkAuras();
        BossAI::EnterEvadeMode(why);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        DCPandaria::SayIfText(me, SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_BULWARK_BROKEN && _bulwark == BulwarkState::Up)
            _bulwark = BulwarkState::Broken;
    }

    // The Bulwark at 65 and at 35 %. A blow never carries him over such a mark.
    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*school*/) override
    {
        if (_bulwarkCount >= 2 || !me->IsInCombat())
            return;

        int32 const mark = _bulwarkCount ? 35 : 65;
        if (!me->HealthBelowPctDamaged(mark, damage))
            return;

        uint32 const markHealth = me->CountPctFromMaxHealth(mark);
        damage = me->GetHealth() > markHealth ? me->GetHealth() - markHealth : 0;
        if (_bulwark == BulwarkState::None)
        {
            ++_bulwarkCount;
            _bulwark = BulwarkState::Wanted;
        }
    }

    void JustSummoned(Creature* summon) override
    {
        // Only the soldiers join the fight.
        if (summon->GetEntry() == NPC_PAVALAK_SOLDIER)
            BossAI::JustSummoned(summon);
        else
            summons.Summon(summon);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_BLADE_RUSH_HIT || !_rushing || target->GetGUID() != _rushTargetGUID)
            return;

        target->CastSpell(target, SPELL_BLADE_RUSH_GROUND, true);
        target->CastSpell(target, SPELL_BLADE_RUSH_DAMAGE, true);
        events.RescheduleEvent(EVENT_BLADE_RUSH_CHARGE, 200ms, GROUP_COMBAT);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
        {
            BossAI::MovementInform(type, id);
            return;
        }

        if (id == EVENT_CHARGE && _rushing)
        {
            DoCastSelf(SPELL_BLADE_RUSH_CHARGE_DAMAGE, true);
            events.RescheduleEvent(EVENT_BLADE_RUSH_END, 1s, GROUP_COMBAT);
        }
        else if (id == POINT_CAMP && _bulwark == BulwarkState::Walking)
            events.RescheduleEvent(EVENT_BULWARK, 200ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_bulwark == BulwarkState::Wanted)
            WalkToCamp();
        else if (_bulwark == BulwarkState::Broken)
            LeaveBulwark();

        events.Update(diff);

        // Behind the Bulwark he channels all the time; the check for a wipe must not wait for it.
        if (me->HasUnitState(UNIT_STATE_CASTING) && _bulwark != BulwarkState::Up)
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BLADE_RUSH:
                    StartBladeRush();
                    events.ScheduleEvent(EVENT_BLADE_RUSH, 30s, GROUP_COMBAT);
                    break;
                case EVENT_BLADE_RUSH_CAST:
                    if (Creature* rushTarget = ObjectAccessor::GetCreature(*me, _rushTargetGUID))
                        DoCast(rushTarget, SPELL_BLADE_RUSH);
                    break;
                case EVENT_BLADE_RUSH_CHARGE:
                    if (Creature* rushTarget = ObjectAccessor::GetCreature(*me, _rushTargetGUID))
                    {
                        DCPandariaNZT::FaceNow(me, rushTarget);
                        DoCast(rushTarget, SPELL_BLADE_RUSH_CHARGE, true);
                    }
                    break;
                case EVENT_BLADE_RUSH_END:
                    EndBladeRush();
                    me->SetReactState(REACT_AGGRESSIVE);
                    break;
                case EVENT_TEMPEST:
                    DoCastSelf(SPELL_TEMPEST);
                    events.ScheduleEvent(EVENT_TEMPEST, 20s, GROUP_COMBAT);
                    break;
                case EVENT_BULWARK:
                    RaiseBulwark();
                    break;
                case EVENT_WIPE_CHECK:
                    if (DCPandariaNZT::IsWipe(me->GetMap(), FightCenter, FightRange))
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
        events.ScheduleEvent(EVENT_BLADE_RUSH, 10s, GROUP_COMBAT);
        events.ScheduleEvent(EVENT_TEMPEST, 15s, GROUP_COMBAT);
    }

    void StartBladeRush()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, [this](Unit const* unit)
        {
            return unit->IsPlayer() && unit->IsAlive() && !me->IsWithinDist2d(unit, 6.0f)
                && me->IsWithinDist2d(unit, 50.0f);
        });
        if (!target)
            target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true);
        if (!target)
            return;

        Creature* rushTarget = me->SummonCreature(NPC_BLADE_RUSH_STALKER, target->GetPosition(),
            TEMPSUMMON_TIMED_DESPAWN, 10 * IN_MILLISECONDS);
        if (!rushTarget)
            return;

        _rushing = true;
        _rushTargetGUID = rushTarget->GetGUID();

        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->StopMoving();
        DCPandariaNZT::FaceNow(me, rushTarget);

        // Nothing else before he is back in the fight. The end is set here in case the blade or the charge fails.
        events.DelayEvents(8s, GROUP_COMBAT);
        events.ScheduleEvent(EVENT_BLADE_RUSH_CAST, 500ms, GROUP_COMBAT);
        events.ScheduleEvent(EVENT_BLADE_RUSH_END, 7s, GROUP_COMBAT);
    }

    void EndBladeRush()
    {
        _rushing = false;
        if (Creature* rushTarget = ObjectAccessor::GetCreature(*me, _rushTargetGUID))
            rushTarget->DespawnOrUnsummon();
        _rushTargetGUID.Clear();
    }

    void WalkToCamp()
    {
        _bulwark = BulwarkState::Walking;
        events.CancelEventGroup(GROUP_COMBAT);
        EndBladeRush();
        me->InterruptNonMeleeSpells(true);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(POINT_CAMP, CampPos);
        events.ScheduleEvent(EVENT_BULWARK, 12s);
    }

    void RaiseBulwark()
    {
        if (_bulwark != BulwarkState::Walking)
            return;

        _bulwark = BulwarkState::Up;
        me->StopMoving();
        DCPandaria::SayIfText(me, SAY_BULWARK);

        DoCastSelf(SPELL_BULWARK);
        if (!me->HasAura(SPELL_BULWARK))
            me->AddAura(SPELL_BULWARK, me);
        if (!me->HasAura(SPELL_BULWARK))
        {
            _bulwark = BulwarkState::Broken;
            return;
        }

        DoCastSelf(SPELL_BOMBARDMENT, true);
        DoCastSelf(SPELL_BOMBARDMENT_PERIODIC, true);

        for (Position const& pos : ReinforcementPositions)
            me->SummonCreature(NPC_REINFORCEMENTS_SUMMONER, pos);
    }

    void LeaveBulwark()
    {
        _bulwark = BulwarkState::None;
        events.CancelEvent(EVENT_BULWARK);
        me->InterruptNonMeleeSpells(true);
        RemoveBulwarkAuras();
        summons.DespawnEntry(NPC_REINFORCEMENTS_SUMMONER);
        me->SetReactState(REACT_AGGRESSIVE);
        ScheduleCombat();
    }

    void RemoveBulwarkAuras()
    {
        me->RemoveAurasDueToSpell(SPELL_BOMBARDMENT_PERIODIC);
        me->RemoveAurasDueToSpell(SPELL_BOMBARDMENT);
        me->RemoveAurasDueToSpell(SPELL_BULWARK);
    }

    BulwarkState _bulwark = BulwarkState::None;
    ObjectGuid _rushTargetGUID;
    uint32 _bulwarkCount = 0;
    bool _rushing = false;
    bool _introDone = false;
};

// 61452 - a Siege Explosive: can be picked up for five seconds, goes off after nine.
struct npc_pavalak_siege_explosive : public ScriptedAI
{
    enum Events
    {
        EVENT_YELLOW                = 1,
        EVENT_ORANGE,
        EVENT_RED,
        EVENT_ARMED,
        EVENT_DETONATE
    };

    npc_pavalak_siege_explosive(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        events.ScheduleEvent(EVENT_YELLOW, 1s);
        events.ScheduleEvent(EVENT_ORANGE, 2s);
        events.ScheduleEvent(EVENT_RED, 3s);
        events.ScheduleEvent(EVENT_ARMED, 5s);
        events.ScheduleEvent(EVENT_DETONATE, 9s);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*school*/) override
    {
        damage = 0;
    }

    void OnSpellClick(Unit* /*clicker*/, bool& /*result*/) override
    {
        events.Reset();
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        me->DespawnOrUnsummon(100ms);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_YELLOW:
                    DoCastSelf(SPELL_ARMING_YELLOW, true);
                    Grow();
                    break;
                case EVENT_ORANGE:
                    DoCastSelf(SPELL_ARMING_ORANGE, true);
                    Grow();
                    break;
                case EVENT_RED:
                    DoCastSelf(SPELL_ARMING_RED, true);
                    Grow();
                    break;
                case EVENT_ARMED:
                    me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
                    me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                    DoCastSelf(SPELL_BOMB_ARMED, true);
                    Grow();
                    break;
                case EVENT_DETONATE:
                    DoCastSelf(SPELL_BOMB_DETONATE, true);
                    me->DespawnOrUnsummon(500ms);
                    break;
                default:
                    break;
            }
        }
    }

private:
    void Grow()
    {
        me->SetObjectScale(me->GetObjectScale() * 1.15f);
    }
};

// 61484 - a Sik'thik Amber-Sapper flies over the camp and drops one explosive.
struct npc_pavalak_amber_sapper : public ScriptedAI
{
    enum Events
    {
        EVENT_EXPLOSIVE_LANDS       = 1,
        EVENT_FLY_HOME
    };

    npc_pavalak_amber_sapper(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        DoCastSelf(SPELL_CARRYING_EXPLOSIVES, true);

        float const angle = frand(0.0f, 2.0f * float(M_PI));
        float const distance = frand(5.0f, 35.0f);
        Position const drop = { summoner->GetPositionX() + distance * std::cos(angle),
            summoner->GetPositionY() + distance * std::sin(angle), SapperHeight, 0.0f };
        me->GetMotionMaster()->MovePoint(POINT_DROP, drop, FORCED_MOVEMENT_NONE, 18.0f, false);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_DROP)
            return;

        _ground.Relocate(me->GetPositionX(), me->GetPositionY(), GetGroundZ(), me->GetOrientation());
        me->CastSpell(_ground.GetPositionX(), _ground.GetPositionY(), _ground.GetPositionZ(), SPELL_DROP_EXPLOSIVE,
            true);
        me->RemoveAurasDueToSpell(SPELL_CARRYING_EXPLOSIVES);
        events.ScheduleEvent(EVENT_EXPLOSIVE_LANDS, 1s);
        events.ScheduleEvent(EVENT_FLY_HOME, 2s);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_EXPLOSIVE_LANDS:
                    // It belongs to the boss, so that it goes with him.
                    if (Creature* pavalak = _instance->GetCreature(DATA_PAVALAK))
                        if (pavalak->IsAlive() && pavalak->IsInCombat())
                            pavalak->SummonCreature(NPC_SIEGE_EXPLOSIVE, _ground, TEMPSUMMON_TIMED_DESPAWN,
                                15 * IN_MILLISECONDS);
                    break;
                case EVENT_FLY_HOME:
                    me->GetMotionMaster()->MovePoint(0, SapperPos, FORCED_MOVEMENT_NONE, 18.0f, false);
                    me->DespawnOrUnsummon(6s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    float GetGroundZ() const
    {
        // Without height data, or over a roof or a pit: the height of the camp.
        float const ground = me->GetMapHeight(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
        return ground > 115.0f && ground < 135.0f ? ground : CampPos.GetPositionZ();
    }

    InstanceScript* _instance;
    Position _ground;
};

// 61483 - every 15 seconds (119781) a soldier. He belongs to the boss.
struct npc_pavalak_reinforcements_summoner : public ScriptedAI
{
    npc_pavalak_reinforcements_summoner(Creature* creature) : ScriptedAI(creature),
        _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }

    void JustSummoned(Creature* summon) override
    {
        Creature* pavalak = _instance->GetCreature(DATA_PAVALAK);
        if (pavalak && pavalak->IsAlive() && pavalak->IsInCombat())
            pavalak->AI()->JustSummoned(summon);
        else
            summon->DespawnOrUnsummon(1ms);
    }

private:
    InstanceScript* _instance;
};

// 119476 - Bulwark
class spell_general_pavalak_bulwark : public AuraScript
{
    PrepareAuraScript(spell_general_pavalak_bulwark);

    void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& canBeRecalculated)
    {
        canBeRecalculated = false;
        if (Unit* owner = GetUnitOwner())
            amount = int32(owner->CountPctFromMaxHealth(BulwarkHealthPct));
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        DCPandariaNZT::SendAction(GetTarget()->ToCreature(), ACTION_BULWARK_BROKEN);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_general_pavalak_bulwark::CalculateAmount, EFFECT_0,
            SPELL_AURA_SCHOOL_ABSORB);
        AfterEffectRemove += AuraEffectRemoveFn(spell_general_pavalak_bulwark::HandleRemove, EFFECT_0,
            SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL);
    }
};

// 119512 - Bombardment: 20 seconds long the sappers come. The aura is a plain dummy, the script gives it its ticks.
class spell_pavalak_bombardment : public AuraScript
{
    PrepareAuraScript(spell_pavalak_bombardment);

    void CalcPeriodic(AuraEffect const* /*aurEff*/, bool& isPeriodic, int32& amplitude)
    {
        isPeriodic = true;
        amplitude = 2 * IN_MILLISECONDS;
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();

        float const angle = frand(0.0f, 2.0f * float(M_PI));
        float const distance = frand(5.0f, 30.0f);
        Position const pos = { SapperPos.GetPositionX() + distance * std::cos(angle),
            SapperPos.GetPositionY() + distance * std::sin(angle), SapperPos.GetPositionZ(),
            SapperPos.GetOrientation() };
        GetTarget()->SummonCreature(NPC_AMBER_SAPPER, pos, TEMPSUMMON_TIMED_DESPAWN, 40 * IN_MILLISECONDS);
    }

    void Register() override
    {
        DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(spell_pavalak_bombardment::CalcPeriodic, EFFECT_0,
            SPELL_AURA_DUMMY);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_pavalak_bombardment::HandlePeriodic, EFFECT_0,
            SPELL_AURA_DUMMY);
    }
};
}

void AddSC_boss_general_pavalak_dc()
{
    using namespace SiegeOfNiuzaoTemple;
    using namespace SiegeOfNiuzaoTemple::Pavalak;
    RegisterNZTCreatureAI(boss_general_pavalak);
    RegisterNZTCreatureAI(npc_pavalak_siege_explosive);
    RegisterNZTCreatureAI(npc_pavalak_amber_sapper);
    RegisterNZTCreatureAI(npc_pavalak_reinforcements_summoner);
    RegisterSpellScript(spell_general_pavalak_bulwark);
    RegisterSpellScript(spell_pavalak_bombardment);
}
