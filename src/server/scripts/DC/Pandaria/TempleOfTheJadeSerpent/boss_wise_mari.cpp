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
 * Temple of the Jade Serpent (map 960): Wise Mari.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/TempleOfTheJadeSerpent/boss_wise_mari.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_wise_mari                     56448
 *   npc_corrupt_living_water           56511 (Call Water), 59873 (entrance trash)
 *   npc_wise_stalker                   65393
 *   spell_wise_hydrolance              106055
 *   spell_wise_hydrolance_pulse        106098
 *   spell_wise_bubble_brust            106612
 *   spell_tjs_sha_residue              106653
 *   spell_wash_away_tjs                106331
 *   spell_tjs_wash_away_proc           106334                  (binding: 08_cpp_port_bindings.sql)
 *   spell_tjs_corrupted_waters_damage  115167                  (binding: 08_cpp_port_bindings.sql)
 *   spell_tjs_hydrolance_damage        106104, 106105, 106267  (binding: 08_cpp_port_bindings.sql)
 *
 * DC deltas vs LoA:
 *   * Call Water uses the four DB-spawned fountain stalkers (LoA summoned four new ones on every reset); a stalker
 *     is summoned only if its spawn is missing. 106526 is a DEST_TARGET_ANY spell, so it is always cast at a unit.
 *   * The wise stalker fallback summon stands at the room center (LoA passed Y as Z). Corrupted Waters stays on the
 *     stalker until Mari is done: the template addon applies it, the instance removes it on DONE.
 *   * A dying Corrupt Living Water summons its three Corrupt Droplets directly. 106233 is a pet-category summon,
 *     and AC unsummons a creature's older pet-category summon of the same entry, so three casts of 106762 would
 *     leave one droplet.
 *   * Hydrolance pulses are cast triggered (a pulse must not fail while Mari casts Call Water). The hydrolance
 *     damage spells and Wash Away keep only units the caster can attack (DEST_AREA_ENTRY and CONE_ENTRY without
 *     conditions also hit Mari's own adds); Wash Away is a narrow line in front of Mari, not the 60 degree default
 *     cone. An interrupted Hydrolance or Call Water is cast again.
 *   * Defeat: the encounter is DONE at once (the doors open), Mari kneels and says the three death lines (LoA said
 *     only the first), then kills herself with Quiet Suicide; the kill and the loot go to her loot recipient.
 *     Blessing of the Waterspeaker and Purified Water are added per player (their effects are area auras).
 *   * Dry (128437, an achievement helper) is not cast. No challenge mode code.
 */

#include "CreatureScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "PassiveAI.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "temple_of_the_jade_serpent.h"
#include <list>

namespace TempleOfTheJadeSerpent::WiseMari
{
enum Texts
{
    SAY_BOSS_EMOTE_AGGRO            = 0,
    SAY_AGGRO                       = 1,
    SAY_CALL_WATER                  = 2,
    SAY_PHASE_SWITCH                = 3,
    EMOTE_PHASE_SWITCH              = 4,
    SAY_DEATH_1                     = 5,
    SAY_DEATH_2                     = 6,
    SAY_DEATH_3                     = 7,
    SAY_KILL_PLAYER                 = 8,

    // Corrupt Living Water
    EMOTE_LIVING_WATER_RISE         = 0
};

enum Spells
{
    SPELL_WATER_BUBBLE              = 106062,
    SPELL_CALL_WATER                = 106526,
    SPELL_CORRUPTED_FOUNTAIN        = 106518,
    SPELL_HYDROLANCE_PRECAST        = 115220,
    SPELL_HYDROLANCE                = 106055,
    SPELL_HYDROLANCE_PULSE_AURA     = 106098,
    SPELL_HYDROLANCE_PULSE          = 106104,
    SPELL_HYDROLANCE_DMG            = 106105,
    SPELL_HYDROLANCE_DMG_BOTTOM     = 106267,
    SPELL_BUBBLE_BURST              = 106612,
    SPELL_WASH_AWAY                 = 106331,
    SPELL_KNEEL                     = 115368,
    SPELL_RELEASED_FROM_SHA         = 106770,
    SPELL_CLEANSING_WATERS          = 106771,
    SPELL_CLAIMING_WATERS           = 115622,
    SPELL_BLESSING_OF_WATERSPEAKER  = 121483,
    SPELL_PURIFIED_WATER            = 118714,

    // Corrupt Living Water
    SPELL_SHA_RESIDUE               = 106653
};

enum Events
{
    EVENT_CALL_WATER                = 1,
    EVENT_HYDROLANCE_START,
    EVENT_HYDROLANCE,
    EVENT_BUBBLE_BURST,
    EVENT_SWITCH_PHASE_TWO,

    // After the defeat
    EVENT_DEATH_TALK_1,
    EVENT_DEATH_TALK_2,
    EVENT_DEATH_TALK_3,
    EVENT_DONE
};

enum HydrolanceSides
{
    HYDROLANCE_BOTTOM               = 0,
    HYDROLANCE_LEFT                 = 1,
    HYDROLANCE_RIGHT                = 2,
    HYDROLANCE_SIDE_COUNT           = 3
};

uint8 const FountainCount = 4;
uint8 const DropletCount = 3;
float const MariReach = 16.5f;

Position const HydrolanceLeftPoints[5] =
{
    { 1061.411f, -2570.721f, 174.2403f, 0.0f },
    { 1058.921f, -2573.487f, 174.2403f, 0.0f },
    { 1055.910f, -2575.674f, 174.2403f, 0.0f },
    { 1052.511f, -2577.188f, 174.2403f, 0.0f },
    { 1048.871f, -2577.961f, 174.2403f, 0.0f }
};

Position const HydrolanceRightPoints[5] =
{
    { 1035.333f, -2573.693f, 174.2403f, 0.0f },
    { 1032.795f, -2570.971f, 174.2403f, 0.0f },
    { 1030.878f, -2567.781f, 174.2403f, 0.0f },
    { 1029.667f, -2564.263f, 174.2403f, 0.0f },
    { 1029.213f, -2560.569f, 174.2403f, 0.0f }
};

Position const MariDeathFacingPoint = { 1049.362f, -2552.748f, 174.24f, 0.0f };

struct boss_wise_mari : public BossAI
{
    boss_wise_mari(Creature* creature) : BossAI(creature, DATA_WISE_MARI) { }

    void Reset() override
    {
        _Reset();
        _outroEvents.Reset();
        _defeated = false;
        _fightWon = false;
        _phaseTwo = false;
        _waterDeaths = 0;
        _hydrolanceSide = HYDROLANCE_BOTTOM;

        me->RemoveAurasDueToSpell(SPELL_WATER_BUBBLE);
        me->RemoveAurasDueToSpell(SPELL_WASH_AWAY);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetImmuneToAll(false);
        me->SetReactState(REACT_PASSIVE);
        me->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, MariReach);
        me->SetFloatValue(UNIT_FIELD_COMBATREACH, MariReach);
        ClearFountains();
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        Talk(SAY_AGGRO);
        Talk(SAY_BOSS_EMOTE_AGGRO);
        DoCastSelf(SPELL_WATER_BUBBLE, true);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_CALL_WATER, 8s);
        events.ScheduleEvent(EVENT_HYDROLANCE_START, 10s);

        if (Creature* stalker = instance->GetCreature(DATA_WISE_STALKER))
        {
            if (stalker->IsAIEnabled)
                stalker->AI()->DoAction(ACTION_STALKER_START);
        }
        else if (Creature* stalker = me->SummonCreature(NPC_WISE_STALKER, MariRoomCenter))
        {
            if (stalker->IsAIEnabled)
                stalker->AI()->DoAction(ACTION_STALKER_START);
        }
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);

        // Only the living water fights; the stalkers stay out of combat.
        if (summon->GetEntry() == NPC_CORRUPT_LIVING_WATER && me->IsEngaged())
            DoZoneInCombat(summon);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_KILL_PLAYER);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damagetype,
        SpellSchoolMask damageSchoolMask) override
    {
        BossAI::DamageTaken(attacker, damage, damagetype, damageSchoolMask);

        if (_fightWon || damage < me->GetHealth())
            return;

        damage = 0;
        if (!_defeated)
            Defeat();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_defeated)
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        DespawnDroplets();
        BossAI::EnterEvadeMode(why);
    }

    void OnSpellFailed(SpellInfo const* spell) override
    {
        BossAI::OnSpellFailed(spell);

        if (_defeated || _phaseTwo)
            return;

        // The hydrolance cycle and the waters go on from the spell scripts and the water deaths: try again.
        if (spell->Id == SPELL_HYDROLANCE)
            events.RescheduleEvent(EVENT_HYDROLANCE_START, 2s);
        else if (spell->Id == SPELL_CALL_WATER)
            events.RescheduleEvent(EVENT_CALL_WATER, 2s);
    }

    void DoAction(int32 action) override
    {
        if (_defeated || !me->IsEngaged())
            return;

        switch (action)
        {
            case ACTION_LIVING_WATER_DIED:
                if (++_waterDeaths >= FountainCount)
                    events.ScheduleEvent(EVENT_BUBBLE_BURST, 4s, 6s);
                else
                    events.ScheduleEvent(EVENT_CALL_WATER, 12s, 16s);
                break;
            case ACTION_HYDROLANCE:
                if (_phaseTwo)
                    break;
                events.ScheduleEvent(EVENT_HYDROLANCE, 250ms);
                events.ScheduleEvent(EVENT_HYDROLANCE_START, 8s, 12s);
                break;
            case ACTION_WASH_AWAY:
                if (_phaseTwo)
                    break;
                _phaseTwo = true;
                events.Reset();
                events.ScheduleEvent(EVENT_SWITCH_PHASE_TWO, 500ms);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (_defeated)
        {
            _outroEvents.Update(diff);
            while (uint32 eventId = _outroEvents.ExecuteEvent())
                ExecuteOutroEvent(eventId);
            return;
        }

        if (!UpdateVictim())
            return;

        // Mari never turns to a target: her facing aims Hydrolance and Wash Away.
        if (me->GetTarget())
            me->SetTarget();

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CALL_WATER:
                if (Creature* fountain = GetFountainStalker(_waterDeaths))
                {
                    Talk(SAY_CALL_WATER);
                    me->CastSpell(fountain, SPELL_CALL_WATER, false);
                    fountain->AddAura(SPELL_CORRUPTED_FOUNTAIN, fountain);
                }
                break;
            case EVENT_HYDROLANCE_START:
                StartHydrolance();
                break;
            case EVENT_HYDROLANCE:
                HydrolanceSideDamage();
                _hydrolanceSide = (_hydrolanceSide + 1) % HYDROLANCE_SIDE_COUNT;
                break;
            case EVENT_BUBBLE_BURST:
                DoCastSelf(SPELL_BUBBLE_BURST);
                break;
            case EVENT_SWITCH_PHASE_TWO:
                Talk(SAY_PHASE_SWITCH);
                Talk(EMOTE_PHASE_SWITCH);
                me->RemoveAurasDueToSpell(SPELL_WATER_BUBBLE);
                DoCastSelf(SPELL_WASH_AWAY, true);
                break;
            default:
                break;
        }
    }

private:
    void ExecuteOutroEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_DEATH_TALK_1:
                Talk(SAY_DEATH_1);
                _outroEvents.ScheduleEvent(EVENT_DEATH_TALK_2, 3s);
                break;
            case EVENT_DEATH_TALK_2:
                Talk(SAY_DEATH_2);
                _outroEvents.ScheduleEvent(EVENT_DEATH_TALK_3, 3s);
                break;
            case EVENT_DEATH_TALK_3:
                Talk(SAY_DEATH_3);
                _outroEvents.ScheduleEvent(EVENT_DONE, 3s);
                break;
            case EVENT_DONE:
                _fightWon = true;
                me->GetMap()->DoForAllPlayers([](Player* player)
                {
                    if (!player->IsAlive() || player->IsGameMaster())
                        return;

                    player->AddAura(SPELL_BLESSING_OF_WATERSPEAKER, player);
                    player->AddAura(SPELL_PURIFIED_WATER, player);
                });

                if (!me->hasLootRecipient())
                    if (Player* player = me->SelectNearestPlayer(100.0f))
                        me->SetLootRecipient(player);

                DoCastSelf(SPELL_QUIET_SUICIDE, true);
                break;
            default:
                break;
        }
    }

    // Wise Mari is "killed" at 1 health: the encounter ends, she kneels, speaks, and then dies by her own spell.
    void Defeat()
    {
        _defeated = true;
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_WASH_AWAY);
        me->RemoveAurasDueToSpell(SPELL_WATER_BUBBLE);
        me->RemoveAurasDueToSpell(SPELL_HYDROLANCE_PULSE_AURA);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetImmuneToAll(true);
        me->SetFacingTo(me->GetAngle(MariDeathFacingPoint.GetPositionX(), MariDeathFacingPoint.GetPositionY()));
        ClearFountains();

        DoCastSelf(SPELL_KNEEL, true);
        DoCastSelf(SPELL_RELEASED_FROM_SHA, true);
        DoCastSelf(SPELL_CLEANSING_WATERS, true);
        DoCastSelf(SPELL_CLAIMING_WATERS, true);
        _outroEvents.ScheduleEvent(EVENT_DEATH_TALK_1, 1s);
    }

    void StartHydrolance()
    {
        float facing = 0.0f;
        switch (_hydrolanceSide)
        {
            case HYDROLANCE_BOTTOM:
            {
                std::list<Creature*> stalkers;
                me->GetCreatureListWithEntryInGrid(stalkers, NPC_SPLASH_STALKER, 50.0f);
                for (Creature* stalker : stalkers)
                    stalker->CastSpell(stalker, SPELL_HYDROLANCE_PRECAST, true);
                facing = 1.23f;
                break;
            }
            case HYDROLANCE_LEFT:
                for (Position const& pos : HydrolanceLeftPoints)
                    me->CastSpell(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(),
                        SPELL_HYDROLANCE_PRECAST, true);
                facing = 5.25f;
                break;
            case HYDROLANCE_RIGHT:
                for (Position const& pos : HydrolanceRightPoints)
                    me->CastSpell(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(),
                        SPELL_HYDROLANCE_PRECAST, true);
                facing = 3.55f;
                break;
            default:
                break;
        }

        // The pulse aura reads the facing when the cast ends: set it now, not when the facing spline ends.
        me->SetFacingTo(facing);
        me->SetOrientation(facing);
        DoCastSelf(SPELL_HYDROLANCE);
    }

    void HydrolanceSideDamage()
    {
        switch (_hydrolanceSide)
        {
            case HYDROLANCE_BOTTOM:
            {
                std::list<Creature*> stalkers;
                me->GetCreatureListWithEntryInGrid(stalkers, NPC_SPLASH_STALKER, 50.0f);
                for (Creature* stalker : stalkers)
                    stalker->CastSpell(stalker, SPELL_HYDROLANCE_DMG_BOTTOM, true);
                break;
            }
            case HYDROLANCE_LEFT:
                for (Position const& pos : HydrolanceLeftPoints)
                    me->CastSpell(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(),
                        SPELL_HYDROLANCE_DMG, true);
                break;
            case HYDROLANCE_RIGHT:
                for (Position const& pos : HydrolanceRightPoints)
                    me->CastSpell(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(),
                        SPELL_HYDROLANCE_DMG, true);
                break;
            default:
                break;
        }
    }

    // The fountain stalker the next living water rises from: the DB spawn at that fountain, or a stand-in.
    Creature* GetFountainStalker(uint8 index)
    {
        if (index >= FountainCount)
            return nullptr;

        Position const& pos = FountainTriggerPosition[index];
        std::list<Creature*> stalkers;
        me->GetCreatureListWithEntryInGrid(stalkers, NPC_FOUNTAIN_STALKER, 60.0f);
        for (Creature* stalker : stalkers)
            if (stalker->GetExactDist2d(pos.GetPositionX(), pos.GetPositionY()) < 3.0f)
                return stalker;

        return me->SummonCreature(NPC_FOUNTAIN_STALKER, pos);
    }

    void ClearFountains()
    {
        std::list<Creature*> stalkers;
        me->GetCreatureListWithEntryInGrid(stalkers, NPC_FOUNTAIN_STALKER, 60.0f);
        for (Creature* stalker : stalkers)
            stalker->RemoveAurasDueToSpell(SPELL_CORRUPTED_FOUNTAIN);
    }

    void DespawnDroplets()
    {
        std::list<Creature*> droplets;
        me->GetCreatureListWithEntryInGrid(droplets, { NPC_CORRUPT_DROPLET, NPC_CORRUPT_DROPLET_2 }, 100.0f);
        for (Creature* droplet : droplets)
            if (droplet->IsSummon())
                droplet->DespawnOrUnsummon();
    }

    EventMap _outroEvents;
    bool _defeated = false;
    bool _fightWon = false;
    bool _phaseTwo = false;
    uint8 _waterDeaths = 0;
    uint8 _hydrolanceSide = HYDROLANCE_BOTTOM;
};

struct npc_corrupt_living_water : public ScriptedAI
{
    npc_corrupt_living_water(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        if (me->GetEntry() == NPC_CORRUPT_LIVING_WATER)
            Talk(EMOTE_LIVING_WATER_RISE);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (_burst || damage < me->GetHealth())
            return;

        // The water bursts into droplets and leaves a pool of Sha Residue; the blow still kills it.
        _burst = true;
        Player* target = me->SelectNearestPlayer(100.0f);
        for (uint8 i = 0; i < DropletCount; ++i)
        {
            TempSummon* droplet = me->SummonCreature(NPC_CORRUPT_DROPLET, me->GetRandomNearPosition(4.0f),
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS);
            if (droplet && target && droplet->IsAIEnabled)
                droplet->AI()->AttackStart(target);
        }

        DoCastSelf(SPELL_SHA_RESIDUE, true);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (me->GetEntry() != NPC_CORRUPT_LIVING_WATER)
            return;

        if (Creature* mari = _instance->GetCreature(DATA_WISE_MARI))
            if (mari->IsAIEnabled)
                mari->AI()->DoAction(ACTION_LIVING_WATER_DIED);
    }

private:
    InstanceScript* _instance;
    bool _burst = false;
};

// The stalker in the middle of Mari's room that pulses Corrupted Waters.
struct npc_wise_stalker : public NullCreatureAI
{
    npc_wise_stalker(Creature* creature) : NullCreatureAI(creature) { }

    void DoAction(int32 action) override
    {
        if (action == ACTION_STALKER_START)
        {
            if (!me->HasAura(SPELL_CORRUPTED_WATERS))
                me->CastSpell(me, SPELL_CORRUPTED_WATERS, true);
        }
        else if (action == ACTION_STALKER_STOP)
            me->RemoveAurasDueToSpell(SPELL_CORRUPTED_WATERS);
    }
};

// 106098 - Hydrolance: the pulses walk outward along Mari's facing, 2 yards per tick.
class spell_wise_hydrolance_pulse : public AuraScript
{
    PrepareAuraScript(spell_wise_hydrolance_pulse);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HYDROLANCE_PULSE });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();

        Unit* caster = GetCaster();
        if (!caster)
            return;

        float x = 0.0f;
        float y = 0.0f;
        caster->GetNearPoint2D(x, y, _tick * 2.0f, caster->GetOrientation());
        caster->CastSpell(x, y, caster->GetPositionZ(), SPELL_HYDROLANCE_PULSE, true);
        ++_tick;
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Creature* owner = GetTarget()->ToCreature())
            if (owner->IsAIEnabled)
                owner->AI()->DoAction(ACTION_HYDROLANCE);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_wise_hydrolance_pulse::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
        OnEffectRemove += AuraEffectRemoveFn(spell_wise_hydrolance_pulse::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }

    uint8 _tick = 0;
};

// 106055 - Hydrolance
class spell_wise_hydrolance : public SpellScript
{
    PrepareSpellScript(spell_wise_hydrolance);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HYDROLANCE_PULSE_AURA });
    }

    void HandleAfterCast()
    {
        if (Unit* caster = GetCaster())
            caster->CastSpell(caster, SPELL_HYDROLANCE_PULSE_AURA, true);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_wise_hydrolance::HandleAfterCast);
    }
};

// 106612 - Bubble Burst
class spell_wise_bubble_brust : public SpellScript
{
    PrepareSpellScript(spell_wise_bubble_brust);

    void HandleAfterCast()
    {
        Unit* caster = GetCaster();
        if (Creature* mari = caster ? caster->ToCreature() : nullptr)
            if (mari->IsAIEnabled)
                mari->AI()->DoAction(ACTION_WASH_AWAY);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_wise_bubble_brust::HandleAfterCast);
    }
};

// 106104, 106105, 106267 - Hydrolance Pulse: only what the caster may attack.
class spell_tjs_hydrolance_damage : public SpellScript
{
    PrepareSpellScript(spell_tjs_hydrolance_damage);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        SpellInfo const* spellInfo = GetSpellInfo();
        targets.remove_if([caster, spellInfo](WorldObject* target)
        {
            Unit* unit = target->ToUnit();
            return !caster || !unit || !caster->IsValidAttackTarget(unit, spellInfo);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tjs_hydrolance_damage::FilterTargets, EFFECT_0,
            TARGET_UNIT_DEST_AREA_ENTRY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tjs_hydrolance_damage::FilterTargets, EFFECT_1,
            TARGET_UNIT_DEST_AREA_ENTRY);
    }
};

// 115167 - Corrupted Waters: only players standing in the corrupted water.
class spell_tjs_corrupted_waters_damage : public SpellScript
{
    PrepareSpellScript(spell_tjs_corrupted_waters_damage);

    static bool InCorruptedWater(Player const* player)
    {
        float const z = player->GetPositionZ();
        float const dist = player->GetDistance(MariRoomCenter);
        bool const front = MariRoomCenter.HasInArc(float(M_PI), player);

        if (((front && dist < 20.0f) || (!front && dist < 14.0f)) && z > 174.05f && z < 174.23f)
            return true;

        return dist < 30.0f && z > 170.19f && z < 170.215f;
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            Player* player = target->ToPlayer();
            return !player || !InCorruptedWater(player);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tjs_corrupted_waters_damage::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tjs_corrupted_waters_damage::FilterTargets,
            EFFECT_1, TARGET_UNIT_SRC_AREA_ENTRY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tjs_corrupted_waters_damage::FilterTargets,
            EFFECT_2, TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// 106653 - Sha Residue
class spell_tjs_sha_residue : public AuraScript
{
    PrepareAuraScript(spell_tjs_sha_residue);

    void HandleCalcPeriodic(AuraEffect const* /*aurEff*/, bool& /*isPeriodic*/, int32& amplitude)
    {
        amplitude = 1 * IN_MILLISECONDS;
    }

    void Register() override
    {
        DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(spell_tjs_sha_residue::HandleCalcPeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};

// 106331 - Wash Away: Mari turns a little on every tick.
class spell_wash_away_tjs : public AuraScript
{
    PrepareAuraScript(spell_wash_away_tjs);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* owner = GetTarget();
        float const facing = Position::NormalizeOrientation(owner->GetOrientation() + float(M_PI) / 40.0f);
        owner->SetFacingTo(facing);
        owner->SetOrientation(facing);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_wash_away_tjs::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 106334 - Wash Away: a jet of water in a line in front of Mari; the raised floor is dry.
class spell_tjs_wash_away_proc : public SpellScript
{
    PrepareSpellScript(spell_tjs_wash_away_proc);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        SpellInfo const* spellInfo = GetSpellInfo();
        targets.remove_if([caster, spellInfo](WorldObject* target)
        {
            Unit* unit = target->ToUnit();
            if (!caster || !unit || !caster->IsValidAttackTarget(unit, spellInfo))
                return true;

            // The raised stones round her, the dry places of this phase, lie at 174.698.
            return unit->GetPositionZ() > 174.6f || !caster->HasInLine(unit, unit->GetObjectSize(), 1.5f);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tjs_wash_away_proc::FilterTargets, EFFECT_0,
            TARGET_UNIT_CONE_ENTRY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tjs_wash_away_proc::FilterTargets, EFFECT_1,
            TARGET_UNIT_CONE_ENTRY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tjs_wash_away_proc::FilterTargets, EFFECT_2,
            TARGET_UNIT_CONE_ENTRY);
    }
};
}

void AddSC_boss_wise_mari()
{
    using namespace TempleOfTheJadeSerpent;
    using namespace TempleOfTheJadeSerpent::WiseMari;
    RegisterTJSCreatureAI(boss_wise_mari);
    RegisterTJSCreatureAI(npc_corrupt_living_water);
    RegisterTJSCreatureAI(npc_wise_stalker);
    RegisterSpellScript(spell_wise_hydrolance_pulse);
    RegisterSpellScript(spell_wise_hydrolance);
    RegisterSpellScript(spell_wise_bubble_brust);
    RegisterSpellScript(spell_tjs_hydrolance_damage);
    RegisterSpellScript(spell_tjs_corrupted_waters_damage);
    RegisterSpellScript(spell_tjs_sha_residue);
    RegisterSpellScript(spell_wash_away_tjs);
    RegisterSpellScript(spell_tjs_wash_away_proc);
}
