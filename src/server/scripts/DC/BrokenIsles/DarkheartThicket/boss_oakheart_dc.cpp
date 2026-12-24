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
 * Darkheart Thicket: Oakheart (map 1466).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/DarkHeartThicket/boss_oakheart.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_oakheart_dc                   creature 103344
 *   npc_dht_strangling_roots           creature 100991
 *   spell_dht_crushing_grip            spell 204611
 *   spell_dht_crushing_throw           spell 204658
 *
 * DC deltas vs LegionCore:
 *   * He wakes once all five Nightmare Dwellers have died; which of them are dead is saved.
 *   * Crushing Grip takes nobody on board: a bot in a vehicle seat neither fights nor is healed well. The victim is
 *     crushed for five seconds at half of Legion's strength (it is always the tank, and bots have no answer to it),
 *     then thrown back, and the blow lands on everybody round the player who stands farthest away.
 *   * The roots are cut down after 25 seconds at the latest, so that nobody stays rooted when they are ignored.
 *   * The Vilethorn Saplings of heroic and Mythic break out near him (Legion: from trees that no source has).
 *
 * What a bot has to do: cut down the Strangling Roots at once, stand spread out, step out of the breath.
 */

#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "darkheart_thicket_dc.h"

using namespace DarkheartThicket;
using namespace DCLegionFight;

namespace
{
enum OakheartTexts
{
    SAY_AGGRO                       = 0,
    SAY_BREATH                      = 1,
    SAY_CRUSH                       = 2,
    SAY_ROOTS                       = 3,
    SAY_EARTH                       = 4,
    SAY_DEATH                       = 5
};

enum OakheartSpells
{
    SPELL_DEEP_ROOTS                = 165950,       // he sleeps
    SPELL_CANCEL_DEEP_ROOTS         = 165953,
    SPELL_SHATTERED_EARTH           = 204666,
    SPELL_STRANGLING_ROOTS          = 204574,
    SPELL_NIGHTMARE_BREATH          = 204667,
    SPELL_CRUSHING_GRIP             = 204611,
    SPELL_CRUSHING_THROW            = 204658,
    SPELL_UPROOT                    = 212786,

    // Strangling Roots
    SPELL_ROOTS_EMERGE              = 199067,
    SPELL_ROOTS_STRANGLE            = 199063
};

float const ThrowRadius = 8.0f;
float const RootsRadius = 2.25f;
uint32 const GripShare = 50;                        // percent of Legion's damage
}

struct boss_oakheart_dc : public BossAI
{
    boss_oakheart_dc(Creature* creature) : BossAI(creature, DATA_OAKHEART) { }

    void Reset() override
    {
        _Reset();
        ClearTraces();
        UpdateSleep();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_AWAKEN_OAKHEART)
            UpdateSleep();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        SayIfText(me, SAY_AGGRO);
    }

    void ScheduleTasks() override
    {
        ScheduleTimedEvent(6s, [this]
        {
            SayIfText(me, SAY_EARTH);
            DoCastAOE(SPELL_SHATTERED_EARTH);
        }, 40s);
        ScheduleTimedEvent(14s, [this]
        {
            SayIfText(me, SAY_ROOTS);
            DoCastAOE(SPELL_STRANGLING_ROOTS);
        }, 22s);
        ScheduleTimedEvent(22s, [this]
        {
            SayIfText(me, SAY_BREATH);
            if (Unit* victim = me->GetVictim())
                FaceNow(me, victim);
            DoCastVictim(SPELL_NIGHTMARE_BREATH);
        }, 32s);
        ScheduleTimedEvent(30s, [this] { DoCastVictim(SPELL_CRUSHING_GRIP); }, 30s);
        if (IsHeroic())
            ScheduleTimedEvent(34s, [this] { DoCastAOE(SPELL_UPROOT); }, 34s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        BossAI::OnSpellCast(spell);
        if (spell->Id != SPELL_UPROOT)
            return;

        for (uint8 count = IsMythic(me) ? 3 : 2; count; --count)
            me->SummonCreature(NPC_VILETHORN_SAPLING, me->GetRandomNearPosition(12.0f),
                TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 60000);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_STRANGLING_ROOTS)
            me->SummonCreature(NPC_STRANGLING_ROOTS, target->GetPosition(), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000);
        else if (spell->Id == SPELL_CRUSHING_GRIP)
        {
            _gripped = target->GetGUID();
            scheduler.Schedule(5s, [this](TaskContext /*context*/) { Throw(); });
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        SayIfText(me, SAY_DEATH);
        _JustDied();
        ClearTraces();
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsEngaged() && !CheckInRoom())
            return;

        BossAI::UpdateAI(diff);
    }

private:
    void UpdateSleep()
    {
        bool const awake = instance->GetData(DATA_OAKHEART_AWAKE) != 0;
        SetOutOfReach(me, !awake);
        if (!awake)
        {
            if (!me->HasAura(SPELL_DEEP_ROOTS))
                DoCastSelf(SPELL_DEEP_ROOTS, true);
            return;
        }

        if (me->HasAura(SPELL_DEEP_ROOTS))
            DoCastSelf(SPELL_CANCEL_DEEP_ROOTS, true);
        me->RemoveAurasDueToSpell(SPELL_DEEP_ROOTS);
    }

    void Throw()
    {
        SayIfText(me, SAY_CRUSH);
        if (Unit* gripped = ObjectAccessor::GetUnit(*me, _gripped))
            if (gripped->IsAlive() && gripped->IsWithinDist(me, 15.0f))
                gripped->KnockbackFrom(me->GetPositionX(), me->GetPositionY(), 12.0f, 8.0f);
        _gripped.Clear();
        DoCastAOE(SPELL_CRUSHING_THROW, true);
    }

    void ClearTraces()
    {
        _gripped.Clear();
        RemoveAurasFromPlayers(instance, { SPELL_ROOTS_STRANGLE, SPELL_CRUSHING_GRIP, SPELL_NIGHTMARE_BREATH });
    }

    ObjectGuid _gripped;
};

// Breaks out of the ground, then waits for somebody to stand on it and holds him until it is cut down.
struct npc_dht_strangling_roots : public ScriptedAI
{
    npc_dht_strangling_roots(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_ROOTS_EMERGE);
        scheduler.Schedule(3500ms, [this](TaskContext context)
        {
            if (LivingPlayersNear(me, RootsRadius).empty())
                context.Repeat(500ms);
            else
                DoCastAOE(SPELL_ROOTS_STRANGLE, true);
        }).Schedule(25s, [this](TaskContext /*context*/) { me->KillSelf(); });
    }

    void JustDied(Unit* /*killer*/) override
    {
        scheduler.CancelAll();
        for (Player* player : LivingPlayers(me->GetMap()))
            player->RemoveAurasDueToSpell(SPELL_ROOTS_STRANGLE, me->GetGUID());
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// 204611 - Crushing Grip
class spell_dht_crushing_grip : public SpellScript
{
    PrepareSpellScript(spell_dht_crushing_grip);

    // Legion forces the victim onto a seat in Oakheart's hand.
    void NoSeat(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dht_crushing_grip::NoSeat, EFFECT_0, SPELL_EFFECT_FORCE_CAST);
    }
};

class spell_dht_crushing_grip_aura : public AuraScript
{
    PrepareAuraScript(spell_dht_crushing_grip_aura);

    void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
    {
        amount = CalculatePct(amount, GripShare);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dht_crushing_grip_aura::CalculateAmount, EFFECT_1,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};

// 204658 - Crushing Grip, the blow
class spell_dht_crushing_throw : public SpellScript
{
    PrepareSpellScript(spell_dht_crushing_throw);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.clear();
        Creature* caster = GetCaster() ? GetCaster()->ToCreature() : nullptr;
        if (!caster || !caster->IsAIEnabled)
            return;

        if (Unit* farthest = caster->AI()->SelectTarget(SelectTargetMethod::MaxDistance, 0, 60.0f, true))
            for (Player* player : LivingPlayersNear(farthest, ThrowRadius))
                targets.push_back(player);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_dht_crushing_throw::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ALLY);
    }
};

void AddSC_boss_oakheart_dc()
{
    RegisterDHTCreatureAI(boss_oakheart_dc);
    RegisterDHTCreatureAI(npc_dht_strangling_roots);
    RegisterSpellAndAuraScriptPair(spell_dht_crushing_grip, spell_dht_crushing_grip_aura);
    RegisterSpellScript(spell_dht_crushing_throw);
}
