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
 * Throne of Thunder (map 1098): the Dark Animus.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/ThroneOfThunder/boss_dark_animus.cpp at
 * 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_dark_animus                   creature 69427
 *   npc_animus_orb                     creature 69756
 *   npc_animus_golem                   creatures 69699, 69700, 69701
 *   npc_animus_crimson_wake            creature 69951
 *   spell_animus_siphon_anima          spell 138644
 *   spell_animus_touch                 spell 138659
 *   spell_animus_anima_font            spell 138691
 *   spell_animus_anima_font_tick       spell 138691
 *   spell_animus_anima_font_hit        spell 138707
 *   spell_animus_interrupting_jolt     spell 138763
 *   spell_animus_full_power            spell 138734
 *   spell_animus_full_power_hit        spell 138738
 *   spell_animus_explosive_slam        spell 138569
 *   spell_animus_matter_swap           spell 138609
 *   spell_animus_matter_swap_aura      spell 138609
 *   spell_animus_crimson_wake          spell 138485
 *   spell_animus_empower_golem         spell 138780 (heroic)
 *
 * The fight: whoever strikes the orb in the middle of the hall lets its anima flow into the 25 small golems, 4 to each.
 * A golem that has anima wakes up. When it dies, its anima flies to the nearest golem that can hold all of it: 4 for a
 * small one, 8 for a large one, 36 for a massive one, 100 for the Dark Animus. He learns something new with 25, 50 and
 * 75 anima and with 100 he kills everybody. Once awake he also siphons anima from the golems.
 * With 10 players 13 small and 3 large golems are broken: they do nothing and have little health left.
 * Heroic: he wakes up with the first blow at the orb, and he heals and strengthens golems.
 *
 * DC deltas vs LoA:
 *   * The Dark Animus counts the anima and leads the fight, not the orb. It shows as energy on him and the golems. The
 *     orb cannot be struck as long as one of its ritualists or guards lives.
 *   * The anima that flies has no picture in the data; whoever gets it glows.
 *   * The orbs of the Anima Ring are moved by this script: there are no area triggers. They look like small anima orbs.
 *   * Matter Swap looks for the nearest player when it ends. With bots in the raid both lose at most 45 percent of
 *     their health, because bots dispel at once.
 *   * Small golems that a bot holds do not get stronger next to each other. LoA's aura that makes them attack whoever
 *     has hit them last is left out.
 *   * Crimson Wake really gets faster (LoA leaves it slow).
 *   * Bots: they lose little in what they should walk out of, get at most two stacks of the Anima Ring and are not
 *     silenced by the Interrupting Jolt. They cannot spare the massive golems, so Full Power takes at most 3 percent of
 *     anybody's health per hit if there are bots in the raid. That makes it an end that comes slowly.
 */

#include "Containers.h"
#include "Creature.h"
#include "EventMap.h"
#include "GameTime.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "throne_of_thunder_dc.h"
#include <list>

using namespace ThroneOfThunder;
using namespace DCPandariaToT;

namespace
{
enum AnimusSpells
{
    SPELL_POWERED_DOWN              = 138373,       // stun
    SPELL_CRITICALLY_DAMAGED        = 138400,       // stun
    SPELL_TRANSFUSION               = 138909,       // the glow of whoever gets anima
    SPELL_TRIGGER_RITUALISTS        = 137993,

    // The Dark Animus
    SPELL_SIPHON_ANIMA              = 138644,
    SPELL_TOUCH_OF_THE_ANIMUS       = 138659,
    SPELL_ANIMA_RING_HIT            = 136962,
    SPELL_ANIMA_RING_ROOT           = 138978,
    SPELL_ANIMA_FONT                = 138691,
    SPELL_ANIMA_FONT_MISSILE        = 138697,
    SPELL_ANIMA_FONT_HIT            = 138707,
    SPELL_INTERRUPTING_JOLT         = 138763,
    SPELL_FULL_POWER                = 138729,
    SPELL_FULL_POWER_MISSILE        = 138749,
    SPELL_EMPOWER_GOLEM             = 138780,

    // Golems
    SPELL_EVASIVE                   = 140759,
    SPELL_ACCELERATION_LINK         = 138453,
    SPELL_CRIMSON_WAKE_SLOW         = 138482,       // these three burn with 138485
    SPELL_CRIMSON_WAKE_MEDIUM       = 138484,
    SPELL_CRIMSON_WAKE_FAST         = 138544,
    SPELL_FIXATE                    = 138486,       // the mark over the head of whom it follows
    SPELL_EXPLOSIVE_SLAM            = 138569,
    SPELL_MATTER_SWAP               = 138609
};

enum AnimusTexts
{
    TALK_INTERRUPTING_JOLT          = 0,
    TALK_SIPHON_ANIMA               = 1
};

// GetData and SetData of the golems
enum AnimusData
{
    DATA_ANIMA                      = 100,
    DATA_BROKEN
};

enum AnimusMisc
{
    ANIMA_OF_SMALL                  = 4,
    ANIMA_OF_LARGE                  = 8,
    ANIMA_OF_MASSIVE                = 36,
    ANIMA_OF_ANIMUS                 = 100,
    ANIMA_HEROIC_START              = 52,

    SMALL_GOLEMS                    = 25,
    LARGE_GOLEMS                    = 8,
    MASSIVE_GOLEMS                  = 2,
    BROKEN_SMALL_GOLEMS             = 13,
    BROKEN_LARGE_GOLEMS             = 3,

    DISPLAY_ANIMA_ORB               = 47700,
    RING_ORBS                       = 12
};

Position const Center               = { 5726.0f, 4806.6f, 77.66f, 0.0f };
float const HallRadius              = 90.0f;
float const FlightSpeed             = 15.0f;        // of the anima, yards per second
float const RingRadius              = 5.0f;
Milliseconds const RingTime         = 12s;

// Between Primordius' hall and the gate
Position const BehindGate           = { 5668.0f, 4806.6f, 77.7f, 0.0f };

uint32 GetCapacity(uint32 entry)
{
    switch (entry)
    {
        case NPC_ANIMA_GOLEM:
            return ANIMA_OF_SMALL;
        case NPC_LARGE_ANIMA_GOLEM:
            return ANIMA_OF_LARGE;
        case NPC_MASSIVE_ANIMA_GOLEM:
            return ANIMA_OF_MASSIVE;
        default:
            return ANIMA_OF_ANIMUS;
    }
}

uint32 GetAnima(Creature const* golem)
{
    return golem->IsAIEnabled ? golem->AI()->GetData(DATA_ANIMA) : 0;
}

bool IsBroken(Creature const* golem)
{
    return golem->IsAIEnabled && golem->AI()->GetData(DATA_BROKEN);
}

// Golems that died in a fight a restart of the server has cut off would come back only after days.
void RespawnFallenGolems(Map* map)
{
    std::vector<ObjectGuid::LowType> fallen;
    time_t const now = GameTime::GetGameTime().count();
    for (auto const& [spawnId, time] : map->GetCreatureRespawnTimes())
        if (time > now)
            if (CreatureData const* data = sObjectMgr->GetCreatureData(spawnId))
                if (data->id == NPC_ANIMA_GOLEM || data->id == NPC_LARGE_ANIMA_GOLEM
                    || data->id == NPC_MASSIVE_ANIMA_GOLEM)
                    fallen.push_back(spawnId);

    for (ObjectGuid::LowType spawnId : fallen)
        map->ForceCreatureRespawn(spawnId);
}

bool HasGuards(Creature const* orb)
{
    return orb->FindNearestCreature(NPC_DARK_RITUALIST, 90.0f) || orb->FindNearestCreature(NPC_RITUAL_GUARD, 90.0f);
}
}

struct boss_dark_animus : public BossAI
{
    boss_dark_animus(Creature* creature) : BossAI(creature, DATA_DARK_ANIMUS)
    {
        me->setPowerType(POWER_ENERGY);
        me->SetMaxPower(POWER_ENERGY, ANIMA_OF_ANIMUS);
        me->SetRegeneratingPower(false);
    }

    enum Events
    {
        EVENT_SIPHON_ANIMA = 1,
        EVENT_TOUCH_OF_THE_ANIMUS,
        EVENT_ANIMA_RING,
        EVENT_ANIMA_FONT,
        EVENT_INTERRUPTING_JOLT,
        EVENT_FULL_POWER,
        EVENT_EMPOWER_GOLEM,

        // They go on during a cast and while he sleeps
        EVENT_CHECK_HALL,
        EVENT_ANIMA_FLIGHTS,
        EVENT_RISE,
        EVENT_RING_STEP,
        EVENT_RING_END
    };

    void Reset() override
    {
        _Reset();
        Forget();
        ClearPlayers();
        SetAnima(0);
        // The stun would keep him where the fight has ended.
        Position const home = me->GetHomePosition();
        if (me->GetExactDist(&home) > 1.0f)
            me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());

        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        if (!me->HasAura(SPELL_POWERED_DOWN))
            me->AddAura(SPELL_POWERED_DOWN, me);

        ResetGolems();
        SendAction(instance->GetCreature(DATA_ANIMA_ORB), ACTION_ENCOUNTER_RESET);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    // The orb has been struck.
    void DoAction(int32 action) override
    {
        if (action != ACTION_ENCOUNTER_START || me->IsEngaged() || me->IsInEvadeMode()
            || instance->GetBossState(DATA_DARK_ANIMUS) == DONE || !instance->CheckRequiredBosses(DATA_DARK_ANIMUS)
            || !FindGolems())
            return;

        // Nobody can attack him, so he does not get into combat by himself.
        for (Player* player : GetFighters(me->GetMap(), Center, HallRadius))
            me->EngageWithTarget(player);
    }

    // While he is immune to players his threat list stays offline, so the first one in combat with him opens the fight.
    void JustEnteredCombat(Unit* who) override
    {
        if (!me->IsEngaged())
            EngagementStart(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        if (!me->IsEngaged())
            return;

        SendAction(instance->GetCreature(DATA_ANIMA_ORB), ACTION_ENCOUNTER_START);
        _hasBots = false;
        for (Player* player : GetFighters(me->GetMap(), Center, HallRadius))
            _hasBots = _hasBots || IsBot(player);

        for (Creature* golem : GetGolems())
            if (golem->GetEntry() == NPC_ANIMA_GOLEM)
                SendAnima(me, golem, ANIMA_OF_SMALL);

        if (IsHeroic())
        {
            GainAnima(ANIMA_HEROIC_START);
            events.ScheduleEvent(EVENT_EMPOWER_GOLEM, 20s);
        }

        _roomEvents.ScheduleEvent(EVENT_CHECK_HALL, 2s);
        _roomEvents.ScheduleEvent(EVENT_ANIMA_FLIGHTS, 500ms);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        Forget();
        ClearPlayers();
        for (Creature* golem : GetGolems())
            golem->DespawnOrUnsummon();

        SendAction(instance->GetCreature(DATA_ANIMA_ORB), ACTION_ENCOUNTER_WON);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsEngaged())
        {
            // The golems have to be there before the players come to them.
            if (_golems.empty() && instance->GetBossState(DATA_DARK_ANIMUS) != DONE)
            {
                _searchTimer += diff;
                if (_searchTimer >= 2000)
                {
                    _searchTimer = 0;
                    if (!FindGolems())
                        RespawnFallenGolems(me->GetMap());
                }
            }

            return;
        }

        if (!UpdateVictim())
            return;

        _roomEvents.Update(diff);
        while (uint32 eventId = _roomEvents.ExecuteEvent())
        {
            ExecuteRoomEvent(eventId);
            if (!me->IsEngaged())
                return;
        }

        if (!_isAwake)
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SIPHON_ANIMA:
                for (Creature* golem : GetGolems())
                    if (GetAnima(golem))
                    {
                        DCPandaria::SayIfText(me, TALK_SIPHON_ANIMA);
                        DoCastSelf(SPELL_SIPHON_ANIMA);
                        break;
                    }

                events.Repeat(20s);
                break;
            case EVENT_TOUCH_OF_THE_ANIMUS:
                DoCastSelf(SPELL_TOUCH_OF_THE_ANIMUS);
                events.Repeat(15500ms, 20s);
                break;
            case EVENT_ANIMA_RING:
                StartRing();
                events.Repeat(24200ms);
                break;
            case EVENT_ANIMA_FONT:
                DoCastSelf(SPELL_ANIMA_FONT);
                events.Repeat(24s, 25s);
                break;
            case EVENT_INTERRUPTING_JOLT:
                DCPandaria::SayIfText(me, TALK_INTERRUPTING_JOLT);
                DoCastSelf(SPELL_INTERRUPTING_JOLT);
                if (IsHeroic())
                    events.Repeat(21500ms);
                else
                    events.Repeat(23s, 24s);
                break;
            case EVENT_FULL_POWER:
                DoCastSelf(SPELL_FULL_POWER);
                events.Repeat(5500ms);
                break;
            case EVENT_EMPOWER_GOLEM:
                DoCastSelf(SPELL_EMPOWER_GOLEM);
                events.Repeat(15s, 16s);
                break;
            default:
                break;
        }
    }

    // For the golems and the scripts of his spells

    void GainAnima(uint32 anima)
    {
        SetAnima(std::min<uint32>(_anima + anima, ANIMA_OF_ANIMUS));
        if (!_anima)
            return;

        if (!_isRoused)
        {
            _isRoused = true;
            me->RemoveAurasDueToSpell(SPELL_POWERED_DOWN);
            instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            _roomEvents.ScheduleEvent(EVENT_RISE, 2s);
            events.ScheduleEvent(EVENT_SIPHON_ANIMA, IsHeroic() ? 120s : 20s);
            events.ScheduleEvent(EVENT_TOUCH_OF_THE_ANIMUS, 12500ms);
        }

        if (_anima >= 25 && _stage < 1)
        {
            _stage = 1;
            events.ScheduleEvent(EVENT_ANIMA_RING, 1s);
        }

        if (_anima >= 50 && _stage < 2)
        {
            _stage = 2;
            events.ScheduleEvent(EVENT_ANIMA_FONT, 2s);
        }

        if (_anima >= 75 && _stage < 3)
        {
            _stage = 3;
            events.ScheduleEvent(EVENT_INTERRUPTING_JOLT, 3s);
        }

        if (_anima >= ANIMA_OF_ANIMUS && _stage < 4)
        {
            _stage = 4;
            events.Reset();
            events.ScheduleEvent(EVENT_FULL_POWER, 1s);
        }
    }

    // A dead golem's anima goes to the nearest one that can hold it, or to him.
    void PassAnima(Creature* golem, uint32 anima)
    {
        if (!me->IsEngaged())
            return;

        Creature* heir = nullptr;
        for (Creature* other : GetGolems())
            if (other != golem && GetAnima(other) + GetAnimaOnTheWay(other) + anima <= GetCapacity(other->GetEntry())
                && (!heir || other->GetExactDist2dSq(golem) < heir->GetExactDist2dSq(golem)))
                heir = other;

        if (!heir || (_anima + anima <= ANIMA_OF_ANIMUS
            && me->GetExactDist2dSq(golem) < heir->GetExactDist2dSq(golem)))
            heir = me;

        SendAnima(golem, heir, anima);
    }

    uint32 CountGolemsBeside(Creature const* golem) const
    {
        uint32 count = 0;
        for (Creature* other : GetGolems())
            if (other != golem && other->GetEntry() == NPC_ANIMA_GOLEM && GetAnima(other) && !IsBroken(other)
                && other->GetExactDist2d(golem) <= 5.0f)
                ++count;

        return count;
    }

    // Matter Swap has ended on a player: left is the part of its time that was not over yet.
    void SwapPlayers(Player* player, float left)
    {
        Player* other = nullptr;
        for (Player* fighter : GetFighters(me->GetMap(), Center, HallRadius))
            if (fighter != player && !HasAuraFor(fighter, SPELL_MATTER_SWAP)
                && (!other || fighter->GetExactDist2dSq(player) < other->GetExactDist2dSq(player)))
                other = fighter;

        if (!other || player->GetMovementMgr().IsBeingTeleported() || other->GetMovementMgr().IsBeingTeleported())
            return;

        Position const place = player->GetPosition();
        Position const otherPlace = other->GetPosition();
        player->NearTeleportTo(otherPlace.GetPositionX(), otherPlace.GetPositionY(), otherPlace.GetPositionZ(),
            player->GetOrientation());
        other->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
            other->GetOrientation());

        float const health = float(player->GetMaxHealth());
        StrikeBySwap(player, health * left);
        StrikeBySwap(other, health * (1.0f - left));
    }

    // Everybody who can be hit by what he does in the hall
    std::vector<Player*> GetPlayers() const
    {
        return GetFighters(me->GetMap(), Center, HallRadius);
    }

    bool HasBots() const
    {
        return _hasBots;
    }

private:
    struct GolemSpawn
    {
        ObjectGuid::LowType SpawnId = 0;
        ObjectGuid Guid;
    };

    struct AnimaFlight
    {
        ObjectGuid Target;
        uint32 Anima = 0;
        uint32 Time = 0;
    };

    void ExecuteRoomEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_CHECK_HALL:
                if (IsWipe(me->GetMap(), Center, HallRadius))
                {
                    EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                    return;
                }

                FetchBots();
                _roomEvents.Repeat(2s);
                break;
            case EVENT_ANIMA_FLIGHTS:
                _roomEvents.Repeat(500ms);
                LandAnima(500);
                break;
            case EVENT_RISE:
                _isAwake = true;
                me->RemoveUnitFlag(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                me->SetReactState(REACT_AGGRESSIVE);
                DoZoneInCombat();
                break;
            case EVENT_RING_STEP:
                _roomEvents.Repeat(250ms);
                StepRing();
                break;
            case EVENT_RING_END:
                EndRing();
                break;
            default:
                break;
        }
    }

    // What the script itself remembers of a fight
    void Forget()
    {
        _roomEvents.Reset();
        _flights.clear();
        _ring.clear();
        _isRoused = false;
        _isAwake = false;
        _stage = 0;
    }

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_TOUCH_OF_THE_ANIMUS, SPELL_ANIMA_FONT, SPELL_ANIMA_RING_HIT,
            SPELL_ANIMA_RING_ROOT, SPELL_MATTER_SWAP, SPELL_EXPLOSIVE_SLAM, SPELL_FIXATE })
            RemoveAuraFromPlayers(me, spellId);
    }

    void SetAnima(uint32 anima)
    {
        _anima = anima;
        me->SetPower(POWER_ENERGY, anima);
    }

    // Bots that were behind the gate when it closed
    void FetchBots()
    {
        for (Player* player : GetFighters(me->GetMap(), BehindGate, 90.0f))
            if (IsBot(player) && player->GetPositionX() < 5650.0f && std::abs(player->GetPositionZ() - 77.0f) < 12.0f
                && std::abs(player->GetPositionY() - BehindGate.GetPositionY()) < 40.0f
                && !player->GetMovementMgr().IsBeingTeleported())
                player->NearTeleportTo(BehindGate.GetPositionX(), BehindGate.GetPositionY(),
                    BehindGate.GetPositionZ() + 0.5f, BehindGate.GetOrientation());
    }

    // Looks for all of the golems. With 10 players some of them are broken from the start.
    bool FindGolems()
    {
        if (!_golems.empty())
            return true;

        std::list<Creature*> found;
        me->GetCreatureListWithEntryInGrid(found, { NPC_ANIMA_GOLEM, NPC_LARGE_ANIMA_GOLEM, NPC_MASSIVE_ANIMA_GOLEM },
            150.0f);
        found.remove_if([](Creature const* golem) { return !golem->IsAlive() || !golem->IsAIEnabled; });
        if (found.size() < SMALL_GOLEMS + LARGE_GOLEMS + MASSIVE_GOLEMS)
            return false;

        for (Creature* golem : found)
        {
            GolemSpawn spawn;
            spawn.SpawnId = golem->GetSpawnId();
            spawn.Guid = golem->GetGUID();
            _golems.push_back(spawn);
        }

        if (!Is25ManRaid())
        {
            BreakGolems(found, NPC_ANIMA_GOLEM, BROKEN_SMALL_GOLEMS);
            BreakGolems(found, NPC_LARGE_ANIMA_GOLEM, BROKEN_LARGE_GOLEMS);
        }

        return true;
    }

    static void BreakGolems(std::list<Creature*> golems, uint32 entry, uint32 count)
    {
        golems.remove_if([entry](Creature const* golem) { return golem->GetEntry() != entry; });

        // Some may still be broken since the last try.
        std::size_t const all = golems.size();
        golems.remove_if([](Creature const* golem) { return IsBroken(golem); });
        uint32 const broken = uint32(all - golems.size());
        if (broken >= count)
            return;

        Acore::Containers::RandomResize(golems, count - broken);
        for (Creature* golem : golems)
            golem->AI()->SetData(DATA_BROKEN, 1);
    }

    // The ones that have been in the fight come back as new creatures; UpdateAI looks for them again.
    void ResetGolems()
    {
        for (GolemSpawn const& spawn : _golems)
        {
            Creature* golem = ObjectAccessor::GetCreature(*me, spawn.Guid);
            if (!golem)
                me->GetMap()->ForceCreatureRespawn(spawn.SpawnId);
            else if (!golem->IsAlive() || GetAnima(golem) || golem->IsInCombat())
                golem->Respawn(true);
        }

        _golems.clear();
    }

    std::vector<Creature*> GetGolems() const
    {
        std::vector<Creature*> golems;
        for (GolemSpawn const& spawn : _golems)
            if (Creature* golem = ObjectAccessor::GetCreature(*me, spawn.Guid))
                if (golem->IsAlive())
                    golems.push_back(golem);

        return golems;
    }

    uint32 GetAnimaOnTheWay(Creature const* golem) const
    {
        uint32 anima = 0;
        for (AnimaFlight const& flight : _flights)
            if (flight.Target == golem->GetGUID())
                anima += flight.Anima;

        return anima;
    }

    void SendAnima(Creature const* from, Creature const* to, uint32 anima)
    {
        AnimaFlight flight;
        flight.Target = to->GetGUID();
        flight.Anima = anima;
        flight.Time = uint32(from->GetExactDist2d(to) / FlightSpeed * float(IN_MILLISECONDS));
        _flights.push_back(flight);
    }

    void LandAnima(uint32 time)
    {
        std::vector<AnimaFlight> landed;
        for (std::size_t i = 0; i < _flights.size();)
            if (_flights[i].Time > time)
                _flights[i++].Time -= time;
            else
            {
                landed.push_back(_flights[i]);
                _flights.erase(_flights.begin() + i);
            }

        for (AnimaFlight const& flight : landed)
        {
            Creature* target = ObjectAccessor::GetCreature(*me, flight.Target);
            if (!target)
                target = me;

            if (!target->IsAlive())
            {
                PassAnima(target, flight.Anima);
                continue;
            }

            int32 const glow = int32(flight.Anima);
            target->CastCustomSpell(target, SPELL_TRANSFUSION, &glow, nullptr, nullptr, true);
            if (target == me)
                GainAnima(flight.Anima);
            else
                target->AI()->SetData(DATA_ANIMA, GetAnima(target) + flight.Anima);
        }
    }

    void StrikeBySwap(Player* player, float damage)
    {
        if (_hasBots)
            damage = std::min(damage, float(player->CountPctFromMaxHealth(45)));

        StrikeFor(me, player, SPELL_MATTER_SWAP, int32(damage));
    }

    // Twelve orbs around the one who holds him close in on the place where the player stands now.
    void StartRing()
    {
        Unit* target = me->GetVictim();
        if (!target)
            return;

        EndRing();
        me->CastSpell(target, SPELL_ANIMA_RING_ROOT, true);
        for (uint32 i = 0; i < RING_ORBS; ++i)
            if (Creature* orb = me->SummonCreature(NPC_PRIMORDIUS_STALKER, PointFrom(target->GetPosition(), RingRadius,
                float(i) * 2.0f * float(M_PI) / float(RING_ORBS)), TEMPSUMMON_TIMED_DESPAWN, 15000))
            {
                MakeProp(orb);
                orb->SetDisplayId(DISPLAY_ANIMA_ORB);
                orb->SetObjectScale(0.25f);
                orb->GetMotionMaster()->MovePoint(0, target->GetPosition(), FORCED_MOVEMENT_NONE,
                    RingRadius / float(RingTime.count() / IN_MILLISECONDS), false);
                _ring.push_back(orb->GetGUID());
            }

        _roomEvents.RescheduleEvent(EVENT_RING_STEP, 250ms);
        _roomEvents.RescheduleEvent(EVENT_RING_END, RingTime);
    }

    void StepRing()
    {
        std::vector<Player*> const players = GetPlayers();
        for (std::size_t i = 0; i < _ring.size();)
        {
            Creature* orb = ObjectAccessor::GetCreature(*me, _ring[i]);
            Player* hit = nullptr;
            if (orb)
                for (Player* player : players)
                    if (player->IsAlive() && player->GetExactDist2d(orb) <= 1.3f)
                    {
                        hit = player;
                        break;
                    }

            if (orb && !hit)
            {
                ++i;
                continue;
            }

            if (hit)
            {
                Aura const* aura = GetAuraFor(hit, SPELL_ANIMA_RING_HIT);
                if (!IsBot(hit) || !aura || aura->GetStackAmount() < 2)
                    me->AddAura(SpellFor(me, SPELL_ANIMA_RING_HIT), hit);

                orb->DespawnOrUnsummon();
            }

            _ring.erase(_ring.begin() + i);
        }
    }

    void EndRing()
    {
        _roomEvents.CancelEvent(EVENT_RING_STEP);
        _roomEvents.CancelEvent(EVENT_RING_END);
        for (ObjectGuid const& guid : _ring)
            if (Creature* orb = ObjectAccessor::GetCreature(*me, guid))
                orb->DespawnOrUnsummon();

        _ring.clear();
    }

    EventMap _roomEvents;
    std::vector<GolemSpawn> _golems;
    std::vector<AnimaFlight> _flights;
    std::vector<ObjectGuid> _ring;
    uint32 _searchTimer = 0;
    uint32 _anima = 0;
    uint32 _stage = 0;                  // how many of 25, 50, 75 and 100 anima he has reached
    bool _isRoused = false;             // has anima
    bool _isAwake = false;              // fights
    bool _hasBots = false;
};

namespace
{
// His script, as long as the fight lasts
boss_dark_animus* GetAnimus(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    Creature* animus = instance ? instance->GetCreature(DATA_DARK_ANIMUS) : nullptr;
    return animus && animus->IsEngaged() ? CAST_AI(boss_dark_animus, animus->AI()) : nullptr;
}

// Up to count players who do not have the aura yet, and tanks only if there is nobody else
void PickPlayers(std::list<WorldObject*>& targets, uint32 count, uint32 withoutSpell)
{
    targets.remove_if([withoutSpell](WorldObject const* target)
    {
        Player const* player = target->ToPlayer();
        return !player || HasAuraFor(player, withoutSpell);
    });

    std::list<WorldObject*> noTanks = targets;
    noTanks.remove_if([](WorldObject* target) { return IsTank(target->ToPlayer()); });
    if (noTanks.size() >= count)
        targets = noTanks;

    if (targets.size() > count)
        Acore::Containers::RandomResize(targets, count);
}
}

// 69756 - whoever strikes it starts the fight
struct npc_animus_orb : public ScriptedAI
{
    npc_animus_orb(Creature* creature) : ScriptedAI(creature)
    {
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        InstanceScript* instance = me->GetInstanceScript();
        uint32 const state = instance ? uint32(instance->GetBossState(DATA_DARK_ANIMUS)) : uint32(NOT_STARTED);
        _isUsed = state == DONE || state == IN_PROGRESS;
        _checkTimer = 0;
        me->SetFaction(FACTION_MONSTER);
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetVisible(!_isUsed);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_ENCOUNTER_START:
            case ACTION_ENCOUNTER_WON:
                _isUsed = true;
                me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                me->CombatStop(true);
                me->SetVisible(false);
                break;
            case ACTION_ENCOUNTER_RESET:
                me->CombatStop(true);
                Reset();
                break;
            default:
                break;
        }
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        me->CombatStop(true);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        damage = 0;
        if (_isUsed || !attacker || !attacker->GetCharmerOrOwnerPlayerOrPlayerItself())
            return;

        Begin();
    }

    void UpdateAI(uint32 diff) override
    {
        // It comes with the orb's addon and searches the whole map every two seconds for ritualists; they need no call.
        if (me->HasAura(SPELL_TRIGGER_RITUALISTS))
            me->RemoveAurasDueToSpell(SPELL_TRIGGER_RITUALISTS);

        if (_isUsed)
            return;

        _checkTimer += diff;
        if (_checkTimer < 2000)
            return;

        _checkTimer = 0;
        if (HasGuards(me))
        {
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
            _botSeconds = 0;
            return;
        }

        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        // A raid of bots that stands here and does not strike the orb: it begins without the blow.
        _botSeconds = IsRaidOfBotsWaiting(me->GetMap(), Center, HallRadius) ? _botSeconds + 2 : 0;
        if (_botSeconds >= 90)
        {
            _botSeconds = 0;
            Begin();
        }
    }

private:
    // It hides in here only if the fight has begun.
    void Begin()
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            SendAction(instance->GetCreature(DATA_DARK_ANIMUS), ACTION_ENCOUNTER_START);
    }

    uint32 _checkTimer = 0;
    uint32 _botSeconds = 0;
    bool _isUsed = false;
};

// 69699, 69700, 69701 - the massive, the large and the small golems
struct npc_animus_golem : public ScriptedAI
{
    npc_animus_golem(Creature* creature) : ScriptedAI(creature)
    {
        me->setPowerType(POWER_ENERGY);
        me->SetMaxPower(POWER_ENERGY, GetCapacity(me->GetEntry()));
        me->SetRegeneratingPower(false);
    }

    enum Events
    {
        EVENT_RISE = 1,
        EVENT_ACCELERATION_LINK,
        EVENT_CRIMSON_WAKE,
        EVENT_EXPLOSIVE_SLAM,
        EVENT_MATTER_SWAP
    };

    void Reset() override
    {
        _anima = 0;
        me->SetPower(POWER_ENERGY, 0);
        PowerDown();
        RemoveAuraFor(me, SPELL_ACCELERATION_LINK);
        me->RemoveAurasDueToSpell(SPELL_EMPOWER_GOLEM);
        if (_isBroken)
            Break();
        else if (me->GetEntry() == NPC_ANIMA_GOLEM)
            me->AddAura(SPELL_EVASIVE, me);

        // After a restart of the server
        InstanceScript* instance = me->GetInstanceScript();
        if (instance && instance->GetBossState(DATA_DARK_ANIMUS) == DONE)
            me->DespawnOrUnsummon(1s);
    }

    uint32 GetData(uint32 type) const override
    {
        switch (type)
        {
            case DATA_ANIMA:
                return _anima;
            case DATA_BROKEN:
                return _isBroken;
            default:
                return 0;
        }
    }

    void SetData(uint32 type, uint32 data) override
    {
        if (type == DATA_BROKEN)
        {
            _isBroken = true;
            Break();
        }
        else if (type == DATA_ANIMA)
        {
            _anima = std::min(data, GetCapacity(me->GetEntry()));
            me->SetPower(POWER_ENERGY, _anima);
            if (_anima && !_isRoused)
                PowerUp();
            else if (!_anima && _isRoused)
            {
                me->CombatStop(true);
                PowerDown();
            }
        }
    }

    // The Dark Animus puts them back at the end.
    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (_isRoused && GetAnimus(me))
            DoZoneInCombat();
    }

    void JustSummoned(Creature* summon) override
    {
        if (boss_dark_animus* animus = GetAnimus(me))
            animus->JustSummoned(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _events.Reset();
        if (_anima)
            if (boss_dark_animus* animus = GetAnimus(me))
                animus->PassAnima(me, _anima);

        _anima = 0;
        _isRoused = false;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_isRoused)
            return;

        _events.Update(diff);
        if (_isRising)
        {
            if (_events.ExecuteEvent() == EVENT_RISE)
                Rise();

            return;
        }

        if (!UpdateVictim() || _isBroken || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (_events.ExecuteEvent())
        {
            case EVENT_ACCELERATION_LINK:
                UpdateLink();
                _events.Repeat(1250ms);
                break;
            case EVENT_CRIMSON_WAKE:
                me->SummonCreature(NPC_CRIMSON_WAKE, PointFrom(me->GetPosition(), 4.0f, me->GetOrientation()),
                    TEMPSUMMON_TIMED_DESPAWN, 25000);
                _events.Repeat(15s, 35s);
                break;
            case EVENT_EXPLOSIVE_SLAM:
                DoCastVictim(SPELL_EXPLOSIVE_SLAM);
                _events.Repeat(12500ms, 25s);
                break;
            case EVENT_MATTER_SWAP:
                DoCastSelf(SPELL_MATTER_SWAP);
                _events.Repeat(35s, 40s);
                break;
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

private:
    void Break()
    {
        me->AddAura(SPELL_CRITICALLY_DAMAGED, me);
        me->RemoveAurasDueToSpell(SPELL_EVASIVE);
        me->SetRegeneratingHealth(false);
        me->SetHealth(me->CountPctFromMaxHealth(5));
    }

    void PowerDown()
    {
        _isRoused = false;
        _isRising = false;
        _events.Reset();
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        if (!me->HasAura(SPELL_POWERED_DOWN))
            me->AddAura(SPELL_POWERED_DOWN, me);
    }

    void PowerUp()
    {
        _isRoused = true;
        me->RemoveAurasDueToSpell(SPELL_POWERED_DOWN);
        _isRising = true;
        _events.ScheduleEvent(EVENT_RISE, 2s);
    }

    void Rise()
    {
        _isRising = false;
        me->RemoveUnitFlag(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        if (!_isBroken)
            me->SetReactState(REACT_AGGRESSIVE);

        DoZoneInCombat();
        switch (me->GetEntry())
        {
            case NPC_ANIMA_GOLEM:
                _events.ScheduleEvent(EVENT_ACCELERATION_LINK, 3s);
                break;
            case NPC_LARGE_ANIMA_GOLEM:
                _events.ScheduleEvent(EVENT_CRIMSON_WAKE, 7500ms, 22s);
                break;
            case NPC_MASSIVE_ANIMA_GOLEM:
                _events.ScheduleEvent(EVENT_EXPLOSIVE_SLAM, 12500ms, 25s);
                _events.ScheduleEvent(EVENT_MATTER_SWAP, 10s, 25s);
                break;
            default:
                break;
        }
    }

    // Small golems make each other stronger if they stand together. Bots do not keep them apart.
    void UpdateLink()
    {
        boss_dark_animus* animus = GetAnimus(me);
        uint32 const count = animus && !IsBot(me->GetVictim()) ? animus->CountGolemsBeside(me) : 0;
        if (!count)
        {
            RemoveAuraFor(me, SPELL_ACCELERATION_LINK);
            return;
        }

        Aura* link = GetAuraFor(me, SPELL_ACCELERATION_LINK);
        if (!link)
            link = me->AddAura(SpellFor(me, SPELL_ACCELERATION_LINK), me);

        if (link && link->GetStackAmount() != count)
            link->SetStackAmount(uint8(count));
    }

    EventMap _events;
    uint32 _anima = 0;
    bool _isBroken = false;
    bool _isRoused = false;             // has anima
    bool _isRising = false;             // has got it just now
};

// 69951 - follows a player for 24 seconds and gets faster every 8 seconds
struct npc_animus_crimson_wake : public ScriptedAI
{
    npc_animus_crimson_wake(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetWalk(false);
        SetStage(0);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _age += diff;
        if (_age / StageTime != _stage)
        {
            if (_age / StageTime >= StageCount)
            {
                _stage = _age / StageTime;
                me->DespawnOrUnsummon();
                return;
            }

            SetStage(_age / StageTime);
        }

        if (_stepTimer > diff)
            _stepTimer -= diff;
        else
        {
            _stepTimer = 1000;
            Follow();
        }
    }

private:
    static constexpr uint32 StageTime = 8000;
    static constexpr uint32 StageCount = 3;
    static constexpr uint32 Stages[StageCount] =
        { SPELL_CRIMSON_WAKE_SLOW, SPELL_CRIMSON_WAKE_MEDIUM, SPELL_CRIMSON_WAKE_FAST };

    void SetStage(uint32 stage)
    {
        RemoveAuraFor(me, Stages[_stage]);
        _stage = stage;
        // The slow one would burn at once, when it has only just come out of the golem.
        if (Aura* wake = me->AddAura(SpellFor(me, Stages[stage]), me))
            if (AuraEffect* effect = wake->GetEffect(EFFECT_0))
                effect->SetPeriodicTimer(effect->GetAmplitude());

        // The auras change the speed as well, when they come and when they go.
        me->SetSpeed(MOVE_RUN, IsHeroic() ? 0.45f + 0.32f * float(stage) : 0.3f + 0.3f * float(stage), true);
    }

    void Follow()
    {
        Player* target = ObjectAccessor::GetPlayer(*me, _target);
        if (target && target->IsAlive())
            return;

        boss_dark_animus* animus = GetAnimus(me);
        if (!animus)
            return;

        target = PickFarFighter(me, Center, HallRadius);
        if (!target)
            return;

        _target = target->GetGUID();
        if (Aura* mark = me->AddAura(SPELL_FIXATE, target))
            mark->SetDuration(int32(StageTime * StageCount - _age));

        me->GetMotionMaster()->MoveFollow(target, 0.1f, 0.0f, MOTION_SLOT_ACTIVE, false, false);
    }

    ObjectGuid _target;
    uint32 _age = 0;
    uint32 _stage = 0;
    uint32 _stepTimer = 0;
};

// 138644 - Siphon Anima: one from every golem that has some
class spell_animus_siphon_anima : public SpellScript
{
    PrepareSpellScript(spell_animus_siphon_anima);

    void KeepGolems(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            Creature* golem = target->ToCreature();
            return !golem || !golem->IsAlive() || golem->GetEntry() == NPC_DARK_ANIMUS || !GetAnima(golem);
        });
    }

    void HandleDrain(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        Creature* golem = GetHitCreature();
        boss_dark_animus* animus = GetAnimus(GetCaster());
        uint32 const anima = golem ? GetAnima(golem) : 0;
        if (!anima || !animus)
            return;

        golem->AI()->SetData(DATA_ANIMA, anima - 1);
        animus->GainAnima(1);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_animus_siphon_anima::KeepGolems, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENTRY);
        OnEffectHitTarget += SpellEffectFn(spell_animus_siphon_anima::HandleDrain, EFFECT_0, SPELL_EFFECT_POWER_DRAIN);
    }
};

// 138659 - Touch of the Animus: another player every time, two with 25 players
class spell_animus_touch : public SpellScript
{
    PrepareSpellScript(spell_animus_touch);

    void PickTargets(std::list<WorldObject*>& targets)
    {
        PickPlayers(targets, GetCaster()->GetMap()->Is25ManRaid() ? 2 : 1, SPELL_TOUCH_OF_THE_ANIMUS);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_animus_touch::PickTargets, EFFECT_ALL,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 138691 - Anima Font: on players who have been touched
class spell_animus_anima_font : public SpellScript
{
    PrepareSpellScript(spell_animus_anima_font);

    void PickTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            Player const* player = target->ToPlayer();
            return !player || !HasAuraFor(player, SPELL_TOUCH_OF_THE_ANIMUS) || HasAuraFor(player, SPELL_ANIMA_FONT);
        });

        uint32 const count = GetCaster()->GetMap()->Is25ManRaid() ? 2 : 1;
        if (targets.size() > count)
            Acore::Containers::RandomResize(targets, count);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_animus_anima_font::PickTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 138691 - Anima Font: every second something flies from its victim to where somebody nearby stands
class spell_animus_anima_font_tick : public AuraScript
{
    PrepareAuraScript(spell_animus_anima_font_tick);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        Unit* victim = GetTarget();
        if (!GetAnimus(victim))
            return;

        Player* target = PickFighter(victim->GetMap(), victim->GetPosition(), 40.0f, [victim](Player* player)
        {
            return player != victim && !IsTank(player);
        });

        // The spell takes its place from a unit, a bare place would be dropped.
        victim->CastSpell(target ? target : victim, SPELL_ANIMA_FONT_MISSILE, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_animus_anima_font_tick::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 138707 - Anima Font: a player casts it, but the Dark Animus does the damage
class spell_animus_anima_font_hit : public SpellScript
{
    PrepareSpellScript(spell_animus_anima_font_hit);

    void HandleDamage()
    {
        PreventHitDamage();
        Unit* target = GetHitUnit();
        if (boss_dark_animus* animus = GetAnimus(target))
            if (target->IsPlayer())
                StrikeSparing(animus->me, target, SPELL_ANIMA_FONT_HIT, 8);
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_animus_anima_font_hit::HandleDamage);
    }
};

// 138763 - Interrupting Jolt: bots do not stop casting in time
class spell_animus_interrupting_jolt : public SpellScript
{
    PrepareSpellScript(spell_animus_interrupting_jolt);

    void DropBots(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target) { return !target->IsPlayer() || IsBot(target->ToPlayer()); });
    }

    void HandleDamage()
    {
        SetHitDamage(SpareBot(GetHitUnit(), GetHitDamage(), 40));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_animus_interrupting_jolt::DropBots, EFFECT_1,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnHit += SpellHitFn(spell_animus_interrupting_jolt::HandleDamage);
    }
};

// 138734 - Full Power: whom the next ones fly at
class spell_animus_full_power : public SpellScript
{
    PrepareSpellScript(spell_animus_full_power);

    void PickTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target) { return !target->IsPlayer(); });
        uint32 const count = GetCaster()->GetMap()->Is25ManRaid() ? 7 : 3;
        if (targets.size() > count)
            Acore::Containers::RandomResize(targets, count);
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_FULL_POWER_MISSILE, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_animus_full_power::PickTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_animus_full_power::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 138738 - Full Power: the end of the fight, but bots cannot prevent it
class spell_animus_full_power_hit : public SpellScript
{
    PrepareSpellScript(spell_animus_full_power_hit);

    void HandleDamage()
    {
        boss_dark_animus* animus = GetAnimus(GetHitUnit());
        if (animus && animus->HasBots())
            SetHitDamage(std::min<int32>(GetHitDamage(), int32(GetHitUnit()->CountPctFromMaxHealth(3))));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_animus_full_power_hit::HandleDamage);
    }
};

// 138569 - Explosive Slam: for the one who holds the golem
class spell_animus_explosive_slam : public SpellScript
{
    PrepareSpellScript(spell_animus_explosive_slam);

    void HandleDamage()
    {
        if (GetHitUnit() != GetCaster()->GetVictim())
            SetHitDamage(SpareBot(GetHitUnit(), GetHitDamage(), 15));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_animus_explosive_slam::HandleDamage);
    }
};

// 138609 - Matter Swap: on one player
class spell_animus_matter_swap : public SpellScript
{
    PrepareSpellScript(spell_animus_matter_swap);

    void PickTarget(std::list<WorldObject*>& targets)
    {
        PickPlayers(targets, 1, SPELL_MATTER_SWAP);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_animus_matter_swap::PickTarget, EFFECT_ALL,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 138609 - Matter Swap: at its end the player changes places with the nearest one
class spell_animus_matter_swap_aura : public AuraScript
{
    PrepareAuraScript(spell_animus_matter_swap_aura);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        // It would mark the nearest player, which nobody sees.
        PreventDefaultAction();
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        AuraRemoveMode const mode = GetTargetApplication()->GetRemoveMode();
        Player* player = GetTarget()->ToPlayer();
        if (!player || !player->IsAlive() || GetMaxDuration() <= 0
            || (mode != AURA_REMOVE_BY_EXPIRE && mode != AURA_REMOVE_BY_ENEMY_SPELL))
            return;

        if (boss_dark_animus* animus = GetAnimus(player))
            animus->SwapPlayers(player, std::clamp(float(GetDuration()) / float(GetMaxDuration()), 0.0f, 1.0f));
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_animus_matter_swap_aura::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_animus_matter_swap_aura::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 138485 - Crimson Wake: bots do not run away from it
class spell_animus_crimson_wake : public SpellScript
{
    PrepareSpellScript(spell_animus_crimson_wake);

    void HandleDamage()
    {
        SetHitDamage(SpareBot(GetHitUnit(), GetHitDamage(), 2));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_animus_crimson_wake::HandleDamage);
    }
};

// 138780 - Empower Golem: the one that needs it most
class spell_animus_empower_golem : public SpellScript
{
    PrepareSpellScript(spell_animus_empower_golem);

    void PickGolem(std::list<WorldObject*>& targets)
    {
        Creature* weakest = nullptr;
        for (WorldObject* target : targets)
            if (Creature* golem = target->ToCreature())
                if (golem->IsAlive() && golem->GetEntry() != NPC_DARK_ANIMUS && GetAnima(golem) && !IsBroken(golem)
                    && (!weakest || golem->GetHealthPct() < weakest->GetHealthPct()))
                    weakest = golem;

        targets.clear();
        if (weakest)
            targets.push_back(weakest);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_animus_empower_golem::PickGolem, EFFECT_ALL,
            TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

void AddSC_boss_dark_animus_dc()
{
    RegisterToTCreatureAI(boss_dark_animus);
    RegisterToTCreatureAI(npc_animus_orb);
    RegisterToTCreatureAI(npc_animus_golem);
    RegisterToTCreatureAI(npc_animus_crimson_wake);
    RegisterSpellScript(spell_animus_siphon_anima);
    RegisterSpellScript(spell_animus_touch);
    RegisterSpellScript(spell_animus_anima_font);
    RegisterSpellScript(spell_animus_anima_font_tick);
    RegisterSpellScript(spell_animus_anima_font_hit);
    RegisterSpellScript(spell_animus_interrupting_jolt);
    RegisterSpellScript(spell_animus_full_power);
    RegisterSpellScript(spell_animus_full_power_hit);
    RegisterSpellScript(spell_animus_explosive_slam);
    RegisterSpellScript(spell_animus_matter_swap);
    RegisterSpellScript(spell_animus_matter_swap_aura);
    RegisterSpellScript(spell_animus_crimson_wake);
    RegisterSpellScript(spell_animus_empower_golem);
}
