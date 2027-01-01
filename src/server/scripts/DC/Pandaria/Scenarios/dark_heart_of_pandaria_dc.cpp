/*
 * Dark Heart of Pandaria (map 1144): the goblins of the excavation and what they dug up.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/DarkHeartOfPandaria/dark_heart_of_pandaria.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_dhp_grizzle_gearslip           creature 70956: the way out
 *   npc_dhp_earthborn_hatred           creature 70822
 *   npc_dhp_fiery_anger                creature 70824
 *   npc_dhp_urtharges                  creature 70959
 *   npc_dhp_blood_of_yshaarj           creatures 70690 (Blood of Y'Shaarj) and 71112 (Quivering Blood)
 *   npc_dhp_mouth_of_terror            creature 70691
 *   npc_dhp_echo_of_yshaarj            creature 71123
 *   npc_dhp_malevolent_force           creature 873000 (MoP 71302): the Echo's dark spots
 *
 * DC deltas vs LoA:
 *   * Urtharges fights back only when somebody strikes him while his shield holds. When it breaks he comes.
 *   * Rupture Line: two seconds of warning, then the ground bursts step by step. Nobody is thrown into the air.
 *   * Dark Blood: a dying blood costs the others around it a third of their health.
 *   * The Echo calls the bloods around the heart, as many as the group can stand. MoP's 15 % of the health a second at
 *     the heart is not here.
 */

#include "Creature.h"
#include "CreatureScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "dark_heart_of_pandaria_dc.h"
#include "pandaria_scenario.h"
#include <algorithm>
#include <cmath>
#include <iterator>
#include <list>

namespace DarkHeartOfPandaria
{
// 70956 - Grizzle Gearslip, the foreman. The instance script speaks for him.
class npc_dhp_grizzle_gearslip : public CreatureScript
{
public:
    npc_dhp_grizzle_gearslip() : CreatureScript("npc_dhp_grizzle_gearslip") { }

    struct npc_dhp_grizzle_gearslipAI : public ScriptedAI
    {
        npc_dhp_grizzle_gearslipAI(Creature* creature) : ScriptedAI(creature)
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
        return GetDHPAI<npc_dhp_grizzle_gearslipAI>(creature);
    }

private:
    static uint32 const ActionLeave = GOSSIP_ACTION_INFO_DEF + 1;
};

// What the smaller fighters here do: one event after the other, then a swing
struct ExcavationAI : public ScriptedAI
{
    ExcavationAI(Creature* creature) : ScriptedAI(creature) { }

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

    EventMap _events;
};

// 70822 - Earthborn Hatred
struct npc_dhp_earthborn_hatred : public ExcavationAI
{
    enum Spells
    {
        SPELL_CHARGE                = 22120,
        SPELL_SUMMON_FIERY_ANGER    = 141488,
        SPELL_PRIMAL_RAGE           = 141663,
        SPELL_STONE_RAIN            = 142139
    };

    enum Events
    {
        EVENT_CHARGE                = 1,
        EVENT_STONE_RAIN,
        EVENT_SUMMON_FIERY_ANGER,
        EVENT_PRIMAL_RAGE
    };

    npc_dhp_earthborn_hatred(Creature* creature) : ExcavationAI(creature), _summons(creature) { }

    void Reset() override
    {
        ExcavationAI::Reset();
        _summons.DespawnAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_CHARGE, 1s);
        _events.ScheduleEvent(EVENT_STONE_RAIN, 3s, 5s);
        _events.ScheduleEvent(EVENT_SUMMON_FIERY_ANGER, 7s);
        _events.ScheduleEvent(EVENT_PRIMAL_RAGE, 1s);
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
        if (Unit* victim = me->GetVictim())
            summon->AI()->AttackStart(victim);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CHARGE:
            {
                Unit* target = SelectTarget(SelectTargetMethod::MaxDistance, 0, LongestCharge, true);
                bool const isFar = target && !me->IsWithinDistInMap(target, ShortestCharge);
                if (isFar)
                    DoCast(target, SPELL_CHARGE);
                _events.ScheduleEvent(EVENT_CHARGE, isFar ? 12s : 3s);
                break;
            }
            case EVENT_STONE_RAIN:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                    DoCast(target, SPELL_STONE_RAIN);
                _events.ScheduleEvent(EVENT_STONE_RAIN, 13s, 17s);
                break;
            case EVENT_SUMMON_FIERY_ANGER:
                if (_summons.size() < MostSummons)
                    DoCastSelf(SPELL_SUMMON_FIERY_ANGER);
                _events.ScheduleEvent(EVENT_SUMMON_FIERY_ANGER, 20s);
                break;
            case EVENT_PRIMAL_RAGE:
                if (HealthBelowPct(30))
                    DoCastSelf(SPELL_PRIMAL_RAGE, true);
                else
                    _events.ScheduleEvent(EVENT_PRIMAL_RAGE, 1s);
                break;
            default:
                break;
        }
    }

private:
    static constexpr float ShortestCharge = 8.0f;
    static constexpr float LongestCharge = 28.0f;
    static constexpr std::size_t MostSummons = 2;

    SummonList _summons;
};

// 70824 - Fiery Anger: below half of its health it burns down in five seconds and takes everybody around with it
struct npc_dhp_fiery_anger : public ExcavationAI
{
    enum Spells
    {
        SPELL_DETONATE              = 141456,       // the fire that shows it
        SPELL_DETONATE_BURST        = 141458,
        SPELL_FIRE_BLAST            = 949000
    };

    enum Events
    {
        EVENT_FIRE_BLAST            = 1,
        EVENT_CHECK_HEALTH,
        EVENT_BURST
    };

    npc_dhp_fiery_anger(Creature* creature) : ExcavationAI(creature) { }

    void Reset() override
    {
        ExcavationAI::Reset();
        me->SetControlled(false, UNIT_STATE_ROOT);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_FIRE_BLAST, 1s, 4s);
        _events.ScheduleEvent(EVENT_CHECK_HEALTH, 500ms);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FIRE_BLAST:
                DoCastVictim(SPELL_FIRE_BLAST);
                _events.ScheduleEvent(EVENT_FIRE_BLAST, 7s, 10s);
                break;
            case EVENT_CHECK_HEALTH:
                if (HealthAbovePct(50))
                {
                    _events.ScheduleEvent(EVENT_CHECK_HEALTH, 500ms);
                    break;
                }

                _events.CancelEvent(EVENT_FIRE_BLAST);
                me->SetControlled(true, UNIT_STATE_ROOT);
                DoCastSelf(SPELL_DETONATE, true);
                _events.ScheduleEvent(EVENT_BURST, 5s);
                break;
            case EVENT_BURST:
                DoCastSelf(SPELL_DETONATE_BURST, true);
                me->KillSelf();
                break;
            default:
                break;
        }
    }
};

// 70959 - Urtharges the Destroyer
struct npc_dhp_urtharges : public BossAI
{
    enum Texts
    {
        SAY_AGGRO                   = 0,
        EMOTE_SHIELD_BROKEN         = 1
    };

    enum Spells
    {
        SPELL_URTHARGES_SHIELD      = 141387,
        SPELL_RUPTURE_LINE          = 141418,       // the warning
        SPELL_RUPTURE_BURST         = 141419,
        SPELL_SPELL_SHATTER         = 141421,
        SPELL_STONE_RAIN            = 142139
    };

    enum Events
    {
        EVENT_RUPTURE_LINE          = 1,
        EVENT_RUPTURE_BURSTS,
        EVENT_SPELL_SHATTER,
        EVENT_STONE_RAIN
    };

    npc_dhp_urtharges(Creature* creature) : BossAI(creature, DATA_URTHARGES), _burstAngle(0.0f), _bursts(0) { }

    void Reset() override
    {
        BossAI::Reset();
        UpdateShield();
    }

    void JustReachedHome() override
    {
        BossAI::JustReachedHome();
        UpdateShield();
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_RUPTURE_LINE, 5s);
        events.ScheduleEvent(EVENT_STONE_RAIN, 9s);
        events.ScheduleEvent(EVENT_SPELL_SHATTER, 13s);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        Talk(SAY_AGGRO);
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

    void DoAction(int32 action) override
    {
        if (action != ACTION_SHIELD_CHANGED || !me->IsAlive())
            return;

        UpdateShield();
        if (instance->GetData(DATA_SHIELD))
            return;

        Talk(EMOTE_SHIELD_BROKEN);
        if (me->IsEngaged())
            return;

        if (Player* player = me->SelectNearestPlayer(SightRange))
            if (player->IsAlive() && !player->IsGameMaster())
                AttackStart(player);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_RUPTURE_LINE:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 35.0f, true))
                {
                    _burstAngle = me->GetAbsoluteAngle(target);
                    _burstFrom = me->GetPosition();
                    _bursts = 0;
                    me->SetFacingTo(_burstAngle);
                    DoCastSelf(SPELL_RUPTURE_LINE);
                    events.ScheduleEvent(EVENT_RUPTURE_BURSTS, 2100ms);
                }
                events.ScheduleEvent(EVENT_RUPTURE_LINE, 11s, 13s);
                break;
            case EVENT_RUPTURE_BURSTS:
            {
                float const distance = FirstBurst + BurstStep * float(_bursts);
                float const x = _burstFrom.GetPositionX() + std::cos(_burstAngle) * distance;
                float const y = _burstFrom.GetPositionY() + std::sin(_burstAngle) * distance;
                float const z = me->GetMapHeight(x, y, _burstFrom.GetPositionZ() + 6.0f);
                if (z > INVALID_HEIGHT)
                    me->CastSpell(x, y, z, SPELL_RUPTURE_BURST, true);

                if (++_bursts < BurstsInLine)
                    events.ScheduleEvent(EVENT_RUPTURE_BURSTS, 200ms);
                break;
            }
            case EVENT_SPELL_SHATTER:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                    DoCast(target, SPELL_SPELL_SHATTER);
                events.ScheduleEvent(EVENT_SPELL_SHATTER, 12s, 15s);
                break;
            case EVENT_STONE_RAIN:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                    DoCast(target, SPELL_STONE_RAIN);
                events.ScheduleEvent(EVENT_STONE_RAIN, 15s, 18s);
                break;
            default:
                break;
        }
    }

private:
    // Each of his servants that dies takes some of it. He does not start a fight before it is gone.
    void UpdateShield()
    {
        uint32 const charges = instance->GetData(DATA_SHIELD);
        me->SetReactState(charges ? REACT_DEFENSIVE : REACT_AGGRESSIVE);
        if (charges)
            me->SetAuraStack(SPELL_URTHARGES_SHIELD, me, charges);
        else
            me->RemoveAurasDueToSpell(SPELL_URTHARGES_SHIELD);
    }

    static constexpr float SightRange = 80.0f;
    static constexpr float FirstBurst = 4.0f;
    static constexpr float BurstStep = 6.0f;        // a burst reaches three yards: everybody is hit once
    static constexpr uint32 BurstsInLine = 6;

    Position _burstFrom;
    float _burstAngle;
    uint32 _bursts;
};

// 70690 - Blood of Y'Shaarj, 71112 - Quivering Blood
struct npc_dhp_blood_of_yshaarj : public ExcavationAI
{
    npc_dhp_blood_of_yshaarj(Creature* creature) : ExcavationAI(creature) { }

    void JustDied(Unit* killer) override
    {
        DoCastSelf(SPELL_DARK_BLOOD, true);
        if (!killer || killer == me)
            return;

        // It never kills: a crowd would go off like a string of crackers within one call.
        std::list<Creature*> others;
        me->GetCreatureListWithEntryInGrid(others, NPC_BLOOD_OF_YSHAARJ, SplashRange);
        me->GetCreatureListWithEntryInGrid(others, NPC_QUIVERING_BLOOD, SplashRange);
        for (Creature* other : others)
            if (other != me && other->IsAlive() && other->IsInCombat() && other->GetHealth() > 1)
                Unit::DealDamage(killer, other, std::min(other->GetHealth() - 1, other->CountPctFromMaxHealth(33)),
                    nullptr, DIRECT_DAMAGE, SPELL_SCHOOL_MASK_SHADOW, nullptr, false);
    }

private:
    static constexpr uint32 SPELL_DARK_BLOOD = 141665;
    static constexpr float SplashRange = 10.0f;
};

// 70691 - Mouth of Terror
struct npc_dhp_mouth_of_terror : public ExcavationAI
{
    npc_dhp_mouth_of_terror(Creature* creature) : ExcavationAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_HOWL_OF_HORROR, 3s, 8s);
    }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        DoCastSelf(SPELL_HOWL_OF_HORROR);
        _events.ScheduleEvent(EVENT_HOWL_OF_HORROR, 14s, 18s);
    }

private:
    static constexpr uint32 SPELL_HOWL_OF_HORROR = 142152;
    static constexpr uint32 EVENT_HOWL_OF_HORROR = 1;
};

// 71123 - Echo of Y'Shaarj, on the goblin who touched the heart
struct npc_dhp_echo_of_yshaarj : public BossAI
{
    enum Texts
    {
        SAY_BLOOD                   = 0,
        SAY_DEATH                   = 2,

        SAY_NORUSHEN_POWER          = 1             // 71246
    };

    enum Spells
    {
        SPELL_VEIL_OF_DARKNESS      = 142201,
        SPELL_MALEVOLENT_FORCE      = 142840
    };

    enum Events
    {
        EVENT_VEIL_OF_DARKNESS      = 1,
        EVENT_MALEVOLENT_FORCE
    };

    npc_dhp_echo_of_yshaarj(Creature* creature) : BossAI(creature, DATA_ECHO)
    {
        me->setActive(true);
    }

    void Reset() override
    {
        BossAI::Reset();
        ScheduleHealthCheckEvent(50, [this] { CallBloods(); });
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_VEIL_OF_DARKNESS, 5s);
        events.ScheduleEvent(EVENT_MALEVOLENT_FORCE, 9s);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        if (Creature* norushen = instance->GetCreature(DATA_NORUSHEN))
            DCPandaria::SayIfText(norushen, SAY_NORUSHEN_POWER);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* killer) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        Talk(SAY_DEATH);
        BossAI::JustDied(killer);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() == NPC_MALEVOLENT_FORCE)
            return;

        if (Unit* victim = me->GetVictim())
            summon->AI()->AttackStart(victim);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_VEIL_OF_DARKNESS:
                DoCastSelf(SPELL_VEIL_OF_DARKNESS);
                events.ScheduleEvent(EVENT_VEIL_OF_DARKNESS, 11s, 14s);
                break;
            case EVENT_MALEVOLENT_FORCE:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                    DoCast(target, SPELL_MALEVOLENT_FORCE);
                events.ScheduleEvent(EVENT_MALEVOLENT_FORCE, 11s, 13s);
                break;
            default:
                break;
        }
    }

private:
    struct Pool
    {
        uint32 Entry;
        uint32 Players;                             // comes when the group has at least so many
        Position Where;
    };

    void CallBloods()
    {
        static Pool const Pools[] =
        {
            { NPC_BLOOD_OF_YSHAARJ, 1, { 769.3f, 1139.3f, 357.8f, 4.18f } },
            { NPC_QUIVERING_BLOOD,  1, { 770.1f, 1145.0f, 357.8f, 0.0f  } },
            { NPC_QUIVERING_BLOOD,  1, { 776.2f, 1147.4f, 357.8f, 0.0f  } },
            { NPC_QUIVERING_BLOOD,  1, { 775.7f, 1139.0f, 357.8f, 0.0f  } },
            { NPC_BLOOD_OF_YSHAARJ, 2, { 778.9f, 1150.2f, 357.8f, 4.10f } },
            { NPC_QUIVERING_BLOOD,  2, { 774.6f, 1149.3f, 357.8f, 0.0f  } },
            { NPC_QUIVERING_BLOOD,  2, { 779.2f, 1144.3f, 357.8f, 0.0f  } },
            { NPC_MOUTH_OF_TERROR,  3, { 774.5f, 1143.0f, 357.8f, 4.78f } },
            { NPC_BLOOD_OF_YSHAARJ, 3, { 768.5f, 1148.3f, 357.8f, 5.40f } },
            { NPC_QUIVERING_BLOOD,  3, { 770.4f, 1141.6f, 357.8f, 0.0f  } },
            { NPC_QUIVERING_BLOOD,  3, { 771.3f, 1148.2f, 357.8f, 0.0f  } }
        };

        Talk(SAY_BLOOD);
        uint32 const players = std::clamp<uint32>(me->GetMap()->GetPlayersCountExceptGMs(), 1,
            DCPandaria::ScenarioMaxPlayers);
        for (Pool const& pool : Pools)
            if (pool.Players <= players)
                me->SummonCreature(pool.Entry, pool.Where, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10 * IN_MILLISECONDS);
    }
};

// 873000 - Malevolent Force: a dark spot on the ground
struct npc_dhp_malevolent_force : public ScriptedAI
{
    npc_dhp_malevolent_force(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_MALEVOLENT_FORCE_AURA, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }

private:
    static constexpr uint32 SPELL_MALEVOLENT_FORCE_AURA = 142203;
};
}

void AddSC_dark_heart_of_pandaria()
{
    using namespace DarkHeartOfPandaria;

    new npc_dhp_grizzle_gearslip();
    RegisterDHPCreatureAI(npc_dhp_earthborn_hatred);
    RegisterDHPCreatureAI(npc_dhp_fiery_anger);
    RegisterDHPCreatureAI(npc_dhp_urtharges);
    RegisterDHPCreatureAI(npc_dhp_blood_of_yshaarj);
    RegisterDHPCreatureAI(npc_dhp_mouth_of_terror);
    RegisterDHPCreatureAI(npc_dhp_echo_of_yshaarj);
    RegisterDHPCreatureAI(npc_dhp_malevolent_force);
}
