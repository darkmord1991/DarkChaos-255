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
 * Halls of Valor (map 1477): Hyrja and her two defenders, Olmyr the Enlightened and Solsten.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/HallsofValor/boss_hyrja.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_hyrja_dc                      creature 95833
 *   npc_hov_hyrja_defender             creature 97202, 97219
 *   spell_hov_expel_light              spell 192048
 *   spell_hov_sanctify                 spell 192158
 *   spell_hov_eye_of_the_storm         spell 200682
 *
 * What a player has to do: beat Olmyr and Solsten first (they give up, they do not die), then pull Hyrja from one to
 * the other before the one beside her has made her too strong; stand close to her in the Eye of the Storm; walk between
 * the orbs of Sanctify; carry Expel Light away from the others. Bots: they are called to her for the Eye, and it spares
 * them within 25 yards; the rest costs them health, not the fight.
 *
 * DC deltas vs LegionCore:
 *   * The defenders are spawns of their own and not summons of hers, and who gave up is saved: after a wipe or a
 *     restart of the server nobody has to be beaten twice, and she comes down by herself.
 *   * The empowerment (a tenth more damage every four seconds beside the same defender) stops at five steps, because
 *     bots do not pull her from one to the other. Its aura (276) does nothing in 3.3.5; the damage is raised here.
 *   * The Eye of the Storm asks for the distance to the caster, not for Legion's area around a helper in the room.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "halls_of_valor_dc.h"
#include <unordered_set>

namespace HallsOfValor::Hyrja
{
enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_EXPEL_LIGHT                 = 1,
    SAY_DEATH                       = 2,

    // The defenders
    SAY_DEFENDER_AGGRO              = 0,
    SAY_DEFENDER_YIELD              = 1
};

enum Spells
{
    SPELL_ASCENDANCE                = 191475,
    SPELL_EXPEL_LIGHT               = 192048,
    SPELL_EXPEL_LIGHT_BLAST         = 192067,
    SPELL_SHIELD_OF_LIGHT           = 192018,
    SPELL_ARCING_BOLT               = 191976,
    SPELL_EYE_OF_THE_STORM          = 200901,   // every 1.5 seconds 200682
    SPELL_SANCTIFY                  = 192158,

    SPELL_EMPOWERED_THUNDER         = 192132,
    SPELL_EMPOWERED_HOLY            = 192133,

    // The defenders
    SPELL_SEARING_LIGHT             = 192288,
    SPELL_OLMYR_SPIRIT              = 191899,
    SPELL_SOLSTEN_SPIRIT            = 192147,
    SPELL_BEAM_THUNDER              = 192008,
    SPELL_BEAM_HOLY                 = 191924
};

enum Events
{
    EVENT_CHECK_ROOM                = 1,
    EVENT_EXPEL_LIGHT,
    EVENT_SHIELD_OF_LIGHT,
    EVENT_SPECIAL_ABILITY,
    EVENT_ARCING_BOLT,
    EVENT_EMPOWER,

    // Before the fight
    EVENT_ASCEND,
    EVENT_JUMP,
    EVENT_LANDED,

    // The defenders
    EVENT_SEARING_LIGHT
};

enum Points
{
    POINT_LANDING                   = 1,
    POINT_HOME                      = 1
};

Position const RoomCenter = { 3160.0f, 340.0f, 655.2f, 0.0f };
Position const BehindTheDoor = { 3183.0f, 358.0f, 655.5f, 3.93f };
Position const Landing = { 3149.01f, 324.14f, 655.25f, 0.78f };
float const RoomRange = 46.0f;
float const DefenderRange = 30.0f;              // so far a defender follows from his place
float const EyeRange = 8.0f;                    // the calm middle of the Eye of the Storm
float const EyeRangeBot = 25.0f;
uint8 const StepsAtMost = 5;
uint8 const ExpelJumps = 2;                     // heroic: goes over to two more players
uint8 const OrbsPerTick = 6;

// 95833
struct boss_hyrja_dc : public BossAI
{
    boss_hyrja_dc(Creature* creature) : BossAI(creature, DATA_HYRJA) { }

    // She waits on her perch until both defenders have given up.
    void InitializeAI() override
    {
        me->SetImmuneToAll(true);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        BossAI::InitializeAI();
        me->SetReactState(REACT_PASSIVE);
        DoAction(ACTION_DEFENDER_DONE);
    }

    void Reset() override
    {
        _Reset();
        EndBeams();
        me->RemoveAurasDueToSpell(SPELL_EMPOWERED_THUNDER);
        me->RemoveAurasDueToSpell(SPELL_EMPOWERED_HOLY);
        _expelled.clear();
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_EXPEL_LIGHT);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_DEFENDER_DONE && !_hasLanded && instance->GetData(DATA_ALL_DEFENDERS_DONE))
            _intro.RescheduleEvent(EVENT_ASCEND, 2s);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        PullBotsInside(me->GetMap(), RoomCenter, RoomRange, BehindTheDoor);
        events.ScheduleEvent(EVENT_CHECK_ROOM, 2s);
        events.ScheduleEvent(EVENT_EXPEL_LIGHT, 3s);
        events.ScheduleEvent(EVENT_EMPOWER, 4s);
        events.ScheduleEvent(EVENT_SHIELD_OF_LIGHT, 10s);
        events.ScheduleEvent(EVENT_ARCING_BOLT, 12s);
        events.ScheduleEvent(EVENT_SPECIAL_ABILITY, 20s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (!_hasLanded)
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        SayIfText(me, SAY_DEATH);
        EndBeams();
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_EXPEL_LIGHT);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _JustDied();
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_LANDING && !_hasLanded)
            _intro.RescheduleEvent(EVENT_LANDED, 500ms);
    }

    // What her empowerment adds. The Shield of Light belongs to neither of the two.
    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType damageType, SpellSchoolMask schoolMask) override
    {
        BossAI::DamageDealt(victim, damage, damageType, schoolMask);

        if (damageType != SPELL_DIRECT_DAMAGE)
            return;

        if (Spell const* spell = me->GetCurrentSpell(CURRENT_GENERIC_SPELL))
            if (spell->GetSpellInfo()->Id == SPELL_SHIELD_OF_LIGHT)
                return;

        uint32 const aura = (schoolMask & SPELL_SCHOOL_MASK_NATURE) ? SPELL_EMPOWERED_THUNDER : SPELL_EMPOWERED_HOLY;
        damage += CalculatePct(damage, 10 * me->GetAuraCount(aura));
    }

    void UpdateAI(uint32 diff) override
    {
        if (_hasLanded)
            BossAI::UpdateAI(diff);
        else
            UpdateIntro(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CHECK_ROOM:
                if (me->GetExactDist2d(&RoomCenter) > RoomRange)
                {
                    EnterEvadeMode(EVADE_REASON_BOUNDARY);
                    return;
                }
                events.Repeat(2s);
                break;
            case EVENT_EMPOWER:
                Empower();
                events.Repeat(4s);
                break;
            case EVENT_EXPEL_LIGHT:
                SayIfText(me, SAY_EXPEL_LIGHT);
                _expelled.clear();
                _expelJumps = IsHeroic() ? ExpelJumps : 0;
                Expel();
                events.Repeat(30s);
                break;
            case EVENT_SHIELD_OF_LIGHT:
                if (Unit* victim = me->GetVictim())
                    FaceNow(me, victim);
                DoCastVictim(SPELL_SHIELD_OF_LIGHT);
                events.Repeat(20s);
                break;
            case EVENT_ARCING_BOLT:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 80.0f, true))
                    DoCast(target, SPELL_ARCING_BOLT);
                events.Repeat(12s);
                break;
            case EVENT_SPECIAL_ABILITY:
                if (IsNearSolsten())
                {
                    CallBots();
                    DoCastSelf(SPELL_EYE_OF_THE_STORM);
                }
                else
                    DoCastSelf(SPELL_SANCTIFY);
                events.Repeat(30s);
                break;
            default:
                break;
        }
    }

    // Expel Light has run out on the target: it bursts there, and in heroic it goes over to another player.
    void ExpelLightEnds(Unit* target)
    {
        if (!me->IsInCombat())
            return;

        me->CastSpell(target, SPELL_EXPEL_LIGHT_BLAST, true);
        if (_expelJumps)
        {
            --_expelJumps;
            Expel();
        }
    }

private:
    void UpdateIntro(uint32 diff)
    {
        _intro.Update(diff);
        switch (_intro.ExecuteEvent())
        {
            case EVENT_ASCEND:
                DoCastSelf(SPELL_ASCENDANCE);
                _intro.ScheduleEvent(EVENT_JUMP, 3500ms);
                break;
            case EVENT_JUMP:
                me->GetMotionMaster()->MoveJump(Landing, 20.0f, 10.0f, POINT_LANDING);
                _intro.ScheduleEvent(EVENT_LANDED, 5s);         // if the jump never tells of its end
                break;
            case EVENT_LANDED:
                _intro.Reset();
                _hasLanded = true;
                me->SetHomePosition(Landing);
                if (me->GetExactDist(&Landing) > 2.0f)
                    me->NearTeleportTo(Landing.GetPositionX(), Landing.GetPositionY(), Landing.GetPositionZ(),
                        Landing.GetOrientation());
                me->RemoveAurasDueToSpell(SPELL_ASCENDANCE);
                me->SetImmuneToAll(false);
                me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_AGGRESSIVE);
                break;
            default:
                break;
        }
    }

    bool IsNearSolsten() const
    {
        Creature const* olmyr = instance->GetCreature(DATA_OLMYR);
        Creature const* solsten = instance->GetCreature(DATA_SOLSTEN);
        return solsten && (!olmyr || me->GetExactDistSq(solsten) < me->GetExactDistSq(olmyr));
    }

    void Empower()
    {
        bool const isThunder = IsNearSolsten();
        uint32 const gained = isThunder ? SPELL_EMPOWERED_THUNDER : SPELL_EMPOWERED_HOLY;
        uint32 const lost = isThunder ? SPELL_EMPOWERED_HOLY : SPELL_EMPOWERED_THUNDER;

        if (IsHeroic())
        {
            if (Aura* aura = me->GetAura(lost))
                aura->ModStackAmount(-2);
        }
        else
            me->RemoveAurasDueToSpell(lost);

        if (me->GetAuraCount(gained) < StepsAtMost)
            DoCastSelf(gained, true);

        HoldBeam(instance->GetCreature(DATA_SOLSTEN), SPELL_BEAM_THUNDER, isThunder);
        HoldBeam(instance->GetCreature(DATA_OLMYR), SPELL_BEAM_HOLY, !isThunder);
    }

    void HoldBeam(Creature* defender, uint32 spellId, bool isOn)
    {
        if (!defender)
            return;

        bool const hasBeam = defender->GetCurrentSpell(CURRENT_CHANNELED_SPELL) != nullptr;
        if (isOn && !hasBeam)
            defender->CastSpell(me, spellId, false);
        else if (!isOn && hasBeam)
            defender->InterruptNonMeleeSpells(true);
    }

    void EndBeams()
    {
        HoldBeam(instance->GetCreature(DATA_SOLSTEN), SPELL_BEAM_THUNDER, false);
        HoldBeam(instance->GetCreature(DATA_OLMYR), SPELL_BEAM_HOLY, false);
    }

    void Expel()
    {
        std::vector<Player*> targets;
        for (Player* player : LivingPlayers(me->GetMap()))
            if (!_expelled.count(player->GetGUID()) && player->IsWithinDist2d(&RoomCenter, RoomRange))
                targets.push_back(player);

        if (targets.empty())
            return;

        Player* target = targets[urand(0, uint32(targets.size()) - 1)];
        _expelled.insert(target->GetGUID());
        me->CastSpell(target, SPELL_EXPEL_LIGHT, true);
    }

    // The bots come to her before the storm begins.
    void CallBots()
    {
        for (Player* player : LivingPlayers(me->GetMap()))
            if (IsBot(player) && player->IsWithinDist2d(&RoomCenter, RoomRange) && !player->IsWithinDist2d(me, EyeRange)
                && !player->HasUnitState(UNIT_STATE_NOT_MOVE | UNIT_STATE_LOST_CONTROL))
                player->GetMotionMaster()->MovePoint(0, me->GetNearPosition(5.0f, frand(0.0f, 6.28f)));
    }

    EventMap _intro;
    std::unordered_set<ObjectGuid> _expelled;
    uint8 _expelJumps = 0;
    bool _hasLanded = false;
};

// 97202 Olmyr the Enlightened, 97219 Solsten: they give up, become spirits and lend Hyrja their strength.
struct npc_hov_hyrja_defender : public ScriptedAI
{
    npc_hov_hyrja_defender(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()),
        _summons(creature)
    { }

    void InitializeAI() override
    {
        if (_instance && _instance->GetData(me->GetEntry()))
        {
            BecomeSpirit();
            return;
        }

        ScriptedAI::InitializeAI();
    }

    void Reset() override
    {
        _events.Reset();
        _summons.DespawnAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        SayIfText(me, SAY_DEFENDER_AGGRO);
        _events.ScheduleEvent(EVENT_CHECK_ROOM, 2s);
        if (me->GetEntry() == NPC_OLMYR)
            _events.ScheduleEvent(EVENT_SEARING_LIGHT, 5s);
        _events.ScheduleEvent(EVENT_SPECIAL_ABILITY, 15s);      // LegionCore: 30 seconds, then the fight is over
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (!_isSpirit)
            ScriptedAI::EnterEvadeMode(why);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (_isSpirit)
        {
            damage = 0;
            return;
        }

        if (damage < me->GetHealth())
            return;

        damage = 0;
        GiveUp();
    }

    void UpdateAI(uint32 diff) override
    {
        if (_isSpirit || !UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (_events.ExecuteEvent())
        {
            case EVENT_CHECK_ROOM:
                if (me->GetExactDist2d(me->GetHomePosition().GetPositionX(), me->GetHomePosition().GetPositionY())
                    > DefenderRange)
                {
                    EnterEvadeMode(EVADE_REASON_BOUNDARY);
                    return;
                }
                _events.Repeat(1s);
                break;
            case EVENT_SEARING_LIGHT:
                DoCastVictim(SPELL_SEARING_LIGHT);
                _events.Repeat(7s);
                break;
            case EVENT_SPECIAL_ABILITY:
                DoCastSelf(me->GetEntry() == NPC_OLMYR ? SPELL_SANCTIFY : SPELL_EYE_OF_THE_STORM);
                _events.Repeat(30s);
                break;
            default:
                break;
        }

        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

private:
    void GiveUp()
    {
        SayIfText(me, SAY_DEFENDER_YIELD);
        _events.Reset();
        _summons.DespawnAll();
        _isSpirit = true;
        YieldFight(me);
        BecomeSpirit();
        me->GetMotionMaster()->MovePoint(POINT_HOME, me->GetHomePosition());
        if (_instance)
            _instance->SetData(DATA_DEFENDER_DONE, me->GetEntry());
    }

    void BecomeSpirit()
    {
        _isSpirit = true;
        me->SetReactState(REACT_PASSIVE);
        me->SetIsCombatDisallowed(true);
        me->SetImmuneToAll(true);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetFullHealth();
        DoCastSelf(me->GetEntry() == NPC_OLMYR ? SPELL_OLMYR_SPIRIT : SPELL_SOLSTEN_SPIRIT, true);
    }

    InstanceScript* _instance;
    EventMap _events;
    SummonList _summons;
    bool _isSpirit = false;
};

// 192048 - Expel Light: bursts around its bearer when it runs out.
class spell_hov_expel_light : public AuraScript
{
    PrepareAuraScript(spell_hov_expel_light);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        if (Unit* caster = GetCaster())
            if (Creature* hyrja = caster->ToCreature())
                if (boss_hyrja_dc* ai = dynamic_cast<boss_hyrja_dc*>(hyrja->AI()))
                    ai->ExpelLightEnds(GetTarget());
    }

    void Register() override
    {
        OnEffectRemove += AuraEffectRemoveFn(spell_hov_expel_light::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 192158 - Sanctify: every second six orbs fly out in all directions.
class spell_hov_sanctify : public AuraScript
{
    PrepareAuraScript(spell_hov_sanctify);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* caster = GetCaster();
        if (!caster || !caster->IsCreature())
            return;

        float const first = frand(0.0f, float(M_PI) * 2.0f / OrbsPerTick);
        for (uint8 i = 0; i < OrbsPerTick; ++i)
            caster->SummonCreature(NPC_SANCTIFY_ORB, caster->GetPositionX(), caster->GetPositionY(),
                caster->GetPositionZ() + 1.0f, first + i * float(M_PI) * 2.0f / OrbsPerTick, TEMPSUMMON_TIMED_DESPAWN,
                12 * IN_MILLISECONDS);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_hov_sanctify::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 200682 - the Eye of the Storm strikes everybody who is not close to the caster.
class spell_hov_eye_of_the_storm : public SpellScript
{
    PrepareSpellScript(spell_hov_eye_of_the_storm);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject* target)
        {
            Unit const* unit = target->ToUnit();
            return !unit || caster->IsWithinDist2d(unit, IsBot(unit) ? EyeRangeBot : EyeRange);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_hov_eye_of_the_storm::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};
}

void AddSC_boss_hyrja_dc()
{
    using namespace HallsOfValor;
    using namespace HallsOfValor::Hyrja;

    RegisterHOVCreatureAI(boss_hyrja_dc);
    RegisterHOVCreatureAI(npc_hov_hyrja_defender);
    RegisterSpellScript(spell_hov_expel_light);
    RegisterSpellScript(spell_hov_sanctify);
    RegisterSpellScript(spell_hov_eye_of_the_storm);
}
