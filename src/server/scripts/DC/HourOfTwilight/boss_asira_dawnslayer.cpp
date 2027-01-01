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

// Asira Dawnslayer: she kills the drake that Thrall has waited for, and jumps down into the canyon. She marks casters
// for silence, throws smoke, and for the last part of her health blades turn away every small blow.
// The course comes from MiauCore, ArgusCore and Legends-of-Azeroth (GPL version 2 or later), written anew here.
// Differences on purpose: the Mark of Silence is for heroic and Mythic only; the Blade Barrier lets a part of the small
// blows through and falls by itself, so that no group can be too weak for it.

#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "hour_of_twilight.h"
#include <algorithm>
#include <array>

namespace HourOfTwilight
{
namespace
{
enum Texts : uint8
{
    SAY_LITTLE_LIZARD           = 0,
    SAY_OUT_OF_THE_WAY          = 1,
    SAY_AGGRO                   = 2,
    SAY_SMOKE                   = 3,
    SAY_DEATH                   = 5
};

enum Events : uint32
{
    EVENT_MARK                  = 1,
    EVENT_SMOKE,
    EVENT_BLADE_BARRIER
};

// ----- numbers to calibrate -----
constexpr Milliseconds MARK_NEXT            = 25s;
constexpr Milliseconds MARK_HOLDS           = 20s;
constexpr Milliseconds KNIFE_PAUSE          = 4s;       // between two knives at the same player
constexpr uint32 KNIVES_FOR_BOTS            = 2;        // bots do not stop casting: after so many the mark is gone
constexpr Milliseconds SMOKE_FIRST          = 11s;
constexpr Milliseconds SMOKE_NEXT           = 24s;
constexpr uint32 SMOKE_SECONDS              = 12;
constexpr float SMOKE_RADIUS                = 8.0f;
constexpr float SMOKE_BOT_SHARE             = 0.25f;
constexpr uint32 BARRIER_HEALTH             = 30;
constexpr Milliseconds BARRIER_PAUSE        = 22s;      // from the end of one to the next

// The barrier: a single blow above the limit breaks it. A bot or player of level 170-190 strikes for 10,000 to 60,000
// at once, with an average of about 20,000, so one of the bigger or critical blows of five people does it soon.
// Normal, heroic, Mythic; the lesser one that follows holds half as much.
constexpr std::array<uint32, 3> BARRIER_LIMIT = { 22000, 30000, 36000 };
constexpr float BARRIER_LETS_THROUGH        = 0.2f;     // of every smaller blow
constexpr Milliseconds BARRIER_HOLDS        = 20s;
constexpr Milliseconds BARRIER_HOLDS_BOTS   = 10s;
constexpr Milliseconds LESSER_HOLDS         = 6s;

Position const rockPos          = { 4222.21f, 562.27f, 13.76f, 6.23f };
Position const groundPos        = { 4248.82f, 584.81f, -5.81f, 5.99f };
Position const drakeInTheAir    = { 4256.0f, 578.0f, 16.0f, 3.4f };

enum class Barrier : uint8
{
    None,
    Full,
    Lesser
};

struct SilenceMark
{
    ObjectGuid player;
    Milliseconds left = 0ms;
    Milliseconds pause = 0ms;
    uint32 knives = 0;
};
}

// 54968 - Asira Dawnslayer
struct boss_asira_dawnslayer : public HotBossAI
{
    boss_asira_dawnslayer(Creature* creature) : HotBossAI(creature, DATA_ASIRA, SAY_DEATH) { }

    void Reset() override
    {
        HotBossAI::Reset();
        ClearFight();
    }

    void Show() override
    {
        me->NearTeleportTo(rockPos.GetPositionX(), rockPos.GetPositionY(), rockPos.GetPositionZ(),
            rockPos.GetOrientation());

        // With a keystone she jumps down at once
        bool const brief = IsKeystoneRunning(me->GetMap());
        if (!brief)
            ShootDrake();
        show.Schedule(brief ? 1s : 8s, [this](TaskContext /*context*/)
        {
            Talk(SAY_OUT_OF_THE_WAY);
            me->GetMotionMaster()->MoveJump(groundPos, 16.0f, 10.0f);
        });
        show.Schedule(brief ? 5s : 12s, [this](TaskContext /*context*/)
        {
            // Wherever the jump has ended: here she fights, and here she comes back to
            if (me->GetExactDist(groundPos) > 4.0f)
                me->NearTeleportTo(groundPos.GetPositionX(), groundPos.GetPositionY(), groundPos.GetPositionZ(),
                    groundPos.GetOrientation());
            me->SetHomePosition(groundPos);
            GetReady(60.0f);
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_SMOKE, SMOKE_FIRST);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_MARK, 5s);
        ScheduleHealthCheckEvent(BARRIER_HEALTH, [this]
        {
            events.ScheduleEvent(EVENT_BLADE_BARRIER, 1ms);
        });
        scheduler.Schedule(500ms, [this](TaskContext context)
        {
            CheckMarks(500ms);
            context.Repeat();
        });
    }

    void JustDied(Unit* killer) override
    {
        ClearFight();
        HotBossAI::JustDied(killer);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damageType, SpellSchoolMask schoolMask) override
    {
        // Only blows of others: nothing that kills her by command
        if (_barrier != Barrier::None && attacker && attacker != me)
        {
            uint32 const limit = GetBarrierLimit() / (_barrier == Barrier::Lesser ? 2 : 1);
            if (damage < limit)
                damage = uint32(float(damage) * BARRIER_LETS_THROUGH);
            else
                _barrierBroken = true;
        }

        HotBossAI::DamageTaken(attacker, damage, damageType, schoolMask);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_MARK:
                Mark();
                events.Repeat(MARK_NEXT);
                break;
            case EVENT_SMOKE:
                ThrowSmoke();
                events.Repeat(SMOKE_NEXT);
                break;
            case EVENT_BLADE_BARRIER:
                RaiseBarrier();
                break;
            default:
                break;
        }
    }

private:
    // Only something to see: she shoots a drake of Thrall's out of the air
    void ShootDrake()
    {
        if (Creature* drake = me->SummonCreature(NPC_LIFE_WARDEN_THRALL, drakeInTheAir, TEMPSUMMON_TIMED_DESPAWN,
            25 * IN_MILLISECONDS))
        {
            drake->SetCanFly(true);
            drake->SetDisableGravity(true);
            _drake = drake->GetGUID();
        }

        show.Schedule(2s, [this](TaskContext /*context*/)
        {
            Talk(SAY_LITTLE_LIZARD);
        });
        show.Schedule(6s, [this](TaskContext /*context*/)
        {
            // The core lets a dead one fall
            if (Creature* drake = ObjectAccessor::GetCreature(*me, _drake))
                drake->KillSelf();
        });
    }

    void ClearFight()
    {
        RemoveAuraFromPlayers(me, SPELL_MARK_OF_SILENCE);
        RemoveDifficultyAura(me, SPELL_BLADE_BARRIER);
        RemoveDifficultyAura(me, SPELL_LESSER_BLADE_BARRIER);
        me->RemoveDynObject(GetDifficultySpell(me, SPELL_CHOKING_SMOKE_BOMB));
        _marks.clear();
        _barrier = Barrier::None;
        _barrierBroken = false;
        _barrierLeft = 0ms;
    }

    // ----- Mark of Silence: whoever casts with it on him gets a knife; somebody who stands in between catches it -----
    void Mark()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, [this](Unit const* unit)
        {
            return unit->IsPlayer() && unit != me->GetVictim() && unit->getPowerType() == POWER_MANA &&
                std::none_of(_marks.begin(), _marks.end(), [unit](SilenceMark const& mark)
            {
                return mark.player == unit->GetGUID();
            });
        });
        if (!target)
            return;

        CastAt(target, SPELL_MARK_OF_SILENCE, true);
        _marks.push_back({ target->GetGUID(), MARK_HOLDS });
    }

    void CheckMarks(Milliseconds passed)
    {
        CheckBarrier(passed);

        // The knives fly after this loop: one of them may kill the last player, and then she forgets all marks
        GuidVector casters;
        for (SilenceMark& mark : _marks)
        {
            mark.left -= passed;
            mark.pause = std::max(mark.pause - passed, Milliseconds(0ms));
            Player* player = ObjectAccessor::GetPlayer(*me, mark.player);
            if (!player || !player->IsAlive() || !HasDifficultyAura(player, SPELL_MARK_OF_SILENCE))
            {
                mark.left = 0ms;
                continue;
            }

            if (mark.pause > 0ms || !player->HasUnitState(UNIT_STATE_CASTING))
                continue;

            mark.pause = KNIFE_PAUSE;
            ++mark.knives;
            casters.push_back(mark.player);
            if (IsBotPlayer(player) && mark.knives >= KNIVES_FOR_BOTS)
            {
                RemoveDifficultyAura(player, SPELL_MARK_OF_SILENCE);
                mark.left = 0ms;
            }
        }

        std::erase_if(_marks, [](SilenceMark const& mark)
        {
            return mark.left <= 0ms;
        });

        for (ObjectGuid const& guid : casters)
            ThrowKnife(guid);
    }

    void ThrowKnife(ObjectGuid const& guid)
    {
        Player* marked = ObjectAccessor::GetPlayer(*me, guid);
        if (!marked || !marked->IsAlive())
            return;

        float const angle = me->GetAngle(marked);
        float const distance = me->GetExactDist2d(marked);
        Player* hit = marked;
        float nearest = distance;
        for (Player* player : GetPlayers(me, distance + 5.0f))
        {
            LanePlace const place = GetLanePlace(*player, *me, angle);
            if (player != marked && place.along > 0.5f && place.along < nearest && place.beside < 1.5f)
            {
                hit = player;
                nearest = place.along;
            }
        }

        HitPlayer(me, hit, SPELL_THROW_KNIFE, IsBotPlayer(hit) ? BOT_SHARE : 1.0f);
        if (hit == marked && marked->IsAlive())
            me->CastSpell(marked, SPELL_SILENCED, true);
    }

    // ----- Choking Smoke Bomb -----
    void ThrowSmoke()
    {
        Talk(SAY_SMOKE);
        Position const place = me->GetPosition();
        DoCastSelf(SPELL_CHOKING_SMOKE_BOMB, true);
        scheduler.Schedule(2s, [this, place, left = SMOKE_SECONDS - 1](TaskContext context) mutable
        {
            HitPlayers(me, SPELL_CHOKING_SMOKE_DAMAGE, [&place](Player const* player)
            {
                return IsOnSpot(*player, place, SMOKE_RADIUS);
            }, SMOKE_BOT_SHARE);
            if (--left)
                context.Repeat(1s);
        });

        // A tank who is a bot stays where he stands. She steps out of her own smoke, and he comes after her.
        if (!IsGroupOfBots(me->GetMap()))
            return;

        scheduler.Schedule(1500ms, [this, place](TaskContext /*context*/)
        {
            float const angle = me->GetExactDist2d(groundPos) > 6.0f ?
                me->GetAngle(groundPos.GetPositionX(), groundPos.GetPositionY()) : frand(0.0f, 2.0f * float(M_PI));
            me->GetMotionMaster()->MovePoint(1, GetGroundPoint(me, place, angle, 14.0f), FORCED_MOVEMENT_RUN);
        });
        scheduler.Schedule(4s, [this](TaskContext /*context*/)
        {
            if (Unit* victim = me->GetVictim())
                me->GetMotionMaster()->MoveChase(victim);
        });
    }

    // ----- Blade Barrier -----
    [[nodiscard]] uint32 GetBarrierLimit() const
    {
        return BARRIER_LIMIT[me->GetMap()->IsMythic() ? 2 : IsHeroic() ? 1 : 0];
    }

    void RaiseBarrier()
    {
        DoCastSelf(SPELL_BLADE_BARRIER, true);
        _barrier = Barrier::Full;
        _barrierBroken = false;
        _barrierLeft = IsGroupOfBots(me->GetMap()) ? BARRIER_HOLDS_BOTS : BARRIER_HOLDS;
    }

    // Twice a second and not in the blow itself: auras change here, and she may just be dying
    void CheckBarrier(Milliseconds passed)
    {
        if (_barrier == Barrier::None)
            return;

        _barrierLeft -= passed;
        if (!_barrierBroken && _barrierLeft > 0ms)
            return;

        if (_barrier == Barrier::Full && _barrierBroken)
        {
            RemoveDifficultyAura(me, SPELL_BLADE_BARRIER);
            DoCastSelf(SPELL_LESSER_BLADE_BARRIER, true);
            _barrier = Barrier::Lesser;
            _barrierBroken = false;
            _barrierLeft = LESSER_HOLDS;
            return;
        }

        RemoveDifficultyAura(me, SPELL_BLADE_BARRIER);
        RemoveDifficultyAura(me, SPELL_LESSER_BLADE_BARRIER);
        _barrier = Barrier::None;
        _barrierBroken = false;
        events.RescheduleEvent(EVENT_BLADE_BARRIER, BARRIER_PAUSE);
    }

    std::vector<SilenceMark> _marks;
    ObjectGuid _drake;
    Barrier _barrier = Barrier::None;
    bool _barrierBroken = false;
    Milliseconds _barrierLeft = 0ms;
};
}

void AddSC_boss_asira_dawnslayer()
{
    using namespace HourOfTwilight;
    RegisterHourOfTwilightCreatureAI(boss_asira_dawnslayer);
}
