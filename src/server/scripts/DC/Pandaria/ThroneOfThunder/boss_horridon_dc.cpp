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
 * Throne of Thunder (map 1098): Horridon.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/ThroneOfThunder/boss_horridon.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_horridon                      creature 68476
 *   npc_horridon_jalak                 creature 69374
 *   npc_horridon_tribesman             creatures 69172, 69173, 69175, 69167, 69164, 69184, 69185, 69178, 69169, 69168,
 *                                      69177, 69176
 *   npc_horridon_dinomancer            creature 69221
 *   npc_horridon_venomous_effusion     creature 69314
 *   npc_horridon_hazard                creatures 69346, 69313, 69268, 69215
 *   npc_horridon_direhorn_spirit       creature 70688 (heroic)
 *   go_horridon_orb_of_control         gameobjects 218193, 218374, 218375, 218376
 *   spell_horridon_double_swipe        spells 136741, 136770
 *   spell_horridon_hazard              spells 136724, 136645, 136572, 136489
 *   spell_horridon_dire_call           spell 137458 (heroic)
 *
 * The fight: War-God Jalak calls the four troll tribes into the arena, one door after the other. Their smaller fighters
 * come through the door, their stronger ones jump down from the stands, and at last a dinomancer, who heals Horridon.
 * Wounded he drops an orb: whoever takes it steers Horridon against the tribe's door. That closes the door for good
 * and cracks Horridon's shell. After the last door, or below 30 %, Jalak comes down himself; if he dies Horridon goes
 * mad.
 *
 * DC deltas vs LoA:
 *   * An orb nobody takes for six seconds (25 with a player who is no bot in the fight) works by itself.
 *   * The fighters on the stands are scenery. When one of the stronger ones is called, he is hidden and Horridon
 *     summons his double, so nothing has to be reset or brought back to life there after a wipe.
 *   * No more reinforcements while twenty of them are alive.
 *   * The shaman of the war bear shows up when his bear falls. LoA put him on its back, a vehicle this client lacks.
 *   * Double Swipe hits once per turn; the script works out who stands before and behind Horridon.
 *   * Sand traps, living poison, frozen orbs and nova totems strike by script, bots lose at most a part of their
 *     health to them. All but the totem fade after a minute.
 *   * Heroic: the direhorn spirits follow players only, no bots. LoA showed each spirit to its victim alone.
 *   * LoA's health values for the small fighters are left to the data.
 */

#include "Creature.h"
#include "EventMap.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "throne_of_thunder_dc.h"
#include <array>
#include <list>

using namespace ThroneOfThunder;
using namespace DCPandariaToT;

namespace
{
enum HorridonSpells
{
    SPELL_TRIPLE_PUNCTURE           = 136767,
    SPELL_DOUBLE_SWIPE              = 136741,
    SPELL_SWIPE_FRONT               = 136739,
    SPELL_SWIPE_BACK                = 136740,
    SPELL_CHARGE                    = 136769,
    SPELL_CHARGE_SWIPE              = 136770,
    SPELL_DIRE_CALL                 = 137458,       // heroic
    SPELL_HEADACHE                  = 137294,
    SPELL_CRACKED_SHELL             = 137240,
    SPELL_RAMPAGE                   = 136821,

    // Farraki
    SPELL_STONE_GAZE                = 136708,
    SPELL_BLAZING_SUNLIGHT          = 136719,
    SPELL_SUMMON_SAND_TRAP          = 136725,
    SPELL_SAND_TRAP_PERIODIC        = 136724,
    SPELL_SAND_TRAP                 = 136723,

    // Gurubashi
    SPELL_RENDING_CHARGE            = 136653,
    SPELL_RENDING_CHARGE_DAMAGE     = 136654,
    SPELL_VENOM_BOLT_VOLLEY         = 136587,
    SPELL_SUMMON_EFFUSION           = 136644,
    SPELL_LIVING_POISON_PERIODIC    = 136645,
    SPELL_LIVING_POISON             = 136646,

    // Drakkari
    SPELL_UNCONTROLLED_ABOMINATION  = 136709,
    SPELL_DEADLY_PLAGUE             = 136710,
    SPELL_MORTAL_STRIKE             = 136670,
    SPELL_SUMMON_FROZEN_ORB         = 136564,
    SPELL_FROZEN_BOLT_PERIODIC      = 136572,
    SPELL_FROZEN_BOLT               = 136573,

    // Amani
    SPELL_FIREBALL                  = 136465,
    SPELL_SWIPE                     = 136463,
    SPELL_CHAIN_LIGHTNING           = 136480,
    SPELL_HEX_OF_CONFUSION          = 136512,
    SPELL_SUMMON_NOVA_TOTEM         = 136487,
    SPELL_LIGHTNING_NOVA_PERIODIC   = 136489,
    SPELL_LIGHTNING_NOVA            = 136490,

    // Zandalari
    SPELL_DINO_MENDING              = 136797,
    SPELL_DINO_FORM                 = 137237,
    SPELL_BESTIAL_CRY               = 136817,

    // The one who takes an orb
    SPELL_CONTROL_FARRAKI           = 137433,
    SPELL_CONTROL_GURUBASHI         = 137442,
    SPELL_CONTROL_DRAKKARI          = 137443,
    SPELL_CONTROL_AMANI             = 137444
};

enum JalakTexts
{
    TALK_INTRO_1                    = 0,
    TALK_INTRO_2                    = 1,
    TALK_INTRO_3                    = 2,
    TALK_MY_TURN                    = 3,
    TALK_DRAKKARI                   = 4,
    TALK_GURUBASHI                  = 5,
    TALK_FARRAKI                    = 6,
    TALK_AMANI                      = 7,
    TALK_SLAY                       = 8,
    TALK_DEATH                      = 9
};

enum HorridonEvents
{
    EVENT_TRIPLE_PUNCTURE           = 1,
    EVENT_DOUBLE_SWIPE,
    EVENT_CHARGE_PLAYER,
    EVENT_DIRE_CALL,

    // They go on during a cast
    EVENT_CHECK_ROOM,
    EVENT_BERSERK,
    EVENT_REINFORCEMENTS,
    EVENT_CHAMPIONS,
    EVENT_DOOR_CLOSES,
    EVENT_ORB_FALLBACK,
    EVENT_RUN_AT_DOOR,
    EVENT_DOOR_TIMEOUT,
    EVENT_CHARGE_SWIPE,
    EVENT_CHARGE_TIMEOUT,

    // Before the fight
    EVENT_COME_OUT,
    EVENT_TAKE_PLACE
};

enum HorridonPoints
{
    // EVENT_CHARGE of the core is 1003
    POINT_ARENA                     = 4551,
    POINT_DOOR                      = 3205,
    POINT_INSIDE                    = 6845,
    POINT_LANDING                   = 7849
};

enum HorridonActions
{
    ACTION_COME_OUT                 = 50,
    ACTION_RUSH_STARTED,
    ACTION_JUMP_IN,
    ACTION_JALAK_FALLS
};

enum HorridonIds
{
    ID_ORB_TAKEN                    = 1,            // SetGUID of the boss: the player who took the orb
    ID_ORB_DROPPED                  = 2             // SetGUID of the boss: the dinomancer who dropped it
};

enum HorridonMisc
{
    TRIBE_COUNT                     = 4,
    MAX_REINFORCEMENTS              = 20
};

Position const ArenaCenter          = { 5431.60f, 5753.60f, 130.04f, 1.57f };
float const ArenaRadius             = 130.0f;
Position const FirstPlace           = { 5428.46f, 5701.53f, 129.61f, 1.58f };       // where he waits after his entry
float const ArenaFloor              = 130.04f;

struct Tribe
{
    uint32 Door;
    uint32 Orb;
    uint32 ControlSpell;
    uint8 Text;
    std::array<uint32, 2> Minors;                   // through the door; 0 = none
    uint32 Major;                                   // from the stands
    Position BeforeDoor;                            // here Horridon runs into the door; looks outwards
    std::array<Position, 2> BehindDoor;
    std::array<Position, 3> Stands;
    Position Dinomancer;
};

std::array<Tribe, TRIBE_COUNT> const Tribes =
{{
    { DATA_TRIBAL_DOOR_FARRAKI, GO_ORB_OF_CONTROL_FARRAKI, SPELL_CONTROL_FARRAKI, TALK_FARRAKI,
        {{ NPC_FARRAKI_SKIRMISHER, NPC_SULLITHUZ_STONEGAZER }}, NPC_FARRAKI_WASTEWALKER,
        { 5502.86f, 5825.90f, 130.03f, 0.79f },
        {{ { 5517.09f, 5858.31f, 130.18f, 3.93f }, { 5536.38f, 5839.95f, 130.18f, 3.93f } }},
        {{ { 5486.25f, 5848.07f, 169.24f, 3.89f }, { 5530.56f, 5805.38f, 169.73f, 3.97f },
            { 5517.81f, 5828.87f, 175.59f, 3.92f } }},
        { 5537.03f, 5784.27f, 169.24f, 3.68f } },
    { DATA_TRIBAL_DOOR_GURUBASHI, GO_ORB_OF_CONTROL_GURUBASHI, SPELL_CONTROL_GURUBASHI, TALK_GURUBASHI,
        {{ NPC_GURUBASHI_BLOODLORD, 0 }}, NPC_GURUBASHI_VENOM_PRIEST,
        { 5504.43f, 5682.82f, 130.03f, 5.50f },
        {{ { 5517.88f, 5649.17f, 130.18f, 2.36f }, { 5535.29f, 5669.47f, 130.18f, 2.36f } }},
        {{ { 5485.29f, 5659.40f, 169.24f, 2.40f }, { 5528.67f, 5696.59f, 170.65f, 2.33f },
            { 5519.45f, 5677.57f, 177.17f, 2.36f } }},
        { 5536.14f, 5721.06f, 169.24f, 2.95f } },
    { DATA_TRIBAL_DOOR_DRAKKARI, GO_ORB_OF_CONTROL_DRAKKARI, SPELL_CONTROL_DRAKKARI, TALK_DRAKKARI,
        {{ NPC_DRAKKARI_CHAMPION, NPC_DRAKKARI_WARRIOR }}, NPC_DRAKKARI_FROZEN_WARLORD,
        { 5359.95f, 5681.67f, 130.03f, 3.93f },
        {{ { 5348.90f, 5652.17f, 130.18f, 0.79f }, { 5330.35f, 5670.25f, 130.18f, 0.79f } }},
        {{ { 5337.02f, 5699.22f, 169.24f, 0.78f }, { 5376.79f, 5659.66f, 169.24f, 0.76f },
            { 5345.19f, 5676.25f, 177.20f, 0.90f } }},
        { 5325.51f, 5720.81f, 169.24f, 0.33f } },
    { DATA_TRIBAL_DOOR_AMANI, GO_ORB_OF_CONTROL_AMANI, SPELL_CONTROL_AMANI, TALK_AMANI,
        {{ NPC_AMANI_PROTECTOR, NPC_AMANI_FLAME_CASTER }}, NPC_AMANI_WARBEAR,
        { 5359.99f, 5825.55f, 130.03f, 2.36f },
        {{ { 5326.49f, 5839.04f, 130.18f, 5.50f }, { 5345.18f, 5858.28f, 130.18f, 5.50f } }},
        {{ { 5378.38f, 5852.85f, 170.32f, 5.38f }, { 5334.85f, 5809.79f, 170.44f, 5.49f },
            { 5341.32f, 5834.04f, 182.02f, 5.46f } }},
        { 5326.83f, 5787.72f, 169.24f, 6.10f } }
}};

enum AddTarget
{
    ADD_SELF,
    ADD_VICTIM,
    ADD_FAR
};

struct AddSpell
{
    uint32 Entry;
    uint32 Spell;
    AddTarget Target;
    Milliseconds First;
    Milliseconds Next;
};

// The index in this table is the number of the event.
AddSpell const AddSpells[] =
{
    { NPC_SULLITHUZ_STONEGAZER,    SPELL_STONE_GAZE,        ADD_VICTIM, 5s,  10s },
    { NPC_FARRAKI_WASTEWALKER,     SPELL_BLAZING_SUNLIGHT,  ADD_SELF,   10s, 12s },
    { NPC_FARRAKI_WASTEWALKER,     SPELL_SUMMON_SAND_TRAP,  ADD_FAR,    7s,  20s },
    { NPC_GURUBASHI_BLOODLORD,     SPELL_RENDING_CHARGE,    ADD_FAR,    5s,  10s },
    { NPC_GURUBASHI_VENOM_PRIEST,  SPELL_VENOM_BOLT_VOLLEY, ADD_SELF,   10s, 10s },
    { NPC_GURUBASHI_VENOM_PRIEST,  SPELL_SUMMON_EFFUSION,   ADD_SELF,   15s, 30s },
    { NPC_DRAKKARI_FROZEN_WARLORD, SPELL_MORTAL_STRIKE,     ADD_VICTIM, 10s, 10s },
    { NPC_DRAKKARI_FROZEN_WARLORD, SPELL_SUMMON_FROZEN_ORB, ADD_SELF,   15s, 30s },
    { NPC_AMANI_FLAME_CASTER,      SPELL_FIREBALL,          ADD_FAR,    5s,  10s },
    { NPC_AMANI_WARBEAR,           SPELL_SWIPE,             ADD_SELF,   8s,  10s },
    { NPC_AMANI_BEAST_SHAMAN,      SPELL_CHAIN_LIGHTNING,   ADD_FAR,    5s,  10s },
    { NPC_AMANI_BEAST_SHAMAN,      SPELL_HEX_OF_CONFUSION,  ADD_SELF,   10s, 15s },
    { NPC_AMANI_BEAST_SHAMAN,      SPELL_SUMMON_NOVA_TOTEM, ADD_SELF,   15s, 30s }
};

Creature* GetHorridon(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    return instance ? instance->GetCreature(DATA_HORRIDON) : nullptr;
}

bool IsFightOn(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    return instance && instance->GetBossState(DATA_HORRIDON) == IN_PROGRESS;
}

// Where a jump from the stands or the way through a door ends.
Position InsideOf(Position const& from, float dist)
{
    Position goal = PointFrom(from, dist, from.GetOrientation());
    goal.m_positionZ = ArenaFloor;
    return goal;
}
}

struct boss_horridon : public BossAI
{
    boss_horridon(Creature* creature) : BossAI(creature, DATA_HORRIDON) { }

    void Reset() override
    {
        _Reset();
        _roomEvents.Reset();
        _tribe = 0;
        _wave = 0;
        _jalakCalled = false;
        _rushing = false;
        _charging = false;
        _chargeGuid.Clear();
        RemoveOrb();
        ShowStands();
        for (uint32 spellId : { SPELL_HEADACHE, SPELL_CRACKED_SHELL, SPELL_RAMPAGE })
            RemoveAuraFor(me, spellId);

        for (Tribe const& tribe : Tribes)
            instance->HandleGameObject(tribe.Door, false);

        ClearPlayers();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        if (Creature* jalak = instance->GetCreature(DATA_JALAK))
        {
            if (jalak->IsAlive())
                SendAction(jalak, ACTION_ENCOUNTER_RESET);
            else
                jalak->Respawn(true);
        }

        if (_isOut)
            me->SetReactState(REACT_AGGRESSIVE);
        else
        {
            // Behind his gate until Jalak has presented him.
            SetWaiting(true);
            if (instance->GetData(DATA_HORRIDON_INTRO) == DONE)
                _introEvents.RescheduleEvent(EVENT_TAKE_PLACE, 1s);
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        if (!me->IsEngaged())
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        ScheduleOwnAttacks();
        _roomEvents.ScheduleEvent(EVENT_CHECK_ROOM, 2s);
        _roomEvents.ScheduleEvent(EVENT_BERSERK, 12min);
        _roomEvents.ScheduleEvent(EVENT_REINFORCEMENTS, 18900ms);
    }

    void JustSummoned(Creature* summon) override
    {
        // The summons go into the fight when they are in the arena.
        summons.Summon(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        switch (summon->GetEntry())
        {
            case NPC_AMANI_WARBEAR:
                me->SummonCreature(NPC_AMANI_BEAST_SHAMAN, summon->GetPosition(), TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                    20000);
                break;
            case NPC_GURUBASHI_VENOM_PRIEST:
                me->SummonCreature(NPC_VENOMOUS_EFFUSION, summon->GetPosition(), TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                    20000);
                break;
            default:
                break;
        }
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        _roomEvents.Reset();
        RemoveOrb();
        ClearPlayers();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        if (Creature* jalak = instance->GetCreature(DATA_JALAK))
            jalak->DespawnOrUnsummon();
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        BossAI::DamageTaken(attacker, damage, type, school);

        if (!_jalakCalled && me->IsEngaged() && me->HealthBelowPctDamaged(30, damage))
            CallJalak();
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_COME_OUT:
                if (!_isOut)
                    _introEvents.RescheduleEvent(EVENT_COME_OUT, 4s);
                break;
            case ACTION_JALAK_FALLS:
                if (me->IsAlive() && me->IsEngaged())
                    DoCastSelf(SPELL_RAMPAGE, true);
                break;
            default:
                break;
        }
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (!me->IsEngaged() || _tribe >= TRIBE_COUNT)
            return;

        switch (id)
        {
            case ID_ORB_DROPPED:
                if (Creature* dinomancer = ObjectAccessor::GetCreature(*me, guid))
                    DropOrb(dinomancer->GetPosition());
                break;
            case ID_ORB_TAKEN:
                if (_orbGuid)
                    TakeOrb(ObjectAccessor::GetPlayer(*me, guid));
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 /*type*/, uint32 pointId) override
    {
        switch (pointId)
        {
            case POINT_ARENA:
                SetWaiting(false);
                me->setActive(false);
                break;
            case POINT_DOOR:
                if (_rushing)
                    _roomEvents.RescheduleEvent(EVENT_DOOR_TIMEOUT, 1ms);
                break;
            case EVENT_CHARGE:
                if (_charging)
                    _roomEvents.RescheduleEvent(EVENT_CHARGE_SWIPE, 300ms);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _introEvents.Update(diff);
        while (uint32 eventId = _introEvents.ExecuteEvent())
            ExecuteIntroEvent(eventId);

        if (_aimed.IsRunning(me))
        {
            _roomEvents.Update(diff);
            return;
        }

        if (!UpdateVictim())
            return;

        _roomEvents.Update(diff);
        while (uint32 eventId = _roomEvents.ExecuteEvent())
        {
            ExecuteRoomEvent(eventId);
            if (!me->IsEngaged())
                return;
        }

        if (_rushing || _charging)
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING | UNIT_STATE_STUNNED))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (_charging || me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_TRIPLE_PUNCTURE:
                DoCastVictim(SPELL_TRIPLE_PUNCTURE);
                events.Repeat(10s, 15s);
                break;
            case EVENT_DOUBLE_SWIPE:
                if (Unit* victim = me->GetVictim())
                    _aimed.Start(me, victim, SPELL_DOUBLE_SWIPE);

                events.Repeat(17s);
                break;
            case EVENT_CHARGE_PLAYER:
                if (Player* target = PickFarFighter(me, ArenaCenter, ArenaRadius))
                {
                    _charging = true;
                    _chargeGuid = target->GetGUID();
                    DoCast(target, SPELL_CHARGE);
                    // In case the charge does not come off.
                    _roomEvents.RescheduleEvent(EVENT_CHARGE_SWIPE, 6s);
                }

                events.RescheduleEvent(EVENT_DOUBLE_SWIPE, 16s);
                events.Repeat(40s, 44s);
                break;
            case EVENT_DIRE_CALL:
                DoCastAOE(SPELL_DIRE_CALL);
                SummonSpirits();
                events.Repeat(60s);
                break;
            default:
                break;
        }
    }

private:
    void ExecuteIntroEvent(uint32 eventId)
    {
        _isOut = true;
        me->SetHomePosition(FirstPlace);
        instance->HandleGameObject(DATA_HORRIDON_GATE, true);
        switch (eventId)
        {
            case EVENT_COME_OUT:
                me->setActive(true);
                me->GetMotionMaster()->MoveCharge(FirstPlace.GetPositionX(), FirstPlace.GetPositionY(),
                    FirstPlace.GetPositionZ(), 42.0f, POINT_ARENA);
                // In case the end of the way is never reported.
                _introEvents.ScheduleEvent(EVENT_TAKE_PLACE, 12s);
                break;
            case EVENT_TAKE_PLACE:
                if (!me->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE))
                    break;

                // He had come out before the instance was loaded again.
                me->NearTeleportTo(FirstPlace.GetPositionX(), FirstPlace.GetPositionY(), FirstPlace.GetPositionZ(),
                    FirstPlace.GetOrientation());
                SetWaiting(false);
                break;
            default:
                break;
        }
    }

    void SetWaiting(bool waiting)
    {
        me->SetImmuneToPC(waiting);
        me->SetReactState(waiting ? REACT_PASSIVE : REACT_AGGRESSIVE);
        if (waiting)
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        else
            me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    }

    void ExecuteRoomEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_CHECK_ROOM:
                if (!me->IsWithinDist2d(&ArenaCenter, ArenaRadius) || IsWipe(me->GetMap(), ArenaCenter, ArenaRadius))
                {
                    EnterEvadeMode(EVADE_REASON_BOUNDARY);
                    return;
                }

                _roomEvents.Repeat(2s);
                break;
            case EVENT_BERSERK:
                DoCastSelf(SPELL_BERSERK, true);
                break;
            case EVENT_REINFORCEMENTS:
                SendReinforcements();
                _roomEvents.Repeat(20s);
                if (_wave < 3)
                    _roomEvents.RescheduleEvent(EVENT_CHAMPIONS, 18500ms);
                break;
            case EVENT_CHAMPIONS:
                SendChampions();
                break;
            case EVENT_DOOR_CLOSES:
                if (_tribe < TRIBE_COUNT)
                    instance->HandleGameObject(Tribes[_tribe].Door, false);
                break;
            case EVENT_ORB_FALLBACK:
                TakeOrb(nullptr);
                break;
            case EVENT_RUN_AT_DOOR:
                RunAtDoor();
                break;
            case EVENT_DOOR_TIMEOUT:
                HitDoor();
                break;
            case EVENT_CHARGE_SWIPE:
                me->InterruptNonMeleeSpells(true);
                if (Player* target = ObjectAccessor::GetPlayer(*me, _chargeGuid))
                    FaceNow(me, target);

                DoCastSelf(SPELL_CHARGE_SWIPE);
                _roomEvents.RescheduleEvent(EVENT_CHARGE_TIMEOUT, 4600ms);
                break;
            case EVENT_CHARGE_TIMEOUT:
                _charging = false;
                _chargeGuid.Clear();
                if (Unit* victim = me->GetVictim())
                {
                    AttackStart(victim);
                    me->GetMotionMaster()->MoveChase(victim);
                }
                break;
            default:
                break;
        }
    }

    void ScheduleOwnAttacks()
    {
        events.Reset();
        events.ScheduleEvent(EVENT_TRIPLE_PUNCTURE, 10s);
        events.ScheduleEvent(EVENT_DOUBLE_SWIPE, 15s);
        events.ScheduleEvent(EVENT_CHARGE_PLAYER, 30s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_DIRE_CALL, 60s);
    }

    // The tribes

    void SendReinforcements()
    {
        if (_tribe >= TRIBE_COUNT)
            return;

        Tribe const& tribe = Tribes[_tribe];
        if (!_wave)
            DCPandaria::SayIfText(instance->GetCreature(DATA_JALAK), tribe.Text);

        if (CountReinforcements() >= MAX_REINFORCEMENTS)
            return;

        instance->HandleGameObject(tribe.Door, true);
        _roomEvents.RescheduleEvent(EVENT_DOOR_CLOSES, 6s);
        for (uint8 i = 0; i < tribe.Minors.size(); ++i)
            if (tribe.Minors[i])
                me->SummonCreature(tribe.Minors[i], tribe.BehindDoor[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 20000);
    }

    // First one of the stronger fighters, then two, then a dinomancer.
    void SendChampions()
    {
        if (_tribe >= TRIBE_COUNT)
            return;

        Tribe const& tribe = Tribes[_tribe];
        ++_wave;
        if (_wave >= 3)
            SendFromStands(NPC_ZANDALARI_DINOMANCER, tribe.Dinomancer);
        else
        {
            SendFromStands(tribe.Major, tribe.Stands[_wave == 1 ? 0 : 1]);
            if (_wave == 2)
                SendFromStands(tribe.Major, tribe.Stands[2]);
        }
    }

    void SendFromStands(uint32 entry, Position const& place)
    {
        std::list<Creature*> spectators;
        me->GetCreatureListWithEntryInGrid(spectators, entry, 250.0f);
        for (Creature* spectator : spectators)
            if (!spectator->IsSummon() && spectator->IsVisible() && spectator->GetExactDist(&place) < 3.0f)
            {
                spectator->SetVisible(false);
                _hidden.push_back(spectator->GetGUID());
                break;
            }

        if (Creature* fighter = me->SummonCreature(entry, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 20000))
            SendAction(fighter, ACTION_JUMP_IN);
    }

    void ShowStands()
    {
        for (ObjectGuid const& guid : _hidden)
            if (Creature* spectator = ObjectAccessor::GetCreature(*me, guid))
                spectator->SetVisible(true);

        _hidden.clear();
    }

    uint32 CountReinforcements() const
    {
        uint32 count = 0;
        for (ObjectGuid const& guid : summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->IsAlive() && !summon->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
                    ++count;

        return count;
    }

    void SummonSpirits()
    {
        for (uint8 i = 0; i < (Is25ManRaid() ? 2 : 1); ++i)
            if (Player* target = PickFighter(me->GetMap(), ArenaCenter, ArenaRadius, [this](Player* player)
                { return !IsBot(player) && !IsTank(player) && player != me->GetVictim(); }))
                if (Creature* spirit = me->SummonCreature(NPC_DIREHORN_SPIRIT,
                    PointFrom(target->GetPosition(), 15.0f, frand(0.0f, 2.0f * float(M_PI))),
                    TEMPSUMMON_TIMED_DESPAWN, 55000))
                    spirit->AI()->SetGUID(target->GetGUID());
    }

    // The orb and the door

    void DropOrb(Position const& place)
    {
        if (_orbGuid || _rushing)
            return;

        if (GameObject* orb = me->SummonGameObject(Tribes[_tribe].Orb, place.GetPositionX(), place.GetPositionY(),
            ArenaFloor + 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0))
            _orbGuid = orb->GetGUID();

        _roomEvents.RescheduleEvent(EVENT_ORB_FALLBACK, HasHuman(me->GetMap(), ArenaCenter, ArenaRadius) ? 25s : 6s);
    }

    void RemoveOrb()
    {
        if (GameObject* orb = ObjectAccessor::GetGameObject(*me, _orbGuid))
            orb->Delete();

        _orbGuid.Clear();
    }

    void TakeOrb(Player* player)
    {
        if (_rushing || _tribe >= TRIBE_COUNT)
            return;

        RemoveOrb();
        _roomEvents.CancelEvent(EVENT_ORB_FALLBACK);
        _roomEvents.CancelEvent(EVENT_REINFORCEMENTS);
        _roomEvents.CancelEvent(EVENT_CHAMPIONS);
        _roomEvents.CancelEvent(EVENT_CHARGE_SWIPE);
        _roomEvents.CancelEvent(EVENT_CHARGE_TIMEOUT);
        _rushing = true;
        _charging = false;
        if (player)
            player->CastSpell(me, Tribes[_tribe].ControlSpell, true);

        me->InterruptNonMeleeSpells(true);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
        _roomEvents.RescheduleEvent(EVENT_RUN_AT_DOOR, 4s);
    }

    void RunAtDoor()
    {
        Position const& goal = Tribes[_tribe].BeforeDoor;
        me->GetMotionMaster()->MoveCharge(goal.GetPositionX(), goal.GetPositionY(), goal.GetPositionZ(), 42.0f,
            POINT_DOOR);
        _roomEvents.RescheduleEvent(EVENT_DOOR_TIMEOUT, 6s);
    }

    void HitDoor()
    {
        if (!_rushing)
            return;

        if (GameObject* door = instance->GetGameObject(Tribes[_tribe].Door))
            door->SetGoState(GO_STATE_ACTIVE_ALTERNATIVE);

        _roomEvents.CancelEvent(EVENT_DOOR_CLOSES);
        _roomEvents.CancelEvent(EVENT_DOOR_TIMEOUT);
        FaceNow(me, Tribes[_tribe].BeforeDoor.GetOrientation());
        _rushing = false;
        me->SetReactState(REACT_AGGRESSIVE);
        DoCastSelf(SPELL_HEADACHE, true);
        if (!HasAuraFor(me, SPELL_CRACKED_SHELL))
            DoCastSelf(SPELL_CRACKED_SHELL, true);

        ScheduleOwnAttacks();
        ++_tribe;
        _wave = 0;
        if (_tribe < TRIBE_COUNT)
            _roomEvents.RescheduleEvent(EVENT_REINFORCEMENTS, 18900ms);
        else if (!_jalakCalled)
            CallJalak();

        if (Unit* victim = me->GetVictim())
            me->GetMotionMaster()->MoveChase(victim);
    }

    void CallJalak()
    {
        _jalakCalled = true;
        SendAction(instance->GetCreature(DATA_JALAK), ACTION_JUMP_IN);
    }

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_TRIPLE_PUNCTURE, SPELL_STONE_GAZE, SPELL_BLAZING_SUNLIGHT,
            SPELL_VENOM_BOLT_VOLLEY, SPELL_DEADLY_PLAGUE, SPELL_HEX_OF_CONFUSION, SPELL_RENDING_CHARGE_DAMAGE,
            SPELL_CONTROL_FARRAKI, SPELL_CONTROL_GURUBASHI, SPELL_CONTROL_DRAKKARI, SPELL_CONTROL_AMANI })
            RemoveAuraFromPlayers(me, spellId);
    }

    EventMap _roomEvents;
    EventMap _introEvents;
    AimedCast _aimed;
    GuidVector _hidden;
    ObjectGuid _orbGuid;
    ObjectGuid _chargeGuid;
    uint8 _tribe = 0;                       // the door they come from just now
    uint8 _wave = 0;                        // how often the stands were called at this door
    bool _jalakCalled = false;
    bool _rushing = false;                  // on the way to a door
    bool _charging = false;                 // on the way to a player
    bool _isOut = false;
};

// Whoever is called into the arena: waits while he moves in, then fights whom he finds.
struct HorridonFighterAI : public ScriptedAI
{
    HorridonFighterAI(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
        if (!_isIn)
            SetWaiting(true);
    }

    void JustSummoned(Creature* summon) override
    {
        // Horridon keeps the list, so that they go with the fight.
        if (Creature* horridon = GetHorridon(me))
            horridon->AI()->JustSummoned(summon);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (!me->IsSummon())
        {
            ScriptedAI::EnterEvadeMode(why);
            return;
        }

        // He has lost sight of everybody; as long as the fight is on he looks for another one.
        if (IsFightOn(me))
        {
            if (Player* target = PickFighter(me->GetMap(), ArenaCenter, ArenaRadius))
            {
                AttackStart(target);
                return;
            }
        }

        me->DespawnOrUnsummon(1s);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (!_isIn && ((type == POINT_MOTION_TYPE && pointId == POINT_INSIDE)
            || (type == EFFECT_MOTION_TYPE && pointId == POINT_LANDING)))
            EnterArena();
    }

protected:
    void SetWaiting(bool waiting)
    {
        me->SetImmuneToAll(waiting);
        me->SetReactState(waiting ? REACT_PASSIVE : REACT_AGGRESSIVE);
    }

    void ComeThroughDoor()
    {
        me->GetMotionMaster()->MovePoint(POINT_INSIDE, InsideOf(me->GetPosition(), 40.0f), FORCED_MOVEMENT_RUN, 0.0f,
            false);
        _wayTimer = 9000;
    }

    void JumpIn(Position const& goal)
    {
        me->GetMotionMaster()->MoveJump(goal, 20.0f, 20.0f, POINT_LANDING);
        _wayTimer = 7000;
    }

    // In case the end of the way is never reported.
    void UpdateWay(uint32 diff)
    {
        if (_isIn || !_wayTimer)
            return;

        if (_wayTimer <= diff)
            EnterArena();
        else
            _wayTimer -= diff;
    }

    void EnterArena()
    {
        _isIn = true;
        _wayTimer = 0;
        me->SetHomePosition(me->GetPosition());
        SetWaiting(false);
        if (!IsFightOn(me))
        {
            me->DespawnOrUnsummon(1s);
            return;
        }

        DoZoneInCombat();
        if (Player* target = PickFighter(me->GetMap(), ArenaCenter, ArenaRadius))
            AttackStart(target);

        ScheduleFight();
    }

    virtual void ScheduleFight() { }

    bool _isIn = false;
    uint32 _wayTimer = 0;
};

struct npc_horridon_tribesman : public HorridonFighterAI
{
    npc_horridon_tribesman(Creature* creature) : HorridonFighterAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        switch (me->GetEntry())
        {
            case NPC_FARRAKI_SKIRMISHER:
            case NPC_SULLITHUZ_STONEGAZER:
            case NPC_GURUBASHI_BLOODLORD:
            case NPC_DRAKKARI_CHAMPION:
            case NPC_DRAKKARI_WARRIOR:
            case NPC_AMANI_PROTECTOR:
            case NPC_AMANI_FLAME_CASTER:
                ComeThroughDoor();
                break;
            case NPC_AMANI_BEAST_SHAMAN:
                // He gets up where his bear fell.
                _wayTimer = 1500;
                break;
            default:
                break;
        }
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_JUMP_IN)
            JumpIn(InsideOf(me->GetPosition(), 40.0f));
    }

    void UpdateAI(uint32 diff) override
    {
        UpdateWay(diff);
        if (!_isIn || !UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            if (eventId == EVENT_NEW_TARGET)
                TakeNewTarget();
            else if (eventId == EVENT_REND)
            {
                if (Player* target = ObjectAccessor::GetPlayer(*me, _rendGuid))
                    DoCast(target, SPELL_RENDING_CHARGE_DAMAGE, true);
            }
            else
                Use(AddSpells[eventId - 1]);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    void ScheduleFight() override
    {
        uint32 eventId = 0;
        for (AddSpell const& spell : AddSpells)
        {
            ++eventId;
            if (spell.Entry == me->GetEntry())
                events.ScheduleEvent(eventId, spell.First);
        }

        // The risen dead know no fear of anybody's taunts and change their victims as they like.
        if (me->GetEntry() == NPC_DRAKKARI_CHAMPION || me->GetEntry() == NPC_DRAKKARI_WARRIOR)
        {
            me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
            DoCastSelf(SPELL_UNCONTROLLED_ABOMINATION, true);
            events.ScheduleEvent(EVENT_NEW_TARGET, 10s);
        }
    }

private:
    enum Events
    {
        EVENT_NEW_TARGET            = 50,
        EVENT_REND
    };

    void Use(AddSpell const& spell)
    {
        switch (spell.Target)
        {
            case ADD_SELF:
                DoCastSelf(spell.Spell);
                break;
            case ADD_VICTIM:
                DoCastVictim(spell.Spell);
                break;
            case ADD_FAR:
                if (Player* target = PickFarFighter(me, ArenaCenter, ArenaRadius))
                {
                    DoCast(target, spell.Spell);
                    if (spell.Spell == SPELL_RENDING_CHARGE)
                    {
                        _rendGuid = target->GetGUID();
                        events.RescheduleEvent(EVENT_REND, 1s);
                    }
                }
                break;
            default:
                break;
        }

        events.Repeat(spell.Next);
    }

    void TakeNewTarget()
    {
        if (Player* target = PickFarFighter(me, ArenaCenter, ArenaRadius))
        {
            DoResetThreatList();
            me->GetThreatMgr().AddThreat(target, 100000.0f);
            AttackStart(target);
        }

        events.Repeat(7s);
    }

    ObjectGuid _rendGuid;
};

struct npc_horridon_dinomancer : public HorridonFighterAI
{
    npc_horridon_dinomancer(Creature* creature) : HorridonFighterAI(creature) { }

    void DoAction(int32 action) override
    {
        if (action == ACTION_JUMP_IN)
            JumpIn(InsideOf(me->GetPosition(), 40.0f));
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_isIn && !_dropped && me->HealthBelowPctDamaged(50, damage))
        {
            _dropped = true;
            events.Reset();
            events.ScheduleEvent(EVENT_DROP_ORB, 1ms);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        // Struck down at one blow, or before his turn to change.
        DropOrb();
    }

    void UpdateAI(uint32 diff) override
    {
        UpdateWay(diff);
        if (!_isIn || !UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING) && !_dropped)
            return;

        switch (events.ExecuteEvent())
        {
            case EVENT_MENDING:
                if (Creature* horridon = GetHorridon(me))
                    DoCast(horridon, SPELL_DINO_MENDING);

                events.Repeat(35s);
                break;
            case EVENT_DROP_ORB:
                me->InterruptNonMeleeSpells(true);
                DoCastSelf(SPELL_DINO_FORM, true);
                DropOrb();
                break;
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

protected:
    void ScheduleFight() override
    {
        events.ScheduleEvent(EVENT_MENDING, 8s);
    }

private:
    enum Events
    {
        EVENT_MENDING = 1,
        EVENT_DROP_ORB
    };

    void DropOrb()
    {
        if (_orbGiven || !_isIn)
            return;

        _orbGiven = true;
        _dropped = true;
        if (Creature* horridon = GetHorridon(me))
            horridon->AI()->SetGUID(me->GetGUID(), ID_ORB_DROPPED);
    }

    bool _dropped = false;
    bool _orbGiven = false;
};

struct npc_horridon_jalak : public HorridonFighterAI
{
    npc_horridon_jalak(Creature* creature) : HorridonFighterAI(creature) { }

    bool CanRespawn() override
    {
        InstanceScript* instance = me->GetInstanceScript();
        return !instance || !instance->IsBossDone(DATA_HORRIDON);
    }

    void DoAction(int32 action) override
    {
        InstanceScript* instance = me->GetInstanceScript();
        switch (action)
        {
            case ACTION_START_INTRO:
                if (_introEvents.Empty() && instance->GetData(DATA_HORRIDON_INTRO) != DONE)
                {
                    me->setActive(true);
                    _introEvents.ScheduleEvent(EVENT_SPEECH_1, 1s);
                }
                break;
            case ACTION_JUMP_IN:
                if (!_isIn)
                {
                    DCPandaria::SayIfText(me, TALK_MY_TURN);
                    JumpIn(FirstPlace);
                }
                break;
            case ACTION_ENCOUNTER_RESET:
                if (_isIn || _wayTimer)
                    GoBack();
                break;
            default:
                break;
        }
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (!_isIn)
            return;

        if (IsFightOn(me))
        {
            if (Player* target = PickFighter(me->GetMap(), ArenaCenter, ArenaRadius))
            {
                AttackStart(target);
                return;
            }
        }

        _EnterEvadeMode(why);
        // He is put back at once instead of walking home, so nothing else ends the evade mode.
        me->ClearUnitState(UNIT_STATE_EVADE);
        GoBack();
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, TALK_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DCPandaria::SayIfText(me, TALK_DEATH);
        SendAction(GetHorridon(me), ACTION_JALAK_FALLS);
    }

    void JustRespawned() override
    {
        GoBack();
    }

    void UpdateAI(uint32 diff) override
    {
        _introEvents.Update(diff);
        while (uint32 eventId = _introEvents.ExecuteEvent())
            ExecuteIntroEvent(eventId);

        UpdateWay(diff);
        if (!_isIn || !UpdateVictim())
            return;

        events.Update(diff);
        if (events.ExecuteEvent() == EVENT_BESTIAL_CRY)
        {
            DoCastSelf(SPELL_BESTIAL_CRY);
            events.Repeat(10s, 20s);
        }

        DoMeleeAttackIfReady();
    }

protected:
    void ScheduleFight() override
    {
        events.ScheduleEvent(EVENT_BESTIAL_CRY, 10s);
    }

private:
    enum Events
    {
        EVENT_BESTIAL_CRY = 1,
        EVENT_SPEECH_1,
        EVENT_SPEECH_2,
        EVENT_SPEECH_3,
        EVENT_OPEN_GATE
    };

    void ExecuteIntroEvent(uint32 eventId)
    {
        InstanceScript* instance = me->GetInstanceScript();
        switch (eventId)
        {
            case EVENT_SPEECH_1:
                DCPandaria::SayIfText(me, TALK_INTRO_1);
                _introEvents.ScheduleEvent(EVENT_SPEECH_2, 7500ms);
                break;
            case EVENT_SPEECH_2:
                DCPandaria::SayIfText(me, TALK_INTRO_2);
                _introEvents.ScheduleEvent(EVENT_SPEECH_3, 20s);
                break;
            case EVENT_SPEECH_3:
                DCPandaria::SayIfText(me, TALK_INTRO_3);
                _introEvents.ScheduleEvent(EVENT_OPEN_GATE, 3s);
                break;
            case EVENT_OPEN_GATE:
                instance->HandleGameObject(DATA_HORRIDON_GATE, true);
                instance->SetData(DATA_HORRIDON_INTRO, DONE);
                SendAction(GetHorridon(me), ACTION_COME_OUT);
                me->setActive(false);
                break;
            default:
                break;
        }
    }

    // His seat is high above the arena; there is no way back to it but this.
    void GoBack()
    {
        CreatureData const* data = me->GetCreatureData();
        _isIn = false;
        _wayTimer = 0;
        events.Reset();
        me->CombatStop(true);
        me->RemoveAllAuras();
        me->SetFullHealth();
        me->GetMotionMaster()->Clear();
        SetWaiting(true);
        if (data)
        {
            me->SetHomePosition(data->posX, data->posY, data->posZ, data->orientation);
            me->NearTeleportTo(data->posX, data->posY, data->posZ, data->orientation);
        }
    }

    EventMap _introEvents;
};

struct npc_horridon_venomous_effusion : public ScriptedAI
{
    npc_horridon_venomous_effusion(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        events.ScheduleEvent(1, 3s, 5s);
        DoZoneInCombat();
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        me->DespawnOrUnsummon(1s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (events.ExecuteEvent())
        {
            DoCastSelf(SPELL_VENOM_BOLT_VOLLEY);
            events.Repeat(6s, 8s);
            return;
        }

        DoMeleeAttackIfReady();
    }
};

// Sand Trap, Living Poison, Frozen Orb and Lightning Nova Totem: they strike whoever is near, in their own time.
struct npc_horridon_hazard : public ScriptedAI
{
    npc_horridon_hazard(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        switch (me->GetEntry())
        {
            case NPC_SAND_TRAP:
                Prepare(SPELL_SAND_TRAP_PERIODIC, SPELL_SAND_TRAP, 1s, 2.0f, 5);
                break;
            case NPC_LIVING_POISON:
                Prepare(SPELL_LIVING_POISON_PERIODIC, SPELL_LIVING_POISON, 1s, 4.0f, 5);
                me->GetMotionMaster()->MoveRandom(8.5f);
                break;
            case NPC_FROZEN_ORB:
                Prepare(SPELL_FROZEN_BOLT_PERIODIC, SPELL_FROZEN_BOLT, 1s, 8.0f, 4);
                me->GetMotionMaster()->MoveRandom(15.0f);
                break;
            case NPC_LIGHTNING_NOVA_TOTEM:
                Prepare(SPELL_LIGHTNING_NOVA_PERIODIC, SPELL_LIGHTNING_NOVA, 3s, 8.0f, 15);
                break;
            default:
                break;
        }

        // The totem has to be destroyed, the others can only be left alone.
        if (me->GetEntry() != NPC_LIGHTNING_NOVA_TOTEM)
        {
            MakeProp(me);
            me->DespawnOrUnsummon(1min);
        }
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (!_strike)
            return;

        _events.Update(diff);
        if (!_events.ExecuteEvent())
            return;

        if (!IsFightOn(me))
        {
            me->DespawnOrUnsummon();
            return;
        }

        std::vector<Player*> const victims = GetFighters(me->GetMap(), me->GetPosition(), _radius);
        if (me->GetEntry() == NPC_FROZEN_ORB)
        {
            // One bolt a second
            if (!victims.empty())
                StrikeSparing(me, victims[urand(0, uint32(victims.size()) - 1)], _strike, _botPct);
        }
        else
            for (Player* player : victims)
                StrikeSparing(me, player, _strike, _botPct);

        if (me->GetEntry() == NPC_SAND_TRAP && _radius < 12.0f)
        {
            _radius += 0.25f;
            me->SetObjectScale(_radius / 2.0f);
        }

        _events.Repeat(_interval);
    }

private:
    void Prepare(uint32 visual, uint32 strike, Milliseconds interval, float radius, int32 botPct)
    {
        _strike = strike;
        _interval = interval;
        _radius = radius;
        _botPct = botPct;
        DoCastSelf(visual, true);
        _events.ScheduleEvent(1, interval + 2s);
    }

    EventMap _events;
    uint32 _strike = 0;
    Milliseconds _interval = 1s;
    float _radius = 0.0f;
    int32 _botPct = 0;
};

// Heroic: walks slowly after one player and kills him with a touch. A blow of his throws it back.
struct npc_horridon_direhorn_spirit : public ScriptedAI
{
    npc_horridon_direhorn_spirit(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _targetGuid = guid;
        me->SetSpeed(MOVE_RUN, 0.35f);
        _events.ScheduleEvent(1, 1500ms);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        damage = 0;
        if (attacker && attacker->GetGUID() == _targetGuid && !_pushRest)
        {
            _pushRest = 3000;
            _events.RescheduleEvent(1, 1200ms);
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveJump(PointFrom(me->GetPosition(), 10.0f, attacker->GetAngle(me)), 15.0f, 5.0f);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _pushRest = _pushRest > diff ? _pushRest - diff : 0;
        _events.Update(diff);
        if (!_events.ExecuteEvent())
            return;

        Player* target = ObjectAccessor::GetPlayer(*me, _targetGuid);
        if (!target || !target->IsAlive() || !IsFightOn(me))
        {
            me->DespawnOrUnsummon();
            return;
        }

        if (me->GetExactDist2d(target) < 3.0f)
        {
            me->Kill(me, target);
            me->DespawnOrUnsummon(1s);
            return;
        }

        me->GetMotionMaster()->MovePoint(0, target->GetPosition());
        _events.Repeat(500ms);
    }

private:
    EventMap _events;
    ObjectGuid _targetGuid;
    uint32 _pushRest = 0;
};

struct go_horridon_orb_of_control : public GameObjectAI
{
    go_horridon_orb_of_control(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool /*reportUse*/) override
    {
        if (IsFightOn(me))
            if (Creature* horridon = GetHorridon(me))
                if (horridon->IsAIEnabled)
                    horridon->AI()->SetGUID(player->GetGUID(), ID_ORB_TAKEN);

        // The object's own spell is cast by Horridon's script.
        return true;
    }
};

// 136741, 136770 - Double Swipe: before him and behind him, once per turn
class spell_horridon_double_swipe : public AuraScript
{
    PrepareAuraScript(spell_horridon_double_swipe);

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        PreventDefaultAction();
        Creature* horridon = GetTarget()->ToCreature();
        if (!horridon || aurEff->GetTickNumber() != 1)
            return;

        float const arc = 104.0f * float(M_PI) / 180.0f;
        for (Player* player : GetFighters(horridon->GetMap(), horridon->GetPosition(), 35.0f))
        {
            if (horridon->HasInArc(arc, player))
                StrikeSparing(horridon, player, SPELL_SWIPE_FRONT);
            else if (!horridon->HasInArc(2.0f * float(M_PI) - arc, player))
                StrikeSparing(horridon, player, SPELL_SWIPE_BACK);
        }
    }

    void HandleOther(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_horridon_double_swipe::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_horridon_double_swipe::HandleOther, EFFECT_1,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 136724, 136645, 136572, 136489 - only the picture; npc_horridon_hazard strikes
class spell_horridon_hazard : public AuraScript
{
    PrepareAuraScript(spell_horridon_hazard);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_horridon_hazard::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 137458 - Dire Call: the haste is for his own side; the spirits are summoned by his script
class spell_horridon_dire_call : public SpellScript
{
    PrepareSpellScript(spell_horridon_dire_call);

    void KeepOwnSide(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject* target)
        {
            Creature* creature = target->ToCreature();
            return !creature || !creature->IsInCombat() || !creature->IsFriendlyTo(caster);
        });
    }

    void PreventSummon(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_horridon_dire_call::KeepOwnSide, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENTRY);
        OnEffectLaunch += SpellEffectFn(spell_horridon_dire_call::PreventSummon, EFFECT_2, SPELL_EFFECT_TRIGGER_SPELL);
    }
};

void AddSC_boss_horridon_dc()
{
    RegisterToTCreatureAI(boss_horridon);
    RegisterToTCreatureAI(npc_horridon_jalak);
    RegisterToTCreatureAI(npc_horridon_tribesman);
    RegisterToTCreatureAI(npc_horridon_dinomancer);
    RegisterToTCreatureAI(npc_horridon_venomous_effusion);
    RegisterToTCreatureAI(npc_horridon_hazard);
    RegisterToTCreatureAI(npc_horridon_direhorn_spirit);
    RegisterToTGameObjectAI(go_horridon_orb_of_control);
    RegisterSpellScript(spell_horridon_double_swipe);
    RegisterSpellScript(spell_horridon_hazard);
    RegisterSpellScript(spell_horridon_dire_call);
}
