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
 * Scarlet Monastery of Pandaria (map 1004): Thalnos the Soulrender in the graveyard.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/EasternKingdoms/ScarletMonastery/boss_thalnos_the_soulrender.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_thalnos_the_soulrender        creature 59789
 *   npc_scm_empowering_spirit          creature 59893
 *   spell_scm_evict_soul               115297
 *
 * The fight: Spirit Gale leaves a burning cloud where a player stood. He raises Fallen Crusaders and tears souls out
 * of a player, which look like that player and turn on the group. Every 40 seconds an Empowering Spirit looks for the
 * corpse of a Fallen Crusader; if nobody stops it, the corpse gets up as an Empowered Zombie.
 *
 * DC deltas vs LoA:
 *   * The spirit walks to a corpse, so there is time to kill it. LoA let the zombie rise after five seconds wherever
 *     the spirit was. Without a corpse near it that is what happens here too.
 *   * An evicted soul belongs to the boss and goes for the player it came from. In MoP that player owns it.
 *   * Spirit Gale's cloud is a persistent area of this core instead of an area trigger.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "scarlet_monastery_mop_dc.h"
#include <list>

namespace ScarletMonasteryMoP::Thalnos
{
enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_RAISE_CRUSADERS             = 1,
    SAY_EVICT_SOUL                  = 2,
    SAY_EMPOWER                     = 3,
    SAY_DEATH                       = 4,
    EMOTE_EVICT_SOUL                = 5,
    EMOTE_EMPOWER                   = 6
};

enum Spells
{
    SPELL_SPIRIT_GALE               = 115289,
    SPELL_RAISE_FALLEN_CRUSADER     = 115139,
    SPELL_EVICT_SOUL                = 115297,
    SPELL_SUMMON_EMPOWERING_SPIRITS = 115147,
    SPELL_CLONE_ME                  = 45204         // the soul gets the looks of the player
};

float const FightRange = 100.0f;

// 59789 - Thalnos the Soulrender
struct boss_thalnos_the_soulrender : public BossAI
{
    enum Events
    {
        EVENT_SPIRIT_GALE           = 1,
        EVENT_RAISE_CRUSADERS,
        EVENT_EVICT_SOUL,
        EVENT_EMPOWER
    };

    boss_thalnos_the_soulrender(Creature* creature) : BossAI(creature, DATA_THALNOS) { }

    void Reset() override
    {
        _Reset();
        me->RemoveAllDynObjects();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_SPIRIT_GALE, 1500ms);
        events.ScheduleEvent(EVENT_RAISE_CRUSADERS, 6500ms, 7s);
        events.ScheduleEvent(EVENT_EVICT_SOUL, 25s, 26s);
        events.ScheduleEvent(EVENT_EMPOWER, 40s, 42s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        me->RemoveAllDynObjects();
        Talk(SAY_DEATH);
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
                case EVENT_SPIRIT_GALE:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, FightRange, true))
                        DoCast(target, SPELL_SPIRIT_GALE);
                    events.Repeat(7500ms, 13s);
                    break;
                case EVENT_RAISE_CRUSADERS:
                    Talk(SAY_RAISE_CRUSADERS);
                    DoCastSelf(SPELL_RAISE_FALLEN_CRUSADER);    // five in five seconds
                    break;
                case EVENT_EVICT_SOUL:
                    EvictSoul();
                    events.Repeat(25s, 26s);
                    break;
                case EVENT_EMPOWER:
                    Talk(SAY_EMPOWER);
                    Talk(EMOTE_EMPOWER);
                    DoCastSelf(SPELL_SUMMON_EMPOWERING_SPIRITS);
                    events.ScheduleEvent(EVENT_RAISE_CRUSADERS, 20s);
                    events.Repeat(40s, 42s);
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
    void EvictSoul()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, NonTankTargetSelector(me));
        if (!target)
            target = me->GetVictim();
        if (!target)
            return;

        Talk(SAY_EVICT_SOUL);
        Talk(EMOTE_EVICT_SOUL, target);
        DoCast(target, SPELL_EVICT_SOUL);
    }
};

// 59893 - Empowering Spirit: looks for the corpse of a Fallen Crusader
struct npc_scm_empowering_spirit : public ScriptedAI
{
    enum Events
    {
        EVENT_LOOK                  = 1,
        EVENT_RISE,
        EVENT_NO_CORPSE
    };

    enum Points
    {
        POINT_CORPSE                = 1
    };

    static constexpr float CorpseRange = 60.0f;

    npc_scm_empowering_spirit(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        _events.ScheduleEvent(EVENT_LOOK, 2s);
        _events.ScheduleEvent(EVENT_NO_CORPSE, 6s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_CORPSE)
            _events.RescheduleEvent(EVENT_RISE, 1ms);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _events.Reset();
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        switch (_events.ExecuteEvent())
        {
            case EVENT_LOOK:
                if (Creature* corpse = NearestCorpse())
                {
                    _corpse = corpse->GetGUID();
                    _events.Reset();
                    me->GetMotionMaster()->MovePoint(POINT_CORPSE, corpse->GetPosition());
                    _events.ScheduleEvent(EVENT_RISE, 15s);     // in case it cannot get there
                }
                else
                    _events.Repeat(1s);
                break;
            case EVENT_RISE:
            case EVENT_NO_CORPSE:
                Rise();
                break;
            default:
                break;
        }
    }

private:
    Creature* NearestCorpse()
    {
        std::list<Creature*> crusaders;
        me->GetCreatureListWithEntryInGrid(crusaders, NPC_FALLEN_CRUSADER, CorpseRange);

        Creature* nearest = nullptr;
        for (Creature* crusader : crusaders)
            if (crusader->getDeathState() == DeathState::Corpse
                && (!nearest || me->GetExactDistSq(crusader) < me->GetExactDistSq(nearest)))
                nearest = crusader;

        return nearest;
    }

    // The zombie is the boss's, so that it goes with him.
    void Rise()
    {
        _events.Reset();
        Position pos = me->GetPosition();
        if (Creature* corpse = ObjectAccessor::GetCreature(*me, _corpse))
        {
            pos = corpse->GetPosition();
            corpse->DespawnOrUnsummon(1ms);
        }

        if (Creature* thalnos = _instance ? _instance->GetCreature(DATA_THALNOS) : nullptr)
            if (thalnos->IsAlive() && thalnos->IsInCombat())
                thalnos->SummonCreature(NPC_EMPOWERED_ZOMBIE, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                    10 * IN_MILLISECONDS);

        me->DespawnOrUnsummon(1ms);
    }

    InstanceScript* _instance;
    EventMap _events;
    ObjectGuid _corpse;
};

// 115297 - Evict Soul: a soul every three seconds, at the player
class spell_scm_evict_soul : public AuraScript
{
    PrepareAuraScript(spell_scm_evict_soul);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_CLONE_ME });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        Unit* target = GetTarget();
        Creature* thalnos = GetCaster() ? GetCaster()->ToCreature() : nullptr;
        if (!thalnos || !thalnos->IsAlive() || !target->IsAlive())
            return;

        Creature* soul = thalnos->SummonCreature(NPC_EVICTED_SOUL, target->GetNearPosition(2.0f, 0.0f),
            TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS);
        if (!soul)
            return;

        target->CastSpell(soul, SPELL_CLONE_ME, true);
        if (soul->IsAIEnabled)
            soul->AI()->AttackStart(target);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_scm_evict_soul::HandlePeriodic, EFFECT_1,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};
}

void AddSC_boss_thalnos_the_soulrender_dc()
{
    using namespace ScarletMonasteryMoP;
    using namespace ScarletMonasteryMoP::Thalnos;

    RegisterSCMCreatureAI(boss_thalnos_the_soulrender);
    RegisterSCMCreatureAI(npc_scm_empowering_spirit);
    RegisterSpellScript(spell_scm_evict_soul);
}
