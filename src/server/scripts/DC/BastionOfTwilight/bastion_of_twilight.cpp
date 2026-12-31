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

// DarkChaos downport of The Bastion of Twilight's trash and event scripts, from CataTC 4.3.4.
// AC deltas vs the source:
//   * The intro area triggers (at_*_intro, Cata AreaTrigger.dbc) are replaced by the instance's player poll.
//   * The phase-twist stalker keeps its Twilight Phase-Twisters as GUIDs (AC has no JustAppeared: Reset starts it).
//   * Twilight Rupture: the missiles' line stops at the first collision (MovePositionToFirstCollision) instead of
//     CataTC's direct vmap query.
//   * New: the Twilight's Hammer Portals (205950 / 205951) take a heroic raid down to Sinestra's ledge once Cho'gall is
//     DONE (the trap door Cho'gall breaks is closed again after an instance reload).
//   * New: the Twilight Soul Blade's Blade Barrier absorb (84567), after Neltharion's spell_blade_barrier.
//   * TC Register() syntax -> AC "+= ...Fn(...)" hook macros.

#include "GameObject.h"
#include "GameObjectAI.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "bastion_of_twilight.h"
#include <algorithm>
#include <cmath>
#include <list>
#include <vector>

namespace BastionOfTwilight
{
enum PhaseTwist
{
    // Events
    EVENT_REGISTER_TWISTERS = 1,
    EVENT_CHECK_TWISTERS,
    EVENT_PHASE_BURN,

    // Spells
    SPELL_PHASED_BURN = 85799
};

struct npc_bot_invisible_stalker_phase_twist : public ScriptedAI
{
    npc_bot_invisible_stalker_phase_twist(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        _twisters.clear();
        _events.Reset();
        _events.ScheduleEvent(EVENT_REGISTER_TWISTERS, 1s);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_REGISTER_TWISTERS:
                {
                    std::list<Creature*> twisters;
                    me->GetCreatureListWithEntryInGrid(twisters, NPC_TWILIGHT_PHASE_TWISTER, 10.0f);
                    if (twisters.empty()) // not on the grid yet
                    {
                        _events.Repeat(1s);
                        break;
                    }

                    for (Creature* twister : twisters)
                        _twisters.push_back(twister->GetGUID());
                    _events.ScheduleEvent(EVENT_CHECK_TWISTERS, 1s);
                    _events.ScheduleEvent(EVENT_PHASE_BURN, 1s);
                    break;
                }
                case EVENT_CHECK_TWISTERS:
                {
                    bool anyAlive = false;
                    for (ObjectGuid const& guid : _twisters)
                    {
                        Creature* twister = ObjectAccessor::GetCreature(*me, guid);
                        if (twister && twister->IsAlive())
                        {
                            anyAlive = true;
                            break;
                        }
                    }

                    if (!anyAlive)
                    {
                        _events.Reset();
                        me->InterruptNonMeleeSpells(true);
                        me->RemoveAllAuras();
                        me->DespawnOrUnsummon(4s);
                        return;
                    }
                    _events.Repeat(1s);
                    break;
                }
                case EVENT_PHASE_BURN:
                    if (Unit* target = me->SelectNearestTarget(40.0f, true))
                    {
                        DoCast(target, SPELL_PHASED_BURN);
                        _events.Repeat(8s);
                    }
                    else
                        _events.Repeat(1s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
    std::vector<ObjectGuid> _twisters;
};

enum ChogallEvent
{
    // Texts
    SAY_HALFUS_INTRO = 0,
    SAY_HALFUS_DEAD  = 1
};

struct npc_bot_chogall : public NullCreatureAI
{
    npc_bot_chogall(Creature* creature) : NullCreatureAI(creature) { }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_TALK_HALFUS_WYRMBREAKER_INTRO:
                Talk(SAY_HALFUS_INTRO);
                break;
            case ACTION_TALK_HALFUS_WYRMBREAKER_DEAD:
                Talk(SAY_HALFUS_DEAD);
                break;
            default:
                break;
        }
    }
};

enum EvolvedDrakonaar
{
    EVENT_CLEAVE = 1,
    EVENT_TWILIGHT_RUPTURE,
    EVENT_BLADE_TEMPEST,

    SPELL_CLEAVE            = 40504,
    SPELL_TWILIGHT_RUPTURE  = 93377,
    SPELL_BLADE_TEMPEST     = 93373
};

struct npc_bot_evolved_drakonaar : public ScriptedAI
{
    npc_bot_evolved_drakonaar(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_CLEAVE, 9s);
        _events.ScheduleEvent(EVENT_TWILIGHT_RUPTURE, 10s);
        _events.ScheduleEvent(EVENT_BLADE_TEMPEST, 18s);

        // The Drakonaar in the corner starts walking the moving one's path when the moving one is engaged.
        if (uint32 pathId = me->GetWaypointPath())
            if (Creature* drakonaar = me->FindNearestCreature(me->GetEntry(), 200.0f))
                if (!drakonaar->IsInCombat()
                    && drakonaar->GetMotionMaster()->GetCurrentMovementGeneratorType() != WAYPOINT_MOTION_TYPE)
                    drakonaar->GetMotionMaster()->MoveWaypoint(pathId, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CLEAVE:
                    DoCastVictim(SPELL_CLEAVE);
                    _events.Repeat(20s, 21s);
                    break;
                case EVENT_TWILIGHT_RUPTURE:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 45.0f, true, false))
                        DoCast(target, SPELL_TWILIGHT_RUPTURE);
                    else
                        DoCastVictim(SPELL_TWILIGHT_RUPTURE);
                    _events.Repeat(24s, 25s);
                    break;
                case EVENT_BLADE_TEMPEST:
                    DoCastSelf(SPELL_BLADE_TEMPEST);
                    _events.Repeat(22s, 23s);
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
    EventMap _events;
};

// Twilight's Hammer Portal: heroic raids go down to Sinestra once Cho'gall is dead.
struct go_bot_twilights_hammer_portal : public GameObjectAI
{
    go_bot_twilights_hammer_portal(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool /*reportUse*/) override
    {
        InstanceScript* instance = me->GetInstanceScript();
        if (!instance || !me->GetMap()->IsHeroic() || instance->GetBossState(DATA_CHOGALL) != DONE)
            return true;

        player->GetMovementMgr().TeleportTo(MapBastionOfTwilight, SinestraLedgePos.GetPositionX(),
            SinestraLedgePos.GetPositionY(),
            SinestraLedgePos.GetPositionZ(), SinestraLedgePos.GetOrientation());
        return true;
    }
};

enum Spells
{
    SPELL_WYVERN_STING_PERIODIC     = 24336,
    SPELL_TWILIGHT_RUPTURE_MISSILE  = 93378,
    SPELL_RENDING_GALE              = 93277,
    SPELL_ENTOMB                    = 93327,
    SPELL_BURNING_REPRISAL          = 93352,
    SPELL_COLD_TOUCHED              = 93381,
    SPELL_ICY_SHROUD                = 93335
};

// 90488 - Wyvern Sting: the sleep's end starts the poison.
class spell_bot_wyvern_sting : public AuraScript
{
    PrepareAuraScript(spell_bot_wyvern_sting);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WYVERN_STING_PERIODIC });
    }

    void HandleAfterRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
    {
        if (Unit* caster = GetCaster())
        {
            int32 bp = aurEff->GetAmount();
            caster->CastCustomSpell(GetTarget(), SPELL_WYVERN_STING_PERIODIC, &bp, nullptr, nullptr, true);
        }
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_bot_wyvern_sting::HandleAfterRemove, EFFECT_0,
            SPELL_AURA_MOD_STUN,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 93377 - Twilight Rupture: a wavering line of missiles in front of the caster.
class spell_bot_twilight_rupture : public SpellScript
{
    PrepareSpellScript(spell_bot_twilight_rupture);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_TWILIGHT_RUPTURE_MISSILE });
    }

    void HandleDummyEffect(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        float const angleVariance = 0.15f;
        float currentAngle = 0.0f;
        bool left = true;
        for (int32 i = 0; i < GetEffectValue(); ++i)
        {
            if (i >= 3 && !((i - 3) % 5))
                left = !left;

            currentAngle += left ? angleVariance : -angleVariance;

            Position dest = caster->GetPosition();
            caster->MovePositionToFirstCollision(dest, float(i), currentAngle);
            caster->CastSpell(dest.GetPositionX(), dest.GetPositionY(), dest.GetPositionZ(),
                SPELL_TWILIGHT_RUPTURE_MISSILE, true);
        }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_bot_twilight_rupture::HandleDummyEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 93277 Rending Gale removes Entomb, 93327 Entomb removes Rending Gale (Ascendant Council trash).
class spell_bot_cancel_aura : public SpellScript
{
    PrepareSpellScript(spell_bot_cancel_aura);

public:
    explicit spell_bot_cancel_aura(uint32 spellId) : _spellId(spellId) { }

private:
    void HandleAuraCancel(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            target->RemoveAurasDueToSpell(sSpellMgr->GetSpellIdForDifficulty(_spellId, target));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_bot_cancel_aura::HandleAuraCancel, EFFECT_0, SPELL_EFFECT_APPLY_AURA);
    }

    uint32 _spellId;
};

// 93336 - Ward of Combustion: reflects the damage taken as Burning Reprisal (not on the Cold Touched).
class spell_bot_ward_of_combustion : public AuraScript
{
    PrepareAuraScript(spell_bot_ward_of_combustion);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_BURNING_REPRISAL, SPELL_COLD_TOUCHED });
    }

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        return eventInfo.GetDamageInfo() && eventInfo.GetActor() && !eventInfo.GetActor()->HasAura(SPELL_COLD_TOUCHED);
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();
        int32 bp = int32(eventInfo.GetDamageInfo()->GetDamage());
        GetTarget()->CastCustomSpell(eventInfo.GetActor(), SPELL_BURNING_REPRISAL, &bp, nullptr, nullptr, true, nullptr,
            aurEff);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_bot_ward_of_combustion::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_bot_ward_of_combustion::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 93364 - Flame Strike: removes Icy Shroud.
class spell_bot_flame_strike : public SpellScript
{
    PrepareSpellScript(spell_bot_flame_strike);

    void HandleAuraCancel(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            target->RemoveAurasDueToSpell(SPELL_ICY_SHROUD);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_bot_flame_strike::HandleAuraCancel, EFFECT_1, SPELL_EFFECT_DUMMY);
    }
};

// 84567 - Blade Barrier (Twilight Soul Blade): a hit of up to the spell's amount (10000) is reduced to 1 damage, a
// bigger one is not reduced at all (Neltharion's spell_blade_barrier). The shield itself never runs out.
class spell_bot_blade_barrier : public AuraScript
{
    PrepareAuraScript(spell_bot_blade_barrier);

    void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
    {
        // unlimited absorb: Absorb decides per hit
        amount = -1;
    }

    void Absorb(AuraEffect* /*aurEff*/, DamageInfo& dmgInfo, uint32& absorbAmount)
    {
        uint32 const damage = dmgInfo.GetDamage();
        uint32 const threshold = uint32(std::max(GetSpellInfo()->Effects[EFFECT_0].CalcValue(), 0));
        absorbAmount = (damage > 1 && damage <= threshold) ? damage - 1 : 0;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_bot_blade_barrier::CalculateAmount, EFFECT_0,
            SPELL_AURA_SCHOOL_ABSORB);
        OnEffectAbsorb += AuraEffectAbsorbFn(spell_bot_blade_barrier::Absorb, EFFECT_0);
    }
};
}

void AddSC_bastion_of_twilight()
{
    using namespace BastionOfTwilight;
    RegisterBastionOfTwilightCreatureAI(npc_bot_invisible_stalker_phase_twist);
    RegisterBastionOfTwilightCreatureAI(npc_bot_chogall);
    RegisterBastionOfTwilightCreatureAI(npc_bot_evolved_drakonaar);
    RegisterGameObjectAI(go_bot_twilights_hammer_portal);
    RegisterSpellScript(spell_bot_wyvern_sting);
    RegisterSpellScript(spell_bot_twilight_rupture);
    RegisterSpellScriptWithArgs(spell_bot_cancel_aura, "spell_bot_rending_gale", SPELL_ENTOMB);
    RegisterSpellScriptWithArgs(spell_bot_cancel_aura, "spell_bot_entomb", SPELL_RENDING_GALE);
    RegisterSpellScript(spell_bot_ward_of_combustion);
    RegisterSpellScript(spell_bot_flame_strike);
    RegisterSpellScript(spell_bot_blade_barrier);
}
