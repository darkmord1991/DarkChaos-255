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

// Hazza'rah, one of the four bosses of the Cache of Madness: twice he sends almost everybody to sleep, and a nightmare
// walks to each sleeper and takes his soul. Our own version; the public cores leave him empty. Differences from
// Cataclysm on purpose: a killed nightmare wakes its sleeper, and in a group of bots two stay awake and a nightmare
// that comes through does not kill.

#include "Containers.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "zulgurub_cata.h"
#include <algorithm>

namespace ZulGurubCata
{
namespace
{
enum Texts : uint8
{
    SAY_AGGRO               = 0,
    SAY_DEATH               = 1,
    SAY_NIGHTMARES          = 2,
    SAY_SLAY                = 3,
    SAY_WARNING             = 4
};

enum Events : uint32
{
    EVENT_WRATH             = 1,
    EVENT_EARTH_SHOCK
};

enum SchedulerGroups : uint32
{
    GROUP_NIGHTMARE         = 1
};

// ----- numbers to calibrate -----
constexpr uint32 NIGHTMARE_HEALTH_1 = 66;
constexpr uint32 NIGHTMARE_HEALTH_2 = 33;
constexpr Milliseconds NIGHTMARE_TIME = 16s;    // as long as the sleep and his channel last
constexpr float NIGHTMARE_NEAREST = 18.0f;      // from the sleeper; it walks 2.5 yards a second
constexpr float NIGHTMARE_FARTHEST = 25.0f;
constexpr uint32 AWAKE_BOTS = 2;
constexpr uint32 AWAKE_PEOPLE = 1;
constexpr float CONSUME_SOUL_BOTS = 50.0f;      // per cent of the greatest health; people die

Position const center = { -11880.5f, -1881.07f, 64.05f };
}

// 52271 - Hazza'rah
struct boss_hazzarah_zg859 : public ZgCacheBossAI
{
    boss_hazzarah_zg859(Creature* creature) : ZgCacheBossAI(creature, SAY_SLAY, SAY_DEATH) { }

    void Reset() override
    {
        ZgCacheBossAI::Reset();
        if (me->IsEngaged())
            return;

        _nightmare = false;
        me->SetReactState(REACT_AGGRESSIVE);
        RemoveAuraFromPlayers(me, SPELL_WAKING_NIGHTMARE);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_WRATH, 3s);
        events.ScheduleEvent(EVENT_EARTH_SHOCK, 8s);
        for (uint32 health : { NIGHTMARE_HEALTH_1, NIGHTMARE_HEALTH_2 })
            ScheduleHealthCheckEvent(health, [this]
            {
                scheduler.Schedule(1ms, [this](TaskContext context)
                {
                    // The second one waits for the end of the first
                    if (_nightmare)
                        context.Repeat(1s);
                    else
                        StartNightmare();
                });
            });
    }

    void JustDied(Unit* killer) override
    {
        RemoveAuraFromPlayers(me, SPELL_WAKING_NIGHTMARE);
        ZgCacheBossAI::JustDied(killer);
    }

    // One of the nightmares is gone, one way or the other
    void SummonedCreatureDies(Creature* /*summon*/, Unit* /*killer*/) override { CheckNightmareEnd(); }

    void DoAction(int32 action) override
    {
        if (action == ACTION_NIGHTMARE_DONE)
            CheckNightmareEnd();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        // He looks on while the nightmares walk: the healer may be asleep
        if (_nightmare)
        {
            events.ScheduleEvent(eventId, 2s);
            return;
        }

        switch (eventId)
        {
            case EVENT_WRATH:
                CastAt(SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true), SPELL_WRATH);
                events.Repeat(3s, 5s);
                break;
            case EVENT_EARTH_SHOCK:
                DoCastVictim(SPELL_EARTH_SHOCK);
                events.Repeat(8s, 10s);
                break;
            default:
                break;
        }
    }

private:
    void StartNightmare()
    {
        std::vector<Player*> found = GetPlayers(me, 80.0f);
        if (found.size() < 2)
            return;

        bool const bots = IsGroupOfBots(me->GetMap());
        uint32 const awake = std::min<uint32>(bots ? AWAKE_BOTS : AWAKE_PEOPLE, uint32(found.size()) - 1);

        // Awake stays a person if there is one, among bots the one he fights: the first in this order
        Unit const* victim = me->GetVictim();
        Acore::Containers::RandomShuffle(found);
        std::stable_partition(found.begin(), found.end(), [bots, victim](Player const* player)
        {
            return bots ? player == victim : !IsBotPlayer(player);
        });

        _nightmare = true;
        me->InterruptNonMeleeSpells(false);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        Talk(SAY_NIGHTMARES);
        // A whisper: it needs somebody who hears it
        for (Player* player : found)
            Talk(SAY_WARNING, player);
        DoCastSelf(SPELL_AWAKEN_NIGHTMARES);
        for (std::size_t i = awake; i < found.size(); ++i)
        {
            Player* sleeper = found[i];
            me->CastSpell(sleeper, SPELL_WAKING_NIGHTMARE, true);

            // It comes from the side where the room is, not out of the wall
            float const angle = sleeper->GetExactDist2d(center) > 5.0f ?
                sleeper->GetAbsoluteAngle(center) + frand(-0.8f, 0.8f) : frand(0.0f, 2.0f * float(M_PI));
            Position const pos = GetGroundPoint(me, *sleeper, angle, frand(NIGHTMARE_NEAREST, NIGHTMARE_FARTHEST));
            if (Creature* illusion = me->SummonCreature(NPC_NIGHTMARE_ILLUSION, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                3000))
                illusion->AI()->SetGUID(sleeper->GetGUID());
        }

        scheduler.Schedule(NIGHTMARE_TIME, GROUP_NIGHTMARE, [this](TaskContext /*context*/)
        {
            EndNightmare();
        });
    }

    void CheckNightmareEnd()
    {
        if (!_nightmare)
            return;

        scheduler.Schedule(1ms, GROUP_NIGHTMARE, [this](TaskContext /*context*/)
        {
            if (!summons.IsAnyCreatureWithEntryAlive(NPC_NIGHTMARE_ILLUSION))
                EndNightmare();
        });
    }

    void EndNightmare()
    {
        if (!_nightmare)
            return;

        _nightmare = false;
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_AWAKEN_NIGHTMARES);
        me->SetReactState(REACT_AGGRESSIVE);
        summons.DespawnEntry(NPC_NIGHTMARE_ILLUSION);
        RemoveAuraFromPlayers(me, SPELL_WAKING_NIGHTMARE);
        scheduler.CancelGroup(GROUP_NIGHTMARE);
    }

    bool _nightmare = false;
};

// 52284 - Nightmare Illusion: walks to its sleeper. It can be killed, and it strikes nobody else.
struct npc_hazzarah_nightmare_zg859 : public ScriptedAI
{
    explicit npc_hazzarah_nightmare_zg859(Creature* creature) : ScriptedAI(creature)
    {
        creature->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* summoner) override { _hazzarah = summoner->GetGUID(); }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _sleeper = guid;
        Player* sleeper = ObjectAccessor::GetPlayer(*me, _sleeper);
        if (!sleeper)
            return;

        DoZoneInCombat();
        me->SetWalk(true);
        me->GetMotionMaster()->MovePoint(0, sleeper->GetPosition(), FORCED_MOVEMENT_WALK);
        scheduler.Schedule(500ms, [this](TaskContext context)
        {
            if (Haunt())
                context.Repeat();
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        scheduler.CancelAll();
        if (Player* sleeper = ObjectAccessor::GetPlayer(*me, _sleeper))
            sleeper->RemoveAurasDueToSpell(SPELL_WAKING_NIGHTMARE);
    }

    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }

private:
    // false: its work is done
    bool Haunt()
    {
        Player* sleeper = ObjectAccessor::GetPlayer(*me, _sleeper);
        if (sleeper && sleeper->IsAlive())
        {
            if (!me->IsWithinDist(sleeper, 2.0f))
                return true;

            uint32 const damage = IsBotPlayer(sleeper) ? sleeper->CountPctFromMaxHealth(int32(CONSUME_SOUL_BOTS)) :
                sleeper->GetMaxHealth() * 3;
            me->CastCustomSpell(SPELL_CONSUME_SOUL, SPELLVALUE_BASE_POINT0, int32(damage), sleeper, true);
            sleeper->RemoveAurasDueToSpell(SPELL_WAKING_NIGHTMARE);
        }

        // Not in the middle of its own update
        me->DespawnOrUnsummon(500ms);
        if (Creature* hazzarah = ObjectAccessor::GetCreature(*me, _hazzarah))
            hazzarah->m_Events.AddEventAtOffset([hazzarah]
            {
                if (hazzarah->IsAIEnabled)
                    hazzarah->AI()->DoAction(ACTION_NIGHTMARE_DONE);
            }, 1s);
        return false;
    }

    ObjectGuid _hazzarah;
    ObjectGuid _sleeper;
};
}

void AddSC_boss_hazzarah_zg859()
{
    using namespace ZulGurubCata;
    RegisterZulGurubCataCreatureAI(boss_hazzarah_zg859);
    RegisterZulGurubCataCreatureAI(npc_hazzarah_nightmare_zg859);
}
