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
 * Black Rook Hold: Illysanna Ravencrest (map 1501).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/BlackRookHoldDungeon/boss_illysanna_ravencrest.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_illysanna_ravencrest_dc       creature 98696
 *   npc_brh_eye_beam                   creature 100436
 *
 * DC deltas vs LegionCore:
 *   * Her fury is a counter of the script, not her energy bar: the core gives a creature's energy back by itself.
 *   * Dark Rush runs by the clock from one marked player to the next; a charge that is held up cannot stop the fight.
 *   * The burning trail of a rush is made of the same pools as her Eye Beams (a trail in Legion is one long area
 *     trigger).
 *   * Eye Beams come twice on Normal and three times above it, a pool a second. The beam follows a player slower than
 *     he runs.
 *   * While she is on her ledge everybody can still reach her: it lies one and a half yards above the floor.
 *   * Vengeful Shear leaves its mark only on a tank who has no defence up. Legion asks for the class's own defence.
 *   * The wait for her nine guards is in the instance script.
 *
 * What a bot has to do: leave the burning floor, kill the guard that comes when she flies.
 */

#include "Containers.h"
#include "SpellInfo.h"
#include "black_rook_hold_dc.h"

using namespace BlackRookHold;
using namespace DCLegionFight;

namespace
{
enum IllysannaTexts
{
    SAY_AGGRO                       = 0,
    SAY_VENGEFUL_SHEAR              = 1,
    SAY_DARK_RUSH                   = 2,
    WARN_DARK_RUSH                  = 3,
    SAY_FLY                         = 4,
    SAY_EYE_BEAMS                   = 5,
    WARN_EYE_BEAMS                  = 6,
    SAY_DEATH                       = 7
};

enum IllysannaSpells
{
    SPELL_BRUTAL_GLAIVE             = 197546,
    SPELL_VENGEFUL_SHEAR            = 197418,
    SPELL_VENGEFUL_SHEAR_MARK       = 197429,
    SPELL_DARK_RUSH_MARK            = 197478,
    SPELL_DARK_RUSH_HIT             = 197484,
    SPELL_EYE_BEAMS                 = 197696,
    SPELL_EYE_BEAMS_POOL            = 197703,
    SPELL_EYE_BEAMS_FIXATE          = 197687
};

enum IllysannaPoints
{
    POINT_RUSH                      = 1,
    POINT_LEDGE                     = 2,
    POINT_FLOOR                     = 3,
    POINT_BEAM                      = 4
};

int32 const FullFury = 100;
float const RushSpeed = 46.0f;
Position const LedgePos             = { 3100.95f, 7315.51f, 105.00f,  4.11f };
Position const LandingPos           = { 3089.76f, 7299.66f, 103.53f,  3.60f };
Position const VanguardPos          = { 3083.07f, 7313.35f, 103.28f,  4.92f };
Position const ArcanistPos          = { 3105.11f, 7296.94f, 103.28f,  3.14f };
}

struct boss_illysanna_ravencrest_dc : public BossAI
{
    boss_illysanna_ravencrest_dc(Creature* creature) : BossAI(creature, DATA_ILLYSANNA) { }

    void Reset() override
    {
        _Reset();
        _phase.CancelAll();
        _marked.clear();
        _rushing = false;
        _flying = false;
        _fury = IsMythic(me) ? 65 : 50;
        me->SetDisableGravity(false);
        me->SetCombatMovement(true);
        SetOutOfReach(me, !instance->GetData(DATA_ILLYSANNA_GUARDS));
        ClearTraces();
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_GUARDS_DEAD)
            return;

        // Out of reach and in combat: a bot struck before the guards were dead. The way to her must open all the same.
        if (me->IsEngaged() && !me->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE))
            return;

        SetOutOfReach(me, false);
        me->SetHomePosition(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), LandingPos.GetOrientation());
        me->SetFacingTo(LandingPos.GetOrientation());
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        SayIfText(me, SAY_AGGRO);
        _phase.Schedule(1s, [this](TaskContext context)
        {
            if (!_flying && !_rushing && !me->HasUnitState(UNIT_STATE_CASTING) && ++_fury >= FullFury)
                TakeOff();
            context.Repeat(1s);
        });
    }

    void ScheduleTasks() override
    {
        ScheduleTimedEvent(6s, [this] { DoCastRandomTarget(SPELL_BRUTAL_GLAIVE, 0, 60.0f, true, false, false); }, 16s);
        ScheduleTimedEvent(9s, [this]
        {
            SayIfText(me, SAY_VENGEFUL_SHEAR);
            DoCastVictim(SPELL_VENGEFUL_SHEAR);
        }, 12s, 15s);
        ScheduleTimedEvent(12s, [this]
        {
            SayIfText(me, SAY_DARK_RUSH);
            DoCastAOE(SPELL_DARK_RUSH_MARK);
            _phase.Schedule(6s, [this](TaskContext /*context*/)
            {
                if (!_flying)
                    Rush();
            });
        }, 30s);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_DARK_RUSH_MARK)
        {
            _marked.push_back(target->GetGUID());
            SayIfText(me, WARN_DARK_RUSH, target);
        }
        else if (spell->Id == sSpellMgr->GetSpellIdForDifficulty(SPELL_VENGEFUL_SHEAR, me)
            && target->GetTotalAuraMultiplierByMiscMask(SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN,
                SPELL_SCHOOL_MASK_NORMAL) > 0.9f)
            DoCast(target, SPELL_VENGEFUL_SHEAR_MARK, true);
    }

    void JustSummoned(Creature* summon) override
    {
        BossAI::JustSummoned(summon);
        if (summon->GetEntry() != NPC_EYE_BEAM)
            DoZoneInCombat(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        SayIfText(me, SAY_DEATH);
        _phase.CancelAll();
        me->SetDisableGravity(false);
        _JustDied();
        ClearTraces();
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsEngaged())
        {
            if (!CheckInRoom())
                return;

            _phase.Update(diff);
        }

        BossAI::UpdateAI(diff);
    }

private:
    // ---- Dark Rush: from one marked player to the next, the nearest first ----
    void Rush()
    {
        Player* target = nullptr;
        for (ObjectGuid const& guid : _marked)
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                if (player->IsAlive() && player->HasAura(SPELL_DARK_RUSH_MARK)
                    && (!target || me->GetExactDist(player) < me->GetExactDist(target)))
                    target = player;

        if (!target)
        {
            EndRush();
            return;
        }

        if (!_rushing)
        {
            _rushing = true;
            me->InterruptNonMeleeSpells(false);
            me->SetReactState(REACT_PASSIVE);
            me->AttackStop();
        }

        std::erase(_marked, target->GetGUID());
        FaceNow(me, target);
        Position const start = me->GetPosition();
        float const distance = me->GetExactDist(target);
        me->GetMotionMaster()->MoveCharge(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
            RushSpeed, POINT_RUSH);

        _phase.Schedule(Milliseconds(uint32(distance / RushSpeed * 1000.0f) + 100),
            [this, start, distance, guid = target->GetGUID()](TaskContext /*context*/)
        {
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
            {
                player->RemoveAurasDueToSpell(SPELL_DARK_RUSH_MARK);
                if (player->IsAlive())
                    DoCast(player, SPELL_DARK_RUSH_HIT, true);
            }
            LeaveTrail(start, distance);
            _phase.Schedule(500ms, [this](TaskContext /*context*/) { Rush(); });
        });
    }

    void LeaveTrail(Position const& start, float distance)
    {
        float const angle = start.GetAngle(me);
        for (float along = 3.0f; along < std::min(distance, 40.0f); along += 4.0f)
        {
            float const x = start.GetPositionX() + along * std::cos(angle);
            float const y = start.GetPositionY() + along * std::sin(angle);
            me->CastSpell(x, y, me->GetMapHeight(x, y, start.GetPositionZ() + 2.0f), SPELL_EYE_BEAMS_POOL, true);
        }
    }

    void EndRush()
    {
        _marked.clear();
        RemoveAurasFromPlayers(instance, { SPELL_DARK_RUSH_MARK });
        if (!_rushing)
            return;

        _rushing = false;
        me->SetReactState(REACT_AGGRESSIVE);
    }

    // ---- on her ledge ----
    void TakeOff()
    {
        _flying = true;
        EndRush();
        scheduler.CancelAll();
        SayIfText(me, SAY_FLY);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->SetCombatMovement(false);
        me->GetMotionMaster()->Clear();
        me->SetDisableGravity(true);
        me->GetMotionMaster()->MoveJump(LedgePos, 25.0f, 15.0f, POINT_LEDGE);

        _phase.Schedule(2500ms, [this](TaskContext /*context*/)
        {
            SayIfText(me, SAY_EYE_BEAMS);
            me->SummonCreature(NPC_SOUL_TORN_VANGUARD, VanguardPos);
            if (IsHeroic())
                me->SummonCreature(NPC_ARENA_ARCANIST, ArcanistPos);
        });

        uint32 const beams = IsHeroic() ? 3 : 2;
        for (uint32 i = 0; i < beams; ++i)
            _phase.Schedule(3500ms + 13s * i, [this](TaskContext /*context*/) { CastEyeBeam(); });
        _phase.Schedule(3500ms + 13s * beams, [this](TaskContext /*context*/) { Land(); });
    }

    void CastEyeBeam()
    {
        std::vector<Player*> const players = LivingPlayersNear(me, 60.0f);
        if (players.empty())
            return;

        Player* target = Acore::Containers::SelectRandomContainerElement(players);
        SayIfText(me, WARN_EYE_BEAMS, target);
        Creature* beam = me->SummonCreature(NPC_EYE_BEAM, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 12000);
        if (!beam || !beam->IsAIEnabled)
            return;

        beam->AI()->SetGUID(target->GetGUID());
        beam->CastSpell(target, SPELL_EYE_BEAMS_FIXATE, true);
        FaceNow(me, target);
        DoCast(beam, SPELL_EYE_BEAMS);
    }

    void Land()
    {
        me->InterruptNonMeleeSpells(false);
        summons.DespawnEntry(NPC_EYE_BEAM);
        me->GetMotionMaster()->MoveJump(LandingPos, 25.0f, 15.0f, POINT_FLOOR);
        _phase.Schedule(1500ms, [this](TaskContext /*context*/)
        {
            _flying = false;
            _fury = 0;
            me->SetDisableGravity(false);
            me->SetCombatMovement(true);
            me->SetReactState(REACT_AGGRESSIVE);
            ScheduleTasks();
        });
    }

    void ClearTraces()
    {
        me->RemoveDynObject(SPELL_EYE_BEAMS_POOL);
        RemoveAurasFromPlayers(instance, { SPELL_BRUTAL_GLAIVE, SPELL_VENGEFUL_SHEAR_MARK, SPELL_DARK_RUSH_MARK,
            SPELL_EYE_BEAMS_FIXATE, SPELL_EYE_BEAMS_POOL });
    }

    TaskScheduler _phase;                           // runs beside her casts
    std::vector<ObjectGuid> _marked;
    int32 _fury = 0;
    bool _rushing = false;
    bool _flying = false;
};

// Where her eyes burn. It creeps after one player and leaves the floor on fire behind it.
struct npc_brh_eye_beam : public ScriptedAI
{
    npc_brh_eye_beam(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _prey = guid;
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            if (Player* prey = ObjectAccessor::GetPlayer(*me, _prey))
                if (prey->IsAlive())
                    me->GetMotionMaster()->MovePoint(POINT_BEAM, prey->GetPosition(), FORCED_MOVEMENT_NONE, 4.5f);

            if (InstanceScript* instance = me->GetInstanceScript())
                if (Creature* illysanna = instance->GetCreature(DATA_ILLYSANNA))
                    if (illysanna->IsAlive() && illysanna->IsInCombat())
                        illysanna->CastSpell(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(),
                            SPELL_EYE_BEAMS_POOL, true);
            context.Repeat(1s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    ObjectGuid _prey;
};

void AddSC_boss_illysanna_ravencrest_dc()
{
    RegisterBRHCreatureAI(boss_illysanna_ravencrest_dc);
    RegisterBRHCreatureAI(npc_brh_eye_beam);
}
