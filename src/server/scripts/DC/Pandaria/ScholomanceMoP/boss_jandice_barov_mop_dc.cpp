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
 * Scholomance of Pandaria (map 1007): Jandice Barov.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/EasternKingdoms/Scholomance/boss_jandice_barov.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_jandice_barov_mop_dc               creature 59184
 *   npc_jandice_illusion_mop_dc             creature 59220
 *   npc_jandice_gravity_flux_mop_dc         creature 67272
 *   spell_jandice_whirl_of_illusion_mop_dc  114048
 *
 * The fight: Wondrous Rapidity goes out in a cone in front of her, Gravity Flux throws who steps on it. At two thirds
 * and at one third of her health she vanishes, and fifteen of her stand in the hall. Only the real one throws arrows;
 * the first hit on her ends it, a copy bursts at the first hit.
 *
 * DC deltas vs LoA:
 *   * She keeps her health while she hides, and the copies show the same: LoA gave her a small health of its own for
 *     that time, which this core would count against the players' share of the kill.
 *   * Nobody has to find her: after 25 seconds she comes back by herself. Bots strike one copy after the other.
 *   * Gravity Flux is looked after by the creature that marks the spot; LoA had an area trigger.
 *   * A blow over both thresholds at once cannot skip the illusions.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "scholomance_mop_dc.h"
#include <algorithm>
#include <unordered_map>

namespace ScholomanceMoP::Jandice
{
enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_DEATH                       = 1,
    SAY_ILLUSIONS                   = 2,
    SAY_RAPIDITY                    = 3
};

enum Spells
{
    SPELL_WONDROUS_RAPIDITY         = 114062,
    SPELL_GRAVITY_FLUX              = 114035,
    SPELL_GRAVITY_FLUX_THROW        = 114038,
    SPELL_WHIRL_OF_ILLUSION         = 114048,
    SPELL_WHIRL_OF_ILLUSION_DAMAGE  = 113775,
    SPELL_FLASH_BANG                = 113866
};

Position const HallPos = { 275.0f, 20.0f, 113.4f, 1.57f };
float const HallRadius = 90.0f;

// Three rows of five
uint8 const SpotCount = 15;
Position const Spots[SpotCount] =
{
    { 311.34f, 47.12f, 113.40f, 3.15f },
    { 302.13f, 47.23f, 113.40f, 3.15f },
    { 292.95f, 47.17f, 113.40f, 3.15f },
    { 283.48f, 47.28f, 113.40f, 3.15f },
    { 274.34f, 47.05f, 113.40f, 3.15f },
    { 311.45f, 37.43f, 113.40f, 3.15f },
    { 302.22f, 37.55f, 113.40f, 3.15f },
    { 292.86f, 37.44f, 113.40f, 3.15f },
    { 283.59f, 37.50f, 113.40f, 3.15f },
    { 274.44f, 37.47f, 113.40f, 3.15f },
    { 311.10f, 22.84f, 113.40f, 3.15f },
    { 301.96f, 22.92f, 113.40f, 3.15f },
    { 292.53f, 22.99f, 113.40f, 3.15f },
    { 283.32f, 23.06f, 113.40f, 3.15f },
    { 274.00f, 23.14f, 113.40f, 3.15f }
};

int32 const Thresholds[] = { 66, 33 };          // percent of the health
Milliseconds const HideTime = 2s;
Milliseconds const SearchTime = 25s;

uint32 const FluxTime = 30000;                  // milliseconds
float const FluxRange = 3.0f;
uint32 const FluxPause = 3000;

uint32 const FlagsOut = UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE;

// 59184 - Jandice Barov
struct boss_jandice_barov_mop_dc : public BossAI
{
    enum Events
    {
        EVENT_WONDROUS_RAPIDITY     = 1,
        EVENT_RAPIDITY_OVER,
        EVENT_GRAVITY_FLUX,
        EVENT_WIPE_CHECK,
        EVENT_ILLUSIONS,
        EVENT_SEARCH_OVER
    };

    enum class Stage : uint8
    {
        Fighting,
        Hidden,             // gone for two seconds
        Among,              // one of the fifteen
        Found
    };

    boss_jandice_barov_mop_dc(Creature* creature) : BossAI(creature, DATA_JANDICE)
    {
        DCPandariaSMC::MakeSteadfast(me);
    }

    void Reset() override
    {
        _Reset();
        _stage = Stage::Fighting;
        _illusionsDone = 0;
        me->RemoveAurasDueToSpell(SPELL_WHIRL_OF_ILLUSION);
        me->RemoveUnitFlag(UnitFlags(FlagsOut));
        me->DisableRotate(false);
        me->SetVisible(true);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DCPandariaSMC::GatherBots(me->GetMap(), HallPos, 60.0f, -28.0f, 61.0f);
        ScheduleFight();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() != NPC_JANDICE_ILLUSION)
            return;

        // As much alive as she is, or they could be told apart
        summon->SetReactState(REACT_PASSIVE);
        summon->SetMaxHealth(me->GetMaxHealth());
        summon->SetHealth(me->GetHealth());
        summon->CastSpell(summon, SPELL_WHIRL_OF_ILLUSION, true);
        DoZoneInCombat(summon);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        switch (_stage)
        {
            case Stage::Hidden:
            case Stage::Found:
                damage = 0;
                break;
            case Stage::Among:
                damage = 0;
                if (attacker && attacker != me)
                {
                    _stage = Stage::Found;
                    events.RescheduleEvent(EVENT_SEARCH_OVER, 1ms);
                }
                break;
            case Stage::Fighting:
                if (_illusionsDone >= std::size(Thresholds)
                    || !me->HealthBelowPctDamaged(Thresholds[_illusionsDone], damage))
                    break;
                damage = std::min(damage, me->GetHealth() - 1);
                ++_illusionsDone;
                Hide();
                break;
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        DCPandaria::SayIfText(me, SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        // Rapidity ends by the clock, whether it is still going on or was broken
        if (me->HasUnitState(UNIT_STATE_CASTING) && !me->HasUnitFlag2(UNIT_FLAG2_CANNOT_TURN))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_WONDROUS_RAPIDITY:
                    if (Unit* victim = me->GetVictim())
                    {
                        DCPandaria::SayIfText(me, SAY_RAPIDITY);
                        DCPandariaSMC::FaceNow(me, victim);
                        me->DisableRotate(true);
                        DoCastSelf(SPELL_WONDROUS_RAPIDITY);
                        events.ScheduleEvent(EVENT_RAPIDITY_OVER, 7700ms);
                    }
                    events.Repeat(18s, 22s);
                    break;
                case EVENT_RAPIDITY_OVER:
                    me->DisableRotate(false);
                    break;
                case EVENT_GRAVITY_FLUX:
                    // Not while Rapidity is going on
                    if (me->HasUnitFlag2(UNIT_FLAG2_CANNOT_TURN))
                    {
                        events.Repeat(2s);
                        break;
                    }
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 80.0f, true))
                        me->SummonCreature(NPC_GRAVITY_FLUX, target->GetRandomNearPosition(4.0f),
                            TEMPSUMMON_TIMED_DESPAWN, FluxTime);
                    events.Repeat(15s, 16s);
                    break;
                case EVENT_WIPE_CHECK:
                    if (IsWipe())
                    {
                        EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                        return;
                    }
                    events.Repeat(3s);
                    break;
                case EVENT_ILLUSIONS:
                    GoAmongThem();
                    break;
                case EVENT_SEARCH_OVER:
                    ComeBack();
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (_stage == Stage::Fighting && !me->HasUnitFlag2(UNIT_FLAG2_CANNOT_TURN))
            DoMeleeAttackIfReady();
    }

private:
    void ScheduleFight()
    {
        events.Reset();
        events.ScheduleEvent(EVENT_WONDROUS_RAPIDITY, 2500ms);
        events.ScheduleEvent(EVENT_GRAVITY_FLUX, 8s, 12s);
        events.ScheduleEvent(EVENT_WIPE_CHECK, 5s);
    }

    // The hall lies between the two doors
    bool IsWipe()
    {
        for (Player const* player : DCPandariaSMC::GetFighters(me->GetMap(), HallPos, HallRadius))
            if (player->GetPositionY() > -28.0f && player->GetPositionY() < 61.0f)
                return false;

        return true;
    }

    void Hide()
    {
        _stage = Stage::Hidden;
        events.Reset();
        events.ScheduleEvent(EVENT_WIPE_CHECK, 5s);
        events.ScheduleEvent(EVENT_ILLUSIONS, HideTime);

        me->InterruptNonMeleeSpells(true);
        me->DisableRotate(false);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->RemoveAllAuras();
        DoCastSelf(SPELL_FLASH_BANG, true);
        DCPandaria::SayIfText(me, SAY_ILLUSIONS);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->StopMoving();
        me->SetUnitFlag(UnitFlags(FlagsOut));
        me->SetVisible(false);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void GoAmongThem()
    {
        _stage = Stage::Among;
        uint8 const mine = uint8(urand(0, SpotCount - 1));
        me->NearTeleportTo(Spots[mine].GetPositionX(), Spots[mine].GetPositionY(), Spots[mine].GetPositionZ(),
            Spots[mine].GetOrientation());

        for (uint8 i = 0; i < SpotCount; ++i)
            if (i != mine)
                me->SummonCreature(NPC_JANDICE_ILLUSION, Spots[i], TEMPSUMMON_MANUAL_DESPAWN);

        DoCastSelf(SPELL_WHIRL_OF_ILLUSION, true);
        me->RemoveUnitFlag(UnitFlags(FlagsOut));
        me->SetVisible(true);
        events.ScheduleEvent(EVENT_SEARCH_OVER, SearchTime);
    }

    void ComeBack()
    {
        _stage = Stage::Fighting;
        me->RemoveAurasDueToSpell(SPELL_WHIRL_OF_ILLUSION);
        summons.DespawnEntry(NPC_JANDICE_ILLUSION);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        ScheduleFight();
    }

    Stage _stage = Stage::Fighting;
    std::size_t _illusionsDone = 0;
};

// 59220 - a copy of her: bursts at the first hit
struct npc_jandice_illusion_mop_dc : public ScriptedAI
{
    npc_jandice_illusion_mop_dc(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        DCPandariaSMC::MakeSteadfast(me);
    }

    // She takes them away when it is over
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        damage = 0;
        if (_burst || !attacker || attacker == me)
            return;

        _burst = true;
        me->RemoveAurasDueToSpell(SPELL_WHIRL_OF_ILLUSION);
        me->SetUnitFlag(UnitFlags(FlagsOut));
        if (IsHeroic())
            DoCastSelf(SPELL_FLASH_BANG, true);
        me->DespawnOrUnsummon(500ms);
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    bool _burst = false;
};

// 67272 - marks the spot of a Gravity Flux
struct npc_jandice_gravity_flux_mop_dc : public ScriptedAI
{
    enum Events
    {
        EVENT_TOUCH                 = 1
    };

    npc_jandice_gravity_flux_mop_dc(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_GRAVITY_FLUX, true);
        _events.ScheduleEvent(EVENT_TOUCH, 2s);
    }

    void UpdateAI(uint32 diff) override
    {
        for (auto& [guid, pause] : _thrown)
            pause = pause > diff ? pause - diff : 0;

        _events.Update(diff);
        if (_events.ExecuteEvent() != EVENT_TOUCH)
            return;

        _events.Repeat(500ms);
        for (Player* player : DCPandariaSMC::GetFighters(me->GetMap(), me->GetPosition(), FluxRange))
        {
            uint32& pause = _thrown[player->GetGUID()];
            if (pause)
                continue;

            pause = FluxPause;
            player->CastSpell(player, SPELL_GRAVITY_FLUX_THROW, true);
        }
    }

private:
    EventMap _events;
    std::unordered_map<ObjectGuid, uint32> _thrown;
};

// 114048 - Whirl of Illusion: all of them turn their arrows, but only hers hurt
class spell_jandice_whirl_of_illusion_mop_dc : public AuraScript
{
    PrepareAuraScript(spell_jandice_whirl_of_illusion_mop_dc);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WHIRL_OF_ILLUSION_DAMAGE });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        if (GetTarget()->GetEntry() == NPC_JANDICE)
            GetTarget()->CastSpell(GetTarget(), SPELL_WHIRL_OF_ILLUSION_DAMAGE, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_jandice_whirl_of_illusion_mop_dc::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};
}

void AddSC_boss_jandice_barov_mop_dc()
{
    using namespace ScholomanceMoP;
    using namespace ScholomanceMoP::Jandice;

    RegisterSMCCreatureAI(boss_jandice_barov_mop_dc);
    RegisterSMCCreatureAI(npc_jandice_illusion_mop_dc);
    RegisterSMCCreatureAI(npc_jandice_gravity_flux_mop_dc);
    RegisterSpellScript(spell_jandice_whirl_of_illusion_mop_dc);
}
