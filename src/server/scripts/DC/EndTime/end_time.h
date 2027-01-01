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

// DarkChaos: End Time of Cataclysm 4.3 (map 938), five players, normal, heroic and Mythic. Cataclysm had it on heroic
// only.
// Course of the fights and most places: ArgusCore, MiauCore (TrinityCore 4.3.4) and Legends-of-Azeroth (all GPL
// version 2 or later), written anew for this core.
// Notes: Custom/Custom feature SQLs/worlddb/HourOfTwilight/05_SCRIPT_NOTES_END_TIME.md

#ifndef DEF_DC_END_TIME_H
#define DEF_DC_END_TIME_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "InstanceScript.h"
#include "PassiveAI.h"
#include "Position.h"
#include "ScriptedCreature.h"
#include <array>
#include <functional>
#include <unordered_map>
#include <vector>

class Map;
class Player;

namespace EndTime
{
constexpr char const* DataHeader = "ET";
#define EndTimeScriptName "instance_end_time"

constexpr uint32 MAP_END_TIME = 938;

// Bots do not step out of a blow, nor out of what lies on the ground: so much of the damage reaches them
constexpr float BOT_SHARE = 0.45f;
constexpr float BOT_GROUND_SHARE = 0.25f;

// ---------------------------------------------------------------------------------
// Data
// ---------------------------------------------------------------------------------
// Two of the four echoes are there: one of each pair, in an order that is drawn too. So every instance has the same
// three encounters, and the two that were not drawn leave no gap.
enum EtData : uint32
{
    // Encounters, in the order of their DungeonEncounter rows
    DATA_FIRST_PAIR             = 0,    // Echo of Sylvanas or Echo of Tyrande
    DATA_SECOND_PAIR            = 1,    // Echo of Jaina or Echo of Baine
    DATA_MUROZOND               = 2,
    ET_ENCOUNTER_COUNT          = 3,

    // Creatures and objects
    DATA_HOURGLASS              = 10,
    DATA_NOZDORMU,                      // the one at the Bronze Dragonshrine

    // GetData / SetData
    DATA_BOSSES_SEEN            = 20,   // bits: this one has made his entrance, so he does not do it again
    DATA_FRAGMENTS,                     // GetData: how many fragments of Jaina's staff have been found
    DATA_POOLS,                         // how many pools of moonlight are done
    DATA_GUARDS_LEFT,                   // GetData: how many still guard the Bronze Dragonshrine
    DATA_BREAK_PLATFORM,                // SetData: this platform of Baine's falls into the lava, for a while
    DATA_REBUILD_PLATFORMS,             // SetData: all of them are whole again
    DATA_FURTHEST_PLACE,                // GetData: where the group has to go now, see Place
    DATA_PLACE_OPEN             = 40,   // GetData, + a place: one may go there

    // SetGuidData
    DATA_FRAGMENT_TAKEN         = 50
};

// What the instance remembers over a reload
enum EtPersistentData : uint32
{
    PERSIST_DRAW                = 0,    // see EtDraw
    PERSIST_FRAGMENTS           = 1,    // bits
    PERSIST_POOLS               = 2,
    PERSIST_BOSSES_SEEN         = 3,
    ET_PERSISTENT_COUNT         = 4
};

enum EtDraw : uint32
{
    DRAW_DONE                   = 0x1,
    DRAW_TYRANDE                = 0x2,  // instead of Sylvanas
    DRAW_BAINE                  = 0x4,  // instead of Jaina
    DRAW_SECOND_PAIR_FIRST      = 0x8   // the echo of the second pair is the one the group meets first
};

enum EtActions : int32
{
    ACTION_REWIND               = 101,  // to Murozond: somebody has turned the hourglass
    ACTION_THROW_BACK           = 102,  // to Baine: his own totem hits him
    ACTION_FIGHT_BEGINS         = 110,  // to Nozdormu
    ACTION_TURNS_TIME           = 111,
    ACTION_FAREWELL             = 112
};

// Phases of the map: the second one holds what must not be seen yet
constexpr uint32 PHASE_WORLD  = 1;
constexpr uint32 PHASE_HIDDEN = 2;

constexpr uint8 NO_TEXT = 0xFF;

// ---------------------------------------------------------------------------------
// Entries: Cataclysm's own; 938000 - 938099 are ours
// ---------------------------------------------------------------------------------
enum EtCreatures : uint32
{
    // Bosses
    BOSS_ECHO_OF_SYLVANAS           = 54123,
    BOSS_ECHO_OF_TYRANDE            = 54544,
    BOSS_ECHO_OF_JAINA              = 54445,
    BOSS_ECHO_OF_BAINE              = 54431,
    BOSS_MUROZOND                   = 54432,

    // Ours: an invisible one that stands at a place and shows a spell, and a field of broken time
    NPC_ET_DUMMY                    = 938000,
    NPC_DISTORTION_FIELD            = 938001,

    // Friends
    NPC_NOZDORMU                    = 54476,
    NPC_NOZDORMU_BRONZE             = 54751,
    NPC_IMAGE_OF_NOZDORMU           = 54867,

    // Echo of Sylvanas
    NPC_RISEN_GHOUL                 = 54191,
    NPC_BLIGHTED_ARROWS             = 54403,

    // Echo of Tyrande
    NPC_POOL_OF_MOONLIGHT           = 54508,
    NPC_MOONLANCE                   = 54574,
    NPC_MOONLANCE_LEFT              = 54580,
    NPC_MOONLANCE_MIDDLE            = 54581,
    NPC_MOONLANCE_RIGHT             = 54582,
    NPC_EYE_OF_ELUNE_1              = 54594,
    NPC_EYE_OF_ELUNE_2              = 54597,

    // Echo of Jaina
    NPC_FROST_BLADE                 = 54494,
    NPC_FLARECORE_EMBER             = 54446,
    NPC_BLINK_TARGET                = 54542,
    NPC_ARCANE_CIRCLE               = 54639,

    // Echo of Baine
    NPC_BAINES_TOTEM                = 54434,

    // Ruby Dragonshrine
    NPC_SCOURGE_BEAST               = 54507,
    NPC_GEIST                       = 54511,

    // Emerald Dragonshrine
    NPC_SENTINEL                    = 54512,
    NPC_NIGHTSABER_1                = 54688,
    NPC_NIGHTSABER_2                = 54699,
    NPC_NIGHTSABER_3                = 54700,
    NPC_HUNTRESS                    = 54701,

    // Azure Dragonshrine
    NPC_FOOTMAN                     = 54687,
    NPC_PRIEST                      = 54690,
    NPC_SORCERESS                   = 54691,
    NPC_RIFLEMAN                    = 54693,
    NPC_FOUNTAIN_OF_LIGHT           = 54795,

    // Obsidian Dragonshrine
    NPC_DRAKE                       = 54543,
    NPC_BREAKER                     = 54552,
    NPC_SEER                        = 54553,
    NPC_UNDYING_FLAME               = 54550,
    NPC_RUPTURED_GROUND             = 54566,
    NPC_CALL_FLAMES                 = 54585,

    // Bronze Dragonshrine
    NPC_INFINITE_SUPPRESSOR         = 54920,
    NPC_INFINITE_WARDEN             = 54923
};

enum EtGameObjects : uint32
{
    GO_HOURGLASS_OF_TIME            = 209249,
    GO_FRAGMENT_OF_JAINAS_STAFF     = 209318,
    GO_DEVICE_RUBY                  = 209437,
    GO_DEVICE_EMERALD               = 209438,
    GO_DEVICE_OBSIDIAN              = 209439,
    GO_DEVICE_BRONZE                = 209440,
    GO_DEVICE_ENTRANCE              = 209441,
    GO_DEVICE_AZURE                 = 209442,
    GO_DEVICE_RUBY_ARRIVAL          = 209443,
    GO_MUROZONDS_CACHE              = 209547,
    GO_PLATFORM_1                   = 209670,
    GO_PLATFORM_2                   = 209693,
    GO_PLATFORM_3                   = 209694,
    GO_PLATFORM_4                   = 209695,
    GO_FIRE_WALL                    = 209990
};

// The line that counts what has been found of Jaina's staff
enum EtWorldStates : uint32
{
    WORLD_STATE_SHOW_FRAGMENTS      = 6046,
    WORLD_STATE_FRAGMENTS           = 6025
};

// ---------------------------------------------------------------------------------
// Spells: Cataclysm's own; 1046000 - 1046019 are ours. "at a player" = damage that the scripts hand out themselves
// ---------------------------------------------------------------------------------
enum EtSpells : uint32
{
    // Ours
    SPELL_GROUND_MARK               = 1046000,  // on the invisible helper: here something will strike
    SPELL_INFINITE_BREATH_DAMAGE    = 1046001,  // at a player
    SPELL_DISTORTION_DAMAGE         = 1046002,  // at a player
    SPELL_POOL_OF_MOONLIGHT         = 1046003,  // on a pool
    SPELL_MOONLIT                   = 1046004,  // on a player who stands in the light
    SPELL_MOON_GLAIVE               = 1046005,
    SPELL_RAKE                      = 1046006,
    SPELL_MULTI_SHOT                = 1046090,  // the row 102411 belongs to another place
    SPELL_ARROWS_BURST_LOOK         = 1046092,  // at a place
    SPELL_STAR_STRIKES              = 1046093,  // at a place

    SPELL_DEVICE_TELEPORT           = 102564,   // the look of it

    // Echo of Sylvanas
    SPELL_UNHOLY_SHOT               = 101411,
    SPELL_SHRIEK_OF_THE_HIGHBORNE   = 101412,
    SPELL_BLACK_ARROW               = 101404,
    SPELL_BLACK_ARROW_DAMAGE        = 103175,   // at a player
    SPELL_BLIGHTED_ARROWS           = 101401,
    SPELL_BLIGHTED_ARROWS_GROUND    = 101552,
    SPELL_BLIGHTED_ARROWS_DAMAGE    = 103171,   // at a player
    SPELL_BLIGHTED_ARROWS_BURST     = 100763,   // at a player
    SPELL_SHADOW_TELEPORT           = 101398,
    SPELL_DEATH_GRIP                = 101397,
    SPELL_CALLING                   = 100686,
    SPELL_CALLING_SHADOWS           = 105766,
    SPELL_GHOUL_GLOW                = 100867,
    SPELL_WRACKING_PAIN             = 100865,   // from one ghoul to the next
    SPELL_WRACKING_PAIN_DAMAGE      = 101221,   // at a player
    SPELL_SACRIFICE                 = 101348,
    SPELL_SACRIFICE_DAMAGE          = 101257,   // at a player

    // Echo of Tyrande
    SPELL_IN_SHADOW                 = 101841,
    SPELL_MOONBOLT                  = 102193,
    SPELL_STARDUST                  = 102173,
    SPELL_MOONLANCE                 = 102151,
    SPELL_MOONLANCE_LIGHT           = 102150,
    SPELL_MOONLANCE_DAMAGE          = 102149,   // at a player
    SPELL_EYES_OF_THE_GODDESS       = 102181,
    SPELL_PIERCING_GAZE             = 102182,
    SPELL_PIERCING_GAZE_DAMAGE      = 102183,   // at a player
    SPELL_DARK_MOONLIGHT            = 102414,
    SPELL_MOONBEAM                  = 108642,
    SPELL_LUNAR_GUIDANCE            = 102472,
    SPELL_TEARS_OF_ELUNE            = 102241,
    SPELL_TEARS_OF_ELUNE_FALL       = 102243,
    SPELL_TEARS_OF_ELUNE_DAMAGE     = 102244,   // at a player

    // Echo of Jaina
    SPELL_ARCANE_CIRCLE             = 102206,
    SPELL_PYROBLAST                 = 101809,
    SPELL_FROSTBOLT_VOLLEY          = 101810,
    SPELL_BLINK                     = 101812,
    SPELL_FROST_BLADES              = 101339,
    SPELL_FROST_BLADES_LOOK         = 101338,
    SPELL_FROST_BLADES_DAMAGE       = 101337,   // at a player
    SPELL_FLARECORE                 = 101927,
    SPELL_FLARECORE_EMBER           = 101588,
    SPELL_FLARE_UP                  = 101589,
    SPELL_UNSTABLE_FLARE            = 101980,   // at a player
    SPELL_FLARE                     = 101587,   // at a player

    // Echo of Baine
    SPELL_BAINE_VISUALS             = 101624,
    SPELL_THROW_TOTEM               = 101615,
    SPELL_THROW_TOTEM_DAMAGE        = 101614,   // at a player
    SPELL_BAINES_TOTEM              = 101594,
    SPELL_THROW_TOTEM_BACK          = 101603,
    SPELL_HIT_BY_TOTEM              = 101602,
    SPELL_PULVERIZE                 = 101625,
    SPELL_PULVERIZE_DAMAGE          = 101627,   // at a player
    SPELL_PULVERIZE_BLOW            = 101815,
    SPELL_MOLTEN_AXE                = 101836,
    SPELL_MOLTEN_BLAST              = 101840,   // at a player
    SPELL_MAGMA                     = 101619,   // at a player
    SPELL_MOLTEN_FISTS              = 101866,

    // Murozond
    SPELL_TEMPORAL_BLAST            = 102381,
    SPELL_DISTORTION_BOMB           = 102516,
    SPELL_DISTORTION_FIELD          = 101984,
    SPELL_INFINITE_BREATH           = 102569,
    SPELL_TAIL_SWEEP                = 108589,   // at a player
    SPELL_REWIND_TIME               = 101590,   // on Nozdormu
    SPELL_REWOUND                   = 101591,   // on a player
    SPELL_TEMPORAL_SNAPSHOT         = 101592,
    SPELL_SANDS_OF_THE_HOURGLASS    = 102668,
    SPELL_BLESSING_OF_THE_BRONZE    = 102364,
    SPELL_FADING                    = 107550,

    // What the hourglass takes from the players: they can use Heroism and its like again
    SPELL_EXHAUSTION                = 57723,
    SPELL_SATED                     = 57724,

    // On the ways
    SPELL_FACE_KICK                 = 101888,
    SPELL_WAIL_OF_THE_DEAD          = 101891,
    SPELL_PUTRID_SPIT               = 102063,
    SPELL_FLESH_RIP                 = 102066,
    SPELL_CADAVER_TOSS              = 109952,
    SPELL_CANNIBALIZE               = 109944,
    SPELL_SHOOT                     = 102410,
    SPELL_SHIELD_WALL               = 101811,
    SPELL_SHIELD_BASH               = 101817,
    SPELL_THUNDERCLAP               = 101820,
    SPELL_POWER_WORD_SHIELD         = 102409,
    SPELL_FOUNTAIN_OF_LIGHT         = 102405,
    SPELL_LIGHT_RAIN                = 102406,
    SPELL_ARCANE_BLAST              = 101816,
    SPELL_BREAK_ARMOR               = 102132,
    SPELL_RUPTURE_GROUND            = 102124,
    SPELL_RUPTURED_GROUND           = 102128,
    SPELL_RUPTURED_GROUND_DAMAGE    = 102130,   // at a player
    SPELL_ENRAGE                    = 102134,
    SPELL_FLAME_BREATH              = 102135,
    SPELL_CALL_FLAMES               = 102156,
    SPELL_CALL_FLAMES_LOOK          = 102153,
    SPELL_SEAR_FLESH                = 102158,
    SPELL_SCORCHED                  = 102045,
    SPELL_SCORCHED_DAMAGE           = 102057,   // at a player
    SPELL_VOID_SHIELD               = 102599,
    SPELL_VOID_STRIKE               = 102598,
    SPELL_ARCANE_WAVE               = 102601,
    SPELL_TEMPORAL_VORTEX           = 102600
};

// ---------------------------------------------------------------------------------
// Places. No way leads from one to another; only the devices in time do.
// ---------------------------------------------------------------------------------
enum class Place : uint8
{
    Entrance    = 0,
    Ruby,                       // Sylvanas
    Emerald,                    // Tyrande
    Azure,                      // Jaina
    Obsidian,                   // Baine
    Bronze,                     // Murozond
    Count
};

inline Position const sylvanasPos       = { 3840.03f, 914.04f, 56.02f, 1.63f };
inline Position const tyrandePos        = { 2829.0f, 53.0f, 1.4f, 0.13f };
inline Position const jainasCirclePos   = { 3045.0f, 516.0f, 21.5f, 3.19f };
inline Position const bainePos          = { 4381.0f, 1482.0f, 131.3f, 4.71f };
inline Position const murozondPos       = { 4181.1f, -420.2f, 119.8f, 2.98f };
inline Position const murozondAirPos    = { 4181.1f, -420.2f, 138.4f, 2.98f };

// ---------------------------------------------------------------------------------
// Shared helpers (instance_end_time.cpp)
// ---------------------------------------------------------------------------------
// The core exchanges a spell for the row of the difficulty while casting, so an aura on a unit and the spell that a
// script hears of carry that id
uint32 GetDifficultySpell(Unit const* unit, uint32 spellId);
bool IsSpell(Unit const* unit, SpellInfo const* spellInfo, uint32 spellId);
bool HasDifficultyAura(Unit const* unit, uint32 spellId);
void RemoveDifficultyAura(Unit* unit, uint32 spellId);
void RemoveAuraFromPlayers(WorldObject const* center, uint32 spellId);

// Puts an aura on somebody whatever targets its row allows; it takes the row of the difficulty and ends after the time
// (0: never)
void GiveAura(Unit* caster, Unit* target, uint32 spellId, Milliseconds time);

bool IsBotPlayer(Unit const* unit);

// Nobody but bots is on the map; game masters do not count
bool IsGroupOfBots(Map* map);

// A keystone runs against the clock: talks that nobody can skip are short then
bool IsKeystoneRunning(Map* map);

// The place he is at, or was carried to
Place GetPlaceOf(Position const& pos);

// Living players in the phase of the center within the range who fulfil the condition, no game masters
using PlayerCondition = std::function<bool(Player const*)>;
std::vector<Player*> GetPlayers(WorldObject const* center, float range, PlayerCondition const& condition = nullptr);
Player* SelectRandomPlayer(WorldObject const* center, float range);
Player* SelectNearestPlayer(WorldObject const* center, float range, PlayerCondition const& condition = nullptr);

// Damage of a spell "at a player": what the row of the difficulty says, or a part of it
void HitPlayer(Creature* caster, Player* target, uint32 spellId, float share = 1.0f);

// The same for everybody who fulfils the condition. Bots get only their part of it. Returns how many were hit.
uint32 HitPlayers(Creature* caster, uint32 spellId, PlayerCondition const& condition, float botShare = BOT_SHARE,
    float share = 1.0f);

// Does he stand on that spot? Height differences up to the height of a room do not count.
bool IsOnSpot(Position const& who, Position const& center, float radius);
bool IsInCone(Position const& who, Position const& from, float angle, float arc, float range);

// How far he is from the line between two points
float GetDistanceToLine(Position const& who, Position const& from, Position const& to);

// A point so far away in that direction, on the ground that lies there. No walls are looked at.
Position GetGroundPoint(WorldObject const* object, Position const& from, float angle, float distance);

// An invisible helper at a place, which shows a spell there
Creature* CallDummy(Creature* summoner, Position const& place, Milliseconds time);

// The mark on the ground that says: here something will strike
Creature* CallMark(Creature* summoner, Position const& place, float radius, Milliseconds time);

// It runs at the nearest player if it does not fight yet. false: there is nobody.
bool SetOnNearestPlayer(Creature* creature, float range);

// Through the device in time to a place that is open. false: he cannot go now.
bool CarryTo(Player* player, Place place);
bool IsPlaceOpen(InstanceScript const* instance, Place place);

// ---------------------------------------------------------------------------------
// What the bosses have in common
// ---------------------------------------------------------------------------------
// All five are called by the instance script: the database knows no spawns of them.
struct EtBossAI : public BossAI
{
    // credit: the entry whose death counts for the encounter, which is the same for both echoes of a pair
    EtBossAI(Creature* creature, uint32 bossId, uint32 credit, float leash);

    void Reset() override;
    void EnterEvadeMode(EvadeReason why) override;
    void JustDied(Unit* killer) override;
    void UpdateAI(uint32 diff) override;

    // Helpers are summoned by the fight and must not run at the group on their own
    void JustSummoned(Creature* summon) override { summons.Summon(summon); }

protected:
    // false: he has just gone back
    bool StartEncounter(Unit* who);

    // As long as he is untouchable he does nothing but what stands on the scheduler `show`
    void SetUntouchable(bool untouchable);
    [[nodiscard]] bool IsUntouchable() const { return _untouchable; }

    // He makes his entrance only once in an instance
    [[nodiscard]] bool HasBeenSeen() const;

    // From now on he can be fought. He attacks at once if somebody is near.
    void GetReady(float pullRange);

    // Before a blow into one direction: he stands and looks there until he is released
    void HoldFacing(float angle);
    void ReleaseFacing();

    // After a jump through space he has forgotten whom he ran after
    void ResumeChase();

    // A random player who is not the one the boss hits; the victim only if there is nobody else, and that may be
    // nobody at all
    Unit* SelectNonTank(float range = 0.0f);

    // Casts only if there is somebody
    void CastAt(Unit* target, uint32 spellId, bool triggered = false);

    // The victim is out of the reach of his blows
    [[nodiscard]] bool IsVictimAway() const;

    // Runs while he does not fight
    TaskScheduler show;

private:
    uint32 const _encounterId;
    uint32 const _credit;
    float const _leash;
    uint32 _leashTimer = 0;
    bool _untouchable = false;
};

// Embers, fields and the like: they may hurt, but nobody can fight them, and they must not hold anybody in combat. They
// have no enemies, so they can never stand there with a victim that is gone.
struct EtHazardAI : public NullCreatureAI
{
    explicit EtHazardAI(Creature* creature) : NullCreatureAI(creature)
    {
        creature->SetReactState(REACT_PASSIVE);
        creature->SetIsCombatDisallowed(true);
        creature->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
    }

    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }
};

// Something that flies straight on over the ground and hits everybody once whom it touches: a blade, a lance. The boss
// deals the damage. SetGUID: the boss; StartLane: where it goes.
struct EtRunnerAI : public EtHazardAI
{
    EtRunnerAI(Creature* creature, uint32 look, uint32 damage, float radius);

    void Run(Creature* boss, float angle, float distance, float speed);

private:
    void Touch();

    uint32 const _look;
    uint32 const _damage;
    float const _radius;
    ObjectGuid _bossGUID;
    GuidSet _touched;
};

template<class AI, class T>
inline AI* GetEndTimeAI(T* obj)
{
    return GetInstanceAI<AI>(obj, EndTimeScriptName);
}

#define RegisterEndTimeCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetEndTimeAI)
#define RegisterEndTimeGameObjectAI(ai_name) RegisterGameObjectAIWithFactory(ai_name, GetEndTimeAI)
}

#endif // DEF_DC_END_TIME_H
