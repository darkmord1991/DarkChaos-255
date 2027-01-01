/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Gri'lek, one of the four bosses of the Cache of Madness: lines of cracks that burst, and an avatar that hunts one
// player. Our own version; the public cores leave him empty. Differences from Cataclysm on purpose: only a person is
// hunted away from the tank. Without one he stays with the tank and grows much less strong, because bots do not run.

#include "MotionMaster.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "ThreatManager.h"
#include "zulgurub_cata.h"

namespace ZulGurubCata
{
namespace
{
enum Texts : uint8
{
    SAY_AGGRO               = 0,
    SAY_DEATH               = 1,
    SAY_PURSUIT             = 2,
    SAY_SLAY                = 3,
    SAY_CAUGHT_NOBODY       = 4,
    SAY_WARNING             = 5
};

enum Events : uint32
{
    EVENT_ENTANGLING_ROOTS  = 1,
    EVENT_RUPTURE_LINE,
    EVENT_AVATAR,
    EVENT_AVATAR_END
};

// ----- numbers to calibrate -----
constexpr Milliseconds ROOTS_NEXT       = 20s;
constexpr float ROOTS_RANGE = 30.0f;            // of the spell
constexpr Milliseconds RUPTURE_NEXT     = 17s;
constexpr Milliseconds AVATAR_NEXT      = 45s;
constexpr Milliseconds AVATAR_TIME      = 16s;
constexpr int32 AVATAR_DAMAGE_PEOPLE = 200;     // per cent more
constexpr int32 AVATAR_DAMAGE_TANK = 30;        // while he stays with the tank

// The line of cracks bursts a while after it has opened
constexpr Milliseconds RUPTURE_DELAY    = 3500ms;
constexpr float RUPTURE_LENGTH = 45.0f;
constexpr float RUPTURE_HALF_WIDTH = 2.5f;
constexpr uint32 RUPTURE_CRACKS = 12;
constexpr float RUPTURE_CRACK_FLIGHT = 33.0f;   // the mark of a crack flies 10 yards a second
}

// 52258 - Gri'lek
struct boss_grilek_zg859 : public ZgCacheBossAI
{
    boss_grilek_zg859(Creature* creature) : ZgCacheBossAI(creature, SAY_SLAY, SAY_DEATH) { }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        _pursued.Clear();
        events.ScheduleEvent(EVENT_ENTANGLING_ROOTS, 8s);
        events.ScheduleEvent(EVENT_RUPTURE_LINE, 12s);
        events.ScheduleEvent(EVENT_AVATAR, 17s);
    }

    void KilledUnit(Unit* victim) override
    {
        ZgCacheBossAI::KilledUnit(victim);
        // He has caught him: the others need not suffer the rest of it
        if (_pursued && victim->GetGUID() == _pursued)
            events.RescheduleEvent(EVENT_AVATAR_END, 1ms);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ENTANGLING_ROOTS:
                CastAt(SelectNonTank(ROOTS_RANGE), SPELL_ENTANGLING_ROOTS);
                events.Repeat(ROOTS_NEXT);
                break;
            case EVENT_RUPTURE_LINE:
                OpenRuptureLine();
                events.Repeat(RUPTURE_NEXT);
                break;
            case EVENT_AVATAR:
                StartPursuit();
                events.ScheduleEvent(EVENT_AVATAR_END, AVATAR_TIME);
                events.Repeat(AVATAR_NEXT);
                break;
            case EVENT_AVATAR_END:
                EndPursuit();
                break;
            default:
                break;
        }
    }

private:
    void OpenRuptureLine()
    {
        Unit* target = SelectNonTank(45.0f);
        if (!target)
            return;

        float const angle = me->GetAngle(target);
        Position const start = me->GetPosition();
        // Only the look of the blow, and it reaches ten yards: at the one before him, not at the end of the line
        DoCastVictim(SPELL_RUPTURE_LINE);
        Creature* thrower = CallThrower(me, GetGroundPoint(me, start, angle, RUPTURE_LENGTH / 2.0f),
            angle + float(M_PI) / 2.0f, RUPTURE_CRACK_FLIGHT);
        for (uint32 i = 1; i <= RUPTURE_CRACKS; ++i)
        {
            Position const pos = GetGroundPoint(me, start, angle, RUPTURE_LENGTH * float(i) / float(RUPTURE_CRACKS));
            thrower->CastSpell(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), SPELL_RUPTURE_LINE_CRACK,
                true);
        }

        scheduler.Schedule(RUPTURE_DELAY, [this, start, angle](TaskContext /*context*/)
        {
            // The avatar raises all physical damage. It is meant for his blows, the cracks stay as strong as always.
            AuraEffect const* avatar = me->GetAuraEffect(SPELL_AVATAR, EFFECT_0);
            float const share = avatar ? 100.0f / (100.0f + float(avatar->GetAmount())) : 1.0f;
            HitPlayers(me, SPELL_RUPTURE_LINE_DAMAGE, [&start, angle](Player const* player)
            {
                return IsInLane(*player, start, angle, RUPTURE_LENGTH, RUPTURE_HALF_WIDTH);
            }, BOT_SHARE, share);
        });
    }

    void StartPursuit()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, [this](Unit const* unit)
        {
            return unit->IsPlayer() && !IsBotPlayer(unit) && unit != me->GetVictim() && me->IsWithinDist(unit, 60.0f);
        });
        bool const hunts = target != nullptr;
        if (!target)
            target = me->GetVictim();
        if (!target)
            return;

        _pursued = target->GetGUID();
        Talk(SAY_WARNING, target);
        Talk(SAY_PURSUIT, target);
        me->CastCustomSpell(SPELL_AVATAR, SPELLVALUE_BASE_POINT0, hunts ? AVATAR_DAMAGE_PEOPLE : AVATAR_DAMAGE_TANK, me,
            true);
        DoCast(target, SPELL_GRILEK_PURSUIT);
        if (hunts)
            me->GetThreatMgr().FixateTarget(target);
    }

    void EndPursuit()
    {
        if (!_pursued)
            return;

        if (Unit const* target = ObjectAccessor::GetUnit(*me, _pursued))
            if (target->IsAlive())
                Talk(SAY_CAUGHT_NOBODY);

        _pursued.Clear();
        me->GetThreatMgr().ClearFixate();
        me->RemoveAurasDueToSpell(SPELL_AVATAR);
        RemoveAuraFromPlayers(me, SPELL_GRILEK_PURSUIT);
    }

    ObjectGuid _pursued;
};
}

void AddSC_boss_grilek_zg859()
{
    using namespace ZulGurubCata;
    RegisterZulGurubCataCreatureAI(boss_grilek_zg859);
}
