/*
 * Dagger in the Dark (map 1095): Vol'jin, the saurok of the cave and Rak'gor Bloodrazor.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/DaggerInTheDark/dagger_in_the_dark.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_did_voljin                     creature 67414
 *   npc_did_companion                  creatures 67782 (Grizzle Gearslip) and 67706 (The Spring Saurok-Slayer)
 *   npc_did_healing_ward               creature 67415
 *   npc_did_darkhatched                creatures 67255 to 67259 (the guards) and 67832 (Corrupted Darkhatched Slayer)
 *   npc_did_sorcerer                   creature 67748
 *   npc_did_lizard_lord                creature 67263
 *   npc_did_broodmaster                creature 67264 (Broodmaster Noshi)
 *   npc_did_stalactite                 creature 67755
 *   npc_did_rakgor                     creature 67266
 *
 * DC deltas vs LoA:
 *   * Vol'jin cannot be hurt. He strikes what the group fights and puts healing wards beside the wounded.
 *   * The boat shoots by itself. In MoP a player sits at its gun.
 *   * The Broodmaster goes to the middle of her nest for Death Nova, and Vol'jin's Big Bad Voodoo stands there: whoever
 *     fights her with a blade is inside already. Outside it takes less than half of a player's health (MoP: all).
 *   * A stalactite that strikes the Broodmaster makes her take more damage for ten seconds.
 */

#include "CombatManager.h"
#include "Creature.h"
#include "CreatureScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellInfo.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "dagger_in_the_dark_dc.h"
#include "pandaria_scenario.h"
#include <list>
#include <utility>
#include <vector>

namespace DaggerInTheDark
{
// Somebody who fights a player near: what the friends of the group shoot at
Unit* FindEnemy(Creature* friendOfPlayers, float range, float minRange = 0.0f)
{
    Unit* nearest = nullptr;
    for (auto const& ref : friendOfPlayers->GetMap()->GetPlayers())
    {
        Player* player = ref.GetSource();
        if (!player || !player->IsAlive() || !friendOfPlayers->IsWithinDistInMap(player, range))
            continue;

        for (auto const& [guid, combat] : player->GetCombatManager().GetPvECombatRefs())
        {
            Unit* enemy = combat->GetOther(player);
            if (enemy && enemy->IsAlive() && enemy->IsCreature() && friendOfPlayers->IsValidAttackTarget(enemy)
                && friendOfPlayers->IsWithinDistInMap(enemy, range) && friendOfPlayers->IsWithinLOSInMap(enemy)
                && (!minRange || !friendOfPlayers->IsWithinCombatRange(enemy, minRange))
                && (!nearest || friendOfPlayers->GetExactDistSq(enemy) < friendOfPlayers->GetExactDistSq(nearest)))
                nearest = enemy;
        }
    }

    return nearest;
}

// 67414 - Vol'jin
class npc_did_voljin : public CreatureScript
{
public:
    npc_did_voljin() : CreatureScript("npc_did_voljin") { }

    struct npc_did_voljinAI : public ScriptedAI
    {
        enum Spells
        {
            SPELL_LIGHTNING_BOLT        = 133542,
            SPELL_BIG_BAD_VOODOO        = 133892
        };

        enum Texts
        {
            SAY_HEAL_YOURSELF           = 7
        };

        enum Points
        {
            POINT_DOME                  = 100
        };

        npc_did_voljinAI(Creature* creature) : ScriptedAI(creature), _isAtDome(false)
        {
            me->SetReactState(REACT_PASSIVE);
            me->setActive(true);
            _help.Schedule(3s, [this](TaskContext context)
            {
                StrikeEnemy();
                context.Repeat(3s);
            }).Schedule(5s, [this](TaskContext context)
            {
                context.Repeat(PlaceWard() ? 20s : 3s);
            });
        }

        void DoAction(int32 action) override
        {
            _dome.CancelAll();
            if (action == ACTION_DOME)
            {
                _isAtDome = true;
                me->InterruptNonMeleeSpells(false);
                me->SetWalk(false);
                me->GetMotionMaster()->MovePoint(POINT_DOME, DomePlace);
                _dome.Schedule(5s, [this](TaskContext const& /*context*/) { RaiseDome(); });    // he hangs somewhere
            }
            else if (action == ACTION_DOME_END)
            {
                _isAtDome = false;
                me->RemoveAurasDueToSpell(SPELL_BIG_BAD_VOODOO);
            }
        }

        void MovementInform(uint32 type, uint32 id) override
        {
            if (type == POINT_MOTION_TYPE && id == POINT_DOME && _isAtDome)
                RaiseDome();
        }

        void EnterEvadeMode(EvadeReason /*why*/) override { }

        void UpdateAI(uint32 diff) override
        {
            _dome.Update(diff);
            _help.Update(diff);
        }

    private:
        void RaiseDome()
        {
            if (me->HasAura(SPELL_BIG_BAD_VOODOO))
                return;

            if (me->GetExactDist(&DomePlace) > 3.0f)
                me->NearTeleportTo(DomePlace.GetPositionX(), DomePlace.GetPositionY(), DomePlace.GetPositionZ(),
                    DomePlace.GetOrientation());

            DoCastSelf(SPELL_BIG_BAD_VOODOO, true);
        }

        // A cast would stop him on his way.
        bool CanHelp() const
        {
            return !_isAtDome && !me->isMoving() && !me->IsMounted() && me->getStandState() == UNIT_STAND_STATE_STAND;
        }

        void StrikeEnemy()
        {
            if (!CanHelp() || me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (Unit* enemy = FindEnemy(me, 40.0f))
            {
                me->SetFacingToObject(enemy);
                DoCast(enemy, SPELL_LIGHTNING_BOLT);
            }
        }

        bool PlaceWard()
        {
            if (!CanHelp())
                return false;

            Player* wounded = nullptr;
            for (auto const& ref : me->GetMap()->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->IsAlive() && player->GetHealthPct() < 60.0f && me->IsWithinDistInMap(player, 40.0f)
                        && (!wounded || player->GetHealthPct() < wounded->GetHealthPct()))
                        wounded = player;

            if (!wounded)
                return false;

            me->SummonCreature(NPC_HEALING_WARD, *wounded, TEMPSUMMON_TIMED_DESPAWN, 15 * IN_MILLISECONDS);
            if (roll_chance_i(35))
                DCPandaria::SayIfText(me, SAY_HEAL_YOURSELF);
            return true;
        }

        static inline Position const DomePlace = { 1588.8f, 3.62f, 479.9f, 1.4f };

        TaskScheduler _help;
        TaskScheduler _dome;
        bool _isAtDome;
    };

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);

        InstanceScript* instance = creature->GetInstanceScript();
        if (instance && instance->GetData(DATA_READY))
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "We are ready, Vol'jin.", GOSSIP_SENDER_MAIN, ActionReady);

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
        return GetDIDAI<npc_did_voljinAI>(creature);
    }

private:
    static uint32 const ActionReady = GOSSIP_ACTION_INFO_DEF + 1;
    static uint32 const ActionLeave = GOSSIP_ACTION_INFO_DEF + 2;
};

// 67782 - Grizzle Gearslip, 67706 - his boat. The instance moves them.
struct npc_did_companion : public ScriptedAI
{
    static constexpr uint32 SPELL_HOMING_ROCKET = 57922;        // a stock spell, its damage is given with the cast
    static constexpr int32 RocketDamage = 14000;

    npc_did_companion(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->setActive(true);
        if (me->GetEntry() != NPC_BOAT)
            return;

        me->SetDisableGravity(true);
        _gun.Schedule(3s, [this](TaskContext context)
        {
            if (Unit* enemy = FindEnemy(me, 45.0f, 10.0f))      // the rocket needs ten yards
                me->CastCustomSpell(SPELL_HOMING_ROCKET, SPELLVALUE_BASE_POINT0, RocketDamage, enemy, true);
            context.Repeat(2500ms);
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _gun.Update(diff);
    }

private:
    TaskScheduler _gun;
};

// 67415 - Healing Ward
struct npc_did_healing_ward : public ScriptedAI
{
    static constexpr uint32 SPELL_HEALING_WARD = 133005;

    npc_did_healing_ward(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_HEALING_WARD, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};

// What every saurok here does: one event after the other, then a swing
struct SaurokAI : public ScriptedAI
{
    SaurokAI(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = _events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    virtual void ExecuteEvent(uint32 eventId) = 0;

    // Not the one it is fighting, if there is anybody else
    Unit* SomebodyElse(float range)
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, range, true, false);
        return target ? target : me->GetVictim();
    }

    EventMap _events;
};

struct npc_did_darkhatched : public SaurokAI
{
    enum Spells
    {
        SPELL_THROW_SPEAR           = 132644,       // the Flesh-hunter
        SPELL_WRATH                 = 132646,       // the Oracle
        SPELL_ENTANGLING_ROOTS      = 132743,
        SPELL_SHADOWSTEP            = 132647,       // the Skulker
        SPELL_CRIPPLING_POISON      = 132748,
        SPELL_CHAIN_HEAL            = 132652,       // the Shaman
        SPELL_LIGHTNING_BOLT        = 132752,
        SPELL_WHIRLWIND             = 132757,       // the Skinflayer
        SPELL_STRIKE                = 133707        // the Slayer
    };

    enum Events
    {
        EVENT_THROW_SPEAR           = 1,
        EVENT_WRATH,
        EVENT_ROOTS,
        EVENT_SHADOWSTEP,
        EVENT_CHAIN_HEAL,
        EVENT_LIGHTNING_BOLT,
        EVENT_WHIRLWIND,
        EVENT_STRIKE
    };

    npc_did_darkhatched(Creature* creature) : SaurokAI(creature) { }

    void Reset() override
    {
        SaurokAI::Reset();
        if (me->GetEntry() == NPC_SKULKER)
            DoCastSelf(SPELL_CRIPPLING_POISON, true);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        switch (me->GetEntry())
        {
            case NPC_SHAMAN:
                _events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 1s, 3s);
                _events.ScheduleEvent(EVENT_CHAIN_HEAL, 6s);
                break;
            case NPC_ORACLE:
                _events.ScheduleEvent(EVENT_WRATH, 1s, 3s);
                _events.ScheduleEvent(EVENT_ROOTS, 5s, 9s);
                break;
            case NPC_SKULKER:
                _events.ScheduleEvent(EVENT_SHADOWSTEP, 3s, 7s);
                break;
            case NPC_SKINFLAYER:
                _events.ScheduleEvent(EVENT_WHIRLWIND, 4s, 8s);
                break;
            case NPC_FLESH_HUNTER:
                _events.ScheduleEvent(EVENT_THROW_SPEAR, 2s, 5s);
                break;
            case NPC_SLAYER:
                _events.ScheduleEvent(EVENT_STRIKE, 4s, 7s);
                break;
            default:
                break;
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_THROW_SPEAR:
                DoCast(SomebodyElse(20.0f), SPELL_THROW_SPEAR);
                _events.ScheduleEvent(EVENT_THROW_SPEAR, 7s, 10s);
                break;
            case EVENT_WRATH:
                DoCastVictim(SPELL_WRATH);
                _events.ScheduleEvent(EVENT_WRATH, 5s, 7s);
                break;
            case EVENT_ROOTS:
                DoCast(SomebodyElse(30.0f), SPELL_ENTANGLING_ROOTS);
                _events.ScheduleEvent(EVENT_ROOTS, 15s, 20s);
                break;
            case EVENT_SHADOWSTEP:
                DoCast(SomebodyElse(25.0f), SPELL_SHADOWSTEP);
                _events.ScheduleEvent(EVENT_SHADOWSTEP, 9s, 13s);
                break;
            case EVENT_CHAIN_HEAL:
                if (Unit* wounded = DoSelectLowestHpFriendly(30.0f, me->GetMaxHealth() / 3))
                    DoCast(wounded, SPELL_CHAIN_HEAL);
                _events.ScheduleEvent(EVENT_CHAIN_HEAL, 9s, 12s);
                break;
            case EVENT_LIGHTNING_BOLT:
                DoCastVictim(SPELL_LIGHTNING_BOLT);
                _events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 5s, 7s);
                break;
            case EVENT_WHIRLWIND:
                DoCastSelf(SPELL_WHIRLWIND);
                _events.ScheduleEvent(EVENT_WHIRLWIND, 14s, 18s);
                break;
            case EVENT_STRIKE:
                DoCastVictim(SPELL_STRIKE);
                _events.ScheduleEvent(EVENT_STRIKE, 11s, 14s);
                break;
            default:
                break;
        }
    }
};

// 67748 - Darkhatched Sorcerer: holds the boat. The instance says when.
struct npc_did_sorcerer : public SaurokAI
{
    static constexpr uint32 SPELL_STASIS = 133548;
    static constexpr uint32 SPELL_WRATH = 132646;
    static constexpr uint8 SAY_STASIS = 0;
    static constexpr uint32 EVENT_WRATH = 1;

    npc_did_sorcerer(Creature* creature) : SaurokAI(creature), _hasSaid(false) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_WRATH, 1s, 3s);
    }

    void DoAction(int32 action) override
    {
        InstanceScript* instance = me->GetInstanceScript();
        Creature* boat = instance ? instance->GetCreature(DATA_BOAT) : nullptr;
        if (action != ACTION_STASIS || !boat || me->HasUnitState(UNIT_STATE_CASTING | UNIT_STATE_LOST_CONTROL))
            return;

        if (!_hasSaid)
            DCPandaria::SayIfText(me, SAY_STASIS);

        _hasSaid = true;
        me->StopMoving();
        me->SetFacingToObject(boat);
        DoCast(boat, SPELL_STASIS, true);
    }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        DoCastVictim(SPELL_WRATH);
        _events.ScheduleEvent(EVENT_WRATH, 5s, 7s);
    }

private:
    bool _hasSaid;
};

// 67263 - Darkhatched Lizard-Lord
struct npc_did_lizard_lord : public BossAI
{
    enum Texts
    {
        EMOTE_CALLS_FOR_HELP        = 0,
        EMOTE_WATER_JETS            = 1
    };

    static constexpr uint32 SPELL_WATER_JETS = 133121;
    static constexpr uint32 EVENT_WATER_JETS = 1;
    static constexpr float JetsRange = 20.0f;

    npc_did_lizard_lord(Creature* creature) : BossAI(creature, DATA_LIZARD_LORD) { }

    void Reset() override
    {
        BossAI::Reset();
        ScheduleHealthCheckEvent(65, [this] { CallForHelp(); });
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_WATER_JETS, 5s, 7s);
    }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        DCPandaria::SayIfText(me, EMOTE_WATER_JETS);
        DoCastVictim(SPELL_WATER_JETS);
        events.ScheduleEvent(EVENT_WATER_JETS, 12s, 15s);
    }

    // The jets do not spare his own guards.
    void OnSpellCast(SpellInfo const* spell) override
    {
        BossAI::OnSpellCast(spell);
        if (spell->Id != SPELL_WATER_JETS)
            return;

        for (ObjectGuid const& guid : summons)
            if (Creature* guard = ObjectAccessor::GetCreature(*me, guid))
                if (guard->IsAlive() && me->IsWithinDistInMap(guard, JetsRange)
                    && me->HasInArc(float(M_PI) / 2.0f, guard))
                    Unit::DealDamage(me, guard, guard->CountPctFromMaxHealth(60));
    }

private:
    void CallForHelp()
    {
        DCPandaria::SayIfText(me, EMOTE_CALLS_FOR_HELP);
        for (auto const& [entry, from] : Guards)
            if (Creature* guard = me->SummonCreature(entry, from, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                30 * IN_MILLISECONDS))
            {
                guard->SetHomePosition(me->GetHomePosition());
                DoZoneInCombat(guard);
            }
    }

    struct Guard
    {
        uint32 Entry;
        Position From;
    };

    static inline Guard const Guards[] =
    {
        { NPC_ORACLE,       { 1224.71f, -139.91f, 478.9f, 2.98f } },
        { NPC_SKINFLAYER,   { 1222.93f, -122.58f, 477.3f, 2.56f } },
        { NPC_FLESH_HUNTER, { 1202.13f, -77.83f, 478.3f, 4.03f  } }
    };
};

// 67264 - Broodmaster Noshi
struct npc_did_broodmaster : public BossAI
{
    enum Spells
    {
        SPELL_SWING                 = 133754,
        SPELL_DEATH_NOVA            = 133804
    };

    enum Events
    {
        EVENT_HATCH                 = 1,
        EVENT_STALACTITES,
        EVENT_NOVA,
        EVENT_NOVA_END
    };

    enum Points
    {
        POINT_MIDDLE                = 1
    };

    npc_did_broodmaster(Creature* creature) : BossAI(creature, DATA_BROODMASTER), _isNova(false)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
    }

    void Reset() override
    {
        BossAI::Reset();
        _novaWaits = false;
        EndNova();
        DoCastSelf(SPELL_SWING, true);
        ScheduleHealthCheckEvent({ 65, 30 }, [this] { BeginNova(); });
    }

    // Vol'jin and the group are here.
    void DoAction(int32 action) override
    {
        if (action != ACTION_BEGIN)
            return;

        me->SetImmuneToAll(false);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_HATCH, 10s);
        events.ScheduleEvent(EVENT_STALACTITES, 6s);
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
        EndNova();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::JustDied(killer);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_MIDDLE && _isNova)
            events.RescheduleEvent(EVENT_NOVA, 500ms);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_HATCH:
                if (!_isNova)
                    HatchEggs();
                events.ScheduleEvent(EVENT_HATCH, 20s, 24s);
                break;
            case EVENT_STALACTITES:
                if (!_isNova)
                    BringDownRoof();
                events.ScheduleEvent(EVENT_STALACTITES, 13s, 16s);
                break;
            case EVENT_NOVA:
                DoCastSelf(SPELL_DEATH_NOVA);
                events.ScheduleEvent(EVENT_NOVA_END, 1s);       // runs when the cast is over
                break;
            case EVENT_NOVA_END:
                EndNova();
                if (std::exchange(_novaWaits, false))
                    BeginNova();
                break;
            default:
                break;
        }
    }

private:
    void BeginNova()
    {
        if (_isNova)
        {
            _novaWaits = true;
            return;
        }

        _isNova = true;
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->MovePoint(POINT_MIDDLE, me->GetHomePosition());
        events.ScheduleEvent(EVENT_NOVA, 6s);                   // she hangs somewhere
        instance->SetData(DATA_DOME, 1);
    }

    void EndNova()
    {
        if (!_isNova)
            return;

        _isNova = false;
        me->SetReactState(REACT_AGGRESSIVE);
        instance->SetData(DATA_DOME, 0);
    }

    // The young come out of the eggs that lie nearest to one of the players.
    void HatchEggs()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true);
        if (!target)
            return;

        std::list<Creature*> eggs;
        me->GetCreatureListWithEntryInGrid(eggs, NPC_MATURE_EGG, 70.0f);
        eggs.sort([target](Creature const* a, Creature const* b)
            { return target->GetExactDistSq(a) < target->GetExactDistSq(b); });

        uint32 hatched = 0;
        for (Creature* egg : eggs)
        {
            if (hatched++ == EggsAtOnce)
                break;

            if (Creature* swarmling = me->SummonCreature(NPC_SWARMLING, *egg, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                10 * IN_MILLISECONDS))
                DoZoneInCombat(swarmling);
        }
    }

    void BringDownRoof()
    {
        instance->SetData(DATA_ROOF_FALLS, 1);

        std::vector<Position> places;
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player const* player = ref.GetSource())
                if (player->IsAlive() && !player->IsGameMaster() && me->IsWithinDistInMap(player, 60.0f))
                    places.push_back(player->GetPosition());

        Acore::Containers::RandomResize(places, StalactitesAtOnce);
        for (Position const& place : places)
            me->SummonCreature(NPC_STALACTITE, place, TEMPSUMMON_TIMED_DESPAWN, 7 * IN_MILLISECONDS);
    }

    static constexpr uint32 EggsAtOnce = 4;
    static constexpr uint32 StalactitesAtOnce = 3;

    bool _isNova;
    bool _novaWaits = false;                // fell below the next mark during a nova
};

// 67755 - Stalactite: the mark on the ground, then the stone
struct npc_did_stalactite : public ScriptedAI
{
    enum Spells
    {
        SPELL_WARNING               = 133360,
        SPELL_IMPACT                = 133387,
        SPELL_IMPACT_BROODMASTER    = 133388
    };

    npc_did_stalactite(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        _fall.Schedule(100ms, [this](TaskContext const& /*context*/)
        {
            DoCastSelf(SPELL_WARNING, true);
        }).Schedule(3500ms, [this](TaskContext const& /*context*/)
        {
            me->RemoveAurasDueToSpell(SPELL_WARNING);
            DoCastSelf(SPELL_IMPACT, true);
            InstanceScript* instance = me->GetInstanceScript();
            Creature* broodmaster = instance ? instance->GetCreature(DATA_BROODMASTER) : nullptr;
            if (broodmaster && broodmaster->IsAlive() && me->GetExactDist2d(broodmaster) < ImpactRange)
                DoCast(broodmaster, SPELL_IMPACT_BROODMASTER, true);
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _fall.Update(diff);
    }

private:
    static constexpr float ImpactRange = 6.0f;

    TaskScheduler _fall;
};

// 67266 - Rak'gor Bloodrazor. A friend until the instance tells him to begin.
struct npc_did_rakgor : public BossAI
{
    enum Texts
    {
        SAY_ANNIHILATE              = 6,
        SAY_STRENGTH                = 7,
        SAY_LOYALTIES               = 8,
        SAY_DIE                     = 9,
        SAY_OBEDIENCE               = 10,
        SAY_BETRAYAL                = 11,
        SAY_DEATH                   = 12
    };

    enum Spells
    {
        SPELL_GAS_BOMB              = 132992,
        SPELL_CHEAP_SHOT            = 133002,
        SPELL_WHIRLWIND             = 132757
    };

    enum Events
    {
        EVENT_GAS_BOMB              = 1,
        EVENT_CHEAP_SHOT,
        EVENT_WHIRLWIND
    };

    npc_did_rakgor(Creature* creature) : BossAI(creature, DATA_RAKGOR)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->setActive(true);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_BEGIN)
            return;

        me->SetFaction(FACTION_MONSTER);
        me->SetImmuneToAll(false);
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetHomePosition(me->GetPosition());
        DCPandaria::SayIfText(me, SAY_ANNIHILATE);
        DoZoneInCombat();
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_GAS_BOMB, 5s);
        events.ScheduleEvent(EVENT_CHEAP_SHOT, 17s);
        events.ScheduleEvent(EVENT_WHIRLWIND, 10s);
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

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, roll_chance_i(50) ? SAY_OBEDIENCE : SAY_BETRAYAL);
    }

    void JustDied(Unit* killer) override
    {
        DCPandaria::SayIfText(me, SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::JustDied(killer);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_GAS_BOMB:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                    DoCast(target, SPELL_GAS_BOMB);
                events.ScheduleEvent(EVENT_GAS_BOMB, 13s, 16s);
                break;
            case EVENT_CHEAP_SHOT:
                if (roll_chance_i(50))
                    DCPandaria::SayIfText(me, roll_chance_i(50) ? SAY_LOYALTIES : SAY_DIE);
                DoCastVictim(SPELL_CHEAP_SHOT);
                events.ScheduleEvent(EVENT_CHEAP_SHOT, 20s, 25s);
                break;
            case EVENT_WHIRLWIND:
                DCPandaria::SayIfText(me, SAY_STRENGTH);
                DoCastSelf(SPELL_WHIRLWIND);
                events.ScheduleEvent(EVENT_WHIRLWIND, 19s, 23s);
                break;
            default:
                break;
        }
    }
};
}

void AddSC_dagger_in_the_dark()
{
    using namespace DaggerInTheDark;

    new npc_did_voljin();
    RegisterDIDCreatureAI(npc_did_companion);
    RegisterDIDCreatureAI(npc_did_healing_ward);
    RegisterDIDCreatureAI(npc_did_darkhatched);
    RegisterDIDCreatureAI(npc_did_sorcerer);
    RegisterDIDCreatureAI(npc_did_lizard_lord);
    RegisterDIDCreatureAI(npc_did_broodmaster);
    RegisterDIDCreatureAI(npc_did_stalactite);
    RegisterDIDCreatureAI(npc_did_rakgor);
}
