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
 * The Nighthold - High Botanist Tel'arn
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheNighthold/boss_high_botanist_telarn.cpp at 9fa16d1ff).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_high_botanist_telarn          creature 104528
 *   npc_telarn_aspect                  creature 109038, 109041
 *   npc_telarn_parasitic_lasher        creature 109075
 *   npc_telarn_plasma_sphere           creature 109804
 *   npc_telarn_duskwatch_weaver        creature 112973
 *
 * He commands sun, night and nature. Alone he has one attack of each: rings of suns close in on a player, three growing
 * explosions follow each other where a player stood, and a parasite roots a player until somebody dispels it, then
 * lashers grow there and look for the next one. Every swing leaves a mark on his tank, and hits all who have marks. At
 * 75 percent the Solarist steps out of him, at 50 percent the Naturalist, and he himself stays as the Arcanist. All
 * three have the same health. The Solarist throws flares and calls spheres that burn down and explode, each worse than
 * the last if it comes too soon; the Naturalist sows spores and lets a pool grow that heals whoever of the three stands
 * in it. Whom the Arcanist marks with the Call of Night needs one player beside him, but none who is marked as well.
 *
 * DC deltas vs LegionCore:
 *   * Every blow against one of the three takes the same health off the others, no creature apart holds the health.
 *   * Rings, explosions, spores, marks and the pool are worked out by the script of the boss, for all three.
 *   * Spores hurt a little later than they land. The pool goes after a minute, before the next one grows.
 *   * A Parasitic Fetter ends by itself after 20 seconds, and there is a limit to the lashers.
 *   * Bots stay where they are: they take a part of the damage, hold no more than five marks of his swings and change
 *     tanks then, and are free of the fetter after six seconds. With mostly bots one lasher grows instead of two, the
 *     spheres do not make each other worse, and the pool heals for twelve seconds and never more than for one of them.
 *   * Mythic only and not ported: all three from the start, the infusions of the dead, the spheres of chaos.
 */

#include "SpellAuraEffects.h"
#include "the_nighthold_dc.h"
#include <map>

using namespace Nighthold;
using namespace DCNighthold;

namespace
{
enum TelarnSpells
{
    SPELL_BERSERK                   = 47008,        // stock
    SPELL_RECURSIVE_STRIKES         = 218503,       // the mark of a swing
    SPELL_RECURSIVE_STRIKES_HIT     = 218508,

    // Sun
    SPELL_SOLAR_COLLAPSE            = 218148,       // the cast
    SPELL_SOLAR_COLLAPSE_SUN        = 218152,       // look: one sun, its missile explodes with the next one
    SPELL_SOLAR_COLLAPSE_HIT        = 218155,

    // Nature
    SPELL_PARASITIC_FETTER_CAST     = 218424,
    SPELL_PARASITIC_FETTER          = 218304,       // to be dispelled
    SPELL_PARASITIC_FETTER_ROOT     = 219340,
    SPELL_PARASITIC_FIXATE          = 218342,       // look: whom a lasher wants
    SPELL_RAMPANT_GROWTH            = 219248,

    // Night
    SPELL_CONTROLLED_CHAOS          = 218438,       // the cast
    SPELL_CONTROLLED_CHAOS_10       = 218463,
    SPELL_CONTROLLED_CHAOS_20       = 218466,
    SPELL_CONTROLLED_CHAOS_30       = 218470,
    SPELL_CONTROLLED_CHAOS_ALL      = 219950,       // every explosion on everybody
    SPELL_CALL_OF_NIGHT_CAST        = 218807,
    SPELL_CALL_OF_NIGHT             = 218809,
    SPELL_CALL_OF_NIGHT_SIZE        = 218821,
    SPELL_ARCANE_ECLIPSE            = 218838,

    // He divides
    SPELL_NIGHTOSIS_SOLARIST        = 216830,       // the cast
    SPELL_NIGHTOSIS_NATURALIST      = 216877,       // the cast
    SPELL_LOOK_WITHOUT_SUN          = 216832,
    SPELL_LOOK_ARCANIST             = 216878,
    SPELL_ARCANE_DISSOLVE_IN        = 228343,       // look

    // Solarist
    SPELL_FLARE                     = 218806,
    SPELL_PLASMA_SPHERES            = 218774,       // the cast
    SPELL_PLASMA_SPHERE             = 218520,       // burns itself down
    SPELL_PLASMA_EXPLOSION          = 218780,

    // Naturalist
    SPELL_TOXIC_SPORES_CAST         = 219049,
    SPELL_TOXIC_SPORES_THROW        = 219233,       // look: the missile
    SPELL_TOXIC_SPORES              = 219235,
    SPELL_GRACE_OF_NATURE           = 218927,       // the cast, and the look of the pool
    SPELL_GRACE_OF_NATURE_HEALING   = 219009,       // tells that one of them stands in it

    // Before the fight
    SPELL_MANA_ORB_LOOK             = 224840,
    SPELL_ARCANE_CHANNEL            = 224861        // look
};

enum TelarnTexts
{
    SAY_AGGRO                       = 0,
    SAY_SOLAR_COLLAPSE              = 1,
    SAY_PARASITIC_FETTER            = 2,
    SAY_CONTROLLED_CHAOS            = 3,
    SAY_WARN_CALL_OF_NIGHT          = 4,
    SAY_CALL_OF_NIGHT               = 5,
    SAY_SOLARIST                    = 6,
    SAY_NATURALIST                  = 7,
    SAY_DEATH                       = 8,
    SAY_KILL                        = 9,

    // Solarist
    SAY_S_PLASMA_SPHERES            = 0,
    SAY_S_SOLAR_COLLAPSE            = 1,

    // Naturalist
    SAY_N_PARASITIC_FETTER          = 0,
    SAY_N_GRACE_OF_NATURE           = 1
};

enum TelarnEvents
{
    EVENT_CONTROLLED_CHAOS          = 1,
    EVENT_PARASITIC_FETTER,
    EVENT_SOLAR_COLLAPSE,
    EVENT_CALL_OF_NIGHT,
    EVENT_NIGHTOSIS,

    // Solarist
    EVENT_FLARE,
    EVENT_PLASMA_SPHERES,

    // Naturalist
    EVENT_TOXIC_SPORES,
    EVENT_GRACE_OF_NATURE
};

enum TelarnPhases : uint8
{
    PHASE_ALONE                     = 1,
    PHASE_SOLARIST                  = 2,
    PHASE_NATURALIST                = 3
};

float const RoomRadius              = 75.0f;        // from the orb: he stands 55 yards away from it
float const LeashRadius             = 65.0f;
float const TelarnReach             = 4.5f;         // only his first body has it in the data
int32 const RecursiveStrikesPct     = 15;           // of a swing, for every mark
uint8 const BotMarks                = 5;
float const SunRadius               = 4.0f;
float const SporeSpread             = 4.0f;
float const SporeRadius             = 1.5f;
float const SporeMissileSpeed       = 24.0f;        // yards in a second
float const PoolRadius              = 8.0f;
float const PoolHealPct             = 1.0f;         // every four seconds, for each of the three who stands in it
float const NightReach              = 5.0f;
float const EclipseRadius           = 8.0f;
float const LasherReach             = 3.0f;
uint8 const LasherMaxGrowth         = 10;
uint8 const LasherSteadfastGrowth   = 5;            // from here on nothing stops it

Position const RoomCenter           = { 635.94f, 2793.02f, 125.40f };
Position const OrbPlace             = { 635.94f, 2793.02f, 133.21f, 1.35f };

Position const SpherePlaces[] =
{
    { 655.05f, 2777.77f, 125.39f }, { 610.00f, 2787.85f, 125.40f }, { 640.28f, 2817.88f, 125.39f }
};

// The suns close in, a ring every second.
struct SunRing
{
    float Distance;
    uint8 Suns;
};
SunRing const SunRings[] = { { 25.0f, 12 }, { 20.0f, 12 }, { 15.0f, 6 }, { 10.0f, 6 }, { 5.0f, 6 }, { 0.0f, 1 } };

struct ChaosBlast
{
    uint32 Spell;
    float Radius;
};
ChaosBlast const ChaosBlasts[] =
{
    { SPELL_CONTROLLED_CHAOS_10, 10.0f }, { SPELL_CONTROLLED_CHAOS_20, 20.0f }, { SPELL_CONTROLLED_CHAOS_30, 30.0f }
};
}

// 104528 - High Botanist Tel'arn. What the two who step out of him do is worked out here as well.
struct boss_high_botanist_telarn : public NightholdBossAI
{
    boss_high_botanist_telarn(Creature* creature) :
        NightholdBossAI(creature, DATA_TELARN, RoomCenter, RoomRadius) { }

    void Reset() override
    {
        NightholdBossAI::Reset();
        _aspects.clear();
        _fettered.clear();
        _struck.Clear();
        _phase = PHASE_ALONE;
        _lastKill = 0;
        _isDividing = false;
        _isBerserk = false;
    }

    void JustEngagedWith(Unit* who) override
    {
        NightholdBossAI::JustEngagedWith(who);
        if (!IsFighting())
            return;

        DCPandaria::SayIfText(me, SAY_AGGRO);
        events.ScheduleEvent(EVENT_SOLAR_COLLAPSE, 10s);
        events.ScheduleEvent(EVENT_PARASITIC_FETTER, 20s);
        events.ScheduleEvent(EVENT_CONTROLLED_CHAOS, 35s);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            CheckFetters();
            CheckNight();
            context.Repeat(1s);
        });
    }

    void KilledUnit(Unit* victim) override
    {
        if (!victim->IsPlayer() || _fightTime < _lastKill + 3 * IN_MILLISECONDS)
            return;

        _lastKill = _fightTime;
        DCPandaria::SayIfText(me, SAY_KILL);
    }

    void JustDied(Unit* killer) override
    {
        DCPandaria::SayIfText(me, SAY_DEATH);
        NightholdBossAI::JustDied(killer);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        ShareBlow(me, damage);
    }

    void DamageDealt(Unit* victim, uint32& /*damage*/, DamageEffectType type, SpellSchoolMask /*school*/) override
    {
        // The rest comes after the swing: its victim may not be dead before it has hit.
        if (type == DIRECT_DAMAGE)
            _struck = victim->GetGUID();
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_PARASITIC_LASHER)
            summon->DespawnOrUnsummon(3s);
        else if (summon->GetEntry() == NPC_PLASMA_SPHERE)
        {
            scheduler.Schedule(1ms, [this, place = summon->GetPosition()](TaskContext /*context*/)
            {
                ExplodeSphere(place);
            });
            summon->DespawnOrUnsummon(500ms);
        }
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        NightholdBossAI::OnSpellCast(spell);
        Perform(me, spell);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsEngaged())
        {
            LightOrb();
            return;
        }

        if (!RunFight(diff))
            return;

        if (me->GetExactDist2d(RoomCenter) > LeashRadius)
        {
            EnterEvadeMode(EVADE_REASON_BOUNDARY);
            return;
        }

        if (!_isBerserk && IsTimeUp(15 * MINUTE * IN_MILLISECONDS))
        {
            _isBerserk = true;
            DoCastSelf(SPELL_BERSERK, true);
        }

        CheckPhase();
        RunEvents();
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
        RepeatStrikes();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CONTROLLED_CHAOS:
                DCPandaria::SayIfText(me, SAY_CONTROLLED_CHAOS);
                DoCastSelf(SPELL_CONTROLLED_CHAOS);
                events.Repeat(_phase == PHASE_ALONE ? 35s : _phase == PHASE_SOLARIST ? 40s : 50s);
                break;
            case EVENT_PARASITIC_FETTER:
                DCPandaria::SayIfText(me, SAY_PARASITIC_FETTER);
                DoCastSelf(SPELL_PARASITIC_FETTER_CAST);
                events.Repeat(_phase == PHASE_ALONE ? 35s : 40s);
                break;
            case EVENT_SOLAR_COLLAPSE:
                DCPandaria::SayIfText(me, SAY_SOLAR_COLLAPSE);
                DoCastSelf(SPELL_SOLAR_COLLAPSE);
                events.Repeat(35s);
                break;
            case EVENT_CALL_OF_NIGHT:
                DCPandaria::SayIfText(me, SAY_WARN_CALL_OF_NIGHT);
                DCPandaria::SayIfText(me, SAY_CALL_OF_NIGHT);
                DoCastSelf(SPELL_CALL_OF_NIGHT_CAST);
                events.Repeat(50s);
                break;
            case EVENT_NIGHTOSIS:
                DoCastSelf(_phase == PHASE_ALONE ? SPELL_NIGHTOSIS_SOLARIST : SPELL_NIGHTOSIS_NATURALIST);
                // If something breaks the cast he tries again; Divide takes this event away.
                events.Repeat(4s);
                break;
            default:
                break;
        }
    }

    // ---- what the others need --------------------------------------------------------------------------------------
    // A cast of one of the three is done.
    void Perform(Creature* caster, SpellInfo const* spell)
    {
        auto const isSpell = [this, spell](uint32 spellId) { return spell->Id == SpellFor(me, spellId); };
        if (isSpell(SPELL_SOLAR_COLLAPSE))
            CallSuns();
        else if (isSpell(SPELL_CONTROLLED_CHAOS))
            StartChaos();
        else if (isSpell(SPELL_PARASITIC_FETTER_CAST))
        {
            for (Player* player : PickVictims(me, RoomRadius, 1, SPELL_PARASITIC_FETTER))
                Fetter(player, 0);
        }
        else if (isSpell(SPELL_CALL_OF_NIGHT_CAST))
            CallNight();
        else if (isSpell(SPELL_NIGHTOSIS_SOLARIST) || isSpell(SPELL_NIGHTOSIS_NATURALIST))
            Divide();
        else if (isSpell(SPELL_PLASMA_SPHERES))
        {
            for (Position const& place : SpherePlaces)
                me->SummonCreature(NPC_PLASMA_SPHERE, place, TEMPSUMMON_TIMED_DESPAWN, 30 * IN_MILLISECONDS);
        }
        else if (isSpell(SPELL_TOXIC_SPORES_CAST))
            ThrowSpores(caster);
        else if (isSpell(SPELL_GRACE_OF_NATURE))
        {
            // The pool wears the look, not the one who made it.
            RemoveAuraFor(caster, SPELL_GRACE_OF_NATURE);
            GrowPool(caster->GetPosition());
        }
    }

    // The three are one: what one of them loses the others lose too.
    void ShareBlow(Creature* struck, uint32 damage)
    {
        if (!damage)
            return;

        if (struck != me && me->IsAlive())
            ShareDamage(me, damage);
        for (ObjectGuid const& guid : _aspects)
            if (guid != struck->GetGUID())
                if (Creature* aspect = me->GetMap()->GetCreature(guid))
                    if (aspect->IsAlive())
                        ShareDamage(aspect, damage);
    }

    // Roots a player until somebody takes it off. The health of the lasher that did it goes to those that come of it,
    // 0 = it was no lasher. False if the player is immune.
    bool Fetter(Player* player, uint32 lasherHealth)
    {
        Milliseconds const time = IsBot(player) ? 6s : 20s;
        if (!HoldAura(me, player, SPELL_PARASITIC_FETTER, time))
            return false;

        HoldAura(me, player, SPELL_PARASITIC_FETTER_ROOT, time);
        _fettered[player->GetGUID()] = lasherHealth;
        return true;
    }

protected:
    void CleanUp() override
    {
        for (uint32 aura : { SPELL_RECURSIVE_STRIKES, SPELL_PARASITIC_FETTER, SPELL_PARASITIC_FETTER_ROOT,
            SPELL_PARASITIC_FIXATE, SPELL_CALL_OF_NIGHT, SPELL_CALL_OF_NIGHT_SIZE, SPELL_PLASMA_EXPLOSION,
            SPELL_TOXIC_SPORES })
            RemoveAuraFromPlayers(me, aura);
        me->RemoveAurasDueToSpell(SPELL_LOOK_WITHOUT_SUN);
        me->RemoveAurasDueToSpell(SPELL_LOOK_ARCANIST);
    }

private:
    // The orb the weavers feed hangs over the room until he is dead.
    void LightOrb()
    {
        if (!me->IsAlive() || me->GetMap()->GetCreature(_orb))
            return;

        if (Creature* orb = PlaceMark(me, OrbPlace, 0ms, SPELL_MANA_ORB_LOOK))
        {
            orb->SetDisableGravity(true);
            _orb = orb->GetGUID();
        }
    }

    // The picture of a blow whose victims the script picks: a helper hits itself with it, for nothing.
    void ShowBlow(Position const& place, uint32 spellId)
    {
        int32 const nothing = 0;
        if (Creature* helper = PlaceMark(me, place, 3s, 0))
            helper->CastCustomSpell(helper, SpellFor(me, spellId), &nothing, nullptr, nullptr, true);
    }

    // ---- his swings ------------------------------------------------------------------------------------------------
    // Every swing marks whom it hits, and hits everybody once more who has marks, the worse the more they are.
    void RepeatStrikes()
    {
        if (!_struck)
            return;

        Player* struck = ObjectAccessor::GetPlayer(*me, _struck);
        _struck.Clear();
        if (struck && struck->IsAlive())
        {
            Aura* marks = GetAuraFor(struck, SPELL_RECURSIVE_STRIKES);
            if (marks && IsBot(struck) && marks->GetStackAmount() >= BotMarks)
                marks->RefreshDuration();
            else
                me->AddAura(SpellFor(me, SPELL_RECURSIVE_STRIKES), struck);
        }

        float const swing = (me->GetFloatValue(UNIT_FIELD_MINDAMAGE) + me->GetFloatValue(UNIT_FIELD_MAXDAMAGE)) / 2.0f;
        for (Player* player : Fighters())
            if (Aura const* marks = GetAuraFor(player, SPELL_RECURSIVE_STRIKES))
                StrikeFor(me, player, SPELL_RECURSIVE_STRIKES_HIT, SpareBot(player,
                    int32(CalculatePct(swing, RecursiveStrikesPct * marks->GetStackAmount())), 10));
        RelieveTank(me, SPELL_RECURSIVE_STRIKES, BotMarks, RoomRadius);
    }

    // ---- the phases ------------------------------------------------------------------------------------------------
    void CheckPhase()
    {
        if (_isDividing || _phase == PHASE_NATURALIST || !me->HealthBelowPct(_phase == PHASE_ALONE ? 76 : 51))
            return;

        _isDividing = true;
        events.Reset();
        DCPandaria::SayIfText(me, _phase == PHASE_ALONE ? SAY_SOLARIST : SAY_NATURALIST);
        events.ScheduleEvent(EVENT_NIGHTOSIS, 100ms);
    }

    void Divide()
    {
        if (!_isDividing)
            return;

        _isDividing = false;
        events.Reset();
        if (_phase == PHASE_ALONE)
        {
            _phase = PHASE_SOLARIST;
            DoCastSelf(SPELL_LOOK_WITHOUT_SUN, true);
            CallAspect(NPC_SOLARIST_TELARN);
            events.ScheduleEvent(EVENT_PARASITIC_FETTER, 22s);
            events.ScheduleEvent(EVENT_CONTROLLED_CHAOS, 42s);
        }
        else
        {
            _phase = PHASE_NATURALIST;
            me->RemoveAurasDueToSpell(SPELL_LOOK_WITHOUT_SUN);
            DoCastSelf(SPELL_LOOK_ARCANIST, true);
            CallAspect(NPC_NATURALIST_TELARN);
            events.ScheduleEvent(EVENT_CALL_OF_NIGHT, 20s);
            events.ScheduleEvent(EVENT_CONTROLLED_CHAOS, 52s);
        }
        me->SetFloatValue(UNIT_FIELD_COMBATREACH, TelarnReach);
    }

    void CallAspect(uint32 entry)
    {
        Creature* aspect = me->SummonCreature(entry, me->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN);
        if (!aspect)
            return;

        _aspects.push_back(aspect->GetGUID());
        aspect->SetMaxHealth(me->GetMaxHealth());
        aspect->SetHealth(me->GetHealth());
        aspect->SetFloatValue(UNIT_FIELD_COMBATREACH, TelarnReach);
    }

    // ---- sun -------------------------------------------------------------------------------------------------------
    std::vector<Position> GetSuns(Position const& center, float first, SunRing const& ring) const
    {
        std::vector<Position> suns;
        for (uint8 number = 0; number < ring.Suns; ++number)
            suns.push_back(GroundPoint(me, center, ring.Distance, first + 2.0f * float(M_PI) * number / ring.Suns));

        return suns;
    }

    // Rings of suns around a player, each a second to be seen before it explodes, the last one in the middle.
    void CallSuns()
    {
        Player* target = PickFarFighter(me, RoomCenter, RoomRadius);
        if (!target)
            return;

        scheduler.Schedule(500ms, [this, place = target->GetPosition(), first = RandomAngle()](TaskContext context)
        {
            std::size_t const number = context.GetRepeatCounter();
            if (number)
                BurnRing(GetSuns(place, first, SunRings[number - 1]));
            if (number == std::size(SunRings))
                return;

            for (Position const& sun : GetSuns(place, first, SunRings[number]))
                MarkTarget(me, sun, 1s, SPELL_SOLAR_COLLAPSE_SUN);
            context.Repeat(1s);
        });
    }

    void BurnRing(std::vector<Position> const& suns)
    {
        for (Player* player : Fighters())
            if (std::any_of(suns.begin(), suns.end(), [player](Position const& sun)
                { return player->GetExactDist2d(sun) <= SunRadius; }))
                Strike(me, player, SPELL_SOLAR_COLLAPSE_HIT, 10);
    }

    // The next one hits twice as hard for five seconds, then three times: the raid has to take them one by one.
    void ExplodeSphere(Position const& place)
    {
        ShowBlow(place, SPELL_PLASMA_EXPLOSION);
        bool const isMild = IsMostlyBots(me->GetMap());
        for (Player* player : Fighters())
        {
            Aura const* burns = GetAuraFor(player, SPELL_PLASMA_EXPLOSION);
            Strike(me, player, SPELL_PLASMA_EXPLOSION, 10,
                burns && !isMild ? 1.0f + burns->GetStackAmount() : 1.0f);
            if (player->IsAlive())
                me->AddAura(SpellFor(me, SPELL_PLASMA_EXPLOSION), player);
        }
    }

    // ---- nature ----------------------------------------------------------------------------------------------------
    void CheckFetters()
    {
        std::vector<std::pair<Position, uint32>> freed;
        std::erase_if(_fettered, [this, &freed](std::pair<ObjectGuid const, uint32> const& fettered)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, fettered.first);
            if (!player || !player->IsAlive())
                return true;

            if (Aura* fetter = GetAuraFor(player, SPELL_PARASITIC_FETTER))
            {
                // A tenth more with every tick.
                AuraEffect* tick = fetter->GetEffect(EFFECT_1);
                if (tick && !IsBot(player))
                    tick->ChangeAmount(tick->GetAmount() + tick->GetBaseAmount() / 10);
                return false;
            }

            RemoveAuraFor(player, SPELL_PARASITIC_FETTER_ROOT);
            freed.emplace_back(player->GetPosition(), fettered.second);
            return true;
        });

        for (auto const& [place, health] : freed)
            GrowLashers(place, health);
    }

    void GrowLashers(Position const& place, uint32 health)
    {
        std::size_t const limit = OnePer(me->GetMap(), 3, 3, 8);
        for (uint8 number = IsMostlyBots(me->GetMap()) ? 1 : 2; number; --number)
        {
            if (CountAlive(NPC_PARASITIC_LASHER) >= limit)
                return;

            Creature* lasher = me->SummonCreature(NPC_PARASITIC_LASHER, GroundPoint(me, place, 5.0f, RandomAngle()),
                TEMPSUMMON_MANUAL_DESPAWN);
            if (lasher && health)
                lasher->SetHealth(std::min(health, lasher->GetMaxHealth()));
        }
    }

    // Two spores fly to a player and lie there for two minutes, or until somebody steps on them.
    void ThrowSpores(Creature* thrower)
    {
        Player* target = PickFarFighter(me, RoomCenter, RoomRadius);
        if (!target)
            return;

        for (uint8 number = 0; number < 2; ++number)
        {
            Position const place = GroundPoint(me, target->GetPosition(), frand(0.0f, SporeSpread), RandomAngle());
            thrower->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                SPELL_TOXIC_SPORES_THROW, true);
            Milliseconds const flight(int32(thrower->GetExactDist(place) / SporeMissileSpeed * IN_MILLISECONDS) + 1);
            scheduler.Schedule(flight, [this, place](TaskContext context)
            {
                Creature* spore = me->SummonCreature(NPC_TOXIC_SPORE, place, TEMPSUMMON_TIMED_DESPAWN,
                    2 * MINUTE * IN_MILLISECONDS);
                if (!spore)
                    return;

                MakeProp(spore);
                context.Schedule(1s, [this, guid = spore->GetGUID()](TaskContext /*context*/) { ArmSpore(guid); });
            });
        }
    }

    void ArmSpore(ObjectGuid const& guid)
    {
        Creature* spore = me->GetMap()->GetCreature(guid);
        if (!spore)
            return;

        AddZone(spore, SporeRadius, SPELL_TOXIC_SPORES, [this](Creature* mark, Player* player)
        {
            if (IsBot(player))
                Strike(me, player, SPELL_TOXIC_SPORES, 5);
            else
                me->CastSpell(player, SPELL_TOXIC_SPORES, true);
            mark->DespawnOrUnsummon(1ms);
        });
    }

    void GrowPool(Position const& place)
    {
        bool const isShort = IsMostlyBots(me->GetMap());
        Creature* pool = PlaceMark(me, place, isShort ? 13s : 1min, SPELL_GRACE_OF_NATURE);
        if (!pool)
            return;

        scheduler.Schedule(4s, [this, isShort, guid = pool->GetGUID()](TaskContext context)
        {
            Creature* waters = me->GetMap()->GetCreature(guid);
            if (!waters)
                return;

            HealIn(waters, isShort);
            context.Repeat(4s);
        });
    }

    // Each of the three who stands in the pool brings health back, for all of them.
    void HealIn(Creature* pool, bool isOnce)
    {
        std::vector<Creature*> telarns{ me };
        for (ObjectGuid const& guid : _aspects)
            if (Creature* aspect = me->GetMap()->GetCreature(guid))
                if (aspect->IsAlive())
                    telarns.push_back(aspect);

        uint32 inside = 0;
        for (Creature* telarn : telarns)
            if (pool->GetExactDist2d(telarn) <= PoolRadius)
            {
                HoldAura(telarn, telarn, SPELL_GRACE_OF_NATURE_HEALING, 4s);
                ++inside;
            }

        if (!inside)
            return;

        uint32 const health = CalculatePct(me->GetMaxHealth(), PoolHealPct * (isOnce ? 1 : inside));
        for (Creature* telarn : telarns)
            telarn->SetHealth(std::min(telarn->GetHealth() + health, telarn->GetMaxHealth()));
    }

    // ---- night -----------------------------------------------------------------------------------------------------
    // Three seconds to get out of the first circle, three more for each of the next two.
    void StartChaos()
    {
        Player* target = PickFarFighter(me, RoomCenter, RoomRadius);
        Creature* helper = target ? PlaceMark(me, target->GetPosition(), 11s, 0) : nullptr;
        if (!helper)
            return;

        scheduler.Schedule(100ms, [this, guid = helper->GetGUID()](TaskContext context)
        {
            Creature* mark = me->GetMap()->GetCreature(guid);
            if (!mark)
                return;

            std::size_t const number = context.GetRepeatCounter();
            if (number)
                Explode(mark->GetPosition(), ChaosBlasts[number - 1]);
            if (number == std::size(ChaosBlasts))
                return;

            int32 const nothing = 0;
            mark->CastCustomSpell(mark, SpellFor(me, ChaosBlasts[number].Spell), &nothing, &nothing, nullptr, false);
            context.Repeat(3100ms);
        });
    }

    void Explode(Position const& place, ChaosBlast const& blast)
    {
        for (Player* player : Fighters())
        {
            if (player->GetExactDist2d(place) <= blast.Radius)
                Strike(me, player, blast.Spell, 10);
            Strike(me, player, SPELL_CONTROLLED_CHAOS_ALL, 5);
        }
    }

    void CallNight()
    {
        for (Player* player : PickVictims(me, RoomRadius, OnePer(me->GetMap(), 10, 1, 3), SPELL_CALL_OF_NIGHT))
        {
            HoldAura(me, player, SPELL_CALL_OF_NIGHT, 45s);
            HoldAura(me, player, SPELL_CALL_OF_NIGHT_SIZE, 45s);
        }
    }

    // Who is marked needs somebody without a mark close by, and nobody with one. There are two seconds to get there.
    void CheckNight()
    {
        std::vector<Player*> const players = Fighters();
        for (Player* bearer : players)
        {
            Aura const* night = GetAuraFor(bearer, SPELL_CALL_OF_NIGHT);
            if (!night || night->GetDuration() > 43 * IN_MILLISECONDS)
                continue;

            bool isAlone = true;
            bool isClose = false;
            for (Player* other : players)
            {
                if (other == bearer || bearer->GetExactDist2d(other) > NightReach)
                    continue;

                if (HasAuraFor(other, SPELL_CALL_OF_NIGHT))
                    isClose = true;
                else
                    isAlone = false;
            }
            if (!isAlone && !isClose)
                continue;

            // A bot does not look for company, so it hurts only bots, and only those beside it.
            bool const isEverywhere = IsHeroic() && !IsBot(bearer);
            ShowBlow(bearer->GetPosition(), SPELL_ARCANE_ECLIPSE);
            for (Player* victim : GetFighters(me->GetMap(), bearer->GetPosition(),
                isEverywhere ? RoomRadius : EclipseRadius))
                if (IsBot(victim) || !IsBot(bearer))
                    Strike(me, victim, SPELL_ARCANE_ECLIPSE, 1, 2.0f);      // Legion's comes twice a second
        }
    }

    GuidVector _aspects;
    std::map<ObjectGuid, uint32> _fettered;         // with the health for the lashers
    ObjectGuid _struck;
    ObjectGuid _orb;
    uint32 _lastKill = 0;
    uint8 _phase = PHASE_ALONE;
    bool _isDividing = false;
    bool _isBerserk = false;
};

// What comes out of him: it finds him, and hands its work over to his script.
struct TelarnServantAI : public NightholdAddAI
{
    TelarnServantAI(Creature* creature) : NightholdAddAI(creature) { }

protected:
    boss_high_botanist_telarn* GetTelarn() const
    {
        Creature* boss = FindCreature(instance, DATA_TELARN);
        return boss && boss->IsAIEnabled ? CAST_AI(boss_high_botanist_telarn, boss->AI()) : nullptr;
    }
};

// 109038, 109041 - Solarist Tel'arn and Naturalist Tel'arn
struct npc_telarn_aspect : public TelarnServantAI
{
    npc_telarn_aspect(Creature* creature) : TelarnServantAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetRegeneratingHealth(false);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        ShowLook(me, SPELL_ARCANE_DISSOLVE_IN);
        if (me->GetEntry() == NPC_SOLARIST_TELARN)
        {
            events.ScheduleEvent(EVENT_FLARE, 7s);
            events.ScheduleEvent(EVENT_PLASMA_SPHERES, 10s);
            events.ScheduleEvent(EVENT_SOLAR_COLLAPSE, 32s);
        }
        else
        {
            events.ScheduleEvent(EVENT_TOXIC_SPORES, 8s);
            events.ScheduleEvent(EVENT_GRACE_OF_NATURE, 9s);
            events.ScheduleEvent(EVENT_PARASITIC_FETTER, 35s);
        }

        // It never leaves the fight before he does.
        scheduler.Schedule(3s, [this](TaskContext context)
        {
            if (!me->GetVictim())
                Attack();
            context.Repeat(2s);
        });
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (boss_high_botanist_telarn* telarn = GetTelarn())
            telarn->ShareBlow(me, damage);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Creature* boss = FindCreature(instance, DATA_TELARN))
            KillForPlayers(boss, &RoomCenter, RoomRadius);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (boss_high_botanist_telarn* telarn = GetTelarn())
            telarn->Perform(me, spell);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        TelarnServantAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FLARE:
                DoCastVictim(SPELL_FLARE);
                events.Repeat(9s);
                break;
            case EVENT_PLASMA_SPHERES:
                DCPandaria::SayIfText(me, SAY_S_PLASMA_SPHERES);
                DoCastSelf(SPELL_PLASMA_SPHERES);
                events.Repeat(40s);
                break;
            case EVENT_SOLAR_COLLAPSE:
                DCPandaria::SayIfText(me, SAY_S_SOLAR_COLLAPSE);
                DoCastSelf(SPELL_SOLAR_COLLAPSE);
                events.Repeat(40s);
                break;
            case EVENT_TOXIC_SPORES:
                DoCastSelf(SPELL_TOXIC_SPORES_CAST);
                events.Repeat(8s);
                break;
            case EVENT_GRACE_OF_NATURE:
                DCPandaria::SayIfText(me, SAY_N_GRACE_OF_NATURE);
                DoCastSelf(SPELL_GRACE_OF_NATURE);
                events.Repeat(64s);
                break;
            case EVENT_PARASITIC_FETTER:
                DCPandaria::SayIfText(me, SAY_N_PARASITIC_FETTER);
                DoCastSelf(SPELL_PARASITIC_FETTER_CAST);
                events.Repeat(64s);
                break;
            default:
                break;
        }
    }

private:
    void Attack()
    {
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat(me, 100.0f);
        // Best a tank who has nothing to do yet.
        Player* tank = PickFighter(me->GetMap(), me->GetPosition(), 80.0f, [](Player* player)
            { return IsTank(player) && player->getAttackers().empty(); });
        if (!tank)
            return;

        me->GetThreatMgr().AddThreat(tank, 1000.0f, nullptr, true, true);
        AttackStart(tank);
    }
};

// 109075 - Parasitic Lasher: runs after one player and jumps into them
struct npc_telarn_parasitic_lasher : public TelarnServantAI
{
    npc_telarn_parasitic_lasher(Creature* creature) : TelarnServantAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetRegeneratingHealth(false);
        SetImmune({ MECHANIC_CHARM, MECHANIC_DISORIENTED, MECHANIC_FEAR, MECHANIC_POLYMORPH, MECHANIC_HORROR,
            MECHANIC_SAPPED });
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoZoneInCombat(me, 100.0f);
        scheduler.Schedule(2s, [this](TaskContext context)
        {
            Hunt();
            context.Repeat(500ms);
        });
        // The longer it lives the faster it runs.
        scheduler.Schedule(3s, [this](TaskContext context)
        {
            DoCastSelf(SPELL_RAMPANT_GROWTH, true);
            uint32 const growth = context.GetRepeatCounter() + 1;
            if (growth == LasherSteadfastGrowth)
            {
                MakeSteadfast(me);
                SetImmune({ MECHANIC_STUN, MECHANIC_ROOT, MECHANIC_SNARE });
            }
            if (growth < LasherMaxGrowth)
                context.Repeat(3s);
        });
    }

    void JustDied(Unit* /*killer*/) override { LeavePrey(); }

    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }

private:
    void SetImmune(std::initializer_list<Mechanics> mechanics)
    {
        for (Mechanics mechanic : mechanics)
            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, mechanic, true);
    }

    void LeavePrey()
    {
        if (Player* prey = ObjectAccessor::GetPlayer(*me, _prey))
            RemoveAuraFor(prey, SPELL_PARASITIC_FIXATE, me->GetGUID());
        _prey.Clear();
    }

    void Hunt()
    {
        if (!me->IsAlive() || me->HasUnitState(UNIT_STATE_CONTROLLED))
            return;

        Player* prey = ObjectAccessor::GetPlayer(*me, _prey);
        if (!prey || !prey->IsAlive())
        {
            LeavePrey();
            prey = PickPrey();
            if (!prey)
                return;

            _prey = prey->GetGUID();
            me->CastSpell(prey, SPELL_PARASITIC_FIXATE, true);
        }

        boss_high_botanist_telarn* telarn = GetTelarn();
        if (telarn && me->GetExactDist(prey) <= LasherReach && telarn->Fetter(prey, me->GetHealth()))
        {
            LeavePrey();
            me->DespawnOrUnsummon();
            return;
        }

        me->GetMotionMaster()->MovePoint(0, prey->GetPosition());
    }

    // Best somebody no other lasher wants, never one who is rooted already.
    Player* PickPrey() const
    {
        auto const isFree = [](Player* player) { return !HasAuraFor(player, SPELL_PARASITIC_FETTER); };
        if (Player* player = PickFighter(me->GetMap(), RoomCenter, RoomRadius, [&isFree](Player* fighter)
            { return isFree(fighter) && !HasAuraFor(fighter, SPELL_PARASITIC_FIXATE); }))
            return player;

        return PickFighter(me->GetMap(), RoomCenter, RoomRadius, isFree);
    }

    ObjectGuid _prey;
};

// 109804 - Plasma Sphere: burns down by itself, a raid that wants it dead earlier has to kill it
struct npc_telarn_plasma_sphere : public ScriptedAI
{
    npc_telarn_plasma_sphere(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetRegeneratingHealth(false);
        me->SetCombatMovement(false);
        MakeSteadfast(me);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override { DoCastSelf(SPELL_PLASMA_SPHERE, true); }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 112973 - Duskwatch Weaver: nine of them stand in the room and feed the orb over it
struct npc_telarn_duskwatch_weaver : public NightholdAddAI
{
    npc_telarn_duskwatch_weaver(Creature* creature) : NightholdAddAI(creature) { }

    void Reset() override
    {
        NightholdAddAI::Reset();
        SetBeam(me, ObjectGuid::Empty, SPELL_ARCANE_CHANNEL);
    }

    void JustEngagedWith(Unit* /*who*/) override { SetBeam(me, ObjectGuid::Empty, 0); }
};

void AddSC_dc_boss_high_botanist_telarn()
{
    RegisterNightholdCreatureAI(boss_high_botanist_telarn);
    RegisterNightholdCreatureAI(npc_telarn_aspect);
    RegisterNightholdCreatureAI(npc_telarn_parasitic_lasher);
    RegisterNightholdCreatureAI(npc_telarn_plasma_sphere);
    RegisterNightholdCreatureAI(npc_telarn_duskwatch_weaver);
}
