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
 * Shado-Pan Monastery (map 959): the trash and the two archery ranges.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/ShadopanMonastery/shadopan_monastery.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_shadopan_ambusher                  creature 59752
 *   npc_shadopan_warden                    creature 59751
 *   npc_shadopan_stormbringer              creature 59808
 *   npc_shadopan_unstable_energy           creature 59811
 *   npc_shadopan_disciple                  creature 58198
 *   npc_ethereal_sha                       creature 65414
 *   npc_spm_void_sha                       creature 65415
 *   npc_consuming_sha                      creature 56764
 *   npc_destroying_sha                     creature 56765
 *   npc_shadopan_novice                    creature 65407
 *   npc_shadopan_archery                   creatures 56767, 64549
 *   npc_residual_hatred                    creature 58803
 *   npc_vistige_of_hatred                  creature 58807 (LoA's spelling, the database has it)
 *   npc_fragment_of_hatred                 creature 58810
 *   npc_hateful_essence                    creature 58812
 *   AreaTrigger_at_shadopan_archery        areatriggers 7121, 7126, 8271, 8272
 *   spell_shadopan_explosion               115055
 *   spell_shadopan_apparitions             112060
 *   spell_purification_ritual              111690
 *   spell_spm_fire_arrow                   106973
 *   spell_spm_fire_arrow_patch             106979
 *   spell_spm_flip_out                     128245
 *   spell_spm_shadows_of_destruction       106942
 *   spell_spm_death_grip                   64430
 *
 * DC deltas vs LoA:
 *   * The Shado-Pan Novices practise with a strike emote at their training target. LoA let them attack it, and AC
 *     takes creatures out of such a fight at once.
 *   * The Unstable Energy cannot be attacked, and it leaves with the last of its Stormbringers. LoA counted six
 *     deaths, which never came true when one of the six died out of its reach.
 *   * The Void Sha tries its Void Energy again every second until it lands; LoA tried it once.
 *   * The burning ground of a Fire Arrow is the persistent area effect of 106979; LoA used an area trigger of MoP.
 *   * The hatreds of the Sealed Chambers cannot die while the Apparitions (111698) of a slain defender near them
 *     last, as in LoA: somebody has to click the defender. Bots do not do that, so the shield goes by itself in
 *     a fight without a living human player on the map.
 *   * The shield reaches the hatreds of its own group only (25 yards), and the ritual those around its defender
 *     (30 yards). Their radius is the whole map, so the groups would shield each other until the last defender
 *     had been clicked. A group is 15 yards wide, the next one 43 away.
 */

#include "AreaTriggerScript.h"
#include "Containers.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "shadopan_monastery_dc.h"

namespace ShadoPanMonastery::Trash
{
enum Texts
{
    SAY_WARDEN_AGGRO                = 0
};

enum Spells
{
    // Shado-Pan Ambusher, Shado-Pan Warden
    SPELL_STEALTH                   = 102921,
    SPELL_STEALTH_COSMETIC          = 91194,
    SPELL_SHA_CORRUPTION            = 124337,
    SPELL_FLIP_OUT                  = 128245,
    SPELL_FLIP_OUT_AURA             = 128248,
    SPELL_SHADOWSTEP                = 128766,
    SPELL_INCAPACITATING_LEAP       = 115517,

    // Shado-Pan Stormbringer, Unstable Energy
    SPELL_FOCUS_ENERGY_CHANNEL      = 115009,
    SPELL_FOCUS_ENERGY              = 115433,
    SPELL_ARC_LIGHTNING             = 115026,

    // Shado-Pan Disciple
    SPELL_PALM_STRIKE               = 106421,
    SPELL_ROUNDHOUSE_KICK           = 128304,

    // Sha
    SPELL_SHA_BLAST                 = 110117,
    SPELL_REACH_THROUGH_THE_VOID    = 128339,
    SPELL_VOID_SHA_SPAWN            = 128342,
    SPELL_VOID_ENERGY               = 128343,
    SPELL_CONSUMING_BITE            = 106925,
    SPELL_CONSUMPTION               = 106929,
    SPELL_SHADOWS_OF_DESTRUCTION    = 106942,

    // Archers
    SPELL_ICE_ARROW                 = 126114,
    SPELL_FIRE_ARROW                = 106992,
    SPELL_FIRE_ARROW_BURN           = 131241,

    // Hatreds
    SPELL_CURSE_OF_AGONY            = 112999,
    SPELL_RING_OF_MALICE            = 112932,
    SPELL_SHADOW_BOLT               = 112998,
    SPELL_BLACK_CLEAVE              = 113020,
    SPELL_DEATH_GRIP                = 113021,
    SPELL_TOUCH_OF_WEAKNESS         = 113022,
    SPELL_SINISTER_STRIKE           = 112931,
    SPELL_APPARITIONS               = 111698
};

enum Events
{
    EVENT_FLIP_OUT                  = 1,
    EVENT_SHADOWSTEP,
    EVENT_INCAPACITATING_LEAP,
    EVENT_CHANNEL_ENERGY,
    EVENT_FOCUS_ENERGY,
    EVENT_PALM_STRIKE,
    EVENT_ROUNDHOUSE_KICK,
    EVENT_SHA_BLAST,
    EVENT_REACH_THROUGH_THE_VOID,
    EVENT_VOID_ENERGY,
    EVENT_CONSUMING_BITE,
    EVENT_CONSUMPTION,
    EVENT_SHADOWS_OF_DESTRUCTION,
    EVENT_PRACTISE,
    EVENT_ICE_ARROW,
    EVENT_FIRE_ARROW,
    EVENT_CURSE_OF_AGONY,
    EVENT_RING_OF_MALICE,
    EVENT_SHADOW_BOLT,
    EVENT_BLACK_CLEAVE,
    EVENT_TOUCH_OF_WEAKNESS,
    EVENT_DEATH_GRIP,
    EVENT_SINISTER_STRIKE
};

enum AreaTriggers
{
    AT_ICE_ARCHERY_BEGIN            = 8271,
    AT_ICE_ARCHERY_END              = 8272,
    AT_FIRE_ARCHERY_BEGIN           = 7121,
    AT_FIRE_ARCHERY_END             = 7126
};

uint32 const NPC_SHADO_PAN_STORMBRINGER = 59808;

float const EnergyRange = 10.0f;
float const TrainingRange = 10.0f;
float const ArcheryRange = 200.0f;
float const AmbusherDistance = 3.0f;
float const ApparitionsRange = 25.0f;
float const PurificationRange = 30.0f;

std::array<float, 5> const AmbusherAngles =
{{
    float(M_PI), float(-M_PI / 2), float(M_PI / 2), float(-3 * M_PI / 4), float(3 * M_PI / 4)
}};

// The loop all of them share: skills by event, one at a time, and melee in between.
struct SPMTrashAI : public ScriptedAI
{
    SPMTrashAI(Creature* creature, bool melee = true) : ScriptedAI(creature), _melee(melee) { }

    void Reset() override
    {
        events.Reset();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            UseSkill(eventId);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (_melee)
            DoMeleeAttackIfReady();
    }

protected:
    virtual void UseSkill(uint32 eventId) = 0;

private:
    bool _melee;
};

// 59752 - lies in wait beside a warden, steps behind somebody and strikes.
struct npc_shadopan_ambusher : public SPMTrashAI
{
    npc_shadopan_ambusher(Creature* creature) : SPMTrashAI(creature) { }

    void Reset() override
    {
        SPMTrashAI::Reset();
        me->RemoveAurasDueToSpell(SPELL_FLIP_OUT_AURA);
        DoCastSelf(SPELL_STEALTH, true);
        DoCastSelf(SPELL_STEALTH_COSMETIC, true);
        DoCastSelf(SPELL_SHA_CORRUPTION, true);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->RemoveAurasDueToSpell(SPELL_STEALTH);
        me->RemoveAurasDueToSpell(SPELL_STEALTH_COSMETIC);
        events.ScheduleEvent(EVENT_SHADOWSTEP, 500ms);
        events.ScheduleEvent(EVENT_FLIP_OUT, 6s, 8s);
    }

protected:
    void UseSkill(uint32 eventId) override
    {
        if (eventId == EVENT_SHADOWSTEP)
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                DoCast(target, SPELL_SHADOWSTEP, true);
        }
        else if (eventId == EVENT_FLIP_OUT)
        {
            DoCastSelf(SPELL_FLIP_OUT);
            events.Repeat(10s, 14s);
        }
    }
};

// 59751 - a warden and the five ambushers around him.
struct npc_shadopan_warden : public SPMTrashAI
{
    npc_shadopan_warden(Creature* creature) : SPMTrashAI(creature) { }

    void InitializeAI() override
    {
        SPMTrashAI::InitializeAI();

        if (!me->IsAlive())
            return;

        for (float angle : AmbusherAngles)
        {
            Position position = DCPandariaSPM::GetPositionAhead(me, AmbusherDistance, angle);
            position.SetOrientation(Position::NormalizeOrientation(angle));
            me->SummonCreature(NPC_SHADO_PAN_AMBUSHER, position, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                7 * DAY * IN_MILLISECONDS);
        }
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (!_warned)
        {
            _warned = true;
            DCPandaria::SayIfText(me, SAY_WARDEN_AGGRO);
        }

        events.ScheduleEvent(EVENT_INCAPACITATING_LEAP, 10s, 14s);
    }

protected:
    void UseSkill(uint32 eventId) override
    {
        if (eventId != EVENT_INCAPACITATING_LEAP)
            return;

        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
            DoCast(target, SPELL_INCAPACITATING_LEAP);
        events.Repeat(10s, 14s);
    }

private:
    bool _warned = false;
};

// 59808 - feeds an Unstable Energy from its place, and the energy strikes in the fight.
struct npc_shadopan_stormbringer : public ScriptedAI
{
    npc_shadopan_stormbringer(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetCombatMovement(false);
        ScriptedAI::InitializeAI();
    }

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_CHANNEL_ENERGY, 1s);
        if (Creature* energy = GetEnergy())
            energy->RemoveAurasDueToSpell(SPELL_FOCUS_ENERGY);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FOCUS_ENERGY, 4s, 8s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Creature* energy = GetEnergy())
            if (energy->IsAIEnabled)
                energy->AI()->DoAction(ACTION_UNSTABLE_ENERGY_SOURCE_DIED);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_FOCUS_ENERGY)
            if (Unit* victim = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                target->CastSpell(victim, SPELL_ARC_LIGHTNING);
    }

    void UpdateAI(uint32 diff) override
    {
        bool const fighting = UpdateVictim();
        events.Update(diff);

        // The channel does not keep the other events back: it is what the Stormbringer does all the time.
        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CHANNEL_ENERGY:
                    if (!me->HasUnitState(UNIT_STATE_CASTING))
                        if (Creature* energy = GetEnergy())
                            DoCast(energy, SPELL_FOCUS_ENERGY_CHANNEL);
                    events.Repeat(1s);
                    break;
                case EVENT_FOCUS_ENERGY:
                    if (Creature* energy = GetEnergy())
                        DoCast(energy, SPELL_FOCUS_ENERGY, true);
                    events.Repeat(6s, 14s);
                    break;
                default:
                    break;
            }
        }

        if (fighting && !me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

private:
    Creature* GetEnergy()
    {
        Creature* energy = ObjectAccessor::GetCreature(*me, _energyGUID);
        if (!energy)
        {
            energy = me->FindNearestCreature(NPC_UNSTABLE_ENERGY, EnergyRange);
            _energyGUID = energy ? energy->GetGUID() : ObjectGuid::Empty;
        }

        return energy;
    }

    ObjectGuid _energyGUID;
};

// 59811 - only strikes for its Stormbringers, and leaves with the last of them.
struct npc_shadopan_unstable_energy : public ScriptedAI
{
    npc_shadopan_unstable_energy(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        ScriptedAI::InitializeAI();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_UNSTABLE_ENERGY_SOURCE_DIED &&
            !me->FindNearestCreature(NPC_SHADO_PAN_STORMBRINGER, EnergyRange))
            me->DespawnOrUnsummon(2s);
    }
};

// 58198
struct npc_shadopan_disciple : public SPMTrashAI
{
    npc_shadopan_disciple(Creature* creature) : SPMTrashAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_PALM_STRIKE, 4s, 8s);
        events.ScheduleEvent(EVENT_ROUNDHOUSE_KICK, 6s, 15s);
    }

protected:
    void UseSkill(uint32 eventId) override
    {
        if (eventId == EVENT_PALM_STRIKE)
        {
            DoCastVictim(SPELL_PALM_STRIKE);
            events.Repeat(16s, 21s);
        }
        else if (eventId == EVENT_ROUNDHOUSE_KICK)
        {
            DoCastVictim(SPELL_ROUNDHOUSE_KICK);
            events.Repeat(13s, 20s);
        }
    }
};

// 65414
struct npc_ethereal_sha : public SPMTrashAI
{
    npc_ethereal_sha(Creature* creature) : SPMTrashAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_SHA_BLAST, 4s, 8s);
        events.ScheduleEvent(EVENT_REACH_THROUGH_THE_VOID, 11s, 13s);
    }

protected:
    void UseSkill(uint32 eventId) override
    {
        if (eventId == EVENT_SHA_BLAST)
        {
            DoCastVictim(SPELL_SHA_BLAST);
            events.Repeat(12s, 14s);
        }
        else if (eventId == EVENT_REACH_THROUGH_THE_VOID)
        {
            DoCastSelf(SPELL_REACH_THROUGH_THE_VOID);
            events.Repeat(18s, 23s);
        }
    }
};

// 65415 - reached through the void: runs at somebody and bursts.
struct npc_spm_void_sha : public SPMTrashAI
{
    npc_spm_void_sha(Creature* creature) : SPMTrashAI(creature) { }

    void InitializeAI() override
    {
        SPMTrashAI::InitializeAI();
        DoCastSelf(SPELL_VOID_SHA_SPAWN, true);
        DoZoneInCombat();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.RescheduleEvent(EVENT_VOID_ENERGY, 5s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        me->DespawnOrUnsummon();
    }

protected:
    void UseSkill(uint32 eventId) override
    {
        if (eventId != EVENT_VOID_ENERGY)
            return;

        // It kills itself with it; out of reach the cast fails.
        DoCastVictim(SPELL_VOID_ENERGY);
        events.Repeat(1s);
    }
};

// 56764
struct npc_consuming_sha : public SPMTrashAI
{
    npc_consuming_sha(Creature* creature) : SPMTrashAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_CONSUMING_BITE, 4s, 8s);
        events.ScheduleEvent(EVENT_CONSUMPTION, 6s, 10s);
    }

protected:
    void UseSkill(uint32 eventId) override
    {
        if (eventId == EVENT_CONSUMING_BITE)
        {
            DoCastVictim(SPELL_CONSUMING_BITE);
            events.Repeat(10s, 14s);
        }
        else if (eventId == EVENT_CONSUMPTION)
        {
            DoCastVictim(SPELL_CONSUMPTION);
            events.Repeat(15s, 19s);
        }
    }
};

// 56765 - trash, and two of the prisoners of the Sha of Violence.
struct npc_destroying_sha : public SPMTrashAI
{
    npc_destroying_sha(Creature* creature) : SPMTrashAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_SHADOWS_OF_DESTRUCTION, 4s, 8s);
    }

protected:
    void UseSkill(uint32 eventId) override
    {
        if (eventId != EVENT_SHADOWS_OF_DESTRUCTION)
            return;

        DoCastVictim(SPELL_SHADOWS_OF_DESTRUCTION);
        events.Repeat(16s, 20s);
    }
};

// 65407 - practises at the training target beside it.
struct npc_shadopan_novice : public ScriptedAI
{
    npc_shadopan_novice(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_PRACTISE, 1s, 3s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (UpdateVictim())
        {
            DoMeleeAttackIfReady();
            return;
        }

        events.Update(diff);

        if (events.ExecuteEvent() != EVENT_PRACTISE)
            return;

        Creature* target = me->FindNearestCreature(NPC_TRAINING_TARGET, TrainingRange);
        if (!target)
            return;

        if (!me->isInFront(target, float(M_PI) / 6))
            DCPandariaSPM::FaceNow(me, target);

        me->HandleEmoteCommand(RAND(EMOTE_ONESHOT_ATTACK_UNARMED, EMOTE_ONESHOT_KICK));
        events.Repeat(2s, 3s);
    }
};

// 64549, 56767 - the archers above the two ranges. The instance script summons them and sends them away.
struct npc_shadopan_archery : public ScriptedAI
{
    npc_shadopan_archery(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->setActive(true);
        me->SetReactState(REACT_PASSIVE);
        events.ScheduleEvent(me->GetEntry() == NPC_ICE_ARCHER ? EVENT_ICE_ARROW : EVENT_FIRE_ARROW, 2s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        switch (events.ExecuteEvent())
        {
            case EVENT_ICE_ARROW:
                ShootIceArrow();
                events.Repeat(1s, 2s);
                break;
            case EVENT_FIRE_ARROW:
                DoCastSelf(SPELL_FIRE_ARROW);
                events.Repeat(14s, 19s);
                break;
            default:
                break;
        }
    }

private:
    void ShootIceArrow()
    {
        std::list<Creature*> targets;
        me->GetCreatureListWithEntryInGrid(targets, NPC_ICE_ARROW_TARGET, ArcheryRange);
        if (!targets.empty())
            DoCast(Acore::Containers::SelectRandomContainerElement(targets), SPELL_ICE_ARROW);
    }
};

// The hatreds of the Sealed Chambers: they cannot die while the Apparitions are on them.
struct SPMHatredAI : public SPMTrashAI
{
    SPMHatredAI(Creature* creature, bool melee = true) : SPMTrashAI(creature, melee) { }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damagetype,
        SpellSchoolMask damageSchoolMask) override
    {
        SPMTrashAI::DamageTaken(attacker, damage, damagetype, damageSchoolMask);

        if (damage >= me->GetHealth() && me->HasAura(SPELL_APPARITIONS))
            damage = 0;
    }
};

// 58803
struct npc_residual_hatred : public SPMHatredAI
{
    npc_residual_hatred(Creature* creature) : SPMHatredAI(creature, false) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_SHADOW_BOLT, 1300ms);
        events.ScheduleEvent(EVENT_CURSE_OF_AGONY, 5s, 10s);
        events.ScheduleEvent(EVENT_RING_OF_MALICE, 6s, 10s);
    }

protected:
    void UseSkill(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SHADOW_BOLT:
                DoCastVictim(SPELL_SHADOW_BOLT);
                events.Repeat(1300ms);
                break;
            case EVENT_CURSE_OF_AGONY:
                DoCastVictim(SPELL_CURSE_OF_AGONY);
                events.Repeat(15s, 20s);
                break;
            case EVENT_RING_OF_MALICE:
                DoCastSelf(SPELL_RING_OF_MALICE);
                events.Repeat(21s, 26s);
                break;
            default:
                break;
        }
    }
};

// 58807
struct npc_vistige_of_hatred : public SPMHatredAI
{
    npc_vistige_of_hatred(Creature* creature) : SPMHatredAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_DEATH_GRIP, 7s, 10s);
        events.ScheduleEvent(EVENT_BLACK_CLEAVE, 15s);
        events.ScheduleEvent(EVENT_TOUCH_OF_WEAKNESS, 20s, 25s);
    }

protected:
    void UseSkill(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_DEATH_GRIP:
                if (Unit* victim = me->GetVictim())
                    if (!me->IsWithinMeleeRange(victim))
                        DoCast(victim, SPELL_DEATH_GRIP);
                events.Repeat(7s, 10s);
                break;
            case EVENT_BLACK_CLEAVE:
                DoCastVictim(SPELL_BLACK_CLEAVE);
                events.Repeat(15s);
                break;
            case EVENT_TOUCH_OF_WEAKNESS:
                DoCastVictim(SPELL_TOUCH_OF_WEAKNESS);
                events.Repeat(20s, 25s);
                break;
            default:
                break;
        }
    }
};

// 58810
struct npc_fragment_of_hatred : public SPMHatredAI
{
    npc_fragment_of_hatred(Creature* creature) : SPMHatredAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_SINISTER_STRIKE, 3s, 10s);
    }

protected:
    void UseSkill(uint32 eventId) override
    {
        if (eventId != EVENT_SINISTER_STRIKE)
            return;

        DoCastVictim(SPELL_SINISTER_STRIKE);
        events.Repeat(3s, 10s);
    }
};

// 58812
struct npc_hateful_essence : public ScriptedAI
{
    npc_hateful_essence(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        ScriptedAI::InitializeAI();
    }
};

// 8271, 8272, 7121, 7126 - the archers shoot from the first to the second trigger of each range, once per instance.
class AreaTrigger_at_shadopan_archery : public AreaTriggerScript
{
public:
    AreaTrigger_at_shadopan_archery() : AreaTriggerScript("AreaTrigger_at_shadopan_archery") { }

    bool OnTrigger(Player* player, AreaTrigger const* trigger) override
    {
        InstanceScript* instance = player->GetInstanceScript();
        if (!instance)
            return false;

        switch (trigger->entry)
        {
            case AT_ICE_ARCHERY_BEGIN:
                SetArchery(instance, DATA_ICE_ARCHERY, IN_PROGRESS);
                break;
            case AT_ICE_ARCHERY_END:
                SetArchery(instance, DATA_ICE_ARCHERY, DONE);
                break;
            case AT_FIRE_ARCHERY_BEGIN:
                SetArchery(instance, DATA_FIRE_ARCHERY, IN_PROGRESS);
                break;
            case AT_FIRE_ARCHERY_END:
                SetArchery(instance, DATA_FIRE_ARCHERY, DONE);
                break;
            default:
                break;
        }

        return false;
    }

private:
    void SetArchery(InstanceScript* instance, uint32 type, uint32 state)
    {
        if (instance->GetData(type) != DONE)
            instance->SetData(type, state);
    }
};

// 115055 - Explosive: who carries it explodes in death.
class spell_shadopan_explosion : public AuraScript
{
    PrepareAuraScript(spell_shadopan_explosion);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_EXPLOSION });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_DEATH)
            GetTarget()->CastSpell(GetTarget(), SPELL_EXPLOSION, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_shadopan_explosion::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 112060 - Apparitions: a shield as big as the health of the hatred it falls on.
class spell_shadopan_apparitions : public SpellScript
{
    PrepareSpellScript(spell_shadopan_apparitions);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject const* target)
        {
            return (target->GetEntry() != NPC_RESIDUAL_HATRED && target->GetEntry() != NPC_VESTIGE_OF_HATRED &&
                target->GetEntry() != NPC_FRAGMENT_OF_HATRED) || !caster->IsWithinDist(target, ApparitionsRange);
        });
    }

    // Nobody there who could click the defender: the shield ends once the fight is on.
    void HandleAfterCast()
    {
        Unit* caster = GetCaster();
        if (caster->IsInCombat() && !DCPandariaSPM::HasHuman(caster->GetMap()))
            caster->RemoveAurasDueToSpell(SPELL_APPARITIONS);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_shadopan_apparitions::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
        AfterCast += SpellCastFn(spell_shadopan_apparitions::HandleAfterCast);
    }
};

class spell_shadopan_apparitions_aura : public AuraScript
{
    PrepareAuraScript(spell_shadopan_apparitions_aura);

    void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& canBeRecalculated)
    {
        if (Unit* owner = GetUnitOwner())
            amount = int32(owner->GetMaxHealth());
        canBeRecalculated = false;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_shadopan_apparitions_aura::CalculateAmount, EFFECT_0,
            SPELL_AURA_SCHOOL_ABSORB);
    }
};

// 111690 - Purification Ritual: the slain defender finds rest, and the hatreds around lose their shield.
class spell_purification_ritual : public SpellScript
{
    PrepareSpellScript(spell_purification_ritual);

    void HandleAfterCast()
    {
        Unit* caster = GetCaster();
        std::list<Creature*> hatreds;
        for (uint32 entry : { NPC_RESIDUAL_HATRED, NPC_VESTIGE_OF_HATRED, NPC_FRAGMENT_OF_HATRED })
        {
            std::list<Creature*> found;
            caster->GetCreatureListWithEntryInGrid(found, entry, PurificationRange);
            hatreds.splice(hatreds.end(), found);
        }

        for (Creature* hatred : hatreds)
            hatred->RemoveAurasDueToSpell(SPELL_APPARITIONS);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_purification_ritual::HandleAfterCast);
    }
};

class spell_purification_ritual_aura : public AuraScript
{
    PrepareAuraScript(spell_purification_ritual_aura);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Creature* defender = GetTarget()->ToCreature();
        if (!defender)
            return;

        defender->RemoveAurasDueToSpell(SPELL_APPARITIONS);
        defender->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_purification_ritual_aura::HandleApply, EFFECT_0,
            SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 106973 - Fire Arrow: one player, and the arrow (the effect's value) flies there.
class spell_spm_fire_arrow : public SpellScript
{
    PrepareSpellScript(spell_spm_fire_arrow);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            Player const* player = target->ToPlayer();
            return !player || !player->IsAlive() || player->IsGameMaster();
        });
        Acore::Containers::RandomResize(targets, 1);
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            GetCaster()->CastSpell(target, uint32(GetEffectValue()), true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_spm_fire_arrow::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENTRY);
        OnEffectHitTarget += SpellEffectFn(spell_spm_fire_arrow::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 106979 - Fire Arrow: the ground burns where it struck.
class spell_spm_fire_arrow_patch : public AuraScript
{
    PrepareAuraScript(spell_spm_fire_arrow_patch);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_FIRE_ARROW_BURN });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTarget()->IsPlayer())
            GetTarget()->CastSpell(GetTarget(), SPELL_FIRE_ARROW_BURN, true);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_FIRE_ARROW_BURN);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_spm_fire_arrow_patch::HandleApply, EFFECT_2, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_spm_fire_arrow_patch::HandleRemove, EFFECT_2,
            SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 128245 - Flip Out: puts one player beside the ambusher out of action (the effect's value).
class spell_spm_flip_out : public SpellScript
{
    PrepareSpellScript(spell_spm_flip_out);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            return !target->IsPlayer();
        });
        Acore::Containers::RandomResize(targets, 1);
    }

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        if (Unit* target = GetHitUnit())
            GetCaster()->CastSpell(target, uint32(GetEffectValue()), true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_spm_flip_out::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_spm_flip_out::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 106942 - Shadows of Destruction: the Destroying Sha stands still for it.
class spell_spm_shadows_of_destruction : public SpellScript
{
    PrepareSpellScript(spell_spm_shadows_of_destruction);

    void HandleBeforeCast()
    {
        Creature* caster = GetCaster()->ToCreature();
        if (!caster)
            return;

        if (Unit* target = GetExplTargetUnit())
            DCPandariaSPM::FaceNow(caster, target);
        caster->SetReactState(REACT_PASSIVE);
        caster->AttackStop();
    }

    void Register() override
    {
        BeforeCast += SpellCastFn(spell_spm_shadows_of_destruction::HandleBeforeCast);
    }
};

class spell_spm_shadows_of_destruction_aura : public AuraScript
{
    PrepareAuraScript(spell_spm_shadows_of_destruction_aura);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Creature* owner = GetTarget()->ToCreature())
            owner->SetReactState(REACT_AGGRESSIVE);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_spm_shadows_of_destruction_aura::HandleRemove, EFFECT_2,
            SPELL_AURA_MOD_PACIFY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 64430 - Death Grip of the Vestige of Hatred: the hit unit jumps to it (64431, the effect's value).
class spell_spm_death_grip : public SpellScript
{
    PrepareSpellScript(spell_spm_death_grip);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            target->CastSpell(GetCaster(), uint32(GetEffectValue()), true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_spm_death_grip::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};
}

void AddSC_shadopan_monastery_dc()
{
    using namespace ShadoPanMonastery;
    using namespace ShadoPanMonastery::Trash;
    RegisterSPMCreatureAI(npc_shadopan_ambusher);
    RegisterSPMCreatureAI(npc_shadopan_warden);
    RegisterSPMCreatureAI(npc_shadopan_stormbringer);
    RegisterSPMCreatureAI(npc_shadopan_unstable_energy);
    RegisterSPMCreatureAI(npc_shadopan_disciple);
    RegisterSPMCreatureAI(npc_ethereal_sha);
    RegisterSPMCreatureAI(npc_spm_void_sha);
    RegisterSPMCreatureAI(npc_consuming_sha);
    RegisterSPMCreatureAI(npc_destroying_sha);
    RegisterSPMCreatureAI(npc_shadopan_novice);
    RegisterSPMCreatureAI(npc_shadopan_archery);
    RegisterSPMCreatureAI(npc_residual_hatred);
    RegisterSPMCreatureAI(npc_vistige_of_hatred);
    RegisterSPMCreatureAI(npc_fragment_of_hatred);
    RegisterSPMCreatureAI(npc_hateful_essence);
    new AreaTrigger_at_shadopan_archery();
    RegisterSpellScript(spell_shadopan_explosion);
    RegisterSpellAndAuraScriptPair(spell_shadopan_apparitions, spell_shadopan_apparitions_aura);
    RegisterSpellAndAuraScriptPair(spell_purification_ritual, spell_purification_ritual_aura);
    RegisterSpellScript(spell_spm_fire_arrow);
    RegisterSpellScript(spell_spm_fire_arrow_patch);
    RegisterSpellScript(spell_spm_flip_out);
    RegisterSpellAndAuraScriptPair(spell_spm_shadows_of_destruction, spell_spm_shadows_of_destruction_aura);
    RegisterSpellScript(spell_spm_death_grip);
}
