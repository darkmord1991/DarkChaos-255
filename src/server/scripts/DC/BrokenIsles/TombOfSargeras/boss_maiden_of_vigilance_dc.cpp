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
 * Tomb of Sargeras: Maiden of Vigilance.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TombOfSargeras/boss_MaidenofVigilance.cpp), GPL-2.0-or-later
 * like TrinityCore, on which it is built.
 *
 *   boss_maiden_of_vigilance_dc        creature 118289
 *
 * The fight: half of the raid is infused with light, the other half with fel. The two must not touch, and her hammers
 * must only fall on those of their own colour, who share the blow. Whatever goes wrong makes a soul unstable: after
 * eight seconds it bursts over the whole raid, unless it jumps into the shaft in the middle, which throws it out again.
 * Between the rounds she goes to the other side of the shaft and begins to destroy everything from behind a shield. It
 * has to be broken and her spell interrupted; the fragments that fly round the shaft help the ones and harm the others.
 *
 * DC deltas vs LegionCore:
 *   * Touching counts between players only: bots cannot keep the halves apart. Nor do they become unstable by a hammer
 *     or a fragment, only by Mass Instability, and their bursts hurt a third as much.
 *   * She turns by herself to a tank of the colour of her next hammer if one of the two tanks is a bot. The bots of
 *     that colour count as standing in front of her.
 *   * The shield is a part of her own health, so it takes a small raid as long as a big one. When it is broken, a raid
 *     of bots has her interrupted after a few seconds.
 *   * Fewer fragments. The lights of the twin val'kyr show them.
 *   * No echoes of the remanence (it lies longer instead), no Spontaneous Fragmentation (Mythic).
 */

#include "tomb_of_sargeras_dc.h"

using namespace TombOfSargeras;
using namespace DCLegionToS;

namespace
{
enum MaidenSpells
{
    SPELL_INFUSION                  = 235271,
    SPELL_LIGHT_INFUSION            = 235213,
    SPELL_LIGHT_INFUSION_HIT        = 235214,
    SPELL_FEL_INFUSION              = 235240,
    SPELL_FEL_INFUSION_HIT          = 235253,
    SPELL_UNSTABLE_SOUL             = 235117,
    SPELL_UNSTABLE_SOUL_BURST       = 235138,
    SPELL_MASS_INSTABILITY          = 235267,

    SPELL_HAMMER_OF_CREATION        = 241635,       // the cast
    SPELL_HAMMER_OF_CREATION_TANK   = 241624,
    SPELL_HAMMER_OF_CREATION_CONE   = 235569,
    SPELL_HAMMER_OF_OBLITERATION    = 241636,       // the cast
    SPELL_HAMMER_OF_OBLITERATION_TANK = 241634,
    SPELL_HAMMER_OF_OBLITERATION_CONE = 235573,
    LOOK_LIGHT_REMANENCE            = 237994,       // heroic
    SPELL_LIGHT_REMANENCE           = 238028,
    LOOK_FEL_REMANENCE              = 238316,       // heroic
    SPELL_FEL_REMANENCE             = 238408,

    SPELL_TRANSLOCATE               = 235630,
    SPELL_BLOWBACK                  = 248812,
    SPELL_TITANIC_BULWARK           = 235028,
    SPELL_WRATH_OF_THE_CREATORS     = 234891,
    LOOK_WRATH_LIGHT                = 234917,
    SPELL_WRATH_LIGHT_HIT           = 234896,
    LOOK_WRATH_FEL                  = 236433,
    SPELL_WRATH_FEL_HIT             = 236432,
    SPELL_WRATH_GROWS               = 237339,
    SPELL_EXTINGUISH_LIFE           = 238475,
    SPELL_CREATORS_GRACE            = 235534,
    SPELL_DEMONS_VIGOR              = 235538,
    SPELL_FRAGMENT_LIGHT_HIT        = 235554,
    SPELL_FRAGMENT_FEL_HIT          = 235555,

    BERSERK                         = 64238         // stock
};

enum MaidenTexts
{
    TEXT_AGGRO                      = 0,
    TEXT_WARN_INFUSION              = 1,
    TEXT_INFUSION                   = 2,
    TEXT_TRANSLOCATE                = 3,
    TEXT_WRATH                      = 4,
    TEXT_DEATH                      = 6
};

enum MaidenEvents
{
    EVENT_INFUSION                  = 1,
    EVENT_HAMMER,
    EVENT_MASS_INSTABILITY,
    EVENT_TRANSLOCATE,
    EVENT_ARRIVE,
    EVENT_WRATH
};

// From the twin val'kyr and the infernals of 3.3.5
uint32 const DisplayLightFragment   = 29352;
uint32 const DisplayFelFragment     = 29485;

Position const ArenaCenter          = { 6348.40f, -796.00f, 2888.00f, 0.0f };
float const ArenaRadius             = 65.0f;
Position const Sides[] =
{
    { 6386.59f, -795.85f, 2887.92f, 3.07f },
    { 6310.30f, -795.36f, 2887.92f, 0.00f }
};
float const FragmentRings[]         = { 27.5f, 36.5f, 45.5f };
float const ConeHalfAngle           = float(M_PI) / 6.0f;
float const ConeReach               = 20.0f;
float const TouchRadius             = 3.0f;
uint32 const EnrageTime             = 10 * MINUTE * IN_MILLISECONDS;
uint32 const WaveTime               = 1660;
uint32 const InfusionTime           = 3000;

bool HasInfusion(Unit const* unit, bool light)
{
    return HasAuraFor(unit, light ? SPELL_LIGHT_INFUSION : SPELL_FEL_INFUSION);
}
}

// 118289 - Maiden of Vigilance
struct boss_maiden_of_vigilance_dc : public ToSBossAI
{
    boss_maiden_of_vigilance_dc(Creature* creature) :
        ToSBossAI(creature, DATA_MAIDEN_OF_VIGILANCE, ArenaCenter, ArenaRadius) { }

    void Reset() override
    {
        BossAI::Reset();
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetCombatMovement(true);
        _isFirstRound = true;
        _isLightNext = true;
        _isWrathful = false;
        _isChannelling = false;
        _side = 0;
        _infusionTimer = 0;
        _touchTimer = 0;
        _unstable.clear();
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!BeginFight(who))
            return;

        Say(me, TEXT_AGGRO);
        BeginRound();
    }

    void JustDied(Unit* killer) override
    {
        Say(me, TEXT_DEATH);
        ToSBossAI::JustDied(killer);
    }

    // The fragments take no part in the combat.
    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    // From the instance: somebody has fallen into the shaft. From a fragment: somebody of the wrong colour has touched
    // it.
    void SetGUID(ObjectGuid const& guid, int32 type) override
    {
        Player* player = GetFighter(me, guid);
        if (!player || !me->IsInCombat())
            return;

        if (type == DATA_WRONG_COLOUR)
            Destabilize(player);
        else if (type == DATA_FELL_INTO_SHAFT && !IsBot(player))
        {
            if (std::erase(_unstable, guid))
                RemoveAuraFor(player, SPELL_UNSTABLE_SOUL);
            else
                StrikeFor(me, player, SPELL_UNSTABLE_SOUL_BURST, int32(player->CountPctFromMaxHealth(25)));
        }
    }

    // Who interrupts her once the shield is broken ends her wrath.
    void SpellHit(Unit* /*caster*/, SpellInfo const* spellInfo) override
    {
        if (_isChannelling && spellInfo->HasEffect(SPELL_EFFECT_INTERRUPT_CAST)
            && !HasAuraFor(me, SPELL_TITANIC_BULWARK))
            _isInterrupted = true;
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        BossAI::OnSpellCast(spellInfo);
        if (spellInfo->Id == SpellFor(me, SPELL_INFUSION))
            InfuseRaid();
        else if (spellInfo->Id == SpellFor(me, SPELL_HAMMER_OF_CREATION))
            SwingHammer(true);
        else if (spellInfo->Id == SpellFor(me, SPELL_HAMMER_OF_OBLITERATION))
            SwingHammer(false);
        else if (spellInfo->Id == SpellFor(me, SPELL_MASS_INSTABILITY))
            DestabilizeMany();
        else if (spellInfo->Id == SpellFor(me, SPELL_TRANSLOCATE))
            events.ScheduleEvent(EVENT_ARRIVE, 100ms);
        else if (spellInfo->Id == SpellFor(me, SPELL_TITANIC_BULWARK))
            events.ScheduleEvent(EVENT_WRATH, 200ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateFight(diff))
            return;

        events.Update(diff);
        EnrageAfter(EnrageTime, BERSERK);
        BurnInfused(diff);
        if (_isChannelling)
        {
            Rage(diff);
            return;
        }

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        RunEvents();
        if (!_isWrathful)
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_INFUSION:
                if (_isFirstRound)
                    Say(me, TEXT_WARN_INFUSION);
                DoCastSelf(SPELL_INFUSION);
                if (!_isFirstRound)
                    events.Repeat(38s);
                break;
            case EVENT_HAMMER:
                TurnToColour(_isLightNext);
                DoCastVictim(_isLightNext ? SPELL_HAMMER_OF_CREATION : SPELL_HAMMER_OF_OBLITERATION);
                _isLightNext = !_isLightNext;
                if (!_isFirstRound || !_isLightNext)
                    events.Repeat(19s);
                break;
            case EVENT_MASS_INSTABILITY:
                DoCastSelf(SPELL_MASS_INSTABILITY);
                if (!_isFirstRound)
                    events.Repeat(36s);
                break;
            case EVENT_TRANSLOCATE:
                events.Reset();
                Say(me, TEXT_TRANSLOCATE);
                scheduler.Schedule(8s, [this](TaskContext const& /*context*/)
                {
                    if (_isWrathful)
                        Say(me, TEXT_WRATH);
                });
                _isWrathful = true;
                me->SetReactState(REACT_PASSIVE);
                me->SetCombatMovement(false);
                me->AttackStop();
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MoveIdle();
                me->StopMoving();
                DoCastSelf(SPELL_TRANSLOCATE);
                break;
            case EVENT_ARRIVE:
                _side = _side ? 0 : 1;
                SetAt(me, Sides[_side]);
                BlowBack();
                DoCastSelf(SPELL_TITANIC_BULWARK);
                break;
            case EVENT_WRATH:
                // Legion's shield is a 28th part of her health on normal and a 25th on heroic.
                SetAmount(me, SPELL_TITANIC_BULWARK, me->GetGUID(), int32(me->CountPctFromMaxHealth(ByMode(me, 4, 5))));
                DoCastSelf(SPELL_WRATH_OF_THE_CREATORS);
                _isChannelling = true;
                _isInterrupted = false;
                _waveTimer = 0;
                _waves = 0;
                _openTime = 0;
                break;
            default:
                break;
        }
    }

protected:
    void EndFight() override
    {
        for (uint32 spellId : { SPELL_LIGHT_INFUSION, SPELL_FEL_INFUSION, SPELL_UNSTABLE_SOUL, SPELL_BLOWBACK,
            SPELL_CREATORS_GRACE, SPELL_DEMONS_VIGOR, SPELL_LIGHT_REMANENCE, SPELL_FEL_REMANENCE })
            RemoveAuraFromPlayers(me, spellId);
        _unstable.clear();
    }

private:
    void BeginRound()
    {
        events.Reset();
        _isLightNext = true;
        events.ScheduleEvent(EVENT_INFUSION, _isFirstRound ? 2s : 3s);
        events.ScheduleEvent(EVENT_HAMMER, 12s);
        events.ScheduleEvent(EVENT_MASS_INSTABILITY, 21s);
        events.ScheduleEvent(EVENT_TRANSLOCATE, _isFirstRound ? 40s : 82s);
    }

    // Half and half, for tanks, healers and the others each. Whoever holds her gets the colour of the next hammer.
    void InfuseRaid()
    {
        Say(me, TEXT_INFUSION);
        std::vector<Player*> fighters = Fighters();
        Acore::Containers::RandomShuffle(fighters);
        Unit const* victim = me->GetVictim();
        std::stable_partition(fighters.begin(), fighters.end(), [victim](Player* player)
        {
            return player == victim;
        });

        bool isLight[3] = { _isLightNext, roll_chance_i(50), roll_chance_i(50) };
        for (Player* player : fighters)
        {
            uint8 const role = IsTank(player) ? 0 : IsHealer(player) ? 1 : 2;
            RemoveAuraFor(player, isLight[role] ? SPELL_FEL_INFUSION : SPELL_LIGHT_INFUSION);
            me->AddAura(SpellFor(me, isLight[role] ? SPELL_LIGHT_INFUSION : SPELL_FEL_INFUSION), player);
            isLight[role] = !isLight[role];
        }

        _infusionTimer = 0;
        // Time to find the own half.
        _touchTimer = 5 * IN_MILLISECONDS;
    }

    void BurnInfused(uint32 diff)
    {
        _infusionTimer += diff;
        if (_infusionTimer >= InfusionTime)
        {
            _infusionTimer -= InfusionTime;
            for (Player* player : Fighters())
                for (bool light : { true, false })
                    if (HasInfusion(player, light))
                        StrikeSparing(me, player, light ? SPELL_LIGHT_INFUSION_HIT : SPELL_FEL_INFUSION_HIT, 2);
        }

        if (_touchTimer > diff)
        {
            _touchTimer -= diff;
            return;
        }

        _touchTimer = 500;
        std::vector<Player*> players = Fighters();
        std::erase_if(players, [](Player* player)
        {
            return IsBot(player);
        });
        for (Player* player : players)
            if (HasInfusion(player, true))
                for (Player* other : players)
                    if (HasInfusion(other, false) && player->IsWithinDist2d(other, TouchRadius))
                    {
                        Destabilize(player);
                        Destabilize(other);
                    }
    }

    void Destabilize(Player* player)
    {
        if (!player->IsAlive() || HasAuraFor(player, SPELL_UNSTABLE_SOUL))
            return;

        HoldAura(me, player, SPELL_UNSTABLE_SOUL, 8s);
        ObjectGuid const guid = player->GetGUID();
        _unstable.push_back(guid);
        scheduler.Schedule(8s, [this, guid](TaskContext const& /*context*/)
        {
            if (std::erase(_unstable, guid) && me->IsInCombat())
                if (Player* unstable = GetFighter(me, guid))
                    Burst(unstable);
        });
    }

    void Burst(Player* source)
    {
        Position const place = source->GetPosition();
        bool const isBot = IsBot(source);
        ShowBlast(me, place, SPELL_UNSTABLE_SOUL_BURST);
        for (Player* player : Fighters())
        {
            bool const isNear = player->IsWithinDist2d(&place, 5.0f);
            StrikeSparing(me, player, SPELL_UNSTABLE_SOUL_BURST, 5, isBot ? 0.33f : 1.0f);
            if (isNear && !IsBot(player) && player->IsAlive())
                player->KnockbackFrom(place.GetPositionX(), place.GetPositionY(), 6.0f, 14.0f);
        }
    }

    // A tank and one of each half
    void DestabilizeMany()
    {
        if (Player* tank = PickInfused(!_isLightNext, true))
            if (!IsBot(tank))
                Destabilize(tank);
        for (bool light : { true, false })
            if (Player* player = PickInfused(light, false))
                Destabilize(player);
    }

    Player* PickInfused(bool light, bool tank) const
    {
        return PickFighter(me->GetMap(), ArenaCenter, ArenaRadius, [light, tank](Player* player)
        {
            return HasInfusion(player, light) && player->HasTankSpec() == tank;
        });
    }

    // Two players take her off each other. If one of the two is a bot, she turns by herself.
    void TurnToColour(bool light)
    {
        Player* victim = me->GetVictim() ? me->GetVictim()->ToPlayer() : nullptr;
        if (!victim || HasInfusion(victim, light))
            return;

        Player* tank = PickInfused(light, true);
        if (!tank || (!IsBot(tank) && !IsBot(victim)))
            return;

        me->GetThreatMgr().AddThreat(tank, me->GetThreatMgr().GetThreat(victim) * 1.3f + 1.0f, nullptr, true, true);
        me->GetThreatMgr().ModifyThreatByPercent(victim, -30);
        AttackStart(tank);
    }

    void SwingHammer(bool light)
    {
        uint32 const cone = light ? SPELL_HAMMER_OF_CREATION_CONE : SPELL_HAMMER_OF_OBLITERATION_CONE;
        if (Player* victim = me->GetVictim() ? me->GetVictim()->ToPlayer() : nullptr)
        {
            FaceNow(me, victim);
            StrikeSparing(me, victim, light ? SPELL_HAMMER_OF_CREATION_TANK : SPELL_HAMMER_OF_OBLITERATION_TANK, 35);
        }

        Position const from = me->GetPosition();
        ShowBlast(me, from, cone);
        std::vector<Player*> sharers;
        uint32 count = 0;
        for (Player* player : Fighters())
        {
            bool const isInCone = player->IsWithinDist2d(me, ConeReach)
                && (me->HasInArc(2.0f * ConeHalfAngle, player) || player == me->GetVictim());
            if (isInCone)
                sharers.push_back(player);
            if (isInCone || (IsBot(player) && HasInfusion(player, light)))
                ++count;
        }

        for (Player* player : sharers)
        {
            StrikeFor(me, player, cone, SpareBot(player, ValueOf(me, cone) / int32(count), 15));
            if (!IsBot(player) && !HasInfusion(player, light))
                Destabilize(player);
        }

        if (IsHeroic())
            if (Player* target = PickInfused(!light, false))
                PlacePool(me, target->GetPosition(), 5.0f, 10s, light ? LOOK_LIGHT_REMANENCE : LOOK_FEL_REMANENCE,
                    light ? SPELL_LIGHT_REMANENCE : SPELL_FEL_REMANENCE, 3);
    }

    // The nearer to her new place, the longer somebody lies there.
    void BlowBack()
    {
        for (Player* player : Fighters())
        {
            float const dist = player->GetExactDist2d(me);
            if (dist < 55.0f)
                HoldAura(me, player, SPELL_BLOWBACK, Milliseconds(uint32((60.0f - dist) * 200.0f)));
        }
    }

    void Rage(uint32 diff)
    {
        bool const isOpen = !HasAuraFor(me, SPELL_TITANIC_BULWARK);
        bool const isBotRaid = IsMostlyBots(me->GetMap());
        _openTime = isOpen ? _openTime + diff : 0;
        bool const isCasting = me->HasUnitState(UNIT_STATE_CASTING);
        if (isOpen && (_isInterrupted || !isCasting || (isBotRaid && _openTime >= 4000)))
        {
            CalmDown();
            return;
        }

        _waveTimer += diff;
        if (_waveTimer < WaveTime)
            return;

        _waveTimer -= WaveTime;
        bool const light = !(_waves++ % 2);
        me->AddAura(SpellFor(me, SPELL_WRATH_GROWS), me);
        me->AddAura(SpellFor(me, light ? LOOK_WRATH_LIGHT : LOOK_WRATH_FEL), me);
        uint32 const spellId = light ? SPELL_WRATH_LIGHT_HIT : SPELL_WRATH_FEL_HIT;
        bool const isTooLate = _waves > (isBotRaid ? 45u : 30u);
        for (Player* player : Fighters())
            if (isTooLate)
                StrikeWith(me, player, SPELL_EXTINGUISH_LIFE);
            else
                StrikeSparing(me, player, spellId, 3, 1.0f + 0.05f * float(_waves));

        if (_waves % 2 && _waves < 12)
            SendFragments();
    }

    void CalmDown()
    {
        _isChannelling = false;
        _isWrathful = false;
        _isFirstRound = false;
        me->InterruptNonMeleeSpells(false);
        RemoveAuraFor(me, SPELL_WRATH_OF_THE_CREATORS);
        RemoveAuraFor(me, SPELL_WRATH_GROWS);
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetCombatMovement(true);
        HoldByTank(me, ArenaCenter, ArenaRadius);
        BeginRound();
    }

    // They begin at her side and fly once round the shaft, some to the left, some to the right.
    void SendFragments()
    {
        uint32 const count = ByRaidSize(me, 3, 4);
        float const start = _side ? float(M_PI) : 0.0f;
        for (uint32 i = 0; i < count; ++i)
        {
            bool const light = roll_chance_i(50);
            bool const isClockwise = i % 2;
            float const radius = FragmentRings[urand(0, 2)];
            Position const place = PointFrom(ArenaCenter, radius, start + (isClockwise ? -0.2f : 0.2f));
            uint32 const entry = light ? NPC_FRAGMENT_OF_CREATION : NPC_FRAGMENT_OF_OBLITERATION;
            Creature* fragment = me->SummonCreature(entry, place, TEMPSUMMON_TIMED_DESPAWN, 14 * IN_MILLISECONDS);
            if (!fragment)
                continue;

            MakeProp(fragment);
            fragment->SetDisplayId(light ? DisplayLightFragment : DisplayFelFragment);
            fragment->SetDisableGravity(true);
            fragment->GetMotionMaster()->MoveCirclePath(ArenaCenter.GetPositionX(), ArenaCenter.GetPositionY(),
                ArenaCenter.GetPositionZ() + 1.0f, radius, isClockwise, 24, FORCED_MOVEMENT_FLY, radius * 0.21f);
            Pulse(fragment, 200ms, [light, bossGuid = me->GetGUID()](Unit* unit)
            {
                Creature* maiden = ObjectAccessor::GetCreature(*unit, bossGuid);
                if (!maiden || !maiden->IsInCombat())
                    return false;

                std::vector<Player*> const touching = GetFighters(unit->GetMap(), unit->GetPosition(), 1.8f);
                if (touching.empty())
                    return true;

                TakeFragment(unit->ToCreature(), maiden, touching.front(), light);
                return false;
            });
        }
    }

    // One of the right colour shares its strength with all of them near; one of the wrong colour becomes unstable.
    static void TakeFragment(Creature* fragment, Creature* maiden, Player* taker, bool light)
    {
        fragment->CastSpell(fragment, light ? SPELL_FRAGMENT_LIGHT_HIT : SPELL_FRAGMENT_FEL_HIT, true);
        if (HasInfusion(taker, light))
        {
            uint32 const strength = SpellFor(maiden, light ? SPELL_CREATORS_GRACE : SPELL_DEMONS_VIGOR);
            for (Player* player : GetFighters(fragment->GetMap(), fragment->GetPosition(), 10.0f))
                if (HasInfusion(player, light))
                    player->AddAura(strength, player);
        }
        else if (!IsBot(taker))
            maiden->AI()->SetGUID(taker->GetGUID(), DATA_WRONG_COLOUR);
        fragment->DespawnOrUnsummon(300ms);
    }

    GuidVector _unstable;
    bool _isFirstRound = true;
    bool _isLightNext = true;
    bool _isWrathful = false;
    bool _isChannelling = false;
    bool _isInterrupted = false;
    uint8 _side = 0;
    uint32 _infusionTimer = 0;
    uint32 _touchTimer = 0;
    uint32 _waveTimer = 0;
    uint32 _waves = 0;
    uint32 _openTime = 0;
};

void AddSC_boss_maiden_of_vigilance_dc()
{
    RegisterToSCreatureAI(boss_maiden_of_vigilance_dc);
}
