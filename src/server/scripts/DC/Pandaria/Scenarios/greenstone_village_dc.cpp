/*
 * Greenstone Village (map 1024): the forest spirits, the two monsters of the dojo, Vengeful Hui and the way back.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/GreenstoneVillage/greenstone_village.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_gsv_guide                      creatures 62706 (Cowardly Zue) and 61203 (Brewmaster Tzu)
 *   npc_gsv_pest                       creatures 61155 (Wily Woodling), 61157 (Sassy Seedling),
 *                                      61159 (Greenstone Terror), 61174 (Cursed Jade) and 61183 (Belligerent Blossom)
 *   npc_gsv_cursed_brew                creature 62637
 *   npc_gsv_jade_monster               creatures 62619 (Jade Destroyer) and 66772 (Beast of Jade)
 *   npc_gsv_jade_blaze                 creature 62623
 *   npc_gsv_vengeful_hui               creature 61156
 *
 * DC deltas vs LoA:
 *   * The course of the scenario is in the instance script (LoA: in the AI of the villagers, of Tzu and of the masons).
 *   * Overpower doubles the damage (MoP: four times), Jade Statue heals 2 % a second behind a shield that breaks (MoP:
 *     10 % behind one that does not), Brew Bubble stuns for three seconds (MoP: ten, or until somebody breaks it).
 *   * Hui calls four seedlings at a time instead of ten. He grows when he has arrived, not when somebody strikes.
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
#include "greenstone_village_dc.h"
#include "pandaria_scenario.h"
#include <iterator>

namespace GreenstoneVillage
{
// 62706 - Cowardly Zue at the entrance, 61203 - Brewmaster Tzu in the dojo
class npc_gsv_guide : public CreatureScript
{
public:
    npc_gsv_guide() : CreatureScript("npc_gsv_guide") { }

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

private:
    static uint32 const ActionLeave = GOSSIP_ACTION_INFO_DEF + 1;
};

// The spirits that have overrun the village
struct npc_gsv_pest : public ScriptedAI
{
    enum Spells
    {
        SPELL_WRATH                 = 9912,         // damage by the cast (21807 scales it with the level)
        SPELL_REJUVENATION          = 142625,
        SPELL_TERROR_SHARDS         = 119394,
        SPELL_POLLEN_PUFF           = 118819,
        SPELL_OVERPOWER             = 118865
    };

    enum Events
    {
        EVENT_WRATH                 = 1,
        EVENT_REJUVENATION,
        EVENT_TERROR_SHARDS,
        EVENT_POLLEN_PUFF,
        EVENT_OVERPOWER
    };

    npc_gsv_pest(Creature* creature) : ScriptedAI(creature)
    {
        _idle.Schedule(3s, 9s, [this](TaskContext context)
        {
            if (!me->IsInCombat() && me->IsAlive() && me->FindNearestCreature(NPC_WOOD_TARGET, WoodRange))
                me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED);
            context.Repeat(3s, 9s);
        });
    }

    void Reset() override
    {
        _events.Reset();
    }

    // The woodlings keep their distance.
    void AttackStart(Unit* who) override
    {
        if (me->GetEntry() == NPC_WILY_WOODLING)
            AttackStartCaster(who, WrathRange);
        else
            ScriptedAI::AttackStart(who);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        switch (me->GetEntry())
        {
            case NPC_WILY_WOODLING:
                _events.ScheduleEvent(EVENT_WRATH, 1500ms);
                _events.ScheduleEvent(EVENT_REJUVENATION, 8s);
                break;
            case NPC_GREENSTONE_TERROR:
                _events.ScheduleEvent(EVENT_TERROR_SHARDS, 3s, 8s);
                break;
            case NPC_BELLIGERENT_BLOSSOM:
                _events.ScheduleEvent(EVENT_POLLEN_PUFF, 2s, 5s);
                break;
            case NPC_CURSED_JADE:
                _events.ScheduleEvent(EVENT_OVERPOWER, 1s);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            _idle.Update(diff);
            return;
        }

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
            case EVENT_WRATH:
                me->CastCustomSpell(SPELL_WRATH, SPELLVALUE_BASE_POINT0, WrathDamage, me->GetVictim());
                _events.ScheduleEvent(EVENT_WRATH, 2s, 4s);
                break;
            case EVENT_REJUVENATION:
                if (HealthBelowPct(70))
                {
                    DoCastSelf(SPELL_REJUVENATION);
                    _events.ScheduleEvent(EVENT_REJUVENATION, 14s, 20s);
                }
                else
                    _events.ScheduleEvent(EVENT_REJUVENATION, 3s);
                break;
            case EVENT_TERROR_SHARDS:
                DoCastVictim(SPELL_TERROR_SHARDS);
                _events.ScheduleEvent(EVENT_TERROR_SHARDS, 12s, 18s);
                break;
            case EVENT_POLLEN_PUFF:
                DoCastSelf(SPELL_POLLEN_PUFF);
                _events.ScheduleEvent(EVENT_POLLEN_PUFF, 11s, 15s);
                break;
            case EVENT_OVERPOWER:
                if (HealthBelowPct(60))
                    DoCastSelf(SPELL_OVERPOWER);
                else
                    _events.ScheduleEvent(EVENT_OVERPOWER, 1s);
                break;
            default:
                break;
        }
    }

    static constexpr float WoodRange = 5.0f;
    static constexpr float WrathRange = 25.0f;
    static constexpr int32 WrathDamage = 1800;      // 2 % of a level 230 player

    EventMap _events;
    TaskScheduler _idle;
};

// 62637 - Cursed Brew
struct npc_gsv_cursed_brew : public ScriptedAI
{
    enum Spells
    {
        SPELL_KEG_SLAM              = 131124,
        SPELL_BREW_BUBBLE           = 131143
    };

    enum Events
    {
        EVENT_KEG_SLAM              = 1,
        EVENT_BREW_BUBBLE
    };

    npc_gsv_cursed_brew(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_KEG_SLAM, 4s, 8s);
        _events.ScheduleEvent(EVENT_BREW_BUBBLE, 9s, 16s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (_events.ExecuteEvent())
        {
            case EVENT_KEG_SLAM:
                DoCastVictim(SPELL_KEG_SLAM);
                _events.ScheduleEvent(EVENT_KEG_SLAM, 8s, 12s);
                break;
            case EVENT_BREW_BUBBLE:
            {
                // Somebody else than the one it is fighting, that one if there is nobody else
                Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true, false);
                DoCast(target ? target : me->GetVictim(), SPELL_BREW_BUBBLE);
                _events.ScheduleEvent(EVENT_BREW_BUBBLE, 14s, 20s);
                break;
            }
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
};

// A boss with the encounter frame
struct GSVBossAI : public BossAI
{
    GSVBossAI(Creature* creature, uint32 bossId) : BossAI(creature, bossId) { }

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
};

// 62619 - Jade Destroyer, 66772 - Beast of Jade
struct npc_gsv_jade_monster : public GSVBossAI
{
    enum Spells
    {
        // Jade Destroyer
        SPELL_OVERPOWER             = 118865,
        SPELL_JADE_BLAZE            = 122208,
        // Beast of Jade
        SPELL_JADE_POUNCE_JUMP      = 131209,
        SPELL_JADE_POUNCE           = 119382,
        SPELL_JADE_STATUE           = 119364
    };

    enum Events
    {
        EVENT_JADE_BLAZE            = 1,
        EVENT_OVERPOWER,
        EVENT_POUNCE,
        EVENT_POUNCE_LANDED,
        EVENT_JADE_STATUE
    };

    npc_gsv_jade_monster(Creature* creature) : GSVBossAI(creature, DATA_JADE_MONSTER) { }

    void ScheduleTasks() override
    {
        bool const isBeast = me->GetEntry() == NPC_BEAST_OF_JADE;
        events.ScheduleEvent(isBeast ? EVENT_POUNCE : EVENT_JADE_BLAZE, 6s, 10s);
        events.ScheduleEvent(isBeast ? EVENT_JADE_STATUE : EVENT_OVERPOWER, 25s, 30s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_JADE_BLAZE:
                DoCast(SomebodyElse(), SPELL_JADE_BLAZE);
                events.ScheduleEvent(EVENT_JADE_BLAZE, 10s, 16s);
                break;
            case EVENT_OVERPOWER:
                DoCastSelf(SPELL_OVERPOWER);
                events.ScheduleEvent(EVENT_OVERPOWER, 25s, 30s);
                break;
            case EVENT_POUNCE:
            {
                Unit* target = SomebodyElse();
                _pounced = target->GetGUID();
                DoCast(target, SPELL_JADE_POUNCE_JUMP);
                events.ScheduleEvent(EVENT_POUNCE_LANDED, 1s);
                events.ScheduleEvent(EVENT_POUNCE, 10s, 16s);
                break;
            }
            case EVENT_POUNCE_LANDED:
                if (Unit* target = ObjectAccessor::GetUnit(*me, _pounced))
                    if (target->IsAlive() && me->IsWithinDist(target, 8.0f))
                        DoCast(target, SPELL_JADE_POUNCE, true);
                break;
            case EVENT_JADE_STATUE:
                DoCastSelf(SPELL_JADE_STATUE);
                events.ScheduleEvent(EVENT_JADE_STATUE, 30s, 35s);
                break;
            default:
                break;
        }
    }

private:
    // Not the one it is fighting, if there is anybody else
    Unit* SomebodyElse()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 30.0f, true, false);
        return target ? target : me->GetVictim();
    }

    ObjectGuid _pounced;
};

// 62623 - Jade Blaze: burns where the Jade Destroyer has thrown it
struct npc_gsv_jade_blaze : public ScriptedAI
{
    enum Spells
    {
        SPELL_JADE_BLAZE_LOOK       = 122210,
        SPELL_JADE_BLAZE_PERIODIC   = 122212
    };

    npc_gsv_jade_blaze(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_JADE_BLAZE_LOOK, true);
        DoCastSelf(SPELL_JADE_BLAZE_PERIODIC, true);
        me->DespawnOrUnsummon(20s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 61156 - Vengeful Hui
struct npc_gsv_vengeful_hui : public GSVBossAI
{
    enum Texts
    {
        SAY_COMES                   = 0
    };

    enum Spells
    {
        SPELL_GIANT_HUI             = 122213,
        SPELL_HUI_KNUCKLE           = 124303,
        SPELL_SUMMON_SEEDLINGS      = 117664
    };

    enum Events
    {
        EVENT_KNUCKLE               = 1,
        EVENT_SEEDLINGS
    };

    enum Points
    {
        POINT_HALFWAY               = 1,
        POINT_ARRIVED
    };

    npc_gsv_vengeful_hui(Creature* creature) : GSVBossAI(creature, DATA_HUI)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->setActive(true);
    }

    void InitializeAI() override
    {
        BossAI::InitializeAI();
        _always.Schedule(1s, [this](TaskContext const& /*context*/)
        {
            Talk(SAY_COMES);
            me->SetWalk(false);
            me->GetMotionMaster()->MovePoint(POINT_HALFWAY, Way[0]);
        }).Schedule(20s, [this](TaskContext const& /*context*/) { BeginFight(); });     // if he does not arrive
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || _fightBegun)
            return;

        if (id == POINT_HALFWAY)
            _always.Schedule(1ms, [this](TaskContext const& /*context*/)
            {
                me->GetMotionMaster()->MovePoint(POINT_ARRIVED, Way[1]);
            });
        else if (id == POINT_ARRIVED)
            _always.Schedule(1ms, [this](TaskContext const& /*context*/) { BeginFight(); });
    }

    void Reset() override
    {
        BossAI::Reset();
        if (_fightBegun && !me->HasAura(SPELL_GIANT_HUI))
            DoCastSelf(SPELL_GIANT_HUI, true);
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_KNUCKLE, 6500ms);
        events.ScheduleEvent(EVENT_SEEDLINGS, 9s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_KNUCKLE:
                DoCastVictim(SPELL_HUI_KNUCKLE);
                events.ScheduleEvent(EVENT_KNUCKLE, 7s, 12s);
                break;
            case EVENT_SEEDLINGS:
                DoCastSelf(SPELL_SUMMON_SEEDLINGS);
                events.ScheduleEvent(EVENT_SEEDLINGS, 16s, 20s);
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
        DoCastSelf(SPELL_GIANT_HUI, true);
        me->SetHomePosition(*me);
        me->SetImmuneToAll(false);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    static inline Position const Way[2] =
    {
        { 2251.97f, -1851.67f, 230.01f, 4.94f },
        { 2232.57f, -1876.45f, 223.91f, 4.05f }
    };

    TaskScheduler _always;                          // runs outside the fight as well
    bool _fightBegun = false;
};
}

void AddSC_greenstone_village()
{
    using namespace GreenstoneVillage;

    new npc_gsv_guide();
    RegisterGSVCreatureAI(npc_gsv_pest);
    RegisterGSVCreatureAI(npc_gsv_cursed_brew);
    RegisterGSVCreatureAI(npc_gsv_jade_monster);
    RegisterGSVCreatureAI(npc_gsv_jade_blaze);
    RegisterGSVCreatureAI(npc_gsv_vengeful_hui);
}
