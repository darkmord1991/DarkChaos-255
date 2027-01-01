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

// End Time: Echo of Sylvanas
// Course and times: ArgusCore and MiauCore (GPL version 2 or later), written anew here.
// Differences on purpose: the strength of the Sacrifice is counted from the ghouls that still live when the first one
// reaches her. So a group that kills most of them survives it, even if nobody runs through the gap.

#include "Containers.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"
#include "end_time.h"
#include <algorithm>

namespace EndTime
{
namespace
{
enum Texts : uint8
{
    SAY_AGGRO                   = 0,
    SAY_SLAY                    = 1,
    SAY_CALLING                 = 2,
    SAY_DEATH                   = 3
};

enum Events : uint32
{
    EVENT_UNHOLY_SHOT           = 1,
    EVENT_SHRIEK,
    EVENT_BLACK_ARROW,
    EVENT_BLIGHTED_ARROWS,
    EVENT_CALLING
};

// ----- numbers to calibrate: normal, heroic and Mythic -----
constexpr std::array<std::size_t, 2> ARROW_FIELDS       = { 3, 4 };
constexpr Milliseconds CALLING_FIRST                    = 40s;
constexpr Milliseconds CALLING_NEXT                     = 45s;      // after the last one is over
constexpr float BLACK_ARROW_SPEED                       = 40.0f;
constexpr float BLACK_ARROW_RADIUS                      = 8.0f;
constexpr float ARROWS_RADIUS                           = 3.0f;
constexpr Milliseconds ARROWS_WARNING                   = 2500ms;
constexpr Milliseconds ARROWS_STAY                      = 7s;

// The ring of ghouls
constexpr std::size_t GHOULS                            = 8;
constexpr float GHOUL_RING                              = 26.0f;
constexpr float GHOUL_SPEED                             = 1.05f;    // yards in a second: 22 seconds to her
constexpr float GHOUL_ARRIVES                           = 3.5f;
constexpr uint32 GHOUL_CHECKS_AT_MOST                   = 60;       // two in a second
constexpr float WALL_WIDTH                              = 1.3f;
constexpr float SACRIFICE_RADIUS                        = 11.0f;
constexpr uint32 SACRIFICE_AT_MOST                      = 5;        // more living ghouls do not make it worse
constexpr float PULL_RANGE                              = 70.0f;
constexpr float PULLED_TO                               = 5.0f;
}

// 54123 - Echo of Sylvanas
struct boss_echo_of_sylvanas : public EtBossAI
{
    explicit boss_echo_of_sylvanas(Creature* creature) :
        EtBossAI(creature, DATA_FIRST_PAIR, BOSS_ECHO_OF_SYLVANAS, 90.0f) { }

    void Reset() override
    {
        EtBossAI::Reset();
        SetCalling(false);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        ScheduleShots();
        events.ScheduleEvent(EVENT_CALLING, CALLING_FIRST);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_DEATH);
        SetCalling(false);
        EtBossAI::JustDied(killer);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        if (_calling)
            damage = 0;
        EtBossAI::DamageTaken(attacker, damage, type, school);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() != NPC_RISEN_GHOUL)
            return;

        // The wall that began at him falls
        summon->DespawnOrUnsummon(3s);
        for (ObjectGuid const& guid : _ghoulGUIDs)
            if (Creature* ghoul = ObjectAccessor::GetCreature(*me, guid))
                ghoul->RemoveAurasDueToSpell(GetDifficultySpell(me, SPELL_WRACKING_PAIN), summon->GetGUID());
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        EtBossAI::OnSpellCast(spellInfo);
        if (IsSpell(me, spellInfo, SPELL_BLACK_ARROW))
            LooseBlackArrow();
        else if (IsSpell(me, spellInfo, SPELL_BLIGHTED_ARROWS))
            LetArrowsRain();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_UNHOLY_SHOT:
                CastAt(SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true), SPELL_UNHOLY_SHOT);
                events.Repeat(12s, 16s);
                break;
            case EVENT_SHRIEK:
                CastAt(SelectNonTank(100.0f), SPELL_SHRIEK_OF_THE_HIGHBORNE);
                events.Repeat(20s, 25s);
                break;
            case EVENT_BLACK_ARROW:
                if (Unit* target = SelectNonTank(60.0f))
                {
                    _arrowTarget = target->GetGUID();
                    DoCast(target, SPELL_BLACK_ARROW);
                }
                events.Repeat(18s, 22s);
                break;
            case EVENT_BLIGHTED_ARROWS:
                DoCastSelf(SPELL_BLIGHTED_ARROWS);
                events.Repeat(25s, 30s);
                break;
            case EVENT_CALLING:
                BeginCalling();
                break;
            default:
                break;
        }
    }

private:
    void ScheduleShots()
    {
        events.ScheduleEvent(EVENT_UNHOLY_SHOT, 4s, 6s);
        events.ScheduleEvent(EVENT_SHRIEK, 9s, 12s);
        events.ScheduleEvent(EVENT_BLACK_ARROW, 14s, 17s);
        events.ScheduleEvent(EVENT_BLIGHTED_ARROWS, 20s, 23s);
    }

    // It bursts where its target stands by then: whoever is close to him is hit as well
    void LooseBlackArrow()
    {
        Unit const* target = ObjectAccessor::GetUnit(*me, _arrowTarget);
        if (!target)
            return;

        Milliseconds const flight(uint32(me->GetExactDist(target) / BLACK_ARROW_SPEED * float(IN_MILLISECONDS)));
        scheduler.Schedule(flight, [this](TaskContext /*context*/)
        {
            Unit const* hit = ObjectAccessor::GetUnit(*me, _arrowTarget);
            if (!hit || _calling)
                return;

            Position const place = hit->GetPosition();
            HitPlayers(me, SPELL_BLACK_ARROW_DAMAGE, [&place](Player const* player)
            {
                return IsOnSpot(*player, place, BLACK_ARROW_RADIUS);
            });
        });
    }

    void LetArrowsRain()
    {
        std::vector<Player*> targets = GetPlayers(me, 60.0f);
        Acore::Containers::RandomResize(targets, ARROW_FIELDS[IsHeroic() ? 1 : 0]);
        std::vector<Position> fields;
        for (Player const* target : targets)
        {
            fields.push_back(target->GetPosition());
            CallMark(me, fields.back(), ARROWS_RADIUS, ARROWS_WARNING);
        }

        scheduler.Schedule(ARROWS_WARNING, [this, fields](TaskContext context)
        {
            if (_calling)
                return;

            uint32 const second = context.GetRepeatCounter();
            if (!second)
                for (Position const& field : fields)
                    if (Creature* arrows = me->SummonCreature(NPC_BLIGHTED_ARROWS, field, TEMPSUMMON_TIMED_DESPAWN,
                        uint32(ARROWS_STAY.count())))
                        arrows->CastSpell(arrows, SPELL_BLIGHTED_ARROWS_GROUND, true);

            bool const last = second >= uint32(ARROWS_STAY.count()) / IN_MILLISECONDS;
            if (last)
                for (Position const& field : fields)
                    me->CastSpell(field.GetPositionX(), field.GetPositionY(), field.GetPositionZ(),
                        SPELL_ARROWS_BURST_LOOK, true);
            HitPlayers(me, last ? SPELL_BLIGHTED_ARROWS_BURST : SPELL_BLIGHTED_ARROWS_DAMAGE,
                [&fields](Player const* player)
            {
                return std::any_of(fields.begin(), fields.end(), [player](Position const& field)
                {
                    return IsOnSpot(*player, field, ARROWS_RADIUS);
                });
            }, last ? BOT_SHARE : BOT_GROUND_SHARE);
            if (!last)
                context.Repeat(1s);
        });
    }

    // ----- the Calling of the Highborne -----
    // As long as it lasts she stands there, does nothing and cannot be hurt
    void SetCalling(bool calling)
    {
        _calling = calling;
        SetAutoAttackAllowed(!calling);
        me->SetControlled(calling, UNIT_STATE_ROOT);
        if (calling)
            me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        else
        {
            me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
            RemoveDifficultyAura(me, SPELL_CALLING);
            RemoveDifficultyAura(me, SPELL_CALLING_SHADOWS);
        }
    }

    void BeginCalling()
    {
        events.Reset();
        me->InterruptNonMeleeSpells(false);
        summons.DespawnEntry(NPC_BLIGHTED_ARROWS);
        DoCastSelf(SPELL_SHADOW_TELEPORT, true);
        me->NearTeleportTo(sylvanasPos.GetPositionX(), sylvanasPos.GetPositionY(), sylvanasPos.GetPositionZ(),
            sylvanasPos.GetOrientation());
        SetCalling(true);
        Talk(SAY_CALLING);
        GiveAura(me, me, SPELL_CALLING, 0ms);
        GiveAura(me, me, SPELL_CALLING_SHADOWS, 0ms);

        scheduler.Schedule(500ms, [this](TaskContext /*context*/)
        {
            PullEverybody();
        });
        scheduler.Schedule(1500ms, [this](TaskContext /*context*/)
        {
            CallGhouls();
        });
        scheduler.Schedule(2500ms, [this](TaskContext context)
        {
            if (_calling && !CheckGhouls(context.GetRepeatCounter()))
                context.Repeat(500ms);
        });
    }

    void PullEverybody()
    {
        DoCastSelf(SPELL_DEATH_GRIP, true);
        for (Player* player : GetPlayers(me, PULL_RANGE))
        {
            float const distance = player->GetExactDist2d(me);
            if (distance < PULLED_TO + 4.0f)
                continue;

            Position const to = GetGroundPoint(me, *me, me->GetAngle(player), PULLED_TO);
            player->GetMotionMaster()->MoveJump(to, std::max(distance / 0.7f, 12.0f), 8.0f);
        }
    }

    void CallGhouls()
    {
        for (std::size_t i = 0; i < GHOULS; ++i)
        {
            _ghoulGUIDs[i].Clear();
            float const angle = 2.0f * float(M_PI) / float(GHOULS) * float(i);
            Position place = GetGroundPoint(me, sylvanasPos, angle, GHOUL_RING);
            place.SetOrientation(Position::NormalizeOrientation(angle + float(M_PI)));
            Creature* ghoul = me->SummonCreature(NPC_RISEN_GHOUL, place, TEMPSUMMON_MANUAL_DESPAWN);
            if (!ghoul)
                continue;

            _ghoulGUIDs[i] = ghoul->GetGUID();
            ghoul->CastSpell(ghoul, SPELL_GHOUL_GLOW, true);
            ghoul->GetMotionMaster()->MovePoint(1, sylvanasPos, FORCED_MOVEMENT_WALK, GHOUL_SPEED);
        }

        for (std::size_t i = 0; i < GHOULS; ++i)
        {
            Creature* ghoul = GetGhoul(i);
            Creature* next = GetGhoul((i + 1) % GHOULS);
            if (ghoul && next)
                ghoul->CastSpell(next, SPELL_WRACKING_PAIN, true);
        }

        // Bots attack only what is in combat with their group, and these do not come into combat by themselves
        for (std::size_t i = 0; i < GHOULS; ++i)
            if (Creature* ghoul = GetGhoul(i))
                DoZoneInCombat(ghoul);
    }

    [[nodiscard]] Creature* GetGhoul(std::size_t index) const
    {
        Creature* ghoul = ObjectAccessor::GetCreature(*me, _ghoulGUIDs[index]);
        return ghoul && ghoul->IsAlive() ? ghoul : nullptr;
    }

    // Twice a second. true: it is over.
    bool CheckGhouls(uint32 checks)
    {
        uint32 living = 0;
        bool arrived = checks >= GHOUL_CHECKS_AT_MOST;
        std::vector<std::pair<Position, Position>> walls;
        for (std::size_t i = 0; i < GHOULS; ++i)
        {
            Creature const* ghoul = GetGhoul(i);
            if (!ghoul)
                continue;

            ++living;
            arrived = arrived || ghoul->GetExactDist2d(me) < GHOUL_ARRIVES;
            if (Creature const* next = GetGhoul((i + 1) % GHOULS))
                walls.emplace_back(ghoul->GetPosition(), next->GetPosition());
        }

        if (living && !arrived)
        {
            HitPlayers(me, SPELL_WRACKING_PAIN_DAMAGE, [&walls](Player const* player)
            {
                return std::any_of(walls.begin(), walls.end(), [player](std::pair<Position, Position> const& wall)
                {
                    return GetDistanceToLine(*player, wall.first, wall.second) < WALL_WIDTH;
                });
            }, BOT_GROUND_SHARE);
            return false;
        }

        if (living)
        {
            DoCastSelf(SPELL_SACRIFICE, true);
            HitPlayers(me, SPELL_SACRIFICE_DAMAGE, [this](Player const* player)
            {
                return IsOnSpot(*player, *me, SACRIFICE_RADIUS);
            }, BOT_SHARE, float(std::min(living, SACRIFICE_AT_MOST)));
        }

        summons.DespawnEntry(NPC_RISEN_GHOUL);
        SetCalling(false);
        ResumeChase();
        ScheduleShots();
        events.ScheduleEvent(EVENT_CALLING, CALLING_NEXT);
        return true;
    }

    std::array<ObjectGuid, GHOULS> _ghoulGUIDs;
    ObjectGuid _arrowTarget;
    bool _calling = false;
};

// 54191 - Risen Ghoul: it only walks to Sylvanas. It can be killed, and it does not fight back.
struct npc_et_risen_ghoul : public NullCreatureAI
{
    explicit npc_et_risen_ghoul(Creature* creature) : NullCreatureAI(creature)
    {
        creature->SetReactState(REACT_PASSIVE);
        // Pulled to a tank who stands beside her, he would have arrived
        creature->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_GRIP, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
};
}

void AddSC_boss_echo_of_sylvanas()
{
    using namespace EndTime;
    RegisterEndTimeCreatureAI(boss_echo_of_sylvanas);
    RegisterEndTimeCreatureAI(npc_et_risen_ghoul);
}
