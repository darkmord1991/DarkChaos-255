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
 * Halls of Valor (map 1477): Hymdall, the guard of the gate.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/HallsofValor/boss_hymdall.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_hymdall_dc                    creature 94960
 *   npc_hov_storm_drake                creature 97788
 *   npc_hov_dancing_blade              creature 97960
 *
 * What a player has to do: leave the whirling blade, leave the lane of the drake (it comes five seconds after the
 * horn), do not stand in front of him. A bot is sent out of the blade; the rest costs it health, not the fight.
 *
 * DC deltas vs LegionCore:
 *   * He yields at a tenth of his health, also when one hit would take more. He kneels at his place and goes.
 *   * The breath of the drakes and the whirl of the blade are areas of Legion's client. Here the drake hurts whom it
 *     flies over, and the blade holds its bleeding (193234) on everybody within its six yards.
 *   * Ball Lightning (heroic, 193240 and 188405) is left out: a chain of moving areas without any data in the sources.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "halls_of_valor_dc.h"

namespace HallsOfValor::Hymdall
{
enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_HORN                        = 1,
    EMOTE_HORN                      = 2,
    SAY_BLOODLETTING                = 3,
    SAY_YIELD                       = 4
};

enum Spells
{
    SPELL_HORN_OF_VALOR             = 191284,
    SPELL_DANCING_BLADE             = 193235,
    SPELL_BLOODLETTING_SWEEP        = 193092,

    // The blade
    SPELL_DANCING_BLADE_LOOK        = 193214,
    SPELL_DANCING_BLADE_WHIRL       = 193234,

    // The drake
    SPELL_STORM_BREATH_LOOK         = 188404,
    SPELL_STORM_BREATH_DAMAGE       = 192961
};

enum Events
{
    EVENT_HORN_OF_VALOR             = 1,
    EVENT_SUMMON_DRAKE,
    EVENT_DANCING_BLADE,
    EVENT_BLOODLETTING_SWEEP,
    EVENT_CHECK_ROOM,

    // The drake
    EVENT_FLY,
    EVENT_BREATH
};

enum Points
{
    POINT_HOME                      = 1,
    POINT_END_OF_LANE               = 1
};

Position const RoomCenter = { 3534.61f, 529.10f, 616.71f, 0.0f };
Position const BehindTheDoor = { 3560.0f, 529.10f, 617.0f, 3.14f };
float const RoomRange = 36.0f;
// From door to door: he stands 32 yards west of the middle.
float const LeashRange = 46.0f;
int32 const YieldHealth = 10;

// The drakes cross the room in one of three lanes, from either side.
float const LaneX[] = { 3566.12f, 3534.45f, 3502.45f };
float const LaneNorth = 675.0f;
float const LaneSouth = 383.0f;
float const LaneHeight = 626.44f;
float const DrakeSpeed = 24.5f;
float const BreathRange = 8.0f;
uint8 const DrakesAtMost = 3;

float const BladeRange = 6.0f;
Milliseconds const BladeTime = 30s;

// 94960
struct boss_hymdall_dc : public BossAI
{
    boss_hymdall_dc(Creature* creature) : BossAI(creature, DATA_HYMDALL) { }

    void InitializeAI() override
    {
        // He gave up before the server was started again.
        if (instance->IsBossDone(DATA_HYMDALL))
        {
            _yielded = true;
            YieldFight(me);
            me->DespawnOrUnsummon(1s);
            return;
        }

        BossAI::InitializeAI();
    }

    void Reset() override
    {
        if (_yielded)
            return;

        _Reset();
        _drakes = 0;
        ClearBleeding();
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        PullBotsInside(me->GetMap(), RoomCenter, RoomRange + 6.0f, BehindTheDoor);
        events.ScheduleEvent(EVENT_CHECK_ROOM, 2s);
        events.ScheduleEvent(EVENT_HORN_OF_VALOR, 6s);
        events.ScheduleEvent(EVENT_DANCING_BLADE, 15s);
        events.ScheduleEvent(EVENT_BLOODLETTING_SWEEP, 20s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_yielded)
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustSummoned(Creature* summon) override
    {
        // A blade thrown before he gave up can land after it.
        if (_yielded || !me->IsInCombat())
        {
            summon->DespawnOrUnsummon(1ms);
            return;
        }

        summons.Summon(summon);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damagetype,
        SpellSchoolMask damageSchoolMask) override
    {
        if (_yielded)
        {
            damage = 0;
            return;
        }

        BossAI::DamageTaken(attacker, damage, damagetype, damageSchoolMask);

        if (me->HealthBelowPctDamaged(YieldHealth, damage))
        {
            damage = 0;
            if (me->IsInCombat())
                GiveUp();
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (_yielded && type == POINT_MOTION_TYPE && id == POINT_HOME)
        {
            me->SetFacingTo(me->GetHomePosition().GetOrientation());
            me->SetStandState(UNIT_STAND_STATE_KNEEL);
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CHECK_ROOM:
                if (me->GetExactDist2d(&RoomCenter) > LeashRange)
                {
                    EnterEvadeMode(EVADE_REASON_BOUNDARY);
                    return;
                }
                events.Repeat(2s);
                break;
            case EVENT_HORN_OF_VALOR:
                SayIfText(me, SAY_HORN);
                SayIfText(me, EMOTE_HORN);
                DoCastSelf(SPELL_HORN_OF_VALOR);
                _drakes = std::min<uint8>(_drakes + 1, DrakesAtMost);
                _lane = urand(0, 2);
                _fromNorth = urand(0, 1);
                for (uint8 i = 0; i < _drakes; ++i)
                    events.ScheduleEvent(EVENT_SUMMON_DRAKE, Seconds(5 * (i + 1)));
                events.Repeat(30s);
                break;
            case EVENT_SUMMON_DRAKE:
                me->SummonCreature(NPC_STORM_DRAKE, LaneX[_lane], _fromNorth ? LaneNorth : LaneSouth, LaneHeight,
                    _fromNorth ? 4.712f : 1.571f, TEMPSUMMON_TIMED_DESPAWN, 25 * IN_MILLISECONDS);
                _lane = (_lane + 1) % 3;
                break;
            case EVENT_DANCING_BLADE:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 80.0f, true))
                    DoCast(target, SPELL_DANCING_BLADE);
                events.Repeat(11s);
                break;
            case EVENT_BLOODLETTING_SWEEP:
                SayIfText(me, SAY_BLOODLETTING);
                if (Unit* victim = me->GetVictim())
                    FaceNow(me, victim);
                DoCastVictim(SPELL_BLOODLETTING_SWEEP);
                events.Repeat(26s);
                break;
            default:
                break;
        }
    }

private:
    void ClearBleeding()
    {
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_DANCING_BLADE_WHIRL);
    }

    void GiveUp()
    {
        _yielded = true;
        SayIfText(me, SAY_YIELD);
        _JustDied();
        ClearBleeding();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        CreditYield(me);
        YieldFight(me);
        me->GetMotionMaster()->MovePoint(POINT_HOME, me->GetHomePosition());
        me->DespawnOrUnsummon(20s);
    }

    uint8 _drakes = 0;
    uint8 _lane = 0;
    bool _fromNorth = false;
    bool _yielded = false;
};

// 97788 - Storm Drake: waits three seconds at the end of its lane, then breathes on everything below it.
struct npc_hov_storm_drake : public ScriptedAI
{
    npc_hov_storm_drake(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
        me->SetCanFly(true);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (summoner)
            _owner = summoner->GetGUID();
        _events.ScheduleEvent(EVENT_FLY, 3s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_END_OF_LANE)
            return;

        _events.Reset();
        me->DespawnOrUnsummon(1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 const eventId = _events.ExecuteEvent())
        {
            if (eventId == EVENT_FLY)
            {
                DoCastSelf(SPELL_STORM_BREATH_LOOK, true);
                bool const isNorth = me->GetPositionY() > (LaneNorth + LaneSouth) / 2.0f;
                me->GetMotionMaster()->MovePoint(POINT_END_OF_LANE, me->GetPositionX(), isNorth ? LaneSouth : LaneNorth,
                    me->GetPositionZ(), FORCED_MOVEMENT_FLY, DrakeSpeed, 0.0f, false, true);
                _events.ScheduleEvent(EVENT_BREATH, 250ms);
            }
            else if (eventId == EVENT_BREATH)
            {
                for (Player* player : LivingPlayers(me->GetMap()))
                    if (player->IsWithinDist2d(me, BreathRange))
                        me->CastSpell(player, SPELL_STORM_BREATH_DAMAGE, TRIGGERED_FULL_MASK, nullptr, nullptr, _owner);
                _events.Repeat(300ms);
            }
        }
    }

private:
    EventMap _events;
    ObjectGuid _owner;
};

// 97960 - Dancing Blade: whirls half a minute where it has landed.
struct npc_hov_dancing_blade : public ScriptedAI
{
    npc_hov_dancing_blade(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void InitializeAI() override
    {
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->SetImmuneToAll(true);
        me->DespawnOrUnsummon(BladeTime);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (!_isWhirling)
        {
            _isWhirling = true;
            DoCastSelf(SPELL_DANCING_BLADE_LOOK, true);
        }

        _timer += diff;
        if (_timer < 500)
            return;

        _timer = 0;
        for (Player* player : LivingPlayers(me->GetMap()))
        {
            if (!player->IsWithinDist2d(me, BladeRange)
                || std::fabs(player->GetPositionZ() - me->GetPositionZ()) > 5.0f)
                continue;

            HoldAura(me, player, SPELL_DANCING_BLADE_WHIRL, 1s);
            SendBotOut(player, me->GetPosition(), BladeRange + 2.0f);
        }
    }

private:
    uint32 _timer = 0;
    bool _isWhirling = false;
};
}

void AddSC_boss_hymdall_dc()
{
    using namespace HallsOfValor;
    using namespace HallsOfValor::Hymdall;

    RegisterHOVCreatureAI(boss_hymdall_dc);
    RegisterHOVCreatureAI(npc_hov_storm_drake);
    RegisterHOVCreatureAI(npc_hov_dancing_blade);
}
