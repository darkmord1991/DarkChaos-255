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
 * Mogu'shan Vaults (map 1008): Feng the Accursed.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/MogushanVault/boss_feng.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_feng                          creature 2360009 (MoP: 60009)
 *   npc_lightning_fist                 creature 60241
 *   npc_wild_spark                     creature 60438
 *   npc_siphon_shield                  creature 60627 (heroic)
 *   npc_soul_fragment                  creature 60781 (heroic)
 *   go_inversion                       gameobject 211628 Shroud of Reversal
 *   go_cancel                          gameobject 211626 Nullification Barrier
 *   spell_mogu_epicenter               spell 116040
 *   spell_mogu_arcane_velocity         spell 116365
 *   spell_mogu_arcane_resonance        spell 116417
 *   spell_feng_wildfire_spark          spell 116784
 *   spell_feng_spirit_bolts            spell 118530
 *
 * The fight: Feng draws on the spirits of the fist, the spear, the staff and, in heroic mode, the shield, one after the
 * other at 95, 66 and 33 % (heroic 98, 75, 50 and 25 %, whichever unused statue is nearest). Two crystals in the room
 * give two players a barrier against his magic and a shroud that steals one of his spells.
 *
 * DC deltas vs LoA:
 *   * The crystals gave their taker an extra action button, which this client does not have. Whoever clicks a crystal
 *     carries its mark (115811, 115972) to the end of the fight, and both work by themselves:
 *       - The barrier rises where its holder stands shortly after Epicenter or Arcane Velocity has begun, for six
 *         seconds, at most every fifty. Players have to stand in it; playerbots are covered wherever they are.
 *       - The shroud takes the next of Feng's spells that reaches its holder, spares him the rest of it, and throws it
 *         back at Feng two seconds later, at most every twenty seconds. His plain strikes only if nothing better came.
 *     The six button bars (118300 to 118308, 132296 to 132298) are not used.
 *   * If nobody takes a crystal for ten seconds a playerbot does; a player who clicks it takes it over. When a holder
 *     dies the crystal is free again. LoA asked for tanks only and freed the crystals with the evade.
 *   * Epicenter and Arcane Velocity thrown back come as eight pulses without the channel that would hold the holder.
 *   * Wildfire Spark, Arcane Resonance: Feng is the source of the damage. In LoA the marked player was, which puts
 *     the raid in combat with itself here. The four sparks burn on the spot instead of circling 1.5 yards.
 *   * Wildfire Infusion: a stack is used up by a melee hit of Feng (two auras with a proc in LoA).
 *   * A lightning fist hits a player once. LoA hit everybody within five yards every half second.
 *   * The siphoning shield lies for 45 seconds at most. LoA's lay there as long as one soul was kept alive, and it
 *     looked up a player "within 0 yards" for the soul's face, which could be nobody.
 *   * Feng can be attacked at once; the ghost essence and the sculptures in his room are ordinary trash.
 *   * No achievement data; no phase controller (its four transition auras have no picture here).
 */

#include "Containers.h"
#include "Creature.h"
#include "EventMap.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "mogushan_vaults_dc.h"
#include <array>
#include <bitset>
#include <vector>

using namespace MogushanVaults;

namespace
{
enum FengSpells
{
    SPELL_STRENGTH_OF_SPIRIT        = 116363,       // heroic, one stack per spirit
    SPELL_SPIRIT_BOLT               = 118530,

    SPELL_SPIRIT_OF_THE_FIST        = 115743,
    SPELL_SPIRIT_OF_THE_SPEAR       = 115740,
    SPELL_SPIRIT_OF_THE_STAFF       = 115742,
    SPELL_SPIRIT_OF_THE_SHIELD      = 115741,

    // Fist
    SPELL_LIGHTNING_LASH            = 131788,
    SPELL_LIGHTNING_FISTS           = 116157,       // summons creature 60241
    SPELL_LIGHTNING_CHARGE          = 116374,
    SPELL_EPICENTER                 = 116018,
    SPELL_EPICENTER_EFFECT          = 116040,

    // Spear
    SPELL_FLAMING_SPEAR             = 116942,
    SPELL_WILDFIRE_SPARK            = 116784,
    SPELL_WILDFIRE                  = 116717,
    SPELL_DRAW_FLAME                = 116711,
    SPELL_WILDFIRE_INFUSION_STACK   = 116821,
    SPELL_WILDFIRE_INFUSION         = 116816,
    SPELL_FLAME_PATCH               = 116787,       // Archimonde Fire, the fire of a spark

    // Staff
    SPELL_ARCANE_SHOCK              = 131790,
    SPELL_ARCANE_VELOCITY           = 116364,
    SPELL_ARCANE_RESONANCE          = 116417,
    SPELL_ARCANE_RESONANCE_DAMAGE   = 116434,

    // Shield
    SPELL_SHADOWBURN                = 131792,
    SPELL_SIPHONING_SHIELD          = 117209,       // damage where it lands, summons creature 60627
    SPELL_CHAINS_OF_SHADOW          = 118783,
    SPELL_SHIELD_VISUAL             = 117240,       // Siphoning Shield, the whirl of shadow around it
    SPELL_CLONE_ME                  = 45204,        // stock: Clone Me!
    SPELL_STOLEN_SOUL_VISUAL        = 32395,        // stock: Stolen Soul Visual
    SPELL_SOUL_BEAM                 = 60857,        // stock: Drain Soul Visual

    // The crystals
    SPELL_BARRIER_MARK              = 115811,
    SPELL_BARRIER_EFFECT            = 115856,
    SPELL_BARRIER_VISUAL            = 115817,       // Nullification Barrier, the dome: 6 seconds of a channel
    SPELL_SHROUD_MARK               = 115972,
    SPELL_REVERSAL_LIGHTNING_FISTS  = 115730,
    SPELL_REVERSAL_EPICENTER        = 116937,
    SPELL_REVERSAL_VELOCITY         = 116939,
    SPELL_REVERSAL_INFUSION         = 116940,
    SPELL_REVERSAL_RESONANCE        = 118194,
    SPELL_REVERSAL_FLAMING_SPEAR    = 118197,
    SPELL_REVERSAL_SHADOWBURN       = 132292,
    SPELL_REVERSAL_LIGHTNING_LASH   = 132293,
    SPELL_REVERSAL_ARCANE_SHOCK     = 132294
};

enum FengEvents
{
    // Every spirit
    EVENT_STRIKE                    = 1,
    EVENT_SPIRIT_BOLTS,
    // Fist
    EVENT_LIGHTNING_FISTS,
    EVENT_EPICENTER,
    // Spear
    EVENT_WILDFIRE_SPARK,
    EVENT_DRAW_FLAME,
    // Staff
    EVENT_ARCANE_VELOCITY,
    EVENT_ARCANE_RESONANCE,
    // Shield
    EVENT_SIPHONING_SHIELD,
    EVENT_CHAINS_OF_SHADOW,

    // They run on while Feng casts
    EVENT_CHECK_ROOM,
    EVENT_CRYSTALS,
    EVENT_RAISE_BARRIER,
    EVENT_STATUE_TIMEOUT,
    EVENT_BERSERK
};

enum FengActions
{
    ACTION_SPARK_DRAWN              = 100,          // to a spark: fly to Feng
    ACTION_SPARK_CAUGHT,                            // to Feng: a spark has reached him
    ACTION_SHIELD_BACK                              // to Feng: the shield is done
};

enum FengTexts
{
    TALK_AGGRO                      = 0,
    TALK_SPIRIT_FIST                = 1,
    TALK_SPIRIT_SPEAR               = 2,
    TALK_SPIRIT_STAFF               = 3,
    TALK_SPIRIT_SHIELD              = 4,
    TALK_DEATH                      = 5,
    TALK_SLAY                       = 6
};

enum FengMisc
{
    POINT_CAUGHT                    = 1,
    // Stock weapons; the ones of MoP are no items here
    ITEM_FIST                       = 45132,
    ITEM_SPEAR                      = 40497,
    ITEM_STAFF                      = 40388,
    ITEM_AXE                        = 40402,
    ITEM_SHIELD                     = 40400
};

enum FengSpiritIds
{
    SPIRIT_FIST                     = 0,
    SPIRIT_SPEAR                    = 1,
    SPIRIT_STAFF                    = 2,
    SPIRIT_SHIELD                   = 3,
    SPIRIT_COUNT                    = 4,
    SPIRIT_NONE                     = SPIRIT_COUNT
};

struct FengSpirit
{
    uint32 Statue;
    uint32 Look;
    uint32 Strike;
    uint8 Talk;
    int32 MainHand;
    int32 OffHand;
    Position Place;
};

std::array<FengSpirit, SPIRIT_COUNT> const Spirits =
{{
    { DATA_FIST_STATUE, SPELL_SPIRIT_OF_THE_FIST, SPELL_LIGHTNING_LASH, TALK_SPIRIT_FIST, ITEM_FIST, ITEM_FIST,
        { 4063.26f, 1320.50f, 466.30f, 5.5014f } },
    { DATA_SPEAR_STATUE, SPELL_SPIRIT_OF_THE_SPEAR, SPELL_FLAMING_SPEAR, TALK_SPIRIT_SPEAR, ITEM_SPEAR, 0,
        { 4021.17f, 1320.50f, 466.30f, 3.9306f } },
    { DATA_STAFF_STATUE, SPELL_SPIRIT_OF_THE_STAFF, SPELL_ARCANE_SHOCK, TALK_SPIRIT_STAFF, ITEM_STAFF, 0,
        { 4021.17f, 1362.80f, 466.30f, 2.0378f } },
    { DATA_SHIELD_STATUE, SPELL_SPIRIT_OF_THE_SHIELD, SPELL_SHADOWBURN, TALK_SPIRIT_SHIELD, ITEM_AXE, ITEM_SHIELD,
        { 4063.26f, 1362.80f, 466.30f, 0.7772f } }
}};

// What the shroud can take, the best first: { on the holder, thrown back, pulses, plain strike }.
struct FengReversal
{
    uint32 Stolen;
    uint32 Thrown;
    uint8 Pulses;
    bool Plain;
};

std::array<FengReversal, 9> const Reversals =
{{
    { SPELL_EPICENTER_EFFECT, SPELL_REVERSAL_EPICENTER,       8, false },
    { SPELL_ARCANE_VELOCITY,  SPELL_REVERSAL_VELOCITY,        8, false },   // leaves no aura: Feng's channel counts
    { SPELL_LIGHTNING_CHARGE, SPELL_REVERSAL_LIGHTNING_FISTS, 1, false },
    { SPELL_ARCANE_RESONANCE, SPELL_REVERSAL_RESONANCE,       1, false },
    { SPELL_WILDFIRE_SPARK,   SPELL_REVERSAL_INFUSION,        5, false },
    { SPELL_FLAMING_SPEAR,    SPELL_REVERSAL_FLAMING_SPEAR,   1, true  },
    { SPELL_SHADOWBURN,       SPELL_REVERSAL_SHADOWBURN,      1, true  },
    { SPELL_LIGHTNING_LASH,   SPELL_REVERSAL_LIGHTNING_LASH,  1, true  },
    { SPELL_ARCANE_SHOCK,     SPELL_REVERSAL_ARCANE_SHOCK,    1, true  }
}};

Position const FengCenter = { 4041.98f, 1341.86f, 466.388f, 3.14f };
float const FengRoomHalf = 37.0f;                   // from the centre to each wall
float const FengRoomRadius = 55.0f;
float const BarrierRadius = 7.0f;
uint32 const SecondsBeforeBots = 10;
uint32 const SecondsBetweenReversals = 20;
uint32 const SecondsBeforePlainReversal = 12;
Milliseconds const BarrierCooldown = 50s;
// Bots do not save it for the right moment: once for each Epicenter and each Arcane Velocity.
Milliseconds const BarrierCooldownBots = 24s;

Creature* GetFengInFight(Unit const* unit)
{
    if (unit->GetMapId() != MapMogushanVaults)
        return nullptr;

    InstanceScript* instance = unit->GetInstanceScript();
    Creature* feng = instance ? instance->GetCreature(DATA_FENG) : nullptr;
    return feng && feng->IsAlive() && feng->IsEngaged() ? feng : nullptr;
}
}

// 2360009 - Feng the Accursed
struct boss_feng : public BossAI
{
    boss_feng(Creature* creature) : BossAI(creature, DATA_FENG) { }

    void Reset() override
    {
        _Reset();
        _roomEvents.Reset();
        _usedSpirits.reset();
        _spirit = SPIRIT_NONE;
        _nextSpirit = SPIRIT_NONE;
        _onTheWay = false;
        _nextPercent = IsHeroic() ? 98 : 95;
        _shieldGuid.Clear();
        me->SetReactState(REACT_AGGRESSIVE);
        SetTauntable(true);
        TakeSpiritOff();
        SetEquipmentSlots(false, EQUIP_UNEQUIP, EQUIP_UNEQUIP, EQUIP_NO_CHANGE);
        ClearPlayers();
        if (instance)
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        if (!me->IsEngaged())
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DCPandaria::SayIfText(me, TALK_AGGRO);
        _unheld.fill(0);
        _shroudRest = 0;
        _shroudWaits = 0;
        _barrierReady = true;
        _roomEvents.ScheduleEvent(EVENT_CHECK_ROOM, 3s);
        _roomEvents.ScheduleEvent(EVENT_CRYSTALS, 1s);
        _roomEvents.ScheduleEvent(EVENT_BERSERK, IsHeroic() ? 10min : 9min);
    }

    void JustSummoned(Creature* summon) override
    {
        // None of them fights by itself, so they are not sent into combat.
        summons.Summon(summon);
        if (summon->GetEntry() == NPC_SIPHONING_SHIELD)
            _shieldGuid = summon->GetGUID();
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, TALK_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DCPandaria::SayIfText(me, TALK_DEATH);
        _JustDied();
        _roomEvents.Reset();
        ClearPlayers();
        SetStatues(SPIRIT_NONE);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        BossAI::DamageTaken(attacker, damage, type, school);

        if (_nextPercent && !_onTheWay && _nextSpirit == SPIRIT_NONE && me->IsEngaged()
            && me->HealthBelowPctDamaged(_nextPercent, damage))
            ChooseSpirit();
    }

    // Every strike of his weapon sets one of the sparks he has drawn free.
    void DamageDealt(Unit* /*victim*/, uint32& /*damage*/, DamageEffectType type, SpellSchoolMask /*school*/) override
    {
        if (type == DIRECT_DAMAGE && DCPandariaMSV::HasAuraFor(me, SPELL_WILDFIRE_INFUSION_STACK))
            _infusionDue = true;
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_SPARK_CAUGHT:
                me->AddAura(DCPandariaMSV::SpellFor(me, SPELL_WILDFIRE_INFUSION_STACK), me);
                break;
            case ACTION_SHIELD_BACK:
                _shieldGuid.Clear();
                if (_spirit == SPIRIT_SHIELD && me->IsEngaged())
                {
                    SetEquipmentSlots(false, ITEM_AXE, ITEM_SHIELD, EQUIP_NO_CHANGE);
                    events.RescheduleEvent(EVENT_SIPHONING_SHIELD, 30s);
                }
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && _onTheWay && pointId == PointOfSpirit(_nextSpirit))
            _arrived = true;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _roomEvents.Update(diff);
        while (uint32 eventId = _roomEvents.ExecuteEvent())
        {
            ExecuteRoomEvent(eventId);
            if (!me->IsEngaged())
                return;
        }

        if (_nextSpirit != SPIRIT_NONE)
        {
            if (!_onTheWay)
                GoToStatue();
            else if (_arrived)
                DrawSpirit();

            return;
        }

        if (_infusionDue)
            FreeSpark();

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

    // The times count on during a cast, so every one of them holds the length of its own cast as well.
    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_STRIKE:
                if (_spirit != SPIRIT_NONE)
                    DoCastVictim(Spirits[_spirit].Strike);

                events.Repeat(12500ms);
                break;
            case EVENT_SPIRIT_BOLTS:
                DoCastAOE(SPELL_SPIRIT_BOLT, true);
                events.Repeat(8s, 16s);
                break;
            case EVENT_LIGHTNING_FISTS:
                DoCastSelf(SPELL_LIGHTNING_FISTS);
                events.Repeat(16500ms);
                break;
            case EVENT_EPICENTER:
                DoCastSelf(SPELL_EPICENTER);
                _roomEvents.RescheduleEvent(EVENT_RAISE_BARRIER, 2500ms);
                events.Repeat(45s);
                break;
            case EVENT_WILDFIRE_SPARK:
                if (Unit* target = SelectFarTarget())
                    me->AddAura(DCPandariaMSV::SpellFor(me, SPELL_WILDFIRE_SPARK), target);

                events.Repeat(10s);
                break;
            case EVENT_DRAW_FLAME:
                DoCastSelf(SPELL_DRAW_FLAME);
                summons.DoForAllSummons([](WorldObject* summon)
                {
                    if (summon->GetEntry() == NPC_WILDFIRE_SPARK)
                        DCPandariaMSV::SendAction(summon->ToCreature(), ACTION_SPARK_DRAWN);
                });
                events.RescheduleEvent(EVENT_WILDFIRE_SPARK, 12500ms);
                events.Repeat(42s);
                break;
            case EVENT_ARCANE_VELOCITY:
                DoCastSelf(SPELL_ARCANE_VELOCITY);
                _roomEvents.RescheduleEvent(EVENT_RAISE_BARRIER, 1500ms);
                events.Repeat(26s);
                break;
            case EVENT_ARCANE_RESONANCE:
                if (Unit* target = SelectFarTarget())
                    me->AddAura(DCPandariaMSV::SpellFor(me, SPELL_ARCANE_RESONANCE), target);

                events.Repeat(15s);
                break;
            case EVENT_SIPHONING_SHIELD:
                ThrowShield();
                break;
            case EVENT_CHAINS_OF_SHADOW:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true))
                    DoCast(target, SPELL_CHAINS_OF_SHADOW, true);

                events.Repeat(30s, 40s);
                break;
            default:
                break;
        }
    }

private:
    static uint32 PointOfSpirit(uint8 spirit)
    {
        return 1 + spirit;
    }

    void ExecuteRoomEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_CHECK_ROOM:
                if (std::fabs(me->GetPositionX() - FengCenter.GetPositionX()) > FengRoomHalf
                    || std::fabs(me->GetPositionY() - FengCenter.GetPositionY()) > FengRoomHalf
                    || DCPandariaMSV::IsWipe(me->GetMap(), FengCenter, FengRoomRadius))
                {
                    EnterEvadeMode(EVADE_REASON_BOUNDARY);
                    return;
                }

                _roomEvents.Repeat(2s);
                break;
            case EVENT_CRYSTALS:
                CheckHolders();
                TryToSteal();
                _roomEvents.Repeat(1s);
                break;
            case EVENT_RAISE_BARRIER:
                RaiseBarrier();
                break;
            case EVENT_STATUE_TIMEOUT:
                if (_onTheWay && !_arrived)
                {
                    Position const& place = Spirits[_nextSpirit].Place;
                    me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                        place.GetOrientation());
                    _arrived = true;
                }
                break;
            case EVENT_BERSERK:
                DoCastSelf(SPELL_BERSERK, true);
                break;
            default:
                break;
        }
    }

    Unit* SelectFarTarget()
    {
        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true, false))
            return target;

        return SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true);
    }

    // The spirits

    void ChooseSpirit()
    {
        uint8 next = SPIRIT_NONE;
        if (IsHeroic())
        {
            float nearest = 0.0f;
            for (uint8 i = 0; i < SPIRIT_COUNT; ++i)
            {
                float const distance = me->GetExactDist2d(&Spirits[i].Place);
                if (!_usedSpirits.test(i) && (next == SPIRIT_NONE || distance < nearest))
                {
                    next = i;
                    nearest = distance;
                }
            }
        }
        else
            next = _spirit == SPIRIT_NONE ? uint8(SPIRIT_FIST) : _spirit + 1;

        if (next >= SPIRIT_COUNT)
        {
            _nextPercent = 0;
            return;
        }

        _nextSpirit = next;
        _usedSpirits.set(next);
        switch (_nextPercent)
        {
            case 98:
                _nextPercent = 75;
                break;
            case 95:
                _nextPercent = 66;
                break;
            case 75:
                _nextPercent = 50;
                break;
            case 66:
                _nextPercent = 33;
                break;
            case 50:
                _nextPercent = 25;
                break;
            default:
                _nextPercent = 0;
                break;
        }
    }

    void GoToStatue()
    {
        _onTheWay = true;
        _arrived = false;
        events.Reset();
        _roomEvents.CancelEvent(EVENT_RAISE_BARRIER);
        _roomEvents.RescheduleEvent(EVENT_STATUE_TIMEOUT, 12s);
        me->InterruptNonMeleeSpells(true);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        SetTauntable(false);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(PointOfSpirit(_nextSpirit), Spirits[_nextSpirit].Place);
    }

    void DrawSpirit()
    {
        _spirit = _nextSpirit;
        _nextSpirit = SPIRIT_NONE;
        _onTheWay = false;
        _arrived = false;
        _roomEvents.CancelEvent(EVENT_STATUE_TIMEOUT);

        // What the last spirit has left behind goes with it.
        summons.DespawnAll();
        _shieldGuid.Clear();
        TakeSpiritOff();
        SetStatues(_spirit);

        FengSpirit const& spirit = Spirits[_spirit];
        me->AddAura(spirit.Look, me);
        SetEquipmentSlots(false, spirit.MainHand, spirit.OffHand, EQUIP_NO_CHANGE);
        DCPandaria::SayIfText(me, spirit.Talk);
        if (IsHeroic())
            DoCastSelf(SPELL_STRENGTH_OF_SPIRIT, true);

        events.ScheduleEvent(EVENT_SPIRIT_BOLTS, 15s);
        events.ScheduleEvent(EVENT_STRIKE, 15s);
        switch (_spirit)
        {
            case SPIRIT_FIST:
                events.ScheduleEvent(EVENT_LIGHTNING_FISTS, 15s);
                events.ScheduleEvent(EVENT_EPICENTER, 35s);
                break;
            case SPIRIT_SPEAR:
                events.ScheduleEvent(EVENT_WILDFIRE_SPARK, 10s);
                events.ScheduleEvent(EVENT_DRAW_FLAME, 36s);
                break;
            case SPIRIT_STAFF:
                events.ScheduleEvent(EVENT_ARCANE_RESONANCE, 14s, 15s);
                events.ScheduleEvent(EVENT_ARCANE_VELOCITY, 17s, 18s);
                break;
            case SPIRIT_SHIELD:
                events.ScheduleEvent(EVENT_SIPHONING_SHIELD, 5s);
                events.ScheduleEvent(EVENT_CHAINS_OF_SHADOW, 45s);
                break;
            default:
                break;
        }

        SetTauntable(true);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void TakeSpiritOff()
    {
        for (FengSpirit const& spirit : Spirits)
            me->RemoveAurasDueToSpell(spirit.Look);

        DCPandariaMSV::RemoveAuraFor(me, SPELL_WILDFIRE_INFUSION_STACK);
        _infusionDue = false;
        if (_spirit == SPIRIT_NONE)
            SetStatues(SPIRIT_NONE);
    }

    // The statue of the spirit he carries is awake, the others stand still.
    void SetStatues(uint8 awake)
    {
        if (!instance)
            return;

        for (uint8 i = 0; i < SPIRIT_COUNT; ++i)
            if (GameObject* statue = instance->GetGameObject(Spirits[i].Statue))
                statue->SetGoState(i == awake ? GO_STATE_ACTIVE : GO_STATE_READY);
    }

    void SetTauntable(bool tauntable)
    {
        if (_tauntable == tauntable)
            return;

        _tauntable = tauntable;
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, !tauntable);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, !tauntable);
    }

    void FreeSpark()
    {
        _infusionDue = false;
        if (Aura* sparks = DCPandariaMSV::GetAuraFor(me, SPELL_WILDFIRE_INFUSION_STACK))
        {
            sparks->ModStackAmount(-1);
            DoCastAOE(SPELL_WILDFIRE_INFUSION, true);
        }
    }

    void ThrowShield()
    {
        SetEquipmentSlots(false, ITEM_AXE, EQUIP_UNEQUIP, EQUIP_NO_CHANGE);
        Position const place = DCPandariaMSV::PointFrom(FengCenter, frand(5.0f, 28.0f),
            frand(0.0f, 2.0f * float(M_PI)));
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), 466.31f, SPELL_SIPHONING_SHIELD, true);
        // The shield reports back when it is done; this is for the case that it never appeared.
        events.RescheduleEvent(EVENT_SIPHONING_SHIELD, 80s);
    }

    // The crystals

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_BARRIER_MARK, SPELL_BARRIER_EFFECT, SPELL_SHROUD_MARK, SPELL_WILDFIRE_SPARK,
            SPELL_ARCANE_RESONANCE })
            DCPandariaMSV::RemoveAuraFromPlayers(me, spellId);
    }

    Player* GetHolder(uint32 mark) const
    {
        for (Player* player : DCPandariaMSV::GetFighters(me->GetMap(), FengCenter, FengRoomRadius))
            if (player->HasAura(mark))
                return player;

        return nullptr;
    }

    void CheckHolders()
    {
        static std::array<std::pair<uint32, uint32>, 2> const crystals =
        {{
            { DATA_NULLIFICATION_BARRIER, SPELL_BARRIER_MARK },
            { DATA_SHROUD_OF_REVERSAL,    SPELL_SHROUD_MARK  }
        }};

        for (std::size_t i = 0; i < crystals.size(); ++i)
        {
            if (GetHolder(crystals[i].second))
            {
                _unheld[i] = 0;
                continue;
            }

            if (GameObject* crystal = instance->GetGameObject(crystals[i].first))
                crystal->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE);

            if (++_unheld[i] >= SecondsBeforeBots)
                GiveToBot(crystals[i].second);
        }
    }

    // The shroud suits a tank, the barrier somebody who stands with the others.
    void GiveToBot(uint32 mark)
    {
        Player* chosen = nullptr;
        for (Player* player : DCPandariaMSV::GetFighters(me->GetMap(), FengCenter, FengRoomRadius))
        {
            if (!DCPandariaMSV::IsBot(player) || player->HasAura(SPELL_BARRIER_MARK)
                || player->HasAura(SPELL_SHROUD_MARK))
                continue;

            chosen = player;
            if (player->HasTankSpec() == (mark == SPELL_SHROUD_MARK))
                break;
        }

        if (chosen)
            me->AddAura(mark, chosen);
    }

    void RaiseBarrier()
    {
        Player* holder = _barrierReady ? GetHolder(SPELL_BARRIER_MARK) : nullptr;
        if (!holder)
            return;

        Creature* barrier = holder->SummonTrigger(holder->GetPositionX(), holder->GetPositionY(),
            holder->GetPositionZ(), 0.0f, 6 * IN_MILLISECONDS, false);
        if (!barrier)
            return;

        _barrierReady = false;
        me->m_Events.AddEventAtOffset([this]
        {
            _barrierReady = true;
        }, DCPandariaMSV::HasHuman(me->GetMap(), FengCenter, FengRoomRadius) ? BarrierCooldown : BarrierCooldownBots);

        // The dome reaches 4.5 yards on a body of size one.
        barrier->SetObjectScale(BarrierRadius / 4.2f);
        barrier->CastSpell(barrier, SPELL_BARRIER_VISUAL, true);
        DCPandariaMSV::Pulse(barrier, 250ms, [](Unit* self)
        {
            for (Player* player : DCPandariaMSV::GetFighters(self->GetMap(), *self, FengRoomRadius))
                if (DCPandariaMSV::IsBot(player) || player->IsWithinDist2d(self, BarrierRadius))
                    DCPandariaMSV::HoldAura(self, player, SPELL_BARRIER_EFFECT, 1s);

            return true;
        });
    }

    void TryToSteal()
    {
        if (_shroudRest)
        {
            --_shroudRest;
            return;
        }

        Player* holder = GetHolder(SPELL_SHROUD_MARK);
        if (!holder)
            return;

        ++_shroudWaits;
        Spell const* channel = me->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
        for (FengReversal const& reversal : Reversals)
        {
            if (reversal.Plain && _shroudWaits < SecondsBeforePlainReversal)
                continue;

            if (reversal.Stolen == SPELL_ARCANE_VELOCITY)
            {
                if (!channel || channel->GetSpellInfo()->Id != SPELL_ARCANE_VELOCITY)
                    continue;
            }
            else if (!DCPandariaMSV::HasAuraFor(holder, reversal.Stolen))
                continue;

            DCPandariaMSV::RemoveAuraFor(holder, reversal.Stolen);
            _shroudWaits = 0;
            _shroudRest = SecondsBetweenReversals;
            ThrowBack(holder, reversal.Thrown, reversal.Pulses);
            return;
        }
    }

    // Runs on the holder, who may die, leave or go to another map meanwhile.
    static void ThrowBack(Player* holder, uint32 spellId, uint8 pulses)
    {
        holder->m_Events.AddEventAtOffset([holder, spellId, pulses]
        {
            uint8 left = pulses;
            DCPandariaMSV::Pulse(holder, 1s, [spellId, left](Unit* self) mutable
            {
                Creature* feng = GetFengInFight(self);
                if (!feng || !self->IsAlive())
                    return false;

                self->CastSpell(feng, spellId, true);
                return --left > 0;
            });
        }, 1s);
    }

    EventMap _roomEvents;
    std::bitset<SPIRIT_COUNT> _usedSpirits;
    std::array<uint32, 2> _unheld = { };
    ObjectGuid _shieldGuid;
    uint32 _shroudRest = 0;
    uint32 _shroudWaits = 0;
    uint32 _nextPercent = 0;
    uint8 _spirit = SPIRIT_NONE;
    uint8 _nextSpirit = SPIRIT_NONE;
    bool _onTheWay = false;
    bool _arrived = false;
    bool _tauntable = true;
    bool _infusionDue = false;
    bool _barrierReady = true;
};

// 60241 - Lightning Fist: runs straight on and strikes down whoever is in its way
struct npc_lightning_fist : public ScriptedAI
{
    npc_lightning_fist(Creature* creature) : ScriptedAI(creature)
    {
        DCPandariaMSV::MakeProp(me);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (Unit* unit = summoner->ToUnit())
            me->SetFaction(unit->GetFaction());

        me->GetMotionMaster()->MovePoint(1, DCPandariaMSV::PointFrom(*me, 100.0f, me->GetOrientation()),
            FORCED_MOVEMENT_NONE, 9.5f, false);
        _events.ScheduleEvent(EVENT_STRIKE, 250ms);
        // Heroic: the one Feng has thrown splits in three.
        if (me->GetMap()->IsHeroic() && summoner->GetEntry() == NPC_FENG)
            _events.ScheduleEvent(EVENT_LIGHTNING_FISTS, 200ms);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == 1)
            me->DespawnOrUnsummon(1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == EVENT_LIGHTNING_FISTS)
            {
                Creature* feng = GetFengInFight(me);
                for (float angle : { -float(M_PI) / 4.0f, float(M_PI) / 4.0f })
                    if (feng)
                        if (Creature* fist = me->SummonCreature(NPC_LIGHTNING_FIST, me->GetPositionX(),
                            me->GetPositionY(), me->GetPositionZ(),
                            Position::NormalizeOrientation(me->GetOrientation() + angle), TEMPSUMMON_TIMED_DESPAWN,
                            15 * IN_MILLISECONDS))
                            feng->AI()->JustSummoned(fist);
            }
            else if (eventId == EVENT_STRIKE)
            {
                for (Player* player : DCPandariaMSV::GetFighters(me->GetMap(), *me, 4.0f))
                    if (_struck.insert(player->GetGUID()).second)
                        DoCast(player, SPELL_LIGHTNING_CHARGE, true);

                _events.Repeat(250ms);
            }
        }
    }

private:
    EventMap _events;
    GuidSet _struck;
};

// 60438 - Wildfire Spark: a burning patch until Feng draws it in
struct npc_wild_spark : public ScriptedAI
{
    npc_wild_spark(Creature* creature) : ScriptedAI(creature)
    {
        DCPandariaMSV::MakeProp(me);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (Unit* unit = summoner->ToUnit())
            me->SetFaction(unit->GetFaction());

        DoCastSelf(SPELL_FLAME_PATCH, true);
        DoCastSelf(SPELL_WILDFIRE, true);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_SPARK_DRAWN)
            return;

        if (Creature* feng = GetFengInFight(me))
            me->GetMotionMaster()->MovePoint(POINT_CAUGHT, *feng, FORCED_MOVEMENT_NONE, 7.5f, false);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != POINT_MOTION_TYPE || pointId != POINT_CAUGHT)
            return;

        DCPandariaMSV::SendAction(GetFengInFight(me), ACTION_SPARK_CAUGHT);
        me->DespawnOrUnsummon(500ms);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 60627 - Siphoning Shield: tears souls out of the players and heals Feng with every one that reaches it
struct npc_siphon_shield : public ScriptedAI
{
    npc_siphon_shield(Creature* creature) : ScriptedAI(creature), _souls(creature)
    {
        DCPandariaMSV::MakeProp(me);
        me->SetCombatMovement(false);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_SHIELD_VISUAL, true);
        me->m_Events.AddEventAtOffset([this]
        {
            TearSouls();
        }, 2s);
        DCPandariaMSV::Pulse(me, 1s, [this, seconds = 0u](Unit* /*self*/) mutable
        {
            // Souls live 45 seconds at most, so this ends.
            if (++seconds <= 3 || _souls.IsAnyCreatureAlive())
                return true;

            DCPandariaMSV::SendAction(GetFengInFight(me), ACTION_SHIELD_BACK);
            me->DespawnOrUnsummon(500ms);
            return false;
        });
    }

    void JustSummoned(Creature* summon) override
    {
        _souls.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _souls.Despawn(summon);
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    void TearSouls()
    {
        if (!GetFengInFight(me))
            return;

        std::vector<Player*> players = DCPandariaMSV::GetFighters(me->GetMap(), FengCenter, FengRoomRadius);
        std::size_t const count = me->GetMap()->Is25ManRaid() ? 10 : 5;
        if (players.size() > count)
            Acore::Containers::RandomResize(players, count);

        for (Player* player : players)
            if (Creature* soul = me->SummonCreature(NPC_SOUL_FRAGMENT, *player, TEMPSUMMON_TIMED_DESPAWN,
                45 * IN_MILLISECONDS))
                player->CastSpell(soul, SPELL_CLONE_ME, true);
    }

    SummonList _souls;
};

// 60781 - Soul Fragment: walks to the shield
struct npc_soul_fragment : public ScriptedAI
{
    npc_soul_fragment(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _shieldGuid = summoner->GetGUID();
        if (Creature* feng = GetFengInFight(me))
            me->SetFaction(feng->GetFaction());

        me->SetSpeed(MOVE_RUN, 0.25f);
        DoCastSelf(SPELL_STOLEN_SOUL_VISUAL, true);
        if (Unit* shield = summoner->ToUnit())
            shield->CastSpell(me, SPELL_SOUL_BEAM, true);

        DCPandariaMSV::Pulse(me, 1s, [this, seconds = 0u](Unit* /*self*/) mutable
        {
            return ++seconds < 2 || WalkToShield();
        });
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    bool WalkToShield()
    {
        if (!me->IsAlive())
            return false;

        Creature* shield = ObjectAccessor::GetCreature(*me, _shieldGuid);
        Creature* feng = GetFengInFight(me);
        if (!shield || !feng)
        {
            me->DespawnOrUnsummon(1ms);
            return false;
        }

        if (me->IsWithinDist2d(shield, 2.0f))
        {
            feng->ModifyHealth(int32(feng->CountPctFromMaxHealth(me->GetMap()->Is25ManRaid() ? 5 : 10)));
            me->DespawnOrUnsummon(1ms);
            return false;
        }

        // Again after a stun, a root or a push.
        if (!me->isMoving() && !me->HasUnitState(UNIT_STATE_NOT_MOVE))
            me->GetMotionMaster()->MovePoint(1, *shield);

        return true;
    }

    ObjectGuid _shieldGuid;
};

// 211626 - Nullification Barrier, 211628 - Shroud of Reversal: whoever takes one carries its mark for the fight
struct FengCrystalAI : public GameObjectAI
{
    FengCrystalAI(GameObject* go, uint32 mark) : GameObjectAI(go), _mark(mark) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        if (reportUse)
            return false;

        InstanceScript* instance = me->GetInstanceScript();
        if (!instance || instance->GetBossState(DATA_FENG) != IN_PROGRESS || !player->IsAlive()
            || player->HasAura(SPELL_BARRIER_MARK) || player->HasAura(SPELL_SHROUD_MARK))
            return true;

        // From a playerbot that kept it so far.
        DCPandariaMSV::RemoveAuraFromPlayers(player, _mark);
        player->AddAura(_mark, player);
        me->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
        return true;
    }

private:
    uint32 _mark;
};

struct go_cancel : public FengCrystalAI
{
    go_cancel(GameObject* go) : FengCrystalAI(go, SPELL_BARRIER_MARK) { }
};

struct go_inversion : public FengCrystalAI
{
    go_inversion(GameObject* go) : FengCrystalAI(go, SPELL_SHROUD_MARK) { }
};

// 116040 - Epicenter: less with every yard, nothing beyond sixty
class spell_mogu_epicenter : public SpellScript
{
    PrepareSpellScript(spell_mogu_epicenter);

    void ScaleDamage()
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (caster && target)
            SetHitDamage(int32(GetHitDamage() * std::max(0.0f, 1.0f - caster->GetExactDist2d(target) / 60.0f)));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_mogu_epicenter::ScaleDamage);
    }
};

// 116365 - Arcane Velocity: 4.7 % more with every yard
class spell_mogu_arcane_velocity : public SpellScript
{
    PrepareSpellScript(spell_mogu_arcane_velocity);

    void ScaleDamage()
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (caster && target)
            SetHitDamage(int32(GetHitDamage() * (1.0f + 0.047f * std::min(60.0f, caster->GetExactDist2d(target)))));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_mogu_arcane_velocity::ScaleDamage);
    }
};

// 116417 - Arcane Resonance: hurts everybody within six yards of the marked player, for each of them once more
class spell_mogu_arcane_resonance : public AuraScript
{
    PrepareAuraScript(spell_mogu_arcane_resonance);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();

        Unit* target = GetTarget();
        Creature* feng = GetFengInFight(target);
        if (!feng)
            return;

        std::vector<Player*> const players = DCPandariaMSV::GetFighters(target->GetMap(), *target, 6.0f);
        for (Player* player : players)
            DCPandariaMSV::StrikeWith(feng, player, SPELL_ARCANE_RESONANCE_DAMAGE, float(players.size()));
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_mogu_arcane_resonance::HandlePeriodic, EFFECT_1,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 116784 - Wildfire Spark: bursts into four burning patches around the target
class spell_feng_wildfire_spark : public AuraScript
{
    PrepareAuraScript(spell_feng_wildfire_spark);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();

        Unit* target = GetTarget();
        Creature* feng = GetFengInFight(target);
        if (!feng)
            return;

        for (uint8 i = 0; i < 4; ++i)
            feng->SummonCreature(NPC_WILDFIRE_SPARK, target->GetPositionX() + frand(-3.0f, 3.0f),
                target->GetPositionY() + frand(-3.0f, 3.0f), target->GetPositionZ(), 0.0f, TEMPSUMMON_TIMED_DESPAWN,
                2 * MINUTE * IN_MILLISECONDS);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_feng_wildfire_spark::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 118530 - Spirit Bolt: three players, eight in heroic mode
class spell_feng_spirit_bolts : public SpellScript
{
    PrepareSpellScript(spell_feng_spirit_bolts);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            return !target->IsPlayer();
        });

        std::size_t const count = GetCaster()->GetMap()->IsHeroic() ? 8 : 3;
        if (targets.size() > count)
            Acore::Containers::RandomResize(targets, count);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_feng_spirit_bolts::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

void AddSC_boss_feng_dc()
{
    RegisterMSVCreatureAI(boss_feng);
    RegisterMSVCreatureAI(npc_lightning_fist);
    RegisterMSVCreatureAI(npc_wild_spark);
    RegisterMSVCreatureAI(npc_siphon_shield);
    RegisterMSVCreatureAI(npc_soul_fragment);
    RegisterMSVGameObjectAI(go_inversion);
    RegisterMSVGameObjectAI(go_cancel);
    RegisterSpellScript(spell_mogu_epicenter);
    RegisterSpellScript(spell_mogu_arcane_velocity);
    RegisterSpellScript(spell_mogu_arcane_resonance);
    RegisterSpellScript(spell_feng_wildfire_spark);
    RegisterSpellScript(spell_feng_spirit_bolts);
}
