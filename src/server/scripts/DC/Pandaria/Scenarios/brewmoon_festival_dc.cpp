/*
 * Brewmoon Festival (map 1051): the brewmaster, his helpers and the enemies of Binan Village.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/BrewmoonFestival/brewmoon_festival.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_bmf_brewmaster_boof            creature 64901
 *   npc_bmf_mistweaver                 creature 65295 (Mistweaver Nian)
 *   npc_bmf_den_mother_moof            creature 63518
 *   npc_bmf_water_spirit               creature 63519
 *   npc_bmf_li_te                      creature 63520
 *   npc_bmf_waterspout                 creature 872400
 *   npc_bmf_saurok                     creature 63521
 *   npc_bmf_karsar                     creature 63529
 *   npc_bmf_raider                     creatures 63526 (Flamecaller), 63527 (Yaungol) and 64165 (Outrunner)
 *   npc_bmf_war_yeti                   creature 64185
 *   npc_bmf_qobi                       creature 63528
 *   npc_bmf_fire_line                  creature 64265
 *   npc_bmf_oil_slick                  creature 64271
 *
 * DC deltas vs LoA:
 *   * Den Mother Moof digs by herself (MoP: she rides an invisible vehicle of dirt).
 *   * Li Te's Water Shell takes a tenth of his health in damage and heals him if it holds. A waterspout he touches
 *     breaks it (MoP: he cannot be hurt at all until a player has pushed him into one with a click).
 *   * Leaps are done by the script: the impact comes where the creature lands.
 *   * Qobi's fire sets the oil on the ground alight. His axes are not there to be picked up.
 *   * Mistweaver Nian heals everybody who stands beside her (MoP: healing spheres to walk into as well).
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
#include "SpellInfo.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "brewmoon_festival_dc.h"
#include "pandaria_scenario.h"
#include <cmath>

namespace BrewmoonFestival
{
// 64901 - Brewmaster Boof
class npc_bmf_brewmaster_boof : public CreatureScript
{
public:
    npc_bmf_brewmaster_boof() : CreatureScript("npc_bmf_brewmaster_boof") { }

    struct npc_bmf_brewmaster_boofAI : public ScriptedAI
    {
        npc_bmf_brewmaster_boofAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
            me->setActive(true);
        }

        void EnterEvadeMode(EvadeReason /*why*/) override { }
        void UpdateAI(uint32 /*diff*/) override { }
    };

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);

        InstanceScript* instance = creature->GetInstanceScript();
        if (instance && instance->GetData(DATA_READY))
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "We are ready, Boof.", GOSSIP_SENDER_MAIN, ActionReady);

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
        return GetBMFAI<npc_bmf_brewmaster_boofAI>(creature);
    }

private:
    static uint32 const ActionReady = GOSSIP_ACTION_INFO_DEF + 1;
    static uint32 const ActionLeave = GOSSIP_ACTION_INFO_DEF + 2;
};

// 65295 - Mistweaver Nian
struct npc_bmf_mistweaver : public ScriptedAI
{
    static constexpr uint32 SPELL_MISTWEAVING = 125125;

    npc_bmf_mistweaver(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        _scheduler.Schedule(2s, [this](TaskContext context)
        {
            if (IsSomebodyWounded())
                me->CastSpell(me, SPELL_MISTWEAVING, true);
            context.Repeat(2s);
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    bool IsSomebodyWounded() const
    {
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player const* player = ref.GetSource())
                if (player->IsAlive() && player->GetHealthPct() < 95.0f && me->IsWithinDistInMap(player, 8.0f))
                    return true;

        return false;
    }

    TaskScheduler _scheduler;
};

// What every fighter here does: one event after the other, then a swing
struct FighterAI : public ScriptedAI
{
    FighterAI(Creature* creature) : ScriptedAI(creature) { }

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

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == PointLeap && me->IsAlive())
            Landed();
    }

protected:
    virtual void ExecuteEvent(uint32 eventId) = 0;

    // Where a leap ends
    virtual void Landed() { }

    void Leap(float range)
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, range, true);
        if (!target)
            target = me->GetVictim();
        if (target)
            me->GetMotionMaster()->MoveJump(target->GetPosition(), 20.0f, 12.0f, PointLeap);
    }

    EventMap _events;

private:
    static constexpr uint32 PointLeap = 1;
};

// The bosses show their health in a frame.
struct FestivalBossAI : public BossAI
{
    FestivalBossAI(Creature* creature, uint32 bossId) : BossAI(creature, bossId) { }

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

protected:
    Unit* SomebodyWithin(float range)
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, range, true);
        return target ? target : me->GetVictim();
    }
};

// 63518 - Den Mother Moof
struct npc_bmf_den_mother_moof : public FestivalBossAI
{
    enum Texts
    {
        EMOTE_BURROW                = 0
    };

    enum Spells
    {
        SPELL_BURROW                = 124359,
        SPELL_TWIRLWIND             = 124378
    };

    enum Events
    {
        EVENT_TWIRLWIND             = 1,
        EVENT_DIG,
        EVENT_COME_UP
    };

    npc_bmf_den_mother_moof(Creature* creature) : FestivalBossAI(creature, DATA_MOOF) { }

    void Reset() override
    {
        ComeUp();
        FestivalBossAI::Reset();
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_TWIRLWIND, 5s);
        ScheduleHealthCheckEvent({ 70, 35 }, [this]
        {
            Talk(EMOTE_BURROW);
            DoCastSelf(SPELL_BURROW);
        }, false);
    }

    // At the end of the cast
    void SpellHitTarget(Unit* /*target*/, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_BURROW || !me->IsAlive())
            return;

        me->SetDisplayId(DisplayMovingEarth);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        events.CancelEvent(EVENT_TWIRLWIND);
        events.ScheduleEvent(EVENT_DIG, 200ms);
        events.ScheduleEvent(EVENT_COME_UP, 9s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_TWIRLWIND:
                DoCastSelf(SPELL_TWIRLWIND);
                events.ScheduleEvent(EVENT_TWIRLWIND, 13s, 16s);
                break;
            case EVENT_DIG:
                me->SummonCreature(NPC_DIRTY_VIRMEN, me->GetPosition(), TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                    10 * IN_MILLISECONDS);
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                    me->GetMotionMaster()->MovePoint(0, target->GetPosition());
                events.ScheduleEvent(EVENT_DIG, 2s);
                break;
            case EVENT_COME_UP:
                events.CancelEvent(EVENT_DIG);
                ComeUp();
                DoCastSelf(SPELL_TWIRLWIND);
                events.ScheduleEvent(EVENT_TWIRLWIND, 13s, 16s);
                break;
            default:
                break;
        }
    }

private:
    static constexpr uint32 DisplayMovingEarth = 38795;     // the look of MoP's Burrow Vehicle (63741)

    void ComeUp()
    {
        if (!me->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
            return;

        me->RestoreDisplayId();
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
    }
};

// 63519 - Water Spirit
struct npc_bmf_water_spirit : public FighterAI
{
    static constexpr uint32 SPELL_WATER_BOLT = 124654;
    static constexpr uint32 EVENT_WATER_BOLT = 1;

    npc_bmf_water_spirit(Creature* creature) : FighterAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_WATER_BOLT, 1s, 4s);
    }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        DoCastVictim(SPELL_WATER_BOLT);
        _events.ScheduleEvent(EVENT_WATER_BOLT, 6s, 9s);
    }
};

// 63520 - Li Te
struct npc_bmf_li_te : public FestivalBossAI
{
    enum Texts
    {
        EMOTE_WATER_SHELL           = 0
    };

    enum Spells
    {
        SPELL_WATER_BOLT            = 124654,
        SPELL_WATER_SHELL           = 124653
    };

    enum Events
    {
        EVENT_WATER_BOLT            = 1,
        EVENT_WATER_SHELL,
        EVENT_LOOK_AT_SHELL
    };

    npc_bmf_li_te(Creature* creature) : FestivalBossAI(creature, DATA_LI_TE)
    {
        // Above the lake until his spirits are dead
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_COME_DOWN || !me->IsAlive())
            return;

        me->setActive(true);
        me->SetHomePosition(LakeCenter);
        me->GetMotionMaster()->MovePoint(0, LakeCenter, FORCED_MOVEMENT_NONE, 0.0f, false);
        _always.Schedule(3s, [this](TaskContext const& /*context*/)
        {
            me->SetImmuneToAll(false);
            me->SetReactState(REACT_AGGRESSIVE);
        });
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_WATER_BOLT, 3s);
        events.ScheduleEvent(EVENT_WATER_SHELL, 7s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_WATER_BOLT:
                DoCast(SomebodyWithin(45.0f), SPELL_WATER_BOLT);
                events.ScheduleEvent(EVENT_WATER_BOLT, 6s, 9s);
                break;
            case EVENT_WATER_SHELL:
                Talk(EMOTE_WATER_SHELL);
                me->CastCustomSpell(SPELL_WATER_SHELL, SPELLVALUE_BASE_POINT0, int32(me->CountPctFromMaxHealth(10)),
                    me, true);
                SummonSpout();
                _shellTime = 0;
                events.ScheduleEvent(EVENT_LOOK_AT_SHELL, 1s);
                events.ScheduleEvent(EVENT_WATER_SHELL, 20s);
                break;
            case EVENT_LOOK_AT_SHELL:
                LookAtShell();
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _always.Update(diff);
        FestivalBossAI::UpdateAI(diff);
    }

private:
    static constexpr uint32 LongestShell = 12;              // seconds
    static constexpr float SpoutRange = 6.0f;

    void SummonSpout()
    {
        float const angle = frand(0.0f, 2.0f * float(M_PI));
        Position where = LakeCenter;
        where.m_positionX += 9.0f * std::cos(angle);
        where.m_positionY += 9.0f * std::sin(angle);
        me->SummonCreature(NPC_WATERSPOUT, where, TEMPSUMMON_TIMED_DESPAWN, 20 * IN_MILLISECONDS);
    }

    void LookAtShell()
    {
        if (!me->HasAura(SPELL_WATER_SHELL))
            return;

        Creature* spout = me->FindNearestCreature(NPC_WATERSPOUT, SpoutRange);
        if (!spout && ++_shellTime < LongestShell)
        {
            events.ScheduleEvent(EVENT_LOOK_AT_SHELL, 1s);
            return;
        }

        me->RemoveAurasDueToSpell(SPELL_WATER_SHELL);
        if (spout)
            spout->DespawnOrUnsummon();
        else
            me->ModifyHealth(int32(me->CountPctFromMaxHealth(8)));
    }

    uint32 _shellTime = 0;
    TaskScheduler _always;                          // runs outside the fight as well
};

// 872400 - Waterspout: throws up whoever stands in it
struct npc_bmf_waterspout : public ScriptedAI
{
    static constexpr uint32 SPELL_WATERSPOUT = 948400;

    npc_bmf_waterspout(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->CastSpell(me, SPELL_WATERSPOUT, true);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 63521 - Disturbed Saurok
struct npc_bmf_saurok : public FighterAI
{
    static constexpr uint32 SPELL_GASH = 126815;
    static constexpr uint32 EVENT_GASH = 1;

    npc_bmf_saurok(Creature* creature) : FighterAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_GASH, 2s, 3s);
    }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        DoCastVictim(SPELL_GASH);
        _events.ScheduleEvent(EVENT_GASH, 3s, 5s);
    }
};

// 63529 - Karsar the Bloodletter
struct npc_bmf_karsar : public FestivalBossAI
{
    enum Spells
    {
        SPELL_BLOODLETTING          = 124341,
        SPELL_ENRAGE                = 8599
    };

    static constexpr uint32 EVENT_BLOODLETTING = 1;

    npc_bmf_karsar(Creature* creature) : FestivalBossAI(creature, DATA_KARSAR) { }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_BLOODLETTING, 3s);
        ScheduleHealthCheckEvent(30, [this] { DoCastSelf(SPELL_ENRAGE, true); });
    }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        DoCastVictim(SPELL_BLOODLETTING);
        events.ScheduleEvent(EVENT_BLOODLETTING, 4s);
    }
};

// 63526 - Bataari Flamecaller, 63527 - Bataari Yaungol, 64165 - Bataari Outrunner
struct npc_bmf_raider : public FighterAI
{
    enum Spells
    {
        SPELL_FIREBALL              = 125289,
        SPELL_FLAME_SHELL           = 125292,
        SPELL_CLEAVE                = 125299,
        SPELL_HEROIC_LEAP           = 125303,
        SPELL_QUICKEN               = 125298
    };

    enum Events
    {
        EVENT_FIREBALL              = 1,
        EVENT_FLAME_SHELL,
        EVENT_CLEAVE,
        EVENT_HEROIC_LEAP,
        EVENT_QUICKEN
    };

    npc_bmf_raider(Creature* creature) : FighterAI(creature) { }

    void AttackStart(Unit* who) override
    {
        if (me->GetEntry() == NPC_BATAARI_FLAMECALLER)
            AttackStartCaster(who, 20.0f);
        else
            FighterAI::AttackStart(who);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        switch (me->GetEntry())
        {
            case NPC_BATAARI_FLAMECALLER:
                _events.ScheduleEvent(EVENT_FIREBALL, 500ms, 2s);
                _events.ScheduleEvent(EVENT_FLAME_SHELL, 6s, 10s);
                break;
            case NPC_BATAARI_YAUNGOL:
                _events.ScheduleEvent(EVENT_HEROIC_LEAP, 1s, 5s);
                _events.ScheduleEvent(EVENT_CLEAVE, 5s, 8s);
                break;
            case NPC_BATAARI_OUTRUNNER:
                _events.ScheduleEvent(EVENT_QUICKEN, 0ms);
                break;
            default:
                break;
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FIREBALL:
                DoCastVictim(SPELL_FIREBALL);
                _events.ScheduleEvent(EVENT_FIREBALL, 4500ms, 6s);
                break;
            case EVENT_FLAME_SHELL:
                DoCastSelf(SPELL_FLAME_SHELL);
                _events.ScheduleEvent(EVENT_FLAME_SHELL, 25s);
                break;
            case EVENT_CLEAVE:
                DoCastVictim(SPELL_CLEAVE);
                _events.ScheduleEvent(EVENT_CLEAVE, 7s, 10s);
                break;
            case EVENT_HEROIC_LEAP:
                Leap(30.0f);
                _events.ScheduleEvent(EVENT_HEROIC_LEAP, 14s, 18s);
                break;
            case EVENT_QUICKEN:
                DoCastSelf(SPELL_QUICKEN, true);
                _events.ScheduleEvent(EVENT_QUICKEN, 2500ms);
                break;
            default:
                break;
        }
    }

    void Landed() override
    {
        DoCastSelf(SPELL_HEROIC_LEAP, true);
    }
};

// 64185 - Bataari War Yeti
struct npc_bmf_war_yeti : public FighterAI
{
    enum Spells
    {
        SPELL_YETI_SMASH            = 125331,
        SPELL_GROUND_SLAM           = 125315
    };

    enum Events
    {
        EVENT_YETI_SMASH            = 1,
        EVENT_GROUND_SLAM
    };

    npc_bmf_war_yeti(Creature* creature) : FighterAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_YETI_SMASH, 3s, 5s);
        _events.ScheduleEvent(EVENT_GROUND_SLAM, 8s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_YETI_SMASH:
                Leap(30.0f);
                _events.ScheduleEvent(EVENT_YETI_SMASH, 9s, 12s);
                break;
            case EVENT_GROUND_SLAM:
                DoCastSelf(SPELL_GROUND_SLAM);
                _events.ScheduleEvent(EVENT_GROUND_SLAM, 14s, 18s);
                break;
            default:
                break;
        }
    }

    void Landed() override
    {
        DoCastSelf(SPELL_YETI_SMASH, true);
    }
};

// 63528 - Warbringer Qobi
struct npc_bmf_qobi : public FestivalBossAI
{
    enum Texts
    {
        EMOTE_FIRE_LINE             = 0
    };

    enum Spells
    {
        SPELL_CLEAVE                = 125299,
        SPELL_THROW_OIL             = 125413,
        SPELL_FIRE_LINE             = 125392
    };

    enum Events
    {
        EVENT_CLEAVE                = 1,
        EVENT_THROW_OIL,
        EVENT_FIRE_LINE
    };

    npc_bmf_qobi(Creature* creature) : FestivalBossAI(creature, DATA_QOBI)
    {
        // Nobody stops him on his way into the village.
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->setActive(true);
    }

    void MovementInform(uint32 type, uint32 /*id*/) override
    {
        if (type != POINT_MOTION_TYPE || !me->IsImmuneToPC())
            return;

        me->SetImmuneToAll(false);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void JustEngagedWith(Unit* who) override
    {
        me->Dismount();
        FestivalBossAI::JustEngagedWith(who);
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_CLEAVE, 4s);
        events.ScheduleEvent(EVENT_THROW_OIL, 7s);
        events.ScheduleEvent(EVENT_FIRE_LINE, 11s);
    }

    void OnSpellStart(SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_FIRE_LINE)
            return;

        if (Unit const* victim = me->GetVictim())
            _fireAngle = me->GetAngle(victim);
        else
            _fireAngle = me->GetOrientation();
    }

    // At the end of the cast the fires run out from him, along the line he has aimed at.
    void SpellHitTarget(Unit* /*target*/, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_FIRE_LINE)
            return;

        Position const from = me->GetPosition();
        for (uint32 i = 0; i < FiresInLine; ++i)
            scheduler.Schedule(Milliseconds(i * 150), [this, from, i](TaskContext const& /*context*/)
            {
                float const distance = 5.0f + 4.0f * i;
                Position where = from;
                where.m_positionX += distance * std::cos(_fireAngle);
                where.m_positionY += distance * std::sin(_fireAngle);
                where.m_positionZ = me->GetMapHeight(where.GetPositionX(), where.GetPositionY(),
                    from.GetPositionZ() + 5.0f);
                if (std::fabs(where.GetPositionZ() - from.GetPositionZ()) < 8.0f)
                    me->SummonCreature(NPC_FIRE_LINE, where, TEMPSUMMON_TIMED_DESPAWN, 9 * IN_MILLISECONDS);
            });
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CLEAVE:
                DoCastVictim(SPELL_CLEAVE);
                events.ScheduleEvent(EVENT_CLEAVE, 7s, 9s);
                break;
            case EVENT_THROW_OIL:
                DoCast(SomebodyWithin(60.0f), SPELL_THROW_OIL);
                events.ScheduleEvent(EVENT_THROW_OIL, 11s, 14s);
                break;
            case EVENT_FIRE_LINE:
                Talk(EMOTE_FIRE_LINE);
                DoCastSelf(SPELL_FIRE_LINE);
                events.ScheduleEvent(EVENT_FIRE_LINE, 16s);
                break;
            default:
                break;
        }
    }

private:
    static constexpr uint32 FiresInLine = 9;

    float _fireAngle = 0.0f;
};

// 64265 - Fire Line
struct npc_bmf_fire_line : public ScriptedAI
{
    static constexpr uint32 SPELL_FIRE_LINES = 948401;

    npc_bmf_fire_line(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->CastSpell(me, SPELL_FIRE_LINES, true);
        if (Creature* slick = me->FindNearestCreature(NPC_OIL_SLICK, 7.0f))
            slick->AI()->DoAction(ACTION_BURN);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 64271 - Oil Slick: slows whoever walks through it, and burns
struct npc_bmf_oil_slick : public ScriptedAI
{
    static constexpr uint32 SPELL_OIL_SLICK = 125418;

    npc_bmf_oil_slick(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->CastSpell(me, SPELL_OIL_SLICK, true);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_BURN || _isBurning)
            return;

        _isBurning = true;
        me->SummonCreature(NPC_FIRE_LINE, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 9 * IN_MILLISECONDS);
        me->DespawnOrUnsummon(500ms);
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    bool _isBurning = false;
};
}

void AddSC_brewmoon_festival()
{
    using namespace BrewmoonFestival;

    new npc_bmf_brewmaster_boof();
    RegisterBMFCreatureAI(npc_bmf_mistweaver);
    RegisterBMFCreatureAI(npc_bmf_den_mother_moof);
    RegisterBMFCreatureAI(npc_bmf_water_spirit);
    RegisterBMFCreatureAI(npc_bmf_li_te);
    RegisterBMFCreatureAI(npc_bmf_waterspout);
    RegisterBMFCreatureAI(npc_bmf_saurok);
    RegisterBMFCreatureAI(npc_bmf_karsar);
    RegisterBMFCreatureAI(npc_bmf_raider);
    RegisterBMFCreatureAI(npc_bmf_war_yeti);
    RegisterBMFCreatureAI(npc_bmf_qobi);
    RegisterBMFCreatureAI(npc_bmf_fire_line);
    RegisterBMFCreatureAI(npc_bmf_oil_slick);
}
