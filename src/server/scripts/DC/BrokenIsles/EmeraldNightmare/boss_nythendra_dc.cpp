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
 * The Emerald Nightmare - Nythendra
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheEmeraldNightmare/boss_nythendra.cpp), GPL-2.0-or-later.
 * Timers of the fight and the behaviour of the vermin as in ArgusCore's version (from Deadly Boss Mods 7.3.31).
 *
 *   boss_nythendra_dc                      creature 102672
 *   npc_nythendra_gelatinized_decay_dc     creature 111004
 *   npc_nythendra_corrupted_vermin_dc      creature 102998, 111005
 *
 * She sleeps until the three Gelatinized Decays around her are dead. Then: Rot on a few players (they walk away from
 * the others, it leaves Infested Ground), Volatile Rot on the tank (the tank carries it away, everybody is hit less the
 * further away they stand), and twice an Infested Breath, each for 50 energy. Without energy she collapses for 20
 * seconds into the Heart of the Swarm: the ground crawls towards her and one insect after the other swells and bursts.
 * Heroic: each hit of the plague leaves a stack of Infested until the swarm ends.
 *
 * DC deltas vs LegionCore:
 *   * Infested Ground is a zone the script watches (header). The breath, both kinds of Rot and the ground hurt from the
 *     script, because their spells take their targets in ways 3.3.5 does not know.
 *   * The vermin are summoned for the swarm instead of 82 hidden creatures that wait in the room.
 *   * Infested Mind (Mythic) is not ported.
 */

#include "emerald_nightmare_dc.h"

using namespace EmeraldNightmare;
using namespace DCNightmare;

namespace
{
enum NythendraSpells
{
    SPELL_ROT                   = 203096,       // a mark; the script hurts with 203097
    SPELL_ROT_DAMAGE            = 203097,
    SPELL_VOLATILE_ROT          = 204463,       // a mark that grows
    SPELL_VOLATILE_ROT_DAMAGE   = 204470,
    SPELL_VOLATILE_ROT_SELF     = 204777,
    SPELL_INFESTED_GROUND       = 203044,       // look
    SPELL_INFESTED_GROUND_HIT   = 203045,
    SPELL_INFESTED_BREATH       = 202977,
    SPELL_INFESTED_BREATH_HIT   = 202978,
    SPELL_HEART_OF_THE_SWARM    = 203552,
    SPELL_INFESTED              = 204504,       // heroic

    SPELL_SWELL                 = 203647,
    SPELL_BURST_OF_CORRUPTION   = 203646,
    SPELL_PUTRID_SWARM_BURST    = 221036,

    SPELL_WAVE_OF_DECAY         = 221059,
    SPELL_UNSTABLE_DECAY        = 221028,
    SPELL_PUTRID_SWARM          = 221033
};

enum NythendraTexts
{
    SAY_AGGRO                   = 0,
    SAY_ROT                     = 1,
    EMOTE_BREATH                = 2,
    SAY_BREATH                  = 3,
    SAY_SWARM                   = 4,
    SAY_DEATH                   = 5
};

enum NythendraEvents
{
    EVENT_ROT                   = 1,
    EVENT_VOLATILE_ROT,
    EVENT_INFESTED_BREATH,
    EVENT_SWARM,
    EVENT_SWARM_END,

    EVENT_WAVE_OF_DECAY,
    EVENT_UNSTABLE_DECAY,
    EVENT_PUTRID_SWARM
};

Position const NythendraCenter  = { 1892.23f, 1297.52f, 369.58f, 2.36f };
float const NythendraRadius     = 95.0f;

Position const DecayPlaces[]    =
{
    { 1910.29f, 1332.19f, 369.50f, 4.7f },
    { 1866.00f, 1332.56f, 369.50f, 4.9f },
    { 1851.89f, 1295.29f, 369.50f, 0.0f }
};

float const GroundRadius        = 5.0f;
float const BreathWidth         = 70.0f / 180.0f * float(M_PI);
float const BreathRange         = 75.0f;
uint8 const BreathsPerPhase     = 2;
uint8 const VolatileRotsPerPhase = 3;
uint8 const BurstsPerInsect     = 3;
}

struct boss_nythendra_dc : public NightmareBossAI
{
    boss_nythendra_dc(Creature* creature) :
        NightmareBossAI(creature, DATA_NYTHENDRA, NythendraCenter, NythendraRadius) { }

    void Reset() override
    {
        NightmareBossAI::Reset();
        _swarms = 0;
        _isSwarm = false;
        me->SetControlled(false, UNIT_STATE_ROOT);
        SetEnergy(me, 100);

        if (_isAwake)
            me->SetReactState(REACT_AGGRESSIVE);
        else
            Sleep();
    }

    void JustEngagedWith(Unit* who) override
    {
        NightmareBossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        StartPhase(false);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_GELATINIZED_DECAY && !CountAlive(NPC_GELATINIZED_DECAY))
            WakeUp();
    }

    void JustDied(Unit* killer) override
    {
        NightmareBossAI::JustDied(killer);
        Talk(SAY_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!RunFight(diff))
            return;

        CheckBerserk((IsHeroic() ? 8 : 10) * MINUTE * IN_MILLISECONDS);
        if (_aimed.IsRunning(me))
            return;

        RunEvents();
        if (!_isSwarm && !me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ROT:
                CastRot();
                always.ScheduleEvent(EVENT_ROT, 15s);
                break;
            case EVENT_VOLATILE_ROT:
                CastVolatileRot();
                if (++_volatileRots < VolatileRotsPerPhase)
                    always.ScheduleEvent(EVENT_VOLATILE_ROT, 20500ms);
                break;
            case EVENT_INFESTED_BREATH:
                CastBreath();
                if (++_breaths < BreathsPerPhase)
                    events.ScheduleEvent(EVENT_INFESTED_BREATH, 36s);
                else
                    // Eight seconds of breath, then a while until she falls.
                    events.ScheduleEvent(EVENT_SWARM, _swarms ? 19s : 15s);
                break;
            case EVENT_SWARM:
                StartSwarm();
                break;
            case EVENT_SWARM_END:
                EndSwarm();
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        for (uint32 spellId : { SPELL_ROT, SPELL_VOLATILE_ROT, SPELL_INFESTED, SPELL_INFESTED_GROUND_HIT,
            SPELL_BURST_OF_CORRUPTION, SPELL_INFESTED_BREATH_HIT })
            RemoveAuraFromPlayers(me, spellId);
    }

    void HurtInZone(Player* player, uint32 spellId, int32 botHealthPct) override
    {
        NightmareBossAI::HurtInZone(player, spellId, botHealthPct);
        Infest(player);
    }

private:
    void Sleep()
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToPC(true);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetStandState(UNIT_STAND_STATE_SLEEP);

        // The room is not complete at the moment the creature comes into the world.
        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            if (!_isAwake && !CountAlive(NPC_GELATINIZED_DECAY))
                for (Position const& place : DecayPlaces)
                    me->SummonCreature(NPC_GELATINIZED_DECAY, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                        MINUTE * IN_MILLISECONDS);
        });
    }

    void WakeUp()
    {
        _isAwake = true;
        me->SetStandState(UNIT_STAND_STATE_STAND);
        scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            me->SetImmuneToPC(false);
            me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
            me->SetReactState(REACT_AGGRESSIVE);
        });
    }

    void StartPhase(bool isAfterSwarm)
    {
        _breaths = 0;
        _volatileRots = 0;
        SetEnergy(me, 100);
        always.RescheduleEvent(EVENT_ROT, isAfterSwarm ? 12s : 5s);
        always.RescheduleEvent(EVENT_VOLATILE_ROT, isAfterSwarm ? 29s : 20s);
        events.RescheduleEvent(EVENT_INFESTED_BREATH, isAfterSwarm ? 43s : 35s);
    }

    void Infest(Player* player)
    {
        if (IsHeroic() && player->IsAlive())
            AddStack(me, player, SPELL_INFESTED);
    }

    void Plague(Player* player, uint32 spellId, int32 botHealthPct, float factor = 1.0f)
    {
        StrikeSparing(me, player, spellId, botHealthPct, factor);
        Infest(player);
    }

    void AddGround(Position const& place)
    {
        Position spot = place;
        me->UpdateGroundPositionZ(spot.m_positionX, spot.m_positionY, spot.m_positionZ);
        AddZone(spot, GroundRadius, 3min, SPELL_INFESTED_GROUND, SPELL_INFESTED_GROUND_HIT, 3);
    }

    void CastRot()
    {
        uint32 const size = RaidSize(me->GetMap());
        std::size_t const count = (size < 15 ? 1 : size < 25 ? 2 : 3) + std::min<std::size_t>(_swarms, 2);
        std::vector<Player*> const victims = PickVictims(me, NythendraRadius, count, SPELL_ROT);
        if (victims.empty())
            return;

        Talk(SAY_ROT);
        for (Player* victim : victims)
            MarkWith(victim, SPELL_ROT, 9s, 3s, [this](Player* player)
            {
                for (Player* other : GetFighters(me->GetMap(), player->GetPosition(), 8.0f))
                    Plague(other, SPELL_ROT_DAMAGE, other == player ? 15 : 5);
            }, [this](Player* player)
            {
                AddGround(player->GetPosition());
            });
    }

    void CastVolatileRot()
    {
        Player* tank = me->GetVictim() ? me->GetVictim()->ToPlayer() : nullptr;
        if (!tank)
            return;

        MarkThen(tank, SPELL_VOLATILE_ROT, 8s, [this](Player* player)
        {
            Position const place = player->GetPosition();
            Plague(player, SPELL_VOLATILE_ROT_SELF, 35);
            for (Player* other : Fighters())
                if (other != player)
                {
                    // The further away, the less it hurts: all of it at the tank, 55 percent at 15 yards, then little.
                    float const distance = other->GetExactDist2d(&place);
                    float const part = distance < 15.0f ? 1.0f - distance * 0.03f :
                        std::max(0.05f, 0.15f - distance / 200.0f * 0.3f);
                    Plague(other, SPELL_VOLATILE_ROT_DAMAGE, 15, part);
                }

            for (uint8 i = 0; i < 4; ++i)
                AddGround(PointFrom(place, frand(3.0f, 14.0f), RandomAngle()));
        });
    }

    void CastBreath()
    {
        Player* target = PickFighter(me->GetMap(), _center, _radius, [this](Player* player)
        {
            return player != me->GetVictim();
        });
        float const angle = target ? me->GetAngle(target) : me->GetOrientation();
        Talk(EMOTE_BREATH);
        Talk(SAY_BREATH);
        SetEnergy(me, 100 - 50 * (_breaths + 1));
        if (!_aimed.Start(me, angle, SPELL_INFESTED_BREATH))
            return;

        // Three seconds of drawing breath, then five blows.
        scheduler.Schedule(4s, [this, angle](TaskContext context)
        {
            if (!IsFighting())
                return;

            for (Player* player : Fighters())
                if (IsInCone(me->GetPosition(), angle, BreathWidth, BreathRange, player->GetPosition()))
                    Plague(player, SPELL_INFESTED_BREATH_HIT, 8);

            if (context.GetRepeatCounter() < 4)
                context.Repeat(1s);
            AddGround(PointFrom(me->GetPosition(), frand(20.0f, 45.0f),
                angle + frand(-0.4f, 0.4f) * BreathWidth));
        });
    }

    void StartSwarm()
    {
        _isSwarm = true;
        ++_swarms;
        always.Reset();
        events.Reset();
        events.ScheduleEvent(EVENT_SWARM_END, 24s);
        Talk(SAY_SWARM);
        me->StopMoving();
        me->SetControlled(true, UNIT_STATE_ROOT);
        _aimed.Start(me, me->GetOrientation(), SPELL_HEART_OF_THE_SWARM);

        scheduler.Schedule(3700ms, [this](TaskContext /*context*/)
        {
            if (!_isSwarm)
                return;

            MoveZones(SPELL_INFESTED_GROUND_HIT, me->GetPosition(), 3.0f);
            uint32 const count = Is25ManRaid() ? 40 : 24;
            for (uint32 i = 0; i < count; ++i)
            {
                Position place = PointFrom(NythendraCenter, frand(8.0f, 45.0f), RandomAngle());
                me->UpdateGroundPositionZ(place.m_positionX, place.m_positionY, place.m_positionZ);
                SummonProp(NPC_CORRUPTED_VERMIN, place, 25s);
            }
        });

        // One insect after the other swells. Each second from the tenth on, as on the original.
        scheduler.Schedule(10s, [this](TaskContext context)
        {
            if (!_isSwarm)
                return;

            for (uint32 i = 0; i < (Is25ManRaid() ? 2u : 1u); ++i)
                SwellInsect();
            context.Repeat(1s);
        });
    }

    void SwellInsect()
    {
        GuidVector still;
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == NPC_CORRUPTED_VERMIN)
                if (Creature* insect = me->GetMap()->GetCreature(guid))
                    if (!insect->HasAura(SPELL_SWELL))
                        still.push_back(guid);

        if (!still.empty())
            SendAction(me->GetMap()->GetCreature(Acore::Containers::SelectRandomContainerElement(still)), ACTION_START);
    }

    void EndSwarm()
    {
        _isSwarm = false;
        me->InterruptNonMeleeSpells(false);
        me->SetControlled(false, UNIT_STATE_ROOT);
        summons.DespawnEntry(NPC_CORRUPTED_VERMIN);
        RemoveZones();
        RemoveAuraFromPlayers(me, SPELL_INFESTED);
        StartPhase(true);
        if (Unit* victim = me->GetVictim())
            me->GetMotionMaster()->MoveChase(victim);
    }

    AimedCast _aimed;
    uint32 _swarms = 0;
    uint8 _breaths = 0;
    uint8 _volatileRots = 0;
    bool _isSwarm = false;
    bool _isAwake = false;
};

struct npc_nythendra_gelatinized_decay_dc : public NightmareAddAI
{
    npc_nythendra_gelatinized_decay_dc(Creature* creature) : NightmareAddAI(creature) { }

    void Reset() override
    {
        NightmareAddAI::Reset();
        me->GetMotionMaster()->MoveRandom(12.0f);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        ScriptedAI::EnterEvadeMode(why);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_WAVE_OF_DECAY, 2s, 6s);
        events.ScheduleEvent(EVENT_UNSTABLE_DECAY, 4s, 8s);
        events.ScheduleEvent(EVENT_PUTRID_SWARM, 14s, 22s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_WAVE_OF_DECAY:
                DoCastSelf(SPELL_WAVE_OF_DECAY);
                events.ScheduleEvent(EVENT_WAVE_OF_DECAY, 9s);
                break;
            case EVENT_UNSTABLE_DECAY:
                for (Player* player : PickVictims(me, 45.0f, 1, SPELL_UNSTABLE_DECAY))
                    me->CastSpell(player, SPELL_UNSTABLE_DECAY, true);
                events.ScheduleEvent(EVENT_UNSTABLE_DECAY, 12s);
                break;
            case EVENT_PUTRID_SWARM:
                DoCastSelf(SPELL_PUTRID_SWARM);
                for (Player* player : PickVictims(me, 45.0f, 3))
                {
                    Position place = PointFrom(player->GetPosition(), frand(2.0f, 6.0f), RandomAngle());
                    me->UpdateGroundPositionZ(place.m_positionX, place.m_positionY, place.m_positionZ);
                    if (Creature* insect = me->SummonCreature(NPC_CORRUPTED_VERMIN_DECAY, place,
                        TEMPSUMMON_TIMED_DESPAWN, 12000))
                    {
                        MakeProp(insect);
                        SendAction(insect, ACTION_START);
                    }
                }
                events.ScheduleEvent(EVENT_PUTRID_SWARM, 30s);
                break;
            default:
                break;
        }
    }
};

// An insect that creeps about until it is told to swell; then it bursts three times.
struct npc_nythendra_corrupted_vermin_dc : public ScriptedAI
{
    npc_nythendra_corrupted_vermin_dc(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetSpeed(MOVE_WALK, 0.5f);
        me->GetMotionMaster()->MoveRandom(5.0f);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_START || _bursts)
            return;

        _bursts = BurstsPerInsect;
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        me->SetControlled(true, UNIT_STATE_ROOT);
        me->CastSpell(me, SPELL_SWELL, true);
        _timer = 2000;
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*schoolMask*/) override
    {
        damage = uint32(SpareBot(victim, int32(damage), 6));
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SpellFor(me, SPELL_BURST_OF_CORRUPTION) || !IsHeroic() || !target->IsPlayer())
            return;

        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* nythendra = FindCreature(instance, DATA_NYTHENDRA))
                if (nythendra->IsInCombat())
                    AddStack(nythendra, target, SPELL_INFESTED);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_bursts)
            return;

        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        bool const isOfDecay = me->GetEntry() == NPC_CORRUPTED_VERMIN_DECAY;
        me->CastSpell(me, isOfDecay ? SPELL_PUTRID_SWARM_BURST : SPELL_BURST_OF_CORRUPTION, true);
        _timer = isOfDecay ? 2000 : 1000;
        if (!--_bursts)
        {
            _bursts = 0;
            me->DespawnOrUnsummon(500ms);
        }
    }

private:
    uint32 _timer = 0;
    uint8 _bursts = 0;
};

void AddSC_dc_boss_nythendra()
{
    RegisterNightmareCreatureAI(boss_nythendra_dc);
    RegisterNightmareCreatureAI(npc_nythendra_gelatinized_decay_dc);
    RegisterNightmareCreatureAI(npc_nythendra_corrupted_vermin_dc);
}
