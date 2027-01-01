/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Ported from ArgusCore (Kalimdor/Firelands/boss_shannox.cpp, "not tested in game" says its author); second opinion on
// every step: the Legends-of-Azeroth family (same path). Timers: BigWigs_Cataclysm / DBM-Cataclysm. AC deltas:
//   * Shannox brings his dogs along; the dogs in the creature table of cata_world must not be imported.
//   * Without his spear he throws none and does not use Arcing Slash, as in Cata: that is why a raid lets Riplimb run
//     into a Crystal Prison. If the spear does not come back within a minute, he gets it anyway.
//   * Riplimb's way to the spear and back is looked at twice a second instead of once at the end of the movement.
//   * The spiral of Magma Rupture spreads over a second instead of 60 missiles in one moment.
//   * Face Rage: the AI starts the mauling where the leap ends; the amount that breaks it is a constant.
//   * Only Rageface cannot be taunted; Riplimb is held by a second tank.
//   * The Crystal Prison is a summon of Shannox, so it goes away with him.
//   * The emberstone parts of the legendary staff questline are left out.

#include "AchievementCriteriaScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "firelands.h"

namespace Firelands::Shannox
{
// Numbers to calibrate
uint32 constexpr FaceRageBreakHit10         = 15000;    // one hit of this size breaks Face Rage; Cata: 30000
uint32 constexpr FaceRageBreakHit25         = 22500;    // Cata: 45000
uint8 constexpr FrenziedDevotionBelowPct    = 30;       // normal modes: from here on his dogs go wild
float constexpr SeparationRange             = 80.0f;
float constexpr FaceRageRange               = 60.0f;
float constexpr TrapRadius                  = 2.0f;
float constexpr TrapRadiusDogs              = 3.0f;
int32 constexpr DoggedDeterminationStep     = 5;        // Riplimb runs faster and faster to the spear
int32 constexpr DoggedDeterminationMax      = 100;

uint32 constexpr SpiralMissiles             = 60;
uint32 constexpr SpiralMissilesAtOnce       = 5;
float constexpr SpiralFirstDistance         = 15.0f;
float constexpr SpiralDistanceStep          = 0.75f;
float constexpr SpiralAngleStep             = float(M_PI) / 10.0f;
Milliseconds constexpr SpiralPause          = 100ms;

Milliseconds constexpr SpearBackAtLatest    = 60s;
Milliseconds constexpr SpearLandsAtLatest   = 4s;
Milliseconds constexpr TrapArmsAfter        = 3s;
Milliseconds constexpr DogInPrison          = 10s;
Milliseconds constexpr RiplimbDownFor       = 30s;      // heroic
Milliseconds constexpr RageDuration         = 15s;

enum Spells
{
    // Shannox
    SPELL_ARCING_SLASH              = 99931,
    SPELL_JAGGED_TEAR               = 99937,
    SPELL_HURL_SPEAR_SUMMON         = 99978,
    SPELL_HURL_SPEAR                = 100002,
    SPELL_MAGMA_RUPTURE             = 99840,
    SPELL_MAGMA_RUPTURE_MISSILE     = 99841,
    SPELL_FRENZY                    = 100522,
    SPELL_THROW_IMMOLATION_TRAP     = 99839,
    SPELL_THROW_CRYSTAL_PRISON_TRAP = 99836,

    // Spear and traps
    SPELL_SPEAR_TARGET              = 99988,
    SPELL_SPEAR_VISUAL              = 100005,
    SPELL_MAGMA_FLARE               = 100495,
    SPELL_IMMOLATION_TRAP           = 99838,
    SPELL_CRYSTAL_PRISON            = 99837,

    // Riplimb
    SPELL_LIMB_RIP                  = 99832,
    SPELL_DOGGED_DETERMINATION      = 101111,
    SPELL_FETCH_SPEAR               = 100026,

    // Rageface
    SPELL_FACE_RAGE_LEAP            = 99945,
    SPELL_FACE_RAGE                 = 99947,
    SPELL_FACE_RAGE_SELF            = 100129,
    SPELL_RAGE                      = 100415,

    // Dogs
    SPELL_SEPARATION_ANXIETY        = 99835,
    SPELL_FEEDING_FRENZY            = 100655,
    SPELL_FRENZIED_DEVOTION         = 100064,
    SPELL_WARY                      = 100167
};

enum Events
{
    // Shannox
    EVENT_BERSERK                   = 1,
    EVENT_ARCING_SLASH              = 2,
    EVENT_IMMOLATION_TRAP           = 3,
    EVENT_CRYSTAL_PRISON_TRAP       = 4,
    EVENT_HURL_SPEAR                = 5,
    EVENT_SPEAR_LEAVES_HAND         = 6,
    EVENT_SPEAR_BACK                = 7,
    EVENT_MAGMA_RUPTURE             = 8,
    EVENT_SEPARATION_ANXIETY        = 9,    // the dogs as well
    EVENT_CHECK_AREA                = 10,

    // Riplimb
    EVENT_LIMB_RIP                  = 11,
    EVENT_RUN                       = 12,
    EVENT_RISE                      = 13,

    // Rageface
    EVENT_CHANGE_TARGET             = 14,
    EVENT_FACE_RAGE                 = 15,
    EVENT_LEAP_LANDED               = 16,

    // Crystal Prison
    EVENT_CHECK_PRISONER            = 17,
    EVENT_RELEASE_DOG               = 18
};

enum Texts
{
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    SAY_MAGMA_RUPTURE               = 2,
    SAY_FACE_RAGE                   = 3,
    SAY_RIPLIMB_DIES                = 4,
    SAY_RAGEFACE_DIES               = 5,
    SAY_DEATH                       = 6,
    SAY_HURL_SPEAR                  = 7,
    SAY_KILL                        = 8
};

enum Actions
{
    ACTION_RIPLIMB_DOWN             = 100,
    ACTION_RIPLIMB_RISES            = 101,
    ACTION_SPEAR_BACK               = 102,
    ACTION_FACE_RAGE                = 103
};

enum Misc
{
    GUID_SPEAR                      = 1,    // SetGUID: the spear sticks in the ground (Shannox) / fetch it (Riplimb)
    GUID_PRISONER                   = 2,
    DATA_BUCKET_LIST                = 5829
};

Position const RiplimbPosition  = { -153.604f, 198.994f, 46.174f, 3.68f };
Position const RagefacePosition = { -145.179f, 184.976f, 46.168f, 3.34f };

// Bucket List: Shannox has to be led through all of them before he dies
uint32 const BucketListAreas[] =
{
    AREA_BETHTILACS_LAIR, AREA_PATH_OF_CORRUPTION, AREA_SHATTERSTONE, AREA_RIDGE_OF_ANCIENT_FLAME, AREA_FLAMEBREACH
};

bool IsDog(Unit const* unit)
{
    return unit->GetEntry() == NPC_RIPLIMB || unit->GetEntry() == NPC_RAGEFACE;
}

// 53691 - Shannox
struct boss_shannox : public FirelandsBossAI
{
    boss_shannox(Creature* creature) : FirelandsBossAI(creature, DATA_SHANNOX)
    {
        me->setActive(true);
        // The scheduler of BossAI stands still during a cast, but the spiral of the spear goes on
        scheduler.ClearValidator();
    }

    void Reset() override
    {
        _Reset();
        _visitedAreas = 0;
        _hasSpear = true;
        _riplimbDown = false;
        SetEquipmentSlots(true);

        // On an evade the parent sends these two away again, together with himself
        me->SummonCreature(NPC_RIPLIMB, RiplimbPosition);
        me->SummonCreature(NPC_RAGEFACE, RagefacePosition);

        me->m_Events.AddEventAtOffset([this]
        {
            if (me->IsAlive() && !me->IsInCombat())
                Talk(SAY_INTRO);
        }, 2s);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        PullDogs();

        events.ScheduleEvent(EVENT_BERSERK, 10min);
        events.ScheduleEvent(EVENT_CRYSTAL_PRISON_TRAP, 8400ms);
        events.ScheduleEvent(EVENT_ARCING_SLASH, 10s, 12s);
        events.ScheduleEvent(EVENT_IMMOLATION_TRAP, 10s, 20s);
        events.ScheduleEvent(EVENT_HURL_SPEAR, 20s, 23s);
        events.ScheduleEvent(EVENT_SEPARATION_ANXIETY, 2s);
        events.ScheduleEvent(EVENT_CHECK_AREA, 1s);

        if (!IsHeroic())
            ScheduleHealthCheckEvent(FrenziedDevotionBelowPct, [this]
            {
                for (uint32 const dogId : { DATA_RIPLIMB, DATA_RAGEFACE })
                    if (Creature* dog = GetLivingDog(dogId))
                        dog->CastSpell(dog, SPELL_FRENZIED_DEVOTION, true);
            });
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        FirelandsBossAI::EnterEvadeMode(why);
        if (me->IsAlive())
            RemoveAurasFromPlayers();
    }

    void JustDied(Unit* killer) override
    {
        FirelandsBossAI::JustDied(killer);
        Talk(SAY_DEATH);
        RemoveAurasFromPlayers();
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer() && roll_chance_i(25))
            Talk(SAY_KILL);
    }

    void JustSummoned(Creature* summon) override
    {
        switch (summon->GetEntry())
        {
            case NPC_RIPLIMB:
            case NPC_RAGEFACE:
                FirelandsBossAI::JustSummoned(summon);
                break;
            case NPC_SPEAR_OF_SHANNOX:
                summons.Summon(summon);
                _hasSpear = false;
                events.ScheduleEvent(EVENT_SPEAR_LEAVES_HAND, 2s);
                events.RescheduleEvent(EVENT_SPEAR_BACK, SpearBackAtLatest);
                DoCast(summon, SPELL_HURL_SPEAR);
                break;
            default:
                // Traps and prisons do not fight
                summons.Summon(summon);
                break;
        }
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (!me->IsAlive() || !me->IsInCombat())
            return;

        switch (summon->GetEntry())
        {
            case NPC_RIPLIMB:
                RiplimbDown();
                break;
            case NPC_RAGEFACE:
                Talk(SAY_RAGEFACE_DIES);
                break;
            default:
                return;
        }

        if (!IsHeroic())
            DoCastSelf(SPELL_FRENZY, true);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        FirelandsBossAI::OnSpellCast(spellInfo);
        if (spellInfo->Id == SPELL_MAGMA_RUPTURE)
            StartSpiral(me->GetPosition());
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_RIPLIMB_DOWN:
                RiplimbDown();
                break;
            case ACTION_RIPLIMB_RISES:
                _riplimbDown = false;
                events.CancelEvent(EVENT_MAGMA_RUPTURE);
                events.RescheduleEvent(EVENT_HURL_SPEAR, 5s, 10s);
                break;
            case ACTION_SPEAR_BACK:
                TakeSpear();
                break;
            case ACTION_FACE_RAGE:
                Talk(SAY_FACE_RAGE);
                break;
            default:
                break;
        }
    }

    // The spear has come down: fire all around it, and Riplimb goes to get it
    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        Creature* spear = id == GUID_SPEAR ? me->GetMap()->GetCreature(guid) : nullptr;
        if (!spear || !me->IsInCombat())
            return;

        StartSpiral(spear->GetPosition());

        Creature* riplimb = _riplimbDown ? nullptr : GetLivingDog(DATA_RIPLIMB);
        if (riplimb)
            riplimb->AI()->SetGUID(guid, GUID_SPEAR);
        else
            TakeSpear();
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_BUCKET_LIST && _visitedAreas == (1u << std::size(BucketListAreas)) - 1 ? 1 : 0;
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BERSERK:
                DoCastSelf(SPELL_BERSERK, true);
                break;
            case EVENT_ARCING_SLASH:
                if (!_hasSpear)
                {
                    events.ScheduleEvent(EVENT_ARCING_SLASH, 1s);
                    break;
                }
                DoCastVictim(SPELL_ARCING_SLASH);
                events.ScheduleEvent(EVENT_ARCING_SLASH, 18s, 22s);
                break;
            case EVENT_IMMOLATION_TRAP:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                    DoCast(target, SPELL_THROW_IMMOLATION_TRAP);
                events.ScheduleEvent(EVENT_IMMOLATION_TRAP, 23s, 30s);
                break;
            case EVENT_CRYSTAL_PRISON_TRAP:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true, false))
                    DoCast(target, SPELL_THROW_CRYSTAL_PRISON_TRAP);
                events.ScheduleEvent(EVENT_CRYSTAL_PRISON_TRAP, 25500ms);
                break;
            case EVENT_HURL_SPEAR:
            {
                Creature* riplimb = _riplimbDown ? nullptr : GetLivingDog(DATA_RIPLIMB);
                if (!riplimb)
                    break;

                if (!_hasSpear)
                {
                    events.ScheduleEvent(EVENT_HURL_SPEAR, 2s);
                    break;
                }
                Talk(SAY_HURL_SPEAR);
                DoCast(riplimb, SPELL_HURL_SPEAR_SUMMON, true);
                events.ScheduleEvent(EVENT_HURL_SPEAR, 41s, 42s);
                break;
            }
            case EVENT_SPEAR_LEAVES_HAND:
                if (!_hasSpear)
                    SetEquipmentSlots(false, EQUIP_UNEQUIP);
                break;
            case EVENT_SPEAR_BACK:
                TakeSpear();
                break;
            case EVENT_MAGMA_RUPTURE:
                Talk(SAY_MAGMA_RUPTURE);
                DoCastSelf(SPELL_MAGMA_RUPTURE);
                events.ScheduleEvent(EVENT_MAGMA_RUPTURE, 15s);
                break;
            case EVENT_SEPARATION_ANXIETY:
                for (uint32 const dogId : { DATA_RIPLIMB, DATA_RAGEFACE })
                    if (Creature* dog = GetLivingDog(dogId))
                        if (!me->IsWithinDist(dog, SeparationRange))
                        {
                            DoCastSelf(SPELL_SEPARATION_ANXIETY, true);
                            break;
                        }
                events.ScheduleEvent(EVENT_SEPARATION_ANXIETY, 2s);
                break;
            case EVENT_CHECK_AREA:
                for (std::size_t i = 0; i < std::size(BucketListAreas); ++i)
                    if (me->GetAreaId() == BucketListAreas[i])
                        _visitedAreas |= 1u << i;
                events.ScheduleEvent(EVENT_CHECK_AREA, 1s);
                break;
            default:
                break;
        }
    }

private:
    Creature* GetLivingDog(uint32 dogId) const
    {
        Creature* dog = instance->GetCreature(dogId);
        return dog && dog->IsAlive() && dog->IsAIEnabled ? dog : nullptr;
    }

    void PullDogs()
    {
        for (uint32 const dogId : { DATA_RIPLIMB, DATA_RAGEFACE })
            if (Creature* dog = GetLivingDog(dogId))
                DoZoneInCombat(dog);
    }

    void TakeSpear()
    {
        _hasSpear = true;
        events.CancelEvent(EVENT_SPEAR_LEAVES_HAND);
        events.CancelEvent(EVENT_SPEAR_BACK);
        summons.DespawnEntry(NPC_SPEAR_OF_SHANNOX);
        SetEquipmentSlots(true);
    }

    // Nobody left to fetch the spear: he uses it himself
    void RiplimbDown()
    {
        _riplimbDown = true;
        Talk(SAY_RIPLIMB_DIES);
        TakeSpear();
        events.CancelEvent(EVENT_HURL_SPEAR);
        events.RescheduleEvent(EVENT_MAGMA_RUPTURE, 10s);
    }

    // Three turns outwards
    void StartSpiral(Position const& center)
    {
        scheduler.Schedule(1ms, [this, center](TaskContext context)
        {
            uint32 const first = context.GetRepeatCounter() * SpiralMissilesAtOnce;
            for (uint32 i = first; i < std::min(first + SpiralMissilesAtOnce, SpiralMissiles); ++i)
            {
                float const distance = SpiralFirstDistance + i * SpiralDistanceStep;
                float const angle = center.GetOrientation() + i * SpiralAngleStep;
                float const x = center.GetPositionX() + distance * std::cos(angle);
                float const y = center.GetPositionY() + distance * std::sin(angle);
                float const z = me->GetMapHeight(x, y, center.GetPositionZ() + 10.0f);
                if (z > INVALID_HEIGHT)
                    me->CastSpell(x, y, z, SPELL_MAGMA_RUPTURE_MISSILE, true);
            }

            if (first + SpiralMissilesAtOnce < SpiralMissiles)
                context.Repeat(SpiralPause);
        });
    }

    void RemoveAurasFromPlayers()
    {
        for (uint32 const spellId : { SPELL_CRYSTAL_PRISON, SPELL_JAGGED_TEAR, SPELL_IMMOLATION_TRAP, SPELL_FACE_RAGE,
            SPELL_RAGE })
            instance->DoRemoveAurasDueToSpellOnPlayers(GetDifficultySpell(spellId, me));
    }

    uint32 _visitedAreas = 0;
    bool _hasSpear = true;
    bool _riplimbDown = false;
};

struct ShannoxDogAI : public ScriptedAI
{
    ShannoxDogAI(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
        me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_GRIP, true);
        me->setActive(true);
    }

    void Reset() override
    {
        events.Reset();
        if (IsHeroic())
            DoCastSelf(SPELL_FEEDING_FRENZY, true);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_SEPARATION_ANXIETY, 3s);

        // All three come together
        Creature* shannox = GetShannox();
        if (shannox && !shannox->IsInCombat())
            shannox->AI()->DoZoneInCombat();
    }

    // They come and go with their master
    void EnterEvadeMode(EvadeReason why) override
    {
        Creature* shannox = GetShannox();
        if (shannox && shannox->IsInCombat())
            DoZoneInCombat();
        else
            ScriptedAI::EnterEvadeMode(why);
    }

protected:
    Creature* GetShannox() const
    {
        Creature* shannox = _instance ? _instance->GetCreature(DATA_SHANNOX) : nullptr;
        return shannox && shannox->IsAlive() && shannox->IsAIEnabled && !shannox->IsInEvadeMode() ? shannox : nullptr;
    }

    void CheckSeparation()
    {
        Creature* shannox = GetShannox();
        if (!shannox || !me->IsWithinDist(shannox, SeparationRange))
            DoCastSelf(SPELL_SEPARATION_ANXIETY, true);
        events.ScheduleEvent(EVENT_SEPARATION_ANXIETY, 2s);
    }

    InstanceScript* _instance;
};

// 53694 - Riplimb
struct npc_shannox_riplimb : public ShannoxDogAI
{
    npc_shannox_riplimb(Creature* creature) : ShannoxDogAI(creature) { }

    enum class State : uint8
    {
        Fighting,
        ToSpear,
        ToShannox,
        Down            // heroic: he only seems to be dead
    };

    void JustEngagedWith(Unit* who) override
    {
        ShannoxDogAI::JustEngagedWith(who);
        events.ScheduleEvent(EVENT_LIMB_RIP, 6s);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        ShannoxDogAI::DamageTaken(attacker, damage, type, school);

        // Heroic: he does not die as long as Shannox lives
        if (!IsHeroic() || damage < me->GetHealth() || !GetShannox())
            return;

        damage = 0;
        if (_state != State::Down)
            GoDown();
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != GUID_SPEAR || _state != State::Fighting)
            return;

        // He runs to the spear and takes no notice of anybody
        _state = State::ToSpear;
        _spearGUID = guid;
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->RemoveMovementImpairingAuras(true);
        DoCastSelf(SPELL_DOGGED_DETERMINATION, true);
        events.CancelEvent(EVENT_LIMB_RIP);
        events.RescheduleEvent(EVENT_RUN, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (_state == State::Down)
        {
            if (events.ExecuteEvent() == EVENT_RISE)
                Rise();
            return;
        }

        if (!UpdateVictim() || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SEPARATION_ANXIETY:
                    CheckSeparation();
                    break;
                case EVENT_LIMB_RIP:
                    DoCastVictim(SPELL_LIMB_RIP);
                    events.ScheduleEvent(EVENT_LIMB_RIP, 20s, 22s);
                    break;
                case EVENT_RUN:
                    Run();
                    break;
                default:
                    break;
            }
        }

        if (_state == State::Fighting)
            DoMeleeAttackIfReady();
    }

private:
    void Run()
    {
        if (_state == State::ToSpear)
        {
            Creature* spear = me->GetMap()->GetCreature(_spearGUID);
            if (!spear)
            {
                // Shannox has it again
                ReturnToFight();
                return;
            }

            if (me->IsWithinDist(spear, 3.0f))
            {
                _state = State::ToShannox;
                spear->DespawnOrUnsummon();
                DoCastSelf(SPELL_FETCH_SPEAR, true);
                if (Creature* shannox = GetShannox())
                    me->GetMotionMaster()->MoveFollow(shannox, 1.0f, 0.0f);
            }
            else if (!me->isMoving() && !me->HasUnitState(UNIT_STATE_NOT_MOVE))
                me->GetMotionMaster()->MovePoint(0, spear->GetPosition());
        }
        else
        {
            Creature* shannox = GetShannox();
            if (!shannox || me->IsWithinDist(shannox, 4.0f))
            {
                if (shannox)
                    shannox->AI()->DoAction(ACTION_SPEAR_BACK);
                ReturnToFight();
                return;
            }
        }

        events.ScheduleEvent(EVENT_RUN, 500ms);
    }

    void ReturnToFight()
    {
        _state = State::Fighting;
        me->RemoveAurasDueToSpell(SPELL_DOGGED_DETERMINATION);
        me->RemoveAurasDueToSpell(SPELL_FETCH_SPEAR);
        me->GetMotionMaster()->Clear();
        me->SetReactState(REACT_AGGRESSIVE);
        events.RescheduleEvent(EVENT_LIMB_RIP, 5s);
    }

    void GoDown()
    {
        _state = State::Down;
        events.Reset();
        events.ScheduleEvent(EVENT_RISE, RiplimbDownFor);
        me->InterruptNonMeleeSpells(true);
        me->RemoveAllAuras();
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->SetStandState(UNIT_STAND_STATE_DEAD);
        me->SetHealth(1);
        if (Creature* shannox = GetShannox())
            shannox->AI()->DoAction(ACTION_RIPLIMB_DOWN);
    }

    void Rise()
    {
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->SetFullHealth();
        DoCastSelf(SPELL_FEEDING_FRENZY, true);
        ReturnToFight();
        events.ScheduleEvent(EVENT_SEPARATION_ANXIETY, 3s);
        DoZoneInCombat();
        if (Creature* shannox = GetShannox())
            shannox->AI()->DoAction(ACTION_RIPLIMB_RISES);
    }

    ObjectGuid _spearGUID;
    State _state = State::Fighting;
};

// 53695 - Rageface
struct npc_shannox_rageface : public ShannoxDogAI
{
    npc_shannox_rageface(Creature* creature) : ShannoxDogAI(creature)
    {
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
    }

    void JustEngagedWith(Unit* who) override
    {
        ShannoxDogAI::JustEngagedWith(who);
        events.ScheduleEvent(EVENT_CHANGE_TARGET, 5s);
        events.ScheduleEvent(EVENT_FACE_RAGE, 15s);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        ShannoxDogAI::DamageTaken(attacker, damage, type, school);

        if (!_mauling || !attacker || damage < (Is25ManRaid() ? FaceRageBreakHit25 : FaceRageBreakHit10))
            return;

        // One hard hit, and he goes after the one who has dealt it
        StopMauling();
        if (Player* player = attacker->GetCharmerOrOwnerPlayerOrPlayerItself())
        {
            DoCast(player, SPELL_RAGE, true);
            FixOn(player);
            events.RescheduleEvent(EVENT_CHANGE_TARGET, RageDuration);
        }
    }

    void MovementInform(uint32 type, uint32 /*id*/) override
    {
        if (type == EFFECT_MOTION_TYPE && _leaping)
            events.RescheduleEvent(EVENT_LEAP_LANDED, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        // The mauling ends with the victim, with a Crystal Prison and after 30 s
        if (_mauling && !me->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
            StopMauling();

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            ExecuteDogEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (!_leaping)
            DoMeleeAttackIfReady();
    }

private:
    void ExecuteDogEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_SEPARATION_ANXIETY:
                CheckSeparation();
                break;
            case EVENT_CHANGE_TARGET:
                if (!_leaping)
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, FaceRageRange, true, false))
                        FixOn(target);
                events.ScheduleEvent(EVENT_CHANGE_TARGET, 7s);
                break;
            case EVENT_FACE_RAGE:
            {
                Unit* target = SelectTarget(SelectTargetMethod::Random, 0, FaceRageRange, true);
                if (!target)
                {
                    events.ScheduleEvent(EVENT_FACE_RAGE, 2s);
                    break;
                }

                if (Creature* shannox = GetShannox())
                    shannox->AI()->DoAction(ACTION_FACE_RAGE);
                _leaping = true;
                FixOn(target);
                events.ScheduleEvent(EVENT_LEAP_LANDED, 3s);
                events.ScheduleEvent(EVENT_FACE_RAGE, 27s, 30s);
                DoCast(target, SPELL_FACE_RAGE_LEAP, true);
                break;
            }
            case EVENT_LEAP_LANDED:
            {
                if (!_leaping)
                    break;

                _leaping = false;
                Unit* victim = me->GetVictim();
                if (!victim || !victim->IsPlayer())
                    break;

                DoCast(victim, SPELL_FACE_RAGE);
                if (!me->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
                    break;

                _mauling = true;
                if (!HasDifficultyAura(me, SPELL_FACE_RAGE_SELF))
                    DoCastSelf(SPELL_FACE_RAGE_SELF, true);
                break;
            }
            default:
                break;
        }
    }

    void StopMauling()
    {
        _mauling = false;
        me->InterruptSpell(CURRENT_CHANNELED_SPELL, false);
        RemoveDifficultyAura(me, SPELL_FACE_RAGE_SELF);
        // The time runs from the end of the mauling on, not from its start
        events.RescheduleEvent(EVENT_FACE_RAGE, 27s, 30s);
    }

    void FixOn(Unit* target)
    {
        DoResetThreatList();
        DoAddThreat(target, 10000000.0f);
        AttackStart(target);
    }

    bool _leaping = false;
    bool _mauling = false;
};

// Spear, traps and prison: nobody has to fight them to get out of combat
struct ShannoxHelperAI : public ScriptedAI
{
    ShannoxHelperAI(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetIsCombatDisallowed(true);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

protected:
    InstanceScript* _instance;
};

// 53752 - Spear of Shannox
struct npc_shannox_spear : public ShannoxHelperAI
{
    npc_shannox_spear(Creature* creature) : ShannoxHelperAI(creature)
    {
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_SPEAR_TARGET, true);
        // If the throw does not reach it (interrupted, out of sight)
        scheduler.Schedule(SpearLandsAtLatest, [this](TaskContext /*context*/) { Land(); });
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_HURL_SPEAR)
            Land();
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void Land()
    {
        if (_landed)
            return;

        _landed = true;
        me->RemoveAurasDueToSpell(SPELL_SPEAR_TARGET);
        DoCastSelf(SPELL_MAGMA_FLARE, true);
        DoCastSelf(SPELL_SPEAR_VISUAL, true);

        Creature* shannox = _instance ? _instance->GetCreature(DATA_SHANNOX) : nullptr;
        if (shannox && shannox->IsAlive() && shannox->IsAIEnabled)
            shannox->AI()->SetGUID(me->GetGUID(), GUID_SPEAR);
        else
            me->DespawnOrUnsummon();
    }

    bool _landed = false;
};

// 53724 - Immolation Trap, 53713 - Crystal Prison Trap: for the first player or dog who steps on it. A dog that has
// been in a trap a short time ago is wary.
struct npc_shannox_trap : public ShannoxHelperAI
{
    npc_shannox_trap(Creature* creature) : ShannoxHelperAI(creature)
    {
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        scheduler.Schedule(TrapArmsAfter, [this](TaskContext context)
        {
            Unit* victim = FindVictim();
            if (!victim)
            {
                context.Repeat(250ms);
                return;
            }

            victim->CastSpell(victim, me->GetEntry() == NPC_CRYSTAL_PRISON_TRAP ? SPELL_CRYSTAL_PRISON :
                SPELL_IMMOLATION_TRAP, true);
            me->DespawnOrUnsummon(500ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    Unit* FindVictim() const
    {
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsAlive() && !player->IsGameMaster() && me->GetExactDist(player) < TrapRadius)
                    return player;

        for (uint32 const dogId : { DATA_RIPLIMB, DATA_RAGEFACE })
            if (Creature* dog = _instance ? _instance->GetCreature(dogId) : nullptr)
                if (dog->IsAlive() && !dog->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE) &&
                    !HasDifficultyAura(dog, SPELL_WARY) && me->GetExactDist(dog) < TrapRadiusDogs)
                    return dog;

        return nullptr;
    }
};

// 53819 - Crystal Prison: players are freed by breaking it, dogs also after a while
struct npc_shannox_crystal_prison : public ShannoxHelperAI
{
    npc_shannox_crystal_prison(Creature* creature) : ShannoxHelperAI(creature) { }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != GUID_PRISONER)
            return;

        _prisonerGUID = guid;
        events.ScheduleEvent(EVENT_CHECK_PRISONER, 1s);
        if (!guid.IsPlayer())
            events.ScheduleEvent(EVENT_RELEASE_DOG, DogInPrison);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Release();
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        switch (events.ExecuteEvent())
        {
            case EVENT_CHECK_PRISONER:
            {
                Unit* prisoner = ObjectAccessor::GetUnit(*me, _prisonerGUID);
                if (prisoner && prisoner->IsAlive() && prisoner->HasAura(SPELL_CRYSTAL_PRISON))
                    events.ScheduleEvent(EVENT_CHECK_PRISONER, 500ms);
                else
                    Release();
                break;
            }
            case EVENT_RELEASE_DOG:
                Release();
                break;
            default:
                break;
        }
    }

private:
    void Release()
    {
        events.Reset();
        if (Unit* prisoner = ObjectAccessor::GetUnit(*me, _prisonerGUID))
            prisoner->RemoveAurasDueToSpell(SPELL_CRYSTAL_PRISON);
        me->DespawnOrUnsummon(500ms);
    }

    ObjectGuid _prisonerGUID;
};

// 99837 - Crystal Prison Trap Effect
class spell_shannox_crystal_prison : public AuraScript
{
    PrepareAuraScript(spell_shannox_crystal_prison);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARY });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        InstanceScript* instance = target->GetInstanceScript();
        Creature* shannox = instance ? instance->GetCreature(DATA_SHANNOX) : nullptr;
        Creature* prison = shannox ? shannox->SummonCreature(NPC_CRYSTAL_PRISON, target->GetPosition()) : nullptr;
        if (prison && prison->IsAIEnabled)
            prison->AI()->SetGUID(target->GetGUID(), GUID_PRISONER);
        else
            // Without the prison nobody could free the target
            SetDuration(static_cast<int32>(DogInPrison.count()));
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (IsDog(GetTarget()) && GetTarget()->IsAlive())
            GetTarget()->CastSpell(GetTarget(), SPELL_WARY, true);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_shannox_crystal_prison::HandleApply, EFFECT_0, SPELL_AURA_MOD_STUN,
            AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_shannox_crystal_prison::HandleRemove, EFFECT_0,
            SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
    }
};

// 99838, 101208, 101209, 101210 - Immolation Trap
class spell_shannox_immolation_trap : public SpellScript
{
    PrepareSpellScript(spell_shannox_immolation_trap);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARY });
    }

    void HandleHit()
    {
        if (IsDog(GetHitUnit()) && GetHitUnit()->IsAlive())
            GetHitUnit()->CastSpell(GetHitUnit(), SPELL_WARY, true);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_shannox_immolation_trap::HandleHit);
    }
};

// 101111 - Dogged Determination
class spell_shannox_dogged_determination : public AuraScript
{
    PrepareAuraScript(spell_shannox_dogged_determination);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        if (AuraEffect* speed = GetEffect(EFFECT_0))
            if (speed->GetAmount() < DoggedDeterminationMax)
                speed->ChangeAmount(std::min(speed->GetAmount() + DoggedDeterminationStep, DoggedDeterminationMax));
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_shannox_dogged_determination::HandlePeriodic, EFFECT_1,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

class achievement_bucket_list : public AchievementCriteriaScript
{
public:
    achievement_bucket_list() : AchievementCriteriaScript("achievement_bucket_list") { }

    bool OnCheck(Player* /*source*/, Unit* target, uint32 /*criteriaId*/) override
    {
        Creature* shannox = target ? target->ToCreature() : nullptr;
        return shannox && shannox->IsAIEnabled && shannox->AI()->GetData(DATA_BUCKET_LIST) != 0;
    }
};
}

void AddSC_boss_shannox()
{
    using namespace Firelands;
    using namespace Firelands::Shannox;
    RegisterFirelandsCreatureAI(boss_shannox);
    RegisterFirelandsCreatureAI(npc_shannox_riplimb);
    RegisterFirelandsCreatureAI(npc_shannox_rageface);
    RegisterFirelandsCreatureAI(npc_shannox_spear);
    RegisterFirelandsCreatureAI(npc_shannox_trap);
    RegisterFirelandsCreatureAI(npc_shannox_crystal_prison);

    RegisterSpellScript(spell_shannox_crystal_prison);
    RegisterSpellScript(spell_shannox_immolation_trap);
    RegisterSpellScript(spell_shannox_dogged_determination);

    new achievement_bucket_list();
}
