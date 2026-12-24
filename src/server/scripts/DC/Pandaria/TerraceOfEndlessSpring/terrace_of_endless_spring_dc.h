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
 * Terrace of Endless Spring (map 996): ids, the AI factories and the small helpers the files of the raid share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/TerraceOfEndlessSpring/terrace_of_endless_spring.h at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 * Four difficulties: 10, 25, 10 heroic, 25 heroic. The Raid Finder, Flex and achievement parts are not ported.
 *
 * Spells whose numbers differ between the difficulties have one id per difficulty here (spelldifficulty_dbc). A cast of
 * the MoP id picks the right one by itself; everything that looks at an aura has to ask for the running id. That is
 * what DCPandariaTES::SpellFor and the functions built on it are for.
 */

#ifndef DEF_TERRACE_OF_ENDLESS_SPRING_DC_H
#define DEF_TERRACE_OF_ENDLESS_SPRING_DC_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "Position.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "WorldSession.h"
#include <algorithm>
#include <cmath>
#include <vector>

namespace TerraceOfEndlessSpring
{
#define TESScriptName "instance_terrace_of_endless_spring"
constexpr char const* DataHeader = "TES";

uint32 const EncounterCount = 4;
uint32 const MapTerraceOfEndlessSpring = 996;

enum TESDataTypes
{
    // Encounters, in the order of the raid
    DATA_PROTECTORS             = 0,
    DATA_TSULONG                = 1,
    DATA_LEI_SHI                = 2,
    DATA_SHA_OF_FEAR            = 3,

    // GetData / SetData
    DATA_APPARITIONS            = 10,           // DONE: the four apparitions are dead, the Protectors are free
    DATA_REFLECTION             = 11,           // DONE: Lei Shi has come out of the water
    DATA_TSULONG_LANDED         = 12,           // DONE: he is on the ground and can be fought; not saved

    // Creatures
    DATA_KAOLAN                 = 20,
    DATA_REGAIL                 = 21,
    DATA_ASANI                  = 22,
    DATA_FEAR_CONTROLLER        = 23,
    DATA_LEI_SHI_REFLECTION     = 24,
    DATA_PURE_LIGHT_TERRACE     = 25,

    // Gameobjects
    DATA_PROTECTORS_VORTEX      = 30,
    DATA_PROTECTORS_WALL        = 31,
    DATA_LEI_SHI_VORTEX         = 32,
    DATA_LEI_SHI_WALL           = 33,
    DATA_SHA_VORTEX             = 34,
    DATA_SHA_WALL               = 35,
    DATA_TSULONG_CHEST          = 36,
    DATA_LEI_SHI_CHEST          = 37,

    // GetData of the Sha of Fear: 1 or 2
    DATA_PHASE                  = 40
};

enum TESPersistentData
{
    PERSIST_APPARITIONS         = 0,
    PERSIST_REFLECTION          = 1,
    PERSIST_DATA_COUNT          = 2
};

// MoP ids, but one: 60583 is held by an older custom creature of this server.
enum TESCreatures : uint32
{
    // Protectors of the Endless
    NPC_PROTECTOR_KAOLAN        = 2360583,      // MoP: 60583
    NPC_ANCIENT_REGAIL          = 60585,
    NPC_ANCIENT_ASANI           = 60586,
    NPC_CORRUPTING_WATERS       = 60621,
    NPC_CLEANSING_WATER         = 60646,
    NPC_MINION_OF_FEAR          = 60885,
    NPC_COALESCED_CORRUPTION    = 60886,
    NPC_DEFILED_GROUND          = 60906,
    NPC_FEAR_CONTROLLER         = 60957,        // carries the encounter's credit

    // Tsulong
    NPC_TSULONG                 = 62442,
    NPC_SUNBEAM                 = 62849,
    NPC_UNSTABLE_SHA            = 62919,
    NPC_UNSTABLE_SHA_TARGET     = 62962,
    NPC_EMBODIED_TERROR         = 62969,
    NPC_FRIGHT_SPAWN            = 62977,
    NPC_LIGHT_OF_DAY            = 63337,
    NPC_DARK_OF_NIGHT           = 63346,

    // Lei Shi
    NPC_LEI_SHI                 = 62983,
    NPC_ANIMATED_PROTECTOR      = 62995,
    NPC_LEI_SHI_HIDDEN          = 63099,
    NPC_CORRUPTED_PROTECTOR     = 63275,
    NPC_PARASITOID_SHA          = 64346,
    NPC_LEI_SHI_REFLECTION      = 71095,

    // Sha of Fear
    NPC_PURE_LIGHT_TERRACE      = 60788,
    NPC_SHA_OF_FEAR             = 60999,
    NPC_DREAD_SPAWN             = 61003,
    NPC_TERROR_SPAWN            = 61034,
    NPC_YANG_GUOSHI             = 61038,
    NPC_CHENG_KANG              = 61042,
    NPC_JINLUN_KUN              = 61046,
    NPC_SHA_GLOBE               = 65691,
    NPC_RETURN_TO_TERRACE       = 65736,

    // Trash
    NPC_APPARITION_OF_FEAR      = 64368,
    NPC_APPARITION_OF_TERROR    = 66100,
    NPC_NIGHT_TERRORS           = 64390,
    NPC_NIGHT_TERROR_SUMMON     = 64393
};

enum TESGameObjects
{
    GO_SHA_WALL                 = 214849,
    GO_SHA_VORTEX               = 214850,
    GO_LEI_SHI_WALL             = 214851,
    GO_LEI_SHI_VORTEX           = 214852,
    GO_PROTECTORS_VORTEX        = 214853,
    GO_PROTECTORS_WALL          = 214854,

    GO_TSULONG_CHEST_10         = 215356,
    GO_TSULONG_CHEST_25         = 996101,
    GO_TSULONG_CHEST_10H        = 215357,
    GO_TSULONG_CHEST_25H        = 996102,
    GO_LEI_SHI_CHEST_10         = 213076,
    GO_LEI_SHI_CHEST_25         = 996103,
    GO_LEI_SHI_CHEST_10H        = 213075,
    GO_LEI_SHI_CHEST_25H        = 996104
};

enum TESSharedSpells
{
    SPELL_PURE_LIGHT_VISUAL     = 120216,
    SPELL_LEIS_HOPE             = 129368,
    SPELL_BERSERK               = 144369
};

enum TESActions
{
    ACTION_NONE,

    // The Protectors
    ACTION_COUNCIL_FREE,                        // the apparitions are dead
    ACTION_COUNCIL_ENGAGE,
    ACTION_COUNCIL_RESET,
    ACTION_COUNCIL_FIRST_DEATH,
    ACTION_COUNCIL_SECOND_DEATH,
    ACTION_COUNCIL_DONE,

    // Tsulong
    ACTION_TSULONG_ARRIVE,
    ACTION_TSULONG_FED,                         // SetGUID-free signals of his adds
    ACTION_SUNBEAM_SPENT,

    // Lei Shi
    ACTION_LEI_SHI_APPEAR,
    ACTION_LEI_SHI_FOUND,
    ACTION_PROTECTOR_WAKE,
    ACTION_PROTECTOR_SLEEP,

    // Sha of Fear
    ACTION_SHA_APPEAR,
    ACTION_BOWMAN_ATTACK
};

// Where players come back to the Terrace, from the shrines as well as from the Dread Expanse.
Position const TerraceArrival = { -1017.88f, -2839.36f, 38.03f, 1.589f };

template <class AI, class T>
inline AI* GetTESAI(T* obj)
{
    return GetInstanceAI<AI>(obj, TESScriptName);
}

#define RegisterTESCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetTESAI)
}

namespace DCPandariaTES
{
// The id a spell has on the difficulty of the object's map. The same id for spells without own numbers per difficulty.
inline uint32 SpellFor(WorldObject const* object, uint32 spellId)
{
    return sSpellMgr->GetSpellIdForDifficulty(spellId, object);
}

inline bool HasAuraFor(Unit const* unit, uint32 spellId)
{
    return unit->HasAura(SpellFor(unit, spellId));
}

inline Aura* GetAuraFor(Unit* unit, uint32 spellId, ObjectGuid casterGuid = ObjectGuid::Empty)
{
    return unit->GetAura(SpellFor(unit, spellId), casterGuid);
}

inline void RemoveAuraFor(Unit* unit, uint32 spellId)
{
    unit->RemoveAurasDueToSpell(SpellFor(unit, spellId));
}

// Takes the aura off everybody on the object's map.
inline void RemoveAuraFromPlayers(WorldObject const* object, uint32 spellId)
{
    uint32 const id = SpellFor(object, spellId);
    for (auto const& ref : object->GetMap()->GetPlayers())
        if (Player* player = ref.GetSource())
            player->RemoveAurasDueToSpell(id);
}

// True for a playerbot: it neither clicks what it has to click nor gathers where it should.
inline bool IsBot(Unit const* unit)
{
    Player const* player = unit->ToPlayer();
    return player && player->GetSession() && player->GetSession()->IsBot();
}

// Players who take part: alive, no game master, within the radius (0 = anywhere on the map) of the centre.
// The list is for the current call only.
inline std::vector<Player*> GetFighters(Map* map, Position const& center, float radius = 0.0f)
{
    std::vector<Player*> fighters;
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsInWorld() && player->IsAlive() && !player->IsGameMaster()
                && (radius <= 0.0f || player->IsWithinDist2d(&center, radius)))
                fighters.push_back(player);

    return fighters;
}

inline bool IsWipe(Map* map, Position const& center, float radius)
{
    return GetFighters(map, center, radius).empty();
}

// Hidden creatures wait in a phase of their own: nobody sees, hits or wakes them there.
uint32 const HiddenPhase = 0x8000;

inline void SetShown(Creature* creature, bool shown)
{
    creature->SetPhaseMask(shown ? PHASEMASK_NORMAL : HiddenPhase, true);
}

inline bool IsShown(Creature const* creature)
{
    return (creature->GetPhaseMask() & PHASEMASK_NORMAL) != 0;
}

// Bots do not step out of a cone or a circle. What a player has to walk out of takes at most a part of a bot's health.
inline int32 SpareBot(Unit const* target, int32 damage, float maxHealthPct)
{
    return IsBot(target) ? std::min<int32>(damage, int32(target->GetMaxHealth() * maxHealthPct / 100.0f)) : damage;
}

// DoAction of a creature, if it is there and has its AI.
inline void SendAction(Creature* creature, int32 action)
{
    if (creature && creature->IsAlive() && creature->IsAIEnabled)
        creature->AI()->DoAction(action);
}

// The point dist yards from the origin along the angle, on the origin's height.
inline Position PointFrom(Position const& origin, float dist, float angle)
{
    return Position(origin.GetPositionX() + dist * std::cos(angle), origin.GetPositionY() + dist * std::sin(angle),
        origin.GetPositionZ(), angle);
}

// Keeps an aura on the target for the given time from now on. For ground effects that were area triggers in MoP:
// whoever stands in them gets this again and again, and the aura runs out by itself once the ground effect is gone.
inline Aura* HoldAura(Unit* caster, Unit* target, uint32 spellId, Milliseconds time)
{
    uint32 const id = SpellFor(caster, spellId);
    Aura* aura = target->GetAura(id);
    if (!aura)
        aura = caster->AddAura(id, target);

    if (aura)
    {
        // Without an end of its own it would stay for good.
        if (aura->IsPermanent())
            aura->SetMaxDuration(int32(time.count()));
        aura->SetDuration(int32(time.count()));
    }

    return aura;
}

// A summon or stand-in that is only scenery or a carrier of effects: nobody can pick or fight it.
inline void MakeProp(Creature* creature)
{
    creature->SetReactState(REACT_PASSIVE);
    creature->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
}

// Out of combat for good and friendly: the end of a fight that nobody dies in (Tsulong, Lei Shi).
inline void YieldFight(Creature* creature)
{
    creature->InterruptNonMeleeSpells(false);
    creature->RemoveAllAuras();
    // After the auras: the scripts of some of them hand the unit back to the fight when they end.
    creature->SetReactState(REACT_PASSIVE);
    creature->AttackStop();
    creature->CombatStop(true);
    creature->GetThreatMgr().ClearAllThreat();
    creature->GetThreatMgr().RemoveMeFromThreatLists();
    if (creature->IsAIEnabled)
        creature->AI()->EngagementOver();
    creature->GetMotionMaster()->Clear();
    creature->GetMotionMaster()->MoveIdle();
    creature->StopMoving();
    creature->SetFaction(FACTION_FRIENDLY);
}

// The reward of an encounter without a corpse of its own: the credit of instance_encounters (once; a second call finds
// it done) and the lockout. It does not ask how much damage the players did, unlike the loot and the credit of a kill
// (Creature::IsDamageEnoughForLootingAndReward). Tsulong and Lei Shi end this way and leave a chest. The Protectors and
// the Sha of Fear die, but only players take health from them, so they always meet that rule. A script that lowers a
// boss's health by itself would have to call Creature::LowerPlayerDamageReq.
inline void CreditEncounter(Creature* source, uint32 creditEntry)
{
    Map* map = source->GetMap();
    map->UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, creditEntry, source);
    if (InstanceMap* instanceMap = map->ToInstanceMap())
        instanceMap->PermBindAllPlayers();
}

// Nobody kills Tsulong and Lei Shi, so no kill hook runs: the seasonal chest and the other counters of slain bosses
// hear it from here. Call it before YieldFight, as long as the boss knows who has a right to the loot.
inline void ReportKill(Creature* boss)
{
    Player* victor = boss->GetLootRecipient();
    if (!victor || !victor->IsInMap(boss))
    {
        std::vector<Player*> const fighters = GetFighters(boss->GetMap(), boss->GetPosition());
        if (fighters.empty())
            return;

        victor = fighters.front();
    }

    sScriptMgr->OnPlayerCreatureKill(victor, boss);
}

// Players in random order, those with a tank's talents last. For abilities MoP does not aim at tanks; bots have the
// talents of their role as well.
inline std::vector<Player*> PickVictims(Creature* source, float radius, std::size_t count, uint32 excludeAura = 0)
{
    std::vector<Player*> players = GetFighters(source->GetMap(), source->GetPosition(), radius);
    if (excludeAura)
    {
        uint32 const id = SpellFor(source, excludeAura);
        std::erase_if(players, [id](Player* player) { return player->HasAura(id); });
    }

    Acore::Containers::RandomShuffle(players);
    std::stable_partition(players.begin(), players.end(), [source](Player* player)
    {
        return player != source->GetVictim() && !player->HasTankSpec();
    });
    if (players.size() > count)
        players.resize(count);

    return players;
}

// The base of the raid's single bosses: a fight nobody is left to fight in ends by itself.
struct TESBossAI : public BossAI
{
    TESBossAI(Creature* creature, uint32 bossId, Position const& center, float radius) :
        BossAI(creature, bossId), _center(center), _radius(radius) { }

protected:
    // True once every two seconds while the fight runs and nobody alive is near the centre of the arena.
    bool IsAbandoned(uint32 diff)
    {
        _wipeTimer += diff;
        if (_wipeTimer < 2000)
            return false;

        _wipeTimer = 0;
        return IsWipe(me->GetMap(), _center, _radius);
    }

    Position const _center;
    float const _radius;

private:
    uint32 _wipeTimer = 0;
};
}

#endif // DEF_TERRACE_OF_ENDLESS_SPRING_DC_H
