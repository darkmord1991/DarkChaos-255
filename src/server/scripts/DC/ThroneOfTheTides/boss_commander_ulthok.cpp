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

// Commander Ulthok: he breaks through the ceiling, leaves dark fissures on the floor and squeezes a player in his fist.
// The course of the fight comes from CataTC (GPL version 2 or later), written anew here.

#include "CreatureScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "throne_of_the_tides.h"

namespace ThroneOfTheTides::CommanderUlthok
{
enum Texts
{
    SAY_AGGRO               = 0,
    SAY_WHISPER_AGGRO       = 1,
    SAY_SLAY                = 2,
    SAY_WHISPER_SLAY        = 3,
    SAY_DEATH               = 4,
    SAY_WHISPER_DEATH       = 5
};

enum Events
{
    EVENT_DARK_FISSURE      = 1,
    EVENT_CURSE_OF_FATIGUE,
    EVENT_SQUEEZE,
    EVENT_ENRAGE
};

// He falls more than eighty yards
constexpr float FALL_SPEED = 38.0f;

// A bot who tanks does not lead him away from the fissures, so they close early for him
constexpr Milliseconds FISSURE_TIME_BOT = 18s;

struct boss_commander_ulthok : public TottBossAI
{
    boss_commander_ulthok(Creature* creature) : TottBossAI(creature, DATA_COMMANDER_ULTHOK, SAY_SLAY, SAY_DEATH) { }

    void Reset() override
    {
        LetGo();
        TottBossAI::Reset();
        me->SetEmoteState(EMOTE_STATE_READY_UNARMED);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_ULTHOK_FALL)
            Fall();
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        WhisperAll(SAY_WHISPER_AGGRO);
        events.ScheduleEvent(EVENT_DARK_FISSURE, 7s);
        events.ScheduleEvent(EVENT_CURSE_OF_FATIGUE, 13s);
        events.ScheduleEvent(EVENT_SQUEEZE, 13200ms);
        events.ScheduleEvent(EVENT_ENRAGE, 32s, 33s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        CleanPlayers();
        TottBossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* killer) override
    {
        CleanPlayers();
        TottBossAI::JustDied(killer);
        WhisperAll(SAY_WHISPER_DEATH);
    }

    void KilledUnit(Unit* victim) override
    {
        TottBossAI::KilledUnit(victim);
        if (victim->IsPlayer() && !IsBotPlayer(victim))
            Talk(SAY_WHISPER_SLAY, victim);
    }

    void JustSummoned(Creature* summon) override
    {
        TottBossAI::JustSummoned(summon);
        if (summon->GetEntry() == NPC_DARK_FISSURE && IsBotPlayer(me->GetThreatMgr().GetCurrentVictim()))
            summon->DespawnOrUnsummon(FISSURE_TIME_BOT);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != GetDifficultySpell(me, SPELL_SQUEEZE) || !target->IsPlayer() || !target->IsAlive())
            return;

        // The channel holds him for six seconds. He is let go by the clock, not by the end of an aura. The events wait
        // for the end of the channel, the scheduler does not (TottBossAI).
        LetGo();
        _squeezedGUID = target->GetGUID();
        target->CastSpell(me, SPELL_SQUEEZE_RIDE, true);
        scheduler.Schedule(6200ms, [this](TaskContext /*context*/)
        {
            LetGo();
        });
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_DARK_FISSURE:
                DoCastSelf(SPELL_DARK_FISSURE);
                events.Repeat(20s, 23s);
                break;
            case EVENT_CURSE_OF_FATIGUE:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true))
                    DoCast(target, SPELL_CURSE_OF_FATIGUE);
                events.Repeat(18s, 23s);
                break;
            case EVENT_SQUEEZE:
                // Never the one he hits: somebody must hold him
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true, false))
                    DoCast(target, SPELL_SQUEEZE);
                events.Repeat(20s);
                break;
            case EVENT_ENRAGE:
                DoCastSelf(SPELL_ULTHOK_ENRAGE);
                events.Repeat(32s, 33s);
                break;
            default:
                break;
        }
    }

private:
    // He is not in a fight yet, so his own events do the work
    void Fall()
    {
        Position const ground = me->GetHomePosition();
        me->SetImmuneToAll(true);
        me->SetReactState(REACT_PASSIVE);
        DoCastSelf(SPELL_ULTHOK_INTRO_STATE, true);
        Milliseconds const travel = Milliseconds(uint32(me->GetExactDist(ground) / FALL_SPEED * 1000.0f) + 100);
        me->GetMotionMaster()->MoveJump(ground, FALL_SPEED, 1.0f);

        me->m_Events.AddEventAtOffset([this]
        {
            DoCastSelf(SPELL_ULTHOK_INTRO_IMPACT, true);
            me->RemoveAurasDueToSpell(SPELL_ULTHOK_INTRO_STATE);
        }, travel);
        me->m_Events.AddEventAtOffset([this]
        {
            me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
        }, travel + 1s);
        me->m_Events.AddEventAtOffset([this]
        {
            me->SetEmoteState(EMOTE_STATE_READY_UNARMED);
            me->SetImmuneToAll(false);
            me->SetReactState(REACT_AGGRESSIVE);
        }, travel + 5s);
    }

    void WhisperAll(uint8 text)
    {
        me->GetMap()->DoForAllPlayers([this, text](Player* player)
        {
            if (!IsBotPlayer(player))
                Talk(text, player);
        });
    }

    void LetGo()
    {
        if (_squeezedGUID.IsEmpty())
            return;

        if (Player* player = ObjectAccessor::GetPlayer(*me, _squeezedGUID))
        {
            player->RemoveAurasDueToSpell(SPELL_SQUEEZE_RIDE);
            RemoveDifficultyAura(player, SPELL_SQUEEZE);
            if (player->GetVehicleBase() == me)
                player->ExitVehicle();
            BringToFloor(player, me->GetPosition());
        }
        _squeezedGUID.Clear();
    }

    void CleanPlayers()
    {
        LetGo();
        RemoveAuraFromPlayers(me, SPELL_CURSE_OF_FATIGUE);
    }

    ObjectGuid _squeezedGUID;
};

// 40784 - Dark Fissure
struct npc_tott_dark_fissure : public TottHazardAI
{
    npc_tott_dark_fissure(Creature* creature) : TottHazardAI(creature)
    {
        scheduler.Schedule(1ms, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_DARK_FISSURE_AURA, true);
        });
        scheduler.Schedule(120s, [this](TaskContext /*context*/)
        {
            me->DespawnOrUnsummon();
        });
    }
};
}

void AddSC_boss_commander_ulthok()
{
    using namespace ThroneOfTheTides;
    using namespace ThroneOfTheTides::CommanderUlthok;
    RegisterThroneOfTheTidesCreatureAI(boss_commander_ulthok);
    RegisterThroneOfTheTidesCreatureAI(npc_tott_dark_fissure);
}
