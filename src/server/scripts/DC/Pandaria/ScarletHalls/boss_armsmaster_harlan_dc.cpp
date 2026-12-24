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
 * Scarlet Halls (map 1001): Armsmaster Harlan in the armory.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/EasternKingdoms/ScarletHalls/boss_armsmaster_harlan.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_armsmaster_harlan             creature 58632
 *   npc_scarlet_defender               creature 58998 (the armoured one Harlan calls)
 *   spell_sch_blades_of_light          111394 (every second of the whirl)
 *   spell_sch_heavy_armor              113959
 *
 * The fight: Dragon's Reach cleaves in front of him, and every 20 to 25 seconds he calls two armoured defenders. Every
 * 25 seconds he leaps to the middle, winds up for six seconds and whirls through the whole armory with his Blades of
 * Light. Whoever he runs over is carried along and cut until the whirl ends. At 50 % he falls into a rage.
 *
 * DC deltas vs LoA:
 *   * The core seats the caught players itself (LoA cast the ride spell with a hand-kept seat number).
 *   * Playerbots are cut when he runs over them, but he does not carry them: they never step out of his way.
 *   * The end of a leap and of the whirl is asked for, with a time limit, instead of computed.
 *   * A defender whose armour breaks drops his weapons. LoA cast 113969, which turns him into creature 59300, and
 *     that one is not in this port.
 */

#include "MotionMaster.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "Vehicle.h"
#include "../pandaria_script_helpers.h"
#include "scarlet_halls_dc.h"
#include <vector>

namespace ScarletHalls::Harlan
{
enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_DEATH                       = 1,
    SAY_LEAP                        = 2,
    SAY_DRAGONS_REACH               = 3,
    SAY_CALL_FOR_HELP               = 4
};

enum Spells
{
    SPELL_DRAGONS_REACH             = 111217,
    SPELL_HEROIC_LEAP               = 111218,
    SPELL_BLADES_OF_LIGHT           = 111216,
    SPELL_BLADES_OF_LIGHT_DAMAGE    = 111215,
    SPELL_BLADES_OF_LIGHT_CAUGHT    = 112955,
    SPELL_BERSERKER_RAGE            = 111221,
    SPELL_HEAVY_ARMOR               = 113959
};

enum Items
{
    ITEM_DEFENDER_WEAPON            = 80069,
    ITEM_DEFENDER_SHIELD            = 49732
};

enum Points
{
    POINT_LEAP                      = 1
};

Position const LeapPos = { 1206.25f, 444.04f, 0.98f, 0.1f };
Position const DefenderPos = { 1188.38f, 447.03f, 11.17f, 0.07f };

std::vector<Position> const WhirlPath =
{
    { 1201.52f, 438.68f, 0.98f },
    { 1198.41f, 445.94f, 0.98f },
    { 1205.38f, 445.08f, 1.01f },
    { 1213.15f, 453.57f, 3.53f },
    { 1218.32f, 446.91f, 6.08f },
    { 1222.85f, 438.54f, 6.08f },
    { 1215.36f, 427.42f, 6.08f },
    { 1200.62f, 425.51f, 7.48f },
    { 1188.55f, 436.41f, 10.66f },
    { 1188.44f, 449.05f, 11.01f },
    { 1198.83f, 462.78f, 7.77f },
    { 1218.94f, 459.59f, 6.08f },
    { 1223.45f, 444.52f, 6.09f },
    { 1212.56f, 431.35f, 2.93f },
    { 1200.78f, 435.94f, 0.98f },
    { 1206.30f, 443.73f, 0.98f }
};

std::vector<Position> const DefenderPaths[2] =
{
    {
        { 1187.91f, 438.71f, 11.04f },
        { 1195.04f, 428.00f, 8.63f },
        { 1211.36f, 425.51f, 6.08f },
        { 1225.26f, 441.73f, 6.08f },
        { 1219.72f, 447.40f, 6.08f },
        { 1205.54f, 458.19f, 1.15f }
    },
    {
        { 1188.02f, 449.28f, 11.00f },
        { 1198.27f, 461.83f, 7.94f },
        { 1218.28f, 459.83f, 6.08f },
        { 1223.84f, 445.44f, 6.08f },
        { 1219.39f, 440.57f, 6.08f },
        { 1205.45f, 429.81f, 1.11f }
    }
};

// 58632 - Armsmaster Harlan
struct boss_armsmaster_harlan : public BossAI
{
    enum Events
    {
        EVENT_DRAGONS_REACH         = 1,
        EVENT_CALL_FOR_HELP,
        EVENT_LEAP,
        EVENT_LANDED,
        EVENT_WHIRL,
        EVENT_WHIRL_CHECK,
        EVENT_WHIRL_LIMIT
    };

    boss_armsmaster_harlan(Creature* creature) : BossAI(creature, DATA_HARLAN) { }

    void Reset() override
    {
        LetGo();
        _Reset();
        _raging = false;
        _leaping = false;
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        DCPandariaSCH::GatherBots(me->GetMap(), DefenderPos, 1177.0f, 1235.0f, 415.0f, 471.0f);
        Talk(SAY_AGGRO);
        ScheduleFight();
        events.ScheduleEvent(EVENT_CALL_FOR_HELP, 10s, 11s);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (!_raging && me->HealthBelowPctDamaged(50, damage))
        {
            _raging = true;
            DoCastSelf(SPELL_BERSERKER_RAGE, true);
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_LEAP && _leaping)
            events.RescheduleEvent(EVENT_LANDED, 1ms);
    }

    void JustSummoned(Creature* summon) override
    {
        BossAI::JustSummoned(summon);
        summon->SetHomePosition(LeapPos);
    }

    void JustDied(Unit* /*killer*/) override
    {
        LetGo();
        _JustDied();
        Talk(SAY_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_DRAGONS_REACH:
                    Talk(SAY_DRAGONS_REACH);
                    DoCastVictim(SPELL_DRAGONS_REACH);
                    events.Repeat(5s, 8s);
                    break;
                case EVENT_CALL_FOR_HELP:
                    Talk(SAY_CALL_FOR_HELP);
                    for (uint8 i = 0; i < 2; ++i)
                        if (Creature* defender = me->SummonCreature(NPC_SCARLET_DEFENDER, DefenderPos,
                            TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30 * IN_MILLISECONDS))
                            defender->AI()->DoAction(i);
                    events.Repeat(20s, 25s);
                    break;
                case EVENT_LEAP:
                    Talk(SAY_LEAP);
                    events.CancelEvent(EVENT_DRAGONS_REACH);
                    me->SetReactState(REACT_PASSIVE);
                    me->AttackStop();
                    me->GetThreatMgr().ResetAllThreat();
                    _leaping = true;
                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MoveJump(LeapPos, 25.0f, 15.0f, POINT_LEAP);
                    // He may stand on the spot already: then no movement ends
                    events.ScheduleEvent(EVENT_LANDED, 4s);
                    break;
                case EVENT_LANDED:
                    _leaping = false;
                    DoCastSelf(SPELL_HEROIC_LEAP, true);
                    DoCastSelf(SPELL_BLADES_OF_LIGHT);      // six seconds of winding up
                    events.ScheduleEvent(EVENT_WHIRL, 6s);
                    break;
                case EVENT_WHIRL:
                    if (!me->HasAura(SPELL_BLADES_OF_LIGHT))
                        DoCastSelf(SPELL_BLADES_OF_LIGHT, true);
                    DCPandariaSCH::FollowPoints(me, WhirlPath, FORCED_MOVEMENT_RUN);
                    events.ScheduleEvent(EVENT_WHIRL_CHECK, 1s);
                    events.ScheduleEvent(EVENT_WHIRL_LIMIT, 45s);
                    break;
                case EVENT_WHIRL_CHECK:
                    if (DCPandariaSCH::IsFollowingPoints(me))
                        events.Repeat(500ms);
                    else
                        EndWhirl();
                    break;
                case EVENT_WHIRL_LIMIT:
                    EndWhirl();
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (me->HasReactState(REACT_AGGRESSIVE))
            DoMeleeAttackIfReady();
    }

private:
    void ScheduleFight()
    {
        events.ScheduleEvent(EVENT_DRAGONS_REACH, 5s, 8s);
        events.ScheduleEvent(EVENT_LEAP, 25s);
    }

    void EndWhirl()
    {
        events.CancelEvent(EVENT_WHIRL_CHECK);
        events.CancelEvent(EVENT_WHIRL_LIMIT);
        LetGo();
        me->GetMotionMaster()->Clear();
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
        ScheduleFight();
    }

    // The end of the whirl, also when he dies or gives up in the middle of it
    void LetGo()
    {
        me->RemoveAurasDueToSpell(SPELL_BLADES_OF_LIGHT);
        if (Vehicle* vehicle = me->GetVehicleKit())
            vehicle->RemoveAllPassengers();
        if (instance)
            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_BLADES_OF_LIGHT_CAUGHT);
    }

    bool _raging = false;
    bool _leaping = false;
};

// 58998 - Scarlet Defender: runs around the armory first, then he fights
struct npc_scarlet_defender : public ScriptedAI
{
    enum Events
    {
        EVENT_RUN                   = 1,
        EVENT_RUN_CHECK,
        EVENT_FIGHT
    };

    npc_scarlet_defender(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        SetEquipmentSlots(false, ITEM_DEFENDER_WEAPON, ITEM_DEFENDER_SHIELD);
        DoCastSelf(SPELL_HEAVY_ARMOR, true);
        me->SetReactState(REACT_PASSIVE);
        _running = true;
        _events.ScheduleEvent(EVENT_RUN, 1ms);
        _events.ScheduleEvent(EVENT_FIGHT, 20s);
    }

    void DoAction(int32 action) override
    {
        _path = action ? 1 : 0;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_running)
        {
            _events.Update(diff);
            switch (_events.ExecuteEvent())
            {
                case EVENT_RUN:
                    DCPandariaSCH::FollowPoints(me, DefenderPaths[_path], FORCED_MOVEMENT_RUN);
                    _events.ScheduleEvent(EVENT_RUN_CHECK, 1s);
                    break;
                case EVENT_RUN_CHECK:
                    if (DCPandariaSCH::IsFollowingPoints(me))
                        _events.Repeat(500ms);
                    else
                        Fight();
                    break;
                case EVENT_FIGHT:
                    Fight();
                    break;
                default:
                    break;
            }
            return;
        }

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    void Fight()
    {
        _running = false;
        _events.Reset();
        me->GetMotionMaster()->Clear();
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
    }

    EventMap _events;
    uint8 _path = 0;
    bool _running = false;
};

// 111394 - Blades of Light: who is close gets cut and is carried along
class spell_sch_blades_of_light : public SpellScript
{
    PrepareSpellScript(spell_sch_blades_of_light);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_BLADES_OF_LIGHT_DAMAGE, SPELL_BLADES_OF_LIGHT_CAUGHT });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Unit* harlan = GetCaster();
        Player* player = GetHitPlayer();
        if (!player || !player->IsAlive())
            return;

        Vehicle* vehicle = harlan->GetVehicleKit();
        if (vehicle && !player->GetVehicle() && !DCPandariaSCH::IsBot(player) && vehicle->GetAvailableSeatCount())
        {
            player->EnterVehicle(harlan);
            if (player->GetVehicle() == vehicle)
                harlan->AddAura(SPELL_BLADES_OF_LIGHT_CAUGHT, player);
        }

        harlan->CastSpell(player, SPELL_BLADES_OF_LIGHT_DAMAGE, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_sch_blades_of_light::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 113959 - Heavy Armor: once it has soaked up its damage the defender stands there with empty hands
class spell_sch_heavy_armor : public AuraScript
{
    PrepareAuraScript(spell_sch_heavy_armor);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Creature* defender = GetTarget()->ToCreature())
            if (defender->IsAlive())
                defender->LoadEquipment(0, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_sch_heavy_armor::HandleRemove, EFFECT_1,
            SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL);
    }
};
}

void AddSC_boss_armsmaster_harlan_dc()
{
    using namespace ScarletHalls;
    using namespace ScarletHalls::Harlan;

    RegisterSCHCreatureAI(boss_armsmaster_harlan);
    RegisterSCHCreatureAI(npc_scarlet_defender);
    RegisterSpellScript(spell_sch_blades_of_light);
    RegisterSpellScript(spell_sch_heavy_armor);
}
