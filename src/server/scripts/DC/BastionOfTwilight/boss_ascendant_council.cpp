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

// DarkChaos downport of the Ascendant Council (Feludius, Ignacious, Arion, Terrastra, Elementium Monstrosity; The
// Bastion of Twilight), from CataTC 4.3.4.
// AC deltas vs the source:
//   * The controller (43691, SQL spawn) owns the boss state and summons the four councillors, as on CataTC. The four
//     share one base AI here. The councillors on the balconies are passive and not selectable until they come down.
//   * Teleport spells with spell_target_position rows (81796-81800, 82329-82332) -> NearTeleportTo the same points.
//   * Serverside-only summons (Water Bomb 82675, Liquid Ice 84916, Gravity Crush 84947, Inferno Rush 88578) and the
//     targeting dummies -> the AI picks the targets: Water Bomb lands on invisible stalkers (42098) that cast 82700;
//     Gravity Crush applies 84948 without the vehicle lift; Liquid Ice and Inferno Rush's fire trail are dropped.
//   * Frost / Flame Imbued: the Heart of Ice / Burning Blood targets spread 82666 / 82663 to their neighbours every
//     2 s (CataTC: aura scripts on the periodic triggers); an imbued player deals double damage to the other element.
//   * Grounded (83581, Gravity Well) / Swirling Winds (83500, Violent Cyclone): applied by the well / cyclone AIs to
//     the players near them; Thundershock spares the Grounded, Quake the Swirling Winds (target filters).
//   * Glaciate loses 10 % of its damage per yard (CataTC: 20000 / 25000 per yard of the 4.3.4 numbers).
//   * Electric Instability (84526 -> 84527 dummy) -> the Monstrosity zaps 1 more random player every 15 s.
//   * Merge Health (82344) -> the Monstrosity gets the councillors' summed current health in IsSummonedBy.
//   * Heroic: Static Overload (92067) and Gravity Core (92075) are applied to a random player every 20 s; Frozen Orb
//     (49518) and Flame Strike (49432) are not ported. Lashing Winds and the Elementary achievement are dropped.

#include "Containers.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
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

namespace BastionOfTwilight::AscendantCouncil
{
enum Texts
{
    // Ascendant Council
    SAY_ENGAGE                          = 0,
    SAY_ABILITY                         = 1,
    SAY_ANNOUNCE_ABILITY                = 2,
    SAY_SLAY                            = 3,
    SAY_FUSION                          = 4,

    // Elementium Monstrosity
    SAY_SUMMONED                        = 0,
    SAY_LAVA_SEED                       = 1,
    SAY_DEATH                           = 2,

    // Ascendant Council Controller
    SAY_ANNOUNCE_QUAKE_WARNING          = 0,
    SAY_ANNOUNCE_THUNDERSHOCK_WARNING   = 1
};

enum Spells
{
    // Feludius
    SPELL_GLACIATE                      = 82746,
    SPELL_FROZEN                        = 82772,
    SPELL_WATER_BOMB                    = 82699,
    SPELL_WATER_BOMB_TRIGGERED          = 82700,
    SPELL_WATERLOGGED                   = 82762,
    SPELL_HYDRO_LANCE                   = 82752,
    SPELL_HEART_OF_ICE                  = 82665,
    SPELL_FROST_IMBUED                  = 82666,
    SPELL_FROST_EXPLOSION_DND           = 94739,

    // Ignacious
    SPELL_AEGIS_OF_FLAME                = 82631,
    SPELL_FLAME_IMBUED                  = 82663,
    SPELL_RISING_FLAMES                 = 82636,
    SPELL_FLAME_TORRENT                 = 82777,
    SPELL_BURNING_BLOOD                 = 82660,
    SPELL_INFERNO_LEAP                  = 82856,
    SPELL_FIRE_EXPLOSION_DND            = 94738,

    // Arion
    SPELL_CALL_WINDS                    = 83491,
    SPELL_THUNDERSHOCK                  = 83067,
    SPELL_LIGHTNING_ROD                 = 83099,
    SPELL_CHAIN_LIGHTNING               = 83282,
    SPELL_DISPERSE                      = 83087,
    SPELL_LIGHTNING_BLAST               = 83070,
    SPELL_STATIC_OVERLOAD               = 92067,

    // Terrastra
    SPELL_GROUNDED                      = 83581,
    SPELL_GRAVITY_WELL                  = 83572,
    SPELL_HARDEN_SKIN                   = 83718,
    SPELL_QUAKE                         = 83565,
    SPELL_ERUPTION_DAMAGE               = 83692,
    SPELL_ERUPTION_PRE_VISUAL           = 83662,
    SPELL_GRAVITY_CORE                  = 92075,

    // Elementium Monstrosity
    SPELL_TWILIGHT_EXPLOSION_DND        = 95789,
    SPELL_ELECTRIC_INSTABILITY_DAMAGE   = 84529,
    SPELL_CRYOGENIC_AURA                = 84918,
    SPELL_LAVA_SEED                     = 84913,
    SPELL_GRAVITY_CRUSH                 = 84948,

    // Violent Cyclone
    SPELL_SWIRLING_WINDS                = 83500,

    // Gravity Well
    SPELL_GRAVITY_WELL_PRE_VISUAL       = 95760,
    SPELL_MAGNETIC_PULL_SLOW            = 83587,

    // Ascendant Council Plume Stalker
    SPELL_LAVA_SEED_DUMMY               = 84911,
    SPELL_LAVA_PLUME                    = 84912
};

enum Events
{
    // Ascendant Council
    EVENT_SWITCH_POSITIONS = 1,
    EVENT_MOVE_TO_MIDDLE,
    EVENT_SPREAD_IMBUE,

    // Feludius
    EVENT_GLACIATE,
    EVENT_HEART_OF_ICE,
    EVENT_WATER_BOMB,
    EVENT_WATER_BOMB_LAND,
    EVENT_HYDRO_LANCE,

    // Ignacious
    EVENT_AEGIS_OF_FLAME,
    EVENT_RISING_FLAMES,
    EVENT_FLAME_TORRENT,
    EVENT_BURNING_BLOOD,
    EVENT_INFERNO_LEAP,

    // Arion
    EVENT_CALL_WINDS,
    EVENT_THUNDERSHOCK,
    EVENT_THUNDERSHOCK_PRE_WARNING,
    EVENT_LIGHTNING_ROD,
    EVENT_CHAIN_LIGHTNING,
    EVENT_DISPERSE,
    EVENT_LIGHTNING_BLAST,
    EVENT_STATIC_OVERLOAD,

    // Terrastra
    EVENT_GRAVITY_WELL,
    EVENT_HARDEN_SKIN,
    EVENT_QUAKE,
    EVENT_QUAKE_PRE_WARNING,
    EVENT_ERUPTION,
    EVENT_GRAVITY_CORE,

    // Elementium Monstrosity
    EVENT_ATTACK_PLAYERS,
    EVENT_ELECTRIC_INSTABILITY,
    EVENT_LAVA_SEED,
    EVENT_LAVA_SEED_LAND,
    EVENT_GRAVITY_CRUSH,

    // Ascendant Council Controller
    EVENT_RESET_BOSS_STATE,
    EVENT_SUMMON_ELEMENTIUM_MONSTROSITY,
    EVENT_PREPARE_ULTIMATE_ABILITY,
    EVENT_CHECK_WIPE,

    // Helpers (cyclone, gravity well, eruption, plume)
    EVENT_HELPER_ACTIVATE,
    EVENT_HELPER_PULSE,
    EVENT_HELPER_MOVE
};

enum CouncilActions
{
    // Ascendant Council Controller
    ACTION_START_ENCOUNTER = 100,
    ACTION_STOP_ENCOUNTER,
    ACTION_SWITCH_COUNCILLORS,
    ACTION_UNITE_COUNCILLORS,
    ACTION_FINISH_ENCOUNTER,

    // Ascendant Council
    ACTION_PREPARE_ULTIMATE_ABILITY,
    ACTION_CHANGE_PLACES,
    ACTION_PREPARE_FUSION,
    ACTION_DESPAWN
};

enum CouncilPhases
{
    PHASE_FELUDIUS_IGNACIOUS        = 1,
    PHASE_ARION_TERRASTRA           = 2,
    PHASE_ELEMENTIUM_MONSTROSITY    = 3
};

enum CouncilNpcs
{
    NPC_VIOLENT_CYCLONE             = 44747,
    NPC_GRAVITY_WELL                = 44824,
    NPC_ERUPTION_TARGET             = 44845,
    NPC_PLUME_STALKER               = 45420
};

Position const FeludiusSpawnPos         = { -1053.37f, -564.056f, 835.242f, 5.70723f   };
Position const IgnaciousSpawnPos        = { -1051.52f, -600.976f, 835.284f, 0.0349066f };
Position const ArionSpawnPos            = { -1060.87f, -634.283f, 877.773f, 0.855211f  };
Position const TerrastraSpawnPos        = { -1059.68f, -531.37f,  877.773f, 5.68977f   };

// spell_target_position of the Cata teleports
Position const ArionFloorPos            = { -1050.05f, -602.78f,  835.206f, 0.0f };   // 81796
Position const TerrastraFloorPos        = { -1047.54f, -557.208f, 835.192f, 0.0f };   // 81798
Position const FeludiusBalconyPos       = { -1059.88f, -531.122f, 877.69f,  5.69f };  // 81799
Position const IgnaciousBalconyPos      = { -1059.99f, -633.863f, 877.69f,  0.86f };  // 81800
Position const TerrastraFusionPos       = { -1029.45f, -603.773f, 831.901f, 0.0f };   // 82329
Position const ArionFusionPos           = { -987.599f, -561.885f, 831.901f, 0.0f };   // 82330
Position const IgnaciousFusionPos       = { -1029.41f, -561.885f, 831.901f, 0.0f };   // 82331
Position const FeludiusFusionPos        = { -987.599f, -603.773f, 831.901f, 0.0f };   // 82332
Position const CouncilMiddlePos         = { -1008.67f, -582.72f,  831.901f, 0.0f };

float const RoomRadius = 32.0f;
float const ImbueSpreadRange = 10.0f;
float const HelperPulseRange = 4.0f;
float const GravityWellRange = 10.0f;
uint32 const GlaciateLossPctPerYard = 10;

std::array<uint32, 4> const CouncillorData = { DATA_FELUDIUS, DATA_IGNACIOUS, DATA_ARION, DATA_TERRASTRA };

Creature* GetController(InstanceScript* instance)
{
    return instance ? instance->GetCreature(DATA_ASCENDANT_COUNCIL_CONTROLLER) : nullptr;
}

void SendToController(InstanceScript* instance, int32 action)
{
    if (Creature* controller = GetController(instance))
        if (controller->IsAIEnabled)
            controller->AI()->DoAction(action);
}

std::vector<Player*> GetEncounterPlayers(Creature* me, bool excludeVictim)
{
    std::vector<Player*> players;
    for (auto const& ref : me->GetMap()->GetPlayers())
    {
        Player* player = ref.GetSource();
        if (!player || !player->IsAlive() || player->IsGameMaster())
            continue;
        if (excludeVictim && player == me->GetVictim())
            continue;
        if (player->GetExactDist2d(&CouncilMiddlePos) > RoomRadius * 2.0f)
            continue;
        players.push_back(player);
    }
    return players;
}

Player* SelectRandomEncounterPlayer(Creature* me, bool excludeVictim)
{
    std::vector<Player*> players = GetEncounterPlayers(me, excludeVictim);
    if (players.empty() && excludeVictim)
        players = GetEncounterPlayers(me, false);
    if (players.empty())
        return nullptr;
    return Acore::Containers::SelectRandomContainerElement(players);
}

Position RandomRoomPosition(float maxRadius)
{
    float angle = frand(0.0f, float(2 * M_PI));
    float dist = frand(3.0f, maxRadius);
    return { CouncilMiddlePos.GetPositionX() + std::cos(angle) * dist,
        CouncilMiddlePos.GetPositionY() + std::sin(angle) * dist, CouncilMiddlePos.GetPositionZ(), angle };
}

// Casts a spell from a unit after a delay (the unit's own event queue: it dies with the unit).
class DelayedSelfCastEvent : public BasicEvent
{
public:
    DelayedSelfCastEvent(Unit* caster, uint32 spellId, ObjectGuid originalCaster) : _caster(caster),
        _spellId(spellId), _originalCaster(originalCaster) { }

    bool Execute(uint64 /*time*/, uint32 /*diff*/) override
    {
        _caster->CastSpell(_caster, _spellId, true, nullptr, nullptr, _originalCaster);
        return true;
    }

private:
    Unit* _caster;
    uint32 _spellId;
    ObjectGuid _originalCaster;
};

// An invisible, hostile, passive stalker that casts one spell on itself after a delay.
void SummonDelayedTrigger(Creature* summoner, Position const& pos, uint32 spellId, Milliseconds delay)
{
    Creature* trigger = summoner->SummonCreature(NPC_INVISIBLE_STALKER, pos, TEMPSUMMON_TIMED_DESPAWN,
        uint32(delay.count()) + 5000);
    if (!trigger)
        return;

    trigger->SetFaction(summoner->GetFaction());
    trigger->SetReactState(REACT_PASSIVE);
    // Not SetImmuneToAll: an IMMUNE_TO_PC caster cannot hit players (Unit::_IsValidAttackTarget).
    trigger->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
    trigger->m_Events.AddEventAtOffset(new DelayedSelfCastEvent(trigger, spellId, summoner->GetGUID()), delay);
}

struct boss_ascendant_council_controller : public BossAI
{
    boss_ascendant_council_controller(Creature* creature) : BossAI(creature, DATA_ASCENDANT_COUNCIL) { }

    bool CanAIAttack(Unit const* /*victim*/) const override { return false; }
    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        events.Reset();
        if (instance->GetBossState(DATA_ASCENDANT_COUNCIL) != DONE)
        {
            events.SetPhase(PHASE_FELUDIUS_IGNACIOUS);
            events.ScheduleEvent(EVENT_RESET_BOSS_STATE, 1s);
        }
    }

    Creature* GetCouncillor(uint32 data) const
    {
        return instance->GetCreature(data);
    }

    void ForEachCouncillor(int32 action)
    {
        for (uint32 data : CouncillorData)
            if (Creature* councillor = GetCouncillor(data))
                if (councillor->IsAlive() && councillor->IsAIEnabled)
                    councillor->AI()->DoAction(action);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_START_ENCOUNTER:
                if (instance->GetBossState(DATA_ASCENDANT_COUNCIL) == IN_PROGRESS)
                    break;

                instance->SetBossState(DATA_ASCENDANT_COUNCIL, IN_PROGRESS);
                for (uint32 data : { DATA_FELUDIUS, DATA_IGNACIOUS })
                {
                    if (Creature* councillor = GetCouncillor(data))
                    {
                        DoZoneInCombat(councillor);
                        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, councillor, 1);
                    }
                }
                events.ScheduleEvent(EVENT_PREPARE_ULTIMATE_ABILITY, 15s, 0, PHASE_FELUDIUS_IGNACIOUS);
                events.ScheduleEvent(EVENT_CHECK_WIPE, 1s);
                break;
            case ACTION_STOP_ENCOUNTER:
                if (instance->GetBossState(DATA_ASCENDANT_COUNCIL) != IN_PROGRESS)
                    break;

                for (uint32 data : CouncillorData)
                    if (Creature* councillor = GetCouncillor(data))
                        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, councillor);
                ForEachCouncillor(ACTION_DESPAWN);

                if (Creature* monstrosity = instance->GetCreature(DATA_ELEMENTIUM_MONSTROSITY))
                {
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, monstrosity);
                    monstrosity->DespawnOrUnsummon();
                }

                RemoveAurasFromPlayers();
                summons.DespawnAll();
                instance->SetBossState(DATA_ASCENDANT_COUNCIL, FAIL);
                events.Reset();
                events.SetPhase(PHASE_FELUDIUS_IGNACIOUS);
                events.ScheduleEvent(EVENT_RESET_BOSS_STATE, 30s);
                break;
            case ACTION_SWITCH_COUNCILLORS:
                if (!events.IsInPhase(PHASE_FELUDIUS_IGNACIOUS))
                    break;

                events.CancelEvent(EVENT_PREPARE_ULTIMATE_ABILITY);
                events.SetPhase(PHASE_ARION_TERRASTRA);
                for (uint32 data : { DATA_FELUDIUS, DATA_IGNACIOUS })
                    if (Creature* councillor = GetCouncillor(data))
                        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, councillor);
                ForEachCouncillor(ACTION_CHANGE_PLACES);
                break;
            case ACTION_UNITE_COUNCILLORS:
                if (events.IsInPhase(PHASE_ELEMENTIUM_MONSTROSITY))
                    break;

                events.SetPhase(PHASE_ELEMENTIUM_MONSTROSITY);
                ForEachCouncillor(ACTION_PREPARE_FUSION);
                events.ScheduleEvent(EVENT_SUMMON_ELEMENTIUM_MONSTROSITY, 14500ms);
                break;
            case ACTION_FINISH_ENCOUNTER:
                if (Creature* monstrosity = instance->GetCreature(DATA_ELEMENTIUM_MONSTROSITY))
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, monstrosity);
                RemoveAurasFromPlayers();
                instance->SetBossState(DATA_ASCENDANT_COUNCIL, DONE);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_RESET_BOSS_STATE:
                    instance->SetBossState(DATA_ASCENDANT_COUNCIL, NOT_STARTED);
                    me->SummonCreature(BOSS_FELUDIUS, FeludiusSpawnPos, TEMPSUMMON_MANUAL_DESPAWN);
                    me->SummonCreature(BOSS_IGNACIOUS, IgnaciousSpawnPos, TEMPSUMMON_MANUAL_DESPAWN);
                    me->SummonCreature(BOSS_ARION, ArionSpawnPos, TEMPSUMMON_MANUAL_DESPAWN);
                    me->SummonCreature(BOSS_TERRASTRA, TerrastraSpawnPos, TEMPSUMMON_MANUAL_DESPAWN);
                    break;
                case EVENT_SUMMON_ELEMENTIUM_MONSTROSITY:
                    for (uint32 data : { DATA_ARION, DATA_TERRASTRA })
                        if (Creature* councillor = GetCouncillor(data))
                            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, councillor);
                    if (Creature* monstrosity = me->SummonCreature(BOSS_ELEMENTIUM_MONSTROSITY, CouncilMiddlePos,
                        TEMPSUMMON_MANUAL_DESPAWN))
                        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, monstrosity, 1);
                    break;
                case EVENT_PREPARE_ULTIMATE_ABILITY:
                    for (uint32 data : { DATA_FELUDIUS, DATA_IGNACIOUS })
                        if (Creature* councillor = GetCouncillor(data))
                            if (councillor->IsAlive() && councillor->IsAIEnabled)
                                councillor->AI()->DoAction(ACTION_PREPARE_ULTIMATE_ABILITY);
                    events.Repeat(30s);
                    break;
                case EVENT_CHECK_WIPE:
                    // Between two phases no active council member is there to evade, so the raid can die unnoticed.
                    if (instance->GetBossState(DATA_ASCENDANT_COUNCIL) != IN_PROGRESS)
                        break;

                    if (HasLivingPlayer())
                        events.Repeat(1s);
                    else
                        DoAction(ACTION_STOP_ENCOUNTER);
                    break;
                default:
                    break;
            }
        }
    }

private:
    bool HasLivingPlayer() const
    {
        for (MapReference const& reference : me->GetMap()->GetPlayers())
            if (Player* player = reference.GetSource())
                if (player->IsAlive() && !player->IsGameMaster())
                    return true;

        return false;
    }

    void RemoveAurasFromPlayers()
    {
        for (uint32 spellId : { uint32(SPELL_STATIC_OVERLOAD), uint32(SPELL_GRAVITY_CORE), uint32(SPELL_SWIRLING_WINDS),
            uint32(SPELL_GROUNDED), uint32(SPELL_WATERLOGGED), uint32(SPELL_LIGHTNING_ROD),
            uint32(SPELL_GRAVITY_CRUSH) })
            instance->DoRemoveAurasDueToSpellOnPlayers(sSpellMgr->GetSpellIdForDifficulty(spellId, me));
    }
};

// Shared councillor logic: engagement, the 25 % triggers, the balcony / floor switch and the fusion.
struct npc_ascendant_councillor : public ScriptedAI
{
    npc_ascendant_councillor(Creature* creature, bool startsOnFloor, Position const& switchPos,
        Position const& fusionPos, uint32 explosionSpell) : ScriptedAI(creature),
        _instance(creature->GetInstanceScript()), _summons(creature), _startsOnFloor(startsOnFloor),
        _switchPos(switchPos), _fusionPos(fusionPos), _explosionSpell(explosionSpell), _active(false),
        _triggered(false) { }

    virtual void ScheduleAbilities() = 0;
    virtual void ExecuteAbility(uint32 eventId) = 0;
    virtual uint32 ImbuedAttackerAura() const { return 0; }
    virtual uint32 ImbueSourceAura() const { return 0; }
    virtual uint32 ImbueSpreadSpell() const { return 0; }

    void SetInactive()
    {
        _active = false;
        _events.Reset();
        me->AttackStop();
        me->CastStop();
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
    }

    void SetActive()
    {
        _active = true;
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void Reset() override
    {
        _events.Reset();
        _summons.DespawnAll();
        _triggered = false;
        if (_startsOnFloor)
            SetActive();
        else
            SetInactive();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (!_active)
            return;

        SendToController(_instance, ACTION_START_ENCOUNTER);
        Talk(SAY_ENGAGE);
        ScheduleAbilities();
        if (ImbueSourceAura())
            _events.ScheduleEvent(EVENT_SPREAD_IMBUE, 2s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_instance && _instance->GetBossState(DATA_ASCENDANT_COUNCIL) == IN_PROGRESS)
        {
            // The ones waiting on a balcony or walking to the fusion never decide a wipe.
            if (_active)
                SendToController(_instance, ACTION_STOP_ENCOUNTER);
            return;
        }

        ScriptedAI::EnterEvadeMode(why);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY);
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (attacker && ImbuedAttackerAura() && attacker->HasAura(ImbuedAttackerAura()))
            damage *= 2;

        if (!_triggered && _active && me->HealthBelowPctDamaged(25, damage))
        {
            _triggered = true;
            SendToController(_instance, _startsOnFloor ? ACTION_SWITCH_COUNCILLORS : ACTION_UNITE_COUNCILLORS);
        }

        // None of the councillors can die: they fuse into the Elementium Monstrosity.
        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_CHANGE_PLACES:
                if (_startsOnFloor)
                {
                    SetInactive();
                    DoCastSelf(_explosionSpell, true);
                    me->RemoveAllAuras();
                    _events.ScheduleEvent(EVENT_SWITCH_POSITIONS, 3900ms);
                }
                else
                    _events.ScheduleEvent(EVENT_SWITCH_POSITIONS, 3s);
                break;
            case ACTION_PREPARE_FUSION:
                SetInactive();
                _summons.DespawnAll();
                me->RemoveAllAuras();
                me->NearTeleportTo(_fusionPos.GetPositionX(), _fusionPos.GetPositionY(), _fusionPos.GetPositionZ(),
                    me->GetAngle(&CouncilMiddlePos));
                _events.ScheduleEvent(EVENT_MOVE_TO_MIDDLE, 4s);
                break;
            case ACTION_DESPAWN:
                _summons.DespawnAll();
                me->DespawnOrUnsummon();
                break;
            default:
                OnCouncillorAction(action);
                break;
        }
    }

    virtual void OnCouncillorAction(int32 /*action*/) { }

    // Floor councillors (Feludius, Ignacious) go up to a balcony; balcony councillors come down and fight.
    void SwitchPositions()
    {
        if (_startsOnFloor)
        {
            me->NearTeleportTo(_switchPos.GetPositionX(), _switchPos.GetPositionY(), _switchPos.GetPositionZ(),
                _switchPos.GetOrientation());
            return;
        }

        me->NearTeleportTo(_switchPos.GetPositionX(), _switchPos.GetPositionY(), _switchPos.GetPositionZ(),
            _switchPos.GetOrientation());
        SetActive();
        if (_instance)
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        DoZoneInCombat(); // -> JustEngagedWith: engage line + abilities
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        // Switch / fusion events run even while the councillor is passive on a balcony.
        if (!_active)
        {
            while (uint32 eventId = _events.ExecuteEvent())
                ExecuteCommonEvent(eventId);
            return;
        }

        if (!UpdateVictim())
            return;

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (!ExecuteCommonEvent(eventId))
                ExecuteAbility(eventId);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

    bool ExecuteCommonEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_SWITCH_POSITIONS:
                SwitchPositions();
                return true;
            case EVENT_MOVE_TO_MIDDLE:
                Talk(SAY_FUSION);
                me->GetMotionMaster()->MovePoint(0, CouncilMiddlePos);
                return true;
            case EVENT_SPREAD_IMBUE:
                SpreadImbue();
                _events.Repeat(2s);
                return true;
            default:
                return false;
        }
    }

    // The players under Heart of Ice / Burning Blood imbue the players around them.
    void SpreadImbue()
    {
        uint32 source = sSpellMgr->GetSpellIdForDifficulty(ImbueSourceAura(), me);
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* carrier = ref.GetSource();
            if (!carrier || !carrier->IsAlive() || !carrier->HasAura(source))
                continue;

            for (auto const& ref2 : me->GetMap()->GetPlayers())
            {
                Player* other = ref2.GetSource();
                if (other && other->IsAlive() && other->IsWithinDist(carrier, ImbueSpreadRange))
                    me->AddAura(ImbueSpreadSpell(), other);
            }
        }
    }

protected:
    InstanceScript* _instance;
    EventMap _events;
    SummonList _summons;
    bool _startsOnFloor;
    Position _switchPos;
    Position _fusionPos;
    uint32 _explosionSpell;
    bool _active;
    bool _triggered;
};

struct npc_feludius : public npc_ascendant_councillor
{
    npc_feludius(Creature* creature) : npc_ascendant_councillor(creature, true, FeludiusBalconyPos,
        FeludiusFusionPos, SPELL_FROST_EXPLOSION_DND) { }

    uint32 ImbuedAttackerAura() const override { return SPELL_FLAME_IMBUED; }
    uint32 ImbueSourceAura() const override { return SPELL_HEART_OF_ICE; }
    uint32 ImbueSpreadSpell() const override { return SPELL_FROST_IMBUED; }

    void ScheduleAbilities() override
    {
        _events.ScheduleEvent(EVENT_HEART_OF_ICE, 15500ms);
        _events.ScheduleEvent(EVENT_HYDRO_LANCE, 8500ms);
    }

    void OnCouncillorAction(int32 action) override
    {
        if (action != ACTION_PREPARE_ULTIMATE_ABILITY || !_active)
            return;

        _events.ScheduleEvent(EVENT_WATER_BOMB, 2s);
        _events.ScheduleEvent(EVENT_GLACIATE, 15s);
    }

    void ExecuteAbility(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_GLACIATE:
                Talk(SAY_ABILITY);
                Talk(SAY_ANNOUNCE_ABILITY);
                DoCastAOE(SPELL_GLACIATE);
                break;
            case EVENT_HEART_OF_ICE:
                if (Player* target = SelectRandomEncounterPlayer(me, true))
                    DoCast(target, SPELL_HEART_OF_ICE);
                _events.Repeat(24s);
                break;
            case EVENT_WATER_BOMB:
                DoCastAOE(SPELL_WATER_BOMB);
                _events.ScheduleEvent(EVENT_WATER_BOMB_LAND, 2500ms);
                break;
            case EVENT_WATER_BOMB_LAND:
            {
                uint8 bombs = Is25ManRaid() ? 12 : 5;
                std::vector<Player*> players = GetEncounterPlayers(me, false);
                Acore::Containers::RandomResize(players, bombs);
                for (Player* player : players)
                    SummonDelayedTrigger(me, player->GetPosition(), SPELL_WATER_BOMB_TRIGGERED, 1500ms);
                for (uint8 i = uint8(players.size()); i < bombs; ++i)
                    SummonDelayedTrigger(me, RandomRoomPosition(RoomRadius), SPELL_WATER_BOMB_TRIGGERED, 1500ms);
                break;
            }
            case EVENT_HYDRO_LANCE:
                if (Player* target = SelectRandomEncounterPlayer(me, true))
                    DoCast(target, SPELL_HYDRO_LANCE);
                _events.Repeat(13s);
                break;
            default:
                break;
        }
    }
};

struct npc_ignacious : public npc_ascendant_councillor
{
    npc_ignacious(Creature* creature) : npc_ascendant_councillor(creature, true, IgnaciousBalconyPos,
        IgnaciousFusionPos, SPELL_FIRE_EXPLOSION_DND) { }

    uint32 ImbuedAttackerAura() const override { return SPELL_FROST_IMBUED; }
    uint32 ImbueSourceAura() const override { return SPELL_BURNING_BLOOD; }
    uint32 ImbueSpreadSpell() const override { return SPELL_FLAME_IMBUED; }

    void ScheduleAbilities() override
    {
        _events.ScheduleEvent(EVENT_FLAME_TORRENT, 8500ms);
        _events.ScheduleEvent(EVENT_BURNING_BLOOD, 30s);
    }

    void OnCouncillorAction(int32 action) override
    {
        if (action != ACTION_PREPARE_ULTIMATE_ABILITY || !_active)
            return;

        _events.ScheduleEvent(EVENT_INFERNO_LEAP, 500ms);
        _events.ScheduleEvent(EVENT_AEGIS_OF_FLAME, 16500ms);
    }

    void ExecuteAbility(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_AEGIS_OF_FLAME:
                DoCastSelf(SPELL_AEGIS_OF_FLAME);
                _events.ScheduleEvent(EVENT_RISING_FLAMES, 3500ms);
                break;
            case EVENT_RISING_FLAMES:
                Talk(SAY_ABILITY);
                Talk(SAY_ANNOUNCE_ABILITY);
                DoCastSelf(SPELL_RISING_FLAMES);
                break;
            case EVENT_FLAME_TORRENT:
                DoCastSelf(SPELL_FLAME_TORRENT);
                _events.Repeat(10s);
                break;
            case EVENT_BURNING_BLOOD:
                if (Player* target = SelectRandomEncounterPlayer(me, true))
                    DoCast(target, SPELL_BURNING_BLOOD);
                _events.Repeat(21s);
                break;
            case EVENT_INFERNO_LEAP:
                if (Player* target = SelectRandomEncounterPlayer(me, true))
                    DoCast(target, SPELL_INFERNO_LEAP, true);
                break;
            default:
                break;
        }
    }

    // Rising Flames lasts as long as Aegis of Flame holds.
    void UpdateAI(uint32 diff) override
    {
        uint32 aegisId = sSpellMgr->GetSpellIdForDifficulty(SPELL_AEGIS_OF_FLAME, me);
        if (me->HasAura(SPELL_RISING_FLAMES) && !me->HasAura(aegisId))
            me->RemoveAurasDueToSpell(SPELL_RISING_FLAMES);

        npc_ascendant_councillor::UpdateAI(diff);
    }
};

struct npc_arion : public npc_ascendant_councillor
{
    npc_arion(Creature* creature) : npc_ascendant_councillor(creature, false, ArionFloorPos, ArionFusionPos, 0) { }

    void ScheduleAbilities() override
    {
        _events.ScheduleEvent(EVENT_CALL_WINDS, 9300ms);
        _events.ScheduleEvent(EVENT_THUNDERSHOCK_PRE_WARNING, 55700ms);
        _events.ScheduleEvent(EVENT_LIGHTNING_ROD, 17900ms);
        _events.ScheduleEvent(EVENT_DISPERSE, 20500ms);
        if (IsHeroic())
            _events.ScheduleEvent(EVENT_STATIC_OVERLOAD, 19700ms);
    }

    void ExecuteAbility(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CALL_WINDS:
                Talk(SAY_ABILITY);
                DoCastSelf(SPELL_CALL_WINDS);
                _events.Repeat(31500ms);
                break;
            case EVENT_THUNDERSHOCK_PRE_WARNING:
                if (Creature* controller = GetController(_instance))
                    controller->AI()->Talk(SAY_ANNOUNCE_THUNDERSHOCK_WARNING);
                _events.ScheduleEvent(EVENT_THUNDERSHOCK, 10s);
                _events.Repeat(1min);
                break;
            case EVENT_THUNDERSHOCK:
                Talk(SAY_ANNOUNCE_ABILITY);
                DoCastAOE(SPELL_THUNDERSHOCK);
                break;
            case EVENT_LIGHTNING_ROD:
            {
                std::vector<Player*> players = GetEncounterPlayers(me, true);
                Acore::Containers::RandomResize(players, Is25ManRaid() ? 3 : 1);
                for (Player* player : players)
                    me->AddAura(SPELL_LIGHTNING_ROD, player);
                _events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 8s, 10s);
                _events.Repeat(19400ms);
                break;
            }
            case EVENT_CHAIN_LIGHTNING:
                for (auto const& ref : me->GetMap()->GetPlayers())
                {
                    Player* player = ref.GetSource();
                    if (!player || !player->IsAlive() || !player->HasAura(SPELL_LIGHTNING_ROD))
                        continue;
                    me->CastSpell(player, SPELL_CHAIN_LIGHTNING, true);
                    player->RemoveAurasDueToSpell(SPELL_LIGHTNING_ROD);
                }
                break;
            case EVENT_DISPERSE:
            {
                DoCastSelf(SPELL_DISPERSE);
                Position pos = RandomRoomPosition(RoomRadius - 6.0f);
                me->NearTeleportTo(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), me->GetOrientation());
                _events.ScheduleEvent(EVENT_LIGHTNING_BLAST, 2s);
                _events.Repeat(24s);
                break;
            }
            case EVENT_LIGHTNING_BLAST:
                if (Unit* victim = me->GetVictim())
                    DoCast(victim, SPELL_LIGHTNING_BLAST);
                break;
            case EVENT_STATIC_OVERLOAD:
                if (Player* target = SelectRandomEncounterPlayer(me, true))
                    me->AddAura(SPELL_STATIC_OVERLOAD, target);
                _events.Repeat(20s);
                break;
            default:
                break;
        }
    }
};

struct npc_terrastra : public npc_ascendant_councillor
{
    npc_terrastra(Creature* creature) : npc_ascendant_councillor(creature, false, TerrastraFloorPos,
        TerrastraFusionPos, 0) { }

    void ScheduleAbilities() override
    {
        _events.ScheduleEvent(EVENT_GRAVITY_WELL, 6900ms);
        _events.ScheduleEvent(EVENT_HARDEN_SKIN, 22700ms);
        _events.ScheduleEvent(EVENT_QUAKE_PRE_WARNING, 19200ms);
        _events.ScheduleEvent(EVENT_QUAKE, 27500ms);
        _events.ScheduleEvent(EVENT_ERUPTION, 9300ms);
        if (IsHeroic())
            _events.ScheduleEvent(EVENT_GRAVITY_CORE, 22700ms);
    }

    void ExecuteAbility(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_GRAVITY_WELL:
                if (Player* target = SelectRandomEncounterPlayer(me, true))
                    DoCast(target, SPELL_GRAVITY_WELL, true);
                _events.Repeat(17s);
                break;
            case EVENT_HARDEN_SKIN:
                DoCastSelf(SPELL_HARDEN_SKIN);
                _events.Repeat(43800ms);
                break;
            case EVENT_QUAKE:
                Talk(SAY_ANNOUNCE_ABILITY);
                Talk(SAY_ABILITY);
                DoCastAOE(SPELL_QUAKE);
                _events.ScheduleEvent(EVENT_QUAKE_PRE_WARNING, 59700ms);
                _events.Repeat(68s);
                break;
            case EVENT_QUAKE_PRE_WARNING:
                if (Creature* controller = GetController(_instance))
                    controller->AI()->Talk(SAY_ANNOUNCE_QUAKE_WARNING);
                break;
            case EVENT_ERUPTION:
                for (uint8 i = 0; i < 5; ++i)
                {
                    float angle = float(i) * float(2 * M_PI) / 5.0f;
                    Position pos = { me->GetPositionX() + std::cos(angle) * 10.0f,
                        me->GetPositionY() + std::sin(angle) * 10.0f, me->GetPositionZ(), angle };
                    me->SummonCreature(NPC_ERUPTION_TARGET, pos, TEMPSUMMON_TIMED_DESPAWN, 6000);
                }
                _events.Repeat(17s);
                break;
            case EVENT_GRAVITY_CORE:
                if (Player* target = SelectRandomEncounterPlayer(me, true))
                    me->AddAura(SPELL_GRAVITY_CORE, target);
                _events.Repeat(20s);
                break;
            default:
                break;
        }
    }
};

struct npc_elementium_monstrosity : public ScriptedAI
{
    npc_elementium_monstrosity(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()),
        _summons(creature), _instabilityTargets(1), _attacking(false) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        uint64 mergedHealth = 0;
        if (_instance)
        {
            for (uint32 data : CouncillorData)
            {
                if (Creature* councillor = _instance->GetCreature(data))
                {
                    if (councillor->IsAlive())
                        mergedHealth += councillor->GetHealth();
                    if (councillor->IsAIEnabled)
                        councillor->AI()->DoAction(ACTION_DESPAWN);
                }
            }
        }

        if (mergedHealth > 0 && mergedHealth < me->GetMaxHealth())
            me->SetHealth(uint32(mergedHealth));

        DoCastSelf(SPELL_TWILIGHT_EXPLOSION_DND, true);
        Talk(SAY_SUMMONED);
        me->SetReactState(REACT_PASSIVE);
        _events.ScheduleEvent(EVENT_ATTACK_PLAYERS, 3800ms);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoCastSelf(SPELL_CRYOGENIC_AURA, true);
        _events.ScheduleEvent(EVENT_ELECTRIC_INSTABILITY, 1500ms);
        _events.ScheduleEvent(EVENT_LAVA_SEED, 19700ms);
        _events.ScheduleEvent(EVENT_GRAVITY_CRUSH, 32900ms);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        _summons.DespawnAll();
        SendToController(_instance, ACTION_FINISH_ENCOUNTER);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        _summons.DespawnAll();
        SendToController(_instance, ACTION_STOP_ENCOUNTER);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY);
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void UpdateAI(uint32 diff) override
    {
        // The fusion pause: only the attack event runs, the rest waits.
        if (!_attacking)
        {
            _events.Update(diff);
            while (uint32 eventId = _events.ExecuteEvent())
            {
                if (eventId != EVENT_ATTACK_PLAYERS)
                {
                    _events.ScheduleEvent(eventId, 1s);
                    continue;
                }

                _attacking = true;
                me->SetReactState(REACT_AGGRESSIVE);
                DoZoneInCombat();
            }
            return;
        }

        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ELECTRIC_INSTABILITY:
                {
                    std::vector<Player*> players = GetEncounterPlayers(me, false);
                    Acore::Containers::RandomResize(players, _instabilityTargets);
                    for (Player* player : players)
                        DoCast(player, SPELL_ELECTRIC_INSTABILITY_DAMAGE, true);
                    if (++_instabilityTicks % 15 == 0 && _instabilityTargets < (Is25ManRaid() ? 10 : 5))
                        ++_instabilityTargets;
                    _events.Repeat(1s);
                    break;
                }
                case EVENT_LAVA_SEED:
                    Talk(SAY_LAVA_SEED);
                    DoCastSelf(SPELL_LAVA_SEED);
                    _events.ScheduleEvent(EVENT_LAVA_SEED_LAND, 2500ms);
                    _events.Repeat(21700ms);
                    break;
                case EVENT_LAVA_SEED_LAND:
                {
                    uint8 plumes = Is25ManRaid() ? 16 : 8;
                    for (uint8 i = 0; i < plumes; ++i)
                        me->SummonCreature(NPC_PLUME_STALKER, RandomRoomPosition(RoomRadius), TEMPSUMMON_TIMED_DESPAWN,
                            6000);
                    break;
                }
                case EVENT_GRAVITY_CRUSH:
                {
                    std::vector<Player*> players = GetEncounterPlayers(me, false);
                    Acore::Containers::RandomResize(players, Is25ManRaid() ? 3 : 1);
                    for (Player* player : players)
                        me->AddAura(SPELL_GRAVITY_CRUSH, player);
                    _events.Repeat(24s, 28s);
                    break;
                }
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    InstanceScript* _instance;
    EventMap _events;
    SummonList _summons;
    uint8 _instabilityTargets;
    bool _attacking;
    uint32 _instabilityTicks = 0;
};

// Arion's cyclone: wanders the room and lifts the players it touches (Swirling Winds, no longer Grounded).
// Terrastra's gravity well: slows and grounds the players in it (Grounded, no longer Swirling Winds).
struct npc_ascendant_council_helper : public ScriptedAI
{
    npc_ascendant_council_helper(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        _events.Reset();
        switch (me->GetEntry())
        {
            case NPC_VIOLENT_CYCLONE:
                _events.ScheduleEvent(EVENT_HELPER_MOVE, 1s);
                _events.ScheduleEvent(EVENT_HELPER_PULSE, 2300ms);
                break;
            case NPC_GRAVITY_WELL:
                DoCastSelf(SPELL_GRAVITY_WELL_PRE_VISUAL, true);
                _events.ScheduleEvent(EVENT_HELPER_ACTIVATE, 3400ms);
                break;
            case NPC_ERUPTION_TARGET:
                DoCastSelf(SPELL_ERUPTION_PRE_VISUAL, true);
                _events.ScheduleEvent(EVENT_HELPER_ACTIVATE, 3900ms);
                break;
            case NPC_PLUME_STALKER:
                DoCastSelf(SPELL_LAVA_SEED_DUMMY, true);
                _events.ScheduleEvent(EVENT_HELPER_ACTIVATE, 2s);
                break;
            default:
                break;
        }
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_HELPER_MOVE:
                    me->GetMotionMaster()->MovePoint(0, RandomRoomPosition(RoomRadius - 4.0f));
                    _events.Repeat(10s, 14s);
                    break;
                case EVENT_HELPER_ACTIVATE:
                    if (me->GetEntry() == NPC_GRAVITY_WELL)
                    {
                        DoCastSelf(SPELL_MAGNETIC_PULL_SLOW, true);
                        _events.ScheduleEvent(EVENT_HELPER_PULSE, 1s);
                    }
                    else if (me->GetEntry() == NPC_ERUPTION_TARGET)
                    {
                        if (TempSummon* summon = me->ToTempSummon())
                            if (Unit* terrastra = summon->GetSummonerUnit())
                                terrastra->CastSpell(me, SPELL_ERUPTION_DAMAGE, true);
                    }
                    else if (me->GetEntry() == NPC_PLUME_STALKER)
                        DoCastAOE(SPELL_LAVA_PLUME, true);
                    break;
                case EVENT_HELPER_PULSE:
                    Pulse();
                    _events.Repeat(1s);
                    break;
                default:
                    break;
            }
        }
    }

    void Pulse()
    {
        bool cyclone = me->GetEntry() == NPC_VIOLENT_CYCLONE;
        float range = cyclone ? HelperPulseRange : GravityWellRange;
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || !player->IsAlive() || !player->IsWithinDist(me, range))
                continue;

            if (cyclone)
            {
                player->RemoveAurasDueToSpell(SPELL_GROUNDED);
                me->AddAura(SPELL_SWIRLING_WINDS, player);
            }
            else
            {
                player->RemoveAurasDueToSpell(SPELL_SWIRLING_WINDS);
                me->AddAura(SPELL_GROUNDED, player);
            }
        }
    }

private:
    EventMap _events;
};

// 82746 - Glaciate: 10 % less damage per yard; freezes the Waterlogged.
class spell_feludius_glaciate : public SpellScript
{
    PrepareSpellScript(spell_feludius_glaciate);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WATERLOGGED, SPELL_FROZEN });
    }

    void ChangeDamage(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target)
            return;

        uint32 lossPct = std::min<uint32>(95, uint32(target->GetDistance(caster)) * GlaciateLossPctPerYard);
        SetHitDamage(GetHitDamage() - int32(CalculatePct(GetHitDamage(), lossPct)));
    }

    void FreezeTarget(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target || !target->HasAura(SPELL_WATERLOGGED))
            return;

        caster->CastSpell(target, SPELL_FROZEN, true);
        target->RemoveAurasDueToSpell(SPELL_WATERLOGGED);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_feludius_glaciate::ChangeDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        OnEffectHitTarget += SpellEffectFn(spell_feludius_glaciate::FreezeTarget, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 83067 - Thundershock: the Grounded are spared.
class spell_arion_thundershock : public SpellScript
{
    PrepareSpellScript(spell_arion_thundershock);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* object)
        {
            Unit* unit = object->ToUnit();
            return !unit || unit->HasAura(SPELL_GROUNDED);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_arion_thundershock::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 83565 - Quake: the players lifted by Swirling Winds are spared.
class spell_terrastra_quake : public SpellScript
{
    PrepareSpellScript(spell_terrastra_quake);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* object)
        {
            Unit* unit = object->ToUnit();
            return !unit || unit->HasAura(SPELL_SWIRLING_WINDS);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_terrastra_quake::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 83070 - Lightning Blast: only Arion's current target.
class spell_arion_lightning_blast : public SpellScript
{
    PrepareSpellScript(spell_arion_lightning_blast);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* victim = GetCaster() ? GetCaster()->GetVictim() : nullptr;
        targets.remove_if([victim](WorldObject* object) { return object != victim; });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_arion_lightning_blast::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_arion_lightning_blast::FilterTargets, EFFECT_1,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};
}

void AddSC_boss_ascendant_council()
{
    using namespace BastionOfTwilight;
    using namespace BastionOfTwilight::AscendantCouncil;
    RegisterBastionOfTwilightCreatureAI(boss_ascendant_council_controller);
    RegisterBastionOfTwilightCreatureAI(npc_feludius);
    RegisterBastionOfTwilightCreatureAI(npc_ignacious);
    RegisterBastionOfTwilightCreatureAI(npc_arion);
    RegisterBastionOfTwilightCreatureAI(npc_terrastra);
    RegisterBastionOfTwilightCreatureAI(npc_elementium_monstrosity);
    RegisterCreatureAIWithFactory(npc_ascendant_council_helper, GetBastionOfTwilightAI);
    RegisterSpellScript(spell_feludius_glaciate);
    RegisterSpellScript(spell_arion_thundershock);
    RegisterSpellScript(spell_terrastra_quake);
    RegisterSpellScript(spell_arion_lightning_blast);
}
