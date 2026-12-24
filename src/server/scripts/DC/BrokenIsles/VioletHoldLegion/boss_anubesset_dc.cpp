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
 * Assault on Violet Hold (map 1544): Anub'esset.
 *
 * Follows boss_anubesset.cpp of LegionCore Reforged (GPL-2.0-or-later like its bases).
 *
 *   boss_anubesset                     creature 102246
 *   npc_vhl_spitting_scarab            creature 102271
 *   npc_vhl_blistering_beetle          creature 102540
 *   spell_vhl_impale                   202353
 *
 * DC deltas vs Reforged:
 *   * Impale runs along the line to where its target stood when he began: a player who leaves the line is not hit. Each
 *     player is hit once by a line. 17 blows five yards wide do the work of Reforged's 120.
 *   * Call of the Swarm brings three scarabs, summoned by the script during its channel. They do not burrow.
 *   * Heroic: the beetle walks after one player and bursts when it reaches them or dies; its puddle is a ground area.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "violet_hold_legion_dc.h"

namespace VioletHoldLegion::Anubesset
{
enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_IMPALE_1                    = 1,
    SAY_IMPALE_2                    = 2,
    SAY_SWARM                       = 3,
    SAY_DEATH                       = 4
};

enum Spells
{
    SPELL_MANDIBLE_STRIKE           = 202217,
    SPELL_IMPALE                    = 202341,
    SPELL_IMPALE_BLOW               = 202353,
    SPELL_CALL_OF_THE_SWARM         = 201863,

    SPELL_POISON_SPIT               = 202300,
    SPELL_FIXATED                   = 202480,
    SPELL_BLISTERING_OOZE           = 202487
};

enum Events
{
    EVENT_MANDIBLE_STRIKE           = 1,
    EVENT_IMPALE,
    EVENT_CALL_OF_THE_SWARM,
    EVENT_BLISTERING_BEETLE
};

enum Creatures
{
    NPC_SPITTING_SCARAB             = 102271,
    NPC_BLISTERING_BEETLE           = 102540
};

struct boss_anubesset : public VHLBossAI
{
    boss_anubesset(Creature* creature) : VHLBossAI(creature, DATA_ANUBESSET) { }

    void StartFight(Unit* /*who*/) override
    {
        SayToMap(me, SAY_AGGRO);
        events.ScheduleEvent(EVENT_MANDIBLE_STRIKE, 8s);
        events.ScheduleEvent(EVENT_IMPALE, 14s);
        events.ScheduleEvent(EVENT_CALL_OF_THE_SWARM, 25s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_BLISTERING_BEETLE, 20s);
    }

    void EndFight() override
    {
        SayToMap(me, SAY_DEATH);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        VHLBossAI::OnSpellCast(spellInfo);

        if (spellInfo->Id != SPELL_IMPALE)
            return;

        _impaled.clear();
        FaceNow(me, _impaleAngle);
        for (uint8 i = 0; i < 17; ++i)
        {
            float const dist = 4.0f + 3.5f * i;
            float const x = me->GetPositionX() + dist * std::cos(_impaleAngle);
            float const y = me->GetPositionY() + dist * std::sin(_impaleAngle);
            float const floor = me->GetMapHeight(x, y, me->GetPositionZ() + 5.0f, true, 20.0f);
            if (floor > INVALID_HEIGHT)
                me->CastSpell(x, y, floor, SPELL_IMPALE_BLOW, true);
        }
    }

    // True the first time this line meets the unit.
    bool MarkImpaled(ObjectGuid const& guid)
    {
        if (std::find(_impaled.begin(), _impaled.end(), guid) != _impaled.end())
            return false;

        _impaled.push_back(guid);
        return true;
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_MANDIBLE_STRIKE:
                DoCastVictim(SPELL_MANDIBLE_STRIKE);
                events.ScheduleEvent(EVENT_MANDIBLE_STRIKE, 23s);
                break;
            case EVENT_IMPALE:
                if (Unit* target = RandomTarget(70.0f))
                {
                    SayToMap(me, RAND(SAY_IMPALE_1, SAY_IMPALE_2));
                    _impaleAngle = me->GetAngle(target);
                    DoCast(target, SPELL_IMPALE);
                }
                events.ScheduleEvent(EVENT_IMPALE, 23s);
                break;
            case EVENT_CALL_OF_THE_SWARM:
                SayToMap(me, SAY_SWARM);
                for (uint8 i = 0; i < 3; ++i)
                    me->SummonCreature(NPC_SPITTING_SCARAB, FloorSpotNear(me, 6.0f, 14.0f));
                DoCastSelf(SPELL_CALL_OF_THE_SWARM);
                events.ScheduleEvent(EVENT_CALL_OF_THE_SWARM, 60s);
                break;
            case EVENT_BLISTERING_BEETLE:
                if (Unit* target = RandomTarget(60.0f))
                    if (Creature* beetle = me->SummonCreature(NPC_BLISTERING_BEETLE,
                        FloorSpotNear(target, 10.0f, 16.0f), TEMPSUMMON_TIMED_DESPAWN, 40000))
                        beetle->AI()->SetGUID(target->GetGUID());
                events.ScheduleEvent(EVENT_BLISTERING_BEETLE, 20s);
                break;
            default:
                break;
        }
    }

private:
    std::vector<ObjectGuid> _impaled;
    float _impaleAngle = 0.0f;
};

struct npc_vhl_spitting_scarab : public ScriptedAI
{
    npc_vhl_spitting_scarab(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _spit = urand(1500, 4000);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim() || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_spit > diff)
            _spit -= diff;
        else
        {
            _spit = 6000;
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                DoCast(target, SPELL_POISON_SPIT);
        }

        DoMeleeAttackIfReady();
    }

private:
    uint32 _spit = 2000;
};

struct npc_vhl_blistering_beetle : public ScriptedAI
{
    npc_vhl_blistering_beetle(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetSpeed(MOVE_RUN, 0.6f);
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _target = guid;
        if (Player* target = ObjectAccessor::GetPlayer(*me, _target))
        {
            DoCast(target, SPELL_FIXATED, true);
            me->GetMotionMaster()->MoveFollow(target, 0.5f, 0.0f);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        Burst();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsAlive() || _hasBurst)
            return;

        if (_check > diff)
        {
            _check -= diff;
            return;
        }

        _check = 500;
        Player* target = ObjectAccessor::GetPlayer(*me, _target);
        if (!target || !target->IsAlive())
        {
            me->DespawnOrUnsummon();
            return;
        }

        if (me->IsWithinDist3d(target, 3.0f))
        {
            Burst();
            me->DespawnOrUnsummon(500ms);
        }
    }

private:
    // The puddle belongs to the boss: a dead or gone beetle could not hold it.
    void Burst()
    {
        if (_hasBurst)
            return;

        _hasBurst = true;
        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* boss = instance->GetCreature(DATA_ANUBESSET))
                if (boss->IsAlive())
                    boss->CastSpell(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), SPELL_BLISTERING_OOZE,
                        true);
    }

    ObjectGuid _target;
    uint32 _check = 1500;
    bool _hasBurst = false;
};

// 202353 - Impale: one line meets each player once
class spell_vhl_impale : public SpellScript
{
    PrepareSpellScript(spell_vhl_impale);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Creature* caster = GetCaster()->ToCreature();
        if (!caster || caster->GetEntry() != NPC_ANUBESSET)
            return;

        boss_anubesset* boss = CAST_AI(boss_anubesset, caster->AI());
        if (!boss)
            return;

        targets.remove_if([boss](WorldObject* target)
        {
            return !boss->MarkImpaled(target->GetGUID());
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_vhl_impale::FilterTargets, EFFECT_0,
            TARGET_UNIT_DEST_AREA_ENEMY);
    }
};
}

void AddSC_boss_anubesset_dc()
{
    using namespace VioletHoldLegion;
    using namespace VioletHoldLegion::Anubesset;

    RegisterVHLCreatureAI(boss_anubesset);
    RegisterVHLCreatureAI(npc_vhl_spitting_scarab);
    RegisterVHLCreatureAI(npc_vhl_blistering_beetle);
    RegisterSpellScript(spell_vhl_impale);
}
