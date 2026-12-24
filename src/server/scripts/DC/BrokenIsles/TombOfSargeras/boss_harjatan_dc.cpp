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
 * Tomb of Sargeras: Harjatan the Bludger.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TombOfSargeras/boss_Harjatan.cpp), GPL-2.0-or-later like
 * TrinityCore, on which it is built. The two murlocs were SmartAI there.
 *
 *   boss_harjatan_dc                   creature 116407
 *   npc_tos_razorjaw_wavemender_dc     creature 116569
 *   npc_tos_razorjaw_gladiator_dc      creature 117596
 *
 * The fight: every 20 seconds a blow that those in front of him share (fewer than five: it enrages him), his swings
 * bleed the tank, his roar calls four murlocs. The menders leave pools; whoever stands in one gets Drenched. After a
 * minute he draws the pools in: each gives him an icy swing that hits everybody and throws the water back into the
 * room. When the last is used up, a discharge washes the water off everybody and it starts again.
 *
 * DC deltas vs LegionCore:
 *   * No eggs and tadpoles (Mythic) and no Elder Murk-Eye (achievement).
 *   * The shared blow counts every bot within its reach as standing in front of him: bots do not gather there by
 *     themselves.
 *   * The bleed grows with one swing in four seconds and with a third of Legion's damage per stack: the number was
 *     made for tanks with twice as much health as ours have.
 */

#include "tomb_of_sargeras_dc.h"

using namespace TombOfSargeras;
using namespace DCLegionToS;

namespace
{
enum HarjatanSpells
{
    SPELL_UNCHECKED_RAGE        = 231854,       // its blow is dealt by the script (SPELL_FIX)
    SPELL_UNCHECKED_RAGE_VICTIM = 247403,
    SPELL_ENRAGED               = 247781,
    SPELL_JAGGED_ABRASION       = 231998,
    SPELL_COMMANDING_ROAR       = 232192,
    SPELL_DRAW_IN               = 232061,
    SPELL_FRIGID_BLOWS          = 233429,       // counts the icy swings; no proc of its own (SPELL_FIX)
    SPELL_FRIGID_BLOWS_HIT      = 233520,
    SPELL_DRENCHING_SLOUGH_FALL = 233526,       // the water on its way
    SPELL_DRENCHING_SLOUGH      = 233530,       // blow and pool
    SPELL_FROSTY_DISCHARGE      = 232174,
    SPELL_DRENCHED              = 231770,
    BERSERK                     = 64238,        // stock

    // Murlocs
    SPELL_WATERY_SPLASH_CAST    = 240066,
    SPELL_WATERY_SPLASH         = 233371,
    SPELL_AQUEOUS_BURST         = 231729,
    SPELL_AQUEOUS_BURST_POOL    = 231754,       // blow and pool
    SPELL_SPLASHY_CLEAVE        = 234129,
    SPELL_DRIVEN_ASSAULT_TARGET = 234016,
    SPELL_DRIVEN_ASSAULT        = 234128
};

enum HarjatanTexts
{
    TEXT_AGGRO                  = 0,
    TEXT_ROAR                   = 1,
    TEXT_DRAW_IN                = 2,
    TEXT_DEATH                  = 3
};

enum HarjatanEvents
{
    EVENT_COMMANDING_ROAR       = 1,
    EVENT_DRAW_IN,

    // Murlocs
    EVENT_SPLASH,
    EVENT_AQUEOUS_BURST,
    EVENT_CLEAVE,
    EVENT_DRIVEN_ASSAULT
};

Position const ArenaCenter      = { 5903.0f, -915.0f, 2919.9f, 0.0f };
float const ArenaRadius         = 60.0f;
float const RageRadius          = 20.0f;
uint32 const RageShares         = 5;            // fewer than that enrage him
uint32 const EnrageTime         = 8 * MINUTE * IN_MILLISECONDS;
uint8 const MaxPools            = 14;

Position const MurlocPlaces[]   =
{
    { 5877.17f, -906.50f, 2920.25f, 6.20f },
    { 5880.17f, -896.95f, 2920.35f, 5.73f },
    { 5889.86f, -886.83f, 2920.35f, 5.42f },
    { 5946.16f, -919.47f, 2919.52f, 2.62f }
};

void Drench(Unit* caster, Player* player)
{
    if (player->IsAlive())
        caster->AddAura(SpellFor(caster, SPELL_DRENCHED), player);
}
}

// 116407 - Harjatan
struct boss_harjatan_dc : public ToSBossAI
{
    boss_harjatan_dc(Creature* creature) : ToSBossAI(creature, DATA_HARJATAN, ArenaCenter, ArenaRadius) { }

    void Reset() override
    {
        BossAI::Reset();
        _pools = 0;
        _blows = 0;
        _energy = 0;
        _secondTimer = 0;
        _bleedTimer = 0;
        _isDrawing = false;
        SetEnergy(me, 0);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!BeginFight(who))
            return;

        Say(me, TEXT_AGGRO);
        events.ScheduleEvent(EVENT_COMMANDING_ROAR, 17s);
        events.ScheduleEvent(EVENT_DRAW_IN, 58s);
    }

    void JustDied(Unit* killer) override
    {
        Say(me, TEXT_DEATH);
        ToSBossAI::JustDied(killer);
    }

    // A mender has covered somebody with water: it bursts after six seconds, whether the mender still lives or not.
    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        scheduler.Schedule(6s, [this, guid](TaskContext const& /*context*/)
        {
            Player* target = ObjectAccessor::GetPlayer(*me, guid);
            if (!target || !me->IsInCombat())
                return;

            RemoveAuraFor(target, SPELL_AQUEOUS_BURST);
            LeavePool(target->GetPosition(), SPELL_AQUEOUS_BURST_POOL);
        });
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask mask) override
    {
        ToSBossAI::DamageDealt(victim, damage, type, mask);
        if (type != DIRECT_DAMAGE || !damage)
            return;

        if (victim->IsPlayer())
            Bleed(victim->ToPlayer());
        if (_blows)
            _wasIcySwing = true;
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        BossAI::OnSpellCast(spellInfo);
        if (spellInfo->Id == SpellFor(me, SPELL_UNCHECKED_RAGE))
            LandRage();
        else if (spellInfo->Id == SpellFor(me, SPELL_COMMANDING_ROAR))
        {
            for (uint8 i = 0; i < 4; ++i)
                me->SummonCreature(i < 2 ? NPC_RAZORJAW_GLADIATOR : NPC_RAZORJAW_WAVEMENDER, MurlocPlaces[i],
                    TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10 * IN_MILLISECONDS);
        }
        else if (spellInfo->Id == SpellFor(me, SPELL_FROSTY_DISCHARGE))
        {
            RemoveAuraFromPlayers(me, SPELL_DRENCHED);
            _energy = 0;
            events.RescheduleEvent(EVENT_DRAW_IN, 59s);
            events.RescheduleEvent(EVENT_COMMANDING_ROAR, 17s);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateFight(diff))
            return;

        events.Update(diff);
        EnrageAfter(EnrageTime, BERSERK);
        _bleedTimer = _bleedTimer > diff ? _bleedTimer - diff : 0;
        _secondTimer += diff;
        if (_secondTimer >= 1000)
        {
            _secondTimer -= 1000;
            EverySecond();
        }

        // Out of the swing itself: its damage has to be done before the next blow lands.
        if (_wasIcySwing)
        {
            _wasIcySwing = false;
            UseBlow();
        }

        if (_rage.IsRunning(me) || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_isDrawing)
        {
            // Ten seconds of drawing are over.
            _isDrawing = false;
            if (!_blows)
                Discharge();
            return;
        }

        if (_energy >= 100)
        {
            _energy = 0;
            SetEnergy(me, 0);
            if (Unit* victim = me->GetVictim())
                _rage.Start(me, victim, SPELL_UNCHECKED_RAGE);
            return;
        }

        RunEvents();
        DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_COMMANDING_ROAR:
                Say(me, TEXT_ROAR);
                DoCastSelf(SPELL_COMMANDING_ROAR);
                events.Repeat(36s);
                break;
            case EVENT_DRAW_IN:
                Say(me, TEXT_DRAW_IN);
                DoCastSelf(SPELL_DRAW_IN);
                DrawIn();
                break;
            default:
                break;
        }
    }

protected:
    void EndFight() override
    {
        for (uint32 spellId : { SPELL_DRENCHED, SPELL_JAGGED_ABRASION, SPELL_AQUEOUS_BURST,
            SPELL_DRIVEN_ASSAULT_TARGET })
            RemoveAuraFromPlayers(me, spellId);
        TakePools();
    }

private:
    void EverySecond()
    {
        if (!_isDrawing)
            _energy = std::min(_energy + 5, 100);
        SetEnergy(me, _energy);
        RelieveTank(me, SPELL_JAGGED_ABRASION, 4, ArenaRadius);

        for (Player* player : Fighters())
            if (HasAuraFor(player, SPELL_AQUEOUS_BURST_POOL) || HasAuraFor(player, SPELL_DRENCHING_SLOUGH))
                if (!IsBot(player) || !urand(0, 2))
                    Drench(me, player);
    }

    void Bleed(Player* victim)
    {
        if (_bleedTimer)
            return;

        _bleedTimer = 4 * IN_MILLISECONDS;
        if (Aura* bleed = me->AddAura(SpellFor(me, SPELL_JAGGED_ABRASION), victim))
            if (AuraEffect* effect = bleed->GetEffect(EFFECT_0))
                effect->ChangeAmount(ValueOf(me, SPELL_JAGGED_ABRASION) * bleed->GetStackAmount() / 3);
    }

    // Shared by all it hits, and once more on whoever holds him.
    void LandRage()
    {
        std::vector<Player*> hit;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), RageRadius))
            if (IsBot(player) || me->isInFront(player, float(M_PI) / 2.0f))
                hit.push_back(player);

        if (hit.size() < RageShares)
            me->AddAura(SpellFor(me, SPELL_ENRAGED), me);
        if (!hit.empty())
        {
            int32 const share = Scaled(ByMode(me, 8000000.0f, 11200000.0f)) / int32(hit.size());
            for (Player* player : hit)
                StrikeFor(me, player, SPELL_UNCHECKED_RAGE, SpareBot(player, share, _botHitPct));
        }

        if (Unit* victim = me->GetVictim())
            me->CastSpell(victim, SPELL_UNCHECKED_RAGE_VICTIM, true);
    }

    // The blow of the water where it bursts; the pool stays ten minutes or until he draws it in. The core does its
    // damage, and bots step out of it. Beyond a number of them the oldest are left as they are.
    void LeavePool(Position const& place, uint32 spellId)
    {
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), spellId, true);
        _pools = std::min<uint32>(_pools + 1, MaxPools);
    }

    void TakePools()
    {
        me->RemoveDynObject(SpellFor(me, SPELL_AQUEOUS_BURST_POOL));
        me->RemoveDynObject(SpellFor(me, SPELL_DRENCHING_SLOUGH));
        _pools = 0;
    }

    // Every pool gives him one icy swing, spread over the ten seconds.
    void DrawIn()
    {
        _isDrawing = true;
        uint32 const count = _pools;
        TakePools();
        for (uint32 i = 0; i < count; ++i)
            scheduler.Schedule(Milliseconds((i + 1) * 9500 / count), [this](TaskContext const& /*context*/)
            {
                if (!me->IsInCombat())
                    return;

                me->AddAura(SpellFor(me, SPELL_FRIGID_BLOWS), me);
                ++_blows;
            });
    }

    void UseBlow()
    {
        if (!_blows)
            return;

        --_blows;
        me->RemoveAuraFromStack(SpellFor(me, SPELL_FRIGID_BLOWS));
        DoCastSelf(SPELL_FRIGID_BLOWS_HIT, true);

        for (Player* player : PickVictims(me, ArenaRadius, 1))
        {
            Position const place = player->GetPosition();
            MarkTarget(me, place, 2500ms, SPELL_DRENCHING_SLOUGH_FALL);
            scheduler.Schedule(2500ms, [this, place](TaskContext const& /*context*/)
            {
                if (me->IsInCombat())
                    LeavePool(place, SPELL_DRENCHING_SLOUGH);
            });
        }

        if (!_blows && !_isDrawing)
            Discharge();
    }

    void Discharge()
    {
        RemoveAuraFor(me, SPELL_FRIGID_BLOWS);
        DoCastSelf(SPELL_FROSTY_DISCHARGE);
    }

    AimedCast _rage;
    uint32 _pools = 0;
    uint32 _blows = 0;
    int32 _energy = 0;
    uint32 _secondTimer = 0;
    uint32 _bleedTimer = 0;
    bool _isDrawing = false;
    bool _wasIcySwing = false;
};

// What the two murlocs share: they enrage when they are nearly dead.
struct RazorjawAI : public ScriptedAI
{
    RazorjawAI(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
        _isEnraged = false;
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (_isEnraged || !me->HealthBelowPctDamaged(30, damage))
            return;

        _isEnraged = true;
        me->AddAura(SpellFor(me, SPELL_ENRAGED), me);
    }

protected:
    EventMap events;

private:
    bool _isEnraged = false;
};

// 116569 - Razorjaw Wavemender
struct npc_tos_razorjaw_wavemender_dc : public RazorjawAI
{
    npc_tos_razorjaw_wavemender_dc(Creature* creature) : RazorjawAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_SPLASH, 3s, 5s);
        events.ScheduleEvent(EVENT_AQUEOUS_BURST, 10s);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        Player* player = target->ToPlayer();
        if (!player)
            return;

        if (spellInfo->Id == SpellFor(me, SPELL_WATERY_SPLASH_CAST))
            me->CastSpell(player, SPELL_WATERY_SPLASH, true);
        else if (spellInfo->Id == SpellFor(me, SPELL_WATERY_SPLASH))
            Drench(me, player);
        else if (spellInfo->Id == SpellFor(me, SPELL_AQUEOUS_BURST))
            if (InstanceScript* instance = me->GetInstanceScript())
                if (Creature* harjatan = FindCreature(instance, DATA_HARJATAN))
                    if (harjatan->IsAIEnabled)
                        harjatan->AI()->SetGUID(player->GetGUID());
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (events.ExecuteEvent())
        {
            case EVENT_SPLASH:
                DoCastSelf(SPELL_WATERY_SPLASH_CAST);
                events.Repeat(12s, 15s);
                break;
            case EVENT_AQUEOUS_BURST:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                    DoCast(target, SPELL_AQUEOUS_BURST);
                events.Repeat(20s, 22s);
                break;
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }
};

// 117596 - Razorjaw Gladiator
struct npc_tos_razorjaw_gladiator_dc : public RazorjawAI
{
    npc_tos_razorjaw_gladiator_dc(Creature* creature) : RazorjawAI(creature) { }

    void Reset() override
    {
        RazorjawAI::Reset();
        _chased.Clear();
        _chaseTimer = 0;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_DRIVEN_ASSAULT, 1500ms, 2s);
        events.ScheduleEvent(EVENT_CLEAVE, 3s, 5s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        EndChase();
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SpellFor(me, SPELL_SPLASHY_CLEAVE))
            if (Player* player = target->ToPlayer())
                Drench(me, player);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (_chaseTimer)
        {
            _chaseTimer = _chaseTimer > diff ? _chaseTimer - diff : 0;
            if (!_chaseTimer || !GetFighter(me, _chased))
                EndChase();
        }

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (events.ExecuteEvent())
        {
            case EVENT_CLEAVE:
                DoCastVictim(SPELL_SPLASHY_CLEAVE);
                events.Repeat(12s, 16s);
                break;
            case EVENT_DRIVEN_ASSAULT:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                    Chase(target);
                events.Repeat(12s, 13s);
                break;
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

private:
    // Ten seconds after one player only: harder and slower. Whoever it is sees it on an icon.
    void Chase(Unit* target)
    {
        EndChase();
        _chased = target->GetGUID();
        _chaseTimer = 10 * IN_MILLISECONDS;
        me->AddAura(SpellFor(me, SPELL_DRIVEN_ASSAULT), me);
        me->AddAura(SpellFor(me, SPELL_DRIVEN_ASSAULT_TARGET), target);
        me->GetThreatMgr().AddThreat(target, 1.0f, nullptr, true, true);
        me->GetThreatMgr().FixateTarget(target);
    }

    void EndChase()
    {
        if (!_chased)
            return;

        if (Player* player = ObjectAccessor::GetPlayer(*me, _chased))
            RemoveAuraFor(player, SPELL_DRIVEN_ASSAULT_TARGET, me->GetGUID());
        RemoveAuraFor(me, SPELL_DRIVEN_ASSAULT);
        me->GetThreatMgr().ClearFixate();
        _chased.Clear();
        _chaseTimer = 0;
    }

    ObjectGuid _chased;
    uint32 _chaseTimer = 0;
};

void AddSC_boss_harjatan_dc()
{
    RegisterToSCreatureAI(boss_harjatan_dc);
    RegisterToSCreatureAI(npc_tos_razorjaw_wavemender_dc);
    RegisterToSCreatureAI(npc_tos_razorjaw_gladiator_dc);
}
