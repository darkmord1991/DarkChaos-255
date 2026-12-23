/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for
 * more details.
 *
 * You should have received a copy of the GNU Affero General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * Terrace of Endless Spring: Protectors of the Endless (Protector Kaolan, Elder Regail, Elder Asani).
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/TerraceOfEndlessSpring/boss_protectors_of_the_endless.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_protector_kaolan              creature 2360583 (MoP 60583)
 *   boss_ancient_regail                creature 60585
 *   boss_ancient_asani                 creature 60586
 *   npc_defiled_ground                 creature 60906
 *   npc_coalesced_corruption           creature 60886
 *   npc_cleansing_water                creature 60646
 *   npc_corrupting_waters              creature 60621
 *   npc_minion_of_fear                 creature 60885
 *   npc_minion_of_fear_controller      creature 60957
 *   spell_tes_defiled_ground           117988
 *   spell_tes_expelled_corruption      117955
 *   spell_tes_lightning_storm          118003, 118004, 118005, 118007, 118008
 *   spell_tes_lightning_prison         111850
 *   spell_tes_lightning_prison_stun    117436
 *
 * The three fight as one: together in combat, together out of it. Each death heals the others, gives them Sha
 * Corruption and one more ability. The one who dies last carries the loot, and Kaolan's is the elite one: killing him
 * last is the elite mode, as in MoP.
 *
 * DC deltas vs LoA:
 *   * The first two corpses are empty; MoP gave personal loot at the end. The raid is bound to the instance by the last
 *     death, not by the first.
 *   * Leaving the fight is one path: whoever leaves takes the brothers with him and calls the dead ones back.
 *   * The rings of Lightning Storm come from Regail's own timers. Markers on the ground show the next one.
 *   * Lightning Prison hurts from Regail; from the prisoner himself (MoP) the spell would hit nobody on this core.
 *   * Cleansing Waters heals a protector while he stands in it (MoP: 30 seconds after one touch, unless purged).
 *     Regail and Asani stand still while they cast, and bots do not move a boss.
 *   * The orb of Corrupted Waters takes Touch of Sha off those near it when it breaks, as MoP describes it.
 *   * Defiled Ground lasts 90 seconds and Expelled Corruption 30 instead of the whole fight; bots leave the first by
 *     themselves (it is a unit with a periodic damage aura) but do not find a place without the second.
 *   * What one has to walk out of takes at most a part of a bot's health.
 */

#include "Creature.h"
#include "InstanceScript.h"
#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "terrace_of_endless_spring_dc.h"
#include <array>

using namespace TerraceOfEndlessSpring;

namespace
{
enum ProtectorSpells
{
    SPELL_SHA_CORRUPTION                = 117052,

    // Kaolan
    SPELL_TOUCH_OF_SHA                  = 117519,
    SPELL_DEFILED_GROUND_SUMMON         = 117986,
    SPELL_DEFILED_GROUND_VISUAL         = 117989,
    SPELL_DEFILED_GROUND_STACKS         = 118091,
    SPELL_EXPEL_CORRUPTION_SUMMON       = 117975,
    SPELL_EXPEL_CORRUPTION_VISUAL       = 117943,

    // Regail
    SPELL_LIGHTNING_BOLT                = 117187,
    SPELL_LIGHTNING_PRISON              = 111850,
    SPELL_LIGHTNING_PRISON_STUN         = 117436,
    SPELL_LIGHTNING_PRISON_DAMAGE       = 117398,
    SPELL_LIGHTNING_STORM               = 118077,
    SPELL_LIGHTNING_STORM_MARKER        = 118064,
    SPELL_LIGHTNING_STORM_1             = 118003,
    SPELL_LIGHTNING_STORM_2             = 118004,
    SPELL_LIGHTNING_STORM_3             = 118005,
    SPELL_LIGHTNING_STORM_4             = 118007,
    SPELL_LIGHTNING_STORM_5             = 118008,

    // Asani
    SPELL_WATER_BOLT                    = 118312,
    SPELL_CLEANSING_WATERS_SUMMON       = 117309,
    SPELL_CLEANSING_WATERS_VISUAL       = 117250,
    SPELL_CLEANSING_WATERS_REGEN        = 117283,
    SPELL_CORRUPTING_WATERS_SUMMON      = 117227,
    SPELL_CORRUPTING_WATERS_AURA        = 117217,
    SPELL_PURIFIED                      = 117235,

    // Regail and Asani
    SPELL_OVERWHELMING_CORRUPTION       = 117351,
    SPELL_OVERWHELMING_CORRUPTION_STACK = 117353,

    // Minions of Fear
    SPELL_SUPERIOR_CORRUPTED_ESSENCE    = 117905,
    SPELL_SUPERIOR_ESSENCE_OF_FEAR      = 118186,
    SPELL_CORRUPTED_ESSENCE             = 118191,
    SPELL_ESSENCE_OF_FEAR               = 118198
};

enum ProtectorEvents
{
    EVENT_BERSERK = 1,

    // Kaolan
    EVENT_TOUCH_OF_SHA,
    EVENT_DEFILED_GROUND,
    EVENT_EXPEL_CORRUPTION,

    // Regail
    EVENT_LIGHTNING_BOLT,
    EVENT_LIGHTNING_PRISON,
    EVENT_LIGHTNING_STORM,

    // Asani
    EVENT_WATER_BOLT,
    EVENT_CLEANSING_WATERS,
    EVENT_CORRUPTING_WATERS,

    // Regail and Asani
    EVENT_OVERWHELMING_CORRUPTION,

    // Minion of Fear and its controller
    EVENT_WALK,
    EVENT_FOLLOW,
    EVENT_SEND_MINION
};

// The same groups for all three.
enum ProtectorTexts
{
    SAY_AGGRO           = 0,
    SAY_FIRST_DEATH     = 1,
    SAY_ABILITY         = 2,
    SAY_SECOND_DEATH    = 3,
    SAY_SLAY            = 4,
    SAY_DEATH           = 5
};

Position const ArenaCenter = { -1017.92f, -3049.1f, 12.9f, 4.71f };
float const ArenaRadius = 100.0f;

std::array<uint32, 3> const Brothers = { DATA_KAOLAN, DATA_REGAIL, DATA_ASANI };

std::array<Position, 2> const MinionPath =
{{
    { -1017.84f, -2951.74f, 19.32f, 4.79f },
    { -1017.34f, -2962.39f, 12.59f, 4.73f }
}};

struct StormRing
{
    uint32 spellId;
    float minDist;
    float maxDist;
};

std::array<StormRing, 5> const StormRings =
{{
    { SPELL_LIGHTNING_STORM_1,  0.0f, 10.0f },
    { SPELL_LIGHTNING_STORM_2, 10.0f, 22.0f },
    { SPELL_LIGHTNING_STORM_3, 30.0f, 42.0f },
    { SPELL_LIGHTNING_STORM_4, 50.0f, 62.0f },
    { SPELL_LIGHTNING_STORM_5, 70.0f, 82.0f }
}};
}

// What the three share: the common fight, the deaths and the reward.
struct boss_protector_base : public ScriptedAI
{
    boss_protector_base(Creature* creature) :
        ScriptedAI(creature), instance(creature->GetInstanceScript()), summons(creature) { }

    bool CanRespawn() override
    {
        return !instance->IsBossDone(DATA_PROTECTORS);
    }

    void Reset() override
    {
        events.Reset();
        summons.DespawnAll();
        _checkTimer = 0;
        _fightTime = 0;
        me->SetCombatPulseDelay(0);
        me->ResetLootMode();
        // The first state of a boss counts as loading: without this the first pull would not reach the listeners.
        if (instance->GetBossState(DATA_PROTECTORS) == TO_BE_DECIDED)
            instance->SetBossState(DATA_PROTECTORS, NOT_STARTED);

        SetFree(instance->GetData(DATA_APPARITIONS) == DONE);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->SetCombatPulseDelay(5);
        me->setActive(true);
        DoZoneInCombat();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_BERSERK, 490s);
        ScheduleAbilities();

        // The first of them begins the fight for all.
        if (instance->GetBossState(DATA_PROTECTORS) == IN_PROGRESS)
            return;

        instance->SetBossState(DATA_PROTECTORS, IN_PROGRESS);
        for (Creature* brother : GetBrothers(true))
            brother->AI()->DoAction(ACTION_COUNCIL_ENGAGE);
        if (IsHeroic())
            SendToController(ACTION_COUNCIL_ENGAGE);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        ScriptedAI::EnterEvadeMode(why);

        // Only the first to leave finds the fight still running.
        if (instance->GetBossState(DATA_PROTECTORS) != IN_PROGRESS)
            return;

        instance->SetBossState(DATA_PROTECTORS, NOT_STARTED);
        SendToController(ACTION_COUNCIL_RESET);
        ClearPlayers();
        for (Creature* brother : GetBrothers(false))
        {
            if (brother->IsAlive())
                brother->AI()->EnterEvadeMode(EVADE_REASON_OTHER);
            else
            {
                // The new brother does not know what the old one summoned.
                brother->AI()->DoAction(ACTION_COUNCIL_DONE);
                brother->Respawn();
            }
        }
    }

    void JustReachedHome() override
    {
        me->setActive(false);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        summons.Despawn(summon);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        events.Reset();
        Talk(SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

        std::vector<Creature*> const alive = GetBrothers(true);
        if (alive.empty())
        {
            Finish();
            return;
        }

        // Only the last one has something to give.
        me->loot.clear();
        me->SetLootRecipient(nullptr);
        me->RemoveDynamicFlag(UNIT_DYNFLAG_LOOTABLE);
        for (Creature* brother : alive)
            brother->AI()->DoAction(alive.size() == 2 ? ACTION_COUNCIL_FIRST_DEATH : ACTION_COUNCIL_SECOND_DEATH);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_COUNCIL_FREE:
                SetFree(true);
                break;
            case ACTION_COUNCIL_ENGAGE:
                if (!IsEngaged())
                    DoZoneInCombat();
                break;
            case ACTION_COUNCIL_FIRST_DEATH:
            case ACTION_COUNCIL_SECOND_DEATH:
                DoCastSelf(SPELL_SHA_CORRUPTION, true);
                me->SetFullHealth();
                if (action == ACTION_COUNCIL_FIRST_DEATH)
                {
                    Talk(SAY_FIRST_DEATH);
                    OnFirstDeath();
                }
                else
                {
                    Talk(SAY_SECOND_DEATH);
                    OnSecondDeath();
                }
                break;
            case ACTION_COUNCIL_DONE:
                summons.DespawnAll();
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (IsFightOver(diff))
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        UpdateAlways(diff);
        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            if (eventId == EVENT_BERSERK)
                DoCastSelf(SPELL_BERSERK, true);
            else
                ExecuteEvent(eventId);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    virtual void ScheduleAbilities() = 0;
    virtual void OnFirstDeath() = 0;
    virtual void OnSecondDeath() = 0;
    virtual void ExecuteEvent(uint32 eventId) = 0;
    // Also runs while he casts.
    virtual void UpdateAlways(uint32 /*diff*/) { }

    // The two others, or those of them who live.
    std::vector<Creature*> GetBrothers(bool onlyAlive) const
    {
        std::vector<Creature*> brothers;
        for (uint32 type : Brothers)
            if (Creature* brother = instance->GetCreature(type))
                if (brother != me && brother->IsAIEnabled && (brother->IsAlive() || !onlyAlive))
                    brothers.push_back(brother);

        return brothers;
    }

    InstanceScript* const instance;
    SummonList summons;

private:
    void SetFree(bool free)
    {
        if (free)
        {
            me->SetReactState(REACT_AGGRESSIVE);
            me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        }
        else
            DCPandariaTES::MakeProp(me);
    }

    // Every two seconds: nobody is left in the arena, or a brother alive is not in the fight (three seconds of grace).
    bool IsFightOver(uint32 diff)
    {
        _fightTime += diff;
        _checkTimer += diff;
        if (_checkTimer < 2000)
            return false;

        _checkTimer = 0;
        if (DCPandariaTES::IsWipe(me->GetMap(), ArenaCenter, ArenaRadius))
            return true;

        std::vector<Creature*> const alive = GetBrothers(true);
        return _fightTime > 3000 && std::any_of(alive.begin(), alive.end(), [](Creature* brother)
        {
            return !brother->AI()->IsEngaged();
        });
    }

    void SendToController(int32 action)
    {
        DCPandariaTES::SendAction(instance->GetCreature(DATA_FEAR_CONTROLLER), action);
    }

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_TOUCH_OF_SHA, SPELL_DEFILED_GROUND_STACKS, SPELL_OVERWHELMING_CORRUPTION_STACK,
            SPELL_LIGHTNING_PRISON, SPELL_LIGHTNING_PRISON_STUN, SPELL_CORRUPTED_ESSENCE })
            DCPandariaTES::RemoveAuraFromPlayers(me, spellId);
    }

    void Finish()
    {
        instance->SetBossState(DATA_PROTECTORS, DONE);
        DCPandariaTES::CreditEncounter(me, NPC_FEAR_CONTROLLER);
        // The credit is the controller's, and nobody kills that one.
        if (Creature* controller = instance->GetCreature(DATA_FEAR_CONTROLLER))
            DCPandariaTES::ReportKill(controller);

        ClearPlayers();
        SendToController(ACTION_COUNCIL_RESET);
        summons.DespawnAll();
        for (Creature* brother : GetBrothers(false))
            brother->AI()->DoAction(ACTION_COUNCIL_DONE);
    }

    uint32 _checkTimer = 0;
    uint32 _fightTime = 0;
};

// Regail and Asani: they cast from where they stand and walk only to a victim out of their range. An interrupted bolt
// sends them after their victim for some seconds.
struct boss_protector_caster : public boss_protector_base
{
    boss_protector_caster(Creature* creature, uint32 boltSpell, uint32 boltEvent, float range) :
        boss_protector_base(creature), _boltSpell(boltSpell), _boltEvent(boltEvent), _range(range) { }

    void AttackStart(Unit* target) override
    {
        if (target && me->Attack(target, true))
            Chase(target);
    }

    void OnSpellFailed(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != DCPandariaTES::SpellFor(me, _boltSpell) || !IsEngaged())
            return;

        events.RescheduleEvent(_boltEvent, 6s);
        if (Unit* victim = me->GetVictim())
            me->GetMotionMaster()->MoveChase(victim);
    }

protected:
    void CastBolt()
    {
        if (Unit* victim = me->GetVictim())
            Chase(victim);
        for (Player* player : DCPandariaTES::PickVictims(me, _range, 1))
            DoCast(player, _boltSpell);
        events.ScheduleEvent(_boltEvent, 2500ms);
    }

private:
    void Chase(Unit* target)
    {
        me->GetMotionMaster()->MoveChase(target, _range - 4.0f);
    }

    uint32 const _boltSpell;
    uint32 const _boltEvent;
    float const _range;
};

// 2360583 - Protector Kaolan
struct boss_protector_kaolan : public boss_protector_base
{
    boss_protector_kaolan(Creature* creature) : boss_protector_base(creature) { }

protected:
    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_TOUCH_OF_SHA, 12s);
    }

    void OnFirstDeath() override
    {
        events.ScheduleEvent(EVENT_DEFILED_GROUND, 9s);
    }

    void OnSecondDeath() override
    {
        events.ScheduleEvent(EVENT_EXPEL_CORRUPTION, 5s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_TOUCH_OF_SHA:
                for (Player* player : DCPandariaTES::PickVictims(me, 200.0f, 1, SPELL_TOUCH_OF_SHA))
                    DoCast(player, SPELL_TOUCH_OF_SHA);
                events.Repeat(35s);
                break;
            case EVENT_DEFILED_GROUND:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                    DoCast(target, SPELL_DEFILED_GROUND_SUMMON, true);
                events.Repeat(15s);
                break;
            case EVENT_EXPEL_CORRUPTION:
                Talk(SAY_ABILITY);
                DoCastSelf(SPELL_EXPEL_CORRUPTION_SUMMON);
                events.Repeat(38500ms);
                break;
            default:
                break;
        }
    }
};

// 60585 - Elder Regail
struct boss_ancient_regail : public boss_protector_caster
{
    boss_ancient_regail(Creature* creature) :
        boss_protector_caster(creature, SPELL_LIGHTNING_BOLT, EVENT_LIGHTNING_BOLT, 39.0f) { }

    void Reset() override
    {
        boss_protector_base::Reset();
        _storm.Reset();
        _lastAlive = false;
    }

    // The channel begins: five rings, two seconds apart, each announced two seconds before it strikes.
    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_LIGHTNING_STORM)
            return;

        MarkRing(0);
        for (std::size_t ring = 0; ring < StormRings.size(); ++ring)
            _storm.ScheduleEvent(uint32(ring + 1), Seconds(2 * (ring + 1)));
    }

    void JustDied(Unit* killer) override
    {
        _storm.Reset();
        boss_protector_base::JustDied(killer);
    }

protected:
    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 2s);
        events.ScheduleEvent(EVENT_LIGHTNING_PRISON, 15s);
    }

    void OnFirstDeath() override
    {
        events.ScheduleEvent(EVENT_LIGHTNING_STORM, 20s);
    }

    void OnSecondDeath() override
    {
        _lastAlive = true;
        events.ScheduleEvent(EVENT_OVERWHELMING_CORRUPTION, 5s);
    }

    void UpdateAlways(uint32 diff) override
    {
        _storm.Update(diff);
        while (uint32 const ring = _storm.ExecuteEvent())
        {
            DoCastSelf(StormRings[ring - 1].spellId, true);
            if (ring < StormRings.size())
                MarkRing(ring);
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_LIGHTNING_BOLT:
                CastBolt();
                break;
            case EVENT_LIGHTNING_PRISON:
                DoCastSelf(SPELL_LIGHTNING_PRISON);
                events.Repeat(25s);
                break;
            case EVENT_LIGHTNING_STORM:
                Talk(SAY_ABILITY);
                DoCastSelf(SPELL_LIGHTNING_STORM);
                events.Repeat(_lastAlive ? 32s : 40s);
                break;
            case EVENT_OVERWHELMING_CORRUPTION:
                DoCastSelf(SPELL_OVERWHELMING_CORRUPTION, true);
                break;
            default:
                break;
        }
    }

private:
    void MarkRing(std::size_t ring)
    {
        StormRing const& next = StormRings[ring];
        uint8 const marks = ring ? 10 : 5;
        float const dist = (next.minDist + next.maxDist) / 2.0f;
        for (uint8 i = 0; i < marks; ++i)
        {
            Position const pos = DCPandariaTES::PointFrom(me->GetPosition(), dist, float(2 * M_PI) * i / marks);
            me->CastSpell(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), SPELL_LIGHTNING_STORM_MARKER,
                true);
        }
    }

    EventMap _storm;
    bool _lastAlive = false;
};

// 60586 - Elder Asani
struct boss_ancient_asani : public boss_protector_caster
{
    boss_ancient_asani(Creature* creature) :
        boss_protector_caster(creature, SPELL_WATER_BOLT, EVENT_WATER_BOLT, 59.0f) { }

protected:
    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_WATER_BOLT, 2s);
        events.ScheduleEvent(EVENT_CLEANSING_WATERS, 10s);
    }

    void OnFirstDeath() override
    {
        events.ScheduleEvent(EVENT_CORRUPTING_WATERS, 10s);
    }

    void OnSecondDeath() override
    {
        events.ScheduleEvent(EVENT_OVERWHELMING_CORRUPTION, 5s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_WATER_BOLT:
                CastBolt();
                break;
            case EVENT_CLEANSING_WATERS:
            {
                Creature* weakest = me;
                for (Creature* brother : GetBrothers(true))
                    if (brother->GetHealthPct() < weakest->GetHealthPct())
                        weakest = brother;
                DoCast(weakest, SPELL_CLEANSING_WATERS_SUMMON);
                events.Repeat(32500ms);
                break;
            }
            case EVENT_CORRUPTING_WATERS:
                Talk(SAY_ABILITY);
                DoCastSelf(SPELL_CORRUPTING_WATERS_SUMMON);
                events.Repeat(43500ms);
                break;
            case EVENT_OVERWHELMING_CORRUPTION:
                DoCastSelf(SPELL_OVERWHELMING_CORRUPTION, true);
                break;
            default:
                break;
        }
    }
};

// 60906 - Defiled Ground
struct npc_defiled_ground : public NullCreatureAI
{
    npc_defiled_ground(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override
    {
        DCPandariaTES::MakeProp(me);
        me->CastSpell(me, SPELL_DEFILED_GROUND_VISUAL, true);
        me->DespawnOrUnsummon(90s);
    }
};

// 60886 - Coalesced Corruption
struct npc_coalesced_corruption : public NullCreatureAI
{
    npc_coalesced_corruption(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override
    {
        DCPandariaTES::MakeProp(me);
        me->CastSpell(me, SPELL_EXPEL_CORRUPTION_VISUAL, true);
        me->DespawnOrUnsummon(30s);
    }
};

// 60646 - Cleansing Waters: eight seconds of healing for the protector who stands in them.
struct npc_cleansing_water : public NullCreatureAI
{
    npc_cleansing_water(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override
    {
        DCPandariaTES::MakeProp(me);
        me->CastSpell(me, SPELL_CLEANSING_WATERS_VISUAL, true);
        me->DespawnOrUnsummon(8s);
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 1000)
            return;

        _timer = 0;
        if (InstanceScript* instance = me->GetInstanceScript())
            for (uint32 type : Brothers)
                if (Creature* protector = instance->GetCreature(type))
                    if (protector->IsAlive() && protector->IsWithinDistInMap(me, 3.5f))
                        DCPandariaTES::HoldAura(me, protector, SPELL_CLEANSING_WATERS_REGEN, 1500ms);
    }

private:
    uint32 _timer = 0;
};

// 60621 - Corrupted Waters: the orb that spurs the protectors on until it is destroyed.
struct npc_corrupting_waters : public ScriptedAI
{
    npc_corrupting_waters(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
        DoCastSelf(SPELL_CORRUPTING_WATERS_AURA, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustDied(Unit* /*killer*/) override
    {
        DoCastSelf(SPELL_PURIFIED, true);
        for (Player* player : DCPandariaTES::GetFighters(me->GetMap(), me->GetPosition(), 15.0f))
            DCPandariaTES::RemoveAuraFor(player, SPELL_TOUCH_OF_SHA);
        me->DespawnOrUnsummon(4500ms);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 60885 - Minion of Fear: walks to the weakest protector and gives itself to him.
struct npc_minion_of_fear : public ScriptedAI
{
    npc_minion_of_fear(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
        events.ScheduleEvent(EVENT_WALK, 200ms);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        _step = pointId;
        events.ScheduleEvent(_step < MinionPath.size() ? EVENT_WALK : EVENT_FOLLOW, 1ms);
    }

    void JustDied(Unit* /*killer*/) override
    {
        std::vector<Player*> players = DCPandariaTES::GetFighters(me->GetMap(), me->GetPosition(), 100.0f);
        std::sort(players.begin(), players.end(), [this](Player const* left, Player const* right)
        {
            return left->GetExactDist2dSq(me) < right->GetExactDist2dSq(me);
        });
        players.resize(std::min<std::size_t>(players.size(), Is25ManRaid() ? 5 : 2));

        for (Player* player : players)
        {
            Aura* essence = me->AddAura(SPELL_CORRUPTED_ESSENCE, player);
            if (essence && essence->GetStackAmount() >= 10)
            {
                player->RemoveAurasDueToSpell(SPELL_CORRUPTED_ESSENCE);
                DoCast(player, SPELL_ESSENCE_OF_FEAR, true);
            }
        }
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        switch (events.ExecuteEvent())
        {
            case EVENT_WALK:
                me->GetMotionMaster()->MovePoint(_step + 1, MinionPath[_step]);
                break;
            case EVENT_FOLLOW:
                Follow();
                events.ScheduleEvent(EVENT_FOLLOW, 500ms);
                break;
            default:
                break;
        }
    }

private:
    void Follow()
    {
        Creature* protector = ObjectAccessor::GetCreature(*me, _protector);
        if (!protector || !protector->IsAlive())
        {
            protector = FindWeakest();
            if (!protector)
            {
                me->DespawnOrUnsummon();
                return;
            }

            _protector = protector->GetGUID();
            me->GetMotionMaster()->MoveFollow(protector, 0.0f, 0.0f);
        }

        if (!protector->IsWithinDistInMap(me, 3.0f))
            return;

        Aura* essence = me->AddAura(SPELL_SUPERIOR_CORRUPTED_ESSENCE, protector);
        if (essence && essence->GetStackAmount() >= 5)
        {
            protector->RemoveAurasDueToSpell(SPELL_SUPERIOR_CORRUPTED_ESSENCE);
            protector->CastSpell(protector, SPELL_SUPERIOR_ESSENCE_OF_FEAR, true);
        }
        me->DespawnOrUnsummon();
    }

    Creature* FindWeakest() const
    {
        InstanceScript* instance = me->GetInstanceScript();
        Creature* weakest = nullptr;
        for (uint32 type : Brothers)
            if (Creature* protector = instance ? instance->GetCreature(type) : nullptr)
                if (protector->IsAlive() && protector->IsInCombat()
                    && (!weakest || protector->GetHealthPct() < weakest->GetHealthPct()))
                    weakest = protector;

        return weakest;
    }

    ObjectGuid _protector;
    uint32 _step = 0;
};

// 60957 - Minion of Fear Controller: heroic, a minion every 15 seconds. Its entry also carries the encounter's credit.
struct npc_minion_of_fear_controller : public ScriptedAI
{
    npc_minion_of_fear_controller(Creature* creature) : ScriptedAI(creature), summons(me) { }

    void InitializeAI() override
    {
        DCPandariaTES::MakeProp(me);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        summons.Despawn(summon);
    }

    void DoAction(int32 action) override
    {
        events.Reset();
        if (action == ACTION_COUNCIL_ENGAGE)
            events.ScheduleEvent(EVENT_SEND_MINION, 15s);
        else if (action == ACTION_COUNCIL_RESET)
            summons.DespawnAll();
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        if (events.ExecuteEvent() == EVENT_SEND_MINION)
        {
            me->SummonCreature(NPC_MINION_OF_FEAR, me->GetPosition(), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
            events.ScheduleEvent(EVENT_SEND_MINION, 15s);
        }
    }

private:
    SummonList summons;
};

// 117988 - Defiled Ground: ten percent more for each time the player has stood in it.
class spell_tes_defiled_ground : public SpellScript
{
    PrepareSpellScript(spell_tes_defiled_ground);

    void HandleDamage()
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        int32 damage = GetHitDamage();
        if (AuraEffect const* stacks = target->GetAuraEffect(SPELL_DEFILED_GROUND_STACKS, EFFECT_0))
            AddPct(damage, stacks->GetAmount());

        SetHitDamage(DCPandariaTES::SpareBot(target, damage, 20.0f));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_tes_defiled_ground::HandleDamage);
    }
};

// 117955 - Expelled Corruption: full damage at its centre, none 30 yards away.
class spell_tes_expelled_corruption : public SpellScript
{
    PrepareSpellScript(spell_tes_expelled_corruption);

    void HandleDamage()
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        float const share = std::clamp(1.0f - GetCaster()->GetExactDist2d(target) / 30.0f, 0.0f, 1.0f);
        SetHitDamage(DCPandariaTES::SpareBot(target, int32(GetHitDamage() * share), 8.0f));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_tes_expelled_corruption::HandleDamage);
    }
};

// 118003, 118004, 118005, 118007, 118008 - Lightning Storm: the spells reach everybody inside the ring as well.
class spell_tes_lightning_storm : public SpellScript
{
    PrepareSpellScript(spell_tes_lightning_storm);

    void KeepRing(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        for (StormRing const& ring : StormRings)
            if (GetSpellInfo()->Id == DCPandariaTES::SpellFor(caster, ring.spellId))
                targets.remove_if([caster, &ring](WorldObject* target)
                {
                    float const dist = caster->GetExactDist2d(target);
                    return dist < ring.minDist || dist > ring.maxDist;
                });
    }

    void HandleDamage()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(DCPandariaTES::SpareBot(target, GetHitDamage(), 35.0f));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tes_lightning_storm::KeepRing, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnHit += SpellHitFn(spell_tes_lightning_storm::HandleDamage);
    }
};

// 111850 - Lightning Prison: two or three players, no tanks.
class spell_tes_lightning_prison : public SpellScript
{
    PrepareSpellScript(spell_tes_lightning_prison);

    void PickTargets(std::list<WorldObject*>& targets)
    {
        targets.clear();
        if (Creature* caster = GetCaster()->ToCreature())
            for (Player* player : DCPandariaTES::PickVictims(caster, 100.0f, caster->GetMap()->Is25ManRaid() ? 3 : 2))
                targets.push_back(player);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tes_lightning_prison::PickTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 117436 - Lightning Prison, the stun: the prisoner has cast it on himself, so Regail strikes for it.
class spell_tes_lightning_prison_stun : public AuraScript
{
    PrepareAuraScript(spell_tes_lightning_prison_stun);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_LIGHTNING_PRISON_DAMAGE });
    }

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        PreventDefaultAction();

        Unit* target = GetTarget();
        InstanceScript* instance = target->GetInstanceScript();
        Creature* regail = instance ? instance->GetCreature(DATA_REGAIL) : nullptr;
        if (!regail || !regail->IsAlive())
        {
            Remove();
            return;
        }

        int32 damage = aurEff->GetAmount();
        regail->CastCustomSpell(target, SPELL_LIGHTNING_PRISON_DAMAGE, &damage, nullptr, nullptr, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_tes_lightning_prison_stun::HandlePeriodic, EFFECT_1,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL_WITH_VALUE);
    }
};

void AddSC_boss_protectors_of_the_endless_dc()
{
    RegisterTESCreatureAI(boss_protector_kaolan);
    RegisterTESCreatureAI(boss_ancient_regail);
    RegisterTESCreatureAI(boss_ancient_asani);
    RegisterTESCreatureAI(npc_defiled_ground);
    RegisterTESCreatureAI(npc_coalesced_corruption);
    RegisterTESCreatureAI(npc_cleansing_water);
    RegisterTESCreatureAI(npc_corrupting_waters);
    RegisterTESCreatureAI(npc_minion_of_fear);
    RegisterTESCreatureAI(npc_minion_of_fear_controller);
    RegisterSpellScript(spell_tes_defiled_ground);
    RegisterSpellScript(spell_tes_expelled_corruption);
    RegisterSpellScript(spell_tes_lightning_storm);
    RegisterSpellScript(spell_tes_lightning_prison);
    RegisterSpellScript(spell_tes_lightning_prison_stun);
}
