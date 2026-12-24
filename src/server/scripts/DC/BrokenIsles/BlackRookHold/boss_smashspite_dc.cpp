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
 * Black Rook Hold: Smashspite the Hateful (map 1501).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/BlackRookHoldDungeon/boss_smashspite_the_hateful.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_smashspite_dc                 creature 98949
 *   npc_brh_vomiting_bat               creature 100759
 *
 * DC deltas vs LegionCore:
 *   * Brutality is a counter of the script, not his energy bar: the core gives a creature's energy back by itself.
 *   * The bats are the eighteen that circle round the tower, not ten more that he summons.
 *   * A bat's bile falls in nine pools through its victim's place, not in twenty-five over the whole hall, and dries
 *     up after half a minute: five people need a floor to stand on.
 *   * Hateful Charge hits the first player on the way; the charge runs by the clock.
 *
 * What a bot has to do: leave the bile. Above Normal somebody else steps between him and whoever he stares at.
 */

#include "SpellInfo.h"
#include "black_rook_hold_dc.h"

using namespace BlackRookHold;
using namespace DCLegionFight;

namespace
{
enum SmashspiteTexts
{
    SAY_AGGRO                       = 0,
    SAY_HATEFUL_GAZE                = 1,
    WARN_HATEFUL_GAZE               = 2,
    SAY_HATEFUL_CHARGE              = 3,
    SAY_STOMP                       = 4,
    SAY_HAYMAKER                    = 5,
    SAY_DEATH                       = 6
};

enum SmashspiteSpells
{
    SPELL_EARTHSHAKING_STOMP        = 198073,
    SPELL_BRUTAL_HAYMAKER           = 198245,

    // Heroic and Mythic
    SPELL_HATEFUL_GAZE              = 198079,
    SPELL_HATEFUL_CHARGE            = 198080,
    SPELL_HATEFUL_CHARGE_MARK       = 224188,

    // Fel Bat
    SPELL_FEL_VOMIT                 = 198446,
    SPELL_FEL_VOMIT_SPIT            = 198499,
    SPELL_FEL_VOMIT_POOL            = 198502
};

uint32 const POINT_CHARGE = 1;
uint32 const FullBrutality = 100;
float const ChargeSpeed = 42.0f;
float const ChargeHalfWidth = 2.5f;
float const BatRange = 150.0f;
int32 const VomitPools = 9;
float const VomitStep = 3.0f;
}

struct boss_smashspite_dc : public BossAI
{
    boss_smashspite_dc(Creature* creature) : BossAI(creature, DATA_SMASHSPITE) { }

    void Reset() override
    {
        _Reset();
        _charge.CancelAll();
        _brutality = 0;
        _vomits = 0;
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
        ScheduleTimedEvent(12s, [this]
        {
            SayIfText(me, SAY_STOMP);
            DoCastAOE(SPELL_EARTHSHAKING_STOMP);
        }, 17s);
        scheduler.Schedule(25s, [this](TaskContext context)
        {
            CallBat();
            // On Mythic they come faster and faster.
            Seconds const pauses[] = { 18s, 14s, 8s };
            context.Repeat(IsMythic(me) ? pauses[std::min<uint32>(_vomits++, 2)] : 25s);
        });
        if (IsHeroic())
            ScheduleTimedEvent(6s, [this] { Gaze(); }, 25s);
    }

    void DamageDealt(Unit* /*victim*/, uint32& damage, DamageEffectType type, SpellSchoolMask /*schoolMask*/) override
    {
        if (type != DIRECT_DAMAGE || !damage)
            return;

        _brutality += IsMythic(me) ? 10 : urand(6, 9);
        if (_brutality < FullBrutality || !me->HasReactState(REACT_AGGRESSIVE))
            return;

        // Not from inside his own blow.
        _brutality = 0;
        scheduler.Schedule(1ms, [this](TaskContext /*context*/)
        {
            SayIfText(me, SAY_HAYMAKER);
            DoCastVictim(SPELL_BRUTAL_HAYMAKER);
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        SayIfText(me, SAY_DEATH);
        _charge.CancelAll();
        _JustDied();
        ClearTraces();
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsEngaged())
        {
            if (!CheckInRoom())
                return;

            _charge.Update(diff);
        }

        BossAI::UpdateAI(diff);
    }

private:
    void CallBat()
    {
        std::list<Creature*> bats;
        me->GetCreatureListWithEntryInGrid(bats, NPC_FEL_BAT, BatRange);
        bats.remove_if([](Creature* bat) { return !bat->IsAlive() || !bat->IsAIEnabled; });
        if (!bats.empty())
            SendAction(Acore::Containers::SelectRandomContainerElement(bats), ACTION_VOMIT);
    }

    // ---- Heroic and Mythic ----
    void Gaze()
    {
        Unit* target = SelectTarget(SelectTargetMethod::MaxDistance, 0, 60.0f, true);
        if (!target)
            return;

        SayIfText(me, SAY_HATEFUL_GAZE);
        SayIfText(me, WARN_HATEFUL_GAZE, target);
        scheduler.DelayAll(4s);                     // no stomp into the stare
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->StopMoving();
        FaceNow(me, target);
        DoCast(target, SPELL_HATEFUL_GAZE);
        _charge.Schedule(5200ms, [this, guid = target->GetGUID()](TaskContext /*context*/) { Charge(guid); });
    }

    void Charge(ObjectGuid const& guid)
    {
        Player* target = ObjectAccessor::GetPlayer(*me, guid);
        if (!target || !target->IsAlive() || me->GetExactDist(target) > 70.0f)
        {
            me->SetReactState(REACT_AGGRESSIVE);
            return;
        }

        SayIfText(me, SAY_HATEFUL_CHARGE);
        FaceNow(me, target);

        // The first one on the way takes the blow.
        Player* hit = target;
        for (Player* player : PlayersAhead(me, me->GetExactDist2d(target), ChargeHalfWidth))
            if (me->GetExactDist2d(player) < me->GetExactDist2d(hit))
                hit = player;

        me->GetMotionMaster()->MoveCharge(hit->GetPositionX(), hit->GetPositionY(), hit->GetPositionZ(), ChargeSpeed,
            POINT_CHARGE);
        Milliseconds const time = Milliseconds(uint32(me->GetExactDist(hit) / ChargeSpeed * 1000.0f) + 100);
        _charge.Schedule(time, [this, guid = hit->GetGUID()](TaskContext /*context*/)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            if (!player || !player->IsAlive())
                return;

            DoCast(player, SPELL_HATEFUL_CHARGE, true);
            DoCast(player, SPELL_HATEFUL_CHARGE_MARK, true);
        }).Schedule(time + 800ms, [this](TaskContext /*context*/) { me->SetReactState(REACT_AGGRESSIVE); });
    }

    void ClearTraces()
    {
        RemoveAurasFromPlayers(instance, { SPELL_BRUTAL_HAYMAKER, SPELL_HATEFUL_GAZE, SPELL_HATEFUL_CHARGE_MARK,
            SPELL_FEL_VOMIT, SPELL_FEL_VOMIT_POOL });
    }

    TaskScheduler _charge;                          // runs beside his stare
    uint32 _brutality = 0;
    uint32 _vomits = 0;
};

// Circles round the tower where nobody can reach it. When Smashspite calls it marks a player and spits at the place.
struct npc_brh_vomiting_bat : public ScriptedAI
{
    npc_brh_vomiting_bat(Creature* creature) : ScriptedAI(creature)
    {
        SetUntouchable(me);
    }

    void DoAction(int32 action) override
    {
        InstanceScript* instance = me->GetInstanceScript();
        if (action != ACTION_VOMIT || !instance)
            return;

        Creature* smashspite = instance->GetCreature(DATA_SMASHSPITE);
        if (!smashspite)
            return;

        std::vector<Player*> const players = LivingPlayersNear(smashspite, 40.0f);
        if (players.empty())
            return;

        Player* prey = Acore::Containers::SelectRandomContainerElement(players);
        DoCast(prey, SPELL_FEL_VOMIT, true);
        scheduler.Schedule(6s, [this, guid = prey->GetGUID()](TaskContext /*context*/) { Vomit(guid); });
    }

    void UpdateAI(uint32 diff) override
    {
        // It stays in the world after the fight, so it must let go of the group by itself.
        InstanceScript* instance = me->GetInstanceScript();
        if (me->IsInCombat() && (!instance || instance->GetBossState(DATA_SMASHSPITE) != IN_PROGRESS))
        {
            scheduler.CancelAll();
            me->RemoveAllDynObjects();
            me->CombatStop();
        }

        scheduler.Update(diff);
    }

private:
    void Vomit(ObjectGuid const& guid)
    {
        InstanceScript* instance = me->GetInstanceScript();
        Player* prey = ObjectAccessor::GetPlayer(*me, guid);
        if (!prey || !instance || instance->GetBossState(DATA_SMASHSPITE) != IN_PROGRESS)
            return;

        // A row of pools from the bat's side through the place where its victim stands.
        float const angle = me->GetAngle(prey);
        for (int32 i = 0; i < VomitPools; ++i)
        {
            float const along = VomitStep * float(i - VomitPools / 2);
            Position const place = { prey->GetPositionX() + along * std::cos(angle),
                prey->GetPositionY() + along * std::sin(angle), SmashspiteCenter.GetPositionZ() };
            if (!place.IsInDist2d(&SmashspiteCenter, 30.0f))
                continue;

            scheduler.Schedule(200ms * i, [this, place](TaskContext /*context*/)
            {
                me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                    SPELL_FEL_VOMIT_SPIT, true);
            });
        }
    }
};

void AddSC_boss_smashspite_dc()
{
    RegisterBRHCreatureAI(boss_smashspite_dc);
    RegisterBRHCreatureAI(npc_brh_vomiting_bat);
}
