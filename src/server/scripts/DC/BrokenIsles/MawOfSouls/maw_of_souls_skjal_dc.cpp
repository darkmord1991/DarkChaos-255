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
 * Maw of Souls (map 1492): Skjal, who guards the way to Helya, and three spells of the crew.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/MawofSouls/boss_helya.cpp, boss_harbaron.cpp,
 * instance_maw_of_souls.cpp). LegionCore is GPL-2.0-or-later.
 *
 *   npc_mos_skjal                      creature 99307
 *   spell_mos_defiant_strike           spell 195031
 *   spell_mos_brackwater_blast         spell 200208
 *   spell_mos_fracture                 spell 198752
 *
 * What a player has to do: kill the skeletons that keep coming, stand apart when he steps through the veil. Bots do
 * the first by themselves.
 *
 * DC deltas vs LegionCore:
 *   * Skjal's death is saved; with him dead the fog on the way to Helya stays open.
 *   * Defiant Strike and Fracture are areas in front of the caster, worked out here step by step.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "maw_of_souls_dc.h"

namespace MawOfSouls::Skjal
{
enum Texts
{
    SAY_APPEAR                      = 0,
    SAY_CALL                        = 1,
    SAY_DEATH                       = 2
};

enum Spells
{
    SPELL_GIVE_NO_QUARTER           = 196885,
    SPELL_GIVE_NO_QUARTER_DAMAGE    = 198330,
    SPELL_DEBILITATING_SHOUT        = 195293,
    SPELL_BIND                      = 195279,

    // Seacursed Soulkeeper
    SPELL_DEFIANT_STRIKE_1          = 195033,
    SPELL_DEFIANT_STRIKE_2          = 195035,
    SPELL_DEFIANT_STRIKE_3          = 195038,
    SPELL_DEFIANT_STRIKE_END        = 195036,

    // Seacursed Soulkeeper
    SPELL_BRACKWATER_BLAST          = 201397,

    // Seacursed Slaver
    SPELL_FRACTURE_STEP             = 198891
};

enum Events
{
    EVENT_CHECK_PLACE               = 1,
    EVENT_WARRIORS,
    EVENT_SORCERERS,
    EVENT_GIVE_NO_QUARTER,
    EVENT_DEBILITATING_SHOUT,
    EVENT_BIND
};

Position const LeftStairs       = { 2942.57f, 886.99f, 537.76f, 4.71f };
Position const RightStairs      = { 2924.55f, 887.20f, 537.65f, 4.71f };
float const Leash               = 60.0f;
float const DeckFloor           = 530.0f;

// 99307 - Skjal. The instance summons him when Harbaron is dead.
struct npc_mos_skjal : public BossAI
{
    npc_mos_skjal(Creature* creature) : BossAI(creature, DATA_SKJAL) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        SayIfText(me, SAY_APPEAR);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        events.ScheduleEvent(EVENT_CHECK_PLACE, 2s);
        events.ScheduleEvent(EVENT_WARRIORS, 1s);
        events.ScheduleEvent(EVENT_GIVE_NO_QUARTER, 7s);
        events.ScheduleEvent(EVENT_SORCERERS, 10s);
        events.ScheduleEvent(EVENT_DEBILITATING_SHOUT, 13s);
        events.ScheduleEvent(EVENT_BIND, 17s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        SayIfText(me, SAY_DEATH);
        _JustDied();
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_GIVE_NO_QUARTER || target == me)
            return;

        me->NearTeleportTo(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
            me->GetOrientation());
        DoCastSelf(SPELL_GIVE_NO_QUARTER_DAMAGE, true);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CHECK_PLACE:
                if (me->GetPositionZ() < DeckFloor || me->GetExactDist2d(me->GetHomePosition()) > Leash
                    || !IsAnybodyNear(me->GetMap(), me->GetHomePosition(), Leash, DeckFloor))
                {
                    EnterEvadeMode(EVADE_REASON_BOUNDARY);
                    return;
                }
                events.Repeat(2s);
                break;
            case EVENT_WARRIORS:
                Call(NPC_SKELETAL_WARRIOR);
                events.Repeat(18s);
                break;
            case EVENT_SORCERERS:
                SayIfText(me, SAY_CALL);
                Call(NPC_SKELETAL_SORCERER);
                events.Repeat(18s);
                break;
            case EVENT_GIVE_NO_QUARTER:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true))
                    DoCast(target, SPELL_GIVE_NO_QUARTER);
                events.Repeat(13s);
                break;
            case EVENT_DEBILITATING_SHOUT:
                DoCastSelf(SPELL_DEBILITATING_SHOUT);
                events.Repeat(13s);
                break;
            case EVENT_BIND:
                DoCastVictim(SPELL_BIND);
                events.Repeat(13s);
                break;
            default:
                break;
        }
    }

private:
    void Call(uint32 entry)
    {
        for (Position const& place : { LeftStairs, RightStairs })
            me->SummonCreature(entry, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10 * IN_MILLISECONDS);
    }
};

// 195031 - Defiant Strike: three cuts on the way and a last one, each an area around the caster.
class spell_mos_defiant_strike : public AuraScript
{
    PrepareAuraScript(spell_mos_defiant_strike);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DEFIANT_STRIKE_1, SPELL_DEFIANT_STRIKE_2, SPELL_DEFIANT_STRIKE_3,
            SPELL_DEFIANT_STRIKE_END });
    }

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        PreventDefaultAction();
        uint32 spellId = SPELL_DEFIANT_STRIKE_END;
        switch (aurEff->GetTickNumber())
        {
            case 1:
                spellId = SPELL_DEFIANT_STRIKE_1;
                break;
            case 2:
                spellId = SPELL_DEFIANT_STRIKE_2;
                break;
            case 3:
                spellId = SPELL_DEFIANT_STRIKE_3;
                break;
            case 4:
                break;
            default:
                return;
        }

        GetTarget()->CastSpell(GetTarget(), spellId, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_mos_defiant_strike::HandlePeriodic, EFFECT_1,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 200208 - Brackwater Blast: when the mark runs out, the water bursts around whoever wears it.
class spell_mos_brackwater_blast : public AuraScript
{
    PrepareAuraScript(spell_mos_brackwater_blast);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_BRACKWATER_BLAST });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        if (Unit* caster = GetCaster())
            caster->CastSpell(GetTarget(), SPELL_BRACKWATER_BLAST, true);
    }

    void Register() override
    {
        OnEffectRemove += AuraEffectRemoveFn(spell_mos_brackwater_blast::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 198752 - Fracture: the ground breaks in a line before the caster, eight steps of three yards.
class spell_mos_fracture : public SpellScript
{
    PrepareSpellScript(spell_mos_fracture);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_FRACTURE_STEP });
    }

    void HandleAfterCast()
    {
        Unit* caster = GetCaster();
        float const angle = caster->GetOrientation();
        for (uint8 i = 1; i <= 8; ++i)
        {
            float const x = caster->GetPositionX() + 3.0f * i * std::cos(angle);
            float const y = caster->GetPositionY() + 3.0f * i * std::sin(angle);
            float const z = caster->GetMap()->GetHeight(caster->GetPhaseMask(), x, y, caster->GetPositionZ() + 3.0f);
            if (std::fabs(z - caster->GetPositionZ()) > 6.0f)
                return;

            caster->CastSpell(x, y, z, SPELL_FRACTURE_STEP, true);
        }
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_mos_fracture::HandleAfterCast);
    }
};
}

void AddSC_maw_of_souls_skjal_dc()
{
    using namespace MawOfSouls;
    using namespace MawOfSouls::Skjal;

    RegisterMOSCreatureAI(npc_mos_skjal);
    RegisterSpellScript(spell_mos_defiant_strike);
    RegisterSpellScript(spell_mos_brackwater_blast);
    RegisterSpellScript(spell_mos_fracture);
}
