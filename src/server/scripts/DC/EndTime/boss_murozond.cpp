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

// End Time: Murozond and the Hourglass of Time
// Course and times: ArgusCore, MiauCore and Legends-of-Azeroth (GPL version 2 or later), written anew here.
// Differences on purpose: the hourglass needs no spell and no power bar, this script turns time back itself. If no
// person lives any more, or none is there, it turns by itself when the bots need it.

#include "Containers.h"
#include "GameObjectAI.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "TemporarySummon.h"
#include "end_time.h"
#include <algorithm>
#include <map>

namespace EndTime
{
namespace
{
enum Texts : uint8
{
    SAY_INTRO_1                 = 0,    // half of his guards are dead
    SAY_INTRO_2                 = 1,    // all of them
    SAY_AGGRO                   = 2,
    SAY_REWIND                  = 3,    // 3 - 7, one for each turn of the hourglass
    SAY_DEATH                   = 8,
    SAY_SLAY                    = 9
};

enum Events : uint32
{
    EVENT_TEMPORAL_BLAST        = 1,
    EVENT_INFINITE_BREATH,
    EVENT_TAIL_SWEEP,
    EVENT_DISTORTION_BOMB
};

constexpr uint32 HOURGLASS_TURNS = 5;

// ----- numbers to calibrate -----
// The bombs, by how often time has been turned back
constexpr std::array<Milliseconds, HOURGLASS_TURNS + 1> BOMB_NEXT = { 6s, 5s, 4s, 3s, 2500ms, 2s };
constexpr float BOMB_SPEED                              = 12.0f;
constexpr float FIELD_RADIUS                            = 7.0f;
constexpr std::size_t FIELDS_AT_MOST                    = 14;
constexpr Milliseconds FIELD_STAYS_FOR_BOTS             = 20s;
constexpr float BREATH_ARC                              = 1.05f;
constexpr float BREATH_RANGE                            = 40.0f;
constexpr float SWEEP_ARC                               = 1.75f;
constexpr float SWEEP_RANGE                             = 27.0f;    // his combat reach alone is 20
constexpr Milliseconds BLESSING_LASTS                   = 30s;
constexpr Milliseconds HE_STANDS_STILL                  = 4s;       // after time was turned back
constexpr float ARENA                                   = 120.0f;

// The hourglass for bots
constexpr uint32 REST_OF_THE_HOURGLASS                  = 15;       // seconds between two turns
constexpr float BOTS_NEED_HELP                          = 40.0f;    // per cent of health, on average
constexpr std::size_t BOTS_LOSE_GROUND                  = 8;        // fields

constexpr uint32 GUARDS_FOR_INTRO                       = 4;
}

// 54432 - Murozond: he circles above the shrine until his guards are dead
struct boss_murozond : public EtBossAI
{
    explicit boss_murozond(Creature* creature) : EtBossAI(creature, DATA_MUROZOND, BOSS_MUROZOND, 100.0f) { }

    void InitializeAI() override
    {
        me->SetHomePosition(murozondPos);
        EtBossAI::InitializeAI();
        if (HasBeenSeen())
            return;

        SetUntouchable(true);
        me->SetDisableGravity(true);
        me->setActive(true);
        show.Schedule(1s, [this](TaskContext context)
        {
            if (LookAtGuards())
                context.Repeat();
        });
    }

    void Reset() override
    {
        EtBossAI::Reset();
        _turns = 0;
        _sinceTurn = 0;
        _turnNow = false;
        _breathing = false;
        _startPlaces.clear();
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        OrderNozdormu(ACTION_FIGHT_BEGINS);
        ScheduleFight();
        scheduler.Schedule(1500ms, [this](TaskContext /*context*/)
        {
            RememberPlaces();
        });
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        TakeSands();
        EtBossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_DEATH);
        DoCastSelf(SPELL_FADING, true);
        TakeSands();
        OrderNozdormu(ACTION_FAREWELL);
        EtBossAI::JustDied(killer);
    }

    // Somebody has clicked at the hourglass
    void DoAction(int32 action) override
    {
        if (action == ACTION_REWIND && me->IsAlive() && instance->GetBossState(DATA_MUROZOND) == IN_PROGRESS &&
            _turns < HOURGLASS_TURNS && _sinceTurn >= 5)
            _turnNow = true;
    }

    void UpdateAI(uint32 diff) override
    {
        // Not from within one of his own timers: turning time back ends all of them
        if (_turnNow)
        {
            _turnNow = false;
            if (me->IsEngaged())
                TurnTimeBack();
        }

        EtBossAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_TEMPORAL_BLAST:
                DoCastSelf(SPELL_TEMPORAL_BLAST);
                events.Repeat(14s);
                break;
            case EVENT_INFINITE_BREATH:
                Breathe();
                events.Repeat(24s);
                break;
            case EVENT_TAIL_SWEEP:
                events.Repeat(SweepTail() ? 13s : 2s);
                break;
            case EVENT_DISTORTION_BOMB:
                ThrowBomb();
                events.Repeat(BOMB_NEXT[_turns]);
                break;
            default:
                break;
        }
    }

private:
    // Once a second as long as he flies. false: he has come down.
    bool LookAtGuards()
    {
        uint32 const left = instance->GetData(DATA_GUARDS_LEFT);
        if (left > GUARDS_FOR_INTRO)
            return true;

        if (left && !_introDone)
        {
            _introDone = true;
            Talk(SAY_INTRO_1);
        }

        if (left || !SelectNearestPlayer(me, ARENA))
            return true;

        Talk(SAY_INTRO_2);
        me->GetMotionMaster()->MovePoint(1, murozondPos, FORCED_MOVEMENT_NONE, 9.0f, false);
        show.Schedule(3500ms, [this](TaskContext /*context*/)
        {
            me->SetDisableGravity(false);
            me->NearTeleportTo(murozondPos.GetPositionX(), murozondPos.GetPositionY(), murozondPos.GetPositionZ(),
                murozondPos.GetOrientation());
        });
        show.Schedule(6s, [this](TaskContext /*context*/)
        {
            GetReady(40.0f);
        });
        return false;
    }

    void OrderNozdormu(int32 action) const
    {
        if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_NOZDORMU)))
            if (nozdormu->IsAIEnabled)
                nozdormu->AI()->DoAction(action);
    }

    void ScheduleFight()
    {
        events.ScheduleEvent(EVENT_DISTORTION_BOMB, 4s);
        events.ScheduleEvent(EVENT_TEMPORAL_BLAST, 6s);
        events.ScheduleEvent(EVENT_INFINITE_BREATH, 10s);
        events.ScheduleEvent(EVENT_TAIL_SWEEP, 12s);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            ++_sinceTurn;
            BurnInFields();
            if (DoBotsNeedTheHourglass())
                _turnNow = true;
            context.Repeat();
        });
    }

    // ----- his breath and his tail -----
    void Breathe()
    {
        Unit const* victim = me->GetVictim();
        float const angle = victim ? me->GetAngle(victim) : me->GetOrientation();
        _breathing = true;
        events.DelayEvents(5s);
        HoldFacing(angle);
        DoCastSelf(SPELL_INFINITE_BREATH);
        scheduler.Schedule(1800ms, [this, angle](TaskContext context)
        {
            if (context.GetRepeatCounter() < 3)
            {
                HitPlayers(me, SPELL_INFINITE_BREATH_DAMAGE, [this, angle](Player const* player)
                {
                    return IsInCone(*player, *me, angle, BREATH_ARC, BREATH_RANGE);
                });
                context.Repeat(1s);
                return;
            }

            _breathing = false;
            ReleaseFacing();
        });
    }

    // false: nobody stands behind him
    bool SweepTail()
    {
        if (_breathing)
            return false;

        float const behind = Position::NormalizeOrientation(me->GetOrientation() + float(M_PI));
        return HitPlayers(me, SPELL_TAIL_SWEEP, [this, behind](Player const* player)
        {
            return !IsOnSpot(*player, *me, 2.0f) && IsInCone(*player, *me, behind, SWEEP_ARC, SWEEP_RANGE);
        }) != 0;
    }

    // ----- the fields of broken time -----
    void ThrowBomb()
    {
        Player const* target = SelectRandomPlayer(me, ARENA);
        if (!target)
            return;

        Position const place = target->GetPosition();
        Milliseconds const flight(uint32(me->GetExactDist(place) / BOMB_SPEED * float(IN_MILLISECONDS)) + 300);
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_DISTORTION_BOMB, true);
        CallMark(me, place, FIELD_RADIUS, flight + 500ms);
        scheduler.Schedule(flight, [this, place](TaskContext /*context*/)
        {
            // Bots do not leave them, so for them the ground gets free again
            bool const bots = IsGroupOfBots(me->GetMap());
            Creature* field = me->SummonCreature(NPC_DISTORTION_FIELD, place,
                bots ? TEMPSUMMON_TIMED_DESPAWN : TEMPSUMMON_MANUAL_DESPAWN,
                bots ? uint32(FIELD_STAYS_FOR_BOTS.count()) : 0);
            if (!field)
                return;

            field->CastSpell(field, SPELL_DISTORTION_FIELD, true);
            std::vector<Creature*> const fields = GetFields();
            if (fields.size() > FIELDS_AT_MOST)
                fields.front()->DespawnOrUnsummon();
        });
    }

    // The oldest one first
    [[nodiscard]] std::vector<Creature*> GetFields() const
    {
        std::vector<Creature*> fields;
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == NPC_DISTORTION_FIELD)
                if (Creature* field = ObjectAccessor::GetCreature(*me, guid))
                    fields.push_back(field);
        return fields;
    }

    void BurnInFields()
    {
        std::vector<Creature*> const fields = GetFields();
        if (fields.empty())
            return;

        HitPlayers(me, SPELL_DISTORTION_DAMAGE, [&fields](Player const* player)
        {
            return std::any_of(fields.begin(), fields.end(), [player](Creature const* field)
            {
                return IsOnSpot(*player, *field, FIELD_RADIUS);
            });
        }, BOT_GROUND_SHARE);
    }

    // ----- the hourglass -----
    void RememberPlaces()
    {
        for (Player* player : GetPlayers(me, ARENA))
        {
            _startPlaces[player->GetGUID()] = player->GetPosition();
            player->CastSpell(player, SPELL_TEMPORAL_SNAPSHOT, true);
            ShowSands(player);
        }
    }

    // How often it can still be turned
    void ShowSands(Player* player) const
    {
        uint32 const left = HOURGLASS_TURNS - _turns;
        if (!left)
        {
            RemoveDifficultyAura(player, SPELL_SANDS_OF_THE_HOURGLASS);
            return;
        }

        GiveAura(player, player, SPELL_SANDS_OF_THE_HOURGLASS, 0ms);
        if (Aura* aura = player->GetAura(GetDifficultySpell(player, SPELL_SANDS_OF_THE_HOURGLASS)))
            aura->SetStackAmount(uint8(left));
    }

    void TakeSands()
    {
        RemoveAuraFromPlayers(me, SPELL_SANDS_OF_THE_HOURGLASS);
        RemoveAuraFromPlayers(me, SPELL_TEMPORAL_BLAST);
    }

    // Only if no person lives: they decide for themselves
    [[nodiscard]] bool DoBotsNeedTheHourglass() const
    {
        if (_turns >= HOURGLASS_TURNS || _sinceTurn < REST_OF_THE_HOURGLASS)
            return false;

        uint32 dead = 0;
        uint32 living = 0;
        uint32 people = 0;
        float health = 0.0f;
        me->GetMap()->DoForAllPlayers([&](Player* player)
        {
            if (player->IsGameMaster() || !player->IsWithinDist(me, ARENA + 30.0f))
                return;

            if (!player->IsAlive())
            {
                ++dead;
                return;
            }

            ++living;
            health += player->GetHealthPct();
            people += uint32(!IsBotPlayer(player));
        });
        return living && !people && (dead || health / float(living) < BOTS_NEED_HELP ||
            GetFields().size() >= BOTS_LOSE_GROUND);
    }

    // The dead live, everybody is healthy, has all his spells again and stands where he stood at the beginning. Only
    // Murozond's own wounds stay.
    void TurnTimeBack()
    {
        if (_turns >= HOURGLASS_TURNS)
            return;

        Talk(uint8(SAY_REWIND + _turns));
        ++_turns;
        _sinceTurn = 0;
        _breathing = false;
        events.Reset();
        scheduler.CancelAll();
        me->InterruptNonMeleeSpells(false);
        summons.DespawnAll();
        OrderNozdormu(ACTION_TURNS_TIME);

        std::vector<Player*> players;
        me->GetMap()->DoForAllPlayers([&](Player* player)
        {
            if (!player->IsGameMaster() && GetPlaceOf(*player) == Place::Bronze)
                players.push_back(player);
        });
        for (Player* player : players)
            TurnPlayerBack(player);

        me->NearTeleportTo(murozondPos.GetPositionX(), murozondPos.GetPositionY(), murozondPos.GetPositionZ(),
            murozondPos.GetOrientation());
        SetAutoAttackAllowed(false);
        HoldFacing(murozondPos.GetOrientation());
        scheduler.Schedule(HE_STANDS_STILL, [this](TaskContext /*context*/)
        {
            SetAutoAttackAllowed(true);
            ReleaseFacing();
            DoZoneInCombat();
            ResumeChase();
            ScheduleFight();
        });
    }

    void TurnPlayerBack(Player* player) const
    {
        if (!player->IsAlive())
        {
            player->ResurrectPlayer(1.0f);
            player->SpawnCorpseBones();
        }

        player->SetFullHealth();
        if (player->GetMaxPower(POWER_MANA))
            player->SetPower(POWER_MANA, player->GetMaxPower(POWER_MANA));
        player->RemoveAllSpellCooldown();
        RemoveDifficultyAura(player, SPELL_TEMPORAL_BLAST);
        for (uint32 spellId : { SPELL_EXHAUSTION, SPELL_SATED })
            player->RemoveAurasDueToSpell(spellId);

        // A real cast: an aura that is only given makes no sound
        player->CastSpell(player, SPELL_REWOUND, true);
        GiveAura(player, player, SPELL_BLESSING_OF_THE_BRONZE, BLESSING_LASTS);
        ShowSands(player);

        // Whoever came later has no place of his own yet
        auto const itr = _startPlaces.find(player->GetGUID());
        Position const place = itr != _startPlaces.end() ? itr->second :
            GetGroundPoint(me, murozondPos, murozondPos.GetOrientation() + frand(-0.5f, 0.5f), 20.0f);
        player->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ() + 0.3f,
            place.GetOrientation());
    }

    std::map<ObjectGuid, Position> _startPlaces;
    uint32 _turns = 0;
    uint32 _sinceTurn = 0;
    bool _turnNow = false;
    bool _breathing = false;
    bool _introDone = false;
};

// 209249 - Hourglass of Time
struct go_et_hourglass_of_time : public GameObjectAI
{
    explicit go_et_hourglass_of_time(GameObject* go) : GameObjectAI(go) { }

    // Its own spell must not come: the engine could not do what it says
    bool GossipHello(Player* player, bool reportUse) override
    {
        InstanceScript* instance = me->GetInstanceScript();
        if (reportUse || !instance || !player->IsAlive())
            return true;

        if (Creature* murozond = instance->GetCreature(DATA_MUROZOND))
            if (murozond->IsAIEnabled)
                murozond->AI()->DoAction(ACTION_REWIND);
        return true;
    }
};
}

void AddSC_boss_murozond()
{
    using namespace EndTime;
    RegisterEndTimeCreatureAI(boss_murozond);
    RegisterEndTimeGameObjectAI(go_et_hourglass_of_time);
}
