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

// Trash of Firelands, only what SmartAI cannot do. Ported from ArgusCore (Kalimdor/Firelands/firelands.cpp) and the
// Legends-of-Azeroth family (same path). AC deltas:
//   * Flame Archon, Molten Flamefather, Magma Conduit, Molten Lord, Ancient Core Hound, the Lava Dwellers and everybody
//     else stay SmartAI; here are only the parts of their spells that need a script.
//   * Eruption (100755): the core kills the caster with the first effect, before the other two reach anybody. The
//     script leaves that effect out and the Magmakin dies a moment later.
//   * Dinner Time (99693): the victim is stunned where it stands instead of being carried in the hound's mouth.
//   * CataTC's area trigger script for Ragnaros is part of the instance script.

#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "firelands.h"

namespace Firelands::Trash
{
float constexpr EruptionRange               = 3.0f;
float constexpr MagmakinSight               = 60.0f;
float constexpr LavaShowerNear              = 5.0f;
float constexpr LavaShowerFar               = 40.0f;
float constexpr LavaShowerHalfArc           = float(M_PI) / 4.0f;

enum Spells
{
    SPELL_ERUPTION                  = 100755,
    SPELL_FIERY_TORMENT_DAMAGE      = 100802,
    SPELL_SUMMON_LAVA_JET           = 99538,
    SPELL_LAVA_SHOWER_MISSILE       = 97551
};

// 54144 - Magmakin: runs to the player next to it and blows up
struct npc_firelands_magmakin : public ScriptedAI
{
    npc_firelands_magmakin(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        Player* target = me->SelectNearestPlayer(MagmakinSight);
        if (!target)
            return;

        DoZoneInCombat();
        DoAddThreat(target, 10000000.0f);
        AttackStart(target);
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (!UpdateVictim() || !me->GetVictim() || _erupted)
            return;

        if (!me->IsWithinDist(me->GetVictim(), EruptionRange) || me->HasUnitState(UNIT_STATE_STUNNED))
            return;

        _erupted = true;
        DoCastAOE(SPELL_ERUPTION, true);
        me->m_Events.AddEventAtOffset([this]
        {
            if (me->IsAlive())
                me->KillSelf();
        }, 200ms);
    }

private:
    bool _erupted = false;
};

// 100755 - Eruption
class spell_firelands_eruption : public SpellScript
{
    PrepareSpellScript(spell_firelands_eruption);

    void PreventKill(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_firelands_eruption::PreventKill, EFFECT_0, SPELL_EFFECT_INSTAKILL);
    }
};

// 100799 - Fiery Torment (Flame Archon): strikes the nearest player
class spell_firelands_fiery_torment : public SpellScript
{
    PrepareSpellScript(spell_firelands_fiery_torment);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_FIERY_TORMENT_DAMAGE });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });
        if (targets.size() < 2)
            return;

        targets.sort(Acore::ObjectDistanceOrderPred(GetCaster()));
        targets.resize(1);
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_FIERY_TORMENT_DAMAGE, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_firelands_fiery_torment::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_firelands_fiery_torment::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 99555 - Summon Lava Jets (Molten Lord): one under everybody
class spell_firelands_summon_lava_jets : public SpellScript
{
    PrepareSpellScript(spell_firelands_summon_lava_jets);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SUMMON_LAVA_JET });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_SUMMON_LAVA_JET, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_firelands_summon_lava_jets::HandleDummy, EFFECT_0,
            SPELL_EFFECT_DUMMY);
    }
};

// 99693 - Dinner Time (Ancient Core Hound)
class spell_firelands_dinner_time : public AuraScript
{
    PrepareAuraScript(spell_firelands_dinner_time);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->SetControlled(true, UNIT_STATE_STUNNED);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        // Does nothing as long as another stun is on the target
        GetTarget()->SetControlled(false, UNIT_STATE_STUNNED);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_firelands_dinner_time::HandleApply, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_firelands_dinner_time::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 97549 - Lava Shower (Lava Dweller, Ancient Lava Dweller): five times a second a drop into the quarter in front of it
class spell_firelands_lava_shower : public AuraScript
{
    PrepareAuraScript(spell_firelands_lava_shower);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_LAVA_SHOWER_MISSILE });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();

        Unit* target = GetTarget();
        float const angle = target->GetOrientation() + frand(-LavaShowerHalfArc, LavaShowerHalfArc);
        float const distance = frand(LavaShowerNear, LavaShowerFar);
        float const x = target->GetPositionX() + distance * std::cos(angle);
        float const y = target->GetPositionY() + distance * std::sin(angle);
        float const z = target->GetMapHeight(x, y, target->GetPositionZ() + 10.0f);
        if (z > INVALID_HEIGHT)
            target->CastSpell(x, y, z, SPELL_LAVA_SHOWER_MISSILE, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_firelands_lava_shower::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};
}

void AddSC_firelands()
{
    using namespace Firelands;
    using namespace Firelands::Trash;
    RegisterFirelandsCreatureAI(npc_firelands_magmakin);

    RegisterSpellScript(spell_firelands_eruption);
    RegisterSpellScript(spell_firelands_fiery_torment);
    RegisterSpellScript(spell_firelands_summon_lava_jets);
    RegisterSpellScript(spell_firelands_dinner_time);
    RegisterSpellScript(spell_firelands_lava_shower);
}
