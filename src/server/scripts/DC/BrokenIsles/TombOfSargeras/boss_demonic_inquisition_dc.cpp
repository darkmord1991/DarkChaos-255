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
 * Tomb of Sargeras: Demonic Inquisition (Atrigan and Belac).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TombOfSargeras/boss_DemonicInquisition.cpp), GPL-2.0-or-later
 * like TrinityCore, on which it is built.
 *
 *   boss_atrigan_dc                    creature 116689
 *   boss_belac_dc                      creature 116691
 *
 * The fight: two demons with one health. Atrigan is tanked and swings in front of him, Belac stands and casts. Whatever
 * they do adds Torment; at 100 a player is broken for 20 seconds and starts again at 0. In turns both have full
 * energy: 16 seconds in which nobody should stand near the one (Bone Saw, Fel Squall) nor hit him.
 *
 * DC deltas vs LegionCore:
 *   * No Tormented Soul in a cage below, to which the broken go in Legion ("Confess"). A bot would not find its way.
 *   * Torment is a counter on the icon of an aura (Legion: a bar of its own). Bots gather it more slowly, they hit on.
 *   * One script counts the energy; Belac begins with half of it, so the two never do their worst at once.
 *   * The spikes of the quills are worked out row by row; everybody is hit by one of them at most.
 */

#include "tomb_of_sargeras_dc.h"

using namespace TombOfSargeras;
using namespace DCLegionToS;

namespace
{
enum InquisitionSpells
{
    SPELL_TORMENT               = 233104,
    SPELL_UNBEARABLE_TORMENT    = 233430,

    // Atrigan
    SPELL_SCYTHE_SWEEP          = 233426,
    SPELL_CALCIFIED_QUILS       = 233431,
    SPELL_QUILL_SPIKES          = 233435,
    SPELL_BONE_SAW              = 233441,
    SPELL_BONE_SAW_HIT          = 233444,

    // Belac
    SPELL_PANGS_OF_GUILT        = 239401,
    SPELL_ECHOING_ANGUISH       = 233983,
    SPELL_ANGUISHED_OUTBURST    = 239358,
    SPELL_TORMENTING_BURST      = 234015,
    SPELL_SUFFOCATING_DARK      = 233894,

    SPELL_FEL_SQUALL            = 235230,
    SPELL_FEL_SQUALL_HIT        = 235236,

    BERSERK                     = 26662         // stock
};

enum InquisitionTexts
{
    TEXT_AGGRO                  = 0,
    TEXT_FULL_ENERGY            = 1
};

enum InquisitionEvents
{
    EVENT_SCYTHE_SWEEP          = 1,
    EVENT_CALCIFIED_QUILS,
    EVENT_PANGS_OF_GUILT,
    EVENT_ECHOING_ANGUISH,
    EVENT_TORMENTING_BURST,
    EVENT_SUFFOCATING_DARK
};

Position const ArenaCenter      = { 6424.0f, -796.0f, 3011.6f, 0.0f };
float const ArenaRadius         = 50.0f;
float const NearRadius          = 11.0f;        // where the full energy hurts most
float const OutburstRadius      = 8.0f;
float const QuillReach          = 56.0f;
float const QuillRow            = 4.0f;
float const QuillHalfAngle      = 0.3f;
uint32 const EnrageTime         = 12 * MINUTE * IN_MILLISECONDS;
uint32 const EnergyTime         = 60 * IN_MILLISECONDS;

// What Legion does with a bar of 100: the number on the icon. Whoever is broken gathers no more.
void AddTorment(Player* player, uint32 amount)
{
    if (!player->IsAlive() || HasAuraFor(player, SPELL_UNBEARABLE_TORMENT))
        return;

    // Bots hit on while they should not and stand where they should not: half is enough.
    uint32 const more = IsBot(player) ? std::max<uint32>(1, amount / 2) : amount;
    uint32 const torment = GetCounter(player, SPELL_TORMENT) + more;
    SetCounter(player, SPELL_TORMENT, torment);
    if (torment < 100)
        return;

    if (Aura* broken = player->AddAura(SpellFor(player, SPELL_UNBEARABLE_TORMENT), player))
    {
        broken->SetMaxDuration(20 * IN_MILLISECONDS);
        broken->SetDuration(20 * IN_MILLISECONDS);
    }
    SetCounter(player, SPELL_TORMENT, 0);
}

// What Atrigan and Belac have in common.
struct InquisitorAI : public ToSBossAI
{
    InquisitorAI(Creature* creature, uint32 partnerType, uint32 energySpell) :
        ToSBossAI(creature, DATA_DEMONIC_INQUISITION, ArenaCenter, ArenaRadius), _partnerType(partnerType),
        _energySpell(energySpell) { }

    void Reset() override
    {
        BossAI::Reset();
        _energy = 0;
        _secondTimer = 0;
        _punished.clear();
        SetEnergy(me, 0);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!BeginFight(who))
            return;

        JoinFight(GetPartner(), who);
        StartEvents();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        ToSBossAI::EnterEvadeMode(why);
        LeaveFight(GetPartner());
    }

    // One health for both.
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        if (!damage || attacker == me)
            return;

        if (Creature* partner = GetPartner())
            if (partner->IsAlive())
            {
                if (damage >= me->GetHealth())
                    KillForPlayers(partner, &ArenaCenter, ArenaRadius);
                else
                    ShareDamage(partner, damage);
            }

        // Whoever hits them in these seconds is tormented for it, once a second at most.
        if (type != DOT && attacker && IsAtFullEnergy())
            if (Player* player = attacker->GetCharmerOrOwnerPlayerOrPlayerItself())
                if (_punished.insert(player->GetGUID()).second)
                    AddTorment(player, IsBot(player) ? 1 : 5);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (Player* player = target->ToPlayer())
            OnHit(player, spellInfo->Id);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateFight(diff))
            return;

        events.Update(diff);
        EnrageAfter(EnrageTime, BERSERK);
        _energy = std::min(_energy + diff, EnergyTime);
        _secondTimer += diff;
        if (_secondTimer >= 1000)
        {
            _secondTimer -= 1000;
            _punished.clear();
            SetEnergy(me, int32(_energy * 100 / EnergyTime));
            EverySecond();
        }

        if (IsBusy() || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_energy >= EnergyTime)
        {
            _energy = 0;
            Say(me, TEXT_FULL_ENERGY);
            UseFullEnergy();
            return;
        }

        RunEvents();
        Strike();
    }

protected:
    virtual void StartEvents() = 0;
    virtual void UseFullEnergy() = 0;
    virtual void OnHit(Player* player, uint32 spellId) = 0;
    virtual void EverySecond() { }
    virtual void Strike() { }
    virtual bool IsBusy() { return IsAtFullEnergy(); }

    bool IsAtFullEnergy() const
    {
        return HasAuraFor(me, _energySpell);
    }

    Creature* GetPartner() const
    {
        return FindCreature(instance, _partnerType);
    }

    // The periodic blow of both: near ones get the first effect, all of them the third.
    void PunishNear(Player* player)
    {
        if (player->IsWithinDist2d(me, NearRadius))
            AddTorment(player, 4);
    }

    void EndFight() override
    {
        for (uint32 spellId : { SPELL_TORMENT, SPELL_UNBEARABLE_TORMENT, SPELL_ECHOING_ANGUISH, SPELL_CALCIFIED_QUILS })
            RemoveAuraFromPlayers(me, spellId);
        SetBeam(me, ObjectGuid::Empty, 0);
    }

    uint32 _energy = 0;         // milliseconds towards EnergyTime

private:
    uint32 const _partnerType;
    uint32 const _energySpell;
    uint32 _secondTimer = 0;
    GuidSet _punished;
};
}

// 116689 - Atrigan
struct boss_atrigan_dc : public InquisitorAI
{
    boss_atrigan_dc(Creature* creature) : InquisitorAI(creature, DATA_BELAC, SPELL_BONE_SAW) { }

    void Reset() override
    {
        InquisitorAI::Reset();
        _quillTarget.Clear();
    }

    // A swing of the scythe.
    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask mask) override
    {
        ToSBossAI::DamageDealt(victim, damage, type, mask);
        if (type == DIRECT_DAMAGE && damage)
            if (Player* player = victim->ToPlayer())
                AddTorment(player, 2);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SCYTHE_SWEEP:
                if (Unit* victim = me->GetVictim())
                    _sweep.Start(me, victim, SPELL_SCYTHE_SWEEP);
                events.Repeat(24500ms);
                break;
            case EVENT_CALCIFIED_QUILS:
                DoCastSelf(SPELL_CALCIFIED_QUILS);
                scheduler.Schedule(5s, [this](TaskContext const& /*context*/)
                {
                    LooseQuills();
                });
                events.Repeat(20s);
                break;
            default:
                break;
        }
    }

protected:
    void StartEvents() override
    {
        Say(me, TEXT_AGGRO);
        events.ScheduleEvent(EVENT_SCYTHE_SWEEP, 5200ms);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_CALCIFIED_QUILS, 8500ms);
    }

    // As an aura, so that he can go on walking, slowly; the picture of the channel is set by hand.
    void UseFullEnergy() override
    {
        _botHitPct = 4;
        me->AddAura(SpellFor(me, SPELL_BONE_SAW), me);
        SetBeam(me, me->GetGUID(), SPELL_BONE_SAW);
    }

    bool IsBusy() override
    {
        if (_sweep.IsRunning(me))
            return true;

        if (IsAtFullEnergy())
            return true;

        if (_botHitPct == 4)
        {
            _botHitPct = 30;
            SetBeam(me, ObjectGuid::Empty, 0);
        }

        return false;
    }

    void OnHit(Player* player, uint32 spellId) override
    {
        if (spellId == SpellFor(me, SPELL_SCYTHE_SWEEP))
            AddTorment(player, 20);
        else if (spellId == SpellFor(me, SPELL_BONE_SAW_HIT))
            PunishNear(player);
        else if (spellId == SpellFor(me, SPELL_CALCIFIED_QUILS))
        {
            _quillTarget = player->GetGUID();
            me->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, _quillTarget);
        }
    }

    void Strike() override
    {
        DoMeleeAttackIfReady();
    }

private:
    // A cone of spikes runs from him towards the player he has aimed at.
    void LooseQuills()
    {
        Player* target = GetFighter(me, _quillTarget);
        _quillTarget.Clear();
        if (!target || !me->IsInCombat())
            return;

        // One friendly helper shows all the spikes.
        Creature* shower = PlaceMark(me, me->GetPosition(), 5s, 0);
        if (!shower)
            return;

        shower->SetFaction(FACTION_FRIENDLY);
        ObjectGuid const showerGuid = shower->GetGUID();
        Position const origin = me->GetPosition();
        float const angle = me->GetAngle(target);
        _pierced.clear();
        uint32 row = 0;
        for (float dist = QuillRow; dist <= QuillReach; dist += QuillRow, ++row)
            scheduler.Schedule(Milliseconds(1 + row * 100),
                [this, showerGuid, origin, angle, dist](TaskContext const& /*context*/)
            {
                if (me->IsInCombat())
                    RaiseRow(showerGuid, origin, angle, dist);
            });
    }

    void RaiseRow(ObjectGuid const& showerGuid, Position const& origin, float angle, float dist)
    {
        if (Creature* shower = ObjectAccessor::GetCreature(*me, showerGuid))
            for (float side : { -0.24f, -0.08f, 0.08f, 0.24f })
            {
                Position const place = PointFrom(origin, dist + frand(-1.5f, 1.5f), angle + side);
                shower->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                    SpellFor(me, SPELL_QUILL_SPIKES), true);
            }

        for (Player* player : Fighters())
        {
            float const away = player->GetExactDist2d(&origin);
            if (away > dist || away <= dist - QuillRow || _pierced.count(player->GetGUID())
                || std::abs(Position::NormalizeOrientation(origin.GetAngle(player) - angle + float(M_PI)) - float(M_PI))
                    > QuillHalfAngle)
                continue;

            _pierced.insert(player->GetGUID());
            StrikeWith(me, player, SPELL_QUILL_SPIKES);
            if (!player->IsAlive())
                continue;

            AddTorment(player, 15);
            if (!IsBot(player))
                player->KnockbackFrom(origin.GetPositionX(), origin.GetPositionY(), 3.0f, 14.0f);
        }
    }

    AimedCast _sweep;
    ObjectGuid _quillTarget;
    GuidSet _pierced;
};

// 116691 - Belac
struct boss_belac_dc : public InquisitorAI
{
    boss_belac_dc(Creature* creature) : InquisitorAI(creature, DATA_ATRIGAN, SPELL_FEL_SQUALL)
    {
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        InquisitorAI::Reset();
        _anguished.clear();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_PANGS_OF_GUILT:
                DoCastSelf(SPELL_PANGS_OF_GUILT);
                events.Repeat(10s);
                break;
            case EVENT_ECHOING_ANGUISH:
                DoCastSelf(SPELL_ECHOING_ANGUISH);
                events.Repeat(22s);
                break;
            case EVENT_TORMENTING_BURST:
                DoCastSelf(SPELL_TORMENTING_BURST);
                events.Repeat(17s);
                break;
            case EVENT_SUFFOCATING_DARK:
                CallDarkness();
                events.Repeat(24s);
                break;
            default:
                break;
        }
    }

protected:
    void StartEvents() override
    {
        _energy = EnergyTime / 2;
        events.ScheduleEvent(EVENT_PANGS_OF_GUILT, 100ms);
        events.ScheduleEvent(EVENT_ECHOING_ANGUISH, 5s);
        events.ScheduleEvent(EVENT_TORMENTING_BURST, 9s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_SUFFOCATING_DARK, 10s);
        scheduler.Schedule(6500ms, [this](TaskContext const& /*context*/)
        {
            if (me->IsInCombat())
                Say(me, TEXT_AGGRO);
        });
    }

    void UseFullEnergy() override
    {
        _botHitPct = 4;
        DoCastSelf(SPELL_FEL_SQUALL);
    }

    bool IsBusy() override
    {
        if (IsAtFullEnergy())
            return true;

        _botHitPct = 20;
        return false;
    }

    void OnHit(Player* player, uint32 spellId) override
    {
        if (spellId == SpellFor(me, SPELL_TORMENTING_BURST))
            AddTorment(player, 4);
        else if (spellId == SpellFor(me, SPELL_FEL_SQUALL_HIT))
            PunishNear(player);
        else if (spellId == SpellFor(me, SPELL_ECHOING_ANGUISH))
            _anguished.insert(player->GetGUID());
    }

    // The anguish torments its bearer every second and bursts when it ends, by itself or by a dispel.
    void EverySecond() override
    {
        if (IsHeroic())
            for (Player* player : Fighters())
                if (HasAuraFor(player, SPELL_SUFFOCATING_DARK))
                    AddTorment(player, 10);

        for (auto itr = _anguished.begin(); itr != _anguished.end();)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, *itr);
            if (player && player->IsAlive() && HasAuraFor(player, SPELL_ECHOING_ANGUISH))
            {
                AddTorment(player, 4);
                ++itr;
                continue;
            }

            itr = _anguished.erase(itr);
            if (player)
                Burst(player->GetPosition());
        }
    }

private:
    void Burst(Position const& place)
    {
        // The burst of the boss looks the same and harms no friend of the one who shows it.
        ShowBlast(me, place, SPELL_TORMENTING_BURST);
        for (Player* player : GetFighters(me->GetMap(), place, OutburstRadius))
        {
            StrikeSparing(me, player, SPELL_ANGUISHED_OUTBURST, 12);
            AddTorment(player, 10);
        }
    }

    // Heroic: up to three clouds under players. The data makes them areas on the ground that hurt and slow by
    // themselves (GROUND, with the auras of 233901); bots step out of those.
    void CallDarkness()
    {
        uint32 const count = std::min<uint32>(3, (uint32(Fighters().size()) + 4) / 5);
        for (Player* player : PickVictims(me, ArenaRadius, count))
        {
            Position place = player->GetPosition();
            place.m_positionZ = ArenaCenter.GetPositionZ();
            CastAt(me, place, SPELL_SUFFOCATING_DARK);
        }
    }

    GuidSet _anguished;
};

void AddSC_boss_demonic_inquisition_dc()
{
    RegisterToSCreatureAI(boss_atrigan_dc);
    RegisterToSCreatureAI(boss_belac_dc);
}
