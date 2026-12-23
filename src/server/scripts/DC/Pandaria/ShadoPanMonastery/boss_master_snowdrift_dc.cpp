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
 * Shado-Pan Monastery (map 959): the lesson of the novices and Master Snowdrift.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/ShadopanMonastery/boss_master_snowdrift.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_master_snowdrift                  creature 56541
 *   npc_snowdrift_clone                    creature 56713
 *   npc_spm_pandaren_referee               creature 56505
 *   npc_snowdrift_novice                   creature 56395
 *   npc_snowdrift_miniboss                 creatures 56472 (Fragrant Lotus), 56473 (Flying Snow)
 *   npc_spm_jade_staff                     creature 56678
 *   npc_snowdrift_fireball                 creature 59225
 *   AreaTrigger_at_before_snowdrift        areatrigger 7088
 *   spell_spm_swirling_steel               106699
 *   spell_snowdrift_ball_of_fire           106721
 *   spell_snowdrift_ball_of_fire_aura      106825
 *   spell_snowdrift_hurl_chi               106825
 *   spell_snowdrift_tornado_slam           106332
 *   spell_snowdrift_tornado_slam_effect    106352
 *   spell_snowdrift_parry_stance           106454
 *   spell_snowdrift_copy_health            122074
 *   spell_snowdrift_ball_of_fire_damage    115324, 115325
 *   spell_snowdrift_fists_of_fury          106853
 *   spell_spm_parry_stance                 106447
 *
 * The lesson: 24 novices, five at a time, then Fragrant Lotus and Flying Snow. They yield instead of dying and kneel
 * down around the referee. Then Snowdrift goes to his dojo and fights: fists and kicks to 50 %, three rounds of
 * Hurl Chi between two copies of himself, and the parry stance and Tornado Slam to the end. He yields too.
 *
 * DC deltas vs LoA:
 *   * Snowdrift stays in combat through the rounds of Hurl Chi (LoA took him out of it): AC resets the encounter when
 *     a boss leaves combat. While he is hidden he cannot be hurt. The blow that ends the first phase cannot end the
 *     fight.
 *   * The places the students kneel on: LoA kept them in the instance script and took any of them. The referee now
 *     holds them, by their distance: the two nearest for the two masters, the inner ring for the novices, the outer
 *     rings for the novices once the two masters come (and for the last five, who find the inner ring full).
 *   * Tornado Slam: the target boards Snowdrift, he leaps, and the landing deals the 30 % of the maximum health of
 *     106352 (its MoP effect does not exist in 3.3.5). LoA let the player do the leap. A slam that goes wrong lets
 *     the player go after three seconds.
 *   * The fixate of Chase Down and of Whirling Steel is the threat manager's (the aura type is not in 3.3.5).
 *   * Parry Stance answers one hit a second at the most; LoA answered every hit.
 *   * Hurl Chi and the copies throw at a random player in front of them, LoA at the first one its search found.
 *   * The staff of Fragrant Lotus goes when she yields.
 *   * No currency, challenge mode or achievement code.
 */

#include "AreaTriggerScript.h"
#include "Containers.h"
#include "GameTime.h"
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "ThreatManager.h"
#include "Vehicle.h"
#include "../pandaria_script_helpers.h"
#include "shadopan_monastery_dc.h"
#include <algorithm>
#include <vector>

namespace ShadoPanMonastery::MasterSnowdrift
{
enum Texts
{
    SAY_INTRO_1                         = 0,
    SAY_INTRO_2                         = 1,
    SAY_NOVICES_START                   = 2,
    SAY_NOVICES_DONE                    = 3,
    SAY_MASTERS_START                   = 4,
    SAY_MASTERS_DONE                    = 5,
    SAY_OUTRO_1                         = 6,
    SAY_OUTRO_2                         = 7,
    SAY_AGGRO                           = 8,
    SAY_YIELD                           = 9,
    SAY_SLAY                            = 10,
    SAY_PHASE_2                         = 11,
    SAY_PHASE_3                         = 12,
    SAY_NOVICES_LEARN                   = 13,

    EMOTE_WHIRLING_STEEL                = 0
};

enum Spells
{
    // Snowdrift
    SPELL_FISTS_OF_FURY                 = 106853,
    SPELL_TORNADO_KICK                  = 106434,
    SPELL_SMOKE_BOMB                    = 110444,
    SPELL_HURL_CHI                      = 106825,
    SPELL_BALL_OF_FIRE                  = 113760,
    SPELL_PARRY_STANCE                  = 106454,
    SPELL_QUIVERING_PALM                = 106422,
    SPELL_CHASE_DOWN                    = 118961,
    SPELL_TORNADO_SLAM                  = 106330,
    SPELL_TORNADO_SLAM_IMPACT           = 106352,
    SPELL_COPY_HEALTH                   = 122074,

    // Fireball
    SPELL_BALL_OF_FIRE_BLUE             = 106534,
    SPELL_BALL_OF_FIRE_RED              = 106535,
    SPELL_BALL_OF_FIRE_HIT_BLUE         = 115324,
    SPELL_BALL_OF_FIRE_HIT_RED          = 115325,

    // Students
    SPELL_JUMP                          = 106046,
    SPELL_FLYING_KICK                   = 106439,
    SPELL_HUNDRED_HAND_STRIKE           = 106428,
    SPELL_PALM_STRIKE                   = 106421,
    SPELL_NOVICE_PARRY_STANCE           = 106447,
    SPELL_RELEASE_STAFF                 = 68576,
    SPELL_CALL_STAFF                    = 106681,
    SPELL_JADE_STAFF_PROTECTION         = 106620,
    SPELL_STAFF_STRIKE                  = 106659,
    SPELL_WHIRLING_STEEL                = 106646
};

enum Events
{
    // Snowdrift: outside of the fight
    EVENT_WAIT_FOR_LESSON               = 1,
    EVENT_CHECK_WIPE,
    EVENT_INTRO_1,
    EVENT_INTRO_2,
    EVENT_LESSON_BEGINS,
    EVENT_OUTRO_1,
    EVENT_OUTRO_2,
    EVENT_READY_TO_FIGHT,

    // Snowdrift: the fight
    EVENT_FIGHT_BEGINS,
    EVENT_CHECK_DOJO,
    EVENT_FISTS_OF_FURY,
    EVENT_FISTS_OVER,
    EVENT_TORNADO_KICK,
    EVENT_HIDE,
    EVENT_APPEAR,
    EVENT_PARRY_STANCE,
    EVENT_TORNADO_SLAM,
    EVENT_SLAM_CHASE,
    EVENT_SLAM_OVER,

    // Referee
    EVENT_NEXT_NOVICE,
    EVENT_NOVICES_MAKE_ROOM,
    EVENT_MASTERS_COME,

    // Students
    EVENT_LEAP_IN,
    EVENT_ATTACK,
    EVENT_LEAP_TO_PLACE,
    EVENT_KNEEL,
    EVENT_SUMMON_STAFF,
    EVENT_FLYING_KICK,
    EVENT_HUNDRED_HAND_STRIKE,
    EVENT_PALM_STRIKE,
    EVENT_NOVICE_PARRY_STANCE,
    EVENT_BALL_OF_FIRE,
    EVENT_RELEASE_STAFF,
    EVENT_CALL_STAFF,
    EVENT_WHIRLING_STEEL,
    EVENT_STAFF_STRIKE,
    EVENT_ROLL
};

enum Phases
{
    PHASE_LESSON                        = 0,
    PHASE_FISTS                         = 1,
    PHASE_HURL_CHI                      = 2,
    PHASE_PARRY                         = 3,
    PHASE_YIELDED                       = 4
};

enum Points
{
    POINT_SLAM                          = 1
};

// SetGUID ids of the students: the place the referee has for them
enum Places
{
    PLACE_KEEP                          = 0,    // go there after the salute
    PLACE_CHANGE                        = 1     // get up and go there now
};

uint8 const NovicesAtOnce = 5;
uint8 const NovicesInAll = 24;
uint8 const HurlChiRounds = 3;
float const DojoRange = 41.0f;
float const ChargeSpeed = 25.0f;
float const BallOfFireRange = 150.0f;
float const BallOfFireHitRange = 0.5f;
float const BallOfFireWay = 100.0f;
float const SlamLeapDistance = 6.0f;
float const SlamLeapSpeedXY = 5.0f;
float const SlamLeapSpeedZ = 21.0f;
int32 const SlamHealthPct = 30;

// The distances of the kneeling places (56397) from the referee
float const PlaceRangeMin = 5.0f;
float const PlaceRangeInner = 16.5f;            // up to here: the two masters
float const PlaceRangeOuter = 18.5f;            // up to here: the inner ring of the novices
float const PlaceRangeMax = 25.5f;

Position const LessonPos = { 3680.56f, 3045.27f, 816.20f, 4.114f };
Position const DojoPos = { 3713.60f, 3091.87f, 817.31f, 4.114f };

std::array<Position, 3> const HurlChiPositions =
{{
    { 3683.37f, 3087.65f, 815.70f, 5.67f },
    { 3719.41f, 3062.31f, 815.70f, 1.79f },
    { 3718.04f, 3097.97f, 817.40f, 3.46f }
}};

std::array<Position, 7> const LeapPositions =
{{
    { 3657.27f, 3039.42f, 804.30f, 4.06f },
    { 3659.71f, 3037.72f, 804.30f, 4.06f },
    { 3662.04f, 3036.03f, 804.30f, 4.06f },
    { 3675.17f, 3026.88f, 804.30f, 4.08f },
    { 3677.58f, 3025.08f, 804.30f, 4.08f },
    { 3680.14f, 3023.08f, 804.30f, 4.06f },
    { 3682.78f, 3021.06f, 804.30f, 4.06f }
}};

std::array<Position, 5> const NoviceSpawnPositions =
{{
    { 3708.56f, 3039.60f, 816.28f, 4.06f },
    { 3699.19f, 3049.62f, 816.28f, 4.06f },
    { 3688.03f, 3055.68f, 816.28f, 4.06f },
    { 3675.10f, 3066.98f, 816.28f, 4.06f },
    { 3668.95f, 3070.81f, 816.28f, 4.06f }
}};

Position const FragrantLotusSpawnPos = { 3683.72f, 3053.94f, 816.28f, 4.06f };
Position const FlyingSnowSpawnPos = { 3687.77f, 3051.30f, 816.28f, 4.06f };

// A fireball rolls where its thrower looks: at a random player in front of it, or straight on without one.
void ThrowBallOfFire(Creature* thrower)
{
    std::vector<Player*> players;
    for (auto const& ref : thrower->GetMap()->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && !player->IsGameMaster() && thrower->IsWithinDistInMap(player, BallOfFireRange) &&
                thrower->isInFront(player))
                players.push_back(player);

    if (!players.empty())
        DCPandariaSPM::FaceNow(thrower, Acore::Containers::SelectRandomContainerElement(players));

    thrower->CastSpell(thrower, SPELL_BALL_OF_FIRE, true);
}

struct boss_master_snowdrift : public BossAI
{
    boss_master_snowdrift(Creature* creature) : BossAI(creature, DATA_MASTER_SNOWDRIFT) { }

    void InitializeAI() override
    {
        me->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);

        if (instance->GetBossState(DATA_MASTER_SNOWDRIFT) == DONE)
        {
            _phase = PHASE_YIELDED;
            me->SetReactState(REACT_PASSIVE);
            me->SetFaction(FACTION_FRIENDLY);
            me->SetNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);
            me->SetStandState(UNIT_STAND_STATE_KNEEL);
            // He is waiting in the Sealed Chambers then (64387).
            if (instance->GetBossState(DATA_TARAN_ZHU) == DONE)
                me->SetVisible(false);
            return;
        }

        me->setActive(true);
        if (instance->GetData(DATA_SNOWDRIFT_EVENT) != DONE)
            _script.ScheduleEvent(EVENT_WAIT_FOR_LESSON, 1ms);

        BossAI::InitializeAI();
    }

    void Reset() override
    {
        if (_phase == PHASE_YIELDED)
            return;

        _Reset();
        _slamTargetGUID.Clear();
        _hurlChiRound = 0;
        _fistsActive = false;
        ShowHimself();
        me->SetRegeneratingHealth(true);

        if (instance->GetData(DATA_SNOWDRIFT_EVENT) == DONE)
        {
            _phase = PHASE_FISTS;
            me->SetReactState(REACT_AGGRESSIVE);
        }
        else
        {
            _phase = PHASE_LESSON;
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
            me->SetReactState(REACT_PASSIVE);
        }
    }

    // The dojo's door closes behind the group two and a half seconds later (EVENT_FIGHT_BEGINS).
    void JustEngagedWith(Unit* /*who*/) override
    {
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DoZoneInCombat();
        events.ScheduleEvent(EVENT_FIGHT_BEGINS, 2500ms);
        events.ScheduleEvent(EVENT_CHECK_DOJO, 2s);
        events.ScheduleEvent(EVENT_FISTS_OF_FURY, 15s);
        events.ScheduleEvent(EVENT_TORNADO_KICK, 30s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_phase == PHASE_YIELDED)
            return;

        EndSlam();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    // The copies only throw: unlike BossAI, do not pull them into the fight.
    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SAY_SLAY);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damagetype,
        SpellSchoolMask damageSchoolMask) override
    {
        if (_phase == PHASE_YIELDED || _hidden)
        {
            damage = 0;
            return;
        }

        BossAI::DamageTaken(attacker, damage, damagetype, damageSchoolMask);

        if (_phase == PHASE_FISTS && me->HealthBelowPctDamaged(50, damage))
        {
            if (damage >= me->GetHealth())
                damage = me->GetHealth() - 1;

            StartHurlChiPhase();
            return;
        }

        if (damage >= me->GetHealth())
        {
            damage = 0;
            GiveUp();
        }
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_SNOWDRIFT_START_LESSON:
                _script.Reset();
                _script.ScheduleEvent(EVENT_CHECK_WIPE, 500ms);
                _script.ScheduleEvent(EVENT_INTRO_1, 1s);
                break;
            case ACTION_SNOWDRIFT_NOVICES_START:
                DCPandaria::SayIfText(me, SAY_NOVICES_START);
                break;
            case ACTION_SNOWDRIFT_NOVICES_LEARN:
                DCPandaria::SayIfText(me, SAY_NOVICES_LEARN);
                break;
            case ACTION_SNOWDRIFT_NOVICES_DONE:
                DCPandaria::SayIfText(me, SAY_NOVICES_DONE);
                break;
            case ACTION_SNOWDRIFT_MINIBOSSES_START:
                DCPandaria::SayIfText(me, SAY_MASTERS_START);
                break;
            case ACTION_SNOWDRIFT_MINIBOSSES_DONE:
                DCPandaria::SayIfText(me, SAY_MASTERS_DONE);
                _script.Reset();
                _script.ScheduleEvent(EVENT_OUTRO_1, 6350ms);
                break;
            case ACTION_SNOWDRIFT_FISTS_OVER:
                EndFists();
                break;
            case ACTION_SNOWDRIFT_HURL_CHI_OVER:
                if (_phase != PHASE_HURL_CHI)
                    break;

                if (++_hurlChiRound < HurlChiRounds)
                    Hide();
                else
                    StartParryPhase();
                break;
            default:
                break;
        }
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (!apply || passenger->GetGUID() != _slamTargetGUID)
            return;

        me->GetMotionMaster()->MoveJump(DCPandariaSPM::GetPositionAhead(me, SlamLeapDistance, me->GetOrientation()),
            SlamLeapSpeedXY, SlamLeapSpeedZ, POINT_SLAM);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        // The landing: handled by the next update, the motion master is still busy with the leap here.
        if (type == EFFECT_MOTION_TYPE && pointId == POINT_SLAM && !_slamTargetGUID.IsEmpty())
        {
            _slamLanded = true;
            events.RescheduleEvent(EVENT_SLAM_OVER, 1ms);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _script.Update(diff);
        while (uint32 const eventId = _script.ExecuteEvent())
            RunScript(eventId);

        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_FIGHT_BEGINS:
                    _JustEngagedWith(me->GetVictim());
                    break;
                case EVENT_CHECK_DOJO:
                    if (me->GetExactDist2d(&me->GetHomePosition()) > DojoRange)
                    {
                        EnterEvadeMode(EVADE_REASON_BOUNDARY);
                        return;
                    }
                    events.Repeat(2s);
                    break;
                case EVENT_FISTS_OF_FURY:
                    if (Unit* victim = me->GetVictim())
                    {
                        _fistsActive = true;
                        me->SetReactState(REACT_PASSIVE);
                        me->AttackStop();
                        DCPandariaSPM::FaceNow(me, victim);
                        DoCastSelf(SPELL_FISTS_OF_FURY);
                        events.ScheduleEvent(EVENT_FISTS_OVER, 6500ms);
                    }
                    events.ScheduleEvent(EVENT_FISTS_OF_FURY, 15s);
                    break;
                case EVENT_FISTS_OVER:
                    EndFists();
                    break;
                case EVENT_TORNADO_KICK:
                    DoCastSelf(SPELL_TORNADO_KICK);
                    events.Repeat(30s);
                    break;
                case EVENT_HIDE:
                    Hide();
                    break;
                case EVENT_APPEAR:
                    Appear();
                    break;
                case EVENT_PARRY_STANCE:
                    DoCastSelf(SPELL_PARRY_STANCE);
                    events.ScheduleEvent(EVENT_TORNADO_SLAM, 12s, 15s);
                    break;
                case EVENT_TORNADO_SLAM:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                    {
                        _slamTargetGUID = target->GetGUID();
                        _slamLanded = false;
                        DoCast(target, SPELL_CHASE_DOWN, true);
                        me->GetThreatMgr().FixateTarget(target);
                        events.ScheduleEvent(EVENT_SLAM_CHASE, 500ms);
                    }
                    else
                        events.ScheduleEvent(EVENT_PARRY_STANCE, 13s, 15s);
                    break;
                case EVENT_SLAM_CHASE:
                    ChaseDown();
                    break;
                case EVENT_SLAM_OVER:
                    EndSlam();
                    events.ScheduleEvent(EVENT_PARRY_STANCE, 13s, 15s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (_phase != PHASE_HURL_CHI)
            DoMeleeAttackIfReady();
    }

private:
    void RunScript(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_WAIT_FOR_LESSON:
                me->NearTeleportTo(LessonPos.GetPositionX(), LessonPos.GetPositionY(), LessonPos.GetPositionZ(),
                    LessonPos.GetOrientation());
                break;
            case EVENT_CHECK_WIPE:
                if (DCPandariaSPM::IsWipe(me->GetMap()))
                {
                    _script.Reset();
                    DCPandariaSPM::SendAction(instance, DATA_SNOWDRIFT_REFEREE, ACTION_REFEREE_RESET);
                    instance->SetData(DATA_SNOWDRIFT_EVENT, FAIL);
                }
                else
                    _script.Repeat(500ms);
                break;
            case EVENT_INTRO_1:
                DCPandaria::SayIfText(me, SAY_INTRO_1);
                _script.ScheduleEvent(EVENT_INTRO_2, 7400ms);
                break;
            case EVENT_INTRO_2:
                DCPandaria::SayIfText(me, SAY_INTRO_2);
                _script.ScheduleEvent(EVENT_LESSON_BEGINS, 10500ms);
                break;
            case EVENT_LESSON_BEGINS:
                DCPandariaSPM::SendAction(instance, DATA_SNOWDRIFT_REFEREE, ACTION_REFEREE_START);
                break;
            case EVENT_OUTRO_1:
                DCPandaria::SayIfText(me, SAY_OUTRO_1);
                _script.ScheduleEvent(EVENT_OUTRO_2, 7300ms);
                break;
            case EVENT_OUTRO_2:
                instance->SetData(DATA_SNOWDRIFT_EVENT, DONE);
                DCPandaria::SayIfText(me, SAY_OUTRO_2);
                me->GetMotionMaster()->MoveCharge(DojoPos.GetPositionX(), DojoPos.GetPositionY(),
                    DojoPos.GetPositionZ(), ChargeSpeed);
                _script.ScheduleEvent(EVENT_READY_TO_FIGHT, 4s);
                break;
            case EVENT_READY_TO_FIGHT:
                // The charge took about two seconds; this puts him on his spot in any case.
                me->NearTeleportTo(DojoPos.GetPositionX(), DojoPos.GetPositionY(), DojoPos.GetPositionZ(),
                    DojoPos.GetOrientation());
                Reset();
                break;
            default:
                break;
        }
    }

    void EndFists()
    {
        if (!_fistsActive)
            return;

        _fistsActive = false;
        events.CancelEvent(EVENT_FISTS_OVER);
        if (_phase == PHASE_FISTS)
            me->SetReactState(REACT_AGGRESSIVE);
    }

    void StartHurlChiPhase()
    {
        _phase = PHASE_HURL_CHI;
        _fistsActive = false;
        _hurlChiRound = 0;
        events.Reset();
        // A group that hits 50 % within two and a half seconds still gets the door closed.
        if (instance->GetBossState(DATA_MASTER_SNOWDRIFT) != IN_PROGRESS)
            events.ScheduleEvent(EVENT_FIGHT_BEGINS, 1ms);

        DCPandaria::SayIfText(me, SAY_PHASE_2);
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_TORNADO_KICK);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->SetRegeneratingHealth(false);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->StopMoving();
        events.ScheduleEvent(EVENT_HIDE, 7s);
    }

    void Hide()
    {
        _hidden = true;
        summons.DespawnEntry(NPC_SNOWDRIFT_CLONE);
        DoCastSelf(SPELL_SMOKE_BOMB, true);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetVisible(false);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        events.ScheduleEvent(EVENT_APPEAR, 2s);
    }

    void Appear()
    {
        std::array<Position, 3> positions = HurlChiPositions;
        Acore::Containers::RandomShuffle(positions);

        me->NearTeleportTo(positions[0].GetPositionX(), positions[0].GetPositionY(), positions[0].GetPositionZ(),
            positions[0].GetOrientation());
        ShowHimself();
        DoCastSelf(SPELL_SMOKE_BOMB, true);
        DoCastSelf(SPELL_HURL_CHI, true);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        for (uint8 i = 1; i < positions.size(); ++i)
            if (Creature* clone = me->SummonCreature(NPC_SNOWDRIFT_CLONE, positions[i], TEMPSUMMON_CORPSE_DESPAWN))
                clone->CastSpell(clone, SPELL_SMOKE_BOMB, true);
    }

    void ShowHimself()
    {
        _hidden = false;
        me->SetVisible(true);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    }

    void StartParryPhase()
    {
        _phase = PHASE_PARRY;
        events.Reset();
        events.ScheduleEvent(EVENT_CHECK_DOJO, 2s);
        DCPandaria::SayIfText(me, SAY_PHASE_3);
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetRegeneratingHealth(true);
        DoZoneInCombat();
        summons.DoAction(ACTION_CLONE_BALLS_OF_FIRE);
        events.ScheduleEvent(RAND(EVENT_PARRY_STANCE, EVENT_TORNADO_SLAM), 12s, 15s);
    }

    void ChaseDown()
    {
        Unit* target = ObjectAccessor::GetUnit(*me, _slamTargetGUID);
        if (!target || !target->IsAlive() || !target->HasAura(SPELL_CHASE_DOWN, me->GetGUID()))
        {
            events.ScheduleEvent(EVENT_SLAM_OVER, 1ms);
            return;
        }

        if (!me->IsWithinMeleeRange(target))
        {
            events.ScheduleEvent(EVENT_SLAM_CHASE, 500ms);
            return;
        }

        // The target boards him (106332), and he leaps with it: PassengerBoarded, MovementInform.
        DoCast(target, SPELL_TORNADO_SLAM);
        events.ScheduleEvent(EVENT_SLAM_OVER, 3s);
    }

    void EndSlam()
    {
        if (_slamTargetGUID.IsEmpty())
            return;

        Unit* target = ObjectAccessor::GetUnit(*me, _slamTargetGUID);
        _slamTargetGUID.Clear();
        me->GetThreatMgr().ClearFixate();
        if (Vehicle* vehicle = me->GetVehicleKit())
            vehicle->RemoveAllPassengers();

        if (target)
        {
            target->RemoveAurasDueToSpell(SPELL_CHASE_DOWN);
            if (_slamLanded && target->IsAlive())
                target->CastSpell(target, SPELL_TORNADO_SLAM_IMPACT, TRIGGERED_FULL_MASK, nullptr, nullptr,
                    me->GetGUID());
        }

        _slamLanded = false;
    }

    // He is defeated, not dead: the encounter counts as done, and he has a quest for the group.
    void GiveUp()
    {
        _phase = PHASE_YIELDED;
        _slamLanded = false;
        EndSlam();
        _script.Reset();
        _JustDied();
        DCPandaria::SayIfText(me, SAY_YIELD);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->GetMap()->UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, NPC_MASTER_SNOWDRIFT, me);
        // Nobody kills him, so the seasonal chest and the other counters of slain bosses hear it from here
        if (Player* victor = me->GetLootRecipient())
            if (victor->IsInMap(me))
                sScriptMgr->OnPlayerCreatureKill(victor, me);
        DCPandariaSPM::YieldFight(me);
        me->SetStandState(UNIT_STAND_STATE_KNEEL);
        me->SetNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);
    }

    EventMap _script;
    ObjectGuid _slamTargetGUID;
    uint8 _phase = PHASE_LESSON;
    uint8 _hurlChiRound = 0;
    bool _fistsActive = false;
    bool _hidden = false;
    bool _slamLanded = false;
};

// 56713 - a copy of Snowdrift: as hurt as he is, throws with him and stays through the last phase.
struct npc_snowdrift_clone : public ScriptedAI
{
    npc_snowdrift_clone(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetRegeneratingHealth(false);
        DoCastSelf(SPELL_COPY_HEALTH, true);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_CLONE_BALLS_OF_FIRE)
            events.RescheduleEvent(EVENT_BALL_OF_FIRE, 1s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (events.ExecuteEvent() == EVENT_BALL_OF_FIRE)
        {
            ThrowBallOfFire(me);
            events.Repeat(2s);
        }
    }
};

// 56505 - the referee: sends the students in and gives each of them a place to kneel on.
struct npc_spm_pandaren_referee : public ScriptedAI
{
    npc_spm_pandaren_referee(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()),
        _summons(creature) { }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_REFEREE_START:
                StopLesson();
                FindPlaces();
                DCPandariaSPM::SendAction(_instance, DATA_MASTER_SNOWDRIFT, ACTION_SNOWDRIFT_NOVICES_START);
                for (uint8 i = 0; i < NovicesAtOnce; ++i)
                    SummonNovice(NoviceSpawnPositions[i]);
                break;
            case ACTION_REFEREE_RESET:
                StopLesson();
                break;
            default:
                break;
        }
    }

    // A student has yielded.
    void SetGUID(ObjectGuid const& guid, int32 action) override
    {
        Creature* student = ObjectAccessor::GetCreature(*me, guid);
        if (!student || !student->IsAIEnabled)
            return;

        if (action == ACTION_REFEREE_NOVICE_DEFEATED)
        {
            ObjectGuid place = TakePlace(_innerPlaces);
            if (!place.IsEmpty())
                _innerNovices.push_back(guid);
            else
                place = TakePlace(_outerPlaces);

            student->AI()->SetGUID(place, PLACE_KEEP);

            if (++_novicesDefeated == NovicesInAll)
            {
                DCPandariaSPM::SendAction(_instance, DATA_MASTER_SNOWDRIFT, ACTION_SNOWDRIFT_NOVICES_DONE);
                events.ScheduleEvent(EVENT_NOVICES_MAKE_ROOM, 8s);
            }
            else if (_novicesCalled < NovicesInAll)
            {
                ++_novicesCalled;
                events.ScheduleEvent(EVENT_NEXT_NOVICE, 1s, 3s);
                if (_novicesCalled == 10 || _novicesCalled == 15 || _novicesCalled == 20)
                    DCPandariaSPM::SendAction(_instance, DATA_MASTER_SNOWDRIFT, ACTION_SNOWDRIFT_NOVICES_LEARN);
            }
        }
        else if (action == ACTION_REFEREE_MINIBOSS_DEFEATED)
        {
            student->AI()->SetGUID(TakePlace(_masterPlaces), PLACE_KEEP);

            if (++_mastersDefeated == 2)
                DCPandariaSPM::SendAction(_instance, DATA_MASTER_SNOWDRIFT, ACTION_SNOWDRIFT_MINIBOSSES_DONE);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_NEXT_NOVICE:
                    SummonNovice(Acore::Containers::SelectRandomContainerElement(NoviceSpawnPositions));
                    break;
                case EVENT_NOVICES_MAKE_ROOM:
                    for (ObjectGuid const& guid : _innerNovices)
                        if (Creature* novice = ObjectAccessor::GetCreature(*me, guid))
                            if (novice->IsAIEnabled)
                                novice->AI()->SetGUID(TakePlace(_outerPlaces), PLACE_CHANGE);

                    _innerNovices.clear();
                    events.ScheduleEvent(EVENT_MASTERS_COME, 1s);
                    break;
                case EVENT_MASTERS_COME:
                    DCPandariaSPM::SendAction(_instance, DATA_MASTER_SNOWDRIFT, ACTION_SNOWDRIFT_MINIBOSSES_START);
                    me->SummonCreature(NPC_FRAGRANT_LOTUS, FragrantLotusSpawnPos);
                    me->SummonCreature(NPC_FLYING_SNOW, FlyingSnowSpawnPos);
                    break;
                default:
                    break;
            }
        }
    }

private:
    void StopLesson()
    {
        events.Reset();
        _summons.DespawnAll();
        _innerNovices.clear();
        _masterPlaces.clear();
        _innerPlaces.clear();
        _outerPlaces.clear();
        _novicesCalled = NovicesAtOnce;
        _novicesDefeated = 0;
        _mastersDefeated = 0;
    }

    void SummonNovice(Position const& position)
    {
        me->SummonCreature(NPC_SNOWDRIFT_NOVICE, position);
    }

    void FindPlaces()
    {
        std::list<Creature*> places;
        me->GetCreatureListWithEntryInGrid(places, NPC_SNOWDRIFT_POSITION, PlaceRangeMax);
        for (Creature const* place : places)
        {
            float const distance = me->GetExactDist(place);
            if (distance < PlaceRangeMin || distance > PlaceRangeMax)
                continue;

            if (distance < PlaceRangeInner)
                _masterPlaces.push_back(place->GetGUID());
            else if (distance < PlaceRangeOuter)
                _innerPlaces.push_back(place->GetGUID());
            else
                _outerPlaces.push_back(place->GetGUID());
        }

        Acore::Containers::RandomShuffle(_masterPlaces);
        Acore::Containers::RandomShuffle(_innerPlaces);
        Acore::Containers::RandomShuffle(_outerPlaces);
    }

    ObjectGuid TakePlace(std::vector<ObjectGuid>& places)
    {
        if (places.empty())
            return ObjectGuid::Empty;

        ObjectGuid const place = places.back();
        places.pop_back();
        return place;
    }

    InstanceScript* _instance;
    SummonList _summons;
    std::vector<ObjectGuid> _innerNovices;
    std::vector<ObjectGuid> _masterPlaces;
    std::vector<ObjectGuid> _innerPlaces;
    std::vector<ObjectGuid> _outerPlaces;
    uint8 _novicesCalled = NovicesAtOnce;
    uint8 _novicesDefeated = 0;
    uint8 _mastersDefeated = 0;
};

// What all students do: leap in, fight, yield, and kneel down on the place the referee gives them.
struct SnowdriftStudentAI : public ScriptedAI
{
    SnowdriftStudentAI(Creature* creature, int32 defeatAction) : ScriptedAI(creature),
        _instance(creature->GetInstanceScript()), _defeatAction(defeatAction) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        _script.ScheduleEvent(EVENT_LEAP_IN, 100ms);
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        _placeGUID = guid;
        if (id == PLACE_CHANGE)
            _script.RescheduleEvent(EVENT_LEAP_TO_PLACE, 1ms);
    }

    // The group left the terrace, but the lesson goes on.
    void EnterEvadeMode(EvadeReason why) override
    {
        if (_state != STATE_FIGHTING)
            return;

        if (_instance && _instance->GetData(DATA_SNOWDRIFT_EVENT) == IN_PROGRESS &&
            !DCPandariaSPM::IsWipe(me->GetMap()))
        {
            DoZoneInCombat();
            return;
        }

        ScriptedAI::EnterEvadeMode(why);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damagetype,
        SpellSchoolMask damageSchoolMask) override
    {
        if (_state == STATE_YIELDED)
        {
            damage = 0;
            return;
        }

        ScriptedAI::DamageTaken(attacker, damage, damagetype, damageSchoolMask);

        if (damage >= me->GetHealth())
        {
            damage = 0;
            GiveUp();
        }
    }

    void MovementInform(uint32 type, uint32 /*pointId*/) override
    {
        if (type != EFFECT_MOTION_TYPE)
            return;

        if (_state == STATE_LEAPING_IN)
            _script.RescheduleEvent(EVENT_ATTACK, 1ms);
        else if (_state == STATE_YIELDED && _onTheWay)
            _script.RescheduleEvent(EVENT_KNEEL, 500ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _script.Update(diff);
        while (uint32 const eventId = _script.ExecuteEvent())
            RunScript(eventId);

        if (_state != STATE_FIGHTING || !UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            UseSkill(eventId);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    virtual void ScheduleSkills() = 0;
    virtual void UseSkill(uint32 eventId) = 0;

    // Before the student stops fighting, and when it leaves for its place.
    virtual void BeforeGiveUp() { }
    virtual void BeforeLeapToPlace() { }

    EventMap _script;

private:
    enum States
    {
        STATE_LEAPING_IN,
        STATE_FIGHTING,
        STATE_YIELDED
    };

    void LeapTo(WorldObject const* object)
    {
        me->CastSpell(object->GetPositionX(), object->GetPositionY(), object->GetPositionZ(), SPELL_JUMP, true);
    }

    void RunScript(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_LEAP_IN:
            {
                Position const& target = Acore::Containers::SelectRandomContainerElement(LeapPositions);
                me->CastSpell(target.GetPositionX(), target.GetPositionY(), target.GetPositionZ(), SPELL_JUMP, true);
                _script.ScheduleEvent(EVENT_ATTACK, 3s);
                break;
            }
            case EVENT_ATTACK:
                if (_state != STATE_LEAPING_IN)
                    break;

                _state = STATE_FIGHTING;
                me->SetReactState(REACT_AGGRESSIVE);
                DoZoneInCombat();
                ScheduleSkills();
                break;
            case EVENT_LEAP_TO_PLACE:
                BeforeLeapToPlace();
                me->SetStandState(UNIT_STAND_STATE_STAND);
                if (Creature* place = ObjectAccessor::GetCreature(*me, _placeGUID))
                {
                    _onTheWay = true;
                    LeapTo(place);
                }
                _script.ScheduleEvent(EVENT_KNEEL, 3500ms);
                break;
            case EVENT_KNEEL:
                _onTheWay = false;
                if (Creature* referee = _instance ? _instance->GetCreature(DATA_SNOWDRIFT_REFEREE) : nullptr)
                    DCPandariaSPM::FaceNow(me, referee);
                me->SetStandState(UNIT_STAND_STATE_KNEEL);
                break;
            default:
                RunExtraScript(eventId);
                break;
        }
    }

    virtual void RunExtraScript(uint32 /*eventId*/) { }

    void GiveUp()
    {
        _state = STATE_YIELDED;
        events.Reset();
        _script.Reset();
        BeforeGiveUp();
        DCPandariaSPM::YieldFight(me);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->HandleEmoteCommand(EMOTE_ONESHOT_SALUTE);
        _script.ScheduleEvent(EVENT_LEAP_TO_PLACE, 2s);

        if (Creature* referee = _instance ? _instance->GetCreature(DATA_SNOWDRIFT_REFEREE) : nullptr)
            if (referee->IsAIEnabled)
                referee->AI()->SetGUID(me->GetGUID(), _defeatAction);
    }

    InstanceScript* _instance;
    ObjectGuid _placeGUID;
    int32 _defeatAction;
    States _state = STATE_LEAPING_IN;
    bool _onTheWay = false;
};

// 56395 - a novice. Whoever bows to a beaten novice before it leaves earns its respect.
struct npc_snowdrift_novice : public SnowdriftStudentAI
{
    npc_snowdrift_novice(Creature* creature) : SnowdriftStudentAI(creature, ACTION_REFEREE_NOVICE_DEFEATED) { }

    void ReceiveEmote(Player* /*player*/, uint32 emoteId) override
    {
        if (emoteId != TEXT_EMOTE_BOW || !_acceptsBow)
            return;

        _acceptsBow = false;
        DoCastSelf(SPELL_RESPECT, true);
    }

protected:
    void ScheduleSkills() override
    {
        events.ScheduleEvent(EVENT_HUNDRED_HAND_STRIKE, 4s, 6s);
        events.ScheduleEvent(EVENT_FLYING_KICK, 6s, 8s);
        events.ScheduleEvent(EVENT_PALM_STRIKE, 7s, 9s);
        events.ScheduleEvent(EVENT_NOVICE_PARRY_STANCE, 12s, 14s);
    }

    void UseSkill(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_HUNDRED_HAND_STRIKE:
                DoCastVictim(SPELL_HUNDRED_HAND_STRIKE);
                events.Repeat(8s, 12s);
                break;
            case EVENT_FLYING_KICK:
                DoCastVictim(SPELL_FLYING_KICK);
                events.Repeat(12s, 15s);
                break;
            case EVENT_PALM_STRIKE:
                DoCastVictim(SPELL_PALM_STRIKE);
                events.Repeat(16s, 21s);
                break;
            case EVENT_NOVICE_PARRY_STANCE:
                DoCastSelf(SPELL_NOVICE_PARRY_STANCE);
                events.Repeat(15s, 19s);
                break;
            default:
                break;
        }
    }

    void BeforeGiveUp() override
    {
        _acceptsBow = true;
    }

    void BeforeLeapToPlace() override
    {
        _acceptsBow = false;
    }

private:
    bool _acceptsBow = false;
};

// 56472, 56473 - Fragrant Lotus with her staff that fights on its own, and Flying Snow with his chain.
struct npc_snowdrift_miniboss : public SnowdriftStudentAI
{
    npc_snowdrift_miniboss(Creature* creature) : SnowdriftStudentAI(creature, ACTION_REFEREE_MINIBOSS_DEFEATED),
        _summons(creature) { }

    void InitializeAI() override
    {
        SnowdriftStudentAI::InitializeAI();
        if (me->GetEntry() == NPC_FRAGRANT_LOTUS)
            _script.ScheduleEvent(EVENT_SUMMON_STAFF, 500ms);
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        Creature* staff = passenger->ToCreature();
        if (!staff || staff->GetEntry() != NPC_JADE_STAFF || !staff->IsAIEnabled)
            return;

        if (!apply)
            me->RemoveAurasDueToSpell(SPELL_JADE_STAFF_PROTECTION);
        staff->AI()->DoAction(apply ? ACTION_STAFF_CALLED : ACTION_STAFF_RELEASED);
    }

protected:
    void ScheduleSkills() override
    {
        if (me->GetEntry() == NPC_FRAGRANT_LOTUS)
        {
            events.ScheduleEvent(EVENT_BALL_OF_FIRE, 2s, 4s);
            events.ScheduleEvent(EVENT_FLYING_KICK, 3s, 6s);
            events.ScheduleEvent(EVENT_RELEASE_STAFF, 8s, 12s);
        }
        else
            events.ScheduleEvent(EVENT_WHIRLING_STEEL, 4s, 6s);
    }

    void UseSkill(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BALL_OF_FIRE:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                {
                    DCPandariaSPM::FaceNow(me, target);
                    DoCastSelf(SPELL_BALL_OF_FIRE);
                }
                events.Repeat(16s, 24s);
                break;
            case EVENT_FLYING_KICK:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                    DoCast(target, SPELL_FLYING_KICK);
                events.Repeat(12s, 16s);
                break;
            case EVENT_RELEASE_STAFF:
                DoCastSelf(SPELL_RELEASE_STAFF, true);
                if (Vehicle* vehicle = me->GetVehicleKit())
                    vehicle->RemoveAllPassengers();
                events.ScheduleEvent(EVENT_CALL_STAFF, 8s, 12s);
                break;
            case EVENT_CALL_STAFF:
                DoCastSelf(SPELL_CALL_STAFF);
                events.ScheduleEvent(EVENT_RELEASE_STAFF, 18s, 22s);
                break;
            case EVENT_WHIRLING_STEEL:
                DCPandaria::SayIfText(me, EMOTE_WHIRLING_STEEL);
                DoCastSelf(SPELL_WHIRLING_STEEL);
                events.Repeat(20s, 24s);
                break;
            default:
                break;
        }
    }

    void BeforeGiveUp() override
    {
        _summons.DespawnAll();
    }

private:
    void RunExtraScript(uint32 eventId) override
    {
        if (eventId != EVENT_SUMMON_STAFF)
            return;

        if (Creature* staff = me->SummonCreature(NPC_JADE_STAFF, *me))
            staff->EnterVehicle(me);
    }

    SummonList _summons;
};

// 56678 - the staff: protects Fragrant Lotus while she carries it, fights beside her when she lets it go.
struct npc_spm_jade_staff : public ScriptedAI
{
    npc_spm_jade_staff(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_STAFF_CALLED)
        {
            events.Reset();
            me->SetReactState(REACT_PASSIVE);
            me->AttackStop();
            me->CombatStop(true);
            me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
            DoCastSelf(SPELL_JADE_STAFF_PROTECTION, true);
        }
        else if (action == ACTION_STAFF_RELEASED && me->IsAlive())
        {
            me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
            me->SetReactState(REACT_AGGRESSIVE);
            DoZoneInCombat();
            events.RescheduleEvent(EVENT_STAFF_STRIKE, 4s, 6s);
        }
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsSummon() || !me->ToTempSummon()->GetSummonerUnit())
        {
            me->DespawnOrUnsummon();
            return;
        }

        if (me->GetVehicle() || !UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (events.ExecuteEvent() == EVENT_STAFF_STRIKE)
        {
            DoCastVictim(SPELL_STAFF_STRIKE);
            events.Repeat(6s, 8s);
        }

        DoMeleeAttackIfReady();
    }
};

// 59225 - a rolling ball of fire. The duration of its summon spell ends it.
struct npc_snowdrift_fireball : public ScriptedAI
{
    npc_snowdrift_fireball(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        events.ScheduleEvent(EVENT_ROLL, 100ms);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (events.ExecuteEvent() != EVENT_ROLL)
            return;

        DoCastSelf(RAND(SPELL_BALL_OF_FIRE_BLUE, SPELL_BALL_OF_FIRE_RED), true);
        Position const end = DCPandariaSPM::GetPositionAhead(me, BallOfFireWay, me->GetOrientation());
        me->GetMotionMaster()->MovePoint(0, end, FORCED_MOVEMENT_NONE, 0.0f, false);
    }
};

// 7088 - the terrace below the dojo: the lesson begins, or begins again after a wipe.
class AreaTrigger_at_before_snowdrift : public AreaTriggerScript
{
public:
    AreaTrigger_at_before_snowdrift() : AreaTriggerScript("AreaTrigger_at_before_snowdrift") { }

    bool OnTrigger(Player* player, AreaTrigger const* /*trigger*/) override
    {
        InstanceScript* instance = player->GetInstanceScript();
        if (!instance || !player->IsAlive())
            return false;

        uint32 const state = instance->GetData(DATA_SNOWDRIFT_EVENT);
        if (state == IN_PROGRESS || state == DONE || !instance->GetCreature(DATA_MASTER_SNOWDRIFT))
            return false;

        instance->SetData(DATA_SNOWDRIFT_EVENT, IN_PROGRESS);
        DCPandariaSPM::SendAction(instance, DATA_MASTER_SNOWDRIFT, ACTION_SNOWDRIFT_START_LESSON);
        return false;
    }
};

// 106699 - Whirling Steel: picks one enemy; Flying Snow goes after it.
class spell_spm_swirling_steel : public SpellScript
{
    PrepareSpellScript(spell_spm_swirling_steel);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Acore::Containers::RandomResize(targets, 1);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_spm_swirling_steel::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

class spell_spm_swirling_steel_aura : public AuraScript
{
    PrepareAuraScript(spell_spm_swirling_steel_aura);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Unit* caster = GetCaster())
            caster->GetThreatMgr().FixateTarget(GetTarget());
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* caster = GetCaster();
        if (caster && caster->GetThreatMgr().GetFixateTarget() == GetTarget())
            caster->GetThreatMgr().ClearFixate();
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_spm_swirling_steel_aura::HandleApply, EFFECT_0,
            SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_spm_swirling_steel_aura::HandleRemove, EFFECT_0,
            SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 106721 - Hurl Chi's strike: every copy of Snowdrift throws a ball of its own.
class spell_snowdrift_ball_of_fire : public SpellScript
{
    PrepareSpellScript(spell_snowdrift_ball_of_fire);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            return target->GetEntry() != NPC_SNOWDRIFT_CLONE;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_snowdrift_ball_of_fire::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

class spell_snowdrift_ball_of_fire_clone : public AuraScript
{
    PrepareAuraScript(spell_snowdrift_ball_of_fire_clone);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Creature* clone = GetTarget()->ToCreature())
            ThrowBallOfFire(clone);
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_snowdrift_ball_of_fire_clone::HandleApply, EFFECT_0,
            SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 106825 - Hurl Chi: Snowdrift throws with every strike.
class spell_snowdrift_ball_of_fire_aura : public AuraScript
{
    PrepareAuraScript(spell_snowdrift_ball_of_fire_aura);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        if (Creature* owner = GetTarget()->ToCreature())
            ThrowBallOfFire(owner);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_snowdrift_ball_of_fire_aura::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 106825 - Hurl Chi: a round is over.
class spell_snowdrift_hurl_chi : public AuraScript
{
    PrepareAuraScript(spell_snowdrift_hurl_chi);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        Creature* owner = GetTarget()->ToCreature();
        if (owner && owner->IsAIEnabled)
            owner->AI()->DoAction(ACTION_SNOWDRIFT_HURL_CHI_OVER);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_snowdrift_hurl_chi::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 106332 - Tornado Slam: the player is on Snowdrift's shoulders now, the chase is over.
class spell_snowdrift_tornado_slam : public SpellScript
{
    PrepareSpellScript(spell_snowdrift_tornado_slam);

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        if (Unit* target = GetHitUnit())
            target->RemoveAurasDueToSpell(SPELL_CHASE_DOWN);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_snowdrift_tornado_slam::HandleScript, EFFECT_1,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 106352 - Tornado Slam, the landing: 30 % of the maximum health, dealt by Snowdrift, and a second of stun.
class spell_snowdrift_tornado_slam_effect : public SpellScript
{
    PrepareSpellScript(spell_snowdrift_tornado_slam_effect);

    void HandleImpact(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        Unit* attacker = GetOriginalCaster();
        if (!target || !attacker || attacker == target)
            return;

        SpellNonMeleeDamage damage(attacker, target, GetSpellInfo(), SPELL_SCHOOL_MASK_NORMAL);
        damage.damage = target->CountPctFromMaxHealth(SlamHealthPct);
        attacker->SendSpellNonMeleeDamageLog(&damage);
        attacker->DealSpellDamage(&damage, false);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_snowdrift_tornado_slam_effect::HandleImpact, EFFECT_1,
            SPELL_EFFECT_APPLY_AURA);
    }
};

// 106454 - Parry Stance: answers the hits it takes.
class spell_snowdrift_parry_stance : public AuraScript
{
    PrepareAuraScript(spell_snowdrift_parry_stance);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_QUIVERING_PALM, SPELL_FLYING_KICK });
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();

        Unit* attacker = eventInfo.GetActor();
        Unit* target = GetTarget();
        if (!attacker || attacker == target)
            return;

        GetAura()->AddProcCooldown(GameTime::Now() + 1s);
        target->CastSpell(attacker, GetDuration() > 1500 ? SPELL_QUIVERING_PALM : SPELL_FLYING_KICK, true);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_snowdrift_parry_stance::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 122074 - Copy Health: a copy is as hurt as its master.
class spell_snowdrift_copy_health : public SpellScript
{
    PrepareSpellScript(spell_snowdrift_copy_health);

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        if (Unit* target = GetHitUnit())
        {
            uint32 const health = GetCaster()->CountPctFromMaxHealth(int32(target->GetHealthPct()));
            GetCaster()->SetHealth(std::max<uint32>(1, health));
        }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_snowdrift_copy_health::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 115324, 115325 - the ball rolls over somebody: who has just been burnt by one is left alone.
class spell_snowdrift_ball_of_fire_damage : public SpellScript
{
    PrepareSpellScript(spell_snowdrift_ball_of_fire_damage);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject const* target)
        {
            Player const* player = target->ToPlayer();
            return !player || player->GetDistance(caster) > BallOfFireHitRange ||
                player->HasAura(SPELL_BALL_OF_FIRE_HIT_BLUE) || player->HasAura(SPELL_BALL_OF_FIRE_HIT_RED);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_snowdrift_ball_of_fire_damage::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

class spell_snowdrift_ball_of_fire_damage_aura : public AuraScript
{
    PrepareAuraScript(spell_snowdrift_ball_of_fire_damage_aura);

    void HandleApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
    {
        // The effect's value is the spell that deals the damage.
        if (Unit* caster = GetCaster())
            caster->CastSpell(GetTarget(), uint32(aurEff->GetAmount()), true);
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_snowdrift_ball_of_fire_damage_aura::HandleApply, EFFECT_0,
            SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 106853 - Fists of Fury: when the channel ends, Snowdrift turns to his target again.
class spell_snowdrift_fists_of_fury : public AuraScript
{
    PrepareAuraScript(spell_snowdrift_fists_of_fury);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Creature* owner = GetTarget()->ToCreature();
        if (owner && owner->IsAIEnabled)
            owner->AI()->DoAction(ACTION_SNOWDRIFT_FISTS_OVER);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_snowdrift_fists_of_fury::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 106447 - Parry Stance of the novices: back into the fight when it ends.
class spell_spm_parry_stance : public AuraScript
{
    PrepareAuraScript(spell_spm_parry_stance);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Creature* owner = GetTarget()->ToCreature();
        if (owner && owner->IsAlive() && owner->IsAIEnabled && owner->IsInCombat())
            owner->AI()->DoZoneInCombat();
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_spm_parry_stance::HandleRemove, EFFECT_0,
            SPELL_AURA_MOD_PACIFY, AURA_EFFECT_HANDLE_REAL);
    }
};
}

void AddSC_boss_master_snowdrift_dc()
{
    using namespace ShadoPanMonastery;
    using namespace ShadoPanMonastery::MasterSnowdrift;
    RegisterSPMCreatureAI(boss_master_snowdrift);
    RegisterSPMCreatureAI(npc_snowdrift_clone);
    RegisterSPMCreatureAI(npc_spm_pandaren_referee);
    RegisterSPMCreatureAI(npc_snowdrift_novice);
    RegisterSPMCreatureAI(npc_snowdrift_miniboss);
    RegisterSPMCreatureAI(npc_spm_jade_staff);
    RegisterSPMCreatureAI(npc_snowdrift_fireball);
    new AreaTrigger_at_before_snowdrift();
    RegisterSpellAndAuraScriptPair(spell_spm_swirling_steel, spell_spm_swirling_steel_aura);
    RegisterSpellAndAuraScriptPair(spell_snowdrift_ball_of_fire, spell_snowdrift_ball_of_fire_clone);
    RegisterSpellScript(spell_snowdrift_ball_of_fire_aura);
    RegisterSpellScript(spell_snowdrift_hurl_chi);
    RegisterSpellScript(spell_snowdrift_tornado_slam);
    RegisterSpellScript(spell_snowdrift_tornado_slam_effect);
    RegisterSpellScript(spell_snowdrift_parry_stance);
    RegisterSpellScript(spell_snowdrift_copy_health);
    RegisterSpellAndAuraScriptPair(spell_snowdrift_ball_of_fire_damage, spell_snowdrift_ball_of_fire_damage_aura);
    RegisterSpellScript(spell_snowdrift_fists_of_fury);
    RegisterSpellScript(spell_spm_parry_stance);
}
