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

// Arcurion: a lord of ice who comes when Thrall calls him. His servitors throw boulders from the ledges until Thrall
// shoots them; he shuts Thrall into a tomb of ice, and for the last part of his health a storm of frost rages.
// The course comes from ArgusCore and Legends-of-Azeroth (GPL version 2 or later), written anew here; the times of
// heroic are those that were measured in 4.3. Differences on purpose: the servitors cannot be reached by players, and
// the tomb falls by itself after a while, because bots do not turn to it.

#include "Containers.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "hour_of_twilight.h"
#include <array>

namespace HourOfTwilight
{
namespace
{
enum Texts : uint8
{
    SAY_COMES                   = 0,    // 1 has the same words
    SAY_TORRENT                 = 2,
    SAY_SERVITORS               = 3,
    SAY_CHAINS                  = 4,
    SAY_DEATH                   = 5,
    SAY_THRALL_CANNOT_HELP      = 6,
    SAY_TOMB                    = 7
};

enum Events : uint32
{
    EVENT_HAND_OF_FROST         = 1,
    EVENT_CHAINS_OF_FROST,
    EVENT_ICY_TOMB,
    EVENT_SERVITOR,
    EVENT_TORRENT
};

// ----- numbers to calibrate: normal, heroic and Mythic -----
constexpr std::array<Milliseconds, 2> HAND_NEXT         = { 9s, 7s };
constexpr std::array<Milliseconds, 2> CHAINS_NEXT       = { 22s, 16s };
constexpr std::array<Milliseconds, 2> SERVITOR_NEXT     = { 12s, 8s };
constexpr std::array<uint32, 2> SERVITOR_COUNT          = { 3, 4 };
constexpr Milliseconds HAND_OUT_OF_REACH                = 2500ms;
constexpr Milliseconds CHAINS_FIRST                     = 12s;
constexpr Milliseconds TOMB_FIRST                       = 30s;
constexpr Milliseconds TOMB_NEXT                        = 30s;      // after Thrall is free
constexpr Milliseconds TOMB_HOLDS                       = 30s;
constexpr Milliseconds TOMB_HOLDS_FOR_BOTS              = 15s;
constexpr uint32 TORRENT_HEALTH                         = 30;

// The boulders: the cast and the flight
constexpr Milliseconds BOULDER_CAST                     = 3s;
constexpr float BOULDER_SPEED                           = 25.0f;
constexpr float BOULDER_RADIUS                          = 4.0f;

std::array<Position, 6> const ledges =
{{
    { 4800.29f, 35.24f, 100.5f, 2.03f },
    { 4822.1f, 43.99f, 107.57f, 2.82f },
    { 4829.5f, 55.76f, 108.94f, 2.67f },
    { 4771.84f, 110.14f, 121.63f, 4.96f },
    { 4752.54f, 88.83f, 111.87f, 5.78f },
    { 4783.87f, 116.55f, 126.67f, 5.15f }
}};
}

// 54590 - Arcurion
struct boss_arcurion : public HotBossAI
{
    boss_arcurion(Creature* creature) : HotBossAI(creature, DATA_ARCURION, SAY_DEATH) { }

    void Reset() override
    {
        HotBossAI::Reset();
        RemoveDifficultyAura(me, SPELL_TORRENT_OF_FROST);
        RemoveAuraFromPlayers(me, SPELL_CHAINS_OF_FROST);
        _torrent = false;
        _servitorsCame = false;
    }

    void Show() override
    {
        DoCastSelf(SPELL_ARCURION_COMES, true);
        if (Creature const* thrall = GetThrall())
            me->SetFacingTo(me->GetAngle(thrall));
        bool const brief = IsKeystoneRunning(me->GetMap());
        show.Schedule(brief ? 1s : 3s, [this](TaskContext /*context*/)
        {
            _hasSpoken = true;
            Talk(SAY_COMES);
        });
        show.Schedule(brief ? 5s : 11s, [this](TaskContext /*context*/)
        {
            GetReady(50.0f);
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        if (!_hasSpoken)
            Talk(SAY_COMES);
        _hasSpoken = false;
        events.ScheduleEvent(EVENT_HAND_OF_FROST, 3s);
        events.ScheduleEvent(EVENT_CHAINS_OF_FROST, CHAINS_FIRST);
        events.ScheduleEvent(EVENT_SERVITOR, 2s);
        events.ScheduleEvent(EVENT_ICY_TOMB, TOMB_FIRST);
        ScheduleHealthCheckEvent(TORRENT_HEALTH, [this]
        {
            events.ScheduleEvent(EVENT_TORRENT, 1ms);
        });
    }

    void JustDied(Unit* killer) override
    {
        RemoveAuraFromPlayers(me, SPELL_CHAINS_OF_FROST);
        HotBossAI::JustDied(killer);
        OrderThrall(ACTION_FREE);
    }

    // The tomb is broken, or its time is over
    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_ICY_TOMB)
            FreeThrall();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        std::size_t const mode = IsHeroic() ? 1 : 0;
        switch (eventId)
        {
            case EVENT_HAND_OF_FROST:
            {
                Unit* victim = me->GetVictim();
                CastAt(victim, SPELL_HAND_OF_FROST);
                events.Repeat(victim && !me->IsWithinMeleeRange(victim) ? HAND_OUT_OF_REACH : HAND_NEXT[mode]);
                break;
            }
            case EVENT_CHAINS_OF_FROST:
                Talk(SAY_CHAINS);
                DoCastSelf(SPELL_CHAINS_OF_FROST);
                events.Repeat(CHAINS_NEXT[mode]);
                break;
            case EVENT_SERVITOR:
                CallServitor(SERVITOR_COUNT[mode]);
                events.Repeat(SERVITOR_NEXT[mode]);
                break;
            case EVENT_ICY_TOMB:
                if (!ShutThrallIn())
                    events.Repeat(10s);
                break;
            case EVENT_TORRENT:
                BeginTorrent();
                break;
            default:
                break;
        }
    }

private:
    void CallServitor(uint32 most)
    {
        std::vector<Position const*> freeLedges;
        for (Position const& ledge : ledges)
        {
            bool taken = false;
            for (ObjectGuid const& guid : summons)
                if (Creature const* servitor = ObjectAccessor::GetCreature(*me, guid))
                    taken = taken || (servitor->IsAlive() && servitor->GetExactDist2d(ledge) < 3.0f);

            if (!taken)
                freeLedges.push_back(&ledge);
        }

        if (freeLedges.empty() || freeLedges.size() + most <= ledges.size())
            return;

        if (!_servitorsCame)
            Talk(SAY_SERVITORS);
        _servitorsCame = true;
        me->SummonCreature(NPC_FROZEN_SERVITOR_LEDGE, *Acore::Containers::SelectRandomContainerElement(freeLedges),
            TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3 * IN_MILLISECONDS);
    }

    // false: Thrall is not there
    bool ShutThrallIn()
    {
        Creature* thrall = GetThrall();
        if (!thrall || !thrall->IsWithinDist(me, 90.0f))
            return false;

        Talk(SAY_TOMB);
        DoCast(thrall, SPELL_ICY_TOMB);
        scheduler.Schedule(2s, [this](TaskContext /*context*/)
        {
            Creature* frozen = GetThrall();
            if (!frozen || _torrent)
                return;

            Talk(SAY_THRALL_CANNOT_HELP);
            OrderThrall(ACTION_BIND);
            frozen->AddAura(GetDifficultySpell(frozen, SPELL_ICY_TOMB_LOOK), frozen);
            me->SummonCreature(NPC_ICY_TOMB, *frozen, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2 * IN_MILLISECONDS);
            scheduler.Schedule(IsGroupOfBots(me->GetMap()) ? TOMB_HOLDS_FOR_BOTS : TOMB_HOLDS,
                [this](TaskContext /*context*/)
            {
                if (Creature* tomb = summons.GetCreatureWithEntry(NPC_ICY_TOMB))
                    if (tomb->IsAlive())
                        tomb->KillSelf();
            });
        });
        return true;
    }

    void FreeThrall()
    {
        OrderThrall(ACTION_FREE);
        if (!_torrent)
            events.RescheduleEvent(EVENT_ICY_TOMB, TOMB_NEXT);
    }

    void BeginTorrent()
    {
        _torrent = true;
        events.Reset();
        summons.DespawnAll();
        OrderThrall(ACTION_FREE);
        OrderThrall(ACTION_BLOODLUST);
        Talk(SAY_TORRENT);
        DoCastSelf(SPELL_TORRENT_OF_FROST);
        scheduler.Schedule(3s, [this](TaskContext context)
        {
            // Everybody gets the whole of it, bots too: nobody can step out of the storm
            HitPlayers(me, SPELL_TORRENT_OF_FROST_DAMAGE, [this](Player const* player)
            {
                return player->IsWithinDist(me, 100.0f);
            }, 1.0f);
            context.Repeat(1s);
        });
    }

    bool _torrent = false;
    bool _servitorsCame = false;
    bool _hasSpoken = false;
};

// 54600 - Frozen Servitor on a ledge: throws boulders at the places where players stand. Players cannot reach him,
// Thrall shoots him.
struct npc_hot_ledge_servitor : public HotHazardAI
{
    explicit npc_hot_ledge_servitor(Creature* creature) : HotHazardAI(creature) { }

    void InitializeAI() override
    {
        me->ReplaceAllUnitFlags(UNIT_FLAG_IMMUNE_TO_PC);
        me->SetControlled(true, UNIT_STATE_ROOT);
        me->CastSpell(me, SPELL_SERVITOR_COMES, true);
        scheduler.Schedule(2s, 4s, [this](TaskContext context)
        {
            Throw();
            context.Repeat(6s, 8s);
        });
    }

private:
    void Throw()
    {
        Creature* arcurion = GetArcurion();
        Player const* target = arcurion ? SelectRandomPlayer(arcurion, 70.0f) : nullptr;
        if (!target)
            return;

        Position const place = target->GetPosition();
        Milliseconds const flight(uint32(me->GetExactDist(place) / BOULDER_SPEED * float(IN_MILLISECONDS)));
        me->SetFacingTo(me->GetAngle(place.GetPositionX(), place.GetPositionY()));
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_ICY_BOULDER_THROW, false);
        if (Creature* mark = CallDummy(arcurion, place, BOULDER_CAST + flight))
            mark->CastSpell(mark, SPELL_GROUND_MARK, true);

        scheduler.Schedule(BOULDER_CAST + flight, [this, place](TaskContext /*context*/)
        {
            if (Creature* caster = GetArcurion())
                if (caster->IsAlive() && caster->IsInCombat())
                    HitPlayers(caster, SPELL_ICY_BOULDER, [&place](Player const* player)
                    {
                        return IsOnSpot(*player, place, BOULDER_RADIUS);
                    });
        });
    }

    [[nodiscard]] Creature* GetArcurion() const
    {
        InstanceScript* script = me->GetInstanceScript();
        return script ? script->GetCreature(DATA_ARCURION) : nullptr;
    }
};

// 54995 - Icy Tomb: Thrall is in it. Players break it; it does nothing.
struct npc_hot_icy_tomb : public NullCreatureAI
{
    explicit npc_hot_icy_tomb(Creature* creature) : NullCreatureAI(creature)
    {
        creature->SetReactState(REACT_PASSIVE);
        creature->SetControlled(true, UNIT_STATE_ROOT);
    }
};
}

void AddSC_boss_arcurion()
{
    using namespace HourOfTwilight;
    RegisterHourOfTwilightCreatureAI(boss_arcurion);
    RegisterHourOfTwilightCreatureAI(npc_hot_ledge_servitor);
    RegisterHourOfTwilightCreatureAI(npc_hot_icy_tomb);
}
