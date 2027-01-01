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

// Throne of the Tides: Lady Naz'jar before the coral hall, the sentries before Neptulon's door, the teleporters and the
// defence system.
// Lady Naz'jar's gauntlet comes from CataTC (GPL version 2 or later), written anew here. The usual trash fights with
// SmartAI (05_scripts.sql).

#include "CreatureScript.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "GameObjectScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "throne_of_the_tides.h"
#include <array>

namespace ThroneOfTheTides::Events
{
// ---------------------------------------------------------------------------------
// Lady Naz'jar before the coral hall
// ---------------------------------------------------------------------------------
enum GauntletTexts
{
    SAY_CALL_INVADERS   = 0,
    SAY_RETREAT         = 1
};

constexpr uint32 MURLOCS_PER_SIDE = 5;

// The first five stand on her left, the others on her right
Position const drudgePositions[] =
{
    { -25.8385f, 796.2708f, 805.673f, 3.1241f },    { -25.7517f, 799.0087f, 805.7594f, 3.1416f },
    { -29.2049f, 799.5851f, 803.6364f, 3.1416f },   { -30.2969f, 794.8941f, 803.2464f, 3.1067f },
    { -32.3524f, 798.1597f, 801.7277f, 3.1241f },

    { -29.5174f, 810.2552f, 803.2809f, 3.194f },    { -25.7917f, 809.467f, 805.1479f, 3.1765f },
    { -27.9514f, 805.7361f, 804.0556f, 3.159f },    { -31.125f, 807.9219f, 802.3655f, 3.1765f },
    { -34.0556f, 810.4774f, 801.454f, 3.194f }
};

Position const escapePath[] =
{
    { -3.8368f, 802.2631f, 808.4081f },             { 17.6632f, 802.5131f, 806.6581f },
    { 30.1632f, 791.0131f, 806.6581f },             { 50.6632f, 780.7631f, 806.6581f },
    { 70.6632f, 792.5131f, 806.6581f },             { 88.6632f, 804.0131f, 806.9081f },
    { 108.5174f, 802.9653f, 808.2791f }
};

// Murlocs come only while somebody stands in the hall, and not more groups than this
constexpr float HALL_RANGE = 150.0f;
constexpr uint32 MAX_MURLOC_GROUPS = 10;

struct npc_tott_lady_nazjar : public NullCreatureAI
{
    npc_tott_lady_nazjar(Creature* creature) : NullCreatureAI(creature), _summons(me) { }

    void DoAction(int32 action) override
    {
        if (action == ACTION_GAUNTLET_START)
        {
            me->SetImmuneToAll(true);
            me->SetReactState(REACT_PASSIVE);
            Talk(SAY_CALL_INVADERS);
            CallGroup(0);
            CallGroup(1);
            scheduler.Schedule(37500ms, [this](TaskContext context)
            {
                if (SelectRandomPlayer(me, HALL_RANGE))
                    ReleaseNextGroup();
                context.Repeat(11s);
            });
        }
        else if (action == ACTION_GAUNTLET_RETREAT)
        {
            Talk(SAY_RETREAT);
            scheduler.CancelAll();
            ReleaseGroup(0);
            ReleaseGroup(1);
            scheduler.Schedule(5300ms, [this](TaskContext /*context*/)
            {
                Movement::PointsArray points;
                points.emplace_back(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
                for (Position const& point : escapePath)
                    points.emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());

                me->SetSpeedRate(MOVE_RUN, 1.65f);
                me->GetMotionMaster()->MoveSplinePath(&points, FORCED_MOVEMENT_RUN);
                me->DespawnOrUnsummon(12600ms);
            });
        }
    }

    void JustSummoned(Creature* summon) override { _summons.Summon(summon); }
    void SummonedCreatureDespawn(Creature* summon) override { _summons.Despawn(summon); }
    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }

private:
    void CallGroup(uint32 side)
    {
        if (_groups >= MAX_MURLOC_GROUPS)
            return;

        ++_groups;
        for (uint32 i = 0; i < MURLOCS_PER_SIDE; ++i)
        {
            Creature* murloc = me->SummonCreature(NPC_DEEP_MURLOC_DRUDGE, drudgePositions[side * MURLOCS_PER_SIDE + i],
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30 * IN_MILLISECONDS);
            if (!murloc)
                continue;

            _murlocs[side].insert(murloc->GetGUID());
            murloc->CastSpell(me, side ? SPELL_MURLOC_LEASH_RIGHT : SPELL_MURLOC_LEASH_LEFT, false);
        }
    }

    void ReleaseGroup(uint32 side)
    {
        for (ObjectGuid const& guid : _murlocs[side])
            if (Creature* murloc = ObjectAccessor::GetCreature(*me, guid))
                murloc->AI()->DoAction(ACTION_MURLOC_RELEASE);
        _murlocs[side].clear();
    }

    void ReleaseNextGroup()
    {
        // Left and right in turn; a side whose five have broken loose already is empty
        if (_murlocs[_nextSide].empty())
            _nextSide = 1 - _nextSide;
        if (_murlocs[_nextSide].empty())
            return;

        uint32 const side = _nextSide;
        ReleaseGroup(side);
        _nextSide = 1 - side;
        scheduler.Schedule(13s, [this, side](TaskContext /*context*/)
        {
            CallGroup(side);
        });
    }

    SummonList _summons;
    std::array<GuidSet, 2> _murlocs;
    uint32 _groups = 0;
    uint32 _nextSide = 0;
};

struct npc_tott_deep_murloc_drudge : public ScriptedAI
{
    npc_tott_deep_murloc_drudge(Creature* creature) : ScriptedAI(creature)
    {
        creature->SetReactState(REACT_PASSIVE);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_MURLOC_RELEASE && me->IsAlive())
        {
            Release();
            DoZoneInCombat();
        }
    }

    // Somebody has struck him on his leash
    void JustEngagedWith(Unit* /*who*/) override { Release(); }

    void EnterEvadeMode(EvadeReason /*why*/) override { me->DespawnOrUnsummon(); }

private:
    void Release()
    {
        me->InterruptNonMeleeSpells(false);
        me->SetReactState(REACT_AGGRESSIVE);
    }
};

// ---------------------------------------------------------------------------------
// The four Tainted Sentries before Neptulon's door, and the corruption on the floor around them
// ---------------------------------------------------------------------------------
struct npc_tott_tainted_sentry : public TottFighterAI
{
    npc_tott_tainted_sentry(Creature* creature) : TottFighterAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_SWELL, 8s, 10s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        uint32 const count = IsHeroic() ? 6 : 4;
        for (uint32 i = 0; i < count; ++i)
            me->SummonCreature(NPC_UNSTABLE_CORRUPTION, me->GetRandomNearPosition(9.0f), TEMPSUMMON_TIMED_DESPAWN,
                20 * IN_MILLISECONDS);
    }

protected:
    void HandleEvent(uint32 eventId) override
    {
        if (eventId != EVENT_SWELL)
            return;

        DoCastSelf(SPELL_SWELL);
        events.Repeat(18s, 20s);
    }

private:
    static constexpr uint32 EVENT_SWELL = 1;
};

struct npc_tott_unstable_corruption : public TottHazardAI
{
    npc_tott_unstable_corruption(Creature* creature) : TottHazardAI(creature)
    {
        if (creature->IsSummon())
            scheduler.Schedule(4s, 8s, [this](TaskContext /*context*/)
            {
                DoCastSelf(SPELL_WAVE_OF_CORRUPTION, true);
                me->DespawnOrUnsummon(9s);
            });
        else
            scheduler.Schedule(5s, 60s, [this](TaskContext context)
            {
                DoCastSelf(SPELL_WAVE_OF_CORRUPTION, true);
                context.Schedule(9s, [this](TaskContext /*context*/)
                {
                    me->SetVisible(false);
                });
                context.Schedule(30s, [this](TaskContext /*context*/)
                {
                    me->SetVisible(true);
                });
                context.Repeat(35s, 90s);
            });
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_CORRUPTION_END)
            return;

        scheduler.CancelAll();
        me->RemoveAllAuras();
        if (me->IsSummon())
            me->DespawnOrUnsummon(1s);
        else
            me->SetPhaseMask(PHASE_HIDDEN, true);
    }
};

// ---------------------------------------------------------------------------------
// Teleporters: the spells of the click find the other one only while its surroundings are loaded, so the script knows
// the two places
// ---------------------------------------------------------------------------------
Position const upperTeleporterPos = { -20.0f, 799.0f, 807.8f, 0.0f };
Position const lowerTeleporterPos = { -555.0f, 815.0f, 245.4f, 0.0f };

struct npc_tott_teleporter : public NullCreatureAI
{
    npc_tott_teleporter(Creature* creature) : NullCreatureAI(creature) { }

    bool BeforeSpellClick(Unit* clicker) override
    {
        Player* player = clicker->ToPlayer();
        if (player && player->IsAlive() && !player->IsInCombat())
        {
            bool const goUp = me->GetEntry() == NPC_TELEPORTER_ENTRANCE;
            Position const& target = goUp ? upperTeleporterPos : lowerTeleporterPos;
            player->NearTeleportTo(target.GetPositionX(), target.GetPositionY(), target.GetPositionZ() + 0.5f,
                target.GetOrientation());
        }
        return false;
    }
};

// ---------------------------------------------------------------------------------
// Objects
// ---------------------------------------------------------------------------------
struct go_tott_defense_system : public GameObjectAI
{
    go_tott_defense_system(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* /*player*/, bool reportUse) override
    {
        if (reportUse)
            return false;

        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_DEFENSE_SYSTEM, DONE);
        return true;
    }
};

// The stones that Ozumat shakes loose: they are summoned and must start to fall at once
struct go_tott_falling_rocks : public GameObjectAI
{
    go_tott_falling_rocks(GameObject* go) : GameObjectAI(go) { }

    void InitializeAI() override
    {
        me->SetGoState(GO_STATE_ACTIVE);
        _fallen = false;
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (_fallen)
            return;

        _fallen = true;
        me->SendCustomAnim(0);
    }

private:
    bool _fallen = false;
};
}

void AddSC_throne_of_the_tides_events()
{
    using namespace ThroneOfTheTides;
    using namespace ThroneOfTheTides::Events;
    RegisterThroneOfTheTidesCreatureAI(npc_tott_lady_nazjar);
    RegisterThroneOfTheTidesCreatureAI(npc_tott_deep_murloc_drudge);
    RegisterThroneOfTheTidesCreatureAI(npc_tott_tainted_sentry);
    RegisterThroneOfTheTidesCreatureAI(npc_tott_unstable_corruption);
    RegisterThroneOfTheTidesCreatureAI(npc_tott_teleporter);
    RegisterGameObjectAI(go_tott_defense_system);
    RegisterGameObjectAI(go_tott_falling_rocks);
}
