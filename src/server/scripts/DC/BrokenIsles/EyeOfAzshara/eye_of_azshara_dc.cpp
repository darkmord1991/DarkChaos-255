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
 * Eye of Azshara (map 1456): what stands on the way between the bosses and needs more than SmartAI.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/EyeofAzshara/boss_serpentrix.cpp, which holds the scripts of
 * the enemies too). LegionCore is GPL-2.0-or-later.
 *
 *   npc_eoa_stormwake_hydra            creature 91792
 *   spell_eoa_armorshell               spell 196175
 *
 * DC deltas vs LegionCore:
 *   * The bolts of the hydra have no picture of their flight; each shows where it strikes.
 *   * Its first casts come earlier: an enemy on the way lives about fifteen seconds here.
 *   * The Cove Seagull stays in the air: it was only grounded by Violent Winds, which are left out.
 *   * Vile Blood and the Wandering Shellback need no script here, only their spells and SmartAI.
 */

#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "eye_of_azshara_dc.h"

using namespace EyeOfAzshara;
using namespace DCLegionFight;

namespace
{
enum TrashSpells
{
    // Stormwake Hydra
    SPELL_ROILING_STORM             = 196296,
    SPELL_CHAOTIC_TEMPEST           = 196290,
    SPELL_STORM_BOLT                = 196294,       // where a bolt of either comes down
    SPELL_TAIL_WHIP                 = 196287,

    // Armorshell
    SPELL_ARMORSHELL                = 196175,
    SPELL_ARMORSHELL_SHRAPNEL       = 196183
};
}

// 91792 - Stormwake Hydra
struct npc_eoa_stormwake_hydra : public ScriptedAI
{
    npc_eoa_stormwake_hydra(Creature* creature) : ScriptedAI(creature)
    {
        scheduler.SetValidator([this] { return !me->HasUnitState(UNIT_STATE_CASTING); });
    }

    void Reset() override
    {
        scheduler.CancelAll();
        _bolts.CancelAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        ScheduleTimedEvent(4s, [this]
        {
            if (Unit* victim = me->GetVictim())
                FaceNow(me, victim);

            DoCastSelf(SPELL_ROILING_STORM);
        }, 18s);
        ScheduleTimedEvent(9s, [this] { DoCastSelf(SPELL_CHAOTIC_TEMPEST); }, 18s);
        scheduler.Schedule(3s, [this](TaskContext context)
        {
            for (Player* player : LivingPlayersNear(me, me->GetCombatReach() + 6.0f))
                if (!me->HasInArc(1.5f * float(M_PI), player))
                {
                    DoCastSelf(SPELL_TAIL_WHIP);
                    context.Repeat(15s);
                    return;
                }

            context.Repeat(2s);
        });
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_ROILING_STORM)
        {
            // Three lines of bolts that jump on, ten yards at a time.
            Position const from = me->GetPosition();
            _bolts.Schedule(800ms, [this, from](TaskContext context)
            {
                float const distance = 10.0f * (context.GetRepeatCounter() + 1);
                for (int8 line = -1; line <= 1; ++line)
                    StrikeAt(OnGround(me, from, distance, from.GetOrientation() + line * float(M_PI) / 6.0f));

                if (context.GetRepeatCounter() < 2)
                    context.Repeat(1600ms);
            });
        }
        else if (spell->Id == SPELL_CHAOTIC_TEMPEST)
            _bolts.Schedule(1s, [this](TaskContext context)
            {
                std::list<Unit*> targets;
                SelectTargetList(targets, 3, SelectTargetMethod::Random, 0, 60.0f, true);
                for (Unit* target : targets)
                    StrikeAt(OnGround(target, target->GetPosition(), frand(0.0f, 5.0f),
                        frand(0.0f, 2.0f * float(M_PI))));

                if (context.GetRepeatCounter() < 2)
                    context.Repeat(1s);
            });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);
        _bolts.Update(diff);
        DoMeleeAttackIfReady();
    }

private:
    void StrikeAt(Position const& place)
    {
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_STORM_BOLT, true);
    }

    TaskScheduler _bolts;                           // runs beside the casts
};

// 196175 - Armorshell: a shield that is beaten down bursts over everybody.
class spell_eoa_armorshell : public AuraScript
{
    PrepareAuraScript(spell_eoa_armorshell);

    void HandleRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
    {
        Unit* bearer = GetTarget();
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_ENEMY_SPELL || aurEff->GetAmount() > 0 ||
            !bearer->IsAlive())
            return;

        bearer->CastSpell(bearer, SPELL_ARMORSHELL_SHRAPNEL, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_eoa_armorshell::HandleRemove, EFFECT_0,
            SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_eye_of_azshara_dc()
{
    RegisterEOACreatureAI(npc_eoa_stormwake_hydra);
    RegisterSpellScript(spell_eoa_armorshell);
}
