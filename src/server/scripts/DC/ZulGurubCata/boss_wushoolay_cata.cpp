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

// Wushoolay, one of the four bosses of the Cache of Madness: clouds of lightning on the ground, and a rush to somebody
// where he calls a bolt upon himself. Our own version; the public cores leave him empty.

#include "MotionMaster.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "zulgurub_cata.h"

namespace ZulGurubCata
{
namespace
{
enum Texts : uint8
{
    SAY_AGGRO               = 0,
    SAY_DEATH               = 1,
    SAY_LIGHTNING_CLOUD     = 2,
    SAY_SLAY                = 3,
    SAY_LIGHTNING_RUSH      = 4,
    SAY_WARNING             = 5
};

enum Events : uint32
{
    EVENT_FORKED_LIGHTNING  = 1,
    EVENT_LIGHTNING_CLOUD,
    EVENT_LIGHTNING_RUSH
};

// ----- numbers to calibrate -----
constexpr Milliseconds FORKED_LIGHTNING_NEXT    = 12s;
constexpr Milliseconds LIGHTNING_CLOUD_NEXT     = 20s;
constexpr Milliseconds LIGHTNING_RUSH_NEXT      = 25s;
constexpr Milliseconds LIGHTNING_ROD_CAST       = 3s;       // the time to run away
constexpr float LIGHTNING_ROD_RADIUS = 13.0f;
}

// 52286 - Wushoolay
struct boss_wushoolay_zg859 : public ZgCacheBossAI
{
    boss_wushoolay_zg859(Creature* creature) : ZgCacheBossAI(creature, SAY_SLAY, SAY_DEATH) { }

    void Reset() override
    {
        ZgCacheBossAI::Reset();
        if (!me->IsEngaged())
            me->SetReactState(REACT_AGGRESSIVE);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_FORKED_LIGHTNING, 6s);
        events.ScheduleEvent(EVENT_LIGHTNING_CLOUD, 10s);
        events.ScheduleEvent(EVENT_LIGHTNING_RUSH, 15500ms);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FORKED_LIGHTNING:
                DoCastVictim(SPELL_FORKED_LIGHTNING);
                events.Repeat(FORKED_LIGHTNING_NEXT);
                break;
            case EVENT_LIGHTNING_CLOUD:
                // The spell reaches 30 yards
                if (Unit const* target = SelectNonTank(28.0f))
                {
                    Talk(SAY_LIGHTNING_CLOUD);
                    me->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
                        SPELL_LIGHTNING_CLOUD, true);
                }
                events.Repeat(LIGHTNING_CLOUD_NEXT);
                break;
            case EVENT_LIGHTNING_RUSH:
                if (Unit const* target = SelectNonTank(50.0f))
                    Rush(target->GetPosition());
                events.Repeat(LIGHTNING_RUSH_NEXT);
                break;
            default:
                break;
        }
    }

private:
    // He rushes to the place where somebody stood when he began
    void Rush(Position const& place)
    {
        Talk(SAY_LIGHTNING_RUSH);
        DoCastSelf(SPELL_LIGHTNING_RUSH);
        events.DelayEvents(4s + LIGHTNING_ROD_CAST);
        scheduler.Schedule(2s, [this, place](TaskContext /*context*/)
        {
            me->SetReactState(REACT_PASSIVE);
            me->AttackStop();
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveCharge(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                SPEED_CHARGE, EVENT_CHARGE, nullptr, true);
        });
        scheduler.Schedule(3500ms, [this](TaskContext /*context*/)
        {
            me->RemoveAurasDueToSpell(SPELL_LIGHTNING_RUSH);
            me->GetMotionMaster()->Clear();
            HoldFacing(me->GetOrientation());
            // A whisper: it needs somebody who hears it
            for (Player* player : GetPlayers(me, 100.0f))
                Talk(SAY_WARNING, player);
            DoCastSelf(SPELL_LIGHTNING_ROD);
        });
        scheduler.Schedule(3500ms + LIGHTNING_ROD_CAST, [this](TaskContext /*context*/)
        {
            HitPlayers(me, SPELL_LIGHTNING_ROD_DAMAGE, [this](Player const* player)
            {
                return player->GetExactDist(me) < LIGHTNING_ROD_RADIUS;
            });
            ReleaseFacing();
            me->SetReactState(REACT_AGGRESSIVE);
        });
    }
};
}

void AddSC_boss_wushoolay_zg859()
{
    using namespace ZulGurubCata;
    RegisterZulGurubCataCreatureAI(boss_wushoolay_zg859);
}
