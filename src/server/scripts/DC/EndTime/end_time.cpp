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

// End Time: the devices in time, the pieces of Jaina's staff, Nozdormu, the monsters on the ways and the small helpers
// of all fights.
// Abilities of the monsters: Legends-of-Azeroth and MiauCore (GPL version 2 or later), written anew here.

#include "GameObject.h"
#include "GameObjectAI.h"
#include "Map.h"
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
constexpr uint32 GOSSIP_MENU_DEVICE = 13321;

constexpr std::array<char const*, std::size_t(Place::Count)> placeNames =
{
    "Take me to the entrance.",
    "Take me to the Ruby Dragonshrine.",
    "Take me to the Emerald Dragonshrine.",
    "Take me to the Azure Dragonshrine.",
    "Take me to the Obsidian Dragonshrine.",
    "Take me to the Bronze Dragonshrine."
};

// Nozdormu, all three entries: 0 - 4 are his words at the places, in the order of `Place`; at the last one he has none
enum NozdormuTexts : uint8
{
    SAY_HOURGLASS               = 6,    // Murozond attacks
    SAY_FAREWELL_1              = 7     // 7 - 10
};

constexpr float NOZDORMU_SEES = 25.0f;
}

// ---------------------------------------------------------------------------------
// 209437 - 209443: the devices in time. People choose where they want to go; the instance script carries the bots.
// ---------------------------------------------------------------------------------
struct go_et_time_transit_device : public GameObjectAI
{
    explicit go_et_time_transit_device(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        InstanceScript const* instance = me->GetInstanceScript();
        if (reportUse || !instance)
            return true;

        ClearGossipMenuFor(player);
        for (uint8 i = 0; i < uint8(Place::Count); ++i)
            if (Place(i) != GetPlaceOf(*me) && IsPlaceOpen(instance, Place(i)))
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, placeNames[i], GOSSIP_SENDER_MAIN,
                    GOSSIP_ACTION_INFO_DEF + i);
        SendGossipMenuFor(player, player->GetGossipTextId(GOSSIP_MENU_DEVICE, me), me->GetGUID());
        return true;
    }

    bool GossipSelect(Player* player, uint32 /*sender*/, uint32 action) override
    {
        CloseGossipMenuFor(player);
        if (action >= GOSSIP_ACTION_INFO_DEF && action < GOSSIP_ACTION_INFO_DEF + uint32(Place::Count))
            CarryTo(player, Place(action - GOSSIP_ACTION_INFO_DEF));
        return true;
    }
};

// 209318 - Fragment of Jaina's Staff
struct go_et_fragment_of_jainas_staff : public GameObjectAI
{
    explicit go_et_fragment_of_jainas_staff(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        if (!reportUse && player->IsAlive())
            if (InstanceScript* instance = me->GetInstanceScript())
                instance->SetGuidData(DATA_FRAGMENT_TAKEN, me->GetGUID());
        return true;
    }
};

// ---------------------------------------------------------------------------------
// 54476, 54751, 54867 - Nozdormu and his image: they only speak
// ---------------------------------------------------------------------------------
struct npc_et_nozdormu : public NullCreatureAI
{
    explicit npc_et_nozdormu(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetIsCombatDisallowed(true);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            if (!SelectNearestPlayer(me, NOZDORMU_SEES))
                context.Repeat();
            else if (GetPlaceOf(*me) != Place::Bronze)
                Talk(uint8(GetPlaceOf(*me)));
        });
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_FIGHT_BEGINS:
                Talk(SAY_HOURGLASS);
                break;
            case ACTION_TURNS_TIME:
                me->CastSpell(me, SPELL_REWIND_TIME, true);
                break;
            case ACTION_FAREWELL:
                for (uint8 i = 0; i < 4; ++i)
                    Talk(SAY_FAREWELL_1 + i, 6s + i * 9s);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }
};

// ---------------------------------------------------------------------------------
// Small helpers
// ---------------------------------------------------------------------------------
// All that only shows something: marks, arrows, fields, pools
struct npc_et_helper : public EtHazardAI
{
    explicit npc_et_helper(Creature* creature) : EtHazardAI(creature) { }
};

// 54639 - the circle of runes in which Jaina will appear
struct npc_et_arcane_circle : public EtHazardAI
{
    explicit npc_et_arcane_circle(Creature* creature) : EtHazardAI(creature) { }

    void InitializeAI() override
    {
        me->CastSpell(me, SPELL_ARCANE_CIRCLE, true);
    }
};

// 54550 Undying Flame, 54566 Ruptured Ground, 54585 Call Flames: whoever stands in it burns
struct npc_et_burning_ground : public EtHazardAI
{
    explicit npc_et_burning_ground(Creature* creature) : EtHazardAI(creature) { }

    void InitializeAI() override
    {
        bool const flame = me->GetEntry() == NPC_UNDYING_FLAME;
        me->CastSpell(me, flame ? SPELL_SCORCHED : me->GetEntry() == NPC_RUPTURED_GROUND ? SPELL_RUPTURED_GROUND :
            SPELL_CALL_FLAMES_LOOK, true);

        // One sees it before it hurts
        scheduler.Schedule(2s, [this, flame](TaskContext context)
        {
            float const radius = flame ? 2.5f : 4.0f;
            for (Player* player : GetPlayers(me, 15.0f))
                if (IsOnSpot(*player, *me, radius))
                    HitPlayer(me, player, flame ? SPELL_SCORCHED_DAMAGE : SPELL_RUPTURED_GROUND_DAMAGE,
                        IsBotPlayer(player) ? BOT_GROUND_SHARE : 1.0f);
            context.Repeat(1s);
        });
    }
};

// 54795 - Fountain of Light: heals the soldiers around it
struct npc_et_fountain_of_light : public EtHazardAI
{
    explicit npc_et_fountain_of_light(Creature* creature) : EtHazardAI(creature) { }

    void InitializeAI() override
    {
        me->CastSpell(me, SPELL_LIGHT_RAIN, true);
    }
};

// ---------------------------------------------------------------------------------
// The monsters on the ways
// ---------------------------------------------------------------------------------
namespace
{
enum class Aim : uint8
{
    Victim,
    Anybody,
    Self,
    Near,           // on himself, if the victim stands beside him
    Hurt,           // on himself, once he is badly hurt
    Friend          // the one of his friends who is hurt most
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

constexpr std::array<Ability, 30> abilities =
{{
    { NPC_SCOURGE_BEAST,        SPELL_PUTRID_SPIT,          Aim::Anybody,   3s,  5s,  8s,  11s },
    { NPC_SCOURGE_BEAST,        SPELL_FACE_KICK,            Aim::Victim,    5s,  7s,  12s, 15s },
    { NPC_SCOURGE_BEAST,        SPELL_WAIL_OF_THE_DEAD,     Aim::Near,      9s,  12s, 25s, 30s },
    { NPC_GEIST,                SPELL_FLESH_RIP,            Aim::Victim,    2s,  4s,  6s,  9s  },
    { NPC_GEIST,                SPELL_CADAVER_TOSS,         Aim::Anybody,   4s,  10s, 18s, 24s },
    { NPC_GEIST,                SPELL_CANNIBALIZE,          Aim::Hurt,      3s,  5s,  30s, 40s },
    { NPC_SENTINEL,             SPELL_SHOOT,                Aim::Anybody,   1s,  2s,  3s,  4s  },
    { NPC_SENTINEL,             SPELL_MULTI_SHOT,           Aim::Anybody,   6s,  9s,  10s, 13s },
    { NPC_HUNTRESS,             SPELL_MOON_GLAIVE,          Aim::Anybody,   2s,  4s,  7s,  9s  },
    { NPC_NIGHTSABER_1,         SPELL_RAKE,                 Aim::Victim,    2s,  4s,  9s,  12s },
    { NPC_NIGHTSABER_2,         SPELL_RAKE,                 Aim::Victim,    2s,  4s,  9s,  12s },
    { NPC_NIGHTSABER_3,         SPELL_RAKE,                 Aim::Victim,    2s,  4s,  9s,  12s },
    { NPC_FOOTMAN,              SPELL_THUNDERCLAP,          Aim::Near,      3s,  6s,  10s, 14s },
    { NPC_FOOTMAN,              SPELL_SHIELD_BASH,          Aim::Victim,    5s,  8s,  12s, 16s },
    { NPC_FOOTMAN,              SPELL_SHIELD_WALL,          Aim::Hurt,      2s,  3s,  40s, 50s },
    { NPC_PRIEST,               SPELL_POWER_WORD_SHIELD,    Aim::Friend,    2s,  4s,  12s, 16s },
    { NPC_PRIEST,               SPELL_FOUNTAIN_OF_LIGHT,    Aim::Self,      8s,  11s, 30s, 35s },
    { NPC_SORCERESS,            SPELL_ARCANE_BLAST,         Aim::Anybody,   1s,  2s,  4s,  6s  },
    { NPC_RIFLEMAN,             SPELL_SHOOT,                Aim::Anybody,   1s,  2s,  3s,  4s  },
    { NPC_RIFLEMAN,             SPELL_MULTI_SHOT,           Aim::Anybody,   5s,  8s,  10s, 13s },
    { NPC_DRAKE,                SPELL_FLAME_BREATH,         Aim::Victim,    5s,  8s,  12s, 16s },
    { NPC_DRAKE,                SPELL_ENRAGE,               Aim::Near,      10s, 14s, 25s, 30s },
    { NPC_BREAKER,              SPELL_BREAK_ARMOR,          Aim::Victim,    4s,  6s,  10s, 13s },
    { NPC_BREAKER,              SPELL_RUPTURE_GROUND,       Aim::Self,      8s,  10s, 16s, 20s },
    { NPC_SEER,                 SPELL_SEAR_FLESH,           Aim::Anybody,   2s,  4s,  6s,  8s  },
    { NPC_SEER,                 SPELL_CALL_FLAMES,          Aim::Self,      7s,  10s, 18s, 22s },
    { NPC_INFINITE_WARDEN,      SPELL_VOID_STRIKE,          Aim::Victim,    3s,  5s,  6s,  9s  },
    { NPC_INFINITE_WARDEN,      SPELL_VOID_SHIELD,          Aim::Near,      6s,  10s, 20s, 25s },
    { NPC_INFINITE_SUPPRESSOR,  SPELL_ARCANE_WAVE,          Aim::Anybody,   1s,  3s,  4s,  6s  },
    { NPC_INFINITE_SUPPRESSOR,  SPELL_TEMPORAL_VORTEX,      Aim::Anybody,   7s,  10s, 16s, 20s }
}};

constexpr Milliseconds BURNING_GROUND_STAYS = 12s;
constexpr Milliseconds FOUNTAIN_STAYS = 12s;
}

struct npc_et_trash : public ScriptedAI
{
    explicit npc_et_trash(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        for (std::size_t i = 0; i < abilities.size(); ++i)
            if (abilities[i].entry == me->GetEntry())
                events.ScheduleEvent(uint32(i) + 1, abilities[i].firstMin, abilities[i].firstMax);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        ScriptedAI::OnSpellCast(spellInfo);
        if (IsSpell(me, spellInfo, SPELL_RUPTURE_GROUND))
            SetOnGround(NPC_RUPTURED_GROUND);
        else if (IsSpell(me, spellInfo, SPELL_CALL_FLAMES))
            SetOnGround(NPC_CALL_FLAMES);
        else if (IsSpell(me, spellInfo, SPELL_FOUNTAIN_OF_LIGHT))
        {
            Unit const* hurt = DoSelectLowestHpFriendly(40.0f);
            me->SummonCreature(NPC_FOUNTAIN_OF_LIGHT, hurt ? *hurt : *me, TEMPSUMMON_TIMED_DESPAWN,
                uint32(FOUNTAIN_STAYS.count()));
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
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
        bool const beside = target && me->IsWithinMeleeRange(target);
        switch (ability.aim)
        {
            case Aim::Victim:
                if (!beside)
                    return false;
                break;
            case Aim::Anybody:
                if (Unit* other = SelectTarget(SelectTargetMethod::Random, 0, 45.0f, true))
                    target = other;
                break;
            case Aim::Self:
                target = me;
                break;
            case Aim::Near:
                if (!beside)
                    return false;
                target = me;
                break;
            case Aim::Hurt:
                if (me->HealthAbovePct(40))
                    return false;
                target = me;
                break;
            case Aim::Friend:
                target = DoSelectLowestHpFriendly(40.0f);
                if (!target)
                    target = me;
                break;
        }
        return target && DoCast(target, ability.spell) == SPELL_CAST_OK;
    }

    // Fire at the place where somebody stands
    void SetOnGround(uint32 entry)
    {
        if (Unit const* target = SelectTarget(SelectTargetMethod::Random, 0, 45.0f, true))
            me->SummonCreature(entry, *target, TEMPSUMMON_TIMED_DESPAWN, uint32(BURNING_GROUND_STAYS.count()));
    }
};
}

void AddSC_end_time_ways()
{
    using namespace EndTime;
    RegisterEndTimeGameObjectAI(go_et_time_transit_device);
    RegisterEndTimeGameObjectAI(go_et_fragment_of_jainas_staff);
    RegisterEndTimeCreatureAI(npc_et_nozdormu);
    RegisterEndTimeCreatureAI(npc_et_helper);
    RegisterEndTimeCreatureAI(npc_et_arcane_circle);
    RegisterEndTimeCreatureAI(npc_et_burning_ground);
    RegisterEndTimeCreatureAI(npc_et_fountain_of_light);
    RegisterEndTimeCreatureAI(npc_et_trash);
}
