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

// Renataki, one of the four bosses of the Cache of Madness: he vanishes and falls upon somebody from behind, and he
// leaps from one player to the next with a thousand blades. Our own version; the public cores leave him empty.

#include "Containers.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "zulgurub_cata.h"

namespace ZulGurubCata
{
namespace
{
enum Texts : uint8
{
    SAY_THOUSAND_BLADES     = 0,
    SAY_AGGRO               = 1,
    SAY_DEATH               = 2,
    SAY_SLAY                = 3,
    SAY_AMBUSH              = 4
};

enum Events : uint32
{
    EVENT_DEADLY_POISON     = 1,
    EVENT_VANISH,
    EVENT_THOUSAND_BLADES
};

// ----- numbers to calibrate -----
constexpr Milliseconds POISON_NEXT      = 5s;
constexpr Milliseconds VANISH_NEXT      = 46500ms;
constexpr Milliseconds VANISH_TIME      = 2500ms;
constexpr Milliseconds BLADES_NEXT      = 45s;
constexpr uint32 BLADES_SECONDS = 8;
constexpr float BLADES_RADIUS = 8.0f;
constexpr float BLADES_BOT_SHARE = 0.6f;
constexpr uint32 FRENZY_HEALTH = 30;
}

// 52269 - Renataki
struct boss_renataki_zg859 : public ZgCacheBossAI
{
    boss_renataki_zg859(Creature* creature) : ZgCacheBossAI(creature, SAY_SLAY, SAY_DEATH) { }

    void Reset() override
    {
        ZgCacheBossAI::Reset();
        if (me->IsEngaged())
            return;

        me->RemoveAurasDueToSpell(SPELL_VANISH);
        me->SetReactState(REACT_AGGRESSIVE);
        _leapt.Clear();
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_DEADLY_POISON, 5s);
        events.ScheduleEvent(EVENT_VANISH, 15s);
        events.ScheduleEvent(EVENT_THOUSAND_BLADES, 34s);
        ScheduleHealthCheckEvent(FRENZY_HEALTH, [this]
        {
            scheduler.Schedule(1ms, [this](TaskContext /*context*/)
            {
                DoCastSelf(SPELL_RENATAKI_FRENZY, true);
            });
        });
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_DEADLY_POISON:
                CastAt(SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true), SPELL_DEADLY_POISON);
                events.Repeat(POISON_NEXT);
                break;
            case EVENT_VANISH:
                Vanish();
                events.Repeat(VANISH_NEXT);
                break;
            case EVENT_THOUSAND_BLADES:
                StartBlades();
                events.Repeat(BLADES_NEXT);
                break;
            default:
                break;
        }
    }

private:
    void StopFighting()
    {
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->StopMoving();
    }

    void Vanish()
    {
        // Chosen now: once he cannot be seen, nobody stands in his list any more
        Unit const* target = SelectNonTank(60.0f);
        if (!target)
            return;

        StopFighting();
        DoCastSelf(SPELL_VANISH, true);
        events.DelayEvents(VANISH_TIME + 1s);
        scheduler.Schedule(VANISH_TIME, [this, guid = target->GetGUID()](TaskContext /*context*/)
        {
            Ambush(guid);
        });
    }

    void Ambush(ObjectGuid const& guid)
    {
        Unit* target = ObjectAccessor::GetUnit(*me, guid);
        if (!target || !target->IsAlive())
            target = SelectRandomPlayer(me, 80.0f);

        if (target)
        {
            float const behind = target->GetOrientation() + float(M_PI);
            Position const pos = GetGroundPoint(target, *target, behind, 2.0f);
            me->NearTeleportTo(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), target->GetOrientation());
        }

        me->RemoveAurasDueToSpell(SPELL_VANISH);
        me->SetReactState(REACT_AGGRESSIVE);
        if (!target)
            return;

        Talk(SAY_AMBUSH);
        DoCast(target, SPELL_AMBUSH, true);
    }

    void StartBlades()
    {
        Talk(SAY_THOUSAND_BLADES);
        DoCastSelf(SPELL_THOUSAND_BLADES);
        events.DelayEvents(Seconds(BLADES_SECONDS + 2));
        scheduler.Schedule(2s, [this](TaskContext context)
        {
            if (context.GetRepeatCounter() == 0)
                StopFighting();

            if (context.GetRepeatCounter() >= BLADES_SECONDS)
            {
                me->RemoveAurasDueToSpell(SPELL_THOUSAND_BLADES);
                me->SetReactState(REACT_AGGRESSIVE);
                return;
            }

            LeapToAnother();
            context.Repeat(1s);
        });
    }

    void LeapToAnother()
    {
        std::vector<Player*> const found = GetPlayers(me, 60.0f, [this](Player const* player)
        {
            return player->GetGUID() != _leapt;
        });
        Player const* target = found.empty() ? SelectRandomPlayer(me, 60.0f) :
            Acore::Containers::SelectRandomContainerElement(found);
        if (!target)
            return;

        _leapt = target->GetGUID();
        Position const pos = GetGroundPoint(target, *target, frand(0.0f, 2.0f * float(M_PI)), 1.5f);
        me->NearTeleportTo(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), pos.GetAbsoluteAngle(target));

        // The leap ends his channel, and with it what one sees of the blades
        if (!me->HasAura(SPELL_THOUSAND_BLADES))
            me->AddAura(SPELL_THOUSAND_BLADES, me);

        // Nobody can step out of this one, so bots feel more of it than of other blows. All of it would be too much:
        // they stand close together, and then every leap hits every one of them.
        HitPlayers(me, SPELL_THOUSAND_BLADES_DAMAGE, [this](Player const* player)
        {
            return player->GetExactDist(me) < BLADES_RADIUS;
        }, BLADES_BOT_SHARE);
    }

    ObjectGuid _leapt;
};
}

void AddSC_boss_renataki_zg859()
{
    using namespace ZulGurubCata;
    RegisterZulGurubCataCreatureAI(boss_renataki_zg859);
}
