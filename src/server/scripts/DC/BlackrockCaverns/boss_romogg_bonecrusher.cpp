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

// DarkChaos downport of Rom'ogg Bonecrusher (Blackrock Caverns), from CataTC 4.3.4.
// AC deltas vs the source:
//   * TC Register() syntax              -> AC "+= SpellEffectFn(...)" hook macros
//   * AttackStartEvent (BasicEvent)     -> a lambda on the Angered Earth's own event list
//   * _DespawnAtEvade()                 -> Creature::DespawnOnEvade(30s)
//   * Map::GetHeight(phaseShift, ...)   -> WorldObject::GetMapHeight
//   * achievement Crushing Bones and Cracking Skulls -> not ported (achievements are not)

#include "InstanceScript.h"
#include "Map.h"
#include "PassiveAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "blackrock_caverns.h"

namespace BlackrockCaverns::RomoggBonecrusher
{
enum Texts
{
    SAY_AGGRO                   = 0,
    SAY_SLAY                    = 1,
    SAY_CHAINS_OF_WOE           = 2,
    SAY_DEATH                   = 3,
    SAY_EMOTE_CALL_FOR_HELP     = 4,
    SAY_ANNOUNCE_SKULLCRACKER   = 5
};

enum Spells
{
    // Rom'Ogg Bonecrusher
    SPELL_CALL_FOR_HELP             = 82137,
    SPELL_CHAINS_OF_WOE             = 75539,
    SPELL_QUAKE                     = 75272,
    SPELL_THE_SKULLCRACKER          = 75543,
    SPELL_WOUNDING_STRIKE           = 75571,

    // Chains of Woe
    SPELL_CHAINS_OF_WOE_TELEPORT    = 75437,
    SPELL_CHAINS_OF_WOE_CHANNELED   = 75441
};

enum Events
{
    EVENT_CHAINS_OF_WOE = 1,
    EVENT_QUAKE,
    EVENT_SKULLCRACKER,
    EVENT_WOUNDING_STRIKE
};

struct boss_romogg_bonecrusher : public BossAI
{
    boss_romogg_bonecrusher(Creature* creature) : BossAI(creature, DATA_ROMOGG_BONECRUSHER) { }

    void Reset() override
    {
        _Reset();
        me->SetReactState(REACT_AGGRESSIVE);
        // Raz the Crazed waits in the cage next to Rom'ogg (the instance summons him once)
        instance->SetData(DATA_RAZ_LAST_AREA_INDEX, RAZ_AREA_INDEX_ROMOGG);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        Talk(SAY_AGGRO);
        Talk(SAY_EMOTE_CALL_FOR_HELP);
        DoCastSelf(SPELL_CALL_FOR_HELP);

        events.ScheduleEvent(EVENT_CHAINS_OF_WOE, 30s);
        events.ScheduleEvent(EVENT_WOUNDING_STRIKE, 16s);
        events.ScheduleEvent(EVENT_QUAKE, 24s);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        Talk(SAY_DEATH);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        _EnterEvadeMode(why);
        summons.DespawnAll();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->DespawnOnEvade(30s);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);

        if (summon->GetEntry() != NPC_ANGERED_EARTH)
            return;

        summon->SetReactState(REACT_PASSIVE);
        summon->SetCorpseDelay(5);
        // The event list belongs to the summon itself, so the pointer cannot outlive it
        summon->m_Events.AddEventAtOffset([summon]()
        {
            summon->SetReactState(REACT_AGGRESSIVE);
            if (summon->IsAIEnabled)
                summon->AI()->DoZoneInCombat();
        }, 500ms);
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
                case EVENT_CHAINS_OF_WOE:
                    Talk(SAY_CHAINS_OF_WOE);
                    me->AttackStop();
                    me->SetReactState(REACT_PASSIVE);
                    DoCastSelf(SPELL_CHAINS_OF_WOE);
                    events.ScheduleEvent(EVENT_SKULLCRACKER, 3s);
                    events.Repeat(35s);
                    break;
                case EVENT_SKULLCRACKER:
                    Talk(SAY_ANNOUNCE_SKULLCRACKER);
                    DoCastSelf(SPELL_THE_SKULLCRACKER);
                    me->SetReactState(REACT_AGGRESSIVE);
                    break;
                case EVENT_QUAKE:
                    DoCastSelf(SPELL_QUAKE);
                    events.Repeat(24s);
                    break;
                case EVENT_WOUNDING_STRIKE:
                    DoCastVictim(SPELL_WOUNDING_STRIKE);
                    events.Repeat(13s, 14s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }
};

struct npc_romogg_chains_of_woe : public NullCreatureAI
{
    npc_romogg_chains_of_woe(Creature* creature) : NullCreatureAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetDisplayFromModel(1);
        DoCastSelf(SPELL_CHAINS_OF_WOE_TELEPORT);
        DoCastSelf(SPELL_CHAINS_OF_WOE_CHANNELED);
    }
};

// 75272 - Quake
class spell_romogg_quake : public SpellScript
{
    PrepareSpellScript(spell_romogg_quake);

    void HandleScriptEffect(SpellEffIndex effIndex)
    {
        if (Unit* target = GetHitUnit())
            target->CastSpell(target, uint32(GetSpellInfo()->Effects[effIndex].BasePoints), true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_romogg_quake::HandleScriptEffect, EFFECT_1,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 75539 - Chains of Woe (summon)
class spell_romogg_chains_of_woe : public SpellScript
{
    PrepareSpellScript(spell_romogg_chains_of_woe);

    void SetDest(SpellDestination& dest)
    {
        dest.RelocateOffset({ 0.0f, 0.0f, 1.6f, 0.0f });
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_romogg_chains_of_woe::SetDest, EFFECT_0,
            TARGET_DEST_CASTER_FRONT);
    }
};

// 75437 - Chains of Woe (pulls the players in)
class spell_romogg_chains_of_woe_teleport : public SpellScript
{
    PrepareSpellScript(spell_romogg_chains_of_woe_teleport);

    void HandleScriptEffect(SpellEffIndex effIndex)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (caster && target)
            target->CastSpell(caster, uint32(GetSpellInfo()->Effects[effIndex].BasePoints), true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_romogg_chains_of_woe_teleport::HandleScriptEffect, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 75464 - Chains of Woe (teleport destination)
class spell_romogg_chains_of_woe_teleport_dest : public SpellScript
{
    PrepareSpellScript(spell_romogg_chains_of_woe_teleport_dest);

    void SetDest(SpellDestination& dest)
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        Position pos = dest._position;
        float const dist = 3.0f; // the spell's own radius (3 yards)
        float const angle = pos.GetAngle(caster->GetPositionX(), caster->GetPositionY());
        pos.m_positionX += std::cos(angle) * dist;
        pos.m_positionY += std::sin(angle) * dist;
        pos.m_positionZ = caster->GetMapHeight(pos.GetPositionX(), pos.GetPositionY(), caster->GetPositionZ() + 5.0f);
        dest.Relocate(pos);
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(
            spell_romogg_chains_of_woe_teleport_dest::SetDest, EFFECT_0, TARGET_DEST_TARGET_RADIUS);
    }
};

// 82189 - Chains of Woe (root)
class spell_romogg_chains_of_woe_root : public SpellScript
{
    PrepareSpellScript(spell_romogg_chains_of_woe_root);

    void HandleScriptEffect(SpellEffIndex effIndex)
    {
        if (Unit* target = GetHitUnit())
            target->CastSpell(target, uint32(GetSpellInfo()->Effects[effIndex].BasePoints), true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_romogg_chains_of_woe_root::HandleScriptEffect, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 82137 - Call for Help
class spell_romogg_call_for_help : public SpellScript
{
    PrepareSpellScript(spell_romogg_call_for_help);

    void HandleScriptEffect(SpellEffIndex /*effIndex*/)
    {
        if (Creature* creature = GetHitCreature())
            if (creature->IsAIEnabled)
                creature->AI()->DoZoneInCombat();
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_romogg_call_for_help::HandleScriptEffect, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};
}

void AddSC_boss_romogg_bonecrusher()
{
    using namespace BlackrockCaverns;
    using namespace BlackrockCaverns::RomoggBonecrusher;
    RegisterBlackrockCavernsCreatureAI(boss_romogg_bonecrusher);
    RegisterBlackrockCavernsCreatureAI(npc_romogg_chains_of_woe);
    RegisterSpellScript(spell_romogg_quake);
    RegisterSpellScript(spell_romogg_chains_of_woe);
    RegisterSpellScript(spell_romogg_chains_of_woe_teleport);
    RegisterSpellScript(spell_romogg_chains_of_woe_teleport_dest);
    RegisterSpellScript(spell_romogg_chains_of_woe_root);
    RegisterSpellScript(spell_romogg_call_for_help);
}
