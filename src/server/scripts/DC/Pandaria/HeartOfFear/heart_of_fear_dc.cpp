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
 * Heart of Fear (map 1009): the swarm between the bosses, Ta'yak's instructors, Mel'jarak on Garalon's terrace, and the
 * two spell scripts several bosses share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/HeartOfFear/heart_of_fear.cpp at
 * 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_hof_swarm                      creatures 63030, 63031, 63032, 63035, 63036, 63048, 63049, 63592, 63593, 63853,
 *                                      64353, 64355, 64357, 64358, 64454, 64458, 64902, 66181, 67177
 *                                      (a table of timed spells)
 *   npc_hof_zephyr                     creature 63599
 *   npc_hof_instructor                 creatures 64338, 64339, 64340, 64341
 *   npc_meljarak_on_terrace            creature 65501
 *   npc_hof_amber_pool                 creature 62762
 *   npc_hof_coagulated_amber           creature 63597
 *   npc_hof_pool_tender                creature 63570
 *   npc_hof_swarmguard                 creature 64916
 *   npc_hof_ambercaller                creature 64917
 *   npc_hof_amber_ridden_mushan        creature 63568
 *   npc_hof_searsting                  creature 63569
 *   spell_hof_searing_slash            spell 125480
 *   spell_hof_amber_volley             spell 126938
 *   spell_hof_frenzied_assault         spell 125900
 *   spell_hof_players_only             spells 122125, 131830, 131842
 *   spell_hof_spare_bots               spells 122005, 122504, 123014, 124089, 124807, 124849, 125508, 125638, 126939
 *
 * DC deltas vs LoA:
 *   * One AI with a table instead of fifteen classes that differ in their timers only. Cones are cast in the direction
 *     the creature had when it began.
 *   * The bleeding of the Slicers takes one blow of the Slicer in six parts. LoA took a third of the attack power,
 *     which is no measure of a creature's strength here.
 *   * A zephyr wanders around the place it was born at, and a Zephyrian has two of them at most. LoA let it run in a
 *     circle of two and a half yards.
 *   * The instructors walk along their waypoints and are at home at the end of them at once: an instructor who is lured
 *     away and gives up goes to his students and not back to Ta'yak.
 *   * Maltik does not vanish for his Unseen Strike. He marks a player and steps in front of them five seconds later;
 *     bots within forty yards take their share, as with Ta'yak.
 *   * The Swarmguard's Aegis really takes the blows for the Ambercaller (MoP's aura 111 does not exist here).
 *   * The volley of the Ambercaller strikes at once. Its missile (126941) would crawl at two and a half yards a second.
 *   * A mushan whose growth has been cut off dies as the raid's kill, with loot.
 *   * Searing Slash is shared between everybody in front of the Searsting; bots within twenty yards of its target count
 *     as if they stood there.
 *   * Kaz'rik only has his quests. LoA's gossip that takes a dampening off the raid is not ported.
 */

#include "Containers.h"
#include "Creature.h"
#include "EventMap.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "ThreatManager.h"
#include "Vehicle.h"
#include "../pandaria_script_helpers.h"
#include "heart_of_fear_dc.h"
#include <algorithm>
#include <list>
#include <unordered_map>
#include <vector>

using namespace HeartOfFear;

namespace
{
enum SwarmSpells : uint32
{
    // Zor'lok's oratium
    SPELL_ARTERIAL_BLEEDING         = 123422,
    SPELL_VITAL_STRIKES             = 123421,
    SPELL_GOUGE_THROAT              = 123434,
    SPELL_SLOW                      = 31589,        // stock
    SPELL_UNDYING_DEVOTION          = 123502,
    SPELL_DISMANTLED_ARMOR          = 123417,
    SPELL_MASS_SPELL_REFLECTION     = 124817,
    SPELL_SHIELD_SLAM               = 124815,
    SPELL_STUNNING_STRIKE           = 123420,
    SPELL_BLURRING_SLASH            = 123437,
    SPELL_RIPOSTE                   = 123436,
    SPELL_MASH_AND_GNASH            = 124809,
    SPELL_JAWBONE_SLAM              = 123490,
    SPELL_GALE_FORCE_WINDS          = 123497,
    SPELL_WINDBURST                 = 123499,
    SPELL_ZEALOUS_RUSH              = 123622,

    // Ta'yak's instructors and their students
    SPELL_WIND_SLASH                = 125716,
    SPELL_SWIFT_STEP                = 125742,
    SPELL_UNDERWHELMING_ASSAULT     = 125728,
    SPELL_WIND_STEP                 = 123180,
    SPELL_WIND_STEP_TELEPORT        = 123175,
    SPELL_OVERWHELMING_ASSAULT      = 123474,
    SPELL_TEMPEST_SLASH             = 122842,
    SPELL_UNSEEN_STRIKE_MARK        = 123017,
    SPELL_UNSEEN_STRIKE_DAMAGE      = 122994,

    // Garalon's terrace
    SPELL_GUST                      = 124072,
    SPELL_SUMMON_ZEPHYR             = 124085,
    SPELL_ZEPHYR                    = 124087,
    SPELL_ZEPHYR_DAMAGE             = 124089,

    // Un'sok's sanctum
    SPELL_BURST                     = 125054,
    SPELL_CARAPACE                  = 126928,
    SPELL_SWARMGUARDS_AEGIS         = 126926,
    SPELL_SEPARATION_ANXIETY        = 126933,
    SPELL_AMBER_VOLLEY              = 126937,
    SPELL_AMBER_VOLLEY_DAMAGE       = 126939,
    SPELL_GRIEVOUS_WHIRL            = 126907,
    SPELL_MORTAL_REND               = 126901,
    SPELL_AMBER_EMANATION           = 125426,
    SPELL_AMBER_INFUSION            = 125432,
    SPELL_SLAM                      = 125081,
    SPELL_AMBER_SPEW                = 125069,
    SPELL_SEARING_SLASH             = 125480,
    SPELL_BURNING_STING             = 125490,

    // Shek'zeer's room
    SPELL_CRY_HAVOC                 = 125907,
    SPELL_FRENZIED_ASSAULT          = 125900,
    SPELL_TOXIC_HIVEBOMB            = 125865
};

enum SwarmEvents
{
    // 1 and up are the lines of the creature's table
    EVENT_FIRST_LINE                = 1,

    EVENT_WIND_STEP                 = 100,
    EVENT_WIND_STEP_TELEPORT,
    EVENT_OVERWHELMING_ASSAULT,
    EVENT_TEMPEST_SLASH,
    EVENT_UNSEEN_STRIKE,
    EVENT_STRIKE,

    EVENT_AEGIS,
    EVENT_CARAPACE,
    EVENT_CHECK_DISTANCE,
    EVENT_AMBER_INFUSION,
    EVENT_SLAM,
    EVENT_AMBER_SPEW,
    EVENT_SEARING_SLASH,
    EVENT_BURNING_STING
};

enum TerraceTexts
{
    TALK_TERRACE_FIRST              = 0,
    TALK_TERRACE_SECOND             = 1,
    TALK_CALLS_GARALON              = 2,
    TALK_GARALON_FIGHTS             = 3,
    TALK_GARALON_DEAD               = 4
};

uint32 const PointWay = 1;
uint32 const PointAway = 2;

// Whom a line of the table is meant for.
enum SwarmTarget
{
    AT_SELF,
    AT_VICTIM,
    AT_VICTIM_AHEAD,                                // a cone that keeps its direction
    AT_RANDOM,                                      // tanks last
    AT_RANDOM_AHEAD,
    AT_CASTER                                       // somebody with mana; nobody, no cast
};

struct SwarmSpell
{
    uint32 SpellId;
    SwarmTarget Target;
    Milliseconds FirstMin;
    Milliseconds FirstMax;
    Milliseconds RepeatMin;
    Milliseconds RepeatMax;
    bool HeroicOnly = false;
    int32 BelowPct = 100;                           // only once the creature has less health than this
};

using SwarmTable = std::unordered_map<uint32, std::vector<SwarmSpell>>;

SwarmTable const& GetSwarmTable()
{
    static SwarmTable const table = []
    {
        SwarmSpell const slow = { SPELL_SLOW, AT_CASTER, 3s, 3s, 40s, 40s, true };
        SwarmSpell const gnash = { SPELL_MASH_AND_GNASH, AT_SELF, 4500ms, 14s, 4500ms, 14s };

        SwarmTable lines;
        lines[NPC_KORTHIK_SLICER] =
        {
            { SPELL_ARTERIAL_BLEEDING, AT_VICTIM, 5s, 5s, 20s, 20s },
            { SPELL_VITAL_STRIKES, AT_SELF, 12s, 12s, 20s, 20s },
            { SPELL_GOUGE_THROAT, AT_CASTER, 12s, 12s, 16s, 16s, false, 80 },
            slow
        };
        lines[NPC_KORTHIK_EXTREMIST] =
        {
            { SPELL_UNDYING_DEVOTION, AT_SELF, 5s, 5s, 20s, 20s },
            slow
        };
        lines[NPC_SRATHIK_SHIELD_MASTER] =
        {
            { SPELL_DISMANTLED_ARMOR, AT_VICTIM, 12s, 12s, 40s, 40s },
            { SPELL_MASS_SPELL_REFLECTION, AT_SELF, 19s, 19s, 40s, 40s },
            { SPELL_SHIELD_SLAM, AT_VICTIM, 26s, 26s, 40s, 40s },
            { SPELL_STUNNING_STRIKE, AT_VICTIM, 35s, 35s, 40s, 40s },
            slow
        };
        lines[NPC_SETTHIK_SWIFTBLADE] =
        {
            { SPELL_BLURRING_SLASH, AT_VICTIM, 7s, 7s, 22s, 22s },
            { SPELL_RIPOSTE, AT_VICTIM, 12s, 12s, 22s, 22s },
            slow
        };
        lines[NPC_ENSLAVED_BONESMASHER] =
        {
            { SPELL_JAWBONE_SLAM, AT_VICTIM_AHEAD, 7s, 28s, 12500ms, 32s },
            { SPELL_SLOW, AT_CASTER, 3s, 15s, 3s, 15s, true }
        };
        lines[NPC_SETTHIK_FANATIC] =
        {
            { SPELL_GALE_FORCE_WINDS, AT_RANDOM, 7s, 27s, 7s, 27s },
            { SPELL_WINDBURST, AT_RANDOM, 15s, 25s, 17s, 28500ms },
            { SPELL_SLOW, AT_CASTER, 3s, 3s, 3s, 15s, true }
        };
        lines[NPC_ZARTHIK_ZEALOT] =
        {
            { SPELL_ZEALOUS_RUSH, AT_RANDOM, 7s, 7s, 22s, 22s },
            slow
        };
        lines[NPC_ZARTHIK_SUPPLICANT] = { gnash };
        lines[NPC_ZARTHIK_SUPPLICANT_2] = { gnash };
        lines[NPC_ZARTHIK_SUPPLICANT_3] = { gnash };

        lines[NPC_SETTHIK_TEMPEST] = { { SPELL_WIND_SLASH, AT_RANDOM, 4s, 25s, 4s, 25s } };
        lines[NPC_SETTHIK_GALESLICER] = { { SPELL_SWIFT_STEP, AT_RANDOM, 4s, 22s, 5500ms, 28500ms } };
        lines[NPC_KORTHIK_SWARMER] = { { SPELL_UNDERWHELMING_ASSAULT, AT_VICTIM, 4s, 8s, 8s, 16s } };

        lines[NPC_SETTHIK_GUSTWING] = { { SPELL_GUST, AT_RANDOM_AHEAD, 3s, 20s, 7500ms, 32s } };
        lines[NPC_SETTHIK_ZEPHYRIAN] = { { SPELL_SUMMON_ZEPHYR, AT_SELF, 4s, 25s, 11500ms, 42s } };

        lines[NPC_KORTHIK_FLESHRENDER] =
        {
            { SPELL_MORTAL_REND, AT_VICTIM, 5s, 9s, 5s, 9s },
            { SPELL_GRIEVOUS_WHIRL, AT_SELF, 12s, 18s, 19s, 27s }
        };

        lines[NPC_KORTHIK_WARSINGER] =
        {
            { SPELL_CRY_HAVOC, AT_SELF, 5s, 9s, 15s, 20s },
            { SPELL_FRENZIED_ASSAULT, AT_VICTIM, 8s, 16s, 14s, 22s }
        };
        lines[NPC_ZARTHIK_AUGURER] = { { SPELL_TOXIC_HIVEBOMB, AT_RANDOM, 8s, 16s, 8s, 16s } };
        return lines;
    }();

    return table;
}

std::vector<SwarmSpell> const& SpellsOf(uint32 entry)
{
    static std::vector<SwarmSpell> const none;
    auto const itr = GetSwarmTable().find(entry);
    return itr != GetSwarmTable().end() ? itr->second : none;
}

// Ta'yak has a word for each of his students.
void TellTayak(Creature* me)
{
    if (InstanceScript* instance = me->GetInstanceScript())
        DCPandariaHOF::SendAction(instance->GetCreature(DATA_TAYAK_BOSS), ACTION_STUDENT_DIED);
}

std::list<Creature*> CreaturesNear(Creature const* center, uint32 entry, float radius)
{
    std::list<Creature*> creatures;
    center->GetCreatureListWithEntryInGrid(creatures, entry, radius);
    return creatures;
}

bool HasAliveNear(Creature const* center, uint32 entry, float radius)
{
    std::list<Creature*> const creatures = CreaturesNear(center, entry, radius);
    return std::any_of(creatures.begin(), creatures.end(), [](Creature const* creature)
    {
        return creature->IsAlive();
    });
}

// Trash that fights with timed spells and blows.
struct SwarmAI : public ScriptedAI
{
    SwarmAI(Creature* creature) : ScriptedAI(creature), _summons(creature) { }

    void Reset() override
    {
        _events.Reset();
        _summons.DespawnAll();
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
        summon->SetFaction(me->GetFaction());
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _events.Reset();
        _summons.DespawnAll();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (_aim.IsRunning(me) || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    virtual void ExecuteEvent(uint32 eventId) = 0;

    // Calls the partner of a pair to the fight.
    void CallPartner(uint32 entry, Unit* enemy)
    {
        for (Creature* creature : CreaturesNear(me, entry, 50.0f))
            if (creature->IsAlive() && !creature->IsInCombat() && !creature->IsInEvadeMode())
                creature->AI()->AttackStart(enemy);
    }

    EventMap _events;
    SummonList _summons;
    DCPandariaHOF::AimedCast _aim;
};
}

// The swarm: each creature fights with the lines the table has for it.
struct npc_hof_swarm : public SwarmAI
{
    npc_hof_swarm(Creature* creature) : SwarmAI(creature), _spells(SpellsOf(creature->GetEntry())) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        for (std::size_t i = 0; i < _spells.size(); ++i)
            if (!_spells[i].HeroicOnly || IsHeroic())
                _events.ScheduleEvent(EVENT_FIRST_LINE + uint32(i), _spells[i].FirstMin, _spells[i].FirstMax);
    }

    void JustDied(Unit* killer) override
    {
        SwarmAI::JustDied(killer);
        switch (me->GetEntry())
        {
            case NPC_SETTHIK_GALESLICER:
            case NPC_KORTHIK_SILENTWING:
            case NPC_KORTHIK_SWARMER:
            case NPC_SETTHIK_TEMPEST:
                TellTayak(me);
                break;
            default:
                break;
        }
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        SwarmSpell const& line = _spells[eventId - EVENT_FIRST_LINE];
        if (line.BelowPct < 100 && !me->HealthBelowPct(line.BelowPct))
        {
            _events.ScheduleEvent(eventId, 2s);
            return;
        }

        _events.ScheduleEvent(eventId, line.RepeatMin, line.RepeatMax);
        Cast(line);
    }

private:
    void Cast(SwarmSpell const& line)
    {
        // Two zephyrs are enough for one of them.
        if (line.SpellId == SPELL_SUMMON_ZEPHYR && _summons.size() >= 2)
            return;

        switch (line.Target)
        {
            case AT_SELF:
                DoCastSelf(line.SpellId);
                break;
            case AT_VICTIM:
                CastAt(me->GetVictim(), line.SpellId);
                break;
            case AT_RANDOM:
                CastAt(DCPandariaHOF::PickVictim(me, 40.0f), line.SpellId);
                break;
            case AT_CASTER:
                CastAt(PickCaster(), line.SpellId);
                break;
            case AT_VICTIM_AHEAD:
                if (Unit* victim = me->GetVictim())
                    _aim.Start(me, victim, line.SpellId);
                break;
            case AT_RANDOM_AHEAD:
                if (Player* target = DCPandariaHOF::PickVictim(me, 15.0f))
                    _aim.Start(me, target, line.SpellId);
                break;
            default:
                break;
        }
    }

    void CastAt(Unit* target, uint32 spellId)
    {
        if (!target)
            return;

        if (spellId != SPELL_ARTERIAL_BLEEDING)
        {
            DoCast(target, spellId);
            return;
        }

        int32 const wound = std::max<int32>(1, int32(me->CalculateDamage(BASE_ATTACK, false, true) / 6));
        me->CastCustomSpell(target, spellId, &wound, nullptr, nullptr, true);
    }

    Unit* PickCaster()
    {
        std::vector<Player*> players = DCPandariaHOF::PickVictims(me, 30.0f, MAXRAIDSIZE);
        std::erase_if(players, [](Player const* player) { return player->getPowerType() != POWER_MANA; });
        return players.empty() ? nullptr : players.front();
    }

    std::vector<SwarmSpell> const& _spells;
};

// 63599 - Zephyr: a small whirlwind around the place it was born at
struct npc_hof_zephyr : public ScriptedAI
{
    npc_hof_zephyr(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        DCPandariaHOF::MakeProp(me);
        DoCastSelf(SPELL_ZEPHYR, true);
        me->GetMotionMaster()->MoveRandom(2.5f);
        me->DespawnOrUnsummon(30s);
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }
    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};

namespace
{
// The way of an instructor from the hall to the students in one of the four side rooms.
struct Lesson
{
    uint32 Instructor;
    uint32 Student;
    std::vector<Position> Way;
};

std::vector<Lesson> const& GetLessons()
{
    static std::vector<Lesson> const lessons =
    {
        { NPC_INSTRUCTOR_KLITHAK, NPC_SETTHIK_GALESLICER,
            { { -2104.61f, 300.10f, 422.16f, 0.0f }, { -2109.17f, 304.02f, 421.00f, 0.0f },
              { -2118.90f, 336.95f, 420.90f, 0.0f }, { -2068.38f, 337.35f, 420.39f, 0.0f } } },
        { NPC_INSTRUCTOR_MALTIK, NPC_KORTHIK_SILENTWING,
            { { -2104.61f, 300.10f, 422.16f, 0.0f }, { -2109.17f, 304.02f, 421.00f, 0.0f },
              { -2118.90f, 336.95f, 420.90f, 0.0f }, { -2169.81f, 337.27f, 420.39f, 3.14f } } },
        { NPC_INSTRUCTOR_TAKTHOK, NPC_KORTHIK_SWARMER,
            { { -2104.54f, 259.20f, 422.16f, 0.0f }, { -2109.10f, 252.33f, 421.02f, 0.0f },
              { -2118.84f, 226.58f, 420.90f, 0.0f }, { -2068.45f, 225.54f, 420.39f, 0.0f } } },
        { NPC_INSTRUCTOR_ZARIK, NPC_SETTHIK_TEMPEST,
            { { -2104.54f, 259.20f, 422.16f, 0.0f }, { -2109.10f, 252.33f, 421.02f, 0.0f },
              { -2118.84f, 226.58f, 420.90f, 0.0f }, { -2169.81f, 225.26f, 420.39f, 3.14f } } }
    };

    return lessons;
}

Lesson const* LessonOf(uint32 entry)
{
    for (Lesson const& lesson : GetLessons())
        if (lesson.Instructor == entry)
            return &lesson;

    return nullptr;
}
}

// 64338 Kli'thak, 64339 Tak'thok, 64340 Maltik, 64341 Zarik - each knows one of Ta'yak's techniques
struct npc_hof_instructor : public SwarmAI
{
    npc_hof_instructor(Creature* creature) : SwarmAI(creature), _lesson(LessonOf(creature->GetEntry())) { }

    void Reset() override
    {
        SwarmAI::Reset();
        _marked.Clear();
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_INSTRUCTORS_GO || !_lesson || _stop || me->IsInCombat())
            return;

        // The end of the way is home from now on. A fight on the way ends there as well.
        me->SetHomePosition(_lesson->Way.back());
        _stop = 0;
        Walk();
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != POINT_MOTION_TYPE || pointId != PointWay || !_lesson || me->IsInCombat())
            return;

        if (++_stop < _lesson->Way.size())
            _goesOn = true;
    }

    void JustEngagedWith(Unit* who) override
    {
        _goesOn = false;
        switch (me->GetEntry())
        {
            case NPC_INSTRUCTOR_KLITHAK:
                _events.ScheduleEvent(EVENT_WIND_STEP, 7s);
                _events.ScheduleEvent(EVENT_WIND_STEP_TELEPORT, 15s);
                break;
            case NPC_INSTRUCTOR_TAKTHOK:
                _events.ScheduleEvent(EVENT_OVERWHELMING_ASSAULT, 4s);
                break;
            case NPC_INSTRUCTOR_MALTIK:
                _events.ScheduleEvent(EVENT_UNSEEN_STRIKE, 18500ms, 21500ms);
                break;
            case NPC_INSTRUCTOR_ZARIK:
                _events.ScheduleEvent(EVENT_TEMPEST_SLASH, 9500ms, 11s);
                break;
            default:
                break;
        }

        if (!_lesson || !who)
            return;

        for (Creature* student : CreaturesNear(me, _lesson->Student, 100.0f))
            if (student->IsAlive() && !student->IsInCombat() && !student->IsInEvadeMode())
                student->AI()->AttackStart(who);
    }

    void JustSummoned(Creature* summon) override
    {
        SwarmAI::JustSummoned(summon);
        if (summon->GetEntry() == NPC_TEMPEST_STALKER)
            summon->GetMotionMaster()->MovePoint(PointWay, _slashPlace, FORCED_MOVEMENT_NONE, 10.0f);
    }

    void JustDied(Unit* killer) override
    {
        SwarmAI::JustDied(killer);
        TellTayak(me);
    }

    // The marked player, for the script of the strike.
    ObjectGuid GetGUID(int32 /*id*/) const override
    {
        return _marked;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_goesOn && !me->IsInCombat())
        {
            _goesOn = false;
            Walk();
        }

        SwarmAI::UpdateAI(diff);
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_WIND_STEP:
                if (Unit* victim = me->GetVictim())
                    me->AddAura(DCPandariaHOF::SpellFor(me, SPELL_WIND_STEP), victim);
                _events.ScheduleEvent(EVENT_WIND_STEP, 18s, 29s);
                break;
            case EVENT_WIND_STEP_TELEPORT:
                if (Player* target = DCPandariaHOF::PickVictim(me, 40.0f))
                    DoCast(target, SPELL_WIND_STEP_TELEPORT, true);
                _events.ScheduleEvent(EVENT_WIND_STEP_TELEPORT, 16s);
                break;
            case EVENT_OVERWHELMING_ASSAULT:
                DCPandariaHOF::CastGrowingBlow(me, me->GetVictim(), SPELL_OVERWHELMING_ASSAULT);
                _events.ScheduleEvent(EVENT_OVERWHELMING_ASSAULT, 22s);
                break;
            case EVENT_TEMPEST_SLASH:
                if (_summons.size() < 3)
                    if (Player* target = DCPandariaHOF::PickVictim(me, 80.0f))
                    {
                        _slashPlace = target->GetPosition();
                        _aim.Start(me, target, SPELL_TEMPEST_SLASH);
                    }
                _events.ScheduleEvent(EVENT_TEMPEST_SLASH, 14500ms, 16500ms);
                break;
            case EVENT_UNSEEN_STRIKE:
                if (Player* target = DCPandariaHOF::PickVictim(me, 60.0f))
                {
                    _marked = target->GetGUID();
                    DCPandariaHOF::HoldAura(me, target, SPELL_UNSEEN_STRIKE_MARK, 5s);
                    _events.ScheduleEvent(EVENT_STRIKE, 5s);
                }
                _events.ScheduleEvent(EVENT_UNSEEN_STRIKE, 53s, 61s);
                break;
            case EVENT_STRIKE:
                if (Player* target = ObjectAccessor::GetPlayer(*me, _marked))
                    if (target->IsAlive() && target->IsWithinDist2d(me, 60.0f))
                    {
                        Position const place = DCPandariaHOF::PointFrom(*target, 3.0f, target->GetAngle(me));
                        me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ() + 0.3f,
                            place.GetAbsoluteAngle(*target));
                        DCPandariaHOF::FaceNow(me, target);
                        DoCastSelf(SPELL_UNSEEN_STRIKE_DAMAGE, true);
                    }
                _marked.Clear();
                break;
            default:
                break;
        }
    }

private:
    void Walk()
    {
        Position place = _lesson->Way[_stop];
        // The last stop is where he will stand; on the way they do not walk in each other's steps.
        if (_stop + 1 < _lesson->Way.size())
        {
            place.m_positionX += frand(-3.0f, 3.0f);
            place.m_positionY += frand(-3.0f, 3.0f);
        }

        me->SetWalk(false);
        me->GetMotionMaster()->MovePoint(PointWay, place);
    }

    Lesson const* const _lesson;
    std::size_t _stop = 0;
    bool _goesOn = false;
    ObjectGuid _marked;
    Position _slashPlace;
};

// 65501 - Wind Lord Mel'jarak over Garalon's terrace: watches his soldiers fight and calls Garalon when they have
// fallen
struct npc_meljarak_on_terrace : public ScriptedAI
{
    npc_meljarak_on_terrace(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }
    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        if (_step >= STEP_LEAVES)
            return;

        if (action == ACTION_GARALON_FIGHTS)
            DCPandaria::SayIfText(me, TALK_GARALON_FIGHTS);
        else if (action == ACTION_GARALON_DEAD)
        {
            DCPandaria::SayIfText(me, TALK_GARALON_DEAD);
            _step = STEP_LEAVES;
            _timer = 0;
        }
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == PointAway)
            me->DespawnOrUnsummon(100ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_instance)
            return;

        _timer += diff;
        switch (_step)
        {
            case STEP_WAITS:
                if (!Tick())
                    return;

                if (_instance->GetBossState(DATA_GARALON) == DONE)
                    me->DespawnOrUnsummon();
                else if (_instance->GetData(DATA_GARALON_EVENT) == DONE)
                    _step = STEP_WATCHES;
                else if (HasSoldier(true))
                {
                    DCPandaria::SayIfText(me, TALK_TERRACE_FIRST);
                    _step = STEP_SPEAKS;
                }
                // They have fallen before a restart of the server: somebody is here, and none of them has shown up.
                else if (HasSoldier(false) || DCPandariaHOF::GetFighters(me->GetMap(), *me, 100.0f).empty())
                    _emptyChecks = 0;
                else if (++_emptyChecks >= 10)
                    _step = STEP_COUNTS;
                break;
            case STEP_SPEAKS:
                if (_timer < 5000)
                    return;

                DCPandaria::SayIfText(me, TALK_TERRACE_SECOND);
                _step = STEP_COUNTS;
                _timer = 0;
                break;
            case STEP_COUNTS:
                if (!Tick() || HasSoldier(false))
                    return;

                DCPandaria::SayIfText(me, TALK_CALLS_GARALON);
                _instance->SetData(DATA_GARALON_EVENT, DONE);
                _step = STEP_WATCHES;
                FlyOn(PointWay, 50.0f);
                break;
            case STEP_LEAVES:
                if (_timer < 3000)
                    return;

                _step = STEP_GONE;
                FlyOn(PointAway, 100.0f);
                me->DespawnOrUnsummon(12s);
                break;
            default:
                break;
        }
    }

private:
    enum TerraceStep
    {
        STEP_WAITS,                                 // for the first fight on the terrace
        STEP_SPEAKS,
        STEP_COUNTS,                                // the soldiers who still live
        STEP_WATCHES,                               // Garalon's fight
        STEP_LEAVES,
        STEP_GONE
    };

    bool Tick()
    {
        if (_timer < 1500)
            return false;

        _timer = 0;
        return true;
    }

    bool HasSoldier(bool fighting) const
    {
        std::list<Creature*> soldiers;
        me->GetCreatureListWithEntryInGrid(soldiers, std::vector<uint32>{ NPC_SETTHIK_GUSTWING, NPC_SETTHIK_ZEPHYRIAN },
            120.0f);
        return std::any_of(soldiers.begin(), soldiers.end(), [fighting](Creature const* soldier)
        {
            return soldier->IsAlive() && (!fighting || soldier->IsInCombat());
        });
    }

    void FlyOn(uint32 pointId, float dist)
    {
        me->GetMotionMaster()->MovePoint(pointId, DCPandariaHOF::PointFrom(*me, dist, me->GetOrientation()),
            FORCED_MOVEMENT_NONE, 14.0f, false);
    }

    InstanceScript* const _instance;
    TerraceStep _step = STEP_WAITS;
    uint32 _timer = 0;
    uint32 _emptyChecks = 0;
};

// 62762 - Amber Pool Stalker: amber comes out of the pools as long as somebody tends them
struct npc_hof_amber_pool : public ScriptedAI
{
    npc_hof_amber_pool(Creature* creature) : ScriptedAI(creature), _summons(creature), _pause(urand(2000, 6000))
    {
        me->SetReactState(REACT_PASSIVE);
        // Nobody can kill it and it never goes home: its volleys must not hold the players in combat.
        me->SetIsCombatDisallowed(true);
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }
    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_pause > diff)
        {
            _pause -= diff;
            return;
        }

        _pause = urand(8000, 12000);
        InstanceScript* instance = me->GetInstanceScript();
        if (!instance || instance->GetBossState(DATA_UNSOK) == IN_PROGRESS || _summons.size() >= 2)
            return;

        if (!HasAliveNear(me, NPC_SRATHIK_POOL_TENDER, 75.0f))
            return;

        me->SummonCreature(NPC_COAGULATED_AMBER, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 0.5f,
            me->GetOrientation(), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30 * IN_MILLISECONDS);
    }

private:
    SummonList _summons;
    uint32 _pause;
};

// 63597 - Coagulated Amber: flows from one pool to another and seeps away there
struct npc_hof_coagulated_amber : public SwarmAI
{
    npc_hof_coagulated_amber(Creature* creature) : SwarmAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_FIRST_LINE, 4s);
    }

    // Nothing to go home to: what is left of it is gone.
    void JustReachedHome() override
    {
        me->DespawnOrUnsummon(1s);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == PointAway && !me->IsInCombat())
            me->DespawnOrUnsummon(100ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_started && !me->IsInCombat())
        {
            _started = true;
            Flow();
        }

        SwarmAI::UpdateAI(diff);
    }

protected:
    void ExecuteEvent(uint32 /*eventId*/) override
    {
        DoCastSelf(SPELL_BURST, true);
        _events.ScheduleEvent(EVENT_FIRST_LINE, 22s);
    }

private:
    void Flow()
    {
        std::list<Creature*> pools = CreaturesNear(me, NPC_AMBER_POOL_STALKER, 200.0f);
        pools.remove_if([this](Creature const* pool) { return me->IsWithinDist2d(pool, 15.0f); });
        if (pools.empty())
        {
            me->DespawnOrUnsummon(30s);
            return;
        }

        me->SetWalk(true);
        me->GetMotionMaster()->MovePoint(PointAway, *Acore::Containers::SelectRandomContainerElement(pools),
            FORCED_MOVEMENT_NONE, 4.5f);
    }

    bool _started = false;
};

// 63570 - Sra'thik Pool-Tender
struct npc_hof_pool_tender : public SwarmAI
{
    npc_hof_pool_tender(Creature* creature) : SwarmAI(creature) { }

    void Reset() override
    {
        SwarmAI::Reset();
        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_SPELL_CHANNEL_OMNI);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
        DoCastSelf(SPELL_AMBER_EMANATION, true);
        _events.ScheduleEvent(EVENT_AMBER_INFUSION, 10s, 19s);
    }

protected:
    void ExecuteEvent(uint32 /*eventId*/) override
    {
        // The worst wounded of the others. Whoever is well needs no amber.
        Creature* wounded = nullptr;
        for (Creature* tender : CreaturesNear(me, NPC_SRATHIK_POOL_TENDER, 50.0f))
            if (tender != me && tender->IsAlive() && tender->HealthBelowPct(95)
                && (!wounded || tender->GetHealthPct() < wounded->GetHealthPct()))
                wounded = tender;

        if (wounded)
            DoCast(wounded, SPELL_AMBER_INFUSION);
        _events.ScheduleEvent(EVENT_AMBER_INFUSION, 10s, 19s);
    }
};

// 64916 - Kor'thik Swarmguard: stands before his Ambercaller, and rages if he is led away from it
struct npc_hof_swarmguard : public SwarmAI
{
    npc_hof_swarmguard(Creature* creature) : SwarmAI(creature) { }

    void JustEngagedWith(Unit* who) override
    {
        _ward.Clear();
        if (Creature* caller = me->FindNearestCreature(NPC_SRATHIK_AMBERCALLER, 50.0f, true))
            _ward = caller->GetGUID();

        _events.ScheduleEvent(EVENT_CARAPACE, 10s, 19s);
        _events.ScheduleEvent(EVENT_AEGIS, 9s, 19s);
        _events.ScheduleEvent(EVENT_CHECK_DISTANCE, 1s);
        CallPartner(NPC_SRATHIK_AMBERCALLER, who);
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        Creature* ward = ObjectAccessor::GetCreature(*me, _ward);
        if (ward && !ward->IsAlive())
            ward = nullptr;

        switch (eventId)
        {
            case EVENT_CARAPACE:
                DoCastSelf(SPELL_CARAPACE);
                _events.ScheduleEvent(EVENT_CARAPACE, 19s, 29s);
                break;
            case EVENT_AEGIS:
                if (ward)
                    DoCast(ward, SPELL_SWARMGUARDS_AEGIS);
                break;
            case EVENT_CHECK_DISTANCE:
                if (!ward)
                {
                    me->RemoveAurasDueToSpell(SPELL_SEPARATION_ANXIETY);
                    break;
                }
                if (!me->IsWithinDist2d(ward, 15.0f))
                    DoCastSelf(SPELL_SEPARATION_ANXIETY, true);
                else
                    me->RemoveAurasDueToSpell(SPELL_SEPARATION_ANXIETY);
                _events.ScheduleEvent(EVENT_CHECK_DISTANCE, 1s);
                break;
            default:
                break;
        }
    }

private:
    ObjectGuid _ward;
};

// 64917 - Sra'thik Ambercaller: calls amber down on the raid as long as he stands
struct npc_hof_ambercaller : public SwarmAI
{
    npc_hof_ambercaller(Creature* creature) : SwarmAI(creature)
    {
        me->SetCombatMovement(false);
    }

    void JustEngagedWith(Unit* who) override
    {
        _events.ScheduleEvent(EVENT_FIRST_LINE, 500ms);
        CallPartner(NPC_KORTHIK_SWARMGUARD, who);
    }

    // The aegis turns spells away by itself; blows and shots are handed to the guard here.
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damageType,
        SpellSchoolMask schoolMask) override
    {
        if (!attacker || damageType == DOT || !damage)
            return;

        Aura* aegis = me->GetAura(SPELL_SWARMGUARDS_AEGIS);
        Unit* guard = aegis ? aegis->GetCaster() : nullptr;
        if (!guard || guard == me || !guard->IsAlive())
            return;

        Unit::DealDamage(attacker, guard, damage, nullptr, DIRECT_DAMAGE, schoolMask, nullptr, false);
        damage = 0;
    }

protected:
    void ExecuteEvent(uint32 /*eventId*/) override
    {
        // A stun or a knock gives some seconds of peace. A kick does nothing: the spell has no prevention type.
        DoCastSelf(SPELL_AMBER_VOLLEY);
        _events.ScheduleEvent(EVENT_FIRST_LINE, 6s);
    }
};

// 63568 - Amber-Ridden Mushan: four growths of amber ride on it. It lives as long as they do.
struct npc_hof_amber_ridden_mushan : public SwarmAI
{
    npc_hof_amber_ridden_mushan(Creature* creature) : SwarmAI(creature) { }

    void Reset() override
    {
        SwarmAI::Reset();
        _growthCut = false;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        for (int8 seat = 0; seat < 4; ++seat)
            if (Creature* growth = me->SummonCreature(NPC_AMBER_GROWTH, me->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN))
            {
                growth->SetReactState(REACT_PASSIVE);
                if (me->GetVehicleKit())
                    growth->EnterVehicle(me, seat);
                growth->AttackStop();
            }

        _events.ScheduleEvent(EVENT_SLAM, 8s);
        _events.ScheduleEvent(EVENT_AMBER_SPEW, 6s, 12s);
    }

    void SummonedCreatureDies(Creature* summon, Unit* killer) override
    {
        if (summon->GetEntry() != NPC_AMBER_GROWTH || _growthCut)
            return;

        // Whoever only fought the amber has a right to the prey as well.
        _growthCut = true;
        if (killer && !me->hasLootRecipient())
            me->SetLootRecipient(killer);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_growthCut && me->IsAlive())
        {
            DCPandariaHOF::KillForPlayers(me);
            return;
        }

        SwarmAI::UpdateAI(diff);
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_SLAM)
        {
            DoCastSelf(SPELL_SLAM);
            _events.ScheduleEvent(EVENT_SLAM, 16s);
            return;
        }

        if (Player* target = DCPandariaHOF::PickVictim(me, 60.0f))
            _aim.Start(me, target, SPELL_AMBER_SPEW);
        _events.ScheduleEvent(EVENT_AMBER_SPEW, 16s, 22s);
    }

private:
    bool _growthCut = false;
};

// 63569 - Amber Searsting
struct npc_hof_searsting : public SwarmAI
{
    npc_hof_searsting(Creature* creature) : SwarmAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_SEARING_SLASH, 5s, 9s);
        _events.ScheduleEvent(EVENT_BURNING_STING, 8s, 16s);
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_BURNING_STING)
        {
            DoCastVictim(SPELL_BURNING_STING);
            _events.ScheduleEvent(EVENT_BURNING_STING, 16s, 22s);
            return;
        }

        if (Unit* victim = me->GetVictim())
            _aim.Start(me, victim, SPELL_SEARING_SLASH);
        _events.ScheduleEvent(EVENT_SEARING_SLASH, 5s, 9s);
    }
};

// 125480 - Searing Slash: everybody in front of the Searsting takes a part
class spell_hof_searing_slash : public SpellScript
{
    PrepareSpellScript(spell_hof_searing_slash);

    void ShareOut(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            return !target->IsPlayer() || target->ToPlayer()->IsCharmed();
        });

        if (Unit* victim = GetCaster()->GetVictim())
            for (Player* player : DCPandariaHOF::GetFighters(victim->GetMap(), *victim, 20.0f))
                if (DCPandariaHOF::IsBot(player) && !player->IsCharmed()
                    && std::find(targets.begin(), targets.end(), player) == targets.end())
                    targets.push_back(player);

        _shares = targets.size();
    }

    void TakeShare(SpellEffIndex /*effIndex*/)
    {
        int32 const share = GetHitDamage() / int32(std::max<std::size_t>(1, _shares));
        SetHitDamage(DCPandariaHOF::SpareBot(GetHitUnit(), share, 60));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_hof_searing_slash::ShareOut, EFFECT_0,
            TARGET_UNIT_CONE_ENEMY_104);
        OnEffectHitTarget += SpellEffectFn(spell_hof_searing_slash::TakeShare, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }

    std::size_t _shares = 0;
};

// 126938 - Amber Volley: the volley comes down on the chosen player at once
class spell_hof_amber_volley : public SpellScript
{
    PrepareSpellScript(spell_hof_amber_volley);

    void Strike(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        if (Unit* target = GetHitUnit())
            GetCaster()->CastSpell(target, SPELL_AMBER_VOLLEY_DAMAGE, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_hof_amber_volley::Strike, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 125900 - Frenzied Assault: the blows go to whom the warsinger fights, not to the warsinger
class spell_hof_frenzied_assault : public AuraScript
{
    PrepareAuraScript(spell_hof_frenzied_assault);

    void Strike(AuraEffect const* effect)
    {
        PreventDefaultAction();
        Unit* caster = GetCaster();
        Unit* victim = caster ? caster->GetVictim() : nullptr;
        if (victim && caster->IsWithinMeleeRange(victim))
            caster->CastSpell(victim, GetSpellInfo()->Effects[effect->GetEffIndex()].TriggerSpell, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_hof_frenzied_assault::Strike, EFFECT_1,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// Area spells of triggers and props that MoP aims with conditions (target 7): only living players on the raid's side
class spell_hof_players_only : public SpellScript
{
    PrepareSpellScript(spell_hof_players_only);

    void KeepPlayers(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            Player const* player = target->ToPlayer();
            return !player || !player->IsAlive() || player->IsCharmed();
        });
    }

    void SpareBots()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(DCPandariaHOF::SpareBot(target, GetHitDamage(), 40));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_hof_players_only::KeepPlayers, EFFECT_ALL,
            TARGET_UNIT_SRC_AREA_ENTRY);
        OnHit += SpellHitFn(spell_hof_players_only::SpareBots);
    }
};

// Damage a player walks away from. Bots stay, and pay with a part of their health at most.
class spell_hof_spare_bots : public SpellScript
{
    PrepareSpellScript(spell_hof_spare_bots);

    void SpareBots()
    {
        // The zephyrs strike twice a second.
        int32 const maxPct = GetSpellInfo()->Id == SPELL_ZEPHYR_DAMAGE ? 5 : 30;
        if (Unit* target = GetHitUnit())
            SetHitDamage(DCPandariaHOF::SpareBot(target, GetHitDamage(), maxPct));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_hof_spare_bots::SpareBots);
    }
};

void AddSC_heart_of_fear_dc()
{
    RegisterHOFCreatureAI(npc_hof_swarm);
    RegisterHOFCreatureAI(npc_hof_zephyr);
    RegisterHOFCreatureAI(npc_hof_instructor);
    RegisterHOFCreatureAI(npc_meljarak_on_terrace);
    RegisterHOFCreatureAI(npc_hof_amber_pool);
    RegisterHOFCreatureAI(npc_hof_coagulated_amber);
    RegisterHOFCreatureAI(npc_hof_pool_tender);
    RegisterHOFCreatureAI(npc_hof_swarmguard);
    RegisterHOFCreatureAI(npc_hof_ambercaller);
    RegisterHOFCreatureAI(npc_hof_amber_ridden_mushan);
    RegisterHOFCreatureAI(npc_hof_searsting);
    RegisterSpellScript(spell_hof_searing_slash);
    RegisterSpellScript(spell_hof_amber_volley);
    RegisterSpellScript(spell_hof_frenzied_assault);
    RegisterSpellScript(spell_hof_players_only);
    RegisterSpellScript(spell_hof_spare_bots);
}
