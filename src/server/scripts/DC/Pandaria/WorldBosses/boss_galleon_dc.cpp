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
 * World boss of the Valley of the Four Winds: Galleon and Salyis's Warband.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/boss_galion.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_galleon_dc                      creature 62346
 *   npc_galleon_cannon_dc                creature 62355
 *   npc_salyin_skirmisher_dc             creature 62350
 *   npc_salyin_warmonger_dc              creature 62351
 *   spell_galleon_stomp_dc               spell 121787
 *   spell_galleon_cannon_barrage_dc      spell 121600
 *   spell_galleon_fire_shot_dc           spell 121673
 *
 * Galleon is a vehicle: two cannons, four riflemen and Chief Salyis ride on him (vehicle_template_accessory; the core
 * puts them back after a reset). They fight as long as he does and nobody can target them.
 *
 *   - Stomp every minute: everybody within 100 yards who fights him, with a stun
 *   - each cannon throws a shell at somebody's place every 30 seconds: 10 yards, seen by its flight only
 *   - the riflemen shoot at up to three players at a time
 *   - six to nine Warmongers on foot every minute; one of them pulls somebody to him now and then
 */

#include "CreatureScript.h"
#include "ScriptMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "Vehicle.h"
#include "world_bosses_dc.h"

using namespace DCPandariaWB;

namespace
{
enum GalleonSpells : uint32
{
    SPELL_CANNON_BARRAGE        = 121577,
    SPELL_FIRE_SHOT             = 121673,
    SPELL_IMPALING_PULL         = 121747,
    SPELL_STOMP                 = 121787
};

enum GalleonEvents
{
    EVENT_STOMP                 = 1,
    EVENT_WARMONGERS,
    EVENT_BERSERK,

    // the crew
    EVENT_SHOOT                 = 10,
    EVENT_PULL
};

// The row of 121787 is an older one of this server with MoP's own damage; the staged spells are at level 230.
constexpr float StompFactor = 0.2294f;
constexpr std::size_t MaxWarmongers = 18;
}

struct boss_galleon_dc : public PandariaBossAI
{
    boss_galleon_dc(Creature* creature) : PandariaBossAI(creature, { 120.0f, 100.0f, 10.0f }) { }

    void StartFight() override
    {
        events.ScheduleEvent(EVENT_STOMP, 50s);
        events.ScheduleEvent(EVENT_WARMONGERS, 60s);
        events.ScheduleEvent(EVENT_BERSERK, 15min);
    }

    // The crew is not in the list of summons: the vehicle keeps it through a reset. It goes when he dies.
    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() == NPC_SALYIN_WARMONGER)
            PandariaBossAI::JustSummoned(summon);
        else
            _crew.push_back(summon->GetGUID());
    }

    void EndFight(bool won) override
    {
        if (!won)
            return;

        for (ObjectGuid const& guid : _crew)
            if (Creature* rider = ObjectAccessor::GetCreature(*me, guid))
                rider->DespawnOrUnsummon(2s);
        _crew.clear();
    }

    void RunEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_STOMP:
                DoCastSelf(SPELL_STOMP, true);
                events.ScheduleEvent(EVENT_STOMP, 60s);
                break;
            case EVENT_WARMONGERS:
                SummonWarmongers();
                events.ScheduleEvent(EVENT_WARMONGERS, 60s);
                break;
            case EVENT_BERSERK:
                DoCastSelf(SPELL_BERSERK, true);
                break;
            default:
                break;
        }
    }

private:
    void SummonWarmongers()
    {
        std::size_t const present = PlayersNear(me, 100.0f).size();
        std::size_t const wave = std::clamp<std::size_t>(present / 4, 6, 9);
        std::size_t const room = MaxWarmongers - std::min(MaxWarmongers, summons.size());
        for (std::size_t i = 0; i < std::min(wave, room); ++i)
        {
            Position pos = me->GetNearPosition(10.0f, 2.0f * float(M_PI) * float(i) / float(wave));
            me->SummonCreature(NPC_SALYIN_WARMONGER, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);
        }
    }

    std::vector<ObjectGuid> _crew;
};

// Somebody who rides on Galleon: acts while he fights, and does nothing else.
class GalleonCrewAI : public ScriptedAI
{
public:
    explicit GalleonCrewAI(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    virtual void Schedule() = 0;
    virtual void Shoot(Creature* galleon) = 0;

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    // The vehicle calls this when Galleon goes home. A rider has no way home of its own that would end the evade
    // state: the core would leave it in there, and he would never shoot again.
    void EnterEvadeMode(EvadeReason why) override
    {
        ScriptedAI::EnterEvadeMode(why);
        me->ClearUnitState(UNIT_STATE_EVADE);
    }

    void UpdateAI(uint32 diff) override
    {
        Creature* galleon = me->GetVehicleCreatureBase();
        if (!galleon || !galleon->IsAlive() || !galleon->IsInCombat())
        {
            _fighting = false;
            return;
        }

        if (!_fighting)
        {
            _fighting = true;
            events.Reset();
            Schedule();
        }

        events.Update(diff);
        while (events.ExecuteEvent())
            Shoot(galleon);
    }

protected:
    EventMap events;

private:
    bool _fighting = false;
};

struct npc_galleon_cannon_dc : public GalleonCrewAI
{
    npc_galleon_cannon_dc(Creature* creature) : GalleonCrewAI(creature) { }

    // Two cannons, one after the other
    void Schedule() override
    {
        events.ScheduleEvent(EVENT_SHOOT, me->GetTransSeat() == 0 ? 15s : 30s);
    }

    void Shoot(Creature* galleon) override
    {
        if (Player* player = PickVictim(galleon, 80.0f))
            me->CastSpell(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(), SPELL_CANNON_BARRAGE,
                true);
        events.ScheduleEvent(EVENT_SHOOT, 30s);
    }
};

struct npc_salyin_skirmisher_dc : public GalleonCrewAI
{
    npc_salyin_skirmisher_dc(Creature* creature) : GalleonCrewAI(creature) { }

    void Schedule() override
    {
        events.ScheduleEvent(EVENT_SHOOT, 3s, 16s);
    }

    void Shoot(Creature* /*galleon*/) override
    {
        DoCastSelf(SPELL_FIRE_SHOT, true);
        events.ScheduleEvent(EVENT_SHOOT, 3s, 16s);
    }
};

struct npc_salyin_warmonger_dc : public ScriptedAI
{
    npc_salyin_warmonger_dc(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        AttackSomebody();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_PULL, 10s, 40s);
    }

    // One that has lost its victim looks for the next, it does not walk home.
    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (me->IsAlive() && !AttackSomebody())
            me->DespawnOrUnsummon(1s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_events.ExecuteEvent() == EVENT_PULL)
        {
            Player* player = PickVictim(me, 60.0f);
            if (player && !me->IsWithinDistInMap(player, 10.0f))
                DoCast(player, SPELL_IMPALING_PULL);
            _events.ScheduleEvent(EVENT_PULL, 50s);
        }

        DoMeleeAttackIfReady();
    }

private:
    bool AttackSomebody()
    {
        Player* player = PickVictim(me, 60.0f);
        if (player)
            AttackStart(player);

        return player != nullptr;
    }

    EventMap _events;
};

// 121787 - Stomp
class spell_galleon_stomp_dc : public SpellScript
{
    PrepareSpellScript(spell_galleon_stomp_dc);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        KeepFighters(targets, GetCaster());
    }

    void HandleHit(SpellEffIndex /*effIndex*/)
    {
        SetHitDamage(int32(GetHitDamage() * StompFactor));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_galleon_stomp_dc::FilterTargets, EFFECT_ALL,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_galleon_stomp_dc::HandleHit, EFFECT_1, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 121600 - Cannon Barrage, the shell on the ground
class spell_galleon_cannon_barrage_dc : public SpellScript
{
    PrepareSpellScript(spell_galleon_cannon_barrage_dc);

    void HandleHit(SpellEffIndex /*effIndex*/)
    {
        SetHitDamage(SpareBot(GetHitUnit(), GetHitDamage()));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_galleon_cannon_barrage_dc::HandleHit, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 121673 - Fire Shot: MoP shoots at half of the players near, that is for ten of them; here up to three
class spell_galleon_fire_shot_dc : public SpellScript
{
    PrepareSpellScript(spell_galleon_fire_shot_dc);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Creature* galleon = GetCaster()->GetVehicleCreatureBase();
        KeepFighters(targets, galleon ? galleon : GetCaster());
        targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });
        Acore::Containers::RandomResize(targets, 3);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_galleon_fire_shot_dc::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

void AddSC_boss_galleon_dc()
{
    RegisterCreatureAI(boss_galleon_dc);
    RegisterCreatureAI(npc_galleon_cannon_dc);
    RegisterCreatureAI(npc_salyin_skirmisher_dc);
    RegisterCreatureAI(npc_salyin_warmonger_dc);
    RegisterSpellScript(spell_galleon_stomp_dc);
    RegisterSpellScript(spell_galleon_cannon_barrage_dc);
    RegisterSpellScript(spell_galleon_fire_shot_dc);
}
