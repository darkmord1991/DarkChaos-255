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
 * The Emerald Nightmare - the creatures between the bosses, and spells that several files need
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheEmeraldNightmare/), GPL-2.0-or-later; Rothos, the fog and
 * the splitting spells after ArgusCore (BrokenIsles/EmeraldNightmare/), GPL-2.0-or-later.
 *
 *   npc_en_rothos_dc                   creature 111852
 *   npc_en_nightmare_fog_dc            creature 111535
 *   spell_en_shared_damage_dc          spell 197969, 197980, 223650
 *   spell_en_befoulment_dc             spell 222719
 *   spell_en_hateful_rebuke_dc         spell 222082
 *
 * All others of them have SmartAI scripts in the data.
 *
 * DC deltas vs the sources:
 *   * The fog puts nobody to sleep and calls no beast; it hurts who walks into it.
 *   * A bot takes at most a third of its health from a hit that a crowd should share.
 */

#include "ObjectMgr.h"
#include "emerald_nightmare_dc.h"

using namespace EmeraldNightmare;
using namespace DCNightmare;

void DCNightmare::LookLike(Creature* creature, uint32 entry)
{
    if (CreatureTemplate const* other = sObjectMgr->GetCreatureTemplate(entry))
        if (CreatureModel const* model = other->GetRandomValidModel())
            creature->SetDisplayId(model->CreatureDisplayID);
}

namespace
{
enum TrashSpells
{
    // Rothos
    SPELL_VOLATILE_INFECTION        = 223697,
    SPELL_ROTHOS_GLOOM              = 223201,
    SPELL_ROTHOS_FOG                = 205337,       // look
    SPELL_ROTHOS_FOG_HIT            = 205341,

    SPELL_NIGHTMARE_FOG             = 222115,       // look
    SPELL_NIGHTMARE_FOG_HIT         = 225263,

    SPELL_BEFOULMENT_BURST          = 222760,
    SPELL_HATEFUL_REBUKE_MISSILE    = 222085
};

enum TrashEvents
{
    EVENT_VOLATILE_INFECTION        = 1,
    EVENT_GLOOM,
    EVENT_SEEPING_FOG
};
}

// The drake above the lair of the dragons.
struct npc_en_rothos_dc : public NightmareAddAI
{
    npc_en_rothos_dc(Creature* creature) : NightmareAddAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_VOLATILE_INFECTION, 8s);
        events.ScheduleEvent(EVENT_SEEPING_FOG, 12s);
        events.ScheduleEvent(EVENT_GLOOM, 5s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_VOLATILE_INFECTION:
                DoCastSelf(SPELL_VOLATILE_INFECTION);
                events.ScheduleEvent(EVENT_VOLATILE_INFECTION, 15s);
                break;
            case EVENT_SEEPING_FOG:
                for (Player* player : PickVictims(me, 60.0f, 1))
                    PlacePool(me, player->GetPosition(), 5.0f, 30s, SPELL_ROTHOS_FOG, SPELL_ROTHOS_FOG_HIT, 4);
                events.ScheduleEvent(EVENT_SEEPING_FOG, 12s);
                break;
            case EVENT_GLOOM:
                for (Player* player : PickVictims(me, 60.0f, 1))
                    DropGloom(player->GetPosition());
                events.ScheduleEvent(EVENT_GLOOM, 7s);
                break;
            default:
                break;
        }
    }

private:
    void DropGloom(Position const& place)
    {
        PlaceMark(me, place, 2s, VISUAL_DARK_ZONE);
        Pulse(me, 2s, [place](Unit* unit)
        {
            if (unit->IsAlive())
                for (Player* player : GetFighters(unit->GetMap(), place, 8.0f))
                    StrikeSparing(unit, player, SPELL_ROTHOS_GLOOM, 10);
            return false;
        });
    }
};

// A bank of fog that drifts over the way.
struct npc_en_nightmare_fog_dc : public ScriptedAI
{
    npc_en_nightmare_fog_dc(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() override
    {
        if (!me->HasAura(SPELL_NIGHTMARE_FOG))
            me->AddAura(SPELL_NIGHTMARE_FOG, me);
    }

    void AttackStart(Unit* /*who*/) override { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 1500)
            return;

        _timer = 0;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 7.0f))
            if (std::abs(player->GetPositionZ() - me->GetPositionZ()) < 6.0f)
                HoldAura(me, player, SPELL_NIGHTMARE_FOG_HIT, 4s);
    }

private:
    uint32 _timer = 0;
};

// 197969 - Roaring Cacophony, 197980 - Nightmarish Cacophony, 223650 - Haunting Burst: one amount for all it hits.
class spell_en_shared_damage_dc : public SpellScript
{
    PrepareSpellScript(spell_en_shared_damage_dc);

    void CountTargets(std::list<WorldObject*>& targets)
    {
        _count = std::max<std::size_t>(1, std::count_if(targets.begin(), targets.end(),
            [](WorldObject const* target) { return target->IsPlayer(); }));
    }

    void Share(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage() / int32(_count), 35));
    }

    void Register() override
    {
        // Around the caster or around a place: each of the spells has its own.
        SpellInfo const* spellInfo = sSpellMgr->AssertSpellInfo(m_scriptSpellId);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_en_shared_damage_dc::CountTargets, EFFECT_0,
            spellInfo->Effects[EFFECT_0].TargetB.GetTarget());
        OnEffectHitTarget += SpellEffectFn(spell_en_shared_damage_dc::Share, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }

private:
    std::size_t _count = 1;
};

// 222719 - Befoulment: roots a player; after 15 seconds everybody beside takes a part of the burst.
class spell_en_befoulment_dc : public AuraScript
{
    PrepareAuraScript(spell_en_befoulment_dc);

    void Burst(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE || !target->IsAlive())
            return;

        std::vector<Player*> const players = GetFighters(target->GetMap(), target->GetPosition(), 10.0f);
        if (players.empty())
            return;

        Unit* caster = GetCaster() ? GetCaster() : target;
        int32 const amount = ValueOf(caster, SPELL_BEFOULMENT_BURST) / int32(players.size());
        for (Player* player : players)
            StrikeFor(caster, player, SPELL_BEFOULMENT_BURST, SpareBot(player, amount, 35));
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_en_befoulment_dc::Burst, EFFECT_0, SPELL_AURA_MOD_ROOT,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 222082 - Hateful Rebuke: a missile for every player around.
class spell_en_hateful_rebuke_dc : public SpellScript
{
    PrepareSpellScript(spell_en_hateful_rebuke_dc);

    void Launch(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            GetCaster()->CastSpell(target, SPELL_HATEFUL_REBUKE_MISSILE, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_en_hateful_rebuke_dc::Launch, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_dc_emerald_nightmare()
{
    RegisterNightmareCreatureAI(npc_en_rothos_dc);
    RegisterNightmareCreatureAI(npc_en_nightmare_fog_dc);
    RegisterSpellScript(spell_en_shared_damage_dc);
    RegisterSpellScript(spell_en_befoulment_dc);
    RegisterSpellScript(spell_en_hateful_rebuke_dc);
}
