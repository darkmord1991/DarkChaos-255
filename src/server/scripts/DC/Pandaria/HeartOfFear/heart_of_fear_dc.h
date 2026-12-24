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
 * Heart of Fear (map 1009): ids, the AI factories and the small helpers the files of the raid share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/HeartOfFear/heart_of_fear.h at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 * Four difficulties: 10, 25, 10 heroic, 25 heroic. The Raid Finder, Flex and achievement parts are not ported.
 *
 * Spells whose numbers differ between the difficulties have one id per difficulty here (spelldifficulty_dbc). A cast of
 * the MoP id picks the right one by itself; everything that looks at an aura has to ask for the running id. That is
 * what DCPandariaHOF::SpellFor and the functions built on it are for.
 */

#ifndef DEF_HEART_OF_FEAR_DC_H
#define DEF_HEART_OF_FEAR_DC_H

#include "Containers.h"
#include "Creature.h"
#include "CreatureAIImpl.h"
#include "EventProcessor.h"
#include "Group.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Position.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "WorldSession.h"
#include <algorithm>
#include <cmath>
#include <functional>
#include <vector>

namespace HeartOfFear
{
#define HOFScriptName "instance_heart_of_fear"
constexpr char const* DataHeader = "HOF";

uint32 const EncounterCount = 6;
uint32 const MapHeartOfFear = 1009;

enum HOFDataTypes
{
    // Encounters, in the order of the raid
    DATA_ZORLOK                 = 0,
    DATA_TAYAK                  = 1,
    DATA_GARALON                = 2,
    DATA_MELJARAK               = 3,
    DATA_UNSOK                  = 4,
    DATA_SHEKZEER               = 5,

    // SetData / GetData: what happens before a fight; DONE stays with the lockout
    DATA_ZORLOK_EVENT           = 10,           // his wardens are dead, he has taken his last place
    DATA_TAYAK_EVENT            = 11,           // the instructors have had their say, he waits in the hall
    DATA_GARALON_EVENT          = 12,           // Mel'jarak has called him up to the terrace
    DATA_SHEKZEER_EVENT         = 13,           // the Sha has shown itself
    DATA_ZORLOK_WALLS           = 14,           // SetData: 1 closes the way out of the middle of the oratium

    // Creatures
    DATA_ZORLOK_BOSS            = 20,
    DATA_TAYAK_BOSS             = 21,
    DATA_GARALON_BOSS           = 22,
    DATA_MELJARAK_BOSS          = 23,
    DATA_UNSOK_BOSS             = 24,
    DATA_SHEKZEER_BOSS          = 25,
    DATA_MELJARAK_INTRO         = 26
};

enum HOFPersistentData
{
    PERSIST_ZORLOK_EVENT        = 0,
    PERSIST_TAYAK_EVENT         = 1,
    PERSIST_GARALON_EVENT       = 2,
    PERSIST_SHEKZEER_EVENT      = 3,
    PERSIST_DATA_COUNT          = 4
};

// MoP ids. None of them is held by an older custom creature of this server.
enum HOFCreatures : uint32
{
    // Imperial Vizier Zor'lok
    NPC_ZORLOK                  = 62980,
    NPC_SONIC_RING              = 62689,
    NPC_NOISE_ZONE              = 62746,        // a Sonic Ring in MoP; here the noise cancelling zone
    NPC_SONIC_PULSE             = 63836,
    NPC_INHALE_POINT            = 63563,
    NPC_ECHO_OF_ATTENUATION     = 65173,
    NPC_ECHO_OF_FORCE_AND_VERVE = 65174,
    NPC_SRATHIK_SHIELD_MASTER   = 63032,
    NPC_ZARTHIK_ZEALOT          = 63035,
    NPC_SETTHIK_FANATIC         = 63031,
    NPC_ENSLAVED_BONESMASHER    = 63030,
    NPC_KORTHIK_EXTREMIST       = 63036,
    NPC_ZARTHIK_SUPPLICANT      = 63853,
    NPC_ZARTHIK_SUPPLICANT_2    = 67177,
    NPC_ZARTHIK_SUPPLICANT_3    = 66181,
    NPC_KORTHIK_SLICER          = 63048,
    NPC_SETTHIK_SWIFTBLADE      = 63049,

    // Blade Lord Ta'yak
    NPC_TAYAK                   = 62543,
    NPC_TEMPEST_STALKER         = 62908,
    NPC_STORM_TORNADO           = 63278,
    NPC_INSTRUCTOR_KLITHAK      = 64338,
    NPC_INSTRUCTOR_TAKTHOK      = 64339,
    NPC_INSTRUCTOR_MALTIK       = 64340,
    NPC_INSTRUCTOR_ZARIK        = 64341,
    NPC_SETTHIK_GALESLICER      = 64353,
    NPC_KORTHIK_SILENTWING      = 64355,
    NPC_KORTHIK_SWARMER         = 64357,
    NPC_SETTHIK_TEMPEST         = 64358,

    // Garalon
    NPC_GARALON                 = 62164,
    NPC_GARALON_LEG             = 63053,
    NPC_PHEROMONE_TRAIL         = 63021,
    NPC_MELJARAK_INTRO          = 65501,
    NPC_SETTHIK_GUSTWING        = 63592,
    NPC_SETTHIK_ZEPHYRIAN       = 63593,

    // Wind Lord Mel'jarak
    NPC_MELJARAK                = 62397,
    NPC_ZARTHIK_BATTLE_MENDER   = 65498,
    NPC_SRATHIK_AMBER_TRAPPER   = 65499,
    NPC_KORTHIK_BLADEMASTER     = 65500,
    NPC_WHIRLING_BLADE          = 63930,
    NPC_WIND_BOMB               = 67053,
    NPC_CORROSIVE_RESIN_POOL    = 67046,
    NPC_AMBER_PRISON            = 62531,
    NPC_MANTID_SPEAR            = 65519,

    // The way to Un'sok
    NPC_AMBER_RIDDEN_MUSHAN     = 63568,
    NPC_AMBER_SEARSTING         = 63569,
    NPC_SRATHIK_POOL_TENDER     = 63570,
    NPC_COAGULATED_AMBER        = 63597,
    NPC_AMBER_GROWTH            = 64132,
    NPC_KORTHIK_FLESHRENDER     = 64902,
    NPC_KORTHIK_SWARMGUARD      = 64916,
    NPC_SRATHIK_AMBERCALLER     = 64917,

    // Amber-Shaper Un'sok
    NPC_UNSOK                   = 62511,
    NPC_AMBER_SCALPEL           = 62510,
    NPC_BURNING_AMBER           = 62512,
    NPC_MOLTEN_AMBER            = 62513,
    NPC_LIVING_AMBER            = 62691,
    NPC_MUTATED_CONSTRUCT       = 62701,        // only the shape of a reshaped player
    NPC_AMBER_MONSTROSITY       = 62711,
    NPC_AMBER_POOL_STALKER      = 62762,
    NPC_AMBER_GLOBULE           = 73332,

    // Grand Empress Shek'zeer
    NPC_SHEKZEER                = 62837,
    NPC_DISSONANCE_FIELD        = 62847,
    NPC_SETTHIK_WINDBLADE       = 64453,
    NPC_KORTHIK_REAVER          = 63591,
    NPC_ZARTHIK_AUGURER         = 64454,
    NPC_KORTHIK_WARSINGER       = 64458,
    NPC_STICKY_RESIN            = 63730,
    NPC_BUBBLING_RESIN          = 64383,
    NPC_AMBER_TRAP              = 64351,
    NPC_HEART_OF_FEAR           = 63445,
    NPC_SHA_OF_FEAR             = 63942
};

enum HOFGameObjects
{
    GO_ANTECHAMBER_DOOR_ENTRANCE    = 214483,
    GO_ANTECHAMBER_DOOR_EXIT        = 214484,
    GO_ORATIUM_DOOR_ENTRANCE        = 214485,
    GO_QUARTERS_DOOR_ENTRANCE       = 214486,
    GO_QUARTERS_DOOR_EXIT           = 214487,
    GO_STAIRWAYS_DOOR_EXIT          = 214488,
    GO_BALCONY_DOOR_EXIT            = 214489,
    GO_ATRIUM_DOOR_ENTRANCE         = 214490,
    GO_ATRIUM_DOOR_EXIT             = 214491,
    GO_SANCTUM_DOOR_ENTRANCE        = 214492,
    GO_HEART_DOOR_ENTRANCE          = 214493,
    GO_GARALON_DOOR_UPPER           = 214634,
    GO_GARALON_DOOR                 = 212695,
    GO_ZORLOK_ARENA_WALL            = 212916,
    GO_ZORLOK_FINAL_WALL            = 212943,
    GO_QUEEN_CEILING                = 213276,
    GO_EMPRESS_CHRYSALIS            = 213277
};

enum HOFSharedSpells
{
    SPELL_BERSERK               = 47008         // stock
};

enum HOFActions
{
    ACTION_ENCOUNTER_START      = 1,
    ACTION_ENCOUNTER_RESET,
    ACTION_ENCOUNTER_WON,
    ACTION_STUDENT_DIED,                        // to Ta'yak
    ACTION_INSTRUCTORS_GO,                      // to his instructors
    ACTION_GARALON_FIGHTS,                      // to Mel'jarak on the terrace
    ACTION_GARALON_DEAD
};

template <class AI, class T>
inline AI* GetHOFAI(T* obj)
{
    return GetInstanceAI<AI>(obj, HOFScriptName);
}

#define RegisterHOFCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetHOFAI)
}

namespace DCPandariaHOF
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

inline void RemoveAuraFor(Unit* unit, uint32 spellId, ObjectGuid casterGuid = ObjectGuid::Empty)
{
    unit->RemoveAurasDueToSpell(SpellFor(unit, spellId), casterGuid);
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

// True while a player who is no bot fights around the centre.
inline bool HasHuman(Map* map, Position const& center, float radius = 0.0f)
{
    for (Player* player : GetFighters(map, center, radius))
        if (!IsBot(player))
            return true;

    return false;
}

// Nobody is left who fights against the boss: dead, gone, or on his side.
inline bool IsWipe(Map* map, Position const& center, float radius)
{
    for (Player* player : GetFighters(map, center, radius))
        if (!player->IsCharmed())
            return false;

    return true;
}

// Players in random order, those with a tank's talents and the victim last. For abilities MoP does not aim at tanks;
// bots have the talents of their role as well.
inline std::vector<Player*> PickVictims(Creature* source, float radius, std::size_t count, uint32 excludeAura = 0)
{
    std::vector<Player*> players = GetFighters(source->GetMap(), source->GetPosition(), radius);
    uint32 const excluded = excludeAura ? SpellFor(source, excludeAura) : 0;
    std::erase_if(players, [excluded](Player* player)
    {
        return player->IsCharmed() || (excluded && player->HasAura(excluded));
    });

    Acore::Containers::RandomShuffle(players);
    std::stable_partition(players.begin(), players.end(), [source](Player* player)
    {
        return player != source->GetVictim() && !player->HasTankSpec();
    });
    if (players.size() > count)
        players.resize(count);

    return players;
}

inline Player* PickVictim(Creature* source, float radius, uint32 excludeAura = 0)
{
    std::vector<Player*> const players = PickVictims(source, radius, 1, excludeAura);
    return players.empty() ? nullptr : players.front();
}

// The same, but players who are no bots come first: for what the chosen one has to run away with.
inline std::vector<Player*> PickRunners(Creature* source, float radius, std::size_t count, uint32 excludeAura = 0)
{
    std::vector<Player*> players = PickVictims(source, radius, MAXRAIDSIZE, excludeAura);
    std::stable_partition(players.begin(), players.end(), [](Player* player) { return !IsBot(player); });
    if (players.size() > count)
        players.resize(count);

    return players;
}

// Turns the unit on the client and on the server at once; cones and front destinations read the server's angle.
inline void FaceNow(Unit* unit, float angle)
{
    unit->SetOrientation(angle);
    unit->SetFacingTo(angle);
}

inline void FaceNow(Unit* unit, WorldObject const* target)
{
    FaceNow(unit, unit->GetAngle(target));
}

// A cast straight ahead (cone, beam): the creature turns to its aim once and keeps the direction until the cast is
// over. UpdateVictim would turn it with its victim on the server, so the state holds its direction; UpdateAI has to ask
// IsRunning in every fight, this is where the state ends.
class AimedCast
{
public:
    bool Start(Creature* caster, float angle, uint32 spellId)
    {
        FaceNow(caster, angle);
        caster->SetTarget();
        _running = caster->CastSpell(caster, spellId, false) == SPELL_CAST_OK;
        if (_running)
            caster->AddUnitState(UNIT_STATE_ROTATING);
        else
            Release(caster);

        return _running;
    }

    bool Start(Creature* caster, WorldObject const* target, uint32 spellId)
    {
        return Start(caster, caster->GetAngle(target), spellId);
    }

    bool IsRunning(Creature* caster)
    {
        if (_running && !caster->HasUnitState(UNIT_STATE_CASTING))
        {
            _running = false;
            caster->ClearUnitState(UNIT_STATE_ROTATING);
            Release(caster);
        }

        return _running;
    }

private:
    static void Release(Creature* caster)
    {
        if (Unit* victim = caster->GetVictim())
            caster->SetTarget(victim->GetGUID());
    }

    bool _running = false;
};

// Bots do not step out of a cone or a circle. What a player has to walk out of takes at most a part of a bot's health.
inline int32 SpareBot(Unit const* target, int32 damage, int32 maxHealthPct = 30)
{
    return IsBot(target) ? std::min<int32>(damage, int32(target->CountPctFromMaxHealth(maxHealthPct))) : damage;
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

inline float RandomAngle()
{
    return frand(0.0f, 2.0f * float(M_PI));
}

// Sets a player down somewhere around the point. For bots that would never find the way in time.
inline void SetDownNear(Player* player, Position const& center, float minDist, float maxDist)
{
    Position const place = PointFrom(center, frand(minDist, maxDist), RandomAngle());
    player->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ() + 0.5f,
        place.GetAbsoluteAngle(center));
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

// Shows the picture of an aura whose beats a script works out itself: its periodic effects never run. Not for an aura
// the unit has already, a second one would start the beats again.
inline void ShowOnly(Unit* unit, uint32 spellId)
{
    if (unit->HasAura(spellId))
        return;

    if (Aura* aura = unit->AddAura(spellId, unit))
        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
            if (AuraEffect* effect = aura->GetEffect(i))
                effect->SetPeriodic(false);
}

// The damage of a spell's effect on one unit, without a cast. For spells a player would cast on his own raid (they
// would put the raid in combat with itself) and for damage whose targets and share a script works out.
inline void StrikeWith(Unit* caster, Unit* victim, uint32 spellId, float factor = 1.0f, SpellEffIndex effect = EFFECT_0,
    int32 maxBotHealthPct = 100)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SpellFor(caster, spellId));
    if (!spellInfo || !victim->IsAlive() || victim->IsImmunedToDamage(caster, spellInfo))
        return;

    uint32 damage = uint32(std::max<int32>(0, spellInfo->Effects[effect].CalcValue(caster)) * factor);
    damage = caster->SpellDamageBonusDone(victim, spellInfo, damage, SPELL_DIRECT_DAMAGE, effect);
    damage = victim->SpellDamageBonusTaken(caster, spellInfo, damage, SPELL_DIRECT_DAMAGE);
    if (maxBotHealthPct < 100)
        damage = uint32(SpareBot(victim, int32(damage), maxBotHealthPct));

    SpellNonMeleeDamage log(caster, victim, spellInfo, spellInfo->GetSchoolMask());
    caster->CalculateSpellDamageTaken(&log, int32(damage), spellInfo);
    Unit::DealDamageMods(victim, log.damage, &log.absorb);
    caster->SendSpellNonMeleeDamageLog(&log);
    caster->DealSpellDamage(&log, true);
}

// A blow that grows by 100% with every mark its victim carries. The marks do it by themselves in MoP (aura 255 with
// mechanic 32); this core knows no such mechanic, so they only count here.
inline void CastGrowingBlow(Unit* caster, Unit* victim, uint32 spellId)
{
    SpellInfo const* spellInfo = victim ? sSpellMgr->GetSpellInfo(SpellFor(caster, spellId)) : nullptr;
    if (!spellInfo)
        return;

    int32 const blow = spellInfo->Effects[EFFECT_0].CalcValue(caster);
    caster->CastCustomSpell(spellInfo->Id, SPELLVALUE_BASE_POINT0,
        blow * int32(1 + victim->GetAuraCount(spellInfo->Id)), victim, false);
}

// Health a script takes off a creature. It counts as the players' damage: the core pays loot and credit only for a
// creature the players did half the damage to.
inline void TakeHealth(Creature* creature, uint32 damage)
{
    creature->SetHealth(creature->GetHealth() > damage ? creature->GetHealth() - damage : 1);
    creature->LowerPlayerDamageReq(damage);
}

// Kills a creature the players have fought without hitting it themselves, with the credit for them.
inline void KillForPlayers(Creature* creature)
{
    if (!creature->IsAlive())
        return;

    creature->LowerPlayerDamageReq(creature->GetMaxHealth());
    Unit::Kill(creature, creature);
}

// A summon that is only scenery or a carrier of effects: nobody can pick or fight it.
inline void MakeProp(Creature* creature)
{
    creature->SetReactState(REACT_PASSIVE);
    creature->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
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

// The base of the raid's bosses: the frame of the fight, and a fight nobody is left to fight in ends by itself.
struct HOFBossAI : public BossAI
{
    HOFBossAI(Creature* creature, uint32 bossId, Position const& center, float radius) :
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

    void ShowFrame(bool shown)
    {
        if (instance)
            instance->SendEncounterUnit(shown ? ENCOUNTER_FRAME_ENGAGE : ENCOUNTER_FRAME_DISENGAGE, me);
    }

    std::vector<Player*> Fighters(float radius = 0.0f) const
    {
        return GetFighters(me->GetMap(), _center, radius > 0.0f ? radius : _radius);
    }

    // The raid has lost: everything goes back to where it was.
    void EndFight()
    {
        if (me->IsAlive() && !me->IsInEvadeMode())
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
    }

    Position const _center;
    float const _radius;

private:
    uint32 _wipeTimer = 0;
};
}

#endif // DEF_HEART_OF_FEAR_DC_H
