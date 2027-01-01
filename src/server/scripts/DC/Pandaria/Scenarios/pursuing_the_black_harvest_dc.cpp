/*
 * Pursuing the Black Harvest (map 1112): the Ashtongue, the souls, the demons and the two warlocks.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/IsleOfThunder/pursuing_the_black_harvest.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_pbh_ashtongue                  creatures 68096 (Primalist) and 68129 (Shaman)
 *   npc_pbh_akama                      creature 68137
 *   npc_pbh_soul_fragment              creatures 68139 (Suffering) and 68140 (Hungering Soul Fragment)
 *   npc_pbh_essence_of_order           creature 68151
 *   npc_pbh_demon                      creatures 68173 to 68176, 68205 and 68206 (the demons of the temple), 70071 and
 *                                      70072 (Kanrethad's imps and felhunters)
 *   npc_pbh_kanrethad                  creature 69964
 *   npc_pbh_pit_lord                   creature 70075
 *   npc_pbh_jubeka                     creature 70166
 *   spell_pbh_enslave_pit_lord         Enslave Demon: 1098, 11725, 11726, 61191
 *
 * DC deltas vs LoA:
 *   * The Ashtongue yield instead of dying: Akama takes no murderers along.
 *   * Kanrethad's pit lord is enslaved by a warlock with his own spell. Without one, or when he waits too long, Jubeka
 *     takes it. The pit lord breaks the Cataclysm with its charge: a button for the warlock, by itself for Jubeka.
 *   * Chaos Bolt strikes a marked place. MoP kills whoever it is cast at, unless he is behind a gateway.
 *   * No Doom Lord, no Soul Shards for the enemy, no seduced players at the end: nobody but a warlock has an
 *     answer to them.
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
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "pandaria_scenario.h"
#include "pursuing_the_black_harvest_dc.h"
#include <algorithm>
#include <cmath>

namespace BlackHarvest
{
uint32 GetStageOf(Creature const* creature)
{
    InstanceScript const* instance = creature->GetInstanceScript();
    return instance ? instance->GetData(DATA_STAGE) : uint32(STAGE_ENTER);
}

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

// 68096, 68129 - Ashtongue Primalist, Ashtongue Shaman
struct npc_pbh_ashtongue : public FighterAI
{
    enum Texts
    {
        SAY_LEAVE_NOW               = 0,        // the primalist
        SAY_I_YIELD                 = 20
    };

    enum Spells
    {
        SPELL_NETTED                = 134111,
        SPELL_MULTI_SHOT            = 949400,
        SPELL_HEX                   = 134202,
        SPELL_LIGHTNING_BOLT        = 949401
    };

    enum Events
    {
        EVENT_NETTED                = 1,
        EVENT_MULTI_SHOT,
        EVENT_HEX,
        EVENT_LIGHTNING_BOLT
    };

    npc_pbh_ashtongue(Creature* creature) : FighterAI(creature) { }

    void InitializeAI() override
    {
        FighterAI::InitializeAI();
        if (GetStageOf(me) > STAGE_ENTER)
            MakePeace();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_MAKE_PEACE && !_hasYielded)
            MakePeace();
    }

    void AttackStart(Unit* who) override
    {
        if (me->GetEntry() == NPC_ASHTONGUE_SHAMAN)
            AttackStartCaster(who, 20.0f);
        else
            FighterAI::AttackStart(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (me->GetEntry() == NPC_ASHTONGUE_SHAMAN)
        {
            _events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 500ms);
            _events.ScheduleEvent(EVENT_HEX, 3s, 6s);
            return;
        }

        if (roll_chance_i(50))
            DCPandaria::SayIfText(me, SAY_LEAVE_NOW, who);
        _events.ScheduleEvent(EVENT_NETTED, 2s, 4s);
        _events.ScheduleEvent(EVENT_MULTI_SHOT, 4s, 6s);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        FighterAI::DamageTaken(attacker, damage, type, school);
        if (_hasYielded)
            damage = 0;
        else if (me->HealthBelowPctDamaged(12, damage))
        {
            damage = std::min(damage, me->GetHealth() - 1);
            _hasYielded = true;
        }
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (!_hasYielded)
            FighterAI::EnterEvadeMode(why);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_hasYielded)
        {
            FighterAI::UpdateAI(diff);
            return;
        }

        if (_isPeaceful)
            return;

        MakePeace();
        me->SetStandState(UNIT_STAND_STATE_KNEEL);
        DCPandaria::SayIfText(me, SAY_I_YIELD);
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_NETTED:
                DoCast(SomebodyElse(30.0f), SPELL_NETTED);
                _events.ScheduleEvent(EVENT_NETTED, 14s, 18s);
                break;
            case EVENT_MULTI_SHOT:
                DoCastVictim(SPELL_MULTI_SHOT);
                _events.ScheduleEvent(EVENT_MULTI_SHOT, 7s, 9s);
                break;
            case EVENT_HEX:
                DoCast(SomebodyElse(30.0f), SPELL_HEX);
                _events.ScheduleEvent(EVENT_HEX, 14s, 18s);
                break;
            case EVENT_LIGHTNING_BOLT:
                DoCastVictim(SPELL_LIGHTNING_BOLT);
                _events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 3s);
                break;
            default:
                break;
        }
    }

private:
    // Akama has called them off, or it has had enough.
    void MakePeace()
    {
        _isPeaceful = true;
        _events.Reset();
        me->SetReactState(REACT_PASSIVE);
        me->CombatStop(true);
        if (_hasYielded)
        {
            // It kneels where it was beaten. One that was still fighting goes home by itself: it finds no victim.
            EngagementOver();
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveIdle();
        }
        me->SetFaction(FACTION_FRIENDLY);
        me->SetImmuneToAll(true);
    }

    bool _hasYielded = false;
    bool _isPeaceful = false;
};

// 68137 - Akama. The instance script leads him.
struct npc_pbh_akama : public ScriptedAI
{
    npc_pbh_akama(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->setActive(true);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_AKAMA_ARRIVED, id);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};

// 68139, 68140 - Suffering Soul Fragment, Hungering Soul Fragment
struct npc_pbh_soul_fragment : public FighterAI
{
    enum Spells
    {
        SPELL_SHADOW_BOLT           = 949402,
        SPELL_SOUL_BLAST            = 949403,
        SPELL_SOULRIFT              = 134208,
        SPELL_DRAIN_LIFE            = 949411
    };

    enum Events
    {
        EVENT_SHADOW_BOLT           = 1,
        EVENT_SOUL_BLAST,
        EVENT_SOULRIFT,
        EVENT_DRAIN_LIFE
    };

    npc_pbh_soul_fragment(Creature* creature) : FighterAI(creature), _summons(creature) { }

    void Reset() override
    {
        FighterAI::Reset();
        _summons.DespawnAll();
        _hasCalled = false;
    }

    void AttackStart(Unit* who) override
    {
        if (me->GetEntry() == NPC_SUFFERING_SOUL)
            AttackStartCaster(who, 15.0f);
        else
            FighterAI::AttackStart(who);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (me->GetEntry() == NPC_HUNGERING_SOUL)
        {
            _events.ScheduleEvent(EVENT_DRAIN_LIFE, 1s, 3s);
            return;
        }

        _events.ScheduleEvent(EVENT_SHADOW_BOLT, 500ms);
        _events.ScheduleEvent(EVENT_SOULRIFT, 3s, 5s);
        _events.ScheduleEvent(EVENT_SOUL_BLAST, 4s, 7s);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        FighterAI::DamageTaken(attacker, damage, type, school);
        if (me->GetEntry() == NPC_SUFFERING_SOUL && !_hasCalled && me->HealthBelowPctDamaged(50, damage)
            && me->IsEngaged())
        {
            _hasCalled = true;
            _mustCall = true;
        }
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
        DoZoneInCombat(summon, 40.0f);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void UpdateAI(uint32 diff) override
    {
        // The hungering ones come out of its pain.
        if (_mustCall)
        {
            _mustCall = false;
            for (uint32 i = 0; i < 2; ++i)
                me->SummonCreature(NPC_HUNGERING_SOUL, me->GetNearPosition(3.0f, i ? 1.6f : -1.6f),
                    TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10 * IN_MILLISECONDS);
        }

        FighterAI::UpdateAI(diff);
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SHADOW_BOLT:
                DoCastVictim(SPELL_SHADOW_BOLT);
                _events.ScheduleEvent(EVENT_SHADOW_BOLT, 3s);
                break;
            case EVENT_SOUL_BLAST:
                DoCast(SomebodyElse(40.0f), SPELL_SOUL_BLAST);
                _events.ScheduleEvent(EVENT_SOUL_BLAST, 9s, 12s);
                break;
            case EVENT_SOULRIFT:
                if (!me->IsWithinMeleeRange(me->GetVictim()))
                {
                    _events.ScheduleEvent(EVENT_SOULRIFT, 2s);
                    break;
                }

                DoCastSelf(SPELL_SOULRIFT);
                _events.ScheduleEvent(EVENT_SOULRIFT, 11s, 14s);
                break;
            case EVENT_DRAIN_LIFE:
                DoCastVictim(SPELL_DRAIN_LIFE);
                _events.ScheduleEvent(EVENT_DRAIN_LIFE, 9s, 12s);
                break;
            default:
                break;
        }
    }

private:
    SummonList _summons;
    bool _hasCalled = false;
    bool _mustCall = false;
};

// 68151 - Essence of Order. It hovers unseen above the reliquary until the memory is over.
struct npc_pbh_essence_of_order : public BossAI
{
    enum Texts
    {
        SAY_NOT_FOR_YOU             = 0,
        SAY_DIE                     = 1,
        SAY_HAVE_THEM               = 2,
        SAY_NOT_FOR_WARLOCKS        = 20,
        EMOTE_SPELLFLAME            = 21,
        EMOTE_HELLFIRE              = 22
    };

    enum Spells
    {
        SPELL_SPELLFLAME            = 134234,       // the cast
        SPELL_SPELLFLAME_PATCH      = 134235,
        SPELL_HELLFIRE              = 134225
    };

    enum Events
    {
        EVENT_SPELLFLAME            = 1,
        EVENT_HELLFIRE
    };

    npc_pbh_essence_of_order(Creature* creature) : BossAI(creature, DATA_ESSENCE) { }

    void InitializeAI() override
    {
        BossAI::InitializeAI();
        if (!me->IsAlive())
            return;

        me->SetVisible(false);
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->SetDisableGravity(true);
        if (GetStageOf(me) >= STAGE_ESSENCE)
            ComeDown();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_REVEAL && !_hasCome)
            ComeDown();
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_SPELLFLAME, 5s);
        events.ScheduleEvent(EVENT_HELLFIRE, 13s);
        ScheduleHealthCheckEvent(50, [this] { _mustFreeImps = true; });
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_DIE);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        _mustFreeImps = false;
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
            case EVENT_SPELLFLAME:
            {
                Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 30.0f, true, false);
                if (!target)
                    target = me->GetVictim();

                Talk(EMOTE_SPELLFLAME);
                DrawFlames(me->GetAngle(target), me->GetExactDist2d(target));
                DoCast(target, SPELL_SPELLFLAME);
                events.ScheduleEvent(EVENT_SPELLFLAME, 14s, 16s);
                break;
            }
            case EVENT_HELLFIRE:
                Talk(EMOTE_HELLFIRE);
                DoCastSelf(SPELL_HELLFIRE);
                events.ScheduleEvent(EVENT_HELLFIRE, 24s, 28s);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _always.Update(diff);
        if (_mustFreeImps && me->IsEngaged())
        {
            _mustFreeImps = false;
            FreeImps();
        }

        BossAI::UpdateAI(diff);
    }

private:
    void ComeDown()
    {
        _hasCome = true;
        me->setActive(true);
        me->SetVisible(true);
        me->SetHomePosition(Floor);
        me->GetMotionMaster()->MovePoint(0, Floor, FORCED_MOVEMENT_NONE, 5.0f, false);

        Player const* warlock = FindWarlock(me->GetMap(), false);
        DCPandaria::SayIfText(me, warlock ? SAY_NOT_FOR_WARLOCKS : SAY_NOT_FOR_YOU, warlock);

        _always.Schedule(4s, [this](TaskContext const& /*context*/)
        {
            me->SetDisableGravity(false);
            me->SetImmuneToAll(false);
            me->SetReactState(REACT_AGGRESSIVE);
            DoZoneInCombat(nullptr, 60.0f);
        });
    }

    // One patch after the other, away from it through the place where the target stands now. The line is 8 yards wide.
    void DrawFlames(float angle, float distance)
    {
        float const gap = 4.0f;
        uint32 const patches = std::clamp<uint32>(uint32(distance / gap) + 2, 4, 9);
        for (uint32 i = 1; i <= patches; ++i)
        {
            float const x = me->GetPositionX() + std::cos(angle) * gap * float(i);
            float const y = me->GetPositionY() + std::sin(angle) * gap * float(i);
            me->m_Events.AddEventAtOffset([this, x, y]
            {
                if (me->IsAlive() && me->IsEngaged())
                    me->CastSpell(x, y, me->GetPositionZ(), SPELL_SPELLFLAME_PATCH, true);
            }, 900ms + Milliseconds(250 * i));
        }
    }

    void FreeImps()
    {
        Talk(SAY_HAVE_THEM);
        for (uint32 i = 0; i < 4; ++i)
            me->SummonCreature(NPC_FREED_IMP, me->GetNearPosition(8.0f, float(i) * 1.57f),
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10 * IN_MILLISECONDS);
    }

    static inline Position const Floor = { 498.9f, 198.0f, 95.3f, 4.71f };

    TaskScheduler _always;                          // runs outside the fight as well
    bool _hasCome = false;
    bool _mustFreeImps = false;
};

// 68173 to 68176, 68205, 68206, 70071, 70072 - the demons. Those of the temple are not there for anybody before the
// Essence of Order has freed them.
struct npc_pbh_demon : public FighterAI
{
    enum Spells
    {
        SPELL_FIREBOLT              = 134245,
        SPELL_FELFIRE_SHOCK         = 949410,
        SPELL_SHADOW_INFERNO        = 949404,
        SPELL_FEAR                  = 41150,        // stock: three seconds
        SPELL_DARK_MENDING          = 949405,
        SPELL_SHADOW_BOLT           = 949402,
        SPELL_SONIC_STRIKE          = 949406,
        SPELL_CLEAVE                = 15284,        // stock: 110 % of a swing
        SPELL_SHADOW_SHOCK          = 949407,
        SPELL_LASH_OF_PAIN          = 949409,
        SPELL_SEDUCTION             = 31865,        // stock: six seconds, damage breaks it
        SPELL_MELT_FLESH            = 949408,
        SPELL_FEL_FIREBOLT          = 138747,
        SPELL_SHADOW_BITE           = 138750
    };

    enum Events
    {
        EVENT_FIREBOLT              = 1,
        EVENT_FELFIRE_SHOCK,
        EVENT_SHADOW_INFERNO,
        EVENT_FEAR,
        EVENT_DARK_MENDING,
        EVENT_SHADOW_BOLT,
        EVENT_SONIC_STRIKE,
        EVENT_CLEAVE,
        EVENT_SHADOW_SHOCK,
        EVENT_LASH_OF_PAIN,
        EVENT_SEDUCTION,
        EVENT_MELT_FLESH,
        EVENT_FEL_FIREBOLT,
        EVENT_SHADOW_BITE
    };

    npc_pbh_demon(Creature* creature) : FighterAI(creature) { }

    void InitializeAI() override
    {
        FighterAI::InitializeAI();
        if (me->GetSpawnId() && GetStageOf(me) < STAGE_ESCAPE)
            Show(false);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_REVEAL && me->GetSpawnId())
            Show(true);
    }

    void AttackStart(Unit* who) override
    {
        switch (me->GetEntry())
        {
            case NPC_FREED_IMP:
            case NPC_UNBOUND_BONEMENDER:
            case NPC_WILD_IMP:
                AttackStartCaster(who, 18.0f);
                break;
            default:
                FighterAI::AttackStart(who);
                break;
        }
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        switch (me->GetEntry())
        {
            case NPC_FREED_IMP:
                _events.ScheduleEvent(EVENT_FIREBOLT, 500ms, 1500ms);
                _events.ScheduleEvent(EVENT_FELFIRE_SHOCK, 3s, 6s);
                break;
            case NPC_UNBOUND_NIGHTLORD:
                _events.ScheduleEvent(EVENT_SHADOW_INFERNO, 2s, 4s);
                _events.ScheduleEvent(EVENT_FEAR, 6s, 9s);
                break;
            case NPC_UNBOUND_BONEMENDER:
                _events.ScheduleEvent(EVENT_SHADOW_BOLT, 500ms);
                _events.ScheduleEvent(EVENT_DARK_MENDING, 3s, 5s);
                break;
            case NPC_UNBOUND_CENTURION:
                _events.ScheduleEvent(EVENT_CLEAVE, 2s, 3s);
                _events.ScheduleEvent(EVENT_SONIC_STRIKE, 4s, 6s);
                break;
            case NPC_UNBOUND_SUCCUBUS:
                _events.ScheduleEvent(EVENT_LASH_OF_PAIN, 1s, 2s);
                _events.ScheduleEvent(EVENT_SHADOW_SHOCK, 3s, 5s);
                _events.ScheduleEvent(EVENT_SEDUCTION, 4s, 8s);
                break;
            case NPC_UNBOUND_SHIVARRA:
                _events.ScheduleEvent(EVENT_CLEAVE, 2s, 4s);
                _events.ScheduleEvent(EVENT_MELT_FLESH, 4s, 6s);
                break;
            case NPC_WILD_IMP:
                _events.ScheduleEvent(EVENT_FEL_FIREBOLT, 500ms, 1500ms);
                break;
            case NPC_FELHUNTER:
                _events.ScheduleEvent(EVENT_SHADOW_BITE, 2s, 4s);
                break;
            default:
                break;
        }
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FIREBOLT:
                DoCastVictim(SPELL_FIREBOLT);
                _events.ScheduleEvent(EVENT_FIREBOLT, 2500ms, 3500ms);
                break;
            case EVENT_FELFIRE_SHOCK:
                DoCastVictim(SPELL_FELFIRE_SHOCK);
                _events.ScheduleEvent(EVENT_FELFIRE_SHOCK, 9s, 12s);
                break;
            case EVENT_SHADOW_INFERNO:
                DoCast(SomebodyElse(30.0f), SPELL_SHADOW_INFERNO);
                _events.ScheduleEvent(EVENT_SHADOW_INFERNO, 15s, 17s);
                break;
            case EVENT_FEAR:
                DoCastSelf(SPELL_FEAR);
                _events.ScheduleEvent(EVENT_FEAR, 18s, 22s);
                break;
            case EVENT_DARK_MENDING:
                if (Unit* ally = DoSelectLowestHpFriendly(30.0f, 90000))
                {
                    DoCast(ally, SPELL_DARK_MENDING);
                    _events.ScheduleEvent(EVENT_DARK_MENDING, 9s, 12s);
                }
                else
                    _events.ScheduleEvent(EVENT_DARK_MENDING, 2s);
                break;
            case EVENT_SHADOW_BOLT:
                DoCastVictim(SPELL_SHADOW_BOLT);
                _events.ScheduleEvent(EVENT_SHADOW_BOLT, 3s);
                break;
            case EVENT_SONIC_STRIKE:
                DoCastSelf(SPELL_SONIC_STRIKE);
                _events.ScheduleEvent(EVENT_SONIC_STRIKE, 10s, 13s);
                break;
            case EVENT_CLEAVE:
                DoCastVictim(SPELL_CLEAVE);
                _events.ScheduleEvent(EVENT_CLEAVE, 6s, 8s);
                break;
            case EVENT_SHADOW_SHOCK:
                DoCastVictim(SPELL_SHADOW_SHOCK);
                _events.ScheduleEvent(EVENT_SHADOW_SHOCK, 6s, 8s);
                break;
            case EVENT_LASH_OF_PAIN:
                DoCastVictim(SPELL_LASH_OF_PAIN);
                _events.ScheduleEvent(EVENT_LASH_OF_PAIN, 6s, 8s);
                break;
            case EVENT_SEDUCTION:
                // Nobody is left to break it when it is cast at the only one there.
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 15.0f, true, false))
                    me->CastSpell(target, SPELL_SEDUCTION, TRIGGERED_IGNORE_POWER_AND_REAGENT_COST);   // no mana
                _events.ScheduleEvent(EVENT_SEDUCTION, 22s, 30s);
                break;
            case EVENT_MELT_FLESH:
                DoCast(SomebodyElse(30.0f), SPELL_MELT_FLESH);
                _events.ScheduleEvent(EVENT_MELT_FLESH, 9s, 12s);
                break;
            case EVENT_FEL_FIREBOLT:
                DoCastVictim(SPELL_FEL_FIREBOLT);
                _events.ScheduleEvent(EVENT_FEL_FIREBOLT, 2500ms, 3500ms);
                break;
            case EVENT_SHADOW_BITE:
                DoCastVictim(SPELL_SHADOW_BITE);
                _events.ScheduleEvent(EVENT_SHADOW_BITE, 5s, 7s);
                break;
            default:
                break;
        }
    }

private:
    void Show(bool isFree)
    {
        me->SetVisible(isFree);
        me->SetImmuneToAll(!isFree);
        me->SetReactState(isFree ? REACT_AGGRESSIVE : REACT_PASSIVE);
    }
};

// 69964 - Kanrethad Ebonlocke
struct npc_pbh_kanrethad : public BossAI
{
    enum Texts
    {
        SAY_BEHOLD                  = 0,
        SAY_TOO_FAR                 = 1,
        SAY_TRY                     = 2,
        SAY_NEW_PETS                = 3,
        SAY_ANNIHILAN               = 4,
        EMOTE_CATACLYSM             = 20,
        EMOTE_CHAOS_BOLT            = 21,
        EMOTE_CATACLYSM_BROKEN      = 22,
        SAY_CHAINS                  = 23,

        SAY_JUBEKA_MINE_NOW         = 21,
        SAY_JUBEKA_I_HAVE_IT        = 22,
        SAY_JUBEKA_WELL_DONE        = 23
    };

    enum Spells
    {
        SPELL_SOUL_FIRE             = 138554,
        SPELL_CHAOS_BOLT            = 138559,
        SPELL_EXCRUCIATING_AGONY    = 138560,
        SPELL_RAIN_OF_FIRE          = 138561,
        SPELL_AURA_OF_OMNIPOTENCE   = 138563,
        SPELL_CATACLYSM             = 138564,

        // of the pit lord
        SPELL_CHARGE                = 138796,
        SPELL_CHARGE_STRIKE         = 138827
    };

    enum Events
    {
        EVENT_SOUL_FIRE             = 1,
        EVENT_AGONY,
        EVENT_RAIN_OF_FIRE,
        EVENT_NEW_PETS,
        EVENT_PIT_LORD,
        EVENT_WATCH,
        EVENT_CATACLYSM,
        EVENT_OMNIPOTENCE,
        EVENT_CHAOS_BOLT,
        EVENT_DEMONS
    };

    npc_pbh_kanrethad(Creature* creature) : BossAI(creature, DATA_KANRETHAD)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->setActive(true);
        me->SetObjectScale(2.0f);

        Seconds const afterWarlock = FindWarlock(me->GetMap(), false) ? 7s : 0s;
        _always.Schedule(1s, [this](TaskContext const& /*context*/)
        {
            me->SetWalk(true);
            me->SetHomePosition(Stand);
            me->GetMotionMaster()->MovePoint(0, Stand);
        }).Schedule(3s, [this](TaskContext const& /*context*/)
        {
            Talk(SAY_BEHOLD);
        }).Schedule(12s, [this](TaskContext const& /*context*/)
        {
            Talk(SAY_TOO_FAR);
        }).Schedule(24s, [this](TaskContext const& /*context*/)
        {
            if (Player const* warlock = FindWarlock(me->GetMap(), false))
                Talk(SAY_CHAINS, warlock);
        }).Schedule(24s + afterWarlock, [this](TaskContext const& /*context*/)
        {
            Talk(SAY_TRY);
        }).Schedule(27s + afterWarlock, [this](TaskContext const& /*context*/)
        {
            me->SetWalk(false);
            me->SetImmuneToAll(false);
            me->SetReactState(REACT_AGGRESSIVE);
            DoZoneInCombat();
        });
    }

    void Reset() override
    {
        BossAI::Reset();
        _pitLord.Clear();
        _looseTime = 0;
        _isEnraged = false;
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_NEW_PETS, 3s);
        events.ScheduleEvent(EVENT_SOUL_FIRE, 5s);
        events.ScheduleEvent(EVENT_RAIN_OF_FIRE, 9s);
        events.ScheduleEvent(EVENT_AGONY, 13s);
        events.ScheduleEvent(EVENT_WATCH, 2s);
        events.ScheduleEvent(EVENT_CATACLYSM, 28s);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_isBeaten)
            return;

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
        if (summon->GetEntry() == NPC_CHAOS_BOLT_MARK)
            summons.Summon(summon);
        else
            BossAI::JustSummoned(summon);
    }

    // Nothing kills him: Jubeka banishes him at the end.
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        BossAI::DamageTaken(attacker, damage, type, school);
        if (_isBeaten)
            damage = 0;
        else if (damage >= me->GetHealth())
        {
            damage = me->GetHealth() - 1;
            _isBeaten = true;
        }
    }

    void SpellHit(Unit* caster, SpellInfo const* spell) override
    {
        if (caster->GetEntry() != NPC_PIT_LORD || (spell->Id != SPELL_CHARGE && spell->Id != SPELL_CHARGE_STRIKE))
            return;

        if (!me->FindCurrentSpellBySpellId(SPELL_CATACLYSM))
            return;

        me->InterruptNonMeleeSpells(false, SPELL_CATACLYSM);
        Talk(EMOTE_CATACLYSM_BROKEN);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SOUL_FIRE:
                DoCastVictim(SPELL_SOUL_FIRE);
                events.ScheduleEvent(EVENT_SOUL_FIRE, 10s, 13s);
                break;
            case EVENT_AGONY:
                DoCast(SomebodyElse(), SPELL_EXCRUCIATING_AGONY);
                events.ScheduleEvent(EVENT_AGONY, 23s, 27s);
                break;
            case EVENT_RAIN_OF_FIRE:
            {
                Unit const* target = SomebodyElse();
                me->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
                    SPELL_RAIN_OF_FIRE, false);
                events.ScheduleEvent(EVENT_RAIN_OF_FIRE, 17s, 20s);
                break;
            }
            case EVENT_NEW_PETS:
                Talk(SAY_NEW_PETS);
                events.ScheduleEvent(EVENT_PIT_LORD, 5s);
                break;
            case EVENT_PIT_LORD:
                Talk(SAY_ANNIHILAN);
                _looseTime = 0;
                if (Creature* pitLord = me->SummonCreature(NPC_PIT_LORD, PitLordComes,
                    TEMPSUMMON_CORPSE_TIMED_DESPAWN, 20 * IN_MILLISECONDS))
                    _pitLord = pitLord->GetGUID();
                break;
            case EVENT_WATCH:
                events.ScheduleEvent(EVENT_WATCH, 1s);
                if (IsAnybodyAlive())
                    WatchPitLord();
                else
                    EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                break;
            case EVENT_CATACLYSM:
                Talk(EMOTE_CATACLYSM);
                DoCastSelf(SPELL_CATACLYSM);
                if (Creature* pitLord = GetPitLord())
                    if (pitLord->GetFaction() == FactionBound)
                        pitLord->AI()->DoAction(ACTION_BREAK_CATACLYSM);
                events.ScheduleEvent(EVENT_CATACLYSM, 38s);
                break;
            case EVENT_OMNIPOTENCE:
                DoCastSelf(SPELL_AURA_OF_OMNIPOTENCE, true);
                events.ScheduleEvent(EVENT_OMNIPOTENCE, 45s);
                break;
            case EVENT_CHAOS_BOLT:
                CastChaosBolt();
                events.ScheduleEvent(EVENT_CHAOS_BOLT, 22s, 26s);
                break;
            case EVENT_DEMONS:
                CallDemons();
                events.ScheduleEvent(EVENT_DEMONS, 28s);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _always.Update(diff);
        if (_isBeaten)
        {
            if (!_hasGivenUp)
                GiveUp();
            return;
        }

        if (!_isEnraged && me->IsEngaged() && me->HealthBelowPct(60))
        {
            _isEnraged = true;
            events.ScheduleEvent(EVENT_OMNIPOTENCE, 0ms);
            events.ScheduleEvent(EVENT_CHAOS_BOLT, 3s);
            events.ScheduleEvent(EVENT_DEMONS, 12s);
        }

        BossAI::UpdateAI(diff);
    }

private:
    Unit* SomebodyElse()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true, false);
        return target ? target : me->GetVictim();
    }

    // Without this he would fight Jubeka's pit lord for ever, and the dead would lie there for ever.
    bool IsAnybodyAlive() const
    {
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player const* player = ref.GetSource())
                if (player->IsAlive() && !player->IsGameMaster())
                    return true;

        return false;
    }

    Creature* GetPitLord() const
    {
        Creature* pitLord = me->GetMap()->GetCreature(_pitLord);
        return pitLord && pitLord->IsAlive() ? pitLord : nullptr;
    }

    // Once a second. Whoever holds the pit lord: a warlock, or Jubeka when nobody does it.
    void WatchPitLord()
    {
        if (_pitLord.IsEmpty())
            return;

        Creature* pitLord = GetPitLord();
        if (!pitLord)
        {
            // Slain in a warlock's service. He has more of them.
            _pitLord.Clear();
            events.ScheduleEvent(EVENT_PIT_LORD, 12s);
            return;
        }

        if (pitLord->GetFaction() == FactionBound)
            return;

        Creature* jubeka = instance->GetCreature(DATA_JUBEKA);
        if (pitLord->IsCharmed())
        {
            _looseTime = 0;
            if (_isPraised)
                return;

            _isPraised = true;
            instance->SetData(DATA_JUBEKA_APPEARS, 1);
            DCPandaria::SayIfText(jubeka, SAY_JUBEKA_WELL_DONE);
            return;
        }

        uint32 const patience = FindWarlock(me->GetMap(), true) ? 20 : 12;
        if (++_looseTime < patience && pitLord->HealthAbovePct(25))
            return;

        instance->SetData(DATA_JUBEKA_APPEARS, 1);
        DCPandaria::SayIfText(jubeka, SAY_JUBEKA_MINE_NOW);
        DCPandaria::SayIfText(jubeka, SAY_JUBEKA_I_HAVE_IT, nullptr, 5s);
        pitLord->AI()->DoAction(ACTION_BIND);
        pitLord->AI()->AttackStart(me);
    }

    // At a marked place: six seconds to leave it
    void CastChaosBolt()
    {
        Position const place = SomebodyElse()->GetPosition();
        me->SummonCreature(NPC_CHAOS_BOLT_MARK, place, TEMPSUMMON_TIMED_DESPAWN, 7 * IN_MILLISECONDS);
        Talk(EMOTE_CHAOS_BOLT);
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_CHAOS_BOLT, false);
    }

    void CallDemons()
    {
        if (summons.size() > 8)
            return;

        _hasCalledImps = !_hasCalledImps;
        uint32 const count = _hasCalledImps ? 4 : 2;
        for (uint32 i = 0; i < count; ++i)
            me->SummonCreature(_hasCalledImps ? NPC_WILD_IMP : NPC_FELHUNTER,
                me->GetNearPosition(6.0f, float(i) * 6.28f / float(count)), TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                10 * IN_MILLISECONDS);
    }

    // He stands there with nothing left. The rest is the instance's.
    void GiveUp()
    {
        _hasGivenUp = true;
        events.Reset();
        scheduler.CancelAll();
        summons.DespawnAll();
        me->LoadTemplateImmunities(0);              // the banishment is a stun
        me->RemoveAllAuras();
        me->SetReactState(REACT_PASSIVE);
        me->CombatStop(true);
        EngagementOver();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->StopMoving();
        me->SetImmuneToAll(true);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        instance->SetBossState(DATA_KANRETHAD, DONE);
    }

    static inline Position const Stand = { 661.0f, 312.0f, 354.0f, 5.0f };
    static inline Position const PitLordComes = { 676.0f, 318.0f, 353.7f, 3.6f };

    TaskScheduler _always;                          // runs outside the fight as well
    ObjectGuid _pitLord;
    uint32 _looseTime = 0;                          // seconds without a master
    bool _isEnraged = false;
    bool _hasCalledImps = false;
    bool _isPraised = false;
    bool _isBeaten = false;
    bool _hasGivenUp = false;
};

// 70075 - Pit Lord. While a warlock holds it, this script sleeps: the core gives it a pet's mind.
struct npc_pbh_pit_lord : public FighterAI
{
    enum Texts
    {
        EMOTE_ENSLAVE               = 20
    };

    enum Spells
    {
        SPELL_CHARGE                = 138796,
        SPELL_CHARGE_STRIKE         = 138827,       // where it lands
        SPELL_FEL_FLAME_BREATH      = 138813
    };

    enum Events
    {
        EVENT_CHARGE                = 1,
        EVENT_CHARGE_STRIKE,
        EVENT_BREATH,
        EVENT_BREAK_CATACLYSM
    };

    npc_pbh_pit_lord(Creature* creature) : FighterAI(creature)
    {
        // The buttons of whoever enslaves it
        me->m_spells[0] = SPELL_CHARGE;
        me->m_spells[1] = SPELL_FEL_FLAME_BREATH;
        me->setActive(true);
        _always.Schedule(2s, [this](TaskContext const& /*context*/)
        {
            if (FindWarlock(me->GetMap(), true))
                Talk(EMOTE_ENSLAVE);
        });
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_BIND)
        {
            _events.Reset();
            _events.ScheduleEvent(EVENT_BREATH, 4s);
            me->SetFaction(FactionBound);
            me->CombatStop(true);
            me->SetHealth(std::max(me->GetHealth(), me->CountPctFromMaxHealth(50)));
        }
        else if (action == ACTION_BREAK_CATACLYSM)
            _events.ScheduleEvent(EVENT_BREAK_CATACLYSM, 2500ms, 4s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (me->GetFaction() == FactionBound)
            return;

        _events.ScheduleEvent(EVENT_CHARGE, 2s);
        _events.ScheduleEvent(EVENT_BREATH, 5s);
    }

    // It is worth more alive.
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        FighterAI::DamageTaken(attacker, damage, type, school);
        if (me->HealthBelowPctDamaged(20, damage))
            damage = 0;
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (me->GetFaction() != FactionBound)
            FighterAI::EnterEvadeMode(why);
    }

    void UpdateAI(uint32 diff) override
    {
        _always.Update(diff);
        FighterAI::UpdateAI(diff);
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CHARGE:
                DoCast(SomebodyElse(40.0f), SPELL_CHARGE);
                _events.ScheduleEvent(EVENT_CHARGE_STRIKE, 1s);
                _events.ScheduleEvent(EVENT_CHARGE, 21s, 24s);
                break;
            case EVENT_CHARGE_STRIKE:
                DoCastVictim(SPELL_CHARGE_STRIKE, true);
                break;
            case EVENT_BREATH:
                DoCastSelf(SPELL_FEL_FLAME_BREATH);
                _events.ScheduleEvent(EVENT_BREATH, 12s, 14s);
                break;
            case EVENT_BREAK_CATACLYSM:
                // It may be fighting one of his demons.
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* kanrethad = instance->GetCreature(DATA_KANRETHAD))
                        DoCast(kanrethad, SPELL_CHARGE, true);
                break;
            default:
                break;
        }
    }

private:
    TaskScheduler _always;
};

// 70166 - Jubeka Shadowbreaker. Nobody sees her before she steps out.
class npc_pbh_jubeka : public CreatureScript
{
public:
    npc_pbh_jubeka() : CreatureScript("npc_pbh_jubeka") { }

    struct npc_pbh_jubekaAI : public ScriptedAI
    {
        npc_pbh_jubekaAI(Creature* creature) : ScriptedAI(creature) { }

        void InitializeAI() override
        {
            ScriptedAI::InitializeAI();
            me->SetReactState(REACT_PASSIVE);
            me->SetVisible(GetStageOf(me) >= STAGE_COMPLETED);
        }

        void EnterEvadeMode(EvadeReason /*why*/) override { }
        void UpdateAI(uint32 /*diff*/) override { }
    };

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);
        if (GetStageOf(creature) >= STAGE_COMPLETED)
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
        return GetPBHAI<npc_pbh_jubekaAI>(creature);
    }

private:
    static uint32 const ActionLeave = GOSSIP_ACTION_INFO_DEF + 1;
};

// 1098, 11725, 11726, 61191 - Enslave Demon. The ranks end far below the level of the pit lord. It alone gets what the
// spell lacks; every other demon is as hard to enslave as before.
class spell_pbh_enslave_pit_lord : public SpellScript
{
    PrepareSpellScript(spell_pbh_enslave_pit_lord);

    SpellCastResult CheckTarget()
    {
        Unit const* target = GetExplTargetUnit();
        if (target && target->GetEntry() == NPC_PIT_LORD)
            GetSpell()->SetSpellValue(SPELLVALUE_BASE_POINT0, 255);

        return SPELL_CAST_OK;
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_pbh_enslave_pit_lord::CheckTarget);
    }
};
}

void AddSC_pursuing_the_black_harvest()
{
    using namespace BlackHarvest;

    RegisterPBHCreatureAI(npc_pbh_ashtongue);
    RegisterPBHCreatureAI(npc_pbh_akama);
    RegisterPBHCreatureAI(npc_pbh_soul_fragment);
    RegisterPBHCreatureAI(npc_pbh_essence_of_order);
    RegisterPBHCreatureAI(npc_pbh_demon);
    RegisterPBHCreatureAI(npc_pbh_kanrethad);
    RegisterPBHCreatureAI(npc_pbh_pit_lord);
    new npc_pbh_jubeka();
    RegisterSpellScript(spell_pbh_enslave_pit_lord);
}
