/*
 * Crypt of Forgotten Kings (map 1030): the lost scouts and what holds them.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/CryptOfForgottenKings/crypt_of_forgotten_kings.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_cfk_novice_snow                creature 61791: the way out
 *   npc_cfk_spawn_of_sha               creatures 61709 (Spawn of Sha), 65556 (Spawn of Anger) and 65581 (Essence of
 *                                      Hate)
 *   npc_cfk_seething_sha               creatures 61610 and 65304
 *   npc_cfk_jin_ironfist               creature 61814
 *   npc_cfk_crypt_guardian             creatures 61418, 61766 and 61783
 *   npc_cfk_quilen                     creatures 61565 (statues) and 62254 (watchers)
 *   npc_cfk_shadows_of_anger           creature 62009
 *   npc_cfk_abomination_of_anger       creature 61707
 *   npc_cfk_ball_lightning             creature 63873: the lightning trap
 *
 * DC deltas vs LoA:
 *   * Uncontrolled Anger (from every sha that dies near a player) is an ordinary aura of the players. MoP counts it on
 *     a power bar of its own.
 *   * Jin's Shadow Step is made here: he stands behind his target and strikes. His Relentless makes him run after one
 *     player for ten seconds.
 *   * Before Deathforce the Abomination draws everybody to him, in every difficulty.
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
#include "crypt_of_forgotten_kings_dc.h"
#include "pandaria_scenario.h"
#include <list>

namespace CryptOfForgottenKings
{
// 61791 - Novice Snow, among the wounded at the entrance and later beside the dead Abomination
class npc_cfk_novice_snow : public CreatureScript
{
public:
    npc_cfk_novice_snow() : CreatureScript("npc_cfk_novice_snow") { }

    struct npc_cfk_novice_snowAI : public ScriptedAI
    {
        npc_cfk_novice_snowAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
        }

        void EnterEvadeMode(EvadeReason /*why*/) override { }
        void UpdateAI(uint32 /*diff*/) override { }
    };

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Take me back.", GOSSIP_SENDER_MAIN, ActionLeave);
        DCPandaria::SendGossipMenuWithQuests(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* /*creature*/, uint32 /*sender*/, uint32 action) override
    {
        CloseGossipMenuFor(player);
        if (action == ActionLeave)
            DCPandaria::LeaveScenario(player);

        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetCFKAI<npc_cfk_novice_snowAI>(creature);
    }

private:
    static uint32 const ActionLeave = GOSSIP_ACTION_INFO_DEF + 1;
};

// What every fighter here does: one event after the other, then a swing
struct CryptAI : public ScriptedAI
{
    CryptAI(Creature* creature) : ScriptedAI(creature) { }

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
    virtual void ExecuteEvent(uint32 /*eventId*/) { }

    // Whoever stands too far away for a swing, nullptr if nobody does
    Unit* SomebodyFarAway(float range)
    {
        Unit* target = SelectTarget(SelectTargetMethod::MaxDistance, 0, range, true);
        return target && !me->IsWithinDistInMap(target, ShortestLeap) ? target : nullptr;
    }

    static constexpr float ShortestLeap = 8.0f;

    EventMap _events;
};

// 61709 - Spawn of Sha, 65556 - Spawn of Anger, 65581 - Essence of Hate
struct npc_cfk_spawn_of_sha : public CryptAI
{
    npc_cfk_spawn_of_sha(Creature* creature) : CryptAI(creature) { }

    void JustDied(Unit* /*killer*/) override
    {
        DoCastSelf(SPELL_UNCONTROLLED_ANGER, true);
    }

private:
    static constexpr uint32 SPELL_UNCONTROLLED_ANGER = 129025;
};

// 61610, 65304 - Seething Sha
struct npc_cfk_seething_sha : public CryptAI
{
    enum Spells
    {
        SPELL_BREATH_OF_HATE        = 120222,
        SPELL_SHADOWFLAY            = 120435,
        SPELL_UNCONTROLLED_ANGER    = 129025
    };

    enum Events
    {
        EVENT_BREATH_OF_HATE        = 1,
        EVENT_SHADOWFLAY
    };

    npc_cfk_seething_sha(Creature* creature) : CryptAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_SHADOWFLAY, 2s, 3s);
        _events.ScheduleEvent(EVENT_BREATH_OF_HATE, 4s, 6s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DoCastSelf(SPELL_UNCONTROLLED_ANGER, true);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BREATH_OF_HATE:
                DoCastSelf(SPELL_BREATH_OF_HATE);
                _events.ScheduleEvent(EVENT_BREATH_OF_HATE, 13s, 18s);
                break;
            case EVENT_SHADOWFLAY:
                DoCastVictim(SPELL_SHADOWFLAY);
                _events.ScheduleEvent(EVENT_SHADOWFLAY, 8s, 11s);
                break;
            default:
                break;
        }
    }
};

// 61814 - Jin Ironfist, the scouts' teacher
struct npc_cfk_jin_ironfist : public BossAI
{
    enum Texts
    {
        SAY_BORED                   = 0
    };

    enum Spells
    {
        SPELL_RAIN_OF_SHA           = 131641,
        SPELL_FLYING_SERPENT_KICK   = 120816,
        SPELL_RELENTLESS            = 120817,
        SPELL_TIGER_PALM            = 120911,
        SPELL_ENRAGE                = 127823
    };

    enum Events
    {
        EVENT_FLYING_SERPENT_KICK   = 1,
        EVENT_SHADOW_STEP,
        EVENT_RELENTLESS,
        EVENT_RELENTLESS_ENDS
    };

    npc_cfk_jin_ironfist(Creature* creature) : BossAI(creature, DATA_JIN_IRONFIST), _isAwake(false)
    {
        // He plays with his last two initiates until somebody comes.
        _always.Schedule(2s, [this](TaskContext context)
        {
            if (_isAwake || !me->IsAlive())
                return;

            if (Player* player = me->SelectNearestPlayer(SightRange))
                if (player->IsAlive() && !player->IsGameMaster() && me->IsWithinLOSInMap(player))
                {
                    AttackStart(player);
                    return;
                }

            me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED);
            for (Creature* initiate : GetInitiates())
                initiate->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED);
            context.Repeat(1500ms, 2500ms);
        });
    }

    void Reset() override
    {
        BossAI::Reset();
        ScheduleHealthCheckEvent(30, [this] { DoCastSelf(SPELL_ENRAGE, true); });
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_FLYING_SERPENT_KICK, 5s);
        events.ScheduleEvent(EVENT_SHADOW_STEP, 9s);
        events.ScheduleEvent(EVENT_RELENTLESS, 16s);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        if (_isAwake)
            return;

        _isAwake = true;
        Talk(SAY_BORED);
        for (Creature* initiate : GetInitiates())
            initiate->KillSelf();

        for (uint32 i = 0; i < Raindrops; ++i)
            me->CastSpell(me->GetPositionX() + frand(-12.0f, 12.0f), me->GetPositionY() + frand(-12.0f, 12.0f),
                me->GetPositionZ(), SPELL_RAIN_OF_SHA, true);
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
            case EVENT_FLYING_SERPENT_KICK:
            {
                Unit* target = SelectTarget(SelectTargetMethod::MaxDistance, 0, 40.0f, true);
                bool const isFar = target && !me->IsWithinDistInMap(target, 8.0f);
                if (isFar)
                    DoCast(target, SPELL_FLYING_SERPENT_KICK);
                events.ScheduleEvent(EVENT_FLYING_SERPENT_KICK, isFar ? 12s : 4s);
                break;
            }
            case EVENT_SHADOW_STEP:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                {
                    Position const behind = target->GetNearPosition(2.0f, float(M_PI));
                    me->NearTeleportTo(behind.GetPositionX(), behind.GetPositionY(), behind.GetPositionZ(),
                        behind.GetAbsoluteAngle(target));
                    DoCast(target, SPELL_TIGER_PALM);
                }
                events.ScheduleEvent(EVENT_SHADOW_STEP, 12s, 16s);
                break;
            case EVENT_RELENTLESS:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                {
                    me->CastSpell(target, SPELL_RELENTLESS, true);
                    me->GetThreatMgr().FixateTarget(target);
                    events.ScheduleEvent(EVENT_RELENTLESS_ENDS, 10s);
                }
                events.ScheduleEvent(EVENT_RELENTLESS, 26s, 30s);
                break;
            case EVENT_RELENTLESS_ENDS:
                me->GetThreatMgr().ClearFixate();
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
    std::list<Creature*> GetInitiates() const
    {
        std::list<Creature*> initiates;
        me->GetCreatureListWithEntryInGrid(initiates, NPC_SHADO_PAN_INITIATE, 30.0f);
        initiates.remove_if([](Creature const* initiate) { return !initiate->IsAlive(); });
        return initiates;
    }

    static constexpr float SightRange = 28.0f;
    static constexpr uint32 Raindrops = 7;

    bool _isAwake;
    TaskScheduler _always;                          // runs outside the fight as well
};

// 61418 at the vault, 61766 in the corridor, 61783 in the hall - Crypt Guardian
struct npc_cfk_crypt_guardian : public CryptAI
{
    enum Texts
    {
        SAY_AGGRO                   = 0
    };

    enum Spells
    {
        SPELL_GUARDIAN_STRIKE       = 119843,
        SPELL_HORRENDOUS_SHOUT      = 120310,
        SPELL_CRUSH_ARMOR           = 120440,
        SPELL_BLADESTORM            = 128969,
        SPELL_GUARDIANS_CHAIN       = 142192
    };

    enum Events
    {
        EVENT_GUARDIAN_STRIKE       = 1,
        EVENT_HORRENDOUS_SHOUT,
        EVENT_CRUSH_ARMOR,
        EVENT_BLADESTORM,
        EVENT_GUARDIANS_CHAIN
    };

    npc_cfk_crypt_guardian(Creature* creature) : CryptAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        switch (me->GetEntry())
        {
            case NPC_CRYPT_GUARDIAN_HALL:
                DCPandaria::SayIfText(me, SAY_AGGRO);
                _events.ScheduleEvent(EVENT_BLADESTORM, 4s);
                _events.ScheduleEvent(EVENT_HORRENDOUS_SHOUT, 11s);
                _events.ScheduleEvent(EVENT_GUARDIANS_CHAIN, 8s);
                break;
            case NPC_CRYPT_GUARDIAN_VAULT:
                _events.ScheduleEvent(EVENT_GUARDIAN_STRIKE, 3s);
                _events.ScheduleEvent(EVENT_CRUSH_ARMOR, 7s);
                break;
            default:                                // two of them
                _events.ScheduleEvent(EVENT_GUARDIAN_STRIKE, 3s, 9s);
                break;
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_GUARDIAN_STRIKE:
                DoCastSelf(SPELL_GUARDIAN_STRIKE);
                _events.ScheduleEvent(EVENT_GUARDIAN_STRIKE, 9s, 11s);
                break;
            case EVENT_HORRENDOUS_SHOUT:
                DoCastSelf(SPELL_HORRENDOUS_SHOUT);
                _events.ScheduleEvent(EVENT_HORRENDOUS_SHOUT, 16s, 20s);
                break;
            case EVENT_CRUSH_ARMOR:
                DoCastVictim(SPELL_CRUSH_ARMOR);
                _events.ScheduleEvent(EVENT_CRUSH_ARMOR, 12s);
                break;
            case EVENT_BLADESTORM:
                DoCastSelf(SPELL_BLADESTORM);
                _events.ScheduleEvent(EVENT_BLADESTORM, 18s, 24s);
                break;
            case EVENT_GUARDIANS_CHAIN:
                if (Unit* target = SomebodyFarAway(40.0f))
                    DoCast(target, SPELL_GUARDIANS_CHAIN);
                _events.ScheduleEvent(EVENT_GUARDIANS_CHAIN, 9s, 12s);
                break;
            default:
                break;
        }
    }
};

// 61565 - Quilen Statue (the instance wakes it), 62254 - Quilen Watcher
struct npc_cfk_quilen : public CryptAI
{
    npc_cfk_quilen(Creature* creature) : CryptAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_LEAPING_RUSH, 3s, 5s);
    }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        Unit* target = SomebodyFarAway(30.0f);
        if (target)
            DoCast(target, SPELL_LEAPING_RUSH);
        _events.ScheduleEvent(EVENT_LEAPING_RUSH, target ? 8s : 3s);
    }

private:
    static constexpr uint32 SPELL_LEAPING_RUSH = 75002;
    static constexpr uint32 EVENT_LEAPING_RUSH = 1;
};

// 62009 - Shadows of Anger: a fire that does not move and does not strike. Sha crawl out of it.
struct npc_cfk_shadows_of_anger : public CryptAI
{
    npc_cfk_shadows_of_anger(Creature* creature) : CryptAI(creature), _spawns(creature)
    {
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        CryptAI::Reset();
        _spawns.DespawnAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_SPAWN, 2s);
    }

    void JustSummoned(Creature* summon) override
    {
        _spawns.Summon(summon);
        if (Unit* victim = me->GetVictim())
            summon->AI()->AttackStart(victim);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _spawns.Despawn(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        _spawns.Despawn(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DoCastSelf(SPELL_UNCONTROLLED_ANGER, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);
        while (uint32 const eventId = _events.ExecuteEvent())
            ExecuteEvent(eventId);
    }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        if (_spawns.size() < MostSpawns)
        {
            Position const where = me->GetNearPosition(3.0f, frand(0.0f, 2.0f * float(M_PI)));
            me->SummonCreature(NPC_SPAWN_OF_ANGER, where, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS);
        }

        _events.ScheduleEvent(EVENT_SPAWN, 4s);
    }

private:
    static constexpr uint32 SPELL_UNCONTROLLED_ANGER = 129025;
    static constexpr uint32 EVENT_SPAWN = 1;
    static constexpr std::size_t MostSpawns = 4;

    SummonList _spawns;
};

// 61707 - Abomination of Anger
struct npc_cfk_abomination_of_anger : public BossAI
{
    enum Texts
    {
        SAY_COMES                   = 0,
        EMOTE_DEATHFORCE            = 1
    };

    enum Spells
    {
        SPELL_DEATHFORCE            = 120215,       // strikes after five seconds
        SPELL_BREATH_OF_HATE        = 120222,
        SPELL_CLOUD_OF_ANGER        = 120824,
        SPELL_SOUL_SHIFT            = 136947
    };

    enum Events
    {
        EVENT_CLOUD_OF_ANGER        = 1,
        EVENT_BREATH_OF_HATE,
        EVENT_SOUL_SHIFT,
        EVENT_DEATHFORCE,
        EVENT_MOVE_ON
    };

    npc_cfk_abomination_of_anger(Creature* creature) : BossAI(creature, DATA_ABOMINATION)
    {
        me->setActive(true);
        _always.Schedule(1s, [this](TaskContext const& /*context*/)
        {
            Talk(SAY_COMES, me->SelectNearestPlayer(100.0f));
        });
    }

    void Reset() override
    {
        BossAI::Reset();
        me->SetControlled(false, UNIT_STATE_ROOT);
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_CLOUD_OF_ANGER, 4s);
        events.ScheduleEvent(EVENT_BREATH_OF_HATE, 7s);
        events.ScheduleEvent(EVENT_SOUL_SHIFT, 14s);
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

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() != NPC_CLOUD_OF_ANGER)
            return;

        // The cloud is its aura.
        summon->SetReactState(REACT_PASSIVE);
        summon->SetControlled(true, UNIT_STATE_ROOT);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CLOUD_OF_ANGER:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                    DoCast(target, SPELL_CLOUD_OF_ANGER);
                events.ScheduleEvent(EVENT_CLOUD_OF_ANGER, 11s, 14s);
                break;
            case EVENT_BREATH_OF_HATE:
                DoCastSelf(SPELL_BREATH_OF_HATE);
                events.ScheduleEvent(EVENT_BREATH_OF_HATE, 10s, 13s);
                break;
            case EVENT_SOUL_SHIFT:
                Talk(EMOTE_DEATHFORCE);
                DoCastSelf(SPELL_SOUL_SHIFT);
                events.DelayEvents(8s);
                events.ScheduleEvent(EVENT_DEATHFORCE, 1500ms);
                events.ScheduleEvent(EVENT_SOUL_SHIFT, 28s, 32s);
                break;
            case EVENT_DEATHFORCE:
                me->SetControlled(true, UNIT_STATE_ROOT);
                DoCastSelf(SPELL_DEATHFORCE);
                events.ScheduleEvent(EVENT_MOVE_ON, 5s);
                break;
            case EVENT_MOVE_ON:
                me->SetControlled(false, UNIT_STATE_ROOT);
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

// 63873 - Ball Lightning: lies on the trap somebody stepped on and bursts
struct npc_cfk_ball_lightning : public ScriptedAI
{
    npc_cfk_ball_lightning(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        _scheduler.Schedule(1500ms, [this](TaskContext const& /*context*/)
        {
            DoCastSelf(SPELL_LIGHTNING_TRAP, true);
            me->DespawnOrUnsummon(1s);
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    static constexpr uint32 SPELL_LIGHTNING_TRAP = 119748;

    TaskScheduler _scheduler;
};
}

void AddSC_crypt_of_forgotten_kings()
{
    using namespace CryptOfForgottenKings;

    new npc_cfk_novice_snow();
    RegisterCFKCreatureAI(npc_cfk_spawn_of_sha);
    RegisterCFKCreatureAI(npc_cfk_seething_sha);
    RegisterCFKCreatureAI(npc_cfk_jin_ironfist);
    RegisterCFKCreatureAI(npc_cfk_crypt_guardian);
    RegisterCFKCreatureAI(npc_cfk_quilen);
    RegisterCFKCreatureAI(npc_cfk_shadows_of_anger);
    RegisterCFKCreatureAI(npc_cfk_abomination_of_anger);
    RegisterCFKCreatureAI(npc_cfk_ball_lightning);
}
