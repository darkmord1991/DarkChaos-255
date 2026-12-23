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
 * World bosses of the Timeless Isle: the four Celestials in their court.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/TimelessIsle/boss_xuen.cpp,
 * boss_chi_ji.cpp, boss_yu_lon.cpp, boss_niuzao.cpp and zone_timeless_isle.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_celestial_court_dc               creature 2373303 (own, invisible, in the middle of the court)
 *   boss_xuen_dc                         creature 71953
 *   boss_chi_ji_dc                       creature 71952
 *   boss_yu_lon_dc                       creature 71955
 *   boss_niuzao_dc                       creature 71954
 *   npc_chi_ji_firestorm_dc              creature 71971
 *   npc_chi_ji_beacon_dc                 creature 71978
 *   npc_chi_ji_child_dc                  creature 71990
 *   npc_yu_lon_blaze_dc                  creature 72016
 *   npc_yu_lon_wall_dc                   creature 72020
 *   spell_celestial_volley_dc            spells 144545, 144634, 144642
 *   spell_celestial_avoidable_dc         spells 144462, 144494, 144530, 144538, 144609, 144638, 144644, 144652
 *   spell_chi_ji_blazing_song_dc         spell 144472
 *
 * The event: the Celestials wait on their places at the edge of the court. The controller calls one of them into the
 * middle, Emperor Shaohao (73303, of the Timeless Isle's files) announces it, and once it has arrived it can be fought.
 * When it is beaten the next one is called a minute later. In MoP the beaten one bows and leaves; here it dies like
 * our other world bosses, because loot and the weekly lock hang on that. It is back on
 * its place half an hour later (creature.spawntimesecs).
 *
 * Which of the four may be called on a day of the week stands in dc_world_boss_schedule.
 */

#include "CreatureScript.h"
#include "GameTime.h"
#include "ScriptMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "world_bosses_dc.h"

using namespace DCPandariaWB;

namespace
{
enum CelestialSpells : uint32
{
    // Xuen
    SPELL_AGILITY                   = 144631,
    SPELL_CRACKLING_LIGHTNING       = 144635,
    SPELL_CRACKLING_LIGHTNING_PICK  = 144634,
    SPELL_SPECTRAL_SWIPE            = 144638,
    SPELL_SPECTRAL_SWIPE_LEAP       = 144652,
    SPELL_CHI_BARRAGE               = 144642,
    SPELL_CHI_BARRAGE_HIT           = 144644,

    // Chi-Ji
    SPELL_FIRESTORM_SUMMON          = 144461,
    SPELL_FIRESTORM_HIT             = 144462,
    SPELL_FIRESTORM                 = 144463,
    SPELL_INSPIRING_SONG            = 144468,
    SPELL_CRANE_RUSH                = 144470,
    SPELL_BLAZING_SONG              = 144471,
    SPELL_BEACON_OF_HOPE_SUMMON     = 144473,
    SPELL_BEACON_OF_HOPE_LOOK       = 144474,
    SPELL_BEACON_OF_HOPE            = 144475,
    SPELL_BLAZING_NOVA              = 144493,
    SPELL_BLAZING_NOVA_HIT          = 144494,

    // Yu'lon
    SPELL_JADEFIRE_BREATH           = 144530,
    SPELL_JADEFIRE_WALL_LOOK        = 144533,
    SPELL_JADEFIRE_BLAZE            = 144537,
    SPELL_JADEFIRE_BLAZE_HIT        = 144538,
    SPELL_JADEFIRE_WALL             = 144539,
    SPELL_JADEFIRE_BOLT             = 144545,
    SPELL_JADEFLAME_BUFFET          = 144630,

    // Niuzao
    SPELL_OXEN_FORTITUDE            = 144606,
    SPELL_OXEN_FORTITUDE_PLAYERS    = 144607,
    SPELL_CHARGE                    = 144608,
    SPELL_CHARGE_HIT                = 144609,
    SPELL_HEADBUTT                  = 144610,
    SPELL_MASSIVE_QUAKE             = 144611
};

enum CelestialTexts
{
    // the same groups for all four; Niuzao has no text 0
    SAY_AGGRO                       = 0,
    SAY_INTRO                       = 1,
    SAY_DEATH                       = 2,
    SAY_KILL                        = 3,

    SAY_XUEN_AGILITY                = 4,
    SAY_XUEN_CHI_BARRAGE            = 5,
    SAY_XUEN_CRACKLING              = 6,

    SAY_CHI_JI_BEACON               = 4,
    SAY_CHI_JI_CRANE_RUSH           = 5,        // and 6

    SAY_YU_LON_WALL                 = 4,        // to 6

    SAY_NIUZAO_CHARGE               = 4,
    SAY_NIUZAO_FORTITUDE            = 5,
    SAY_NIUZAO_QUAKE                = 6
};

enum CelestialEvents
{
    EVENT_AGILITY                   = 1,
    EVENT_CHI_BARRAGE,
    EVENT_CRACKLING_LIGHTNING,
    EVENT_LEAP,
    EVENT_SPECTRAL_SWIPE,

    EVENT_BEACON,
    EVENT_BLAZING_SONG,
    EVENT_CRANE_RUSH,
    EVENT_FIRESTORM,
    EVENT_INSPIRING_SONG,

    EVENT_BREATH,
    EVENT_BOLT,
    EVENT_BUFFET,
    EVENT_WALL,

    EVENT_NIUZAO_CHARGE,
    EVENT_FORTITUDE,
    EVENT_HEADBUTT,
    EVENT_QUAKE,

    EVENT_COURT_CHECK,
    EVENT_COURT_OUTRO,
    EVENT_BERSERK
};

enum CelestialPoints
{
    POINT_MIDDLE                    = 1,
    POINT_LEAP                      = 2,
    POINT_CHARGE                    = 3
};

Position const CourtMiddle = { -650.04f, -5016.84f, -6.27f, 1.573f };
constexpr float CourtRadius = 200.0f;           // from the middle everything of the court is within it

// In the order of Emperor Shaohao's texts: 0-3 call one, 4-7 speak of the beaten one
constexpr std::array<uint32, 4> Celestials = { NPC_YU_LON, NPC_XUEN, NPC_CHI_JI, NPC_NIUZAO };
constexpr uint8 ShaohaoOutro = 4;
}

struct npc_celestial_court_dc : public PropAI
{
    npc_celestial_court_dc(Creature* creature) : PropAI(creature)
    {
        _events.ScheduleEvent(EVENT_COURT_CHECK, 10s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == EVENT_COURT_OUTRO)
                ShaohaoSays(ShaohaoOutro + _last);
            else
                _events.ScheduleEvent(EVENT_COURT_CHECK, Check());
        }
    }

private:
    // Returns when to look again.
    Milliseconds Check()
    {
        if (_current)
        {
            Creature* celestial = ObjectAccessor::GetCreature(*me, _current);
            if (celestial && celestial->IsAlive())
                return 2s;

            _current.Clear();
            if (celestial)
                _events.ScheduleEvent(EVENT_COURT_OUTRO, 10s);

            return 60s;
        }

        // The controller can be younger than the event (grid loaded again): one that is called already stays the one.
        std::vector<std::size_t> waiting;
        for (std::size_t i = 0; i < Celestials.size(); ++i)
        {
            Creature* celestial = me->FindNearestCreature(Celestials[i], CourtRadius);
            if (!celestial || !celestial->IsAIEnabled)
                continue;

            if (celestial->AI()->GetData(DATA_COURT_CALLED))
            {
                _current = celestial->GetGUID();
                _last = i;
                return 2s;
            }

            if (IsCelestialScheduledToday(Celestials[i]))
                waiting.push_back(i);
        }

        if (waiting.size() > 1)
            std::erase(waiting, _last);

        if (waiting.empty())
            return 10s;

        _last = Acore::Containers::SelectRandomContainerElement(waiting);
        if (Creature* celestial = me->FindNearestCreature(Celestials[_last], CourtRadius))
        {
            _current = celestial->GetGUID();
            ShaohaoSays(uint8(_last));
            celestial->AI()->DoAction(ACTION_COURT_CALL);
        }

        return 2s;
    }

    void ShaohaoSays(std::size_t group)
    {
        if (Creature* shaohao = me->FindNearestCreature(NPC_EMPEROR_SHAOHAO, CourtRadius))
            DCPandaria::SayIfText(shaohao, uint8(group));
    }

    EventMap _events;
    ObjectGuid _current;
    std::size_t _last = Celestials.size();
};

// The way of a Celestial from its place at the edge into the middle, and what the four fights share.
class CelestialAI : public PandariaBossAI
{
public:
    // The court is open: only an attack starts the fight, nobody pulls a Celestial by walking in. Its corners are 106
    // yards from the middle, and Niuzao runs through them: the raid can stand at the opposite one.
    explicit CelestialAI(Creature* creature) : PandariaBossAI(creature, { 190.0f, 120.0f, 0.0f }) { }

    virtual void StartCelestial() = 0;

    void JustRespawned() override
    {
        _place = Place::Edge;
        PandariaBossAI::JustRespawned();
    }

    void ResetFight() override
    {
        ShowPlace();
    }

    void StartFight() override
    {
        me->SetFaction(FACTION_MONSTER);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        events.ScheduleEvent(EVENT_BERSERK, 15min);
        StartCelestial();
    }

    void EndFight(bool won) override
    {
        if (won)
            DCPandaria::SayIfText(me, SAY_DEATH);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SAY_KILL);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_COURT_CALL || _place != Place::Edge)
            return;

        _place = Place::Called;
        _nextStep = 6000;
        DCPandaria::SayIfText(me, SAY_INTRO, nullptr, 6s);
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_COURT_CALLED && _place != Place::Edge ? 1 : 0;
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == POINT_MIDDLE && _place == Place::Walking)
            Arrive();
    }

    void UpdateIdle(uint32 diff) override
    {
        if (_place == Place::Edge || _place == Place::Ready)
            return;

        _nextStep -= int32(diff);
        if (_nextStep > 0)
            return;

        switch (_place)
        {
            case Place::Called:
                _place = Place::Walking;
                _nextStep = 40000;
                me->SetWalk(false);
                me->GetMotionMaster()->MovePoint(POINT_MIDDLE, CourtMiddle);
                break;
            case Place::Walking:            // has not arrived: something stood in the way
                me->NearTeleportTo(CourtMiddle.GetPositionX(), CourtMiddle.GetPositionY(),
                    CourtMiddle.GetPositionZ(), CourtMiddle.GetOrientation());
                Arrive();
                break;
            case Place::Arrived:
                _place = Place::Ready;
                ShowPlace();
                break;
            default:
                break;
        }
    }

private:
    enum class Place : uint8
    {
        Edge,
        Called,
        Walking,
        Arrived,
        Ready
    };

    void Arrive()
    {
        _place = Place::Arrived;
        _nextStep = 5000;
        me->SetHomePosition(CourtMiddle);
        me->SetFacingTo(CourtMiddle.GetOrientation());
    }

    void ShowPlace()
    {
        bool const ready = _place == Place::Ready;
        me->SetFaction(ready ? FACTION_PREY : FACTION_FRIENDLY);
        me->SetReactState(ready ? REACT_AGGRESSIVE : REACT_PASSIVE);
        if (ready)
            me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        else
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    }

    Place _place = Place::Edge;
    int32 _nextStep = 0;
};

// Xuen, the White Tiger: jumps at somebody at range, lightning and chi among the raid, twice as fast now and then (a
// dispel of magic takes that off).
struct boss_xuen_dc : public CelestialAI
{
    boss_xuen_dc(Creature* creature) : CelestialAI(creature) { }

    void StartCelestial() override
    {
        events.ScheduleEvent(EVENT_SPECTRAL_SWIPE, 5s, 15s);
        events.ScheduleEvent(EVENT_LEAP, 16s);
        events.ScheduleEvent(EVENT_CHI_BARRAGE, 28s);
        events.ScheduleEvent(EVENT_AGILITY, 39s);
        events.ScheduleEvent(EVENT_CRACKLING_LIGHTNING, 42s);
    }

    void RunEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SPECTRAL_SWIPE:
                if (Unit* victim = me->GetVictim(); victim && me->IsWithinMeleeRange(victim))
                {
                    FaceNow(me, me->GetAngle(victim));
                    DoCastSelf(SPELL_SPECTRAL_SWIPE);
                }
                events.ScheduleEvent(EVENT_SPECTRAL_SWIPE, 10s, 15s);
                break;
            case EVENT_LEAP:
                Leap();
                events.ScheduleEvent(EVENT_LEAP, 42s);
                break;
            case EVENT_CHI_BARRAGE:
                DCPandaria::SayIfText(me, SAY_XUEN_CHI_BARRAGE);
                DoCastSelf(SPELL_CHI_BARRAGE);
                events.ScheduleEvent(EVENT_CHI_BARRAGE, 20s, 25s);
                break;
            case EVENT_AGILITY:
                DCPandaria::SayIfText(me, SAY_XUEN_AGILITY);
                DoCastSelf(SPELL_AGILITY);
                events.ScheduleEvent(EVENT_AGILITY, 40s);
                break;
            case EVENT_CRACKLING_LIGHTNING:
                DCPandaria::SayIfText(me, SAY_XUEN_CRACKLING);
                DoCastSelf(SPELL_CRACKLING_LIGHTNING);
                events.ScheduleEvent(EVENT_CRACKLING_LIGHTNING, 42s);
                break;
            case EVENT_BERSERK:
                DoCastSelf(SPELL_BERSERK, true);
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != EFFECT_MOTION_TYPE || pointId != POINT_LEAP)
        {
            CelestialAI::MovementInform(type, pointId);
            return;
        }

        if (!_leaping)
            return;

        // The swipe goes where he has jumped at, not at his victim behind him
        _leaping = false;
        me->SetOrientation(_leapAngle);
        DoCastSelf(SPELL_SPECTRAL_SWIPE_LEAP, true);
    }

    void ResetFight() override
    {
        _leaping = false;
        CelestialAI::ResetFight();
    }

    // Nothing else while he is in the air
    bool IsBusy(uint32 /*diff*/) override
    {
        if (_leaping && GameTime::GetGameTimeMS() > _leapEnd)
            _leaping = false;

        return _leaping;
    }

private:
    void Leap()
    {
        Player* target = nullptr;
        for (Player* player : PickVictims(me, 60.0f, MAXRAIDSIZE))
            if (!me->IsWithinDistInMap(player, 12.0f))
            {
                target = player;
                break;
            }

        if (!target)
            return;

        // Eight yards short of it, the face to it: the flight is the time to get out of the cone
        _leapAngle = me->GetAngle(target);
        Position const landing = PointFrom(me->GetPosition(), me->GetExactDist2d(target) - 8.0f, _leapAngle);
        _leaping = true;
        _leapEnd = GameTime::GetGameTimeMS() + 5s;
        me->GetMotionMaster()->MoveJump(landing.GetPositionX(), landing.GetPositionY(), target->GetPositionZ(), 25.0f,
            12.0f, POINT_LEAP, target);
    }

    bool _leaping = false;
    float _leapAngle = 0.0f;
    Milliseconds _leapEnd = 0ms;
};

// Chi-Ji, the Red Crane: Blazing Song kills whoever does not stand in the Beacon of Hope.
struct boss_chi_ji_dc : public CelestialAI
{
    boss_chi_ji_dc(Creature* creature) : CelestialAI(creature) { }

    void StartCelestial() override
    {
        events.ScheduleEvent(EVENT_FIRESTORM, 10s);
        events.ScheduleEvent(EVENT_INSPIRING_SONG, 19500ms);
        events.ScheduleEvent(EVENT_BEACON, 50s);
    }

    void HealthBelow(uint8 pct) override
    {
        if (pct == 66 || pct == 33)
            events.ScheduleEvent(EVENT_CRANE_RUSH, 500ms);
    }

    void RunEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FIRESTORM:
                DoCastSelf(SPELL_FIRESTORM_SUMMON);
                events.ScheduleEvent(EVENT_FIRESTORM, 14500ms);
                break;
            case EVENT_INSPIRING_SONG:
                DoCastSelf(SPELL_INSPIRING_SONG);
                events.ScheduleEvent(EVENT_INSPIRING_SONG, 30s);
                break;
            case EVENT_BEACON:
                DCPandaria::SayIfText(me, SAY_CHI_JI_BEACON);
                if (Player* player = PickVictim(me, 35.0f))
                    DoCast(player, SPELL_BEACON_OF_HOPE_SUMMON);
                else
                    DoCastVictim(SPELL_BEACON_OF_HOPE_SUMMON);
                // The beacon stands for 20 seconds: the song (5 s cast, 10 s long) has to begin at once
                events.RescheduleEvent(EVENT_INSPIRING_SONG, 22s);
                events.ScheduleEvent(EVENT_BLAZING_SONG, 2500ms);
                events.ScheduleEvent(EVENT_BEACON, 50s);
                break;
            case EVENT_BLAZING_SONG:
                DoCastSelf(SPELL_BLAZING_SONG);
                break;
            case EVENT_CRANE_RUSH:
                DCPandaria::SayIfText(me, SAY_CHI_JI_CRANE_RUSH + urand(0, 1));
                DoCastSelf(SPELL_CRANE_RUSH);
                // 3 s cast and 15 s of cranes, then the others from the beginning
                events.RescheduleEvent(EVENT_FIRESTORM, 19s);
                events.RescheduleEvent(EVENT_INSPIRING_SONG, 23s);
                events.RescheduleEvent(EVENT_BEACON, 48s);
                events.CancelEvent(EVENT_BLAZING_SONG);
                break;
            case EVENT_BERSERK:
                DoCastSelf(SPELL_BERSERK, true);
                break;
            default:
                break;
        }
    }
};

struct npc_chi_ji_firestorm_dc : public PropAI
{
    npc_chi_ji_firestorm_dc(Creature* creature) : PropAI(creature) { }

    // The three seconds of the cast are the warning; it goes after 40 seconds with the summon
    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_FIRESTORM);
    }
};

struct npc_chi_ji_beacon_dc : public PropAI
{
    npc_chi_ji_beacon_dc(Creature* creature) : PropAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_BEACON_OF_HOPE_LOOK, true);
    }

    void UpdateAI(uint32 diff) override
    {
        _pulseIn -= int32(diff);
        if (_pulseIn > 0)
            return;

        _pulseIn = 500;
        for (Player* player : PlayersNear(me, 10.0f))
            HoldAura(me, player, SPELL_BEACON_OF_HOPE, 1200ms);
    }

private:
    int32 _pulseIn = 0;
};

struct npc_chi_ji_child_dc : public PropAI
{
    npc_chi_ji_child_dc(Creature* creature) : PropAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        float const angle = summoner ? summoner->GetAngle(me) : me->GetOrientation();
        me->SetOrientation(angle);
        me->m_Events.AddEventAtOffset([this, angle]()
        {
            DoCastSelf(SPELL_BLAZING_NOVA, true);
            me->SetWalk(false);
            me->GetMotionMaster()->MovePoint(POINT_CHARGE, PointFrom(me->GetPosition(), 100.0f, angle),
                FORCED_MOVEMENT_NONE, 0.0f, false);
        }, 500ms);
        me->DespawnOrUnsummon(20s);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == POINT_CHARGE)
            me->DespawnOrUnsummon();
    }
};

// Yu'lon, the Jade Serpent: a wall of jade fire goes through the court and leaves one gap.
struct boss_yu_lon_dc : public CelestialAI
{
    boss_yu_lon_dc(Creature* creature) : CelestialAI(creature) { }

    void StartCelestial() override
    {
        events.ScheduleEvent(EVENT_BREATH, 6s);
        events.ScheduleEvent(EVENT_BOLT, 15s);
        events.ScheduleEvent(EVENT_BUFFET, 30s);
        events.ScheduleEvent(EVENT_WALL, 40s);
    }

    void RunEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BREATH:
                if (Unit* victim = me->GetVictim())
                    aimed.Start(me, victim, SPELL_JADEFIRE_BREATH);
                events.ScheduleEvent(EVENT_BREATH, 13s);
                break;
            case EVENT_BOLT:
                DoCastSelf(SPELL_JADEFIRE_BOLT);
                events.ScheduleEvent(EVENT_BOLT, 15s);
                break;
            case EVENT_BUFFET:
                DoCastSelf(SPELL_JADEFLAME_BUFFET);
                events.ScheduleEvent(EVENT_BUFFET, 30s);
                break;
            case EVENT_WALL:
                SummonWall();
                events.ScheduleEvent(EVENT_WALL, 60s);
                break;
            case EVENT_BERSERK:
                DoCastSelf(SPELL_BERSERK, true);
                break;
            default:
                break;
        }
    }

private:
    // Six pieces of 36 yards side by side south of the middle; one that is not at the edge is missing
    void SummonWall()
    {
        static constexpr uint32 Pieces = 6;
        static constexpr float PieceWidth = 36.0f;
        Position const first = { -562.14f, -5086.51f, -6.278f, CourtMiddle.GetOrientation() };

        DCPandaria::SayIfText(me, uint8(SAY_YU_LON_WALL + urand(0, 2)));
        uint32 const gap = urand(1, Pieces - 2);
        for (uint32 i = 0; i < Pieces; ++i)
        {
            if (i == gap)
                continue;

            Position place = PointFrom(first, PieceWidth * i, first.GetOrientation() + float(M_PI) / 2.0f);
            place.SetOrientation(first.GetOrientation());
            me->SummonCreature(NPC_YU_LON_WALL, place, TEMPSUMMON_TIMED_DESPAWN, 45000);
        }
    }
};

struct npc_yu_lon_blaze_dc : public PropAI
{
    npc_yu_lon_blaze_dc(Creature* creature) : PropAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_JADEFIRE_BLAZE, true);
    }
};

struct npc_yu_lon_wall_dc : public PropAI
{
    npc_yu_lon_wall_dc(Creature* creature) : PropAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_JADEFIRE_WALL_LOOK, true);
        _start = me->GetPosition();
        me->m_Events.AddEventAtOffset([this]()
        {
            me->SetWalk(false);
            me->GetMotionMaster()->MovePoint(POINT_CHARGE, PointFrom(_start, 146.0f, _start.GetOrientation()),
                FORCED_MOVEMENT_NONE, 0.0f, false);
        }, 2s);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == POINT_CHARGE)
            me->DespawnOrUnsummon();
    }

    // 18 yards to both sides of the piece and 3 in depth; everybody once
    void UpdateAI(uint32 diff) override
    {
        _pulseIn -= int32(diff);
        if (_pulseIn > 0 || !me->isMoving())
            return;

        _pulseIn = 200;
        float const angle = _start.GetOrientation();
        for (Player* player : PlayersNear(me, 19.0f))
        {
            float const dx = player->GetPositionX() - me->GetPositionX();
            float const dy = player->GetPositionY() - me->GetPositionY();
            float const along = dx * std::cos(angle) + dy * std::sin(angle);
            float const aside = dy * std::cos(angle) - dx * std::sin(angle);
            // The wall crosses the whole court: whoever only rides through is no part of the fight.
            if (!player->IsInCombat() || std::fabs(along) > 3.0f || aside < -18.0f || aside >= 18.0f
                || std::find(_hit.begin(), _hit.end(), player->GetGUID()) != _hit.end())
                continue;

            _hit.push_back(player->GetGUID());
            int32 const damage = sSpellMgr->AssertSpellInfo(SPELL_JADEFIRE_WALL)->Effects[EFFECT_0].CalcValue(me);
            me->CastCustomSpell(SPELL_JADEFIRE_WALL, SPELLVALUE_BASE_POINT0, SpareBot(player, damage), player,
                TRIGGERED_FULL_MASK);
        }
    }

private:
    Position _start;
    std::vector<ObjectGuid> _hit;
    int32 _pulseIn = 0;
};

// Niuzao, the Black Ox: charges round the court at two and at one third of his health.
struct boss_niuzao_dc : public CelestialAI
{
    boss_niuzao_dc(Creature* creature) : CelestialAI(creature) { }

    void StartCelestial() override
    {
        events.ScheduleEvent(EVENT_HEADBUTT, 12s);
        events.ScheduleEvent(EVENT_FORTITUDE, 25s);
        events.ScheduleEvent(EVENT_QUAKE, 30s);
    }

    void ResetFight() override
    {
        _leg = NotCharging;
        _chargeStarts = 0;
        me->RemoveAurasDueToSpell(SPELL_CHARGE);
        CelestialAI::ResetFight();
    }

    void HealthBelow(uint8 pct) override
    {
        if (pct == 66 || pct == 33)
            events.ScheduleEvent(EVENT_NIUZAO_CHARGE, 500ms);
    }

    void RunEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_HEADBUTT:
                if (me->GetVictim() && me->IsWithinMeleeRange(me->GetVictim()))
                    DoCastVictim(SPELL_HEADBUTT);
                events.ScheduleEvent(EVENT_HEADBUTT, 20500ms);
                break;
            case EVENT_FORTITUDE:
                DCPandaria::SayIfText(me, SAY_NIUZAO_FORTITUDE);
                DoCastSelf(SPELL_OXEN_FORTITUDE);
                DoCastSelf(SPELL_OXEN_FORTITUDE_PLAYERS, true);
                events.ScheduleEvent(EVENT_FORTITUDE, 30s);
                break;
            case EVENT_QUAKE:
                DCPandaria::SayIfText(me, SAY_NIUZAO_QUAKE);
                DoCastSelf(SPELL_MASSIVE_QUAKE);
                events.ScheduleEvent(EVENT_QUAKE, 35s);
                break;
            case EVENT_NIUZAO_CHARGE:
                DCPandaria::SayIfText(me, SAY_NIUZAO_CHARGE);
                me->SetReactState(REACT_PASSIVE);
                me->AttackStop();
                me->GetMotionMaster()->Clear();
                DoCastSelf(SPELL_CHARGE);
                _leg = 0;
                _legDone = true;
                _chargeStarts = 3500;
                _chargeLeft = 70000;
                break;
            case EVENT_BERSERK:
                DoCastSelf(SPELL_BERSERK, true);
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == POINT_CHARGE)
            _legDone = true;
        else
            CelestialAI::MovementInform(type, pointId);
    }

    bool IsBusy(uint32 diff) override
    {
        if (_leg == NotCharging)
            return false;

        _chargeLeft -= int32(diff);
        _chargeStarts -= int32(diff);
        if (_chargeStarts > 0)
            return true;

        // The next leg one step after the last one ended: the movement of that one is still in its slot before
        if (_legDone && _leg < ChargePath.size() && _chargeLeft > 0)
        {
            _legDone = false;
            Position const& to = ChargePath[_leg++];
            me->GetMotionMaster()->MoveCharge(to.GetPositionX(), to.GetPositionY(), to.GetPositionZ(), 15.0f,
                POINT_CHARGE);
        }
        else if (_legDone || _chargeLeft <= 0)
        {
            _leg = NotCharging;
            me->RemoveAurasDueToSpell(SPELL_CHARGE);
            me->SetReactState(REACT_AGGRESSIVE);
            events.RescheduleEvent(EVENT_HEADBUTT, 6s);
            events.RescheduleEvent(EVENT_FORTITUDE, 12s);
            events.RescheduleEvent(EVENT_QUAKE, 15s);
        }

        return true;
    }

private:
    static constexpr std::size_t NotCharging = 99;
    inline static std::array<Position, 5> const ChargePath =
    {{
        { -740.79f, -5019.06f, -6.277f },
        { -740.41f, -4962.37f, -6.277f },
        { -563.80f, -4963.35f, -6.277f },
        { -563.88f, -5069.82f, -6.277f },
        { -737.17f, -5072.31f, -6.277f }
    }};

    std::size_t _leg = NotCharging;
    bool _legDone = false;
    int32 _chargeStarts = 0;
    int32 _chargeLeft = 0;
};

// 144545 Jadefire Bolt, 144634 Crackling Lightning, 144642 Chi Barrage: the first effect names the spell that some of
// the players near get.
class spell_celestial_volley_dc : public SpellScript
{
    PrepareSpellScript(spell_celestial_volley_dc);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        std::size_t count = 3;
        if (GetSpellInfo()->Id == SPELL_CRACKLING_LIGHTNING_PICK)
            count = 2;
        else if (GetSpellInfo()->Id == SPELL_CHI_BARRAGE)
            count = 5;

        KeepFighters(targets, GetCaster());
        targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });
        Unit const* victim = GetCaster()->GetVictim();
        if (targets.size() > count)
            targets.remove_if([victim](WorldObject* target) { return target == victim; });
        Acore::Containers::RandomResize(targets, count);
    }

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        GetCaster()->CastSpell(GetHitUnit(), uint32(GetEffectValue()), true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_celestial_volley_dc::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_celestial_volley_dc::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// What a player walks out of, or does not stand in front of: bots do neither. The boss's victim gets the full blow.
class spell_celestial_avoidable_dc : public SpellScript
{
    PrepareSpellScript(spell_celestial_avoidable_dc);

    static int32 BotShare(uint32 spellId)
    {
        switch (spellId)
        {
            case SPELL_FIRESTORM_HIT:           // every two seconds as long as it burns
            case SPELL_JADEFIRE_BLAZE_HIT:      // every second as long as it burns
                return 3;
            case SPELL_CHARGE_HIT:              // every second while he runs past
            case SPELL_BLAZING_NOVA_HIT:
                return 15;
            default:
                return 30;
        }
    }

    void HandleHit(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        if (target && target != GetCaster()->GetVictim())
            SetHitDamage(SpareBot(target, GetHitDamage(), BotShare(GetSpellInfo()->Id)));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_celestial_avoidable_dc::HandleHit, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 144472 - Blazing Song: bots do not gather in the beacon, they take what they would take in it
class spell_chi_ji_blazing_song_dc : public SpellScript
{
    PrepareSpellScript(spell_chi_ji_blazing_song_dc);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        KeepFighters(targets, GetCaster());
    }

    void HandleHit(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        if (target && !target->HasAura(SPELL_BEACON_OF_HOPE))
            SetHitDamage(SpareBot(target, GetHitDamage(), 8));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_chi_ji_blazing_song_dc::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_chi_ji_blazing_song_dc::HandleHit, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

void AddSC_boss_celestials_dc()
{
    RegisterCreatureAI(npc_celestial_court_dc);
    RegisterCreatureAI(boss_xuen_dc);
    RegisterCreatureAI(boss_chi_ji_dc);
    RegisterCreatureAI(boss_yu_lon_dc);
    RegisterCreatureAI(boss_niuzao_dc);
    RegisterCreatureAI(npc_chi_ji_firestorm_dc);
    RegisterCreatureAI(npc_chi_ji_beacon_dc);
    RegisterCreatureAI(npc_chi_ji_child_dc);
    RegisterCreatureAI(npc_yu_lon_blaze_dc);
    RegisterCreatureAI(npc_yu_lon_wall_dc);
    RegisterSpellScript(spell_celestial_volley_dc);
    RegisterSpellScript(spell_celestial_avoidable_dc);
    RegisterSpellScript(spell_chi_ji_blazing_song_dc);
}
