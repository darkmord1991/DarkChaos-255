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
 * Black Rook Hold: the enemies on the way and the blades that fly (map 1501).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/BlackRookHoldDungeon/black_rook_hold.cpp). LegionCore is
 * GPL-2.0-or-later. Everything that casts by the clock alone is SmartAI.
 *
 *   npc_brh_flying_blade               creature 100861
 *   npc_brh_wyrmtongue_scavenger       creature 98792
 *   spell_brh_arrow_barrage            spell 200343
 *   spell_brh_leap                     spells 225962, 214001
 *   spell_brh_internal_rupture         spell 225917
 *   spell_brh_sacrifice_soul           spell 200105
 *   spell_brh_brutal_assault           spell 201139
 *   spell_brh_sic_bats                 spell 203163
 *
 * DC deltas vs LegionCore:
 *   * A leap's blow falls when the leap ends: this core does not cast the spell that a jump triggers.
 *   * A flying blade hits whoever it touches at most every two seconds. Its helper creature serves the Amalgam's
 *     scythe and Kur'talos' glaive alike.
 *   * The third drink (Frenzy Potion) burns the Scavenger down by itself, as in Legion.
 */

#include "Containers.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "black_rook_hold_dc.h"

using namespace BlackRookHold;
using namespace DCLegionFight;

namespace
{
enum TrashSpells
{
    // Wyrmtongue Scavenger
    SPELL_DRINK_ANCIENT_POTION      = 200784,
    SPELL_HYPERACTIVE               = 201064,
    SPELL_HYPERACTIVE_SPIN          = 201063,
    SPELL_BOWLED_OVER               = 201062,
    SPELL_DIZZY                     = 201070,
    SPELL_INDIGESTION               = 200958,
    SPELL_INDIGESTION_BREATH        = 200913,
    SPELL_FRENZY_POTION             = 201061,

    // Swirling Scythe is wider than the glaive
    SPELL_SWIRLING_SCYTHE           = 195254,

    // Risen Archer, Risen Companion, Risen Lancer
    SPELL_ARROW_BARRAGE_CHANNEL     = 200345,
    SPELL_BLOODTHIRSTY_LEAP         = 225962,
    SPELL_BLOODTHIRSTY_LEAP_HIT     = 225963,
    SPELL_RAVENS_DIVE_HIT           = 214002,

    // Rook Spiderling, Ghostly Protector, Wrathguard Bladelord
    SPELL_SOUL_VENOM                = 225909,
    SPELL_SACRIFICE_SOUL_GIFT       = 200099,
    SPELL_BRUTAL_ASSAULT_HIT        = 201141
};

uint32 const POINT_BLADE = 1;
float const ScytheRadius = 3.5f;
float const GlaiveRadius = 2.0f;
float const LeapSpeed = 22.0f;
Seconds const BladePause = 2s;
}

// Flies along the way its caller gives it. With BLADE_RETURNS it goes to and fro until it is taken away.
struct npc_brh_flying_blade : public ScriptedAI
{
    npc_brh_flying_blade(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        _start = me->GetPosition();
        scheduler.Schedule(200ms, [this](TaskContext context)
        {
            Touch();
            context.Repeat(200ms);
        });
    }

    void SetData(uint32 type, uint32 data) override
    {
        switch (type)
        {
            case BLADE_LOOK:
                _radius = data == SPELL_SWIRLING_SCYTHE ? ScytheRadius : GlaiveRadius;
                DoCastSelf(data, true);
                break;
            case BLADE_HIT:
                _hit = data;
                break;
            case BLADE_RETURNS:
                _returns = data != 0;
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_BLADE)
            return;

        if (!_returns)
        {
            me->DespawnOrUnsummon(100ms);
            return;
        }

        // A way that starts inside this call is stopped at once: the MotionMaster resets it after the arrival.
        me->m_Events.AddEventAtOffset([this]()
        {
            Position const next = _start;
            _start = me->GetPosition();
            me->GetMotionMaster()->MovePoint(POINT_BLADE, next, FORCED_MOVEMENT_NONE, 14.0f, false);
        }, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void Touch()
    {
        if (!_hit)
            return;

        for (Player* player : LivingPlayersNear(me, _radius + 0.5f))
        {
            if (_touched.count(player->GetGUID()))
                continue;

            _touched.insert(player->GetGUID());
            scheduler.Schedule(BladePause, [this, guid = player->GetGUID()](TaskContext /*context*/)
            {
                _touched.erase(guid);
            });
            DoCast(player, _hit, true);
        }
    }

    GuidSet _touched;
    Position _start;
    uint32 _hit = 0;
    float _radius = GlaiveRadius;
    bool _returns = false;
};

// At two thirds of its health it drinks one of three potions.
struct npc_brh_wyrmtongue_scavenger : public ScriptedAI
{
    npc_brh_wyrmtongue_scavenger(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        scheduler.CancelAll();
        _drank = false;
        _rolling = false;
        _bowled.clear();
        me->SetReactState(REACT_AGGRESSIVE);
        for (uint32 spellId : { SPELL_HYPERACTIVE, SPELL_HYPERACTIVE_SPIN, SPELL_INDIGESTION, SPELL_FRENZY_POTION })
            me->RemoveAurasDueToSpell(spellId);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*schoolMask*/) override
    {
        if (_drank || !me->IsEngaged() || !me->HealthBelowPctDamaged(66, damage) || damage >= me->GetHealth())
            return;

        _drank = true;
        scheduler.Schedule(1ms, [this](TaskContext /*context*/) { DoCastSelf(SPELL_DRINK_ANCIENT_POTION); })
            .Schedule(3500ms, [this](TaskContext /*context*/) { FeelPotion(); });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim() && !_rolling)
            return;

        scheduler.Update(diff);
        if (!_rolling)
            DoMeleeAttackIfReady();
    }

private:
    void FeelPotion()
    {
        me->RemoveAurasDueToSpell(SPELL_DRINK_ANCIENT_POTION);
        switch (urand(0, 2))
        {
            case 0:
                DoCastSelf(SPELL_HYPERACTIVE, true);
                scheduler.Schedule(1s, [this](TaskContext context)
                {
                    DoCastSelf(SPELL_HYPERACTIVE_SPIN);
                    context.Schedule(3200ms, [this](TaskContext /*context*/) { Roll(); });
                    context.Repeat(22s);
                });
                break;
            case 1:
                DoCastSelf(SPELL_INDIGESTION, true);
                scheduler.Schedule(1s, [this](TaskContext context)
                {
                    DoCastVictim(SPELL_INDIGESTION_BREATH);
                    context.Repeat(14s);
                });
                break;
            default:
                DoCastSelf(SPELL_FRENZY_POTION, true);
                break;
        }
    }

    // Seven seconds through whoever stands in its way, then it has to sit down.
    void Roll()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true);
        if (!target || !me->HasAura(SPELL_HYPERACTIVE_SPIN))
            return;

        _rolling = true;
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->MoveFollow(target, 0.0f, 0.0f);
        scheduler.Schedule(200ms, [this](TaskContext context)
        {
            for (Player* player : LivingPlayersNear(me, 2.5f))
                if (_bowled.insert(player->GetGUID()).second)
                    DoCast(player, SPELL_BOWLED_OVER, true);
            if (context.GetRepeatCounter() < 35)
            {
                context.Repeat(200ms);
                return;
            }

            _bowled.clear();
            _rolling = false;
            me->RemoveAurasDueToSpell(SPELL_HYPERACTIVE_SPIN);
            me->GetMotionMaster()->Clear();
            me->SetReactState(REACT_AGGRESSIVE);
            DoCastSelf(SPELL_DIZZY, true);
        });
    }

    GuidSet _bowled;
    bool _drank = false;
    bool _rolling = false;
};

// 200343 - Arrow Barrage: he jumps closer, then the arrows fly for five seconds.
class spell_brh_arrow_barrage : public SpellScript
{
    PrepareSpellScript(spell_brh_arrow_barrage);

    void HandleCast()
    {
        Unit* caster = GetCaster();
        Unit* target = GetExplTargetUnit();
        if (!caster || !target)
            return;

        caster->m_Events.AddEventAtOffset([caster, guid = target->GetGUID()]
        {
            if (!caster->IsAlive() || !caster->IsInCombat())
                return;

            if (Unit* victim = ObjectAccessor::GetUnit(*caster, guid))
                FaceNow(caster, victim);
            caster->CastSpell(caster, SPELL_ARROW_BARRAGE_CHANNEL, false);
        }, 800ms);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_brh_arrow_barrage::HandleCast);
    }
};

// 225962 - Bloodthirsty Leap, 214001 - Raven's Dive: the blow falls where the leap ends.
class spell_brh_leap : public SpellScript
{
    PrepareSpellScript(spell_brh_leap);

    void HandleCast()
    {
        Unit* caster = GetCaster();
        WorldLocation const* dest = GetExplTargetDest();
        Unit* target = GetExplTargetUnit();
        if (!caster || (!dest && !target))
            return;

        Position const place = dest ? dest->GetPosition() : target->GetPosition();
        uint32 const blow = GetSpellInfo()->Id == SPELL_BLOODTHIRSTY_LEAP ? SPELL_BLOODTHIRSTY_LEAP_HIT
            : SPELL_RAVENS_DIVE_HIT;
        float const flight = std::clamp(caster->GetExactDist(place) / LeapSpeed + 0.2f, 0.5f, 2.2f);
        caster->m_Events.AddEventAtOffset([caster, place, blow]
        {
            if (caster->IsAlive())
                caster->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), blow, true);
        }, Milliseconds(uint32(flight * 1000.0f)));
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_brh_leap::HandleCast);
    }
};

// 225917 - Internal Rupture: a dying spiderling leaves its venom on whoever stands beside it.
class spell_brh_internal_rupture : public SpellScript
{
    PrepareSpellScript(spell_brh_internal_rupture);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (Unit* caster = GetCaster())
            caster->CastSpell(GetHitUnit(), SPELL_SOUL_VENOM, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_brh_internal_rupture::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 200105 - Sacrifice Soul: his friends take less for as long as he takes more.
class spell_brh_sacrifice_soul : public AuraScript
{
    PrepareAuraScript(spell_brh_sacrifice_soul);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->CastSpell(GetTarget(), SPELL_SACRIFICE_SOUL_GIFT, true);
        GetTarget()->RemoveAurasDueToSpell(SPELL_SACRIFICE_SOUL_GIFT);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        std::list<Creature*> friends;
        std::vector<uint32> const entries = { NPC_GHOSTLY_RETAINER, NPC_GHOSTLY_PROTECTOR, NPC_GHOSTLY_COUNCILOR };
        GetTarget()->GetCreatureListWithEntryInGrid(friends, entries, 60.0f);
        for (Creature* creature : friends)
            creature->RemoveAurasDueToSpell(SPELL_SACRIFICE_SOUL_GIFT, GetTarget()->GetGUID());
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_brh_sacrifice_soul::HandleApply, EFFECT_0,
            SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_brh_sacrifice_soul::HandleRemove, EFFECT_0,
            SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, AURA_EFFECT_HANDLE_REAL);
    }
};

// 201139 - Brutal Assault: four blows on whoever he fights.
class spell_brh_brutal_assault : public AuraScript
{
    PrepareAuraScript(spell_brh_brutal_assault);

    void Tick(AuraEffect const* /*aurEff*/)
    {
        Unit* victim = GetTarget()->GetVictim();
        if (victim && GetTarget()->IsWithinDist(victim, 10.0f))
            GetTarget()->CastSpell(victim, SPELL_BRUTAL_ASSAULT_HIT, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_brh_brutal_assault::Tick, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 203163 - Sic Bats!: the pups go for the one he points at.
class spell_brh_sic_bats : public SpellScript
{
    PrepareSpellScript(spell_brh_sic_bats);

    void HandleHit()
    {
        Unit* target = GetHitUnit();
        if (!GetCaster() || !target)
            return;

        std::list<Creature*> pups;
        GetCaster()->GetCreatureListWithEntryInGrid(pups, NPC_FEL_BAT_PUP, 30.0f);
        for (Creature* pup : pups)
        {
            if (!pup->IsAlive() || !pup->IsAIEnabled || !pup->HasReactState(REACT_AGGRESSIVE))
                continue;

            pup->GetThreatMgr().ResetAllThreat();
            pup->GetThreatMgr().AddThreat(target, 5000.0f);
            pup->AI()->AttackStart(target);
        }
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_brh_sic_bats::HandleHit);
    }
};

void AddSC_black_rook_hold_dc()
{
    RegisterBRHCreatureAI(npc_brh_flying_blade);
    RegisterBRHCreatureAI(npc_brh_wyrmtongue_scavenger);
    RegisterSpellScript(spell_brh_arrow_barrage);
    RegisterSpellScript(spell_brh_leap);
    RegisterSpellScript(spell_brh_internal_rupture);
    RegisterSpellScript(spell_brh_sacrifice_soul);
    RegisterSpellScript(spell_brh_brutal_assault);
    RegisterSpellScript(spell_brh_sic_bats);
}
