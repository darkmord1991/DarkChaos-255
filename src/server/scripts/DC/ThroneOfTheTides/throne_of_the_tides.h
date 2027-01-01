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

// DarkChaos: Throne of the Tides (Cataclysm map 643), five players, normal, heroic and Mythic.
// Course of the fights and most places: the TrinityCore 4.3.4 branch "CataTC" and ArgusCore (both GPL version 2 or
// later), written anew for this core.
// Notes: Custom/Custom feature SQLs/worlddb/ThroneOfTheTides/02_SCRIPT_NOTES.md

#ifndef DEF_DC_THRONE_OF_THE_TIDES_H
#define DEF_DC_THRONE_OF_THE_TIDES_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "InstanceScript.h"
#include "PassiveAI.h"
#include "Position.h"
#include "ScriptedCreature.h"
#include <functional>

class Player;

namespace ThroneOfTheTides
{
constexpr char const* DataHeader = "TOTT";
#define ThroneOfTheTidesScriptName "instance_throne_of_the_tides"

constexpr uint32 MAP_THRONE_OF_THE_TIDES = 643;

// Everything above this height is the upper floor (Lady Naz'jar, Commander Ulthok)
constexpr float UPPER_FLOOR_Z = 780.0f;

// ---------------------------------------------------------------------------------
// Data
// ---------------------------------------------------------------------------------
enum TottData : uint32
{
    // Bosses, in the order of their DungeonEncounter rows
    DATA_LADY_NAZJAR            = 0,
    DATA_COMMANDER_ULTHOK       = 1,
    DATA_MINDBENDER_GHURSHA     = 2,
    DATA_OZUMAT                 = 3,
    TOTT_ENCOUNTER_COUNT        = 4,

    // Creatures and objects
    DATA_NAZJAR_GAUNTLET        = 10,
    DATA_ERUNAK,
    DATA_NEPTULON,
    DATA_OZUMAT_VEHICLE,
    DATA_OZUMAT_VEHICLE_BIG,
    DATA_OZUMAT_BIG,
    DATA_TELEPORTER_ENTRANCE,
    DATA_TELEPORTER_NEPTULON,
    DATA_MAW_DOOR_1,
    DATA_MAW_DOOR_2,
    DATA_MAW_DOOR_4,
    DATA_DEFENSE_SYSTEM,        // SetData DONE: somebody has used it
    DATA_INVISIBLE_DOOR_1,
    DATA_INVISIBLE_DOOR_2,
    DATA_TENTACLE_1,
    DATA_TENTACLE_2,
    DATA_CORAL_CHUNK,

    // SetData / GetData
    DATA_PROGRESS,              // GetData: one of TottProgress
    DATA_NAZJAR_GEYSERS,        // SetData IN_PROGRESS: the geysers at the walls of her room work
    DATA_SENTRIES               // GetData: how many Tainted Sentries are dead
};

// What the instance remembers over a reload
enum TottPersistentData : uint32
{
    PERSIST_PROGRESS            = 0,
    PERSIST_SENTRIES            = 1,
    TOTT_PERSISTENT_COUNT       = 4
};

// How far the group has come with the events between the bosses. Only what cannot be lost any more counts: a gauntlet
// that was cut short by a reload starts again.
enum TottProgress : uint32
{
    PROGRESS_NONE               = 0,
    PROGRESS_FIRST_INVADERS     = 1,    // the first four naga have come through the windows
    PROGRESS_GAUNTLET_DONE      = 2,    // Lady Naz'jar has fled, the first door is open
    PROGRESS_DEFENSE_SYSTEM     = 3,    // the defence system has driven Ozumat away, the ways below are free
    PROGRESS_ULTHOK_ARRIVED     = 4     // Commander Ulthok has come through the ceiling
};

enum TottActions : int32
{
    ACTION_GAUNTLET_START       = 101,
    ACTION_GAUNTLET_RETREAT     = 102,
    ACTION_MURLOC_RELEASE       = 103,
    ACTION_ULTHOK_FALL          = 104,
    ACTION_GHURSHA_RELEASE      = 105,
    ACTION_GHURSHA_DEFEATED     = 106,
    ACTION_ERUNAK_RESET         = 107,
    ACTION_NEPTULON_GREET       = 108,
    ACTION_OZUMAT_VULNERABLE    = 109,
    ACTION_OZUMAT_DEFEATED      = 110,
    ACTION_CORRUPTION_END       = 111,
    ACTION_OZUMAT_RETREAT       = 112
};

constexpr uint32 SENTRY_COUNT = 4;

// Phases of the map: what is put into the second one is there, but nobody sees or touches it
constexpr uint32 PHASE_SHOWN  = 1;
constexpr uint32 PHASE_HIDDEN = 2;

// ---------------------------------------------------------------------------------
// Entries: Cataclysm's own; 643000 - 643099 are ours
// ---------------------------------------------------------------------------------
enum TottCreatures : uint32
{
    // Bosses
    BOSS_LADY_NAZJAR                = 40586,
    BOSS_COMMANDER_ULTHOK           = 40765,
    BOSS_ERUNAK_STONESPEAKER        = 40825,
    BOSS_MINDBENDER_GHURSHA         = 40788,
    BOSS_OZUMAT                     = 44566,

    // Lady Naz'jar
    NPC_GEYSER                      = 40597,
    NPC_WATERSPOUT                  = 48571,
    NPC_GEYSER_DUMMY                = 48983,
    NPC_NAZJAR_HONOR_GUARD          = 40633,
    NPC_NAZJAR_TEMPEST_WITCH        = 44404,

    // Commander Ulthok
    NPC_DARK_FISSURE                = 40784,

    // Erunak Stonespeaker and Mindbender Ghur'sha
    NPC_EARTH_SHARDS                = 45469,
    NPC_MIND_FOG                    = 40861,

    // Neptulon and Ozumat
    NPC_NEPTULON                    = 40792,
    NPC_DEEP_MURLOC_INVADER         = 44658,
    NPC_VICIOUS_MINDLASHER          = 44715,
    NPC_UNYIELDING_BEHEMOTH         = 44648,
    NPC_FACELESS_SAPPER             = 44752,
    NPC_BLIGHT_BEAST                = 44841,
    NPC_BLIGHT_OF_OZUMAT            = 44801,
    NPC_BLIGHT_OF_OZUMAT_ALL        = 44834,
    NPC_OZUMAT_VEHICLE              = 44581,
    NPC_OZUMATS_TENTACLE            = 643000,   // ours: what everybody can hit in the last phase

    // Events and the ways between the bosses
    NPC_WORLD_TRIGGER_INFINITE_AOI  = 36171,
    NPC_WORLD_TRIGGER_TENTACLE      = 21252,
    NPC_NAZJAR_ORACLE               = 41096,
    NPC_NAZJAR_SPIRITMENDER         = 41139,
    NPC_NAZJAR_INVADER_FIRST        = 39616,
    NPC_NAZJAR_INVADER              = 40584,
    NPC_LADY_NAZJAR_GAUNTLET        = 39959,
    NPC_DEEP_MURLOC_DRUDGE          = 39960,
    NPC_OZUMAT_VEHICLE_BIG          = 45030,
    NPC_OZUMAT_BIG                  = 40655,
    NPC_GILGOBLIN_HUNTER            = 40935,
    NPC_FACELESS_WATCHER            = 40936,
    NPC_GILGOBLIN_AQUAMAGE          = 40943,
    NPC_TAINTED_SENTRY              = 40925,
    NPC_UNSTABLE_CORRUPTION         = 40923,
    NPC_TELEPORTER_ENTRANCE         = 51391,
    NPC_TELEPORTER_NEPTULON         = 51395
};

enum TottObjects : uint32
{
    GO_MAW_DOOR_1                   = 204338,   // before the coral hall, opens after the gauntlet
    GO_MAW_DOOR_2                   = 204339,   // between Ulthok's hall and Lady Naz'jar
    GO_MAW_DOOR_4                   = 204341,   // to Neptulon, opens after four Tainted Sentries
    GO_DEFENSE_SYSTEM               = 203199,
    GO_INVISIBLE_DOOR_1             = 207997,
    GO_INVISIBLE_DOOR_2             = 207998,
    GO_LEVIATHAN_TENTACLE_1         = 208302,
    GO_LEVIATHAN_TENTACLE_2         = 208301,
    GO_ABYSSAL_CORAL_CHUNK          = 205542,
    GO_NEPTULONS_CACHE_NORMAL       = 205216,
    GO_NEPTULONS_CACHE_HEROIC       = 207973,
    GO_FALLING_ROCKS                = 202742
};

// ---------------------------------------------------------------------------------
// Spells: all of them stand here and nowhere else. Where both difficulties have a row of their own, this is the normal
// one; the core exchanges it while casting.
// ---------------------------------------------------------------------------------
enum TottSpells : uint32
{
    // Events and the ways between the bosses
    SPELL_FALLING_ROCKS             = 74545,
    SPELL_WATER_WINDOW_JUMP_VISUAL  = 74048,
    SPELL_GEYSER_DUMMY              = 91347,
    SPELL_GEYSER_DUMMY_KNOCKBACK    = 91349,
    SPELL_SHOCK_DEFENSE_1           = 86611,
    SPELL_SHOCK_DEFENSE_2           = 86613,
    SPELL_SHOCK_DEFENSE_3           = 86614,
    SPELL_SHOCK_DEFENSE_OZUMAT      = 86618,
    SPELL_TENTACLE_KNOCKBACK        = 84566,
    SPELL_MURLOC_LEASH_RIGHT        = 74563,
    SPELL_MURLOC_LEASH_LEFT         = 74568,
    SPELL_TELEPORTER_ACTIVE_VISUAL  = 95296,
    SPELL_SWELL                     = 76634,
    SPELL_WAVE_OF_CORRUPTION        = 76363,

    // Lady Naz'jar
    SPELL_SUMMON_GEYSER             = 75722,
    SPELL_GEYSER_VISUAL             = 75699,
    SPELL_GEYSER_ERUPTION           = 75700,
    SPELL_FUNGAL_SPORES             = 76001,
    SPELL_FUNGAL_SPORES_AURA        = 80564,
    SPELL_SHOCK_BLAST               = 76008,
    SPELL_WATERSPOUT_SHIELD         = 75683,
    SPELL_WATERSPOUT                = 90440,
    SPELL_WATERSPOUT_RIDE           = 90479,
    SPELL_WATER_WINDOW_BREAK        = 75808,
    SPELL_ARC_SLASH                 = 75907,
    SPELL_GUARD_ENRAGE              = 75998,
    SPELL_CHAIN_LIGHTNING           = 75813,
    SPELL_LIGHTNING_SURGE           = 75992,

    // Commander Ulthok
    SPELL_ULTHOK_INTRO_CEILING      = 76021,
    SPELL_ULTHOK_INTRO_STATE        = 76017,
    SPELL_ULTHOK_INTRO_IMPACT       = 76018,
    SPELL_DARK_FISSURE              = 76047,
    SPELL_DARK_FISSURE_AURA         = 76066,
    SPELL_SQUEEZE                   = 76026,
    SPELL_SQUEEZE_RIDE              = 76038,
    SPELL_CURSE_OF_FATIGUE          = 76094,
    SPELL_ULTHOK_ENRAGE             = 76100,

    // Erunak Stonespeaker and Mindbender Ghur'sha
    SPELL_MAGMA_SPLASH              = 76170,
    SPELL_EARTH_SHARDS              = 84931,
    SPELL_EARTH_SHARDS_AURA         = 84935,
    SPELL_EMBERSTRIKE               = 76165,
    SPELL_LAVA_BOLT                 = 76171,
    SPELL_ENSLAVE                   = 76207,
    SPELL_ENSLAVE_VEHICLE           = 76206,
    SPELL_ENSLAVE_BUFF              = 76213,
    SPELL_MIND_FOG                  = 76234,
    SPELL_MIND_FOG_AURA             = 76230,
    SPELL_MIND_FOG_VISUAL           = 76231,
    SPELL_ABSORB_MAGIC              = 76307,
    SPELL_ABSORB_MAGIC_HEAL         = 76308,
    SPELL_UNRELENTING_AGONY         = 76339,

    // Neptulon and Ozumat
    SPELL_PURIFY                    = 76952,
    SPELL_PURE_WATER                = 84037,
    SPELL_TIDAL_SURGE_CAST          = 76133,
    SPELL_TIDAL_SURGE               = 76155,
    SPELL_WATER_EXPLOSION           = 83479,
    SPELL_ENTANGLING_GRASP          = 83463,
    SPELL_SHADOW_BOLT               = 83914,
    SPELL_BRAIN_SPIKE               = 83915,
    SPELL_VEIL_OF_SHADOW            = 83926,
    SPELL_SHADOW_BLAST              = 83981,
    SPELL_BLIGHT_SPRAY              = 83985,
    SPELL_AURA_OF_DREAD             = 83971,
    SPELL_OZUMAT_GLOBE_IMPACT       = 83126,
    SPELL_BLIGHT_MISSILE            = 83506,
    SPELL_BLIGHT_CHANNEL            = 83672,
    SPELL_BLIGHT_POOL               = 83561,
    SPELL_BLIGHT_ALL                = 83607,
    SPELL_BLIGHT_ALL_AURA           = 83608
};

// ---------------------------------------------------------------------------------
// Shared helpers (instance_throne_of_the_tides.cpp)
// ---------------------------------------------------------------------------------
// The core exchanges a spell for the row of the difficulty while casting, so an aura on a unit and the spell that a
// script hears of carry that id
uint32 GetDifficultySpell(Unit const* unit, uint32 spellId);
bool HasDifficultyAura(Unit const* unit, uint32 spellId);
void RemoveDifficultyAura(Unit* unit, uint32 spellId);
void RemoveAuraFromPlayers(WorldObject const* center, uint32 spellId);

// Some auras never end by themselves. A player who leaves the map with one of them would keep it, so scripts give them
// an end and renew it as long as the fight wants them.
void LimitAura(Unit* unit, uint32 spellId, Milliseconds time);

bool IsBotPlayer(Unit const* unit);

// Players of the map, game masters left out; how many of the living ones stand close (within the range)
struct GroupCheck
{
    uint32 living = 0;
    uint32 dead = 0;
    uint32 close = 0;
    uint32 humans = 0;

    bool AllNear() const { return living && !dead && close == living; }
};
GroupCheck CheckGroup(WorldObject const* center, float range);

// A living player within the range, in a fight or not; nullptr if there is none
Player* SelectRandomPlayer(WorldObject const* center, float range);

// Whoever hung in a vehicle may have come out below the floor or far above it: back to a place that is known to be good
void BringToFloor(Unit* unit, Position const& floor);

// The creature jumps to that place; it is its home from then on. What it does there says the last parameter.
void JumpIn(Creature* creature, Position const& ground, float speed, float height,
    std::function<void(Creature*)> const& landed);

// As above, but first it swims to the window. On the way nobody can touch it.
void SwimIn(Creature* creature, Position const& window, Position const& ground, float speed,
    std::function<void(Creature*)> const& landed);

// What the bosses have in common: the boss frame, the words of a kill and of the death
constexpr uint8 NO_TEXT = 0xFF;

struct TottBossAI : public BossAI
{
    TottBossAI(Creature* creature, uint32 bossId, uint8 slayText, uint8 deathText) : BossAI(creature, bossId),
        _encounterId(bossId), _slayText(slayText), _deathText(deathText)
    {
        // The scheduler of BossAI stands still during a cast or channel. What these bosses put on it (the shield, the
        // end of a grip) must come in time, and nothing of it casts into the middle of another spell.
        scheduler.ClearValidator();
    }

    void EnterEvadeMode(EvadeReason why) override;
    void JustDied(Unit* killer) override;
    void KilledUnit(Unit* victim) override;

    // Helpers are summoned by the fight and must not run at the group on their own
    void JustSummoned(Creature* summon) override { summons.Summon(summon); }

protected:
    // false: the bosses before this one still live, and he has just gone back
    bool StartEncounter(Unit* who);

    // A random player who is not the one the boss hits; the victim only if there is nobody else
    Unit* SelectNonTank(float range = 0.0f);

private:
    uint32 const _encounterId;
    uint8 const _slayText;
    uint8 const _deathText;
};

// Fissures, fog, spouts and the like: they hurt, but nobody can fight them, and they must not hold anybody in combat.
// They have no enemies, so they can never stand there with a victim that is gone.
struct TottHazardAI : public NullCreatureAI
{
    explicit TottHazardAI(Creature* creature) : NullCreatureAI(creature)
    {
        creature->SetReactState(REACT_PASSIVE);
        creature->SetIsCombatDisallowed(true);
    }

    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }
};

// Servants who fight: their spells wait until the last one is out, and they strike in between unless they are casters
struct TottFighterAI : public ScriptedAI
{
    explicit TottFighterAI(Creature* creature, bool strikes = true) : ScriptedAI(creature), _strikes(strikes) { }

    void Reset() override;
    void AttackStart(Unit* target) override;
    void UpdateAI(uint32 diff) override;

protected:
    virtual void HandleEvent(uint32 eventId) = 0;

    // Any living player of the fight, the victim if there is nobody else
    Unit* SelectAnybody(float range = 50.0f);

private:
    bool const _strikes;
};

template<class AI, class T>
inline AI* GetThroneOfTheTidesAI(T* obj)
{
    return GetInstanceAI<AI>(obj, ThroneOfTheTidesScriptName);
}

#define RegisterThroneOfTheTidesCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetThroneOfTheTidesAI)
}

#endif // DEF_DC_THRONE_OF_THE_TIDES_H
