/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Archbishop Benedictus: he greets the group in the tunnel as a friend, and on the platform he shows whom he serves. He
// fights with the Light first and with the twilight from 60 % of his health on.
// The course comes from ArgusCore, Legends-of-Azeroth and MiauCore (GPL version 2 or later), written anew here.
// Differences on purpose: his waves are a front that this script moves, so it is clear who stands in them; Thrall's
// Water Shell stands where a group of bots fights; the Twilight Sparks are left out (their achievement does not exist
// here); on normal the balls of light leave no burning ground.

#include "Containers.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "hour_of_twilight.h"
#include <algorithm>
#include <array>

namespace HourOfTwilight
{
namespace
{
enum Texts : uint8
{
    SAY_GET_INSIDE              = 0,
    SAY_GIVE_DRAGON_SOUL        = 1,
    SAY_HAS_TO_BE               = 2,
    SAY_NO_GOOD_NO_EVIL         = 3,
    SAY_TRUE_MASTERS            = 4,
    SAY_AGGRO                   = 5,
    EMOTE_WAVE_OF_VIRTUE        = 6,
    SAY_LIGHT_CONSUMES          = 7,
    EMOTE_EPIPHANY              = 8,
    SAY_EPIPHANY                = 9,
    EMOTE_WAVE_OF_TWILIGHT      = 10,
    SAY_DROWN                   = 11,
    SAY_DEATH                   = 12
};

// Thrall 54971
enum ThrallTexts : uint8
{
    SAY_THRALL_WILL_NOT         = 0,
    SAY_THRALL_FIGUREHEAD       = 1
};

enum Events : uint32
{
    EVENT_BOLT                  = 1,
    EVENT_SHEAR,
    EVENT_ORBS,
    EVENT_WAVE,
    EVENT_EPIPHANY
};

// Everything that lies, flies or rolls over the platform; it ends when he changes his side
enum SchedulerGroups : uint32
{
    GROUP_FIELD                 = 1
};

// ----- numbers to calibrate -----
constexpr uint32 EPIPHANY_HEALTH                = 60;
constexpr Milliseconds EPIPHANY_CAST            = 5s;
constexpr Milliseconds CIRCLE                   = 46s;      // each of the three comes again after that time
constexpr float SHEAR_RADIUS                    = 8.0f;
constexpr uint32 SHEAR_SECONDS_LIGHT            = 8;        // then Thrall takes it away
constexpr uint32 SHEAR_SECONDS_LIGHT_HEROIC     = 10;
constexpr uint32 SHEAR_SECONDS_TWILIGHT         = 12;       // nobody does

// The balls: they gather, their places are marked, they fly
constexpr uint32 ORB_COUNT                      = 3;
constexpr Milliseconds ORBS_CAST                = 2s;
constexpr Milliseconds ORBS_MARK                = 3s;
constexpr Milliseconds ORBS_THROW               = 2500ms;
constexpr float ORB_SPEED                       = 12.0f;
constexpr float BLAST_RADIUS                    = 5.0f;     // as wide as the mark
constexpr float GROUND_RADIUS                   = 5.0f;
constexpr uint32 GROUND_SECONDS                 = 12;
constexpr float GROUND_BOT_SHARE                = 0.25f;

// The waves. The Light rolls over the whole platform: only the Water Shell helps. The twilight is narrow: one steps
// aside. The front moves by itself; the creatures only show where it is.
constexpr Milliseconds WAVE_COMES               = 5s;       // from the words to the wave
constexpr Milliseconds WAVE_STEP                = 250ms;
constexpr float WAVE_START                      = 40.0f;    // from the centre
constexpr float WAVE_LENGTH                     = 80.0f;
constexpr float WAVE_SPEED                      = 10.0f;    // yards in a second
constexpr float WAVE_HALF_WIDTH_LIGHT           = 45.0f;
constexpr float WAVE_HALF_WIDTH_TWILIGHT        = 12.0f;
constexpr float SHELL_RADIUS                    = 6.5f;

// Beyond that ring of the platform the light burns those who leave the fight. Bots only come there when a wave has
// thrown them, and go back by themselves.
constexpr float PLATFORM_RADIUS                 = 37.0f;
constexpr float PLATFORM_OUTSIDE                = 72.0f;

// Along the platform, from the tunnel to its far end
constexpr float PLATFORM_ANGLE                  = 3.26f;

Position const shellPos         = { 3539.34f, 262.37f, -115.97f, 2.42f };
Position const welcomePos       = { 3674.36f, 288.69f, -116.85f, 0.2f };
Position const holyWallPos      = { 3659.22f, 284.92f, -120.08f, 0.2f };

// From his welcome in the tunnel back to the platform
std::array<Position, 4> const wayInside =
{{
    { 3645.72f, 285.04f, -119.72f },
    { 3615.19f, 280.43f, -120.14f },
    { 3576.0f, 276.4f, -115.9f },
    { 3550.03f, 273.41f, -115.96f, 0.22f }
}};

struct BurningGround
{
    Position place;
    uint32 seconds = 0;
};
}

// 54938 - Archbishop Benedictus
struct boss_archbishop_benedictus : public HotBossAI
{
    boss_archbishop_benedictus(Creature* creature) : HotBossAI(creature, DATA_BENEDICTUS, SAY_DEATH) { }

    void Reset() override
    {
        HotBossAI::Reset();
        ClearPlayers();
        RemoveDifficultyAura(me, SPELL_TWILIGHT_TRANSFORM);
        _twilight = false;
        _grounds.clear();
        _waveHit.clear();
        me->SetFaction(IsReady() ? FACTION_MONSTER_2 : FACTION_FRIENDLY);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_WELCOME)
            Welcome();
        else
            HotBossAI::DoAction(action);
    }

    // The platform is wide, and nobody has to stand beside him
    [[nodiscard]] float GetShowRange() const override { return 38.0f; }

    // ----- before the fight -----
    void Show() override
    {
        _onHisWay = false;
        if (me->GetExactDist(me->GetHomePosition()) > 5.0f)
            JumpHome();
        if (Creature* thrall = GetThrall())
            me->SetFacingToObject(thrall);

        // Bots do not listen, and with a keystone nobody has the time
        if (IsGroupOfBots(me->GetMap()) || IsKeystoneRunning(me->GetMap()))
        {
            show.Schedule(2s, [this](TaskContext /*context*/)
            {
                Talk(SAY_GIVE_DRAGON_SOUL);
            });
            show.Schedule(9s, [this](TaskContext /*context*/)
            {
                Turn();
            });
            return;
        }

        SayLater(1s, SAY_GIVE_DRAGON_SOUL);
        ThrallSaysLater(9s, SAY_THRALL_WILL_NOT);
        SayLater(16s, SAY_HAS_TO_BE);
        ThrallSaysLater(24s, SAY_THRALL_FIGUREHEAD);
        SayLater(33s, SAY_NO_GOOD_NO_EVIL);
        SayLater(44s, SAY_TRUE_MASTERS);
        show.Schedule(52s, [this](TaskContext /*context*/)
        {
            Turn();
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_BOLT, 3s);
        events.ScheduleEvent(EVENT_SHEAR, 6s);
        events.ScheduleEvent(EVENT_ORBS, 14s);
        events.ScheduleEvent(EVENT_WAVE, 30s);
        ScheduleHealthCheckEvent(EPIPHANY_HEALTH, [this]
        {
            events.ScheduleEvent(EVENT_EPIPHANY, 1ms);
        });
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            BurnPlayers();
            context.Repeat();
        });
    }

    void JustDied(Unit* killer) override
    {
        ClearPlayers();
        HotBossAI::JustDied(killer);
        OrderThrall(ACTION_FREE);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BOLT:
                CastAt(roll_chance_i(50) ? me->GetVictim() : SelectNonTank(60.0f),
                    _twilight ? SPELL_TWILIGHT_BLAST : SPELL_SMITE);
                events.Repeat(IsHeroic() ? 5s : 7s);
                break;
            case EVENT_SHEAR:
                Shear();
                events.Repeat(CIRCLE);
                break;
            case EVENT_ORBS:
                GatherOrbs();
                events.Repeat(CIRCLE);
                break;
            case EVENT_WAVE:
                AnnounceWave();
                events.Repeat(CIRCLE);
                break;
            case EVENT_EPIPHANY:
                BeginEpiphany();
                break;
            default:
                break;
        }
    }

private:
    // ----- before the fight -----
    // The group comes down the tunnel: he pretends to hold off those who follow it
    void Welcome()
    {
        if (IsReady() || _onHisWay || me->GetPhaseMask() != PHASE_HIDDEN || !me->IsAlive())
            return;

        // Nobody sees it, or they are inside already
        if (!CheckGroup(me->GetMap(), welcomePos, 80.0f).close || CheckGroup(me->GetMap(), platformPos, 45.0f).close)
            return;

        _onHisWay = true;
        me->NearTeleportTo(welcomePos.GetPositionX(), welcomePos.GetPositionY(), welcomePos.GetPositionZ(),
            welcomePos.GetOrientation());
        me->SetPhaseMask(PHASE_WORLD, true);
        Talk(SAY_GET_INSIDE);
        if (Creature* wall = me->SummonCreature(NPC_HOLY_SHIELD, holyWallPos, TEMPSUMMON_TIMED_DESPAWN,
            60 * IN_MILLISECONDS))
            wall->CastSpell(wall, SPELL_HOLY_WALL, false);

        show.Schedule(5s, [this](TaskContext /*context*/)
        {
            if (!_onHisWay)
                return;

            Movement::PointsArray path;
            path.emplace_back(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
            for (Position const& point : wayInside)
                path.emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());
            me->GetMotionMaster()->MoveSplinePath(&path, FORCED_MOVEMENT_RUN);
        });

        // Whatever has become of his walk
        show.Schedule(28s, [this](TaskContext /*context*/)
        {
            if (_onHisWay && me->GetExactDist(me->GetHomePosition()) > 5.0f)
                JumpHome();
            _onHisWay = false;
        });
    }

    void JumpHome()
    {
        me->GetMotionMaster()->Clear();
        Position const home = me->GetHomePosition();
        me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());
    }

    void Turn()
    {
        me->SetFaction(FACTION_MONSTER_2);
        GetReady(60.0f);
    }

    void SayLater(Milliseconds time, uint8 text)
    {
        show.Schedule(time, [this, text](TaskContext /*context*/)
        {
            Talk(text);
        });
    }

    void ThrallSaysLater(Milliseconds time, uint8 text)
    {
        show.Schedule(time, [this, text](TaskContext /*context*/)
        {
            // The one of the tunnel has other words
            Creature* thrall = GetThrall();
            if (thrall && thrall->GetEntry() == NPC_THRALL_BENEDICTUS && thrall->IsAIEnabled)
                thrall->AI()->Talk(text);
        });
    }

    void ClearPlayers()
    {
        RemoveAuraFromPlayers(me, SPELL_RIGHTEOUS_SHEAR);
        RemoveAuraFromPlayers(me, SPELL_TWILIGHT_SHEAR);
    }

    // ----- Shear: hurts the marked one and everybody beside him -----
    void Shear()
    {
        Unit* target = SelectNonTank(100.0f);
        if (!target)
            return;

        uint32 const mark = _twilight ? SPELL_TWILIGHT_SHEAR : SPELL_RIGHTEOUS_SHEAR;
        uint32 const seconds = _twilight ? SHEAR_SECONDS_TWILIGHT :
            IsHeroic() ? SHEAR_SECONDS_LIGHT_HEROIC : SHEAR_SECONDS_LIGHT;
        CastAt(target, mark, true);
        scheduler.Schedule(1s, GROUP_FIELD,
            [this, mark, left = seconds, guid = target->GetGUID()](TaskContext context) mutable
        {
            Player* marked = ObjectAccessor::GetPlayer(*me, guid);
            if (!marked || !marked->IsAlive() || !HasDifficultyAura(marked, mark))
                return;

            Position const place = marked->GetPosition();
            HitPlayers(me, _twilight ? SPELL_TWILIGHT_SHEAR_DAMAGE : SPELL_RIGHTEOUS_SHEAR_DAMAGE,
                [&place](Player const* player)
            {
                return IsOnSpot(*player, place, SHEAR_RADIUS);
            });

            if (--left)
            {
                context.Repeat(1s);
                return;
            }

            if (Player* freed = ObjectAccessor::GetPlayer(*me, guid))
            {
                Creature* thrall = _twilight ? nullptr : GetThrall();
                if (thrall && thrall->IsAIEnabled)
                    thrall->AI()->SetGUID(guid);
                RemoveDifficultyAura(freed, mark);
            }
        });
    }

    // ----- the balls of light and of twilight -----
    void GatherOrbs()
    {
        DoCastSelf(_twilight ? SPELL_CORRUPTING_TWILIGHT : SPELL_PURIFYING_LIGHT);
        scheduler.Schedule(ORBS_CAST, GROUP_FIELD, [this](TaskContext /*context*/)
        {
            GuidVector orbs;
            for (uint32 i = 0; i < ORB_COUNT; ++i)
            {
                Position pos = GetGroundPoint(me, *me, float(i) * 2.0f * float(M_PI) / float(ORB_COUNT), 3.0f);
                pos.m_positionZ += 7.0f;
                Creature* orb = me->SummonCreature(_twilight ? NPC_CORRUPTING_TWILIGHT : NPC_PURIFYING_LIGHT, pos,
                    TEMPSUMMON_TIMED_DESPAWN, 7 * IN_MILLISECONDS);
                if (!orb)
                    continue;

                orb->SetCanFly(true);
                orb->SetDisableGravity(true);
                orb->CastSpell(orb, _twilight ? SPELL_CORRUPTING_TWILIGHT_ORB : SPELL_PURIFYING_LIGHT_ORB, true);
                orbs.push_back(orb->GetGUID());
            }

            scheduler.Schedule(ORBS_MARK, GROUP_FIELD, [this, orbs](TaskContext /*context*/)
            {
                AimOrbs(orbs);
            });
        });
    }

    // Each of them takes a player of its own; if there are fewer players, somebody gets two
    void AimOrbs(GuidVector const& orbs)
    {
        std::vector<Player*> targets = GetPlayers(me, 80.0f);
        if (targets.empty())
            return;

        Acore::Containers::RandomShuffle(targets);
        for (std::size_t i = 0; i < orbs.size(); ++i)
        {
            Position const place = GetGroundPoint(me, *targets[i % targets.size()], 0.0f,
                i < targets.size() ? 0.0f : 7.0f);

            // The mark lies there until the ball strikes, however far it has to fly
            Creature const* ball = ObjectAccessor::GetCreature(*me, orbs[i]);
            float const distance = ball ? ball->GetExactDist(place) : 15.0f;
            Milliseconds const flight(uint32(distance / ORB_SPEED * float(IN_MILLISECONDS)));
            if (Creature* mark = CallDummy(me, place, ORBS_THROW + flight))
                mark->CastSpell(mark, SPELL_GROUND_MARK, true);

            scheduler.Schedule(ORBS_THROW, GROUP_FIELD, [this, place, flight, guid = orbs[i]](TaskContext /*context*/)
            {
                if (Creature* orb = ObjectAccessor::GetCreature(*me, guid))
                    orb->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                        _twilight ? SPELL_TWILIGHT_BOLT_THROW : SPELL_PURIFYING_BLAST_THROW, true);

                scheduler.Schedule(flight, GROUP_FIELD, [this, place](TaskContext /*context*/)
                {
                    Burst(place);
                });
            });
        }
    }

    void Burst(Position const& place)
    {
        HitPlayers(me, _twilight ? SPELL_TWILIGHT_BOLT : SPELL_PURIFYING_BLAST, [&place](Player const* player)
        {
            return IsOnSpot(*player, place, BLAST_RADIUS);
        });

        // It may have killed the last one, and then nothing is left behind for the next try
        if (!IsHeroic() || !me->IsEngaged())
            return;

        _grounds.push_back({ place, GROUND_SECONDS });
        if (Creature* ground = me->SummonCreature(_twilight ? NPC_TWILIGHT_BLAST : NPC_PURIFYING_BLAST, place,
            TEMPSUMMON_TIMED_DESPAWN, GROUND_SECONDS * IN_MILLISECONDS))
            ground->CastSpell(ground, _twilight ? SPELL_TWILIGHT_GROUND : SPELL_PURIFIED_GROUND, true);
    }

    // Once a second: who stands in a fire, however many of them lie over each other, and who has left the platform
    void BurnPlayers()
    {
        if (!_grounds.empty())
        {
            HitPlayers(me, _twilight ? SPELL_TWILIGHT_GROUND_DAMAGE : SPELL_PURIFIED_DAMAGE,
                [this](Player const* player)
            {
                return std::any_of(_grounds.begin(), _grounds.end(), [player](BurningGround const& ground)
                {
                    return IsOnSpot(*player, ground.place, GROUND_RADIUS);
                });
            }, GROUND_BOT_SHARE);

            for (BurningGround& ground : _grounds)
                --ground.seconds;
            std::erase_if(_grounds, [](BurningGround const& ground)
            {
                return !ground.seconds;
            });
        }

        HitPlayers(me, _twilight ? SPELL_SEEPING_TWILIGHT : SPELL_SEEPING_LIGHT, [](Player const* player)
        {
            float const distance = player->GetExactDist2d(platformPos);
            return !IsBotPlayer(player) && distance > PLATFORM_RADIUS && distance < PLATFORM_OUTSIDE;
        });
    }

    // ----- the waves -----
    void AnnounceWave()
    {
        Talk(_twilight ? EMOTE_WAVE_OF_TWILIGHT : EMOTE_WAVE_OF_VIRTUE);
        Talk(_twilight ? SAY_DROWN : SAY_LIGHT_CONSUMES);
        _waveHit.clear();
        _waveWay = 0.0f;
        _waveAngle = Position::NormalizeOrientation(PLATFORM_ANGLE + (roll_chance_i(50) ? 0.0f : float(M_PI)));
        _waveFrom = GetGroundPoint(me, platformPos, _waveAngle + float(M_PI), WAVE_START);
        _waveFrom.SetOrientation(_waveAngle);
        _hasShell = false;
        if (_twilight)
        {
            // Its lane in its whole width, so that one sees where not to stand
            for (float side : { -8.0f, 0.0f, 8.0f })
            {
                Position const row = GetGroundPoint(me, _waveFrom, _waveAngle + float(M_PI) / 2.0f, side);
                for (float along = 10.0f; along < WAVE_LENGTH; along += 15.0f)
                    if (Creature* mark = CallDummy(me, GetGroundPoint(me, row, _waveAngle, along), WAVE_COMES))
                        mark->CastSpell(mark, SPELL_GROUND_MARK, true);
            }
        }
        else
            CallShell();

        scheduler.Schedule(WAVE_COMES, GROUP_FIELD, [this](TaskContext /*context*/)
        {
            RollWave();
        });
    }

    // Thrall's shell. People run to it; where only bots are, it stands around the one who fights in front of him.
    void CallShell()
    {
        if (!GetThrall())
            return;

        OrderThrall(ACTION_WATER_SHELL);
        Unit const* tank = me->GetVictim();
        _shell = IsGroupOfBots(me->GetMap()) && tank ? GetGroundPoint(me, tank->GetPosition(), 0.0f, 0.0f) : shellPos;
        _hasShell = true;
        if (Creature* shell = me->SummonCreature(NPC_WATER_SHELL, _shell, TEMPSUMMON_TIMED_DESPAWN,
            uint32(WAVE_COMES.count()) + 10 * IN_MILLISECONDS))
        {
            shell->SetFaction(FACTION_THRALL);
            shell->CastSpell(shell, SPELL_WATER_SHELL_LOOK, true);
        }
    }

    void RollWave()
    {
        float const halfWidth = _twilight ? WAVE_HALF_WIDTH_TWILIGHT : WAVE_HALF_WIDTH_LIGHT;
        float const beside = _twilight ? 8.0f : 20.0f;
        for (float side : { -beside, 0.0f, beside })
        {
            Position start = GetGroundPoint(me, _waveFrom, _waveAngle + float(M_PI) / 2.0f, side);
            start.SetOrientation(_waveAngle);
            Creature* wave = me->SummonCreature(_twilight ? NPC_WAVE_OF_TWILIGHT : NPC_WAVE_OF_VIRTUE, start,
                TEMPSUMMON_TIMED_DESPAWN, uint32(WAVE_LENGTH / WAVE_SPEED * float(IN_MILLISECONDS)) + 500);
            if (!wave)
                continue;

            wave->CastSpell(wave, _twilight ? SPELL_WAVE_OF_TWILIGHT : SPELL_WAVE_OF_VIRTUE, true);
            wave->GetMotionMaster()->MovePoint(1, GetGroundPoint(me, start, _waveAngle, WAVE_LENGTH),
                FORCED_MOVEMENT_RUN, WAVE_SPEED, false);
        }

        scheduler.Schedule(WAVE_STEP, GROUP_FIELD, [this, halfWidth](TaskContext context)
        {
            _waveWay += WAVE_SPEED * float(WAVE_STEP.count()) / float(IN_MILLISECONDS);
            HitPlayers(me, _twilight ? SPELL_WAVE_OF_TWILIGHT_DAMAGE : SPELL_WAVE_OF_VIRTUE_DAMAGE,
                [this, halfWidth](Player const* player)
            {
                LanePlace const place = GetLanePlace(*player, _waveFrom, _waveAngle);
                if (place.along > _waveWay + 1.5f || place.along < _waveWay - 4.0f || place.beside > halfWidth)
                    return false;

                if (_hasShell && player->GetExactDist2d(_shell) < SHELL_RADIUS)
                    return false;

                // Nobody is hit twice by the same wave
                return _waveHit.insert(player->GetGUID()).second;
            });

            if (_waveWay < WAVE_LENGTH)
                context.Repeat(WAVE_STEP);
        });
    }

    // ----- Twilight Epiphany -----
    void BeginEpiphany()
    {
        // What belongs to the Light ends here
        events.Reset();
        scheduler.CancelGroup(GROUP_FIELD);
        summons.DespawnAll();
        ClearPlayers();
        _grounds.clear();

        Talk(EMOTE_EPIPHANY);
        Talk(SAY_EPIPHANY);
        DoCastSelf(SPELL_TWILIGHT_EPIPHANY);
        OrderThrall(ACTION_BIND);
        if (Creature* thrall = GetThrall())
            thrall->AddAura(GetDifficultySpell(thrall, SPELL_ENGULFING_TWILIGHT), thrall);

        scheduler.Schedule(EPIPHANY_CAST, [this](TaskContext /*context*/)
        {
            _twilight = true;
            DoCastSelf(SPELL_TWILIGHT_TRANSFORM, true);
            HitPlayers(me, SPELL_TWILIGHT_EPIPHANY_DAMAGE, nullptr, 1.0f);
            events.ScheduleEvent(EVENT_BOLT, 3s);
            events.ScheduleEvent(EVENT_ORBS, 6s);
            events.ScheduleEvent(EVENT_SHEAR, 18s);
            events.ScheduleEvent(EVENT_WAVE, 32s);
        });
    }

    std::vector<BurningGround> _grounds;
    GuidSet _waveHit;
    Position _waveFrom;
    Position _shell;
    float _waveAngle = 0.0f;
    float _waveWay = 0.0f;
    bool _hasShell = false;
    bool _twilight = false;
    bool _onHisWay = false;
};
}

void AddSC_boss_archbishop_benedictus()
{
    using namespace HourOfTwilight;
    RegisterHourOfTwilightCreatureAI(boss_archbishop_benedictus);
}
