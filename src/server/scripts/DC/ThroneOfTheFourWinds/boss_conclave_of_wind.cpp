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

// DarkChaos downport of the Conclave of Wind (Anshal, Nezir, Rohash; Throne of the Four Winds), from CataTC 4.3.4.
// AC deltas vs the source:
//   * the three councillors share one base AI here (CataTC repeats the same code three times)
//   * Winds Pre-effect Warning (96508 / 85763 AuraScript) -> a 500 ms platform check: no living player within 65 yd
//                                          of a councillor's home for 3 s -> his Winds + teleport home; Winds end as
//                                          soon as a player is back on the platform
//   * Power Gain / Power Drain (89898 / 89840) -> the instance's energy counter (ACTION_CONCLAVE_AT_FULL_STRENGTH)
//   * Teleport To Center (89843 / 89844 + script) -> NearTeleportTo(home)
//   * Soothing Breeze (86205 force cast -> 86204 summon) -> Anshal summons 46246 on the creeper himself
//   * Toxic Spores (86290 force cast)    -> every creeper casts 86281 on itself (no condition rows needed)
//   * Wind Blast (86193 / 85480 / 93106 + the circling 19871 trigger) -> Rohash turns a full circle in 11 s and casts
//                                          the cone 85483 every 0.5 s
//   * Hurricane (84643 -> 86498 vehicle ride 86481 on the 46419 vehicles) -> 84643 stays (visual, damage, interrupt);
//                                          the players on Rohash's platform are thrown up and in every 3 s for 15 s
//                                          (Slipstream safe fall 87740)
//   * Storm Shield's SpellVisualKit 18812 (Cata kit) -> dropped, the spell's own visual stays
//   * Gather Strength: also ends on a 61 s timer if the 60 s cast's SpellHit never comes; the Conclave kill is run on
//                      the next AI update instead of inside DamageTaken
//   * Stay Chill / Wind Bosses All Dead (achievement credits 94119 / 88835) -> no spells here: KillConclave hands
//     the credits to the players directly (BE_SPELL_TARGET criteria of 4851 / 5122 / 5304)
//   * TC Register() syntax -> AC "+= ...Fn(...)" hook macros; RAID_MODE over std::array (the AC template returns a
//     reference)
//   * A raid of bots alone fights one councillor after the other (LeadBots in the instance script): the others wait
//     without Winds or spells, and one at 1 % stays there instead of gathering strength

#include "Containers.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "throne_of_the_four_winds.h"
#include <array>
#include <cmath>
#include <vector>

namespace ThroneOfTheFourWinds::ConclaveOfWind
{
enum Spells
{
    // Anshal
    SPELL_PRE_FIGHT_VISUAL_WEST         = 85537,
    SPELL_WITHERING_WINDS_DAMAGE        = 93168,
    SPELL_NURTURE                       = 85422,
    SPELL_ZEPHYR                        = 84638,
    SPELL_TOXIC_SPORES_AURA             = 86281,

    // Nezir
    SPELL_PRE_FIGHT_VISUAL_NORTH        = 85532,
    SPELL_CHILLING_WINDS_DAMAGE         = 93163,
    SPELL_PERMAFROST                    = 86082,
    SPELL_ICE_PATCH                     = 86122,
    SPELL_SLEET_STORM                   = 84644,

    // Rohash
    SPELL_PRE_FIGHT_VISUAL_EAST         = 85538,
    SPELL_DEAFENING_WINDS_DAMAGE        = 93166,
    SPELL_SLICING_GALE                  = 86182,
    SPELL_STORM_SHIELD                  = 93059,
    SPELL_SUMMON_TORNADOS               = 86192,
    SPELL_WIND_BLAST_EFFECT             = 85483,
    SPELL_HURRICANE                     = 84643,

    // Ravenous Creeper Trigger
    SPELL_NURTURE_VISUAL                = 85428,
    SPELL_NURTURE_SUMMON                = 85429
};

// 10N, 25N, 10H, 25H (CataTC RAID_MODE defines)
std::array<uint32, 4> const SpellDeafeningWinds = { 85573, 93190, 93191, 93192 };
std::array<uint32, 4> const SpellChillingWinds  = { 85578, 93147, 93148, 93149 };
std::array<uint32, 4> const SpellWitheringWinds = { 85576, 93181, 93182, 93183 };
std::array<uint32, 4> const SpellGatherStrength = { 86307, 101444, 101445, 101446 };
std::array<uint32, 4> const SpellWindChill      = { 84645, 93123, 93124, 93125 };

enum Events
{
    // Conclave of Wind
    EVENT_TELEPORT_TO_CENTER = 1,
    EVENT_REENGAGE_PLAYERS,
    EVENT_ULTIMATE,
    EVENT_GATHER_STRENGTH_END,

    // Anshal
    EVENT_SOOTHING_BREEZE,
    EVENT_NURTURE,
    EVENT_TOXIC_SPORES,

    // Nezir
    EVENT_WIND_CHILL,
    EVENT_PERMAFROST,
    EVENT_ICE_PATCH,

    // Rohash
    EVENT_SLICING_GALE,
    EVENT_STORM_SHIELD,
    EVENT_SUMMON_TORNADOS,
    EVENT_WIND_BLAST,
    EVENT_WIND_BLAST_TICK,
    EVENT_HURRICANE_TOSS,

    // Ravenous Creeper Trigger
    EVENT_SUMMON_RAVENOUS_CREEPER,

    // Ravenous Creeper
    EVENT_ATTACK_PLAYERS
};

enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_OUT_OF_RANGE                = 1,
    SAY_GATHER_STRENGTH             = 2,
    SAY_ANNOUNCE_GATHER_STRENGTH    = 3,
    SAY_SPECIAL_ABILITY             = 4,
    SAY_SLAY                        = 5,

    // Rohash
    SAY_ANNOUNCE_WIND_BLAST         = 6
};

uint32 const PlatformCheckIntervalMs = 500;
uint32 const StayChillStacks = 7;

// Cata's achievement credit spells, handed out without a spell (no such spells in this client)
uint32 const AchievementCreditWindBossesAllDead = 88835;
uint32 const AchievementCreditStayChill = 94119;
uint32 const NoNearbyPlayerDelayMs = 3000;
float const PlatformCheckHeight = 15.0f;
uint8 const WindBlastSteps = 22;            // 11 s at one cone every 0.5 s
uint8 const HurricaneTosses = 5;            // every 3 s for 15 s
float const HurricaneTossSpeedZ = 25.0f;
float const HurricaneTossFlightTime = 2.6f; // 2 * 25 / gravity
float const HurricaneInnerRadius = 10.0f;
Seconds const SoothingBreezeDuration = 30s;

// A collection of helpers that all creatures related to the encounter can access
namespace ConclaveHandler
{
    bool IsTargetOnPlatform(Position const& platform, Unit const* target)
    {
        return target->GetExactDist2d(&platform) < ConclavePlatformRadius;
    }

    bool HasPlayerOnPlatform(Creature const* councillor)
    {
        Position const& home = councillor->GetHomePosition();
        for (auto const& ref : councillor->GetMap()->GetPlayers())
        {
            Player const* player = ref.GetSource();
            if (!player || !player->IsAlive() || player->IsGameMaster())
                continue;

            if (IsTargetOnPlatform(home, player) && player->GetPositionZ() > home.GetPositionZ() - PlatformCheckHeight)
                return true;
        }

        return false;
    }

    // True when the other two councillors are gathering strength: then all three die.
    bool CanKillConclave(Creature* councillor)
    {
        InstanceScript* instance = councillor->GetInstanceScript();
        if (!instance)
            return false;

        uint8 weakenedCouncillorCount = 0;
        for (uint32 data : { DATA_ANSHAL, DATA_NEZIR, DATA_ROHASH })
        {
            Creature* other = instance->GetCreature(data);
            if (!other)
                return false;

            if (other != councillor && other->IsAIEnabled && other->AI()->GetData(DATA_IS_GATHERING_STRENGTH))
                ++weakenedCouncillorCount;
        }

        return weakenedCouncillorCount == 2;
    }

    // Stay Chill: every player in the raid carries at least 7 Wind Chill stacks
    bool RaidHasStayChillStacks(Map* map)
    {
        bool anyPlayer = false;
        for (auto const& ref : map->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || player->IsGameMaster())
                continue;

            anyPlayer = true;
            uint32 stacks = 0;
            for (uint32 spellId : SpellWindChill)
                stacks += player->GetAuraCount(spellId);

            if (stacks < StayChillStacks)
                return false;
        }

        return anyPlayer;
    }

    void KillConclave(Creature* councillor)
    {
        InstanceScript* instance = councillor->GetInstanceScript();
        if (!instance)
            return;

        // Before anyone dies: a councillor's JustDied takes Wind Chill off the players
        instance->DoUpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BE_SPELL_TARGET,
            AchievementCreditWindBossesAllDead);
        if (RaidHasStayChillStacks(councillor->GetMap()))
            instance->DoUpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BE_SPELL_TARGET, AchievementCreditStayChill);

        for (uint32 data : { DATA_ANSHAL, DATA_NEZIR, DATA_ROHASH })
            if (Creature* other = instance->GetCreature(data))
                if (other->IsAlive())
                    other->KillSelf();
    }
}

struct boss_conclave_councillor : public BossAI
{
    boss_conclave_councillor(Creature* creature, uint32 preFightVisual, std::array<uint32, 4> const& winds,
        uint32 djinnEffectData) : BossAI(creature, DATA_CONCLAVE_OF_WIND), _preFightVisual(preFightVisual),
        _winds(winds), _djinnEffectData(djinnEffectData)
    {
        Initialize();
    }

    void Initialize()
    {
        _isGatheringStrength = false;
        _inUltimate = false;
        _killRequested = false;
        _platformCheckTimer = PlatformCheckIntervalMs;
        _noNearbyPlayerTime = 0;
    }

    // The abilities a councillor opens with, and starts again after his ultimate / Gather Strength.
    virtual void ScheduleAbilities(bool reengage) = 0;
    virtual void DoUltimate() = 0;
    virtual void ExecuteCouncillorEvent(uint32 eventId) = 0;
    virtual bool MovesHomeOnWinds() const { return true; }
    virtual bool UsesMelee() const { return true; }

    uint32 WindsSpell() const { return RAID_MODE<uint32>(_winds[0], _winds[1], _winds[2], _winds[3]); }
    uint32 GatherStrengthSpell() const
    {
        return RAID_MODE<uint32>(SpellGatherStrength[0], SpellGatherStrength[1], SpellGatherStrength[2],
            SpellGatherStrength[3]);
    }

    // A raid of bots alone is busy with another councillor: this one waits, fresh or already down to 1 %.
    bool WaitsForBots() const
    {
        uint32 const turn = instance->GetData(DATA_CONCLAVE_BOT_TARGET);
        return turn && turn != me->GetEntry();
    }

    void Reset() override
    {
        _Reset();
        Initialize();
        me->SetReactState(REACT_PASSIVE);
        me->setPowerType(POWER_MANA);
        me->SetRegeneratingPower(false);
        me->SetMaxPower(POWER_MANA, CONCLAVE_MAX_ENERGY);
        me->SetPower(POWER_MANA, 0);
        DoCastSelf(_preFightVisual, true);
    }

    void AttackStart(Unit* who) override
    {
        if (who && ConclaveHandler::IsTargetOnPlatform(me->GetHomePosition(), who))
            BossAI::AttackStart(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        me->SetReactState(REACT_AGGRESSIVE);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        me->RemoveAurasDueToSpell(_preFightVisual);
        ScheduleAbilities(false);

        if (who && ConclaveHandler::IsTargetOnPlatform(me->GetHomePosition(), who))
            Talk(SAY_AGGRO);
    }

    void KilledUnit(Unit* killed) override
    {
        if (killed->IsPlayer())
            Talk(SAY_SLAY);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        _EnterEvadeMode(why);
        summons.DespawnAll();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->DespawnOnEvade(30s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        for (uint32 spellId : SpellWindChill)
            instance->DoRemoveAurasDueToSpellOnPlayers(spellId);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (_killRequested)
        {
            damage = 0;
            return;
        }

        if (!_isGatheringStrength && me->HealthBelowPctDamaged(1, damage))
        {
            if (ConclaveHandler::CanKillConclave(me))
            {
                _killRequested = true;
                damage = 0;
                return;
            }

            Talk(SAY_GATHER_STRENGTH);
            Talk(SAY_ANNOUNCE_GATHER_STRENGTH);
            me->InterruptNonMeleeSpells(true);
            me->AttackStop();
            me->SetReactState(REACT_PASSIVE);
            me->RemoveAurasDueToSpell(WindsSpell());
            events.Reset();
            _isGatheringStrength = true;
            _inUltimate = false;
            // Without the cast he does not heal up; the event only counts on if a person joins the bots.
            if (!instance->GetData(DATA_CONCLAVE_BOT_TARGET))
                DoCastSelf(GatherStrengthSpell());
            events.ScheduleEvent(EVENT_GATHER_STRENGTH_END, 61s);
        }

        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_CONCLAVE_AT_FULL_STRENGTH || _isGatheringStrength || WaitsForBots())
            return;

        me->InterruptNonMeleeSpells(true);
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        me->RemoveAurasDueToSpell(WindsSpell());
        Talk(SAY_SPECIAL_ABILITY);
        TeleportHome();
        events.Reset();
        _inUltimate = true;
        _noNearbyPlayerTime = 0;
        events.ScheduleEvent(EVENT_ULTIMATE, 2500ms);
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (_isGatheringStrength && spell->Id == GatherStrengthSpell())
            EndGatherStrength();
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    uint32 GetData(uint32 type) const override
    {
        if (type == DATA_IS_GATHERING_STRENGTH)
            return _isGatheringStrength ? 1 : 0;

        return 0;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_killRequested)
        {
            _killRequested = false;
            ConclaveHandler::KillConclave(me);
            return;
        }

        UpdateVictim();
        if (!me->IsEngaged() || WaitsForBots())
            return;

        events.Update(diff);
        UpdatePlatformCheck(diff);

        if (Unit* victim = me->GetVictim())
            if (!ConclaveHandler::IsTargetOnPlatform(me->GetHomePosition(), victim))
                me->AttackStop();

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_TELEPORT_TO_CENTER:
                    TeleportHome();
                    break;
                case EVENT_ULTIMATE:
                    DoUltimate();
                    if (GameObject* effect = instance->GetGameObject(_djinnEffectData))
                        effect->SetGoState(GO_STATE_ACTIVE);
                    events.ScheduleEvent(EVENT_REENGAGE_PLAYERS, 15s);
                    break;
                case EVENT_GATHER_STRENGTH_END:
                    if (_isGatheringStrength)
                    {
                        me->SetFullHealth();
                        EndGatherStrength();
                    }
                    break;
                case EVENT_REENGAGE_PLAYERS:
                    if (GameObject* effect = instance->GetGameObject(_djinnEffectData))
                        effect->SetGoState(GO_STATE_READY);
                    _inUltimate = false;
                    me->SetReactState(REACT_AGGRESSIVE);
                    ScheduleAbilities(true);
                    break;
                default:
                    ExecuteCouncillorEvent(eventId);
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (UsesMelee())
            DoMeleeAttackIfReady();
    }

protected:
    bool _inUltimate;

    void TeleportHome()
    {
        Position const& home = me->GetHomePosition();
        me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());
    }

private:
    uint32 _preFightVisual;
    std::array<uint32, 4> _winds;
    uint32 _djinnEffectData;
    bool _isGatheringStrength;
    bool _killRequested;
    uint32 _platformCheckTimer;
    uint32 _noNearbyPlayerTime;

    void EndGatherStrength()
    {
        _isGatheringStrength = false;
        events.CancelEvent(EVENT_GATHER_STRENGTH_END);
        events.ScheduleEvent(EVENT_REENGAGE_PLAYERS, 1ms);
    }

    void UpdatePlatformCheck(uint32 diff)
    {
        if (_platformCheckTimer > diff)
        {
            _platformCheckTimer -= diff;
            return;
        }

        _platformCheckTimer = PlatformCheckIntervalMs;
        if (_isGatheringStrength || _inUltimate)
            return;

        if (ConclaveHandler::HasPlayerOnPlatform(me))
        {
            _noNearbyPlayerTime = 0;
            me->RemoveAurasDueToSpell(WindsSpell());
            return;
        }

        _noNearbyPlayerTime += PlatformCheckIntervalMs;
        if (_noNearbyPlayerTime < NoNearbyPlayerDelayMs || me->HasAura(WindsSpell()))
            return;

        Talk(SAY_OUT_OF_RANGE);
        me->InterruptNonMeleeSpells(true);
        me->AttackStop();
        me->StopMoving();
        DoCastSelf(WindsSpell(), true);
        if (MovesHomeOnWinds())
            events.ScheduleEvent(EVENT_TELEPORT_TO_CENTER, 1s);
    }
};

struct boss_anshal : public boss_conclave_councillor
{
    boss_anshal(Creature* creature) : boss_conclave_councillor(creature, SPELL_PRE_FIGHT_VISUAL_WEST,
        SpellWitheringWinds, DATA_SKYWALL_DJIN_HEALING) { }

    void Reset() override
    {
        boss_conclave_councillor::Reset();
        _ravenousCreeperGUIDs.clear();
    }

    void JustSummoned(Creature* summon) override
    {
        boss_conclave_councillor::JustSummoned(summon);
        if (summon->GetEntry() == NPC_RAVENOUS_CREEPER)
            _ravenousCreeperGUIDs.push_back(summon->GetGUID());
    }

    void ScheduleAbilities(bool reengage) override
    {
        events.ScheduleEvent(EVENT_SOOTHING_BREEZE, reengage ? 16s : 15500ms);
        events.ScheduleEvent(EVENT_NURTURE, reengage ? 35s : 27s);
    }

    void DoUltimate() override
    {
        DoCastSelf(SPELL_ZEPHYR);
    }

    void ExecuteCouncillorEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SOOTHING_BREEZE:
            {
                std::vector<Creature*> creepers = GetLivingCreepers();
                if (!creepers.empty())
                {
                    Creature* creeper = Acore::Containers::SelectRandomContainerElement(creepers);
                    me->SummonCreature(NPC_SOOTHING_BREEZE, creeper->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                        uint32(Milliseconds(SoothingBreezeDuration).count()));
                }
                events.Repeat(31s, 33s);
                break;
            }
            case EVENT_NURTURE:
                me->StopMoving();
                DoCastSelf(SPELL_NURTURE);
                events.ScheduleEvent(EVENT_TOXIC_SPORES, 20500ms);
                break;
            case EVENT_TOXIC_SPORES:
                for (Creature* creeper : GetLivingCreepers())
                    creeper->CastSpell(creeper, SPELL_TOXIC_SPORES_AURA, true);
                events.Repeat(20s);
                break;
            default:
                break;
        }
    }

private:
    GuidVector _ravenousCreeperGUIDs;

    std::vector<Creature*> GetLivingCreepers()
    {
        std::vector<Creature*> creepers;
        GuidVector alive;
        for (ObjectGuid const& guid : _ravenousCreeperGUIDs)
        {
            if (Creature* creeper = ObjectAccessor::GetCreature(*me, guid))
            {
                alive.push_back(guid);
                if (creeper->IsAlive())
                    creepers.push_back(creeper);
            }
        }

        _ravenousCreeperGUIDs = std::move(alive);
        return creepers;
    }
};

struct boss_nezir : public boss_conclave_councillor
{
    boss_nezir(Creature* creature) : boss_conclave_councillor(creature, SPELL_PRE_FIGHT_VISUAL_NORTH,
        SpellChillingWinds, DATA_SKYWALL_DJIN_FROST) { }

    void ScheduleAbilities(bool /*reengage*/) override
    {
        events.ScheduleEvent(EVENT_WIND_CHILL, 11s);
        events.ScheduleEvent(EVENT_PERMAFROST, 12s);
        events.ScheduleEvent(EVENT_ICE_PATCH, 14s);
    }

    void DoUltimate() override
    {
        DoCastSelf(SPELL_SLEET_STORM);
    }

    void ExecuteCouncillorEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_WIND_CHILL:
                DoCastAOE(RAID_MODE<uint32>(SpellWindChill[0], SpellWindChill[1], SpellWindChill[2],
                    SpellWindChill[3]));
                events.Repeat(11s);
                break;
            case EVENT_PERMAFROST:
                if (Unit* target = me->GetVictim())
                {
                    if (ConclaveHandler::IsTargetOnPlatform(me->GetHomePosition(), target))
                    {
                        me->StopMoving();
                        DoCast(target, SPELL_PERMAFROST);
                    }
                }
                events.Repeat(12s);
                break;
            case EVENT_ICE_PATCH:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, ConclavePlatformRadius, true))
                    if (ConclaveHandler::IsTargetOnPlatform(me->GetHomePosition(), target))
                        DoCast(target, SPELL_ICE_PATCH);
                events.Repeat(14s);
                break;
            default:
                break;
        }
    }
};

struct boss_rohash : public boss_conclave_councillor
{
    boss_rohash(Creature* creature) : boss_conclave_councillor(creature, SPELL_PRE_FIGHT_VISUAL_EAST,
        SpellDeafeningWinds, DATA_SKYWALL_DJIN_TORNADO), _windBlastStep(0), _hurricaneToss(0)
    {
        me->SetCombatMovement(false);
    }

    bool MovesHomeOnWinds() const override { return false; }
    bool UsesMelee() const override { return false; }

    void JustSummoned(Creature* summon) override
    {
        boss_conclave_councillor::JustSummoned(summon);
        if (summon->GetEntry() == NPC_TORNADO)
        {
            summon->SetHomePosition(me->GetPosition());
            summon->GetMotionMaster()->MoveRandom(25.0f);
        }
    }

    void ScheduleAbilities(bool reengage) override
    {
        events.ScheduleEvent(EVENT_SLICING_GALE, 1s);
        events.ScheduleEvent(EVENT_SUMMON_TORNADOS, reengage ? 17s : 8s);
        events.ScheduleEvent(EVENT_WIND_BLAST, reengage ? 5s : 32500ms);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_STORM_SHIELD, reengage ? 37500ms : 30100ms);
    }

    void DoUltimate() override
    {
        DoCastSelf(SPELL_HURRICANE);
        _hurricaneToss = 0;
        events.ScheduleEvent(EVENT_HURRICANE_TOSS, 500ms);

        for (ObjectGuid const& guid : summons)
            if (Creature* creature = ObjectAccessor::GetCreature(*me, guid))
                if (creature->GetEntry() == NPC_TORNADO)
                    creature->DespawnOrUnsummon(4500ms);
    }

    void ExecuteCouncillorEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SLICING_GALE:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, ConclavePlatformRadius, true))
                    DoCast(target, SPELL_SLICING_GALE);
                events.Repeat(2100ms);
                break;
            case EVENT_STORM_SHIELD:
                if (me->GetPower(POWER_MANA) >= 30)
                    DoCastSelf(SPELL_STORM_SHIELD);
                else
                    events.Repeat(1s);
                break;
            case EVENT_SUMMON_TORNADOS:
                DoCastSelf(SPELL_SUMMON_TORNADOS);
                break;
            case EVENT_WIND_BLAST:
                Talk(SAY_ANNOUNCE_WIND_BLAST);
                me->InterruptNonMeleeSpells(false);
                me->AttackStop();
                me->SetReactState(REACT_PASSIVE);
                _windBlastStep = 0;
                _windBlastAngle = me->GetOrientation();
                events.RescheduleEvent(EVENT_SLICING_GALE, 12s);
                events.ScheduleEvent(EVENT_WIND_BLAST_TICK, 500ms);
                events.Repeat(60s);
                break;
            case EVENT_WIND_BLAST_TICK:
                // A full clockwise turn, one cone every half second.
                _windBlastAngle = Position::NormalizeOrientation(_windBlastAngle - 2.0f * float(M_PI) / WindBlastSteps);
                me->SetFacingTo(_windBlastAngle);
                me->SetOrientation(_windBlastAngle);
                DoCastAOE(SPELL_WIND_BLAST_EFFECT, true);
                if (++_windBlastStep < WindBlastSteps)
                    events.Repeat(500ms);
                else if (!_inUltimate)
                    me->SetReactState(REACT_AGGRESSIVE);
                break;
            case EVENT_HURRICANE_TOSS:
                TossHurricanePlayers();
                if (++_hurricaneToss < HurricaneTosses)
                    events.Repeat(3s);
                break;
            default:
                break;
        }
    }

private:
    uint8 _windBlastStep;
    float _windBlastAngle = 0.0f;
    uint8 _hurricaneToss;

    // Cata's Hurricane carries everyone on the platform around Rohash for 15 s: here they are thrown up and in.
    void TossHurricanePlayers()
    {
        Position const& home = me->GetHomePosition();
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || !player->IsAlive() || player->IsGameMaster())
                continue;

            if (!ConclaveHandler::IsTargetOnPlatform(home, player) ||
                player->GetPositionZ() < home.GetPositionZ() - PlatformCheckHeight)
                continue;

            float const dist = player->GetExactDist2d(&home);
            float const speedXY = std::max(0.0f, dist - HurricaneInnerRadius) / HurricaneTossFlightTime;
            float const angle = home.GetAngle(player);
            player->AddAura(SPELL_SLIPSTREAM_SAFE_FALL, player);
            // KnockbackFrom pushes away from the point: put it behind the player so he goes towards Rohash.
            player->KnockbackFrom(player->GetPositionX() + std::cos(angle), player->GetPositionY() + std::sin(angle),
                speedXY, HurricaneTossSpeedZ);
        }
    }
};

struct npc_conclave_of_wind_ravenous_creeper_trigger : public ScriptedAI
{
    npc_conclave_of_wind_ravenous_creeper_trigger(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_NURTURE_VISUAL);
        _events.ScheduleEvent(EVENT_SUMMON_RAVENOUS_CREEPER, 8250ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
            if (eventId == EVENT_SUMMON_RAVENOUS_CREEPER)
                DoCastSelf(SPELL_NURTURE_SUMMON, true);
    }

private:
    EventMap _events;
};

struct npc_conclave_of_wind_ravenous_creeper : public ScriptedAI
{
    npc_conclave_of_wind_ravenous_creeper(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        _events.ScheduleEvent(EVENT_ATTACK_PLAYERS, 1500ms);
    }

    void AttackStart(Unit* who) override
    {
        if (who && ConclaveHandler::IsTargetOnPlatform(AnshalPlatformPos, who))
            ScriptedAI::AttackStart(who);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == EVENT_ATTACK_PLAYERS)
            {
                me->SetReactState(REACT_AGGRESSIVE);
                DoZoneInCombat(nullptr, 600.0f);
            }
        }

        // Passive for its first moments: hit in that time, UpdateVictim() is true without a victim.
        if (!UpdateVictim() || !me->GetVictim())
            return;

        if (!ConclaveHandler::IsTargetOnPlatform(AnshalPlatformPos, me->GetVictim()))
        {
            me->AttackStop();
            return;
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
};

// 85573 / 85576 / 85578 and their raid-mode twins: the Winds' damage grows every tick.
class spell_conclave_of_wind_winds : public AuraScript
{
    PrepareAuraScript(spell_conclave_of_wind_winds);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WITHERING_WINDS_DAMAGE, SPELL_CHILLING_WINDS_DAMAGE,
            SPELL_DEAFENING_WINDS_DAMAGE });
    }

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        Unit* owner = GetUnitOwner();
        int32 damage = int32(std::min<uint32>(1500 * aurEff->GetTickNumber(), 150000));
        uint32 spellId = 0;
        switch (owner->GetEntry())
        {
            case BOSS_ANSHAL:
                spellId = SPELL_WITHERING_WINDS_DAMAGE;
                break;
            case BOSS_NEZIR:
                spellId = SPELL_CHILLING_WINDS_DAMAGE;
                break;
            case BOSS_ROHASH:
                spellId = SPELL_DEAFENING_WINDS_DAMAGE;
                break;
            default:
                break;
        }

        if (spellId)
            owner->CastCustomSpell(owner, spellId, &damage, nullptr, nullptr, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_conclave_of_wind_winds::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 86367 and its raid-mode twins: Sleet Storm's damage is split among the targets.
class spell_conclave_of_wind_sleet_storm : public SpellScript
{
    PrepareSpellScript(spell_conclave_of_wind_sleet_storm);

    bool Load() override
    {
        _targetCount = 0;
        return true;
    }

    void CountTargets(std::list<WorldObject*>& targets)
    {
        _targetCount = uint32(targets.size());
    }

    void SplitDamage()
    {
        if (_targetCount)
            SetHitDamage(GetHitDamage() / int32(_targetCount));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_conclave_of_wind_sleet_storm::CountTargets,
            EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        OnHit += SpellHitFn(spell_conclave_of_wind_sleet_storm::SplitDamage);
    }

private:
    uint32 _targetCount;
};
}

void AddSC_boss_conclave_of_wind()
{
    using namespace ThroneOfTheFourWinds;
    using namespace ThroneOfTheFourWinds::ConclaveOfWind;
    RegisterThroneOfTheFourWindsCreatureAI(boss_anshal);
    RegisterThroneOfTheFourWindsCreatureAI(boss_nezir);
    RegisterThroneOfTheFourWindsCreatureAI(boss_rohash);
    RegisterThroneOfTheFourWindsCreatureAI(npc_conclave_of_wind_ravenous_creeper_trigger);
    RegisterThroneOfTheFourWindsCreatureAI(npc_conclave_of_wind_ravenous_creeper);
    RegisterSpellScript(spell_conclave_of_wind_winds);
    RegisterSpellScript(spell_conclave_of_wind_sleet_storm);
}
