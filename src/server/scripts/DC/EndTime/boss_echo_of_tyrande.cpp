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

// End Time: Echo of Tyrande, and the way to her: five pools of moonlight in the dark, one after the other
// Course and times: ArgusCore, MiauCore and Legends-of-Azeroth (GPL version 2 or later), written anew here.
// Differences on purpose: the monsters of the dark are no spawns of the database. They come out of the shadow to the
// pool that shines, so nobody has to look for the last one. Lances and eyes are counted in C++.

#include "Containers.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"
#include "end_time.h"
#include <algorithm>
#include <cmath>

namespace EndTime
{
namespace
{
enum Texts : uint8
{
    SAY_GAUNTLET_BEGINS         = 0,    // 0 - 4: one for each pool that is done, 0 at the first light
    SAY_COME_TO_ME              = 5,    // all five are done
    SAY_AGGRO                   = 6,
    SAY_EYES                    = 7,
    SAY_MOONLANCE               = 8,
    EMOTE_LUNAR_GUIDANCE        = 9,
    EMOTE_TEARS                 = 10,
    SAY_TEARS                   = 11,
    SAY_DEATH                   = 12,
    SAY_SLAY                    = 13
};

// The pools speak for themselves: 0 - 4 "A pool of moonlight appears ...", one for each pool
enum PoolTexts : uint8
{
    EMOTE_LIGHT_FADES           = 5
};

enum Events : uint32
{
    EVENT_MOONBOLT              = 1,
    EVENT_STARDUST,
    EVENT_MOONLANCE,
    EVENT_LUNAR_GUIDANCE,
    EVENT_EYES,
    EVENT_TEARS
};

// ----- the way to her -----
constexpr std::size_t POOLS = 5;

std::array<Position, POOLS> const poolPos =
{{
    { 2903.0f, 63.0f, 3.2f }, { 2863.0f, 131.0f, 3.2f }, { 2757.0f, 130.0f, 5.5f }, { 2695.0f, 29.0f, 1.3f },
    { 2793.0f, 2.0f, 2.5f }
}};

// Who comes out of the dark to which pool
std::array<std::vector<uint32>, POOLS> const waves =
{{
    { NPC_NIGHTSABER_1, NPC_NIGHTSABER_2, NPC_SENTINEL },
    { NPC_SENTINEL, NPC_SENTINEL, NPC_HUNTRESS },
    { NPC_NIGHTSABER_1, NPC_NIGHTSABER_2, NPC_NIGHTSABER_3, NPC_SENTINEL },
    { NPC_HUNTRESS, NPC_HUNTRESS, NPC_SENTINEL },
    { NPC_NIGHTSABER_1, NPC_NIGHTSABER_3, NPC_SENTINEL, NPC_HUNTRESS }
}};

constexpr float GROVE = 170.0f;                 // so far from her a player still belongs to the way
constexpr float LIGHT_RADIUS = 13.0f;
constexpr float COME_FROM = 20.0f;

// Seconds
constexpr uint32 LIGHT_AGAIN = 4;               // from one pool to the next
constexpr uint32 PEOPLE_AT_MOST = 60;           // nobody goes to the pool: they come anyway
constexpr uint32 BOTS_WAIT = 5;
constexpr uint32 BOTS_AT_MOST = 20;             // they need no longer than that to get their breath
constexpr uint32 WAVE_GIVES_UP = 8;             // nobody lives any more
constexpr uint32 WAVE_IS_STUCK = 45;            // whoever is still far away then comes to the players
constexpr uint32 WAVE_IS_LOST = 180;            // and by then everybody who is not beside one of them
constexpr uint32 WAVE_ENDS = 360;               // nobody can reach them: the way must not end here

// ----- the fight, numbers to calibrate -----
constexpr float DARK_MOONLIGHT_RADIUS           = 15.0f;
constexpr Milliseconds MOONBOLT_NEXT            = 6s;
constexpr Milliseconds MOONBOLT_OUT_OF_REACH    = 2500ms;
constexpr float LANCE_RADIUS                    = 2.0f;
constexpr float LANCE_SPLITS_AT                 = 12.0f;
constexpr float LANCE_FLIES                     = 45.0f;
constexpr float LANCE_ANGLE                     = 0.52f;
constexpr float LANCE_SPEED                     = 9.0f;
constexpr float EYE_CIRCLE                      = 12.0f;
constexpr float EYE_RADIUS                      = 6.0f;
constexpr float EYE_STEP                        = 0.33f;            // of its circle in a second
constexpr uint32 EYE_SECONDS                    = 20;
constexpr Milliseconds TEARS_NEXT               = 2500ms;
constexpr Milliseconds TEARS_WARNING            = 2s;
constexpr Milliseconds TEARS_FALL               = 800ms;    // from the cast until the star is on the ground
constexpr float TEARS_RADIUS                    = 4.0f;
}

// 54544 - Echo of Tyrande
struct boss_echo_of_tyrande : public EtBossAI
{
    explicit boss_echo_of_tyrande(Creature* creature) :
        EtBossAI(creature, DATA_FIRST_PAIR, BOSS_ECHO_OF_SYLVANAS, 60.0f) { }

    void InitializeAI() override
    {
        EtBossAI::InitializeAI();
        me->SetCombatMovement(false);
        if (HasBeenSeen())
            return;

        SetUntouchable(true);
        me->setActive(true);
        show.Schedule(1s, [this](TaskContext context)
        {
            if (WalkThroughTheDark())
                context.Repeat();
        });
    }

    void Reset() override
    {
        EtBossAI::Reset();
        me->CastSpell(me, SPELL_MOONBEAM, true);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_MOONBOLT, 1s);
        events.ScheduleEvent(EVENT_MOONLANCE, 6s);
        events.ScheduleEvent(EVENT_STARDUST, 15s);
        for (uint8 health : { 80, 55 })
            ScheduleHealthCheckEvent(health, [this]
            {
                events.ScheduleEvent(EVENT_LUNAR_GUIDANCE, 1ms);
            });
        ScheduleHealthCheckEvent(30, [this]
        {
            events.ScheduleEvent(EVENT_TEARS, 1ms);
        });

        // The moonlight around her is so dark that casters are better off outside of it. Bots do not know that.
        scheduler.Schedule(2s, [this](TaskContext context)
        {
            for (Player* player : GetPlayers(me, DARK_MOONLIGHT_RADIUS + 5.0f))
                if (!IsBotPlayer(player) && IsOnSpot(*player, *me, DARK_MOONLIGHT_RADIUS))
                    GiveAura(me, player, SPELL_DARK_MOONLIGHT, 3s);
            context.Repeat();
        });
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_DEATH);
        EtBossAI::JustDied(killer);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        EtBossAI::OnSpellCast(spellInfo);
        if (IsSpell(me, spellInfo, SPELL_MOONLANCE))
            ThrowLance();
        else if (IsSpell(me, spellInfo, SPELL_EYES_OF_THE_GODDESS))
            OpenEyes();
        else if (IsSpell(me, spellInfo, SPELL_TEARS_OF_ELUNE))
            LetTearsFall();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_MOONBOLT:
                if (IsVictimAway())
                {
                    CastAt(me->GetVictim(), SPELL_MOONBOLT);
                    events.Repeat(MOONBOLT_OUT_OF_REACH);
                }
                else
                {
                    CastAt(SelectNonTank(100.0f), SPELL_MOONBOLT);
                    events.Repeat(MOONBOLT_NEXT);
                }
                break;
            case EVENT_STARDUST:
                DoCastSelf(SPELL_STARDUST);
                events.Repeat(14s, 18s);
                break;
            case EVENT_MOONLANCE:
                if (Unit const* target = SelectNonTank(60.0f))
                {
                    if (roll_chance_i(40))
                        Talk(SAY_MOONLANCE);
                    _lanceAngle = me->GetAngle(target);
                    me->SetFacingTo(_lanceAngle);
                    DoCastSelf(SPELL_MOONLANCE);
                }
                events.Repeat(12s, 15s);
                break;
            case EVENT_LUNAR_GUIDANCE:
                Talk(EMOTE_LUNAR_GUIDANCE);
                DoCastSelf(SPELL_LUNAR_GUIDANCE);
                events.ScheduleEvent(EVENT_EYES, 500ms);
                break;
            case EVENT_EYES:
                Talk(SAY_EYES);
                DoCastSelf(SPELL_EYES_OF_THE_GODDESS);
                break;
            case EVENT_TEARS:
                Talk(EMOTE_TEARS);
                Talk(SAY_TEARS);
                DoCastSelf(SPELL_TEARS_OF_ELUNE);
                break;
            default:
                break;
        }
    }

private:
    // ----- the way to her, once a second. false: she waits in the light now -----
    bool WalkThroughTheDark()
    {
        uint32 const pool = instance->GetData(DATA_POOLS);
        std::vector<Player*> const players = GetPlayers(me, GROVE);
        if (pool >= POOLS)
        {
            if (players.empty())
                return true;

            Talk(SAY_COME_TO_ME);
            show.Schedule(4s, [this](TaskContext /*context*/)
            {
                GetReady(35.0f);
            });
            return false;
        }

        if (!_waveRuns)
        {
            if (!LightPool(pool, players))
                return true;

            bool const fight = std::any_of(players.begin(), players.end(), [](Player const* player)
            {
                return player->IsInCombat();
            });
            if (players.empty() || fight)
            {
                _patience = 0;
                return true;
            }

            ++_patience;
            if (IsSomebodyReady(players, pool))
                StartWave(pool);
            return true;
        }

        std::vector<Creature*> living;
        for (ObjectGuid const& guid : _wave)
            if (Creature* creature = ObjectAccessor::GetCreature(*me, guid))
                if (creature->IsAlive())
                    living.push_back(creature);

        if (living.empty())
        {
            PutOutPool(pool);
            return true;
        }

        if (players.empty())
        {
            // After a wipe the same pool waits for the next try
            if (++_alone >= WAVE_GIVES_UP)
            {
                for (Creature* creature : living)
                    creature->DespawnOrUnsummon();
                _wave.clear();
                _waveRuns = false;
                _patience = 0;
            }
            return true;
        }

        _alone = 0;
        ++_patience;
        LeadWave(living, pool);
        for (Player* player : players)
            if (IsOnSpot(*player, poolPos[pool], LIGHT_RADIUS))
                GiveAura(player, player, SPELL_MOONLIT, 3s);
        return true;
    }

    // true: the pool shines
    bool LightPool(uint32 pool, std::vector<Player*> const& players)
    {
        if (ObjectAccessor::GetCreature(*me, _poolGUID))
            return true;

        if (players.empty() || (_pause && --_pause))
            return false;

        Creature* light = me->SummonCreature(NPC_POOL_OF_MOONLIGHT, poolPos[pool], TEMPSUMMON_MANUAL_DESPAWN);
        if (!light)
            return false;

        _poolGUID = light->GetGUID();
        _patience = 0;
        light->CastSpell(light, SPELL_POOL_OF_MOONLIGHT, true);
        if (light->IsAIEnabled)
            light->AI()->Talk(uint8(pool));
        Talk(uint8(SAY_GAUNTLET_BEGINS + pool));
        return true;
    }

    [[nodiscard]] bool IsSomebodyReady(std::vector<Player*> const& players, uint32 pool) const
    {
        if (IsGroupOfBots(me->GetMap()))
            return _patience >= BOTS_AT_MOST || (_patience >= BOTS_WAIT &&
                std::all_of(players.begin(), players.end(), [](Player const* player)
                {
                    return player->HealthAbovePct(70);
                }));

        return _patience >= PEOPLE_AT_MOST || std::any_of(players.begin(), players.end(), [pool](Player const* player)
        {
            return IsOnSpot(*player, poolPos[pool], LIGHT_RADIUS);
        });
    }

    void StartWave(uint32 pool)
    {
        _wave.clear();
        _waveRuns = true;
        _patience = 0;
        _alone = 0;
        float const first = frand(0.0f, 2.0f * float(M_PI));
        for (std::size_t i = 0; i < waves[pool].size(); ++i)
        {
            float const angle = first + 2.0f * float(M_PI) / float(waves[pool].size()) * float(i);
            Position place = GetGroundPoint(me, poolPos[pool], angle, COME_FROM);
            place.SetOrientation(Position::NormalizeOrientation(angle + float(M_PI)));
            if (Creature* creature = me->SummonCreature(waves[pool][i], place, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                60 * IN_MILLISECONDS))
                _wave.push_back(creature->GetGUID());
        }
    }

    // They all come, and in the dark they are hard to hit. Only bots: they would not lead them into the light.
    void LeadWave(std::vector<Creature*> const& living, uint32 pool)
    {
        bool const bots = IsGroupOfBots(me->GetMap());
        bool const stuck = _patience && !(_patience % WAVE_IS_STUCK);
        for (Creature* creature : living)
        {
            if (!creature->IsInEvadeMode())
                SetOnNearestPlayer(creature, GROVE);

            if (!bots && !IsOnSpot(*creature, poolPos[pool], LIGHT_RADIUS))
                GiveAura(creature, creature, SPELL_IN_SHADOW, 3s);

            if (!stuck || SelectNearestPlayer(creature, _patience < WAVE_IS_LOST ? 40.0f : 8.0f))
                continue;

            if (_patience >= WAVE_ENDS)
            {
                creature->KillSelf();
                continue;
            }

            if (Player const* player = SelectNearestPlayer(creature, GROVE))
                creature->NearTeleportTo(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
                    creature->GetOrientation());
        }
    }

    void PutOutPool(uint32 pool)
    {
        if (Creature* light = ObjectAccessor::GetCreature(*me, _poolGUID))
        {
            if (light->IsAIEnabled)
                light->AI()->Talk(EMOTE_LIGHT_FADES);
            light->DespawnOrUnsummon(1500ms);
        }

        _poolGUID.Clear();
        _wave.clear();
        _waveRuns = false;
        _pause = LIGHT_AGAIN;
        instance->SetData(DATA_POOLS, pool + 1);
    }

    // ----- the fight -----
    static void Launch(Creature* boss, Creature* lance, float angle, float distance)
    {
        if (lance && lance->IsAIEnabled)
            if (EtRunnerAI* runner = CAST_AI(EtRunnerAI, lance->AI()))
                runner->Run(boss, angle, distance, LANCE_SPEED);
    }

    // One lance flies slowly on, then there are three of them
    void ThrowLance()
    {
        float const angle = _lanceAngle;
        Position const from = GetGroundPoint(me, *me, angle, 3.0f);
        Launch(me, me->SummonCreature(NPC_MOONLANCE, from), angle, LANCE_SPLITS_AT);

        Position const fork = GetGroundPoint(me, from, angle, LANCE_SPLITS_AT);
        Milliseconds const flight(uint32(LANCE_SPLITS_AT / LANCE_SPEED * float(IN_MILLISECONDS)));
        scheduler.Schedule(flight, [this, fork, angle](TaskContext /*context*/)
        {
            Launch(me, me->SummonCreature(NPC_MOONLANCE_LEFT, fork), angle + LANCE_ANGLE, LANCE_FLIES);
            Launch(me, me->SummonCreature(NPC_MOONLANCE_MIDDLE, fork), angle, LANCE_FLIES);
            Launch(me, me->SummonCreature(NPC_MOONLANCE_RIGHT, fork), angle - LANCE_ANGLE, LANCE_FLIES);
        });
    }

    // Two beams of moonlight walk around her
    void OpenEyes()
    {
        std::array<ObjectGuid, 2> eyes;
        for (std::size_t i = 0; i < eyes.size(); ++i)
            if (Creature* eye = me->SummonCreature(i ? NPC_EYE_OF_ELUNE_2 : NPC_EYE_OF_ELUNE_1,
                GetGroundPoint(me, *me, float(M_PI) * float(i), EYE_CIRCLE), TEMPSUMMON_TIMED_DESPAWN,
                (EYE_SECONDS + 1) * IN_MILLISECONDS))
            {
                eyes[i] = eye->GetGUID();
                eye->CastSpell(eye, SPELL_PIERCING_GAZE, true);
            }

        scheduler.Schedule(2s, [this, eyes](TaskContext context)
        {
            uint32 const second = context.GetRepeatCounter() + 1;
            std::vector<Position> beams;
            for (std::size_t i = 0; i < eyes.size(); ++i)
            {
                Creature* eye = ObjectAccessor::GetCreature(*me, eyes[i]);
                if (!eye)
                    continue;

                beams.push_back(eye->GetPosition());
                eye->GetMotionMaster()->MovePoint(1, GetGroundPoint(me, *me, float(M_PI) * float(i) +
                    EYE_STEP * float(second), EYE_CIRCLE), FORCED_MOVEMENT_NONE, EYE_STEP * EYE_CIRCLE, false);
            }

            if (beams.empty())
                return;

            HitPlayers(me, SPELL_PIERCING_GAZE_DAMAGE, [&beams](Player const* player)
            {
                return std::any_of(beams.begin(), beams.end(), [player](Position const& beam)
                {
                    return IsOnSpot(*player, beam, EYE_RADIUS);
                });
            }, BOT_GROUND_SHARE);
            context.Repeat(1s);
        });
    }

    // Stars fall on the places where players stand, until the end
    void LetTearsFall()
    {
        scheduler.Schedule(500ms, [this](TaskContext context)
        {
            if (Player const* target = SelectRandomPlayer(me, 60.0f))
            {
                Position const place = target->GetPosition();
                if (Creature const* mark = CallMark(me, place, TEARS_RADIUS, TEARS_WARNING))
                {
                    ObjectGuid const markGUID = mark->GetGUID();
                    scheduler.Schedule(TEARS_WARNING - TEARS_FALL, [this, place, markGUID](TaskContext /*context*/)
                    {
                        if (Creature* sky = ObjectAccessor::GetCreature(*me, markGUID))
                            sky->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                                SPELL_TEARS_OF_ELUNE_FALL, true);
                    });
                }
                scheduler.Schedule(TEARS_WARNING, [this, place](TaskContext /*context*/)
                {
                    me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                        SPELL_STAR_STRIKES, true);
                    HitPlayers(me, SPELL_TEARS_OF_ELUNE_DAMAGE, [&place](Player const* player)
                    {
                        return IsOnSpot(*player, place, TEARS_RADIUS);
                    }, BOT_GROUND_SHARE);
                });
            }
            context.Repeat(TEARS_NEXT);
        });
    }

    std::vector<ObjectGuid> _wave;
    ObjectGuid _poolGUID;
    uint32 _patience = 0;
    uint32 _alone = 0;
    uint32 _pause = 0;
    float _lanceAngle = 0.0f;
    bool _waveRuns = false;
};

// 54574, 54580 - 54582 - Moonlance
struct npc_et_moonlance : public EtRunnerAI
{
    explicit npc_et_moonlance(Creature* creature) :
        EtRunnerAI(creature, SPELL_MOONLANCE_LIGHT, SPELL_MOONLANCE_DAMAGE, LANCE_RADIUS) { }
};
}

void AddSC_boss_echo_of_tyrande()
{
    using namespace EndTime;
    RegisterEndTimeCreatureAI(boss_echo_of_tyrande);
    RegisterEndTimeCreatureAI(npc_et_moonlance);
}
