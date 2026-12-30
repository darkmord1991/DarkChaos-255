/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// DarkChaos downport of the Cataclysm raid Firelands (map 720, directory Firelands1), a level 130 raid here.
// Ported from the Cataclysm Preservation Project "CataTC" 4.3.4 tree (Kalimdor/Firelands) and from ArgusCore (same
// directory), both GPL v2 or later, and adapted to AzerothCore 3.3.5a idioms. ScriptNames, map / NPC / object / spell
// ids and the DataTypes values are CataTC's, so the cata_world rows (Custom/Custom feature SQLs/worlddb/Firelands)
// bind as-is. 3.3.5 has no alternate power, no anim kits, no phase ids and none of the newer aura types; every file
// header lists its "AC deltas".
//
// CreatureDisplayInfo ids that differ from Cata's here (if a script sets a display): 38446 (Alysrazor) -> 720007,
// 38013 -> 720003, 38144 -> 720004, 38256 -> 720005, 38353 -> 720006, 38591 -> 720008, 26704 -> 720002,
// 19963 -> 720001. AreaTable ids are Cata's.
//
// The path mesh is made with the finished Sulfuron bridge, the whole platform of Ragnaros and the Molten Ground,
// always: creatures and bots find a way over the bridge before it is there. The instance script keeps the
// Druids of the Flame out of reach until Baleroc is dead, so that nothing draws bots over it.
//
// Not here on purpose:
//   * CataTC's DreadflamePositionInfoData (961 positions of Ragnaros' platform): it belongs into the Ragnaros file.
//   * The trash event in front of Alysrazor (Blazing Monstrosity, Egg Pile, Harbinger of Flame): it is part of
//     CataTC's boss_alysrazor.cpp and goes with her. Its ids are below.
//   * The legendary staff questline (Smouldering aura, focus and fragment spells, Circle of Thorns portals).

#ifndef DEF_FIRELANDS_H
#define DEF_FIRELANDS_H

#include "CreatureAIImpl.h"
#include "GameObjectData.h"
#include "Position.h"
#include "ScriptedCreature.h"

class GameObject;
class Map;
class Player;
class Unit;
class WorldObject;

namespace Firelands
{
#define FirelandsScriptName "instance_firelands"
constexpr char const* DataHeader = "FL";

uint32 const EncounterCount = 7;
uint32 const MapFirelands = 720;

enum FLDataTypes
{
    // Encounters
    DATA_BETHTILAC                      = 0,
    DATA_LORD_RHYOLITH                  = 1,
    DATA_SHANNOX                        = 2,
    DATA_ALYSRAZOR                      = 3,
    DATA_BALEROC                        = 4,
    DATA_MAJORDOMO_STAGHELM             = 5,
    DATA_RAGNAROS                       = 6,

    // Creatures, objects and values; GetData / SetData only where noted
    DATA_LORD_RHYOLITH_MOVEMENT_CONTROLLER = 7,
    DATA_LEFT_FOOT                      = 8,
    DATA_RIGHT_FOOT                     = 9,
    DATA_FIRST_RAGNAROS_SPAWN           = 10,   // GetData / SetData: 1 until Ragnaros has spoken his intro
    DATA_SULFURAS_SMASH                 = 11,
    DATA_RANDOM_SPLITTING_BLOW_GUID     = 12,   // GetGuidData: one of the living Splitting Blow stalkers
    DATA_SULFURAS_HAND_OF_RAGNAROS      = 13,
    DATA_RAGNAROS_PLATFORM              = 14,
    DATA_ARCHDRUID_HAMUUL_RUNETOTEM     = 15,
    DATA_DREADFLAME_CONTROLLER          = 16,
    DATA_CENARIUS                       = 17,
    DATA_MAGMA_KNOCKBACK                = 18,   // SetData: the magma stalkers throw everybody back on the platform
    DATA_RIPLIMB                        = 19,
    DATA_RAGEFACE                       = 20,
    DATA_KAR_THE_EVERBURNING            = 21,
    DATA_SULFURON_BRIDGE                = 22,
    DATA_VOLCANO                        = 23,
    DATA_RHYOLITH_HEALTH_SHARED         = 24,   // GetData / SetData, ArgusCore's way to share the health of the feet
    DATA_MAJORDOMO_ALYSRAZOR            = 25,   // GetData / SetData: the Majordomo of the event has released Alysrazor
    DATA_TRASH_KILLED                   = 26,   // GetData / SetData: saved, see ShannoxTrashKills
    DATA_LAVA_BRIDGE                    = 27,
    DATA_MOLTEN_GROUND                  = 28
};

enum FLCreatureIds
{
    // Bosses
    BOSS_BETHTILAC                          = 52498,
    BOSS_LORD_RHYOLITH                      = 52558,
    BOSS_SHANNOX                            = 53691,
    BOSS_ALYSRAZOR                          = 52530,
    BOSS_BALEROC                            = 53494,
    BOSS_MAJORDOMO_STAGHELM                 = 52571,
    BOSS_RAGNAROS                           = 52409,

    // Beth'tilac
    NPC_CINDERWEB_SPIDERLING                = 52447,
    NPC_CINDERWEB_SPINNER                   = 52524,
    NPC_CINDERWEB_DRONE                     = 52581,
    NPC_SPIDERWEB_FILAMENT                  = 53082,
    NPC_ENGORGED_BROODLING                  = 53745,

    // Lord Rhyolith
    NPC_MOVEMENT_CONTROLLER_LORD_RHYOLITH   = 52659,
    NPC_LEFT_FOOT                           = 52577,
    NPC_RIGHT_FOOT                          = 53087,
    NPC_VOLCANO                             = 52582,
    NPC_VOLCANO_HEATED                      = 54071,
    NPC_VOLCANO_CRATER                      = 52866,
    NPC_LORD_RHYOLITH_PHASE_TWO             = 53772,
    NPC_LORD_RHYOLITH_DAMAGED_1             = 54192,
    NPC_LORD_RHYOLITH_DAMAGED_2             = 54199,
    NPC_PILLAR                              = 53122,
    NPC_FRAGMENT_OF_RHYOLITH                = 52620,
    NPC_SPARK_OF_RHYOLITH                   = 53211,
    NPC_UNLEASHED_FLAME                     = 54347,

    // Shannox
    NPC_RIPLIMB                             = 53694,
    NPC_RAGEFACE                            = 53695,
    NPC_SPEAR_OF_SHANNOX                    = 53752,
    NPC_CRYSTAL_PRISON_TRAP                 = 53713,
    NPC_IMMOLATION_TRAP                     = 53724,
    NPC_CRYSTAL_PRISON                      = 53819,

    // Alysrazor and the trash event in front of her
    NPC_BLAZING_MONSTROSITY_LEFT            = 53786,
    NPC_BLAZING_MONSTROSITY_RIGHT           = 53791,
    NPC_EGG_PILE                            = 53795,
    NPC_HARBINGER_OF_FLAME                  = 53793,
    NPC_MOLTEN_EGG_TRASH                    = 53914,
    NPC_SMOULDERING_HATCHLING               = 53794,
    NPC_MAJORDOMO_STAGHELM_EVENT            = 54015,
    NPC_CAPTIVE_DRUID_OF_THE_TALON          = 54019,

    // Baleroc and the trash on his bridge
    NPC_SHARD_OF_TORMENT                    = 53495,
    NPC_MOLTEN_FLAMEFATHER                  = 54143,
    NPC_MAGMAKIN                            = 54144,
    NPC_MAGMA_CONDUIT                       = 54145,
    NPC_FLAME_ARCHON                        = 54161,

    // Majordomo Staghelm
    NPC_SPIRIT_OF_THE_FLAME                 = 52593,
    NPC_BURNING_ORB                         = 53216,
    NPC_DRUID_OF_THE_FLAME                  = 53619,

    // Ragnaros
    NPC_MAGMA_TRAP                          = 53086,
    NPC_SULFURAS_SMASH_1                    = 53266,
    NPC_SULFURAS_SMASH_2                    = 53268,
    NPC_LAVA_WAVE                           = 53363,
    NPC_SPLITTING_BLOW                      = 53393,
    NPC_SON_OF_FLAME                        = 53140,
    NPC_SULFURAS_HAND_OF_RAGNAROS           = 53420,
    NPC_ENGULFING_FLAMES                    = 53485,
    NPC_MOLTEN_SEED                         = 53186,
    NPC_LIVING_METEOR                       = 53500,
    NPC_MOLTEN_ELEMENTAL                    = 53189,
    NPC_LAVA_SCION                          = 53231,
    NPC_BLAZING_HEAT                        = 53473,
    NPC_ARCHDRUID_HAMUUL_RUNETOTEM          = 53876,
    NPC_MALFURION_STORMRAGE                 = 53875,
    NPC_CENARIUS                            = 53872,
    NPC_ENTRAPPING_ROOTS                    = 54074,
    NPC_DREADFLAME                          = 54127,
    NPC_DREADFLAME_SPAWN                    = 54203,
    NPC_CLOUDBURST                          = 54147,
    NPC_BREADTH_OF_FROST                    = 53953,
    NPC_MAGMA                               = 53729,
    NPC_HEART_OF_RAGNAROS                   = 54293,

    // Trash
    NPC_MOLTEN_LORD                         = 53115,
    NPC_LAVA_DWELLER                        = 53129,
    NPC_ANCIENT_LAVA_DWELLER                = 53130,
    NPC_ANCIENT_CORE_HOUND                  = 53134,
    NPC_LAVA_WIELDER                        = 53575,
    NPC_KAR_THE_EVERBURNING                 = 53616
};

enum FLGameobjectIds
{
    GO_BETH_TILAC_DOOR                      = 208877,
    GO_LORD_RHYOLITH_BRIDGE                 = 209255,
    GO_LAVA_BRIDGE                          = 209254,   // breakable building
    GO_VOLCANO                              = 209253,   // breakable building
    GO_MOLTEN_GROUND                        = 209252,   // breakable building, Alysrazor's arena
    GO_MOLTEN_METEOR                        = 208966,   // Alysrazor, heroic
    GO_BALEROC_FIREWALL                     = 209066,
    GO_RAID_BRIDGE_FORMING                  = 209277,
    GO_SULFURON_BRIDGE                      = 209251,   // breakable building
    GO_MAJORDOMO_FIREWALL                   = 208906,
    GO_SULFURON_FIREWALL                    = 208873,   // two walls between Majordomo and Ragnaros
    GO_RAGNAROS_DOOR                        = 209073,
    GO_RAGNAROS_PLATFORM                    = 208835,   // breakable building
    GO_CACHE_OF_THE_FIRELORD_10             = 208967,
    GO_CACHE_OF_THE_FIRELORD_25             = 209261
};

enum FLSpawnGroups
{
    SPAWN_GROUP_ID_RAGNAROS                 = 458,
    SPAWN_GROUP_ID_RAGNAROS_STALKERS        = 459
};

// Actions across files. Actions of one encounter alone live in its own file and start at 100.
enum FLSharedActions
{
    ACTION_BALEROC_DIED                     = 2,    // Majordomo Staghelm: his speech on the balcony
    ACTION_DRUID_OF_THE_FLAME_DIED          = 3     // Majordomo Staghelm: once per dead Druid of the Flame
};

enum FLSharedSpells
{
    SPELL_BERSERK                           = 26662,
    SPELL_MAGMA_KNOCKBACK                   = 108773,
    // Ragnaros' chest for 10 players (208967); SpellDifficulty makes 101096 (209261, 25 players) of it by itself
    SPELL_SUMMON_CACHE_OF_THE_FIRELORD      = 101095
};

enum FLAreaIds
{
    AREA_BETHTILACS_LAIR                    = 5764,
    AREA_FLAMEBREACH                        = 5765,
    AREA_SHATTERSTONE                       = 5766,
    AREA_RIDGE_OF_ANCIENT_FLAME             = 5791,
    AREA_PATH_OF_CORRUPTION                 = 5821
};

// AreaTrigger.dbc: our rows, Cata's own ids behind them
enum FLAreaTriggers
{
    AT_WAY_OUT                              = 7010,     // 6866
    AT_RAGNAROS                             = 7011,     // 6845, in front of his platform: he comes (instance script)
    AT_WAY_TO_RHYOLITH_1                    = 7012,     // 6861
    AT_WAY_TO_RHYOLITH_2                    = 7013,     // 6862
    AT_WAY_TO_RHYOLITH_3                    = 7014,     // 6863
    AT_FIRELANDS_6929                       = 7015,
    AT_FIRELANDS_7256                       = 7016
};

// How long a boss stays away after a wipe.
Seconds constexpr BossRespawnAfterWipe = 30s;

// Shannox and his dogs are not in the creature table: they come to look for the raid after this many dead enemies.
uint32 const ShannoxTrashKills = 60;

// Where Majordomo Staghelm fights, and waits once his druids are dead.
Position const MajordomoFightPosition = { 523.4965f, -61.987846f, 83.94701f, 3.1415927f };

// Beth'tilac: everything above this height is her web (111), everything below the floor of the lair (74).
float const BethtilacWebHeight = 100.0f;
Position const BethtilacWebMiddle = { 58.05f, 379.35f, 111.0f, 3.91f };
float const BethtilacWebRadius = 80.0f;

// Defined in instance_firelands.cpp.
// For the breakable buildings of this map (bridge 209251, platform 208835, Molten Ground 209252): the core takes the
// collision off a destroyed building, and people would fall through the ones they are to walk on.
void SetBuildingState(GameObject* building, GameObjectDestructibleState state);
bool IsBot(Player const* player);
bool IsRaidOfBots(Map* map);                    // true if no player on the map sits at a keyboard, alive or dead
bool IsOnBethtilacsWeb(Unit const* unit);       // a player who has just been sent up counts as well

// The core swaps the ids of a SpellDifficulty group when it casts, so auras have to be looked up by the swapped id.
uint32 GetDifficultySpell(uint32 spellId, WorldObject const* caster);
bool HasDifficultyAura(Unit const* unit, uint32 spellId);
uint32 GetDifficultyAuraCount(Unit const* unit, uint32 spellId);
void RemoveDifficultyAura(Unit* unit, uint32 spellId);

// What all bosses of this raid have in common: who may be pulled, the boss frame, and a wipe that takes the boss away
// for BossRespawnAfterWipe (a summoned boss comes back at his home position, so set that before the pull).
struct FirelandsBossAI : public BossAI
{
    FirelandsBossAI(Creature* creature, uint32 bossId) : BossAI(creature, bossId), _encounterId(bossId) { }

    void EnterEvadeMode(EvadeReason why) override;
    void JustDied(Unit* killer) override;

protected:
    // false: the bosses before this one still live, and he has just gone back
    bool StartEncounter(Unit* who);

private:
    uint32 _encounterId;
};

template <class AI, class T>
inline AI* GetFirelandsAI(T* obj)
{
    return GetInstanceAI<AI>(obj, FirelandsScriptName);
}

#define RegisterFirelandsCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetFirelandsAI)
}

#endif
