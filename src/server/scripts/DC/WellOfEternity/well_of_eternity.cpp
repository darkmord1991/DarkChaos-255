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

// Well of Eternity: the monsters on the ways, the demons that nobody can fight, the crystals and the small helpers of
// all fights.
// Abilities and times come from ArgusCore and Legends-of-Azeroth (GPL version 2 or later), written anew here.
// Differences on purpose: the Guardian Demons do not hunt and hold nobody. They strike people who come too near, never
// to death, and bots not at all.

#include "GameObjectAI.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInitArgs.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "well_of_eternity.h"
#include <algorithm>
#include <array>

namespace WellOfEternity
{
namespace
{
enum GuardianTexts : uint8
{
    SAY_SEEN                    = 2     // three of them
};

// ----- numbers to calibrate -----
constexpr float GUARDIAN_RANGE                  = 7.0f;
constexpr uint32 GUARDIAN_EVERY                 = 12;       // seconds
constexpr float GUARDIAN_SPARES                 = 45.0f;    // per cent of health; nobody below that is struck

// The guards look into the shadow of Illidan: so near one has to come to be seen
constexpr float SHADOW_SIGHT                    = 8.0f;

// Crushing Leap: the place is marked, then he jumps
constexpr Milliseconds LEAP_MARK                = 1500ms;
constexpr float LEAP_SPEED                      = 25.0f;
constexpr float LEAP_RADIUS                     = 5.0f;     // as wide as the mark on the ground

constexpr Milliseconds ABYSSAL_FLAMES_EVERY     = 4s;
constexpr float ABYSSAL_FLAMES_RANGE            = 60.0f;
constexpr float WATERS_RANGE                    = 15.0f;    // the water around Illidan
constexpr float WATERS_SHARE                    = 0.33f;

// The way of the Legion out of the palace to the portals
std::array<Position, 6> const marchWay =
{{
    { 3446.33f, -5064.96f, 213.6f },
    { 3427.23f, -5035.29f, 196.78f },
    { 3391.52f, -4978.99f, 196.87f },
    { 3376.83f, -4955.74f, 181.08f },
    { 3358.0f, -4926.0f, 181.08f },
    { 3333.39f, -4887.34f, 181.08f }
}};

std::array<Position, CRYSTAL_COUNT> const portalPos =
{{
    { 3257.19f, -4941.38f, 181.68f },
    { 3413.48f, -4842.81f, 181.7f },
    { 3288.06f, -4818.26f, 181.47f }
}};

enum class Aim : uint8
{
    Victim,
    TooClose,       // on himself, if the victim stands beside him
    Anybody,
    NotTheVictim,   // somebody else, if there is somebody
    Self,
    WeakFriend,     // one of his own who has lost half his health
    Leap
};

struct Ability
{
    uint32 entry;
    uint32 spell;
    Aim aim;
    Milliseconds firstMin;
    Milliseconds firstMax;
    Milliseconds nextMin;
    Milliseconds nextMax;
};

constexpr std::array<Ability, 13> abilities =
{{
    { NPC_LEGION_DEMON,         SPELL_STRIKE_FEAR,          Aim::Self,          5s,  7s,  10s, 15s },
    { NPC_LEGION_DEMON,         SPELL_CRUSHING_LEAP,        Aim::Leap,          10s, 15s, 15s, 20s },
    { NPC_CORRUPTED_ARCANIST,   SPELL_ARCANE_ANNIHILATION,  Aim::Anybody,       1s,  3s,  5s,  7s  },
    { NPC_DREADLORD_DEFENDER,   SPELL_DEMONIC_WARDING,      Aim::WeakFriend,    3s,  4s,  12s, 15s },
    { NPC_DREADLORD_DEFENDER,   SPELL_CARRION_SWARM,        Aim::Victim,        3s,  6s,  9s,  12s },
    { NPC_ETERNAL_CHAMPION,     SPELL_QUEENS_BLADE,         Aim::Victim,        2s,  6s,  6s,  8s  },
    { NPC_ETERNAL_CHAMPION,     SPELL_SHIMMERING_STRIKE,    Aim::Victim,        9s,  12s, 12s, 15s },
    { NPC_EYE_OF_THE_LEGION,    SPELL_EYE_FEL_FLAMES,       Aim::Victim,        2s,  8s,  10s, 15s },
    { NPC_HIGHMISTRESS_FIRE,    SPELL_FIREBALL,             Aim::Anybody,       1s,  3s,  4s,  6s  },
    { NPC_HIGHMISTRESS_FIRE,    SPELL_MISTRESS_FIREBOMB,    Aim::TooClose,      7s,  12s, 10s, 15s },
    { NPC_HIGHMISTRESS_FROST,   SPELL_FROSTBOLT,            Aim::Anybody,       1s,  3s,  4s,  6s  },
    { NPC_HIGHMISTRESS_FROST,   SPELL_BLIZZARD,             Aim::Anybody,       7s,  12s, 20s, 25s },
    { NPC_ROYAL_HANDMAIDEN,     SPELL_SWEET_LULLABY,        Aim::NotTheVictim,  6s,  9s,  18s, 22s }
}};
}

// ---------------------------------------------------------------------------------
// Those who fight on the ways
// ---------------------------------------------------------------------------------
struct npc_woe_trash : public ScriptedAI
{
    explicit npc_woe_trash(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
        scheduler.CancelAll();
    }

    [[nodiscard]] bool CanAIAttack(Unit const* target) const override
    {
        return !target->IsCreature() || target->GetFaction() != FACTION_COMPANION;
    }

    // Who walks in Illidan's shadow is seen only from near by
    void MoveInLineOfSight(Unit* who) override
    {
        if (who->IsPlayer() && !me->IsWithinDist(who, SHADOW_SIGHT) && HasDifficultyAura(who, SPELL_SHADOWCLOAK))
            return;

        ScriptedAI::MoveInLineOfSight(who);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        for (std::size_t i = 0; i < abilities.size(); ++i)
            if (abilities[i].entry == me->GetEntry())
                events.ScheduleEvent(uint32(i) + 1, abilities[i].firstMin, abilities[i].firstMax);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        scheduler.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            Ability const& ability = abilities[eventId - 1];
            if (Use(ability))
                events.ScheduleEvent(eventId, ability.nextMin, ability.nextMax);
            else
                events.ScheduleEvent(eventId, 1500ms);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    bool Use(Ability const& ability)
    {
        Unit* target = me->GetVictim();
        switch (ability.aim)
        {
            case Aim::Self:
                target = me;
                break;
            case Aim::TooClose:
                if (!target || !me->IsWithinMeleeRange(target))
                    return false;
                target = me;
                break;
            case Aim::Anybody:
                if (Unit* other = SelectTarget(SelectTargetMethod::Random, 0, 45.0f, true))
                    target = other;
                break;
            case Aim::NotTheVictim:
                target = SelectTarget(SelectTargetMethod::Random, 0, 35.0f, true, false);
                break;
            case Aim::WeakFriend:
                target = FindWeakFriend();
                break;
            case Aim::Leap:
                return Leap();
            case Aim::Victim:
                if (!target || !me->IsWithinMeleeRange(target))
                    return false;
                break;
        }
        return target && DoCast(target, ability.spell) == SPELL_CAST_OK;
    }

    Creature* FindWeakFriend() const
    {
        for (Creature* creature : GetTrash(me, 40.0f))
            if (creature->GetEntry() == NPC_CORRUPTED_ARCANIST && creature->IsInCombat() &&
                creature->HealthBelowPct(50))
                return creature;
        return nullptr;
    }

    // He marks the place of somebody, jumps there and strikes everybody who is still near it
    bool Leap()
    {
        Unit const* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true);
        if (!target)
            return false;

        Position const place = target->GetPosition();
        if (Creature* mark = CallDummy(me, place, LEAP_MARK + 1s))
            mark->CastSpell(mark, SPELL_GROUND_MARK, true);
        scheduler.Schedule(LEAP_MARK, [this, place](TaskContext /*context*/)
        {
            Milliseconds const flight(uint32(me->GetExactDist(place) / LEAP_SPEED * float(IN_MILLISECONDS)) + 200);
            DoCastSelf(SPELL_CRUSHING_LEAP, true);
            me->GetMotionMaster()->MoveJump(place, LEAP_SPEED, 12.0f);
            scheduler.Schedule(flight, [this, place](TaskContext /*context*/)
            {
                HitPlayers(me, SPELL_CRUSHING_LEAP_DAMAGE, [&place](Player const* player)
                {
                    return IsOnSpot(*player, place, LEAP_RADIUS);
                });
            });
        });
        return true;
    }
};

// 55510 - Abyssal Doombringer: his flames reach everybody; the water around Illidan keeps most of it away
struct npc_woe_doombringer : public ScriptedAI
{
    explicit npc_woe_doombringer(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override { scheduler.CancelAll(); }

    [[nodiscard]] bool CanAIAttack(Unit const* target) const override
    {
        return !target->IsCreature() || target->GetFaction() != FACTION_COMPANION;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        scheduler.CancelAll();
        scheduler.Schedule(ABYSSAL_FLAMES_EVERY, [this](TaskContext context)
        {
            Burn();
            if (me->IsEngaged())
                context.Repeat(ABYSSAL_FLAMES_EVERY);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);
        DoMeleeAttackIfReady();
    }

private:
    void Burn()
    {
        InstanceScript* instance = me->GetInstanceScript();
        Creature const* illidan = instance ? instance->GetCreature(DATA_ILLIDAN_WELL) : nullptr;
        for (Player* player : GetPlayers(me, ABYSSAL_FLAMES_RANGE))
        {
            bool const isSafe = IsBotPlayer(player) || (illidan && player->IsWithinDist(illidan, WATERS_RANGE));
            if (player->IsAlive())
                HitPlayer(me, player, SPELL_ABYSSAL_FLAMES, isSafe ? WATERS_SHARE : 1.0f);
        }
    }
};

// ---------------------------------------------------------------------------------
// Those whom nobody can fight
// ---------------------------------------------------------------------------------
// All that only shows something: flames, stalkers, portals, connectors, the Peroth'arn of the terrace
struct npc_woe_helper : public WoeHazardAI
{
    explicit npc_woe_helper(Creature* creature) : WoeHazardAI(creature) { }
};

// 54927 - Guardian Demon: he stands at a portal. The instance sends him away with it.
struct npc_woe_guardian_demon : public NullCreatureAI
{
    explicit npc_woe_guardian_demon(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetIsCombatDisallowed(true);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            context.Repeat(Seconds(Strike() ? GUARDIAN_EVERY : 1));
        });
    }

    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }

private:
    bool Strike()
    {
        std::vector<Player*> const people = GetPlayers(me, GUARDIAN_RANGE, [](Player const* player)
        {
            return !IsBotPlayer(player) && player->GetHealthPct() > GUARDIAN_SPARES;
        });
        if (people.empty())
            return false;

        me->SetFacingToObject(people.front());
        Talk(SAY_SEEN + urand(0, 2));
        me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK2HTIGHT);
        for (Player* player : people)
            HitPlayer(me, player, SPELL_DEMON_GRIP);
        return true;
    }
};

// 54500 - Legion Demon on the march from the palace to one of the portals that are still open
struct npc_woe_marching_demon : public WoeHazardAI
{
    explicit npc_woe_marching_demon(Creature* creature) : WoeHazardAI(creature) { }

    void InitializeAI() override
    {
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        scheduler.Schedule(500ms, [this](TaskContext /*context*/)
        {
            March();
        });
    }

private:
    void March()
    {
        InstanceScript const* instance = me->GetInstanceScript();
        std::vector<Position const*> open;
        for (uint32 i = 0; i < CRYSTAL_COUNT; ++i)
            if (instance && !(instance->GetData(DATA_STEPS) & GetCrystalStep(i)))
                open.push_back(&portalPos[i]);
        if (open.empty())
        {
            me->DespawnOrUnsummon();
            return;
        }

        Position const& goal = *open[urand(0, uint32(open.size()) - 1)];
        Movement::PointsArray path;
        path.emplace_back(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
        for (Position const& point : marchWay)
            path.emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());
        path.emplace_back(goal.GetPositionX(), goal.GetPositionY(), goal.GetPositionZ());
        me->GetMotionMaster()->MoveSplinePath(&path, FORCED_MOVEMENT_RUN);

        scheduler.Schedule(1s, [this, goal](TaskContext context)
        {
            if (me->GetExactDist2d(goal) < 3.0f)
                me->DespawnOrUnsummon();
            else
                context.Repeat();
        });
    }
};

// ---------------------------------------------------------------------------------
// Objects
// ---------------------------------------------------------------------------------
// 209366, 209447, 209448 - Portal Energy Focus: whoever clicks breaks it, if its guards are dead
struct go_woe_crystal : public GameObjectAI
{
    explicit go_woe_crystal(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        InstanceScript* instance = me->GetInstanceScript();
        if (reportUse || !instance || !player->IsAlive())
            return true;

        // Another fight near by does not matter, but these three have to be dead
        if (!GetTrash(me, 25.0f).empty())
            return true;

        instance->SetData(DATA_STEPS, GetCrystalStep(me->GetEntry() == GO_CRYSTAL_1 ? 0 :
            me->GetEntry() == GO_CRYSTAL_2 ? 1 : 2));
        return true;
    }
};

// 209997, 209998, 209999, 210000 - the devices in time
struct go_woe_time_transit_device : public GameObjectAI
{
    explicit go_woe_time_transit_device(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        if (!reportUse)
            UseDevice(player);
        return true;
    }
};
}

void AddSC_well_of_eternity_ways()
{
    using namespace WellOfEternity;
    RegisterWellOfEternityCreatureAI(npc_woe_trash);
    RegisterWellOfEternityCreatureAI(npc_woe_doombringer);
    RegisterWellOfEternityCreatureAI(npc_woe_helper);
    RegisterWellOfEternityCreatureAI(npc_woe_guardian_demon);
    RegisterWellOfEternityCreatureAI(npc_woe_marching_demon);
    RegisterWellOfEternityGameObjectAI(go_woe_crystal);
    RegisterWellOfEternityGameObjectAI(go_woe_time_transit_device);
}
