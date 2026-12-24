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
 * Assault on Violet Hold (map 1544): Blood-Princess Thal'ena.
 *
 * Follows boss_blood_princess_thalena.cpp of LegionCore Reforged (GPL-2.0-or-later like its bases).
 *
 *   boss_blood_princess_thalena        creature 102431
 *   npc_vhl_congealed_blood            creature 102941
 *
 * DC deltas vs Reforged:
 *   * Her gift, the Essence, goes on by itself: 30 seconds after the first kiss the next player gets it, and so on, the
 *     tank last. In Legion a gifted player has to bite another one with a button that only shows then, or she takes
 *     them over. 3.3.5 has no such button (aura 260) and bots would not press it.
 *   * The Shroud hits everybody without the Essence every two seconds, harder for each gifted player, as there.
 *   * Heroic: two Congealed Bloods a time walk to her. One that arrives heals her and hits everybody.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "violet_hold_legion_dc.h"

namespace VioletHoldLegion::Thalena
{
enum Texts
{
    SAY_AGGRO                       = 0
};

enum Spells
{
    SPELL_SHROUD_OF_SORROW          = 203057,
    SPELL_VAMPYRS_KISS              = 202676,
    SPELL_VAMPYRS_KISS_DAMAGE       = 202766,
    SPELL_ESSENCE_COUNTDOWN         = 202779,
    SPELL_FRENZIED_BLOODTHIRST      = 202792,
    SPELL_BLOOD_SWARM               = 202659,
    SPELL_BLOOD_SWARM_HIT           = 203364,
    SPELL_BLOOD_SWARM_POOL          = 202944,
    SPELL_ETERNAL_HUNGER            = 203462
};

enum Events
{
    EVENT_SHROUD_OF_SORROW          = 1,
    EVENT_VAMPYRS_KISS,
    EVENT_ESSENCE_SPREADS,
    EVENT_BLOOD_SWARM,
    EVENT_BLOOD_CALL
};

enum Creatures
{
    NPC_POOL_OF_BLOOD               = 102659,
    NPC_CONGEALED_BLOOD             = 102941
};

struct boss_blood_princess_thalena : public VHLBossAI
{
    boss_blood_princess_thalena(Creature* creature) : VHLBossAI(creature, DATA_THALENA) { }

    void ResetFight() override
    {
        TakeTheEssence();
    }

    void StartFight(Unit* /*who*/) override
    {
        SayToMap(me, SAY_AGGRO);
        events.ScheduleEvent(EVENT_SHROUD_OF_SORROW, 2s);
        events.ScheduleEvent(EVENT_VAMPYRS_KISS, 6s);
        events.ScheduleEvent(EVENT_BLOOD_SWARM, 14s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_BLOOD_CALL, 22s);
    }

    void EndFight() override
    {
        TakeTheEssence();
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() == NPC_POOL_OF_BLOOD)
        {
            summon->SetReactState(REACT_PASSIVE);
            summon->SetImmuneToAll(true);
            summon->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        }
        else
            DoZoneInCombat(summon);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_VAMPYRS_KISS && target->IsPlayer())
        {
            GiveEssence(target);
            events.ScheduleEvent(EVENT_ESSENCE_SPREADS, 30s);
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SHROUD_OF_SORROW:
                Shroud();
                events.ScheduleEvent(EVENT_SHROUD_OF_SORROW, 2s);
                break;
            case EVENT_VAMPYRS_KISS:
                if (Unit* target = RandomTarget(60.0f))
                    DoCast(target, SPELL_VAMPYRS_KISS);
                break;
            case EVENT_ESSENCE_SPREADS:
                if (Unit* target = NextForTheEssence())
                {
                    GiveEssence(target);
                    events.ScheduleEvent(EVENT_ESSENCE_SPREADS, 30s);
                }
                break;
            case EVENT_BLOOD_SWARM:
                BloodSwarm();
                events.ScheduleEvent(EVENT_BLOOD_SWARM, 21s);
                break;
            case EVENT_BLOOD_CALL:
                for (uint8 i = 0; i < 2; ++i)
                    me->SummonCreature(NPC_CONGEALED_BLOOD, FloorSpotNear(me, 18.0f, 28.0f), TEMPSUMMON_TIMED_DESPAWN,
                        45000);
                events.ScheduleEvent(EVENT_BLOOD_CALL, 30s);
                break;
            default:
                break;
        }
    }

private:
    void TakeTheEssence()
    {
        for (uint32 spellId : { uint32(SPELL_ESSENCE), uint32(SPELL_ESSENCE_COUNTDOWN),
            uint32(SPELL_FRENZIED_BLOODTHIRST) })
            instance->DoRemoveAurasDueToSpellOnPlayers(spellId);
    }

    void GiveEssence(Unit* target)
    {
        DoCast(target, SPELL_VAMPYRS_KISS_DAMAGE, true);
        // The bite brings Legion's countdown to the biting button with it.
        target->RemoveAurasDueToSpell(SPELL_ESSENCE_COUNTDOWN);
        if (target->IsAlive())
            target->CastSpell(target, SPELL_ESSENCE, true);
    }

    // The tank last: the Essence takes the threat of whoever has it.
    Unit* NextForTheEssence()
    {
        for (Player* player : LivingPlayers(me->GetMap()))
            if (player != me->GetVictim() && !player->HasAura(SPELL_ESSENCE) && me->IsWithinDist3d(player, 60.0f))
                return player;

        return nullptr;
    }

    void Shroud()
    {
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_SHROUD_OF_SORROW);
        if (!spellInfo)
            return;

        std::vector<Player*> targets;
        int32 gifted = 0;
        for (Player* player : LivingPlayers(me->GetMap()))
        {
            if (player->HasAura(SPELL_ESSENCE))
                ++gifted;
            else if (me->IsWithinDist3d(player, 100.0f))
                targets.push_back(player);
        }

        int32 const damage = spellInfo->Effects[EFFECT_0].CalcValue(me) * std::max(gifted, 1);
        for (Player* player : targets)
            me->CastCustomSpell(SPELL_SHROUD_OF_SORROW, SPELLVALUE_BASE_POINT0, damage, player, true);
    }

    void BloodSwarm()
    {
        DoCastSelf(SPELL_BLOOD_SWARM);
        std::list<Unit*> targets;
        SelectTargetList(targets, 2, SelectTargetMethod::Random, 0, 60.0f, true);
        for (Unit* target : targets)
        {
            float const x = target->GetPositionX();
            float const y = target->GetPositionY();
            float const z = target->GetPositionZ();
            me->CastSpell(x, y, z, SPELL_BLOOD_SWARM_HIT, true);
            me->CastSpell(x, y, z, SPELL_BLOOD_SWARM_POOL, true);
        }
    }
};

struct npc_vhl_congealed_blood : public ScriptedAI
{
    npc_vhl_congealed_blood(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetSpeed(MOVE_RUN, 0.4f);
        me->SetSpeed(MOVE_WALK, 0.4f);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsAlive())
            return;

        if (_check > diff)
        {
            _check -= diff;
            return;
        }

        _check = 1000;
        InstanceScript* instance = me->GetInstanceScript();
        Creature* boss = instance ? instance->GetCreature(DATA_THALENA) : nullptr;
        if (!boss || !boss->IsAlive() || !boss->IsInCombat())
        {
            me->DespawnOrUnsummon();
            return;
        }

        if (me->IsWithinCombatRange(boss, 3.0f))
        {
            boss->CastSpell(boss, SPELL_ETERNAL_HUNGER, true);
            me->DespawnOrUnsummon(500ms);
            _check = 5000;
            return;
        }

        me->GetMotionMaster()->MovePoint(1, boss->GetPosition());
    }

private:
    uint32 _check = 1500;
};
}

void AddSC_boss_blood_princess_thalena_dc()
{
    using namespace VioletHoldLegion;
    using namespace VioletHoldLegion::Thalena;

    RegisterVHLCreatureAI(boss_blood_princess_thalena);
    RegisterVHLCreatureAI(npc_vhl_congealed_blood);
}
