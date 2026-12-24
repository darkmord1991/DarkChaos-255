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
 * Neltharion's Lair (map 1458): Naraxas.
 *
 * Follows boss_naraxas.cpp of LegionCore Reforged and, for a place, HavenCore (both GPL-2.0-or-later like
 * TrinityCore, on which they rest).
 *
 *   boss_naraxas_dc                    creature 91005
 *   npc_nl_wormspeaker_devout          creature 101075
 *
 * DC deltas vs Reforged:
 *   * She has no seats: 3.3.5 lacks her vehicle. Whoever stands within 15 yards when the Spiked Tongue is cast out is
 *     gripped and eaten for five seconds where they stand, a bot for three; farther away the tongue misses.
 *   * The tongue comes by time, every 52 seconds: a creature has no energy on 3.3.5.
 *   * She eats a Wormspeaker five seconds after it has reached her, by script.
 *   * Heroic: the rocks of the crowd fly from her side; the crowd itself is not there.
 *   * The slow that her bile puts on the Wormspeakers and the achievement are left out.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "neltharions_lair_dc.h"

namespace NeltharionsLair::Naraxas
{
enum Texts
{
    EMOTE_WORMSPEAKERS              = 0,
    EMOTE_SPIKED_TONGUE             = 1,

    SAY_DEVOUT_AGGRO                = 0,
    SAY_DEVOUT_OFFERS               = 1
};

enum Spells
{
    SPELL_PUTRID_SKIES              = 198963,
    SPELL_FRENZY                    = 199775,
    SPELL_RANCID_MAW                = 205549,
    SPELL_RANCID_MAW_POOL           = 188493,
    SPELL_TOXIC_RETCH               = 210150,
    SPELL_TOXIC_RETCH_POOL          = 210159,
    SPELL_SPIKED_TONGUE             = 199176,
    SPELL_SPIKED_TONGUE_CHANNEL     = 199178,
    SPELL_DEVOURING                 = 199705,
    SPELL_RAVENOUS                  = 199246,
    SPELL_DEVOUR_FANATIC            = 216797,

    // Heroic
    SPELL_HURLING_ROCKS             = 217011,

    SPELL_FANATICS_SACRIFICE        = 209906
};

enum Events
{
    EVENT_RANCID_MAW                = 1,
    EVENT_TOXIC_RETCH,
    EVENT_WORMSPEAKERS,
    EVENT_SPIKED_TONGUE,
    EVENT_HURLING_ROCKS
};

enum Actions
{
    ACTION_COME                     = 1,            // + the side
    ACTION_FEED                     = 10
};

float const TongueReach             = 15.0f;
uint8 const PoolCount               = 12;

// For each of the two: where it stands above, where it lands, where it kneels before her.
std::array<std::array<Position, 3>, 2> const DevoutPlaces =
{{
    {{ { 3045.07f, 1807.39f, -44.13f, 3.54f }, { 3033.45f, 1791.01f, -61.25f, 2.44f },
       { 2995.22f, 1808.65f, -61.29f, 1.82f } }},
    {{ { 3049.80f, 1802.00f, -45.50f, 3.35f }, { 3024.77f, 1802.29f, -60.10f, 2.44f },
       { 3009.69f, 1826.31f, -60.35f, 3.08f } }}
}};

struct boss_naraxas_dc : public NLBossAI
{
    boss_naraxas_dc(Creature* creature) : NLBossAI(creature, DATA_NARAXAS, 50.0f)
    {
        me->SetCombatMovement(false);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void ResetFight() override
    {
        me->SetControlled(true, UNIT_STATE_ROOT);
        me->RemoveAurasDueToSpell(SPELL_FRENZY);
        me->RemoveAurasDueToSpell(SPELL_RAVENOUS);
        _isFrenzied = false;
        _empty = 0;
        _eaten.Clear();
    }

    void StartFight(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_WORMSPEAKERS, 7s);
        events.ScheduleEvent(EVENT_RANCID_MAW, 9s);
        events.ScheduleEvent(EVENT_TOXIC_RETCH, 13s);
        events.ScheduleEvent(EVENT_SPIKED_TONGUE, 50s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_HURLING_ROCKS, 10s);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_FEED && me->IsAlive() && me->IsInCombat())
            DoCastSelf(SPELL_RAVENOUS, true);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damagetype,
        SpellSchoolMask damageSchoolMask) override
    {
        NLBossAI::DamageTaken(attacker, damage, damagetype, damageSchoolMask);
        if (!_isFrenzied && me->IsInCombat() && me->HealthBelowPctDamaged(20, damage))
        {
            _isFrenzied = true;
            DoCastSelf(SPELL_FRENZY, true);
        }
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        NLBossAI::OnSpellCast(spellInfo);

        switch (spellInfo->Id)
        {
            case SPELL_RANCID_MAW:
            {
                std::list<Unit*> targets;
                SelectTargetList(targets, 2, SelectTargetMethod::Random, 0, 100.0f, true);
                for (Unit* target : targets)
                    DoCast(target, SPELL_RANCID_MAW_POOL, true);
                break;
            }
            case SPELL_TOXIC_RETCH:
                for (uint8 i = 0; i < PoolCount; ++i)
                {
                    Position const spot = me->GetNearPosition(frand(10.0f, 22.0f), frand(-2.0f, 2.0f));
                    me->CastSpell(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(),
                        SPELL_TOXIC_RETCH_POOL, true);
                }
                break;
            case SPELL_SPIKED_TONGUE:
                Swallow();
                break;
            default:
                break;
        }
    }

    // She has eaten. Only a meal that was still alive at its end makes her stronger.
    void OnChannelFinished(SpellInfo const* spellInfo) override
    {
        NLBossAI::OnChannelFinished(spellInfo);

        if (spellInfo->Id == SPELL_DEVOURING && !_eaten.IsEmpty())
        {
            _eaten.Clear();
            DoCastSelf(SPELL_RAVENOUS, true);
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_RANCID_MAW:
                DoCastSelf(SPELL_RANCID_MAW);
                events.ScheduleEvent(EVENT_RANCID_MAW, 18s);
                break;
            case EVENT_TOXIC_RETCH:
                DoCastSelf(SPELL_TOXIC_RETCH);
                events.ScheduleEvent(EVENT_TOXIC_RETCH, 14s);
                break;
            case EVENT_WORMSPEAKERS:
                SayToMap(me, EMOTE_WORMSPEAKERS);
                for (uint8 i = 0; i < DevoutPlaces.size(); ++i)
                    if (Creature* devout = me->SummonCreature(NPC_WORMSPEAKER_DEVOUT, DevoutPlaces[i][0],
                        TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                        if (devout->IsAIEnabled)
                            devout->AI()->DoAction(ACTION_COME + i);
                events.ScheduleEvent(EVENT_WORMSPEAKERS, 64s);
                break;
            case EVENT_SPIKED_TONGUE:
                if (Unit* victim = me->GetVictim())
                {
                    SayToMap(me, EMOTE_SPIKED_TONGUE, victim);
                    _eaten = victim->GetGUID();
                    DoCastSelf(SPELL_SPIKED_TONGUE);
                }
                events.ScheduleEvent(EVENT_SPIKED_TONGUE, 52s);
                break;
            case EVENT_HURLING_ROCKS:
                if (Unit* target = RandomTarget(100.0f, true))
                    DoCast(target, SPELL_HURLING_ROCKS, true);
                events.ScheduleEvent(EVENT_HURLING_ROCKS, 5s);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        // Rooted as she is she spits at everybody when nobody stands before her.
        if (me->IsInCombat() && !me->HasUnitState(UNIT_STATE_CASTING))
        {
            Unit const* victim = me->GetVictim();
            if (victim && !me->IsWithinMeleeRange(victim))
            {
                _empty += diff;
                if (_empty >= 2500)
                {
                    _empty = 0;
                    DoCastSelf(SPELL_PUTRID_SKIES);
                }
            }
            else
                _empty = 0;
        }

        NLBossAI::UpdateAI(diff);
    }

private:
    void Swallow()
    {
        Unit* target = ObjectAccessor::GetUnit(*me, _eaten);
        if (!target || !target->IsAlive() || !me->IsWithinDist3d(target, TongueReach + me->GetCombatReach()))
        {
            _eaten.Clear();
            return;
        }

        DoCast(target, SPELL_DEVOURING, true);
        if (IsBot(target))
            if (Aura* devouring = target->GetAura(SPELL_DEVOURING, me->GetGUID()))
                devouring->SetDuration(3000);
    }

    ObjectGuid _eaten;
    uint32 _empty = 0;
    bool _isFrenzied = false;
};

// It leaps down, kneels before her and is eaten after five seconds. Whoever kills it before that spares the group one
// more stack of her strength.
struct npc_nl_wormspeaker_devout : public ScriptedAI
{
    enum
    {
        POINT_LANDED                    = 1,
        POINT_ALTAR
    };

    npc_nl_wormspeaker_devout(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void DoAction(int32 action) override
    {
        _side = action - ACTION_COME == 0 ? 0 : 1;
        me->SetHomePosition(DevoutPlaces[_side][2]);
        if (!_side)
            SayToMap(me, SAY_DEVOUT_AGGRO);
        DoZoneInCombat();

        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            me->GetMotionMaster()->MoveJump(DevoutPlaces[_side][1], 15.0f, 15.0f, POINT_LANDED);
        });

        // Should the end of a way never be told, the next step comes all the same.
        scheduler.Schedule(5s, [this](TaskContext /*context*/)
        {
            GoToAltar();
        });
        scheduler.Schedule(25s, [this](TaskContext /*context*/)
        {
            Offer();
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_LANDED)
            scheduler.Schedule(1s, [this](TaskContext /*context*/)
            {
                GoToAltar();
            });
        else if (type == POINT_MOTION_TYPE && id == POINT_ALTAR)
            Offer();
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void GoToAltar()
    {
        if (_isWalking)
            return;

        _isWalking = true;
        me->GetMotionMaster()->MovePoint(POINT_ALTAR, DevoutPlaces[_side][2]);
    }

    void Offer()
    {
        if (_isOffered)
            return;

        _isOffered = true;
        SayToMap(me, SAY_DEVOUT_OFFERS);
        DoCastSelf(SPELL_FANATICS_SACRIFICE, true);

        scheduler.Schedule(5s, [this](TaskContext context)
        {
            InstanceScript* instance = me->GetInstanceScript();
            Creature* naraxas = instance ? instance->GetCreature(DATA_NARAXAS) : nullptr;
            if (!naraxas || !naraxas->IsAlive() || !naraxas->IsInCombat())
            {
                me->DespawnOrUnsummon();
                return;
            }

            // She has only one mouth.
            if (naraxas->HasUnitState(UNIT_STATE_CASTING))
            {
                context.Repeat(1s);
                return;
            }

            naraxas->CastSpell(me, SPELL_DEVOUR_FANATIC, false);
            scheduler.Schedule(1300ms, [this](TaskContext /*context*/)
            {
                if (InstanceScript* lair = me->GetInstanceScript())
                    if (Creature* mother = lair->GetCreature(DATA_NARAXAS))
                        if (mother->IsAIEnabled)
                            mother->AI()->DoAction(ACTION_FEED);
                me->KillSelf();
                me->DespawnOrUnsummon(1s);
            });
        });
    }

    uint8 _side = 0;
    bool _isWalking = false;
    bool _isOffered = false;
};
}

void AddSC_boss_naraxas_dc()
{
    using namespace NeltharionsLair;
    using namespace NeltharionsLair::Naraxas;

    RegisterNLCreatureAI(boss_naraxas_dc);
    RegisterNLCreatureAI(npc_nl_wormspeaker_devout);
}
