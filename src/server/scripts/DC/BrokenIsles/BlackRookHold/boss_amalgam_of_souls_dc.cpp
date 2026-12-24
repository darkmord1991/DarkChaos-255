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
 * Black Rook Hold: the Amalgam of Souls (map 1501).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/BlackRookHoldDungeon/boss_the_amalgam_of_souls.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_amalgam_of_souls_dc           creature 98542
 *   npc_brh_soul_echo                  creature 99090 (Lord Etheldrin's echoes too)
 *   npc_brh_restless_soul              creature 99664
 *   spell_brh_soul_echo_hit            spell 194960
 *
 * DC deltas vs LegionCore:
 *   * Swirling Scythe is a helper that flies through the hall and hits whoever it touches (area trigger 5167 in
 *     Legion).
 *   * An echo does 35 % of its damage to a bot: eight to twelve of them rise where a bot stands, and it does not run.
 *   * Call Souls (Heroic and Mythic, at half health) cannot get stuck: he begins it after six seconds even if he does
 *     not reach the middle, and it ends after 35 seconds, when no soul is left or when he is below 16 %.
 *   * The souls that turn into Frustrated Souls after half a minute and the achievement for them are left out.
 *   * The scene with the three spirits and the wall that opens is in the instance script.
 *
 * What a bot has to do: keep out of the cone before him, walk on while soul echoes rise behind it, kill the seven
 * souls.
 */

#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "black_rook_hold_dc.h"

using namespace BlackRookHold;
using namespace DCLegionFight;

namespace
{
enum AmalgamTexts
{
    SAY_AGGRO                       = 0,
    SAY_SCYTHE                      = 1,
    SAY_SOUL                        = 2,
    SAY_REAP                        = 3
};

enum AmalgamSpells
{
    SPELL_SWIRLING_SCYTHE           = 195254,       // worn by the flying helper
    SPELL_SWIRLING_SCYTHE_HIT       = 196517,
    SPELL_SOUL_ECHOES               = 194966,
    SPELL_SOUL_ECHOES_LOOK          = 194981,
    SPELL_SOUL_ECHOES_BURST         = 194960,
    SPELL_REAP_SOUL                 = 194956,

    // Heroic and Mythic
    SPELL_CALL_SOULS                = 196078,
    SPELL_CALL_SOULS_LOOK           = 196925,
    SPELL_SOUL_BURST                = 196587,
    SPELL_SOULGORGE                 = 196930
};

uint32 const POINT_MIDDLE = 1;
float const ScytheRange = 34.0f;
Seconds const CallTime = 35s;

// The rim of his hall. Legion lets them come out of the wall seven yards further, where nobody can reach them.
Position const soulStarts[] =
{
    { 3279.25f, 7590.71f, 14.30f, 3.45f },
    { 3257.27f, 7611.18f, 14.80f, 4.53f },
    { 3241.92f, 7610.21f, 15.10f, 5.05f },
    { 3222.63f, 7586.79f, 15.00f, 6.12f },
    { 3224.59f, 7571.62f, 15.30f, 0.36f },
    { 3247.46f, 7554.05f, 14.30f, 1.41f },
    { 3261.26f, 7555.53f, 14.50f, 1.90f }
};
}

struct boss_amalgam_of_souls_dc : public BossAI
{
    boss_amalgam_of_souls_dc(Creature* creature) : BossAI(creature, DATA_AMALGAM) { }

    void Reset() override
    {
        _Reset();
        _call.CancelAll();
        _calling = false;
        _soulsOut = false;
        me->SetReactState(REACT_AGGRESSIVE);
        ClearTraces();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        SayIfText(me, SAY_AGGRO);
    }

    void ScheduleTasks() override
    {
        ScheduleAbilities();
        if (IsHeroic())
            ScheduleHealthCheckEvent(50, [this] { GoToTheMiddle(); });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_MIDDLE)
            _call.Schedule(500ms, [this](TaskContext /*context*/) { CallSouls(); });
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        BossAI::OnSpellCast(spell);
        if (spell->Id == SPELL_CALL_SOULS)
            ReleaseSouls();
        else if (spell->Id == sSpellMgr->GetSpellIdForDifficulty(SPELL_SOUL_BURST, me))
            _call.Schedule(500ms, [this](TaskContext /*context*/) { me->RemoveAurasDueToSpell(SPELL_SOULGORGE); });
    }

    void JustSummoned(Creature* summon) override
    {
        BossAI::JustSummoned(summon);
        if (summon->GetEntry() == NPC_RESTLESS_SOUL)
            DoZoneInCombat(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _call.CancelAll();
        _JustDied();
        ClearTraces();
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsEngaged())
        {
            if (!CheckInRoom())
                return;

            _call.Update(diff);
        }

        BossAI::UpdateAI(diff);
    }

private:
    void ScheduleAbilities()
    {
        ScheduleTimedEvent(8s, [this] { ThrowScythe(); }, 20s);
        ScheduleTimedEvent(14s, [this]
        {
            SayIfText(me, SAY_SOUL);
            DoCastRandomTarget(SPELL_SOUL_ECHOES, 0, 60.0f);
        }, 28s);
        ScheduleTimedEvent(20s, [this]
        {
            SayIfText(me, SAY_REAP);
            DoCastVictim(SPELL_REAP_SOUL);
        }, 13s);
    }

    // It flies past its target, so that the way there and the way behind are dangerous.
    void ThrowScythe()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, [this](Unit* unit)
        {
            return unit->IsPlayer() && unit->IsAlive() && me->GetExactDist2d(unit) > 8.0f;
        });
        if (!target)
            target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true);
        if (!target)
            return;

        SayIfText(me, SAY_SCYTHE);
        me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK1H);
        Creature* scythe = me->SummonCreature(NPC_FLYING_BLADE, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 6000);
        if (!scythe || !scythe->IsAIEnabled)
            return;

        float const angle = me->GetAngle(target);
        scythe->AI()->SetData(BLADE_LOOK, SPELL_SWIRLING_SCYTHE);
        scythe->AI()->SetData(BLADE_HIT, SPELL_SWIRLING_SCYTHE_HIT);
        scythe->GetMotionMaster()->MovePoint(POINT_MIDDLE, me->GetPositionX() + ScytheRange * std::cos(angle),
            me->GetPositionY() + ScytheRange * std::sin(angle), target->GetPositionZ() + 0.5f,
            FORCED_MOVEMENT_NONE, 8.0f,
            angle, false);
    }

    // ---- Heroic and Mythic: the souls of the crypts come to him ----
    void GoToTheMiddle()
    {
        if (_calling)
            return;

        _calling = true;
        scheduler.CancelAll();
        me->InterruptNonMeleeSpells(false);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(POINT_MIDDLE, AmalgamCenter);
        _call.Schedule(6s, [this](TaskContext /*context*/) { CallSouls(); });
        // The end that always comes.
        _call.Schedule(6s + 4s + CallTime, [this](TaskContext /*context*/) { EndCall(); });
    }

    void CallSouls()
    {
        if (!_calling || _soulsOut || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        DoCastSelf(SPELL_CALL_SOULS);
    }

    void ReleaseSouls()
    {
        if (!_calling || _soulsOut)
            return;

        _soulsOut = true;
        DoCastSelf(SPELL_CALL_SOULS_LOOK, true);
        for (Position const& start : soulStarts)
            me->SummonCreature(NPC_RESTLESS_SOUL, start);

        _call.Schedule(CallTime, [this](TaskContext /*context*/) { EndCall(); });
        _call.Schedule(2s, [this](TaskContext context)
        {
            if (!_calling)
                return;

            if (HealthBelowPct(16) || !AnySoulLeft())
                EndCall();
            else
                context.Repeat(1s);
        });
    }

    bool AnySoulLeft() const
    {
        for (ObjectGuid const& guid : summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->GetEntry() == NPC_RESTLESS_SOUL && summon->IsAlive())
                    return true;

        return false;
    }

    void EndCall()
    {
        if (!_calling)
            return;

        _calling = false;
        summons.DespawnEntry(NPC_RESTLESS_SOUL);
        me->RemoveAurasDueToSpell(SPELL_CALL_SOULS_LOOK);
        me->SetReactState(REACT_AGGRESSIVE);
        DoCastAOE(SPELL_SOUL_BURST);
        ScheduleAbilities();
    }

    void ClearTraces()
    {
        me->RemoveAurasDueToSpell(SPELL_CALL_SOULS_LOOK);
        me->RemoveAurasDueToSpell(SPELL_SOULGORGE);
        RemoveAurasFromPlayers(instance, { SPELL_SOUL_ECHOES, SPELL_REAP_SOUL });
    }

    TaskScheduler _call;                            // runs beside his casts
    bool _calling = false;
    bool _soulsOut = false;
};

// Rises where the player stood and bursts four seconds later.
struct npc_brh_soul_echo : public ScriptedAI
{
    npc_brh_soul_echo(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (Unit* player = summoner ? summoner->ToUnit() : nullptr)
            player->CastSpell(me, SPELL_SOUL_ECHOES_LOOK, true);

        scheduler.Schedule(4s, [this](TaskContext /*context*/)
        {
            DoCastAOE(SPELL_SOUL_ECHOES_BURST, true);
            me->DespawnOrUnsummon(500ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// Drifts to the Amalgam. Whoever does not kill it makes his Soul Burst stronger.
struct npc_brh_restless_soul : public ScriptedAI
{
    npc_brh_restless_soul(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetWalk(true);
        me->SetSpeed(MOVE_WALK, 0.45f);                 // 25 seconds for the way
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->GetMotionMaster()->MovePoint(POINT_MIDDLE, AmalgamCenter);
        scheduler.Schedule(2s, [this](TaskContext context)
        {
            if (me->GetExactDist2d(&AmalgamCenter) > 3.5f)
            {
                if (!me->isMoving() && !me->HasUnitState(UNIT_STATE_LOST_CONTROL | UNIT_STATE_ROOT))
                    me->GetMotionMaster()->MovePoint(POINT_MIDDLE, AmalgamCenter);
                context.Repeat(1s);
                return;
            }

            if (InstanceScript* instance = me->GetInstanceScript())
                if (Creature* amalgam = instance->GetCreature(DATA_AMALGAM))
                    me->CastSpell(amalgam, SPELL_SOULGORGE, true);
            me->DespawnOrUnsummon(200ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// 194960 - Soul Echoes
class spell_brh_soul_echo_hit : public SpellScript
{
    PrepareSpellScript(spell_brh_soul_echo_hit);

    void HandleHit()
    {
        if (Unit* target = GetHitUnit())
            if (IsBot(target))
                SetHitDamage(CalculatePct(GetHitDamage(), 35));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_brh_soul_echo_hit::HandleHit);
    }
};

void AddSC_boss_amalgam_of_souls_dc()
{
    RegisterBRHCreatureAI(boss_amalgam_of_souls_dc);
    RegisterBRHCreatureAI(npc_brh_soul_echo);
    RegisterBRHCreatureAI(npc_brh_restless_soul);
    RegisterSpellScript(spell_brh_soul_echo_hit);
}
