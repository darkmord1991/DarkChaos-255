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
 * Shado-Pan Monastery (map 959): Gu Cloudstrike and his Azure Serpent.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/ShadopanMonastery/boss_gu_cloudstrike.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_gu_cloudstrike                creature 56747
 *   npc_azure_serpent                  creature 56754
 *   npc_spm_static_field               creature 56803
 *   at_gu_intro                        areatrigger 7656
 *   spell_kill_guardians               114927
 *   spell_spm_invoke_lightning_nova    107202
 *   spell_spm_arc_lightning            111205
 *   spell_spm_magnetic_shroud          107140
 *   spell_spm_charging_soul            110945
 *   spell_spm_static_field             106941
 *   spell_spm_players_only             111129, 118918
 *
 * The fight: Gu alone with Invoke Lightning while the serpent circles above and drops Static Fields; at 50 % Gu
 * shields himself on his spot and the serpent lands and fights; when it dies, Gu comes back with an Arc Lightning
 * that strikes faster the lower he gets.
 *
 * DC deltas vs LoA:
 *   * Gu stays in combat through the shield phase (LoA took him out and put him back in): AC resets the encounter
 *     when a boss leaves combat. A single hit cannot kill him before the serpent had its turn, and the serpent is
 *     there even if he falls to 50 % in the four seconds before he calls it.
 *   * The unit that cannot be hurt (the flying serpent, the shielded Gu) is also not attackable, so bots turn to
 *     the other one. 110945's immunity comes from its own aura effect; the script no longer adds school immunities.
 *   * The serpent casts its Static Fields itself; LoA sent the order through Gu.
 *   * Invoke Lightning: the lost trigger of 123489 (a nova of 107202 around the target that hits its neighbours) is
 *     cast by the boss script.
 *   * Arc Lightning: the time to the next strike follows Gu's health as in LoA (percent x 100 ms), but never below
 *     one second. LoA reached ten strikes a second at 1 %.
 *   * Magnetic Shroud: the heal absorb and the heal of its overload are 12,640, MoP's 50,000 with the factor of the
 *     dungeon's damage (0.2528).
 */

#include "AreaTriggerScript.h"
#include "MoveSplineInit.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "shadopan_monastery_dc.h"
#include <algorithm>

namespace ShadoPanMonastery::GuCloudstrike
{
enum Texts
{
    SAY_GU_AGGRO                    = 0,
    SAY_GU_CALL_SERPENT             = 1,
    SAY_GU_DEATH                    = 2,
    SAY_GU_SERPENT_HALF             = 3,
    SAY_GU_SERPENT_LOW              = 4,
    SAY_GU_INTRO_1                  = 5,
    SAY_GU_INTRO_2                  = 6,
    SAY_GU_PHASE_2                  = 7,
    SAY_GU_SLAY                     = 8,
    EMOTE_GU_PHASE_3                = 9,
    EMOTE_GU_SERPENT                = 10,

    EMOTE_SERPENT_PHASE_2           = 1,
    EMOTE_SERPENT_SHROUD            = 2
};

enum Spells
{
    // Gu
    SPELL_KILL_GUARDIANS            = 114927,
    SPELL_INVOKE_LIGHTNING          = 106984,
    SPELL_INVOKE_LIGHTNING_NOVA     = 107202,
    SPELL_CHARGING_SOUL             = 110945,
    SPELL_OVERCHARGED_SOUL          = 110852,
    SPELL_ARC_LIGHTNING             = 111205,
    SPELL_OVERCHARGED               = 111007,

    // Azure Serpent
    SPELL_LIGHTNING_SHIELDED        = 123496,
    SPELL_STATIC_FIELD              = 106923,
    SPELL_LIGHTNING_BREATH          = 102573,
    SPELL_MAGNETIC_SHROUD           = 107140,
    SPELL_MAGNETIC_SHROUD_OVERLOAD  = 107174,

    // Static Field Stalker
    SPELL_STATIC_FIELD_AREA         = 106941,
    SPELL_STATIC_FIELD_VISUAL       = 106945
};

enum Events
{
    EVENT_INVOKE_LIGHTNING          = 1,
    EVENT_CALL_SERPENT,
    EVENT_OVERCHARGED_SOUL,

    EVENT_FLY_PATH,
    EVENT_STATIC_FIELD,
    EVENT_SERPENT_LANDED,
    EVENT_LIGHTNING_BREATH,
    EVENT_MAGNETIC_SHROUD,

    EVENT_CHECK_FIGHT
};

enum Phases
{
    PHASE_GU                        = 1,
    PHASE_SERPENT                   = 2,
    PHASE_OVERCHARGED               = 3
};

enum Points
{
    POINT_GU_SOUL                   = 1
};

float const GuSoulSpeed = 30.0f;
float const SerpentPathSpeed = 32.0f;
float const SerpentLandSpeed = 13.0f;
float const StaticFieldRange = 100.0f;
float const InvokeLightningNovaRange = 8.0f;
int32 const ArcLightningMinPeriod = 1000;
int32 const ArcLightningPeriodPerHealthPct = 100;
int32 const MagneticShroudAmount = 12640;

Position const GuSoulPos = { 3722.58f, 2674.10f, 768.042f, 3.61f };
Position const SerpentSpawnPos = { 3829.19f, 2927.29f, 705.71f, 0.0f };
Position const SerpentLandPos = { 3736.37f, 2680.89f, 768.60f, 0.0f };

std::array<Position, 3> const SerpentPath =
{{
    { 3835.01f, 2906.63f, 753.33f, 0.0f },
    { 3850.37f, 2738.14f, 814.84f, 0.0f },
    { 3758.79f, 2692.08f, 778.60f, 0.0f }
}};

struct boss_gu_cloudstrike : public BossAI
{
    boss_gu_cloudstrike(Creature* creature) : BossAI(creature, DATA_GU_CLOUDSTRIKE) { }

    void Reset() override
    {
        _Reset();
        _phase = PHASE_GU;
        me->SetRegeneratingHealth(true);
        me->SetReactState(REACT_AGGRESSIVE);
        me->RemoveAurasDueToSpell(SPELL_CHARGING_SOUL);
        me->RemoveAurasDueToSpell(SPELL_OVERCHARGED_SOUL);
        me->RemoveAurasDueToSpell(SPELL_OVERCHARGED);
        me->RemoveAurasDueToSpell(SPELL_ARC_LIGHTNING);
    }

    void JustEngagedWith(Unit* who) override
    {
        DCPandariaSPM::GatherBots(me->GetMap(), me->GetHomePosition(), 56.0f, 15.0f);
        _JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_GU_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_CALL_SERPENT, 4s);
        events.ScheduleEvent(EVENT_INVOKE_LIGHTNING, 5s, 10s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    // The serpent waits for its landing: unlike BossAI, do not pull it into the fight.
    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SAY_GU_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        DCPandaria::SayIfText(me, SAY_GU_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        // The nova is centred on the unit that casts it, and it does not hurt that unit.
        if (spellInfo->Id == SPELL_INVOKE_LIGHTNING && target->IsPlayer() && target->IsAlive())
            target->CastSpell(target, SPELL_INVOKE_LIGHTNING_NOVA, TRIGGERED_FULL_MASK, nullptr, nullptr,
                me->GetGUID());
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damagetype,
        SpellSchoolMask damageSchoolMask) override
    {
        BossAI::DamageTaken(attacker, damage, damagetype, damageSchoolMask);

        if (_phase == PHASE_SERPENT)
        {
            damage = 0;
            return;
        }

        if (_phase == PHASE_GU && me->HealthBelowPctDamaged(50, damage))
        {
            if (damage >= me->GetHealth())
                damage = me->GetHealth() - 1;

            StartSerpentPhase();
        }
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_GU_INTRO:
                if (_introDone || me->IsInCombat() || !me->IsAlive())
                    break;

                _introDone = true;
                DCPandaria::SayIfText(me, SAY_GU_INTRO_1);
                DCPandaria::SayIfText(me, SAY_GU_INTRO_2, nullptr, 6400ms);
                DoCastSelf(SPELL_KILL_GUARDIANS);
                break;
            case ACTION_GU_SERPENT_HALF:
                DCPandaria::SayIfText(me, SAY_GU_SERPENT_HALF);
                break;
            case ACTION_GU_SERPENT_LOW:
                DCPandaria::SayIfText(me, SAY_GU_SERPENT_LOW);
                break;
            case ACTION_GU_SERPENT_DEAD:
                StartOverchargedPhase();
                break;
            default:
                break;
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
                case EVENT_CALL_SERPENT:
                    DCPandaria::SayIfText(me, EMOTE_GU_SERPENT);
                    DCPandaria::SayIfText(me, SAY_GU_CALL_SERPENT);
                    CallSerpent();
                    break;
                case EVENT_INVOKE_LIGHTNING:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                        DoCast(target, SPELL_INVOKE_LIGHTNING);
                    events.Repeat(5s, 10s);
                    break;
                case EVENT_OVERCHARGED_SOUL:
                    DCPandaria::SayIfText(me, SAY_GU_PHASE_2);
                    DoCastSelf(SPELL_OVERCHARGED_SOUL, true);
                    DoCastSelf(SPELL_CHARGING_SOUL, true);
                    DCPandariaSPM::SendAction(instance, DATA_AZURE_SERPENT, ACTION_SERPENT_PHASE_2);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (_phase != PHASE_SERPENT)
            DoMeleeAttackIfReady();
    }

private:
    void CallSerpent()
    {
        if (!instance->GetCreature(DATA_AZURE_SERPENT))
            me->SummonCreature(NPC_AZURE_SERPENT, SerpentSpawnPos);
    }

    void StartSerpentPhase()
    {
        _phase = PHASE_SERPENT;
        events.Reset();
        CallSerpent();

        me->InterruptNonMeleeSpells(false);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->SetRegeneratingHealth(false);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->GetMotionMaster()->MoveCharge(GuSoulPos.GetPositionX(), GuSoulPos.GetPositionY(),
            GuSoulPos.GetPositionZ(), GuSoulSpeed, POINT_GU_SOUL);
        events.ScheduleEvent(EVENT_OVERCHARGED_SOUL, 2s);
    }

    void StartOverchargedPhase()
    {
        if (_phase != PHASE_SERPENT || !me->IsAlive())
            return;

        _phase = PHASE_OVERCHARGED;
        events.Reset();
        DCPandaria::SayIfText(me, EMOTE_GU_PHASE_3);
        me->RemoveAurasDueToSpell(SPELL_CHARGING_SOUL);
        me->RemoveAurasDueToSpell(SPELL_OVERCHARGED_SOUL);
        me->SetReactState(REACT_AGGRESSIVE);
        DoCastSelf(SPELL_OVERCHARGED, true);
        DoCastSelf(SPELL_ARC_LIGHTNING, true);
    }

    uint8 _phase = PHASE_GU;
    bool _introDone = false;
};

struct npc_azure_serpent : public ScriptedAI
{
    npc_azure_serpent(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void InitializeAI() override
    {
        // Its way starts 250 yards from the players, out of the reach of their updates.
        me->setActive(true);
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        DoCastSelf(SPELL_LIGHTNING_SHIELDED, true);
        events.ScheduleEvent(EVENT_FLY_PATH, 100ms);
    }

    // It fights from its landing place.
    void AttackStart(Unit* target) override
    {
        AttackStartNoMove(target);
    }

    // It has no home to go back to: it leaves with Gu, or goes on while he fights.
    void EnterEvadeMode(EvadeReason why) override
    {
        if (_instance && _instance->GetBossState(DATA_GU_CLOUDSTRIKE) == IN_PROGRESS &&
            !DCPandariaSPM::IsWipe(me->GetMap()))
        {
            DoZoneInCombat();
            return;
        }

        ScriptedAI::EnterEvadeMode(why);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damagetype,
        SpellSchoolMask damageSchoolMask) override
    {
        ScriptedAI::DamageTaken(attacker, damage, damagetype, damageSchoolMask);

        if (!_halfHealth && me->HealthBelowPctDamaged(50, damage))
        {
            _halfHealth = true;
            DCPandariaSPM::SendAction(_instance, DATA_GU_CLOUDSTRIKE, ACTION_GU_SERPENT_HALF);
        }

        if (!_lowHealth && me->HealthBelowPctDamaged(15, damage))
        {
            _lowHealth = true;
            DCPandariaSPM::SendAction(_instance, DATA_GU_CLOUDSTRIKE, ACTION_GU_SERPENT_LOW);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        DCPandariaSPM::SendAction(_instance, DATA_GU_CLOUDSTRIKE, ACTION_GU_SERPENT_DEAD);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_SERPENT_PHASE_2 || _landing)
            return;

        _landing = true;
        events.Reset();
        me->InterruptNonMeleeSpells(false);
        DCPandaria::SayIfText(me, EMOTE_SERPENT_PHASE_2);

        Movement::MoveSplineInit init(me);
        init.MoveTo(SerpentLandPos.GetPositionX(), SerpentLandPos.GetPositionY(), SerpentLandPos.GetPositionZ(),
            false);
        init.SetFly();
        init.SetVelocity(SerpentLandSpeed);
        events.ScheduleEvent(EVENT_SERPENT_LANDED, Milliseconds(init.Launch()));
    }

    void UpdateAI(uint32 diff) override
    {
        if (_landed && !UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_FLY_PATH:
                    events.ScheduleEvent(EVENT_STATIC_FIELD, Milliseconds(FlyPath()) + 5s);
                    break;
                case EVENT_STATIC_FIELD:
                    if (Player* target = SelectTargetFromPlayerList(StaticFieldRange))
                        DoCast(target, SPELL_STATIC_FIELD);
                    events.Repeat(13s, 16s);
                    break;
                case EVENT_SERPENT_LANDED:
                    StartFight();
                    break;
                case EVENT_MAGNETIC_SHROUD:
                    DCPandaria::SayIfText(me, EMOTE_SERPENT_SHROUD);
                    DoCastSelf(SPELL_MAGNETIC_SHROUD, true);
                    events.Repeat(12s, 16s);
                    break;
                case EVENT_LIGHTNING_BREATH:
                    if (Unit* victim = me->GetVictim())
                        DCPandariaSPM::FaceNow(me, victim);
                    DoCastSelf(SPELL_LIGHTNING_BREATH, true);
                    events.Repeat(8s, 12s);
                    break;
                default:
                    break;
            }
        }

        if (_landed)
            DoMeleeAttackIfReady();
    }

private:
    // Up from the valley and over the terrace; returns the duration of the flight.
    int32 FlyPath()
    {
        Movement::MoveSplineInit init(me);
        init.Path().push_back(G3D::Vector3(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ()));
        for (Position const& point : SerpentPath)
            init.Path().push_back(G3D::Vector3(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ()));

        init.SetSmooth();
        init.SetFly();
        init.SetVelocity(SerpentPathSpeed);
        return init.Launch();
    }

    void StartFight()
    {
        _landed = true;
        me->SetCanFly(false);
        me->SetDisableGravity(false);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->RemoveAurasDueToSpell(SPELL_LIGHTNING_SHIELDED);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
        events.ScheduleEvent(EVENT_MAGNETIC_SHROUD, 8s, 12s);
        events.ScheduleEvent(EVENT_LIGHTNING_BREATH, 2500ms, 7500ms);
    }

    InstanceScript* _instance;
    bool _landing = false;
    bool _landed = false;
    bool _halfHealth = false;
    bool _lowHealth = false;
};

// 56803 - the charged ground a Static Field leaves behind. It goes with the fight or after 65 seconds.
struct npc_spm_static_field : public ScriptedAI
{
    npc_spm_static_field(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        DoCastSelf(SPELL_STATIC_FIELD_AREA, true);
        me->DespawnOrUnsummon(65s);
        events.ScheduleEvent(EVENT_CHECK_FIGHT, 1s);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (events.ExecuteEvent() != EVENT_CHECK_FIGHT)
            return;

        if (_instance && _instance->GetBossState(DATA_GU_CLOUDSTRIKE) == IN_PROGRESS)
            events.Repeat(1s);
        else
            me->DespawnOrUnsummon();
    }

private:
    InstanceScript* _instance;
};

// 7656 - the terrace: Gu clears it of his guardians for the visitors.
class at_gu_intro : public AreaTriggerScript
{
public:
    at_gu_intro() : AreaTriggerScript("at_gu_intro") { }

    bool OnTrigger(Player* player, AreaTrigger const* /*trigger*/) override
    {
        DCPandariaSPM::SendAction(player->GetInstanceScript(), DATA_GU_CLOUDSTRIKE, ACTION_GU_INTRO);
        return false;
    }
};

// 114927 - Lightning Purge: only the Shado-Pan Guardians, and it kills them.
class spell_kill_guardians : public SpellScript
{
    PrepareSpellScript(spell_kill_guardians);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            return target->GetEntry() != NPC_SHADO_PAN_GUARDIAN;
        });
    }

    void HandleKill(SpellEffIndex /*effIndex*/)
    {
        Creature* guardian = GetHitCreature();
        if (!guardian || !guardian->IsAlive())
            return;

        guardian->KillSelf();
        guardian->DespawnOrUnsummon(2s);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_kill_guardians::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENTRY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_kill_guardians::FilterTargets, EFFECT_1,
            TARGET_UNIT_SRC_AREA_ENTRY);
        OnEffectHitTarget += SpellEffectFn(spell_kill_guardians::HandleKill, EFFECT_1, SPELL_EFFECT_APPLY_AURA);
    }
};

// 107202 - Invoke Lightning: cast by the player Gu has struck, for the players beside that player.
class spell_spm_invoke_lightning_nova : public SpellScript
{
    PrepareSpellScript(spell_spm_invoke_lightning_nova);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject const* target)
        {
            return !target->IsPlayer() || target == caster ||
                !caster->IsWithinDistInMap(target, InvokeLightningNovaRange);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_spm_invoke_lightning_nova::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// 111205 - Arc Lightning: the lower Gu's health, the sooner the next strike.
class spell_spm_arc_lightning : public AuraScript
{
    PrepareAuraScript(spell_spm_arc_lightning);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        int32 const period = int32(GetTarget()->GetHealthPct()) * ArcLightningPeriodPerHealthPct;
        if (AuraEffect* effect = GetEffect(EFFECT_0))
            effect->SetPeriodicTimer(std::max(period, ArcLightningMinPeriod));
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_spm_arc_lightning::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 107140 - Magnetic Shroud: swallows healing; when it is full, the shroud heals everybody around.
class spell_spm_magnetic_shroud : public AuraScript
{
    PrepareAuraScript(spell_spm_magnetic_shroud);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGNETIC_SHROUD_OVERLOAD });
    }

    void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& canBeRecalculated)
    {
        amount = MagneticShroudAmount;
        canBeRecalculated = false;
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Player* target = GetTarget()->ToPlayer();
        if (!target || !target->IsAlive() || GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_ENEMY_SPELL)
            return;

        target->CastCustomSpell(SPELL_MAGNETIC_SHROUD_OVERLOAD, SPELLVALUE_BASE_POINT0, MagneticShroudAmount, target,
            true);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_spm_magnetic_shroud::CalculateAmount, EFFECT_0,
            SPELL_AURA_SCHOOL_HEAL_ABSORB);
        AfterEffectRemove += AuraEffectRemoveFn(spell_spm_magnetic_shroud::HandleRemove, EFFECT_0,
            SPELL_AURA_SCHOOL_HEAL_ABSORB, AURA_EFFECT_HANDLE_REAL);
    }
};

// 110945 - Charging Soul: immune through its own effects; not a target either while it lasts.
class spell_spm_charging_soul : public AuraScript
{
    PrepareAuraScript(spell_spm_charging_soul);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_spm_charging_soul::HandleApply, EFFECT_0,
            SPELL_AURA_SCHOOL_IMMUNITY, AURA_EFFECT_HANDLE_REAL);
        OnEffectRemove += AuraEffectRemoveFn(spell_spm_charging_soul::HandleRemove, EFFECT_0,
            SPELL_AURA_SCHOOL_IMMUNITY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 106941 - Static Field: the area shows itself from its first strike on.
class spell_spm_static_field : public AuraScript
{
    PrepareAuraScript(spell_spm_static_field);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_STATIC_FIELD_VISUAL });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* target = GetTarget();
        if (!target->HasAura(SPELL_STATIC_FIELD_VISUAL))
            target->CastSpell(target, SPELL_STATIC_FIELD_VISUAL, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_spm_static_field::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// Area spells of MoP whose target conditions name the players; 3.3.5 takes every unit around the caster.
class spell_spm_players_only : public SpellScript
{
    PrepareSpellScript(spell_spm_players_only);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            return !target->IsPlayer();
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_spm_players_only::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENTRY);
    }
};
}

void AddSC_boss_gu_cloudstrike_dc()
{
    using namespace ShadoPanMonastery;
    using namespace ShadoPanMonastery::GuCloudstrike;
    RegisterSPMCreatureAI(boss_gu_cloudstrike);
    RegisterSPMCreatureAI(npc_azure_serpent);
    RegisterSPMCreatureAI(npc_spm_static_field);
    new at_gu_intro();
    RegisterSpellScript(spell_kill_guardians);
    RegisterSpellScript(spell_spm_invoke_lightning_nova);
    RegisterSpellScript(spell_spm_arc_lightning);
    RegisterSpellScript(spell_spm_magnetic_shroud);
    RegisterSpellScript(spell_spm_charging_soul);
    RegisterSpellScript(spell_spm_static_field);
    RegisterSpellScript(spell_spm_players_only);
}
