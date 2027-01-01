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

// Lady Naz'jar: geysers under the players, spores, and twice a shield behind which her guards fight for her.
// The course of the fight comes from CataTC (GPL version 2 or later), written anew here.

#include "CreatureScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "throne_of_the_tides.h"

namespace ThroneOfTheTides::LadyNazjar
{
enum Texts
{
    SAY_AGGRO           = 0,
    SAY_SLAY            = 1,
    SAY_SUMMON_ADDS     = 2,
    SAY_DEATH           = 3
};

enum Events
{
    // Lady Naz'jar
    EVENT_SUMMON_GEYSER = 1,
    EVENT_FUNGAL_SPORES,
    EVENT_SHOCK_BLAST,

    // Naz'jar Honor Guard, Naz'jar Tempest Witch
    EVENT_ARC_SLASH,
    EVENT_CHAIN_LIGHTNING,
    EVENT_LIGHTNING_SURGE
};

Position const centerPos = { 191.5f, 802.7f, 807.6f, 4.4147f };

struct GuardWay
{
    uint32 entry;
    Position window;
    Position ground;
};

GuardWay const guardWays[] =
{
    { NPC_NAZJAR_HONOR_GUARD,   { 249.9375f, 802.25f, 828.8116f, 3.1473f },
        { 208.7847f, 802.2274f, 808.3681f, 3.1473f } },
    { NPC_NAZJAR_TEMPEST_WITCH, { 191.1979f, 745.6007f, 830.6442f, 1.5329f },
        { 191.4826f, 784.6146f, 808.3681f, 1.5329f } },
    { NPC_NAZJAR_TEMPEST_WITCH, { 191.8733f, 859.5452f, 831.4933f, 4.7057f },
        { 191.8229f, 820.0486f, 808.3681f, 4.7057f } }
};

// The shield ends when her three guards are dead, and after this time in any case
constexpr uint32 SHIELD_SECONDS = 61;

// She hides behind the shield at 60 and at 30 percent. One great blow must not carry her past it.
constexpr int32 SHIELD_MARGIN = 15;

struct boss_lady_nazjar : public TottBossAI
{
    boss_lady_nazjar(Creature* creature) : TottBossAI(creature, DATA_LADY_NAZJAR, SAY_SLAY, SAY_DEATH) { }

    void Reset() override
    {
        TottBossAI::Reset();
        _shield = false;
        _shieldCount = 0;
        _shieldSeconds = 0;
        LeaveShield();
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        ScheduleSpells();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        CleanPlayers();
        TottBossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* killer) override
    {
        CleanPlayers();
        instance->SetData(DATA_NAZJAR_GEYSERS, NOT_STARTED);
        TottBossAI::JustDied(killer);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        TottBossAI::DamageTaken(attacker, damage, type, school);

        if (_shield)
        {
            damage = 0;
            return;
        }

        if (_shieldCount >= 2)
            return;

        int32 const limit = _shieldCount ? 30 : 60;
        if (!me->HealthBelowPctDamaged(limit, damage))
            return;

        uint32 const lowest = me->CountPctFromMaxHealth(limit - SHIELD_MARGIN);
        damage = me->GetHealth() > lowest ? std::min(damage, me->GetHealth() - lowest) : 0;
        _shield = true;
        ++_shieldCount;
        events.Reset();

        // Not within the blow itself
        scheduler.Schedule(1ms, [this](TaskContext /*context*/)
        {
            RaiseShield();
        });
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SUMMON_GEYSER:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true))
                    DoCast(target, SPELL_SUMMON_GEYSER);
                events.Repeat(11s, 16s);
                break;
            case EVENT_FUNGAL_SPORES:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true))
                    DoCast(target, SPELL_FUNGAL_SPORES);
                events.Repeat(13s, 19s);
                break;
            case EVENT_SHOCK_BLAST:
                DoCastVictim(SPELL_SHOCK_BLAST);
                events.Repeat(15s, 16s);
                break;
            default:
                break;
        }
    }

private:
    void ScheduleSpells()
    {
        events.ScheduleEvent(EVENT_SUMMON_GEYSER, 11s, 16s);
        events.ScheduleEvent(EVENT_FUNGAL_SPORES, 13s, 19s);
        events.ScheduleEvent(EVENT_SHOCK_BLAST, 13s, 16s);
    }

    void CleanPlayers()
    {
        RemoveAuraFromPlayers(me, SPELL_FUNGAL_SPORES_AURA);
        RemoveAuraFromPlayers(me, SPELL_LIGHTNING_SURGE);
    }

    // ----- shield -----
    void RaiseShield()
    {
        if (!me->IsAlive() || !me->IsEngaged())
            return;

        Talk(SAY_SUMMON_ADDS);
        me->InterruptNonMeleeSpells(false);
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->NearTeleportTo(centerPos.GetPositionX(), centerPos.GetPositionY(), centerPos.GetPositionZ(),
            centerPos.GetOrientation());
        instance->SetData(DATA_NAZJAR_GEYSERS, IN_PROGRESS);
        CallGuards();

        // All of this goes on while she channels, so it hangs on the scheduler (see TottBossAI) and not on the events
        _shieldSeconds = 0;
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            ++_shieldSeconds;
            if (_shieldSeconds == 1)
                DoCastSelf(SPELL_WATERSPOUT_SHIELD, true);

            if (_shieldSeconds >= SHIELD_SECONDS || (_shieldSeconds >= 5 && !HasLivingGuard()))
            {
                LowerShield();
                return;
            }

            if (IsHeroic() && _shieldSeconds % 5 == 3 && _shieldSeconds < 55)
                me->SummonCreature(NPC_WATERSPOUT, centerPos, TEMPSUMMON_TIMED_DESPAWN, 22 * IN_MILLISECONDS);
            context.Repeat();
        });
    }

    void CallGuards()
    {
        for (GuardWay const& way : guardWays)
        {
            Creature* guard = me->SummonCreature(way.entry, way.window, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                4 * IN_MILLISECONDS);
            if (!guard)
                continue;

            guard->SetReactState(REACT_PASSIVE);
            guard->SetDisableGravity(true);
            guard->CastSpell(guard, SPELL_WATER_WINDOW_BREAK, true);
            JumpIn(guard, way.ground, 16.0f, 11.0f, [](Creature* landed)
            {
                landed->SetReactState(REACT_AGGRESSIVE);
                landed->AI()->DoZoneInCombat();
            });
        }
    }

    [[nodiscard]] bool HasLivingGuard() const
    {
        return std::any_of(summons.begin(), summons.end(), [this](ObjectGuid const& guid)
        {
            Creature const* guard = ObjectAccessor::GetCreature(*me, guid);
            return guard && guard->IsAlive() &&
                (guard->GetEntry() == NPC_NAZJAR_HONOR_GUARD || guard->GetEntry() == NPC_NAZJAR_TEMPEST_WITCH);
        });
    }

    void LowerShield()
    {
        _shield = false;
        summons.DespawnEntry(NPC_WATERSPOUT);
        LeaveShield();
        ScheduleSpells();
    }

    void LeaveShield()
    {
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_WATERSPOUT_SHIELD);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        instance->SetData(DATA_NAZJAR_GEYSERS, NOT_STARTED);
    }

    uint32 _shieldCount = 0;
    uint32 _shieldSeconds = 0;
    bool _shield = false;
};

// 40597 - Geyser: it bubbles for six seconds under the one it was meant for
struct npc_tott_geyser : public TottHazardAI
{
    npc_tott_geyser(Creature* creature) : TottHazardAI(creature)
    {
        scheduler.Schedule(1ms, [this](TaskContext context)
        {
            DoCastSelf(SPELL_GEYSER_VISUAL, true);
            context.Schedule(6s, [this](TaskContext /*context*/)
            {
                me->RemoveAurasDueToSpell(SPELL_GEYSER_VISUAL);
                DoCastSelf(SPELL_GEYSER_ERUPTION, true);
                me->DespawnOrUnsummon(2s);
            });
        });
    }
};

// 48571 - Waterspout (heroic): it wanders after the players and whirls one of them around for five seconds
struct npc_tott_waterspout : public TottHazardAI
{
    npc_tott_waterspout(Creature* creature) : TottHazardAI(creature)
    {
        scheduler.Schedule(500ms, [this](TaskContext context)
        {
            if (context.GetRepeatCounter() == 0)
                DoCastSelf(SPELL_WATERSPOUT, true);

            CheckRider();
            if (context.GetRepeatCounter() < 40)
            {
                if (context.GetRepeatCounter() % 4 == 0)
                    GoOn();
                context.Repeat();
                return;
            }

            DropRider();
            me->RemoveAllAuras();
            me->DespawnOrUnsummon(1s);
        });
    }

    // The spell has reached somebody. Nobody is taken twice by the same spout, and nobody who hangs in another one: a
    // fresh aura every half second would never do its damage.
    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        if (!_riderGUID.IsEmpty() || _taken.count(guid))
            return;

        Player* player = ObjectAccessor::GetPlayer(*me, guid);
        if (!player || !player->IsAlive() || player->GetVehicle() || player->HasAura(SPELL_WATERSPOUT_RIDE))
            return;

        _taken.insert(guid);
        _riderGUID = guid;
        _rideChecks = 0;
        // 1 = the first seat; the number in the spell means "any seat"
        player->CastCustomSpell(SPELL_WATERSPOUT_RIDE, SPELLVALUE_BASE_POINT0, 1, me, true);
    }

private:
    void CheckRider()
    {
        if (_riderGUID.IsEmpty())
            return;

        // The spell holds him for five seconds. Should it fail to end, he is let go here.
        Player* rider = ObjectAccessor::GetPlayer(*me, _riderGUID);
        if (++_rideChecks > 11 || !rider || !rider->IsAlive() || rider->GetVehicleBase() != me)
            DropRider();
    }

    void DropRider()
    {
        if (_riderGUID.IsEmpty())
            return;

        if (Player* rider = ObjectAccessor::GetPlayer(*me, _riderGUID))
        {
            rider->RemoveAurasDueToSpell(SPELL_WATERSPOUT_RIDE);
            if (rider->GetVehicleBase() == me)
                rider->ExitVehicle();
            BringToFloor(rider, centerPos);
        }
        _riderGUID.Clear();
    }

    // The spell of Cataclysm that moves it is a charge at 42 yards a second here, so it walks
    void GoOn()
    {
        InstanceScript* instance = me->GetInstanceScript();
        Creature* nazjar = instance ? instance->GetCreature(DATA_LADY_NAZJAR) : nullptr;
        for (uint32 attempt = 0; attempt < 6; ++attempt)
        {
            Player* player = SelectRandomPlayer(me, 80.0f);
            if (!player)
                return;

            if (_taken.count(player->GetGUID()) || (nazjar && nazjar->GetThreatMgr().GetCurrentVictim() == player))
                continue;

            me->GetMotionMaster()->MovePoint(0, player->GetPosition(), FORCED_MOVEMENT_RUN, 6.0f);
            return;
        }
    }

    GuidSet _taken;
    ObjectGuid _riderGUID;
    uint32 _rideChecks = 0;
};

// 40633 - Naz'jar Honor Guard
struct npc_tott_nazjar_honor_guard : public TottFighterAI
{
    npc_tott_nazjar_honor_guard(Creature* creature) : TottFighterAI(creature) { }

    void Reset() override
    {
        TottFighterAI::Reset();
        _enraged = false;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_ARC_SLASH, 5s, 6s);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_enraged || !me->HealthBelowPctDamaged(35, damage))
            return;

        _enraged = true;
        DoCastSelf(SPELL_GUARD_ENRAGE, true);
    }

protected:
    void HandleEvent(uint32 eventId) override
    {
        if (eventId != EVENT_ARC_SLASH)
            return;

        DoCastVictim(SPELL_ARC_SLASH);
        events.Repeat(5s, 6s);
    }

private:
    bool _enraged = false;
};

// 44404 - Naz'jar Tempest Witch
struct npc_tott_nazjar_tempest_witch : public TottFighterAI
{
    npc_tott_nazjar_tempest_witch(Creature* creature) : TottFighterAI(creature, false) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 1s, 2s);
        events.ScheduleEvent(EVENT_LIGHTNING_SURGE, 14s, 16s);
    }

protected:
    void HandleEvent(uint32 eventId) override
    {
        Unit* target = SelectAnybody();
        switch (eventId)
        {
            case EVENT_CHAIN_LIGHTNING:
                if (target)
                    DoCast(target, SPELL_CHAIN_LIGHTNING);
                events.Repeat(2500ms);
                break;
            case EVENT_LIGHTNING_SURGE:
                if (target)
                    DoCast(target, SPELL_LIGHTNING_SURGE);
                events.Repeat(14s, 16s);
                break;
            default:
                break;
        }
    }
};

// 90484 - Waterspout: twice a second the spout reaches for whoever stands in it
class spell_tott_waterspout : public SpellScript
{
    PrepareSpellScript(spell_tott_waterspout);

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        Creature* spout = GetCaster()->ToCreature();
        Player* player = GetHitPlayer();
        if (spout && spout->IsAIEnabled && player)
            spout->AI()->SetGUID(player->GetGUID(), 0);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_tott_waterspout::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};
}

void AddSC_boss_lady_nazjar()
{
    using namespace ThroneOfTheTides;
    using namespace ThroneOfTheTides::LadyNazjar;
    RegisterThroneOfTheTidesCreatureAI(boss_lady_nazjar);
    RegisterThroneOfTheTidesCreatureAI(npc_tott_geyser);
    RegisterThroneOfTheTidesCreatureAI(npc_tott_waterspout);
    RegisterThroneOfTheTidesCreatureAI(npc_tott_nazjar_honor_guard);
    RegisterThroneOfTheTidesCreatureAI(npc_tott_nazjar_tempest_witch);
    RegisterSpellScript(spell_tott_waterspout);
}
