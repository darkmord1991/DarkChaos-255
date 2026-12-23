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
 * World boss of Kun-Lai Summit: the Sha of Anger.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/boss_sha_of_anger.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_sha_of_anger_dc                 creature 2360491 (MoP: 60491)
 *   npc_sha_of_anger_cloud_dc            creature 61523
 *   npc_sha_of_anger_ire_dc              creature 2360579 (MoP: 60579)
 *   spell_sha_bitter_thoughts_dc         spell 119610
 *   spell_sha_aggressive_behavior_dc     spell 119626 (+ aura)
 *
 * He does not move. Whoever has his attention has to stand at him, else he throws Seethe.
 *
 *   - Anger: MoP shows it as an energy bar. This client has none, so it is the stack of an aura on him (119545): two a
 *     second, at 100 he casts Unleashed Wrath for 25 seconds while the stack runs down by four a second.
 *   - Endless Rage: every 15 seconds at up to three players. Where it lands, an Ire comes out and a cloud of Bitter
 *     Thoughts stays for a minute: silence and pacify within 3 yards, 20 % more damage done and taken within 30.
 *   - Growing Anger marks players, six seconds later Aggressive Behavior charms them and everybody within 5 yards.
 *     It ends after 15 seconds, or when the raid has beaten the charmed one below half health. MoP triples the
 *     health of the charmed; the row here cannot, so one who is low already is let go after a quarter of the health.
 *
 * Bots: the clouds do not silence them, they are charmed only when they are marked themselves, never if that would take
 * the tank or more than a third of the players near.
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
enum ShaSpells : uint32
{
    SPELL_ENDLESS_RAGE          = 119446,
    SPELL_SEETHE                = 119487,
    SPELL_UNLEASHED_WRATH       = 119488,
    SPELL_ANGER                 = 119545,
    SPELL_BITTER_THOUGHTS       = 119601,
    SPELL_GROWING_ANGER         = 119622,
    SPELL_AGGRESSIVE_BEHAVIOR   = 119626,
    SPELL_OVERCOME_BY_ANGER     = 129356
};

enum ShaTexts
{
    SAY_WRATH                   = 0,
    SAY_ANGER                   = 1,
    SAY_RAGE                    = 2,
    SAY_RESET                   = 3,
    SAY_SLAY                    = 4,
    SAY_AGGRO                   = 5
};

enum ShaEvents
{
    EVENT_ANGER                 = 1,
    EVENT_ENDLESS_RAGE,
    EVENT_GROWING_ANGER,
    EVENT_AGGRESSIVE_BEHAVIOR,
    EVENT_SEETHE,
    EVENT_BERSERK
};

constexpr int32 AngerFull = 100;
constexpr int32 AngerPerSecond = 2;
constexpr int32 WrathPerSecond = 4;             // 25 seconds of Unleashed Wrath
constexpr float RageSpeed = 20.0f;              // of spell 119446
constexpr std::size_t MaxIres = 12;
constexpr Milliseconds CloudTime = 60s;
}

struct boss_sha_of_anger_dc : public PandariaBossAI
{
    // The room is his reach: Unleashed Wrath hits everybody within 100 yards
    boss_sha_of_anger_dc(Creature* creature) : PandariaBossAI(creature, { 130.0f, 130.0f, 10.0f })
    {
        me->SetCombatMovement(false);
    }

    void ResetFight() override
    {
        _anger = 0;
        _marked.clear();
        me->RemoveAurasDueToSpell(SPELL_ANGER);
    }

    void StartFight() override
    {
        DCPandaria::SayIfText(me, SAY_AGGRO);
        events.ScheduleEvent(EVENT_ANGER, 4s);
        events.ScheduleEvent(EVENT_ENDLESS_RAGE, 8s);
        events.ScheduleEvent(EVENT_GROWING_ANGER, 19s);
        events.ScheduleEvent(EVENT_SEETHE, 5s);
        events.ScheduleEvent(EVENT_BERSERK, 15min);
    }

    void EndFight(bool won) override
    {
        RemoveAuraNear(me, 200.0f, { SPELL_AGGRESSIVE_BEHAVIOR, SPELL_GROWING_ANGER, SPELL_SEETHE,
            SPELL_OVERCOME_BY_ANGER });
        if (!won)
            DCPandaria::SayIfText(me, SAY_RESET);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SAY_SLAY);
    }

    void RunEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ANGER:
                UpdateAnger();
                events.ScheduleEvent(EVENT_ANGER, 1s);
                break;
            case EVENT_ENDLESS_RAGE:
                DCPandaria::SayIfText(me, SAY_RAGE);
                for (Player* player : PickVictims(me, 100.0f, 3))
                    ThrowRage(player->GetPosition());
                events.ScheduleEvent(EVENT_ENDLESS_RAGE, 15s);
                break;
            case EVENT_GROWING_ANGER:
                MarkVictims();
                events.ScheduleEvent(EVENT_AGGRESSIVE_BEHAVIOR, 6s);
                events.ScheduleEvent(EVENT_GROWING_ANGER, 25s);
                break;
            case EVENT_AGGRESSIVE_BEHAVIOR:
                for (ObjectGuid const& guid : _marked)
                    if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                        if (player->IsAlive() && !player->IsCharmed() && player != me->GetVictim()
                            && me->IsWithinDistInMap(player, 100.0f))
                            me->CastSpell(player, SPELL_AGGRESSIVE_BEHAVIOR, true);
                _marked.clear();
                break;
            case EVENT_SEETHE:
            {
                Unit* victim = me->GetVictim();
                if (victim && !me->IsWithinMeleeRange(victim))
                    DoCast(victim, SPELL_SEETHE);
                events.ScheduleEvent(EVENT_SEETHE, 2s);
                break;
            }
            case EVENT_BERSERK:
                DoCastSelf(SPELL_BERSERK, true);
                break;
            default:
                break;
        }
    }

private:
    void UpdateAnger()
    {
        if (me->HasAura(SPELL_UNLEASHED_WRATH))
            _anger = std::max(0, _anger - WrathPerSecond);
        else if (_anger >= AngerFull)
        {
            DCPandaria::SayIfText(me, SAY_WRATH);
            DoCastSelf(SPELL_UNLEASHED_WRATH);
            return;
        }
        else
            _anger = std::min(AngerFull, _anger + AngerPerSecond);

        if (_anger <= 0)
        {
            me->RemoveAurasDueToSpell(SPELL_ANGER);
            return;
        }

        Aura* anger = me->GetAura(SPELL_ANGER);
        if (!anger)
            anger = me->AddAura(SPELL_ANGER, me);

        if (anger)
            anger->SetStackAmount(uint8(_anger));
    }

    // MoP's spell summons with an effect this client does not have: the cloud and the Ire come when the ball lands.
    void ThrowRage(Position const& where)
    {
        me->CastSpell(where.GetPositionX(), where.GetPositionY(), where.GetPositionZ(), SPELL_ENDLESS_RAGE, true);

        Milliseconds const flight(int64(me->GetExactDist(where) / RageSpeed * 1000.0f));
        me->m_Events.AddEventAtOffset([this, where]()
        {
            if (!me->IsAlive() || !me->IsInCombat())
                return;

            me->SummonCreature(NPC_SHA_CLOUD, where, TEMPSUMMON_TIMED_DESPAWN, uint32(CloudTime.count()));
            if (std::count_if(summons.begin(), summons.end(),
                [](ObjectGuid const& guid) { return guid.GetEntry() == NPC_SHA_IRE; }) < std::ptrdiff_t(MaxIres))
                me->SummonCreature(NPC_SHA_IRE, where, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
        }, flight);
    }

    void MarkVictims()
    {
        DCPandaria::SayIfText(me, SAY_ANGER);

        // Two, and one more for every 15 players above 25; never so many that the tank stands alone
        std::size_t const present = PlayersNear(me, 100.0f).size();
        std::size_t const count = std::min<std::size_t>(2 + (present > 25 ? (present - 25) / 15 : 0), present / 3);
        for (Player* player : PickVictims(me, 100.0f, count))
        {
            if (player == me->GetVictim())
                continue;

            _marked.push_back(player->GetGUID());
            me->CastSpell(player, SPELL_GROWING_ANGER, true);
        }
    }

    int32 _anger = 0;
    std::vector<ObjectGuid> _marked;
};

struct npc_sha_of_anger_cloud_dc : public PropAI
{
    npc_sha_of_anger_cloud_dc(Creature* creature) : PropAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_BITTER_THOUGHTS, true);
    }

    void UpdateAI(uint32 diff) override
    {
        _pulseIn -= int32(diff);
        if (_pulseIn > 0)
            return;

        _pulseIn = 1000;
        for (Player* player : PlayersNear(me, 30.0f))
            HoldAura(me, player, SPELL_OVERCOME_BY_ANGER, 2500ms);
    }

private:
    int32 _pulseIn = 500;
};

struct npc_sha_of_anger_ire_dc : public ScriptedAI
{
    npc_sha_of_anger_ire_dc(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        if (Player* player = PickVictim(me, 40.0f))
            AttackStart(player);
    }

    // The boss takes his summons with him; one that has lost its victim looks for the next.
    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (!me->IsAlive())
            return;

        if (Player* player = PickVictim(me, 60.0f))
            AttackStart(player);
        else
            me->DespawnOrUnsummon(1s);
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (UpdateVictim())
            DoMeleeAttackIfReady();
    }
};

// 119610 - Bitter Thoughts: bots do not leave the cloud, it would silence them for its whole minute
class spell_sha_bitter_thoughts_dc : public SpellScript
{
    PrepareSpellScript(spell_sha_bitter_thoughts_dc);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target) { return target->IsUnit() && IsBot(target->ToUnit()); });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sha_bitter_thoughts_dc::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 119626 - Aggressive Behavior: the marked player and whoever has not moved away
class spell_sha_aggressive_behavior_dc : public SpellScript
{
    PrepareSpellScript(spell_sha_aggressive_behavior_dc);

    void SelectTargets(std::list<WorldObject*>& targets)
    {
        _chosen.clear();
        Creature* caster = GetCaster()->ToCreature();
        Unit* marked = GetExplTargetUnit();
        if (!caster || !marked)
        {
            targets.clear();
            return;
        }

        std::vector<Player*> const present = PlayersNear(caster, 100.0f);
        std::size_t const charmed = std::count_if(present.begin(), present.end(),
            [](Player* player) { return player->IsCharmed(); });
        std::size_t const limit = std::max<std::size_t>(1, present.size() / 3);

        targets.remove_if([caster, marked](WorldObject* target)
        {
            Player* player = target->ToPlayer();
            return !player || player == caster->GetVictim() || player->IsCharmed() || player->GetTransport()
                || (IsBot(player) && player != marked);
        });
        // The marked player first, then the others as long as enough are left to fight
        targets.sort([marked](WorldObject* left, WorldObject* right) { return left == marked && right != marked; });
        while (!targets.empty() && (charmed + targets.size() > limit || present.size() < 3))
            targets.pop_back();

        _chosen = targets;
    }

    void CopyTargets(std::list<WorldObject*>& targets)
    {
        targets = _chosen;
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sha_aggressive_behavior_dc::SelectTargets,
            EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sha_aggressive_behavior_dc::CopyTargets,
            EFFECT_1, TARGET_UNIT_DEST_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sha_aggressive_behavior_dc::CopyTargets,
            EFFECT_2, TARGET_UNIT_DEST_AREA_ENEMY);
    }

    std::list<WorldObject*> _chosen;
};

class spell_sha_aggressive_behavior_dc_aura : public AuraScript
{
    PrepareAuraScript(spell_sha_aggressive_behavior_dc_aura);

    // MoP looks at the health with a periodic effect that the row here has no room for.
    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        float const freeBelow = std::min(50.0f, target->GetHealthPct() - 25.0f);
        Pulse(target, 500ms, [freeBelow, casterGuid = GetCasterGUID()](Unit* charmed)
        {
            if (!charmed->HasAura(SPELL_AGGRESSIVE_BEHAVIOR, casterGuid))
                return false;

            if (charmed->GetHealthPct() >= freeBelow)
                return true;

            charmed->RemoveAurasDueToSpell(SPELL_AGGRESSIVE_BEHAVIOR, casterGuid);
            return false;
        });
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_sha_aggressive_behavior_dc_aura::HandleApply, EFFECT_0,
            SPELL_AURA_AOE_CHARM, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_boss_sha_of_anger_dc()
{
    RegisterCreatureAI(boss_sha_of_anger_dc);
    RegisterCreatureAI(npc_sha_of_anger_cloud_dc);
    RegisterCreatureAI(npc_sha_of_anger_ire_dc);
    RegisterSpellScript(spell_sha_bitter_thoughts_dc);
    RegisterSpellAndAuraScriptPair(spell_sha_aggressive_behavior_dc, spell_sha_aggressive_behavior_dc_aura);
}
