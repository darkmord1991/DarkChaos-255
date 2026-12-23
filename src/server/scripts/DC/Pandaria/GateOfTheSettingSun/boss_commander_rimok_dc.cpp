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
 * Gate of the Setting Sun (map 962): Commander Ri'mok and the swarm behind the wall.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/GateOfTheSettingSun/boss_commander_rimok.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_commander_rimok               creature 56636
 *   npc_add_generator                  creature 59834
 *   npc_krikthik_swarmer               creature 59835
 *   npc_krikthik_saboteur              creature 60447
 *   spell_rimok_viscous_fluid          107078
 *   spell_rimok_saboteur_bombard       120559
 *
 * The fight: he shows himself when the signal flame burns. Frenzied Assault hits everything in front of him for six
 * seconds, then Viscous Fluid drips from him wherever he stands still. Six generators send swarmers over the wall, the
 * one in the middle sends saboteurs that bombard the group.
 *
 * DC deltas vs LoA:
 *   * The generators start one after the other and keep their own rhythm (LoA: the boss casts the spawner auras again
 *     every 10 to 18 seconds, which only delays them).
 *   * The bombs of a saboteur hit players (LoA: a dummy spell without damage). The damage is that of 113645.
 *   * Before the flame burns he cannot be attacked at all, not only not be seen.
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
#include "gate_of_the_setting_sun_dc.h"
#include <vector>

namespace GateOfTheSettingSun::Rimok
{
enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_DEATH                       = 1,
    SAY_SIGNAL_LIT                  = 2,
    SAY_SLAY                        = 3
};

enum Spells
{
    SPELL_VISCOUS_FLUID             = 107078,
    SPELL_FRENZIED_ASSAULT          = 107120,

    // Generators
    SPELL_SPAWN_SWARMERS            = 115052,
    SPELL_SPAWN_SABOTEURS           = 116621,

    // Krik'thik Saboteur
    SPELL_BOMBARD                   = 120559
};

Position const FightCenter = { 1290.0f, 2303.0f, 385.0f, 0.0f };
Position const InsidePos = { 1290.0f, 2303.0f, 385.4f, 3.14f };
float const FightRange = 100.0f;

// 56636 - Commander Ri'mok
struct boss_commander_rimok : public BossAI
{
    enum Events
    {
        EVENT_FRENZIED_ASSAULT      = 1,
        EVENT_ASSAULT_END,
        EVENT_WIPE_CHECK
    };

    boss_commander_rimok(Creature* creature) : BossAI(creature, DATA_RIMOK) { }

    void Reset() override
    {
        // He attacks nobody who only stands around, but he defends himself.
        me->SetReactState(REACT_DEFENSIVE);
        ShowIfSignalLit();
        _Reset();
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_SIGNAL_LIT)
            return;

        ShowIfSignalLit();
        DCPandaria::SayIfText(me, SAY_SIGNAL_LIT);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        me->SetReactState(REACT_AGGRESSIVE);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DCPandariaGSS::PullBotsInside(me->GetMap(), FightCenter, 56.0f, 200.0f, InsidePos);

        events.ScheduleEvent(EVENT_FRENZIED_ASSAULT, 6s);
        events.ScheduleEvent(EVENT_WIPE_CHECK, 5s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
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

    void JustSummoned(Creature* summon) override
    {
        // The pools of the Viscous Fluid
        summons.Summon(summon);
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
                case EVENT_FRENZIED_ASSAULT:
                    if (Unit* victim = me->GetVictim())
                        DCPandariaGSS::FaceNow(me, victim);
                    DoCastSelf(SPELL_FRENZIED_ASSAULT);
                    events.ScheduleEvent(EVENT_ASSAULT_END, 7500ms);
                    events.ScheduleEvent(EVENT_FRENZIED_ASSAULT, 20s, 21s);
                    break;
                case EVENT_ASSAULT_END:
                    DoCastSelf(SPELL_VISCOUS_FLUID, true);
                    break;
                case EVENT_WIPE_CHECK:
                    if (DCPandariaGSS::IsWipe(me->GetMap(), FightCenter, FightRange))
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
    void ShowIfSignalLit()
    {
        bool const lit = instance->GetData(DATA_BRAZIER) == DONE;
        me->SetVisible(lit);
        me->SetImmuneToAll(!lit);
    }
};

// 59834 - one of the seven generators in a row behind the wall
struct npc_add_generator : public ScriptedAI
{
    enum Events
    {
        EVENT_START                 = 1
    };

    npc_add_generator(Creature* creature) : ScriptedAI(creature), _summons(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_SPAWN_SWARMERS:
                _spawner = SPELL_SPAWN_SWARMERS;
                events.RescheduleEvent(EVENT_START, 1s, 18s);
                break;
            case ACTION_SPAWN_SABOTEURS:
                _spawner = SPELL_SPAWN_SABOTEURS;
                events.RescheduleEvent(EVENT_START, 1s);
                break;
            case ACTION_STOP_SPAWNING:
                events.Reset();
                me->RemoveAurasDueToSpell(SPELL_SPAWN_SWARMERS);
                me->RemoveAurasDueToSpell(SPELL_SPAWN_SABOTEURS);
                _summons.DespawnAll();
                break;
            default:
                break;
        }
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);

        // Over the edge of the wall, down to the stairs
        float const x = me->GetPositionX();
        float const y = me->GetPositionY() - 12.0f;
        float z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, 405.0f, true, 60.0f);
        if (z <= INVALID_HEIGHT)
            z = me->GetPositionZ();
        summon->GetMotionMaster()->MoveJump(x, y, z, 10.0f, 20.0f);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (events.ExecuteEvent() == EVENT_START)
            DoCastSelf(_spawner, true);
    }

private:
    SummonList _summons;
    uint32 _spawner = SPELL_SPAWN_SWARMERS;
};

// The mantid of the generators: they land, then they attack.
struct rimok_add_baseAI : public ScriptedAI
{
    enum Events
    {
        EVENT_ATTACK                = 1,
        EVENT_BOMBARD
    };

    rimok_add_baseAI(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCorpseDelay(10);
        events.ScheduleEvent(EVENT_ATTACK, 2s);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (events.ExecuteEvent() == EVENT_ATTACK)
        {
            me->SetReactState(REACT_AGGRESSIVE);
            DoZoneInCombat(nullptr, 100.0f);
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                AttackStart(target);
        }

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }
};

// 59835 - Krik'thik Swarmer
struct npc_krikthik_swarmer : public rimok_add_baseAI
{
    npc_krikthik_swarmer(Creature* creature) : rimok_add_baseAI(creature) { }
};

// 60447 - Krik'thik Saboteur: Bombard lasts 15 seconds and stops when he dies.
struct npc_krikthik_saboteur : public rimok_add_baseAI
{
    npc_krikthik_saboteur(Creature* creature) : rimok_add_baseAI(creature) { }

    void Reset() override
    {
        _bombardTimer = urand(8000, 12000);
    }

    void UpdateAI(uint32 diff) override
    {
        rimok_add_baseAI::UpdateAI(diff);

        if (!me->IsInCombat() || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_bombardTimer > diff)
        {
            _bombardTimer -= diff;
            return;
        }

        DoCastSelf(SPELL_BOMBARD);
        _bombardTimer = urand(22000, 28000);
    }

private:
    uint32 _bombardTimer = 0;
};

// 107078 - Viscous Fluid: every second a pool, but only while he stands still
class spell_rimok_viscous_fluid : public AuraScript
{
    PrepareAuraScript(spell_rimok_viscous_fluid);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        if (GetTarget()->isMoving())
            PreventDefaultAction();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_rimok_viscous_fluid::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 120559 - Bombard: every 1.5 seconds a bomb at one player
class spell_rimok_saboteur_bombard : public AuraScript
{
    PrepareAuraScript(spell_rimok_saboteur_bombard);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SABOTAGE_BLAST });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();

        Unit* saboteur = GetTarget();
        std::vector<Player*> players;
        for (auto const& ref : saboteur->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsAlive() && !player->IsGameMaster() && saboteur->IsWithinDist2d(player, 60.0f))
                    players.push_back(player);

        if (!players.empty())
            saboteur->CastSpell(players[urand(0, uint32(players.size()) - 1)], SPELL_SABOTAGE_BLAST, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_rimok_saboteur_bombard::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};
}

void AddSC_boss_commander_rimok_dc()
{
    using namespace GateOfTheSettingSun;
    using namespace GateOfTheSettingSun::Rimok;
    RegisterGSSCreatureAI(boss_commander_rimok);
    RegisterGSSCreatureAI(npc_add_generator);
    RegisterGSSCreatureAI(npc_krikthik_swarmer);
    RegisterGSSCreatureAI(npc_krikthik_saboteur);
    RegisterSpellScript(spell_rimok_viscous_fluid);
    RegisterSpellScript(spell_rimok_saboteur_bombard);
}
