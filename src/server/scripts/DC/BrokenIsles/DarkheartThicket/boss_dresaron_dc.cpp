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
 * Darkheart Thicket: Dresaron (map 1466).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/DarkHeartThicket/boss_dresaron.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_dresaron_dc                   creature 99200
 *   npc_dht_hatespawn_whelpling        creature 101074
 *   spell_dht_breath_of_corruption     spell 191325
 *   spell_dht_breath_hit               spell 191326
 *
 * DC deltas vs LegionCore:
 *   * He looks after the eggs of his nest himself, instead of 105 eggs that watch everybody who moves. No more than
 *     five whelplings (eight on Mythic) are alive at once: bots do not walk round eggs, and the wind drives them over
 *     many.
 *   * Down Draft pushes three times in its eight seconds. A lasting wind (area trigger 6084) does not exist here.
 *   * Breath of Corruption goes at the player it was meant for, without an invisible target on the floor, and each of
 *     its two hits does 60 % of Legion's damage: two full ones would kill a bot that does not step aside.
 *   * The emerald egg of the achievement is left out.
 *
 * What a bot has to do: step out of the breath and of the falling rocks, stay off the eggs, kill the whelplings.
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
enum DresaronTexts
{
    EMOTE_BREATH                    = 0
};

enum DresaronSpells
{
    SPELL_BREATH_OF_CORRUPTION      = 191325,
    SPELL_BREATH_OF_CORRUPTION_HIT  = 191326,
    SPELL_EARTHSHAKING_ROAR         = 199389,
    SPELL_FALLING_ROCKS             = 199458,
    SPELL_DOWN_DRAFT                = 199345,
    SPELL_DOWN_DRAFT_DAMAGE         = 220855,

    // Hatespawn Whelpling
    SPELL_HATESPAWN_DETONATION      = 212797
};

uint32 const BreathShare = 60;                      // percent of Legion's damage
float const NestRadius = 75.0f;
}

struct boss_dresaron_dc : public BossAI
{
    boss_dresaron_dc(Creature* creature) : BossAI(creature, DATA_DRESARON) { }

    void Reset() override
    {
        _Reset();
        _nest.CancelAll();
        ClearTraces();
        RestoreEggs();
    }

    void ScheduleTasks() override
    {
        ScheduleTimedEvent(7s, [this]
        {
            Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true);
            if (!target)
                return;

            SayIfText(me, EMOTE_BREATH);
            FaceNow(me, target);
            DoCast(target, SPELL_BREATH_OF_CORRUPTION);
        }, 27s);
        ScheduleTimedEvent(14s, [this] { DoCastAOE(SPELL_EARTHSHAKING_ROAR); }, 19s);
        ScheduleTimedEvent(20s, [this] { DoCastSelf(SPELL_DOWN_DRAFT); }, 30s);

        // Runs beside his casts, unlike the timers above.
        _nest.Schedule(1s, [this](TaskContext context)
        {
            CheckEggs();
            context.Repeat(500ms);
        });
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        BossAI::OnSpellCast(spell);
        if (spell->Id != SPELL_DOWN_DRAFT)
            return;

        for (Player* player : LivingPlayersNear(me, NestRadius))
            player->CastSpell(player, SPELL_DOWN_DRAFT_DAMAGE, TRIGGERED_FULL_MASK, nullptr, nullptr, me->GetGUID());

        _nest.Schedule(500ms, [this](TaskContext context)
        {
            if (!me->HasAura(SPELL_DOWN_DRAFT))
                return;

            for (Player* player : LivingPlayersNear(me, NestRadius))
                player->KnockbackFrom(me->GetPositionX(), me->GetPositionY(), 8.0f, 3.0f);
            context.Repeat(2500ms);
        });
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_EARTHSHAKING_ROAR)
            me->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
                SPELL_FALLING_ROCKS, true);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        _nest.CancelAll();
        ClearTraces();
        for (Creature* egg : Eggs())
            egg->DespawnOrUnsummon(1s, 604800s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsEngaged())
        {
            if (!CheckInRoom())
                return;

            _nest.Update(diff);
        }

        BossAI::UpdateAI(diff);
    }

private:
    std::list<Creature*> Eggs() const
    {
        std::list<Creature*> eggs;
        me->GetCreatureListWithEntryInGrid(eggs, NPC_CORRUPTED_DRAGON_EGG, 120.0f);
        return eggs;
    }

    void RestoreEggs()
    {
        for (Creature* egg : Eggs())
            if (!egg->IsAlive())
                egg->Respawn(true);
    }

    void CheckEggs()
    {
        uint8 const limit = IsMythic(me) ? 8 : 5;
        for (Player* player : LivingPlayersNear(me, NestRadius))
        {
            uint8 alive = 0;
            for (ObjectGuid const& guid : summons)
                if (Creature* whelpling = ObjectAccessor::GetCreature(*me, guid))
                    if (whelpling->IsAlive())
                        ++alive;

            if (alive >= limit)
                return;

            if (Creature* egg = player->FindNearestCreature(NPC_CORRUPTED_DRAGON_EGG, 1.0f))
            {
                me->SummonCreature(NPC_HATESPAWN_WHELPLING, egg->GetPosition(), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
                egg->KillSelf();
            }
        }
    }

    void ClearTraces()
    {
        me->RemoveDynObject(SPELL_FALLING_ROCKS);
        RemoveAurasFromPlayers(instance, { SPELL_FALLING_ROCKS, SPELL_DOWN_DRAFT_DAMAGE,
            SPELL_BREATH_OF_CORRUPTION_HIT });
    }

    TaskScheduler _nest;
};

struct npc_dht_hatespawn_whelpling : public ScriptedAI
{
    npc_dht_hatespawn_whelpling(Creature* creature) : ScriptedAI(creature) { }

    void JustDied(Unit* /*killer*/) override
    {
        if (IsHeroic())
            DoCastSelf(SPELL_HATESPAWN_DETONATION, true);
    }
};

// 191325 - Breath of Corruption
class spell_dht_breath_of_corruption : public SpellScript
{
    PrepareSpellScript(spell_dht_breath_of_corruption);

    void ToSelf(WorldObject*& target)
    {
        target = GetCaster();
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_dht_breath_of_corruption::ToSelf, EFFECT_1,
            TARGET_UNIT_NEARBY_ENTRY);
    }
};

// 191326 - Breath of Corruption, one hit
class spell_dht_breath_hit : public SpellScript
{
    PrepareSpellScript(spell_dht_breath_hit);

    void HandleHit()
    {
        SetHitDamage(CalculatePct(GetHitDamage(), BreathShare));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_dht_breath_hit::HandleHit);
    }
};

void AddSC_boss_dresaron_dc()
{
    RegisterDHTCreatureAI(boss_dresaron_dc);
    RegisterDHTCreatureAI(npc_dht_hatespawn_whelpling);
    RegisterSpellScript(spell_dht_breath_of_corruption);
    RegisterSpellScript(spell_dht_breath_hit);
}
