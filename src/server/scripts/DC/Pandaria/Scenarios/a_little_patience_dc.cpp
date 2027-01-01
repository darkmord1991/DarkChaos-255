/*
 * A Little Patience (map 1104): King Varian and his friends, the workers, the attackers and Commander Scargash.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/LittlePatience/little_patience.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_alp_varian                     creature 69026
 *   npc_alp_companion                  creatures 68842 (Tyrande), 67761 (Chi-Ji) and the leaders of the sites:
 *                                      67883, 68599, 67569
 *   npc_alp_worker                     creatures 67568, 67886 to 67891, 68591, 68595 to 68598
 *   npc_alp_defender                   creatures 68787 (Ancient Defender) and 68788 (Glaive Thrower)
 *   npc_alp_attacker                   creatures 67647, 67688, 67708, 67818, 67922, 67974, 68102, 68348, 68351, 68409,
 *                                      68739, 68775
 *   npc_alp_spirit_bomb                creature 68296
 *   npc_alp_swamp_gas                  creature 68816
 *   npc_alp_scargash                   creature 68474
 *
 * DC deltas vs LoA:
 *   * Varian and Tyrande cannot be hurt. They strike what the group fights, Tyrande heals. In MoP they look on.
 *   * The ancients and the glaive throwers shoot by themselves. In MoP a player sits in them.
 *   * Commander Scargash follows one player while he rages, slower than a player runs: twelve seconds instead of 45.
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
#include "SharedDefines.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "a_little_patience_dc.h"
#include "pandaria_scenario.h"
#include <utility>

namespace ALittlePatience
{
// Somebody who fights a player near: what the friends of the group shoot at
Unit* FindEnemy(Creature* friendOfPlayers, float range)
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
                && (!nearest || friendOfPlayers->GetExactDistSq(enemy) < friendOfPlayers->GetExactDistSq(nearest)))
                nearest = enemy;
        }
    }

    return nearest;
}

// The friends of the group: never in combat themselves. All their strikes are stock spells with amounts of our own.
struct FriendAI : public ScriptedAI
{
    FriendAI(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->setActive(true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _work.Update(diff);
    }

protected:
    // A cast would stop somebody on his way.
    bool CanHelp() const
    {
        return !me->isMoving() && !me->HasUnitState(UNIT_STATE_CASTING);
    }

    void Strike(uint32 spell, SpellValueMod effect, int32 amount, float range)
    {
        if (!CanHelp())
            return;

        if (Unit* enemy = FindEnemy(me, range))
        {
            if (me->IsMounted())
                me->Dismount();

            me->SetFacingToObject(enemy);
            me->CastCustomSpell(spell, effect, amount, enemy, true);
        }
    }

    TaskScheduler _work;
};

// 69026 - King Varian Wrynn
class npc_alp_varian : public CreatureScript
{
public:
    npc_alp_varian() : CreatureScript("npc_alp_varian") { }

    struct npc_alp_varianAI : public FriendAI
    {
        static constexpr uint32 SPELL_HEROIC_THROW = 57755;
        static constexpr int32 ThrowDamage = 15000;

        npc_alp_varianAI(Creature* creature) : FriendAI(creature)
        {
            _work.Schedule(3s, [this](TaskContext context)
            {
                Strike(SPELL_HEROIC_THROW, SPELLVALUE_BASE_POINT0, ThrowDamage, 30.0f);
                context.Repeat(3500ms);
            });
        }
    };

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);

        InstanceScript* instance = creature->GetInstanceScript();
        if (instance && instance->GetData(DATA_READY))
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "We are ready, Your Majesty.", GOSSIP_SENDER_MAIN, ActionReady);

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
        return GetALPAI<npc_alp_varianAI>(creature);
    }

private:
    static uint32 const ActionReady = GOSSIP_ACTION_INFO_DEF + 1;
    static uint32 const ActionLeave = GOSSIP_ACTION_INFO_DEF + 2;
};

// 68842 - Tyrande Whisperwind strikes and heals. 67761 - Chi-Ji and the leaders of the sites only talk.
struct npc_alp_companion : public FriendAI
{
    static constexpr uint32 SPELL_MOONFIRE = 21669;
    static constexpr uint32 SPELL_GREATER_HEAL = 2060;
    static constexpr int32 MoonfireDamage = 13000;
    static constexpr int32 HealAmount = 36000;                  // 18 % of a level 230 player

    npc_alp_companion(Creature* creature) : FriendAI(creature)
    {
        if (me->GetEntry() != NPC_TYRANDE)
            return;

        _work.Schedule(4s, [this](TaskContext context)
        {
            if (!Heal())
                Strike(SPELL_MOONFIRE, SPELLVALUE_BASE_POINT1, MoonfireDamage, 36.0f);
            context.Repeat(4s);
        });
    }

private:
    bool Heal()
    {
        if (!CanHelp())
            return false;

        Player* wounded = nullptr;
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsAlive() && player->GetHealthPct() < 65.0f && me->IsWithinDistInMap(player, 40.0f)
                    && me->IsWithinLOSInMap(player)
                    && (!wounded || player->GetHealthPct() < wounded->GetHealthPct()))
                    wounded = player;

        if (!wounded)
            return false;

        me->CastCustomSpell(SPELL_GREATER_HEAL, SPELLVALUE_BASE_POINT0, HealAmount, wounded, true);
        return true;
    }
};

// The workers of the sites: afraid while somebody attacks them, busy otherwise
struct npc_alp_worker : public ScriptedAI
{
    npc_alp_worker(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        _work.Schedule(1s, 3s, [this](TaskContext context)
        {
            InstanceScript* instance = me->GetInstanceScript();
            bool const isAfraid = instance && instance->GetData(DATA_UNDER_ATTACK) && IsAttackHere();
            Emote const emote = isAfraid ? EMOTE_STATE_COWER : EMOTE_STATE_WORK;
            if (me->GetUInt32Value(UNIT_NPC_EMOTESTATE) != uint32(emote))
                me->SetEmoteState(emote);

            context.Repeat(2s);
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _work.Update(diff);
    }

private:
    // The site under attack is the one where the players are.
    bool IsAttackHere() const
    {
        return me->SelectNearestPlayer(90.0f) != nullptr;
    }

    TaskScheduler _work;
};

// 68787 - Ancient Defender, 68788 - Glaive Thrower: in phase 2 until they are built
struct npc_alp_defender : public FriendAI
{
    static constexpr uint32 SPELL_WRATH = 9912;
    static constexpr uint32 SPELL_GLAIVE_THROW = 44478;
    static constexpr int32 WrathDamage = 12000;
    static constexpr int32 GlaiveDamage = 14000;

    npc_alp_defender(Creature* creature) : FriendAI(creature)
    {
        me->SetControlled(true, UNIT_STATE_ROOT);
        _work.Schedule(2s, 4s, [this](TaskContext context)
        {
            if (me->GetEntry() == NPC_GLAIVE_THROWER)
                Strike(SPELL_GLAIVE_THROW, SPELLVALUE_BASE_POINT0, GlaiveDamage, 60.0f);
            else
                Strike(SPELL_WRATH, SPELLVALUE_BASE_POINT0, WrathDamage, 40.0f);
            context.Repeat(3s, 4s);
        });
    }
};

// Everybody who attacks: which abilities depends on who it is.
struct npc_alp_attacker : public ScriptedAI
{
    enum Texts
    {
        SAY_COMMANDO                = 0
    };

    enum Spells
    {
        SPELL_GORGE                 = 134555,       // the Crocolisk
        SPELL_POUNCE                = 119579,       // the Stalker
        SPELL_POUNCE_HIT            = 119578,
        SPELL_RAVAGE                = 119580,
        SPELL_STOMP                 = 948700,       // the Stomper: three seconds to get out of eight yards
        SPELL_VICIOUS_REND          = 135498,       // the Marauder
        SPELL_CHARGE                = 25821,
        SPELL_SPIRIT_BARRAGE        = 134674,       // the Wakened Mogu
        SPELL_SHADOWSTEP            = 66178,        // the Assassin
        SPELL_EVISCERATE            = 948702,
        SPELL_CLEAVE                = 15284,
        SPELL_WHIRLWIND             = 63808,        // the Commando
        SPELL_SHOCKWAVE             = 948701,       // the Elite: three seconds to leave ten yards in front of him
        SPELL_HURL_AXE              = 72539         // bandits and orcs
    };

    enum Events
    {
        EVENT_GORGE                 = 1,
        EVENT_POUNCE,
        EVENT_POUNCE_HIT,
        EVENT_RAVAGE,
        EVENT_STOMP,
        EVENT_VICIOUS_REND,
        EVENT_CHARGE,
        EVENT_SPIRIT_BARRAGE,
        EVENT_SPIRIT_BOMB,
        EVENT_SHADOWSTEP,
        EVENT_EVISCERATE,
        EVENT_CLEAVE,
        EVENT_SWAMP_GAS,
        EVENT_WHIRLWIND,
        EVENT_SHOCKWAVE,
        EVENT_HURL_AXE
    };

    static constexpr int32 AxeDamage = 8500;                    // 4 % of a level 230 player

    npc_alp_attacker(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        _pounced.Clear();
    }

    // The core does not cast what a jump triggers: the hit follows when the Stalker has landed.
    void MovementInform(uint32 type, uint32 /*id*/) override
    {
        if (type == EFFECT_MOTION_TYPE && _pounced)
            _events.ScheduleEvent(EVENT_POUNCE_HIT, 1ms);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        switch (me->GetEntry())
        {
            case NPC_CROCOLISK:
                _events.ScheduleEvent(EVENT_GORGE, 2s, 4s);
                break;
            case NPC_STALKER:
                _events.ScheduleEvent(EVENT_POUNCE, 500ms, 2s);
                _events.ScheduleEvent(EVENT_RAVAGE, 2s, 4s);
                break;
            case NPC_STOMPER:
                _events.ScheduleEvent(EVENT_STOMP, 3s, 5s);
                break;
            case NPC_SCAVENGER:
            case NPC_PARATROOPER:
            case NPC_ASSAILANT:
                _events.ScheduleEvent(EVENT_HURL_AXE, 2s, 7s);
                break;
            case NPC_MARAUDER:
                _events.ScheduleEvent(EVENT_VICIOUS_REND, 2s);
                _events.ScheduleEvent(EVENT_CHARGE, 6s, 8s);
                break;
            case NPC_WAKENED_MOGU:
                _events.ScheduleEvent(EVENT_SPIRIT_BOMB, 3s);
                _events.ScheduleEvent(EVENT_SPIRIT_BARRAGE, 7s);
                break;
            case NPC_ASSASSIN:
                _events.ScheduleEvent(EVENT_SHADOWSTEP, 1s, 4s);
                _events.ScheduleEvent(EVENT_EVISCERATE, 4s, 6s);
                break;
            case NPC_BOGROT:
                _events.ScheduleEvent(EVENT_SWAMP_GAS, 3s);
                _events.ScheduleEvent(EVENT_CLEAVE, 5s);
                break;
            case NPC_COMMANDO:
                DCPandaria::SayIfText(me, SAY_COMMANDO);
                _events.ScheduleEvent(EVENT_HURL_AXE, 2s);
                _events.ScheduleEvent(EVENT_WHIRLWIND, 5s);
                break;
            case NPC_ELITE:
                _events.ScheduleEvent(EVENT_SHOCKWAVE, 3s, 5s);
                _events.ScheduleEvent(EVENT_CLEAVE, 7s);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (me->IsMounted() && me->IsWithinDistInMap(me->GetVictim(), 12.0f))
            me->Dismount();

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

private:
    void ExecuteEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_GORGE:
                DoCastSelf(SPELL_GORGE);
                _events.ScheduleEvent(EVENT_GORGE, 9s, 11s);
                break;
            case EVENT_POUNCE:
                if (Unit* target = SomebodyElse(28.0f))
                    if (!me->IsWithinDistInMap(target, 11.0f) && DoCast(target, SPELL_POUNCE) == SPELL_CAST_OK)
                        _pounced = target->GetGUID();
                _events.ScheduleEvent(EVENT_POUNCE, 9s, 12s);
                break;
            case EVENT_POUNCE_HIT:
                if (Unit* target = ObjectAccessor::GetUnit(*me, _pounced))
                    if (target->IsAlive() && me->IsWithinMeleeRange(target))
                        DoCast(target, SPELL_POUNCE_HIT, true);
                _pounced.Clear();
                break;
            case EVENT_RAVAGE:
                DoCastVictim(SPELL_RAVAGE);
                _events.ScheduleEvent(EVENT_RAVAGE, 5s, 7s);
                break;
            case EVENT_STOMP:
                DoCastSelf(SPELL_STOMP);
                _events.ScheduleEvent(EVENT_STOMP, 9s, 12s);
                break;
            case EVENT_VICIOUS_REND:
                DoCastVictim(SPELL_VICIOUS_REND);
                _events.ScheduleEvent(EVENT_VICIOUS_REND, 5500ms);
                break;
            case EVENT_CHARGE:
                if (Unit* target = SomebodyElse(30.0f))
                    DoCast(target, SPELL_CHARGE);
                _events.ScheduleEvent(EVENT_CHARGE, 12s, 14s);
                break;
            case EVENT_SPIRIT_BARRAGE:
                DoCastAOE(SPELL_SPIRIT_BARRAGE);
                _events.ScheduleEvent(EVENT_SPIRIT_BARRAGE, 9s, 11s);
                break;
            case EVENT_SPIRIT_BOMB:
                me->HandleEmoteCommand(EMOTE_ONESHOT_SPELL_CAST);
                me->GetMap()->DoForAllPlayers([this](Player* player)
                {
                    if (player->IsAlive() && !player->IsGameMaster() && me->IsWithinDistInMap(player, 40.0f))
                        me->SummonCreature(NPC_SPIRIT_BOMB, *player, TEMPSUMMON_TIMED_DESPAWN, 5 * IN_MILLISECONDS);
                });
                _events.ScheduleEvent(EVENT_SPIRIT_BOMB, 10s, 12s);
                break;
            case EVENT_SHADOWSTEP:
                if (Unit* target = SomebodyElse(25.0f))
                    DoCast(target, SPELL_SHADOWSTEP);
                _events.ScheduleEvent(EVENT_SHADOWSTEP, 9s, 13s);
                break;
            case EVENT_EVISCERATE:
                DoCastVictim(SPELL_EVISCERATE);
                _events.ScheduleEvent(EVENT_EVISCERATE, 6s, 8s);
                break;
            case EVENT_CLEAVE:
                DoCastVictim(SPELL_CLEAVE);
                _events.ScheduleEvent(EVENT_CLEAVE, 6s, 8s);
                break;
            case EVENT_SWAMP_GAS:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                {
                    me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
                    me->SummonCreature(NPC_SWAMP_GAS, *target, TEMPSUMMON_TIMED_DESPAWN, 11 * IN_MILLISECONDS);
                }
                _events.ScheduleEvent(EVENT_SWAMP_GAS, 8s, 10s);
                break;
            case EVENT_WHIRLWIND:
                DoCastSelf(SPELL_WHIRLWIND);
                _events.ScheduleEvent(EVENT_WHIRLWIND, 11s, 13s);
                break;
            case EVENT_SHOCKWAVE:
                DoCastVictim(SPELL_SHOCKWAVE);
                _events.ScheduleEvent(EVENT_SHOCKWAVE, 10s, 13s);
                break;
            case EVENT_HURL_AXE:
                if (Unit* target = SomebodyElse(30.0f))
                    me->CastCustomSpell(SPELL_HURL_AXE, SPELLVALUE_BASE_POINT0, AxeDamage, target);
                _events.ScheduleEvent(EVENT_HURL_AXE, 9s, 13s);
                break;
            default:
                break;
        }
    }

    // Not the one it is fighting, if there is anybody else
    Unit* SomebodyElse(float range)
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, range, true, false);
        return target ? target : me->GetVictim();
    }

    EventMap _events;
    ObjectGuid _pounced;                                        // on whom the Stalker jumps
};

// 68296 - Spirit Bomb: the mark on the ground, three seconds later the burst (the aura casts it)
struct npc_alp_spirit_bomb : public ScriptedAI
{
    static constexpr uint32 SPELL_SPIRIT_BOMB = 134592;

    npc_alp_spirit_bomb(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetImmuneToAll(false);              // whoever is immune cannot hurt anybody either
        DoCastSelf(SPELL_SPIRIT_BOMB, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};

// 68816 - Swamp Gas: a cloud on the ground
struct npc_alp_swamp_gas : public ScriptedAI
{
    static constexpr uint32 SPELL_SWAMP_GAS = 135495;

    npc_alp_swamp_gas(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_SWAMP_GAS, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};

// 68474 - Commander Scargash. He looks on from the temple until the instance tells him to begin.
struct npc_alp_scargash : public BossAI
{
    enum Texts
    {
        SAY_FOR_THE_WARCHIEF        = 2,
        SAY_WEAK                    = 3,
        SAY_DONE_WITH_YOU           = 4,
        EMOTE_BLOOD_RAGE            = 5,
        SAY_YOUR_BATTLES            = 6
    };

    enum Spells
    {
        SPELL_BLOOD_RAGE            = 134959,       // his strikes hurt more. He follows one player.
        SPELL_FRENZIED_ASSAULT      = 134983,       // faster, and from one player to the next
        SPELL_CRUSHING_LEAP         = 135005,
        SPELL_CRUSHING_LEAP_LAND    = 135006
    };

    enum Events
    {
        EVENT_BLOOD_RAGE            = 1,
        EVENT_BLOOD_RAGE_BEGIN,
        EVENT_BLOOD_RAGE_END,
        EVENT_FRENZIED_ASSAULT,
        EVENT_NEXT_VICTIM,
        EVENT_CRUSHING_LEAP,
        EVENT_LAND
    };

    static constexpr float SlowPace = 0.75f;                    // a player who runs gets away

    npc_alp_scargash(Creature* creature) : BossAI(creature, DATA_SCARGASH), _calls(0)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->setActive(true);
    }

    void Reset() override
    {
        BossAI::Reset();
        _calls = 0;
        _isLeaping = false;
        me->SetSpeed(MOVE_RUN, me->GetCreatureTemplate()->speed_run);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        BossAI::MovementInform(type, id);
        if (type == EFFECT_MOTION_TYPE && std::exchange(_isLeaping, false) && me->IsEngaged())
            events.ScheduleEvent(EVENT_LAND, 1ms);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_BEGIN || !me->IsImmuneToPC())
            return;

        me->SetImmuneToAll(false);
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetHomePosition(me->GetPosition());
        me->SetSpeed(MOVE_RUN, me->GetCreatureTemplate()->speed_run);
        DoZoneInCombat();
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_CRUSHING_LEAP, 5s);
        events.ScheduleEvent(EVENT_BLOOD_RAGE, 9s);
        events.ScheduleEvent(EVENT_FRENZIED_ASSAULT, 26s);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_WEAK);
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
            DCPandaria::SayIfText(me, SAY_YOUR_BATTLES);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask mask) override
    {
        BossAI::DamageTaken(attacker, damage, type, mask);
        if (_calls < 2 && me->HealthBelowPctDamaged(_calls ? 30 : 65, damage) && me->IsEngaged())
        {
            ++_calls;
            DCPandaria::SayIfText(me, SAY_FOR_THE_WARCHIEF);
            instance->SetData(DATA_GRUNTS, 1);
        }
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
            case EVENT_CRUSHING_LEAP:
            {
                // Not while he rages
                Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 38.0f, true);
                if (!target || DoCast(target, SPELL_CRUSHING_LEAP) != SPELL_CAST_OK)
                {
                    events.ScheduleEvent(EVENT_CRUSHING_LEAP, 3s);
                    break;
                }

                _isLeaping = true;
                events.ScheduleEvent(EVENT_CRUSHING_LEAP, 14s, 17s);
                break;
            }
            case EVENT_LAND:
                DoCastSelf(SPELL_CRUSHING_LEAP_LAND, true);
                break;
            case EVENT_BLOOD_RAGE:
                Talk(EMOTE_BLOOD_RAGE);
                DoCastSelf(SPELL_BLOOD_RAGE);
                events.ScheduleEvent(EVENT_BLOOD_RAGE_BEGIN, 2100ms);
                events.ScheduleEvent(EVENT_BLOOD_RAGE_END, 14s);
                events.ScheduleEvent(EVENT_BLOOD_RAGE, 34s);
                break;
            case EVENT_BLOOD_RAGE_BEGIN:
                me->SetSpeed(MOVE_RUN, SlowPace);
                Follow(SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true));
                break;
            case EVENT_BLOOD_RAGE_END:
                Forget();
                me->SetSpeed(MOVE_RUN, me->GetCreatureTemplate()->speed_run);
                break;
            case EVENT_FRENZIED_ASSAULT:
                DCPandaria::SayIfText(me, SAY_DONE_WITH_YOU);
                DoCastSelf(SPELL_FRENZIED_ASSAULT);
                events.ScheduleEvent(EVENT_NEXT_VICTIM, 2200ms);
                events.ScheduleEvent(EVENT_FRENZIED_ASSAULT, 34s);
                break;
            case EVENT_NEXT_VICTIM:
                Forget();
                if (!me->HasAura(SPELL_FRENZIED_ASSAULT))
                    break;

                Follow(SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true, false));
                events.ScheduleEvent(EVENT_NEXT_VICTIM, 3s);
                break;
            default:
                break;
        }
    }

private:
    void Follow(Unit* target)
    {
        if (!target)
            return;

        me->GetThreatMgr().ClearFixate();
        me->GetThreatMgr().FixateTarget(target);
    }

    void Forget()
    {
        me->GetThreatMgr().ClearFixate();
    }

    uint8 _calls;
    bool _isLeaping = false;
};
}

void AddSC_a_little_patience()
{
    using namespace ALittlePatience;

    new npc_alp_varian();
    RegisterALPCreatureAI(npc_alp_companion);
    RegisterALPCreatureAI(npc_alp_worker);
    RegisterALPCreatureAI(npc_alp_defender);
    RegisterALPCreatureAI(npc_alp_attacker);
    RegisterALPCreatureAI(npc_alp_spirit_bomb);
    RegisterALPCreatureAI(npc_alp_swamp_gas);
    RegisterALPCreatureAI(npc_alp_scargash);
}
