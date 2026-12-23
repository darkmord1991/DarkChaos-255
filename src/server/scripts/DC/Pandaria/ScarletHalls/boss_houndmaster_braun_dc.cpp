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
 * Scarlet Halls (map 1001): Houndmaster Braun and his hounds.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/EasternKingdoms/ScarletHalls/boss_houndmaster_braun.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_houndmaster_braun             creature 59303
 *   npc_obedient_hound                 creature 59309
 *   spell_sch_piercing_throw           114004
 *   spell_sch_piercing_throw_damage    114020
 *
 * The fight: he throws a blade through whoever stands in a line with his target and leaps at the nearest player. At
 * 90, 80, 70 and 60 % he calls a hound, at 50 % he falls into a rage. At 15 % the hounds turn on him: after some
 * seconds they eat him, and then they run off and tear the guards at the way out to pieces.
 *
 * DC deltas vs LoA:
 *   * At 15 % he stays a target but takes no more damage: the group keeps its fight instead of losing its target, and
 *     he dies by the script. The players get the kill, however large the blow was that brought him there.
 *   * The hounds that turn on him only play it: they follow him and bite the air.
 *   * The throw hits who stands within two yards of the line in front of him (LoA hit a wide cone and only put the
 *     bleeding on those in between).
 *   * The damage of the leap lands with him; LoA dealt it at the jump.
 */

#include "Containers.h"
#include "MotionMaster.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "scarlet_halls_dc.h"
#include <list>

namespace ScarletHalls::Braun
{
enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_TURN                        = 1,
    SAY_EATEN                       = 2,
    SAY_DEATH                       = 3,
    SAY_RAGE                        = 4
};

enum Spells
{
    SPELL_PIERCING_THROW            = 114004,
    SPELL_PIERCING_THROW_DAMAGE     = 114020,
    SPELL_DEATH_BLOSSOM             = 114242,
    SPELL_LEAP_VISUAL               = 108481,
    SPELL_BLOODY_RAGE               = 116140,
    SPELL_EATEN                     = 122916
};

enum Actions
{
    ACTION_HOUND_RESET              = 1,
    ACTION_HOUND_FIGHT,
    ACTION_HOUND_TURN,
    ACTION_HOUND_LEAVE
};

enum Points
{
    POINT_LEAP                      = 1,
    POINT_GUARDS                    = 2
};

Position const GuardsPos = { 1038.13f, 509.705f, 13.47f, 0.1f };
float const HoundRange = 100.0f;
float const LeapRange = 40.0f;
float const ThrowWidth = 2.0f;
uint8 const HoundsToCall = 4;

std::list<Creature*> Hounds(Creature* braun)
{
    std::list<Creature*> hounds;
    braun->GetCreatureListWithEntryInGrid(hounds, NPC_OBEDIENT_HOUND, HoundRange);
    return hounds;
}

// 59303 - Houndmaster Braun
struct boss_houndmaster_braun : public BossAI
{
    enum Events
    {
        EVENT_PIERCING_THROW        = 1,
        EVENT_DEATH_BLOSSOM,
        EVENT_EATEN,
        EVENT_DIE
    };

    boss_houndmaster_braun(Creature* creature) : BossAI(creature, DATA_BRAUN) { }

    void Reset() override
    {
        _Reset();
        _turned = false;
        _raging = false;
        _called = 0;
        me->SetReactState(REACT_AGGRESSIVE);

        for (Creature* hound : Hounds(me))
        {
            if (!hound->IsAlive())
                hound->Respawn(true);
            else
                DCPandariaSCH::SendAction(hound, ACTION_HOUND_RESET);
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_PIERCING_THROW, 7s);
        events.ScheduleEvent(EVENT_DEATH_BLOSSOM, 11s, 12s);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_turned)
        {
            damage = 0;
            return;
        }

        if (!_raging && me->HealthBelowPctDamaged(50, damage))
        {
            _raging = true;
            Talk(SAY_RAGE);
            DoCastSelf(SPELL_BLOODY_RAGE, true);
        }

        // One big hit must not skip the end: the way out hangs on it.
        if (me->HealthBelowPctDamaged(15, damage))
        {
            damage = 0;
            TurnHounds();
            return;
        }

        while (_called < HoundsToCall && me->HealthBelowPctDamaged(90 - _called * 10, damage))
        {
            ++_called;
            CallHound();
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_LEAP && !_turned)
            DoCastSelf(SPELL_DEATH_BLOSSOM, true);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        Talk(SAY_DEATH);
        for (Creature* hound : Hounds(me))
            DCPandariaSCH::SendAction(hound, ACTION_HOUND_LEAVE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_PIERCING_THROW:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                        DoCast(target, SPELL_PIERCING_THROW);
                    events.Repeat(7s);
                    break;
                case EVENT_DEATH_BLOSSOM:
                    if (Unit* target = SelectTarget(SelectTargetMethod::MinDistance, 0, LeapRange, true))
                    {
                        DoCastSelf(SPELL_LEAP_VISUAL, true);
                        me->GetMotionMaster()->MoveJump(target->GetPosition(), 20.0f, 10.0f, POINT_LEAP);
                    }
                    events.Repeat(11s, 12s);
                    break;
                case EVENT_EATEN:
                    Talk(SAY_EATEN);
                    DoCastSelf(SPELL_EATEN, true);
                    events.ScheduleEvent(EVENT_DIE, 7s);
                    break;
                case EVENT_DIE:
                    DCPandariaSCH::KillForPlayers(me);
                    return;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (!_turned)
            DoMeleeAttackIfReady();
    }

private:
    void CallHound()
    {
        std::list<Creature*> hounds = Hounds(me);
        hounds.remove_if([](Creature* hound)
        {
            return !hound->IsAlive() || !hound->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        });

        if (!hounds.empty())
            DCPandariaSCH::SendAction(Acore::Containers::SelectRandomContainerElement(hounds), ACTION_HOUND_FIGHT);
    }

    void TurnHounds()
    {
        _turned = true;
        Talk(SAY_TURN);
        events.Reset();
        events.ScheduleEvent(EVENT_EATEN, 5s);
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_BLOODY_RAGE);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        for (Creature* hound : Hounds(me))
            DCPandariaSCH::SendAction(hound, ACTION_HOUND_TURN);
    }

    bool _turned = false;
    bool _raging = false;
    uint8 _called = 0;
};

// 59309 - Obedient Hound
struct npc_obedient_hound : public ScriptedAI
{
    enum Events
    {
        EVENT_BITE                  = 1
    };

    npc_obedient_hound(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        _events.Reset();
        _fighting = false;
        me->RestoreFaction();
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_HOUND_RESET:
                if (_fighting || me->GetFaction() == FACTION_FRIENDLY)
                    EnterEvadeMode(EVADE_REASON_OTHER);
                break;
            case ACTION_HOUND_FIGHT:
                _fighting = true;
                me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_AGGRESSIVE);
                DoZoneInCombat();
                if (Player* player = DCPandariaSCH::NearestPlayer(me, HoundRange))
                    AttackStart(player);
                break;
            case ACTION_HOUND_TURN:
                _fighting = false;
                me->SetReactState(REACT_PASSIVE);
                me->CombatStop(true);
                me->SetFaction(FACTION_FRIENDLY);
                me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                if (Creature* braun = _instance ? _instance->GetCreature(DATA_BRAUN) : nullptr)
                    me->GetMotionMaster()->MoveFollow(braun, 0.5f, frand(0.0f, 2.0f * float(M_PI)));
                _events.ScheduleEvent(EVENT_BITE, 2s, 4s);
                break;
            case ACTION_HOUND_LEAVE:
                _events.Reset();
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MovePoint(POINT_GUARDS, GuardsPos);
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_GUARDS)
            return;

        if (_instance)
            _instance->SetData(DATA_KILL_GUARDS, 1);
        me->DespawnOrUnsummon(1500ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        if (_events.ExecuteEvent() == EVENT_BITE)
        {
            if (Creature* braun = _instance ? _instance->GetCreature(DATA_BRAUN) : nullptr)
                if (me->IsWithinDist(braun, 5.0f))
                {
                    DCPandariaSCH::FaceNow(me, braun);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED);
                }
            _events.Repeat(1500ms, 2500ms);
        }

        if (!_fighting || !UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    InstanceScript* _instance;
    EventMap _events;
    bool _fighting = false;
};

// 114004 - Piercing Throw: the mark on the target; the blade flies after two seconds
class spell_sch_piercing_throw : public AuraScript
{
    PrepareAuraScript(spell_sch_piercing_throw);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_PIERCING_THROW_DAMAGE });
    }

    // The core would let the target cast it, a cone in front of the target.
    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        Unit* caster = GetCaster();
        if (!caster || !caster->IsAlive())
            return;

        DCPandariaSCH::FaceNow(caster, GetTarget());
        caster->CastSpell(GetTarget(), SPELL_PIERCING_THROW_DAMAGE, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_sch_piercing_throw::HandlePeriodic, EFFECT_2,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 114020 - Piercing Throw: damage and bleeding for everybody in the line of the blade
class spell_sch_piercing_throw_damage : public SpellScript
{
    PrepareSpellScript(spell_sch_piercing_throw_damage);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject* target)
        {
            return !caster->HasInLine(target, ThrowWidth);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sch_piercing_throw_damage::FilterTargets,
            EFFECT_0, TARGET_UNIT_CONE_ENEMY_24);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sch_piercing_throw_damage::FilterTargets,
            EFFECT_1, TARGET_UNIT_CONE_ENEMY_24);
    }
};
}

void AddSC_boss_houndmaster_braun_dc()
{
    using namespace ScarletHalls;
    using namespace ScarletHalls::Braun;

    RegisterSCHCreatureAI(boss_houndmaster_braun);
    RegisterSCHCreatureAI(npc_obedient_hound);
    RegisterSpellScript(spell_sch_piercing_throw);
    RegisterSpellScript(spell_sch_piercing_throw_damage);
}
