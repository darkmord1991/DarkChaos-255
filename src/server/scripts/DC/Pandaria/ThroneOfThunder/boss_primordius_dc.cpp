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
 * Throne of Thunder (map 1098): Primordius.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/ThroneOfThunder/boss_primordius.cpp at
 * 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_primordius                    creature 69017
 *   npc_primordius_living_fluid        creature 69069
 *   npc_primordius_viscous_horror      creature 69070 (heroic)
 *   spell_primordius_evolution         spell 136209
 *   spell_primordius_strike            spell 136037
 *   spell_primordius_caustic_gas       spell 136216
 *   spell_primordius_acidic_spines     spell 136856
 *   spell_primordius_pustules          spell 140499
 *   spell_primordius_spared            spells 136220, 136231, 136247
 *   spell_primordius_deadly_mutagen    spell 136995 (heroic)
 *   spell_primordius_mutation          spell 136178
 *   spell_primordius_mutation_aura     spells 136180, 136181, 136182, 136183, 136184, 136185, 136186, 136187
 *
 * The fight: Primordius takes little damage from everybody who is not fully mutated. Living fluids crawl to him from
 * the wall. One that reaches him gives him energy, and at 60 he evolves: he gets a new ability, and the oldest goes if
 * he has too many. One that dies leaves a pool. Who steps into it gets a good mutation, with five of them the player
 * turns into a mutated saurok and does full damage to him; from then on the pools do harm. A few fluids leave a
 * volatile pool that creeps to him: it does harm to players and gives him all the energy he needs.
 * Heroic: viscous horrors crawl out of the walls. If one comes close to Primordius, it blows up.
 *
 * DC deltas vs LoA:
 *   * The pools are worked out by this script: there are no area triggers. The picture of MoP's good pool, 136049, does
 *     not show here, so they look like the amber pools of the Heart of Fear. A good pool lasts for a minute, there are
 *     at most 30.
 *   * Bots do not look for pools. A pool that nobody has taken for seven seconds goes to a bot nearby that still needs
 *     mutations. Bots get no bad mutations, volatile pools do nothing to them.
 *   * The additional damage of the fully mutated is not in the aura (3.3.5 has no such effect). His script gives back
 *     what Mutated Abomination takes from their hits; the combat log shows the smaller number.
 *   * Congeal Blood and the damage of Black Blood have no proc in the data: whoever has Malformed Blood hits fluids and
 *     horrors harder with every stack, whoever has Black Blood hits Primordius harder.
 *   * Caustic Gas counts bots outside of the cloud as if they had come to share it.
 *   * A horror that a bot holds takes at most 45 percent of anybody's health when it blows up.
 *   * A mutation that a bot dispels does not take the other mutations with it.
 */

#include "Containers.h"
#include "Creature.h"
#include "EventMap.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "throne_of_thunder_dc.h"
#include <array>
#include <list>

using namespace ThroneOfThunder;
using namespace DCPandariaToT;

namespace
{
enum PrimordiusSpells
{
    SPELL_PRIMORDIAL_STRIKE         = 136037,
    SPELL_MALFORMED_BLOOD           = 136050,       // effect 0 = more damage to fluids and horrors, per stack
    SPELL_MUTATED_ABOMINATION       = 140544,
    SPELL_EVOLUTION                 = 136209,

    // What he can evolve
    SPELL_VENTRAL_SACS              = 136210,
    SPELL_GAS_BLADDER               = 136215,
    SPELL_ACIDIC_SPINES             = 136218,
    SPELL_PATHOGEN_GLANDS           = 136225,
    SPELL_METABOLIC_BOOST           = 136245,
    SPELL_ERUPTING_PUSTULES         = 136246,

    SPELL_CAUSTIC_GAS               = 136216,
    SPELL_ACIDIC_SPINES_MISSILE     = 136219,
    SPELL_VOLATILE_PATHOGEN         = 136228,
    SPELL_PUSTULE_PLAYER            = 136248,
    SPELL_PUSTULE_RANDOM            = 136249,

    // Pools
    SPELL_MUTATION                  = 136178,
    SPELL_FULLY_MUTATED             = 140546,
    SPELL_VOLATILE_MUTATION         = 140508,       // effect 1 = its damage
    SPELL_VOLATILE_MUTATION_BOSS    = 140509,       // heals him
    SPELL_VOLATILE_POOL             = 140506,       // only its looks
    SPELL_BUBBLING_AMBER            = 125719,       // of the Heart of Fear, only its looks

    // Heroic
    SPELL_BLACK_BLOOD               = 137000,       // effect 0 = more damage to Primordius, per stack
    SPELL_DEADLY_MUTAGEN            = 136995
};

enum PrimordiusTexts
{
    TALK_INTRO_1                    = 0,
    TALK_INTRO_2                    = 1,
    TALK_INTRO_3                    = 2,
    TALK_AGGRO                      = 3,
    TALK_EVOLVE                     = 4,
    TALK_DEATH                      = 5,
    TALK_VENTRAL_SACS               = 6,
    TALK_GAS_BLADDER                = 7,
    TALK_ACIDIC_SPINES              = 8,
    TALK_PATHOGEN_GLANDS            = 9,
    TALK_METABOLIC_BOOST            = 10,
    TALK_ERUPTING_PUSTULES          = 11
};

enum PrimordiusMisc
{
    FULL_ENERGY                     = 60,
    FULL_MUTATION                   = 5,
    MAX_FLUIDS                      = 40,
    MAX_HORRORS                     = 5,
    MAX_POOLS                       = 30,

    // In steps of half a second
    POOL_LIFETIME                   = 120,
    POOL_GOES_TO_BOT                = 14
};

Position const Center               = { 5592.5f, 4655.6f, 55.78f, 0.0f };
float const RoomRadius              = 80.0f;
float const FloorRadius             = 64.0f;        // to the two gates
float const PoolRadius              = 2.5f;
float const VolatilePoolRadius      = 3.5f;
float const BotPoolRadius           = 30.0f;

// Where the fluids and the horrors come out of the wall
std::array<Position, 10> const WallHoles =
{{
    { 5660.93f, 4656.45f, 55.5f, 3.11f },
    { 5650.32f, 4689.80f, 55.5f, 3.63f },
    { 5625.53f, 4713.48f, 55.5f, 4.14f },
    { 5558.88f, 4714.05f, 55.5f, 5.21f },
    { 5535.07f, 4689.18f, 55.5f, 5.77f },
    { 5525.79f, 4656.12f, 55.5f, 0.02f },
    { 5534.91f, 4622.80f, 55.5f, 0.51f },
    { 5558.42f, 4597.41f, 55.5f, 1.00f },
    { 5626.21f, 4597.70f, 55.5f, 2.09f },
    { 5650.92f, 4622.36f, 55.5f, 2.61f }
}};

struct Ability
{
    uint32 Spell;
    uint8 Talk;
};

std::array<Ability, 6> const Abilities =
{{
    { SPELL_VENTRAL_SACS,      TALK_VENTRAL_SACS      },
    { SPELL_GAS_BLADDER,       TALK_GAS_BLADDER       },
    { SPELL_ACIDIC_SPINES,     TALK_ACIDIC_SPINES     },
    { SPELL_PATHOGEN_GLANDS,   TALK_PATHOGEN_GLANDS   },
    { SPELL_METABOLIC_BOOST,   TALK_METABOLIC_BOOST   },
    { SPELL_ERUPTING_PUSTULES, TALK_ERUPTING_PUSTULES }
}};

// Keen Eyesight, Improved Synapses, Thick Bones, Clear Mind
std::array<uint32, 4> const GoodMutations = {{ 136180, 136182, 136184, 136186 }};
// Impaired Eyesight, Dulled Synapses, Fragile Bones, Clouded Mind
std::array<uint32, 4> const BadMutations  = {{ 136181, 136183, 136185, 136187 }};

uint32 CountGoodMutations(Unit const* unit)
{
    uint32 count = 0;
    for (uint32 spellId : GoodMutations)
        if (Aura const* aura = unit->GetAura(spellId))
            count += aura->GetStackAmount();

    return count;
}

// Another good mutation would not help any more.
bool IsMutated(Unit const* unit)
{
    return unit->HasAura(SPELL_FULLY_MUTATED) || CountGoodMutations(unit) >= FULL_MUTATION;
}

void AddBadMutation(Unit* unit)
{
    unit->CastSpell(unit, Acore::Containers::SelectRandomContainerElement(BadMutations), true);
}

// What the stacks of an aura on the attacker add to one of its hits
uint32 GetBloodDamage(Unit* attacker, uint32 spellId, DamageEffectType type)
{
    if (!attacker || type == DOT || type == NODAMAGE || type == SELF_DAMAGE)
        return 0;

    Aura const* aura = GetAuraFor(attacker, spellId);
    return aura ? uint32(aura->GetStackAmount() * ValueOf(attacker, spellId)) : 0;
}
}

struct boss_primordius : public BossAI
{
    boss_primordius(Creature* creature) : BossAI(creature, DATA_PRIMORDIUS)
    {
        me->setPowerType(POWER_ENERGY);
        me->SetMaxPower(POWER_ENERGY, FULL_ENERGY);
        me->SetRegeneratingPower(false);
    }

    enum Events
    {
        EVENT_STRIKE = 1,
        EVENT_MALFORMED_BLOOD,
        EVENT_CAUSTIC_GAS,
        EVENT_PATHOGEN,
        EVENT_EVOLVE,

        // They go on during a cast
        EVENT_CHECK_ROOM,
        EVENT_BERSERK,
        EVENT_ENERGY,
        EVENT_FLUIDS,
        EVENT_HORROR,
        EVENT_POOLS
    };

    void Reset() override
    {
        _Reset();
        Forget();
        ClearPlayers();
        me->SetPower(POWER_ENERGY, 0);
        RemoveAuraFor(me, SPELL_EVOLUTION);
        RemoveAuraFor(me, SPELL_MUTATED_ABOMINATION);
        me->RemoveAurasDueToSpell(SPELL_BERSERK);
        for (Ability const& ability : Abilities)
            RemoveAuraFor(me, ability.Spell);

        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_START_INTRO || me->IsEngaged())
            return;

        instance->SetData(DATA_PRIMORDIUS_EVENT, DONE);
        DCPandaria::SayIfText(me, TALK_INTRO_1);
        DCPandaria::SayIfText(me, TALK_INTRO_2, nullptr, 7s);
        DCPandaria::SayIfText(me, TALK_INTRO_3, nullptr, 17s);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        if (!me->IsEngaged())
            return;

        instance->SetData(DATA_PRIMORDIUS_EVENT, DONE);
        DCPandaria::SayIfText(me, TALK_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DoCastSelf(SPELL_MUTATED_ABOMINATION, true);

        events.ScheduleEvent(EVENT_STRIKE, 10s, 15s);
        events.ScheduleEvent(EVENT_MALFORMED_BLOOD, 15s);
        _roomEvents.ScheduleEvent(EVENT_CHECK_ROOM, 2s);
        _roomEvents.ScheduleEvent(EVENT_BERSERK, GetTimeLimit(me->GetMap(), 8min));
        _roomEvents.ScheduleEvent(EVENT_ENERGY, 1500ms);
        _roomEvents.ScheduleEvent(EVENT_FLUIDS, 3s);
        _roomEvents.ScheduleEvent(EVENT_POOLS, 500ms);
        if (IsHeroic())
            _roomEvents.ScheduleEvent(EVENT_HORROR, 11s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DCPandaria::SayIfText(me, TALK_DEATH);
        _JustDied();
        Forget();
        ClearPlayers();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask /*school*/) override
    {
        if (!attacker || !damage)
            return;

        damage += GetBloodDamage(attacker, SPELL_BLACK_BLOOD, type);

        // Whoever is fully mutated, and the pets, do as much damage as if he did not have his skin.
        Unit const* owner = attacker->GetCharmerOrOwnerPlayerOrPlayerItself();
        if (owner && owner->HasAura(SPELL_FULLY_MUTATED))
            if (AuraEffect const* skin = me->GetAuraEffect(SpellFor(me, SPELL_MUTATED_ABOMINATION), EFFECT_0))
                if (skin->GetAmount() > -100 && skin->GetAmount() < 0)
                    damage = uint32(uint64(damage) * 100 / uint32(100 + skin->GetAmount()));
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

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_STRIKE:
                DoCastVictim(SPELL_PRIMORDIAL_STRIKE);
                events.Repeat(Paced(20s), Paced(25s));
                break;
            case EVENT_MALFORMED_BLOOD:
                DoCastVictim(SPELL_MALFORMED_BLOOD);
                events.Repeat(Paced(15s));
                break;
            case EVENT_CAUSTIC_GAS:
                DoCastSelf(SPELL_CAUSTIC_GAS);
                events.Repeat(Paced(12s), Paced(17s));
                break;
            case EVENT_PATHOGEN:
                if (Player* target = PickFarFighter(me, Center, RoomRadius))
                    DoCast(target, SPELL_VOLATILE_PATHOGEN);

                events.Repeat(Paced(25s));
                break;
            case EVENT_EVOLVE:
                DoCastSelf(SPELL_EVOLUTION);
                break;
            default:
                break;
        }
    }

    // For the scripts of his spells and creatures

    void GainEnergy(int32 energy)
    {
        me->SetPower(POWER_ENERGY, std::min<int32>(me->GetPower(POWER_ENERGY) + energy, FULL_ENERGY));
    }

    // The end of his cast: a new ability takes the place of the oldest.
    void Evolve()
    {
        me->SetPower(POWER_ENERGY, 0);
        DCPandaria::SayIfText(me, TALK_EVOLVE);

        std::vector<uint32> choices;
        for (uint32 i = 0; i < Abilities.size(); ++i)
            if (std::find(_abilities.begin(), _abilities.end(), i) == _abilities.end())
                choices.push_back(i);

        if (_abilities.size() >= (IsHeroic() ? 4u : 3u))
        {
            LoseAbility(_abilities.front());
            _abilities.erase(_abilities.begin());
        }

        uint32 const choice = Acore::Containers::SelectRandomContainerElement(choices);
        _abilities.push_back(choice);
        DoCastSelf(Abilities[choice].Spell, true);
        DCPandaria::SayIfText(me, Abilities[choice].Talk);
        if (Abilities[choice].Spell == SPELL_GAS_BLADDER)
            events.RescheduleEvent(EVENT_CAUSTIC_GAS, 10s);
        else if (Abilities[choice].Spell == SPELL_PATHOGEN_GLANDS)
            events.RescheduleEvent(EVENT_PATHOGEN, 5s);
    }

    void AddPool(Position const& place, bool isVolatile)
    {
        if (_pools.size() >= MAX_POOLS)
        {
            // The oldest good one
            auto itr = std::find_if(_pools.begin(), _pools.end(), [](Pool const& pool) { return !pool.IsVolatile; });
            if (itr == _pools.end())
                itr = _pools.begin();

            DryOut(*itr);
            _pools.erase(itr);
        }

        Creature* prop = me->SummonCreature(NPC_PRIMORDIUS_STALKER, place.GetPositionX(), place.GetPositionY(),
            Center.GetPositionZ(), 0.0f, TEMPSUMMON_MANUAL_DESPAWN);
        if (!prop)
            return;

        MakeProp(prop);
        if (isVolatile)
            ShowPool(prop, SPELL_VOLATILE_POOL, VolatilePoolRadius);
        else
            ShowPool(prop, SPELL_BUBBLING_AMBER, PoolRadius);

        Pool pool;
        pool.Prop = prop->GetGUID();
        pool.IsVolatile = isVolatile;
        pool.Portions = Is25ManRaid() ? 3 : 1;
        _pools.push_back(pool);
    }

private:
    struct Pool
    {
        ObjectGuid Prop;
        bool IsVolatile = false;
        uint32 Portions = 1;
        uint32 Steps = 0;
        std::vector<ObjectGuid> Takers;
    };

    void ExecuteRoomEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_CHECK_ROOM:
                if (IsWipe(me->GetMap(), Center, RoomRadius))
                {
                    EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                    return;
                }

                FetchBots();
                _roomEvents.Repeat(2s);
                break;
            case EVENT_BERSERK:
                DoCastSelf(SPELL_BERSERK, true);
                break;
            case EVENT_ENERGY:
                GainEnergy(1);
                if (me->GetPower(POWER_ENERGY) >= FULL_ENERGY && !me->HasUnitState(UNIT_STATE_CASTING))
                    events.RescheduleEvent(EVENT_EVOLVE, 1ms);

                _isSlowTurn = !_isSlowTurn;
                _roomEvents.Repeat(_isSlowTurn ? 1500ms : 800ms);
                break;
            case EVENT_FLUIDS:
                if (CountSummons(NPC_LIVING_FLUID) + WallHoles.size() <= MAX_FLUIDS)
                    for (Position const& hole : WallHoles)
                        me->SummonCreature(NPC_LIVING_FLUID, hole, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);

                _roomEvents.Repeat(14s);
                break;
            case EVENT_HORROR:
                if (CountSummons(NPC_VISCOUS_HORROR) < MAX_HORRORS)
                    me->SummonCreature(NPC_VISCOUS_HORROR, GetFarHole(), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 6000);

                _roomEvents.Repeat(30s);
                break;
            case EVENT_POOLS:
                _roomEvents.Repeat(500ms);
                StepPools();
                break;
            default:
                break;
        }
    }

    // What the script itself remembers of a fight
    void Forget()
    {
        _roomEvents.Reset();
        _abilities.clear();
        _pools.clear();
        _isSlowTurn = false;
    }

    void ClearPlayers()
    {
        for (uint32 spellId : GoodMutations)
            RemoveAuraFromPlayers(me, spellId);
        for (uint32 spellId : BadMutations)
            RemoveAuraFromPlayers(me, spellId);
        for (uint32 spellId : { SPELL_FULLY_MUTATED, SPELL_MALFORMED_BLOOD, SPELL_BLACK_BLOOD,
            SPELL_VOLATILE_PATHOGEN })
            RemoveAuraFromPlayers(me, spellId);
    }

    // Metabolic Boost makes him faster.
    Milliseconds Paced(Milliseconds time) const
    {
        return HasAuraFor(me, SPELL_METABOLIC_BOOST) ? time * 4 / 5 : time;
    }

    // Bots that were behind the gates when they closed
    void FetchBots()
    {
        for (Player* player : GetFighters(me->GetMap(), Center, 130.0f))
            if (IsBot(player) && player->GetExactDist2d(&Center) > FloorRadius + 4.0f
                && std::abs(player->GetPositionZ() - Center.GetPositionZ()) < 25.0f &&
                    !player->GetMovementMgr().IsBeingTeleported())
            {
                Position const place = PointFrom(Center, 40.0f, Center.GetAngle(player));
                player->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ() + 0.5f,
                    player->GetOrientation());
            }
    }

    uint32 CountSummons(uint32 entry) const
    {
        uint32 count = 0;
        for (ObjectGuid const& guid : summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->GetEntry() == entry && summon->IsAlive())
                    ++count;

        return count;
    }

    // A horror must not come out of the wall right beside him.
    Position GetFarHole() const
    {
        std::vector<Position> holes;
        for (Position const& hole : WallHoles)
            if (me->GetExactDist2d(&hole) > 45.0f)
                holes.push_back(hole);

        return holes.empty() ? WallHoles[urand(0, uint32(WallHoles.size()) - 1)]
            : Acore::Containers::SelectRandomContainerElement(holes);
    }

    void LoseAbility(uint32 ability)
    {
        uint32 const spellId = Abilities[ability].Spell;
        RemoveAuraFor(me, spellId);
        if (spellId == SPELL_GAS_BLADDER)
            events.CancelEvent(EVENT_CAUSTIC_GAS);
        else if (spellId == SPELL_PATHOGEN_GLANDS)
            events.CancelEvent(EVENT_PATHOGEN);
    }

    void DryOut(Pool const& pool)
    {
        if (Creature* prop = ObjectAccessor::GetCreature(*me, pool.Prop))
            prop->DespawnOrUnsummon();
    }

    void StepPools()
    {
        std::vector<Player*> const fighters = GetFighters(me->GetMap(), Center, RoomRadius);

        // A pool's end calls no code that adds or takes away others.
        for (std::size_t i = 0; i < _pools.size();)
        {
            Creature* prop = ObjectAccessor::GetCreature(*me, _pools[i].Prop);
            bool isOver = !prop;
            if (prop)
            {
                ++_pools[i].Steps;
                isOver = _pools[i].IsVolatile ? StepVolatilePool(prop, _pools[i], fighters)
                    : StepGoodPool(prop, _pools[i], fighters);
            }

            if (isOver)
            {
                DryOut(_pools[i]);
                _pools.erase(_pools.begin() + i);
            }
            else
                ++i;
        }
    }

    // Returns true if the pool is used up.
    bool StepGoodPool(Creature* prop, Pool& pool, std::vector<Player*> const& fighters)
    {
        Player* nearBot = nullptr;
        for (Player* player : fighters)
        {
            if (!player->IsAlive() || std::find(pool.Takers.begin(), pool.Takers.end(), player->GetGUID())
                != pool.Takers.end())
                continue;

            bool const isBot = IsBot(player);
            if (isBot && (IsMutated(player) || player->HealthBelowPct(40)))
                continue;

            float const distance = player->GetExactDist2d(prop);
            if (distance <= PoolRadius)
            {
                if (TakePortion(pool, player))
                    return true;
            }
            else if (isBot && distance <= BotPoolRadius
                && (!nearBot || distance < nearBot->GetExactDist2d(prop)))
                nearBot = player;
        }

        if (nearBot && nearBot->IsAlive() && pool.Steps >= POOL_GOES_TO_BOT && TakePortion(pool, nearBot))
            return true;

        return pool.Steps >= POOL_LIFETIME;
    }

    bool TakePortion(Pool& pool, Player* player)
    {
        player->CastSpell(player, SPELL_MUTATION, true);
        pool.Takers.push_back(player->GetGUID());
        return pool.Takers.size() >= pool.Portions;
    }

    // Returns true if the pool has reached him.
    bool StepVolatilePool(Creature* prop, Pool& pool, std::vector<Player*> const& fighters)
    {
        if (prop->GetExactDist2d(me) <= 4.0f)
        {
            DoCastSelf(SPELL_VOLATILE_MUTATION_BOSS, true);
            GainEnergy(FULL_ENERGY);
            return true;
        }

        if (pool.Steps % 4 == 1)
        {
            prop->SetSpeed(MOVE_RUN, 0.12f);
            prop->SetSpeed(MOVE_WALK, 0.34f);
            prop->SetSpeed(MOVE_FLIGHT, 0.12f);
            prop->GetMotionMaster()->MovePoint(0, me->GetPosition(), FORCED_MOVEMENT_NONE, 0.0f, false);
        }

        // Once in a second
        if (pool.Steps % 2)
            return false;

        for (Player* player : fighters)
            if (player->IsAlive() && !IsBot(player) && player->GetExactDist2d(prop) <= VolatilePoolRadius)
            {
                AddBadMutation(player);
                StrikeWith(me, player, SPELL_VOLATILE_MUTATION, 1.0f, EFFECT_1);
            }

        return false;
    }

    EventMap _roomEvents;
    std::vector<uint32> _abilities;     // the oldest first
    std::vector<Pool> _pools;
    bool _isSlowTurn = false;
};

namespace
{
// His script, as long as he fights
boss_primordius* GetPrimordius(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    Creature* primordius = instance ? instance->GetCreature(DATA_PRIMORDIUS) : nullptr;
    return primordius && primordius->IsEngaged() ? CAST_AI(boss_primordius, primordius->AI()) : nullptr;
}

// Of an area around him: up to the given number of players, and the ones away from him first if there are enough
void KeepFarPlayers(Unit* caster, std::list<WorldObject*>& targets, uint32 count)
{
    targets.remove_if([](WorldObject const* target) { return !target->IsPlayer(); });

    std::list<WorldObject*> distant;
    for (WorldObject* target : targets)
        if (!caster->IsWithinMeleeRange(target->ToPlayer()) && !IsTank(target->ToPlayer()))
            distant.push_back(target);

    if (distant.size() >= count)
        targets = distant;

    if (targets.size() > count)
        Acore::Containers::RandomResize(targets, count);
}
}

// 69069 - crawls to Primordius and does not defend itself
struct npc_primordius_living_fluid : public ScriptedAI
{
    npc_primordius_living_fluid(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetWalk(true);
        DoZoneInCombat();
        _isVolatile = roll_chance_i(IsHeroic() ? 10 : 8);
    }

    // Primordius clears it away.
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask /*school*/) override
    {
        damage += GetBloodDamage(attacker, SPELL_MALFORMED_BLOOD, type);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (boss_primordius* primordius = GetPrimordius(me))
            primordius->AddPool(me->GetPosition(), _isVolatile);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_isAbsorbed)
            return;

        if (_stepTimer > diff)
        {
            _stepTimer -= diff;
            return;
        }

        _stepTimer = 500;
        boss_primordius* primordius = GetPrimordius(me);
        if (!primordius)
            return;

        Creature const* goal = primordius->me;
        if (me->GetExactDist2d(goal) < 5.1f)
        {
            _isAbsorbed = true;
            me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
            primordius->GainEnergy(1);
            me->DespawnOrUnsummon(200ms);
        }
        else if (!me->isMoving() || _goal.GetExactDist2d(goal) > 3.0f)
        {
            _goal = goal->GetPosition();
            me->GetMotionMaster()->MovePoint(0, _goal);
        }
    }

private:
    uint32 _stepTimer = 1000;
    Position _goal;
    bool _isVolatile = false;
    bool _isAbsorbed = false;
};

// 69070 - blows up if it comes close to Primordius
struct npc_primordius_viscous_horror : public ScriptedAI
{
    npc_primordius_viscous_horror(Creature* creature) : ScriptedAI(creature) { }

    enum Events
    {
        EVENT_BLACK_BLOOD = 1,
        EVENT_CHECK_DISTANCE
    };

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoZoneInCombat();
        _events.ScheduleEvent(EVENT_BLACK_BLOOD, 15s);
        _events.ScheduleEvent(EVENT_CHECK_DISTANCE, 500ms);
    }

    // Primordius clears it away at the end; until then it looks for somebody else.
    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (GetPrimordius(me))
            DoZoneInCombat();
        else
            me->DespawnOrUnsummon(1s);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask /*school*/) override
    {
        damage += GetBloodDamage(attacker, SPELL_MALFORMED_BLOOD, type);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);
        switch (_events.ExecuteEvent())
        {
            case EVENT_BLACK_BLOOD:
                DoCastVictim(SPELL_BLACK_BLOOD);
                _events.Repeat(15s);
                break;
            case EVENT_CHECK_DISTANCE:
                if (boss_primordius* primordius = GetPrimordius(me))
                    if (me->GetExactDist2d(primordius->me) <= 8.0f)
                    {
                        DoCastSelf(SPELL_DEADLY_MUTAGEN, true);
                        return;
                    }

                _events.Repeat(500ms);
                break;
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
};

// 136209 - Evolution
class spell_primordius_evolution : public SpellScript
{
    PrepareSpellScript(spell_primordius_evolution);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        if (boss_primordius* primordius = GetPrimordius(GetCaster()))
            primordius->Evolve();
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_primordius_evolution::HandleScript, EFFECT_1,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 136037 - Primordial Strike: for the tank; bots that stand in front of him do not step aside
class spell_primordius_strike : public SpellScript
{
    PrepareSpellScript(spell_primordius_strike);

    void HandleDamage()
    {
        if (GetHitUnit() != GetCaster()->GetVictim())
            SetHitDamage(SpareBot(GetHitUnit(), GetHitDamage(), 35));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_primordius_strike::HandleDamage);
    }
};

// 136216 - Caustic Gas: everybody in it shares the damage
class spell_primordius_caustic_gas : public SpellScript
{
    PrepareSpellScript(spell_primordius_caustic_gas);

    void SelectTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target) { return !target->IsPlayer(); });

        // Bots should have come closer.
        for (Player* player : GetFighters(GetCaster()->GetMap(), Center, RoomRadius))
            if (IsBot(player) && std::find(targets.begin(), targets.end(), player) == targets.end())
                targets.push_back(player);

        _shares = std::max<int32>(1, int32(targets.size()));
    }

    void HandleDamage()
    {
        SetHitDamage(GetHitDamage() / _shares);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_primordius_caustic_gas::SelectTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnHit += SpellHitFn(spell_primordius_caustic_gas::HandleDamage);
    }

private:
    int32 _shares = 1;
};

// 136856 - Acidic Spines: whom they fly at
class spell_primordius_acidic_spines : public SpellScript
{
    PrepareSpellScript(spell_primordius_acidic_spines);

    void SelectTargets(std::list<WorldObject*>& targets)
    {
        KeepFarPlayers(GetCaster(), targets, GetCaster()->GetMap()->Is25ManRaid() ? 5 : 2);
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_ACIDIC_SPINES_MISSILE, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_primordius_acidic_spines::SelectTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_primordius_acidic_spines::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 140499 - Erupting Pustules: some fly at players, the others anywhere
class spell_primordius_pustules : public SpellScript
{
    PrepareSpellScript(spell_primordius_pustules);

    void SelectTargets(std::list<WorldObject*>& targets)
    {
        KeepFarPlayers(GetCaster(), targets, GetCaster()->GetMap()->Is25ManRaid() ? 7 : 3);
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_PUSTULE_PLAYER, true);
    }

    // The aura has room for two of MoP's six.
    void HandleAfterCast()
    {
        for (uint32 i = 0; i < 4; ++i)
            GetCaster()->CastSpell(GetCaster(), SPELL_PUSTULE_RANDOM, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_primordius_pustules::SelectTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_primordius_pustules::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
        AfterCast += SpellCastFn(spell_primordius_pustules::HandleAfterCast);
    }
};

// 136220, 136231, 136247 - bots stand close together, get all of the spines and pustules and are slow to dispel
class spell_primordius_spared : public SpellScript
{
    PrepareSpellScript(spell_primordius_spared);

    void HandleDamage()
    {
        SetHitDamage(SpareBot(GetHitUnit(), GetHitDamage(), 9));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_primordius_spared::HandleDamage);
    }
};

// 136995 - Deadly Mutagen: a bot does not know that it must keep the horror away from Primordius
class spell_primordius_deadly_mutagen : public SpellScript
{
    PrepareSpellScript(spell_primordius_deadly_mutagen);

    void HandleDamage(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        Unit* holder = GetCaster()->GetVictim();
        if (IsBot(target) || (holder && IsBot(holder)))
            SetHitDamage(std::min<int32>(GetHitDamage(), int32(target->CountPctFromMaxHealth(45))));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_primordius_deadly_mutagen::HandleDamage, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 136178 - Mutation: what a pool does to a player
class spell_primordius_mutation : public SpellScript
{
    PrepareSpellScript(spell_primordius_mutation);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        if (CountGoodMutations(target) >= FULL_MUTATION)
        {
            AddBadMutation(target);
            return;
        }

        target->CastSpell(target, Acore::Containers::SelectRandomContainerElement(GoodMutations), true);
        if (CountGoodMutations(target) < FULL_MUTATION)
            return;

        target->CastSpell(target, SPELL_FULLY_MUTATED, true);
        for (uint32 spellId : GoodMutations)
            Refresh(target, spellId);
        for (uint32 spellId : BadMutations)
            Refresh(target, spellId);
    }

    static void Refresh(Unit* target, uint32 spellId)
    {
        if (Aura* aura = target->GetAura(spellId))
            aura->RefreshDuration();
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_primordius_mutation::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 136180 to 136187 - whoever dispels one mutation takes the others away as well
class spell_primordius_mutation_aura : public AuraScript
{
    PrepareAuraScript(spell_primordius_mutation_aura);

    void HandleDispel(DispelInfo* dispelInfo)
    {
        // Bots dispel whatever they can.
        if (dispelInfo->GetDispeller() && IsBot(dispelInfo->GetDispeller()))
            return;

        for (uint32 spellId : GoodMutations)
            Clear(spellId);
        for (uint32 spellId : BadMutations)
            Clear(spellId);
    }

    void Clear(uint32 spellId)
    {
        if (spellId != GetId())
            GetUnitOwner()->RemoveAurasDueToSpell(spellId);
    }

    void Register() override
    {
        AfterDispel += AuraDispelFn(spell_primordius_mutation_aura::HandleDispel);
    }
};

void AddSC_boss_primordius_dc()
{
    RegisterToTCreatureAI(boss_primordius);
    RegisterToTCreatureAI(npc_primordius_living_fluid);
    RegisterToTCreatureAI(npc_primordius_viscous_horror);
    RegisterSpellScript(spell_primordius_evolution);
    RegisterSpellScript(spell_primordius_strike);
    RegisterSpellScript(spell_primordius_caustic_gas);
    RegisterSpellScript(spell_primordius_acidic_spines);
    RegisterSpellScript(spell_primordius_pustules);
    RegisterSpellScript(spell_primordius_spared);
    RegisterSpellScript(spell_primordius_deadly_mutagen);
    RegisterSpellScript(spell_primordius_mutation);
    RegisterSpellScript(spell_primordius_mutation_aura);
}
