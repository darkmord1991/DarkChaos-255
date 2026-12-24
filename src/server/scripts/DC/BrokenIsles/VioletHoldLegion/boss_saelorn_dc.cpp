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
 * Assault on Violet Hold (map 1544): Sael'orn.
 *
 * Follows boss_saelorn.cpp of LegionCore Reforged (GPL-2.0-or-later like its bases).
 *
 *   boss_saelorn                       creature 102387
 *   npc_vhl_phase_spider               creature 102434
 *
 * DC deltas vs Reforged:
 *   * A Phase Spider hunts one player for fifteen seconds and is gone; the next one comes 27 seconds after the last. In
 *     Reforged one spider stayed for the whole fight and changed its prey.
 *   * It stands still while its prey looks at it. Its prey is told so.
 *   * Heroic: Toxic Blood is spread by the script, from the player who has it.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "violet_hold_legion_dc.h"

namespace VioletHoldLegion::Saelorn
{
enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_FIRST                       = 1,            // six lines, one after the other
    SAY_LAST                        = 6,
    SAY_DEATH                       = 7
};

enum Spells
{
    SPELL_VENOM_SPRAY               = 202414,
    SPELL_WEB_GRAB                  = 202462,
    SPELL_FEL_DETONATION            = 202473,
    SPELL_TOXIC_BLOOD               = 210504,
    SPELL_TOXIC_BLOOD_SPREADS       = 210505,
    SPELL_CREEPING_SLAUGHTER        = 202306
};

enum Events
{
    EVENT_VENOM_SPRAY               = 1,
    EVENT_WEB_GRAB,
    EVENT_FEL_DETONATION,
    EVENT_PHASE_SPIDER,
    EVENT_TOXIC_BLOOD,
    EVENT_TOXIC_BLOOD_SPREADS,
    EVENT_TALK
};

uint32 const NPC_PHASE_SPIDER       = 102434;

struct boss_saelorn : public VHLBossAI
{
    boss_saelorn(Creature* creature) : VHLBossAI(creature, DATA_SAELORN) { }

    void StartFight(Unit* /*who*/) override
    {
        SayToMap(me, SAY_AGGRO);
        _line = SAY_FIRST;
        events.ScheduleEvent(EVENT_VENOM_SPRAY, 3s);
        events.ScheduleEvent(EVENT_WEB_GRAB, 14s);
        events.ScheduleEvent(EVENT_PHASE_SPIDER, 20s);
        events.ScheduleEvent(EVENT_TALK, 13s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_TOXIC_BLOOD, 10s);
    }

    void EndFight() override
    {
        SayToMap(me, SAY_DEATH);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_VENOM_SPRAY:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 35.0f, true))
                {
                    FaceNow(me, me->GetAngle(target));
                    DoCast(target, SPELL_VENOM_SPRAY);
                }
                events.ScheduleEvent(EVENT_VENOM_SPRAY, 27s);
                break;
            case EVENT_WEB_GRAB:
                if (Unit* target = SelectTarget(SelectTargetMethod::MaxDistance, 0, 50.0f, true))
                    DoCast(target, SPELL_WEB_GRAB);
                events.ScheduleEvent(EVENT_FEL_DETONATION, 500ms);
                events.ScheduleEvent(EVENT_WEB_GRAB, 27s);
                break;
            case EVENT_FEL_DETONATION:
                DoCastSelf(SPELL_FEL_DETONATION);
                break;
            case EVENT_PHASE_SPIDER:
                if (Unit* target = RandomTarget(60.0f))
                    if (Creature* spider = me->SummonCreature(NPC_PHASE_SPIDER, FloorSpotNear(target, 8.0f, 12.0f),
                        TEMPSUMMON_TIMED_DESPAWN, 16000))
                        spider->AI()->SetGUID(target->GetGUID());
                events.ScheduleEvent(EVENT_PHASE_SPIDER, 27s);
                break;
            case EVENT_TOXIC_BLOOD:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                {
                    _toxic = target->GetGUID();
                    _spreads = 6;
                    DoCast(target, SPELL_TOXIC_BLOOD);
                    events.RescheduleEvent(EVENT_TOXIC_BLOOD_SPREADS, 1500ms);
                }
                events.ScheduleEvent(EVENT_TOXIC_BLOOD, 22s);
                break;
            case EVENT_TOXIC_BLOOD_SPREADS:
                if (Player* target = ObjectAccessor::GetPlayer(*me, _toxic))
                    if (target->IsAlive() && --_spreads)
                    {
                        if (target->HasAura(SPELL_TOXIC_BLOOD))
                            DoCast(target, SPELL_TOXIC_BLOOD_SPREADS, true);
                        events.ScheduleEvent(EVENT_TOXIC_BLOOD_SPREADS, 1500ms);
                    }
                break;
            case EVENT_TALK:
                SayToMap(me, _line++);
                if (_line <= SAY_LAST)
                    events.ScheduleEvent(EVENT_TALK, 13s);
                break;
            default:
                break;
        }
    }

private:
    ObjectGuid _toxic;
    uint8 _line = SAY_FIRST;
    uint8 _spreads = 0;
};

struct npc_vhl_phase_spider : public ScriptedAI
{
    npc_vhl_phase_spider(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->SetSpeed(MOVE_RUN, 0.8f);
        me->SetSpeed(MOVE_WALK, 0.8f);
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _prey = guid;
        if (Player* prey = ObjectAccessor::GetPlayer(*me, _prey))
        {
            me->AddAura(SPELL_CREEPING_SLAUGHTER, prey);
            prey->GetSession()->SendAreaTriggerMessage(
                "A spider creeps up on you! It stands still while you look at it.");
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _bite = _bite > diff ? _bite - diff : 0;
        if (_check > diff)
        {
            _check -= diff;
            return;
        }

        _check = 250;
        Player* prey = ObjectAccessor::GetPlayer(*me, _prey);
        if (!prey || !prey->IsAlive())
        {
            me->DespawnOrUnsummon();
            return;
        }

        bool const isSeen = prey->isInFront(me);
        if (isSeen != _isStill)
        {
            _isStill = isSeen;
            me->GetMotionMaster()->Clear();
            if (_isStill)
            {
                me->GetMotionMaster()->MoveIdle();
                me->StopMoving();
            }
            else
                me->GetMotionMaster()->MoveFollow(prey, 0.5f, 0.0f);
        }

        if (!_isStill && !_bite && me->IsWithinDist3d(prey, 4.0f))
        {
            _bite = 2000;
            me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED);
            me->AttackerStateUpdate(prey, BASE_ATTACK, false, true);
        }
    }

private:
    ObjectGuid _prey;
    uint32 _check = 1500;
    uint32 _bite = 0;
    bool _isStill = true;
};
}

void AddSC_boss_saelorn_dc()
{
    using namespace VioletHoldLegion;
    using namespace VioletHoldLegion::Saelorn;

    RegisterVHLCreatureAI(boss_saelorn);
    RegisterVHLCreatureAI(npc_vhl_phase_spider);
}
