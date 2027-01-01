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

// End Time: Echo of Jaina
// Course and times: ArgusCore and MiauCore (GPL version 2 or later), written anew here.
// Differences on purpose: blades and embers are counted in C++; an ember that nobody of the bots looks for is touched
// by the nearest one after a while.

#include "Containers.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "end_time.h"

namespace EndTime
{
namespace
{
enum Texts : uint8
{
    SAY_INTRO                   = 0,
    SAY_AGGRO                   = 1,
    SAY_BLINK                   = 2,
    SAY_DEATH                   = 3,
    SAY_SLAY                    = 4
};

enum Events : uint32
{
    EVENT_PYROBLAST             = 1,
    EVENT_FLARECORE,
    EVENT_BLINK,
    EVENT_FROSTBOLT_VOLLEY
};

// ----- numbers to calibrate: normal, heroic and Mythic -----
constexpr std::array<uint32, 2> VOLLEYS                 = { 2, 3 };
constexpr Milliseconds BLINK_NEXT                       = 26s;
constexpr float BLINK_FROM                              = 14.0f;
constexpr float BLINK_TO                                = 40.0f;
constexpr float BLINK_HOME                              = 35.0f;    // never farther from the circle than that
constexpr float BLADE_RADIUS                            = 2.0f;
constexpr float BLADE_FLIES                             = 45.0f;
constexpr float BLADE_SPEED                             = 12.0f;
constexpr float BLADE_ANGLE                             = 0.4f;
constexpr float FLARECORE_SPEED                         = 20.0f;
constexpr float EMBER_TOUCH                             = 2.5f;
constexpr float EMBER_BURST                             = 5.0f;

// Checks of an ember, two in a second
constexpr uint32 EMBER_HOT                              = 2;        // from then on it can be touched
constexpr uint32 EMBER_BOTS                             = 8;
constexpr uint32 EMBER_BOTS_WITH_PEOPLE                 = 14;
constexpr uint32 EMBER_FLARES                           = 21;
}

// 54445 - Echo of Jaina: she comes when enough pieces of her staff are found
struct boss_echo_of_jaina : public EtBossAI
{
    explicit boss_echo_of_jaina(Creature* creature) :
        EtBossAI(creature, DATA_SECOND_PAIR, BOSS_ECHO_OF_JAINA, 90.0f) { }

    // The device leads right to her circle: so she makes an entrance after a wipe too, but a short one. With a
    // keystone it is always short.
    void InitializeAI() override
    {
        EtBossAI::InitializeAI();
        SetUntouchable(true);
        bool const brief = HasBeenSeen() || IsKeystoneRunning(me->GetMap());
        if (!brief)
            show.Schedule(1s, [this](TaskContext /*context*/)
            {
                Talk(SAY_INTRO);
            });
        show.Schedule(brief ? 5s : 10s, [this](TaskContext /*context*/)
        {
            GetReady(40.0f);
        });
    }

    // The instance script calls her again when the group is together
    void EnterEvadeMode(EvadeReason why) override
    {
        EtBossAI::EnterEvadeMode(why);
        if (me->IsAlive())
            me->DespawnOrUnsummon(2s);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_PYROBLAST, 2s);
        events.ScheduleEvent(EVENT_FLARECORE, 13s);
        events.ScheduleEvent(EVENT_BLINK, 20s);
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
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_PYROBLAST:
                if (IsVictimAway())
                {
                    CastAt(me->GetVictim(), SPELL_PYROBLAST);
                    events.Repeat(4s);
                }
                else
                {
                    CastAt(SelectNonTank(100.0f), SPELL_PYROBLAST);
                    events.Repeat(8s, 10s);
                }
                break;
            case EVENT_FLARECORE:
                ThrowFlarecore();
                events.Repeat(BLINK_NEXT);
                break;
            case EVENT_BLINK:
                BlinkAway();
                events.CancelEvent(EVENT_PYROBLAST);
                events.ScheduleEvent(EVENT_FROSTBOLT_VOLLEY, 1500ms);
                events.Repeat(BLINK_NEXT);
                break;
            case EVENT_FROSTBOLT_VOLLEY:
                if (_volleys++ < VOLLEYS[IsHeroic() ? 1 : 0])
                {
                    DoCastSelf(SPELL_FROSTBOLT_VOLLEY);
                    events.Repeat(500ms);
                }
                else
                {
                    ReleaseFacing();
                    ResumeChase();
                    events.ScheduleEvent(EVENT_PYROBLAST, 2s);
                }
                break;
            default:
                break;
        }
    }

private:
    // One of the places of the area; if there is none, the circle
    [[nodiscard]] Position GetBlinkPlace() const
    {
        std::vector<Position> found;
        std::list<Creature*> targets;
        me->GetCreatureListWithEntryInGrid(targets, NPC_BLINK_TARGET, BLINK_TO);
        for (Creature const* target : targets)
            if (target->GetExactDist2d(me) > BLINK_FROM && target->GetExactDist2d(jainasCirclePos) < BLINK_HOME &&
                me->IsWithinLOSInMap(target))
                found.push_back(GetGroundPoint(me, *target, target->GetOrientation(), 0.0f));
        return found.empty() ? jainasCirclePos : Acore::Containers::SelectRandomContainerElement(found);
    }

    void BlinkAway()
    {
        _volleys = 0;
        Talk(SAY_BLINK);
        DoCastSelf(SPELL_BLINK, true);
        Position const place = GetBlinkPlace();
        Unit const* victim = me->GetVictim();
        float const angle = victim ? place.GetAbsoluteAngle(*victim) : me->GetOrientation();
        me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), angle);
        HoldFacing(angle);
        DoCastSelf(SPELL_FROST_BLADES, true);

        // The blades wait for a moment, so that one sees where they will go
        for (int32 i = -1; i <= 1; ++i)
        {
            float const way = angle + BLADE_ANGLE * float(i);
            Creature* blade = me->SummonCreature(NPC_FROST_BLADE, GetGroundPoint(me, place, way, 2.0f));
            if (!blade)
                continue;

            ObjectGuid const guid = blade->GetGUID();
            blade->CastSpell(blade, SPELL_FROST_BLADES_LOOK, true);
            blade->DespawnOrUnsummon(8s);
            scheduler.Schedule(800ms, [this, guid, way](TaskContext /*context*/)
            {
                Creature* runner = ObjectAccessor::GetCreature(*me, guid);
                if (runner && runner->IsAIEnabled)
                    if (EtRunnerAI* ai = CAST_AI(EtRunnerAI, runner->AI()))
                        ai->Run(me, way, BLADE_FLIES, BLADE_SPEED);
            });
        }
    }

    // It falls beside somebody and becomes an ember
    void ThrowFlarecore()
    {
        Unit const* target = SelectNonTank(60.0f);
        if (!target)
            return;

        Position const place = GetGroundPoint(me, *target, frand(0.0f, 2.0f * float(M_PI)), 6.0f);
        Milliseconds const flight(uint32(me->GetExactDist(place) / FLARECORE_SPEED * float(IN_MILLISECONDS)));
        // No red circle: somebody shall go there
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_FLARECORE, true);
        scheduler.Schedule(flight, [this, place](TaskContext /*context*/)
        {
            me->SummonCreature(NPC_FLARECORE_EMBER, place, TEMPSUMMON_TIMED_DESPAWN, 14 * IN_MILLISECONDS);
        });
    }

    uint32 _volleys = 0;
};

// 54494 - Frost Blade
struct npc_et_frost_blade : public EtRunnerAI
{
    explicit npc_et_frost_blade(Creature* creature) :
        EtRunnerAI(creature, SPELL_FROST_BLADES_LOOK, SPELL_FROST_BLADES_DAMAGE, BLADE_RADIUS) { }
};

// 54446 - Flarecore Ember: it grows. Whoever touches it makes it burst in the small; else it burns everybody.
struct npc_et_flarecore_ember : public EtHazardAI
{
    explicit npc_et_flarecore_ember(Creature* creature) : EtHazardAI(creature),
        _instance(creature->GetInstanceScript()) { }

    void InitializeAI() override
    {
        me->CastSpell(me, SPELL_FLARECORE_EMBER, true);
        scheduler.Schedule(500ms, [this](TaskContext context)
        {
            if (!Check(context.GetRepeatCounter()))
                context.Repeat();
        });
    }

private:
    // true: it is gone
    bool Check(uint32 checks)
    {
        Creature* jaina = _instance->GetCreature(DATA_SECOND_PAIR);
        if (!jaina || !jaina->IsAlive())
            return true;

        if (checks % 2)
            me->CastSpell(me, SPELL_FLARE_UP, true);

        if (checks < EMBER_HOT)
            return false;

        if (checks >= EMBER_FLARES)
        {
            HitPlayers(jaina, SPELL_FLARE, [this](Player const* player)
            {
                return player->IsWithinDist(me, 100.0f);
            }, 0.7f);
            me->DespawnOrUnsummon(500ms);
            return true;
        }

        Player* toucher = SelectNearestPlayer(me, 15.0f, [this](Player const* player)
        {
            return IsOnSpot(*player, *me, EMBER_TOUCH);
        });
        if (!toucher && checks >= (IsGroupOfBots(me->GetMap()) ? EMBER_BOTS : EMBER_BOTS_WITH_PEOPLE))
            toucher = SelectNearestPlayer(me, 60.0f, [](Player const* player) { return IsBotPlayer(player); });
        if (!toucher)
            return false;

        HitPlayers(jaina, SPELL_UNSTABLE_FLARE, [this, toucher](Player const* player)
        {
            return player == toucher || IsOnSpot(*player, *me, EMBER_BURST);
        });
        me->DespawnOrUnsummon(500ms);
        return true;
    }

    InstanceScript* _instance;
};
}

void AddSC_boss_echo_of_jaina()
{
    using namespace EndTime;
    RegisterEndTimeCreatureAI(boss_echo_of_jaina);
    RegisterEndTimeCreatureAI(npc_et_frost_blade);
    RegisterEndTimeCreatureAI(npc_et_flarecore_ember);
}
