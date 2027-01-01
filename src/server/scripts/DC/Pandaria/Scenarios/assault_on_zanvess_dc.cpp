/*
 * Assault on Zan'vess (map 1050): the crews of the gunships and the armies on the island.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/AssaultOnZanvess/assault_on_zanvess.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_azv_crew                   creatures 67799 (Rear Admiral Zigg), 68828 (Sky Admiral Rogers) and 68831 (Nalley)
 *   npc_azv_gunship                creatures 67275 (Kor'kron Gunship) and 68849 (Skyfire Gyrocopter)
 *   npc_azv_fighter                creatures 62838, 67710, 67711, 67712, 67714, 67720, 67727, 67774, 67784, 67809,
 *                                  67887, 67892, 68141 and 68142: everybody who fights on the island
 *   npc_azv_squad_leader           creatures 67810 (Team Leader Scooter) and 68143 (Squad Leader Bosh)
 *   npc_azv_commander_telvrak      creature 67879
 *
 * DC deltas vs LoA:
 *   * The group fights on foot. The gunship is flown by its crew (see the instance script).
 *   * Whoever has creature.unit_flags 0x300 (immune) is scenery: he fights the air and nobody else.
 *   * The soldiers of LoA mostly only swing. Here each kind has one to three abilities; where MoP's own were vehicle
 *     business, stock spells do it and take their damage from the table below.
 *   * Fixate holds the threat list (MoP: an aura this client does not have).
 *   * Tel'vrak changes between two swords and two daggers by the clock and calls his swarm every 25 seconds.
 */

#include "Creature.h"
#include "CreatureScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "ThreatManager.h"
#include "../pandaria_script_helpers.h"
#include "assault_on_zanvess_dc.h"
#include "pandaria_scenario.h"
#include <algorithm>
#include <iterator>
#include <list>

namespace AssaultOnZanvess
{
// 67799 - Rear Admiral Zigg, 68828 - Sky Admiral Rogers, 68831 - Nalley
class npc_azv_crew : public CreatureScript
{
public:
    npc_azv_crew() : CreatureScript("npc_azv_crew") { }

    struct npc_azv_crewAI : public ScriptedAI
    {
        npc_azv_crewAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
            me->setActive(true);            // her delayed lines must run while the group is on the island
        }

        void EnterEvadeMode(EvadeReason /*why*/) override { }
        void UpdateAI(uint32 /*diff*/) override { }
    };

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);

        InstanceScript* instance = creature->GetInstanceScript();
        if (instance && instance->GetData(DATA_READY))
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "We are ready. Take us to the island.", GOSSIP_SENDER_MAIN,
                ActionReady);

        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Take me back.", GOSSIP_SENDER_MAIN, ActionLeave);
        DCPandaria::SendGossipMenuWithQuests(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        CloseGossipMenuFor(player);
        if (action == ActionLeave)
            DCPandaria::LeaveScenario(player);
        else if (action == ActionReady)
            if (InstanceScript* instance = creature->GetInstanceScript())
                instance->SetData(DATA_READY, 0);

        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetAZVAI<npc_azv_crewAI>(creature);
    }

private:
    static uint32 const ActionReady = GOSSIP_ACTION_INFO_DEF + 1;
    static uint32 const ActionLeave = GOSSIP_ACTION_INFO_DEF + 2;
};

// 67275 - Kor'kron Gunship, 68849 - Skyfire Gyrocopter: the instance script flies them
struct npc_azv_gunship : public ScriptedAI
{
    npc_azv_gunship(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
        me->SetCanFly(true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};

enum class Aim : uint8
{
    Victim,
    Random,
    Self,
    WoundedFriend,
    AnyFriend                                   // without the aura of the spell
};

struct Ability
{
    uint32 Entry;
    uint32 Spell;
    Aim Target;
    int32 Damage;                               // 0: what the spell has
    Milliseconds First;
    Milliseconds RepeatMin;
    Milliseconds RepeatMax;
    SpellValueMod DamageValue = SPELLVALUE_BASE_POINT0;             // the effect of the spell that does the damage
};

enum FighterSpells
{
    // MoP's own
    SPELL_STOMP                 = 133859,
    SPELL_HOLY_SMITE            = 134004,
    SPELL_HEAL                  = 134003,
    SPELL_SHADOW_WORD_PAIN      = 134006,
    SPELL_SONIC_SHIELD          = 125001,
    SPELL_GIFT_OF_AMBER         = 125021,
    SPELL_RUSH                  = 134002,

    // Stock spells: their damage is given with the cast
    SPELL_LASH                  = 34644,
    SPELL_HAMSTRING             = 26141,
    SPELL_TRAMPLE               = 40488,
    SPELL_REND                  = 948300,       // 11977, 11918 and 20657 without the scaling with the level
    SPELL_POISON                = 948301,
    SPELL_HEADBUTT              = 80605,
    SPELL_ACID_SPIT             = 948302,
    SPELL_TAIL_LASH             = 45122,
    SPELL_MORTAL_STRIKE         = 13737,
    SPELL_EVISCERATE            = 67709,
    SPELL_AMBER_BOLT            = 20698
};

// A real player of level 230 has about 202,000 health.
Ability const Abilities[] =
{
    { NPC_ZANTHIK_SLAVER,       SPELL_LASH,             Aim::Victim,        9000,  3s, 6s, 9s },
    { NPC_ZANTHIK_SLAVER,       SPELL_HAMSTRING,        Aim::Victim,        3000,  8s, 14s, 18s },
    { NPC_YAUNGOL_BRUTE,        SPELL_TRAMPLE,          Aim::Self,          7000,  5s, 9s, 13s },
    { NPC_YAUNGOL_BRUTE,        SPELL_REND,             Aim::Victim,        1500,  3s, 15s, 18s },
    { NPC_ZANTHIK_DRONE,        SPELL_POISON,           Aim::Victim,        900,   4s, 15s, 20s },
    { NPC_WILD_SCORPID,         SPELL_POISON,           Aim::Victim,        700,   3s, 15s, 20s },
    { NPC_ZANTHIK_BRUTALIZER,   SPELL_STOMP,            Aim::Self,          0,     6s, 11s, 14s },
    { NPC_ZANTHIK_BRUTALIZER,   SPELL_HEADBUTT,         Aim::Victim,        0,     10s, 15s, 20s },
    { NPC_ZANTHIK_GUARDIAN,     SPELL_SONIC_SHIELD,     Aim::Self,          0,     1s, 20s, 24s },
    { NPC_ZANTHIK_GUARDIAN,     SPELL_HOLY_SMITE,       Aim::Victim,        0,     3s, 5s, 8s },
    { NPC_ZANTHIK_GUARDIAN,     SPELL_GIFT_OF_AMBER,    Aim::AnyFriend,     0,     6s, 25s, 30s },
    { NPC_SCORPID_RELOCATOR,    SPELL_ACID_SPIT,        Aim::Random,        9000,  4s, 7s, 10s },
    { NPC_SCORPID_RELOCATOR,    SPELL_TAIL_LASH,        Aim::Victim,        8000,  9s, 14s, 18s,
        SPELLVALUE_BASE_POINT1 },
    { NPC_ZANTHIK_SLASHER,      SPELL_MORTAL_STRIKE,    Aim::Victim,        0,     4s, 9s, 12s },
    { NPC_ZANTHIK_SLASHER,      SPELL_REND,             Aim::Victim,        1500,  7s, 15s, 18s },
    { NPC_ALLIANCE_INFILTRATOR, SPELL_RUSH,             Aim::Self,          0,     100ms, 15s, 20s },
    { NPC_ALLIANCE_INFILTRATOR, SPELL_EVISCERATE,       Aim::Victim,        10000, 4s, 8s, 11s },
    { NPC_HORDE_INFILTRATOR,    SPELL_RUSH,             Aim::Self,          0,     100ms, 15s, 20s },
    { NPC_HORDE_INFILTRATOR,    SPELL_EVISCERATE,       Aim::Victim,        10000, 4s, 8s, 11s },
    { NPC_ALLIANCE_PRIEST,      SPELL_HOLY_SMITE,       Aim::Victim,        0,     1s, 4s, 6s },
    { NPC_ALLIANCE_PRIEST,      SPELL_HEAL,             Aim::WoundedFriend, 0,     5s, 8s, 11s },
    { NPC_ALLIANCE_PRIEST,      SPELL_SHADOW_WORD_PAIN, Aim::Random,        0,     3s, 12s, 16s },
    { NPC_HORDE_PRIEST,         SPELL_HOLY_SMITE,       Aim::Victim,        0,     1s, 4s, 6s },
    { NPC_HORDE_PRIEST,         SPELL_HEAL,             Aim::WoundedFriend, 0,     5s, 8s, 11s },
    { NPC_HORDE_PRIEST,         SPELL_SHADOW_WORD_PAIN, Aim::Random,        0,     3s, 12s, 16s },
    { NPC_ZANTHIK_AMBERMANCER,  SPELL_AMBER_BOLT,       Aim::Random,        9000,  1s, 3s, 5s },
    { NPC_ZANTHIK_AMBERMANCER,  SPELL_SONIC_SHIELD,     Aim::Self,          0,     4s, 20s, 25s },
    { NPC_ZANTHIK_AMBERMANCER,  SPELL_GIFT_OF_AMBER,    Aim::AnyFriend,     0,     6s, 25s, 30s }
};

struct npc_azv_fighter : public ScriptedAI
{
    npc_azv_fighter(Creature* creature) : ScriptedAI(creature), _isScenery(creature->IsImmuneToPC()) { }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        if (!_isScenery)
            return;

        me->SetReactState(REACT_PASSIVE);
        if (me->GetEntry() == NPC_WILD_SCORPID)
            return;

        _show.Schedule(1s, 6s, [this](TaskContext context)
        {
            if (!me->isMoving())
                me->HandleEmoteCommand(me->GetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID) ? EMOTE_ONESHOT_ATTACK1H
                    : EMOTE_ONESHOT_ATTACK_UNARMED);
            context.Repeat(2s, 6s);
        });
    }

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        for (uint32 i = 0; i < std::size(Abilities); ++i)
            if (Abilities[i].Entry == me->GetEntry())
                _events.ScheduleEvent(i + 1, Abilities[i].First, Abilities[i].First + 2s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_isScenery)
        {
            _show.Update(diff);
            return;
        }

        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = _events.ExecuteEvent())
        {
            Use(Abilities[eventId - 1]);
            _events.ScheduleEvent(eventId, Abilities[eventId - 1].RepeatMin, Abilities[eventId - 1].RepeatMax);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    Unit* FindTarget(Ability const& ability)
    {
        switch (ability.Target)
        {
            case Aim::Victim:
                return me->GetVictim();
            case Aim::Random:
            {
                Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 30.0f, true);
                return target ? target : me->GetVictim();
            }
            case Aim::Self:
                return me;
            case Aim::WoundedFriend:
                return DoSelectLowestHpFriendly(30.0f, me->CountPctFromMaxHealth(20));
            case Aim::AnyFriend:
            {
                std::list<Creature*> friends = DoFindFriendlyMissingBuff(20.0f, ability.Spell);
                std::erase_if(friends, [](Creature const* creature) { return !creature->IsInCombat(); });
                return friends.empty() ? nullptr : friends.front();
            }
        }

        return nullptr;
    }

    void Use(Ability const& ability)
    {
        Unit* target = FindTarget(ability);
        if (!target)
            return;

        if (ability.Damage)
            me->CastCustomSpell(ability.Spell, ability.DamageValue, ability.Damage, target);
        else
            DoCast(target, ability.Spell);
    }

    bool const _isScenery;
    EventMap _events;
    TaskScheduler _show;
};

// 67810 - Team Leader Scooter, 68143 - Squad Leader Bosh
struct npc_azv_squad_leader : public BossAI
{
    enum Spells
    {
        SPELL_DEVASTATING_SMASH     = 133820,       // a cone, two seconds to step out of it
        SPELL_FIXATE                = 133843,       // the mark on his target
        SPELL_WHIRLWIND             = 133845
    };

    enum Events
    {
        EVENT_SMASH                 = 1,
        EVENT_FIXATE,
        EVENT_FIXATE_ENDS
    };

    npc_azv_squad_leader(Creature* creature) : BossAI(creature, DATA_SQUAD_LEADER) { }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_SMASH, 6s, 8s);
        events.ScheduleEvent(EVENT_FIXATE, 14s, 17s);
    }

    void Reset() override
    {
        me->GetThreatMgr().ClearFixate();
        BossAI::Reset();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* killer) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::JustDied(killer);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SMASH:
                DoCastVictim(SPELL_DEVASTATING_SMASH);
                events.ScheduleEvent(EVENT_SMASH, 12s, 16s);
                break;
            case EVENT_FIXATE:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                {
                    DoCast(target, SPELL_FIXATE, true);
                    me->GetThreatMgr().FixateTarget(target);
                    DoCastSelf(SPELL_WHIRLWIND);
                    events.ScheduleEvent(EVENT_FIXATE_ENDS, 6s);
                }
                events.ScheduleEvent(EVENT_FIXATE, 22s, 26s);
                break;
            case EVENT_FIXATE_ENDS:
                me->GetThreatMgr().ClearFixate();
                break;
            default:
                break;
        }
    }
};

// 67879 - Commander Tel'vrak
struct npc_azv_commander_telvrak : public BossAI
{
    enum Texts
    {
        SAY_AGGRO                   = 0
    };

    enum Spells
    {
        SPELL_BLADEMASTER           = 133969,       // two swords: harder, slower on his feet
        SPELL_SWIFTNESS             = 133970,       // two daggers: faster
        SPELL_FLURRY                = 133964,       // and faster still while he has them
        SPELL_CLEAVE                = 40504
    };

    enum Items
    {
        ITEM_SWORD                  = 84769,        // what his slashers carry
        ITEM_SWORD_OFFHAND          = 84767,
        ITEM_DAGGER                 = 85947
    };

    enum Events
    {
        EVENT_CHANGE_WEAPONS        = 1,
        EVENT_SWARM,
        EVENT_FLURRY,
        EVENT_CLEAVE,
        EVENT_MORTAL_STRIKE
    };

    npc_azv_commander_telvrak(Creature* creature) : BossAI(creature, DATA_COMMANDER)
    {
        // The instance script lets him go when his turn has come.
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_CHANGE_WEAPONS, 1s);
        events.ScheduleEvent(EVENT_SWARM, 8s);
    }

    void Reset() override
    {
        BossAI::Reset();
        _hasSwords = false;
        me->RemoveAurasDueToSpell(SPELL_BLADEMASTER);
        me->RemoveAurasDueToSpell(SPELL_SWIFTNESS);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* killer) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::JustDied(killer);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CHANGE_WEAPONS:
                ChangeWeapons();
                events.ScheduleEvent(EVENT_CHANGE_WEAPONS, 12s);
                break;
            case EVENT_SWARM:
                CallSwarm();
                events.ScheduleEvent(EVENT_SWARM, 22s);
                break;
            case EVENT_FLURRY:
                DoCastSelf(SPELL_FLURRY, true);
                events.ScheduleEvent(EVENT_FLURRY, 2s);
                break;
            case EVENT_CLEAVE:
                DoCastVictim(SPELL_CLEAVE);
                events.ScheduleEvent(EVENT_CLEAVE, 5s, 7s);
                break;
            case EVENT_MORTAL_STRIKE:
                DoCastVictim(SPELL_MORTAL_STRIKE);
                events.ScheduleEvent(EVENT_MORTAL_STRIKE, 8s);
                break;
            default:
                break;
        }
    }

private:
    void ChangeWeapons()
    {
        _hasSwords = !_hasSwords;
        me->RemoveAurasDueToSpell(_hasSwords ? SPELL_SWIFTNESS : SPELL_BLADEMASTER);
        DoCastSelf(_hasSwords ? SPELL_BLADEMASTER : SPELL_SWIFTNESS, true);
        SetEquipmentSlots(false, _hasSwords ? ITEM_SWORD : ITEM_DAGGER, _hasSwords ? ITEM_SWORD_OFFHAND : ITEM_DAGGER);

        events.CancelEvent(EVENT_FLURRY);
        events.CancelEvent(EVENT_CLEAVE);
        events.CancelEvent(EVENT_MORTAL_STRIKE);
        if (_hasSwords)
        {
            events.ScheduleEvent(EVENT_CLEAVE, 3s);
            events.ScheduleEvent(EVENT_MORTAL_STRIKE, 5s);
        }
        else
            events.ScheduleEvent(EVENT_FLURRY, 2s);
    }

    void CallSwarm()
    {
        uint32 const players = me->GetMap()->GetPlayersCountExceptGMs();
        for (uint32 i = 0; i < std::clamp<uint32>(players, 1, 3) * 2; ++i)
            me->SummonCreature(NPC_ZANTHIK_SWARMER, SwarmFrom[i % std::size(SwarmFrom)],
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS);
    }

    static inline Position const SwarmFrom[] =
    {
        { -1211.6f, 4584.1f, 122.5f, 3.2f },
        { -1242.1f, 4533.9f, 125.7f, 1.9f }
    };

    bool _hasSwords = false;
};
}

void AddSC_assault_on_zanvess()
{
    using namespace AssaultOnZanvess;

    new npc_azv_crew();
    RegisterAZVCreatureAI(npc_azv_gunship);
    RegisterAZVCreatureAI(npc_azv_fighter);
    RegisterAZVCreatureAI(npc_azv_squad_leader);
    RegisterAZVCreatureAI(npc_azv_commander_telvrak);
}
