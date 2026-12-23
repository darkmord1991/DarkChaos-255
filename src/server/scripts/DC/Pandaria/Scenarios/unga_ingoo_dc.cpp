/*
 * Unga Ingoo (map 1048): Brewmaster Bo and the hozen.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/UngaIngoo/unga_ingoo.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_uni_brewmaster_bo              creatures 62467 (on the road) and 62491 (at the cauldron)
 *   npc_uni_hozen                      creatures 62474 (Unga Spearscamp), 62590 (Unga Scallywag), 63256 (Unga
 *                                      Hozekateer) and 67027 (Jungle Brewstealer)
 *   npc_uni_bird_haver                 creature 62475
 *   npc_uni_gladiator                  creatures 62485 (Gagoon) and 62486 (Oku-Oku)
 *   npc_uni_ookie                      creatures 62468 (Ookie) and 62498 (Chihozen Binono)
 *   npc_uni_captain_ook                creature 62465
 *
 * DC deltas vs LoA:
 *   * Bo cannot be hurt. He heals whoever needs it most, on the road and at the cauldron.
 *   * Gonna Ook Ya pulls the target to the captain (MoP: it hangs on his hook like in a vehicle).
 *   * The captain always gets his scurvy: 30 seconds slower, then ten seconds helpless. In MoP the players have to keep
 *     an orange away from him.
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
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "pandaria_scenario.h"
#include "unga_ingoo_dc.h"

namespace UngaIngoo
{
// 62467, 62491 - Brewmaster Bo
class npc_uni_brewmaster_bo : public CreatureScript
{
public:
    npc_uni_brewmaster_bo() : CreatureScript("npc_uni_brewmaster_bo") { }

    struct npc_uni_brewmaster_boAI : public ScriptedAI
    {
        npc_uni_brewmaster_boAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
            me->setActive(true);
            _scheduler.Schedule(6s, [this](TaskContext context)
            {
                if (Player* player = FindWounded())
                    me->CastSpell(player, SPELL_RENEWING_MIST, true);
                context.Repeat(6s);
            });
        }

        void MovementInform(uint32 type, uint32 id) override
        {
            if (type != POINT_MOTION_TYPE)
                return;

            if (InstanceScript* instance = me->GetInstanceScript())
                instance->SetData(DATA_BO_ARRIVED, id);
        }

        void EnterEvadeMode(EvadeReason /*why*/) override { }

        void UpdateAI(uint32 diff) override
        {
            _scheduler.Update(diff);
        }

    private:
        Player* FindWounded() const
        {
            Player* wounded = nullptr;
            for (auto const& ref : me->GetMap()->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->IsAlive() && player->GetHealthPct() < 75.0f && me->IsWithinDistInMap(player, 40.0f)
                        && !player->HasAura(SPELL_RENEWING_MIST)
                        && (!wounded || player->GetHealthPct() < wounded->GetHealthPct()))
                        wounded = player;

            return wounded;
        }

        static uint32 const SPELL_RENEWING_MIST = 126608;

        TaskScheduler _scheduler;
    };

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);

        InstanceScript* instance = creature->GetInstanceScript();
        if (instance && instance->GetData(DATA_READY) == STAGE_ROAD + 1)
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "We are ready, Bo.", GOSSIP_SENDER_MAIN, ActionReady);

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
        return GetUNIAI<npc_uni_brewmaster_boAI>(creature);
    }

private:
    static uint32 const ActionReady = GOSSIP_ACTION_INFO_DEF + 1;
    static uint32 const ActionLeave = GOSSIP_ACTION_INFO_DEF + 2;
};

// What every fighter here does: one event after the other, then a swing
struct HozenAI : public ScriptedAI
{
    HozenAI(Creature* creature) : ScriptedAI(creature) { }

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

struct npc_uni_hozen : public HozenAI
{
    enum Spells
    {
        SPELL_THROW_SPEAR           = 115062,       // of the Jade Forest: its damage is given with the cast
        SPELL_NET_TOSS              = 122254,
        SPELL_BANANA_TOSS           = 127412,
        SPELL_BLADESTORM            = 78828
    };

    enum Events
    {
        EVENT_THROW_SPEAR           = 1,
        EVENT_NET_TOSS,
        EVENT_BANANA_TOSS,
        EVENT_BLADESTORM
    };

    enum Points
    {
        POINT_CAULDRON              = 1,
        POINT_BACK
    };

    npc_uni_hozen(Creature* creature) : HozenAI(creature) { }

    // The thief runs to the cauldron and back. He does not fight.
    void InitializeAI() override
    {
        HozenAI::InitializeAI();
        if (me->GetEntry() != NPC_JUNGLE_BREWSTEALER)
            return;

        me->SetReactState(REACT_PASSIVE);
        me->setActive(true);
        me->SetWalk(false);
        _start = me->GetPosition();
        _thief.Schedule(1s, [this](TaskContext const& /*context*/)
        {
            me->GetMotionMaster()->MovePoint(POINT_CAULDRON, Cauldron);
        }).Schedule(60s, [this](TaskContext const& /*context*/) { me->DespawnOrUnsummon(); });      // hangs somewhere
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || me->GetEntry() != NPC_JUNGLE_BREWSTEALER)
            return;

        if (id == POINT_CAULDRON)
        {
            me->HandleEmoteCommand(EMOTE_ONESHOT_LOOT);
            _thief.Schedule(3s, [this](TaskContext const& /*context*/)
            {
                me->GetMotionMaster()->MovePoint(POINT_BACK, _start);
            });
        }
        else if (id == POINT_BACK)
        {
            if (InstanceScript* instance = me->GetInstanceScript())
                instance->SetData(DATA_BREW_STOLEN, BrewOfAThief);
            me->DespawnOrUnsummon(100ms);
        }
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        switch (me->GetEntry())
        {
            case NPC_UNGA_SPEARSCAMP:
                _events.ScheduleEvent(EVENT_THROW_SPEAR, 3s, 11s);
                _events.ScheduleEvent(EVENT_NET_TOSS, 5s, 10s);
                break;
            case NPC_UNGA_SCALLYWAG:
                _events.ScheduleEvent(EVENT_BANANA_TOSS, 3s, 8s);
                break;
            case NPC_UNGA_HOZEKATEER:
                _events.ScheduleEvent(EVENT_BLADESTORM, 4s, 16s);
                break;
            default:
                break;
        }
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (me->GetEntry() != NPC_JUNGLE_BREWSTEALER)
            HozenAI::EnterEvadeMode(why);
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->GetEntry() == NPC_JUNGLE_BREWSTEALER)
            _thief.Update(diff);
        else
            HozenAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_THROW_SPEAR:
                me->CastCustomSpell(SPELL_THROW_SPEAR, SPELLVALUE_BASE_POINT0, SpearDamage, me->GetVictim());
                _events.ScheduleEvent(EVENT_THROW_SPEAR, 6s, 12s);
                break;
            case EVENT_NET_TOSS:
                DoCast(SomebodyElse(30.0f), SPELL_NET_TOSS);
                _events.ScheduleEvent(EVENT_NET_TOSS, 12s, 18s);
                break;
            case EVENT_BANANA_TOSS:
                DoCast(SomebodyElse(30.0f), SPELL_BANANA_TOSS);
                _events.ScheduleEvent(EVENT_BANANA_TOSS, 6s, 10s);
                break;
            case EVENT_BLADESTORM:
                DoCastSelf(SPELL_BLADESTORM);
                _events.ScheduleEvent(EVENT_BLADESTORM, 14s, 20s);
                break;
            default:
                break;
        }
    }

private:
    static constexpr int32 SpearDamage = 2700;      // 3 % of a level 230 player
    static constexpr uint32 BrewOfAThief = 10;
    static inline Position const Cauldron = { -2944.01f, 763.17f, 6.94f, 1.0f };

    Position _start;
    TaskScheduler _thief;
};

// 62475 - Unga Bird-Haver: calls his birds and fights when they are dead
struct npc_uni_bird_haver : public HozenAI
{
    enum Spells
    {
        SPELL_CALLING_THE_BIRDS     = 121911,
        SPELL_RUSTY_SHANK           = 127513,
        SPELL_KNIFE_FIGHT           = 127510
    };

    enum Events
    {
        EVENT_RUSTY_SHANK           = 1,
        EVENT_KNIFE_FIGHT
    };

    npc_uni_bird_haver(Creature* creature) : HozenAI(creature), _birds(creature) { }

    void Reset() override
    {
        HozenAI::Reset();
        _birds.DespawnAll();
        if (!me->IsInEvadeMode())                           // his spell roots him: not before he is home again
            CallBirds();
    }

    void JustReachedHome() override
    {
        HozenAI::JustReachedHome();
        CallBirds();
    }

    void JustSummoned(Creature* summon) override
    {
        _birds.Summon(summon);
        summon->GetMotionMaster()->MoveRandom(4.0f);
        if (me->IsInCombat())
            DoZoneInCombat(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        _birds.Despawn(summon);
        if (_birds.empty())
            BeginFight();
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _birds.Despawn(summon);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _birds.DoZoneInCombat();
        _events.ScheduleEvent(EVENT_RUSTY_SHANK, 60s);      // some of his birds have lost their way
    }

    void JustDied(Unit* /*killer*/) override
    {
        _birds.DespawnAll();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (me->HasAura(SPELL_CALLING_THE_BIRDS))
            BeginFight();

        switch (eventId)
        {
            case EVENT_RUSTY_SHANK:
                DoCastVictim(SPELL_RUSTY_SHANK);
                _events.RescheduleEvent(EVENT_RUSTY_SHANK, 7s, 10s);
                break;
            case EVENT_KNIFE_FIGHT:
                DoCastSelf(SPELL_KNIFE_FIGHT);
                _events.RescheduleEvent(EVENT_KNIFE_FIGHT, 14s, 18s);
                break;
            default:
                break;
        }
    }

private:
    void CallBirds()
    {
        DoCastSelf(SPELL_CALLING_THE_BIRDS, true);
        for (uint32 i = 0; i < Birds; ++i)
            me->SummonCreature(NPC_JUNGLE_LORY, me->GetPositionX() + frand(-5.0f, 5.0f),
                me->GetPositionY() + frand(-5.0f, 5.0f), me->GetPositionZ() + frand(3.0f, 6.0f), me->GetOrientation(),
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10 * IN_MILLISECONDS);
    }

    void BeginFight()
    {
        me->RemoveAurasDueToSpell(SPELL_CALLING_THE_BIRDS);
        _events.RescheduleEvent(EVENT_RUSTY_SHANK, 3s);
        _events.RescheduleEvent(EVENT_KNIFE_FIGHT, 5500ms);
    }

    static constexpr uint32 Birds = 8;

    SummonList _birds;
};

// 62485 - Gagoon, 62486 - Oku-Oku: fight for the villagers' pleasure until somebody else comes
struct npc_uni_gladiator : public HozenAI
{
    enum Spells
    {
        SPELL_THROW_AXE             = 127553,
        SPELL_FRENZIED_STRIKES      = 127561
    };

    enum Events
    {
        EVENT_THROW_AXE             = 1,
        EVENT_FRENZIED_STRIKES
    };

    npc_uni_gladiator(Creature* creature) : HozenAI(creature)
    {
        _show.Schedule(2s, 5s, [this](TaskContext context)
        {
            me->HandleEmoteCommand(roll_chance_i(50) ? EMOTE_ONESHOT_ATTACK_UNARMED : EMOTE_ONESHOT_ROAR);
            context.Repeat(2s, 5s);
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        if (me->GetEntry() == NPC_GAGOON)
            _events.ScheduleEvent(EVENT_THROW_AXE, 3s, 4s);
        else
            _events.ScheduleEvent(EVENT_FRENZIED_STRIKES, 5s, 8s);

        // Together against the intruders
        InstanceScript* instance = me->GetInstanceScript();
        Creature* other = instance ? instance->GetCreature(
            me->GetEntry() == NPC_GAGOON ? DATA_OKU_OKU : DATA_GAGOON) : nullptr;
        if (other && other->IsAlive() && !other->IsInCombat())
            other->AI()->AttackStart(who);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsInCombat() && me->IsAlive())
            _show.Update(diff);

        HozenAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_THROW_AXE:
                DoCast(SomebodyElse(30.0f), SPELL_THROW_AXE);
                _events.ScheduleEvent(EVENT_THROW_AXE, 6s, 8s);
                break;
            case EVENT_FRENZIED_STRIKES:
                DoCastSelf(SPELL_FRENZIED_STRIKES);
                _events.ScheduleEvent(EVENT_FRENZIED_STRIKES, 16s, 22s);
                break;
            default:
                break;
        }
    }

private:
    TaskScheduler _show;
};

// 62468 - Ookie, 62498 - Chihozen Binono
struct npc_uni_ookie : public HozenAI
{
    enum Texts
    {
        SAY_AGGRO                   = 0,
        SAY_TOSS                    = 1,
        SAY_DEATH                   = 2
    };

    static constexpr uint32 SPELL_CLEAVER_TOSS = 121871;
    static constexpr uint32 EVENT_CLEAVER_TOSS = 1;

    npc_uni_ookie(Creature* creature) : HozenAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DCPandaria::SayIfText(me, SAY_AGGRO);
        _events.ScheduleEvent(EVENT_CLEAVER_TOSS, 5s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DCPandaria::SayIfText(me, SAY_DEATH);
    }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        if (roll_chance_i(40))
            DCPandaria::SayIfText(me, SAY_TOSS);

        DoCast(SomebodyElse(30.0f), SPELL_CLEAVER_TOSS);
        _events.ScheduleEvent(EVENT_CLEAVER_TOSS, 8s, 15s);
    }
};

// 62465 - Captain Ook
struct npc_uni_captain_ook : public BossAI
{
    enum Texts
    {
        SAY_COMES                   = 0,
        SAY_SCURVY                  = 1
    };

    enum Spells
    {
        SPELL_GONNA_OOK_YA          = 121865,
        SPELL_GETTIN_SCURVY         = 121893,
        SPELL_GETTING_SMASHED       = 121883
    };

    enum Events
    {
        EVENT_GONNA_OOK_YA          = 1,
        EVENT_SCURVY,
        EVENT_SMASHED
    };

    npc_uni_captain_ook(Creature* creature) : BossAI(creature, DATA_CAPTAIN_OOK)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->setActive(true);
        _always.Schedule(3s, [this](TaskContext const& /*context*/)
        {
            Talk(SAY_COMES);
            me->SetImmuneToAll(false);
            me->SetReactState(REACT_AGGRESSIVE);
        });
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_SMASHED, 5s, 8s);
        events.ScheduleEvent(EVENT_GONNA_OOK_YA, 11s, 16s);
        events.ScheduleEvent(EVENT_SCURVY, 20s);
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
            case EVENT_GONNA_OOK_YA:
            {
                Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 30.0f, true, false);
                DoCast(target ? target : me->GetVictim(), SPELL_GONNA_OOK_YA);
                events.ScheduleEvent(EVENT_GONNA_OOK_YA, 12s, 18s);
                break;
            }
            case EVENT_SCURVY:
                Talk(SAY_SCURVY);
                DoCastSelf(SPELL_GETTIN_SCURVY, true);
                events.ScheduleEvent(EVENT_SCURVY, 60s);
                break;
            case EVENT_SMASHED:
                DoCastVictim(SPELL_GETTING_SMASHED);
                events.ScheduleEvent(EVENT_SMASHED, 16s, 22s);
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
    TaskScheduler _always;                          // runs outside the fight as well
};
}

void AddSC_unga_ingoo()
{
    using namespace UngaIngoo;

    new npc_uni_brewmaster_bo();
    RegisterUNICreatureAI(npc_uni_hozen);
    RegisterUNICreatureAI(npc_uni_bird_haver);
    RegisterUNICreatureAI(npc_uni_gladiator);
    RegisterUNICreatureAI(npc_uni_ookie);
    RegisterUNICreatureAI(npc_uni_captain_ook);
}
