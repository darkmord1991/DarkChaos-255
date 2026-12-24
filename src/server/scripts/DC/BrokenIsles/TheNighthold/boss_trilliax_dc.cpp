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
 * The Nighthold - Trilliax
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheNighthold/boss_trilliax.cpp at 9fa16d1ff). LegionCore is
 * GPL-2.0-or-later.
 *
 *   boss_trilliax                      creature 104288
 *   npc_sludgerax                      creature 112255
 *   npc_trilliax_scrubber              creature 104596
 *
 * An old servant construct with three personalities that take turns. It lies switched off until Sludgerax is dead, who
 * in his turn sleeps until all the slimes of the room are.
 * The Cleaner (45 seconds) throws poisoned cake into the room. Whoever steps on a slice eats it and has the poison;
 * what still lies there when the Cleaner comes back he shoots to pieces, and every piece hits the whole raid. From his
 * second time on he also turns some players into something nobody should stand beside.
 * The Maniac (40 seconds) strikes more often, tears at random players and ties pairs together who must not part. Then
 * he jumps into the middle and turns once round himself with a beam.
 * The Caretaker (15 seconds) harms nobody: he serves a feast that shields who eats it, and calls the scrubbers.
 * Arcane pools leak out of the construct all the time. The scrubbers clean them and the slices away and load themselves
 * up; a full one explodes over the raid unless somebody jumps on it.
 *
 * DC deltas vs LegionCore:
 *   * Pools, food, bonds, beam and scrubbers are worked out by the boss, not by area triggers and scripts of the
 *     spells.
 *   * A pool leaks every eight seconds (heroic six) instead of every three, never under somebody's feet, and has the
 *     look of another spell: Legion draws it with a decal, which 3.3.5 cannot show.
 *   * A full scrubber is touched, not clicked. Its Arcane Armor, which hurts whoever comes close, is not ported.
 *   * With mostly bots one of them eats the food that nobody takes and jumps on the scrubbers. Bots tied together are
 *     free after ten seconds, and what they spread by Sterilize lasts fifteen instead of forty.
 *   * His lines were conversations; the data only has four of them as texts.
 *   * Mythic only and not ported: the two imprints and the beam that changes its direction.
 */

#include "the_nighthold_dc.h"

using namespace Nighthold;
using namespace DCNighthold;

namespace
{
enum TrilliaxSpells
{
    SPELL_THE_CLEANER_FIRST         = 206570,
    SPELL_THE_CLEANER               = 206560,
    SPELL_THE_MANIAC                = 206557,
    SPELL_THE_CARETAKER             = 206559,
    SPELL_ARCANE_SEEPAGE            = 206482,       // on him: tells what the pools are
    SPELL_ARCANE_SEEPAGE_LOOK       = 175047,       // "Arcane Residue"
    SPELL_ARCANE_SEEPAGE_HIT        = 206488,
    SPELL_ARCANE_SLASH              = 206641,       // knows its damage and leaves the debuff

    // The Cleaner
    SPELL_TOXIC_SLICE               = 206788,       // the cast
    SPELL_TOXIC_SLICE_MISSILE       = 206789,
    SPELL_TOXIC_SLICE_HIT           = 206792,
    SPELL_TOXIC_SLICE_LOOK          = 206796,       // on the floor
    SPELL_TOXIC_SLICE_EATEN         = 206798,
    SPELL_STUFFED                   = 214573,       // heroic: no second slice for a minute
    SPELL_CLEANSING_RAGE            = 206820,       // the cast
    SPELL_CLEANSING_RAGE_MISSILE    = 206824,
    SPELL_CLEANSING_RAGE_HIT        = 206821,
    SPELL_STERILIZE_CAST            = 208506,
    SPELL_STERILIZE_WARNING         = 211615,       // five seconds
    SPELL_STERILIZE                 = 208499,
    SPELL_STERILIZE_HIT             = 208501,
    SPELL_STERILIZE_DRAIN           = 214583,       // on a scrubber close by

    // The Maniac
    SPELL_MANA_RUPTURE              = 206645,       // on him
    SPELL_MANA_RUPTURE_HIT          = 206749,
    SPELL_ARCING_BONDS              = 208924,       // the cast
    SPELL_ARCING_BONDS_TIED         = 208910,
    SPELL_ARCING_BONDS_HIT          = 208918,
    SPELL_ARCING_BONDS_TOGETHER     = 209023,
    SPELL_ANNIHILATION_JUMP         = 207620,
    SPELL_ANNIHILATION_LANDING      = 207625,
    SPELL_ANNIHILATION_BEAM         = 207630,
    SPELL_ANNIHILATION_HIT          = 207631,

    // The Caretaker
    SPELL_SUCCULENT_FEAST           = 207502,       // the cast
    SPELL_SUCCULENT_FEAST_MISSILE   = 207503,
    SPELL_SUCCULENT_FEAST_LOOK      = 206835,
    SPELL_SUCCULENT_FEAST_EATEN     = 206838,
    SPELL_TIDY_UP                   = 207513,       // the cast
    SPELL_TIDY_UP_ARRIVAL           = 207531,

    // Scrubber
    SPELL_SCRUB_SLICE               = 211897,
    SPELL_SCRUB_POOL                = 211907,
    SPELL_ENERGY_LOOK_1             = 215048,
    SPELL_ENERGY_LOOK_2             = 224472,
    SPELL_CLEANSING_DESTRUCTION     = 207327,       // about to explode
    SPELL_CLEANSING_DESTRUCTION_HIT = 207141,
    SPELL_CLEANSING_DESTRUCTION_CAUGHT = 207328     // on the one who jumps on it
};

uint32 const SpellBerserk           = 47008;        // stock

enum TrilliaxTexts
{
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    SAY_TIDY_UP                     = 3,
    SAY_DEATH                       = 5
};

enum TrilliaxEvents
{
    EVENT_SLASH                     = 1,
    EVENT_SLICE,
    EVENT_STERILIZE,
    EVENT_RAGE,
    EVENT_BONDS,
    EVENT_FEAST,
    EVENT_TIDY_UP,

    EVENT_BURSTING_SLIME,

    EVENT_SCRUB,
    EVENT_GIVE_UP,
    EVENT_FULL,
    EVENT_BOT_JUMPS,
    EVENT_EXPLODE
};

enum TrilliaxPersonalities : uint8
{
    CLEANER,
    MANIAC,
    CARETAKER
};

enum TrilliaxMisc
{
    ACTION_DRAIN                    = ACTION_1,     // to a scrubber: somebody sterile is close
    DATA_IS_IDLE                    = 1,            // of a scrubber
    POINT_DIRT                      = 1
};

Position const ArenaCenter          = { 458.19f, 3309.75f, -225.60f };
float const ArenaRadius             = 52.0f;
uint32 const EnrageTime             = 10 * MINUTE * IN_MILLISECONDS;

float const SlashRadius             = 8.0f;
uint8 const SlashesToChange         = 2;            // then another bot takes him

float const PoolRadius              = 4.0f;
float const PoolDistance            = 7.0f;         // from the closest player when it leaks
uint8 const PoolsAtMost             = 10;
Milliseconds const PoolTime         = 90s;

float const FoodRadius              = 3.0f;
Milliseconds const FoodTime         = 10min;        // until somebody or something takes it
uint8 const SlicesPerThrow          = 5;

float const SterilizeRadius         = 7.0f;
float const BondLength              = 5.0f;

float const BeamHalfWidth           = 3.0f;
float const LandingRadius           = 10.0f;
Milliseconds const BeamStep         = 250ms;
float const BeamTurn                = 0.1f;         // of one step; 16 seconds are once round
uint32 const BeamSteps              = 64;

// The holes in the walls the scrubbers come out of
Position const ScrubberPlaces[] =
{
    { 413.16f, 3285.52f, -225.67f, 3.64f }, { 459.70f, 3360.98f, -225.67f, 1.52f },
    { 479.96f, 3355.19f, -225.69f, 1.11f }, { 453.32f, 3259.95f, -225.69f, 4.62f },
    { 502.97f, 3331.67f, -225.69f, 0.44f }
};
float const ScrubberTouch           = 2.5f;

// Lies on the floor like a wreck, and nobody can do anything to it.
void SetAsleep(Creature* creature, bool isAsleep)
{
    uint32 const flags = UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC
        | UNIT_FLAG_IMMUNE_TO_NPC;
    if (isAsleep)
        creature->SetUnitFlag(UnitFlags(flags));
    else
        creature->RemoveUnitFlag(UnitFlags(flags));
    creature->SetStandState(isAsleep ? UNIT_STAND_STATE_DEAD : UNIT_STAND_STATE_STAND);
}
}

// 104288 - Trilliax
struct boss_trilliax : public NightholdBossAI
{
    boss_trilliax(Creature* creature) : NightholdBossAI(creature, DATA_TRILLIAX, ArenaCenter, ArenaRadius) { }

    void Reset() override
    {
        NightholdBossAI::Reset();
        me->SetReactState(_isAsleep ? REACT_PASSIVE : REACT_DEFENSIVE);
        SetAsleep(me, _isAsleep);
        _bonds.clear();
        _slashed.Clear();
        _personality = CLEANER;
        _poolTime = 0;
        _isBerserk = false;
    }

    void JustEngagedWith(Unit* who) override
    {
        NightholdBossAI::JustEngagedWith(who);
        if (!IsFighting())
            return;

        DCPandaria::SayIfText(me, SAY_AGGRO);
        me->AddAura(SPELL_ARCANE_SEEPAGE, me);
        BecomeCleaner(true);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            EverySecond();
            context.Repeat(1s);
        });
    }

    void JustDied(Unit* killer) override
    {
        NightholdBossAI::JustDied(killer);
        DCPandaria::SayIfText(me, SAY_DEATH);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        NightholdBossAI::OnSpellCast(spell);
        if (!IsFighting())
            return;

        if (spell->Id == SpellFor(me, SPELL_ARCANE_SLASH))
            Slash();
        else if (spell->Id == SpellFor(me, SPELL_TOXIC_SLICE))
            ThrowSlices();
        else if (spell->Id == SpellFor(me, SPELL_CLEANSING_RAGE))
            ShootFood();
        else if (spell->Id == SpellFor(me, SPELL_STERILIZE_CAST))
            Sterilize();
        else if (spell->Id == SpellFor(me, SPELL_ARCING_BONDS))
            TiePairs();
        else if (spell->Id == SpellFor(me, SPELL_SUCCULENT_FEAST))
            ServeFeasts();
        else if (spell->Id == SpellFor(me, SPELL_TIDY_UP))
            CallScrubbers();
    }

    void UpdateAI(uint32 diff) override
    {
        if (_isAsleep)
        {
            WaitForSludgerax(diff);
            return;
        }

        if (!RunFight(diff))
            return;

        if (!_isBerserk && IsTimeUp(EnrageTime))
        {
            _isBerserk = true;
            DoCastSelf(SpellBerserk, true);
        }

        RunEvents();
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SLASH:
                events.Repeat(_personality == MANIAC ? 8s : 11s);
                if (Unit* victim = me->GetVictim())
                {
                    _slashed = victim->GetGUID();
                    DoCast(victim, SPELL_ARCANE_SLASH);
                }
                break;
            case EVENT_SLICE:
                events.Repeat(26s);
                DoCastSelf(SPELL_TOXIC_SLICE);
                break;
            case EVENT_STERILIZE:
                DoCastSelf(SPELL_STERILIZE_CAST);
                break;
            case EVENT_RAGE:
                DoCastSelf(SPELL_CLEANSING_RAGE);
                break;
            case EVENT_BONDS:
                DoCastSelf(SPELL_ARCING_BONDS);
                break;
            case EVENT_FEAST:
                DoCastSelf(SPELL_SUCCULENT_FEAST);
                break;
            case EVENT_TIDY_UP:
                DCPandaria::SayIfText(me, SAY_TIDY_UP);
                DoCastSelf(SPELL_TIDY_UP);
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        for (uint32 aura : { SPELL_ARCANE_SEEPAGE_HIT, SPELL_ARCANE_SLASH, SPELL_TOXIC_SLICE_EATEN, SPELL_STUFFED,
            SPELL_STERILIZE_WARNING, SPELL_STERILIZE, SPELL_ARCING_BONDS_TIED, SPELL_SUCCULENT_FEAST_EATEN })
            RemoveAuraFromPlayers(me, aura);
    }

private:
    struct Bond
    {
        ObjectGuid first;
        ObjectGuid second;
        uint8 age;
    };

    void EverySecond()
    {
        if (++_poolTime >= (IsHeroic() ? 6u : 8u))
        {
            _poolTime = 0;
            LeakPool();
        }

        if (_personality == MANIAC)
            for (Player* player : PickVictims(me, 2.0f * ArenaRadius, OnePer(me->GetMap(), 4, 2, 5)))
                me->CastSpell(player, SPELL_MANA_RUPTURE_HIT, true);

        CheckBonds();
        SpreadSterilize();
        SendScrubbers();
    }

    // Sludgerax is found as soon as this part of the map is there, dead or alive. If he is not, he has rotted away.
    void WaitForSludgerax(uint32 diff)
    {
        _waitTime += diff;
        if (_waitTime < 2 * IN_MILLISECONDS)
            return;

        _waitTime = 0;
        Creature* sludgerax = FindCreature(instance, DATA_SLUDGERAX);
        if (sludgerax && sludgerax->IsAlive())
            return;

        _isAsleep = false;
        SetAsleep(me, false);
        me->SetReactState(REACT_DEFENSIVE);
        DCPandaria::SayIfText(me, SAY_INTRO);
    }

    // ---- the three personalities -----------------------------------------------------------------------------------
    void TakeOver(uint8 personality, uint32 look, Milliseconds time)
    {
        _personality = personality;
        events.Reset();
        me->InterruptNonMeleeSpells(false);
        for (uint32 aura : { SPELL_THE_CLEANER_FIRST, SPELL_THE_CLEANER, SPELL_THE_MANIAC, SPELL_THE_CARETAKER,
            SPELL_MANA_RUPTURE })
            RemoveAuraFor(me, aura);
        HoldAura(me, me, look, time);
    }

    void BecomeCleaner(bool isFirst)
    {
        TakeOver(CLEANER, isFirst ? SPELL_THE_CLEANER_FIRST : SPELL_THE_CLEANER, 45s);
        me->SetReactState(REACT_AGGRESSIVE);
        if (!isFirst)
        {
            events.ScheduleEvent(EVENT_STERILIZE, 1s);
            events.ScheduleEvent(EVENT_RAGE, 10s);
        }
        events.ScheduleEvent(EVENT_SLASH, 7s);
        events.ScheduleEvent(EVENT_SLICE, isFirst ? 10s : 11s);
        scheduler.Schedule(45s, [this](TaskContext /*context*/) { BecomeManiac(); });
    }

    void BecomeManiac()
    {
        TakeOver(MANIAC, SPELL_THE_MANIAC, 40s);
        HoldAura(me, me, SPELL_MANA_RUPTURE, 40s);
        events.ScheduleEvent(EVENT_BONDS, 5s);
        events.ScheduleEvent(EVENT_SLASH, 7s);
        scheduler.Schedule(20s, [this](TaskContext /*context*/) { JumpToCenter(); });
        scheduler.Schedule(40s, [this](TaskContext /*context*/) { BecomeCaretaker(); });
    }

    void BecomeCaretaker()
    {
        TakeOver(CARETAKER, SPELL_THE_CARETAKER, 15s);
        HideLook(me, SPELL_ANNIHILATION_BEAM);
        me->SetReactState(REACT_PASSIVE);
        events.ScheduleEvent(EVENT_FEAST, 5s);
        events.ScheduleEvent(EVENT_TIDY_UP, 11s);
        scheduler.Schedule(15s, [this](TaskContext /*context*/) { BecomeCleaner(false); });
    }

    // ---- what he does all the time ---------------------------------------------------------------------------------
    void LeakPool()
    {
        if (GetZoneMarks(SPELL_ARCANE_SEEPAGE_HIT).size() >= PoolsAtMost)
            return;

        for (uint8 tries = 0; tries < 10; ++tries)
        {
            Position const place = GroundPoint(me, ArenaCenter, frand(5.0f, 45.0f), RandomAngle());
            if (!GetFighters(me->GetMap(), place, PoolDistance).empty())
                continue;

            // The spell of the look lasts 40 seconds only.
            if (Creature* pool = AddZone(place, PoolRadius, PoolTime, 0, SPELL_ARCANE_SEEPAGE_HIT, 4))
                HoldAura(pool, pool, SPELL_ARCANE_SEEPAGE_LOOK, PoolTime);
            return;
        }
    }

    // Two share the blow. Who stands alone takes all of it. The debuff comes from the spell itself.
    void Slash()
    {
        Unit* victim = ObjectAccessor::GetUnit(*me, _slashed);
        if (!victim || !victim->IsAlive())
            return;

        Unit* second = nullptr;
        for (Player* player : GetFighters(me->GetMap(), victim->GetPosition(), SlashRadius))
            if (player != victim && (!second || victim->GetExactDist2d(player) < victim->GetExactDist2d(second)))
                second = player;

        int32 const amount = LegionAmount(float(ValueOf(me, SPELL_ARCANE_SLASH))) / (second ? 2 : 1);
        for (Unit* target : { victim, second })
            if (target)
                StrikeFor(me, target, SPELL_ARCANE_SLASH,
                    SpareBot(target, std::min<int32>(amount, int32(target->CountPctFromMaxHealth(60))), 35));

        RelieveTank(me, SPELL_ARCANE_SLASH, SlashesToChange, ArenaRadius);
    }

    // Throws something to a place. The function is called when it has arrived.
    void ThrowTo(Position const& place, uint32 spellId, std::function<void(Position const&)> const& arrive)
    {
        SpellInfo const* missile = sSpellMgr->GetSpellInfo(spellId);
        if (!missile)
            return;

        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), spellId, true);
        Milliseconds const flight(uint32(me->GetExactDist(&place) / std::max(missile->Speed, 1.0f) * IN_MILLISECONDS));
        scheduler.Schedule(flight, [this, place, arrive](TaskContext /*context*/)
        {
            if (IsFighting())
                arrive(place);
        });
    }

    // ---- food ------------------------------------------------------------------------------------------------------
    // The look tells what it is: a slice or a feast. A raid of bots eats it as well, but not before the time is up.
    void LayFood(Position const& place, uint32 look, Milliseconds patience)
    {
        Creature* food = AddZone(place, FoodRadius, FoodTime, look, look, [this, look](Creature* mark, Player* player)
        {
            if (!IsBot(player) && CanEat(player, look))
                Eat(mark, player, look);
        });
        if (!food)
            return;

        scheduler.Schedule(patience, [this, look, guid = food->GetGUID()](TaskContext context)
        {
            Creature* mark = me->GetMap()->GetCreature(guid);
            if (!mark || !IsMostlyBots(me->GetMap()))
                return;

            // The one who holds him does not leave for it.
            if (Player* bot = PickFighter(me->GetMap(), ArenaCenter, ArenaRadius, [this, look](Player* player)
                { return IsBot(player) && player != me->GetVictim() && CanEat(player, look); }))
                Eat(mark, bot, look);
            else
                context.Repeat(5s);
        });
    }

    static bool CanEat(Player* player, uint32 look)
    {
        if (look == SPELL_SUCCULENT_FEAST_LOOK)
            return !HasAuraFor(player, SPELL_SUCCULENT_FEAST_EATEN);

        return !HasAuraFor(player, SPELL_STUFFED) && !(IsBot(player) && HasAuraFor(player, SPELL_TOXIC_SLICE_EATEN));
    }

    void Eat(Creature* mark, Player* player, uint32 look)
    {
        // Somebody else was faster in the same second.
        if (!mark->IsInWorld())
            return;

        mark->DespawnOrUnsummon();
        if (look == SPELL_SUCCULENT_FEAST_LOOK)
        {
            me->AddAura(SpellFor(me, SPELL_SUCCULENT_FEAST_EATEN), player);
            return;
        }

        me->AddAura(SpellFor(me, SPELL_TOXIC_SLICE_EATEN), player);
        if (IsHeroic())
            me->AddAura(SpellFor(me, SPELL_STUFFED), player);
    }

    void ThrowSlices()
    {
        for (uint8 i = 0; i < SlicesPerThrow; ++i)
            ThrowTo(GroundPoint(me, ArenaCenter, frand(20.0f, 43.0f), RandomAngle()), SPELL_TOXIC_SLICE_MISSILE,
                [this, i](Position const& place)
                {
                    me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                        SPELL_TOXIC_SLICE_HIT, true);
                    LayFood(place, SPELL_TOXIC_SLICE_LOOK, Seconds(4 + 4 * i));
                });
    }

    void ServeFeasts()
    {
        uint8 const count = IsHeroic() ? 3 : 2;
        float const angle = RandomAngle();
        for (uint8 i = 0; i < count; ++i)
            ThrowTo(GroundPoint(me, me->GetPosition(), 25.0f, angle + 2.0f * float(M_PI) * i / count),
                SPELL_SUCCULENT_FEAST_MISSILE, [this](Position const& place)
                {
                    LayFood(place, SPELL_SUCCULENT_FEAST_LOOK, 8s);
                });
    }

    // Slices and feasts that are still there, one after the other. Each hits the whole raid.
    void ShootFood()
    {
        Milliseconds delay = 0ms;
        for (uint32 look : { SPELL_TOXIC_SLICE_LOOK, SPELL_SUCCULENT_FEAST_LOOK })
            for (Creature* food : GetZoneMarks(look))
            {
                delay += 500ms;
                scheduler.Schedule(delay, [this, guid = food->GetGUID()](TaskContext /*context*/) { ShootAt(guid); });
            }
    }

    void ShootAt(ObjectGuid const& guid)
    {
        Creature* food = me->GetMap()->GetCreature(guid);
        SpellInfo const* missile = sSpellMgr->GetSpellInfo(SPELL_CLEANSING_RAGE_MISSILE);
        if (!food || !missile)
            return;

        me->CastSpell(food, SPELL_CLEANSING_RAGE_MISSILE, true);
        Milliseconds const flight(uint32(me->GetExactDist(food) / std::max(missile->Speed, 1.0f) * IN_MILLISECONDS));
        scheduler.Schedule(flight, [this, guid](TaskContext /*context*/)
        {
            Creature* target = me->GetMap()->GetCreature(guid);
            if (!target)
                return;

            target->DespawnOrUnsummon();
            for (Player* player : Fighters())
                Strike(me, player, SPELL_CLEANSING_RAGE_HIT, 10);
        });
    }

    // ---- the Cleaner -----------------------------------------------------------------------------------------------
    void Sterilize()
    {
        for (Player* player : PickVictims(me, 2.0f * ArenaRadius, OnePer(me->GetMap(), 8, 1, 3)))
        {
            me->AddAura(SpellFor(me, SPELL_STERILIZE_WARNING), player);
            scheduler.Schedule(5s, [this, guid = player->GetGUID()](TaskContext /*context*/)
            {
                if (Player* target = ObjectAccessor::GetPlayer(*me, guid))
                    if (target->IsAlive())
                        HoldAura(me, target, SPELL_STERILIZE, IsBot(target) ? 15s : 40s);
            });
        }
    }

    // Hurts everybody close to one of them, and takes the strength out of the scrubbers there.
    void SpreadSterilize()
    {
        for (Player* bearer : Fighters())
        {
            if (!HasAuraFor(bearer, SPELL_STERILIZE))
                continue;

            for (Player* player : GetFighters(me->GetMap(), bearer->GetPosition(), SterilizeRadius))
                if (player != bearer)
                    Strike(me, player, SPELL_STERILIZE_HIT, 1, 2.0f);       // it strikes twice a second

            ForEachSummon(NPC_SCRUBBER, [bearer](Creature* scrubber)
            {
                if (scrubber->IsWithinDist2d(bearer, SterilizeRadius))
                    SendAction(scrubber, ACTION_DRAIN);
            });
        }
    }

    // ---- the Maniac ------------------------------------------------------------------------------------------------
    // The tanks first, so that the two who share his blows are tied together.
    void TiePairs()
    {
        std::vector<Player*> players = PickVictims(me, 2.0f * ArenaRadius, 40);
        std::stable_partition(players.begin(), players.end(), [](Player* player) { return IsTank(player); });
        std::size_t const pairs = std::min(OnePer(me->GetMap(), 5, 1, 3), players.size() / 2);
        for (std::size_t i = 0; i < pairs; ++i)
        {
            Player* first = players[2 * i];
            Player* second = players[2 * i + 1];
            me->AddAura(SpellFor(me, SPELL_ARCING_BONDS_TIED), first);
            me->AddAura(SpellFor(me, SPELL_ARCING_BONDS_TIED), second);
            _bonds.push_back({ first->GetGUID(), second->GetGUID(), 0 });
        }
    }

    void CheckBonds()
    {
        std::vector<Bond> kept;
        for (Bond bond : _bonds)
        {
            ++bond.age;
            Player* first = ObjectAccessor::GetPlayer(*me, bond.first);
            Player* second = ObjectAccessor::GetPlayer(*me, bond.second);
            bool const isTied = first && second && first->IsAlive() && second->IsAlive()
                && bond.age < (IsBot(first) && IsBot(second) ? 10 : 30);
            if (!isTied)
            {
                for (Player* player : { first, second })
                    if (player)
                        RemoveAuraFor(player, SPELL_ARCING_BONDS_TIED);
                continue;
            }

            kept.push_back(bond);
            if (first->IsWithinDistInMap(second, BondLength))
            {
                first->CastSpell(second, SPELL_ARCING_BONDS_TOGETHER, true);
                continue;
            }

            for (Player* player : { first, second })
                Strike(me, player, SPELL_ARCING_BONDS_HIT, 2, 4.0f);        // it strikes four times a second
        }
        _bonds = kept;
    }

    // Nothing else happens until the Caretaker comes.
    void JumpToCenter()
    {
        events.Reset();
        me->InterruptNonMeleeSpells(false);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        DoCastSelf(SPELL_ANNIHILATION_JUMP, true);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveJump(ArenaCenter, 40.0f, 15.0f);
        scheduler.Schedule(1500ms, [this](TaskContext /*context*/) { Land(); });
        scheduler.Schedule(4s, [this](TaskContext /*context*/) { Annihilate(); });
    }

    // He looks to where the beam begins, so that everybody can see it before.
    void Land()
    {
        DoCastSelf(SPELL_ANNIHILATION_LANDING, true);
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), LandingRadius))
            PushFrom(me->GetPosition(), player, 15.0f, 8.0f);

        _beamAngle = RandomAngle();
        _beamTurn = roll_chance_i(50) ? BeamTurn : -BeamTurn;
        FaceNow(me, _beamAngle);
    }

    void Annihilate()
    {
        ShowLook(me, SPELL_ANNIHILATION_BEAM);
        scheduler.Schedule(BeamStep, [this](TaskContext context)
        {
            _beamAngle = Position::NormalizeOrientation(_beamAngle + _beamTurn);
            FaceNow(me, _beamAngle);
            for (Player* player : Fighters())
                if (DistanceToRay(me->GetPosition(), _beamAngle, player->GetPosition()) <= BeamHalfWidth)
                    Strike(me, player, SPELL_ANNIHILATION_HIT, 2);

            if (_personality == MANIAC && context.GetRepeatCounter() < BeamSteps)
                context.Repeat(BeamStep);
        });
    }

    // ---- the scrubbers ---------------------------------------------------------------------------------------------
    void CallScrubbers()
    {
        std::size_t const room = std::size(ScrubberPlaces) - std::min<std::size_t>(CountAlive(NPC_SCRUBBER),
            std::size(ScrubberPlaces));
        std::vector<Position> places(std::begin(ScrubberPlaces), std::end(ScrubberPlaces));
        Acore::Containers::RandomShuffle(places);
        places.resize(std::min(room, OnePer(me->GetMap(), 6, 2, 5)));
        for (Position const& place : places)
        {
            me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_TIDY_UP_ARRIVAL,
                true);
            me->SummonCreature(NPC_SCRUBBER, place, TEMPSUMMON_MANUAL_DESPAWN);
        }
    }

    // Gives those that have nothing to do the nearest slice, or if there is none the nearest pool.
    void SendScrubbers()
    {
        std::vector<Creature*> scrubbers;
        GuidSet taken;
        ForEachSummon(NPC_SCRUBBER, [&scrubbers, &taken](Creature* scrubber)
        {
            if (!scrubber->IsAIEnabled)
                return;

            scrubbers.push_back(scrubber);
            taken.insert(scrubber->AI()->GetGUID());
        });

        for (Creature* scrubber : scrubbers)
        {
            if (!scrubber->AI()->GetData(DATA_IS_IDLE))
                continue;

            Creature* dirt = NearestDirt(scrubber, SPELL_TOXIC_SLICE_LOOK, taken);
            if (!dirt)
                dirt = NearestDirt(scrubber, SPELL_ARCANE_SEEPAGE_HIT, taken);
            if (!dirt)
                continue;

            taken.insert(dirt->GetGUID());
            scrubber->AI()->SetGUID(dirt->GetGUID());
        }
    }

    Creature* NearestDirt(Creature* scrubber, uint32 number, GuidSet const& taken) const
    {
        Creature* nearest = nullptr;
        for (Creature* dirt : GetZoneMarks(number))
            if (!taken.count(dirt->GetGUID())
                && (!nearest || scrubber->GetExactDist2d(dirt) < scrubber->GetExactDist2d(nearest)))
                nearest = dirt;

        return nearest;
    }

    std::vector<Bond> _bonds;
    ObjectGuid _slashed;
    float _beamAngle = 0.0f;
    float _beamTurn = 0.0f;
    uint32 _waitTime = 0;
    uint32 _poolTime = 0;
    uint8 _personality = CLEANER;
    bool _isAsleep = true;
    bool _isBerserk = false;
};

// 112255 - Sludgerax
struct npc_sludgerax : public NightholdAddAI
{
    npc_sludgerax(Creature* creature) : NightholdAddAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        SetAsleep(me, true);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_BURSTING_SLIME, 5s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_isAsleep)
        {
            NightholdAddAI::UpdateAI(diff);
            return;
        }

        _waitTime += diff;
        if (_waitTime < 2 * IN_MILLISECONDS)
            return;

        _waitTime = 0;
        std::list<Creature*> sludges;
        me->GetCreatureListWithEntryInGrid(sludges, NPC_PUTRID_SLUDGE, 100.0f);
        for (Creature* sludge : sludges)
            if (sludge->IsAlive())
                return;

        _isAsleep = false;
        SetAsleep(me, false);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId != EVENT_BURSTING_SLIME)
            return;

        events.Repeat(8s);
        for (Player* player : PickVictims(me, 40.0f, OnePer(me->GetMap(), 8, 1, 3)))
            HoldDamage(me, player, SPELL_ARCANE_SEEPAGE_HIT, 3s, 12);
    }

private:
    uint32 _waitTime = 0;
    bool _isAsleep = true;
};

// 104596 - Scrubber
// The boss tells it which slice or pool to go to. It has no enemy and nobody can fight it.
struct npc_trilliax_scrubber : public ScriptedAI
{
    npc_trilliax_scrubber(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript())
    {
        MakeProp(me);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        SetEnergy(me, 0);
    }

    // Where it has to clean
    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        Creature* dirt = me->GetMap()->GetCreature(guid);
        if (!dirt)
            return;

        _dirt = guid;
        me->GetMotionMaster()->MovePoint(POINT_DIRT, dirt->GetPosition());
        events.RescheduleEvent(EVENT_GIVE_UP, 25s);
    }

    ObjectGuid GetGUID(int32 /*id*/) const override { return _dirt; }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_IS_IDLE && !_isFull && _dirt.IsEmpty() && !me->HasUnitState(UNIT_STATE_CASTING);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_DRAIN || _isFull)
            return;

        HoldAura(me, me, SPELL_STERILIZE_DRAIN, 1500ms);
        AddEnergy(-8);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_DIRT && !_isFull)
            events.RescheduleEvent(EVENT_SCRUB, 100ms);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SpellFor(me, SPELL_SCRUB_SLICE))
            AddEnergy(100);
        else if (spell->Id == SpellFor(me, SPELL_SCRUB_POOL))
            AddEnergy(IsHeroic() ? 25 : 20);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        if (_isFull && !_isGone)
            for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), ScrubberTouch))
                if (!IsBot(player))
                {
                    GetCaughtBy(player);
                    return;
                }

        switch (events.ExecuteEvent())
        {
            case EVENT_SCRUB:
                Scrub();
                break;
            case EVENT_GIVE_UP:
                _dirt.Clear();
                break;
            case EVENT_FULL:
                BeginDestruction();
                break;
            case EVENT_BOT_JUMPS:
                if (IsMostlyBots(me->GetMap()))
                    if (Player* bot = PickFighter(me->GetMap(), ArenaCenter, ArenaRadius, [](Player* player)
                        { return IsBot(player) && !IsTank(player); }))
                        GetCaughtBy(bot);
                break;
            case EVENT_EXPLODE:
                Explode();
                break;
            default:
                break;
        }
    }

private:
    void Scrub()
    {
        Creature* dirt = me->GetMap()->GetCreature(_dirt);
        _dirt.Clear();
        events.CancelEvent(EVENT_GIVE_UP);
        if (!dirt)
            return;

        bool const isSlice = HasAuraFor(dirt, SPELL_TOXIC_SLICE_LOOK);
        dirt->DespawnOrUnsummon();
        DoCastSelf(isSlice ? SPELL_SCRUB_SLICE : SPELL_SCRUB_POOL);
    }

    void AddEnergy(int32 energy)
    {
        _energy = std::clamp<int32>(_energy + energy, 0, 100);
        SetEnergy(me, _energy);
        if (_energy > 70)
            HideLook(me, SPELL_ENERGY_LOOK_1);
        else
            HideLook(me, SPELL_ENERGY_LOOK_2);
        if (_energy <= 20)
            HideLook(me, SPELL_ENERGY_LOOK_1);
        else
        {
            uint32 const look = _energy > 70 ? SPELL_ENERGY_LOOK_2 : SPELL_ENERGY_LOOK_1;
            if (!HasAuraFor(me, look))
                ShowLook(me, look);
        }

        // Not now: it still casts.
        if (_energy >= 100)
        {
            _isFull = true;
            events.Reset();
            events.ScheduleEvent(EVENT_FULL, 100ms);
        }
    }

    // Eight and a half seconds are its cast and its channel.
    void BeginDestruction()
    {
        _dirt.Clear();
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        DoCastSelf(SPELL_CLEANSING_DESTRUCTION);
        events.ScheduleEvent(EVENT_BOT_JUMPS, 5s);
        events.ScheduleEvent(EVENT_EXPLODE, 8500ms);
    }

    // Hurts and throws up only the one who has jumped on it.
    void GetCaughtBy(Player* player)
    {
        _isGone = true;
        events.Reset();
        me->InterruptNonMeleeSpells(false);
        me->CastSpell(player, SPELL_CLEANSING_DESTRUCTION_CAUGHT, true);
        PushFrom(me->GetPosition(), player, 2.0f, 18.0f);
        me->DespawnOrUnsummon(500ms);
    }

    void Explode()
    {
        _isGone = true;
        events.Reset();
        DoCastSelf(SPELL_CLEANSING_DESTRUCTION_HIT, true);
        // In his name: the scrubber itself is nobody's enemy.
        if (Creature* trilliax = FindCreature(instance, DATA_TRILLIAX))
            for (Player* player : GetFighters(me->GetMap(), ArenaCenter, ArenaRadius))
                Strike(trilliax, player, SPELL_CLEANSING_DESTRUCTION_HIT, 12);
        me->DespawnOrUnsummon(500ms);
    }

    InstanceScript* const instance;
    EventMap events;
    ObjectGuid _dirt;
    int32 _energy = 0;
    bool _isFull = false;
    bool _isGone = false;
};

void AddSC_dc_boss_trilliax()
{
    RegisterNightholdCreatureAI(boss_trilliax);
    RegisterNightholdCreatureAI(npc_sludgerax);
    RegisterNightholdCreatureAI(npc_trilliax_scrubber);
}
