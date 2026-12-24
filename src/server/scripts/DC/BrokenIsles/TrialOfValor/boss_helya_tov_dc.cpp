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
 * Trial of Valor (map 1648): Helya. (She of the five-man Maw of Souls is another creature with a script of her own.)
 *
 * Ported from ArgusCore 7.3.5 (src/server/scripts/BrokenIsles/TrialOfValor/boss_helya.cpp at aba56ec9), compared with
 * LegionCore 7.3.5 (src/server/scripts/Legion/TrialOfValor/boss_tov_helya.cpp at 9fa16d1ff). Both are GPL-2.0-or-later.
 *
 *   boss_helya_tov               creature 114537
 *   npc_bilewater_slime_tov      creature 114553
 *   npc_striking_tentacle_tov    creature 114881
 *   npc_gripping_tentacle_tov    creature 114900
 *   npc_grimelord_tov            creature 114709
 *   npc_night_watch_mariner_tov  creature 114809
 *   npc_decaying_minion_tov      creature 114568
 *
 * The fight. The Kvaldir around her die first. Stage 1: she does not leave her place; Bilewater Breath with slimes that
 * burst after 15 seconds, by what health they have left; Taint of the Sea, Orbs of Corruption that follow a player, a
 * tentacle that strikes a line whose damage is shared. Stage 2 at 65 percent: she is out of reach, nine tentacles hold
 * the platform, two longboats land a Grimelord and a Mariner every 75 seconds, waves roll over the platform and leave
 * skeletons. Each dead tentacle costs her two percent. Stage 3: Corrupted Breath, Orbs of Corrosion that leave Decay,
 * one longboat, single waves.
 *
 * DC deltas vs ArgusCore:
 *   * No Mythic parts (Mistwatcher, Corrupted, Fetid Fission).
 *   * A tentacle costs her two percent, not 2.8: LegionCore's audit has read it from the fights of its logs.
 *   * The wave is a wall the script counts: 45 yards deep, 33 yards a second, damage and a push while it passes, nobody
 *     on the ledges above. It washes pools and Decay away.
 *   * What the Taint does when it goes is seen by looking at the players who had it. Tainted Essence (LegionCore) stays
 *     where it went and blows up four seconds later.
 *   * Heroic: she goes berserk after eleven minutes (LegionCore).
 *
 * What a bot has to do: the tank stands in front of her, the others anywhere. Orbs, pools, waves and shared blows take
 * only a part of a bot's health. In a raid mostly of bots only the five tentacles on the platform come, those on the
 * ledges are out of their reach, and each of them costs her more.
 */

#include "Creature.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "trial_of_valor_dc.h"
#include <array>

using namespace TrialOfValor;
using namespace DCTrialOfValor;
using DCPandaria::SayIfText;

namespace
{
enum HelyaSpells
{
    // Stage 1
    SPELL_BILEWATER_BREATH          = 227967,
    SPELL_BILEWATER_BREATH_HIT      = 230229,
    SPELL_BILEWATER_BREATH_MISSILE  = 230216,       // triggers 227972 and with it the slime
    SPELL_BILEWATER_REDOX           = 227982,
    SPELL_TAINT_OF_THE_SEA          = 228054,
    SPELL_TAINTED_EXPLOSION         = 228053,
    SPELL_TAINTED_ESSENCE           = 228052,       // the mark of 228051
    SPELL_TAINTED_ESSENCE_HIT       = 228051,
    SPELL_ORB_OF_CORRUPTION         = 227903,
    SPELL_ORB_OF_CORRUPTION_START   = 227939,
    SPELL_ORB_OF_CORRUPTION_LOOK    = 227906,
    SPELL_ORB_OF_CORRUPTION_MARK    = 229119,
    SPELL_ORB_OF_CORRUPTION_PULSE   = 227930,
    SPELL_CORROSIVE_NOVA            = 228872,

    // Stage 2
    SPELL_HELYA_OUT_OF_REACH        = 228847,
    SPELL_TORRENT                   = 228514,
    SPELL_FURY_OF_THE_MAW_LONG      = 228300,

    // Stage 3
    SPELL_FURY_OF_THE_MAW           = 228032,
    SPELL_FURY_OF_THE_MAW_WAVE      = 228027,       // the look of the wall
    SPELL_FURY_OF_THE_MAW_HIT       = 228055,
    SPELL_CORRUPTED_BREATH          = 228565,
    SPELL_CORRUPTED_BREATH_HIT      = 228566,
    SPELL_DARK_HATRED               = 232488,
    SPELL_CORRUPTED_AXION_MISSILE   = 232418,
    SPELL_CORRUPTED_AXION           = 232450,
    SPELL_ORB_OF_CORROSION          = 228056,
    SPELL_ORB_OF_CORROSION_START    = 228060,
    SPELL_ORB_OF_CORROSION_LOOK     = 228057,
    SPELL_ORB_OF_CORROSION_MARK     = 230267,
    SPELL_ORB_OF_CORROSION_PULSE    = 228063,
    SPELL_DECAY                     = 228121,       // the look of the pool
    SPELL_DECAY_HIT                 = 228127,

    // Bilewater Slime
    SPELL_LIQUEFACTION              = 227990,       // 15 seconds, then it bursts
    SPELL_LIQUEFACTION_SHRINKS      = 228984,
    SPELL_LIQUEFACTION_BURST        = 227992,       // the burst, and the look of the pool
    SPELL_BILEWATER_CORROSION       = 227998,

    // Striking Tentacle
    SPELL_TENTACLE_STRIKE           = 228730,
    SPELL_TENTACLE_SLAM             = 228731,

    // Grimelord
    SPELL_FETID_ROT                 = 193367,
    SPELL_FETID_ROT_TICK            = 232408,
    SPELL_FETID_ROT_BURST           = 228397,
    SPELL_ANCHOR_SLAM               = 228519,
    SPELL_SLUDGE_NOVA               = 228390,

    // Night Watch Mariner
    SPELL_GIVE_NO_QUARTER           = 228633,
    SPELL_GIVE_NO_QUARTER_MISSILE   = 228632,
    SPELL_GIVE_NO_QUARTER_HIT       = 228631,
    SPELL_GHOSTLY_RAGE              = 228611,
    SPELL_LANTERN_OF_DARKNESS       = 228619,
    SPELL_LANTERN_OF_DARKNESS_PULSE = 228621,
    SPELL_RALLY_OF_THE_KVALDIR      = 232346,

    // Decaying Minion
    SPELL_VIGOR                     = 203816
};

// Stock spells
uint32 const StockClearAllDebuffs   = 34098;
uint32 const StockBerserk           = 64238;

enum HelyaTexts : uint8
{
    SAY_STAGE_2                     = 6,
    SAY_STAGE_3                     = 7,
    SAY_ORB_OF_CORROSION            = 8,
    SAY_CORRUPTED_BREATH            = 9,
    SAY_DEATH                       = 10,
    SAY_INTRO_1                     = 11,
    SAY_INTRO_2                     = 12,
    SAY_RELEASED                    = 13,
    SAY_AGGRO                       = 14,
    SAY_BILEWATER_BREATH            = 15,

    // Striking Tentacle
    EMOTE_TENTACLE_FAR              = 5,
    EMOTE_TENTACLE_NEAR             = 6
};

enum HelyaEvents
{
    EVENT_ENERGY                    = 1,
    EVENT_CHECK_MELEE,
    EVENT_TAINT_OF_THE_SEA,
    EVENT_ORB_OF_CORRUPTION,
    EVENT_TENTACLE_STRIKE,
    EVENT_STAGE_2,
    EVENT_TORRENT,
    EVENT_FURY,
    EVENT_FURY_WAVE,
    EVENT_FURY_ENDS,
    EVENT_MINIONS,
    EVENT_LONGBOAT,
    EVENT_LONGBOAT_CREW,
    EVENT_STAGE_3,
    EVENT_ORB_OF_CORROSION,

    EVENT_FETID_ROT,
    EVENT_ANCHOR_SLAM,
    EVENT_SLUDGE_NOVA,
    EVENT_GIVE_NO_QUARTER,
    EVENT_GHOSTLY_RAGE,
    EVENT_LANTERN,
    EVENT_LANTERN_PULSE,
    EVENT_VIGOR,
    EVENT_STRIKE
};

enum HelyaStages : uint8
{
    STAGE_WAITS                     = 0,
    STAGE_BILEWATER                 = 1,
    STAGE_TENTACLES                 = 2,
    STAGE_CORRUPTION                = 3
};

enum HelyaMisc
{
    DATA_SLIME_BURSTS               = 1
};

Position const HelyaRoomCenter      = { 510.0f, 650.0f, 3.0f, 0.0f };
float const HelyaRoomRadius         = 130.0f;
float const PlatformZ               = 2.88f;
float const LedgeZ                  = 17.8f;        // no wave comes up here
int32 const StageTwoPct             = 65;
float const TentaclesPct            = 18.0f;        // what all of them together cost her

Position const HelyaOutsidePos      = { 553.95f, 733.01f, 5.1663f, 4.03013f };

// The first five stand on the platform, the others on the ledges above it.
std::array<Position, 9> const GrippingTentacles =
{{
    { 543.917f, 676.760f, 2.9607f, 4.20624f },
    { 482.585f, 606.337f, 2.87736f, 1.43117f },
    { 501.754f, 601.943f, 2.87736f, 1.43117f },
    { 468.806f, 616.033f, 2.87736f, 2.40855f },
    { 500.231f, 698.972f, 2.87736f, 4.18879f },
    { 487.924f, 701.253f, 25.0983f, 3.19395f },
    { 556.790f, 674.844f, 18.2333f, 5.20108f },
    { 579.972f, 667.925f, 21.1616f, 3.21141f },
    { 473.892f, 721.271f, 22.4441f, 4.4855f }
}};
std::size_t const TentaclesInReach  = 5;
// What each of them has broken through the floor or the ledge with.
std::array<uint32, 9> const TentacleRoots =
{
    NPC_GRIPPING_TENTACLE_ROOT_2, NPC_GRIPPING_TENTACLE_ROOT_2, NPC_GRIPPING_TENTACLE_ROOT_2,
    NPC_GRIPPING_TENTACLE_ROOT_1, NPC_GRIPPING_TENTACLE_ROOT_1, NPC_GRIPPING_TENTACLE_ROOT_2,
    NPC_GRIPPING_TENTACLE_ROOT_1, NPC_GRIPPING_TENTACLE_ROOT_2, NPC_GRIPPING_TENTACLE_ROOT_1
};

std::array<Position, 3> const StrikingTentacles =
{{
    { 525.5886f, 678.2604f, 2.877361f, 4.050999f },
    { 505.826f, 693.526f, 2.877363f, 4.66783f },
    { 475.3333f, 606.6406f, 2.891779f, 0.9923878f }
}};

std::array<Position, 10> const DecayingMinions =
{{
    { 529.276f, 702.028f, -2.0632f, 4.31416f },
    { 539.448f, 699.825f, -2.43245f, 4.31416f },
    { 522.040f, 709.505f, -2.51397f, 4.31416f },
    { 503.182f, 583.628f, -0.529175f, 1.36772f },
    { 491.255f, 586.115f, -0.529175f, 1.4199f },
    { 515.188f, 580.210f, -0.529175f, 1.33011f },
    { 482.042f, 590.741f, -0.529178f, 1.5545f },
    { 528.059f, 583.365f, -0.529168f, 1.75563f },
    { 517.481f, 719.132f, -3.38609f, 4.31416f },
    { 549.359f, 698.911f, -3.12035f, 4.31416f }
}};

Position const GrimelordLandingPos  = { 458.674f, 639.483f, 7.53757f, 4.433769f };
Position const MarinerLandingPos    = { 516.007f, 614.179f, 5.5823f, 3.943812f };
// The left boat brings the Mariner, the right one the Grimelord.
Position const LeftBoatStart        = { 638.672f, 817.6201f, 0.00213f, 3.943812f };
Position const LeftBoatGoal         = { 606.645f, 773.61f, 2.18505f, 0.0f };
Position const RightBoatStart       = { 569.39f, 857.6201f, 0.00213f, 4.433769f };
Position const RightBoatGoal        = { 559.634f, 835.07f, 0.00213f, 0.0f };

Position const WaveStart            = { 567.181f, 773.794f, 5.09298f, 4.15354f };
float const WaveSpeed               = 33.3333f;
float const WaveHalfDepth           = 22.5f;
float const WaveLength              = 300.0f;       // behind that there is nobody

float AngleTo(Creature const* source, Player const* player)
{
    return std::remainder(source->GetAngle(player) - source->GetOrientation(), 2.0f * float(M_PI));
}
}

struct boss_helya_tov : public TOVBossAI
{
    boss_helya_tov(Creature* creature) : TOVBossAI(creature, DATA_HELYA, HelyaRoomCenter, HelyaRoomRadius)
    {
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        TOVBossAI::Reset();
        _stage = STAGE_WAITS;
        _energy = 0.0f;
        _storms = 0;
        _tentacles = 0;
        _tentaclesDead = 0;
        _stageTwoIsDue = false;
        _fury = false;
        _orbs.clear();
        _tainted.clear();
        _waves.clear();
        me->ClearUnitState(UNIT_STATE_ROTATING);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        RemoveAuraFor(me, SPELL_HELYA_OUT_OF_REACH);
        SetEnergy(me, 0);
        if (instance->GetData(DATA_HELYA_GUARDS) == DONE)
            SetGuarded(false);
        else
            SetGuarded(true);
    }

    void JustEngagedWith(Unit* who) override
    {
        TOVBossAI::JustEngagedWith(who);
        if (!IsFighting())
            return;

        SayIfText(me, SAY_AGGRO);
        _stage = STAGE_BILEWATER;
        _energy = 79.0f;
        SetEnergy(me, int32(_energy));
        events.ScheduleEvent(EVENT_ENERGY, 1s);
        events.ScheduleEvent(EVENT_CHECK_MELEE, 3s);
        events.ScheduleEvent(EVENT_TAINT_OF_THE_SEA, IsHeroic() ? 19500ms : 12000ms);
        events.ScheduleEvent(EVENT_ORB_OF_CORRUPTION, IsHeroic() ? 31s : 18s);
        events.ScheduleEvent(EVENT_TENTACLE_STRIKE, IsHeroic() ? 36700ms : 53300ms);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (me->IsInEvadeMode())
            return;

        PutTo(me, me->GetHomePosition());
        TOVBossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* killer) override
    {
        SayIfText(me, SAY_DEATH);
        TOVBossAI::JustDied(killer);
    }

    void DoAction(int32 action) override
    {
        // Her guards are dead.
        if (action != ACTION_FREE || _stage != STAGE_WAITS || !me->IsAlive())
            return;

        SetGuarded(false);
        SayIfText(me, SAY_RELEASED);
    }

    void SetGUID(ObjectGuid const& guid, int32 type) override
    {
        if (type == DATA_SLIME_BURSTS)
            if (Creature* slime = me->GetMap()->GetCreature(guid))
                Burst(slime->GetPosition(), slime->GetHealthPct());
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_stage == STAGE_WAITS || _stage == STAGE_TENTACLES || _stageTwoIsDue)
        {
            damage = 0;         // in stage 2 only the death of a tentacle hurts her
            return;
        }

        if (_stage != STAGE_BILEWATER || !me->HealthBelowPctDamaged(StageTwoPct, damage))
            return;

        uint32 const floor = me->CountPctFromMaxHealth(StageTwoPct);
        damage = me->GetHealth() > floor ? me->GetHealth() - floor : 0;
        _stageTwoIsDue = true;  // in the next update, not from inside of a blow
    }

    void JustSummoned(Creature* summon) override
    {
        TOVBossAI::JustSummoned(summon);

        switch (summon->GetEntry())
        {
            case NPC_ORB_OF_CORRUPTION:
            case NPC_ORB_OF_CORROSION:
            case NPC_KVALDIR_LONGBOAT:
            case NPC_GRIPPING_TENTACLE_ROOT_1:
            case NPC_GRIPPING_TENTACLE_ROOT_2:
                MakeProp(summon);
                break;
            case NPC_BILEWATER_SLIME:
            case NPC_GRIPPING_TENTACLE:
            case NPC_GRIMELORD:
            case NPC_NIGHT_WATCH_MARINER:
            case NPC_DECAYING_MINION:
                summon->SetFaction(FACTION_MONSTER_2);
                if (summon->GetEntry() == NPC_NIGHT_WATCH_MARINER && _stage == STAGE_CORRUPTION)
                {
                    summon->CastSpell(summon, SPELL_RALLY_OF_THE_KVALDIR, true);
                    summon->SetFullHealth();
                }
                DoZoneInCombat(summon);
                break;
            default:
                break;
        }
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (!IsFighting())
            return;

        switch (summon->GetEntry())
        {
            case NPC_BILEWATER_SLIME:
                Burst(summon->GetPosition(), 0.0f);
                break;
            case NPC_DECAYING_MINION:
                AddZone(summon->GetPosition(), 8.0f, 180s, SPELL_DECAY, SPELL_DECAY_HIT, 2);
                break;
            case NPC_GRIPPING_TENTACLE:
                if (_stage == STAGE_TENTACLES)
                {
                    ++_tentaclesDead;
                    uint32 const loss = uint32(me->GetMaxHealth() * TentaclesPct / 100.0f
                        / std::max<uint32>(1, _tentacles));
                    me->SetHealth(me->GetHealth() > loss ? me->GetHealth() - loss : 1);
                    me->LowerPlayerDamageReq(loss);
                }
                break;
            default:
                break;
        }
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SpellFor(me, SPELL_BILEWATER_BREATH))
            BilewaterBreath();
        else if (spell->Id == SpellFor(me, SPELL_CORRUPTED_BREATH))
            CorruptedBreath();
        else if (spell->Id == SpellFor(me, SPELL_ORB_OF_CORRUPTION))
            SummonOrbs(false);
        else if (spell->Id == SpellFor(me, SPELL_ORB_OF_CORROSION))
            SummonOrbs(true);
    }

    void UpdateAI(uint32 diff) override
    {
        bool const aims = _aim.IsRunning(me);
        if (_stage == STAGE_WAITS && !me->IsEngaged())
        {
            scheduler.Update(diff);
            Introduce(diff);
            return;
        }

        if (!RunFight(diff))
            return;

        if (_stageTwoIsDue)
        {
            StartStageTwo();
            return;
        }

        if (_stage == STAGE_TENTACLES && _tentacles && _tentaclesDead >= _tentacles)
        {
            StartStageThree();
            return;
        }

        if (IsHeroic() && !me->HasAura(StockBerserk) && IsTimeUp(11 * MINUTE * IN_MILLISECONDS))
            me->CastSpell(me, StockBerserk, true);

        UpdateTaints(diff);
        UpdateOrbs(diff);
        UpdateWaves(diff);
        if (aims)
            return;

        RunEvents();
        if (!me->HasReactState(REACT_PASSIVE))
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ENERGY:
                events.ScheduleEvent(EVENT_ENERGY, 1s);
                GatherEnergy();
                break;
            case EVENT_CHECK_MELEE:
                events.ScheduleEvent(EVENT_CHECK_MELEE, 3s);
                if (Unit* victim = me->GetVictim())
                    if (!me->IsWithinMeleeRange(victim) && !TurnToSomebodyInReach(me, HelyaRoomCenter, HelyaRoomRadius))
                        CorrosiveNova();
                break;
            case EVENT_TAINT_OF_THE_SEA:
                TaintTheSea();
                events.ScheduleEvent(EVENT_TAINT_OF_THE_SEA, _stage == STAGE_BILEWATER ? 12100ms : 28000ms);
                break;
            case EVENT_ORB_OF_CORRUPTION:
                DoCastSelf(SPELL_ORB_OF_CORRUPTION);
                events.ScheduleEvent(EVENT_ORB_OF_CORRUPTION, IsHeroic() ? 28000ms : 31500ms);
                break;
            case EVENT_TENTACLE_STRIKE:
                me->SummonCreature(NPC_STRIKING_TENTACLE, StrikingTentacles[urand(0, 2)], TEMPSUMMON_TIMED_DESPAWN,
                    9000);
                events.ScheduleEvent(EVENT_TENTACLE_STRIKE, 40s);
                break;
            case EVENT_STAGE_2:
                SayIfText(me, SAY_STAGE_2);
                events.ScheduleEvent(EVENT_TORRENT, 9s);
                events.ScheduleEvent(EVENT_LONGBOAT, 5s);
                events.ScheduleEvent(EVENT_FURY, 45s);
                break;
            case EVENT_TORRENT:
                // Every torrent is stronger than the one before it. The spell picks three of the raid.
                if (!_fury)
                    me->CastCustomSpell(SPELL_TORRENT, SPELLVALUE_BASE_POINT0, int32(ValueOf(me, SPELL_TORRENT)
                        * (1.0f + _storms++ * (IsHeroic() ? 0.15f : 0.05f))), me);
                events.ScheduleEvent(EVENT_TORRENT, 10s);
                break;
            case EVENT_FURY:
                if (_stage == STAGE_TENTACLES)
                {
                    _fury = true;
                    HoldAura(me, me, SPELL_FURY_OF_THE_MAW_LONG, 32s);
                    events.ScheduleEvent(EVENT_FURY_WAVE, 4s);
                    events.ScheduleEvent(EVENT_FURY_ENDS, 32s);
                    events.ScheduleEvent(EVENT_MINIONS, 31s);
                    events.ScheduleEvent(EVENT_MINIONS, 41s);
                }
                else
                {
                    DoCastSelf(SPELL_FURY_OF_THE_MAW);
                    events.ScheduleEvent(EVENT_FURY_WAVE, 2s);
                    events.ScheduleEvent(EVENT_MINIONS, 3s);
                    events.ScheduleEvent(EVENT_FURY, 50s);
                }
                break;
            case EVENT_FURY_WAVE:
                SendWave();
                if (_fury)
                    events.ScheduleEvent(EVENT_FURY_WAVE, 4s);
                break;
            case EVENT_FURY_ENDS:
                _fury = false;
                RemoveAuraFor(me, SPELL_FURY_OF_THE_MAW_LONG);
                events.CancelEvent(EVENT_FURY_WAVE);
                events.ScheduleEvent(EVENT_FURY, 44500ms);
                break;
            case EVENT_MINIONS:
                for (Position const& place : DecayingMinions)
                    me->SummonCreature(NPC_DECAYING_MINION, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
                break;
            case EVENT_LONGBOAT:
                SendBoat(LeftBoatStart, LeftBoatGoal);
                if (_stage == STAGE_TENTACLES)
                    SendBoat(RightBoatStart, RightBoatGoal);
                events.ScheduleEvent(EVENT_LONGBOAT_CREW, 4s);
                events.ScheduleEvent(EVENT_LONGBOAT, _stage == STAGE_TENTACLES ? 75000ms : 71500ms);
                break;
            case EVENT_LONGBOAT_CREW:
                me->SummonCreature(NPC_NIGHT_WATCH_MARINER, MarinerLandingPos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
                if (_stage == STAGE_TENTACLES)
                    me->SummonCreature(NPC_GRIMELORD, GrimelordLandingPos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
                break;
            case EVENT_STAGE_3:
                SayIfText(me, SAY_STAGE_3);
                me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_AGGRESSIVE);
                _energy = 61.0f;
                SetEnergy(me, int32(_energy));
                events.ScheduleEvent(EVENT_ENERGY, 1s);
                events.ScheduleEvent(EVENT_CHECK_MELEE, 5s);
                events.ScheduleEvent(EVENT_ORB_OF_CORROSION, 15500ms);
                events.ScheduleEvent(EVENT_TAINT_OF_THE_SEA, 24500ms);
                events.ScheduleEvent(EVENT_FURY, 29s);
                events.ScheduleEvent(EVENT_LONGBOAT, 34s);
                break;
            case EVENT_ORB_OF_CORROSION:
                SayIfText(me, SAY_ORB_OF_CORROSION);
                DoCastSelf(SPELL_ORB_OF_CORROSION);
                events.ScheduleEvent(EVENT_ORB_OF_CORROSION, 18s);
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        _tainted.clear();
        _orbs.clear();
        _waves.clear();
        for (uint32 spellId : { SPELL_TAINT_OF_THE_SEA, SPELL_BILEWATER_REDOX, SPELL_BILEWATER_CORROSION,
            SPELL_DECAY_HIT, SPELL_DARK_HATRED, SPELL_CORRUPTED_AXION, SPELL_ORB_OF_CORRUPTION_START,
            SPELL_ORB_OF_CORRUPTION_MARK,
            SPELL_ORB_OF_CORROSION_START, SPELL_ORB_OF_CORROSION_MARK, SPELL_FETID_ROT, SPELL_ANCHOR_SLAM })
            RemoveAuraFromPlayers(me, spellId);
    }

private:
    struct Orb
    {
        ObjectGuid guid;
        ObjectGuid target;
        bool corrosion;
        int32 age;              // seconds, two of them the warning
    };

    void SetGuarded(bool guarded)
    {
        if (guarded)
            me->SetUnitFlag(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        else
            me->RemoveUnitFlag(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        me->SetReactState(guarded ? REACT_PASSIVE : REACT_AGGRESSIVE);
    }

    // She has something to say when the raid comes into her sight.
    void Introduce(uint32 diff)
    {
        if (_introduced)
            return;

        _introTimer += diff;
        if (_introTimer < IN_MILLISECONDS)
            return;

        _introTimer = 0;
        if (GetFighters(me->GetMap(), me->GetPosition(), 120.0f).empty())
            return;

        _introduced = true;
        SayIfText(me, SAY_INTRO_1);
        scheduler.Schedule(13s, [this](TaskContext const& /*context*/)
        {
            if (!me->IsEngaged())
                SayIfText(me, SAY_INTRO_2);
        });
    }

    // The bar fills over one breath interval; the breath comes at 100.
    void GatherEnergy()
    {
        float const interval = _stage == STAGE_CORRUPTION ? (IsHeroic() ? 47.0f : 51.0f) : (IsHeroic() ? 52.0f : 55.9f);
        _energy = std::min(_energy + 100.0f / interval, 100.0f);
        if (_energy >= 100.0f)
            if (Unit* victim = me->GetVictim())
            {
                bool const corrupted = _stage == STAGE_CORRUPTION;
                if (_aim.Start(me, victim, corrupted ? SPELL_CORRUPTED_BREATH : SPELL_BILEWATER_BREATH))
                {
                    SayIfText(me, corrupted ? SAY_CORRUPTED_BREATH : SAY_BILEWATER_BREATH);
                    _energy = 0.0f;
                }
            }
        SetEnergy(me, int32(_energy));
    }

    // Everybody within 100 yards and ten degrees to both sides of where she looks.
    std::vector<Player*> InBreath() const
    {
        std::vector<Player*> hit = GetFighters(me->GetMap(), me->GetPosition(), 100.0f);
        std::erase_if(hit, [this](Player* player) { return std::abs(AngleTo(me, player)) > 0.175f; });
        return hit;
    }

    Position Ahead(float distance) const
    {
        Position place = PointFrom(me->GetPosition(), distance, me->GetOrientation());
        me->UpdateGroundPositionZ(place.GetPositionX(), place.GetPositionY(), place.m_positionZ);
        return place;
    }

    void BilewaterBreath()
    {
        for (Player* player : InBreath())
        {
            StrikeSparing(me, player, SPELL_BILEWATER_BREATH_HIT, IsTank(player) ? 40 : 25);
            if (player->IsAlive())
                me->AddAura(SpellFor(me, SPELL_BILEWATER_REDOX), player);
        }
        RelieveTank(me, SPELL_BILEWATER_REDOX, 1, HelyaRoomRadius);

        // One slime for every five players, two at least and six at most.
        uint32 const slimes = std::clamp<uint32>((RaidSize(me->GetMap()) + 4) / 5, 2, 6);
        for (uint32 i = 0; i < slimes; ++i)
        {
            Position const place = Ahead(51.0f + 11.0f * i);
            me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                SPELL_BILEWATER_BREATH_MISSILE, true);
        }
    }

    void CorruptedBreath()
    {
        for (Player* player : InBreath())
        {
            StrikeSparing(me, player, SPELL_CORRUPTED_BREATH_HIT, IsTank(player) ? 40 : 25);
            if (player->IsAlive())
                me->AddAura(SpellFor(me, SPELL_DARK_HATRED), player);
        }
        RelieveTank(me, SPELL_DARK_HATRED, 1, HelyaRoomRadius);
        if (!IsHeroic())
            return;

        // Three shadow orbs come down behind it. Whoever stands under one takes it; one nobody takes goes to all.
        for (uint32 i = 0; i < 3; ++i)
        {
            float const distance = 43.0f + 13.0f * i;
            Position const place = Ahead(distance);
            me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                SPELL_CORRUPTED_AXION_MISSILE, true);
            After(Milliseconds(uint32(distance / 8.0f * IN_MILLISECONDS)), [this, place]()
            {
                std::vector<Player*> hit = GetFighters(me->GetMap(), place, 5.0f);
                bool const taken = !hit.empty();
                if (!taken)
                    hit = Fighters();
                for (Player* player : hit)
                {
                    StrikeSparing(me, player, SPELL_CORRUPTED_AXION, taken ? 15 : 8);
                    if (player->IsAlive())
                        me->AddAura(SpellFor(me, SPELL_CORRUPTED_AXION), player);
                }
            });
        }
    }

    // The less health a slime has left, the weaker it bursts: down to a twentieth. A pool stays in its place.
    void Burst(Position const& place, float healthPct)
    {
        if (!IsFighting())
            return;

        for (Player* player : Fighters())
            StrikeSparing(me, player, SPELL_LIQUEFACTION_BURST, 20, std::max(healthPct, 5.0f) / 100.0f);
        // The cast shows the burst and leaves the picture of the pool on the mark.
        if (Creature* pool = AddZone(place, 5.0f, 180s, 0, SPELL_BILEWATER_CORROSION, 2))
            pool->CastSpell(pool, SPELL_LIQUEFACTION_BURST, true);
    }

    // Blasts everybody as long as nobody stands in front of her, and makes her stronger each time.
    void CorrosiveNova()
    {
        DoCastSelf(SPELL_CORROSIVE_NOVA);
    }

    // Ten seconds long; on heroic it stays until somebody dispels it. A raid mostly of bots gets the ten seconds too.
    void TaintTheSea()
    {
        bool const ends = !IsHeroic() || IsMostlyBots(me->GetMap());
        for (Player* player : PickVictims(me, 200.0f, 3, SPELL_TAINT_OF_THE_SEA))
            if (ends ? HoldAura(me, player, SPELL_TAINT_OF_THE_SEA, 10s)
                : me->AddAura(SpellFor(me, SPELL_TAINT_OF_THE_SEA), player))
                _tainted.push_back(player->GetGUID());
    }

    // When the taint goes it hurts everybody a little and leaves something behind that blows up four seconds later.
    void UpdateTaints(uint32 diff)
    {
        _taintTimer += diff;
        if (_taintTimer < 250 || _tainted.empty())
            return;

        _taintTimer = 0;
        std::vector<Player*> gone;
        std::erase_if(_tainted, [this, &gone](ObjectGuid const& guid)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            if (!player || !player->IsAlive() || !player->IsInMap(me))
                return true;

            if (HasAuraFor(player, SPELL_TAINT_OF_THE_SEA))
                return false;

            gone.push_back(player);
            return true;
        });

        for (Player* carrier : gone)
        {
            Position const place = carrier->GetPosition();
            me->CastSpell(carrier, SPELL_TAINTED_EXPLOSION, true);
            MarkTarget(me, place, 4s, SPELL_TAINTED_ESSENCE);
            After(4s, [this, place]()
            {
                // Only its picture, as with all spells the script strikes with (tools/dungeons/1648.py, SHOWN).
                me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                    SPELL_TAINTED_ESSENCE_HIT, true);
                for (Player* player : GetFighters(me->GetMap(), place, 8.0f))
                {
                    StrikeSparing(me, player, SPELL_TAINTED_ESSENCE_HIT, 10);
                    PushFrom(place, player, 12.0f, 12.0f);
                }
            });
        }
    }

    void SummonOrbs(bool corrosion)
    {
        for (Player* player : PickApart(me, 200.0f, IsHeroic() ? 3 : 2, 8.0f))
        {
            Position place = player->GetPosition();
            place.m_positionX -= 6.0f;
            place.m_positionY -= 6.0f;
            Creature* orb = me->SummonCreature(corrosion ? NPC_ORB_OF_CORROSION : NPC_ORB_OF_CORRUPTION, place,
                TEMPSUMMON_TIMED_DESPAWN, 12000);
            if (!orb)
                continue;

            ShowLook(orb, corrosion ? SPELL_ORB_OF_CORROSION_LOOK : SPELL_ORB_OF_CORRUPTION_LOOK);
            HoldAura(me, player, corrosion ? SPELL_ORB_OF_CORROSION_START : SPELL_ORB_OF_CORRUPTION_START, 2s);
            HoldAura(me, player, corrosion ? SPELL_ORB_OF_CORROSION_MARK : SPELL_ORB_OF_CORRUPTION_MARK,
                corrosion ? 7s : 10s);
            _orbs.push_back({ orb->GetGUID(), player->GetGUID(), corrosion, -2 });
        }
    }

    // Once a second every orb pulses where it is and goes on to where its player is now.
    void UpdateOrbs(uint32 diff)
    {
        _orbTimer += diff;
        if (_orbTimer < IN_MILLISECONDS)
            return;

        _orbTimer -= IN_MILLISECONDS;
        std::array<std::vector<Position>, 2> pulses;
        std::erase_if(_orbs, [this, &pulses](Orb& orb)
        {
            Creature* creature = me->GetMap()->GetCreature(orb.guid);
            if (!creature)
                return true;

            if (++orb.age < 0)
                return false;

            pulses[orb.corrosion].push_back(creature->GetPosition());
            creature->CastSpell(creature, orb.corrosion ? SPELL_ORB_OF_CORROSION_PULSE : SPELL_ORB_OF_CORRUPTION_PULSE,
                true);
            if (Player* target = ObjectAccessor::GetPlayer(*me, orb.target))
                if (target->IsInMap(me))
                    creature->GetMotionMaster()->MovePoint(1, target->GetPosition());

            if (orb.age < (orb.corrosion ? 4 : 7))
                return false;

            creature->DespawnOrUnsummon(500ms);
            return true;
        });

        for (uint32 kind = 0; kind < pulses.size(); ++kind)
        {
            if (pulses[kind].empty())
                continue;

            uint32 const spellId = kind ? SPELL_ORB_OF_CORROSION_PULSE : SPELL_ORB_OF_CORRUPTION_PULSE;
            for (Player* player : Fighters())
            {
                // A bot does not run from the orbs of the others: they count as one for it.
                uint32 count = uint32(std::ranges::count_if(pulses[kind], [player](Position const& place)
                {
                    return player->IsWithinDist2d(&place, 8.0f);
                }));
                if (IsBot(player))
                    count = std::min<uint32>(count, 1);
                if (count)
                    StrikeWith(me, player, spellId, float(count));
            }

            if (kind)
                for (Position const& place : pulses[kind])
                    AddZone(place, 8.0f, 180s, SPELL_DECAY, SPELL_DECAY_HIT, 2);
        }
    }

    void SendWave()
    {
        _waves.push_back(0.0f);
        if (Creature* wall = PlaceMark(me, WaveStart, 10s, SPELL_FURY_OF_THE_MAW_WAVE))
            wall->GetMotionMaster()->MovePoint(1, PointFrom(WaveStart, WaveLength, WaveStart.GetOrientation()),
                FORCED_MOVEMENT_NONE, WaveSpeed, false);
        // It takes everything along that lies on the platform.
        After(2s, [this]()
        {
            RemoveZones(SPELL_BILEWATER_CORROSION);
            RemoveZones(SPELL_DECAY_HIT);
        });
    }

    void UpdateWaves(uint32 diff)
    {
        if (_waves.empty())
            return;

        _waveTimer += diff;
        if (_waveTimer < 500)
            return;

        float const step = WaveSpeed * _waveTimer / IN_MILLISECONDS;
        _waveTimer = 0;
        for (float& front : _waves)
            front += step;
        std::erase_if(_waves, [](float front) { return front > WaveLength; });
        if (_waves.empty())
            return;

        float const x = std::cos(WaveStart.GetOrientation());
        float const y = std::sin(WaveStart.GetOrientation());
        for (Player* player : Fighters())
        {
            if (player->GetPositionZ() > LedgeZ)
                continue;

            float const way = (player->GetPositionX() - WaveStart.GetPositionX()) * x
                + (player->GetPositionY() - WaveStart.GetPositionY()) * y;
            if (std::ranges::none_of(_waves, [way](float front) { return std::abs(way - front) < WaveHalfDepth; }))
                continue;

            StrikeSparing(me, player, SPELL_FURY_OF_THE_MAW_HIT, 1);
            if (!IsBot(player) && player->IsAlive())
                player->KnockbackFrom(player->GetPositionX() - x, player->GetPositionY() - y, 6.0f, 2.0f);
        }
    }

    void SendBoat(Position const& from, Position const& to)
    {
        if (Creature* boat = me->SummonCreature(NPC_KVALDIR_LONGBOAT, from, TEMPSUMMON_TIMED_DESPAWN, 6000))
            boat->GetMotionMaster()->MovePoint(1, to, FORCED_MOVEMENT_NONE, from.GetExactDist2d(&to) / 4.0f, false);
    }

    void StartStageTwo()
    {
        _stageTwoIsDue = false;
        _stage = STAGE_TENTACLES;
        _energy = 0.0f;
        _storms = 0;
        events.Reset();
        me->InterruptNonMeleeSpells(false);
        me->CastSpell(me, StockClearAllDebuffs, true);
        RemoveAuraFor(me, SPELL_CORROSIVE_NOVA);
        DoCastSelf(SPELL_HELYA_OUT_OF_REACH, true);
        SetEnergy(me, 0);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        PutTo(me, HelyaOutsidePos);

        _tentaclesDead = 0;
        _tentacles = 0;
        std::size_t const count = IsMostlyBots(me->GetMap()) ? TentaclesInReach : GrippingTentacles.size();
        for (std::size_t i = 0; i < count; ++i)
        {
            Position const& place = GrippingTentacles[i];
            if (me->SummonCreature(NPC_GRIPPING_TENTACLE, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                ++_tentacles;
            me->SummonCreature(TentacleRoots[i], place);
        }

        events.ScheduleEvent(EVENT_STAGE_2, 5s);
    }

    void StartStageThree()
    {
        _stage = STAGE_CORRUPTION;
        _fury = false;
        events.Reset();
        me->InterruptNonMeleeSpells(false);
        RemoveAuraFor(me, SPELL_FURY_OF_THE_MAW_LONG);
        RemoveAuraFor(me, SPELL_HELYA_OUT_OF_REACH);
        summons.DespawnEntry(NPC_GRIPPING_TENTACLE_ROOT_1);
        summons.DespawnEntry(NPC_GRIPPING_TENTACLE_ROOT_2);
        PutTo(me, HelyaHomePos);
        events.ScheduleEvent(EVENT_STAGE_3, 5s);
    }

    AimedCast _aim;
    uint8 _stage = STAGE_WAITS;
    float _energy = 0.0f;
    uint32 _storms = 0;
    uint32 _tentacles = 0;
    uint32 _tentaclesDead = 0;
    bool _stageTwoIsDue = false;
    bool _fury = false;
    bool _introduced = false;
    uint32 _introTimer = 0;
    uint32 _taintTimer = 0;
    uint32 _orbTimer = 0;
    uint32 _waveTimer = 0;
    std::vector<Orb> _orbs;
    std::vector<float> _waves;          // how far each of them has come
    GuidVector _tainted;
};

// Bilewater Slime: bursts when its 15 seconds are over. Its death is a burst as well (boss_helya_tov).
struct npc_bilewater_slime_tov : public ScriptedAI
{
    npc_bilewater_slime_tov(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        DoCastSelf(SPELL_LIQUEFACTION_SHRINKS, true);
        DoCastSelf(SPELL_LIQUEFACTION);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SpellFor(me, SPELL_LIQUEFACTION))
            return;

        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* helya = instance->GetCreature(DATA_HELYA))
                helya->AI()->SetGUID(me->GetGUID(), DATA_SLIME_BURSTS);
        me->DespawnOrUnsummon(500ms);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// Striking Tentacle: comes down on a line of 45 yards. Those under it share the blow; if there is nobody it shakes the
// whole platform.
struct npc_striking_tentacle_tov : public ScriptedAI
{
    npc_striking_tentacle_tov(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetFaction(FACTION_MONSTER_2);
        MakeProp(me);
        events.Reset();
        events.ScheduleEvent(EVENT_STRIKE, 1s);
        SayIfText(me, me->GetExactDist2d(&HelyaHomePos) < 30.0f ? EMOTE_TENTACLE_NEAR : EMOTE_TENTACLE_FAR);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SpellFor(me, SPELL_TENTACLE_STRIKE))
            return;

        std::vector<Player*> const around = GetFighters(me->GetMap(), HelyaRoomCenter, HelyaRoomRadius);
        std::vector<Player*> hit = around;
        std::erase_if(hit, [this](Player* player)
        {
            return !me->IsWithinDist2d(player, 45.0f) || std::abs(player->GetPositionZ() - me->GetPositionZ()) > 12.0f
                || DistanceToRay(me->GetPosition(), me->GetOrientation(), player->GetPosition()) > 6.0f;
        });
        for (Player* player : hit)
            StrikeSparing(me, player, SPELL_TENTACLE_STRIKE, 40, 1.0f / hit.size());
        if (!hit.empty())
            return;

        DoCastSelf(SPELL_TENTACLE_SLAM, true);
        for (Player* player : around)
            StrikeSparing(me, player, SPELL_TENTACLE_SLAM, 35);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        if (events.ExecuteEvent() != EVENT_STRIKE)
            return;

        std::vector<Player*> players = GetFighters(me->GetMap(), me->GetPosition(), 60.0f);
        auto const nearest = std::ranges::min_element(players, { }, [this](Player* player)
        {
            return me->GetExactDist2d(player);
        });
        if (nearest != players.end())
            FaceNow(me, *nearest);
        DoCastSelf(SPELL_TENTACLE_STRIKE);
    }

private:
    EventMap events;
};

// Gripping Tentacle: holds the platform and strikes at who is in its reach.
struct npc_gripping_tentacle_tov : public TOVAddAI
{
    npc_gripping_tentacle_tov(Creature* creature) : TOVAddAI(creature)
    {
        me->SetCombatMovement(false);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 2);
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }
};

// Grimelord
struct npc_grimelord_tov : public TOVAddAI
{
    npc_grimelord_tov(Creature* creature) : TOVAddAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FETID_ROT, 7s);
        events.ScheduleEvent(EVENT_ANCHOR_SLAM, 12s);
        events.ScheduleEvent(EVENT_SLUDGE_NOVA, IsHeroic() ? 14s : 17s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SpellFor(me, SPELL_ANCHOR_SLAM))
            Slam();
        else if (spell->Id == SpellFor(me, SPELL_SLUDGE_NOVA))
            for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 15.0f))
            {
                StrikeSparing(me, player, SPELL_SLUDGE_NOVA, 20);
                PushFrom(me->GetPosition(), player, 14.0f, 14.0f);
            }
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        TOVAddAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FETID_ROT:
                for (Player* player : PickVictims(me, 70.0f, 2, SPELL_FETID_ROT))
                    Infect(player);
                events.ScheduleEvent(EVENT_FETID_ROT, IsHeroic() ? 12200ms : 15800ms);
                break;
            case EVENT_ANCHOR_SLAM:
                DoCastVictim(SPELL_ANCHOR_SLAM);
                events.ScheduleEvent(EVENT_ANCHOR_SLAM, IsHeroic() ? 12000ms : 14600ms);
                break;
            case EVENT_SLUDGE_NOVA:
                DoCastSelf(SPELL_SLUDGE_NOVA);
                events.ScheduleEvent(EVENT_SLUDGE_NOVA, 24300ms);
                break;
            default:
                break;
        }
    }

private:
    // Three stacks, one less every three seconds; the last one bursts over who stands beside its carrier.
    void Infect(Player* player)
    {
        Aura* aura = HoldAura(me, player, SPELL_FETID_ROT, 9500ms);
        if (!aura)
            return;

        aura->SetMaxDuration(9500);
        aura->SetStackAmount(3);
        for (int32 left : { 3, 2, 1 })
            scheduler.Schedule(Seconds((4 - left) * 3),
                [this, left, guid = player->GetGUID()](TaskContext const& /*context*/)
            {
                Player* carrier = ObjectAccessor::GetPlayer(*me, guid);
                Aura* rot = carrier && carrier->IsInMap(me) ? GetAuraFor(carrier, SPELL_FETID_ROT) : nullptr;
                if (!rot)
                    return;

                StrikeWith(me, carrier, SPELL_FETID_ROT_TICK, float(left));
                if (!carrier->IsAlive())
                    return;

                if (left > 1)
                {
                    if (Aura* still = GetAuraFor(carrier, SPELL_FETID_ROT))
                        still->SetStackAmount(uint8(left - 1));
                    return;
                }

                RemoveAuraFor(carrier, SPELL_FETID_ROT);
                me->CastSpell(carrier, SPELL_FETID_ROT_BURST, true);
                for (Player* victim : GetFighters(me->GetMap(), carrier->GetPosition(), 5.0f))
                    StrikeSparing(me, victim, SPELL_FETID_ROT_BURST, 6);
            });
    }

    // On the tank and who stands beside him. Four more blows of the same size in the six seconds after it would kill a
    // bot, which does not know whom to hand him over to: only players get the weakness.
    void Slam()
    {
        Unit* victim = me->GetVictim();
        if (!victim)
            return;

        for (Player* player : GetFighters(me->GetMap(), victim->GetPosition(), 6.0f))
        {
            int32 const damage = ValueOf(me, SPELL_ANCHOR_SLAM, EFFECT_1);
            StrikeFor(me, player, SPELL_ANCHOR_SLAM, SpareBot(player, damage, player == victim ? 45 : 20));
            if (!player->IsAlive())
                continue;

            if (!IsBot(player))
                me->AddAura(SpellFor(me, SPELL_ANCHOR_SLAM), player);
            PushFrom(me->GetPosition(), player, 3.0f, 10.0f);
        }
    }
};

// Night Watch Mariner
struct npc_night_watch_mariner_tov : public TOVAddAI
{
    npc_night_watch_mariner_tov(Creature* creature) : TOVAddAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_GIVE_NO_QUARTER, 7s);
        events.ScheduleEvent(EVENT_GHOSTLY_RAGE, 10s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_LANTERN, HasAuraFor(me, SPELL_RALLY_OF_THE_KVALDIR) ? 35s : 30s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SpellFor(me, SPELL_GIVE_NO_QUARTER))
            Shoot();
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        // His lantern shines while he channels: every half second a little more.
        if (me->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
        {
            _lanternTimer += diff;
            if (_lanternTimer >= 500)
            {
                _lanternTimer = 0;
                float const factor = 1.0f + 0.75f * std::min<uint32>(_pulses++, 9);
                for (Player* player : GetFighters(me->GetMap(), HelyaRoomCenter, HelyaRoomRadius))
                    StrikeSparing(me, player, SPELL_LANTERN_OF_DARKNESS_PULSE, 3, factor);
            }
        }

        TOVAddAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_GIVE_NO_QUARTER:
                DoCastSelf(SPELL_GIVE_NO_QUARTER);
                events.ScheduleEvent(EVENT_GIVE_NO_QUARTER, IsHeroic() ? 6100ms : 9300ms);
                break;
            case EVENT_GHOSTLY_RAGE:
                DoCastSelf(SPELL_GHOSTLY_RAGE);
                events.ScheduleEvent(EVENT_GHOSTLY_RAGE, 9700ms);
                break;
            case EVENT_LANTERN:
                _pulses = 0;
                _lanternTimer = 0;
                DoCastSelf(SPELL_LANTERN_OF_DARKNESS);
                break;
            default:
                break;
        }
    }

private:
    // A shot at a place where somebody stands now.
    void Shoot()
    {
        for (Player* target : PickVictims(me, 100.0f, 1))
        {
            Position const place = target->GetPosition();
            me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                SPELL_GIVE_NO_QUARTER_MISSILE, true);
            scheduler.Schedule(Milliseconds(uint32(me->GetExactDist(&place) / 13.3333f * IN_MILLISECONDS)),
                [this, place](TaskContext const& /*context*/)
            {
                for (Player* player : GetFighters(me->GetMap(), place, 8.0f))
                    StrikeSparing(me, player, SPELL_GIVE_NO_QUARTER_HIT, 15);
            });
        }
    }

    uint32 _pulses = 0;
    uint32 _lanternTimer = 0;
};

// Decaying Minion: the longer it stands the harder it hits. Its death leaves Decay (boss_helya_tov).
struct npc_decaying_minion_tov : public TOVAddAI
{
    npc_decaying_minion_tov(Creature* creature) : TOVAddAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override { events.ScheduleEvent(EVENT_VIGOR, 8s); }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        DoCastSelf(SPELL_VIGOR, true);
        events.ScheduleEvent(EVENT_VIGOR, 9s);
    }
};

void AddSC_boss_helya_tov_dc()
{
    RegisterTOVCreatureAI(boss_helya_tov);
    RegisterTOVCreatureAI(npc_bilewater_slime_tov);
    RegisterTOVCreatureAI(npc_striking_tentacle_tov);
    RegisterTOVCreatureAI(npc_gripping_tentacle_tov);
    RegisterTOVCreatureAI(npc_grimelord_tov);
    RegisterTOVCreatureAI(npc_night_watch_mariner_tov);
    RegisterTOVCreatureAI(npc_decaying_minion_tov);
}
