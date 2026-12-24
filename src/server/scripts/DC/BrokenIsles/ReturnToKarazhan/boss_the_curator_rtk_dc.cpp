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
 * Return to Karazhan: the Curator (map 1651).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/ReturnToKarazhan/boss_the_curator.cpp).
 *
 *   boss_the_curator_rtk                     creature 114247
 *   npc_curator_volatile_energy_rtk          creature 114249
 *
 * DC deltas vs the source:
 *   * His mana is a counter of this script: 3.3.5 creatures regain mana and lose none by the aura Legion uses. It runs
 *     out after 40 seconds, then he evocates for 20 seconds and takes double damage.
 *   * The ground of Power Discharge (effect 179) is an ordinary ground aura. In Legion it stays until the end of the
 *     fight; here the next discharge or the Evocation clears it. Ground auras of one caster add up in 3.3.5, so at most
 *     three discharges come at a time (five in Legion), never two on the same spot.
 *   * The Volatile Energies stop growing at eight Arc Lightnings.
 *   * The area trigger to the library is a place the instance script watches; it also takes a group of bots there.
 *   * The vision of Medivh and his first golem after the fight is a scene of the newer client and is left out.
 *
 * What a bot has to do: kill the Volatile Energies, step out of the discharges, hit him hard while he evocates.
 */

#include "Containers.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellMgr.h"
#include "return_to_karazhan_dc.h"

using namespace ReturnToKarazhan;

namespace
{
enum CuratorTexts
{
    SAY_AGGRO                       = 0,
    SAY_EVOCATION                   = 1,
    SAY_DEATH                       = 2
};

enum CuratorSpells
{
    SPELL_VOLATILE_ENERGY           = 227267,
    SPELL_POWER_DISCHARGE           = 227279,
    SPELL_POWER_DISCHARGE_GROUND    = 227289,
    SPELL_EVOCATION                 = 227254,
    SPELL_OVERLOAD                  = 227257,

    // Volatile Energy
    SPELL_ARC_LIGHTNING             = 227270,
    SPELL_STATIC_CHARGE_DAMAGE      = 228738
};

enum CuratorMisc
{
    ENERGY_MAX                      = 1000,
    ENERGY_PER_SECOND               = 25,
    MAX_ARC_LIGHTNINGS              = 8,
    MAX_VOLATILE_ENERGIES           = 4,
    MAX_DISCHARGES                  = 3,
    POINT_STATIC_CHARGE             = 1
};

float constexpr YardsBetweenDischarges = 7.0f;
}

struct boss_the_curator_rtk : public BossAI
{
    boss_the_curator_rtk(Creature* creature) : BossAI(creature, DATA_CURATOR) { }

    void Reset() override
    {
        _Reset();
        _evocating = false;
        SetEnergy(ENERGY_MAX);
        me->RemoveDynObject(SPELL_POWER_DISCHARGE_GROUND);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
    }

    void ScheduleTasks() override
    {
        SetEnergy(ENERGY_MAX);
        ScheduleTimedEvent(6s, [this]
        {
            if (summons.size() < MAX_VOLATILE_ENERGIES)
                DoCastRandomTarget(SPELL_VOLATILE_ENERGY, 0, 50.0f, true, true);
        }, 10s);
        ScheduleTimedEvent(13s, [this]
        {
            DischargePower();
        }, 14s);

        // Ends all timers above, so it may not be a repeating one of ScheduleTimedEvent.
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            SetEnergy(_energy > ENERGY_PER_SECOND ? _energy - ENERGY_PER_SECOND : 0);
            if (_energy)
                context.Repeat(1s);
            else
                Evocate();
        });
    }

    void OnChannelFinished(SpellInfo const* spell) override
    {
        BossAI::OnChannelFinished(spell);
        if (spell->Id == SPELL_EVOCATION)
            EndEvocation();
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        _JustDied();
        me->RemoveDynObject(SPELL_POWER_DISCHARGE_GROUND);
    }

private:
    void DischargePower()
    {
        me->RemoveDynObject(SPELL_POWER_DISCHARGE_GROUND);

        std::vector<Player*> players;
        ForEachPlayer(me->GetMap(), [&](Player* player)
        {
            if (me->IsWithinDistInMap(player, 80.0f))
                players.push_back(player);
        });
        Acore::Containers::RandomShuffle(players);

        std::vector<Player*> chosen;
        for (Player* player : players)
        {
            bool const crowded = std::any_of(chosen.begin(), chosen.end(), [player](Player const* other)
            {
                return player->GetExactDist2d(other) < YardsBetweenDischarges;
            });
            if (crowded || chosen.size() >= MAX_DISCHARGES)
                continue;

            chosen.push_back(player);
            DoCast(player, SPELL_POWER_DISCHARGE, true);
        }
    }

    void Evocate()
    {
        scheduler.CancelAll();
        me->RemoveDynObject(SPELL_POWER_DISCHARGE_GROUND);
        _evocating = true;
        Talk(SAY_EVOCATION);
        DoCastSelf(SPELL_EVOCATION);

        // Should the channel have been cut without a word, the fight goes on.
        scheduler.Schedule(21s, [this](TaskContext /*context*/)
        {
            EndEvocation();
        });
    }

    void EndEvocation()
    {
        if (!_evocating || !me->IsAlive() || !me->IsEngaged())
            return;

        _evocating = false;
        me->RemoveAurasDueToSpell(SPELL_EVOCATION);
        me->m_Events.AddEventAtOffset([this]
        {
            if (!me->IsAlive() || !me->IsEngaged())
                return;

            DoCastAOE(SPELL_OVERLOAD, true);
            scheduler.CancelAll();
            ScheduleTasks();
        }, 500ms);
    }

    void SetEnergy(uint32 energy)
    {
        _energy = energy;
        if (uint32 const mana = me->GetMaxPower(POWER_MANA))
            me->SetPower(POWER_MANA, uint32(uint64(mana) * energy / ENERGY_MAX));
    }

    uint32 _energy = ENERGY_MAX;
    bool _evocating = false;
};

struct npc_curator_volatile_energy_rtk : public ScriptedAI
{
    npc_curator_volatile_energy_rtk(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        SetAutoAttackAllowed(false);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoZoneInCombat();
        ScheduleTimedEvent(2s, [this]
        {
            ArcLightning();
        }, 2s);
        ScheduleTimedEvent(7s, [this]
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                me->GetMotionMaster()->MoveCharge(target->GetPositionX(), target->GetPositionY(),
                    target->GetPositionZ(), 24.0f, POINT_STATIC_CHARGE);
        }, 12s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_STATIC_CHARGE)
            DoCastAOE(SPELL_STATIC_CHARGE_DAMAGE, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);
    }

private:
    void ArcLightning()
    {
        SpellInfo const* spell = sSpellMgr->GetSpellInfo(SPELL_ARC_LIGHTNING);
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true);
        if (!spell || !target)
            return;

        _lightnings = std::min<uint8>(_lightnings + 1, MAX_ARC_LIGHTNINGS);
        me->CastCustomSpell(SPELL_ARC_LIGHTNING, SPELLVALUE_BASE_POINT0,
            spell->Effects[EFFECT_0].CalcValue(me) * _lightnings, target, true);
    }

    uint8 _lightnings = 0;
};

void AddSC_boss_the_curator_rtk_dc()
{
    RegisterRTKCreatureAI(boss_the_curator_rtk);
    RegisterRTKCreatureAI(npc_curator_volatile_energy_rtk);
}
