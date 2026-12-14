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

// DarkChaos downport of Cho'gall (The Bastion of Twilight), from CataTC 4.3.4.
// AC deltas vs the source:
//   * Corruption: 3.3.5 has no alternate power (Cata aura 346 / POWER_ALTERNATE_POWER), so Corrupted Blood (93104 ->
//     93103, the alt power enabler) is not cast. A player's Corruption is the stack count of 93187 (Corrupted Blood,
//     +2 % damage taken from Corruption of the Old God per stack; StackAmount patched to 100 in 01_).
//     Crossing 25 / 50 / 75 / 100 casts Accelerated / Sickness / Malformation / Absolute. The sources are the
//     CataTC script effects.
//     The Corruption: Sickness whisper (Cata broadcast text 52818) is dropped.
//   * Malformation: 82125 sets Cata vehicle 1004 on the player (no such 3.3.5 vehicle; 01_ turns the effect into a
//     dummy). The aura script summons the Malformation, which follows the player and shoots Shadow Bolt at the others.
//   * Flame's / Shadow's Orders: Cho'gall has no vehicle kit (Cata VehicleId 961). The portal's elemental walks to
//     Cho'gall and after 10.5 s Cho'gall gains Flaming Destruction / Empowered Shadows (AddAura, difficulty id).
//     Heroic: the elementals are selectable and the buff takes their remaining Fire / Shadow Power as its stack
//     count, which the heroic aura scripts turn into +10 % / +5 % per stack (as CataTC).
//   * Corrupting Adherents are summoned directly at the 82712 / 82713 spell_target_position points.
//   * Fester Blood: the live Adherents fester (82337 -> 4 Blood of the Old God each, summoned by Cho'gall so they leave
//     with the encounter); a dead Adherent cannot run the Festering Blood periodic (82914 lacks
//     SPELL_ATTR0_ALLOW_CAST_WHILE_DEAD), so a stalker on its corpse carries it until phase 2.
//   * Consume Blood of the Old God: Cho'gall gets Corruption of the Old God + Corrupted Cho'gall directly 5.1 s after
//     the cast (CataTC: per Adherent through 82659, plus the same fallback).
//   * Darkened Creations: Cho'gall summons 4 / 10 Creations within 20 yd, each beaming one random player
//     (CataTC: force cast 82433 from the players).
//   * Spiked Tentacles (heroic): Cho'gall summons the 50265 trigger under a random player; its addon aura 93318 makes
//     the tentacle emerge (CataTC: force cast 93316).
//   * Heroic death: on both heroic difficulties (no full-heroic-run check). He walks to the platform edge, dies there,
//     the trap door (205898) opens and the corpse drops to the lower floor.
//   * The Abyss Will Gaze Back Into You achievement world state is dropped (no Cata achievements).
//   * TC Register() syntax -> AC "+= ...Fn(...)" hook macros; Trinity:: -> Acore::.

#include "Containers.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "bastion_of_twilight.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <list>
#include <vector>

namespace BastionOfTwilight::Chogall
{
enum Texts
{
    // Cho'gall
    SAY_THERALION_VALIONA_INTRO             = 0,
    SAY_THERALION_VALIONA_DEATH             = 1,
    SAY_ASCENDANT_COUNCIL_INTRO_1           = 2,
    SAY_ASCENDANT_COUNCIL_INTRO_2           = 3,
    SAY_ASCENDANT_COUNCIL_INTRO_3           = 4,
    SAY_INTRO                               = 5,
    SAY_AGGRO                               = 6,
    SAY_ABSORB_FIRE_ELEMENTAL               = 7,
    SAY_ABSORB_SHADOW_LORD                  = 8,
    SAY_ANNOUNCE_SUMMON_CORRUPTING_ADHERENT = 9,
    SAY_SUMMON_CORRUPTING_ADHERENT          = 10,
    SAY_ANNOUNCE_CONVERSION                 = 11,
    SAY_ANNOUNCE_FESTER_BLOOD               = 12,
    SAY_CONSUME_BLOOD_OF_THE_OLD_GODS       = 13,
    SAY_ANNOUNCE_DARKENED_CREATIONS         = 14,
    SAY_DARKENED_CREATIONS                  = 15,
    SAY_SLAY                                = 16,
    SAY_EVADE                               = 17,
    SAY_DEATH_NORMAL                        = 18,
    SAY_DEATH_HEROIC                        = 19
};

enum Spells
{
    // Cho'gall
    SPELL_FURY_OF_CHOGALL                   = 82524,
    SPELL_FLAMES_ORDERS                     = 81171,
    SPELL_SHADOWS_ORDERS                    = 81556,
    SPELL_SUMMON_CORRUPTING_ADHERENT        = 81628,
    SPELL_FESTER_BLOOD                      = 82299,
    SPELL_CONVERSION                        = 91303,
    SPELL_WORSHIPPING                       = 91317,
    SPELL_WORSHIPPING_LINKED                = 92314,
    SPELL_CONSUME_BLOOD_OF_THE_OLD_GODS     = 82630,
    SPELL_CORRUPTION_OF_THE_OLD_GOD         = 82361,
    SPELL_CORRUPTED_CHOGALL                 = 95821,
    SPELL_SWAGGER_WALK                      = 93338,

    // Absorbed elementals
    SPELL_FLAMING_DESTRUCTION               = 81194,
    SPELL_EMPOWERED_SHADOWS                 = 81572,

    // Corruption
    SPELL_CORRUPTED_BLOOD                   = 93187,
    SPELL_CORRUPTION_ACCELERATED            = 81836,
    SPELL_CORRUPTION_SICKNESS               = 81829,
    SPELL_CORRUPTION_SICKNESS_PERIODIC      = 82235,
    SPELL_CORRUPTION_MALFORMATION           = 82125,
    SPELL_CORRUPTION_ABSOLUTE_1             = 82170,
    SPELL_CORRUPTION_ABSOLUTE_2             = 82193,

    // Corrupting Adherent
    SPELL_CORRUPTING_CRASH                  = 81685,
    SPELL_DEPRAVITY                         = 81713,
    SPELL_SPILLED_BLOOD_VISUAL              = 81771,
    SPELL_SPILLED_BLOOD_PERIODIC            = 81757,
    SPELL_FESTERING_BLOOD                   = 82914,

    // Fire Elemental / Shadow Lord
    SPELL_FIRE_POWER                        = 93245,
    SPELL_SHADOW_POWER                      = 93301,

    // Malformation
    SPELL_SHADOW_BOLT                       = 82151,

    // Darkened Creation
    SPELL_DARKENED_CREATION_SUMMON_VISUAL   = 82452,
    SPELL_TRANSFORM_EYE_TENTACLE            = 82451,
    SPELL_VOID_ZONE_VISUAL                  = 82397,
    SPELL_DEBILITATING_BEAM                 = 82411
};

enum Creatures
{
    NPC_MALFORMATION                        = 43888,
    NPC_SPIKED_TENTACLE                     = 50264,
    NPC_SPIKED_TENTACLE_TRIGGER             = 50265
};

enum Events
{
    // Cho'gall
    EVENT_FURY_OF_CHOGALL = 1,
    EVENT_FLAMES_ORDERS,
    EVENT_SHADOWS_ORDERS,
    EVENT_SUMMON_CORRUPTING_ADHERENT,
    EVENT_FESTER_BLOOD,
    EVENT_CONVERSION,
    EVENT_CONSUME_BLOOD_OF_THE_OLD_GOD,
    EVENT_CORRUPTION_OF_THE_OLD_GOD,
    EVENT_DARKENED_CREATIONS,
    EVENT_SUMMON_SPIKED_TENTACLE,
    EVENT_BERSERK,

    // Adds
    EVENT_ENGAGE_PLAYERS,
    EVENT_CORRUPTING_CRASH,
    EVENT_DEPRAVITY,
    EVENT_SUMMON_ELEMENTAL,
    EVENT_PREPARE_DESPAWN,
    EVENT_ABSORB_ELEMENTAL,
    EVENT_SHADOW_BOLT,
    EVENT_TRANSFORM,
    EVENT_DEBILITATING_BEAM
};

enum Phases
{
    PHASE_1             = 1,
    PHASE_2             = 2,
    PHASE_HEROIC_DEATH  = 3
};

enum Data
{
    DATA_ABSORB_FIRE_ELEMENTAL  = 1,
    DATA_ABSORB_SHADOW_LORD     = 2
};

enum MovePoints
{
    POINT_BREAK_PLATFORM = 1
};

uint8 const MaxCorruption = 100;
float const EncounterRange = 150.0f;

struct CorruptionStage
{
    uint8 Level;
    uint32 SpellId;
};

std::array<CorruptionStage, 4> const CorruptionStages =
{ {
    { 25,  SPELL_CORRUPTION_ACCELERATED  },
    { 50,  SPELL_CORRUPTION_SICKNESS     },
    { 75,  SPELL_CORRUPTION_MALFORMATION },
    { 100, SPELL_CORRUPTION_ABSOLUTE_1   }
} };

std::array<uint32, 9> const CorruptionAuras =
{
    SPELL_CORRUPTED_BLOOD, SPELL_CORRUPTION_ACCELERATED, SPELL_CORRUPTION_SICKNESS, SPELL_CORRUPTION_SICKNESS_PERIODIC,
    SPELL_CORRUPTION_MALFORMATION, SPELL_CORRUPTION_ABSOLUTE_1, SPELL_CORRUPTION_ABSOLUTE_2, SPELL_WORSHIPPING,
    SPELL_WORSHIPPING_LINKED
};

// spell_target_position of 82712 / 82713 (Summon Corrupting Adherent, left / right portal)
std::array<Position, 2> const AdherentPos =
{ {
    { -1110.06f, -796.943f, 835.046f, 3.189990f },
    { -1216.40f, -798.724f, 835.046f, 0.227416f }
} };

Position const HeroicDeathPos       = { -1161.89f, -798.441f, 835.8751f };
Position const HeroicTeleportPos    = { -1130.75f, -817.314f, 467.747f, 5.191174f };

namespace CorruptionHandler
{
    uint8 GetCorruption(Unit* target)
    {
        Aura* aura = target->GetAura(SPELL_CORRUPTED_BLOOD);
        return aura ? aura->GetStackAmount() : 0;
    }

    void AddCorruption(Unit* target, uint8 amount)
    {
        if (!target || !target->IsPlayer() || !target->IsAlive() || !amount)
            return;

        uint8 power = GetCorruption(target);
        if (power >= MaxCorruption)
            return;

        uint8 newPower = static_cast<uint8>(std::min<uint32>(power + amount, MaxCorruption));

        Aura* aura = target->GetAura(SPELL_CORRUPTED_BLOOD);
        if (!aura)
            aura = target->AddAura(SPELL_CORRUPTED_BLOOD, target);
        if (!aura)
            return;

        aura->SetStackAmount(newPower);

        for (CorruptionStage const& stage : CorruptionStages)
        {
            if (power >= stage.Level || newPower < stage.Level)
                continue;

            target->CastSpell(target, stage.SpellId, true);
            if (stage.SpellId == SPELL_CORRUPTION_ABSOLUTE_1)
                target->CastSpell(target, SPELL_CORRUPTION_ABSOLUTE_2, true);
        }
    }

    void ClearCorruption(InstanceScript* instance, Unit const* chogall)
    {
        for (uint32 spellId : CorruptionAuras)
            instance->DoRemoveAurasDueToSpellOnPlayers(sSpellMgr->GetSpellIdForDifficulty(spellId, chogall));
    }
}

std::vector<Player*> GetEncounterPlayers(Creature* source)
{
    std::vector<Player*> players;
    for (auto const& ref : source->GetMap()->GetPlayers())
    {
        Player* player = ref.GetSource();
        if (player && player->IsAlive() && !player->IsGameMaster() && source->IsWithinDistInMap(player, EncounterRange))
            players.push_back(player);
    }
    return players;
}

Creature* GetChogall(WorldObject* source)
{
    if (InstanceScript* instance = source->GetInstanceScript())
        return instance->GetCreature(DATA_CHOGALL);
    return nullptr;
}

// A dead Corrupting Adherent's Festering Blood, carried by a stalker on its corpse.
void SpawnFesteringBlood(Creature* chogall, Position const& pos)
{
    Creature* stalker = chogall->SummonCreature(NPC_INVISIBLE_STALKER, pos, TEMPSUMMON_MANUAL_DESPAWN);
    if (!stalker)
        return;

    stalker->SetFaction(chogall->GetFaction());
    stalker->SetReactState(REACT_PASSIVE);
    stalker->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
    stalker->AddAura(SPELL_FESTERING_BLOOD, stalker);
}

class BreakTrapDoorEvent : public BasicEvent
{
public:
    explicit BreakTrapDoorEvent(Creature* owner) : _owner(owner) { }

    bool Execute(uint64 /*time*/, uint32 /*diff*/) override
    {
        if (InstanceScript* instance = _owner->GetInstanceScript())
            if (GameObject* trapDoor = instance->GetGameObject(DATA_GRIM_BATOL_RAID_TRAP_DOOR))
                trapDoor->SetGoState(GO_STATE_ACTIVE);

        _owner->GetMotionMaster()->MoveFall();
        return true;
    }

private:
    Creature* _owner;
};

class TeleportAfterFallEvent : public BasicEvent
{
public:
    explicit TeleportAfterFallEvent(Creature* owner) : _owner(owner) { }

    bool Execute(uint64 /*time*/, uint32 /*diff*/) override
    {
        _owner->NearTeleportTo(HeroicTeleportPos.GetPositionX(), HeroicTeleportPos.GetPositionY(),
            HeroicTeleportPos.GetPositionZ(), HeroicTeleportPos.GetOrientation());
        return true;
    }

private:
    Creature* _owner;
};

struct boss_chogall : public BossAI
{
    boss_chogall(Creature* creature) : BossAI(creature, DATA_CHOGALL)
    {
        Initialize();
    }

    void Initialize()
    {
        _firstDarkenedCreations = true;
        _allowDeath = true;
    }

    void Reset() override
    {
        _Reset();
        Initialize();
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetWalk(false);
        CorruptionHandler::ClearCorruption(instance, me);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        _allowDeath = !IsHeroic();

        events.SetPhase(PHASE_1);
        events.ScheduleEvent(EVENT_FURY_OF_CHOGALL, 33s);
        events.ScheduleEvent(EVENT_FLAMES_ORDERS, 6100ms, 0, PHASE_1);
        events.ScheduleEvent(EVENT_SHADOWS_ORDERS, 20800ms, 0, PHASE_1);
        events.ScheduleEvent(EVENT_SUMMON_CORRUPTING_ADHERENT, 39s, 0, PHASE_1);
        events.ScheduleEvent(EVENT_CONVERSION, 11s, 0, PHASE_1);
        events.ScheduleEvent(EVENT_BERSERK, 10min);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // The heroic death walk is passive; he dies at the platform whatever the raid does.
        if (events.IsInPhase(PHASE_HEROIC_DEATH))
            return;

        _EnterEvadeMode(why);
        summons.DespawnAll();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        Talk(SAY_EVADE);
        CorruptionHandler::ClearCorruption(instance, me);

        if (Creature* corruption = instance->GetCreature(DATA_CORRUPTION))
            corruption->RemoveAllAuras();

        me->DespawnOnEvade(30s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        CorruptionHandler::ClearCorruption(instance, me);

        if (Creature* corruption = instance->GetCreature(DATA_CORRUPTION))
            corruption->RemoveAllAuras();

        if (!IsHeroic())
            Talk(SAY_DEATH_NORMAL);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_TALK_THERALION_AND_VALIONA_INTRO:
                Talk(SAY_THERALION_VALIONA_INTRO);
                break;
            case ACTION_TALK_THERALION_AND_VALIONA_DEAD:
                Talk(SAY_THERALION_VALIONA_DEATH);
                break;
            case ACTION_TALK_ASCENDANT_COUNCIL_INTRO_1:
                Talk(SAY_ASCENDANT_COUNCIL_INTRO_1);
                break;
            case ACTION_TALK_ASCENDANT_COUNCIL_INTRO_2:
                Talk(SAY_ASCENDANT_COUNCIL_INTRO_2);
                break;
            case ACTION_TALK_ASCENDANT_COUNCIL_INTRO_3:
                Talk(SAY_ASCENDANT_COUNCIL_INTRO_3);
                break;
            case ACTION_TALK_CHOGALL_INTRO:
                Talk(SAY_INTRO);
                break;
            default:
                break;
        }
    }

    // An elemental reached Cho'gall: value = its remaining Fire / Shadow Power stacks.
    void SetData(uint32 type, uint32 value) override
    {
        if (type != DATA_ABSORB_FIRE_ELEMENTAL && type != DATA_ABSORB_SHADOW_LORD)
            return;

        bool fire = type == DATA_ABSORB_FIRE_ELEMENTAL;
        if (fire)
            Talk(SAY_ABSORB_FIRE_ELEMENTAL);
        else if (roll_chance_i(20))
            Talk(SAY_ABSORB_SHADOW_LORD);

        uint32 baseId = fire ? SPELL_FLAMING_DESTRUCTION : SPELL_EMPOWERED_SHADOWS;
        uint32 spellId = sSpellMgr->GetSpellIdForDifficulty(baseId, me);
        if (Aura* aura = me->AddAura(spellId, me))
            if (IsHeroic() && value > 1)
                aura->SetStackAmount(static_cast<uint8>(std::min<uint32>(value, 10)));
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (events.IsInPhase(PHASE_1) && me->HealthBelowPctDamaged(25, damage))
        {
            events.SetPhase(PHASE_2);
            events.ScheduleEvent(EVENT_CONSUME_BLOOD_OF_THE_OLD_GOD, 1ms, 0, PHASE_2);
        }

        if (_allowDeath || damage < me->GetHealth())
            return;

        damage = me->GetHealth() - 1;
        if (!events.IsInPhase(PHASE_HEROIC_DEATH))
            StartHeroicDeath();
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_BREAK_PLATFORM)
            return;

        _allowDeath = true;
        me->m_Events.AddEventAtOffset(new BreakTrapDoorEvent(me), 3s);
        me->m_Events.AddEventAtOffset(new TeleportAfterFallEvent(me), 4s);
        // Not from inside the movement generator's callback.
        me->m_Events.AddEventAtOffset([this]()
        {
            if (me->IsAlive())
                me->KillSelf();
        }, 200ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_FURY_OF_CHOGALL:
                    DoCastVictim(SPELL_FURY_OF_CHOGALL);
                    events.Repeat(47s);
                    break;
                case EVENT_FLAMES_ORDERS:
                    DoCastSelf(SPELL_FLAMES_ORDERS);
                    events.Repeat(40s);
                    break;
                case EVENT_SHADOWS_ORDERS:
                    DoCastSelf(SPELL_SHADOWS_ORDERS);
                    events.Repeat(40s);
                    break;
                case EVENT_SUMMON_CORRUPTING_ADHERENT:
                    Talk(SAY_ANNOUNCE_SUMMON_CORRUPTING_ADHERENT);
                    Talk(SAY_SUMMON_CORRUPTING_ADHERENT);
                    DoCastSelf(SPELL_SUMMON_CORRUPTING_ADHERENT);
                    events.Repeat(92300ms);
                    events.ScheduleEvent(EVENT_FESTER_BLOOD, 39s, 0, PHASE_1);
                    break;
                case EVENT_FESTER_BLOOD:
                    Talk(SAY_ANNOUNCE_FESTER_BLOOD);
                    DoCastAOE(SPELL_FESTER_BLOOD);
                    break;
                case EVENT_CONVERSION:
                    Talk(SAY_ANNOUNCE_CONVERSION);
                    DoCastAOE(SPELL_CONVERSION);
                    events.Repeat(21s, 25s);
                    break;
                case EVENT_CONSUME_BLOOD_OF_THE_OLD_GOD:
                    Talk(SAY_CONSUME_BLOOD_OF_THE_OLD_GODS);
                    me->StopMoving();
                    summons.DespawnEntry(NPC_INVISIBLE_STALKER); // the dead Adherents' Festering Blood
                    DoCastAOE(SPELL_CONSUME_BLOOD_OF_THE_OLD_GODS);
                    events.ScheduleEvent(EVENT_CORRUPTION_OF_THE_OLD_GOD, 5100ms, 0, PHASE_2);
                    events.ScheduleEvent(EVENT_DARKENED_CREATIONS, 6s, 0, PHASE_2);
                    if (IsHeroic())
                        events.ScheduleEvent(EVENT_SUMMON_SPIKED_TENTACLE, 16800ms, 0, PHASE_2);
                    break;
                case EVENT_CORRUPTION_OF_THE_OLD_GOD:
                    if (!me->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_CORRUPTION_OF_THE_OLD_GOD, me)))
                        DoCastSelf(SPELL_CORRUPTION_OF_THE_OLD_GOD, true);
                    DoCastSelf(SPELL_CORRUPTED_CHOGALL, true);
                    break;
                case EVENT_DARKENED_CREATIONS:
                    if (_firstDarkenedCreations)
                        _firstDarkenedCreations = false;
                    else
                    {
                        Talk(SAY_ANNOUNCE_DARKENED_CREATIONS);
                        Talk(SAY_DARKENED_CREATIONS);
                    }
                    SummonDarkenedCreations();
                    events.Repeat(IsHeroic() ? 40s : 30s);
                    break;
                case EVENT_SUMMON_SPIKED_TENTACLE:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                        me->SummonCreature(NPC_SPIKED_TENTACLE_TRIGGER, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                            7000);
                    events.Repeat(20s);
                    break;
                case EVENT_BERSERK:
                    DoCastSelf(SPELL_BERSERK, true);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    void StartHeroicDeath()
    {
        events.Reset();
        events.SetPhase(PHASE_HEROIC_DEATH);
        me->InterruptNonMeleeSpells(false);
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        Talk(SAY_DEATH_HEROIC);
        DoCastSelf(SPELL_SWAGGER_WALK, true);
        me->SetWalk(true);
        me->GetMotionMaster()->MovePoint(POINT_BREAK_PLATFORM, HeroicDeathPos, FORCED_MOVEMENT_NONE, 0.0f, false);
    }

    void SummonDarkenedCreations()
    {
        std::vector<Player*> players = GetEncounterPlayers(me);
        if (players.empty())
            return;

        Acore::Containers::RandomShuffle(players);
        uint8 count = Is25ManRaid() ? 10 : 4;
        for (uint8 i = 0; i < count; ++i)
            if (Creature* creation = me->SummonCreature(NPC_DARKENED_CREATION, me->GetRandomNearPosition(20.0f),
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 4000))
                creation->AI()->SetGUID(players[i % players.size()]->GetGUID());
    }

    bool _firstDarkenedCreations;
    bool _allowDeath;
};

struct npc_chogall_corrupting_adherent : public ScriptedAI
{
    npc_chogall_corrupting_adherent(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetCorpseDelay(HOUR);
        DoZoneInCombat();
        _events.ScheduleEvent(EVENT_ENGAGE_PLAYERS, 2s);
        _events.ScheduleEvent(EVENT_CORRUPTING_CRASH, Is25ManRaid() ? 6s : 10s);
        _events.ScheduleEvent(EVENT_DEPRAVITY, 8s, 9s);
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_CONSUME_BLOOD_OF_THE_OLD_GODS || !me->IsAlive())
            return;

        _events.Reset();
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        me->DespawnOrUnsummon(6750ms);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _events.Reset();
        DoCastSelf(SPELL_SPILLED_BLOOD_VISUAL, true);
        me->m_Events.AddEventAtOffset([this]()
        {
            DoCastSelf(SPELL_SPILLED_BLOOD_PERIODIC, true);
        }, 5100ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ENGAGE_PLAYERS:
                    me->SetReactState(REACT_AGGRESSIVE);
                    if (Unit* target = me->SelectNearbyTarget(nullptr, 100.0f))
                        AttackStart(target);
                    break;
                case EVENT_CORRUPTING_CRASH:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                        DoCast(target, SPELL_CORRUPTING_CRASH);
                    _events.Repeat(6s);
                    break;
                case EVENT_DEPRAVITY:
                    DoCastAOE(SPELL_DEPRAVITY);
                    if (Is25ManRaid())
                        _events.Repeat(5s, 6s);
                    else
                        _events.Repeat(11s, 12s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
};

// Blood of the Old God (Fester Blood) and the heroic Spiked Tentacle: engage a random player after a short delay.
struct npc_chogall_engaging_add : public ScriptedAI
{
    npc_chogall_engaging_add(Creature* creature, Milliseconds despawnAfterDeath) : ScriptedAI(creature),
        _despawnAfterDeath(despawnAfterDeath) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        // A tentacle is summoned by its trigger (aura 93318): Cho'gall has to own it so it leaves with the encounter.
        if (Creature* chogall = GetChogall(me))
            if (chogall->IsAIEnabled && me->GetEntry() == NPC_SPIKED_TENTACLE)
                chogall->AI()->JustSummoned(me);

        DoZoneInCombat();
        _events.ScheduleEvent(EVENT_ENGAGE_PLAYERS, 2200ms);
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->DespawnOrUnsummon(_despawnAfterDeath);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId != EVENT_ENGAGE_PLAYERS)
                continue;

            me->SetReactState(REACT_AGGRESSIVE);
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
            {
                if (me->GetEntry() == NPC_BLOOD_OF_THE_OLD_GOD)
                    me->AddThreat(target, 100000000.0f); // sniffed value
                AttackStart(target);
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    Milliseconds _despawnAfterDeath;
};

struct npc_chogall_blood_of_the_old_god : public npc_chogall_engaging_add
{
    npc_chogall_blood_of_the_old_god(Creature* creature) : npc_chogall_engaging_add(creature, 2500ms) { }
};

struct npc_chogall_spiked_tentacle : public npc_chogall_engaging_add
{
    npc_chogall_spiked_tentacle(Creature* creature) : npc_chogall_engaging_add(creature, 4s) { }
};

// Fire Portal / Shadow Portal (summoned by Flame's / Shadow's Orders).
struct npc_chogall_portal : public ScriptedAI
{
    npc_chogall_portal(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        _events.ScheduleEvent(EVENT_SUMMON_ELEMENTAL, 6100ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SUMMON_ELEMENTAL:
                    // Summoned by Cho'gall (not by the portal: 81186 / 81558) so it is part of his summon list.
                    if (Creature* chogall = GetChogall(me))
                    {
                        uint32 elementalEntry = me->GetEntry() == NPC_FIRE_PORTAL ? NPC_FIRE_ELEMENTAL
                            : NPC_SHADOW_LORD;
                        chogall->SummonCreature(elementalEntry, me->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN);
                    }
                    _events.ScheduleEvent(EVENT_PREPARE_DESPAWN, 5800ms);
                    break;
                case EVENT_PREPARE_DESPAWN:
                    me->RemoveAllAuras();
                    me->DespawnOrUnsummon(1200ms);
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
};

// Fire Elemental / Shadow Lord: walks to Cho'gall and is absorbed after 10.5 s.
struct npc_chogall_elemental : public ScriptedAI
{
    npc_chogall_elemental(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        if (IsHeroic())
            me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);

        me->CastCustomSpell(PowerSpell(), SPELLVALUE_AURA_STACK, 10, me, TRIGGERED_FULL_MASK);

        if (Creature* chogall = GetChogall(me))
            me->GetMotionMaster()->MoveFollow(chogall, 0.0f, 0.0f);

        _events.ScheduleEvent(EVENT_ABSORB_ELEMENTAL, 10500ms);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId != EVENT_ABSORB_ELEMENTAL)
                continue;

            Creature* chogall = GetChogall(me);
            if (!chogall || !chogall->IsAlive() || !chogall->IsAIEnabled)
            {
                me->DespawnOrUnsummon();
                return;
            }

            if (chogall->HasUnitState(UNIT_STATE_CASTING))
            {
                _events.Repeat(1s);
                continue;
            }

            Aura* power = me->GetAura(PowerSpell());
            uint32 stacks = power ? power->GetStackAmount() : 1;
            me->RemoveAurasDueToSpell(PowerSpell());
            chogall->StopMoving();
            chogall->AI()->SetData(me->GetEntry() == NPC_FIRE_ELEMENTAL ? DATA_ABSORB_FIRE_ELEMENTAL :
                DATA_ABSORB_SHADOW_LORD, stacks);
            me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
            me->DespawnOrUnsummon(2600ms);
        }
    }

private:
    uint32 PowerSpell() const
    {
        return me->GetEntry() == NPC_FIRE_ELEMENTAL ? SPELL_FIRE_POWER : SPELL_SHADOW_POWER;
    }

    EventMap _events;
};

// Malformation: follows the Malformed player (SetGUID) and shoots Shadow Bolt at the others.
struct npc_chogall_malformation : public ScriptedAI
{
    npc_chogall_malformation(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _hostGUID = guid;
        if (Player* host = ObjectAccessor::GetPlayer(*me, _hostGUID))
            me->GetMotionMaster()->MoveFollow(host, 0.5f, 0.0f);
        _events.ScheduleEvent(EVENT_SHADOW_BOLT, 1500ms);
    }

    ObjectGuid GetGUID(int32 /*id*/) const override
    {
        return _hostGUID;
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId != EVENT_SHADOW_BOLT)
                continue;

            Player* host = ObjectAccessor::GetPlayer(*me, _hostGUID);
            if (!host || !host->IsAlive() || !host->HasAura(SPELL_CORRUPTION_MALFORMATION))
            {
                me->DespawnOrUnsummon();
                return;
            }

            DoCastAOE(SPELL_SHADOW_BOLT);
            _events.Repeat(2s);
        }
    }

private:
    EventMap _events;
    ObjectGuid _hostGUID;
};

// Darkened Creation: becomes an eye tentacle and beams its player (SetGUID; a random one if that player is gone).
struct npc_chogall_darkened_creation : public ScriptedAI
{
    npc_chogall_darkened_creation(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_DARKENED_CREATION_SUMMON_VISUAL);
        _events.ScheduleEvent(EVENT_TRANSFORM, 3500ms);
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _targetGUID = guid;
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_TRANSFORM:
                    DoCastSelf(SPELL_TRANSFORM_EYE_TENTACLE, true);
                    DoCastSelf(SPELL_VOID_ZONE_VISUAL, true);
                    me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                    DoZoneInCombat();
                    _events.ScheduleEvent(EVENT_DEBILITATING_BEAM, 1300ms);
                    break;
                case EVENT_DEBILITATING_BEAM:
                {
                    Player* target = ObjectAccessor::GetPlayer(*me, _targetGUID);
                    if (!target || !target->IsAlive())
                    {
                        std::vector<Player*> players = GetEncounterPlayers(me);
                        target = players.empty() ? nullptr : Acore::Containers::SelectRandomContainerElement(players);
                        _targetGUID = target ? target->GetGUID() : ObjectGuid::Empty;
                    }

                    if (target)
                    {
                        me->SetFacingToObject(target);
                        DoCast(target, SPELL_DEBILITATING_BEAM);
                    }
                    _events.Repeat(1500ms);
                    break;
                }
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
    ObjectGuid _targetGUID;
};

// 81628 - Summon Corrupting Adherent: one portal (both on 25-player heroic).
class spell_chogall_summon_corrupted_adherent : public SpellScript
{
    PrepareSpellScript(spell_chogall_summon_corrupted_adherent);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Creature* caster = GetCaster()->ToCreature();
        if (!caster)
            return;

        Map* map = caster->GetMap();
        if (map->Is25ManRaid() && map->IsHeroic())
        {
            for (Position const& pos : AdherentPos)
                caster->SummonCreature(NPC_CORRUPTING_ADHERENT, pos, TEMPSUMMON_MANUAL_DESPAWN);
        }
        else
            caster->SummonCreature(NPC_CORRUPTING_ADHERENT, AdherentPos[urand(0, 1)], TEMPSUMMON_MANUAL_DESPAWN);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_chogall_summon_corrupted_adherent::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 82299 - Fester Blood: effect 0 on the live Adherents; the dead ones get the Festering Blood stalker.
class spell_chogall_fester_blood : public SpellScript
{
    PrepareSpellScript(spell_chogall_fester_blood);

    void FilterAlive(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* object)
        {
            Unit* unit = object->ToUnit();
            return !unit || !unit->IsAlive();
        });
    }

    void HandleDead(std::list<WorldObject*>& targets)
    {
        if (Creature* chogall = GetCaster()->ToCreature())
            for (WorldObject* object : targets)
                if (Unit* unit = object->ToUnit())
                    if (!unit->IsAlive())
                        SpawnFesteringBlood(chogall, unit->GetPosition());

        targets.clear();
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_chogall_fester_blood::FilterAlive, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENTRY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_chogall_fester_blood::HandleDead, EFFECT_1,
            TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// 82337 - Fester Blood (tick on a live Adherent): four Blood of the Old God, owned by Cho'gall.
class spell_chogall_fester_blood_summon : public SpellScript
{
    PrepareSpellScript(spell_chogall_fester_blood_summon);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Unit* adherent = GetHitUnit();
        Creature* chogall = adherent ? GetChogall(adherent) : nullptr;
        if (!chogall)
            return;

        for (uint8 i = 0; i < 4; ++i)
            chogall->SummonCreature(NPC_BLOOD_OF_THE_OLD_GOD, adherent->GetRandomNearPosition(8.0f),
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2500);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_chogall_fester_blood_summon::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 91303 - Conversion: 2 / 4 random players worship Cho'gall.
class spell_chogall_conversion : public SpellScript
{
    PrepareSpellScript(spell_chogall_conversion);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WORSHIPPING });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* object) { return !object->IsPlayer(); });
        Acore::Containers::RandomResize(targets, GetCaster()->GetMap()->Is25ManRaid() ? 4 : 2);
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        target->CastStop();
        target->StopMoving();
        target->CastSpell(target, SPELL_WORSHIPPING, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_chogall_conversion::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_chogall_conversion::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 91317 - Worshipping: rooted, facing Cho'gall.
class spell_chogall_worshipping : public AuraScript
{
    PrepareAuraScript(spell_chogall_worshipping);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WORSHIPPING_LINKED });
    }

    void AfterApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        target->CastSpell(target, SPELL_WORSHIPPING_LINKED, true);
        target->SetControlled(true, UNIT_STATE_ROOT);

        if (Creature* chogall = GetChogall(target))
            target->SetFacingToObject(chogall);
    }

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        target->RemoveAurasDueToSpell(SPELL_WORSHIPPING_LINKED);
        target->SetControlled(false, UNIT_STATE_ROOT);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_chogall_worshipping::AfterApply, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_chogall_worshipping::AfterRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 93245 / 93301 - Fire / Shadow Power: one stack per 10 % of the elemental's health.
class spell_chogall_elemental_power : public AuraScript
{
    PrepareAuraScript(spell_chogall_elemental_power);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        uint8 stackAmount = static_cast<uint8>(std::ceil(GetTarget()->GetHealthPct() / 10.0f));
        if (stackAmount && GetStackAmount() > stackAmount)
            SetStackAmount(stackAmount);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_chogall_elemental_power::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 93265 / 93266 - Flaming Destruction (heroic): +10 % damage per absorbed Fire Power stack.
class spell_chogall_flaming_destruction_heroic : public AuraScript
{
    PrepareAuraScript(spell_chogall_flaming_destruction_heroic);

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();

        Unit* caster = GetTarget();
        Unit* target = eventInfo.GetProcTarget();
        if (!target)
            return;

        uint32 spellId = sSpellMgr->GetSpellIdForDifficulty(GetSpellInfo()->Effects[aurEff->GetEffIndex()].TriggerSpell,
            caster);
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
        if (!spellInfo)
            return;

        int32 bp = spellInfo->Effects[EFFECT_0].CalcValue();
        bp += CalculatePct(bp, GetStackAmount() * 10);
        caster->CastCustomSpell(target, spellInfo->Id, &bp, nullptr, nullptr, true, nullptr, aurEff);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_chogall_flaming_destruction_heroic::HandleProc, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 93219 / 93220 - Empowered Shadows (heroic): +5 % damage per absorbed Shadow Power stack.
class spell_chogall_empowered_shadows_heroic : public AuraScript
{
    PrepareAuraScript(spell_chogall_empowered_shadows_heroic);

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        PreventDefaultAction();

        Unit* caster = GetTarget();
        uint32 spellId = sSpellMgr->GetSpellIdForDifficulty(GetSpellInfo()->Effects[aurEff->GetEffIndex()].TriggerSpell,
            caster);
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
        if (!spellInfo)
            return;

        int32 bp = spellInfo->Effects[EFFECT_0].CalcValue();
        bp += CalculatePct(bp, GetStackAmount() * 5);
        caster->CastCustomSpell(caster, spellInfo->Id, &bp, nullptr, nullptr, true, nullptr, aurEff);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_chogall_empowered_shadows_heroic::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// Corruption sources (script effects): Corrupting Crash 10, Depravity 10, Spilled Blood 5, Corruption: Sickness 5,
// Sprayed Corruption 5, Corruption of the Old God 1, Corruption: Accelerated 2, Corrupted Bite 2.
class spell_chogall_corruption_script_effect : public SpellScript
{
    PrepareSpellScript(spell_chogall_corruption_script_effect);

public:
    spell_chogall_corruption_script_effect(uint8 corruptionAmount, SpellEffIndex effIndex) :
        _corruptionAmount(corruptionAmount), _effIndex(effIndex) { }

private:
    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        CorruptionHandler::AddCorruption(GetHitUnit(), _corruptionAmount);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_chogall_corruption_script_effect::HandleScript, _effIndex,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }

    uint8 _corruptionAmount;
    SpellEffIndex _effIndex;
};

// 82125 - Corruption: Malformation (vehicle effect turned into a dummy in 01_; any aura type is accepted).
class spell_chogall_corruption_malformation : public AuraScript
{
    PrepareAuraScript(spell_chogall_corruption_malformation);

    void AfterApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        if (Creature* chogall = GetChogall(target))
            if (Creature* malformation = chogall->SummonCreature(NPC_MALFORMATION, target->GetPosition(),
                TEMPSUMMON_MANUAL_DESPAWN))
                malformation->AI()->SetGUID(target->GetGUID());
    }

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        std::list<Creature*> malformations;
        target->GetCreatureListWithEntryInGrid(malformations, NPC_MALFORMATION, 30.0f);
        for (Creature* malformation : malformations)
            if (malformation->IsAIEnabled && malformation->AI()->GetGUID() == target->GetGUID())
                malformation->DespawnOrUnsummon();
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_chogall_corruption_malformation::AfterApply, EFFECT_0,
            SPELL_AURA_ANY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_chogall_corruption_malformation::AfterRemove, EFFECT_0,
            SPELL_AURA_ANY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 82151 - Shadow Bolt (Malformation): one random player, never its host.
class spell_chogall_shadow_bolt : public SpellScript
{
    PrepareSpellScript(spell_chogall_shadow_bolt);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        ObjectGuid hostGUID;
        if (Creature* caster = GetCaster()->ToCreature())
            if (caster->IsAIEnabled)
                hostGUID = caster->AI()->GetGUID();

        targets.remove_if([hostGUID](WorldObject* object) { return object->GetGUID() == hostGUID; });
        Acore::Containers::RandomResize(targets, 1);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_chogall_shadow_bolt::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 93133 / 93134 - Debilitating Beam (heroic): 2 Corruption per tick.
class spell_chogall_debilitating_beam : public AuraScript
{
    PrepareAuraScript(spell_chogall_debilitating_beam);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        CorruptionHandler::AddCorruption(GetTarget(), 2);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_chogall_debilitating_beam::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};
}

void AddSC_boss_chogall()
{
    using namespace BastionOfTwilight;
    using namespace BastionOfTwilight::Chogall;
    RegisterBastionOfTwilightCreatureAI(boss_chogall);
    RegisterBastionOfTwilightCreatureAI(npc_chogall_corrupting_adherent);
    RegisterBastionOfTwilightCreatureAI(npc_chogall_blood_of_the_old_god);
    RegisterBastionOfTwilightCreatureAI(npc_chogall_portal);
    RegisterBastionOfTwilightCreatureAI(npc_chogall_elemental);
    RegisterBastionOfTwilightCreatureAI(npc_chogall_malformation);
    RegisterBastionOfTwilightCreatureAI(npc_chogall_darkened_creation);
    RegisterBastionOfTwilightCreatureAI(npc_chogall_spiked_tentacle);
    RegisterSpellScript(spell_chogall_summon_corrupted_adherent);
    RegisterSpellScript(spell_chogall_fester_blood);
    RegisterSpellScript(spell_chogall_fester_blood_summon);
    RegisterSpellScript(spell_chogall_conversion);
    RegisterSpellScript(spell_chogall_worshipping);
    RegisterSpellScript(spell_chogall_elemental_power);
    RegisterSpellScript(spell_chogall_flaming_destruction_heroic);
    RegisterSpellScript(spell_chogall_empowered_shadows_heroic);
    RegisterSpellScriptWithArgs(spell_chogall_corruption_script_effect, "spell_chogall_corrupting_crash", 10, EFFECT_1);
    RegisterSpellScriptWithArgs(spell_chogall_corruption_script_effect, "spell_chogall_depravity", 10, EFFECT_1);
    RegisterSpellScriptWithArgs(spell_chogall_corruption_script_effect, "spell_chogall_spilled_blood_of_the_old_god", 5,
        EFFECT_1);
    RegisterSpellScriptWithArgs(spell_chogall_corruption_script_effect,
        "spell_chogall_corruption_sickness_script_effect", 5, EFFECT_1);
    RegisterSpellScriptWithArgs(spell_chogall_corruption_script_effect, "spell_chogall_sprayed_corruption", 5,
        EFFECT_1);
    RegisterSpellScriptWithArgs(spell_chogall_corruption_script_effect, "spell_chogall_corruption_of_the_old_god", 1,
        EFFECT_1);
    RegisterSpellScriptWithArgs(spell_chogall_corruption_script_effect, "spell_chogall_corruption_accelerated", 2,
        EFFECT_0);
    RegisterSpellScriptWithArgs(spell_chogall_corruption_script_effect, "spell_chogall_corrupted_bite", 2, EFFECT_0);
    RegisterSpellScript(spell_chogall_corruption_malformation);
    RegisterSpellScript(spell_chogall_shadow_bolt);
    RegisterSpellScript(spell_chogall_debilitating_beam);
}
