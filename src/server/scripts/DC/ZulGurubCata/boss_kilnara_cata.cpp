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

// High Priestess Kilnara: a priestess among sleeping panthers; at half of her health the roof comes down, she becomes a
// panther herself and wakes all that still sleep. The course comes from CataTC (GPL version 2 or later), written anew
// here. Differences on purpose: the wave and the leap out of the dark are decided by the script; in a group of bots
// only a few of the last panthers wake, the others run away.

#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "zulgurub_cata.h"
#include <algorithm>
#include <array>
#include <list>

namespace ZulGurubCata
{
namespace
{
enum Texts : uint8
{
    SAY_AGGRO               = 0,
    SAY_WAVE_OF_AGONY       = 1,
    SAY_TRANSFORM_1         = 2,
    SAY_TRANSFORM_2         = 3,
    SAY_SLAY                = 4,
    SAY_DEATH               = 5
};

enum Events : uint32
{
    EVENT_SHADOW_BOLT       = 1,
    EVENT_TEARS_OF_BLOOD,
    EVENT_LASH_OF_ANGUISH,
    EVENT_WAVE_OF_AGONY,
    EVENT_VENGEFUL_SMASH,
    EVENT_RAVAGE,
    EVENT_CAMOUFLAGE,

    EVENT_GAPING_WOUND      = 1     // the panthers
};

// ----- numbers to calibrate -----
constexpr uint32 PANTHER_HEALTH = 50;               // her health when she changes
constexpr Milliseconds TEARS_CHECK      = 5800ms;   // nobody has stopped the tears by then: she wails
constexpr Milliseconds WAVE_WARNING     = 3500ms;
constexpr float WAVE_LENGTH = 70.0f;
constexpr float WAVE_HALF_WIDTH = 4.0f;
constexpr Milliseconds CAVE_IN_TIME     = 6s;
constexpr Milliseconds CAMOUFLAGE_TIME  = 4s;
constexpr float CAMOUFLAGE_RADIUS = 8.0f;
constexpr uint32 LAST_PANTHERS_BOTS = 4;            // so many of those that still sleep wake for a group of bots

constexpr uint32 PRIDE_GROUPS = 4;
constexpr uint32 PRIDE_PER_GROUP = 4;

// Four groups of four; whoever wakes one of them wakes his group
Position const pridePos[PRIDE_GROUPS][PRIDE_PER_GROUP] =
{
    {
        { -11517.2f, -1646.82f, 44.4849f, 3.87463f }, { -11518.1f, -1651.48f, 44.4849f, 2.26893f },
        { -11520.6f, -1646.0f, 44.4849f, 4.95674f }, { -11521.8f, -1651.58f, 44.4849f, 0.977384f }
    },
    {
        { -11504.1f, -1650.26f, 44.4849f, 2.26893f }, { -11504.3f, -1645.56f, 44.4849f, 4.66003f },
        { -11507.0f, -1644.55f, 44.4849f, 4.7822f }, { -11506.6f, -1651.04f, 44.4849f, 1.6057f }
    },
    {
        { -11508.7f, -1603.38f, 44.4849f, 5.41052f }, { -11508.3f, -1607.37f, 44.4849f, 0.977384f },
        { -11504.6f, -1603.33f, 44.4849f, 3.87463f }, { -11505.6f, -1607.56f, 44.4849f, 2.26893f }
    },
    {
        { -11523.2f, -1609.31f, 44.4849f, 0.977384f }, { -11523.2f, -1605.96f, 44.4849f, 5.41052f },
        { -11519.7f, -1609.0f, 44.4849f, 2.26893f }, { -11519.2f, -1605.37f, 44.4849f, 3.56047f }
    }
};
}

// 52059 - High Priestess Kilnara
struct boss_kilnara_zg859 : public ZgBossAI
{
    boss_kilnara_zg859(Creature* creature) : ZgBossAI(creature, DATA_KILNARA, SAY_SLAY, SAY_DEATH) { }

    void Reset() override
    {
        ZgBossAI::Reset();
        if (me->IsEngaged() || !me->IsAlive())
            return;

        me->RemoveAurasDueToSpell(SPELL_CAMOUFLAGE);
        me->SetReactState(REACT_AGGRESSIVE);
        for (GuidVector& group : _pride)
            group.clear();

        me->m_Events.AddEventAtOffset([this]
        {
            CallPride();
        }, 1s);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        me->RemoveAurasDueToSpell(SPELL_KILNARA_HOVER_1);
        me->RemoveAurasDueToSpell(SPELL_KILNARA_HOVER_2);
        events.ScheduleEvent(EVENT_SHADOW_BOLT, 3s);
        events.ScheduleEvent(EVENT_TEARS_OF_BLOOD, 8800ms);
        events.ScheduleEvent(EVENT_LASH_OF_ANGUISH, 17s);
        events.ScheduleEvent(EVENT_WAVE_OF_AGONY, 29500ms);

        // Until now nobody could touch the panthers, so that nobody comes into a fight without her
        scheduler.Schedule(1700ms, [this](TaskContext /*context*/)
        {
            for (GuidVector const& group : _pride)
                for (ObjectGuid const& guid : group)
                    if (Creature* panther = ObjectAccessor::GetCreature(*me, guid))
                        panther->SetImmuneToAll(false);
        });
        ScheduleHealthCheckEvent(PANTHER_HEALTH, [this]
        {
            scheduler.Schedule(1ms, [this](TaskContext /*context*/)
            {
                StartTransform();
            });
        });
    }

    // Somebody has touched a sleeping panther
    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        for (GuidVector const& group : _pride)
            if (std::find(group.begin(), group.end(), guid) != group.end())
                for (ObjectGuid const& member : group)
                    Send(member, ACTION_WAKE);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SHADOW_BOLT:
                CastAt(SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true), SPELL_KILNARA_SHADOW_BOLT);
                events.Repeat(5s, 7s);
                break;
            case EVENT_TEARS_OF_BLOOD:
                DoCastSelf(SPELL_TEARS_OF_BLOOD);
                scheduler.Schedule(TEARS_CHECK, [this](TaskContext /*context*/)
                {
                    if (HasDifficultyAura(me, SPELL_TEARS_OF_BLOOD))
                        DoCastSelf(SPELL_WAIL_OF_SORROW, true);
                });
                events.Repeat(21s, 24s);
                break;
            case EVENT_LASH_OF_ANGUISH:
                CastAt(SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true), SPELL_LASH_OF_ANGUISH);
                events.Repeat(22s, 23s);
                break;
            case EVENT_WAVE_OF_AGONY:
                GatherWave();
                events.Repeat(32s);
                break;
            case EVENT_VENGEFUL_SMASH:
                DoCastSelf(SPELL_VENGEFUL_SMASH);
                events.Repeat(20s, 22s);
                break;
            case EVENT_RAVAGE:
                DoCastVictim(SPELL_RAVAGE);
                events.Repeat(11s);
                break;
            case EVENT_CAMOUFLAGE:
                Hide();
                events.Repeat(36500ms);
                break;
            default:
                break;
        }
    }

private:
    // ----- the panthers -----
    void CallPride()
    {
        if (!me->IsAlive() || me->IsEngaged())
            return;

        for (uint32 group = 0; group < PRIDE_GROUPS; ++group)
            for (Position const& pos : pridePos[group])
                if (Creature* panther = me->SummonCreature(NPC_PRIDE_OF_BETHEKK, pos))
                    _pride[group].push_back(panther->GetGUID());
    }

    void Send(ObjectGuid const& guid, int32 action)
    {
        if (Creature* panther = ObjectAccessor::GetCreature(*me, guid))
            if (panther->IsAlive() && panther->IsAIEnabled)
                panther->AI()->DoAction(action);
    }

    void WakeAll()
    {
        uint32 woken = 0;
        bool const bots = IsGroupOfBots(me->GetMap());
        for (GuidVector const& group : _pride)
            for (ObjectGuid const& guid : group)
            {
                Creature const* panther = ObjectAccessor::GetCreature(*me, guid);
                if (!panther || !panther->IsAlive() || !panther->HasReactState(REACT_PASSIVE))
                    continue;

                Send(guid, bots && ++woken > LAST_PANTHERS_BOTS ? ACTION_LEAVE : ACTION_WAKE);
            }
    }

    // ----- the priestess -----
    void GatherWave()
    {
        Unit const* target = SelectNonTank(60.0f);
        if (!target)
            return;

        float const angle = me->GetAngle(target);
        Talk(SAY_WAVE_OF_AGONY);
        HoldFacing(angle);
        ObjectGuid markGUID;
        if (Creature* mark = me->SummonCreature(NPC_WAVE_OF_AGONY_TARGET, target->GetPosition(),
            TEMPSUMMON_TIMED_DESPAWN, 8000))
        {
            markGUID = mark->GetGUID();
            DoCast(mark, SPELL_WAVE_OF_AGONY_GATHER);
        }

        scheduler.Schedule(WAVE_WARNING, [this, angle, markGUID](TaskContext /*context*/)
        {
            me->InterruptNonMeleeSpells(false);
            if (Creature* mark = ObjectAccessor::GetCreature(*me, markGUID))
                DoCast(mark, SPELL_WAVE_OF_AGONY_MISSILE, true);

            HitPlayers(me, SPELL_WAVE_OF_AGONY_DAMAGE, [this, angle](Player const* player)
            {
                return IsInLane(*player, *me, angle, WAVE_LENGTH, WAVE_HALF_WIDTH);
            });
            ReleaseFacing();
        });
    }

    // ----- the panther -----
    void StartTransform()
    {
        events.Reset();
        scheduler.CancelAll();
        ReleaseFacing();
        me->InterruptNonMeleeSpells(false);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->StopMoving();

        Talk(SAY_TRANSFORM_1);
        DoCastSelf(SPELL_CAVE_IN, true);
        std::list<Creature*> stalkers;
        GetCreatureListWithEntryInGrid(stalkers, me, NPC_CAVE_IN_STALKER, 100.0f);
        for (Creature* stalker : stalkers)
            stalker->CastSpell(stalker, SPELL_CAVE_IN_ROCKS, true);

        scheduler.Schedule(CAVE_IN_TIME, [this](TaskContext /*context*/)
        {
            Talk(SAY_TRANSFORM_2);
            DoCastSelf(SPELL_PRIMAL_BLESSING, true);
        });
        scheduler.Schedule(CAVE_IN_TIME + 1s, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_RAGE_OF_THE_ANCIENTS, true);
            WakeAll();
            me->SetReactState(REACT_AGGRESSIVE);
            events.ScheduleEvent(EVENT_RAVAGE, 4s);
            events.ScheduleEvent(EVENT_VENGEFUL_SMASH, 7200ms);
            events.ScheduleEvent(EVENT_CAMOUFLAGE, 22s);
        });
    }

    void Hide()
    {
        // Chosen now: once she cannot be seen, nobody stands in her list any more
        Unit const* target = SelectNonTank(60.0f);
        if (!target)
            return;

        events.DelayEvents(CAMOUFLAGE_TIME + 1s);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        DoCastSelf(SPELL_CAMOUFLAGE, true);
        scheduler.Schedule(CAMOUFLAGE_TIME, [this, guid = target->GetGUID()](TaskContext /*context*/)
        {
            Unit const* prey = ObjectAccessor::GetUnit(*me, guid);
            if (!prey || !prey->IsAlive())
                prey = SelectRandomPlayer(me, 80.0f);

            if (prey)
            {
                Position const pos = GetGroundPoint(prey, *prey, prey->GetOrientation() + float(M_PI), 2.0f);
                me->NearTeleportTo(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(),
                    pos.GetAbsoluteAngle(prey));
            }

            me->RemoveAurasDueToSpell(SPELL_CAMOUFLAGE);
            me->SetReactState(REACT_AGGRESSIVE);
            HitPlayers(me, SPELL_CAMOUFLAGE_RAVAGE, [this](Player const* player)
            {
                return player->GetExactDist(me) < CAMOUFLAGE_RADIUS;
            });
        });
    }

    std::array<GuidVector, PRIDE_GROUPS> _pride;
};

// 52061 - Pride of Bethekk: sleeps until somebody touches its group or she calls it
struct npc_kilnara_pride_zg859 : public ZgFighterAI
{
    explicit npc_kilnara_pride_zg859(Creature* creature) : ZgFighterAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _kilnara = summoner->GetGUID();
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
    }

    // She calls them back when the fight ends
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (!me->HasReactState(REACT_PASSIVE))
            return;

        if (Creature* kilnara = ObjectAccessor::GetCreature(*me, _kilnara))
            if (kilnara->IsAIEnabled)
                kilnara->AI()->SetGUID(me->GetGUID());
    }

    void DoAction(int32 action) override
    {
        if (!me->HasReactState(REACT_PASSIVE))
            return;

        if (action == ACTION_WAKE)
        {
            me->SetImmuneToAll(false);
            me->RemoveAurasDueToSpell(SPELL_DARK_SLUMBER);
            me->SetReactState(REACT_AGGRESSIVE);
            DoZoneInCombat();
            events.ScheduleEvent(EVENT_GAPING_WOUND, 3s, 7s);
        }
        else if (action == ACTION_LEAVE)
        {
            me->SetImmuneToAll(true);
            me->RemoveAurasDueToSpell(SPELL_DARK_SLUMBER);
            me->DespawnOrUnsummon(2s);
        }
    }

protected:
    void HandleEvent(uint32 eventId) override
    {
        if (eventId != EVENT_GAPING_WOUND)
            return;

        DoCastVictim(SPELL_GAPING_WOUND);
        events.Repeat(9s, 12s);
    }

private:
    ObjectGuid _kilnara;
};
}

void AddSC_boss_kilnara_zg859()
{
    using namespace ZulGurubCata;
    RegisterZulGurubCataCreatureAI(boss_kilnara_zg859);
    RegisterZulGurubCataCreatureAI(npc_kilnara_pride_zg859);
}
