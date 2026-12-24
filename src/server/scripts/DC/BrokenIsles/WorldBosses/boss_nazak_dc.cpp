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
 * Na'zak the Fiend (110321), a spider in the catacombs of Falanaar in Suramar. Journal encounter 1783, quest 43513.
 *
 * Ported from the LegionCore 7.3.5 scripts (zone_suramar.cpp and world_boss_nazak.cpp, TrinityCore based).
 *
 * He sprays acid in front of him and wraps players in webs that the others have to cut open. Foundational Collapse
 * brings down rubble full of the power of the ley lines; what the players have not smashed when he begins to feed
 * makes him faster and bursts out of him over the whole cave, the harder the more of it there was.
 *
 *   boss_nazak_dc                   110321
 *   npc_nazak_web_dc                110578
 *   npc_nazak_rubble_dc             110417
 */

#include "CreatureScript.h"
#include "legion_world_bosses_dc.h"

using namespace DCLegionWB;

namespace
{
enum NazakSpells
{
    SPELL_CORRODING_SPRAY       = 219349,
    SPELL_WEB_WRAP              = 219861,
    SPELL_WEB_WRAP_STUN         = 219865,
    SPELL_FOUNDATIONAL_COLLAPSE = 219591,
    SPELL_RUBBLE_FALLS          = 219600,
    SPELL_ABSORB_LEYSTONES      = 219813,
    SPELL_LEY_INFUSION          = 219836,
    SPELL_LEY_DISCHARGE         = 220027
};

enum NazakEvents
{
    EVENT_CORRODING_SPRAY       = 1,
    EVENT_WEB_WRAP,
    EVENT_FOUNDATIONAL_COLLAPSE,
    EVENT_ABSORB_LEYSTONES,
    EVENT_LEY_DISCHARGE
};

enum NazakActions
{
    ACTION_ABSORB               = 1
};

constexpr float FightRange = 60.0f;

constexpr std::size_t WebsAtOnce = 3;
constexpr std::size_t PlayersPerWeb = 4;
constexpr Milliseconds WebTime = 10s;

constexpr uint32 RubbleAtOnce = 8;
constexpr Milliseconds RubblePause = 500ms;
constexpr Milliseconds RubbleTime = 60s;
constexpr float RubbleRange = 27.0f;
}

struct boss_nazak_dc : public LegionBossAI
{
    boss_nazak_dc(Creature* creature) : LegionBossAI(creature) { }

    void StartBoss() override
    {
        events.ScheduleEvent(EVENT_CORRODING_SPRAY, 12s);
        events.ScheduleEvent(EVENT_WEB_WRAP, 30s);
        events.ScheduleEvent(EVENT_FOUNDATIONAL_COLLAPSE, 57s);
    }

    void RunEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CORRODING_SPRAY:
                if (Unit* victim = me->GetVictim())
                    aimed.Start(me, victim, SPELL_CORRODING_SPRAY);

                events.ScheduleEvent(EVENT_CORRODING_SPRAY, 23s);
                break;
            case EVENT_WEB_WRAP:
                DoCastSelf(SPELL_WEB_WRAP);
                events.ScheduleEvent(EVENT_WEB_WRAP, 42s);
                break;
            case EVENT_FOUNDATIONAL_COLLAPSE:
                DoCastSelf(SPELL_FOUNDATIONAL_COLLAPSE);
                events.ScheduleEvent(EVENT_ABSORB_LEYSTONES, 6s);
                events.ScheduleEvent(EVENT_FOUNDATIONAL_COLLAPSE, 57s);
                break;
            case EVENT_ABSORB_LEYSTONES:
                DoCastSelf(SPELL_ABSORB_LEYSTONES);
                break;
            case EVENT_LEY_DISCHARGE:
                Discharge();
                break;
            default:
                break;
        }
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        switch (spell->Id)
        {
            case SPELL_WEB_WRAP:
                WrapPlayers();
                break;
            case SPELL_FOUNDATIONAL_COLLAPSE:
                DropRubble();
                break;
            case SPELL_ABSORB_LEYSTONES:
                summons.DoAction(ACTION_ABSORB, EntryCheckPredicate(NPC_NAZAK_RUBBLE));
                events.RescheduleEvent(EVENT_LEY_DISCHARGE, 1s);
                break;
            default:
                break;
        }
    }

private:
    void WrapPlayers()
    {
        std::size_t const fighters = FightersNear(me, me, FightRange).size();
        std::size_t const count = std::min(fighters / PlayersPerWeb, WebsAtOnce);
        for (Player* player : PickFighters(me, FightRange, count))
            if (player != me->GetVictim())
                if (Creature* web = SummonHelper(me, NPC_NAZAK_WEB, player->GetPosition(), WebTime))
                    web->CastSpell(player, SPELL_WEB_WRAP_STUN, true);
    }

    void DropRubble()
    {
        Pulse(me, RubblePause, [left = RubbleAtOnce](Unit* unit) mutable
        {
            Creature* nazak = unit->ToCreature();
            if (!nazak->IsAlive() || !nazak->IsInCombat())
                return false;

            Position const where = GroundPoint(nazak, frand(8.0f, RubbleRange), RandomAngle());
            CastAt(nazak, where, SPELL_RUBBLE_FALLS);
            nazak->SummonCreature(NPC_NAZAK_RUBBLE, where, TEMPSUMMON_TIMED_DESPAWN, uint32(RubbleTime.count()));
            return --left > 0;
        });
    }

    // Every second as long as the infusion lasts, with the strength of what he has eaten.
    void Discharge()
    {
        Aura const* infusion = me->GetAura(SPELL_LEY_INFUSION);
        if (!infusion)
            return;

        SpellInfo const* spell = sSpellMgr->AssertSpellInfo(SPELL_LEY_DISCHARGE);
        int32 const whole = spell->Effects[EFFECT_1].CalcValue(me);
        me->CastCustomSpell(SPELL_LEY_DISCHARGE, SPELLVALUE_BASE_POINT1,
            whole * infusion->GetStackAmount() / int32(RubbleAtOnce), me, true);
        events.ScheduleEvent(EVENT_LEY_DISCHARGE, 1s);
    }
};

// The web around one player. Whoever cuts it open sets the player free.
struct npc_nazak_web_dc : public BossAddAI
{
    npc_nazak_web_dc(Creature* creature) : BossAddAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_WEB_WRAP_STUN)
            _player = target->GetGUID();
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, _player))
            player->RemoveAurasDueToSpell(SPELL_WEB_WRAP_STUN);
    }

private:
    ObjectGuid _player;
};

struct npc_nazak_rubble_dc : public BossAddAI
{
    npc_nazak_rubble_dc(Creature* creature) : BossAddAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        Creature* boss = BossOf(me);
        if (action != ACTION_ABSORB || !me->IsAlive() || !boss)
            return;

        boss->CastSpell(boss, SPELL_LEY_INFUSION, true);
        me->DespawnOrUnsummon(500ms);
    }
};

void AddSC_boss_nazak_dc()
{
    RegisterCreatureAI(boss_nazak_dc);
    RegisterCreatureAI(npc_nazak_web_dc);
    RegisterCreatureAI(npc_nazak_rubble_dc);
}
