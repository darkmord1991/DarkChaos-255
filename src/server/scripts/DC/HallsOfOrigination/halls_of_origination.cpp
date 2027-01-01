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

// DarkChaos downport of the Halls of Origination trash, Brann's Vault of Lights event and the travel objects, from
// CataTC 4.3.4. AC deltas vs the source:
//   * JustAppeared                        -> Reset / IsSummonedBy / first UpdateAI tick (AC has no JustAppeared)
//   * aggro stalkers                      -> the trash group wakes from AttackStart (AC starts combat there)
//   * Brann's gossip                      -> CreatureScript OnGossipHello / OnGossipSelect; his texts are this
//                                            world DB's numbering (Cata groups 1-13 are 0-12, the idle line is 13)
//   * Brann's outro path                  -> MovePoint chain (AC's MovePath is a spline without waypoint informs)
//   * CastSpellExtraArgs max targets      -> CastCustomSpell(SPELLVALUE_MAX_TARGETS)
//   * AuraRemoveFlags                     -> AuraRemoveMode
//   * the Lift of the Makers (Cata type-11 transport with three stops) -> the lift controllers teleport between the
//     floors (gossip); the transit devices teleport to / from the hub themselves (82900 / 82916 are not in this
//     Spell.dbc). Both open with the boss state that opened them in Cata.

#include "AccountMgr.h"
#include "Chat.h"
#include "Containers.h"
#include "CreatureGroups.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellAuraEffects.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "StringFormat.h"
#include "TemporarySummon.h"
#include "Transport.h"
#include "WorldSession.h"
#include "halls_of_origination.h"
#include <array>
#include <cmath>

namespace HallsOfOrigination
{
enum SunTouchedServant
{
    // Texts
    SAY_EMOTE_DISPERSE          = 0,

    // Spells
    SPELL_SEARING_FLAMES        = 74101,
    SPELL_DISPERSE_SERVANT      = 88097,
    SPELL_DISPERSE_SPRITE       = 88100,
    SPELL_FLAME_DISPERSION      = 76160,
    SPELL_PYROGENICS_SPRITE     = 76158,
    SPELL_PYROGENICS_SPRITELING = 76159,

    // Events
    EVENT_SEARING_FLAMES        = 1
};

struct npc_sun_touched_servant : public ScriptedAI
{
    npc_sun_touched_servant(Creature* creature) : ScriptedAI(creature), _dispersed(false) { }

    void Reset() override
    {
        _events.Reset();
        if (me->GetEntry() == NPC_SUN_TOUCHED_SERVANT)
            return;

        uint32 const pyrogenics = me->GetEntry() == NPC_SUN_TOUCHED_SPRITE ? SPELL_PYROGENICS_SPRITE
            : SPELL_PYROGENICS_SPRITELING;
        if (!me->HasAura(pyrogenics))
            DoCastSelf(pyrogenics);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_SEARING_FLAMES, 5s, 7s);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (me->GetEntry() == NPC_SUN_TOUCHED_SPRITELING)
            return;

        if (!_dispersed && me->HealthBelowPctDamaged(1, damage))
        {
            _dispersed = true;
            DoCastSelf(me->GetEntry() == NPC_SUN_TOUCHED_SERVANT ? SPELL_DISPERSE_SERVANT : SPELL_DISPERSE_SPRITE);
            Talk(SAY_EMOTE_DISPERSE);
        }

        // The disperse aura kills it when it runs out
        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == EVENT_SEARING_FLAMES)
            {
                DoCastVictim(SPELL_SEARING_FLAMES);
                _events.Repeat(8s, 14s);
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    bool _dispersed;
};

enum AggroStalker
{
    SPELL_SUBMERGE  = 76084,
    SPELL_EMERGE    = 75764
};

// Three invisible stalkers each own a trash group (creature_summon_groups 40790, groups 0-2): it waits submerged and
// comes up when a player walks into the stalker's aggro range.
struct npc_hoo_aggro_stalker_base : public ScriptedAI
{
    npc_hoo_aggro_stalker_base(Creature* creature, uint8 summonGroupId) : ScriptedAI(creature),
        _summonGroupId(summonGroupId), _summoned(false), _woken(false) { }

    void Reset() override
    {
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void AttackStart(Unit* who) override
    {
        if (_woken || !who)
            return;

        _woken = true;
        for (ObjectGuid const& guid : _summonGUIDs)
        {
            Creature* summon = ObjectAccessor::GetCreature(*me, guid);
            if (!summon)
                continue;

            if (summon->HasAura(SPELL_SUBMERGE))
            {
                summon->RemoveAurasDueToSpell(SPELL_SUBMERGE);
                summon->CastSpell(summon, SPELL_EMERGE);
            }
            if (summon->IsAIEnabled)
                summon->AI()->AttackStart(who);
        }
    }

    void JustSummoned(Creature* summon) override
    {
        _summonGUIDs.insert(summon->GetGUID());
        summon->CastSpell(summon, SPELL_SUBMERGE, true); // The spell has a cast time but we need them submerged now
    }

    void SummonedCreatureEvade(Creature* summon) override
    {
        // a wipe puts the group back to sleep
        _woken = false;
        summon->CastSpell(summon, SPELL_SUBMERGE, true);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        _summonGUIDs.erase(summon->GetGUID());

        // Group has been defeated, despawn aggro stalker.
        if (_summonGUIDs.empty())
            me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (_summoned)
            return;

        _summoned = true;
        me->SummonCreatureGroup(_summonGroupId);
    }

private:
    uint8 _summonGroupId;
    bool _summoned;
    bool _woken;
    GuidSet _summonGUIDs;
};

struct npc_hoo_aggro_stalker_1 : public npc_hoo_aggro_stalker_base
{
    npc_hoo_aggro_stalker_1(Creature* creature) : npc_hoo_aggro_stalker_base(creature, 0) { }
};

struct npc_hoo_aggro_stalker_2 : public npc_hoo_aggro_stalker_base
{
    npc_hoo_aggro_stalker_2(Creature* creature) : npc_hoo_aggro_stalker_base(creature, 1) { }
};

struct npc_hoo_aggro_stalker_3 : public npc_hoo_aggro_stalker_base
{
    npc_hoo_aggro_stalker_3(Creature* creature) : npc_hoo_aggro_stalker_base(creature, 2) { }
};

enum BrannBronzebeard
{
    // Spells
    SPELL_KILL_CREDIT               = 92439,

    // Gossip Menu
    GOSSIP_MENU_NO_TIME_TO_WASTE    = 11339,
    GOSSIP_MENU_DESTROY_ELEMENTAL   = 11348,
    GOSSIP_MENU_OCH_ITS_NOT_EASY    = 12512,
    GOSSIP_OPTION_WE_ARE_READY      = 0,

    // Texts (this world DB's creature_text numbering for 39908)
    SAY_INTRO_1                     = 0,
    SAY_INTRO_2                     = 1,
    SAY_INTRO_3                     = 2,
    SAY_INTRO_4                     = 3,
    SAY_INTRO_5                     = 4,
    SAY_INTRO_6                     = 5,
    SAY_INTRO_7                     = 6,
    SAY_WARDEN_DIED_1               = 7,
    SAY_WARDEN_DIED_2               = 8,
    SAY_WARDEN_DIED_3               = 9,
    SAY_ANRAPHET_INTRO              = 10,
    SAY_OUTRO_1                     = 11,
    SAY_OUTRO_2                     = 12,
    SAY_DOOR_INTRO                  = 13,

    // Events
    EVENT_ENABLE_AREA_TRIGGER_TALK  = 1,
    EVENT_INTRO_1,
    EVENT_USE_STANDING_EMOTE,
    EVENT_INTRO_2,
    EVENT_WALK_INTO_VAULT,
    EVENT_INTRO_3,
    EVENT_EXCLAMATION_EMOTE,
    EVENT_INTRO_4,
    EVENT_INTRO_5,
    EVENT_TURN_LEFT,
    EVENT_INTRO_6,
    EVENT_INTRO_7,
    EVENT_POINT_EMOTE,
    EVENT_ADD_GOSSIP_FLAG,
    EVENT_ANRAPHET_INTRO,
    EVENT_OUTRO_1,
    EVENT_OUTRO_2,
    EVENT_FINISH_OUTRO,

    // Actions
    ACTION_INTRO_AREA_TRIGGER       = 10,
    ACTION_START_VAULT_EVENT        = 11,

    // Move Points
    POINT_VAULT_OF_LIGHTS_INTRO     = 0,
    POINT_VAULT_OF_LIGHTS_OUTRO     = 1,
    POINT_OUTRO_PATH_FIRST          = 100
};

Position const BrannVaultOfLightIntroPos = { -429.583f,  367.019f,   89.792816f };
Position const BrannVaultOfLightOutroPos = { -71.58507f, 367.02777f, 89.77716f  };

// Down the ramp into the vault and up to Anraphet's control room (Cata waypoint path 3990800, points 0-12)
std::array<Position, 13> const BrannOutroPath =
{
    Position(-409.9531f, 367.0469f, 89.81111f),
    Position(-397.8246f, 366.967f,  86.37722f),
    Position(-383.7813f, 366.8229f, 82.07919f),
    Position(-368.2604f, 366.7448f, 77.0984f),
    Position(-353.6458f, 366.4896f, 75.92504f),
    Position(-309.0608f, 366.7205f, 75.91345f),
    Position(-276.3303f, 367.0f,    75.92413f),
    Position(-246.5104f, 366.6389f, 75.87791f),
    Position(-202.0417f, 366.7517f, 75.92508f),
    Position(-187.6024f, 366.7656f, 76.23077f),
    Position(-155.0938f, 366.783f,  86.45834f),
    Position(-143.5694f, 366.8177f, 89.73354f),
    Position(-128.5608f, 366.8629f, 89.74199f)
};

struct npc_hoo_brann_bronzebeard : public ScriptedAI
{
    npc_hoo_brann_bronzebeard(Creature* creature) : ScriptedAI(creature), _allowAreaTriggerText(true), _deadWarden(0),
        _instance(creature->GetInstanceScript()) { }

    void DoAction(int32 action) override
    {
        if (!_instance)
            return;

        switch (action)
        {
            case ACTION_START_VAULT_EVENT:
                if (_instance->GetData(DATA_VAULT_OF_LIGHTS) != NOT_STARTED || !me->HasNpcFlag(UNIT_NPC_FLAG_GOSSIP))
                    return;

                me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                me->setActive(true);
                _allowAreaTriggerText = false;
                _events.CancelEvent(EVENT_ENABLE_AREA_TRIGGER_TALK);
                _events.ScheduleEvent(EVENT_INTRO_1, 2s);
                break;
            case ACTION_INTRO_AREA_TRIGGER:
                if (_allowAreaTriggerText && _instance->GetData(DATA_VAULT_OF_LIGHTS) == NOT_STARTED)
                {
                    _allowAreaTriggerText = false;
                    Talk(SAY_DOOR_INTRO);
                    _events.ScheduleEvent(EVENT_ENABLE_AREA_TRIGGER_TALK, 45s);
                }
                break;
            case ACTION_ANRAPHET_DIED:
                me->setActive(true);
                me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                _events.ScheduleEvent(EVENT_OUTRO_1, 5s);
                break;
            default:
                break;
        }
    }

    void SetData(uint32 type, uint32 /*value*/) override
    {
        if (!_instance || type < DATA_WARDEN_1_DIED || type > DATA_WARDEN_4_DIED)
            return;

        if (_deadWarden < 3)
            Talk(SAY_WARDEN_DIED_1 + _deadWarden);
        else
        {
            _instance->SetData(DATA_VAULT_OF_LIGHTS, DONE);
            _events.ScheduleEvent(EVENT_ANRAPHET_INTRO, 13s);
        }
        ++_deadWarden;
    }

    void MovementInform(uint32 motionType, uint32 pointId) override
    {
        if (motionType != POINT_MOTION_TYPE)
            return;

        if (pointId == POINT_VAULT_OF_LIGHTS_INTRO)
            _events.ScheduleEvent(EVENT_INTRO_3, 500ms);
        else if (pointId == POINT_VAULT_OF_LIGHTS_OUTRO)
        {
            me->SetEmoteState(EMOTE_STATE_USE_STANDING);
            _events.ScheduleEvent(EVENT_FINISH_OUTRO, 6s);
        }
        else if (pointId >= POINT_OUTRO_PATH_FIRST && pointId < POINT_OUTRO_PATH_FIRST + BrannOutroPath.size())
        {
            uint32 const next = pointId - POINT_OUTRO_PATH_FIRST + 1;
            if (next < BrannOutroPath.size())
            {
                // A step that starts inside this call is stopped at once: the MotionMaster resets it after the arrival.
                me->m_Events.AddEventAtOffset([this, next]()
                {
                    me->GetMotionMaster()->MovePoint(POINT_OUTRO_PATH_FIRST + next, BrannOutroPath[next],
                        FORCED_MOVEMENT_NONE, 0.f, false);
                }, 1ms);
            }
            else
                _events.ScheduleEvent(EVENT_OUTRO_2, 1s);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ENABLE_AREA_TRIGGER_TALK:
                    _allowAreaTriggerText = true;
                    break;
                case EVENT_INTRO_1:
                    Talk(SAY_INTRO_1);
                    _events.ScheduleEvent(EVENT_USE_STANDING_EMOTE, 4s);
                    _events.ScheduleEvent(EVENT_INTRO_2, 7s + 400ms);
                    break;
                case EVENT_USE_STANDING_EMOTE:
                    me->HandleEmoteCommand(EMOTE_ONESHOT_USE_STANDING);
                    break;
                case EVENT_INTRO_2:
                    Talk(SAY_INTRO_2);
                    if (_instance)
                        _instance->SetData(DATA_VAULT_OF_LIGHTS, IN_PROGRESS);
                    _events.ScheduleEvent(EVENT_WALK_INTO_VAULT, 3s + 600ms);
                    break;
                case EVENT_WALK_INTO_VAULT:
                    me->GetMotionMaster()->MovePoint(POINT_VAULT_OF_LIGHTS_INTRO, BrannVaultOfLightIntroPos,
                        FORCED_MOVEMENT_WALK, 2.5f);
                    break;
                case EVENT_INTRO_3:
                    Talk(SAY_INTRO_3);
                    _events.ScheduleEvent(EVENT_EXCLAMATION_EMOTE, 10s);
                    _events.ScheduleEvent(EVENT_INTRO_4, 15s);
                    break;
                case EVENT_EXCLAMATION_EMOTE:
                    me->HandleEmoteCommand(EMOTE_ONESHOT_EXCLAMATION);
                    break;
                case EVENT_INTRO_4:
                    Talk(SAY_INTRO_4);
                    _events.ScheduleEvent(EVENT_INTRO_5, 6s);
                    break;
                case EVENT_INTRO_5:
                    Talk(SAY_INTRO_5);
                    me->SetFacingTo(5.445427417755126953f);
                    _events.ScheduleEvent(EVENT_TURN_LEFT, 1s + 200ms);
                    break;
                case EVENT_TURN_LEFT:
                    me->SetFacingTo(0.628318548202514648f);
                    _events.ScheduleEvent(EVENT_INTRO_6, 2s + 200ms);
                    break;
                case EVENT_INTRO_6:
                    me->SetFacingTo(0.01745329238474369f);
                    Talk(SAY_INTRO_6);
                    _events.ScheduleEvent(EVENT_INTRO_7, 4s);
                    break;
                case EVENT_INTRO_7:
                    Talk(SAY_INTRO_7);
                    _events.ScheduleEvent(EVENT_POINT_EMOTE, 12s);
                    break;
                case EVENT_POINT_EMOTE:
                    me->HandleEmoteCommand(EMOTE_ONESHOT_POINT);
                    _events.ScheduleEvent(EVENT_ADD_GOSSIP_FLAG, 4s);
                    break;
                case EVENT_ADD_GOSSIP_FLAG:
                    me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                    me->setActive(false);
                    break;
                case EVENT_ANRAPHET_INTRO:
                    Talk(SAY_ANRAPHET_INTRO);
                    break;
                case EVENT_OUTRO_1:
                    Talk(SAY_OUTRO_1);
                    me->GetMotionMaster()->MovePoint(POINT_OUTRO_PATH_FIRST, BrannOutroPath[0], FORCED_MOVEMENT_NONE,
                        0.f, false);
                    break;
                case EVENT_OUTRO_2:
                    DoCastAOE(SPELL_KILL_CREDIT);
                    Talk(SAY_OUTRO_2);
                    me->GetMotionMaster()->MovePoint(POINT_VAULT_OF_LIGHTS_OUTRO, BrannVaultOfLightOutroPos);
                    break;
                case EVENT_FINISH_OUTRO:
                    me->ClearEmoteState();
                    me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                    me->SetFacingTo(3.141592741012573242f);
                    me->setActive(false);
                    break;
                default:
                    break;
            }
        }
    }

private:
    bool _allowAreaTriggerText;
    uint8 _deadWarden;
    InstanceScript* _instance;
    EventMap _events;
};

// Brann's gossip: the start option while the vault is untouched, the matching npc_text afterwards.
class npc_hoo_brann_bronzebeard_script : public CreatureScript
{
public:
    npc_hoo_brann_bronzebeard_script() : CreatureScript("npc_hoo_brann_bronzebeard") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        InstanceScript* instance = creature->GetInstanceScript();
        if (!instance)
            return false;

        ClearGossipMenuFor(player);
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        uint32 gossipMenuId = GOSSIP_MENU_NO_TIME_TO_WASTE;
        uint32 const vaultState = instance->GetData(DATA_VAULT_OF_LIGHTS);
        if (vaultState == NOT_STARTED)
            AddGossipItemFor(player, gossipMenuId, GOSSIP_OPTION_WE_ARE_READY, GOSSIP_SENDER_MAIN,
                GOSSIP_ACTION_INFO_DEF);
        else if (vaultState != DONE)
            gossipMenuId = GOSSIP_MENU_DESTROY_ELEMENTAL;
        else
            gossipMenuId = GOSSIP_MENU_OCH_ITS_NOT_EASY;

        SendGossipMenuFor(player, player->GetGossipTextId(gossipMenuId, creature), creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        CloseGossipMenuFor(player);
        if (action == GOSSIP_ACTION_INFO_DEF && creature->IsAIEnabled)
            creature->AI()->DoAction(ACTION_START_VAULT_EVENT);
        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetHallsOfOriginationAI<npc_hoo_brann_bronzebeard>(creature);
    }
};

enum VaultOfLightsWarden
{
    // Flame Warden
    SPELL_LAVA_ERUPTION             = 77273,
    SPELL_RAGING_INFERNO            = 77241,

    EVENT_LAVA_ERUPTION             = 1,
    EVENT_RAGING_INFERNO,

    // Air Warden
    SPELL_WHIRLING_WINDS            = 77316,
    SPELL_WHIRLING_WINDS_PERIODIC   = 77321,
    SPELL_WIND_SHEAR                = 77334,

    EVENT_WHIRLING_WINDS            = 1,
    EVENT_WIND_SHEAR,

    // Earth Warden
    SPELL_ROCKWAVE                  = 77234,
    SPELL_IMPALE                    = 77235,

    EVENT_ROCKWAVE                  = 1,
    EVENT_IMPALE,

    // Water Warden
    SPELL_AQUA_BOMB                 = 77349,
    SPELL_BUBBLE_BOUND              = 77335,
    SPELL_AUTO_GROW                 = 77354,
    SPELL_AQUA_BOMB_PERIODIC        = 77350,
    SPELL_BUBBLE_BOUND_SCRIPT       = 77339,
    SPELL_BUBBLE_BOUND_INSTAKILL    = 77341,
    SPELL_BUBBLE_BOUND_PERIODIC     = 77336,

    EVENT_BUBBLE_BOUND              = 1
};

struct npc_hoo_vaults_of_light_warden : public ScriptedAI
{
    npc_hoo_vaults_of_light_warden(Creature* creature) : ScriptedAI(creature),
        _instance(creature->GetInstanceScript()), _wardenNumber(0) { }

    void JustDied(Unit* /*killer*/) override
    {
        _events.Reset();
        if (_instance)
            _instance->SetData(DATA_WARDEN_1_DIED + _wardenNumber, DONE);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        ScriptedAI::EnterEvadeMode(why);
        _events.Reset();
    }

    void SetData(uint32 type, uint32 value) override
    {
        if (type == DATA_WARDEN_NUMBER)
            _wardenNumber = value;
    }

    // Shared loop: the warden waits while it casts.
    void UpdateWarden(uint32 diff)
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            ExecuteWardenEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

    virtual void ExecuteWardenEvent(uint32 /*eventId*/) { }

    void UpdateAI(uint32 diff) override
    {
        UpdateWarden(diff);
    }

    void CastOnRandomPlayer(uint32 spellId, float range)
    {
        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, range, true, false))
            DoCast(target, spellId);
        else
            DoCastVictim(spellId);
    }

protected:
    InstanceScript* _instance;
    EventMap _events;

private:
    uint8 _wardenNumber;
};

struct npc_hoo_flame_warden : public npc_hoo_vaults_of_light_warden
{
    npc_hoo_flame_warden(Creature* creature) : npc_hoo_vaults_of_light_warden(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_LAVA_ERUPTION, 2s);
        _events.ScheduleEvent(EVENT_RAGING_INFERNO, 5s + 600ms);
    }

    void ExecuteWardenEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_LAVA_ERUPTION:
                CastOnRandomPlayer(SPELL_LAVA_ERUPTION, 45.f);
                _events.Repeat(_events.GetTimeUntilEvent(EVENT_RAGING_INFERNO) > 10s ? 6s : 12s);
                break;
            case EVENT_RAGING_INFERNO:
                DoCastSelf(SPELL_RAGING_INFERNO);
                _events.Repeat(18s);
                break;
            default:
                break;
        }
    }
};

struct npc_hoo_air_warden : public npc_hoo_vaults_of_light_warden
{
    npc_hoo_air_warden(Creature* creature) : npc_hoo_vaults_of_light_warden(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_WHIRLING_WINDS, 4s + 800ms);
        _events.ScheduleEvent(EVENT_WIND_SHEAR, 5s + 600ms);
    }

    void ExecuteWardenEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_WHIRLING_WINDS:
                DoCastSelf(SPELL_WHIRLING_WINDS);
                _events.Repeat(12s);
                _events.ScheduleEvent(EVENT_WIND_SHEAR, 1s + 200ms, 2s + 400ms);
                break;
            case EVENT_WIND_SHEAR:
                CastOnRandomPlayer(SPELL_WIND_SHEAR, 50.f);
                break;
            default:
                break;
        }
    }
};

struct npc_hoo_earth_warden : public npc_hoo_vaults_of_light_warden
{
    npc_hoo_earth_warden(Creature* creature) : npc_hoo_vaults_of_light_warden(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_ROCKWAVE, 6s);
        _events.ScheduleEvent(EVENT_IMPALE, 10s);
    }

    void ExecuteWardenEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ROCKWAVE:
                CastOnRandomPlayer(SPELL_ROCKWAVE, 50.f);
                _events.Repeat(13s);
                break;
            case EVENT_IMPALE:
                DoCastVictim(SPELL_IMPALE);
                _events.Repeat(20s);
                break;
            default:
                break;
        }
    }
};

struct npc_hoo_water_warden : public npc_hoo_vaults_of_light_warden
{
    npc_hoo_water_warden(Creature* creature) : npc_hoo_vaults_of_light_warden(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoCastSelf(SPELL_AQUA_BOMB);
        _events.ScheduleEvent(EVENT_BUBBLE_BOUND, 10s);
    }

    void JustSummoned(Creature* summon) override
    {
        summon->CastSpell(summon, SPELL_AUTO_GROW);
        summon->CastSpell(summon, SPELL_AQUA_BOMB_PERIODIC);
    }

    void ExecuteWardenEvent(uint32 eventId) override
    {
        if (eventId != EVENT_BUBBLE_BOUND)
            return;

        me->CastCustomSpell(SPELL_BUBBLE_BOUND, SPELLVALUE_MAX_TARGETS, 1, me, false);
        _events.Repeat(16s);
    }
};

struct npc_hoo_whirling_winds : public ScriptedAI
{
    npc_hoo_whirling_winds(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetDisplayFromModel(0);
    }

    void AttackStart(Unit* who) override
    {
        AttackStartCaster(who, 0.01f);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_WHIRLING_WINDS_PERIODIC);
        DoZoneInCombat();
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        UpdateVictim();
    }
};

struct npc_hoo_aqua_bubble : public NullCreatureAI
{
    npc_hoo_aqua_bubble(Creature* creature) : NullCreatureAI(creature) { }

    void JustDied(Unit* /*killer*/) override
    {
        me->CastSpell(me, SPELL_BUBBLE_BOUND_SCRIPT, true);
        me->DespawnOrUnsummon(2s);
    }
};

struct TransitDestination
{
    char const* Name;
    uint32 BossId;      // the boss whose death opens this device
    Position Pos;
};

// The five outer Halls of Origination Transit Devices (204979). Each sends the player to the hub (204972) on the
// lower floor; the hub sends the player back to any device that is open.
std::array<TransitDestination, 5> const TransitDestinations =
{ {
    { "Temple entrance",                    DATA_TEMPLE_GUARDIAN_ANHUUR, { -934.576f, 470.708f, 53.8307f, 1.5708f } },
    { "Vault of Lights (west)",             DATA_ANRAPHET,               { -276.29f,  366.78f,  75.84f,   0.0f    } },
    { "Vault of Lights (east)",             DATA_ANRAPHET,               { -74.19f,   366.75f,  89.42f,   3.1416f } },
    { "Tomb of the Earthrager",             DATA_EARTHRAGER_PTAH,        { -506.19f,  -337.03f, 162.36f,  1.5708f } },
    { "Tomb of the Earthrager (lower)",     DATA_EARTHRAGER_PTAH,        { -506.77f,  -686.83f, 139.97f,  1.5708f } }
} };

uint32 TransitBossFor(GameObject const* go)
{
    if (go->GetPositionX() < -900.f)        // the southernmost device: x = -934.576
        return DATA_TEMPLE_GUARDIAN_ANHUUR;
    if (go->GetPositionY() < -300.f)        // the two easternmost devices: y = -337.028, y = -686.826
        return DATA_EARTHRAGER_PTAH;
    return DATA_ANRAPHET;                   // the Vault of Lights devices
}

class go_hoo_transit_device : public GameObjectScript
{
public:
    go_hoo_transit_device() : GameObjectScript("go_hoo_transit_device") { }

    bool OnGossipHello(Player* player, GameObject* go) override
    {
        InstanceScript* instance = go->GetInstanceScript();
        if (!instance)
            return true;

        if (player->IsInCombat())
        {
            player->GetSession()->SendAreaTriggerMessage("You are in combat.");
            return true;
        }

        if (go->GetEntry() == GO_HOO_TRANSIT_DEVICE)
        {
            if (instance->GetBossState(TransitBossFor(go)) != DONE)
                player->GetSession()->SendAreaTriggerMessage("The transit device is dormant.");
            else
                player->NearTeleportTo(TransitHubPos.GetPositionX(), TransitHubPos.GetPositionY(),
                    TransitHubPos.GetPositionZ(), TransitHubPos.GetOrientation());
            return true;
        }

        // The hub: one option per open device
        ClearGossipMenuFor(player);
        for (uint32 i = 0; i < TransitDestinations.size(); ++i)
            if (instance->GetBossState(TransitDestinations[i].BossId) == DONE)
                AddGossipItemFor(player, GOSSIP_ICON_TAXI, TransitDestinations[i].Name, GOSSIP_SENDER_MAIN,
                    GOSSIP_ACTION_INFO_DEF + i);

        if (player->PlayerTalkClass->GetGossipMenu().Empty())
        {
            player->GetSession()->SendAreaTriggerMessage("The transit device is dormant.");
            return true;
        }

        SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, go->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, GameObject* go, uint32 /*sender*/, uint32 action) override
    {
        CloseGossipMenuFor(player);

        InstanceScript* instance = go->GetInstanceScript();
        uint32 const index = action - GOSSIP_ACTION_INFO_DEF;
        if (!instance || index >= TransitDestinations.size() || player->IsInCombat())
            return true;

        TransitDestination const& dest = TransitDestinations[index];
        if (instance->GetBossState(dest.BossId) == DONE)
            player->NearTeleportTo(dest.Pos.GetPositionX(), dest.Pos.GetPositionY(), dest.Pos.GetPositionZ(),
                dest.Pos.GetOrientation());
        return true;
    }
};

// 207669 - The Maker's Lift Controller, one on each of the lift's three floors. Cata ran the Lift of the Makers
// through three stops; a 3.3.5 transport (type 11) has a home and one stop, so the shaft has two cars: the lower
// car 207547 (home at the bottom, stop at the middle floor) and the upper car 207548 (home at the middle floor, stop
// at the top). The two never wait at the middle floor together: sending the lower car up also sends a waiting upper
// car up, and the upper car comes down only after the lower car has left. A car moved that way, not the one the
// player picked, must be empty. Without both cars as transports (SQL 17 or the TransportAnimation rows missing)
// the controllers teleport as before. A client without the cars' TransportAnimation rows (an old patch) sees them
// stand still, so the teleports stay offered below the lift. The upper floors open with Anraphet, as the lift's
// glass doors did. Game masters skip the Anraphet and combat checks, see where both cars are, and always get
// lines that send either car up or down at once, without the checks above.
struct LiftFloor
{
    char const* Name;
    char const* TeleportName;
    Position Pos;
};

std::array<LiftFloor, 3> const LiftFloors =
{ {
    { "Take the lift down to the Halls of Origination", "Teleport down to the Halls of Origination",
        { -489.07f, 209.97f, 79.81f,  3.1416f } },
    { "Take the lift to the Chamber of Life and Death", "Teleport to the Chamber of Life and Death",
        { -489.54f, 210.40f, 330.57f, 3.1416f } },
    { "Take the lift up to the Halls of Rajh", "Teleport up to the Halls of Rajh",
        { -488.89f, 209.68f, 419.38f, 3.1416f } }
} };

enum LiftFloorIndex : uint8
{
    LIFT_FLOOR_BOTTOM = 0,
    LIFT_FLOOR_MIDDLE = 1,
    LIFT_FLOOR_TOP    = 2
};

enum LiftActions : uint32
{
    LIFT_ACTION_TELEPORT    = GOSSIP_ACTION_INFO_DEF,       // + floor index
    LIFT_ACTION_LOWER_UP    = GOSSIP_ACTION_INFO_DEF + 10,
    LIFT_ACTION_LOWER_DOWN  = GOSSIP_ACTION_INFO_DEF + 11,
    LIFT_ACTION_UPPER_UP    = GOSSIP_ACTION_INFO_DEF + 12,
    LIFT_ACTION_UPPER_DOWN  = GOSSIP_ACTION_INFO_DEF + 13,
    LIFT_ACTION_GM_LOWER_UP     = GOSSIP_ACTION_INFO_DEF + 20,
    LIFT_ACTION_GM_LOWER_DOWN   = GOSSIP_ACTION_INFO_DEF + 21,
    LIFT_ACTION_GM_UPPER_UP     = GOSSIP_ACTION_INFO_DEF + 22,
    LIFT_ACTION_GM_UPPER_DOWN   = GOSSIP_ACTION_INFO_DEF + 23
};

enum class LiftCarState : uint8
{
    Home,       // parked at its lower stop (GO_STATE_READY, progress 0)
    Stop,       // parked at its upper stop (GO_STATE_ACTIVE, progress = pause time)
    Rising,     // GO_STATE_ACTIVE, on the way to its upper stop
    Sinking     // GO_STATE_READY, on the way home
};

enum class LiftCheck : uint8
{
    Ok,
    Busy,           // a car is not where this needs it; the option is not offered
    LowerOccupied,  // the lower car would have to leave the middle floor with someone on it
    UpperOccupied   // the upper car would have to leave the middle floor with someone on it
};

LiftCarState GetLiftCarState(StaticTransport const* car)
{
    if (car->GetGoState() == GO_STATE_READY)
        return car->GetPathProgress() == 0 ? LiftCarState::Home : LiftCarState::Sinking;

    return car->GetPathProgress() == car->GetPauseTime() ? LiftCarState::Stop : LiftCarState::Rising;
}

char const* LiftCarStateName(LiftCarState state)
{
    switch (state)
    {
        case LiftCarState::Home:
            return "home";
        case LiftCarState::Stop:
            return "at its stop";
        case LiftCarState::Rising:
            return "rising";
        default:
            return "sinking";
    }
}

std::string DescribeLiftCar(char const* label, GameObject* go)
{
    if (!go)
        return Acore::StringFormat("{}: not spawned in this instance", label);

    StaticTransport const* car = go->ToStaticTransport();
    if (!car)
        return Acore::StringFormat("{} {}: type {}, not a transport", label, go->GetEntry(), uint32(go->GetGoType()));

    return Acore::StringFormat("{} {}: {} (state {}, progress {} / stop {} / period {}, {} passenger(s), z {:.1f})",
        label, go->GetEntry(), LiftCarStateName(GetLiftCarState(car)), uint32(car->GetGoState()),
        car->GetPathProgress(), car->GetPauseTime(), car->GetPeriod(), car->GetPassengers().size(),
        go->GetPositionZ());
}

class go_hoo_the_makers_lift_controller : public GameObjectScript
{
public:
    go_hoo_the_makers_lift_controller() : GameObjectScript("go_hoo_the_makers_lift_controller") { }

    bool OnGossipHello(Player* player, GameObject* go) override
    {
        InstanceScript* instance = go->GetInstanceScript();
        if (!instance)
            return true;

        bool const gm = IsLiftGm(player);
        if (!gm && instance->GetBossState(DATA_ANRAPHET) != DONE)
        {
            player->GetSession()->SendAreaTriggerMessage("The lift does not answer yet.");
            return true;
        }

        ClearGossipMenuFor(player);
        uint8 const floor = GetFloor(go);
        StaticTransport* lower = nullptr;
        StaticTransport* upper = nullptr;
        bool const haveCars = GetLiftCars(instance, lower, upper);
        if (gm)
        {
            ChatHandler handler(player->GetSession());
            handler.SendSysMessage(DescribeLiftCar("Lower lift", instance->GetGameObject(DATA_LIFT_OF_THE_MAKERS)));
            handler.SendSysMessage(DescribeLiftCar("Upper lift",
                instance->GetGameObject(DATA_LIFT_OF_THE_MAKERS_UPPER)));
            if (instance->GetBossState(DATA_ANRAPHET) != DONE)
                handler.SendSysMessage("Anraphet is not defeated: players get no lift menu yet.");
        }

        if (!haveCars)
        {
            for (uint8 i = 0; i < LiftFloors.size(); ++i)
                if (i != floor)
                    AddGossipItemFor(player, GOSSIP_ICON_TAXI, LiftFloors[i].Name, GOSSIP_SENDER_MAIN,
                        LIFT_ACTION_TELEPORT + i);

            SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, go->GetGUID());
            return true;
        }

        LiftCarState const lowerState = GetLiftCarState(lower);
        LiftCarState const upperState = GetUpperCarState(instance, upper);
        uint32 options = 0;
        auto const offer = [&](char const* text, uint32 action)
        {
            if (CheckLiftAction(action, instance, lower, upper) == LiftCheck::Busy)
                return;

            AddGossipItemFor(player, GOSSIP_ICON_TAXI, text, GOSSIP_SENDER_MAIN, action);
            ++options;
        };

        switch (floor)
        {
            case LIFT_FLOOR_BOTTOM:
                if (lowerState == LiftCarState::Home)
                    offer(LiftFloors[LIFT_FLOOR_MIDDLE].Name, LIFT_ACTION_LOWER_UP);
                else if (lowerState == LiftCarState::Stop)
                    offer("Call the lift down", LIFT_ACTION_LOWER_DOWN);
                break;
            case LIFT_FLOOR_MIDDLE:
                if (lowerState == LiftCarState::Stop)
                    offer(LiftFloors[LIFT_FLOOR_BOTTOM].Name, LIFT_ACTION_LOWER_DOWN);
                else if (lowerState == LiftCarState::Home)
                    offer("Call the lift up from the Halls of Origination", LIFT_ACTION_LOWER_UP);

                if (upperState == LiftCarState::Home)
                    offer(LiftFloors[LIFT_FLOOR_TOP].Name, LIFT_ACTION_UPPER_UP);
                else if (upperState == LiftCarState::Stop)
                    offer("Call the lift down from the Halls of Rajh", LIFT_ACTION_UPPER_DOWN);
                break;
            case LIFT_FLOOR_TOP:
                if (upperState == LiftCarState::Stop)
                    offer("Take the lift down to the Chamber of Life and Death", LIFT_ACTION_UPPER_DOWN);
                else if (upperState == LiftCarState::Home)
                    offer("Call the lift up", LIFT_ACTION_UPPER_UP);
                break;
            default:
                break;
        }

        if (!options && !gm)
            player->GetSession()->SendAreaTriggerMessage("The lift is on its way.");

        if (gm)
        {
            AddGossipItemFor(player, GOSSIP_ICON_INTERACT_1, "[GM] Lower lift: up to the middle floor",
                GOSSIP_SENDER_MAIN, LIFT_ACTION_GM_LOWER_UP);
            AddGossipItemFor(player, GOSSIP_ICON_INTERACT_1, "[GM] Lower lift: down to the bottom", GOSSIP_SENDER_MAIN,
                LIFT_ACTION_GM_LOWER_DOWN);
            AddGossipItemFor(player, GOSSIP_ICON_INTERACT_1, "[GM] Upper lift: up to the top", GOSSIP_SENDER_MAIN,
                LIFT_ACTION_GM_UPPER_UP);
            AddGossipItemFor(player, GOSSIP_ICON_INTERACT_1, "[GM] Upper lift: down to the middle floor",
                GOSSIP_SENDER_MAIN, LIFT_ACTION_GM_UPPER_DOWN);
        }

        for (uint8 i = 0; i < LiftFloors.size(); ++i)
            if (i != floor)
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, LiftFloors[i].TeleportName, GOSSIP_SENDER_MAIN,
                    LIFT_ACTION_TELEPORT + i);

        SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, go->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, GameObject* go, uint32 /*sender*/, uint32 action) override
    {
        CloseGossipMenuFor(player);

        InstanceScript* instance = go->GetInstanceScript();
        if (!instance)
            return true;

        bool const gm = IsLiftGm(player);
        if (!gm && (player->IsInCombat() || instance->GetBossState(DATA_ANRAPHET) != DONE))
            return true;

        uint32 const index = action - LIFT_ACTION_TELEPORT;
        if (index < LiftFloors.size())
        {
            Position const& pos = LiftFloors[index].Pos;
            player->NearTeleportTo(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), pos.GetOrientation());
            return true;
        }

        StaticTransport* lower = nullptr;
        StaticTransport* upper = nullptr;
        if (!GetLiftCars(instance, lower, upper))
            return true;

        if (gm && action >= LIFT_ACTION_GM_LOWER_UP && action <= LIFT_ACTION_GM_UPPER_DOWN)
        {
            StaticTransport* car = action <= LIFT_ACTION_GM_LOWER_DOWN ? lower : upper;
            bool const up = action == LIFT_ACTION_GM_LOWER_UP || action == LIFT_ACTION_GM_UPPER_UP;
            car->SetGoState(up ? GO_STATE_ACTIVE : GO_STATE_READY);
            return true;
        }

        switch (CheckLiftAction(action, instance, lower, upper))
        {
            case LiftCheck::Ok:
                break;
            case LiftCheck::LowerOccupied:
                player->GetSession()->SendAreaTriggerMessage("Someone is still standing on the lower lift.");
                return true;
            case LiftCheck::UpperOccupied:
                player->GetSession()->SendAreaTriggerMessage("Someone is still standing on the upper lift.");
                return true;
            default:
                player->GetSession()->SendAreaTriggerMessage("The lift is on its way.");
                return true;
        }

        switch (action)
        {
            case LIFT_ACTION_LOWER_UP:
                if (GetLiftCarState(upper) == LiftCarState::Home)
                    upper->SetGoState(GO_STATE_ACTIVE);
                lower->SetGoState(GO_STATE_ACTIVE);
                break;
            case LIFT_ACTION_LOWER_DOWN:
                lower->SetGoState(GO_STATE_READY);
                break;
            case LIFT_ACTION_UPPER_UP:
                upper->SetGoState(GO_STATE_ACTIVE);
                break;
            case LIFT_ACTION_UPPER_DOWN:
                if (GetLiftCarState(lower) == LiftCarState::Stop)
                {
                    lower->SetGoState(GO_STATE_READY);
                    instance->SetData(DATA_LIFT_UPPER_DESCENT, 1);
                }
                else
                    upper->SetGoState(GO_STATE_READY);
                break;
            default:
                break;
        }
        return true;
    }

private:
    // GM mode on, or a GM account with GM mode off
    static bool IsLiftGm(Player* player)
    {
        return player->IsGameMaster() || !AccountMgr::IsPlayerAccount(player->GetSession()->GetSecurity());
    }

    static uint8 GetFloor(GameObject const* go)
    {
        uint8 floor = LIFT_FLOOR_BOTTOM;
        for (uint8 i = 1; i < LiftFloors.size(); ++i)
            if (std::abs(go->GetPositionZ() - LiftFloors[i].Pos.GetPositionZ())
                < std::abs(go->GetPositionZ() - LiftFloors[floor].Pos.GetPositionZ()))
                floor = i;
        return floor;
    }

    static bool GetLiftCars(InstanceScript* instance, StaticTransport*& lower, StaticTransport*& upper)
    {
        GameObject* lowerGo = instance->GetGameObject(DATA_LIFT_OF_THE_MAKERS);
        GameObject* upperGo = instance->GetGameObject(DATA_LIFT_OF_THE_MAKERS_UPPER);
        lower = lowerGo ? lowerGo->ToStaticTransport() : nullptr;
        upper = upperGo ? upperGo->ToStaticTransport() : nullptr;
        return lower && upper;
    }

    // A pending delayed descent counts as sinking: the car is about to leave its stop
    static LiftCarState GetUpperCarState(InstanceScript const* instance, StaticTransport const* upper)
    {
        if (instance->GetData(DATA_LIFT_UPPER_DESCENT))
            return LiftCarState::Sinking;

        return GetLiftCarState(upper);
    }

    static LiftCheck CheckLiftAction(uint32 action, InstanceScript const* instance, StaticTransport const* lower,
        StaticTransport const* upper)
    {
        LiftCarState const lowerState = GetLiftCarState(lower);
        LiftCarState const upperState = GetUpperCarState(instance, upper);
        switch (action)
        {
            case LIFT_ACTION_LOWER_UP:
                if (lowerState != LiftCarState::Home || upperState == LiftCarState::Sinking)
                    return LiftCheck::Busy;
                if (upperState == LiftCarState::Home && !upper->GetPassengers().empty())
                    return LiftCheck::UpperOccupied;
                return LiftCheck::Ok;
            case LIFT_ACTION_LOWER_DOWN:
                return lowerState == LiftCarState::Stop ? LiftCheck::Ok : LiftCheck::Busy;
            case LIFT_ACTION_UPPER_UP:
                return upperState == LiftCarState::Home ? LiftCheck::Ok : LiftCheck::Busy;
            case LIFT_ACTION_UPPER_DOWN:
                if (upperState != LiftCarState::Stop || lowerState == LiftCarState::Rising)
                    return LiftCheck::Busy;
                // a lower car that has only just left the middle floor gets the same head start as a sent-down one
                if (lowerState == LiftCarState::Sinking
                    && lower->GetPathProgress() < lower->GetPauseTime() + LiftUpperDescentDelayMs)
                    return LiftCheck::Busy;
                if (lowerState == LiftCarState::Stop && !lower->GetPassengers().empty())
                    return LiftCheck::LowerOccupied;
                return LiftCheck::Ok;
            default:
                return LiftCheck::Busy;
        }
    }
};

// 74632 - Flame Ring Visual
class spell_hoo_flame_ring_visual : public SpellScript
{
    PrepareSpellScript(spell_hoo_flame_ring_visual);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            Unit const* unit = target->ToUnit();
            return !unit || unit->GetEntry() != NPC_SUN_TOUCHED_SERVANT;
        });

        if (!targets.empty())
            Acore::Containers::RandomResize(targets, 1);
    }

    void HandleScriptEffect(SpellEffIndex effIndex)
    {
        // the effect's base points hold the visual spell id (73853)
        if (Unit* caster = GetCaster())
            if (Unit* target = GetHitUnit())
                caster->CastSpell(target, uint32(GetSpellInfo()->Effects[effIndex].BasePoints), true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_hoo_flame_ring_visual::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
        OnEffectHitTarget += SpellEffectFn(spell_hoo_flame_ring_visual::HandleScriptEffect, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 88097, 88100 - Disperse
class spell_hoo_disperse : public AuraScript
{
    PrepareAuraScript(spell_hoo_disperse);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_FLAME_DISPERSION });
    }

    void HandleDeath(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        target->CastSpell(target, SPELL_FLAME_DISPERSION);
        target->KillSelf(); // There is no suicide spell in the sniffs
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_hoo_disperse::HandleDeath, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 76084 - Submerge
class spell_hoo_submerge : public AuraScript
{
    PrepareAuraScript(spell_hoo_submerge);

    void HandleFlagsAfterApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        target->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        if (Creature* creature = target->ToCreature())
            creature->SetReactState(REACT_PASSIVE);
    }

    void HandleFlagsAfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        target->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        if (Creature* creature = target->ToCreature())
            creature->SetReactState(REACT_AGGRESSIVE);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_hoo_submerge::HandleFlagsAfterApply, EFFECT_0,
            SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_hoo_submerge::HandleFlagsAfterRemove, EFFECT_0,
            SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
    }
};

// 77335 - Bubble Bound
class spell_hoo_bubble_bound : public SpellScript
{
    PrepareSpellScript(spell_hoo_bubble_bound);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_BUBBLE_BOUND_PERIODIC });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            Unit const* unit = target->ToUnit();
            return !unit || unit->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_BUBBLE_BOUND_PERIODIC, unit));
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_hoo_bubble_bound::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 77336, 91158 - Bubble Bound (periodic): the player drowns unless the bubble is destroyed first.
class spell_hoo_bubble_bound_periodic : public AuraScript
{
    PrepareAuraScript(spell_hoo_bubble_bound_periodic);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_BUBBLE_BOUND_INSTAKILL });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        AuraRemoveMode const removeMode = GetTargetApplication()->GetRemoveMode();
        if (removeMode == AURA_REMOVE_BY_DEFAULT || removeMode == AURA_REMOVE_BY_EXPIRE)
            GetTarget()->CastSpell(GetTarget(), SPELL_BUBBLE_BOUND_INSTAKILL, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_hoo_bubble_bound_periodic::HandleRemove, EFFECT_0,
            SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
    }
};

// 77339 - Bubble Bound (script): the bubble died, its prisoner goes free.
class spell_hoo_bubble_bound_script : public SpellScript
{
    PrepareSpellScript(spell_hoo_bubble_bound_script);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_BUBBLE_BOUND_PERIODIC });
    }

    void HandleScriptEffect(SpellEffIndex /*effIndex*/)
    {
        Unit* hit = GetHitUnit();
        TempSummon* summon = hit ? hit->ToTempSummon() : nullptr;
        if (!summon)
            return;

        if (Unit* summoner = summon->GetSummonerUnit())
            summoner->RemoveAurasDueToSpell(sSpellMgr->GetSpellIdForDifficulty(SPELL_BUBBLE_BOUND_PERIODIC, summon),
                ObjectGuid::Empty, 0, AURA_REMOVE_BY_CANCEL);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_hoo_bubble_bound_script::HandleScriptEffect, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 5811 - Brann's idle line at the Vault of Lights door
class at_hoo_brann_idle_emote : public AreaTriggerScript
{
public:
    at_hoo_brann_idle_emote() : AreaTriggerScript("at_hoo_brann_idle_emote") { }

    bool OnTrigger(Player* player, AreaTrigger const* /*trigger*/) override
    {
        if (InstanceScript* instance = player->GetInstanceScript())
            if (Creature* brann = instance->GetCreature(DATA_BRANN_0))
                if (brann->IsAIEnabled)
                    brann->AI()->DoAction(ACTION_INTRO_AREA_TRIGGER);
        return true;
    }
};
}

void AddSC_halls_of_origination()
{
    using namespace HallsOfOrigination;
    RegisterHallsOfOriginationCreatureAI(npc_sun_touched_servant);
    RegisterHallsOfOriginationCreatureAI(npc_hoo_aggro_stalker_1);
    RegisterHallsOfOriginationCreatureAI(npc_hoo_aggro_stalker_2);
    RegisterHallsOfOriginationCreatureAI(npc_hoo_aggro_stalker_3);
    new npc_hoo_brann_bronzebeard_script();
    RegisterHallsOfOriginationCreatureAI(npc_hoo_flame_warden);
    RegisterHallsOfOriginationCreatureAI(npc_hoo_air_warden);
    RegisterHallsOfOriginationCreatureAI(npc_hoo_earth_warden);
    RegisterHallsOfOriginationCreatureAI(npc_hoo_water_warden);
    RegisterHallsOfOriginationCreatureAI(npc_hoo_whirling_winds);
    RegisterHallsOfOriginationCreatureAI(npc_hoo_aqua_bubble);
    new go_hoo_transit_device();
    new go_hoo_the_makers_lift_controller();
    RegisterSpellScript(spell_hoo_flame_ring_visual);
    RegisterSpellScript(spell_hoo_disperse);
    RegisterSpellScript(spell_hoo_submerge);
    RegisterSpellScript(spell_hoo_bubble_bound);
    RegisterSpellScript(spell_hoo_bubble_bound_periodic);
    RegisterSpellScript(spell_hoo_bubble_bound_script);
    new at_hoo_brann_idle_emote();
}
