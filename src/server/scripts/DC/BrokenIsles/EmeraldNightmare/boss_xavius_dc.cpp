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
 * The Emerald Nightmare - Xavius
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheEmeraldNightmare/boss_xavius.cpp), GPL-2.0-or-later.
 *
 *   boss_xavius_dc                     creature 103769
 *   npc_en_rift_of_aln_dc              creature 109847
 *   npc_xavius_lurking_terror_dc       creature 103694
 *   npc_xavius_corruption_horror_dc    creature 103695
 *   npc_xavius_inconceivable_horror_dc creature 105611
 *   npc_xavius_nightmare_tentacle_dc   creature 104592
 *   spell_xavius_dream_simulacrum_dc   spell 206005
 *   spell_xavius_soul_dc               spell 206651, 209158
 *
 * Before the fight three waves of shadows guard the Rift of Aln. In the fight every player has a Corruption between 0
 * and 100, the number on the icon of Nightmare Torment. From 33 on a player sees Dread Abominations around the Rift and
 * is hit when one of them brings down its fist, from 66 on fire falls out of the sky as well. At 100 a player is twice
 * as strong for 20 seconds and then belongs to Xavius. Twice Ysera lets half of the raid dream: who dreams leaves the
 * own body asleep on the ground, and wakes up in it, healthy and without Corruption, when the dream ends in death or in
 * madness.
 *
 * DC deltas vs LegionCore:
 *   * What only corrupted players see stands in two phases of its own (2: from 33 Corruption, 4: from 66), which those
 *     players share with the world of the others.
 *   * The dream has no third world: Legion does not have one either. The sleeper on the ground is a copy of the player.
 *     The second dream takes those who have not dreamt yet.
 *   * Madness is a stock charm for up to 45 seconds; it ends earlier when the others beat the player down to a fifth of
 *     the health. Bots never get more than 60 Corruption and never go mad.
 *   * Dispelling a soul takes all of its stacks at once.
 *   * Blackened makes bots take 40 percent more physical damage, not 150: they dispel at once, and there would be no
 *     end to it.
 *   * The Tainted Discharge does not grow into a new horror in raids of mostly bots; nobody would stand in it.
 *   * Crushing Shadows goes on in the second and third phase (the journal says so, LegionCore stops it).
 *   * Tormenting Detonation and what else only the Mythic fight has is not ported.
 */

#include "emerald_nightmare_dc.h"

using namespace EmeraldNightmare;
using namespace DCNightmare;

namespace
{
enum XaviusSpells
{
    // On players
    SPELL_NIGHTMARE_TORMENT         = 189960,       // its charges are the Corruption
    SPELL_INSANITY_LEVEL_1          = 210203,
    SPELL_INSANITY_LEVEL_2          = 210204,
    SPELL_DESCENT_INTO_MADNESS      = 208431,
    SPELL_MADNESS                   = 207409,
    SPELL_DREAM_SIMULACRUM          = 206005,
    SPELL_DREAMING_APPEARANCE       = 206002,
    SPELL_AWAKENING                 = 206109,
    SPELL_HYPNOPHOBIA               = 206242,

    // First phase
    SPELL_LURKING_ERUPTION_CAST     = 208322,
    SPELL_LURKING_ERUPTION          = 205741,
    SPELL_MANIFEST_CORRUPTION       = 210264,
    SPELL_DARKENING_SOUL            = 206651,
    SPELL_DARKENED_DISCHARGE        = 207859,
    SPELL_DARKENED_TAINTING         = 206652,
    SPELL_NIGHTMARE_BLADES_MARK     = 211802,
    SPELL_NIGHTMARE_BLADES          = 206656,

    // Second and third
    SPELL_BLACKENING_SOUL           = 209158,
    SPELL_BLACKENED                 = 205612,
    SPELL_BLACKENED_TAINTING        = 207853,
    SPELL_NIGHTMARE_INFUSION        = 209443,
    SPELL_CALL_OF_NIGHTMARES        = 205588,
    SPELL_TAINTED_DISCHARGE         = 208363,       // look
    SPELL_TAINTED_DISCHARGE_HIT     = 208385,
    SPELL_CORRUPTION_METEOR_CAST    = 206308,
    SPELL_CORRUPTION_METEOR_MARK    = 224508,
    SPELL_CORRUPTION_METEOR         = 206369,
    SPELL_BONDS_OF_TERROR           = 209034,
    SPELL_WRITHING_DEEP             = 226194,

    // Only for the corrupted
    SPELL_CRUSHING_SHADOWS_CAST     = 208748,
    SPELL_CRUSHING_SHADOWS          = 208860,
    SPELL_UNFATHOMABLE_REALITY      = 206879,

    // Creatures of his
    SPELL_TORMENTING_FIXATION       = 205771,
    SPELL_TORMENTING_INFECTION      = 217987,
    SPELL_TORMENTING_SWIPE          = 224649,
    SPELL_TORMENTING_SWIPE_HIT      = 205595,
    SPELL_CORRUPTING_NOVA           = 207830,
    SPELL_DARK_RUINATION            = 209288,
    SPELL_DARK_RUINATION_HIT        = 209294,
    SPELL_NIGHTMARE_BOLT            = 206920,

    // Stock: Consuming Madness, a charm of any length without other effects
    SPELL_STOCK_CHARM               = 37749
};

enum XaviusTexts
{
    SAY_AGGRO                       = 0,
    SAY_NIGHTMARE_BLADES            = 1,
    EMOTE_MANIFEST_CORRUPTION       = 2,
    SAY_DARKENING_SOUL              = 3,
    SAY_NEXT_PHASE                  = 4,
    SAY_DEATH                       = 5
};

enum XaviusEvents
{
    EVENT_SECOND                    = 1,
    EVENT_HALF_SECOND,
    EVENT_CRUSHING_SHADOWS,
    EVENT_FULL_ENERGY,
    EVENT_DARKENING_SOUL,
    EVENT_NIGHTMARE_BLADES,
    EVENT_BLACKENING_SOUL,
    EVENT_NIGHTMARE_INFUSION,
    EVENT_CORRUPTION_METEOR,
    EVENT_BONDS_OF_TERROR,

    EVENT_SWIPE,
    EVENT_NOVA,
    EVENT_BOLT
};

enum RiftCreatures
{
    NPC_SKITTERING_SHADOWS          = 111350,
    NPC_CREATURE_IN_THE_SHADOWS     = 111370,
    NPC_NIGHTMARE_AMALGAMATION      = 111398,
    NPC_SHADOW_POUNDER              = 111405,
    NPC_DARK_DEVOURER               = 111413,
    NPC_DREAM_OF_YSERA              = 105245
};

Position const RiftCenter           = { -2990.16f, -5029.85f, 147.78f, 0.0f };
float const RiftRadius              = 90.0f;
float const RiftLeash               = 55.0f;
Position const YseraPlace           = { -2988.9f, -5028.98f, 182.07f, 3.94f };

Position const AbominationPlaces[]  =
{
    { -3061.0f, -4959.0f, 147.78f, 5.4f },
    { -2919.0f, -5101.0f, 147.78f, 2.3f },
    { -3090.0f, -5030.0f, 147.78f, 0.0f },
    { -3061.0f, -5101.0f, 147.78f, 0.7f },
    { -2990.0f, -5130.0f, 147.78f, 1.5f },
    { -2919.0f, -4959.0f, 147.78f, 3.9f },
    { -2990.0f, -4930.0f, 147.78f, 4.7f },
    { -2890.0f, -5030.0f, 147.78f, 3.1f }
};

// What the corrupted see, beside the world of all.
uint32 const PhaseInsanity1         = 0x2;
uint32 const PhaseInsanity2         = 0x4;

uint32 const Insanity1              = 33;
uint32 const Insanity2              = 66;
uint32 const Insanity3              = 100;
uint32 const MostOfBots             = 60;
uint32 const AfterMadness           = 50;

Milliseconds const DreamTime        = 180s;
Milliseconds const MadnessTime      = 45s;
float const CrushingRadius          = 50.0f;
float const MeteorRadius            = 16.0f;
float const DischargeRadius         = 10.0f;
uint8 const DischargeCharges        = 8;
uint8 const HorrorsPerCall          = 6;
uint8 const TentaclesPerCall        = 4;
uint8 const InfusedBlows            = 6;

uint32 GetCorruption(Player const* player)
{
    return GetCounter(player, SPELL_NIGHTMARE_TORMENT);
}
}

struct boss_xavius_dc : public NightmareBossAI
{
    boss_xavius_dc(Creature* creature) : NightmareBossAI(creature, DATA_XAVIUS, RiftCenter, RiftRadius)
    {
        MakeSteadfast(me);
    }

    void Reset() override
    {
        NightmareBossAI::Reset();
        _phase = 1;
        _energy = 30.0f;
        _seconds = 0;
        // The horror comes with the third call, the next ones with every fourth.
        _calls = 1;
        _dreams = 0;
        _blows = 0;
        _copies.clear();
        _mad.clear();
        _bonds.clear();
        _pools.clear();
        SetEnergy(me, int32(_energy));
        ShowOrHide();
    }

    // The shadows before him are gone.
    void DoAction(int32 action) override
    {
        if (action == ACTION_START)
            ShowOrHide();
    }

    void JustEngagedWith(Unit* who) override
    {
        NightmareBossAI::JustEngagedWith(who);
        if (!IsFighting())
            return;

        Talk(SAY_AGGRO);
        for (Player* player : Fighters())
            SetCounter(player, SPELL_NIGHTMARE_TORMENT, 0);

        for (Position const& place : AbominationPlaces)
            if (Creature* abomination = SummonProp(NPC_DREAD_ABOMINATION, place, 60min))
                abomination->SetPhaseMask(PhaseInsanity1, true);

        if (Creature* ysera = SummonProp(NPC_DREAM_OF_YSERA, YseraPlace, 60min))
            ysera->SetDisableGravity(true);

        always.ScheduleEvent(EVENT_SECOND, 1s);
        always.ScheduleEvent(EVENT_HALF_SECOND, 500ms);
        always.ScheduleEvent(EVENT_CRUSHING_SHADOWS, 12s);
        events.ScheduleEvent(EVENT_DARKENING_SOUL, 7s);
        events.ScheduleEvent(EVENT_NIGHTMARE_BLADES, 18s);
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_DEATH);
        NightmareBossAI::JustDied(killer);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (!IsFighting())
            return;

        if ((_dreams == 0 && me->HealthBelowPctDamaged(95, damage))
            || (_dreams == 1 && me->HealthBelowPctDamaged(60, damage)))
        {
            ++_dreams;
            scheduler.Schedule(1ms, [this](TaskContext /*context*/) { LetDream(); });
        }

        if ((_phase == 1 && me->HealthBelowPctDamaged(65, damage))
            || (_phase == 2 && me->HealthBelowPctDamaged(30, damage)))
        {
            ++_phase;
            scheduler.Schedule(1ms, [this](TaskContext /*context*/) { StartPhase(); });
        }
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask mask) override
    {
        NightmareBossAI::DamageDealt(victim, damage, type, mask);
        if (type != DIRECT_DAMAGE || !_blows || !victim->IsPlayer())
            return;

        --_blows;
        Corrupt(victim->ToPlayer(), 5);
        if (!_blows)
            RemoveAuraFor(me, SPELL_NIGHTMARE_INFUSION);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!RunFight(diff))
            return;

        if (me->GetExactDist2d(&_center) > RiftLeash)
        {
            EnterEvadeMode(EVADE_REASON_BOUNDARY);
            return;
        }

        CheckBerserk(13 * MINUTE * IN_MILLISECONDS);
        RunEvents();
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SECOND:
                EverySecond();
                always.ScheduleEvent(EVENT_SECOND, 1s);
                break;
            case EVENT_HALF_SECOND:
                WatchTheMad();
                always.ScheduleEvent(EVENT_HALF_SECOND, 500ms);
                break;
            case EVENT_CRUSHING_SHADOWS:
                CrushShadows();
                always.ScheduleEvent(EVENT_CRUSHING_SHADOWS, 10s);
                break;
            case EVENT_FULL_ENERGY:
                UseEnergy();
                break;
            case EVENT_DARKENING_SOUL:
                if (roll_chance_i(25))
                    Talk(SAY_DARKENING_SOUL);
                DoCastVictim(SPELL_DARKENING_SOUL);
                RelieveTank(me, SPELL_DARKENING_SOUL, 4, RiftRadius);
                events.ScheduleEvent(EVENT_DARKENING_SOUL, 8s);
                break;
            case EVENT_NIGHTMARE_BLADES:
                CastBlades();
                events.ScheduleEvent(EVENT_NIGHTMARE_BLADES, 16s);
                break;
            case EVENT_BLACKENING_SOUL:
                DoCastVictim(SPELL_BLACKENING_SOUL);
                RelieveTank(me, SPELL_BLACKENED, 1, RiftRadius);
                events.ScheduleEvent(EVENT_BLACKENING_SOUL, 7s);
                break;
            case EVENT_NIGHTMARE_INFUSION:
                DoCastSelf(SPELL_NIGHTMARE_INFUSION);
                _blows = InfusedBlows;
                events.ScheduleEvent(EVENT_NIGHTMARE_INFUSION, 62s);
                break;
            case EVENT_CORRUPTION_METEOR:
                CastMeteor();
                events.ScheduleEvent(EVENT_CORRUPTION_METEOR, 29s);
                break;
            case EVENT_BONDS_OF_TERROR:
                BindTwo();
                events.ScheduleEvent(EVENT_BONDS_OF_TERROR, 12s);
                break;
            default:
                break;
        }
    }

    // ---- what his creatures and the scripts of the spells call

    void Corrupt(Player* player, uint32 amount)
    {
        if (!IsFighting() || !player->IsAlive() || player->IsGameMaster() || player->IsCharmed())
            return;

        uint32 const most = IsBot(player) ? MostOfBots : Insanity3;
        uint32 const corruption = std::min(most, GetCorruption(player) + amount);
        SetCounter(player, SPELL_NIGHTMARE_TORMENT, corruption);
        if (corruption < Insanity3 || HasAuraFor(player, SPELL_DESCENT_INTO_MADNESS))
            return;

        me->AddAura(SpellFor(me, SPELL_DESCENT_INTO_MADNESS), player);
        MarkThen(player, 0, 20s, [this](Player* target)
        {
            RemoveAuraFor(target, SPELL_DESCENT_INTO_MADNESS);
            if (GetCorruption(target) < Insanity3)
                return;

            // A dream ends before the dreamer goes mad.
            if (HasAuraFor(target, SPELL_DREAM_SIMULACRUM))
                RemoveAuraFor(target, SPELL_DREAM_SIMULACRUM);
            else
                DriveMad(target);
        });
    }

    // The dream is over: the player wakes up where the own body lies.
    void WakeUp(ObjectGuid guid)
    {
        if (!IsFighting() || !_copies.contains(guid))
            return;

        scheduler.Schedule(1ms, [this, guid](TaskContext /*context*/)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            Creature* copy = me->GetMap()->GetCreature(_copies[guid]);
            _copies.erase(guid);
            if (copy)
                copy->DespawnOrUnsummon(200ms);
            if (!copy || !player || !player->IsAlive() || !IsFighting())
                return;

            for (uint32 spellId : { SPELL_DESCENT_INTO_MADNESS, SPELL_DARKENING_SOUL, SPELL_BLACKENING_SOUL,
                SPELL_BLACKENED, SPELL_BONDS_OF_TERROR })
                RemoveAuraFor(player, spellId);
            SetCounter(player, SPELL_NIGHTMARE_TORMENT, 0);
            player->SetFullHealth();
            if (player->getPowerType() == POWER_MANA)
                player->SetPower(POWER_MANA, player->GetMaxPower(POWER_MANA));
            player->AddAura(SPELL_HYPNOPHOBIA, player);
            player->AddAura(SPELL_AWAKENING, player);
            Position place = copy->GetPosition();
            player->NearTeleportTo(place);
        });
    }

    // Somebody has taken the soul spell off a player.
    void DischargeSoul(Unit* target, Unit* dispeller, bool isBlackening)
    {
        if (!IsFighting())
            return;

        if (Player* player = dispeller ? dispeller->ToPlayer() : nullptr)
        {
            uint32 const spellId = isBlackening ? SPELL_BLACKENED_TAINTING : SPELL_DARKENED_TAINTING;
            StrikeFor(me, player, spellId, SpareBot(player, ValueOf(me, spellId, EFFECT_1), 8));
            Corrupt(player, 25);
        }

        ObjectGuid const guid = target->GetGUID();
        scheduler.Schedule(1ms, [this, guid, isBlackening](TaskContext /*context*/)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            if (!player || !player->IsAlive() || !IsFighting())
                return;

            if (isBlackening)
            {
                if (Aura* blackened = me->AddAura(SpellFor(me, SPELL_BLACKENED), player))
                    if (AuraEffect* effect = blackened->GetEffect(EFFECT_0))
                        if (IsBot(player))
                            effect->ChangeAmount(40);
                RelieveTank(me, SPELL_BLACKENED, 1, RiftRadius);
                return;
            }

            for (Player* victim : GetFighters(me->GetMap(), player->GetPosition(), IsHeroic() ? 25.0f : 15.0f))
                StrikeSparing(me, victim, SPELL_DARKENED_DISCHARGE, 10);
        });
    }

    // An Inconceivable Horror is dead: what was in it lies on the ground until players have taken it upon themselves.
    void LeaveDischarge(Position const& place)
    {
        if (!IsFighting())
            return;

        if (Creature* mark = PlaceMark(me, place, 16s, SPELL_TAINTED_DISCHARGE))
            _pools.push_back({ mark->GetGUID(), place, DischargeCharges, 15 });
    }

protected:
    void CleanUp() override
    {
        // First the list: nobody wakes up any more.
        _copies.clear();
        for (MadPlayer const& mad : _mad)
            if (Player* player = ObjectAccessor::GetPlayer(*me, mad.Guid))
                Release(player);
        _mad.clear();
        _bonds.clear();
        _pools.clear();

        for (uint32 spellId : { SPELL_NIGHTMARE_TORMENT, SPELL_INSANITY_LEVEL_1, SPELL_INSANITY_LEVEL_2,
            SPELL_DESCENT_INTO_MADNESS, SPELL_MADNESS, SPELL_DREAM_SIMULACRUM, SPELL_HYPNOPHOBIA, SPELL_DARKENING_SOUL,
            SPELL_BLACKENING_SOUL, SPELL_BLACKENED, SPELL_BONDS_OF_TERROR, SPELL_TORMENTING_FIXATION,
            SPELL_NIGHTMARE_BLADES_MARK, SPELL_CORRUPTION_METEOR_MARK })
            RemoveAuraFromPlayers(me, spellId);

        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                LeaveOwnPhase(player);
    }

private:
    struct MadPlayer
    {
        ObjectGuid Guid;
        uint32 Time;
    };

    struct Bond
    {
        ObjectGuid First;
        ObjectGuid Second;
        uint32 Seconds;
    };

    struct Pool
    {
        ObjectGuid Mark;
        Position Place;
        uint8 Charges;
        uint8 Seconds;
    };

    void ShowOrHide()
    {
        bool const isHere = instance->GetData(DATA_SHADOWS_OF_THE_RIFT) == DONE;
        SetShown(me, isHere);
        me->SetReactState(isHere ? REACT_AGGRESSIVE : REACT_PASSIVE);
        me->SetImmuneToPC(!isHere);
    }

    void StartPhase()
    {
        if (!IsFighting())
            return;

        Talk(SAY_NEXT_PHASE);
        events.Reset();
        events.ScheduleEvent(EVENT_BLACKENING_SOUL, 7s);
        events.ScheduleEvent(EVENT_CORRUPTION_METEOR, 21s);
        events.ScheduleEvent(EVENT_NIGHTMARE_INFUSION, 32s);
        if (_phase == 2)
        {
            _energy = 15.0f;
            if (IsHeroic())
                events.ScheduleEvent(EVENT_BONDS_OF_TERROR, 12s);
        }
        else
        {
            _energy = 0.0f;
            events.ScheduleEvent(EVENT_NIGHTMARE_BLADES, 18s);
        }
        SetEnergy(me, int32(_energy));
    }

    void EverySecond()
    {
        ++_seconds;
        if (_energy < 100.0f)
        {
            _energy = std::min(100.0f, _energy + (_phase == 2 ? 2.5f : 5.0f));
            if (_energy >= 100.0f)
                events.ScheduleEvent(EVENT_FULL_ENERGY, 1ms);
            SetEnergy(me, int32(_energy));
        }

        bool const isCalmer = !IsHeroic() && _seconds % 6 == 0;
        for (Player* player : Fighters())
        {
            uint32 corruption = GetCorruption(player);
            if (isCalmer && corruption && corruption < Insanity3)
            {
                --corruption;
                SetCounter(player, SPELL_NIGHTMARE_TORMENT, corruption);
            }
            ShowInsanity(player, corruption);

            if (corruption >= Insanity2 && _seconds % 2 == 0)
                DropFire(player);
        }

        UpdateBonds();
        UpdatePools();
    }

    // The two worlds of the corrupted, and an icon that says so.
    void ShowInsanity(Player* player, uint32 corruption)
    {
        uint32 phase = PHASEMASK_NORMAL;
        if (corruption >= Insanity1)
            phase |= PhaseInsanity1;
        if (corruption >= Insanity2)
            phase |= PhaseInsanity2;

        if (player->GetPhaseMask() == phase)
            return;

        if (phase == PHASEMASK_NORMAL)
            LeaveOwnPhase(player);
        else
            EnterOwnPhase(player, phase);

        SetIcon(player, SPELL_INSANITY_LEVEL_1, corruption >= Insanity1 && corruption < Insanity2);
        SetIcon(player, SPELL_INSANITY_LEVEL_2, corruption >= Insanity2);
    }

    void SetIcon(Player* player, uint32 spellId, bool isOn)
    {
        if (isOn && !HasAuraFor(player, spellId))
            me->AddAura(SpellFor(me, spellId), player);
        else if (!isOn)
            RemoveAuraFor(player, spellId);
    }

    // A mark that only some can see.
    Creature* PlaceHiddenMark(Position const& place, Milliseconds time, uint32 look, uint32 phase)
    {
        Creature* mark = PlaceMark(me, place, time, 0);
        if (mark)
        {
            mark->SetPhaseMask(phase, true);
            if (look)
                ShowLook(mark, look);
        }

        return mark;
    }

    // One of the abominations strikes the ground 60 yards before it.
    void CrushShadows()
    {
        std::vector<Creature*> abominations;
        ForEachSummon(NPC_DREAD_ABOMINATION, [&abominations](Creature* abomination)
        {
            abominations.push_back(abomination);
        });
        if (abominations.empty())
            return;

        Creature* abomination = Acore::Containers::SelectRandomContainerElement(abominations);
        FaceNow(abomination, abomination->GetAngle(&_center));
        abomination->CastSpell(abomination, SPELL_CRUSHING_SHADOWS_CAST, true);
        Position place = PointFrom(abomination->GetPosition(), 60.0f, abomination->GetAngle(&_center));
        place.m_positionZ = _center.GetPositionZ();
        PlaceHiddenMark(place, 4500ms, VISUAL_DARK_ZONE, PhaseInsanity1);
        scheduler.Schedule(4s, [this, place](TaskContext /*context*/)
        {
            if (!IsFighting())
                return;

            if (Creature* mark = PlaceHiddenMark(place, 2s, 0, PhaseInsanity1))
                mark->CastSpell(mark, SPELL_CRUSHING_SHADOWS, true);
            for (Player* player : GetFighters(me->GetMap(), place, CrushingRadius))
                if (GetCorruption(player) >= Insanity1)
                    HitSparing(me, player, SPELL_CRUSHING_SHADOWS, 10,
                        1.0f - player->GetExactDist2d(&place) / CrushingRadius);
        });
    }

    void DropFire(Player* player)
    {
        Position const place = PointFrom(player->GetPosition(), frand(0.0f, 14.0f), RandomAngle());
        PlaceHiddenMark(place, 2s, VISUAL_DARK_ZONE, PhaseInsanity2);
        scheduler.Schedule(2s, [this, place](TaskContext /*context*/)
        {
            if (!IsFighting())
                return;

            if (Creature* mark = PlaceHiddenMark(place, 2s, 0, PhaseInsanity2))
                mark->CastSpell(mark, SPELL_UNFATHOMABLE_REALITY, true);
            for (Player* victim : GetFighters(me->GetMap(), place, 6.0f))
                if (GetCorruption(victim) >= Insanity2)
                {
                    HitSparing(me, victim, SPELL_UNFATHOMABLE_REALITY, 10);
                    Corrupt(victim, 5);
                }
        });
    }

    // ---- the dream

    void LetDream()
    {
        if (!IsFighting())
            return;

        std::vector<Player*> players = Fighters();
        std::size_t const half = std::max<std::size_t>(1, players.size() / 2);
        std::erase_if(players, [](Player* player)
        {
            return player->IsCharmed() || HasAuraFor(player, SPELL_HYPNOPHOBIA)
                || HasAuraFor(player, SPELL_DREAM_SIMULACRUM);
        });
        Acore::Containers::RandomResize(players, half);
        for (Player* player : players)
        {
            Creature* copy = SummonProp(NPC_SLEEPING_VERSION, player->GetPosition(), 15min);
            if (!copy)
                continue;

            player->CastSpell(copy, SPELL_DREAMING_APPEARANCE, true);
            copy->SetStandState(UNIT_STAND_STATE_SLEEP);
            _copies[player->GetGUID()] = copy->GetGUID();
            if (Aura* dream = player->AddAura(SPELL_DREAM_SIMULACRUM, player))
                dream->SetDuration(int32(DreamTime.count()));
        }
    }

    // ---- madness

    void DriveMad(Player* player)
    {
        // Somebody has to be left to fight them.
        if ((_mad.size() + 1) * 3 > Fighters().size() || player->IsCharmed())
        {
            SetCounter(player, SPELL_NIGHTMARE_TORMENT, AfterMadness);
            return;
        }

        for (uint32 spellId : { SPELL_DARKENING_SOUL, SPELL_BLACKENING_SOUL })
            RemoveAuraFor(player, spellId);
        LeaveOwnPhase(player);
        Aura* charm = me->AddAura(SPELL_STOCK_CHARM, player);
        if (!charm)
            return;

        charm->SetMaxDuration(int32(MadnessTime.count()));
        charm->SetDuration(int32(MadnessTime.count()));
        HoldAura(me, player, SPELL_MADNESS, MadnessTime);
        player->SetFullHealth();
        _mad.push_back({ player->GetGUID(), 0 });
    }

    void WatchTheMad()
    {
        std::vector<MadPlayer> const madPlayers = std::move(_mad);
        _mad.clear();
        for (MadPlayer mad : madPlayers)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, mad.Guid);
            if (!player)
                continue;

            mad.Time += 500;
            if (!player->IsAlive() || !player->HasAura(SPELL_STOCK_CHARM) || player->HealthBelowPct(21)
                || mad.Time > uint32(MadnessTime.count()))
            {
                Release(player);
                if (player->IsAlive())
                    SetCounter(player, SPELL_NIGHTMARE_TORMENT, AfterMadness);
            }
            else
                _mad.push_back(mad);
        }
    }

    static void Release(Player* player)
    {
        player->RemoveAurasDueToSpell(SPELL_STOCK_CHARM);
        RemoveAuraFor(player, SPELL_MADNESS);
    }

    // ---- full energy

    void UseEnergy()
    {
        _energy = 0.0f;
        SetEnergy(me, 0);
        switch (_phase)
        {
            case 1:
                ++_calls;
                if (_calls % 4)
                    Erupt();
                else
                    ManifestCorruption();
                break;
            case 2:
                CallNightmares();
                break;
            default:
                CallTentacles();
                break;
        }
    }

    // A terror under the feet of some of the raid.
    void Erupt()
    {
        DoCastSelf(SPELL_LURKING_ERUPTION_CAST, true);
        for (Player* player : PickVictims(me, RiftRadius, OnePer(me->GetMap(), 5, 2, 5)))
            After(player->GetPosition(), 1500ms, VISUAL_DARK_ZONE, [this](Position const& place)
            {
                if (Creature* mark = PlaceMark(me, place, 2s, 0))
                    mark->CastSpell(mark, SPELL_LURKING_ERUPTION, true);
                int32 const amount = HitValueOf(me, SPELL_LURKING_ERUPTION, EFFECT_1);
                for (Player* victim : GetFighters(me->GetMap(), place, 6.0f))
                    StrikeFor(me, victim, SPELL_LURKING_ERUPTION, SpareBot(victim, amount, 8));
                me->SummonCreature(NPC_LURKING_TERROR, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000);
            });
    }

    void ManifestCorruption()
    {
        Talk(EMOTE_MANIFEST_CORRUPTION);
        DoCastSelf(SPELL_MANIFEST_CORRUPTION, true);
        int32 const amount = HitValueOf(me, SPELL_MANIFEST_CORRUPTION, EFFECT_1);
        for (Player* player : Fighters())
            StrikeFor(me, player, SPELL_MANIFEST_CORRUPTION, SpareBot(player, amount, 14));
        SummonFighter(NPC_CORRUPTION_HORROR, PointFrom(_center, 18.0f, RandomAngle()));
    }

    void CallNightmares()
    {
        DoCastSelf(SPELL_CALL_OF_NIGHTMARES, true);
        float const start = RandomAngle();
        for (uint8 i = 0; i < HorrorsPerCall; ++i)
            me->SummonCreature(NPC_INCONCEIVABLE_HORROR, PointFrom(_center, 50.0f, start + i * float(M_PI) / 3.0f),
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000);
    }

    void CallTentacles()
    {
        DoCastSelf(SPELL_WRITHING_DEEP, true);
        for (uint8 i = 0; i < TentaclesPerCall; ++i)
        {
            Position place = PointFrom(me->GetPosition(), frand(15.0f, 25.0f), RandomAngle());
            if (place.GetExactDist2d(&_center) > 50.0f)
                place = PointFrom(_center, frand(5.0f, 30.0f), RandomAngle());
            place.m_positionZ = _center.GetPositionZ();
            me->SummonCreature(NPC_NIGHTMARE_TENTACLE, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3000);
        }
    }

    // ---- blades, meteor, bonds, pools

    // A wall of blades runs from one of two players through the other one and on to the edge.
    void CastBlades()
    {
        Talk(SAY_NIGHTMARE_BLADES);
        std::vector<Player*> const victims = PickVictims(me, RiftRadius, 2);
        if (victims.empty())
            return;

        for (Player* player : victims)
            me->CastSpell(player, SPELL_NIGHTMARE_BLADES_MARK, true);

        ObjectGuid const first = victims.front()->GetGUID();
        ObjectGuid const second = victims.size() > 1 ? victims.back()->GetGUID() : ObjectGuid::Empty;
        scheduler.Schedule(4s, [this, first, second](TaskContext /*context*/)
        {
            Player* from = ObjectAccessor::GetPlayer(*me, first);
            Player* to = ObjectAccessor::GetPlayer(*me, second);
            if (!IsFighting() || (!from && !to))
                return;

            Position const start = from ? from->GetPosition() : me->GetPosition();
            Position const goal = to ? to->GetPosition() : me->GetPosition();
            float const angle = start.GetAngle(&goal);
            RunBlades(PointFrom(start, -20.0f, angle), angle);
        });
    }

    void RunBlades(Position const& start, float angle)
    {
        auto hurt = std::make_shared<GuidSet>();
        scheduler.Schedule(100ms, [this, start, angle, hurt](TaskContext context)
        {
            if (!IsFighting())
                return;

            Position place = PointFrom(start, 8.0f * context.GetRepeatCounter(), angle);
            place.m_positionZ = _center.GetPositionZ();
            if (place.GetExactDist2d(&_center) < 75.0f)
            {
                if (Creature* mark = PlaceMark(me, place, 1500ms, 0))
                    mark->CastSpell(mark, SPELL_NIGHTMARE_BLADES, true);
                for (Player* player : GetFighters(me->GetMap(), place, 5.0f))
                    if (hurt->insert(player->GetGUID()).second)
                    {
                        HitSparing(me, player, SPELL_NIGHTMARE_BLADES, 10);
                        if (player->IsAlive() && !IsBot(player))
                            PushFrom(place, player, 5.0f, 10.0f);
                    }
            }

            if (context.GetRepeatCounter() < 18)
                context.Repeat(150ms);
        });
    }

    // Everybody near the marked player takes a part of it, also of the Corruption.
    void CastMeteor()
    {
        DoCastSelf(SPELL_CORRUPTION_METEOR_CAST, true);
        for (Player* player : PickVictims(me, RiftRadius, 1))
            MarkWith(player, SPELL_CORRUPTION_METEOR_MARK, 5s, 1s,
                [this](Player* target)
                {
                    PlaceMark(me, target->GetPosition(), 1s, VISUAL_DARK_ZONE);
                },
                [this](Player* target)
                {
                    Position const place = target->GetPosition();
                    if (Creature* mark = PlaceMark(me, place, 2s, 0))
                        mark->CastSpell(mark, SPELL_CORRUPTION_METEOR, true);

                    std::vector<Player*> const players = GetFighters(me->GetMap(), place, MeteorRadius);
                    if (players.empty())
                        return;

                    int32 const amount = HitValueOf(me, SPELL_CORRUPTION_METEOR) / int32(players.size());
                    for (Player* victim : players)
                    {
                        StrikeFor(me, victim, SPELL_CORRUPTION_METEOR, SpareBot(victim, amount, 35));
                        Corrupt(victim, std::max<uint32>(1, 40 / uint32(players.size())));
                    }
                });
    }

    // Heroic: two players hurt until they stand together.
    void BindTwo()
    {
        std::vector<Player*> const players = PickVictims(me, RiftRadius, 2, SPELL_BONDS_OF_TERROR);
        if (players.size() < 2)
            return;

        for (Player* player : players)
            me->AddAura(SpellFor(me, SPELL_BONDS_OF_TERROR), player);
        _bonds.push_back({ players[0]->GetGUID(), players[1]->GetGUID(), 0 });
    }

    void UpdateBonds()
    {
        std::erase_if(_bonds, [this](Bond& bond)
        {
            ++bond.Seconds;
            Player* first = ObjectAccessor::GetPlayer(*me, bond.First);
            Player* second = ObjectAccessor::GetPlayer(*me, bond.Second);
            bool const areBoth = first && second && first->IsAlive() && second->IsAlive();
            // A bot does not go to its partner: it is free after a while.
            if (areBoth && !first->IsWithinDist2d(second, 4.0f)
                && bond.Seconds < (IsBot(first) || IsBot(second) ? 8u : 60u))
                return false;

            for (Player* player : { first, second })
                if (player)
                    RemoveAuraFor(player, SPELL_BONDS_OF_TERROR);
            return true;
        });
    }

    // Whoever stands in a pool takes some of it away. What is left after 15 seconds becomes a horror again.
    void UpdatePools()
    {
        std::vector<Pool> const pools = std::move(_pools);
        _pools.clear();
        for (Pool pool : pools)
        {
            for (Player* player : GetFighters(me->GetMap(), pool.Place, DischargeRadius))
            {
                StrikeSparing(me, player, SPELL_TAINTED_DISCHARGE_HIT, 4);
                Corrupt(player, IsHeroic() ? 3 : 2);
                if (pool.Charges)
                    --pool.Charges;
            }

            --pool.Seconds;
            if (pool.Charges && pool.Seconds)
            {
                _pools.push_back(pool);
                continue;
            }

            if (Creature* mark = me->GetMap()->GetCreature(pool.Mark))
                mark->DespawnOrUnsummon();
            if (pool.Charges && !IsMostlyBots(me->GetMap()))
                me->SummonCreature(NPC_INCONCEIVABLE_HORROR, pool.Place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000);
        }
    }

    std::map<ObjectGuid, ObjectGuid> _copies;       // who dreams and the sleeper on the ground
    std::vector<MadPlayer> _mad;
    std::vector<Bond> _bonds;
    std::vector<Pool> _pools;
    float _energy = 30.0f;
    uint32 _seconds = 0;
    uint32 _calls = 1;
    uint8 _phase = 1;
    uint8 _dreams = 0;
    uint8 _blows = 0;
};

namespace
{
boss_xavius_dc* GetXaviusAI(Map* map)
{
    InstanceMap* instanceMap = map->ToInstanceMap();
    InstanceScript* instance = instanceMap ? instanceMap->GetInstanceScript() : nullptr;
    Creature* xavius = instance ? FindCreature(instance, DATA_XAVIUS) : nullptr;
    return xavius && xavius->IsAlive() && xavius->IsAIEnabled ? CAST_AI(boss_xavius_dc, xavius->AI()) : nullptr;
}

void CorruptPlayer(Unit* source, Unit* victim, uint32 amount)
{
    if (Player* player = victim->ToPlayer())
        if (boss_xavius_dc* xavius = GetXaviusAI(source->GetMap()))
            xavius->Corrupt(player, amount);
}
}

// The shadows that guard the Rift: three waves, then Xavius shows himself.
struct npc_en_rift_of_aln_dc : public ScriptedAI
{
    npc_en_rift_of_aln_dc(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()),
        _summons(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustSummoned(Creature* summon) override { _summons.Summon(summon); }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        _timer += diff;
        if (_timer < 1000)
            return;

        _timer = 0;
        if (_instance->GetData(DATA_SHADOWS_OF_THE_RIFT) == DONE)
            return;

        std::vector<Player*> const players = GetFighters(me->GetMap(), RiftCenter, RiftRadius);
        if (players.empty())
        {
            if (_wave || _waited)
                StartAnew();
            return;
        }

        // The raid comes in one by one.
        if (!_wave)
        {
            if (!_waited)
                CallShadows();
            ++_waited;
            if (_waited >= 25 || (_waited >= 10 && players.size() * 10 >= RaidSize(me->GetMap()) * 8))
                StartWave();
            return;
        }

        bool isAnybodyLeft = false;
        for (ObjectGuid const& guid : _summons)
            if (Creature* creature = me->GetMap()->GetCreature(guid))
                if (creature->IsAlive() && creature->GetEntry() != NPC_SKITTERING_SHADOWS)
                {
                    isAnybodyLeft = true;
                    if (!creature->GetVictim() && creature->IsAIEnabled)
                        creature->AI()->AttackStart(NearestTo(creature, players));
                }

        if (isAnybodyLeft || _comers)
            return;

        if (_wave < 3)
            StartWave();
        else
            Finish();
    }

private:
    static Player* NearestTo(Creature* creature, std::vector<Player*> const& players)
    {
        return *std::min_element(players.begin(), players.end(), [creature](Player* left, Player* right)
        {
            return creature->GetExactDist2d(left) < creature->GetExactDist2d(right);
        });
    }

    void StartAnew()
    {
        _scheduler.CancelAll();
        _summons.DespawnAll();
        _wave = 0;
        _waited = 0;
        _comers = 0;
    }

    // Small ones that flee as soon as the great ones come.
    void CallShadows()
    {
        for (uint8 i = 0; i < 12; ++i)
        {
            Position const place = PointFrom(RiftCenter, frand(25.0f, 40.0f), i * 0.5236f);
            if (Creature* shadow = me->SummonCreature(NPC_SKITTERING_SHADOWS, place, TEMPSUMMON_MANUAL_DESPAWN))
            {
                MakeProp(shadow);
                shadow->GetMotionMaster()->MoveRandom(5.0f);
            }
        }
    }

    void StartWave()
    {
        ++_wave;
        for (ObjectGuid const& guid : _summons)
            if (guid.GetEntry() == NPC_SKITTERING_SHADOWS)
                if (Creature* shadow = me->GetMap()->GetCreature(guid))
                {
                    SendTo(shadow, PointFrom(RiftCenter, 60.0f, RiftCenter.GetAngle(shadow)), 0, false);
                    shadow->DespawnOrUnsummon(3s);
                }

        switch (_wave)
        {
            case 1:
                Come(3s, { NPC_CREATURE_IN_THE_SHADOWS, NPC_CREATURE_IN_THE_SHADOWS, NPC_CREATURE_IN_THE_SHADOWS });
                break;
            case 2:
                Come(3s, { NPC_NIGHTMARE_AMALGAMATION, NPC_NIGHTMARE_AMALGAMATION, NPC_NIGHTMARE_AMALGAMATION });
                break;
            default:
                Come(3s, { NPC_NIGHTMARE_AMALGAMATION, NPC_NIGHTMARE_AMALGAMATION, NPC_CREATURE_IN_THE_SHADOWS });
                Come(10s, { NPC_SHADOW_POUNDER, NPC_SHADOW_POUNDER, NPC_SHADOW_POUNDER });
                break;
        }
        Come(8s, std::vector<uint32>(6, NPC_DARK_DEVOURER));
    }

    void Come(Milliseconds delay, std::vector<uint32> entries)
    {
        ++_comers;
        _scheduler.Schedule(delay, [this, entries = std::move(entries)](TaskContext /*context*/)
        {
            --_comers;
            float angle = RandomAngle();
            for (uint32 entry : entries)
            {
                angle += 2.0f * float(M_PI) / entries.size();
                me->SummonCreature(entry, PointFrom(RiftCenter, 30.0f, angle), TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                    8000);
            }
        });
    }

    void Finish()
    {
        _instance->SetData(DATA_SHADOWS_OF_THE_RIFT, DONE);
        if (Creature* xavius = FindCreature(_instance, DATA_XAVIUS))
            xavius->AI()->DoAction(ACTION_START);
    }

    InstanceScript* const _instance;
    SummonList _summons;
    TaskScheduler _scheduler;
    uint32 _timer = 0;
    uint32 _waited = 0;
    uint32 _comers = 0;
    uint8 _wave = 0;
};

// Creeps after one player and infects whoever it touches first.
struct npc_xavius_lurking_terror_dc : public NightmareAddAI
{
    npc_xavius_lurking_terror_dc(Creature* creature) : NightmareAddAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetSpeed(MOVE_RUN, 0.6f, true);
    }

    void AttackStart(Unit* /*who*/) override { }

    void JustDied(Unit* /*killer*/) override { SetQuarry(nullptr); }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 500 || !me->IsAlive())
            return;

        _age += _timer;
        _timer = 0;
        if (_age < 2000)
            return;

        Player* quarry = ObjectAccessor::GetPlayer(*me, _quarry);
        if (!quarry || !quarry->IsAlive() || quarry->IsCharmed())
        {
            std::vector<Player*> const players = PickVictims(me, 150.0f, 1);
            quarry = players.empty() ? nullptr : players.front();
            SetQuarry(quarry);
            if (!quarry)
                return;
        }

        if (_age < 3000)
            return;

        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 3.0f))
        {
            StrikeSparing(me, player, SPELL_TORMENTING_INFECTION, 12);
            CorruptPlayer(me, player, IsHeroic() ? 30 : 20);
            SetQuarry(nullptr);
            me->SetVisible(false);
            me->DespawnOrUnsummon(500ms);
            _age = 0;
            _timer = 0;
            return;
        }
    }

private:
    void SetQuarry(Player* player)
    {
        if (Player* old = ObjectAccessor::GetPlayer(*me, _quarry))
            RemoveAuraFor(old, SPELL_TORMENTING_FIXATION, me->GetGUID());

        _quarry = player ? player->GetGUID() : ObjectGuid::Empty;
        if (!player)
            return;

        me->AddAura(SpellFor(me, SPELL_TORMENTING_FIXATION), player);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveFollow(player, 0.1f, 0.0f);
    }

    ObjectGuid _quarry;
    uint32 _timer = 0;
    uint32 _age = 0;
};

struct npc_xavius_corruption_horror_dc : public NightmareAddAI
{
    npc_xavius_corruption_horror_dc(Creature* creature) : NightmareAddAI(creature)
    {
        MakeSteadfast(me);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (_isStarted)
            return;

        _isStarted = true;
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_SWIPE, 9s);
        events.ScheduleEvent(EVENT_NOVA, 14s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SpellFor(me, SPELL_CORRUPTING_NOVA))
            CorruptPlayer(me, target, 5);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SWIPE:
            {
                DoCastSelf(SPELL_TORMENTING_SWIPE, true);
                for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 15.0f))
                    if (IsInCone(me->GetPosition(), me->GetOrientation(), float(M_PI) / 3.0f, 15.0f,
                        player->GetPosition()))
                    {
                        StrikeSparing(me, player, SPELL_TORMENTING_SWIPE_HIT, player == me->GetVictim() ? 25 : 10);
                        CorruptPlayer(me, player, 10);
                    }
                events.ScheduleEvent(EVENT_SWIPE, 10s);
                break;
            }
            case EVENT_NOVA:
                DoCastSelf(SPELL_CORRUPTING_NOVA);
                events.ScheduleEvent(EVENT_NOVA, 20s);
                break;
            default:
                break;
        }
    }

private:
    bool _isStarted = false;
};

// Drifts to Xavius and feeds him. What it does to the raid there grows with their number: they have to die on the way.
struct npc_xavius_inconceivable_horror_dc : public NightmareAddAI
{
    npc_xavius_inconceivable_horror_dc(Creature* creature) : NightmareAddAI(creature)
    {
        MakeSteadfast(me);
        me->SetReactState(REACT_PASSIVE);
        me->SetSpeed(MOVE_RUN, 0.3f, true);
    }

    void AttackStart(Unit* /*who*/) override { }

    void JustDied(Unit* /*killer*/) override
    {
        if (boss_xavius_dc* xavius = GetXaviusAI(me->GetMap()))
            xavius->LeaveDischarge(me->GetPosition());
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 1000 || !me->IsAlive())
            return;

        _timer = 0;
        Creature* xavius = FindCreature(instance, DATA_XAVIUS);
        if (!xavius || !xavius->IsAlive())
            return;

        if (!me->IsWithinDist2d(xavius, 12.0f))
        {
            if (!me->HasUnitState(UNIT_STATE_CASTING))
                SendTo(me, xavius->GetPosition());
            return;
        }

        if (!me->HasUnitState(UNIT_STATE_CASTING))
        {
            me->GetMotionMaster()->Clear();
            me->StopMoving();
            me->SetFacingToObject(xavius);
            DoCast(xavius, SPELL_DARK_RUINATION);
            return;
        }

        if (!me->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
            return;

        for (Player* player : GetFighters(me->GetMap(), RiftCenter, RiftRadius))
        {
            StrikeSparing(me, player, SPELL_DARK_RUINATION_HIT, 1);
            CorruptPlayer(me, player, 1);
        }
    }

private:
    uint32 _timer = 0;
};

struct npc_xavius_nightmare_tentacle_dc : public NightmareAddAI
{
    npc_xavius_nightmare_tentacle_dc(Creature* creature) : NightmareAddAI(creature)
    {
        MakeSteadfast(me);
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
        _events.ScheduleEvent(EVENT_BOLT, 2s, 4s);
    }

    void AttackStart(Unit* /*who*/) override { }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SpellFor(me, SPELL_NIGHTMARE_BOLT))
            CorruptPlayer(me, target, IsHeroic() ? 5 : 3);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        if (!me->IsAlive() || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_events.ExecuteEvent() == EVENT_BOLT)
        {
            for (Player* player : PickVictims(me, 90.0f, 1))
                DoCast(player, SPELL_NIGHTMARE_BOLT);
            _events.ScheduleEvent(EVENT_BOLT, 3s, 5s);
        }
    }

private:
    EventMap _events;
};

// 206005 - Dream Simulacrum: death only ends the dream.
class spell_xavius_dream_simulacrum_dc : public AuraScript
{
    PrepareAuraScript(spell_xavius_dream_simulacrum_dc);

    void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
    {
        amount = -1;
    }

    void Absorb(AuraEffect* aurEff, DamageInfo& damageInfo, uint32& absorbAmount)
    {
        if (damageInfo.GetDamage() < GetTarget()->GetHealth())
        {
            absorbAmount = 0;
            return;
        }

        absorbAmount = damageInfo.GetDamage();
        aurEff->GetBase()->Remove();
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_DEATH || !GetTarget()->IsInWorld())
            return;

        if (boss_xavius_dc* xavius = GetXaviusAI(GetTarget()->GetMap()))
            xavius->WakeUp(GetTarget()->GetGUID());
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_xavius_dream_simulacrum_dc::CalculateAmount, EFFECT_0,
            SPELL_AURA_SCHOOL_ABSORB);
        OnEffectAbsorb += AuraEffectAbsorbFn(spell_xavius_dream_simulacrum_dc::Absorb, EFFECT_0);
        AfterEffectRemove += AuraEffectRemoveFn(spell_xavius_dream_simulacrum_dc::HandleRemove, EFFECT_0,
            SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL);
    }
};

// 206651 - Darkening Soul, 209158 - Blackening Soul: both turn on whoever takes them off.
class spell_xavius_soul_dc : public AuraScript
{
    PrepareAuraScript(spell_xavius_soul_dc);

    void HandleDispel(DispelInfo* dispelInfo)
    {
        dispelInfo->SetRemovedCharges(GetStackAmount());
        boss_xavius_dc* xavius = GetXaviusAI(GetUnitOwner()->GetMap());
        if (xavius)
            xavius->DischargeSoul(GetUnitOwner(), dispelInfo->GetDispeller(),
                GetId() == SpellFor(GetUnitOwner(), SPELL_BLACKENING_SOUL));
    }

    void Register() override
    {
        OnDispel += AuraDispelFn(spell_xavius_soul_dc::HandleDispel);
    }
};

void AddSC_dc_boss_xavius()
{
    RegisterNightmareCreatureAI(boss_xavius_dc);
    RegisterNightmareCreatureAI(npc_en_rift_of_aln_dc);
    RegisterNightmareCreatureAI(npc_xavius_lurking_terror_dc);
    RegisterNightmareCreatureAI(npc_xavius_corruption_horror_dc);
    RegisterNightmareCreatureAI(npc_xavius_inconceivable_horror_dc);
    RegisterNightmareCreatureAI(npc_xavius_nightmare_tentacle_dc);
    RegisterSpellScript(spell_xavius_dream_simulacrum_dc);
    RegisterSpellScript(spell_xavius_soul_dc);
}
