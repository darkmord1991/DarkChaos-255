/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// DarkChaos downport of the Blackrock Caverns trash, Raz the Crazed and the area triggers, from CataTC 4.3.4.
// AC deltas vs the source:
//   * single-target trash spells         -> cast on the victim (CataTC cast Red-Hot Poker, Shackles, Head Crack and
//                                           Infected Wound on the caster itself, which the spells' enemy target
//                                           refuses)
//   * Twilight Sadist                    -> its own spells (Inflict Pain, Heart-seeker Blade, Short Throw, Sinister
//                                           Strike); CataTC's event ids overlapped the Torturer's and it never cast
//                                           them
//   * Twilight Flame Caller              -> despawns its Fire Cyclones before summoning them again on reset
//   * Raz the Crazed                     -> npc_escortAI; set up once on his first Reset (no JustAppeared here),
//                                           cannot be killed by damage (Cata's UNKILLABLE static flag), dies to
//                                           Stop Heart through KillSelf (29878 is not a client spell here)
//   * Furious Swipe                      -> also cast twice on heroic, cast without a unit target (cone)
//   * quest area triggers                -> no 89457 (Cata phase update; this core has no Cata phasing)

#include "CreatureAI.h"
#include "GossipDef.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedEscortAI.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "blackrock_caverns.h"

namespace BlackrockCaverns
{
/*#####
# npc_fire_cyclone
#####*/

enum FireCyclone
{
    SPELL_FIRE_CYCLONE_AURA     = 74851,
    EVENT_FIRE_CYCLONE_AURA     = 1
};

struct npc_fire_cyclone : public ScriptedAI
{
    npc_fire_cyclone(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        _events.ScheduleEvent(EVENT_FIRE_CYCLONE_AURA, 100ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId != EVENT_FIRE_CYCLONE_AURA)
                continue;

            DoCastSelf(SPELL_FIRE_CYCLONE_AURA, true);
            _events.Repeat(4s);
        }
    }

private:
    EventMap _events;
};

/*#####
# npc_twilight_flame_caller
#####*/

enum TwilightFlameCaller
{
    SPELL_FIRE_CHANNELING_1 = 74911,
    SPELL_FIRE_CHANNELING_2 = 74912,
    SPELL_BLAST_WAVE        = 76473,
    SPELL_CALL_FLAMES       = 76325,
    NPC_FIRE_CYCLONE        = 40164,

    EVENT_CHANNEL           = 1,
    EVENT_BLAST_WAVE,
    EVENT_CALL_FLAMES
};

Position const FireCycloneSummonPositions[6] =
{
    { 162.5990f, 1085.321f, 201.1190f, 0.0f },
    { 170.5469f, 1063.403f, 201.1409f, 0.0f },
    { 191.2326f, 1100.160f, 201.1071f, 0.0f },
    { 228.0816f, 1106.000f, 201.1292f, 0.0f },
    { 252.8351f, 1095.127f, 201.1436f, 0.0f },
    { 253.6476f, 1070.226f, 201.1344f, 0.0f }
};

struct npc_twilight_flame_caller : public ScriptedAI
{
    npc_twilight_flame_caller(Creature* creature) : ScriptedAI(creature), _summons(me), _channelSpell(0),
        _combatPhase(false) { }

    void Reset() override
    {
        _combatPhase = false;
        _channelSpell = 0;
        _events.Reset();
        _summons.DespawnAll();

        // The two flame callers at the entrance each keep three Fire Cyclones going (their spawn spots, as Cata)
        uint8 first = 0;
        if (me->GetPositionX() > 172.0f && me->GetPositionX() < 173.0f && me->GetPositionY() > 1086.0f
            && me->GetPositionY() < 1087.0f)
        {
            _channelSpell = SPELL_FIRE_CHANNELING_1;
            first = 0;
        }
        else if (me->GetPositionX() > 247.0f && me->GetPositionX() < 248.0f && me->GetPositionY() > 1081.0f
            && me->GetPositionY() < 1082.0f)
        {
            _channelSpell = SPELL_FIRE_CHANNELING_2;
            first = 3;
        }

        if (_channelSpell)
        {
            for (uint8 i = first; i < first + 3; ++i)
                me->SummonCreature(NPC_FIRE_CYCLONE, FireCycloneSummonPositions[i], TEMPSUMMON_CORPSE_DESPAWN, 0);

            _events.ScheduleEvent(EVENT_CHANNEL, 100ms);
        }
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _summons.DespawnAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.Reset();
        _combatPhase = true;
        _events.ScheduleEvent(EVENT_BLAST_WAVE, 8s, 10s);
        _events.ScheduleEvent(EVENT_CALL_FLAMES, 10s, 14s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        if (!_combatPhase)
        {
            while (uint32 eventId = _events.ExecuteEvent())
            {
                if (eventId != EVENT_CHANNEL)
                    continue;

                DoCastSelf(_channelSpell);
                _events.Repeat(12s);
            }
            return;
        }

        if (!UpdateVictim())
            return;

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BLAST_WAVE:
                    DoCastSelf(SPELL_BLAST_WAVE);
                    _events.Repeat(16s, 20s);
                    break;
                case EVENT_CALL_FLAMES:
                    DoCastSelf(SPELL_CALL_FLAMES);
                    _events.Repeat(12s, 15s);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    SummonList _summons;
    uint32 _channelSpell;
    bool _combatPhase;
};

/*#####
# npc_twilight_torturer / npc_twilight_sadist
#####*/

enum TwilightTorturer
{
    SPELL_INFLICT_PAIN_OOC  = 75590,    // out of combat, on the prisoners (conditions)
    SPELL_RED_HOT_POKER     = 76478,
    SPELL_SHACKLES          = 76484,
    SPELL_WILD_BEATDOWN     = 76487,

    EVENT_INFLICT_PAIN_OOC  = 1,
    EVENT_RED_HOT_POKER,
    EVENT_SHACKLES,
    EVENT_WILD_BEATDOWN
};

struct npc_twilight_torturer : public ScriptedAI
{
    npc_twilight_torturer(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        if (!me->GetWaypointPath())
            _events.ScheduleEvent(EVENT_INFLICT_PAIN_OOC, 6s, 18s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.Reset();
        _events.ScheduleEvent(EVENT_RED_HOT_POKER, 9s);
        _events.ScheduleEvent(EVENT_SHACKLES, 13s);
        _events.ScheduleEvent(EVENT_WILD_BEATDOWN, 17s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        if (!me->IsInCombat())
        {
            while (uint32 eventId = _events.ExecuteEvent())
            {
                if (eventId != EVENT_INFLICT_PAIN_OOC)
                    continue;

                DoCastSelf(SPELL_INFLICT_PAIN_OOC);
                _events.Repeat(25s, 32s);
            }
            return;
        }

        if (!UpdateVictim())
            return;

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_RED_HOT_POKER:
                    DoCastVictim(SPELL_RED_HOT_POKER);
                    _events.Repeat(16s, 20s);
                    break;
                case EVENT_SHACKLES:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 30.0f, true))
                        DoCast(target, SPELL_SHACKLES);
                    _events.Repeat(12s, 15s);
                    break;
                case EVENT_WILD_BEATDOWN:
                    DoCastSelf(SPELL_WILD_BEATDOWN);
                    _events.Repeat(12s, 15s);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
};

enum TwilightSadist
{
    SPELL_INFLICT_PAIN          = 76497,
    SPELL_HEART_SEEKER_BLADE    = 76502,
    SPELL_SHORT_THROW           = 76572,
    SPELL_SINISTER_STRIKE       = 76500,

    EVENT_SADIST_INFLICT_PAIN_OOC   = 1,
    EVENT_SADIST_INFLICT_PAIN,
    EVENT_HEART_SEEKER_BLADE,
    EVENT_SHORT_THROW,
    EVENT_SINISTER_STRIKE
};

struct npc_twilight_sadist : public ScriptedAI
{
    npc_twilight_sadist(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        if (!me->GetWaypointPath())
            _events.ScheduleEvent(EVENT_SADIST_INFLICT_PAIN_OOC, 6s, 18s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.Reset();
        _events.ScheduleEvent(EVENT_SADIST_INFLICT_PAIN, 9s);
        _events.ScheduleEvent(EVENT_HEART_SEEKER_BLADE, 13s);
        _events.ScheduleEvent(EVENT_SHORT_THROW, 17s);
        _events.ScheduleEvent(EVENT_SINISTER_STRIKE, 5s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        if (!me->IsInCombat())
        {
            while (uint32 eventId = _events.ExecuteEvent())
            {
                if (eventId != EVENT_SADIST_INFLICT_PAIN_OOC)
                    continue;

                DoCastSelf(SPELL_INFLICT_PAIN_OOC);
                _events.Repeat(25s, 32s);
            }
            return;
        }

        if (!UpdateVictim())
            return;

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SADIST_INFLICT_PAIN:
                    DoCastVictim(SPELL_INFLICT_PAIN);
                    _events.Repeat(16s, 20s);
                    break;
                case EVENT_HEART_SEEKER_BLADE:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                        DoCast(target, SPELL_HEART_SEEKER_BLADE);
                    _events.Repeat(12s, 15s);
                    break;
                case EVENT_SHORT_THROW:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 30.0f, true))
                        DoCast(target, SPELL_SHORT_THROW);
                    _events.Repeat(12s, 15s);
                    break;
                case EVENT_SINISTER_STRIKE:
                    DoCastVictim(SPELL_SINISTER_STRIKE);
                    _events.Repeat(7s, 9s);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
};

/*#####
# npc_mad_prisoner / npc_crazed_mage
#####*/

enum MadPrisoner
{
    SPELL_HEAD_CRACK        = 77568,
    SPELL_INFECTED_WOUND    = 76512,
    SPELL_ENRAGE            = 8599,

    EVENT_HEAD_CRACK        = 1,
    EVENT_INFECTED_WOUND,
    EVENT_ENRAGE
};

// Mad Prisoner and Crazed Mage share the same three abilities in CataTC
struct npc_brc_prisoner_base : public ScriptedAI
{
    npc_brc_prisoner_base(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.Reset();
        _events.ScheduleEvent(EVENT_HEAD_CRACK, 9s);
        _events.ScheduleEvent(EVENT_INFECTED_WOUND, 13s);
        _events.ScheduleEvent(EVENT_ENRAGE, 17s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_HEAD_CRACK:
                    DoCastVictim(SPELL_HEAD_CRACK);
                    _events.Repeat(16s, 20s);
                    break;
                case EVENT_INFECTED_WOUND:
                    DoCastVictim(SPELL_INFECTED_WOUND);
                    _events.Repeat(12s, 15s);
                    break;
                case EVENT_ENRAGE:
                    DoCastSelf(SPELL_ENRAGE);
                    _events.Repeat(12s, 15s);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
};

struct npc_mad_prisoner : public npc_brc_prisoner_base
{
    npc_mad_prisoner(Creature* creature) : npc_brc_prisoner_base(creature) { }
};

struct npc_crazed_mage : public npc_brc_prisoner_base
{
    npc_crazed_mage(Creature* creature) : npc_brc_prisoner_base(creature) { }
};

/*#####
# npc_raz_the_crazed
#####*/

enum RazTheCrazed
{
    // Texts
    SAY_SMASH                           = 0,
    SAY_TIRED                           = 1,

    // Spells
    SPELL_AGGRO_NEARBY_TARGETS          = 80189,
    SPELL_HIGH_SECURITY_SHADOW_PRISON   = 79725,
    SPELL_LEAP_FROM_CAGE                = 79720,
    SPELL_LEAP_FROM_BRIDGE              = 80273,
    SPELL_LEAP_FROM_LEDGE               = 80300,
    SPELL_LEAP_OVER_BORER_PACKS         = 80305,
    SPELL_LEAP_AT_OBSIDIUS              = 80320,
    SPELL_FURIOUS_SWIPE                 = 80206,
    SPELL_FURIOUS_RAGE                  = 80218,
    SPELL_STOP_HEART                    = 82393,

    EVENT_SAY_SMASH                     = 1,
    EVENT_START_ESCORT_PATH,
    EVENT_FACE_TO_THE_SIDE,
    EVENT_LEAP_FROM_BRIDGE,
    EVENT_LEAP_FROM_LEDGE,
    EVENT_LEAP_OVER_BORER_PACKS,
    EVENT_RESUME_ESCORT,
    EVENT_LEAP_AT_OBSIDIUS,
    EVENT_KILL_RAZ
};

Position const RazPathRomogg[] =
{
    { 208.311f,  946.102f,  191.0072f },
    { 216.6545f, 913.2952f, 190.9795f },
    { 230.5486f, 910.7917f, 191.057f  },
    { 242.2326f, 905.5382f, 190.97f   },
    { 255.8333f, 910.5886f, 191.0629f },
    { 268.3038f, 918.5191f, 190.9722f },
    { 288.9861f, 949.3038f, 190.8299f },
    { 314.5087f, 949.7239f, 191.1788f },
    { 345.4254f, 948.5174f, 190.9669f },
    { 375.7309f, 949.0417f, 192.2794f },
    { 398.0313f, 945.6302f, 193.3367f },
    { 470.9601f, 905.092f,  165.8345f }
};

Position const RazPathCorla[] =
{
    { 283.8698f, 817.0018f, 99.45939f },
    { 273.4479f, 816.1007f, 95.95034f }
};

uint32 const RazBridgeWaypoint = 10;

struct npc_raz_the_crazed : public npc_escortAI
{
    npc_raz_the_crazed(Creature* creature) : npc_escortAI(creature), _instance(creature->GetInstanceScript()),
        _areaIndex(RAZ_AREA_INDEX_ROMOGG), _initialized(false), _allowDeath(false) { }

    void Reset() override
    {
        if (_initialized || !_instance)
            return;

        // CataTC did this in JustAppeared: Raz is only ever summoned by the instance, once per area
        _initialized = true;
        _areaIndex = _instance->GetData(DATA_RAZ_LAST_AREA_INDEX);
        me->SetWalk(false);
        SetDespawnAtEnd(false);
        SetDespawnAtFar(false);

        switch (_areaIndex)
        {
            case RAZ_AREA_INDEX_ROMOGG:
                me->SetDisableGravity(true);
                me->SetHover(true);
                for (uint8 i = 0; i < std::size(RazPathRomogg); ++i)
                    AddWaypoint(i, RazPathRomogg[i].GetPositionX(), RazPathRomogg[i].GetPositionY(),
                        RazPathRomogg[i].GetPositionZ());
                DoCastSelf(SPELL_HIGH_SECURITY_SHADOW_PRISON, true);
                break;
            case RAZ_AREA_INDEX_CORLA:
                for (uint8 i = 0; i < std::size(RazPathCorla); ++i)
                    AddWaypoint(i, RazPathCorla[i].GetPositionX(), RazPathCorla[i].GetPositionY(),
                        RazPathCorla[i].GetPositionZ());
                _events.ScheduleEvent(EVENT_LEAP_FROM_LEDGE, 2s);
                break;
            case RAZ_AREA_INDEX_OBSIDIUS:
                _events.ScheduleEvent(EVENT_LEAP_AT_OBSIDIUS, 2s);
                break;
            default:
                break;
        }

        DoCastSelf(SPELL_AGGRO_NEARBY_TARGETS, true);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        npc_escortAI::EnterEvadeMode(why);
        DoCastSelf(SPELL_AGGRO_NEARBY_TARGETS, true);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->SetHomePosition(me->GetPosition());
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/,
        SpellSchoolMask /*schoolMask*/) override
    {
        if (!_allowDeath && damage >= me->GetHealth())
            damage = me->GetHealth() > 1 ? me->GetHealth() - 1 : 0;
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_TIRED);
        me->DespawnOrUnsummon(9s);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_BREAK_OUT_OF_PRISON)
            return;

        me->RemoveAurasDueToSpell(SPELL_HIGH_SECURITY_SHADOW_PRISON);
        me->SetDisableGravity(false);
        me->SetHover(false);
        DoCastSelf(SPELL_LEAP_FROM_CAGE);
        _events.ScheduleEvent(EVENT_START_ESCORT_PATH, 4s);
        _events.ScheduleEvent(EVENT_SAY_SMASH, 4s);
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_STOP_HEART || spell->Id == sSpellMgr->GetSpellIdForDifficulty(SPELL_STOP_HEART, me))
            _events.ScheduleEvent(EVENT_KILL_RAZ, 4s);
    }

    void WaypointReached(uint32 pointId) override
    {
        if (_areaIndex == RAZ_AREA_INDEX_ROMOGG && pointId == RazBridgeWaypoint)
        {
            SetEscortPaused(true);
            _events.ScheduleEvent(EVENT_FACE_TO_THE_SIDE, 1s);
            me->DespawnOrUnsummon(12s);
        }
        else if (_areaIndex == RAZ_AREA_INDEX_CORLA && pointId == 1)
            _events.ScheduleEvent(EVENT_LEAP_OVER_BORER_PACKS, 1s);
    }

    void UpdateEscortAI(uint32 diff) override
    {
        UpdateVictim();

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SAY_SMASH:
                    Talk(SAY_SMASH);
                    break;
                case EVENT_START_ESCORT_PATH:
                    if (!me->IsInCombat())
                    {
                        me->SetHomePosition(me->GetPosition());
                        Start(true);
                    }
                    else
                        _events.Repeat(1s);
                    break;
                case EVENT_FACE_TO_THE_SIDE:
                    if (!me->IsInCombat())
                    {
                        me->SetFacingTo(5.061455f);
                        _events.ScheduleEvent(EVENT_LEAP_FROM_BRIDGE, 1s);
                    }
                    else
                        _events.Repeat(1s);
                    break;
                case EVENT_LEAP_FROM_BRIDGE:
                    if (!me->IsInCombat())
                    {
                        DoCastSelf(SPELL_LEAP_FROM_BRIDGE);
                        _events.ScheduleEvent(EVENT_RESUME_ESCORT, 500ms);
                    }
                    else
                        _events.Repeat(1s);
                    break;
                case EVENT_RESUME_ESCORT:
                    SetEscortPaused(false);
                    break;
                case EVENT_LEAP_FROM_LEDGE:
                    DoCastSelf(SPELL_LEAP_FROM_LEDGE);
                    _events.ScheduleEvent(EVENT_SAY_SMASH, 1s);
                    _events.ScheduleEvent(EVENT_START_ESCORT_PATH, 2s);
                    break;
                case EVENT_LEAP_OVER_BORER_PACKS:
                    DoCastSelf(SPELL_LEAP_OVER_BORER_PACKS);
                    me->DespawnOrUnsummon(2s);
                    break;
                case EVENT_LEAP_AT_OBSIDIUS:
                    Talk(SAY_SMASH);
                    DoCastSelf(SPELL_LEAP_AT_OBSIDIUS);
                    break;
                case EVENT_KILL_RAZ:
                    _allowDeath = true;
                    me->KillSelf();
                    return;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (me->GetVictim())
            DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    InstanceScript* _instance;
    uint32 _areaIndex;
    bool _initialized;
    bool _allowDeath;
};

// 80340 - Furious Swipe (dummy, picks the target)
class spell_brc_furious_swipe_dummy : public SpellScript
{
    PrepareSpellScript(spell_brc_furious_swipe_dummy);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_FURIOUS_SWIPE });
    }

    void HandleDummyEffect(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target)
            return;

        caster->SetFacingToObject(target);
        caster->SetOrientation(caster->GetAngle(target));
        caster->CastSpell(static_cast<Unit*>(nullptr), SPELL_FURIOUS_SWIPE, false);

        if (caster->GetMap()->IsHeroic()) // Heroic difficulty casts the spell twice in a row
            caster->CastSpell(static_cast<Unit*>(nullptr), SPELL_FURIOUS_SWIPE, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_brc_furious_swipe_dummy::HandleDummyEffect, EFFECT_0,
            SPELL_EFFECT_DUMMY);
    }
};

// 80206 - Furious Swipe
class spell_brc_furious_swipe : public SpellScript
{
    PrepareSpellScript(spell_brc_furious_swipe);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_FURIOUS_RAGE });
    }

    void HandleScriptEffect(SpellEffIndex /*effIndex*/)
    {
        if (Unit* caster = GetCaster())
            if (Unit* target = GetHitUnit())
                caster->CastSpell(target, SPELL_FURIOUS_RAGE, false);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_brc_furious_swipe::HandleScriptEffect, EFFECT_1,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 80196 - Aggro Nearby Targets
class spell_brc_aggro_nearby_targets : public AuraScript
{
    PrepareAuraScript(spell_brc_aggro_nearby_targets);

    void HandleAggro(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (!GetTarget()->IsEngaged())
            if (Unit* caster = GetCaster())
                GetTarget()->EngageWithTarget(caster);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_brc_aggro_nearby_targets::HandleAggro, EFFECT_0,
            SPELL_AURA_MOD_FACTION, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
    }
};

// 6014 - Raz waits on Corla's ledge once Corla is dead
class at_raz_corla_event : public AreaTriggerScript
{
public:
    at_raz_corla_event() : AreaTriggerScript("at_raz_corla_event") { }

    bool OnTrigger(Player* player, AreaTrigger const* /*trigger*/) override
    {
        if (InstanceScript* instance = player->GetInstanceScript())
            if (instance->GetData(DATA_RAZ_LAST_AREA_INDEX) == RAZ_AREA_INDEX_ROMOGG
                && instance->GetBossState(DATA_CORLA_HERALD_OF_TWILIGHT) == DONE)
                instance->SetData(DATA_RAZ_LAST_AREA_INDEX, RAZ_AREA_INDEX_CORLA);

        return true;
    }
};

// 6016 - Raz jumps at Obsidius once Karsh is dead
class at_raz_obsidius_event : public AreaTriggerScript
{
public:
    at_raz_obsidius_event() : AreaTriggerScript("at_raz_obsidius_event") { }

    bool OnTrigger(Player* player, AreaTrigger const* /*trigger*/) override
    {
        if (InstanceScript* instance = player->GetInstanceScript())
            if (instance->GetData(DATA_RAZ_LAST_AREA_INDEX) == RAZ_AREA_INDEX_CORLA
                && instance->GetBossState(DATA_KARSH_STEELBENDER) == DONE)
                instance->SetData(DATA_RAZ_LAST_AREA_INDEX, RAZ_AREA_INDEX_OBSIDIUS);

        return true;
    }
};

enum AreaTriggerQuests
{
    QUEST_ID_WHAT_IS_THIS_PLACE         = 28737,
    QUEST_ID_THE_TWILIGHT_FORGE         = 28738,
    QUEST_ID_DO_MY_EYES_DECEIVE_ME      = 28740,
    QUEST_ID_ASCENDANT_LORD_OBSIDIUS    = 28741
};

// 6593 / 6594 / 6597 / 6601 - Finkle Einhorn's helm hands out the next quest
class at_brc_quest_trigger : public AreaTriggerScript
{
public:
    at_brc_quest_trigger(char const* scriptName, uint32 questId) : AreaTriggerScript(scriptName), _questId(questId) { }

    bool OnTrigger(Player* player, AreaTrigger const* /*trigger*/) override
    {
        Quest const* quest = sObjectMgr->GetQuestTemplate(_questId);
        if (!quest || !player->CanTakeQuest(quest, false))
            return false;

        player->AddQuestAndCheckCompletion(quest, player);
        player->PlayerTalkClass->SendQuestGiverQuestDetails(quest, player->GetGUID(), true);
        return true;
    }

private:
    uint32 _questId;
};
}

void AddSC_blackrock_caverns()
{
    using namespace BlackrockCaverns;
    RegisterBlackrockCavernsCreatureAI(npc_fire_cyclone);
    RegisterBlackrockCavernsCreatureAI(npc_twilight_flame_caller);
    RegisterBlackrockCavernsCreatureAI(npc_twilight_torturer);
    RegisterBlackrockCavernsCreatureAI(npc_twilight_sadist);
    RegisterBlackrockCavernsCreatureAI(npc_mad_prisoner);
    RegisterBlackrockCavernsCreatureAI(npc_crazed_mage);
    RegisterBlackrockCavernsCreatureAI(npc_raz_the_crazed);
    RegisterSpellScript(spell_brc_furious_swipe_dummy);
    RegisterSpellScript(spell_brc_furious_swipe);
    RegisterSpellScript(spell_brc_aggro_nearby_targets);
    new at_raz_corla_event();
    new at_raz_obsidius_event();
    new at_brc_quest_trigger("at_brc_corla_quest", QUEST_ID_WHAT_IS_THIS_PLACE);
    new at_brc_quest_trigger("at_brc_karsh_quest", QUEST_ID_THE_TWILIGHT_FORGE);
    new at_brc_quest_trigger("at_brc_beauty_quest", QUEST_ID_DO_MY_EYES_DECEIVE_ME);
    new at_brc_quest_trigger("at_brc_obsidius_quest", QUEST_ID_ASCENDANT_LORD_OBSIDIUS);
}
