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

// End Time: Echo of Baine, on four platforms in the lava
// Course and times: ArgusCore, MiauCore and Legends-of-Azeroth (GPL version 2 or later), written anew here.
// Differences on purpose: his leap goes to the place where somebody stood when he looked at him, so one can get away.
// A broken platform comes back after half a minute, and it stays whole if only bots are there. One click throws the
// totem back. The lava itself belongs to instance_end_time.cpp.

#include "GameObject.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedGossip.h"
#include "SpellInfo.h"
#include "TemporarySummon.h"
#include "end_time.h"
#include <algorithm>

namespace EndTime
{
namespace
{
enum Texts : uint8
{
    SAY_INTRO                   = 0,
    SAY_AGGRO                   = 1,
    SAY_SLAY                    = 2,
    SAY_PULVERIZE               = 3,
    SAY_THROW_TOTEM             = 4,
    SAY_HIT_BY_TOTEM            = 5,
    SAY_DEATH                   = 6
};

enum Events : uint32
{
    EVENT_THROW_TOTEM           = 1,
    EVENT_PULVERIZE
};

// ----- numbers to calibrate -----
constexpr Milliseconds TOTEM_FIRST                      = 10s;
constexpr Milliseconds TOTEM_NEXT                       = 26s;
constexpr Milliseconds TOTEM_STAYS                      = 20s;
constexpr float TOTEM_SPEED                             = 30.0f;
constexpr Milliseconds STUNNED_BY_TOTEM                 = 6s;
constexpr uint32 TOTEM_BOTS                             = 5;        // seconds until a bot throws it
constexpr uint32 TOTEM_BOTS_WITH_PEOPLE                 = 11;
constexpr Milliseconds PULVERIZE_FIRST                  = 28s;
constexpr Milliseconds PULVERIZE_NEXT                   = 40s;
constexpr Milliseconds PULVERIZE_LEAP                   = 1600ms;   // after the beginning of the cast
constexpr float PULVERIZE_FLIGHT                        = 0.9f;     // seconds
constexpr float PULVERIZE_RADIUS                        = 9.0f;
constexpr Milliseconds MOLTEN_AXE_LASTS                 = 10s;

// The victim is out of his reach for so many seconds: he leaps after it, over any gap
constexpr uint32 LEAP_AFTER                             = 3;
constexpr float INTRO_RANGE                             = 75.0f;

constexpr uint32 PLATFORM_COUNT                         = 4;
std::array<Position, PLATFORM_COUNT> const platformCenters =
{{
    { 4380.49f, 1410.17f, 131.2f }, { 4399.57f, 1446.98f, 131.6f }, { 4376.02f, 1481.99f, 131.6f },
    { 4357.86f, 1446.64f, 131.1f }
}};
constexpr float PLATFORM_SIZE                           = 25.0f;

uint32 GetNearestPlatform(Position const& pos)
{
    uint32 nearest = 0;
    for (uint32 i = 1; i < PLATFORM_COUNT; ++i)
        if (pos.GetExactDist2d(platformCenters[i]) < pos.GetExactDist2d(platformCenters[nearest]))
            nearest = i;
    return nearest;
}
}

// 54431 - Echo of Baine
struct boss_echo_of_baine : public EtBossAI
{
    explicit boss_echo_of_baine(Creature* creature) :
        EtBossAI(creature, DATA_SECOND_PAIR, BOSS_ECHO_OF_JAINA, 95.0f) { }

    void Reset() override
    {
        EtBossAI::Reset();
        me->SetControlled(false, UNIT_STATE_STUNNED);
        RemoveDifficultyAura(me, SPELL_HIT_BY_TOTEM);
        RemoveDifficultyAura(me, SPELL_MOLTEN_AXE);
        GiveAura(me, me, SPELL_BAINE_VISUALS, 0ms);
        _leaping = false;
        _outOfReach = 0;
        instance->SetData(DATA_REBUILD_PLATFORMS, 0);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_introDone && who->IsPlayer() && !me->IsEngaged() && me->IsWithinDistInMap(who, INTRO_RANGE))
        {
            _introDone = true;
            Talk(SAY_INTRO);
        }

        EtBossAI::MoveInLineOfSight(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_THROW_TOTEM, TOTEM_FIRST);
        events.ScheduleEvent(EVENT_PULVERIZE, PULVERIZE_FIRST);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            FollowVictim();
            BurnVictim(context.GetRepeatCounter());
            context.Repeat();
        });
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_DEATH);
        EtBossAI::JustDied(killer);

        // If he lies in the lava, the platform that comes back would bury him and what he carries
        Position const& center = platformCenters[GetNearestPlatform(*me)];
        bool const beside = me->GetExactDist2d(center) > PLATFORM_SIZE;
        bool const below = me->GetPositionZ() < center.GetPositionZ() - 1.0f;
        instance->SetData(DATA_REBUILD_PLATFORMS, 0);
        if (beside || below)
            me->NearTeleportTo(center.GetPositionX(), center.GetPositionY(), GetTop(center), me->GetOrientation());
    }

    // His own totem flies back at him
    void DoAction(int32 action) override
    {
        if (action != ACTION_THROW_BACK || !me->IsAlive() || !me->IsEngaged())
            return;

        // Not in the middle of a leap
        if (_leaping)
        {
            scheduler.Schedule(1s, [this](TaskContext /*context*/)
            {
                DoAction(ACTION_THROW_BACK);
            });
            return;
        }

        Talk(SAY_HIT_BY_TOTEM);
        me->InterruptNonMeleeSpells(false);
        GiveAura(me, me, SPELL_HIT_BY_TOTEM, STUNNED_BY_TOTEM);
        me->SetControlled(true, UNIT_STATE_STUNNED);
        events.DelayEvents(STUNNED_BY_TOTEM);
        scheduler.Schedule(STUNNED_BY_TOTEM, [this](TaskContext /*context*/)
        {
            RemoveDifficultyAura(me, SPELL_HIT_BY_TOTEM);
            me->SetControlled(false, UNIT_STATE_STUNNED);
        });
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        EtBossAI::OnSpellCast(spellInfo);
        if (IsSpell(me, spellInfo, SPELL_THROW_TOTEM))
            LetTotemFly();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_THROW_TOTEM:
                if (Unit* target = SelectNonTank(80.0f))
                {
                    Talk(SAY_THROW_TOTEM);
                    _totemTarget = target->GetGUID();
                    DoCast(target, SPELL_THROW_TOTEM);
                }
                events.Repeat(TOTEM_NEXT);
                break;
            case EVENT_PULVERIZE:
                Pulverize();
                events.Repeat(PULVERIZE_NEXT);
                break;
            default:
                break;
        }
    }

private:
    [[nodiscard]] float GetTop(Position const& pos) const
    {
        float const z = me->GetMapHeight(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ() + 5.0f);
        return z > pos.GetPositionZ() - 4.0f ? z : pos.GetPositionZ();
    }

    void LeapTo(Position const& place)
    {
        float const distance = std::max(me->GetExactDist2d(place), 1.0f);
        me->GetMotionMaster()->MoveJump(place, distance / PULVERIZE_FLIGHT, 12.0f);
    }

    // ----- once a second -----
    // There are gaps between the platforms, and one may stand where no way leads
    void FollowVictim()
    {
        Unit const* victim = me->GetVictim();
        if (!victim || _leaping || me->HasUnitState(UNIT_STATE_STUNNED | UNIT_STATE_CASTING) || !IsVictimAway())
        {
            _outOfReach = 0;
            return;
        }

        if (++_outOfReach < LEAP_AFTER)
            return;

        // Not into the lava: whoever swims there is lifted out of it
        _outOfReach = 0;
        if (victim->GetPositionZ() < platformCenters[GetNearestPlatform(*victim)].GetPositionZ() - 3.0f)
            return;

        _leaping = true;
        LeapTo(victim->GetPosition());
        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            _leaping = false;
            ResumeChase();
        });
    }

    // With the axe from the lava every second blow burns
    void BurnVictim(uint32 second)
    {
        Unit* victim = me->GetVictim();
        Player* player = victim ? victim->ToPlayer() : nullptr;
        if (player && second % 2 && !_leaping && me->IsWithinMeleeRange(player) &&
            HasDifficultyAura(me, SPELL_MOLTEN_AXE) && !me->HasUnitState(UNIT_STATE_STUNNED))
            HitPlayer(me, player, SPELL_MOLTEN_BLAST);
    }

    // ----- the totem -----
    void LetTotemFly()
    {
        Unit const* target = ObjectAccessor::GetUnit(*me, _totemTarget);
        if (!target)
            return;

        Milliseconds const flight(uint32(me->GetExactDist(target) / TOTEM_SPEED * float(IN_MILLISECONDS)));
        scheduler.Schedule(flight, [this](TaskContext /*context*/)
        {
            Unit* hit = ObjectAccessor::GetUnit(*me, _totemTarget);
            if (!hit)
                return;

            // It stays where it hit, not where its victim lands
            Position place = hit->GetPosition();
            place.m_positionZ = GetTop(place);
            me->SummonCreature(NPC_BAINES_TOTEM, place, TEMPSUMMON_TIMED_DESPAWN, uint32(TOTEM_STAYS.count()));
            if (Player* player = hit->ToPlayer())
                if (player->IsAlive())
                    HitPlayer(me, player, SPELL_THROW_TOTEM_DAMAGE, IsBotPlayer(player) ? BOT_SHARE : 1.0f);
        });
    }

    // ----- Pulverize -----
    void Pulverize()
    {
        Unit const* target = SelectNonTank(80.0f);
        if (!target)
            return;

        Position place = target->GetPosition();
        place.m_positionZ = GetTop(place);
        _leaping = true;
        Talk(SAY_PULVERIZE);
        events.DelayEvents(4s);
        HoldFacing(me->GetAngle(target));
        DoCastSelf(SPELL_PULVERIZE);
        Milliseconds const landing = PULVERIZE_LEAP + Milliseconds(uint32(PULVERIZE_FLIGHT * IN_MILLISECONDS));
        CallMark(me, place, PULVERIZE_RADIUS, landing);

        scheduler.Schedule(PULVERIZE_LEAP, [this, place](TaskContext /*context*/)
        {
            ReleaseFacing();
            LeapTo(place);
        });
        scheduler.Schedule(landing + 100ms, [this, place](TaskContext /*context*/)
        {
            Land(place);
        });
    }

    void Land(Position const& place)
    {
        _leaping = false;
        DoCastSelf(SPELL_PULVERIZE_BLOW, true);
        GiveAura(me, me, SPELL_MOLTEN_AXE, MOLTEN_AXE_LASTS);
        HitPlayers(me, SPELL_PULVERIZE_DAMAGE, [&place](Player const* player)
        {
            return IsOnSpot(*player, place, PULVERIZE_RADIUS);
        });
        ResumeChase();

        // Bots would only fall into the lava
        uint32 const platform = GetNearestPlatform(place);
        if (IsGroupOfBots(me->GetMap()) || place.GetExactDist2d(platformCenters[platform]) > PLATFORM_SIZE)
            return;

        scheduler.Schedule(1s, [this, platform](TaskContext /*context*/)
        {
            instance->SetData(DATA_BREAK_PLATFORM, platform);
        });
    }

    ObjectGuid _totemTarget;
    uint32 _outOfReach = 0;
    bool _leaping = false;
    bool _introDone = false;
};

// 54434 - Baine's Totem: a click throws it back at him
struct npc_et_baines_totem : public NullCreatureAI
{
    explicit npc_et_baines_totem(Creature* creature) : NullCreatureAI(creature),
        _instance(creature->GetInstanceScript()) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetIsCombatDisallowed(true);
        me->SetFaction(FACTION_FRIENDLY);
        me->ReplaceAllUnitFlags(UNIT_FLAG_NON_ATTACKABLE);
        me->ReplaceAllNpcFlags(UNIT_NPC_FLAG_GOSSIP);
        me->CastSpell(me, SPELL_BAINES_TOTEM, true);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            if (_thrown)
                return;

            uint32 const seconds = context.GetRepeatCounter() + 1;
            if (seconds >= (IsGroupOfBots(me->GetMap()) ? TOTEM_BOTS : TOTEM_BOTS_WITH_PEOPLE))
                if (Player* bot = SelectNearestPlayer(me, 80.0f, [](Player const* player)
                {
                    return IsBotPlayer(player);
                }))
                    Throw(bot);
            context.Repeat();
        });
    }

    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }

    void sGossipHello(Player* player) override
    {
        CloseGossipMenuFor(player);
        if (player->IsAlive())
            Throw(player);
    }

private:
    void Throw(Player* player)
    {
        Creature* baine = _instance->GetCreature(DATA_SECOND_PAIR);
        if (_thrown || !baine || !baine->IsAlive() || !baine->IsEngaged())
            return;

        _thrown = true;
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        player->CastSpell(baine, SPELL_THROW_TOTEM_BACK, true);
        me->SetVisible(false);
        Milliseconds const flight(uint32(player->GetExactDist(baine) / TOTEM_SPEED * float(IN_MILLISECONDS)));
        scheduler.Schedule(flight, [this](TaskContext /*context*/)
        {
            if (Creature* target = _instance->GetCreature(DATA_SECOND_PAIR))
                if (target->IsAIEnabled)
                    target->AI()->DoAction(ACTION_THROW_BACK);
            me->DespawnOrUnsummon(1ms);
        });
    }

    InstanceScript* _instance;
    bool _thrown = false;
};
}

void AddSC_boss_echo_of_baine()
{
    using namespace EndTime;
    RegisterEndTimeCreatureAI(boss_echo_of_baine);
    RegisterEndTimeCreatureAI(npc_et_baines_totem);
}
