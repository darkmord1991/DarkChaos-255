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
 * World boss of the Timeless Isle: Ordos, Fire-God of the Yaungol.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/TimelessIsle/boss_ordos.cpp at
 * 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_ordos_dc                        creature 72057
 *   npc_ordos_ancient_flame_dc           creature 72059
 *   spell_ordos_magma_crush_dc           spell 144688
 *   spell_ordos_burning_soul_dc          spell 144689 (+ aura)
 *   spell_ordos_burning_soul_blast_dc    spell 144690
 *
 * MoP lets only the bearers of a legendary cloak to him and sends the others back. Here everybody may fight him: that
 * check is left out, and the doors of his place are not closed.
 *
 *   - Magma Crush: one blow, shared by everybody within 20 yards of the victim
 *   - Burning Soul: three players burn for ten seconds and explode, 8 yards
 *   - Pool of Fire: a burning place for three minutes, so the fight has to move
 *   - Ancient Flame: burns whoever is nearest, for a minute
 *   - Eternal Agony: the end of the fight. MoP starts it after five minutes; his health here is meant for 25 to 40
 *     players of one level with him, so they get eight.
 *
 * Bots: they do not carry the burning away and do not leave a pool. A burning bot explodes with half the strength on
 * players, and the pool is thrown at a player who can walk out of it, or not at all.
 */

#include "CreatureScript.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "world_bosses_dc.h"

using namespace DCPandariaWB;

namespace
{
enum OrdosSpells : uint32
{
    SPELL_MAGMA_CRUSH           = 144688,
    SPELL_BURNING_SOUL          = 144689,
    SPELL_BURNING_SOUL_BLAST    = 144690,
    SPELL_ANCIENT_FLAME         = 144691,
    SPELL_POOL_OF_FIRE          = 144692,
    SPELL_ANCIENT_FLAME_SUMMON  = 144695,
    SPELL_ETERNAL_AGONY         = 144696
};

enum OrdosTexts
{
    SAY_AGGRO                   = 0,
    SAY_IDLE                    = 1,        // to 3
    SAY_DEATH                   = 4,
    SAY_KILL                    = 5,
    SAY_POOL_OF_FIRE            = 6,
    SAY_ANCIENT_FLAME           = 7,
    SAY_BURNING_SOUL            = 8,
    SAY_ETERNAL_AGONY           = 9
};

enum OrdosEvents
{
    EVENT_MAGMA_CRUSH           = 1,
    EVENT_BURNING_SOUL,
    EVENT_POOL_OF_FIRE,
    EVENT_ANCIENT_FLAME,
    EVENT_ETERNAL_AGONY
};

// The highest share of one player, whatever the number of players: three quarters of the health at level 230
constexpr int32 MagmaCrushMost = 68000;
}

struct boss_ordos_dc : public PandariaBossAI
{
    boss_ordos_dc(Creature* creature) : PandariaBossAI(creature, { 100.0f, 80.0f, 20.0f }) { }

    void StartFight() override
    {
        DCPandaria::SayIfText(me, SAY_AGGRO);
        events.ScheduleEvent(EVENT_MAGMA_CRUSH, 9500ms);
        events.ScheduleEvent(EVENT_BURNING_SOUL, 20500ms);
        events.ScheduleEvent(EVENT_POOL_OF_FIRE, 27s);
        events.ScheduleEvent(EVENT_ANCIENT_FLAME, 40s);
        events.ScheduleEvent(EVENT_ETERNAL_AGONY, 8min);
    }

    void EndFight(bool won) override
    {
        me->RemoveAllDynObjects();
        if (won)
            DCPandaria::SayIfText(me, SAY_DEATH);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SAY_KILL);
    }

    // He speaks of his pain to whoever is near
    void UpdateIdle(uint32 diff) override
    {
        _idleIn -= int32(diff);
        if (_idleIn > 0)
            return;

        _idleIn = int32(urand(90, 180)) * IN_MILLISECONDS;
        if (!PlayersNear(me, 60.0f).empty())
            DCPandaria::SayIfText(me, uint8(SAY_IDLE + urand(0, 2)));
    }

    void RunEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_MAGMA_CRUSH:
                DoCastVictim(SPELL_MAGMA_CRUSH);
                events.ScheduleEvent(EVENT_MAGMA_CRUSH, 15s);
                break;
            case EVENT_BURNING_SOUL:
                DCPandaria::SayIfText(me, SAY_BURNING_SOUL);
                DoCastSelf(SPELL_BURNING_SOUL);
                events.ScheduleEvent(EVENT_BURNING_SOUL, 29s);
                break;
            case EVENT_POOL_OF_FIRE:
                if (Unit* target = PoolTarget())
                {
                    DCPandaria::SayIfText(me, SAY_POOL_OF_FIRE);
                    DoCast(target, SPELL_POOL_OF_FIRE);
                }
                events.ScheduleEvent(EVENT_POOL_OF_FIRE, 31s);
                break;
            case EVENT_ANCIENT_FLAME:
                DCPandaria::SayIfText(me, SAY_ANCIENT_FLAME);
                DoCastSelf(SPELL_ANCIENT_FLAME_SUMMON);
                events.ScheduleEvent(EVENT_ANCIENT_FLAME, 42s);
                break;
            case EVENT_ETERNAL_AGONY:
                DCPandaria::SayIfText(me, SAY_ETERNAL_AGONY);
                DoCastSelf(SPELL_ETERNAL_AGONY);
                events.ScheduleEvent(EVENT_ETERNAL_AGONY, 20s);
                break;
            default:
                break;
        }
    }

private:
    // MoP: the place of the victim. A bot would stand in it for three minutes.
    Unit* PoolTarget()
    {
        Unit* victim = me->GetVictim();
        if (victim && !IsBot(victim))
            return victim;

        for (Player* player : PickVictims(me, 60.0f, MAXRAIDSIZE))
            if (!IsBot(player))
                return player;

        return nullptr;
    }

    int32 _idleIn = 30000;
};

struct npc_ordos_ancient_flame_dc : public PropAI
{
    npc_ordos_ancient_flame_dc(Creature* creature) : PropAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_ANCIENT_FLAME);
    }
};

// 144688 - Magma Crush
class spell_ordos_magma_crush_dc : public SpellScript
{
    PrepareSpellScript(spell_ordos_magma_crush_dc);

    void CountTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });
        _count = std::max<int32>(1, int32(targets.size()));
    }

    void SplitDamage(SpellEffIndex /*effIndex*/)
    {
        int32 const share = std::min(GetHitDamage() / _count, MagmaCrushMost);
        SetHitDamage(SpareBot(GetHitUnit(), share, 50));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ordos_magma_crush_dc::CountTargets, EFFECT_0,
            TARGET_UNIT_DEST_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_ordos_magma_crush_dc::SplitDamage, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }

    int32 _count = 1;
};

// 144689 - Burning Soul: three players, not the one who fights him
class spell_ordos_burning_soul_dc : public SpellScript
{
    PrepareSpellScript(spell_ordos_burning_soul_dc);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        KeepFighters(targets, GetCaster());
        targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });
        Unit const* victim = GetCaster()->GetVictim();
        if (targets.size() > 3)
            targets.remove_if([victim](WorldObject* target) { return target == victim; });
        Acore::Containers::RandomResize(targets, 3);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ordos_burning_soul_dc::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

class spell_ordos_burning_soul_dc_aura : public AuraScript
{
    PrepareAuraScript(spell_ordos_burning_soul_dc_aura);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        AuraRemoveMode const mode = GetTargetApplication()->GetRemoveMode();
        if (mode != AURA_REMOVE_BY_EXPIRE && mode != AURA_REMOVE_BY_ENEMY_SPELL)
            return;

        if (Unit* caster = GetCaster())
            if (caster->IsAlive() && caster->IsInCombat())
                caster->CastSpell(GetTarget(), SPELL_BURNING_SOUL_BLAST, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_ordos_burning_soul_dc_aura::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 144690 - Burning Soul, the explosion: on the others, the burning one has had his ten seconds
class spell_ordos_burning_soul_blast_dc : public SpellScript
{
    PrepareSpellScript(spell_ordos_burning_soul_blast_dc);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove(GetExplTargetUnit());
    }

    void HandleHit(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        Unit* burning = GetExplTargetUnit();
        int32 const damage = burning && IsBot(burning) ? GetHitDamage() / 2 : GetHitDamage();
        SetHitDamage(SpareBot(target, damage));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ordos_burning_soul_blast_dc::FilterTargets,
            EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ordos_burning_soul_blast_dc::FilterTargets,
            EFFECT_1, TARGET_UNIT_DEST_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_ordos_burning_soul_blast_dc::HandleHit, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

void AddSC_boss_ordos_dc()
{
    RegisterCreatureAI(boss_ordos_dc);
    RegisterCreatureAI(npc_ordos_ancient_flame_dc);
    RegisterSpellScript(spell_ordos_magma_crush_dc);
    RegisterSpellAndAuraScriptPair(spell_ordos_burning_soul_dc, spell_ordos_burning_soul_dc_aura);
    RegisterSpellScript(spell_ordos_burning_soul_blast_dc);
}
