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

// Peroth'arn: first of the feltouched. He comes when the three portals are shut. At 60 % he drains the group until
// Illidan breaks it, then the shadows serve him: he hunts whoever his eyes find.
// The course comes from ArgusCore and Legends-of-Azeroth (GPL version 2 or later), written anew here. Differences on
// purpose: his eyes look for people only, and if just bots are there the hunt is short and ends well for them; whoever
// is found is marked, but not stunned; on normal he does not get stronger at the end.

#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "well_of_eternity.h"
#include <array>
#include <cmath>

namespace WellOfEternity
{
namespace
{
enum Texts : uint8
{
    SAY_AGGRO                   = 0,
    SAY_DEATH                   = 1,
    SAY_ENOUGH                  = 2,
    SAY_I_SEE_YOU               = 6,
    SAY_YOU_HIDE_WELL           = 7,
    SAY_HUNT                    = 8,
    SAY_WHO_SHUT_THE_PORTALS    = 9,
    SAY_YOUR_ESSENCE            = 10,
    SAY_SHADOWS_SERVE           = 11
};

enum IllidanTexts : uint8
{
    SAY_ILLIDAN_NOTHING_STOPS   = 1
};

enum Events : uint32
{
    EVENT_CORRUPTING_TOUCH      = 1,
    EVENT_FEL_FLAMES,
    EVENT_FEL_DECAY,
    EVENT_DRAIN_ESSENCE,
    EVENT_FRENZY
};

// ----- numbers to calibrate: normal, heroic and Mythic -----
constexpr uint32 HUNT_HEALTH                            = 60;
constexpr uint32 FRENZY_HEALTH                          = 20;
constexpr std::array<Milliseconds, 2> FLAMES_NEXT       = { 26s, 22s };
constexpr std::array<Milliseconds, 2> DECAY_NEXT        = { 26s, 22s };
constexpr std::array<Milliseconds, 2> TOUCH_NEXT        = { 16s, 13s };
constexpr std::array<uint32, 2> FLAMES_SECONDS          = { 10, 15 };
constexpr std::array<Milliseconds, 2> HUNT_TIME         = { 20s, 26s };
constexpr std::array<uint32, 2> EYE_COUNT               = { 4, 6 };
constexpr Milliseconds HUNT_TIME_BOTS                   = 10s;

constexpr Milliseconds FLAMES_MARK                      = 3s;       // from the mark to the flames
constexpr float FLAMES_RADIUS                           = 5.0f;
constexpr Milliseconds DRAIN_TIME                       = 4s;
constexpr Milliseconds ENFEEBLED_TIME                   = 15s;      // if nobody was found
constexpr Milliseconds EASY_PREY_TIME                   = 10s;
constexpr Milliseconds HUNT_STEP                        = 500ms;
constexpr float EYE_SIGHT                               = 3.0f;
constexpr float EYE_SPEED                               = 4.5f;
constexpr float HUNT_RADIUS                             = 32.0f;    // the eyes float in this circle

// Those who fight, and those who may be hunted
constexpr float ARENA_RANGE                             = 100.0f;
}

// 55085 - Peroth'arn
struct boss_perotharn : public WoeBossAI
{
    boss_perotharn(Creature* creature) : WoeBossAI(creature, DATA_PEROTHARN, SAY_DEATH) { }

    void Reset() override
    {
        WoeBossAI::Reset();
        ClearAuras();
        _ground.Clear();
        _hunting = false;
    }

    // He looks for those who have shut his portals
    [[nodiscard]] bool CanCome() const override
    {
        return (instance->GetData(DATA_STEPS) & STEP_ALL_CRYSTALS) == STEP_ALL_CRYSTALS;
    }

    void Show() override
    {
        show.Schedule(1s, [this](TaskContext /*context*/)
        {
            Talk(SAY_WHO_SHUT_THE_PORTALS);
        });

        // Bots do not listen, and with a keystone nobody has the time
        bool const brief = IsGroupOfBots(me->GetMap()) || IsKeystoneRunning(me->GetMap());
        if (!brief)
            SayLater(show, instance, 6s, DATA_ILLIDAN, SAY_ILLIDAN_NOTHING_STOPS);
        show.Schedule(brief ? 4s : 10s, [this](TaskContext /*context*/)
        {
            GetReady(60.0f);
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        ScheduleAttacks();
        ScheduleHealthCheckEvent(HUNT_HEALTH, [this]
        {
            events.ScheduleEvent(EVENT_DRAIN_ESSENCE, 1ms);
        });
        if (IsHeroic())
            ScheduleHealthCheckEvent(FRENZY_HEALTH, [this]
            {
                events.ScheduleEvent(EVENT_FRENZY, 1ms);
            });
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            _ground.Hurt(me, SPELL_FEL_FLAMES_GROUND, FLAMES_RADIUS);
            if (me->IsEngaged())
                context.Repeat();
        });
    }

    // What still burns on him must not kill him while nobody can see him
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        if (_hunting)
            damage = 0;
        else
            WoeBossAI::DamageTaken(attacker, damage, type, school);
    }

    void JustDied(Unit* killer) override
    {
        ClearAuras();
        WoeBossAI::JustDied(killer);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        std::size_t const mode = IsHeroic() ? 1 : 0;
        switch (eventId)
        {
            case EVENT_CORRUPTING_TOUCH:
                CastAt(me->GetVictim(), SPELL_CORRUPTING_TOUCH);
                events.Repeat(TOUCH_NEXT[mode]);
                break;
            case EVENT_FEL_FLAMES:
                CallFlames();
                events.Repeat(FLAMES_NEXT[mode]);
                break;
            case EVENT_FEL_DECAY:
                CastAt(SelectNonTank(100.0f), SPELL_FEL_DECAY);
                events.Repeat(DECAY_NEXT[mode]);
                break;
            case EVENT_DRAIN_ESSENCE:
                BeginDrain();
                break;
            case EVENT_FRENZY:
                Talk(SAY_ENOUGH);
                DoCastSelf(SPELL_ENDLESS_FRENZY, true);
                break;
            default:
                break;
        }
    }

private:
    void ScheduleAttacks()
    {
        events.ScheduleEvent(EVENT_CORRUPTING_TOUCH, 5s);
        events.ScheduleEvent(EVENT_FEL_FLAMES, 11s);
        events.ScheduleEvent(EVENT_FEL_DECAY, 16s);
    }

    void CancelAttacks()
    {
        events.CancelEvent(EVENT_CORRUPTING_TOUCH);
        events.CancelEvent(EVENT_FEL_FLAMES);
        events.CancelEvent(EVENT_FEL_DECAY);
    }

    void ClearAuras()
    {
        for (uint32 spell : { SPELL_FEL_DECAY, SPELL_DRAIN_ESSENCE, SPELL_EASY_PREY, SPELL_SHADOWCLOAK })
            RemoveAuraFromPlayers(me, spell);
        for (uint32 spell : { SPELL_CAMOUFLAGE, SPELL_ENFEEBLED, SPELL_ENDLESS_FRENZY })
            RemoveDifficultyAura(me, spell);
    }

    // ----- Fel Flames: they come out of the ground where somebody has stood -----
    void CallFlames()
    {
        Player const* target = SelectRandomPlayer(me, ARENA_RANGE);
        if (!target)
            return;

        Position const place = target->GetPosition();
        if (Creature* mark = CallDummy(me, place, FLAMES_MARK))
            mark->CastSpell(mark, SPELL_GROUND_MARK, true);
        DoCastSelf(SPELL_FEL_FLAMES_CAST);
        scheduler.Schedule(FLAMES_MARK, [this, place](TaskContext /*context*/)
        {
            HitPlayers(me, SPELL_FEL_FLAMES_ERUPT, [&place](Player const* player)
            {
                return IsOnSpot(*player, place, FLAMES_RADIUS);
            });

            // It may have killed the last one, and then nothing is left behind for the next try
            if (!me->IsEngaged())
                return;

            uint32 const seconds = FLAMES_SECONDS[IsHeroic() ? 1 : 0];
            _ground.Add(place, seconds);
            if (Creature* flames = me->SummonCreature(NPC_FEL_FLAMES, place, TEMPSUMMON_TIMED_DESPAWN,
                seconds * IN_MILLISECONDS))
                flames->CastSpell(flames, SPELL_FEL_FLAMES_LOOK, true);
        });
    }

    // ----- the hunt -----
    void BeginDrain()
    {
        CancelAttacks();
        Talk(SAY_YOUR_ESSENCE);
        me->CastStop();

        // He strikes nobody meanwhile: neither the tank nor the healers can do anything
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->StopMoving();
        me->GetMotionMaster()->Clear();
        DoCastSelf(SPELL_DRAIN_ESSENCE, true);
        scheduler.Schedule(1500ms, [this](TaskContext /*context*/)
        {
            Order(instance, DATA_ILLIDAN, ACTION_COUNTER);
        });

        // With Illidan or without him
        scheduler.Schedule(DRAIN_TIME, [this](TaskContext /*context*/)
        {
            RemoveAuraFromPlayers(me, SPELL_DRAIN_ESSENCE);
            BeginHunt();
        });
    }

    // Nobody can see or touch him; the fight goes on, so everybody stays in combat
    void BeginHunt()
    {
        _hunting = true;
        Talk(SAY_SHADOWS_SERVE);
        DoCastSelf(SPELL_CAMOUFLAGE, true);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        Order(instance, DATA_ILLIDAN, ACTION_HUNT);

        std::size_t const mode = IsHeroic() ? 1 : 0;
        bool const bots = IsGroupOfBots(me->GetMap());
        for (uint32 i = 0; i < EYE_COUNT[mode]; ++i)
        {
            float const angle = float(i) * 2.0f * float(M_PI) / float(EYE_COUNT[mode]);
            me->SummonCreature(NPC_EYE_OF_PEROTHARN, GetGroundPoint(me, courtyardPos, angle, HUNT_RADIUS * 0.6f),
                TEMPSUMMON_TIMED_DESPAWN, 40 * IN_MILLISECONDS);
        }

        if (!bots)
            scheduler.Schedule(5s, [this](TaskContext context)
            {
                if (!_hunting)
                    return;

                Talk(SAY_HUNT);
                context.Repeat(9s);
            });

        // They have a moment to look where the eyes are
        scheduler.Schedule(3s, [this](TaskContext context)
        {
            if (!_hunting)
                return;

            if (Player* found = LookForSomebody())
                EndHunt(found);
            else
                context.Repeat(HUNT_STEP);
        });
        scheduler.Schedule(bots ? HUNT_TIME_BOTS : HUNT_TIME[mode], [this](TaskContext /*context*/)
        {
            if (_hunting)
                EndHunt(nullptr);
        });
    }

    Player* LookForSomebody() const
    {
        for (ObjectGuid const& guid : summons)
        {
            Creature const* eye = ObjectAccessor::GetCreature(*me, guid);
            if (!eye || eye->GetEntry() != NPC_EYE_OF_PEROTHARN)
                continue;

            std::vector<Player*> const seen = GetPlayers(eye, EYE_SIGHT + 5.0f, [eye](Player const* player)
            {
                return !IsBotPlayer(player) && IsOnSpot(*player, *eye, EYE_SIGHT);
            });
            if (!seen.empty())
                return seen.front();
        }
        return nullptr;
    }

    void EndHunt(Player* found)
    {
        _hunting = false;
        summons.DespawnEntry(NPC_EYE_OF_PEROTHARN);
        RemoveDifficultyAura(me, SPELL_CAMOUFLAGE);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        Order(instance, DATA_ILLIDAN, ACTION_HUNT_ENDS);
        ScheduleAttacks();
        if (found)
        {
            Talk(SAY_I_SEE_YOU);
            me->NearTeleportTo(found->GetPositionX(), found->GetPositionY(), found->GetPositionZ(),
                me->GetOrientation());
            GiveAura(me, found, SPELL_EASY_PREY, EASY_PREY_TIME);
            DoCastSelf(SPELL_ENDLESS_FRENZY, true);
            Attack(found);
            return;
        }

        // He has worn himself out: he stands there and can be struck
        Talk(SAY_YOU_HIDE_WELL);
        GiveAura(me, me, SPELL_ENFEEBLED, ENFEEBLED_TIME);
        events.DelayEvents(ENFEEBLED_TIME);
        scheduler.Schedule(ENFEEBLED_TIME, [this](TaskContext /*context*/)
        {
            RemoveDifficultyAura(me, SPELL_ENFEEBLED);
            Attack(SelectNearestPlayer(me, ARENA_RANGE));
        });
    }

    // Whom he strikes then is a matter of threat again
    void Attack(Player* target)
    {
        me->SetReactState(REACT_AGGRESSIVE);
        if (target)
            AttackStart(target);
    }

    HarmfulGround _ground;
    bool _hunting = false;
};

// 55868 - Eye of Peroth'arn: floats through the courtyard, the boss sees what it sees
struct npc_woe_eye_of_perotharn : public WoeHazardAI
{
    explicit npc_woe_eye_of_perotharn(Creature* creature) : WoeHazardAI(creature) { }

    void InitializeAI() override
    {
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        scheduler.Schedule(500ms, [this](TaskContext context)
        {
            Position const goal = GetGroundPoint(me, courtyardPos, frand(0.0f, 2.0f * float(M_PI)),
                HUNT_RADIUS * std::sqrt(frand(0.0f, 1.0f)));
            float const distance = me->GetExactDist(goal);
            me->GetMotionMaster()->MovePoint(1, goal, FORCED_MOVEMENT_RUN, EYE_SPEED, false);
            context.Repeat(Milliseconds(uint32(distance / EYE_SPEED * float(IN_MILLISECONDS)) + 500));
        });
    }
};
}

void AddSC_boss_perotharn()
{
    using namespace WellOfEternity;
    RegisterWellOfEternityCreatureAI(boss_perotharn);
    RegisterWellOfEternityCreatureAI(npc_woe_eye_of_perotharn);
}
