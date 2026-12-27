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

// DarkChaos downport of Al'Akir (Throne of the Four Winds), from CataTC 4.3.4.
// AC deltas vs the source:
//   * Lightning Strike (91327 force cast -> 91326 script on the 48977 trigger) -> Al'Akir turns the trigger towards a
//                                          random player and makes it cast 88238 itself (heroic: a 50254 chain caster
//                                          that repeats 88238 every second for 5 s). 88238 / 88214 keep their scripts.
//   * Squall Line (88781 / 91104 vehicles 47034 / 48852, 8 seated 48854 / 48855, control vehicle 87856) -> ten
//                                          tornadoes on a radial line (20-65 yd, two adjacent slots left out as the
//                                          gap) circling Al'Akir in 45 s, alternately clockwise. Each wears Cata's
//                                          pre-visual 87652 for 5 s, then 87621, whose 350 ms contact spell 87855 is
//                                          scripted here: the caught player gets 87856's damage aura (not the vehicle
//                                          ride) and is tossed towards Al'Akir.
//   * Ice Storm (46734 pinging the 46766 ring and charging with 87103) -> the 46734 storm circles Al'Akir for 16 s;
//                                          its patches (46973) last 20 s. 87470's force cast becomes an aura from the
//                                          patch (AC's force cast would make the player own the DoT).
//   * Phase 3 (Relentless Storm vehicles 47806 / 47807, 89528 / 89527 / 89661 / 89104) -> players are thrown up
//                                          (Slipstream safe fall 87740) and after 2.5 s put into the storm with Eye of
//                                          the Storm (82724, SPELL_AURA_FLY); the instance poll keeps them there.
//                                          The centre platform stays solid (GO 207737 is not spawned, see the port
//                                          notes), so the poll sends anyone who lands on it back up.
//   * Lightning Clouds (89639 -> 89628 -> 89565) -> every 15 s Al'Akir summons a 48190 cloud at a random player's
//                                          altitude; the clouds and their extra visuals are summoned directly.
//   * Slipstreams' vehicle throw (PassengerThrowEvent) -> npc_totfw_slipstream (throne_of_the_four_winds.cpp)
//   * Heart of Wind chest (95386 -> GO 207891-207894) -> 95386 is not in this client: JustDied summons the chest
//                                          for the difficulty at his home position himself (he stands on the inner
//                                          disc of his platform, z 191, and never rises; Serenity 89750 lets everyone
//                                          fly to it after the kill). The loot is the chest's, his corpse has none.
//   * Four Play (achievement 5305, criteria 16011) -> achievement_four_play: he dies under Feedback
//   * Fixate OnHit Passive (92039 -> 92041) -> CataTC has no script for 92041's script effect: here the player he
//                                          hits casts 92040 (a 10 s taunt) back at him, as the effect's base points say
//   * Override lights 2768 / 2810 -> not used (Cata Light ids)
//   * TC Register() syntax -> AC "+= ...Fn(...)" hook macros; CastSpell(Position) -> CastSpell(x, y, z);
//     Trinity::Containers -> Acore::Containers; _DespawnAtEvade() -> Creature::DespawnOnEvade(30s)

#include "AchievementCriteriaScript.h"
#include "Containers.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "throne_of_the_four_winds.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace ThroneOfTheFourWinds::Alakir
{
enum Spells
{
    // Al'Akir
    SPELL_WIND_BURST                        = 87770,
    SPELL_ICE_STORM                         = 88239,
    SPELL_ELECTROCUTE                       = 88427,
    SPELL_STORMLING                         = 88272,
    SPELL_RELENTLESS_STORM_CHANNEL          = 88875,
    SPELL_WIND_BURST_PERIODIC               = 89638,
    SPELL_LIGHTNING_ROD_PERIODIC            = 89690,
    SPELL_STATIC_SHOCK                      = 87873,
    SPELL_LIGHTNING                         = 89644,
    SPELL_TOO_CLOSE_KNOCKBACK               = 90658,

    // Lightning Strike Trigger
    SPELL_LIGHTNING_STRIKE_PERIODIC         = 88238,

    // Lightning Strike Trigger (Heroic Chain-Caster)
    SPELL_LIGHTNING_STRIKE_DAMAGE           = 88214,
    SPELL_LIGHTNING_STRIKE_VISUAL           = 88230,

    // Ice Storm
    SPELL_ICE_STORM_PRE_VISUAL              = 87472,
    SPELL_ICE_STORM_AURA                    = 87469,
    SPELL_ICE_STORM_DAMAGE                  = 91020,

    // Squall Line
    SPELL_SQUALL_LINE_PRE_VISUAL            = 87652,
    SPELL_SQUALL_LINE_VISUAL                = 87621,
    SPELL_SQUALL_LINE_RIDE                  = 87856,

    // Stormling Pre-effect
    SPELL_STORMLING_PRE_EFFECT_VISUAL       = 87913,
    SPELL_STORMLING_SUMMON                  = 87914,

    // Stormling
    SPELL_FEEDBACK                          = 87904,

    // World Trigger (Infinite AOI)
    SPELL_RELENTLESS_STORM_VISUAL           = 88866,

    // Lightning Clouds
    SPELL_LIGHTNING_CLOUDS_PERIODIC_DAMAGE  = 89587,

    // Heroic Lightning
    SPELL_LIGHTNING_DAMAGE                  = 89641
};

std::array<uint32, 4> const SpellAcidRain       = { 88290, 101451, 101452, 101453 };
std::array<uint32, 4> const SpellFeedbackAll    = { 87904, 101458, 101459, 101460 };

// Heart of Wind, 10N / 25N / 10H / 25H (Cata's 95386 summons it; the loot is gameobject_loot_template 35876 / 36330 /
// 35880 / 36328)
std::array<uint32, 4> const GoHeartOfWind       = { 207891, 207892, 207893, 207894 };
uint32 const HeartOfWindLifetime                = 7 * DAY;
std::array<uint32, 4> const SpellAcidRainDamage = { 88301, 93279, 93280, 93281 };

enum Texts
{
    SAY_CONCLAVE_OF_WIND_DEFEATED   = 0,
    SAY_AGGRO                       = 1,
    SAY_ANNOUNCE_WIND_BURST         = 2,
    SAY_SQUALL_LINE                 = 3,
    SAY_PHASE_TWO                   = 4,
    SAY_SUMMON_STORMLING            = 5,
    SAY_PHASE_THREE                 = 6,
    SAY_SLAY                        = 7,
    SAY_DEATH                       = 8
};

enum Events
{
    // Al'Akir
    EVENT_WIND_BURST = 1,
    EVENT_LIGHTNING_STRIKE,
    EVENT_ICE_STORM,
    EVENT_SQUALL_LINE,
    EVENT_SUMMON_STORMLING,
    EVENT_RELENTLESS_STORM_LIFT,
    EVENT_EYE_OF_THE_STORM,
    EVENT_WIND_BURST_PERIODIC,
    EVENT_LIGHTNING_CLOUDS,
    EVENT_LIGHTNING_ROD_PERIODIC,
    EVENT_LIGHTNING_PERIODIC,
    EVENT_STATIC_SHOCK,
    EVENT_BERSERK,

    // Stormling
    EVENT_ATTACK_PLAYERS
};

enum Phases
{
    PHASE_ONE   = 1,
    PHASE_TWO   = 2,
    PHASE_THREE = 3
};

enum Data
{
    DATA_PRIMARY_LIGHTNING_STRIKE_TARGET = 0
};

enum SummonGroups
{
    SUMMON_GROUP_SLIPSTREAM = 0
};

// Squall Line: ten slots on a radial line, two adjacent ones left out as the gap.
uint8 const SquallLineSlots = 10;
float const SquallLineInnerRadius = 20.0f;
float const SquallLineSlotSpacing = 5.0f;
float const SquallLineZ = 191.2f;
uint8 const SquallLineCircleSteps = 24;
Milliseconds const SquallLineLapTime = 45s;
Milliseconds const SquallLineLifetime = 45s;
Milliseconds const SquallLinePreVisualTime = 5s;

Milliseconds const IceStormMoveTime = 16s;
Milliseconds const IcePatchLifetime = 20s;
Milliseconds const ChainCasterLifetime = 5s;

float const LightningStrikeConeAngle = float(M_PI / 3);
float const LightningStrikeVisualDistance = 75.0f;
float const LightningCloudsAltitudeRange = 10.0f;
float const LightningRodAltitudeRange = 5.0f;

Position const LightningCloudBottomPos = { -49.84375f, 815.3073f, 166.7302f };

std::array<Position, 48> const LightningCloudsExtraVisualsBottomPositions =
{ {
    { -77.03298f, 827.9858f, 166.7302f }, { -104.2222f, 840.6644f, 166.7302f }, { -131.4114f, 853.343f, 166.7302f },
    { -60.10435f, 843.4981f, 166.7302f }, { -70.36495f, 871.6888f, 166.7302f }, { -80.62555f, 899.8796f, 166.7302f },
    { -37.1652f, 842.4965f, 166.7302f }, { -24.48665f, 869.6858f, 166.7302f }, { -11.8081f, 896.875f, 166.7302f },
    { -21.65297f, 825.5679f, 166.7302f }, { 6.537807f, 835.8285f, 166.7302f }, { 34.72858f, 846.0891f, 166.7302f },
    { -22.65452f, 802.6288f, 166.7302f }, { 4.534714f, 789.9502f, 166.7302f }, { 31.72395f, 777.2717f, 166.7302f },
    { -39.58315f, 787.1165f, 166.7302f }, { -29.32254f, 758.9258f, 166.7302f }, { -19.06194f, 730.735f, 166.7302f },
    { -62.5223f, 788.1181f, 166.7302f }, { -75.20085f, 760.9288f, 166.7302f }, { -87.87939f, 733.7396f, 166.7302f },
    { -78.03453f, 805.0467f, 166.7302f }, { -106.2253f, 794.7861f, 166.7302f }, { -134.4161f, 784.5255f, 166.7302f },
    { -79.80264f, 816.8774f, 181.3786f }, { -109.7615f, 818.4474f, 181.3786f }, { -139.7204f, 820.0176f, 181.3786f },
    { -69.91766f, 837.6017f, 181.3786f }, { -89.99158f, 859.896f, 181.3786f }, { -110.0655f, 882.1904f, 181.3786f },
    { -48.27367f, 845.2662f, 181.3786f }, { -46.70358f, 875.2251f, 181.3786f }, { -45.1335f, 905.184f, 181.3786f },
    { -27.5494f, 835.3812f, 181.3786f }, { -5.255058f, 855.4551f, 181.3786f }, { 17.03929f, 875.5291f, 181.3786f },
    { -19.88486f, 813.7372f, 181.3786f }, { 10.07402f, 812.1671f, 181.3786f }, { 40.03291f, 810.597f, 181.3786f },
    { -29.76983f, 793.0129f, 181.3786f }, { -9.695915f, 770.7186f, 181.3786f }, { 10.378f, 748.4243f, 181.3786f },
    { -51.41383f, 785.3484f, 181.3786f }, { -52.98391f, 755.3895f, 181.3786f }, { -54.55399f, 725.4307f, 181.3786f },
    { -72.13809f, 795.2334f, 181.3786f }, { -94.43243f, 775.1595f, 181.3786f }, { -116.7268f, 755.0856f, 181.3786f }
} };

// x / y of the 24 extra visuals around a Lightning Clouds summon (their z is the cloud's).
std::array<Position, 24> const LightningCloudsExtraVisualsPositions =
{ {
    { -49.64583f, 845.0816f }, { -49.64584f, 875.0816f }, { -49.64584f, 905.0816f }, { -28.43263f, 836.2948f },
    { -7.219425f, 857.508f }, { 13.99378f, 878.7212f }, { -19.64583f, 815.0816f }, { 10.35417f, 815.0816f },
    { 40.35417f, 815.0816f }, { -28.43263f, 793.8684f }, { -7.219421f, 772.6552f }, { 13.99378f, 751.442f },
    { -49.64583f, 785.0816f }, { -49.64584f, 755.0816f }, { -49.64584f, 725.0816f }, { -70.85904f, 793.8684f },
    { -92.07224f, 772.6552f }, { -113.2854f, 751.442f }, { -79.64583f, 815.0816f }, { -109.6458f, 815.0816f },
    { -139.6458f, 815.0816f }, { -70.85904f, 836.2948f }, { -92.07225f, 857.508f }, { -113.2855f, 878.7212f }
} };

uint32 GetSpellIdForDifficulty(uint32 spellId, WorldObject const* caster)
{
    if (SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId))
        if (SpellInfo const* difficultyInfo = sSpellMgr->GetSpellForDifficultyFromSpell(spellInfo, caster))
            return difficultyInfo->Id;

    return spellId;
}

struct boss_alakir : public BossAI
{
    boss_alakir(Creature* creature) : BossAI(creature, DATA_ALAKIR), _useLeftSquallLine(true)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    uint32 AcidRainSpell() const
    {
        return RAID_MODE<uint32>(SpellAcidRain[0], SpellAcidRain[1], SpellAcidRain[2], SpellAcidRain[3]);
    }

    uint32 AcidRainDamageSpell() const
    {
        return RAID_MODE<uint32>(SpellAcidRainDamage[0], SpellAcidRainDamage[1], SpellAcidRainDamage[2],
            SpellAcidRainDamage[3]);
    }

    void Reset() override
    {
        _Reset();
        _primaryLightningStrikeTarget.Clear();
        me->SetReactState(REACT_PASSIVE);
        instance->SetData(DATA_ALAKIR_PHASE, ALAKIR_PHASE_NONE);
        DoCastSelf(SPELL_TOO_CLOSE_KNOCKBACK, true);

        if (instance->GetBossState(DATA_CONCLAVE_OF_WIND) == DONE)
            me->SummonCreatureGroup(SUMMON_GROUP_SLIPSTREAM);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        me->SetReactState(REACT_AGGRESSIVE);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        instance->SetData(DATA_ALAKIR_PHASE, ALAKIR_PHASE_ONE);

        events.SetPhase(PHASE_ONE);
        events.ScheduleEvent(EVENT_WIND_BURST, 23s, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_LIGHTNING_STRIKE, 9s, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_ICE_STORM, 5s, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_SQUALL_LINE, 10s);
        events.ScheduleEvent(EVENT_BERSERK, 10min);

        if (IsHeroic())
            events.ScheduleEvent(EVENT_STATIC_SHOCK, 5s, 0, PHASE_ONE);

        summons.DespawnEntry(NPC_SLIPSTREAM);
    }

    void KilledUnit(Unit* killed) override
    {
        if (killed->IsPlayer())
            Talk(SAY_SLAY);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        _EnterEvadeMode(why);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        instance->DoRemoveAurasDueToSpellOnPlayers(AcidRainDamageSpell());
        summons.DespawnAll();

        if (Creature* worldTrigger = instance->GetCreature(DATA_WORLD_TRIGGER_INFINITE_AOI))
            worldTrigger->RemoveAllAuras();

        me->DespawnOnEvade(30s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        instance->DoRemoveAurasDueToSpellOnPlayers(AcidRainDamageSpell());
        instance->DoCastSpellOnPlayers(SPELL_SERENITY);
        _JustDied();
        SummonHeartOfWind();

        if (Creature* worldTrigger = instance->GetCreature(DATA_WORLD_TRIGGER_INFINITE_AOI))
            worldTrigger->RemoveAllAuras();

        me->SetDisableGravity(false);
        me->SetCanFly(false);
        me->GetMotionMaster()->MoveFall();
    }

    void SummonHeartOfWind()
    {
        Position const& home = me->GetHomePosition();
        uint32 const chestEntry = RAID_MODE<uint32>(GoHeartOfWind[0], GoHeartOfWind[1], GoHeartOfWind[2],
            GoHeartOfWind[3]);
        GameObject* chest = me->SummonGameObject(chestEntry, home.GetPositionX(), home.GetPositionY(),
            home.GetPositionZ(), home.GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f, HeartOfWindLifetime);
        if (!chest)
            return;

        // The chest outlives the corpse, despawns once looted and is for the group that killed him
        me->RemoveGameObject(chest, false);
        chest->SetSpellId(1);
        chest->SetLootRecipient(me);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_CONCLAVE_DEFEATED)
        {
            Talk(SAY_CONCLAVE_OF_WIND_DEFEATED);
            me->SummonCreatureGroup(SUMMON_GROUP_SLIPSTREAM);
        }
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (events.IsInPhase(PHASE_ONE) && me->HealthBelowPctDamaged(80, damage))
            EnterPhaseTwo();
        else if (events.IsInPhase(PHASE_TWO) && me->HealthBelowPctDamaged(25, damage))
            EnterPhaseThree();
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);

        switch (summon->GetEntry())
        {
            case NPC_ICE_STORM:
                summon->CastSpell(summon, SPELL_ICE_STORM_PRE_VISUAL, true);
                summon->m_Events.AddEventAtOffset([summon]()
                {
                    summon->CastSpell(summon, SPELL_ICE_STORM_AURA, true);
                }, 3500ms);
                summon->DespawnOrUnsummon(IcePatchLifetime);
                break;
            case NPC_SQUALL_LINE_SW:
            case NPC_SQUALL_LINE_SE:
                summon->AddAura(SPELL_SQUALL_LINE_PRE_VISUAL, summon);
                summon->m_Events.AddEventAtOffset([summon]()
                {
                    summon->AddAura(SPELL_SQUALL_LINE_VISUAL, summon);
                }, SquallLinePreVisualTime);
                break;
            case NPC_STORMLING_PRE_EFFECT:
                summon->CastSpell(summon, SPELL_STORMLING_PRE_EFFECT_VISUAL, true);
                summon->m_Events.AddEventAtOffset([summon]()
                {
                    summon->CastSpell(summon, SPELL_STORMLING_SUMMON, true);
                }, 3500ms);
                break;
            case NPC_LIGHTNING_CLOUDS_BOTTOM:
                summon->m_Events.AddEventAtOffset([summon]()
                {
                    summon->CastSpell(summon, SPELL_LIGHTNING_CLOUDS_PERIODIC_DAMAGE, true);
                }, 5s);
                break;
            case NPC_LIGHTNING_CLOUDS:
                summon->m_Events.AddEventAtOffset([summon]()
                {
                    summon->CastSpell(summon, SPELL_LIGHTNING_CLOUDS_PERIODIC_DAMAGE, true);
                }, 5s);
                for (Position const& pos : LightningCloudsExtraVisualsPositions)
                    DoSummon(NPC_LIGHTNING_CLOUDS_EXTRA_VISUALS, Position(pos.GetPositionX(), pos.GetPositionY(),
                        summon->GetPositionZ()), 0, TEMPSUMMON_MANUAL_DESPAWN);
                break;
            default:
                break;
        }
    }

    ObjectGuid GetGUID(int32 type) const override
    {
        if (type == DATA_PRIMARY_LIGHTNING_STRIKE_TARGET)
            return _primaryLightningStrikeTarget;

        return ObjectGuid::Empty;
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
                case EVENT_WIND_BURST:
                    Talk(SAY_ANNOUNCE_WIND_BURST);
                    DoCastAOE(SPELL_WIND_BURST);
                    events.Repeat(26s);
                    break;
                case EVENT_LIGHTNING_STRIKE:
                    DoLightningStrike();
                    events.Repeat(8s);
                    break;
                case EVENT_ICE_STORM:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, AlakirPlatformRadius, true))
                        DoCast(target, SPELL_ICE_STORM);
                    events.Repeat(16s);
                    break;
                case EVENT_SQUALL_LINE:
                    if (events.IsInPhase(PHASE_ONE))
                        Talk(SAY_SQUALL_LINE);
                    SummonSquallLine(_useLeftSquallLine);
                    _useLeftSquallLine = !_useLeftSquallLine;
                    events.Repeat(31s);
                    break;
                case EVENT_SUMMON_STORMLING:
                    Talk(SAY_SUMMON_STORMLING);
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                        DoCast(target, SPELL_STORMLING);
                    events.Repeat(20s);
                    break;
                case EVENT_RELENTLESS_STORM_LIFT:
                    for (auto const& ref : me->GetMap()->GetPlayers())
                    {
                        Player* player = ref.GetSource();
                        if (!player || !player->IsAlive() || player->IsGameMaster())
                            continue;

                        player->AddAura(SPELL_SLIPSTREAM_SAFE_FALL, player);
                        player->KnockbackFrom(player->GetPositionX(), player->GetPositionY(), 0.0f, 30.0f);
                    }
                    break;
                case EVENT_EYE_OF_THE_STORM:
                    for (auto const& ref : me->GetMap()->GetPlayers())
                    {
                        Player* player = ref.GetSource();
                        if (!player || !player->IsAlive() || player->IsGameMaster())
                            continue;

                        Position const pos = GetRelentlessStormPosition();
                        player->AddAura(SPELL_EYE_OF_THE_STORM, player);
                        player->AddAura(SPELL_SLIPSTREAM_SAFE_FALL, player);
                        player->NearTeleportTo(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(),
                            pos.GetOrientation());
                    }
                    // From here the instance poll keeps the aura on and pulls back the stragglers.
                    instance->SetData(DATA_ALAKIR_PHASE, ALAKIR_PHASE_THREE);
                    break;
                case EVENT_WIND_BURST_PERIODIC:
                    DoCastSelf(SPELL_WIND_BURST_PERIODIC, true);
                    break;
                case EVENT_LIGHTNING_CLOUDS:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                        DoSummon(NPC_LIGHTNING_CLOUDS, Position(me->GetPositionX(), me->GetPositionY(),
                            target->GetPositionZ(), target->GetOrientation()), 0, TEMPSUMMON_MANUAL_DESPAWN);
                    events.Repeat(15s);
                    break;
                case EVENT_LIGHTNING_ROD_PERIODIC:
                    DoCastSelf(SPELL_LIGHTNING_ROD_PERIODIC, true);
                    break;
                case EVENT_STATIC_SHOCK:
                    DoCastAOE(SPELL_STATIC_SHOCK);
                    events.Repeat(6s);
                    break;
                case EVENT_LIGHTNING_PERIODIC:
                    DoCastSelf(SPELL_LIGHTNING, true);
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

        if (events.IsInPhase(PHASE_THREE))
            return;

        if (Unit* victim = me->GetVictim())
        {
            if (me->IsWithinMeleeRange(victim))
                DoMeleeAttackIfReady();
            else
                DoSpellAttackIfReady(SPELL_ELECTROCUTE);
        }
    }

private:
    ObjectGuid _primaryLightningStrikeTarget;
    bool _useLeftSquallLine;

    void EnterPhaseTwo()
    {
        DoCastSelf(AcidRainSpell(), true);
        instance->SetData(DATA_ACID_RAIN_WEATHER, IN_PROGRESS);
        instance->SetData(DATA_ALAKIR_PHASE, ALAKIR_PHASE_TWO);
        Talk(SAY_PHASE_TWO);
        events.SetPhase(PHASE_TWO);
        events.ScheduleEvent(EVENT_SUMMON_STORMLING, 10s, 11s, 0, PHASE_TWO);
    }

    void EnterPhaseThree()
    {
        Talk(SAY_PHASE_THREE);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        me->SetFacingTo(float(M_PI));
        me->InterruptNonMeleeSpells(true);
        me->RemoveAurasDueToSpell(AcidRainSpell());
        me->RemoveAurasDueToSpell(SPELL_TOO_CLOSE_KNOCKBACK);
        instance->DoRemoveAurasDueToSpellOnPlayers(AcidRainDamageSpell());
        instance->SetData(DATA_ACID_RAIN_WEATHER, NOT_STARTED);
        DoCastSelf(SPELL_RELENTLESS_STORM_CHANNEL, true);

        summons.DespawnEntry(NPC_SQUALL_LINE_SE);
        summons.DespawnEntry(NPC_SQUALL_LINE_SW);
        summons.DespawnEntry(NPC_LIGHTNING_STRIKE_TRIGGER_HEROIC_CHAIN_CASTER);
        events.CancelEvent(EVENT_SQUALL_LINE);
        events.SetPhase(PHASE_THREE);

        // Bots do not fight in the air: alone they stay on the platform, below the clouds and their storm.
        bool const isRaidOfBots = IsRaidOfBots(me->GetMap());
        if (isRaidOfBots)
            instance->SetData(DATA_ALAKIR_PHASE, ALAKIR_PHASE_THREE);
        else
        {
            events.ScheduleEvent(EVENT_RELENTLESS_STORM_LIFT, 1ms, 0, PHASE_THREE);
            events.ScheduleEvent(EVENT_EYE_OF_THE_STORM, 2500ms, 0, PHASE_THREE);
            events.ScheduleEvent(EVENT_LIGHTNING_CLOUDS, 26s, 0, PHASE_THREE);
        }

        events.ScheduleEvent(EVENT_WIND_BURST_PERIODIC, 6s, 0, PHASE_THREE);
        events.ScheduleEvent(EVENT_LIGHTNING_ROD_PERIODIC, 6s, 0, PHASE_THREE);

        if (IsHeroic())
            events.ScheduleEvent(EVENT_LIGHTNING_PERIODIC, 6s, 0, PHASE_THREE);

        if (Creature* worldTrigger = instance->GetCreature(DATA_WORLD_TRIGGER_INFINITE_AOI))
            worldTrigger->CastSpell(worldTrigger, SPELL_RELENTLESS_STORM_VISUAL, true);

        DoSummon(NPC_LIGHTNING_CLOUDS_BOTTOM, LightningCloudBottomPos, 0, TEMPSUMMON_MANUAL_DESPAWN);
        for (Position const& pos : LightningCloudsExtraVisualsBottomPositions)
            DoSummon(NPC_LIGHTNING_CLOUDS_EXTRA_VISUALS_BOTTOM, pos, 0, TEMPSUMMON_MANUAL_DESPAWN);
    }

    void DoLightningStrike()
    {
        Creature* trigger = instance->GetCreature(DATA_LIGHTNING_STRIKE_TRIGGER);
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true);
        if (!trigger || !target)
            return;

        _primaryLightningStrikeTarget = target->GetGUID();
        float const angle = trigger->GetAngle(target);
        trigger->SetFacingTo(angle);
        trigger->SetOrientation(angle);

        if (IsHeroic())
        {
            // The chain caster repeats the strike every second (its 93247 aura) while it lives.
            DoSummon(NPC_LIGHTNING_STRIKE_TRIGGER_HEROIC_CHAIN_CASTER, Position(trigger->GetPositionX(),
                trigger->GetPositionY(), trigger->GetPositionZ(), angle),
                uint32(ChainCasterLifetime.count()), TEMPSUMMON_TIMED_DESPAWN);
        }
        else
            trigger->CastSpell(trigger, SPELL_LIGHTNING_STRIKE_PERIODIC, true);
    }

    void SummonSquallLine(bool left)
    {
        uint32 const entry = left ? NPC_SQUALL_LINE_SW : NPC_SQUALL_LINE_SE;
        bool const clockwise = left;
        // Cata summons the line behind Al'Akir, to his left (88781) or right (91104).
        float const angle = me->GetOrientation() + (left ? 0.75f : -0.75f) * float(M_PI);
        uint8 const gap = urand(0, SquallLineSlots - 2);
        Position const& center = me->GetHomePosition();

        for (uint8 i = 0; i < SquallLineSlots; ++i)
        {
            if (i == gap || i == gap + 1)
                continue;

            float const radius = SquallLineInnerRadius + SquallLineSlotSpacing * i;
            Position const pos(center.GetPositionX() + radius * std::cos(angle),
                center.GetPositionY() + radius * std::sin(angle), SquallLineZ, angle);
            Creature* tornado = DoSummon(entry, pos, uint32(SquallLineLifetime.count()), TEMPSUMMON_TIMED_DESPAWN);
            if (!tornado)
                continue;

            // Same angular speed for every slot keeps the line straight: speed = polygon perimeter / lap time.
            float const perimeter = SquallLineCircleSteps * 2.0f * radius *
                std::sin(float(M_PI) / SquallLineCircleSteps);
            float const speed = perimeter / (float(SquallLineLapTime.count()) / IN_MILLISECONDS);
            tornado->SetDisableGravity(true);
            tornado->GetMotionMaster()->MoveCirclePath(center.GetPositionX(), center.GetPositionY(), SquallLineZ,
                radius, clockwise, SquallLineCircleSteps, FORCED_MOVEMENT_FLY, speed);
        }
    }
};

struct npc_alakir_ice_storm : public ScriptedAI
{
    npc_alakir_ice_storm(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        InstanceScript* instance = me->GetInstanceScript();
        Creature* alakir = instance ? instance->GetCreature(DATA_ALAKIR) : nullptr;
        if (!alakir)
            return;

        Position const& center = alakir->GetHomePosition();
        float const radius = std::clamp(me->GetExactDist2d(&center), 25.0f, AlakirPlatformRadius - 10.0f);
        me->GetMotionMaster()->MoveCirclePath(center.GetPositionX(), center.GetPositionY(), me->GetPositionZ(), radius,
            roll_chance_i(50), 16, FORCED_MOVEMENT_RUN);
        me->DespawnOrUnsummon(IceStormMoveTime);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

struct npc_alakir_stormling : public ScriptedAI
{
    npc_alakir_stormling(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        _events.ScheduleEvent(EVENT_ATTACK_PLAYERS, 2300ms);
        if (Creature* alakir = _instance ? _instance->GetCreature(DATA_ALAKIR) : nullptr)
            _alakirPos = alakir->GetHomePosition();
        else
            _alakirPos = AlakirPlatformPos;
    }

    void AttackStart(Unit* who) override
    {
        if (who && IsTargetOnPlatform(who))
            ScriptedAI::AttackStart(who);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Creature* alakir = _instance ? _instance->GetCreature(DATA_ALAKIR) : nullptr)
            me->CastSpell(alakir, SPELL_FEEDBACK, true);
        me->DespawnOrUnsummon(4s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == EVENT_ATTACK_PLAYERS)
            {
                me->SetReactState(REACT_AGGRESSIVE);
                DoZoneInCombat(nullptr, 150.0f);
            }
        }

        // Passive for its first moments: hit in that time, UpdateVictim() is true without a victim.
        if (!UpdateVictim() || !me->GetVictim())
            return;

        if (!IsTargetOnPlatform(me->GetVictim()))
        {
            me->AttackStop();
            return;
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    InstanceScript* _instance;
    Position _alakirPos;

    bool IsTargetOnPlatform(Unit const* target) const
    {
        return target->GetExactDist2d(&_alakirPos) < AlakirPlatformRadius;
    }
};

// 88238 and its raid-mode twins: the strike cone (88214) plus ten bolts fanned over the same 60 degrees.
class spell_alakir_lightning_strike_periodic : public SpellScript
{
    PrepareSpellScript(spell_alakir_lightning_strike_periodic);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_LIGHTNING_STRIKE_DAMAGE, SPELL_LIGHTNING_STRIKE_VISUAL });
    }

    void HandleScriptEffect(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        caster->CastSpell(caster, SPELL_LIGHTNING_STRIKE_DAMAGE, true);

        float const orientation = caster->GetOrientation();
        float const coneSegment = LightningStrikeConeAngle / 10;
        for (uint8 i = 0; i < 10; ++i)
        {
            float const angle = orientation - (LightningStrikeConeAngle / 2) + (coneSegment * i);
            caster->CastSpell(caster->GetPositionX() + std::cos(angle) * LightningStrikeVisualDistance,
                caster->GetPositionY() + std::sin(angle) * LightningStrikeVisualDistance, caster->GetPositionZ(),
                SPELL_LIGHTNING_STRIKE_VISUAL, true);
        }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_alakir_lightning_strike_periodic::HandleScriptEffect, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 88214 and its raid-mode twins: full damage only on the strike's chosen target.
class spell_alakir_lightning_strike_damage : public SpellScript
{
    PrepareSpellScript(spell_alakir_lightning_strike_damage);

    void HandleDamageReduction(SpellEffIndex /*effIndex*/)
    {
        InstanceScript* instance = GetCaster()->GetInstanceScript();
        Creature* alakir = instance ? instance->GetCreature(DATA_ALAKIR) : nullptr;
        if (!alakir || !alakir->IsAIEnabled)
            return;

        if (GetHitUnit()->GetGUID() != alakir->AI()->GetGUID(DATA_PRIMARY_LIGHTNING_STRIKE_TARGET))
            SetHitDamage(GetHitDamage() / 2);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_alakir_lightning_strike_damage::HandleDamageReduction, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 88427 Electrocute: ramps by half its base every tick, ends once the target is back in melee range.
class spell_alakir_electrocute : public AuraScript
{
    PrepareAuraScript(spell_alakir_electrocute);

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        Unit* caster = GetCaster();
        Unit* target = GetTarget();
        if (!caster || !target)
            return;

        if (caster->IsWithinMeleeRange(target))
        {
            Remove();
            return;
        }

        int32 basePoints = 3600;
        basePoints += CalculatePct(basePoints * int32(aurEff->GetTickNumber() - 1), 50);
        if (AuraEffect* effect = GetEffect(EFFECT_0))
            effect->ChangeAmount(basePoints);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_alakir_electrocute::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};

// 87855: a Squall Line tornado caught a player. Cata seats him on the tornado (87856, a vehicle ride); here he gets
// 87856's damage aura from the tornado and is tossed towards Al'Akir, once per ride.
class spell_alakir_squall_line_script : public SpellScript
{
    PrepareSpellScript(spell_alakir_squall_line_script);

    void HandleScriptEffect(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        Unit* caster = GetCaster();
        Player* target = GetHitPlayer();
        if (!caster || !target || !target->IsAlive())
            return;

        uint32 const rideId = GetSpellIdForDifficulty(SPELL_SQUALL_LINE_RIDE, caster);
        if (target->HasAura(rideId))
            return;

        caster->AddAura(rideId, target);

        InstanceScript* instance = caster->GetInstanceScript();
        Creature* alakir = instance ? instance->GetCreature(DATA_ALAKIR) : nullptr;
        Position const& center = alakir ? alakir->GetHomePosition() : AlakirPlatformPos;
        float const angle = center.GetAngle(target);
        target->AddAura(SPELL_SLIPSTREAM_SAFE_FALL, target);
        // KnockbackFrom pushes away from the point: put it outside the player so he goes inwards.
        target->KnockbackFrom(target->GetPositionX() + std::cos(angle), target->GetPositionY() + std::sin(angle), 8.0f,
            15.0f);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_alakir_squall_line_script::HandleScriptEffect, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 87470: the Ice Storm patch applies its slow / damage aura (91020) itself; AC's force cast would make the player cast
// it on himself.
class spell_alakir_ice_storm_patch : public SpellScript
{
    PrepareSpellScript(spell_alakir_ice_storm_patch);

    void HandleForceCast(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target)
            return;

        caster->AddAura(GetSpellIdForDifficulty(SPELL_ICE_STORM_DAMAGE, caster), target);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_alakir_ice_storm_patch::HandleForceCast, EFFECT_0,
            SPELL_EFFECT_FORCE_CAST);
    }
};

// Keeps the targets within maxDistance of the caster's altitude.
class AltitudeTargetSelector
{
public:
    AltitudeTargetSelector(Unit const* caster, float maxDistance) : _caster(caster), _maxDistance(maxDistance) { }

    bool operator()(WorldObject* object) const
    {
        return std::fabs(object->GetPositionZ() - _caster->GetPositionZ()) > _maxDistance;
    }

private:
    Unit const* _caster;
    float _maxDistance;
};

// 89588 and its raid-mode twins: a Lightning Cloud only hits its own altitude.
class spell_alakir_lightning_clouds_damage : public SpellScript
{
    PrepareSpellScript(spell_alakir_lightning_clouds_damage);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if(AltitudeTargetSelector(GetCaster(), LightningCloudsAltitudeRange));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_alakir_lightning_clouds_damage::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 89667 and its raid-mode twins: Lightning Rod only arcs to players at about the same altitude.
class spell_alakir_lightning_rod_damage : public SpellScript
{
    PrepareSpellScript(spell_alakir_lightning_rod_damage);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if(AltitudeTargetSelector(GetCaster(), LightningRodAltitudeRange));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_alakir_lightning_rod_damage::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
    }
};

// 89642 (heroic phase 3): one random enemy is hit by Lightning (89641).
class spell_alakir_lightning_script : public SpellScript
{
    PrepareSpellScript(spell_alakir_lightning_script);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_LIGHTNING_DAMAGE });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (!targets.empty())
            Acore::Containers::RandomResize(targets, 1);
    }

    void HandleScriptEffect(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            GetCaster()->CastSpell(target, SPELL_LIGHTNING_DAMAGE, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_alakir_lightning_script::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_alakir_lightning_script::HandleScriptEffect, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 92041 - Fixate OnHit Passive: the trigger of Al'Akir's 92039 melee proc. The player he hits casts the effect's
// base-points spell (92040, SPELL_AURA_MOD_TAUNT for 10 s) back at him, so he stays on whoever he is hitting.
class spell_alakir_fixate_on_hit : public SpellScript
{
    PrepareSpellScript(spell_alakir_fixate_on_hit);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ uint32(spellInfo->Effects[EFFECT_0].BasePoints) });
    }

    void HandleScriptEffect(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (caster && target && target->IsPlayer())
            target->CastSpell(caster, uint32(GetSpellInfo()->Effects[EFFECT_0].BasePoints), true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_alakir_fixate_on_hit::HandleScriptEffect, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// Four Play (achievement 5305, criteria 16011): Al'Akir dies while Feedback (a dead Stormling's debuff) is on him.
// The kill credit runs before his death clears his auras.
class achievement_four_play : public AchievementCriteriaScript
{
public:
    achievement_four_play() : AchievementCriteriaScript("achievement_four_play") { }

    bool OnCheck(Player* /*source*/, Unit* target, uint32 /*criteriaId*/) override
    {
        if (!target)
            return false;

        for (uint32 spellId : SpellFeedbackAll)
            if (target->HasAura(spellId))
                return true;

        return false;
    }
};
}

void AddSC_boss_alakir()
{
    using namespace ThroneOfTheFourWinds;
    using namespace ThroneOfTheFourWinds::Alakir;
    RegisterThroneOfTheFourWindsCreatureAI(boss_alakir);
    RegisterThroneOfTheFourWindsCreatureAI(npc_alakir_ice_storm);
    RegisterThroneOfTheFourWindsCreatureAI(npc_alakir_stormling);
    RegisterSpellScript(spell_alakir_lightning_strike_periodic);
    RegisterSpellScript(spell_alakir_lightning_strike_damage);
    RegisterSpellScript(spell_alakir_electrocute);
    RegisterSpellScript(spell_alakir_squall_line_script);
    RegisterSpellScript(spell_alakir_ice_storm_patch);
    RegisterSpellScript(spell_alakir_lightning_clouds_damage);
    RegisterSpellScript(spell_alakir_lightning_rod_damage);
    RegisterSpellScript(spell_alakir_lightning_script);
    RegisterSpellScript(spell_alakir_fixate_on_hit);
    new achievement_four_play();
}
