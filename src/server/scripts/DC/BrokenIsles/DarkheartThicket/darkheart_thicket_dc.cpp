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
 * Darkheart Thicket: the enemies on the way (map 1466).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/DarkHeartThicket/darkheart_thicket_trash.cpp and the trash
 * spells of boss_arch_druid_glaidalis.cpp). LegionCore is GPL-2.0-or-later.
 *
 *   npc_dht_rotheart_keeper            creature 99359
 *   npc_dht_vile_mushroom              creature 100960
 *   npc_dht_vilethorn_blossom          creature 99360
 *   npc_dht_root_burst                 creature 101958
 *   spell_dht_charge_line              spells 200769, 201229
 *   spell_dht_frantic_leap             spell 200618
 *   spell_dht_star_shower              spell 200658
 *   spell_dht_nightmare_toxin          spell 200684
 *   spell_dht_curse_of_isolation       spell 201839
 *   spell_dht_tormenting_eye           spell 204243
 *
 * Everything else the enemies do is SmartAI (08_smartai.sql, made from tools/dungeons/1466.py).
 *
 * DC deltas vs LegionCore:
 *   * What the area triggers of the charges, the falling stars and the landing of a leap do in Legion is done by the
 *     spell scripts here.
 *   * The keepers' Corrupted Infusion (Mythic only) is left out: it heals every flower for five percent a second,
 *     which no group of bots gets over.
 *
 * What a bot has to do: walk round the mushrooms, step off the roots' warning, out of the line of a charge.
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
enum TrashSpells
{
    // Rotheart Keeper
    SPELL_VILE_MUSHROOM             = 220369,
    SPELL_MUSHROOM_MODEL            = 198937,
    SPELL_VILE_BURST                = 198916,

    // Vilethorn Blossom
    SPELL_ROOT_BURST_WARNING        = 201129,
    SPELL_ROOT_BURST                = 201123,
    SPELL_ROOT_BURST_VISUAL         = 201145,

    // Crazed Razorbeak and Bloodtainted Fury
    SPELL_PROPELLING_CHARGE         = 200768,
    SPELL_PROPELLING_CHARGE_MOVE    = 200769,
    SPELL_PROPELLING_CHARGE_HIT     = 200771,
    SPELL_BLOOD_ASSAULT             = 201226,
    SPELL_BLOOD_ASSAULT_MOVE        = 201229,
    SPELL_BLOOD_ASSAULT_HIT         = 201227,

    SPELL_FRANTIC_RIP               = 200620,
    SPELL_STAR_SHOWER_HIT           = 204402,
    SPELL_NIGHTMARE_ERUPTION        = 200686,
    SPELL_CURSE_OF_ISOLATION_HIT    = 201842
};

float const MushroomRadius = 6.0f;
}

struct npc_dht_rotheart_keeper : public ScriptedAI
{
    npc_dht_rotheart_keeper(Creature* creature) : ScriptedAI(creature), _mushrooms(creature) { }

    void Reset() override
    {
        scheduler.CancelAll();
        _mushrooms.DespawnAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        scheduler.Schedule(6s, [this](TaskContext context)
        {
            DoCastRandomTarget(SPELL_VILE_MUSHROOM, 0, 55.0f);
            context.Repeat(15s);
        });
    }

    void JustSummoned(Creature* summon) override
    {
        _mushrooms.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _mushrooms.Despawn(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        scheduler.CancelAll();
        _mushrooms.DespawnAll();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);
        DoMeleeAttackIfReady();
    }

private:
    SummonList _mushrooms;
};

// Bursts when somebody comes near it, three seconds after it has grown, or by itself after thirty.
struct npc_dht_vile_mushroom : public ScriptedAI
{
    npc_dht_vile_mushroom(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_MUSHROOM_MODEL, true);
        scheduler.Schedule(3s, [this](TaskContext context)
        {
            if (LivingPlayersNear(me, MushroomRadius).empty())
                context.Repeat(500ms);
            else
                Burst();
        }).Schedule(29s, [this](TaskContext /*context*/) { Burst(); });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void Burst()
    {
        if (_burst)
            return;

        _burst = true;
        me->RemoveAurasDueToSpell(SPELL_MUSHROOM_MODEL);
        DoCastAOE(SPELL_VILE_BURST, true);
        me->DespawnOrUnsummon(1s);
    }

    bool _burst = false;
};

// Stands rooted. Its Root Burst comes up where the warning shows, so whoever has left the place is not hit.
struct npc_dht_vilethorn_blossom : public ScriptedAI
{
    npc_dht_vilethorn_blossom(Creature* creature) : ScriptedAI(creature)
    {
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        scheduler.CancelAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        scheduler.Schedule(5s, 9s, [this](TaskContext context)
        {
            DoCastRandomTarget(SPELL_ROOT_BURST_WARNING, 0, 40.0f, true, true);
            context.Repeat(18s, 22s);
        });
    }

    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() == NPC_ROOT_BURST_STALKER)
            DoCast(summon, SPELL_ROOT_BURST);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);
        DoMeleeAttackIfReady();
    }
};

struct npc_dht_root_burst : public ScriptedAI
{
    npc_dht_root_burst(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_ROOT_BURST_VISUAL, true);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 200769 - Propelling Charge, 201229 - Blood Assault: who stands in the way is hit.
class spell_dht_charge_line : public SpellScript
{
    PrepareSpellScript(spell_dht_charge_line);

    void HandleCast()
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        bool const isBird = GetSpellInfo()->Id == SPELL_PROPELLING_CHARGE_MOVE;
        for (Player* player : PlayersAhead(caster, isBird ? 25.0f : 30.0f, isBird ? 2.0f : 4.0f))
            caster->CastSpell(player, isBird ? SPELL_PROPELLING_CHARGE_HIT : SPELL_BLOOD_ASSAULT_HIT, true);
        caster->RemoveAurasDueToSpell(isBird ? SPELL_PROPELLING_CHARGE : SPELL_BLOOD_ASSAULT);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dht_charge_line::HandleCast);
    }
};

// 200618 - Frantic Leap: the claws come down when the leap ends.
class spell_dht_frantic_leap : public SpellScript
{
    PrepareSpellScript(spell_dht_frantic_leap);

    void HandleHit()
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target)
            return;

        caster->m_Events.AddEventAtOffset([caster, guid = target->GetGUID()]
        {
            Unit* victim = ObjectAccessor::GetUnit(*caster, guid);
            if (caster->IsAlive() && victim && victim->IsAlive())
                caster->CastSpell(victim, SPELL_FRANTIC_RIP, true);
        }, 700ms);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_dht_frantic_leap::HandleHit);
    }
};

// 200658 - Star Shower: a second after the cast the stars fall where the players stood.
class spell_dht_star_shower : public SpellScript
{
    PrepareSpellScript(spell_dht_star_shower);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        caster->m_Events.AddEventAtOffset([caster, place = GetHitUnit()->GetPosition()]
        {
            if (caster->IsAlive())
                caster->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                    SPELL_STAR_SHOWER_HIT, true);
        }, 1s);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dht_star_shower::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 200684 - Nightmare Toxin: whoever is not cured of it breaks out in spiders.
class spell_dht_nightmare_toxin : public AuraScript
{
    PrepareAuraScript(spell_dht_nightmare_toxin);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE || !GetTarget()->IsAlive())
            return;

        if (Unit* caster = GetCaster())
            caster->CastSpell(GetTarget(), SPELL_NIGHTMARE_ERUPTION, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_dht_nightmare_toxin::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 201839 - Curse of Isolation: it burns everybody near its victim.
class spell_dht_curse_of_isolation : public AuraScript
{
    PrepareAuraScript(spell_dht_curse_of_isolation);

    void Tick(AuraEffect const* /*aurEff*/)
    {
        if (Unit* caster = GetCaster())
            caster->CastSpell(GetTarget(), SPELL_CURSE_OF_ISOLATION_HIT, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dht_curse_of_isolation::Tick, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 204243 - Tormenting Eye: fear for whoever had to look into it to the end. An interrupt saves him.
class spell_dht_tormenting_eye : public AuraScript
{
    PrepareAuraScript(spell_dht_tormenting_eye);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        if (Unit* caster = GetCaster())
            caster->CastSpell(GetTarget(), SPELL_TORMENTING_FEAR, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_dht_tormenting_eye::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_darkheart_thicket_dc()
{
    RegisterDHTCreatureAI(npc_dht_rotheart_keeper);
    RegisterDHTCreatureAI(npc_dht_vile_mushroom);
    RegisterDHTCreatureAI(npc_dht_vilethorn_blossom);
    RegisterDHTCreatureAI(npc_dht_root_burst);
    RegisterSpellScript(spell_dht_charge_line);
    RegisterSpellScript(spell_dht_frantic_leap);
    RegisterSpellScript(spell_dht_star_shower);
    RegisterSpellScript(spell_dht_nightmare_toxin);
    RegisterSpellScript(spell_dht_curse_of_isolation);
    RegisterSpellScript(spell_dht_tormenting_eye);
}
