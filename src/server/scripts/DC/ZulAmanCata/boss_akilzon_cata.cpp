/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Akil'zon, the eagle: storm with one safe place, eagles, and in heroic a kidnapper who takes a player away.
// The course of the fight and its times come from TrinityCore's CataTC branch (GPL version 2 or later), written anew
// here.

#include "CreatureScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "Weather.h"
#include "zulaman_cata.h"

namespace ZulAmanCata::Akilzon
{
enum Texts
{
    SAY_AGGRO           = 0,
    SAY_EAGLES          = 1,
    EMOTE_STORM         = 2,
    SAY_SLAY            = 3,
    SAY_DEATH           = 4
};

enum Events
{
    // Akil'zon
    EVENT_STATIC_DISRUPTION = 1,
    EVENT_CALL_LIGHTNING,
    EVENT_GUST_OF_WIND,
    EVENT_ELECTRICAL_STORM,
    EVENT_RAIN_BEGINS,
    EVENT_RAIN_ENDS,
    EVENT_EAGLES,
    EVENT_BERSERK,

    // Soaring Eagle
    EVENT_SCREECH,
    EVENT_SWOOP,
    EVENT_FLY,
    EVENT_LEAVE,

    // Amani Kidnapper
    EVENT_GRAB,
    EVENT_CIRCLE,
    EVENT_LET_GO
};

constexpr uint32 SOUND_EAGLE_SCREECH    = 12196;
constexpr uint32 MAX_EAGLES             = 8;
constexpr Milliseconds EAGLE_PATIENCE   = 20s;
constexpr float  KIDNAPPER_HEIGHT       = 77.0f;    // low enough for swords
constexpr float  KIDNAPPER_START_HEIGHT = 30.0f;

Position const eaglePerches[MAX_EAGLES] =
{
    { 355.0323f,  1411.0f,   91.6518f, 5.856f },
    { 356.8288f,  1422.785f, 91.7157f, 1.518f },
    { 368.7743f,  1377.933f, 91.7831f, 0.426f },
    { 361.3212f,  1380.682f, 91.7620f, 3.037f },
    { 396.1938f,  1398.954f, 91.5307f, 4.310f },
    { 395.2363f,  1391.221f, 91.7843f, 3.787f },
    { 386.3385f,  1430.294f, 92.5166f, 3.174f },
    { 379.3440f,  1434.552f, 91.6403f, 0.960f }
};

Position const kidnapperCircle[] =
{
    { 360.252f, 1422.922f, KIDNAPPER_HEIGHT },
    { 373.984f, 1431.182f, KIDNAPPER_HEIGHT },
    { 395.030f, 1425.840f, KIDNAPPER_HEIGHT },
    { 399.205f, 1398.422f, KIDNAPPER_HEIGHT },
    { 390.606f, 1390.115f, KIDNAPPER_HEIGHT },
    { 372.627f, 1383.906f, KIDNAPPER_HEIGHT },
    { 354.837f, 1397.519f, KIDNAPPER_HEIGHT },
    { 353.410f, 1414.561f, KIDNAPPER_HEIGHT }
};

struct boss_akilzon_za826 : public ZaBossAI
{
    boss_akilzon_za826(Creature* creature) : ZaBossAI(creature, DATA_ZA_AKILZON, SAY_SLAY, SAY_DEATH) { }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_STATIC_DISRUPTION, 6s);
        events.ScheduleEvent(EVENT_CALL_LIGHTNING, 7s);
        events.ScheduleEvent(EVENT_GUST_OF_WIND, 9500ms);
        events.ScheduleEvent(EVENT_EAGLES, 11s);
        events.ScheduleEvent(EVENT_RAIN_BEGINS, 41s);
        events.ScheduleEvent(EVENT_ELECTRICAL_STORM, 49s);
        events.ScheduleEvent(EVENT_BERSERK, 10min);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        SetRain(false);
        ZaBossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* killer) override
    {
        SetRain(false);
        ZaBossAI::JustDied(killer);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_STATIC_DISRUPTION:
                if (Unit* target = SelectNonTank())
                    DoCast(target, SPELL_ZA_STATIC_DISRUPTION);
                events.Repeat(12s);
                break;
            case EVENT_CALL_LIGHTNING:
                DoCastVictim(SPELL_ZA_CALL_LIGHTNING);
                events.Repeat(7s, 9s);
                break;
            case EVENT_GUST_OF_WIND:
                CastGust();
                events.Repeat(24s);
                break;
            case EVENT_ELECTRICAL_STORM:
                if (Unit* target = SelectNonTank())
                {
                    Talk(EMOTE_STORM, target);
                    DoCast(target, SPELL_ZA_ELECTRICAL_STORM);
                }

                // Nothing else happens until everybody has left the eye of the storm again
                events.RescheduleEvent(EVENT_STATIC_DISRUPTION, 14500ms);
                events.RescheduleEvent(EVENT_GUST_OF_WIND, 17s);
                events.RescheduleEvent(EVENT_CALL_LIGHTNING, 18s);
                events.RescheduleEvent(EVENT_RAIN_ENDS, 8s);
                events.RescheduleEvent(EVENT_EAGLES, 19s);
                events.RescheduleEvent(EVENT_RAIN_BEGINS, 41s);
                events.Repeat(49s);
                break;
            case EVENT_RAIN_BEGINS:
                SetRain(true);
                break;
            case EVENT_RAIN_ENDS:
                SetRain(false);
                break;
            case EVENT_EAGLES:
                CallEagles();
                break;
            case EVENT_BERSERK:
                DoCastSelf(SPELL_ZA_BERSERK, true);
                break;
            default:
                break;
        }
    }

private:
    void SetRain(bool on)
    {
        me->GetMap()->SetZoneWeather(ZONE_ZA_CATA, on ? WEATHER_STATE_MEDIUM_RAIN : WEATHER_STATE_FINE,
            on ? 0.75f : 0.0f);
    }

    // Normal: the gust throws somebody away. Heroic: it holds them until the kidnapper is there.
    void CastGust()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, [this](Unit const* unit)
        {
            return unit->IsPlayer() && unit != me->GetVictim() && !unit->GetVehicle() && unit->IsWithinDist(me, 80.0f);
        });
        if (!target)
            return;

        if (!IsHeroic())
        {
            DoCast(target, SPELL_ZA_GUST_OF_WIND);
            return;
        }

        // Never two at once: a five-man group cannot spare two
        if (summons.HasEntry(NPC_ZA_AMANI_KIDNAPPER))
            return;

        DoCast(target, SPELL_ZA_GUST_OF_WIND_HEROIC);
        Position pos = target->GetPosition();
        pos.m_positionZ += KIDNAPPER_START_HEIGHT;
        if (Creature* bird = me->SummonCreature(NPC_ZA_AMANI_KIDNAPPER, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 6000))
            bird->AI()->SetGUID(target->GetGUID());
    }

    // The ones that still fly stay: there are never more than eight
    void CallEagles()
    {
        uint32 flying = 0;
        for (ObjectGuid const& guid : summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->GetEntry() == NPC_ZA_SOARING_EAGLE && summon->IsAlive())
                    ++flying;

        if (flying >= MAX_EAGLES)
            return;

        Talk(SAY_EAGLES);
        for (uint32 i = flying; i < MAX_EAGLES; ++i)
            me->SummonCreature(NPC_ZA_SOARING_EAGLE, eaglePerches[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 4000);
    }
};

// 7424858 - Soaring Eagle. They fly too high for swords, so one that nobody has struck for a while leaves: a group
// without a ranged player has a hard time after each call, but not for the rest of the fight.
struct npc_akilzon_eagle_za826 : public ScriptedAI
{
    npc_akilzon_eagle_za826(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoZoneInCombat();
        events.ScheduleEvent(EVENT_FLY, 100ms);
        events.ScheduleEvent(EVENT_SCREECH, 3s, 6s);
        events.ScheduleEvent(EVENT_SWOOP, 3s, 6s);
        events.ScheduleEvent(EVENT_LEAVE, EAGLE_PATIENCE);
    }

    // Akil'zon sends them away
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damageType, SpellSchoolMask schoolMask) override
    {
        ScriptedAI::DamageTaken(attacker, damage, damageType, schoolMask);
        if (!_leaving)
            events.RescheduleEvent(EVENT_LEAVE, EAGLE_PATIENCE);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SCREECH:
                    me->PlayDirectSound(SOUND_EAGLE_SCREECH);
                    events.Repeat(4s, 10s);
                    break;
                case EVENT_SWOOP:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                        if (!target->GetVehicle())
                            DoCast(target, SPELL_ZA_EAGLE_SWOOP);
                    events.RescheduleEvent(EVENT_FLY, 2s);
                    events.Repeat(5s, 6s);
                    break;
                case EVENT_FLY:
                {
                    Position pos = eaglePerches[urand(0, MAX_EAGLES - 1)];
                    pos.m_positionX += frand(-7.0f, 7.0f);
                    pos.m_positionY += frand(-7.0f, 7.0f);
                    pos.m_positionZ += frand(-3.0f, 1.0f);
                    me->GetMotionMaster()->MovePoint(0, pos, FORCED_MOVEMENT_RUN, 0.0f, false);
                    events.Repeat(3s, 4s);
                    break;
                }
                case EVENT_LEAVE:
                {
                    _leaving = true;
                    events.Reset();
                    Position pos = me->GetPosition();
                    pos.m_positionZ += 40.0f;
                    me->GetMotionMaster()->MovePoint(0, pos, FORCED_MOVEMENT_RUN, 0.0f, false);
                    me->DespawnOrUnsummon(3s);
                    break;
                }
                default:
                    break;
            }
        }
    }

private:
    bool _leaving = false;
};

// 7452638 - Amani Kidnapper (heroic). He lets go by himself, so a group that cannot reach him loses health, not the
// fight.
struct npc_akilzon_kidnapper_za826 : public ScriptedAI
{
    npc_akilzon_kidnapper_za826(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _preyGUID = guid;
        DoZoneInCombat();
        events.ScheduleEvent(EVENT_GRAB, 1s);
        events.ScheduleEvent(EVENT_LET_GO, 20s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damageType, SpellSchoolMask schoolMask) override
    {
        ScriptedAI::DamageTaken(attacker, damage, damageType, schoolMask);

        // Set the prey down before the seat goes away with the corpse
        if (damage >= me->GetHealth())
            DropPrey();
    }

    void JustDied(Unit* /*killer*/) override
    {
        events.Reset();
        DropPrey();
    }

    void PassengerBoarded(Unit* /*passenger*/, int8 /*seatId*/, bool apply) override
    {
        if (!apply)
            return;

        events.CancelEvent(EVENT_GRAB);
        events.RescheduleEvent(EVENT_CIRCLE, 100ms);
        events.RescheduleEvent(EVENT_LET_GO, 15s);

        // Begin at the nearest place of the circle
        for (uint8 i = 1; i < std::size(kidnapperCircle); ++i)
            if (me->GetExactDist2d(kidnapperCircle[i]) < me->GetExactDist2d(kidnapperCircle[_place]))
                _place = i;
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != EVENT_CIRCLE)
            return;

        _place = (_place + 1) % std::size(kidnapperCircle);
        events.RescheduleEvent(EVENT_CIRCLE, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_GRAB:
                {
                    Player* prey = ObjectAccessor::GetPlayer(*me, _preyGUID);
                    if (!prey || !prey->IsAlive() || (prey->GetVehicle() && prey->GetVehicleBase() != me))
                    {
                        FlyAway();
                        break;
                    }

                    if (prey->GetVehicleBase() == me)
                        break;

                    if (me->GetExactDist(prey) > 6.0f)
                        me->GetMotionMaster()->MovePoint(EVENT_GRAB, prey->GetPositionX(), prey->GetPositionY(),
                            prey->GetPositionZ() + 3.0f, FORCED_MOVEMENT_RUN, 25.0f, 0.0f, false);
                    else
                        prey->CastSpell(me, SPELL_ZA_PLUCKED, true);

                    // Without a seat nothing holds, and he tries until his time is over
                    events.Repeat(500ms);
                    break;
                }
                case EVENT_CIRCLE:
                    me->GetMotionMaster()->MovePoint(EVENT_CIRCLE, kidnapperCircle[_place], FORCED_MOVEMENT_RUN, 9.0f,
                        false);
                    break;
                case EVENT_LET_GO:
                    DropPrey();
                    FlyAway();
                    break;
                default:
                    break;
            }
        }
    }

private:
    void DropPrey()
    {
        if (Player* prey = ObjectAccessor::GetPlayer(*me, _preyGUID))
        {
            if (prey->GetVehicleBase() == me)
                prey->ExitVehicle();
            prey->RemoveAurasDueToSpell(SPELL_ZA_PLUCKED);
        }
    }

    void FlyAway()
    {
        events.Reset();
        me->GetMotionMaster()->MovePoint(0, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 40.0f,
            FORCED_MOVEMENT_RUN, 20.0f, 0.0f, false);
        me->DespawnOrUnsummon(2s);
    }

    ObjectGuid _preyGUID;
    uint8 _place = 0;
};

// 483648 - Electrical Storm: the one who is struck stands in the only safe place
class spell_akilzon_storm_za826 : public AuraScript
{
    PrepareAuraScript(spell_akilzon_storm_za826);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ZA_ELECTRICAL_STORM_EYE });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->CastSpell(GetTarget(), SPELL_ZA_ELECTRICAL_STORM_EYE, true);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveDynObject(SPELL_ZA_ELECTRICAL_STORM_EYE);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_akilzon_storm_za826::HandleApply, EFFECT_1,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_akilzon_storm_za826::HandleRemove, EFFECT_1,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 483657, 97300 - Electrical Storm: the damage
class spell_akilzon_storm_damage_za826 : public SpellScript
{
    PrepareSpellScript(spell_akilzon_storm_damage_za826);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            Unit* unit = target->ToUnit();
            return !unit || unit->HasAura(SPELL_ZA_ELECTRICAL_STORM_EYE);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_akilzon_storm_damage_za826::FilterTargets,
            EFFECT_ALL, TARGET_UNIT_SRC_AREA_ALLY);
    }
};

// 483658 - Electrical Overload Graphic Pulse: the arcs around the storm
class spell_akilzon_storm_pulse_za826 : public SpellScript
{
    PrepareSpellScript(spell_akilzon_storm_pulse_za826);

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        for (uint32 const arc : { SPELL_ZA_ELECTRICAL_ARC_1, SPELL_ZA_ELECTRICAL_ARC_2, SPELL_ZA_ELECTRICAL_ARC_3,
            SPELL_ZA_ELECTRICAL_ARC_4, SPELL_ZA_ELECTRICAL_ARC_5 })
            GetHitUnit()->CastSpell(GetHitUnit(), arc, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_akilzon_storm_pulse_za826::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};
}

void AddSC_boss_akilzon_za826()
{
    using namespace ZulAmanCata;
    using namespace ZulAmanCata::Akilzon;

    RegisterZulAmanCataCreatureAI(boss_akilzon_za826);
    RegisterZulAmanCataCreatureAI(npc_akilzon_eagle_za826);
    RegisterZulAmanCataCreatureAI(npc_akilzon_kidnapper_za826);
    RegisterSpellScript(spell_akilzon_storm_za826);
    RegisterSpellScript(spell_akilzon_storm_damage_za826);
    RegisterSpellScript(spell_akilzon_storm_pulse_za826);
}
