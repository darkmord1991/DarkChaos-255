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
 * Eye of Azshara: Serpentrix (map 1456).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/EyeofAzshara/boss_serpentrix.cpp), timers from ArgusCore
 * 7.3.5 (src/server/scripts/BrokenIsles/EyeOfAzshara/boss_serpentrix.cpp). Both are GPL-2.0-or-later.
 *
 *   boss_serpentrix_dc                 creature 91808
 *   npc_eoa_hydra_spawn                creature 97259, 97260
 *
 * DC deltas vs LegionCore:
 *   * Violent Winds are left out: a wind that pushes players does not exist in 3.3.5. With them goes the rule that the
 *     wind decides how fast the poison flies; each spit draws one of the three speeds.
 *   * Rampage starts when nobody has been in his reach for three seconds and ends when somebody comes, as in ArgusCore.
 *     An interrupt stops it too.
 *   * The script drops the puddles of the Toxic Wound itself; they lie half a minute.
 *
 * What a bot has to do: follow him to the next sinkhole, kill the hydra heads, leave the puddles.
 */

#include "SpellInfo.h"
#include "eye_of_azshara_dc.h"

using namespace EyeOfAzshara;
using namespace DCLegionFight;

namespace
{
enum SerpentrixTexts
{
    EMOTE_SUBMERGE                  = 0,
    EMOTE_TOXIC_WOUND               = 1
};

enum SerpentrixSpells
{
    SPELL_TOXIC_WOUND               = 191855,
    SPELL_TOXIC_PUDDLE              = 191856,
    SPELL_POISON_SPIT               = 192050,
    SPELL_POISON_SPIT_MEDIUM        = 191841,
    SPELL_POISON_SPIT_SLOW          = 191843,
    SPELL_POISON_SPIT_FAST          = 191845,
    SPELL_SUBMERGE                  = 191873,
    SPELL_RAMPAGE                   = 191848,
    SPELL_RAMPAGE_SPIT              = 191850,

    // Hydra heads
    SPELL_HYDRA_HEAD                = 202680,
    SPELL_BLAZING_NOVA              = 192003,
    SPELL_ARCANE_BLAST              = 192005
};

uint32 const spits[] = { SPELL_POISON_SPIT_MEDIUM, SPELL_POISON_SPIT_SLOW, SPELL_POISON_SPIT_FAST };

Position const sinkholes[] =
{
    { -3294.2f, 4460.5f, -1.8f, 5.7f },
    { -3304.2f, 4405.5f, -2.2f, 0.4f },
    { -3246.7f, 4479.6f, -1.4f, 4.6f },
    { -3256.4f, 4370.4f, -2.3f, 1.5f },
    { -3199.4f, 4384.9f, -1.8f, 2.4f },
    { -3192.2f, 4440.2f, -1.5f, 3.3f }
};

uint8 const PuddlesPerWound = 4;
int32 const SecondsWithoutReach = 3;
int32 const GraceAfterSubmerge = 10;
}

struct boss_serpentrix_dc : public EOABossAI
{
    boss_serpentrix_dc(Creature* creature) : EOABossAI(creature, DATA_SERPENTRIX)
    {
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        EOABossAI::Reset();
        _outOfReach = 0;
        _submerging = false;
        RemoveAurasFromPlayers(instance, { SPELL_TOXIC_WOUND });
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        Position const& home = me->GetHomePosition();
        if (me->IsAlive() && me->GetExactDist2d(&home) > 2.0f)
            me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());

        BossAI::EnterEvadeMode(why);
    }

    // His neck is long: he only cares for who comes right up to him.
    void MoveInLineOfSight(Unit* who) override
    {
        if (who->GetDistance(me) <= 3.0f)
            BossAI::MoveInLineOfSight(who);
    }

    void ScheduleTasks() override
    {
        ScheduleTimedEvent(5s, [this] { DoCastSelf(SPELL_TOXIC_WOUND); }, 20s);
        ScheduleTimedEvent(8s, [this] { DoCastSelf(SPELL_POISON_SPIT); }, 8s);
        ScheduleHealthCheckEvent({ 66, 33 }, [this]
        {
            _submerging = true;
            beside.Schedule(1ms, [this](TaskContext context)
            {
                // Again if something breaks the cast off: he always goes down.
                if (!_submerging)
                    return;

                if (!me->FindCurrentSpellBySpellId(SPELL_SUBMERGE))
                {
                    me->InterruptNonMeleeSpells(false);
                    if (DoCastSelf(SPELL_SUBMERGE) == SPELL_CAST_OK && !_saidSubmerge)
                    {
                        _saidSubmerge = true;
                        Talk(EMOTE_SUBMERGE);
                    }
                }

                context.Repeat(500ms);
            });
        });

        beside.Schedule(1s, [this](TaskContext context)
        {
            LookForReach();
            context.Repeat(1s);
        });
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        BossAI::OnSpellCast(spell);
        if (spell->Id == SPELL_SUBMERGE && _submerging)
            ComeUpElsewhere();
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        switch (spell->Id)
        {
            case SPELL_POISON_SPIT:
            case SPELL_RAMPAGE_SPIT:
                me->CastSpell(target, spits[urand(0, uint32(std::size(spits)) - 1)], true);
                break;
            case SPELL_TOXIC_WOUND:
                if (target->IsPlayer())
                {
                    Talk(EMOTE_TOXIC_WOUND, target);
                    LeaveTrail(target->GetGUID());
                }
                break;
            default:
                break;
        }
    }

    void JustSummoned(Creature* summon) override
    {
        EOABossAI::JustSummoned(summon);
        if (summon->GetEntry() == NPC_BLAZING_HYDRA_SPAWN || summon->GetEntry() == NPC_ARCANE_HYDRA_SPAWN)
            me->CastSpell(summon, SPELL_HYDRA_HEAD, true);
    }

    void JustDied(Unit* killer) override
    {
        EOABossAI::JustDied(killer);
        RemoveAurasFromPlayers(instance, { SPELL_TOXIC_WOUND });
    }

private:
    // A puddle at the feet of the wounded every second and a half.
    void LeaveTrail(ObjectGuid const& wounded)
    {
        beside.Schedule(1500ms, [this, wounded](TaskContext context)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, wounded);
            if (!player || !player->IsAlive() || !player->HasAura(SPELL_TOXIC_WOUND))
                return;

            Position const place = OnGround(player, player->GetPositionX(), player->GetPositionY(),
                player->GetPositionZ());
            me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_TOXIC_PUDDLE, true);
            if (context.GetRepeatCounter() + 1 < PuddlesPerWound)
                context.Repeat(1500ms);
        });
    }

    void ComeUpElsewhere()
    {
        _submerging = false;
        _saidSubmerge = false;
        _outOfReach = -GraceAfterSubmerge;

        std::vector<Position> others;
        for (Position const& sinkhole : sinkholes)
            if (me->GetExactDist2d(&sinkhole) > 10.0f)
                others.push_back(sinkhole);

        Position const& place = others[urand(0, uint32(others.size()) - 1)];
        me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), place.GetOrientation());

        for (uint8 side = 0; side < 2; ++side)
        {
            uint32 const entry = side && IsHeroic() ? NPC_ARCANE_HYDRA_SPAWN : NPC_BLAZING_HYDRA_SPAWN;
            Position const spot = OnGround(me, place, 8.0f, place.GetOrientation() + float(M_PI) * (0.5f + side));
            me->SummonCreature(entry, spot, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
        }
    }

    // He does not move. Whoever stands beside him keeps him busy, whoever it is; with nobody there he rampages.
    void LookForReach()
    {
        Unit* victim = me->GetVictim();
        if (!victim || _submerging)
            return;

        Player* reached = nullptr;
        if (me->IsWithinMeleeRange(victim))
            reached = victim->ToPlayer();
        else
            for (Player* player : LivingPlayersNear(me, 60.0f))
                if (me->IsWithinMeleeRange(player) && me->IsInCombatWith(player))
                {
                    reached = player;
                    break;
                }

        if (reached || me->IsWithinMeleeRange(victim))
        {
            _outOfReach = 0;
            if (me->HasAura(SPELL_RAMPAGE))
            {
                me->InterruptNonMeleeSpells(false);
                me->RemoveAurasDueToSpell(SPELL_RAMPAGE);
            }

            // The one he hates most is far away: he turns to who is there.
            if (reached && reached != victim)
            {
                me->GetThreatMgr().ModifyThreatByPercent(victim, -100);
                me->AddThreat(reached, 10000.0f);
            }

            return;
        }

        if (++_outOfReach >= SecondsWithoutReach && !me->HasUnitState(UNIT_STATE_CASTING))
            DoCastSelf(SPELL_RAMPAGE);
    }

    int32 _outOfReach = 0;                          // seconds; below zero while they are on their way to him
    bool _submerging = false;
    bool _saidSubmerge = false;
};

// 97259 - Blazing Hydra Spawn, 97260 - Arcane Hydra Spawn: two more of his heads. What hurts them hurts him too.
struct npc_eoa_hydra_spawn : public ScriptedAI
{
    npc_eoa_hydra_spawn(Creature* creature) : ScriptedAI(creature)
    {
        me->SetCombatMovement(false);
        scheduler.SetValidator([this] { return !me->HasUnitState(UNIT_STATE_CASTING); });
    }

    void Reset() override
    {
        scheduler.CancelAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (me->GetEntry() == NPC_BLAZING_HYDRA_SPAWN)
            ScheduleTimedEvent(2s, [this] { DoCastSelf(SPELL_BLAZING_NOVA); }, 8s);
        else
            ScheduleTimedEvent(2s, [this] { DoCastRandomTarget(SPELL_ARCANE_BLAST, 0, 100.0f, true); }, 4s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);
        DoMeleeAttackIfReady();
    }
};

void AddSC_boss_serpentrix_dc()
{
    RegisterEOACreatureAI(boss_serpentrix_dc);
    RegisterEOACreatureAI(npc_eoa_hydra_spawn);
}
