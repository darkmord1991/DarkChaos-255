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
 * Tomb of Sargeras: Kil'jaeden.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TombOfSargeras/boss_Kiljaeden.cpp), GPL-2.0-or-later like
 * TrinityCore, on which it is built.
 *
 *   boss_kiljaeden_dc                  creature 117269
 *   npc_tos_erupting_reflection_dc     creature 119206
 *   npc_tos_wailing_reflection_dc      creature 119107
 *   npc_tos_shadowsoul_dc              creature 121193
 *   npc_tos_demonic_obelisk_dc         creature 120270
 *
 * The fight has five parts. Until 80 % he fights on the deck of his ship. Then he takes wing and burns the raid from
 * two corners, where hardly anything hurts him. Back on the deck he calls reflections of the players. At 40 % he hides
 * the ship in darkness: nobody hits anything there without the sight that Illidan gives to those who stand with him,
 * and five shadowsouls have to be found and killed. In the last part he darkens a thousand souls every minute and a
 * half; only who stands in the rift he has torn open before escapes that.
 *
 * DC deltas vs LegionCore:
 *   * The darkness is a dark light over the ship, and for players a spell that lets every blow and every heal fail
 *     until they have been with Illidan. Bots fight on without it. If the souls still live after two minutes the
 *     darkness ends all the same.
 *   * In a raid of bots the meteors of Armageddon come down on somebody, the big one on a tank, so that they are
 *     taken. What burns on for a minute or for the rest of the fight burns on a bot for ten seconds.
 *   * Nobody is pushed off the ship but by the Rupturing Singularity, and only players are.
 *   * The rift does not draw anybody in, and it covers a circle of 15 yards.
 *   * The orb of fire and the rift are invisible helpers with Legion's looks. The fire of an orb lies half a minute.
 *   * No Hopeless Reflection, no Lingering Eruption, Wail and Hope (all Mythic), no film at the end. The chest stands
 *     on the deck after his death (instance script).
 */

#include "ObjectAccessor.h"
#include "tomb_of_sargeras_dc.h"
#include <unordered_map>

using namespace TombOfSargeras;
using namespace DCLegionToS;

namespace
{
enum KiljaedenSpells
{
    SPELL_FELCLAWS                  = 239932,
    SPELL_FELCLAWS_WOUND            = 245509,
    SPELL_RUPTURING_SINGULARITY     = 235059,       // on its way
    SPELL_SINGULARITY_HIT           = 235058,
    SPELL_ARMAGEDDON                = 240910,       // the cast
    LOOK_ARMAGEDDON_RAIN            = 234295,
    SPELL_ARMAGEDDON_RAIN_EMPTY     = 240832,
    SPELL_ARMAGEDDON_RAIN_HIT       = 234310,
    LOOK_ARMAGEDDON_HAIL            = 240911,
    SPELL_ARMAGEDDON_HAIL_EMPTY     = 240915,
    SPELL_ARMAGEDDON_HAIL_HIT       = 240916,
    SPELL_ARMAGEDDON_BLAST          = 240908,
    SPELL_BURSTING_DREADFLAME       = 238430,       // on its way
    SPELL_BURSTING_DREADFLAME_HIT   = 238455,
    SPELL_FOCUSED_DREADFLAME_MARK   = 238505,
    SPELL_FOCUSED_DREADFLAME        = 238502,       // its blow is dealt by the script (SPELL_FIX)
    SPELL_FOCUSED_DREADBURST        = 238503,       // heroic

    SPELL_NETHER_GALE               = 244834,

    SPELL_REFLECTION_ERUPTING       = 236710,
    SPELL_REFLECTION_WAILING        = 236378,       // heroic
    SPELL_REFLECTION_CLONE          = 236711,
    SPELL_ERUPTING_DREADFLAME       = 235120,
    SPELL_SORROWFUL_WAIL            = 241564,
    SPELL_SORROWFUL_WAIL_HIT        = 236381,

    SPELL_DECEIVERS_VEIL_CAST       = 241983,
    SPELL_DECEIVERS_VEIL            = 236555,
    LOOK_CURSED_SIGHT               = 241768,
    SPELL_SIGHTLESS_GAZE            = 241721,
    SPELL_SHADOWSOUL_WARNING        = 241905,
    SPELL_DESTABILIZED              = 241702,

    SPELL_DARKNESS                  = 238999,       // the cast
    SPELL_DARKNESS_BOLT             = 239112,
    SPELL_DARKNESS_HIT              = 239216,
    SPELL_TEAR_RIFT                 = 243982,       // the cast
    SPELL_TEAR_RIFT_WARNING         = 240020,
    LOOK_TEAR_RIFT                  = 239130,
    SPELL_GRAVITY_SQUEEZE           = 239155,
    SPELL_DEMONIC_OBELISK           = 239785,
    SPELL_DEMONIC_OBELISK_HIT       = 239852,
    LOOK_FLAMING_ORB                = 239256,       // heroic
    SPELL_FLAMING_DETONATION        = 239267,
    SPELL_BURNING                   = 240262,

    BERSERK                         = 47008         // stock
};

enum KiljaedenTexts
{
    TEXT_AGGRO                      = 0,
    TEXT_ARMAGEDDON                 = 1,
    TEXT_WARN_ARMAGEDDON            = 2,
    TEXT_ERUPTING                   = 3,
    TEXT_SINGULARITY                = 4,
    TEXT_WARN_SINGULARITY           = 5,
    TEXT_FLIGHT                     = 6,
    TEXT_CORNER                     = 7,
    TEXT_BURSTING                   = 8,
    TEXT_FOCUSED                    = 9,
    TEXT_WARN_FOCUSED               = 10,
    TEXT_WAILING                    = 11,
    TEXT_DARKNESS                   = 13,
    TEXT_VEIL                       = 14,
    TEXT_LAST_PART                  = 15,
    TEXT_RIFT                       = 16,
    TEXT_THOUSAND_SOULS             = 17,
    TEXT_ORB                        = 18,

    TEXT_ILLIDAN                    = 0
};

enum KiljaedenEvents
{
    EVENT_FELCLAWS                  = 1,
    EVENT_SINGULARITY,
    EVENT_ARMAGEDDON,
    EVENT_BURSTING,
    EVENT_FOCUSED,
    EVENT_REFLECTION_ERUPTING,
    EVENT_REFLECTION_WAILING,
    EVENT_THOUSAND_SOULS,
    EVENT_THOUSAND_SOULS_CAST,
    EVENT_OBELISK,
    EVENT_RIFT,
    EVENT_ORB,
    EVENT_FIRST_CORNER,
    EVENT_SECOND_CORNER,
    EVENT_FLY_BACK,
    EVENT_LAND,
    EVENT_SHADOWSOULS,
    EVENT_ILLIDAN,
    EVENT_DARKNESS_ENDS
};

enum KiljaedenStages : uint8
{
    STAGE_DECK                      = 1,
    STAGE_FLIGHT,
    STAGE_REFLECTIONS,
    STAGE_DARKNESS,
    STAGE_THOUSAND_SOULS
};

// When an ability comes in a part of the fight: the seconds before each use. The last ones are repeated.
struct Rhythm
{
    uint32 EventId;
    uint8 Stage;
    bool IsHeroic;
    std::vector<uint32> Seconds;
};

std::vector<Rhythm> const Rhythms =
{
    { EVENT_SINGULARITY, STAGE_DECK,           false, { 58, 56 }                  },
    { EVENT_SINGULARITY, STAGE_DECK,           true,  { 58, 56 }                  },
    { EVENT_ARMAGEDDON,  STAGE_DECK,           false, { 10, 64 }                  },
    { EVENT_ARMAGEDDON,  STAGE_DECK,           true,  { 10, 64 }                  },
    { EVENT_SINGULARITY, STAGE_REFLECTIONS,    false, { 74, 81 }                  },
    { EVENT_SINGULARITY, STAGE_REFLECTIONS,    true,  { 74, 26, 55, 44 }          },
    { EVENT_ARMAGEDDON,  STAGE_REFLECTIONS,    false, { 50, 45, 31, 35, 31, 78 }  },
    { EVENT_ARMAGEDDON,  STAGE_REFLECTIONS,    true,  { 50, 76, 35, 31 }          },
    { EVENT_BURSTING,    STAGE_REFLECTIONS,    false, { 52, 48, 55, 50 }          },
    { EVENT_BURSTING,    STAGE_REFLECTIONS,    true,  { 52, 48, 55, 50 }          },
    { EVENT_FOCUSED,     STAGE_REFLECTIONS,    false, { 76, 99 }                  },
    { EVENT_FOCUSED,     STAGE_REFLECTIONS,    true,  { 30, 46, 53, 46 }          },
    { EVENT_BURSTING,    STAGE_THOUSAND_SOULS, false, { 42, 25, 70, 25, 70, 25 }  },
    { EVENT_BURSTING,    STAGE_THOUSAND_SOULS, true,  { 42, 25, 70, 25, 70, 25 }  },
    { EVENT_FOCUSED,     STAGE_THOUSAND_SOULS, false, { 80, 95 }                  },
    { EVENT_FOCUSED,     STAGE_THOUSAND_SOULS, true,  { 80, 95 }                  }
};

Position const ArenaCenter          = { 4500.39f, -1510.12f, 5385.70f, 1.57f };
float const ArenaRadius             = 75.0f;
float const FlightHeight            = 10.0f;

Position const SingularityPlaces[] =
{
    { 4538.57f, -1548.27f, 5385.64f, 0.0f },
    { 4462.66f, -1547.71f, 5385.64f, 0.0f },
    { 4462.46f, -1472.97f, 5385.64f, 0.0f },
    { 4538.33f, -1472.74f, 5385.64f, 0.0f }
};

Position const Corners[] =
{
    { 4552.45f, -1458.32f, 5395.64f, 3.93f },
    { 4552.29f, -1562.31f, 5395.64f, 2.36f },
    { 4448.31f, -1561.16f, 5395.64f, 0.79f },
    { 4445.37f, -1457.75f, 5395.64f, 5.50f }
};

Position const RiftPlaces[] =
{
    { 4472.49f, -1449.58f, 5385.99f, 0.0f },
    { 4528.95f, -1450.75f, 5385.99f, 0.0f },
    { 4532.03f, -1568.90f, 5385.99f, 0.0f },
    { 4469.95f, -1570.39f, 5385.99f, 0.0f }
};

uint32 const EnrageTime             = 10 * MINUTE * IN_MILLISECONDS;
uint32 const ZoneTomb               = 8524;
uint32 const LightSoulstorm         = 2508;         // the dark light of the Lich King's last phase
uint32 const ShadowsoulCount        = 5;
float const RainRadius              = 3.0f;
float const HailRadius              = 6.0f;
float const SightRadius             = 8.0f;
float const RiftRadius              = 15.0f;
uint8 const MaxBotWounds            = 3;

Position RandomSpot(float minimum, float maximum)
{
    return PointFrom(ArenaCenter, frand(minimum, maximum), frand(0.0f, 2.0f * float(M_PI)));
}

// Damage that burns on for the time of its spell. On a bot it ends earlier: it cannot be healed for a minute.
void BurnOn(Unit* caster, Player* player, uint32 spellId, Milliseconds botTime)
{
    if (IsBot(player))
        HoldAura(caster, player, spellId, botTime);
    else
        caster->AddAura(SpellFor(caster, spellId), player);
}
}

// 117269 - Kil'jaeden
struct boss_kiljaeden_dc : public ToSBossAI
{
    boss_kiljaeden_dc(Creature* creature) :
        ToSBossAI(creature, DATA_KILJAEDEN, ArenaCenter, ArenaRadius) { }

    void Reset() override
    {
        BossAI::Reset();
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetCombatMovement(true);
        me->SetDisableGravity(false);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        _stage = 0;
        _deadSouls = 0;
        _singularity = 0;
        _obelisks = ByMode(me, 1, 3);
        _obeliskWaves = 0;
        _orbs = 0;
        _isGathering = false;
        _isRiftOpen = false;
        _riftTimer = 0;
        _clawed.Clear();
        _focused.Clear();
        _uses.clear();
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!BeginFight(who))
            return;

        Say(me, TEXT_AGGRO);
        BeginStage(STAGE_DECK);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_stage == STAGE_FLIGHT)
        {
            me->SetDisableGravity(false);
            SetAt(me, me->GetHomePosition());
        }

        ToSBossAI::EnterEvadeMode(why);
    }

    // The obelisks take no part in the combat.
    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() == NPC_DEMONIC_OBELISK || summon->GetEntry() == NPC_ILLIDAN_KILJAEDEN)
            summons.Summon(summon);
        else
            ToSBossAI::JustSummoned(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_SHADOWSOUL && ++_deadSouls == ShadowsoulCount && _stage == STAGE_DARKNESS)
        {
            events.CancelEvent(EVENT_DARKNESS_ENDS);
            events.ScheduleEvent(EVENT_DARKNESS_ENDS, 1s);
        }
    }

    // Two borders he does not fall below before the part that belongs to it has begun.
    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (!me->IsInCombat() || !_stage)
            return;

        if (_stage != STAGE_THOUSAND_SOULS)
            damage = std::min<uint32>(damage, me->GetHealth() - 1);
        if (_stage == STAGE_DECK && me->HealthBelowPctDamaged(80, damage))
            BeginStage(STAGE_FLIGHT);
        else if (_stage == STAGE_REFLECTIONS && me->HealthBelowPctDamaged(40, damage))
            BeginStage(STAGE_DARKNESS);
    }

    // With burning claws he strikes twice as hard, and every blow leaves a wound.
    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask mask) override
    {
        ToSBossAI::DamageDealt(victim, damage, type, mask);
        if (type != DIRECT_DAMAGE || !damage || !HasAuraFor(me, SPELL_FELCLAWS))
            return;

        damage *= 2;
        _clawed = victim->GetGUID();
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        BossAI::OnSpellCast(spellInfo);
        if (spellInfo->Id == SpellFor(me, SPELL_ARMAGEDDON))
            CallMeteors();
        else if (spellInfo->Id == SpellFor(me, SPELL_FOCUSED_DREADFLAME))
            BurnLine();
        else if (spellInfo->Id == SpellFor(me, SPELL_DECEIVERS_VEIL_CAST))
            HideInDarkness();
        else if (spellInfo->Id == SpellFor(me, SPELL_DARKNESS))
            DarkenSouls();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateFight(diff))
            return;

        events.Update(diff);
        EnrageAfter(EnrageTime, BERSERK);
        Wound();
        WatchVeil(diff);
        WatchRift(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        RunEvents();
        if (_stage != STAGE_FLIGHT && _stage != STAGE_DARKNESS && !_isGathering)
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FELCLAWS:
                DoCastSelf(SPELL_FELCLAWS);
                events.Repeat(25s);
                break;
            case EVENT_SINGULARITY:
                Say(me, TEXT_SINGULARITY);
                Say(me, TEXT_WARN_SINGULARITY);
                DropSingularity();
                ScheduleNext(EVENT_SINGULARITY);
                break;
            case EVENT_ARMAGEDDON:
                Say(me, TEXT_ARMAGEDDON);
                Say(me, TEXT_WARN_ARMAGEDDON);
                DoCastSelf(SPELL_ARMAGEDDON);
                ScheduleNext(EVENT_ARMAGEDDON);
                break;
            case EVENT_BURSTING:
                Say(me, TEXT_BURSTING);
                ThrowDreadflames();
                ScheduleNext(EVENT_BURSTING);
                break;
            case EVENT_FOCUSED:
                Say(me, TEXT_FOCUSED);
                AimDreadflame();
                ScheduleNext(EVENT_FOCUSED);
                break;
            case EVENT_REFLECTION_ERUPTING:
                Say(me, TEXT_ERUPTING);
                for (Player* player : PickVictims(me, ArenaRadius, ByRaidSize(me, 2, 3)))
                    MarkForReflection(player, SPELL_REFLECTION_ERUPTING, 8s, NPC_ERUPTING_REFLECTION);
                events.Repeat(111s);
                break;
            case EVENT_REFLECTION_WAILING:
                Say(me, TEXT_WAILING);
                if (Player* tank = me->GetVictim() ? me->GetVictim()->ToPlayer() : nullptr)
                    MarkForReflection(tank, SPELL_REFLECTION_WAILING, 7s, NPC_WAILING_REFLECTION);
                events.Repeat(114s);
                break;
            case EVENT_FIRST_CORNER:
            case EVENT_SECOND_CORNER:
                FlyToCorner(eventId == EVENT_FIRST_CORNER);
                break;
            case EVENT_FLY_BACK:
                me->GetMotionMaster()->MovePoint(0, PointAbove(ArenaCenter), FORCED_MOVEMENT_NONE, 25.0f, false);
                events.ScheduleEvent(EVENT_LAND, 4s);
                break;
            case EVENT_LAND:
                BeginStage(STAGE_REFLECTIONS);
                break;
            case EVENT_SHADOWSOULS:
                for (uint32 i = 0; i < ShadowsoulCount; ++i)
                    me->SummonCreature(NPC_SHADOWSOUL, RandomSpot(15.0f, 35.0f), TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                        3 * IN_MILLISECONDS);
                break;
            case EVENT_ILLIDAN:
                CallIllidan();
                break;
            case EVENT_DARKNESS_ENDS:
                BeginStage(STAGE_THOUSAND_SOULS);
                break;
            case EVENT_THOUSAND_SOULS:
                Say(me, TEXT_THOUSAND_SOULS);
                Gather(true);
                events.ScheduleEvent(EVENT_THOUSAND_SOULS_CAST, 3s);
                events.Repeat(90s);
                break;
            case EVENT_THOUSAND_SOULS_CAST:
                DoCastSelf(SPELL_DARKNESS);
                break;
            case EVENT_OBELISK:
                CallObelisks();
                events.Repeat(_obeliskWaves % 2 ? 36s : 60s);
                break;
            case EVENT_RIFT:
                Say(me, TEXT_RIFT);
                TearRift();
                events.Repeat(94s);
                break;
            case EVENT_ORB:
                Say(me, TEXT_ORB);
                SendOrb();
                events.Repeat(++_orbs % 2 ? 30s : 60s);
                break;
            default:
                break;
        }
    }

protected:
    void EndFight() override
    {
        for (uint32 spellId : { SPELL_FELCLAWS_WOUND, SPELL_ARMAGEDDON_RAIN_HIT, SPELL_ARMAGEDDON_HAIL_HIT,
            SPELL_ARMAGEDDON_BLAST, SPELL_FOCUSED_DREADFLAME_MARK, SPELL_REFLECTION_ERUPTING, SPELL_REFLECTION_WAILING,
            SPELL_DECEIVERS_VEIL, SPELL_SIGHTLESS_GAZE, SPELL_DARKNESS_HIT, SPELL_GRAVITY_SQUEEZE, SPELL_BURNING })
            RemoveAuraFromPlayers(me, spellId);
        if (_stage == STAGE_DARKNESS)
            me->GetMap()->SetZoneOverrideLight(ZoneTomb, 0, 3s);
    }

private:
    static Position PointAbove(Position place)
    {
        place.m_positionZ += FlightHeight;
        return place;
    }

    void BeginStage(uint8 stage)
    {
        uint8 const last = _stage;
        _stage = stage;
        _uses.clear();
        events.Reset();
        switch (stage)
        {
            case STAGE_DECK:
                events.ScheduleEvent(EVENT_FELCLAWS, 25s);
                for (uint32 eventId : { EVENT_ARMAGEDDON, EVENT_SINGULARITY })
                    ScheduleNext(eventId);
                if (IsHeroicMap(me))
                    events.ScheduleEvent(EVENT_REFLECTION_ERUPTING, 18s);
                break;
            case STAGE_FLIGHT:
                Say(me, TEXT_FLIGHT);
                Rest(true);
                me->InterruptNonMeleeSpells(false);
                me->SetDisableGravity(true);
                me->GetMotionMaster()->MovePoint(0, PointAbove(me->GetPosition()), FORCED_MOVEMENT_NONE, 10.0f, false);
                me->AddAura(SPELL_NETHER_GALE, me);
                _firstCorner = uint8(urand(0, 3));
                events.ScheduleEvent(EVENT_FIRST_CORNER, 4s);
                break;
            case STAGE_REFLECTIONS:
                me->RemoveAurasDueToSpell(SPELL_NETHER_GALE);
                me->SetDisableGravity(false);
                SetAt(me, ArenaCenter);
                Rest(false);
                events.ScheduleEvent(EVENT_FELCLAWS, 10s);
                events.ScheduleEvent(EVENT_REFLECTION_ERUPTING, 12s);
                if (IsHeroicMap(me))
                    events.ScheduleEvent(EVENT_REFLECTION_WAILING, 48s);
                for (uint32 eventId : { EVENT_ARMAGEDDON, EVENT_SINGULARITY, EVENT_BURSTING, EVENT_FOCUSED })
                    ScheduleNext(eventId);
                break;
            case STAGE_DARKNESS:
                Say(me, TEXT_DARKNESS);
                Rest(true);
                me->InterruptNonMeleeSpells(false);
                me->GetMap()->SetZoneOverrideLight(ZoneTomb, LightSoulstorm, 5s);
                _deadSouls = 0;
                scheduler.Schedule(500ms, [this](TaskContext const& /*context*/)
                {
                    if (_stage == STAGE_DARKNESS)
                        DoCastSelf(SPELL_DECEIVERS_VEIL_CAST);
                });
                events.ScheduleEvent(EVENT_SHADOWSOULS, 8500ms);
                events.ScheduleEvent(EVENT_ILLIDAN, 9s);
                events.ScheduleEvent(EVENT_DARKNESS_ENDS, 2min);
                break;
            case STAGE_THOUSAND_SOULS:
                if (last == STAGE_DARKNESS)
                    LiftDarkness();
                Say(me, TEXT_LAST_PART);
                Rest(false);
                events.ScheduleEvent(EVENT_THOUSAND_SOULS, 2s);
                events.ScheduleEvent(EVENT_RIFT, 16s);
                events.ScheduleEvent(EVENT_FELCLAWS, 18s);
                events.ScheduleEvent(EVENT_OBELISK, 25s);
                if (IsHeroicMap(me))
                    events.ScheduleEvent(EVENT_ORB, 30s);
                for (uint32 eventId : { EVENT_BURSTING, EVENT_FOCUSED })
                    ScheduleNext(eventId);
                break;
            default:
                break;
        }
    }

    // The next use of an ability in this part of the fight, if it has one.
    void ScheduleNext(uint32 eventId)
    {
        for (Rhythm const& rhythm : Rhythms)
            if (rhythm.EventId == eventId && rhythm.Stage == _stage && rhythm.IsHeroic == IsHeroicMap(me))
            {
                std::size_t const use = std::min<std::size_t>(_uses[eventId]++, rhythm.Seconds.size() - 1);
                events.RescheduleEvent(eventId, Seconds(rhythm.Seconds[use]));
                return;
            }
    }

    // He lets go of his victim for a while, or takes the fight up again.
    void Rest(bool rests)
    {
        if (rests)
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetCombatMovement(false);
            me->AttackStop();
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveIdle();
            me->StopMoving();
            return;
        }

        me->SetReactState(REACT_AGGRESSIVE);
        me->SetCombatMovement(true);
        HoldByTank(me, ArenaCenter, ArenaRadius);
    }

    // The darkness of the last part comes from the middle of the deck.
    void Gather(bool gathers)
    {
        _isGathering = gathers;
        Rest(gathers);
        if (gathers)
            me->GetMotionMaster()->MovePoint(0, ArenaCenter);
    }

    void Wound()
    {
        if (!_clawed)
            return;

        Unit* victim = ObjectAccessor::GetUnit(*me, _clawed);
        _clawed.Clear();
        if (!victim || !victim->IsAlive())
            return;

        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 12.0f))
        {
            if (player != victim && (IsBot(player) || !me->HasInArc(float(M_PI) / 2.0f, player)))
                continue;

            Aura* wound = GetAuraFor(player, SPELL_FELCLAWS_WOUND);
            if (wound && IsBot(player) && wound->GetStackAmount() >= MaxBotWounds)
                wound->RefreshDuration();
            else
                me->AddAura(SpellFor(me, SPELL_FELCLAWS_WOUND), player);
        }

        RelieveTank(me, SPELL_FELCLAWS_WOUND, MaxBotWounds, ArenaRadius);
    }

    // It comes down in one of the four corners, never twice in the same.
    void DropSingularity()
    {
        _singularity = (_singularity + urand(1, 3)) % 4;
        Position const place = SingularityPlaces[_singularity];
        MarkTarget(me, place, 4s, SPELL_RUPTURING_SINGULARITY);
        scheduler.Schedule(4s, [this, place](TaskContext const& /*context*/)
        {
            if (!me->IsInCombat())
                return;

            ShowBlast(me, place, SPELL_SINGULARITY_HIT);
            for (Player* player : Fighters())
            {
                if (player->IsWithinDist2d(&place, 3.5f))
                {
                    StrikeSparing(me, player, SPELL_SINGULARITY_HIT, 40);
                    continue;
                }

                StrikeFor(me, player, SPELL_SINGULARITY_HIT, ValueOf(me, SPELL_SINGULARITY_HIT, EFFECT_1));
                if (!IsBot(player) && player->IsAlive())
                    player->KnockbackFrom(place.GetPositionX(), place.GetPositionY(), 18.0f, 9.0f);
            }
        });
    }

    // One big meteor and several small ones. Each has to be taken by somebody, or it burns the whole raid.
    void CallMeteors()
    {
        std::size_t const count = ByRaidSize(me, ByMode(me, 4, 5), ByMode(me, 6, 7));
        std::vector<Position> places;
        if (IsMostlyBots(me->GetMap()))
        {
            if (Player* tank = PickFighter(me->GetMap(), ArenaCenter, ArenaRadius, [](Player* fighter)
                { return IsTank(fighter); }))
                places.push_back(tank->GetPosition());
            for (Player* player : PickVictims(me, ArenaRadius, count))
                if (places.size() < count)
                    places.push_back(player->GetPosition());
        }
        else
            for (uint32 attempt = 0; attempt < 60 && places.size() < count; ++attempt)
            {
                Position const place = RandomSpot(15.0f, 38.0f);
                if (std::ranges::none_of(places, [&place](Position const& other)
                    { return place.GetExactDist2d(&other) < 8.0f; }))
                    places.push_back(place);
            }

        bool isHail = true;
        for (Position const& place : places)
        {
            DropMeteor(place, isHail);
            isHail = false;
        }
    }

    void DropMeteor(Position const& place, bool isHail)
    {
        float const radius = isHail ? HailRadius : RainRadius;
        uint32 const warning = isHail ? SPELL_ARMAGEDDON_HAIL_EMPTY : SPELL_ARMAGEDDON_RAIN_EMPTY;
        Creature* mark = PlaceMark(me, place, 9s, isHail ? LOOK_ARMAGEDDON_HAIL : LOOK_ARMAGEDDON_RAIN);
        if (!mark)
            return;

        // A warning burns on it as long as nobody is there.
        Pulse(mark, 500ms, [radius, warning](Unit* unit)
        {
            bool const isEmpty = GetFighters(unit->GetMap(), unit->GetPosition(), radius).empty();
            if (isEmpty != unit->HasAura(warning))
            {
                if (isEmpty)
                    unit->AddAura(warning, unit);
                else
                    unit->RemoveAurasDueToSpell(warning);
            }
            return true;
        });

        scheduler.Schedule(8s, [this, place, isHail, radius](TaskContext const& /*context*/)
        {
            if (!me->IsInCombat())
                return;

            uint32 const hit = isHail ? SPELL_ARMAGEDDON_HAIL_HIT : SPELL_ARMAGEDDON_RAIN_HIT;
            std::vector<Player*> const inside = GetFighters(me->GetMap(), place, radius);
            ShowBlast(me, place, inside.empty() ? uint32(SPELL_ARMAGEDDON_BLAST) : hit);
            if (inside.empty())
            {
                for (Player* player : Fighters())
                {
                    StrikeSparing(me, player, SPELL_ARMAGEDDON_BLAST, 15);
                    if (player->IsAlive())
                        BurnOn(me, player, SPELL_ARMAGEDDON_BLAST, 6s);
                }
                return;
            }

            for (Player* player : inside)
            {
                StrikeSparing(me, player, hit, 30);
                if (player->IsAlive())
                    BurnOn(me, player, hit, isHail ? 6s : 10s);
            }
        });
    }

    void ThrowDreadflames()
    {
        for (Player* player : PickVictims(me, ArenaRadius, ByRaidSize(me, 3, 5)))
        {
            me->CastSpell(player, SpellFor(me, SPELL_BURSTING_DREADFLAME), true);
            scheduler.Schedule(3s, [this, guid = player->GetGUID()](TaskContext const& /*context*/)
            {
                Player* target = GetFighter(me, guid);
                if (!target || !me->IsInCombat())
                    return;

                // The blast itself has no picture that 3.3.5 can show: it borrows that of its sister spell.
                ShowBlast(me, target->GetPosition(), SPELL_FOCUSED_DREADBURST);
                for (Player* victim : GetFighters(me->GetMap(), target->GetPosition(), 12.0f))
                    if (victim == target || !IsBot(victim))
                        StrikeSparing(me, victim, SPELL_BURSTING_DREADFLAME_HIT, 20);
            });
        }
    }

    void AimDreadflame()
    {
        Player* target = PickFarFighter(me, ArenaCenter, ArenaRadius);
        if (!target)
            return;

        _focused = target->GetGUID();
        Say(me, TEXT_WARN_FOCUSED, target);
        HoldAura(me, target, SPELL_FOCUSED_DREADFLAME_MARK, 5s);
        FaceNow(me, target);
        DoCast(target, SPELL_FOCUSED_DREADFLAME);
    }

    // Shared by all who stand in the line. On heroic they burst a moment later.
    void BurnLine()
    {
        Player* target = GetFighter(me, _focused);
        _focused.Clear();
        if (!target)
            return;

        float const angle = me->GetAngle(target);
        std::vector<Player*> hit;
        for (Player* player : Fighters())
            if (player == target || DistanceToRay(me->GetPosition(), angle, player->GetPosition()) <= 5.0f)
                hit.push_back(player);

        int32 const share = Scaled(ByMode(me, 4000000.0f, 6000000.0f)) / int32(hit.size());
        for (Player* player : hit)
        {
            StrikeFor(me, player, SPELL_FOCUSED_DREADFLAME, SpareBot(player, share, 35));
            if (!IsHeroicMap(me))
                continue;

            scheduler.Schedule(3s, [this, guid = player->GetGUID()](TaskContext const& /*context*/)
            {
                Player* burning = GetFighter(me, guid);
                if (!burning || !me->IsInCombat())
                    return;

                ShowBlast(me, burning->GetPosition(), SPELL_FOCUSED_DREADBURST);
                for (Player* victim : GetFighters(me->GetMap(), burning->GetPosition(), 5.0f))
                    if (victim == burning || !IsBot(victim))
                        StrikeSparing(me, victim, SPELL_FOCUSED_DREADBURST, 10);
            });
        }
    }

    void MarkForReflection(Player* player, uint32 mark, Milliseconds time, uint32 entry)
    {
        HoldAura(me, player, mark, time);
        scheduler.Schedule(time, [this, guid = player->GetGUID(), entry](TaskContext const& /*context*/)
        {
            Player* origin = GetFighter(me, guid);
            if (!origin || !me->IsInCombat() || _stage == STAGE_FLIGHT || _stage == STAGE_DARKNESS)
                return;

            if (Creature* reflection = me->SummonCreature(entry, origin->GetPosition(),
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3 * IN_MILLISECONDS))
                origin->AddAura(SPELL_REFLECTION_CLONE, reflection);
        });
    }

    // Twenty-four seconds in the first corner, sixteen in the opposite or a neighbouring one, then back to the deck.
    void FlyToCorner(bool isFirst)
    {
        uint8 const corner = isFirst ? _firstCorner : uint8((_firstCorner + urand(1, 3)) % 4);
        Position const place = Corners[corner];
        me->GetMotionMaster()->MovePoint(0, place, FORCED_MOVEMENT_NONE, 25.0f, false);
        scheduler.Schedule(4s, [this, place](TaskContext const& /*context*/)
        {
            if (_stage != STAGE_FLIGHT)
                return;

            Say(me, TEXT_CORNER);
            FaceNow(me, place.GetOrientation());
        });

        events.ScheduleEvent(EVENT_ARMAGEDDON, 5s);
        if (isFirst)
        {
            events.ScheduleEvent(EVENT_BURSTING, 7s);
            events.ScheduleEvent(EVENT_FOCUSED, 21s);
            events.ScheduleEvent(EVENT_SECOND_CORNER, 28s);
        }
        else
        {
            events.ScheduleEvent(EVENT_FOCUSED, 7s);
            events.ScheduleEvent(EVENT_BURSTING, 15s);
            events.ScheduleEvent(EVENT_FLY_BACK, 20s);
        }
        if (IsHeroicMap(me))
            events.ScheduleEvent(EVENT_SINGULARITY, 12s);
    }

    void HideInDarkness()
    {
        Say(me, TEXT_VEIL);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
    }

    void CallIllidan()
    {
        Creature* illidan = me->SummonCreature(NPC_ILLIDAN_KILJAEDEN, RandomSpot(8.0f, 20.0f),
            TEMPSUMMON_TIMED_DESPAWN, 2 * MINUTE * IN_MILLISECONDS);
        if (!illidan)
            return;

        MakeProp(illidan);
        ShowLook(illidan, LOOK_CURSED_SIGHT);
        Say(illidan, TEXT_ILLIDAN);
    }

    // Who has been with Illidan sees for twenty seconds, but his eyes burn. The others hit and heal nobody.
    void WatchVeil(uint32 diff)
    {
        if (_stage != STAGE_DARKNESS || !me->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE))
            return;

        _veilTimer += diff;
        if (_veilTimer < 1000)
            return;

        _veilTimer = 0;
        Creature* illidan = nullptr;
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == NPC_ILLIDAN_KILJAEDEN)
                illidan = me->GetMap()->GetCreature(guid);

        for (Player* player : Fighters())
        {
            if (IsBot(player))
                continue;

            if (illidan && player->IsWithinDist2d(illidan, SightRadius))
                me->AddAura(SpellFor(me, SPELL_SIGHTLESS_GAZE), player);
            if (HasAuraFor(player, SPELL_SIGHTLESS_GAZE))
                RemoveAuraFor(player, SPELL_DECEIVERS_VEIL);
            else
                HoldAura(me, player, SPELL_DECEIVERS_VEIL, 3s);
        }
    }

    void LiftDarkness()
    {
        me->GetMap()->SetZoneOverrideLight(ZoneTomb, 0, 3s);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        RemoveAuraFor(me, SPELL_DECEIVERS_VEIL_CAST);
        RemoveAuraFromPlayers(me, SPELL_DECEIVERS_VEIL);
        RemoveAuraFromPlayers(me, SPELL_SIGHTLESS_GAZE);
        summons.DespawnEntry(NPC_SHADOWSOUL);
        summons.DespawnEntry(NPC_ILLIDAN_KILJAEDEN);
    }

    // The bolts go to everybody but those in the rift; what they leave burns for the rest of the fight.
    void DarkenSouls()
    {
        Creature* rift = _isRiftOpen ? me->GetMap()->GetCreature(_rift) : nullptr;
        for (Player* player : Fighters())
        {
            if (rift && player->IsWithinDist2d(rift, RiftRadius))
                continue;

            me->CastSpell(player, SPELL_DARKNESS_BOLT, true);
            scheduler.Schedule(1s, [this, guid = player->GetGUID()](TaskContext const& /*context*/)
            {
                Player* target = GetFighter(me, guid);
                if (!target || !me->IsInCombat())
                    return;

                StrikeFor(me, target, SPELL_DARKNESS_HIT,
                    SpareBot(target, ValueOf(me, SPELL_DARKNESS_HIT, EFFECT_1), 35));
                if (target->IsAlive())
                    BurnOn(me, target, SPELL_DARKNESS_HIT, 10s);
            });
        }

        Gather(false);
    }

    // It opens half a minute after he has torn it, and closes after a minute.
    void TearRift()
    {
        if (Creature* rift = me->GetMap()->GetCreature(_rift))
            rift->DespawnOrUnsummon();

        _isRiftOpen = false;
        _riftTimer = 0;
        Position const place = RiftPlaces[urand(0, 3)];
        CastAt(me, place, SPELL_TEAR_RIFT);
        if (Creature* rift = PlaceMark(me, place, 90s, SPELL_TEAR_RIFT_WARNING))
        {
            _rift = rift->GetGUID();
            _riftTimer = 30 * IN_MILLISECONDS;
        }
    }

    void WatchRift(uint32 diff)
    {
        if (!_riftTimer)
            return;

        if (_riftTimer > diff)
        {
            _riftTimer -= diff;
            return;
        }

        _riftTimer = 1000;
        Creature* rift = me->GetMap()->GetCreature(_rift);
        if (!rift)
        {
            _riftTimer = 0;
            _isRiftOpen = false;
            return;
        }

        if (!_isRiftOpen)
        {
            _isRiftOpen = true;
            ShowLook(rift, LOOK_TEAR_RIFT);
        }

        // The longer somebody stays, the more it presses him.
        for (Player* player : GetFighters(me->GetMap(), rift->GetPosition(), RiftRadius))
        {
            if (IsBot(player))
                StrikeSparing(me, player, SPELL_GRAVITY_SQUEEZE, 3);
            else if (Aura* squeeze = me->AddAura(SpellFor(me, SPELL_GRAVITY_SQUEEZE), player))
            {
                squeeze->SetMaxDuration(2500);
                squeeze->SetDuration(2500);
            }
        }
    }

    // One more of them after every second time.
    void CallObelisks()
    {
        for (int32 i = 0; i < _obelisks; ++i)
        {
            Position place = RandomSpot(20.0f, 35.0f);
            place.SetOrientation(frand(0.0f, float(M_PI) / 2.0f));
            me->SummonCreature(NPC_DEMONIC_OBELISK, place, TEMPSUMMON_TIMED_DESPAWN, 16 * IN_MILLISECONDS);
        }

        if (++_obeliskWaves % 2 == 0)
            _obelisks = std::min(_obelisks + 1, 5);
    }

    // It follows the player who was nearest when it came, shrinks with the time and bursts at the first touch.
    void SendOrb()
    {
        std::vector<Player*> const targets = PickVictims(me, ArenaRadius, 1);
        if (targets.empty())
            return;

        Player* target = targets.front();
        Creature* orb = PlaceMark(me, PointFrom(target->GetPosition(), 14.0f, target->GetAngle(&ArenaCenter)), 30s,
            LOOK_FLAMING_ORB);
        if (!orb)
            return;

        Pulse(orb, 500ms, [ownerGuid = me->GetGUID(), guid = target->GetGUID(), age = 0u](Unit* unit) mutable
        {
            Creature* boss = ObjectAccessor::GetCreature(*unit, ownerGuid);
            Creature* self = unit->ToCreature();
            if (!boss || !boss->IsAlive() || !boss->IsInCombat())
            {
                self->DespawnOrUnsummon();
                return false;
            }

            age += 500;
            if (age < 2000)
                return true;

            float const scale = std::max(1.0f - float(age - 2000) / 10000.0f, 0.1f);
            self->SetObjectScale(scale);
            if (GetFighters(unit->GetMap(), unit->GetPosition(), 1.5f + 2.5f * scale).empty() && age < 25000)
            {
                Player* prey = GetFighter(boss, guid);
                if (!prey)
                {
                    prey = PickFighter(boss->GetMap(), unit->GetPosition(), 0.0f);
                    if (prey)
                        guid = prey->GetGUID();
                }
                if (prey)
                    self->GetMotionMaster()->MovePoint(0, prey->GetPosition(), FORCED_MOVEMENT_NONE, 5.0f, false);
                return true;
            }

            for (Player* player : GetFighters(unit->GetMap(), unit->GetPosition(), 10.0f))
                StrikeFor(boss, player, SPELL_FLAMING_DETONATION,
                    SpareBot(player, Scaled(2000000.0f * scale), 20));
            PlacePool(boss, unit->GetPosition(), 10.0f * scale, 30s, SPELL_FLAMING_DETONATION, SPELL_BURNING, 3);
            self->DespawnOrUnsummon();
            return false;
        });
    }

    uint8 _stage = 0;
    uint8 _firstCorner = 0;
    uint32 _deadSouls = 0;
    uint32 _singularity = 0;
    int32 _obelisks = 1;
    uint32 _obeliskWaves = 0;
    uint32 _orbs = 0;
    uint32 _veilTimer = 0;
    uint32 _riftTimer = 0;
    bool _isGathering = false;
    bool _isRiftOpen = false;
    ObjectGuid _clawed;
    ObjectGuid _focused;
    ObjectGuid _rift;
    std::unordered_map<uint32, std::size_t> _uses;
};

// 119206 - Erupting Reflection
struct npc_tos_erupting_reflection_dc : public ToSHelperAI
{
    npc_tos_erupting_reflection_dc(Creature* creature) : ToSHelperAI(creature, 12)
    {
        me->SetCombatMovement(false);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        // Legion gives the players two seconds.
        if (_waitTimer > diff)
        {
            _waitTimer -= diff;
            return;
        }

        _waitTimer = 0;
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoCastSelf(SPELL_ERUPTING_DREADFLAME);
    }

private:
    uint32 _waitTimer = 2000;
};

// 119107 - Wailing Reflection
struct npc_tos_wailing_reflection_dc : public ToSHelperAI
{
    npc_tos_wailing_reflection_dc(Creature* creature) : ToSHelperAI(creature, 15) { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (!UpdateVictim())
            return;

        if (_wailTimer > diff)
            _wailTimer -= diff;
        else if (!me->HasUnitState(UNIT_STATE_CASTING))
        {
            _wailTimer = 14000;
            DoCastSelf(SPELL_SORROWFUL_WAIL);
            scheduler.Schedule(1250ms, [this](TaskContext const& /*context*/)
            {
                Wail();
            });
        }

        DoMeleeAttackIfReady();
    }

private:
    // Every wail hurts more and reaches farther than the one before.
    void Wail()
    {
        float const radius = 10.0f + 5.0f * float(_wails);
        ++_wails;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), radius))
            StrikeSparing(me, player, SPELL_SORROWFUL_WAIL_HIT, 12, float(_wails));
    }

    uint32 _wailTimer = 16000;
    uint32 _wails = 0;
};

// 121193 - Shadowsoul
struct npc_tos_shadowsoul_dc : public ToSHelperAI
{
    npc_tos_shadowsoul_dc(Creature* creature) : ToSHelperAI(creature, 10)
    {
        me->SetCombatMovement(false);
        MakeSteadfast(me);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        DoCastSelf(SPELL_SHADOWSOUL_WARNING, true);
    }

    // After every burst it is somewhere else.
    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        ScriptedAI::OnSpellCast(spellInfo);
        if (spellInfo->Id == SpellFor(me, SPELL_DESTABILIZED))
            _isLeaving = true;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim() || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_isLeaving)
        {
            _isLeaving = false;
            SetAt(me, RandomSpot(15.0f, 35.0f));
        }

        if (_burstTimer > diff)
        {
            _burstTimer -= diff;
            return;
        }

        _burstTimer = 5000;
        DoCastSelf(SPELL_DESTABILIZED);
    }

private:
    uint32 _burstTimer = 3000;
    bool _isLeaving = false;
};

// 120270 - Demonic Obelisk
struct npc_tos_demonic_obelisk_dc : public ToSHelperAI
{
    npc_tos_demonic_obelisk_dc(Creature* creature) : ToSHelperAI(creature, 15) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        MakeProp(me);
        _bossGuid = summoner->GetGUID();
        scheduler.Schedule(9s, [this](TaskContext const& /*context*/)
        {
            DoCastSelf(SPELL_DEMONIC_OBELISK, true);
        });
        scheduler.Schedule(14s, [this](TaskContext const& /*context*/)
        {
            Burst();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    // A cross of fire over the whole deck, in the four directions the obelisk faces.
    void Burst()
    {
        Creature* boss = ObjectAccessor::GetCreature(*me, _bossGuid);
        if (!boss || !boss->IsInCombat())
            return;

        for (uint32 arm = 0; arm < 4; ++arm)
        {
            float const angle = me->GetOrientation() + float(arm) * float(M_PI) / 2.0f;
            for (float distance : { 6.0f, 18.0f, 30.0f, 42.0f })
                ShowBlast(boss, PointFrom(me->GetPosition(), distance, angle), SPELL_DEMONIC_OBELISK_HIT);
            for (Player* player : GetFighters(me->GetMap(), ArenaCenter, ArenaRadius))
                if (DistanceToRay(me->GetPosition(), angle, player->GetPosition()) <= 4.8f)
                    StrikeSparing(boss, player, SPELL_DEMONIC_OBELISK_HIT, 15);
        }
        me->DespawnOrUnsummon(500ms);
    }

    ObjectGuid _bossGuid;
};

void AddSC_boss_kiljaeden_dc()
{
    RegisterToSCreatureAI(boss_kiljaeden_dc);
    RegisterToSCreatureAI(npc_tos_erupting_reflection_dc);
    RegisterToSCreatureAI(npc_tos_wailing_reflection_dc);
    RegisterToSCreatureAI(npc_tos_shadowsoul_dc);
    RegisterToSCreatureAI(npc_tos_demonic_obelisk_dc);
}
