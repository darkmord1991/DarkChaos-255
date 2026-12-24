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
 * Return to Karazhan: the Mana Devourer (map 1651).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/ReturnToKarazhan/boss_mana_devourer.cpp).
 *
 *   boss_mana_devourer_rtk                   creature 114252
 *   npc_loose_mana_rtk                       creature 114408
 *
 * DC deltas vs the source:
 *   * His mana is a counter of this script.
 *   * Loose Mana (area triggers of effect 179) lies still in 3.3.5: an invisible helper carries each one. A player who
 *     touches it takes it. A bot does not do that on purpose, so after four seconds the nearest bot counts as having
 *     touched it, up to three times. What is left after twelve seconds goes back to the boss.
 *   * Unstable Mana hurts by 2 % of a player's health per stack, not by Legion's 20 %, which was made for one stack at
 *     a time and groups that share them.
 *   * The Energy Void takes a stack of Unstable Mana a second, as in Legion, but no mana from players without a stack.
 *   * The way up to the chess hall belongs to the instance script. His loot lies in the chest that stands there.
 *
 * What a bot has to do: fight on; step out of the Energy Void.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "return_to_karazhan_dc.h"

using namespace ReturnToKarazhan;

namespace
{
enum DevourerSpells
{
    SPELL_ARCANE_BOMB               = 227618,
    SPELL_ENERGY_VOID               = 227523,
    SPELL_ENERGY_DISCHARGE          = 227457,
    SPELL_COALESCE_POWER            = 227297,
    SPELL_DECIMATING_ESSENCE        = 227507,
    SPELL_LOOSE_MANA                = 227296,
    SPELL_UNSTABLE_MANA             = 227502,
    SPELL_ABSORB_LOOSE_MANA         = 227466
};

enum DevourerMisc
{
    MANA_MAX                        = 100,
    MANA_PER_TICK                   = 5,
    MANA_PER_ORB                    = 10,
    MAX_ORBS                        = 8,
    BOT_MAX_STACKS                  = 3,
    UNSTABLE_MANA_DAMAGE            = 2000,
    ACTION_ORB_BACK                 = 1
};

float constexpr OrbTouch = 2.5f;
float constexpr OrbTouchBot = 15.0f;
}

struct boss_mana_devourer_rtk : public BossAI
{
    boss_mana_devourer_rtk(Creature* creature) : BossAI(creature, DATA_MANA_DEVOURER) { }

    void Reset() override
    {
        _Reset();
        SetMana(0);
        ClearTraces();
    }

    void ScheduleTasks() override
    {
        SetMana(0);
        ScheduleTimedEvent(8s, [this]
        {
            DoCastRandomTarget(SPELL_ARCANE_BOMB, 0, 60.0f);
        }, 14s);
        ScheduleTimedEvent(15s, [this]
        {
            Position const position = me->GetNearPosition(frand(18.0f, 30.0f), frand(0.0f, 2 * float(M_PI)));
            me->CastSpell(position.GetPositionX(), position.GetPositionY(), position.GetPositionZ(), SPELL_ENERGY_VOID,
                false);
        }, 22s);
        ScheduleTimedEvent(22s, [this]
        {
            DoCastAOE(SPELL_ENERGY_DISCHARGE, true);
        }, 27s);
        ScheduleTimedEvent(30s, [this]
        {
            CoalescePower();
        }, 30s);
        ScheduleTimedEvent(3s, [this]
        {
            SetMana(_mana + MANA_PER_TICK);
            if (_mana >= MANA_MAX)
                DoCastAOE(SPELL_DECIMATING_ESSENCE);
        }, 3s);
        ScheduleTimedEvent(1s, [this]
        {
            // The void eats Unstable Mana.
            ForEachPlayer(me->GetMap(), [this](Player* player)
            {
                if (player->HasAura(SPELL_ENERGY_VOID, me->GetGUID()))
                    if (Aura* unstable = player->GetAura(SPELL_UNSTABLE_MANA))
                        unstable->ModStackAmount(-1);
            });
        }, 1s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        BossAI::OnSpellCast(spell);
        if (spell->Id == SPELL_DECIMATING_ESSENCE)
            SetMana(0);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_ORB_BACK || !me->IsEngaged())
            return;

        DoCastSelf(SPELL_ABSORB_LOOSE_MANA, true);
        SetMana(_mana + MANA_PER_ORB);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        ClearTraces();
    }

private:
    void CoalescePower()
    {
        uint32 const orbs = std::min<uint32>((_mana + MANA_PER_ORB - 1) / MANA_PER_ORB, MAX_ORBS);
        SetMana(0);
        DoCastSelf(SPELL_COALESCE_POWER, true);
        for (uint32 i = 0; i < orbs; ++i)
            me->SummonCreature(NPC_LOOSE_MANA, me->GetNearPosition(frand(8.0f, 20.0f), frand(0.0f, 2 * float(M_PI))),
                TEMPSUMMON_TIMED_DESPAWN, 15 * IN_MILLISECONDS);
    }

    void ClearTraces()
    {
        me->RemoveDynObject(SPELL_ENERGY_VOID);
        RemoveAurasFromPlayers(instance, { SPELL_UNSTABLE_MANA });
    }

    void SetMana(uint32 mana)
    {
        _mana = std::min<uint32>(mana, MANA_MAX);
        if (uint32 const maxMana = me->GetMaxPower(POWER_MANA))
            me->SetPower(POWER_MANA, uint32(uint64(maxMana) * _mana / MANA_MAX));
    }

    uint32 _mana = 0;
};

struct npc_loose_mana_rtk : public ScriptedAI
{
    npc_loose_mana_rtk(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UnitFlags(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE));
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _devourer = summoner->GetGUID();
        me->CastSpell(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), SPELL_LOOSE_MANA, true);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            Player* taker = FindTaker(context.GetRepeatCounter() >= 8);
            if (taker)
            {
                int32 damage = UNSTABLE_MANA_DAMAGE;
                taker->CastCustomSpell(taker, SPELL_UNSTABLE_MANA, nullptr, nullptr, &damage, true, nullptr, nullptr,
                    _devourer);
                me->DespawnOrUnsummon();
                return;
            }

            if (context.GetRepeatCounter() < 24)
            {
                context.Repeat(500ms);
                return;
            }

            SendAction(ObjectAccessor::GetCreature(*me, _devourer), ACTION_ORB_BACK);
            me->DespawnOrUnsummon();
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    Player* FindTaker(bool askBots)
    {
        Player* taker = nullptr;
        float best = 0.0f;
        ForEachPlayer(me->GetMap(), [&](Player* player)
        {
            float const distance = me->GetExactDist2d(player);
            bool const willing = askBots && IsBot(player) && distance <= OrbTouchBot &&
                player->GetAuraCount(SPELL_UNSTABLE_MANA) < BOT_MAX_STACKS;
            if (distance > OrbTouch && !willing)
                return;

            if (!taker || distance < best)
            {
                taker = player;
                best = distance;
            }
        });
        return taker;
    }

    ObjectGuid _devourer;
};

void AddSC_boss_mana_devourer_rtk_dc()
{
    RegisterRTKCreatureAI(boss_mana_devourer_rtk);
    RegisterRTKCreatureAI(npc_loose_mana_rtk);
}
