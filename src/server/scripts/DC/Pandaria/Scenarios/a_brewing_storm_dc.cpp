/*
 * A Brewing Storm (map 1005): Blanche, her kegs and the sauroks.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/BrewingStorm/brewing_storm.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_bst_brewmaster_blanche         creature 58740
 *   npc_bst_brewkeg                    creature 58916
 *   npc_bst_viletongue_saurok          creatures 58737 (Raider) and 58738 (Skirmisher)
 *   npc_bst_viletongue_decimator       creature 71353
 *   npc_bst_wind_slash                 creature 66962
 *   npc_bst_borokhula                  creature 58739
 *
 * DC deltas vs LoA:
 *   * The course of the scenario is in the instance script (LoA: in Blanche's AI and in the marks the sauroks climb
 *     from).
 *   * A keg can be clicked only while it burns.
 *   * Skirmishers poison once below half of their health, raiders throw torches (LoA: both do both).
 *   * Boomer Brew Strike: Blanche throws it, a stunned saurok is dead three seconds later (MoP: a button of the
 *     players).
 */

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
#include "../pandaria_script_helpers.h"
#include "a_brewing_storm_dc.h"
#include "pandaria_scenario.h"

namespace ABrewingStorm
{
Player* GetNearestLivingPlayer(Creature const* creature)
{
    Player* nearest = nullptr;
    for (auto const& ref : creature->GetMap()->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && !player->IsGameMaster()
                && (!nearest || creature->GetExactDist2dSq(player) < creature->GetExactDist2dSq(nearest)))
                nearest = player;

    return nearest;
}

// 58740 - Brewmaster Blanche
class npc_bst_brewmaster_blanche : public CreatureScript
{
public:
    npc_bst_brewmaster_blanche() : CreatureScript("npc_bst_brewmaster_blanche") { }

    // She takes no part in the fights and cannot be hurt.
    struct npc_bst_brewmaster_blancheAI : public ScriptedAI
    {
        npc_bst_brewmaster_blancheAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetWalk(false);
            me->setActive(true);
        }

        void MovementInform(uint32 type, uint32 id) override
        {
            if (type != POINT_MOTION_TYPE)
                return;

            if (InstanceScript* instance = me->GetInstanceScript())
                instance->SetData(DATA_BLANCHE_ARRIVED, id);
        }

        void EnterEvadeMode(EvadeReason /*why*/) override { }

        void UpdateAI(uint32 /*diff*/) override { }
    };

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);

        InstanceScript* instance = creature->GetInstanceScript();
        switch (instance ? instance->GetData(DATA_READY) : 0)
        {
            case STAGE_BREW + 1:
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Let's get this lightning party started, Blanche.",
                    GOSSIP_SENDER_MAIN, ActionReady);
                break;
            case STAGE_ROAD + 1:
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Let's go!", GOSSIP_SENDER_MAIN, ActionReady);
                break;
            case STAGE_REFUGE + 1:
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Let's save Thunderpaw!", GOSSIP_SENDER_MAIN, ActionReady);
                break;
            default:
                break;
        }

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
        return GetBSTAI<npc_bst_brewmaster_blancheAI>(creature);
    }

private:
    static uint32 const ActionReady = GOSSIP_ACTION_INFO_DEF + 1;
    static uint32 const ActionLeave = GOSSIP_ACTION_INFO_DEF + 2;
};

// 58916 - Brewkeg
struct npc_bst_brewkeg : public ScriptedAI
{
    npc_bst_brewkeg(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_ON_FIRE)
        {
            me->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
            return;
        }

        if (spell->Id != SPELL_EXTINGUISHING || !me->HasNpcFlag(UNIT_NPC_FLAG_SPELLCLICK))
            return;

        FireIsOut();
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_KEG_PUT_OUT, 1);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 /*diff*/) override
    {
        // The fire goes out by itself after a while.
        if (me->HasNpcFlag(UNIT_NPC_FLAG_SPELLCLICK) && !me->HasAura(SPELL_ON_FIRE))
            FireIsOut();
    }

private:
    void FireIsOut()
    {
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        me->RemoveAurasDueToSpell(SPELL_ON_FIRE);
    }
};

// Jumps in from a cliff or a roof and attacks.
struct SaurokAI : public ScriptedAI
{
    SaurokAI(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->setActive(true);
    }

    void DoAction(int32 action) override
    {
        // If he does not land
        if (action == ACTION_JUMPED_IN)
            _always.Schedule(6s, [this](TaskContext const& /*context*/) { BeginFight(); });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_LANDED)
            BeginFight();
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_BOOMER_BREW_STRIKE)
            _always.Schedule(3s, [this](TaskContext const& /*context*/) { me->KillSelf(false); });
    }

    void Reset() override
    {
        _events.Reset();
    }

    void UpdateAI(uint32 diff) override
    {
        _always.Update(diff);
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

    EventMap _events;

private:
    void BeginFight()
    {
        if (_fightBegun)
            return;

        _fightBegun = true;
        me->SetHomePosition(*me);
        me->SetImmuneToAll(false);
        me->SetReactState(REACT_AGGRESSIVE);
        _always.Schedule(100ms, [this](TaskContext context)
        {
            if (!me->IsInCombat() && !me->IsInEvadeMode())
                if (Player* player = GetNearestLivingPlayer(me))
                    AttackStart(player);
            context.Repeat(4s);
        });
    }

    TaskScheduler _always;                      // runs outside the fight as well
    bool _fightBegun = false;
};

// 58737 - Viletongue Raider, 58738 - Viletongue Skirmisher
struct npc_bst_viletongue_saurok : public SaurokAI
{
    enum Spells
    {
        SPELL_LEAPING_CLEAVE        = 132247,
        SPELL_TORCH_TOSS            = 141771,
        SPELL_VILETONGUE_STING      = 127280
    };

    enum Events
    {
        EVENT_LEAP                  = 1,
        EVENT_TORCH_TOSS,
        EVENT_STING
    };

    npc_bst_viletongue_saurok(Creature* creature) : SaurokAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_LEAP, 500ms, 2s);
        if (me->GetEntry() == NPC_RAIDER)
            _events.ScheduleEvent(EVENT_TORCH_TOSS, 5s, 15s);
        else
            _events.ScheduleEvent(EVENT_STING, 2s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_LEAP:
                if (Unit* victim = me->GetVictim())
                    if (!me->IsWithinMeleeRange(victim) && me->IsWithinDist(victim, 20.0f))
                        DoCast(victim, SPELL_LEAPING_CLEAVE);
                break;
            case EVENT_TORCH_TOSS:
                DoCastVictim(SPELL_TORCH_TOSS);
                _events.ScheduleEvent(EVENT_TORCH_TOSS, 12s, 20s);
                break;
            case EVENT_STING:
                if (HealthBelowPct(50))
                    DoCastVictim(SPELL_VILETONGUE_STING);
                else
                    _events.ScheduleEvent(EVENT_STING, 1s);
                break;
            default:
                break;
        }
    }
};

// 71353 - Viletongue Decimator
struct npc_bst_viletongue_decimator : public SaurokAI
{
    enum Spells
    {
        SPELL_TORCH_TOSS            = 141771,
        SPELL_WIND_SLASH            = 131594
    };

    enum Events
    {
        EVENT_TORCH_TOSS            = 1,
        EVENT_WIND_SLASH
    };

    npc_bst_viletongue_decimator(Creature* creature) : SaurokAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_TORCH_TOSS, 7s, 10s);
        _events.ScheduleEvent(EVENT_WIND_SLASH, 5s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_TORCH_TOSS:
            {
                // Somebody else than the one he is fighting, that one if there is nobody else
                Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 30.0f, true, false);
                DoCast(target ? target : me->GetVictim(), SPELL_TORCH_TOSS);
                _events.ScheduleEvent(EVENT_TORCH_TOSS, 7s, 10s);
                break;
            }
            case EVENT_WIND_SLASH:
                DoCastSelf(SPELL_WIND_SLASH);
                _events.ScheduleEvent(EVENT_WIND_SLASH, 12500ms);
                break;
            default:
                break;
        }
    }
};

// 66962 - Wind Slash: a whirl that wanders about until the spell that has called it ends
struct npc_bst_wind_slash : public ScriptedAI
{
    enum Spells
    {
        SPELL_WIND_SLASH_AURA       = 131596
    };

    npc_bst_wind_slash(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_WIND_SLASH_AURA, true);
        me->GetMotionMaster()->MoveRandom(3.5f);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 58739 - Borokhula the Destroyer
struct npc_bst_borokhula : public BossAI
{
    enum Spells
    {
        SPELL_SWAMP_SMASH           = 115013,
        SPELL_EARTH_SHATTERING      = 122142
    };

    enum Events
    {
        EVENT_SWAMP_SMASH           = 1,
        EVENT_EARTH_SHATTERING
    };

    npc_bst_borokhula(Creature* creature) : BossAI(creature, DATA_BOROKHULA)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->setActive(true);
    }

    void DoAction(int32 action) override
    {
        // If he does not land
        if (action == ACTION_JUMPED_IN)
            _always.Schedule(6s, [this](TaskContext const& /*context*/) { BeginFight(); });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_LANDED)
            BeginFight();
    }

    void ScheduleTasks() override
    {
        ScheduleHealthCheckEvent(70, [this] { instance->SetData(DATA_BOROKHULA_LOW, 1); });
        events.ScheduleEvent(EVENT_SWAMP_SMASH, 3s, 8s);
        events.ScheduleEvent(EVENT_EARTH_SHATTERING, 12s, 15s);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
    }

    // Gone when he has won: the instance calls him again.
    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
        me->DespawnOrUnsummon(2s);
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
            case EVENT_SWAMP_SMASH:
                DoCastVictim(SPELL_SWAMP_SMASH);
                events.ScheduleEvent(EVENT_SWAMP_SMASH, 7500ms, 13500ms);
                break;
            case EVENT_EARTH_SHATTERING:
                DoCastSelf(SPELL_EARTH_SHATTERING);
                events.ScheduleEvent(EVENT_EARTH_SHATTERING, 15s, 20s);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _always.Update(diff);
        BossAI::UpdateAI(diff);
    }

private:
    void BeginFight()
    {
        if (_fightBegun)
            return;

        _fightBegun = true;
        me->SetHomePosition(*me);
        me->SetImmuneToAll(false);
        me->SetReactState(REACT_AGGRESSIVE);
        instance->SetData(DATA_BOROKHULA_LANDED, 1);
        _always.Schedule(1s, [this](TaskContext context)
        {
            // The guardians would go on fighting him when every player is dead.
            Player* player = GetNearestLivingPlayer(me);
            if (me->IsInCombat() && !player)
                EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            else if (!me->IsInCombat() && player && !me->IsInEvadeMode())
                AttackStart(player);
            context.Repeat(3s);
        });
    }

    TaskScheduler _always;                      // runs outside the fight as well
    bool _fightBegun = false;
};
}

void AddSC_a_brewing_storm()
{
    using namespace ABrewingStorm;

    new npc_bst_brewmaster_blanche();
    RegisterBSTCreatureAI(npc_bst_brewkeg);
    RegisterBSTCreatureAI(npc_bst_viletongue_saurok);
    RegisterBSTCreatureAI(npc_bst_viletongue_decimator);
    RegisterBSTCreatureAI(npc_bst_wind_slash);
    RegisterBSTCreatureAI(npc_bst_borokhula);
}
