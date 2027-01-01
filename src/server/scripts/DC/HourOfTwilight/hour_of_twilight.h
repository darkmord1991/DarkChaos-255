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

// DarkChaos: Hour of Twilight of Cataclysm 4.3 (map 940), five players, normal, heroic and Mythic. Cataclysm had it
// on heroic only.
// Course of the fights and most places: ArgusCore, MiauCore (TrinityCore 4.3.4) and Legends-of-Azeroth (all GPL
// version 2 or later), written anew for this core.
// Notes: Custom/Custom feature SQLs/worlddb/HourOfTwilight/02_SCRIPT_NOTES.md

#ifndef DEF_DC_HOUR_OF_TWILIGHT_H
#define DEF_DC_HOUR_OF_TWILIGHT_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "InstanceScript.h"
#include "PassiveAI.h"
#include "Position.h"
#include "ScriptedCreature.h"
#include <functional>
#include <vector>

class Map;
class Player;

namespace HourOfTwilight
{
constexpr char const* DataHeader = "HOT";
#define HourOfTwilightScriptName "instance_hour_of_twilight"

constexpr uint32 MAP_HOUR_OF_TWILIGHT = 940;

// Bots do not step out of what lies on the ground: so much of its damage reaches them
constexpr float BOT_SHARE = 0.45f;

// ---------------------------------------------------------------------------------
// Data
// ---------------------------------------------------------------------------------
enum HotData : uint32
{
    // Bosses, in the order of their DungeonEncounter rows
    DATA_ARCURION               = 0,
    DATA_ASIRA                  = 1,
    DATA_BENEDICTUS             = 2,
    HOT_ENCOUNTER_COUNT         = 3,

    // Creatures and objects
    DATA_THRALL                 = 10,   // the one of the present stage
    DATA_ENTRY_WALL,
    DATA_EXIT_WALL,

    // SetData / GetData
    DATA_THRALL_STAGE           = 20,   // 1 - 5, 0: he has nothing more to do
    DATA_THRALL_POINT,                  // how many points of the way of this stage lie behind him
    DATA_BOSSES_SEEN,                   // bits: this boss has shown himself, so he does not hide again
    DATA_MELT_WALL                      // SetData: Thrall has cast at the wall behind Arcurion
};

// What the instance remembers over a reload
enum HotPersistentData : uint32
{
    PERSIST_STAGE               = 0,
    PERSIST_POINT               = 1,
    PERSIST_BOSSES_SEEN         = 2,
    HOT_PERSISTENT_COUNT        = 4
};

enum HotActions : int32
{
    // To a boss
    ACTION_SHOW                 = 101,  // Thrall has called him
    ACTION_WELCOME              = 102,  // Benedictus: the group comes down the tunnel

    // To Thrall
    ACTION_BIND                 = 110,  // Icy Tomb, Twilight Epiphany: he does nothing until he is free
    ACTION_FREE                 = 111,
    ACTION_BLOODLUST            = 112,
    ACTION_WATER_SHELL          = 113
};

// Phases of the map: the second one holds what must not be seen yet
constexpr uint32 PHASE_WORLD  = 1;
constexpr uint32 PHASE_HIDDEN = 2;

// Friend of all players and enemy of all monsters; Cataclysm's own, exists in our FactionTemplate
constexpr uint32 FACTION_THRALL = 2141;

// Seconds
constexpr uint32 LONGEST_WAIT = 60;         // Thrall and the drakes wait for nobody longer than that
constexpr uint32 LONGEST_FIGHT = 180;       // on the way; somebody may be held in combat by something nobody sees

// ---------------------------------------------------------------------------------
// Entries: Cataclysm's own; 940000 - 940099 are ours
// ---------------------------------------------------------------------------------
enum HotCreatures : uint32
{
    // Bosses
    BOSS_ARCURION                   = 54590,
    BOSS_ASIRA                      = 54968,
    BOSS_BENEDICTUS                 = 54938,

    // Thrall, one entry for each stage of the way
    NPC_THRALL_ENTRANCE             = 54548,
    NPC_THRALL_ARCURION             = 55779,
    NPC_THRALL_ASIRA                = 54972,
    NPC_THRALL_TUNNEL               = 54634,
    NPC_THRALL_BENEDICTUS           = 54971,

    // Ours: an invisible one that stands at a place and shows a spell
    NPC_HOT_DUMMY                   = 940000,

    // Arcurion
    NPC_FROZEN_SERVITOR_LEDGE       = 54600,
    NPC_ICY_TOMB                    = 54995,

    // Asira Dawnslayer
    NPC_RISING_FIRE_TOTEM           = 55474,
    NPC_LIFE_WARDEN_THRALL          = 55415,
    NPC_LIFE_WARDEN                 = 55549,

    // Archbishop Benedictus
    NPC_HOLY_SHIELD                 = 54955,
    NPC_PURIFYING_LIGHT             = 55377,
    NPC_PURIFYING_BLAST             = 55427,
    NPC_CORRUPTING_TWILIGHT         = 55467,
    NPC_TWILIGHT_BLAST              = 55468,
    NPC_WAVE_OF_VIRTUE              = 55441,
    NPC_WAVE_OF_TWILIGHT            = 55469,
    NPC_WATER_SHELL                 = 55447,

    // On the ways between the bosses
    NPC_FROZEN_SERVITOR             = 54555,
    NPC_CRYSTALLINE_ELEMENTAL       = 55559,
    NPC_FROZEN_SHARD                = 55563,
    NPC_TWILIGHT_ASSASSIN           = 55106,
    NPC_TWILIGHT_RANGER             = 55107,
    NPC_TWILIGHT_SHADOW_WALKER      = 55109,
    NPC_TWILIGHT_THUG               = 55111,
    NPC_TWILIGHT_BRUISER            = 55112,
    NPC_FACELESS_BRUTE              = 54632,
    NPC_FACELESS_SHADOW_WEAVER      = 54633,
    NPC_FACELESS_BORER              = 54686,
    NPC_DARK_HAZE                   = 54628,
    NPC_FLAILING_TENTACLE           = 54696
};

enum HotObjects : uint32
{
    GO_ENTRY_WALL                   = 210049,
    GO_EXIT_WALL                    = 210048,
    GO_TIME_TRANSIT_DEVICE          = 210026,
    GO_PORTAL_STORMWIND             = 209080,
    GO_PORTAL_ORGRIMMAR             = 209081
};

// ---------------------------------------------------------------------------------
// Spells: all of them stand here and nowhere else. Where both difficulties have a row of their own, this is the normal
// one; the core exchanges it while casting. 1045000 - 1045099 are ours.
// "at a player": the script decides who is hit and casts this one at him.
// ---------------------------------------------------------------------------------
enum HotSpells : uint32
{
    // Thrall
    SPELL_GHOST_WOLF                = 2645,
    SPELL_LAVA_BURST                = 107980,
    SPELL_MOLTEN_FURY               = 103905,
    SPELL_BLOODLUST                 = 103834,
    SPELL_RISING_FIRE_TOTEM         = 108374,
    SPELL_RISING_FIRE               = 103813,
    SPELL_HEALING_WAVE              = 103641,
    SPELL_CLEANSE_SPIRIT            = 103550,
    SPELL_WATER_SHELL_CAST          = 103688,
    SPELL_WATER_SHELL_LOOK          = 1045001,

    // Marks a place on the ground where something will strike
    SPELL_GROUND_MARK               = 1045000,

    // Arcurion
    SPELL_ARCURION_COMES            = 104767,
    SPELL_HAND_OF_FROST             = 102593,
    SPELL_CHAINS_OF_FROST           = 102582,
    SPELL_ICY_TOMB                  = 103252,
    SPELL_ICY_TOMB_LOOK             = 103251,
    SPELL_SERVITOR_COMES            = 103595,
    SPELL_ICY_BOULDER_THROW         = 102198,
    SPELL_ICY_BOULDER               = 102199,   // at a player
    SPELL_TORRENT_OF_FROST          = 104050,
    SPELL_TORRENT_OF_FROST_DAMAGE   = 103904,   // at a player

    // Asira Dawnslayer
    SPELL_MARK_OF_SILENCE           = 102726,
    SPELL_THROW_KNIFE               = 103597,   // at a player
    SPELL_SILENCED                  = 103587,
    SPELL_CHOKING_SMOKE_BOMB        = 103558,
    SPELL_CHOKING_SMOKE_DAMAGE      = 103790,   // at a player
    SPELL_BLADE_BARRIER             = 103419,
    SPELL_LESSER_BLADE_BARRIER      = 103562,

    // Archbishop Benedictus: light
    SPELL_HOLY_WALL                 = 102629,
    SPELL_SMITE                     = 104503,
    SPELL_RIGHTEOUS_SHEAR           = 103151,
    SPELL_RIGHTEOUS_SHEAR_DAMAGE    = 103161,   // at a player
    SPELL_PURIFYING_LIGHT           = 103565,
    SPELL_PURIFYING_LIGHT_ORB       = 103578,
    SPELL_PURIFYING_BLAST_THROW     = 103648,
    SPELL_PURIFYING_BLAST           = 103651,   // at a player
    SPELL_PURIFIED_GROUND           = 103654,
    SPELL_PURIFIED_DAMAGE           = 103653,   // at a player
    SPELL_WAVE_OF_VIRTUE            = 103678,
    SPELL_WAVE_OF_VIRTUE_DAMAGE     = 103684,   // at a player
    SPELL_SEEPING_LIGHT             = 104528,   // at a player

    // ... and twilight
    SPELL_TWILIGHT_EPIPHANY         = 103754,
    SPELL_TWILIGHT_EPIPHANY_DAMAGE  = 103755,   // at a player
    SPELL_ENGULFING_TWILIGHT        = 103762,
    SPELL_TWILIGHT_TRANSFORM        = 103765,
    SPELL_TWILIGHT_BLAST            = 104504,
    SPELL_TWILIGHT_SHEAR            = 103363,
    SPELL_TWILIGHT_SHEAR_DAMAGE     = 103526,   // at a player
    SPELL_CORRUPTING_TWILIGHT       = 103767,
    SPELL_CORRUPTING_TWILIGHT_ORB   = 103769,
    SPELL_TWILIGHT_BOLT_THROW       = 103776,
    SPELL_TWILIGHT_BOLT             = 103777,   // at a player
    SPELL_TWILIGHT_GROUND           = 103774,
    SPELL_TWILIGHT_GROUND_DAMAGE    = 103775,   // at a player
    SPELL_WAVE_OF_TWILIGHT          = 103780,
    SPELL_WAVE_OF_TWILIGHT_DAMAGE   = 103781,   // at a player
    SPELL_SEEPING_TWILIGHT          = 104537,   // at a player

    // On the ways between the bosses
    SPELL_SERVITOR_BOULDER          = 105433,
    SPELL_IMPALE                    = 104019,
    SPELL_STEALTH                   = 102921,
    SPELL_GARROTE                   = 102925,
    SPELL_BACKSTAB                  = 102924,
    SPELL_EVISCERATE                = 102967,
    SPELL_CLEAVE                    = 103001,
    SPELL_STAGGERING_BLOW           = 103000,
    SPELL_MORTAL_STRIKE             = 103002,
    SPELL_SHOOT                     = 102978,
    SPELL_ICE_ARROW                 = 108443,
    SPELL_DISENGAGE                 = 102975,
    SPELL_BASH                      = 102990,
    SPELL_BEATDOWN                  = 102989,
    SPELL_MIND_FLAY                 = 103024,
    SPELL_HUNGERING_SHADOWS         = 103021,
    SPELL_TENTACLE_SMASH            = 102848,
    SPELL_SQUEEZE_LIFELESS          = 102861,
    SPELL_SEEKING_SHADOWS           = 102984,
    SPELL_SHADOW_VOLLEY             = 102992,
    SPELL_SHADOW_BORE               = 102995,
    SPELL_DARK_HAZE                 = 102287
};

// ---------------------------------------------------------------------------------
// Places
// ---------------------------------------------------------------------------------
// The entrance; the two places the device in time leads to (Cataclysm's 108928 and 108929); the end of the canyon
inline Position const entrancePos       = { 4927.03f, 315.03f, 100.157f, 4.712f };
inline Position const behindArcurionPos = { 4440.64f, 454.088f, 46.311f, 3.25432f };
inline Position const templePos         = { 3943.19f, 288.46f, 13.5f, 2.88f };
inline Position const canyonEndPos      = { 4262.0f, 575.0f, -6.5f, 5.99f };
inline Position const platformPos       = { 3546.42f, 272.74f, -115.88f, 0.22f };

// ---------------------------------------------------------------------------------
// Shared helpers (instance_hour_of_twilight.cpp)
// ---------------------------------------------------------------------------------
// The core exchanges a spell for the row of the difficulty while casting, so an aura on a unit and the spell that a
// script hears of carry that id
uint32 GetDifficultySpell(Unit const* unit, uint32 spellId);
bool HasDifficultyAura(Unit const* unit, uint32 spellId);
void RemoveDifficultyAura(Unit* unit, uint32 spellId);
void RemoveAuraFromPlayers(WorldObject const* center, uint32 spellId);

// Puts an aura on somebody whatever targets its row allows; it takes the row of the difficulty and ends after the time
void GiveAura(Unit* caster, Unit* target, uint32 spellId, Milliseconds time);

bool IsBotPlayer(Unit const* unit);

// Nobody but bots is on the map; game masters do not count
bool IsGroupOfBots(Map* map);

// A keystone runs against the clock: talks that nobody can skip are short then
bool IsKeystoneRunning(Map* map);

// Players of the map, game masters left out; how many of the living ones stand close (within the range), and how many
// of those fight
struct GroupCheck
{
    uint32 living = 0;
    uint32 close = 0;
    uint32 fighting = 0;
};
GroupCheck CheckGroup(Map* map, Position const& center, float range);

// Living players in the phase of the center within the range who fulfil the condition, no game masters
using PlayerCondition = std::function<bool(Player const*)>;
std::vector<Player*> GetPlayers(WorldObject const* center, float range, PlayerCondition const& condition = nullptr);
Player* SelectRandomPlayer(WorldObject const* center, float range);
Player* SelectNearestPlayer(WorldObject const* center, float range);

// Damage of a spell "at a player": what the row of the difficulty says, or a part of it
void HitPlayer(Creature* caster, Player* target, uint32 spellId, float share = 1.0f);

// The same for everybody who fulfils the condition. Bots get the smaller part. Returns how many were hit.
uint32 HitPlayers(Creature* caster, uint32 spellId, PlayerCondition const& condition, float botShare = BOT_SHARE);

// Does he stand on that spot? Height differences up to the height of a room do not count.
bool IsOnSpot(Position const& who, Position const& center, float radius);

// Where somebody stands, seen from a point that looks in a direction: so far ahead, and so far beside that line
struct LanePlace
{
    float along;
    float beside;
};
LanePlace GetLanePlace(Position const& who, Position const& from, float angle);

// A point so far away in that direction, on the ground that lies there. No walls are looked at.
Position GetGroundPoint(WorldObject const* object, Position const& from, float angle, float distance);

// Where Thrall stands in a stage of his way if so many of its points lie behind him (hour_of_twilight.cpp)
struct ThrallPlace
{
    uint32 entry = 0;
    Position pos;
};
ThrallPlace GetThrallPlace(uint32 stage, uint32 point);

// The furthest place that the dead bosses have opened: the group goes on there after a wipe. false: there is none yet,
// or he fights.
bool CarryForward(Player* player);

// An invisible helper at a place, which shows a spell there
Creature* CallDummy(Creature* summoner, Position const& place, Milliseconds time);

// Everybody who fights on the ways and lives, in the phase of the center; not the bosses and their helpers
std::vector<Creature*> GetTrash(WorldObject const* center, float range);

// It runs at the nearest player if it does not fight yet. false: there is nobody.
bool SetOnNearestPlayer(Creature* creature, float range);

// ---------------------------------------------------------------------------------
// What the bosses have in common
// ---------------------------------------------------------------------------------
// Until the group has come, a boss is hidden in the other phase of the map: nobody can see, hit or pull him there.
// Thrall calls him; if he does not, the boss comes by himself once somebody has stood at his place for a while. Who has
// shown himself once stays, also after a wipe and in a saved instance.
struct HotBossAI : public BossAI
{
    HotBossAI(Creature* creature, uint32 bossId, uint8 deathText);

    void InitializeAI() override;
    void Reset() override;
    void EnterEvadeMode(EvadeReason why) override;
    void JustDied(Unit* killer) override;
    void DoAction(int32 action) override;
    void UpdateAI(uint32 diff) override;

    // Helpers are summoned by the fight and must not run at the group on their own
    void JustSummoned(Creature* summon) override { summons.Summon(summon); }

    // Thrall stands beside the fight and is no enemy
    [[nodiscard]] bool CanAIAttack(Unit const* target) const override
    {
        return !target->IsCreature() || target->GetFaction() != FACTION_THRALL;
    }

protected:
    // The words and pictures of his coming, on the scheduler `show`; it has to end with GetReady()
    virtual void Show() = 0;

    // How near somebody has to be to make him come without Thrall
    [[nodiscard]] virtual float GetShowRange() const { return 30.0f; }

    // From now on he can be fought. He attacks at once if somebody is near.
    void GetReady(float pullRange);

    // How he stands there as long as he cannot be fought
    void SetUntouchable(bool untouchable);

    // false: he has just gone back
    bool StartEncounter(Unit* who);

    // A random player who is not the one the boss hits; the victim only if there is nobody else, and that may be
    // nobody at all
    Unit* SelectNonTank(float range = 0.0f);

    // Casts only if there is somebody
    void CastAt(Unit* target, uint32 spellId, bool triggered = false);

    [[nodiscard]] Creature* GetThrall() const { return instance->GetCreature(DATA_THRALL); }
    void OrderThrall(int32 action) const;

    [[nodiscard]] bool IsReady() const { return _state == State::Ready; }

    // Runs while he does not fight
    TaskScheduler show;

private:
    enum class State : uint8
    {
        Hidden,
        Shows,
        Ready
    };

    void BeginShow();
    void WaitForPlayers();

    uint32 const _encounterId;
    uint8 const _deathText;
    State _state = State::Hidden;
    uint32 _patience = 0;
    uint32 _fightTime = 0;
};

constexpr uint8 NO_TEXT = 0xFF;

// Orbs, waves and the like: they may hurt, but nobody can fight them, and they must not hold anybody in combat. They
// have no enemies, so they can never stand there with a victim that is gone.
struct HotHazardAI : public NullCreatureAI
{
    explicit HotHazardAI(Creature* creature) : NullCreatureAI(creature)
    {
        creature->SetReactState(REACT_PASSIVE);
        creature->SetIsCombatDisallowed(true);
        creature->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
    }

    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }
};

template<class AI, class T>
inline AI* GetHourOfTwilightAI(T* obj)
{
    return GetInstanceAI<AI>(obj, HourOfTwilightScriptName);
}

#define RegisterHourOfTwilightCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetHourOfTwilightAI)
#define RegisterHourOfTwilightGameObjectAI(ai_name) RegisterGameObjectAIWithFactory(ai_name, GetHourOfTwilightAI)
}

#endif // DEF_DC_HOUR_OF_TWILIGHT_H
