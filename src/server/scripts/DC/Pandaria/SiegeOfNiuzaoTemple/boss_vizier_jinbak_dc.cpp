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
 * Siege of Niuzao Temple (map 1011): Vizier Jin'bak, his Sap Puddle and the Sap Globules.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfNiuzaoTemple/boss_vizier_jinbak.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_vizier_jinbak                 creature 61567
 *   npc_sap_puddle                     creature 61613
 *   npc_sap_globule                    creature 61623
 *   spell_sap_residue                  119941
 *   spell_jinbak_detonate              120001
 *
 * The fight: the puddle in the middle grows by a stack of Grow (119942) a second. Every player who stands in it takes
 * the residue and three stacks a second off it; a globule that reaches it adds three. Detonate hits everybody for an
 * amount per stack and empties the puddle.
 *
 * DC deltas vs LoA:
 *   * The boss summons the globules at three of the thirteen marks around the room himself. LoA cast 119990 at the
 *     marks, an area spell without a target condition here.
 *   * A globule watches its own distance to the puddle; LoA waited for a hit of the puddle's 120070.
 *   * Detonate (120001) is a channel with one tick at its very end: the script sets it off when the channel has run
 *     out, tick or not, and never when it is broken off.
 *   * The amount of Detonate is scaled to the band (LoA: 8,500 a stack).
 *   * He gives up 40 yards from the middle of the room (LoA: 30).
 */

#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "siege_of_niuzao_temple_dc.h"
#include <algorithm>
#include <cmath>
#include <list>

namespace SiegeOfNiuzaoTemple::Jinbak
{
enum Texts
{
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    SAY_DEATH                       = 2,
    SAY_SLAY                        = 3,
    SAY_DETONATE                    = 4
};

enum Spells
{
    SPELL_GROW_STACKER              = 119937,
    SPELL_SAP_RESIDUE               = 119941,
    SPELL_GROW                      = 119942,
    SPELL_DETONATE                  = 120001,
    SPELL_DETONATE_DAMAGE           = 120002,
    SPELL_GLOBULE_VISUAL            = 120071,
    SPELL_DETONATE_COSMETIC         = 120095
};

enum Events
{
    EVENT_DETONATE                  = 1,
    EVENT_SUMMON_GLOBULES,
    EVENT_ROOM_CHECK
};

enum Actions
{
    ACTION_GLOBULE_ARRIVED          = 1,
    ACTION_RESET_PUDDLE
};

Position const RoomCenter = { 1529.52f, 5163.24f, 160.571f, 0.0f };

float const PuddleRadius = 4.0f;                // per scale unit
int32 const StacksPerGlobule = 3;
int32 const StacksPerSoaker = 3;
int32 const DetonateDamagePerStack = 1850;
uint32 const GlobuleCount = 3;

inline float GetPuddleRadius(WorldObject const* puddle)
{
    return PuddleRadius * puddle->GetObjectScale();
}

// 61567 - Vizier Jin'bak
struct boss_vizier_jinbak : public BossAI
{
    boss_vizier_jinbak(Creature* creature) : BossAI(creature, DATA_JINBAK) { }

    void Reset() override
    {
        _Reset();
        ResetRoom();

        // Until somebody comes he works on the puddle.
        scheduler.Schedule(5s, [this](TaskContext const& /*context*/)
        {
            if (!me->IsInCombat())
                DoCastSelf(SPELL_DETONATE_COSMETIC);
        });
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_introDone && who->IsPlayer() && me->IsWithinDistInMap(who, 30.0f))
        {
            _introDone = true;
            DCPandaria::SayIfText(me, SAY_INTRO);
        }

        BossAI::MoveInLineOfSight(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        scheduler.CancelAll();
        me->InterruptNonMeleeSpells(true);

        _JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        if (Creature* puddle = instance->GetCreature(DATA_SAP_PUDDLE))
        {
            puddle->RemoveAurasDueToSpell(SPELL_DETONATE_COSMETIC);
            puddle->CastSpell(puddle, SPELL_GROW_STACKER, true);
        }

        events.ScheduleEvent(EVENT_SUMMON_GLOBULES, 10s);
        events.ScheduleEvent(EVENT_DETONATE, 30s);
        events.ScheduleEvent(EVENT_ROOM_CHECK, 5s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustSummoned(Creature* summon) override
    {
        // The globules only want to reach the puddle: no zone-wide combat for them.
        summons.Summon(summon);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        ResetRoom();
        DCPandaria::SayIfText(me, SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

        if (Creature* puddle = instance->GetCreature(DATA_SAP_PUDDLE))
            puddle->DespawnOrUnsummon(2s, 24h);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsInCombat())
            scheduler.Update(diff);

        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_DETONATE:
                    DCPandaria::SayIfText(me, SAY_DETONATE);
                    DoCastSelf(SPELL_DETONATE);
                    events.Repeat(45500ms);
                    break;
                case EVENT_SUMMON_GLOBULES:
                    SummonGlobules();
                    events.Repeat(45500ms);
                    break;
                case EVENT_ROOM_CHECK:
                    if (!me->IsWithinDist2d(&RoomCenter, 40.0f))
                    {
                        EnterEvadeMode(EVADE_REASON_BOUNDARY);
                        return;
                    }
                    events.Repeat(2500ms);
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
    void ResetRoom()
    {
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_SAP_RESIDUE);
        DCPandariaNZT::SendAction(instance->GetCreature(DATA_SAP_PUDDLE), ACTION_RESET_PUDDLE);
    }

    // Three globules from three sides, like a three-pointed star with a random turn.
    void SummonGlobules()
    {
        Creature* puddle = instance->GetCreature(DATA_SAP_PUDDLE);
        if (!puddle)
            return;

        std::list<Creature*> marks;
        me->GetCreatureListWithEntryInGrid(marks, NPC_GLOBULE_SUMMON_DEST, 150.0f);

        float const turn = frand(0.0f, 2.0f * float(M_PI));
        for (uint32 i = 0; i < GlobuleCount && !marks.empty(); ++i)
        {
            float const wanted = Position::NormalizeOrientation(turn + float(i) * 2.0f * float(M_PI) / GlobuleCount);
            auto best = std::min_element(marks.begin(), marks.end(),
                [puddle, wanted](Creature const* left, Creature const* right)
            {
                return AngleBetween(puddle->GetAngle(left), wanted) < AngleBetween(puddle->GetAngle(right), wanted);
            });

            me->SummonCreature(NPC_SAP_GLOBULE, (*best)->GetPosition(), TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                2 * IN_MILLISECONDS);
            marks.erase(best);
        }
    }

    static float AngleBetween(float left, float right)
    {
        float const angle = std::fabs(Position::NormalizeOrientation(left) - Position::NormalizeOrientation(right));
        return std::min(angle, 2.0f * float(M_PI) - angle);
    }

    bool _introDone = false;
};

// 61613 - the Sap Puddle in the middle of the room
struct npc_sap_puddle : public ScriptedAI
{
    npc_sap_puddle(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        _skipSoak = 0;
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_RESET_PUDDLE)
        {
            _skipSoak = 0;
            me->RemoveAurasDueToSpell(SPELL_GROW_STACKER);
            me->RemoveAurasDueToSpell(SPELL_GROW);
        }
        else if (action == ACTION_GLOBULE_ARRIVED)
        {
            // The sap of a fresh globule cannot be taken off again at once.
            _skipSoak = 3 * IN_MILLISECONDS;

            if (Aura* grow = me->GetAura(SPELL_GROW))
                grow->ModStackAmount(StacksPerGlobule);
            else if (Aura* fresh = me->AddAura(SPELL_GROW, me))
                fresh->SetStackAmount(StacksPerGlobule);
        }
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (_skipSoak || spell->Id != SPELL_SAP_RESIDUE || !target->IsPlayer())
            return;

        if (Aura* grow = me->GetAura(SPELL_GROW))
            grow->SetStackAmount(uint8(std::max<int32>(int32(grow->GetStackAmount()) - StacksPerSoaker, 1)));
    }

    void UpdateAI(uint32 diff) override
    {
        _skipSoak = _skipSoak > diff ? _skipSoak - diff : 0;
    }

private:
    uint32 _skipSoak = 0;
};

// 61623 - a Sap Globule glides to the puddle and feeds it.
struct npc_sap_globule : public ScriptedAI
{
    npc_sap_globule(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetSpeed(MOVE_WALK, 0.8f);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        if (Creature* puddle = _instance->GetCreature(DATA_SAP_PUDDLE))
            me->GetMotionMaster()->MovePoint(0, puddle->GetPosition(), FORCED_MOVEMENT_WALK);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_absorbed || !me->IsAlive())
            return;

        if (_checkTimer > diff)
        {
            _checkTimer -= diff;
            return;
        }

        _checkTimer = 250;

        Creature* puddle = _instance->GetCreature(DATA_SAP_PUDDLE);
        if (!puddle || me->GetExactDist2d(puddle) > GetPuddleRadius(puddle))
            return;

        _absorbed = true;
        DCPandariaNZT::SendAction(puddle, ACTION_GLOBULE_ARRIVED);
        DoCast(puddle, SPELL_GLOBULE_VISUAL, true);
        me->DespawnOrUnsummon(500ms);
    }

private:
    InstanceScript* _instance;
    uint32 _checkTimer = 250;
    bool _absorbed = false;
};

// 119941 - Sap Residue has a radius of 100 yards: it hits who stands in the puddle, and the puddle grows.
class spell_sap_residue : public SpellScript
{
    PrepareSpellScript(spell_sap_residue);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        float const radius = GetPuddleRadius(caster);
        targets.remove_if([caster, radius](WorldObject const* target)
        {
            return target->GetExactDist2d(caster) > radius;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sap_residue::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 120001 - Detonate: at the end of the channel the puddle goes off.
class spell_jinbak_detonate : public AuraScript
{
    PrepareAuraScript(spell_jinbak_detonate);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_GROW, SPELL_DETONATE_DAMAGE });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        Detonate(GetTarget());
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
            Detonate(GetTarget());
    }

    void Detonate(Unit* puddle)
    {
        if (_detonated)
            return;

        _detonated = true;
        int32 damage = DetonateDamagePerStack * int32(std::max<uint32>(puddle->GetAuraCount(SPELL_GROW), 1));
        puddle->CastCustomSpell(puddle, SPELL_DETONATE_DAMAGE, &damage, nullptr, nullptr, true);
        puddle->RemoveAurasDueToSpell(SPELL_GROW);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_jinbak_detonate::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_jinbak_detonate::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }

    bool _detonated = false;
};
}

void AddSC_boss_vizier_jinbak_dc()
{
    using namespace SiegeOfNiuzaoTemple;
    using namespace SiegeOfNiuzaoTemple::Jinbak;
    RegisterNZTCreatureAI(boss_vizier_jinbak);
    RegisterNZTCreatureAI(npc_sap_puddle);
    RegisterNZTCreatureAI(npc_sap_globule);
    RegisterSpellScript(spell_sap_residue);
    RegisterSpellScript(spell_jinbak_detonate);
}
