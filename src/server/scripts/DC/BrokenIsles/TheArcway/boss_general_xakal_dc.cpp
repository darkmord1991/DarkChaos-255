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
 * The Arcway (map 1516): General Xakal.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheArcway/boss_general_xakal.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_general_xakal_dc              creature 98206
 *   npc_arcway_fel_fissure             creature 100342
 *   npc_arcway_dread_felbat            creature 100393
 *
 * DC deltas vs LegionCore:
 *   * The Shadow Slash runs as a wave through the hall, from him to the next wall; the wake burns behind it. LegionCore
 *     left the wave to the client. The cast of two seconds before it is 212030's own.
 *   * A fissure waits three seconds, then it erupts under the first who stands on it and is gone. There are five at
 *     most.
 *   * The felbats come down to the ground after their bombs, so that everybody can reach them.
 */

#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "../../Pandaria/pandaria_script_helpers.h"
#include "the_arcway_dc.h"
#include <unordered_set>

namespace TheArcway::Xakal
{
enum Texts
{
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    SAY_FISSURE                     = 2,
    SAY_FELBATS                     = 3,
    EMOTE_WICKED_SLAM               = 4,
    SAY_WICKED_SLAM                 = 5,
    SAY_DEATH                       = 6
};

enum Spells
{
    // General Xakal
    SPELL_FEL_FISSURE               = 197776,
    SPELL_SHADOW_SLASH              = 212030,    // the cast, and what the helper that is the wave wears
    SPELL_SHADOW_SLASH_HIT          = 212071,
    SPELL_WAKE_OF_SHADOW            = 220441,
    SPELL_WICKED_SLAM               = 197810,

    // Fissure
    SPELL_FISSURE_LOOK              = 197542,
    SPELL_FISSURE_ERUPTION_LOOK     = 197573,
    SPELL_FEL_ERUPTION              = 197579,

    // Dread Felbat
    SPELL_BOMBARDMENT               = 197787,
    SPELL_THIRST_FOR_BLOOD          = 220533
};

float const RoomRadius = 60.0f;
float const WaveLength = 60.0f;
float const WaveSpeed = 14.0f;
float const WaveRadius = 4.0f;
float const WakeStep = 5.0f;
uint32 const MaxFissures = 5;
float const FissureRadius = 4.5f;

// 98206 - General Xakal
struct boss_general_xakal_dc : public ArcwayBossAI
{
    enum XakalEvents
    {
        EVENT_FEL_FISSURE           = 1,
        EVENT_DREAD_FELBAT,
        EVENT_SHADOW_SLASH,
        EVENT_WICKED_SLAM
    };

    boss_general_xakal_dc(Creature* creature) : ArcwayBossAI(creature, DATA_XAKAL, RoomRadius) { }

    void Reset() override
    {
        _Reset();
        _aimed.Stop(me);
        _wave = Wave();
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_introDone && who->IsPlayer() && !me->IsInCombat() && me->IsWithinDistInMap(who, 60.0f))
        {
            _introDone = true;
            DCPandaria::SayIfText(me, SAY_INTRO);
        }

        ArcwayBossAI::MoveInLineOfSight(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        events.ScheduleEvent(EVENT_FEL_FISSURE, 6s);
        events.ScheduleEvent(EVENT_DREAD_FELBAT, 11s);
        events.ScheduleEvent(EVENT_SHADOW_SLASH, 13s);
        events.ScheduleEvent(EVENT_WICKED_SLAM, 40s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        EndFight();
        ArcwayBossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        EndFight();
        DCPandaria::SayIfText(me, SAY_DEATH);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_FEL_FISSURE && target->IsPlayer() && summons.GetEntryCount(NPC_FISSURE) < MaxFissures)
            me->SummonCreature(NPC_FISSURE, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, MINUTE * IN_MILLISECONDS);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        ArcwayBossAI::OnSpellCast(spell);
        if (spell->Id == SPELL_SHADOW_SLASH)
            _slashed = true;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_slashed)
            SendWave();

        if (!UpdateFight(diff) || _aimed.IsRunning(me) || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_FEL_FISSURE:
                    DCPandaria::SayIfText(me, SAY_FISSURE);
                    DoCastSelf(SPELL_FEL_FISSURE);
                    events.ScheduleEvent(EVENT_FEL_FISSURE, 14s);
                    break;
                case EVENT_DREAD_FELBAT:
                    CallFelbat();
                    events.ScheduleEvent(EVENT_DREAD_FELBAT, 22s);
                    break;
                case EVENT_SHADOW_SLASH:
                    if (Player* target = PickFighter(me->GetMap(), me->GetPosition(), RoomRadius))
                        _aimed.Start(me, target, SPELL_SHADOW_SLASH);
                    events.ScheduleEvent(EVENT_SHADOW_SLASH, 14s);
                    break;
                case EVENT_WICKED_SLAM:
                    DCPandaria::SayIfText(me, EMOTE_WICKED_SLAM);
                    DCPandaria::SayIfText(me, SAY_WICKED_SLAM);
                    DoCastSelf(SPELL_WICKED_SLAM);
                    events.ScheduleEvent(EVENT_WICKED_SLAM, 40s);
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
    struct Wave
    {
        Position Start;
        float Angle = 0.0f;
        float Length = 0.0f;        // 0: there is none
        float Way = 0.0f;
        float NextWake = 0.0f;
        std::unordered_set<ObjectGuid> Hit;
    };

    void CallFelbat()
    {
        DCPandaria::SayIfText(me, SAY_FELBATS);
        Position place = me->GetPosition();
        me->MovePositionToFirstCollision(place, frand(10.0f, 25.0f), frand(0.0f, 2.0f * float(M_PI)));
        place.m_positionZ += 20.0f;
        me->SummonCreature(NPC_DREAD_FELBAT, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30 * IN_MILLISECONDS);
    }

    // From him straight ahead to the next wall.
    void SendWave()
    {
        _slashed = false;
        me->RemoveAurasDueToSpell(SPELL_SHADOW_SLASH);

        Position end = me->GetPosition();
        me->MovePositionToFirstCollision(end, WaveLength, 0.0f);

        _wave = Wave();
        _wave.Start = me->GetPosition();
        _wave.Angle = me->GetOrientation();
        _wave.Length = std::max(me->GetExactDist2d(&end), 5.0f);
        _wave.NextWake = WakeStep;

        uint32 const flight = uint32(_wave.Length / WaveSpeed * IN_MILLISECONDS);
        if (Creature* helper = ShowSpell(me, _wave.Start, SPELL_SHADOW_SLASH, flight + 200))
            Glide(helper, end, WaveSpeed);
    }

    Position GetWavePlace(float way) const
    {
        Position place = { _wave.Start.GetPositionX() + way * std::cos(_wave.Angle),
            _wave.Start.GetPositionY() + way * std::sin(_wave.Angle), _wave.Start.GetPositionZ() + 1.0f };
        me->UpdateGroundPositionZ(place.m_positionX, place.m_positionY, place.m_positionZ);
        return place;
    }

    void UpdateField(uint32 diff) override
    {
        if (_wave.Length <= 0.0f)
            return;

        _wave.Way += WaveSpeed * float(diff) / float(IN_MILLISECONDS);
        if (_wave.Way > _wave.Length)
        {
            _wave.Length = 0.0f;
            return;
        }

        for (Player* player : GetFighters(me->GetMap(), GetWavePlace(_wave.Way), WaveRadius, 8.0f))
            if (_wave.Hit.insert(player->GetGUID()).second)
                me->CastSpell(player, SPELL_SHADOW_SLASH_HIT, true);

        if (_wave.Way < _wave.NextWake)
            return;

        CastAt(GetWavePlace(_wave.NextWake), SPELL_WAKE_OF_SHADOW);
        _wave.NextWake += WakeStep;
    }

    void EndFight()
    {
        _aimed.Stop(me);
        _wave = Wave();
        _slashed = false;
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    AimedCast _aimed;
    Wave _wave;
    bool _slashed = false;
    bool _introDone = false;
};

// 100342 - Fissure: waits until somebody stands on it.
struct npc_arcway_fel_fissure : public NullCreatureAI
{
    npc_arcway_fel_fissure(Creature* creature) : NullCreatureAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_FISSURE_LOOK, true);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        SpareBot(victim, damage, type, 20);
    }

    void UpdateAI(uint32 diff) override
    {
        _time += diff;
        if (_erupted || _time < 3 * IN_MILLISECONDS)
            return;

        _time -= 250;
        if (GetFighters(me->GetMap(), me->GetPosition(), FissureRadius, 6.0f).empty())
            return;

        _erupted = true;
        me->RemoveAurasDueToSpell(SPELL_FISSURE_LOOK);
        DoCastSelf(SPELL_FISSURE_ERUPTION_LOOK, true);
        DoCastSelf(SPELL_FEL_ERUPTION, true);
        me->DespawnOrUnsummon(2s);
    }

private:
    uint32 _time = 0;
    bool _erupted = false;
};

// 100393 - Dread Felbat: throws bombs from above, comes down and bites.
struct npc_arcway_dread_felbat : public ScriptedAI
{
    npc_arcway_dread_felbat(Creature* creature) : ScriptedAI(creature) { }

    enum FelbatPoints
    {
        POINT_GROUND                = 1
    };

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        _phase = PHASE_IN_THE_AIR;
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        SpareBot(victim, damage, type, 8);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_GROUND && _phase == PHASE_COMING_DOWN)
            _time = LandTime;
    }

    void UpdateAI(uint32 diff) override
    {
        _time += diff;
        if (_phase == PHASE_ON_THE_GROUND)
        {
            if (!UpdateVictim())
                return;

            if (_time >= 5 * IN_MILLISECONDS)
            {
                _time = 0;
                DoCastVictim(SPELL_THIRST_FOR_BLOOD);
            }

            DoMeleeAttackIfReady();
            return;
        }

        if (_phase == PHASE_COMING_DOWN)
        {
            if (_time >= LandTime)
                Attack();
            return;
        }

        if (_time < IN_MILLISECONDS)
            return;

        _time -= IN_MILLISECONDS;
        if (++_bombs > 7)
        {
            ComeDown();
            return;
        }

        if (Player* target = PickFighter(me->GetMap(), me->GetPosition(), 100.0f, 40.0f))
        {
            Position const place = target->GetPosition();
            me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_BOMBARDMENT, true);
        }
    }

private:
    enum Phase : uint8
    {
        PHASE_IN_THE_AIR,
        PHASE_COMING_DOWN,
        PHASE_ON_THE_GROUND
    };

    void ComeDown()
    {
        _phase = PHASE_COMING_DOWN;
        _time = 0;
        Position place = me->GetPosition();
        me->UpdateGroundPositionZ(place.m_positionX, place.m_positionY, place.m_positionZ);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(POINT_GROUND, place, FORCED_MOVEMENT_RUN, 12.0f, false);
    }

    void Attack()
    {
        _phase = PHASE_ON_THE_GROUND;
        _time = 0;
        me->SetDisableGravity(false);
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetInCombatWithZone();
    }

    static uint32 constexpr LandTime = 4 * IN_MILLISECONDS;

    Phase _phase = PHASE_ON_THE_GROUND;
    uint32 _time = 0;
    uint32 _bombs = 0;
};
}

void AddSC_boss_general_xakal_dc()
{
    using namespace TheArcway;
    using namespace TheArcway::Xakal;

    RegisterArcwayCreatureAI(boss_general_xakal_dc);
    RegisterArcwayCreatureAI(npc_arcway_fel_fissure);
    RegisterArcwayCreatureAI(npc_arcway_dread_felbat);
}
