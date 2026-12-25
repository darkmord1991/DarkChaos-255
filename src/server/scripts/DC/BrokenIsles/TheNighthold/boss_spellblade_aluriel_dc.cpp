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
 * The Nighthold - Spellblade Aluriel
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheNighthold/boss_spellblade_aluriel.cpp at 9fa16d1ff).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_spellblade_aluriel            creature 104881
 *   npc_aluriel_icy_enchantment        creature 107237
 *   npc_aluriel_fiery_enchantment      creature 107285
 *   npc_aluriel_arcane_enchantment     creature 107287
 *   npc_aluriel_ice_shards             creature 107592
 *
 * She fights with frost, fire and arcane magic in turn; her bar shows how long the phase still lasts. In each she
 * marks somebody, replicates the mark, detonates it, and wakes what it has left on the ground as an enchantment.
 *   Frost:  the Mark of Frost hurts everybody near its bearer and him more and more. Two bearers who touch each other
 *           pass their marks on, at the price of a blow on the raid.
 *   Fire:   she and her images charge at the branded players. Who stands in the way is hurt and thrown aside.
 *   Arcane: orbs burn everybody near them. Detonated they rise, chase somebody and burst; distance helps.
 * Annihilate strikes the tank and one more player before her, who takes half of it, and leaves the tank weak for 90
 * seconds: the tanks have to change.
 * Heroic: an Icy Enchantment jumps to a player and makes a Frozen Tempest, whoever leaves it is caught in ice. Fiery
 * Enchantments stand still, cast Pyroblast and are stronger near each other. Arcane Enchantments have to die in 30
 * seconds.
 *
 * DC deltas vs LegionCore:
 *   * She stands at her place before the fight and does not walk her round through the courtyard.
 *   * The time of a phase, the targets, the ways of the charges and the damage are worked out by the boss.
 *   * 3.3.5 has no aura for more damage from one enemy: on a tank weakened by Annihilate her swings hit 75 percent
 *     harder, on a bot 25, however many stacks there are.
 *   * Two bots who bear a mark do not have to meet: they pass it on after ten seconds. A bot freezes for five seconds
 *     instead of being caught in ice, and so does a player in a raid of bots.
 *   * No more than two to four of the pools become enchantments, by the size of the raid; the others vanish.
 *   * The Frozen Tempest does not blow. Fiery Enchantments near each other hit 25 percent harder, not 200.
 *   * Bots lose at most a part of their health to what a player has to walk out of.
 *   * Her Fel Soul is Mythic only and not ported.
 */

#include "SpellAuraEffects.h"
#include "the_nighthold_dc.h"
#include <unordered_set>

using namespace Nighthold;
using namespace DCNighthold;

namespace
{
enum AlurielSpells
{
    // Her looks: each lasts for a phase
    SPELL_LOOK_OF_FROST             = 213864,
    SPELL_LOOK_OF_FIRE              = 213867,
    SPELL_LOOK_OF_ARCANE            = 213869,

    SPELL_ANNIHILATE                = 212492,       // the channel; each blow is 212494
    SPELL_ANNIHILATE_HIT            = 212494,
    SPELL_ANNIHILATED               = 215458,
    SPELL_BERSERK                   = 26662,

    // Frost
    SPELL_REPLICATE_FROST           = 212530,
    SPELL_DETONATE_FROST            = 212735,
    SPELL_ANIMATE_FROST             = 213853,
    SPELL_MARK_OF_FROST_WARNING     = 212531,
    SPELL_MARK_OF_FROST             = 212587,
    SPELL_MARK_OF_FROST_HIT         = 213624,       // its aura draws the circle
    SPELL_MARK_OF_FROST_EXPLOSION   = 212648,
    SPELL_FROSTBITTEN               = 212647,
    SPELL_POOL_OF_FROST_LOOK        = 212734,
    SPELL_POOL_OF_FROST             = 212736,

    // Fire
    SPELL_REPLICATE_FIRE            = 213182,
    SPELL_DETONATE_FIRE             = 213275,
    SPELL_ANIMATE_FIRE              = 213567,
    SPELL_SEARING_BRAND_WARNING     = 213148,
    SPELL_SEARING_BRAND             = 213166,
    SPELL_BLAZING_CHARGE            = 233098,
    SPELL_BURNING_GROUND_LOOK       = 213276,
    SPELL_BURNING_GROUND            = 213278,

    // Arcane
    SPELL_REPLICATE_ARCANE          = 213852,
    SPELL_DETONATE_ARCANE           = 213390,
    SPELL_ANIMATE_ARCANE            = 213564,
    SPELL_ARCANE_ORB_LOOK           = 213519,
    SPELL_ARCANE_ORB                = 213520,
    SPELL_ARCANE_ORB_GOAL           = 213377,
    SPELL_ARCANE_ORB_DETONATION     = 213328,       // also the look of the fog it leaves
    SPELL_ARCANE_FOG                = 213504,

    // Icy Enchantment
    SPELL_BURST_OF_ICE              = 213796,       // every three seconds 213807
    SPELL_BURST_OF_ICE_HIT          = 213807,
    SPELL_FROZEN_TEMPEST            = 213083,
    SPELL_FROZEN_TEMPEST_HIT        = 213085,
    SPELL_ENTOMBED_IN_ICE           = 213621,
    SPELL_FROZEN                    = 213622,

    // Fiery Enchantment
    SPELL_BURST_OF_FLAME            = 213760,       // every three seconds 213761
    SPELL_BURST_OF_FLAME_HIT        = 213761,
    SPELL_BOUND_IN_FLAME            = 216256,
    SPELL_PYROBLAST                 = 213281,

    // Arcane Enchantment
    SPELL_BURST_OF_MAGIC            = 213808,       // every three seconds 213809
    SPELL_BURST_OF_MAGIC_HIT        = 213809,
    SPELL_ARMAGEDDON                = 213569,
    SPELL_ARMAGEDDON_HIT            = 213568
};

enum AlurielTexts
{
    SAY_AGGRO                       = 0,
    SAY_ANNIHILATE                  = 1,
    SAY_MARK_OF_FROST               = 2,
    SAY_REPLICATE                   = 3,
    SAY_DETONATE                    = 4,
    SAY_ANIMATE                     = 5,
    SAY_KILL                        = 6,
    SAY_MARK                        = 7,
    SAY_DEATH                       = 8
};

enum AlurielEvents
{
    EVENT_ANNIHILATE                = 1,
    EVENT_MARK,
    EVENT_REPLICATE,
    EVENT_DETONATE,
    EVENT_ANIMATE,
    EVENT_FROZEN_TEMPEST,

    EVENT_BOUND_IN_FLAME,
    EVENT_PYROBLAST
};

enum AlurielPhases : uint8
{
    PHASE_FROST                     = 0,
    PHASE_FIRE,
    PHASE_ARCANE,
    PHASE_COUNT
};

// What a phase is made of. The times are seconds from its beginning.
struct AlurielPhase
{
    uint32 look;
    uint32 seconds;
    uint32 replicate;
    uint32 detonate;
    uint32 animate;
    uint32 ground;                  // the damage of what the detonation leaves, also the number of its zones
    uint32 enchantment;
    Seconds markAt;
    Seconds replicateAt;
    Seconds detonateAt;
    Seconds animateAt;
    Seconds annihilateEvery;
};

AlurielPhase const Phases[PHASE_COUNT] =
{
    { SPELL_LOOK_OF_FROST, 85, SPELL_REPLICATE_FROST, SPELL_DETONATE_FROST, SPELL_ANIMATE_FROST,
        SPELL_POOL_OF_FROST, NPC_ICY_ENCHANTMENT, 18s, 38s, 68s, 75s, 45s },
    { SPELL_LOOK_OF_FIRE, 85, SPELL_REPLICATE_FIRE, SPELL_DETONATE_FIRE, SPELL_ANIMATE_FIRE,
        SPELL_BURNING_GROUND, NPC_FIERY_ENCHANTMENT, 18s, 26s, 45s, 62s, 45s },
    { SPELL_LOOK_OF_ARCANE, 69, SPELL_REPLICATE_ARCANE, SPELL_DETONATE_ARCANE, SPELL_ANIMATE_ARCANE,
        SPELL_ARCANE_FOG, NPC_ARCANE_ENCHANTMENT, 1s, 15s, 35s, 52s, 35s }
};

float const ArenaRadius             = 95.0f;
float const AnnihilateReach         = 12.0f;
float const AnnihilateWidth         = float(M_PI) / 3.0f;
uint8 const AnnihilateBlows         = 8;
int32 const BotWeaknessPct          = 25;           // of her swings, after Annihilate; a player has the spell's 75
float const GroundRadius            = 5.0f;

float const FrostRadius             = 8.0f;
float const FrostTouch              = 3.5f;
uint32 const FrostPulse             = 500;
uint32 const FrostTick              = 1500;
uint32 const FrostTime              = 60 * IN_MILLISECONDS;
uint32 const FrostTimeOfBots        = 10 * IN_MILLISECONDS;

float const ChargeHalfWidth         = 4.0f;
// The blow of the brand itself is the fourth effect of its spell, which 3.3.5 does not have.
float const BrandBlowNormal         = 794936.0f;
float const BrandBlowHeroic         = 1001941.0f;

float const OrbRadius               = 8.0f;
float const OrbHeight               = 10.0f;
float const OrbSpeed                = 1.4f;
float const OrbSpeedRise            = 2.8f;
float const OrbSpeedChase           = 5.6f;
float const OrbSpeedThrow           = 15.0f;
float const OrbLongestChase         = 6.0f;         // seconds

float const TempestRadius           = 15.0f;
uint32 const ArmageddonTime         = 30 * IN_MILLISECONDS;

Position const ArenaCenter          = { 391.88f, 3246.40f, 142.05f };

// The auras of the fight a player can have
uint32 const PlayerAuras[] =
{
    SPELL_ANNIHILATED, SPELL_MARK_OF_FROST_WARNING, SPELL_MARK_OF_FROST, SPELL_FROSTBITTEN, SPELL_SEARING_BRAND_WARNING,
    SPELL_SEARING_BRAND, SPELL_ENTOMBED_IN_ICE, SPELL_FROZEN
};
}

// 104881 - Spellblade Aluriel
struct boss_spellblade_aluriel : public NightholdBossAI
{
    boss_spellblade_aluriel(Creature* creature) : NightholdBossAI(creature, DATA_ALURIEL, ArenaCenter, ArenaRadius) { }

    void Reset() override
    {
        NightholdBossAI::Reset();
        _marks.clear();
        _branded.clear();
        _phase = PHASE_FROST;
        _phaseTime = 0;
        _frostTime = 0;
        SetEnergy(me, 100);
    }

    void JustEngagedWith(Unit* who) override
    {
        NightholdBossAI::JustEngagedWith(who);
        if (!IsFighting())
            return;

        DCPandaria::SayIfText(me, SAY_AGGRO);
        StartPhase(PHASE_FROST);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            EverySecond();
            context.Repeat(1s);
        });
        scheduler.Schedule(Milliseconds(FrostPulse), [this](TaskContext context)
        {
            UpdateMarksOfFrost();
            context.Repeat(Milliseconds(FrostPulse));
        });
        scheduler.Schedule(3s, [this](TaskContext context)
        {
            LetOrbsDrift();
            context.Repeat(3s);
        });
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer() && roll_chance_i(50))
            DCPandaria::SayIfText(me, SAY_KILL);
    }

    void JustDied(Unit* killer) override
    {
        DCPandaria::SayIfText(me, SAY_DEATH);
        NightholdBossAI::JustDied(killer);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        summon->DespawnOrUnsummon(5s);
    }

    // The weakness Annihilate leaves. The stacks do not add up: two tanks in turn would never get rid of them.
    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*school*/) override
    {
        if (type == DIRECT_DAMAGE && HasAuraFor(victim, SPELL_ANNIHILATED))
            AddPct(damage, IsBot(victim) ? BotWeaknessPct : ValueOf(me, SPELL_ANNIHILATED));
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        NightholdBossAI::OnSpellCast(spell);
        AlurielPhase const& phase = Phases[_phase];
        if (spell->Id == SpellFor(me, SPELL_ANNIHILATE))
            Annihilate();
        else if (spell->Id == SpellFor(me, phase.replicate))
            Replicate();
        else if (spell->Id == SpellFor(me, phase.detonate))
            Detonate();
        else if (spell->Id == SpellFor(me, phase.animate))
            Animate();
    }

    void OnChannelFinished(SpellInfo const* spell) override
    {
        NightholdBossAI::OnChannelFinished(spell);
        if (spell->Id == SpellFor(me, SPELL_ANNIHILATE))
            if (Unit* victim = me->GetVictim())
                me->CastSpell(victim, SPELL_ANNIHILATED, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!RunFight(diff))
            return;

        if (me->GetExactDist2d(ArenaCenter) > ArenaRadius)
        {
            EnterEvadeMode(EVADE_REASON_BOUNDARY);
            return;
        }

        RunEvents();
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ANNIHILATE:
                events.Repeat(Phases[_phase].annihilateEvery);
                DCPandaria::SayIfText(me, SAY_ANNIHILATE);
                DoCastSelf(SPELL_ANNIHILATE);
                break;
            case EVENT_MARK:
                DCPandaria::SayIfText(me, _phase == PHASE_FROST ? SAY_MARK_OF_FROST : SAY_MARK);
                Mark();
                break;
            case EVENT_REPLICATE:
                DCPandaria::SayIfText(me, SAY_REPLICATE);
                DoCastSelf(Phases[_phase].replicate);
                break;
            case EVENT_DETONATE:
                DCPandaria::SayIfText(me, SAY_DETONATE);
                DoCastSelf(Phases[_phase].detonate);
                break;
            case EVENT_ANIMATE:
                DCPandaria::SayIfText(me, SAY_ANIMATE);
                if (_phase == PHASE_FROST && IsHeroic())
                    events.RescheduleEvent(EVENT_FROZEN_TEMPEST, 9s);
                DoCastSelf(Phases[_phase].animate);
                break;
            case EVENT_FROZEN_TEMPEST:
                events.Repeat(16s);
                CallFrozenTempest();
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        _marks.clear();
        _branded.clear();
        for (uint32 aura : PlayerAuras)
            RemoveAuraFromPlayers(me, aura);
        for (AlurielPhase const& phase : Phases)
            RemoveAuraFor(me, phase.look);
    }

private:
    struct FrostMark
    {
        ObjectGuid player;
        uint32 left;
        uint32 age;
    };

    // ---- the phases ------------------------------------------------------------------------------------------------
    void StartPhase(uint8 number)
    {
        ClearGround();
        RemoveAuraFor(me, Phases[_phase].look);
        _phase = number;
        _phaseTime = 0;

        AlurielPhase const& phase = Phases[number];
        me->AddAura(SpellFor(me, phase.look), me);
        SetEnergy(me, 100);
        events.Reset();
        events.ScheduleEvent(EVENT_ANNIHILATE, 7s);
        events.ScheduleEvent(EVENT_MARK, phase.markAt);
        events.ScheduleEvent(EVENT_REPLICATE, phase.replicateAt);
        events.ScheduleEvent(EVENT_DETONATE, phase.detonateAt);
        events.ScheduleEvent(EVENT_ANIMATE, phase.animateAt);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_FROZEN_TEMPEST, 16s);
    }

    // The marks, pools and orbs of a phase end with it. The enchantments stay.
    void ClearGround()
    {
        RemoveZones();
        _branded.clear();
        for (FrostMark const& mark : _marks)
            if (Player* player = ObjectAccessor::GetPlayer(*me, mark.player))
                RemoveAuraFor(player, SPELL_MARK_OF_FROST);
        _marks.clear();
        ForEachSummon(NPC_ARCANE_ORB, [](Creature* orb) { orb->DespawnOrUnsummon(); });
    }

    void EverySecond()
    {
        uint32 const length = Phases[_phase].seconds;
        if (++_phaseTime >= length && !me->HasUnitState(UNIT_STATE_CASTING))
            StartPhase((_phase + 1) % PHASE_COUNT);
        else
            SetEnergy(me, 100 - 100 * std::min(_phaseTime, length) / length);

        WatchBranded();
        RelieveTank(me, SPELL_ANNIHILATED, 1, ArenaRadius);
        if (IsTimeUp((IsHeroic() ? 480 : 600) * IN_MILLISECONDS) && !me->HasAura(SPELL_BERSERK))
            DoCastSelf(SPELL_BERSERK, true);
    }

    void Mark()
    {
        switch (_phase)
        {
            case PHASE_FROST:
                ChooseForFrost();
                break;
            case PHASE_FIRE:
                ChooseForCharge(1);
                break;
            default:
                if (Player* target = PickFarFighter(me, ArenaCenter, ArenaRadius))
                    ThrowOrb(me->GetPosition(), target);
                break;
        }
    }

    void Replicate()
    {
        switch (_phase)
        {
            case PHASE_FROST:
                ChooseForFrost();
                break;
            case PHASE_FIRE:
                ChooseForCharge(OnePer(me->GetMap(), 5, 2, 5));
                break;
            default:
                for (Milliseconds delay : { 1ms, 2100ms, 4200ms })
                    scheduler.Schedule(delay, [this](TaskContext /*context*/) { ReplicateOrbs(); });
                break;
        }
    }

    void Detonate()
    {
        switch (_phase)
        {
            case PHASE_FROST:
                for (FrostMark const& mark : _marks)
                    if (Player* player = ObjectAccessor::GetPlayer(*me, mark.player))
                    {
                        RemoveAuraFor(player, SPELL_MARK_OF_FROST);
                        LeaveOnGround(player->GetPosition(), SPELL_POOL_OF_FROST_LOOK);
                    }
                _marks.clear();
                break;
            case PHASE_FIRE:
            {
                GuidVector const branded = std::move(_branded);
                _branded.clear();
                for (ObjectGuid const& guid : branded)
                    if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                    {
                        RemoveAuraFor(player, SPELL_SEARING_BRAND);
                        LeaveOnGround(player->GetPosition(), SPELL_BURNING_GROUND_LOOK);
                    }
                break;
            }
            default:
                ForEachSummon(NPC_ARCANE_ORB, [this](Creature* orb) { SendOrb(orb); });
                break;
        }
    }

    // What the detonation has left rises to fight. A raid of bots could not get over eight of them.
    void Animate()
    {
        AlurielPhase const& phase = Phases[_phase];
        std::vector<Position> places;
        for (Creature* mark : GetZoneMarks(phase.ground))
            places.push_back(mark->GetPosition());
        ClearGround();

        Acore::Containers::RandomShuffle(places);
        places.resize(std::min(places.size(), OnePer(me->GetMap(), 5, 2, 4)));
        for (Position const& place : places)
            me->SummonCreature(phase.enchantment, place, TEMPSUMMON_MANUAL_DESPAWN);
    }

    // It stays until she animates it, at the latest until the end of the phase.
    void LeaveOnGround(Position const& place, uint32 look)
    {
        AddZone(GroundPoint(me, place, 0.0f, 0.0f), GroundRadius, 60s, look, Phases[_phase].ground, 5);
    }

    // ---- Annihilate ------------------------------------------------------------------------------------------------
    void Annihilate()
    {
        scheduler.Schedule(400ms, [this](TaskContext context)
        {
            if (!me->HasUnitState(UNIT_STATE_CASTING))
                return;

            AnnihilateBlow();
            if (context.GetRepeatCounter() + 1 < AnnihilateBlows)
                context.Repeat(500ms);
        });
    }

    // Up to two share a blow: the one who holds her and the nearest one beside him in front of her.
    void AnnihilateBlow()
    {
        Unit* victim = me->GetVictim();
        if (!victim || !me->IsWithinCombatRange(victim, AnnihilateReach))
            return;

        Player* helper = nullptr;
        for (Player* player : Fighters())
            if (player != victim
                && IsInCone(me->GetPosition(), me->GetAngle(victim), AnnihilateWidth, AnnihilateReach,
                    player->GetPosition())
                && (!helper || me->GetExactDist2d(player) < me->GetExactDist2d(helper)))
                helper = player;

        float const share = helper ? 0.5f : 1.0f;
        Strike(me, victim, SPELL_ANNIHILATE_HIT, helper ? 4 : 7, share);
        if (helper)
            Strike(me, helper, SPELL_ANNIHILATE_HIT, 5, share);
    }

    // ---- frost -----------------------------------------------------------------------------------------------------
    // Always two: a mark can only be passed on with the help of another one.
    void ChooseForFrost()
    {
        for (Player* player : PickVictims(me, ArenaRadius, 2, SPELL_MARK_OF_FROST))
        {
            me->AddAura(SpellFor(me, SPELL_MARK_OF_FROST_WARNING), player);
            ObjectGuid const guid = player->GetGUID();
            scheduler.Schedule(5s, [this, guid](TaskContext /*context*/)
            {
                if (_phase == PHASE_FROST)
                    AddMarkOfFrost(guid, FrostTime);
            });
        }
    }

    void AddMarkOfFrost(ObjectGuid const& guid, uint32 time)
    {
        Player* player = ObjectAccessor::GetPlayer(*me, guid);
        if (!player || !player->IsAlive() || HasAuraFor(player, SPELL_MARK_OF_FROST))
            return;

        if (Aura* aura = me->AddAura(SpellFor(me, SPELL_MARK_OF_FROST), player))
        {
            aura->SetDuration(int32(time));
            _marks.push_back({ guid, time, 0 });
        }
    }

    void UpdateMarksOfFrost()
    {
        _frostTime += FrostPulse;
        bool const isTick = _frostTime >= FrostTick;
        if (isTick)
            _frostTime = 0;

        for (FrostMark& mark : _marks)
        {
            mark.age += FrostPulse;
            mark.left -= std::min(mark.left, FrostPulse);
        }
        std::erase_if(_marks, [this](FrostMark const& mark)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, mark.player);
            if (player && player->IsAlive() && mark.left)
                return false;

            if (player)
                RemoveAuraFor(player, SPELL_MARK_OF_FROST);
            return true;
        });

        if (isTick)
        {
            std::unordered_set<ObjectGuid> hurtBots;
            for (FrostMark const& mark : _marks)
                if (Player* player = ObjectAccessor::GetPlayer(*me, mark.player))
                    SpreadFrost(player, hurtBots);
        }

        for (std::size_t first = 0; first < _marks.size(); ++first)
            for (std::size_t second = first + 1; second < _marks.size(); ++second)
                if (HaveMet(_marks[first], _marks[second]))
                {
                    PassMarksOn(_marks[first], _marks[second]);
                    return;
                }
    }

    // The bearer gets colder with every tick, so he takes more than those around him. Bots stand close together and are
    // hurt by one mark only.
    void SpreadFrost(Player* bearer, std::unordered_set<ObjectGuid>& hurtBots)
    {
        if (!bearer->IsAlive())
            return;

        HoldAura(me, bearer, SPELL_MARK_OF_FROST_HIT, 2s);
        me->AddAura(SpellFor(me, SPELL_FROSTBITTEN), bearer);
        float const more = ValueOf(me, SPELL_FROSTBITTEN, EFFECT_1) / 100.0f;
        for (Player* player : GetFighters(me->GetMap(), bearer->GetPosition(), FrostRadius))
        {
            if (IsBot(player) && !hurtBots.insert(player->GetGUID()).second)
                continue;

            Aura const* cold = GetAuraFor(player, SPELL_FROSTBITTEN);
            Strike(me, player, SPELL_MARK_OF_FROST_HIT, 6, 1.0f + (cold ? cold->GetStackAmount() * more : 0.0f));
        }
    }

    bool HaveMet(FrostMark const& first, FrostMark const& second) const
    {
        Player* one = ObjectAccessor::GetPlayer(*me, first.player);
        Player* other = ObjectAccessor::GetPlayer(*me, second.player);
        if (!one || !other || !one->IsAlive() || !other->IsAlive() || first.age < FrostTick || second.age < FrostTick)
            return false;

        if (IsBot(one) && IsBot(other))
            return first.age >= FrostTimeOfBots && second.age >= FrostTimeOfBots;

        return one->IsWithinDist2d(other, FrostTouch);
    }

    // Copies: the list changes here.
    void PassMarksOn(FrostMark first, FrostMark second)
    {
        Player* one = ObjectAccessor::GetPlayer(*me, first.player);
        Player* other = ObjectAccessor::GetPlayer(*me, second.player);
        std::erase_if(_marks, [&first, &second](FrostMark const& mark)
        {
            return mark.player == first.player || mark.player == second.player;
        });

        for (Player* player : { one, other })
            RemoveAuraFor(player, SPELL_MARK_OF_FROST);

        if (!IsBot(one) || !IsBot(other))
        {
            Position const place = one->GetPosition();
            PushFrom(other->GetPosition(), one, 7.0f, 7.5f);
            PushFrom(place, other, 7.0f, 7.5f);
        }

        // Both marks burst.
        for (Player* player : Fighters())
            Strike(me, player, SPELL_MARK_OF_FROST_EXPLOSION, 8, 2.0f);

        for (FrostMark const& mark : { first, second })
            AddMarkOfFrost(NextForFrost(mark.player), mark.left);
    }

    // The nearest one who is not cold yet; the tanks only if there is nobody else, and at the last the bearer himself.
    ObjectGuid NextForFrost(ObjectGuid const& bearer) const
    {
        Player* from = ObjectAccessor::GetPlayer(*me, bearer);
        if (!from)
            return bearer;

        ObjectGuid next = bearer;
        float best = 0.0f;
        for (Player* player : Fighters())
        {
            if (player == from || HasAuraFor(player, SPELL_MARK_OF_FROST))
                continue;

            float cost = from->GetExactDist2d(player);
            if (HasAuraFor(player, SPELL_FROSTBITTEN))
                cost += 1000.0f;
            if (IsTank(player))
                cost += 2000.0f;
            if (next == bearer || cost < best)
            {
                next = player->GetGUID();
                best = cost;
            }
        }

        return next;
    }

    // ---- fire ------------------------------------------------------------------------------------------------------
    // The first one is hers, the others belong to images of her.
    void ChooseForCharge(std::size_t count)
    {
        Creature* charger = me;
        for (Player* target : PickVictims(me, ArenaRadius, count, SPELL_SEARING_BRAND))
        {
            if (!charger)
            {
                Position const place = GroundPoint(me, me->GetPosition(), frand(2.0f, 5.0f), RandomAngle());
                charger = me->SummonCreature(NPC_ALURIEL_IMAGE, place, TEMPSUMMON_TIMED_DESPAWN,
                    12 * IN_MILLISECONDS);
                if (!charger)
                    return;

                MakeProp(charger);
                FaceNow(charger, target);
            }

            me->AddAura(SpellFor(me, SPELL_SEARING_BRAND_WARNING), target);
            ObjectGuid const chargerGuid = charger->GetGUID();
            ObjectGuid const targetGuid = target->GetGUID();
            scheduler.Schedule(5s, [this, chargerGuid, targetGuid](TaskContext /*context*/)
            {
                Creature* runner = me->GetMap()->GetCreature(chargerGuid);
                if (runner && runner->IsAlive())
                    Charge(runner, ObjectAccessor::GetPlayer(*me, targetGuid));
            });
            charger = nullptr;
        }
    }

    void Charge(Creature* charger, Player* target)
    {
        if (!target || !target->IsAlive() || !target->IsWithinDist2d(&ArenaCenter, ArenaRadius))
        {
            if (charger != me)
                charger->DespawnOrUnsummon();
            return;
        }

        Position const start = charger->GetPosition();
        Position const goal = target->GetPosition();
        float const angle = start.GetAngle(&goal);
        float const length = start.GetExactDist2d(goal);
        for (Player* player : Fighters())
        {
            if (player == target || HasAuraFor(player, SPELL_SEARING_BRAND)
                || start.GetExactDist2d(player) > length + ChargeHalfWidth
                || DistanceToRay(start, angle, player->GetPosition()) > ChargeHalfWidth)
                continue;

            Strike(me, player, SPELL_BLAZING_CHARGE, 10);
            PushFrom(start, player, 10.0f, 7.0f);
        }

        RemoveAuraFor(target, SPELL_SEARING_BRAND_WARNING);
        StrikeFor(me, target, SPELL_SEARING_BRAND,
            SpareBot(target, LegionAmount(IsHeroic() ? BrandBlowHeroic : BrandBlowNormal), 20));
        _branded.push_back(target->GetGUID());
        if (target->IsAlive())
            if (Aura* brand = me->AddAura(SpellFor(me, SPELL_SEARING_BRAND), target))
                if (AuraEffect* burn = brand->GetEffect(EFFECT_0))
                    burn->ChangeAmount(SpareBot(target, burn->GetAmount(), 4));

        charger->GetMotionMaster()->MoveCharge(goal.GetPositionX(), goal.GetPositionY(), goal.GetPositionZ());
        if (charger != me)
            charger->DespawnOrUnsummon(Milliseconds(uint32(length / SPEED_CHARGE * IN_MILLISECONDS)) + 800ms);
    }

    // Whoever dies with a brand leaves burning ground at once.
    void WatchBranded()
    {
        std::vector<Position> fallen;
        std::erase_if(_branded, [this, &fallen](ObjectGuid const& guid)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            if (player && !player->IsAlive())
                fallen.push_back(player->GetPosition());

            return !player || !player->IsAlive() || !HasAuraFor(player, SPELL_SEARING_BRAND);
        });

        for (Position const& place : fallen)
            if (place.GetExactDist2d(ArenaCenter) <= ArenaRadius)
                LeaveOnGround(place, SPELL_BURNING_GROUND_LOOK);
    }

    // ---- arcane ----------------------------------------------------------------------------------------------------
    // It comes down beside its target, on the side away from her: her place has to stay free.
    void ThrowOrb(Position const& from, Player* target)
    {
        float const angle = me->GetAngle(target) + frand(-float(M_PI) / 2.0f, float(M_PI) / 2.0f);
        Position place = GroundPoint(me, target->GetPosition(), frand(9.0f, 15.0f), angle);
        place.m_positionZ += 1.0f;
        Creature* orb = me->SummonCreature(NPC_ARCANE_ORB, from, TEMPSUMMON_MANUAL_DESPAWN);
        if (!orb)
            return;

        MakeProp(orb);
        orb->SetDisableGravity(true);
        orb->SetHomePosition(place);
        FlyTo(orb, place, OrbSpeedThrow);
        ShowLook(orb, SPELL_ARCANE_ORB_LOOK);
        // It burns twice a second. A detonated orb has lost its look and burns nobody any more.
        AddZone(orb, OrbRadius, SPELL_ARCANE_ORB, [this](Creature* mark, Player* player)
        {
            if (HasAuraFor(mark, SPELL_ARCANE_ORB_LOOK))
                Strike(me, player, SPELL_ARCANE_ORB, 5, 2.0f);
        });
    }

    void ReplicateOrbs()
    {
        std::vector<Position> places;
        ForEachSummon(NPC_ARCANE_ORB, [&places](Creature* orb) { places.push_back(orb->GetPosition()); });
        std::size_t const most = OnePer(me->GetMap(), 4, 3, 6);
        std::size_t count = places.size();
        for (Position const& place : places)
            if (count < most)
                if (Player* target = PickFighter(me->GetMap(), ArenaCenter, ArenaRadius))
                {
                    ThrowOrb(place, target);
                    ++count;
                }
    }

    void LetOrbsDrift()
    {
        ForEachSummon(NPC_ARCANE_ORB, [](Creature* orb)
        {
            if (HasAuraFor(orb, SPELL_ARCANE_ORB_LOOK) && orb->GetExactDist2d(orb->GetHomePosition()) <= 6.0f)
                FlyTo(orb, PointFrom(orb->GetHomePosition(), frand(0.0f, 5.0f), RandomAngle()), OrbSpeed);
        });
    }

    // Up, then down on somebody.
    void SendOrb(Creature* orb)
    {
        HideLook(orb, SPELL_ARCANE_ORB_LOOK);
        Position above = orb->GetPosition();
        above.m_positionZ += OrbHeight;
        FlyTo(orb, above, OrbSpeedRise);

        ObjectGuid const guid = orb->GetGUID();
        scheduler.Schedule(4500ms, 6500ms, [this, guid](TaskContext /*context*/)
        {
            Creature* orb = me->GetMap()->GetCreature(guid);
            Player* target = PickFighter(me->GetMap(), ArenaCenter, ArenaRadius);
            if (!orb || !target)
                return;

            Position const place = GroundPoint(me, target->GetPosition(), 0.0f, 0.0f);
            float const time = std::min(orb->GetExactDist(place) / OrbSpeedChase, OrbLongestChase);
            Milliseconds const delay(uint32(time * IN_MILLISECONDS));
            PlaceMark(me, place, delay, SPELL_ARCANE_ORB_GOAL);
            FlyTo(orb, place, orb->GetExactDist(place) / time);
            scheduler.Schedule(delay, [this, guid, place](TaskContext /*context*/)
            {
                if (Creature* orb = me->GetMap()->GetCreature(guid))
                    orb->DespawnOrUnsummon(300ms);
                BurstOrb(place);
            });
        });
    }

    // Two percent less for every yard.
    void BurstOrb(Position const& place)
    {
        if (_phase != PHASE_ARCANE)
            return;

        for (Player* player : Fighters())
            Strike(me, player, SPELL_ARCANE_ORB_DETONATION, 12,
                std::max(1.0f - player->GetExactDist2d(place) / 50.0f, 0.01f));
        LeaveOnGround(place, SPELL_ARCANE_ORB_DETONATION);
    }

    // ---- the enchantments ------------------------------------------------------------------------------------------
    // Each Icy Enchantment does it once.
    void CallFrozenTempest()
    {
        GuidVector ready;
        ForEachSummon(NPC_ICY_ENCHANTMENT, [&ready](Creature* enchantment)
        {
            if (enchantment->IsAlive() && enchantment->IsInCombat() && !enchantment->AI()->GetData(0))
                ready.push_back(enchantment->GetGUID());
        });

        if (!ready.empty())
            SendAction(me->GetMap()->GetCreature(Acore::Containers::SelectRandomContainerElement(ready)), ACTION_START);
    }

    std::vector<FrostMark> _marks;
    GuidVector _branded;
    uint8 _phase = PHASE_FROST;
    uint32 _phaseTime = 0;
    uint32 _frostTime = 0;
};

// What the three kinds of enchantments share: they need two seconds to rise.
struct AlurielEnchantmentAI : public NightholdAddAI
{
    AlurielEnchantmentAI(Creature* creature) : NightholdAddAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->m_Events.AddEventAtOffset([this]()
        {
            me->SetReactState(REACT_AGGRESSIVE);
            DoZoneInCombat(me, 100.0f);
            Rise();
        }, 2s);
    }

protected:
    virtual void Rise() { }
};

// 107237 - Icy Enchantment
struct npc_aluriel_icy_enchantment : public AlurielEnchantmentAI
{
    npc_aluriel_icy_enchantment(Creature* creature) : AlurielEnchantmentAI(creature)
    {
        MakeSteadfast(me);
    }

    uint32 GetData(uint32 /*type*/) const override { return _hasStormed ? 1 : 0; }

    void DoAction(int32 action) override
    {
        if (action != ACTION_START || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        Player* target = PickFighter(me->GetMap(), ArenaCenter, ArenaRadius, [](Player* player)
        {
            return !IsTank(player) && !HasAuraFor(player, SPELL_MARK_OF_FROST);
        });
        if (!target)
            return;

        _hasStormed = true;
        me->NearTeleportTo(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
            me->GetOrientation());
        DoCastSelf(SPELL_FROZEN_TEMPEST);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SpellFor(me, SPELL_FROZEN_TEMPEST))
            Pulse(me, 1s, [this](Unit* /*unit*/) { return Storm(); });
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        AlurielEnchantmentAI::DamageTaken(attacker, damage, type, school);
        if (IsStorming())
            damage *= 2;
    }

protected:
    void Rise() override { DoCastSelf(SPELL_BURST_OF_ICE, true); }

private:
    bool IsStorming() const
    {
        Spell const* spell = me->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
        return spell && spell->GetSpellInfo()->Id == SpellFor(me, SPELL_FROZEN_TEMPEST);
    }

    // Once a second: who is inside is hurt, who was and is no more freezes. False at the end.
    bool Storm()
    {
        if (!me->IsAlive() || !IsStorming())
            return false;

        std::unordered_set<ObjectGuid> inside;
        for (Player* player : GetFighters(me->GetMap(), ArenaCenter, ArenaRadius))
        {
            if (player->IsWithinDist2d(me, TempestRadius))
            {
                inside.insert(player->GetGUID());
                HurtIn(me, player, SPELL_FROZEN_TEMPEST_HIT, 4);
            }
            else if (_inside.count(player->GetGUID()))
                Entomb(player);
        }
        _inside = std::move(inside);
        return true;
    }

    // Others have to break the ice. Bots would not.
    void Entomb(Player* player)
    {
        Creature* aluriel = FindCreature(instance, DATA_ALURIEL);
        if (!aluriel || IsBot(player) || IsMostlyBots(me->GetMap()))
        {
            HoldAura(me, player, SPELL_FROZEN, 5s);
            return;
        }

        Creature* shards = aluriel->SummonCreature(NPC_ICE_SHARDS, player->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
            10 * IN_MILLISECONDS);
        if (!shards)
            return;

        shards->AI()->SetGUID(player->GetGUID());
        HoldAura(shards, player, SPELL_ENTOMBED_IN_ICE, 10s);
    }

    std::unordered_set<ObjectGuid> _inside;
    bool _hasStormed = false;
};

// 107285 - Fiery Enchantment
struct npc_aluriel_fiery_enchantment : public AlurielEnchantmentAI
{
    npc_aluriel_fiery_enchantment(Creature* creature) : AlurielEnchantmentAI(creature)
    {
        me->SetCombatMovement(!IsHeroic());
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BOUND_IN_FLAME:
                CountBrothers();
                events.Repeat(3s);
                break;
            case EVENT_PYROBLAST:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                    DoCast(target, SPELL_PYROBLAST);
                events.Repeat(7s);
                break;
            default:
                break;
        }
    }

protected:
    void Rise() override
    {
        DoCastSelf(SPELL_BURST_OF_FLAME, true);
        if (!IsHeroic())
            return;

        events.ScheduleEvent(EVENT_BOUND_IN_FLAME, 1s);
        events.ScheduleEvent(EVENT_PYROBLAST, 3s, 5s);
    }

private:
    // The closer they stand to each other, the stronger they are: players should drop the brands far apart.
    void CountBrothers()
    {
        std::list<Creature*> brothers;
        me->GetCreatureListWithEntryInGrid(brothers, me->GetEntry(), 6.5f);
        std::erase_if(brothers, [this](Creature* brother) { return brother == me || !brother->IsAlive(); });
        if (brothers.empty())
            RemoveAuraFor(me, SPELL_BOUND_IN_FLAME);
        else
            me->SetAuraStack(SpellFor(me, SPELL_BOUND_IN_FLAME), me, uint32(brothers.size()));
    }
};

// 107287 - Arcane Enchantment
struct npc_aluriel_arcane_enchantment : public AlurielEnchantmentAI
{
    npc_aluriel_arcane_enchantment(Creature* creature) : AlurielEnchantmentAI(creature)
    {
        me->SetCombatMovement(!IsHeroic());
    }

protected:
    void Rise() override
    {
        if (!IsHeroic())
        {
            DoCastSelf(SPELL_BURST_OF_MAGIC, true);
            return;
        }

        DoCastSelf(SPELL_ARMAGEDDON);
        me->m_Events.AddEventAtOffset([this]()
        {
            if (!me->IsAlive())
                return;

            for (Player* player : GetFighters(me->GetMap(), ArenaCenter, ArenaRadius))
            {
                Strike(me, player, SPELL_ARMAGEDDON_HIT, 15);
                PushFrom(me->GetPosition(), player, 10.0f, 12.0f);
            }
            me->KillSelf();
        }, Milliseconds(ArmageddonTime));
    }
};

// 107592 - Ice Shards
struct npc_aluriel_ice_shards : public ScriptedAI
{
    npc_aluriel_ice_shards(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        MakeSteadfast(me);
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override { _prisoner = guid; }

    void JustDied(Unit* /*killer*/) override
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, _prisoner))
            RemoveAuraFor(player, SPELL_ENTOMBED_IN_ICE);
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    ObjectGuid _prisoner;
};

void AddSC_dc_boss_spellblade_aluriel()
{
    RegisterNightholdCreatureAI(boss_spellblade_aluriel);
    RegisterNightholdCreatureAI(npc_aluriel_icy_enchantment);
    RegisterNightholdCreatureAI(npc_aluriel_fiery_enchantment);
    RegisterNightholdCreatureAI(npc_aluriel_arcane_enchantment);
    RegisterNightholdCreatureAI(npc_aluriel_ice_shards);
}
