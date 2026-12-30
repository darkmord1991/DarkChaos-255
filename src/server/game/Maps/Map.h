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

#ifndef ACORE_MAP_H
#define ACORE_MAP_H

#include "Cell.h"
#include "DataMap.h"
#include "DBCStructure.h"
#include "Define.h"
#include "DynamicTree.h"
#include "EventProcessor.h"
#include "GameObjectModel.h"
#include "GridDefines.h"
#include "GridRefMgr.h"
#include "GridTerrainData.h"
#include "MapCollisionData.h"
#include "MapGridManager.h"
#include "MapGuidGenerator.h"
#include "MapLayer.h"
#include "MapLayerPolicy.h"
#include "MapRefMgr.h"
#include "MapThread.h"
#include "ObjectDefines.h"
#include "ObjectGuid.h"
#include "ObjectUpdatePass.h"
#include "PathGenerator.h"
#include "Position.h"
#include "SharedDefines.h"
#include "SpawnData.h"
#include "Timer.h"
#include <array>
#include <atomic>
#include <bitset>
#include <boost/version.hpp>
#if BOOST_VERSION >= 108100
#include <boost/unordered/unordered_flat_map.hpp>
#endif
#include <list>
#include <memory>
#include <set>
#include <shared_mutex>
#include <unordered_map>

class Unit;
class WorldPacket;
class InstanceScript;
class Group;
class InstanceSave;
class Object;
class Weather;
class WorldObject;
class TempSummon;
class Player;
class CreatureGroup;
struct ScriptInfo;
struct ScriptAction;
struct Position;
class Battleground;
class MapInstanced;
class InstanceMap;
class BattlegroundMap;
class Transport;
class StaticTransport;
class MotionTransport;
class PathGenerator;
class WorldSession;
class SpawnedPoolData;
class Vehicle;

enum WeatherState : uint32;

namespace VMAP
{
    enum class ModelIgnoreFlags : uint32;
}

namespace Acore
{
    struct ObjectUpdater;
    struct LargeObjectUpdater;
}

struct ScriptAction
{
    ObjectGuid sourceGUID;
    ObjectGuid targetGUID;
    ObjectGuid ownerGUID;                                   // owner of source if source is item
    ScriptInfo const* script;                               // pointer to static script data
};

#define DEFAULT_HEIGHT_SEARCH     50.0f                     // default search distance to find height at nearby locations
#define MIN_UNLOAD_DELAY      1                             // immediate unload
#define UPDATABLE_OBJECT_LIST_RECHECK_TIMER 30 * IN_MILLISECONDS // Time to recheck update object list

struct PositionFullTerrainStatus
{
    PositionFullTerrainStatus()  = default;
    uint32 areaId{0};
    float floorZ{INVALID_HEIGHT};
    bool outdoors{false};
    LiquidData liquidInfo;
};

enum LineOfSightChecks
{
    LINEOFSIGHT_CHECK_VMAP          = 0x1, // check static floor layout data
    LINEOFSIGHT_CHECK_GOBJECT_WMO   = 0x2, // check dynamic game object data (wmo models)
    LINEOFSIGHT_CHECK_GOBJECT_M2    = 0x4, // check dynamic game object data (m2 models)

    LINEOFSIGHT_CHECK_GOBJECT_ALL   = LINEOFSIGHT_CHECK_GOBJECT_WMO | LINEOFSIGHT_CHECK_GOBJECT_M2,

    LINEOFSIGHT_ALL_CHECKS          = LINEOFSIGHT_CHECK_VMAP | LINEOFSIGHT_CHECK_GOBJECT_ALL
};

// GCC have alternative #pragma pack(N) syntax and old gcc version not support pack(push, N), also any gcc version not support it at some platform
#if defined(__GNUC__)
#pragma pack(1)
#else
#pragma pack(push, 1)
#endif

struct InstanceTemplate
{
    uint32 Parent;
    uint32 ScriptId;
    bool AllowMount;
};

enum LevelRequirementVsMode
{
    LEVELREQUIREMENT_HEROIC = 70
};

struct ZoneDynamicInfo
{
    ZoneDynamicInfo();

    uint32 MusicId;
    std::unique_ptr<Weather> DefaultWeather;
    WeatherState WeatherId;
    float WeatherGrade;
    uint32 OverrideLightId;
    uint32 LightFadeInTime;
};

#if defined(__GNUC__)
#pragma pack()
#else
#pragma pack(pop)
#endif

typedef std::map<uint32/*leaderDBGUID*/, CreatureGroup*>        CreatureGroupHolderType;
typedef std::unordered_map<uint32 /*zoneId*/, ZoneDynamicInfo> ZoneDynamicInfoMap;
typedef std::unordered_set<Transport*> TransportsContainer;
typedef std::unordered_set<WorldObject*> ZoneWideVisibleWorldObjectsSet;
typedef std::unordered_map<uint32 /*ZoneId*/, ZoneWideVisibleWorldObjectsSet> ZoneWideVisibleWorldObjectsMap;

namespace DarkChaos
{
    class MapTickStats;
}

enum EncounterCreditType : uint8
{
    ENCOUNTER_CREDIT_KILL_CREATURE  = 0,
    ENCOUNTER_CREDIT_CAST_SPELL     = 1,
};

class Map : public GridRefMgr<MapGridType>
{
    friend class MapReference;
    friend class GridObjectLoader;
    friend class Object;
    friend struct Cell;
public:
    Map(uint32 id, uint32 InstanceId, uint8 SpawnMode, Map* _parent = nullptr);
    ~Map() override;

    [[nodiscard]] MapEntry const* GetEntry() const { return i_mapEntry; }

    // currently unused for normal maps
    bool CanUnload(uint32 diff)
    {
        if (!m_unloadTimer || Events.HasEvents())
            return false;

        if (m_unloadTimer <= diff)
            return true;

        m_unloadTimer -= diff;
        return false;
    }

    virtual bool AddPlayerToMap(Player*);
    virtual void RemovePlayerFromMap(Player*, bool);
    virtual void AfterPlayerUnlinkFromMap();
    template<class T> bool AddToMap(T*, bool checkTransport = false);
    template<class T> void RemoveFromMap(T*, bool);

    void MarkNearbyCellsOf(WorldObject* obj);

    virtual void Update(const uint32, const uint32, bool thread = true);
    // False only when Update() with a zero t_diff would do nothing. DarkChaos: a map that spreads its object updates
    // moves the clock of its objects on every tick.
    [[nodiscard]] virtual bool HasPartialUpdateWork() const
    {
        return _spreadObjectUpdates || HavePlayers() || Events.HasEvents() || !i_objectsForDelayedVisibility.empty();
    }

    [[nodiscard]] float GetVisibilityRange() const { return m_VisibleDistance; }
    void SetVisibilityRange(float range) { m_VisibleDistance = range; }
    void OnCreateMap();
    //function for setting up visibility distance for maps on per-type/per-Id basis
    virtual void InitVisibilityDistance();

    void PlayerRelocation(Player*, float x, float y, float z, float o);
    void CreatureRelocation(Creature* creature, float x, float y, float z, float o);
    void GameObjectRelocation(GameObject* go, float x, float y, float z, float o);
    void DynamicObjectRelocation(DynamicObject* go, float x, float y, float z, float o);

    template<class T, class CONTAINER> void Visit(Cell const& cell, TypeContainerVisitor<T, CONTAINER>& visitor);

    bool IsGridLoaded(GridCoord const& gridCoord) const;
    bool IsGridLoaded(float x, float y) const
    {
        return IsGridLoaded(Acore::ComputeGridCoord(x, y));
    }
    bool IsGridCreated(GridCoord const& gridCoord) const;
    bool IsGridCreated(float x, float y) const
    {
        return IsGridCreated(Acore::ComputeGridCoord(x, y));
    }

    void LoadGrid(float x, float y);
    void LoadAllGrids();
    void LoadGridsInRange(Position const& center, float radius);

    // DarkChaos: for the layers of a continent (MapLayerMgr), all in MapLayer.cpp
    [[nodiscard]] bool IsLayer() const { return DarkChaos::MapLayer::IsLayerId(GetInstanceId()); }
    [[nodiscard]] uint32 GetLayer() const { return DarkChaos::MapLayer::ToLayer(GetInstanceId()); }
    // Loads the terrain of the whole map, without creatures and objects.
    void CreateAllGrids();
    [[nodiscard]] bool AreGridsLoadedAround(Position const& center) const;
    // The map loads them in its next updates, a few per tick.
    void RequestGridsAround(Position const& center);
    // The share of its guid range that the busiest kind of guid has used since the range began anew, 0 to 1
    [[nodiscard]] float GetGuidRangeUse() const;
    [[nodiscard]] DarkChaos::MapLayer::Population GetPopulation() const;
    // What the map updates have cost since the start of the map, counted by MapUpdater
    void AddUpdateTime(Microseconds time) { _updateTime += time; }
    [[nodiscard]] Microseconds GetUpdateTime() const { return _updateTime; }
    [[nodiscard]] uint32 GetTickCount() const { return _tickCount; }
    bool UnloadGrid(MapGridType& grid);
    virtual void UnloadAll();

    std::shared_ptr<GridTerrainData> GetGridTerrainDataSharedPtr(GridCoord const& gridCoord);
    GridTerrainData* GetGridTerrainData(GridCoord const& gridCoord);
    GridTerrainData* GetGridTerrainData(float x, float y);

    [[nodiscard]] uint32 GetId() const { return i_mapEntry->MapID; }

    [[nodiscard]] Map const* GetParent() const { return m_parentMap; }

    // pussywizard:
    std::unordered_set<Unit*> i_objectsForDelayedVisibility;
    void HandleDelayedVisibility();

    // some calls like isInWater should not use vmaps due to processor power
    // can return INVALID_HEIGHT if under z+2 z coord not found height
    [[nodiscard]] float GetHeight(float x, float y, float z, bool checkVMap = true, float maxSearchDist = DEFAULT_HEIGHT_SEARCH) const;
    [[nodiscard]] float GetHeight(Position const& pos, bool checkVMap = true, float maxSearchDist = DEFAULT_HEIGHT_SEARCH) const { return GetHeight(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), checkVMap, maxSearchDist); }
    [[nodiscard]] float GetGridHeight(float x, float y) const;
    [[nodiscard]] float GetMinHeight(float x, float y) const;
    Transport* GetTransportForPos(uint32 phase, float x, float y, float z, WorldObject* worldobject = nullptr);

    void GetFullTerrainStatusForPosition(uint32 phaseMask, float x, float y, float z, float collisionHeight, PositionFullTerrainStatus& data, Optional<uint8> reqLiquidType = {});
    LiquidData const GetLiquidData(uint32 phaseMask, float x, float y, float z, float collisionHeight, Optional<uint8> ReqLiquidType);

    [[nodiscard]] bool GetAreaInfo(uint32 phaseMask, float x, float y, float z, uint32& mogpflags, int32& adtId, int32& rootId, int32& groupId) const;
    [[nodiscard]] uint32 GetAreaId(uint32 phaseMask, float x, float y, float z) const;
    [[nodiscard]] uint32 GetZoneId(uint32 phaseMask, float x, float y, float z) const;
    void GetZoneAndAreaId(uint32 phaseMask, uint32& zoneid, uint32& areaid, float x, float y, float z) const;

    [[nodiscard]] float GetWaterLevel(float x, float y) const;
    [[nodiscard]] bool IsInWater(uint32 phaseMask, float x, float y, float z, float collisionHeight) const;
    [[nodiscard]] bool IsUnderWater(uint32 phaseMask, float x, float y, float z, float collisionHeight) const;
    [[nodiscard]] bool HasEnoughWater(WorldObject const* searcher, float x, float y, float z) const;
    [[nodiscard]] bool HasEnoughWater(WorldObject const* searcher, LiquidData const& liquidData) const;

    void MoveAllCreaturesInMoveList();
    void MoveAllGameObjectsInMoveList();
    void MoveAllDynamicObjectsInMoveList();
    void RemoveAllObjectsInRemoveList();
    virtual void RemoveAllPlayers();

    [[nodiscard]] uint32 GetInstanceId() const { return i_InstanceId; }
    [[nodiscard]] uint8 GetSpawnMode() const { return (i_spawnMode); }

    enum EnterState
    {
        CAN_ENTER = 0,
        CANNOT_ENTER_ALREADY_IN_MAP = 1, // Player is already in the map
        CANNOT_ENTER_NO_ENTRY, // No map entry was found for the target map ID
        CANNOT_ENTER_UNINSTANCED_DUNGEON, // No instance template was found for dungeon map
        CANNOT_ENTER_DIFFICULTY_UNAVAILABLE, // Requested instance difficulty is not available for target map
        CANNOT_ENTER_NOT_IN_RAID, // Target instance is a raid instance and the player is not in a raid group
        CANNOT_ENTER_CORPSE_IN_DIFFERENT_INSTANCE, // Player is dead and their corpse is not in target instance
        CANNOT_ENTER_INSTANCE_BIND_MISMATCH, // Player's permanent instance save is not compatible with their group's current instance bind
        CANNOT_ENTER_TOO_MANY_INSTANCES, // Player has entered too many instances recently
        CANNOT_ENTER_MAX_PLAYERS, // Target map already has the maximum number of players allowed
        CANNOT_ENTER_ZONE_IN_COMBAT, // A boss encounter is currently in progress on the target map
        CANNOT_ENTER_UNSPECIFIED_REASON
    };

    virtual EnterState CannotEnter(Player* /*player*/, bool /*loginCheck = false*/) { return CAN_ENTER; }

    [[nodiscard]] char const* GetMapName() const;

    // have meaning only for instanced map (that have set real difficulty)
    [[nodiscard]] Difficulty GetDifficulty() const { return Difficulty(GetSpawnMode()); }
    [[nodiscard]] bool IsRegularDifficulty() const { return GetDifficulty() == REGULAR_DIFFICULTY; }
    [[nodiscard]] MapDifficulty const* GetMapDifficulty() const;

    [[nodiscard]] bool Instanceable() const { return i_mapEntry && i_mapEntry->Instanceable(); }
    [[nodiscard]] bool IsDungeon() const { return i_mapEntry && i_mapEntry->IsDungeon(); }
    [[nodiscard]] bool IsNonRaidDungeon() const { return i_mapEntry && i_mapEntry->IsNonRaidDungeon(); }
    [[nodiscard]] bool IsRaid() const { return i_mapEntry && i_mapEntry->IsRaid(); }
    [[nodiscard]] bool IsRaidOrHeroicDungeon() const { return IsRaid() || i_spawnMode > DUNGEON_DIFFICULTY_NORMAL; }
    // A raid of one size whose modes 0/1/2 are Normal/Heroic/Mythic like a 5-man's (DC's 20-player Timbermaw Hold
    // 819 and Emerald Sanctum 824), not stock WotLK's 10/25-man pairs: MapDifficulty gives mode 1 mode 0's size.
    [[nodiscard]] bool IsSingleSizeRaid() const { return i_singleSizeRaid; }
    [[nodiscard]] bool IsHeroic() const
    {
        return IsRaid() && !IsSingleSizeRaid() ? i_spawnMode >= RAID_DIFFICULTY_10MAN_HEROIC
            : i_spawnMode >= DUNGEON_DIFFICULTY_HEROIC;
    }
    // DC's Mythic: spawn mode 2 (DUNGEON_DIFFICULTY_EPIC) on a 5-man or a single-size raid. No stock data targets
    // it there, and on a 10/25-man raid mode 2 is 10-man heroic instead, so test this rather than the raw mode.
    [[nodiscard]] bool IsMythic() const
    {
        return (IsNonRaidDungeon() || IsSingleSizeRaid()) && i_spawnMode == DUNGEON_DIFFICULTY_EPIC;
    }
    // The difficulty stock per-difficulty data is read at (SmartAI event flags, conditions, SpellDifficulty,
    // encounter lists, ScriptedAI): Mythic borrows heroic's, every other map reads its own.
    [[nodiscard]] Difficulty GetDataDifficulty() const
    {
        return IsMythic() ? DUNGEON_DIFFICULTY_HEROIC : GetDifficulty();
    }
    // since 25man difficulties are 1 and 3, we can check them like that
    [[nodiscard]] bool Is25ManRaid() const
    {
        return IsRaid() && !IsSingleSizeRaid() && i_spawnMode & RAID_DIFFICULTY_MASK_25MAN;
    }
    [[nodiscard]] bool IsBattleground() const { return i_mapEntry && i_mapEntry->IsBattleground(); }
    [[nodiscard]] bool IsBattleArena() const { return i_mapEntry && i_mapEntry->IsBattleArena(); }
    [[nodiscard]] bool IsBattlegroundOrArena() const { return i_mapEntry && i_mapEntry->IsBattlegroundOrArena(); }
    [[nodiscard]] bool IsWorldMap() const { return i_mapEntry && i_mapEntry->IsWorldMap(); }

    bool GetEntrancePos(int32& mapid, float& x, float& y)
    {
        if (!i_mapEntry)
            return false;
        return i_mapEntry->GetEntrancePos(mapid, x, y);
    }

    void AddObjectToRemoveList(WorldObject* obj);
    virtual void DelayedUpdate(const uint32 diff);

    void resetMarkedCells()
    {
        if (marked_cells)
            marked_cells->reset();
    }
    bool isCellMarked(uint32 pCellId) const { return marked_cells && marked_cells->test(pCellId); }
    void markCell(uint32 pCellId)
    {
        if (!marked_cells)
            marked_cells = std::make_unique<MarkedCellsBitset>();

        marked_cells->set(pCellId);
    }

    [[nodiscard]] bool HavePlayers() const { return !m_mapRefMgr.IsEmpty(); }
    // DarkChaos: players with a client (not bots) in the world on this map.
    [[nodiscard]] bool HasRealPlayers() const { return GetRealPlayerCount() != 0; }
    [[nodiscard]] uint32 GetRealPlayerCount() const { return _realPlayerCount.load(std::memory_order_relaxed); }
    // When aliveOnly is true, counts only players that are alive and not in Spirit of Redemption form.
    [[nodiscard]] uint32 GetPlayersCountExceptGMs(bool aliveOnly = false) const;

    void SendToPlayers(WorldPacket const* data) const;

    void StartPlayersRedirectKickTimer();
    void StopPlayersRedirectKickTimer();
    bool IsPlayerRedirectKickTimerActive() { return !_redirectKickTimer.Passed(); }

    typedef MapRefMgr PlayerList;
    [[nodiscard]] PlayerList const& GetPlayers() const { return m_mapRefMgr; }

    //per-map script storage
    void ScriptsStart(std::map<uint32, std::multimap<uint32, ScriptInfo> > const& scripts, uint32 id, Object* source, Object* target);
    void ScriptCommandStart(ScriptInfo const& script, uint32 delay, Object* source, Object* target);

    // Runs everything scripted for an event of a gameobject, a spell effect or a taxi path node.
    // target is what the event happened to, invoker is what caused it. One of them can be nullptr, asserts if both are.
    void TriggerEvent(uint32 eventId, WorldObject* invoker, WorldObject* target);

    CreatureGroupHolderType CreatureGroupHolder;

    void UpdateIteratorBack(Player* player);

    // boardOn/boardSeat seat the summon before it enters the map, so its create block carries the seat.
    TempSummon* SummonCreature(uint32 entry, Position const& pos, SummonPropertiesEntry const* properties = nullptr, uint32 duration = 0, WorldObject* summoner = nullptr, uint32 spellId = 0, uint32 vehId = 0, bool visibleBySummonerOnly = false, Vehicle* boardOn = nullptr, int8 boardSeat = -1);
    GameObject* SummonGameObject(uint32 entry, float x, float y, float z, float ang, float rotation0, float rotation1, float rotation2, float rotation3, uint32 respawnTime, bool checkTransport = true);
    GameObject* SummonGameObject(uint32 entry, Position const& pos, float rotation0 = 0.0f, float rotation1 = 0.0f, float rotation2 = 0.0f, float rotation3 = 0.0f, uint32 respawnTime = 100, bool checkTransport = true);
    void SummonCreatureGroup(uint8 group, std::list<TempSummon*>* list = nullptr);
    void SummonGameObjectGroup(uint8 group, std::list<GameObject*>* list = nullptr);

    Corpse* GetCorpse(ObjectGuid const& guid);
    Creature* GetCreature(ObjectGuid const& guid);
    GameObject* GetGameObject(ObjectGuid const& guid);
    Transport* GetTransport(ObjectGuid const& guid);
    DynamicObject* GetDynamicObject(ObjectGuid const& guid);
    Pet* GetPet(ObjectGuid const& guid);
    [[nodiscard]] Player* GetPlayer(ObjectGuid const& guid) const;

    MapStoredObjectTypesContainer& GetObjectsStore() { return _objectsStore; }

    typedef std::unordered_multimap<ObjectGuid::LowType, Creature*> CreatureBySpawnIdContainer;
    CreatureBySpawnIdContainer& GetCreatureBySpawnIdStore() { return _creatureBySpawnIdStore; }
    CreatureBySpawnIdContainer const& GetCreatureBySpawnIdStore() const { return _creatureBySpawnIdStore; }

    typedef std::unordered_multimap<ObjectGuid::LowType, GameObject*> GameObjectBySpawnIdContainer;
    GameObjectBySpawnIdContainer& GetGameObjectBySpawnIdStore() { return _gameobjectBySpawnIdStore; }
    GameObjectBySpawnIdContainer const& GetGameObjectBySpawnIdStore() const { return _gameobjectBySpawnIdStore; };

    [[nodiscard]] std::unordered_set<Corpse*> const* GetCorpsesInGrid(uint32 gridId) const
    {
        auto itr = _corpsesByGrid.find(gridId);
        if (itr != _corpsesByGrid.end())
            return &itr->second;

        return nullptr;
    }

    [[nodiscard]] Corpse* GetCorpseByPlayer(ObjectGuid const& ownerGuid) const
    {
        auto itr = _corpsesByPlayer.find(ownerGuid);
        if (itr != _corpsesByPlayer.end())
            return itr->second;

        return nullptr;
    }

    SpawnedPoolData& GetPoolData() { return *_poolData; }
    [[nodiscard]] SpawnedPoolData const& GetPoolData() const { return *_poolData; }

    // DarkChaos: called by the world thread before the maps run, see TakePlayerUpdateDiff
    static void CollectRealPlayers();
    // DarkChaos: per-map tick summary (DC.Perf.MapSummary.*); null while it is off.
    [[nodiscard]] DarkChaos::MapTickStats* GetDCTickStats() const { return _dcTickStats.get(); }

    MapInstanced* ToMapInstanced() { if (Instanceable())  return reinterpret_cast<MapInstanced*>(this); else return nullptr;  }
    [[nodiscard]] MapInstanced const* ToMapInstanced() const { if (Instanceable())  return (MapInstanced const*)((MapInstanced*)this); else return nullptr;  }

    InstanceMap* ToInstanceMap() { if (IsDungeon())  return reinterpret_cast<InstanceMap*>(this); else return nullptr;  }
    [[nodiscard]] InstanceMap const* ToInstanceMap() const { if (IsDungeon())  return (InstanceMap const*)((InstanceMap*)this); else return nullptr;  }

    BattlegroundMap* ToBattlegroundMap() { if (IsBattlegroundOrArena()) return reinterpret_cast<BattlegroundMap*>(this); else return nullptr;  }
    [[nodiscard]] BattlegroundMap const* ToBattlegroundMap() const { if (IsBattlegroundOrArena()) return reinterpret_cast<BattlegroundMap const*>(this); return nullptr; }

    float GetWaterOrGroundLevel(uint32 phasemask, float x, float y, float z, float* ground = nullptr, bool swim = false, float collisionHeight = DEFAULT_COLLISION_HEIGHT) const;
    [[nodiscard]] float GetHeight(uint32 phasemask, float x, float y, float z, bool vmap = true, float maxSearchDist = DEFAULT_HEIGHT_SEARCH) const;
    [[nodiscard]] bool isInLineOfSight(float x1, float y1, float z1, float x2, float y2, float z2, uint32 phasemask, LineOfSightChecks checks, VMAP::ModelIgnoreFlags ignoreFlags) const;
    bool CanReachPositionAndGetValidCoords(WorldObject const* source, PathGenerator *path, float &destX, float &destY, float &destZ, bool failOnCollision = true, bool failOnSlopes = true) const;
    bool CanReachPositionAndGetValidCoords(WorldObject const* source, float &destX, float &destY, float &destZ, bool failOnCollision = true, bool failOnSlopes = true) const;
    bool CanReachPositionAndGetValidCoords(WorldObject const* source, float startX, float startY, float startZ, float &destX, float &destY, float &destZ, bool failOnCollision = true, bool failOnSlopes = true) const;
    bool CheckCollisionAndGetValidCoords(WorldObject const* source, float startX, float startY, float startZ, float &destX, float &destY, float &destZ, bool failOnCollision = true) const;
    void Balance() { _mapCollisionData.GetDynamicTree().balance(); }
    void RemoveGameObjectModel(GameObjectModel const& model) { _mapCollisionData.GetDynamicTree().remove(model); }
    void InsertGameObjectModel(GameObjectModel const& model) { _mapCollisionData.GetDynamicTree().insert(model); }
    [[nodiscard]] bool ContainsGameObjectModel(GameObjectModel const& model) const { return _mapCollisionData.GetDynamicTree().contains(model);}
    [[nodiscard]] DynamicMapTree const& GetDynamicMapTree() const { return _mapCollisionData.GetDynamicTree(); }
    [[nodiscard]] float GetGameObjectFloor(uint32 phasemask, float x, float y, float z, float maxSearchDist = DEFAULT_HEIGHT_SEARCH) const
    {
        // DarkChaos: another map answers without its objects, because its thread may change them now
        if (!DarkChaos::MapThread::MayReadObjects(this))
            return -G3D::finf();

        return _mapCollisionData.GetDynamicTree().getHeight(x, y, z, maxSearchDist, phasemask);
    }
    /*
        RESPAWN TIMES
    */
    [[nodiscard]] time_t GetLinkedRespawnTime(ObjectGuid guid) const;
    [[nodiscard]] time_t GetCreatureRespawnTime(ObjectGuid::LowType dbGuid) const
    {
        std::unordered_map<ObjectGuid::LowType /*dbGUID*/, time_t>::const_iterator itr = _creatureRespawnTimes.find(dbGuid);
        if (itr != _creatureRespawnTimes.end())
            return itr->second;

        return time_t(0);
    }

    [[nodiscard]] time_t GetGORespawnTime(ObjectGuid::LowType dbGuid) const
    {
        std::unordered_map<ObjectGuid::LowType /*dbGUID*/, time_t>::const_iterator itr = _goRespawnTimes.find(dbGuid);
        if (itr != _goRespawnTimes.end())
            return itr->second;

        return time_t(0);
    }

    void SaveCreatureRespawnTime(ObjectGuid::LowType dbGuid, time_t& respawnTime);
    void RemoveCreatureRespawnTime(ObjectGuid::LowType dbGuid);
    // Queues the spawn for the next respawn pass and lets it through the DONE-boss hold, as force bypasses CanRespawn in compat mode
    void ForceCreatureRespawn(ObjectGuid::LowType dbGuid);
    void SaveGORespawnTime(ObjectGuid::LowType dbGuid, time_t& respawnTime);
    void RemoveGORespawnTime(ObjectGuid::LowType dbGuid);
    [[nodiscard]] std::unordered_map<ObjectGuid::LowType, time_t> const& GetCreatureRespawnTimes() const { return _creatureRespawnTimes; }
    [[nodiscard]] std::unordered_map<ObjectGuid::LowType, time_t> const& GetGORespawnTimes() const { return _goRespawnTimes; }
    void LoadRespawnTimes();
    void DeleteRespawnTimes();
    [[nodiscard]] time_t GetInstanceResetPeriod() const { return _instanceResetPeriod; }

    void UpdatePlayerZoneStats(uint32 oldZone, uint32 newZone);
    [[nodiscard]] uint32 ApplyDynamicModeRespawnScaling(WorldObject const* obj, uint32 respawnDelay) const;

    bool SpawnGroupSpawn(uint32 groupId, bool ignoreRespawn = false, bool force = false);
    bool SpawnGroupDespawn(uint32 groupId, bool deleteRespawnTimes = false);
    [[nodiscard]] bool IsSpawnGroupActive(uint32 groupId) const;
    // False if the spawn's group is inactive here or this map's pool state has not rolled it as spawned
    [[nodiscard]] bool ShouldSpawnOnGridLoad(SpawnData const* data, ObjectGuid::LowType spawnId) const;
    [[nodiscard]] uint32 ChooseSpawnEntry(SpawnData const* data, ObjectGuid::LowType spawnId);
    void RerollSpawnEntry(SpawnData const* data, ObjectGuid::LowType spawnId);
    void ForgetSpawnEntry(SpawnObjectType type, ObjectGuid::LowType spawnId);
    void ForgetSpawnEntries();
    void ProcessRespawns();
    void ProcessCreatureRespawn(ObjectGuid::LowType spawnId);
    void ProcessGameObjectRespawn(ObjectGuid::LowType spawnId);

    [[nodiscard]] time_t GetRespawnTime(SpawnObjectType type, ObjectGuid::LowType spawnId) const
    {
        switch (type)
        {
            case SPAWN_TYPE_CREATURE:
                return GetCreatureRespawnTime(spawnId);
            case SPAWN_TYPE_GAMEOBJECT:
                return GetGORespawnTime(spawnId);
            default:
                return time_t(0);
        }
    }
    void RemoveRespawnTime(SpawnObjectType type, ObjectGuid::LowType spawnId)
    {
        switch (type)
        {
            case SPAWN_TYPE_CREATURE:
                RemoveCreatureRespawnTime(spawnId);
                break;
            case SPAWN_TYPE_GAMEOBJECT:
                RemoveGORespawnTime(spawnId);
                break;
            default:
                break;
        }
    }

    EventProcessor Events;

    void ScheduleCreatureRespawn(ObjectGuid /*creatureGuid*/, Milliseconds /*respawnTimer*/, Position pos = Position());

    void LoadCorpseData();
    void DeleteCorpseData();
    void AddCorpse(Corpse* corpse);
    void RemoveCorpse(Corpse* corpse);
    Corpse* ConvertCorpseToBones(ObjectGuid const& ownerGuid, bool insignia = false, bool leaveBones = true);
    void RemoveOldCorpses();

    static void DeleteRespawnTimesInDB(uint16 mapId, uint32 instanceId);

    bool SendZoneMessage(uint32 zone, WorldPacket const* packet, WorldSession const* self = nullptr, TeamId teamId = TEAM_NEUTRAL) const;
    void SendZoneText(uint32 zoneId, char const* text, WorldSession const* self = nullptr, TeamId teamId = TEAM_NEUTRAL) const;

    void SendInitTransports(Player* player);
    void SendRemoveTransports(Player* player);
    void SendZoneDynamicInfo(uint32 zoneId, Player* player) const;
    void SendZoneWeather(uint32 zoneId, Player* player) const;
    void SendZoneWeather(ZoneDynamicInfo const& zoneDynamicInfo, Player* player) const;
    void SendInitSelf(Player* player);

    void UpdateWeather(uint32 const diff);
    void UpdateExpiredCorpses(uint32 const diff);

    void PlayDirectSoundToMap(uint32 soundId, uint32 zoneId = 0);
    void SetZoneMusic(uint32 zoneId, uint32 musicId);
    Weather* GetOrGenerateZoneDefaultWeather(uint32 zoneId);
    void SetZoneWeather(uint32 zoneId, WeatherState weatherId, float weatherGrade);
    void SetZoneOverrideLight(uint32 zoneId, uint32 lightId, Milliseconds fadeInTime);

    // Checks encounter state at kill/spellcast, originally in InstanceScript however not every map has instance script :(
    void UpdateEncounterState(EncounterCreditType type, uint32 creditEntry, Unit* source);
    void LogEncounterFinished(EncounterCreditType type, uint32 creditEntry);

    // Do whatever you want to all the players in map [including GameMasters], i.e.: param exec = [&](Player* p) { p->Whatever(); }
    void DoForAllPlayers(std::function<void(Player*)> exec);

    void EnsureGridCreated(GridCoord const& gridCoord);
    [[nodiscard]] bool AllTransportsEmpty() const; // pussywizard
    void AllTransportsRemovePassengers(); // pussywizard
    [[nodiscard]] TransportsContainer const& GetAllTransports() const { return _transports; }

    DataMap CustomData;

    template<HighGuid high>
    inline ObjectGuid::LowType GenerateLowGuid()
    {
        static_assert(ObjectGuidTraits<high>::MapSpecific, "Only map specific guid can be generated in Map context");
        return GetGuidSequenceGenerator<high>().Generate();
    }

    void AddUpdateObject(Object* obj)
    {
        _updateObjects.insert(obj);
    }

    void RemoveUpdateObject(Object* obj)
    {
        _updateObjects.erase(obj);
    }

    // Sends what has changed on this map since its last update.
    void SendObjectUpdates();

    size_t GetUpdatableObjectsCount() const { return _updatableObjectList.size(); }

    virtual std::string GetDebugInfo() const;

    uint32 GetCreatedGridsCount();
    uint32 GetLoadedGridsCount();
    uint32 GetCreatedCellsInGridCount(uint16 const x, uint16 const y);
    uint32 GetCreatedCellsInMapCount();

    void AddObjectToPendingUpdateList(WorldObject* obj);
    void RemoveObjectFromMapUpdateList(WorldObject* obj);
    // DarkChaos: the next pass looks at the object, see _updatableObjectWaitEnds. Has to be called when a creature
    // enters combat or gets its first viewer, when a game object gets something to do (GameObject::IsResting), and when
    // a real player starts to see one of them.
    void EndObjectUpdateWait(WorldObject* obj);

    typedef std::vector<WorldObject*> UpdatableObjectList;

    void AddWorldObjectToFarVisibleMap(WorldObject* obj);
    void RemoveWorldObjectFromFarVisibleMap(WorldObject* obj);
    void AddWorldObjectToZoneWideVisibleMap(uint32 zoneId, WorldObject* obj);
    void RemoveWorldObjectFromZoneWideVisibleMap(uint32 zoneId, WorldObject* obj);
    ZoneWideVisibleWorldObjectsSet const* GetZoneWideVisibleWorldObjectsForZone(uint32 zoneId) const;

    [[nodiscard]] uint32 GetPlayerCountInZone(uint32 zoneId) const
    {
        if (auto const& it = _zonePlayerCountMap.find(zoneId); it != _zonePlayerCountMap.end())
            return it->second;

        return 0;
    };

    MapCollisionData& GetMapCollisionData() { return _mapCollisionData; }
    MapCollisionData const& GetMapCollisionData()  const { return _mapCollisionData; }

private:

    [[nodiscard]] uint32 ResolveAreaId(uint32 phaseMask, float x, float y, float z, VMAP::AreaAndLiquidData const& staticVmapData, GridTerrainData* gmap) const;

    template<class T> void InitializeObject(T* obj);
    void AddCreatureToMoveList(Creature* c);
    void RemoveCreatureFromMoveList(Creature* c);
    void AddGameObjectToMoveList(GameObject* go);
    void RemoveGameObjectFromMoveList(GameObject* go);
    void AddDynamicObjectToMoveList(DynamicObject* go);
    void RemoveDynamicObjectFromMoveList(DynamicObject* go);

    std::vector<Creature*> _creaturesToMove;
    std::vector<GameObject*> _gameObjectsToMove;
    std::vector<DynamicObject*> _dynamicObjectsToMove;

    bool EnsureGridLoaded(Cell const& cell);
    void LoadRequestedGrids();
    MapGridType* GetMapGrid(uint16 const x, uint16 const y);
    MapGridType* GetLoadedMapGrid(uint16 const x, uint16 const y) const
    {
        return _mapGridManager.GetLoadedGrid(x, y);
    }

    void ScriptsProcess();

    void UpdatePlayersRedirectKickEvent(uint32 diff);

protected:
    // Type specific code for add/remove to/from grid
    template<class T>
    void AddToGrid(T* object, Cell const& cell);

    std::mutex Lock;

    MapGridManager _mapGridManager;
    MapEntry const* i_mapEntry;
    MapCollisionData _mapCollisionData;
    uint8 i_spawnMode;
    bool i_singleSizeRaid;
    uint32 i_InstanceId;
    uint32 m_unloadTimer;
    float m_VisibleDistance;
    time_t _instanceResetPeriod; // pussywizard

    MapRefMgr m_mapRefMgr;
    MapRefMgr::iterator m_mapRefIter;

    TransportsContainer _transports;
    TransportsContainer::iterator _transportsUpdateIter;

private:
    Player* _GetScriptPlayerSourceOrTarget(Object* source, Object* target, ScriptInfo const* scriptInfo) const;
    Creature* _GetScriptCreatureSourceOrTarget(Object* source, Object* target, ScriptInfo const* scriptInfo, bool bReverse = false) const;
    Unit* _GetScriptUnit(Object* obj, bool isSource, ScriptInfo const* scriptInfo) const;
    Player* _GetScriptPlayer(Object* obj, bool isSource, ScriptInfo const* scriptInfo) const;
    Creature* _GetScriptCreature(Object* obj, bool isSource, ScriptInfo const* scriptInfo) const;
    WorldObject* _GetScriptWorldObject(Object* obj, bool isSource, ScriptInfo const* scriptInfo) const;
    void _ScriptProcessDoor(Object* source, Object* target, ScriptInfo const* scriptInfo) const;
    GameObject* _FindGameObject(WorldObject* pWorldObject, ObjectGuid::LowType guid) const;

    //used for fast base_map (e.g. MapInstanced class object) search for
    //InstanceMaps and BattlegroundMaps...
    Map* m_parentMap;

    using MarkedCellsBitset = std::bitset<TOTAL_NUMBER_OF_CELLS_PER_MAP * TOTAL_NUMBER_OF_CELLS_PER_MAP>;
    std::unique_ptr<MarkedCellsBitset> marked_cells;

    bool i_scriptLock;
    std::unordered_set<WorldObject*> i_objectsToRemove;

    typedef std::multimap<time_t, ScriptAction> ScriptScheduleMap;
    ScriptScheduleMap m_scriptSchedule;

    template<class T>
    void DeleteFromWorld(T*);

    // DarkChaos: false on a tick that leaves the player out, else true with the time to update them with
    // (DC.Perf.BotEverySecondTick)
    bool TakePlayerUpdateDiff(Player* player, uint32 diff, uint32& updateDiff);
    void UpdateNonPlayerObjects(uint32 const diff);
    // DarkChaos: false while an idle creature that no player sees waits for its next update, else true with the
    // diff to update obj with (DC.Perf.UnseenCreatureUpdateMs)
    bool TakeObjectUpdateDiff(WorldObject* obj, uint32 diff, uint32& updateDiff);
    // DarkChaos: used instead of UpdateNonPlayerObjects on a map that spreads its object updates, on every tick
    // (DC.Perf.SpreadObjectUpdates)
    void UpdateObjectPart(uint32 diff, bool fullTick);
    void UpdateObjectInPass(WorldObject* obj);
    void SetObjectUpdateWaitEnd(WorldObject* obj);

    void _AddObjectToUpdateList(WorldObject* obj);
    void _RemoveObjectFromUpdateList(WorldObject* obj);

    void AddPlayerToStore(Player* player);
    void RemovePlayerFromStore(Player* player);

    std::unordered_map<ObjectGuid::LowType /*dbGUID*/, time_t> _creatureRespawnTimes;
    std::unordered_set<ObjectGuid::LowType> _forcedCreatureRespawns;
    std::unordered_map<ObjectGuid::LowType /*dbGUID*/, time_t> _goRespawnTimes;

    // Time-ordered index for ProcessRespawns() — avoids O(n) full scan.
    // Based on TrinityCore's priority queue approach (r00ty-tc, 59db2eee).
    struct RespawnEntry
    {
        time_t respawnTime;
        SpawnObjectType type;
        ObjectGuid::LowType spawnId;
        bool operator<(RespawnEntry const& other) const
        {
            if (respawnTime != other.respawnTime)
                return respawnTime < other.respawnTime;
            if (type != other.type)
                return type < other.type;
            return spawnId < other.spawnId;
        }
    };
    std::set<RespawnEntry> _respawnQueue;

    std::unique_ptr<SpawnedPoolData> _poolData;

    std::unique_ptr<DarkChaos::MapTickStats> _dcTickStats;

    std::unordered_set<uint32> _toggledSpawnGroupIds;

    void RollSpawnGroup(uint32 groupId, SpawnObjectType type, SpawnGroupRollData const& roll,
        ObjectGuid::LowType spawningId);
    // spawnId -> rolled entry, kept until the spawn respawns; 0 = stays down
    std::array<std::unordered_map<ObjectGuid::LowType, uint32>, SPAWN_TYPE_MAX> _chosenSpawnEntries;
    uint32 _respawnCheckTimer{0};

    std::unordered_map<uint32, uint32> _zonePlayerCountMap;
    std::atomic<uint32> _realPlayerCount{0};
    std::vector<GridCoord> _requestedGrids; // DarkChaos: see RequestGridsAround
    uint32 _tickCount = 0; // DarkChaos: for TakePlayerUpdateDiff
    Microseconds _updateTime = 0us; // DarkChaos: see AddUpdateTime

    ZoneDynamicInfoMap _zoneDynamicInfo;
    IntervalTimer _weatherUpdateTimer;
    uint32 _defaultLight;

    IntervalTimer _corpseUpdateTimer;

    template<HighGuid high>
    inline ObjectGuidGeneratorBase& GetGuidSequenceGenerator()
    {
        auto itr = _guidGenerators.find(high);
        if (itr == _guidGenerators.end())
        {
            // DarkChaos: a layer counts in a range of its own, see MapLayer.h
            ObjectGuid::LowType const maxCounter = ObjectGuid::GetMaxCounter(high);
            ObjectGuid::LowType const first = DarkChaos::MapLayer::FirstGuid(GetLayer(), maxCounter);
            ObjectGuid::LowType const last = first + DarkChaos::MapLayer::GuidRangeSize(maxCounter) - 1;
            itr = _guidGenerators.emplace(high, std::make_unique<MapGuidGenerator>(high, first, last,
                [this] { return GetUsedGuidCounters(high); })).first;
        }

        return *itr->second;
    }

    // The counters of the objects on this map that share a generator with high
    [[nodiscard]] std::vector<ObjectGuid::LowType> GetUsedGuidCounters(HighGuid high) const;

    std::map<HighGuid, std::unique_ptr<MapGuidGenerator>> _guidGenerators;
    MapStoredObjectTypesContainer _objectsStore;
#if BOOST_VERSION >= 108100
    using PlayersByGuidMap = boost::unordered_flat_map<ObjectGuid, Player*, std::hash<ObjectGuid>>;
#else
    using PlayersByGuidMap = std::unordered_map<ObjectGuid, Player*>;
#endif
    mutable std::shared_mutex _playersLock;
    PlayersByGuidMap _playersByGuid;
    CreatureBySpawnIdContainer _creatureBySpawnIdStore;
    GameObjectBySpawnIdContainer _gameobjectBySpawnIdStore;
    std::unordered_map<uint32/*gridId*/, std::unordered_set<Corpse*>> _corpsesByGrid;
    std::unordered_map<ObjectGuid, Corpse*> _corpsesByPlayer;
    std::unordered_set<Corpse*> _corpseBones;

    std::unordered_set<Object*> _updateObjects;

    UpdatableObjectList _updatableObjectList;
    // DarkChaos: for each object of _updatableObjectList, the time until which a pass leaves it out without a look
    std::vector<uint32> _updatableObjectWaitEnds;
    std::vector<WorldObject*> _pendingAddUpdatableObjectList;
    IntervalTimer _updatableObjectListRecheckTimer;
    bool _spreadObjectUpdates = false;
    DarkChaos::ObjectUpdatePass _objectUpdatePass;
    ZoneWideVisibleWorldObjectsMap _zoneWideVisibleWorldObjectsMap;

    TimeTrackerSmall _redirectKickTimer;
    TimeTrackerSmall _lastAnnounceRedirectKickTimer;
};

enum InstanceResetMethod
{
    INSTANCE_RESET_ALL,                 // reset all option under portrait, resets only normal 5-mans
    INSTANCE_RESET_CHANGE_DIFFICULTY,   // on changing difficulty
    INSTANCE_RESET_GLOBAL,              // global id reset
    INSTANCE_RESET_GROUP_JOIN,          // on joining group
    INSTANCE_RESET_GROUP_LEAVE          // on leaving group
};

class InstanceMap : public Map
{
public:
    InstanceMap(uint32 id, uint32 InstanceId, uint8 SpawnMode, Map* _parent);
    ~InstanceMap() override;
    bool AddPlayerToMap(Player*) override;
    void RemovePlayerFromMap(Player*, bool) override;
    void AfterPlayerUnlinkFromMap() override;
    void Update(const uint32, const uint32, bool thread = true) override;
    void CreateInstanceScript(bool load, std::string data, uint32 completedEncounterMask);
    bool Reset(uint8 method, GuidList* globalSkipList = nullptr);
    [[nodiscard]] uint32 GetScriptId() const { return i_script_id; }
    [[nodiscard]] std::string const& GetScriptName() const;
    [[nodiscard]] InstanceScript* GetInstanceScript() { return instance_data; }
    [[nodiscard]] InstanceScript const* GetInstanceScript() const { return instance_data; }
    void PermBindAllPlayers();
    void UnloadAll() override;
    EnterState CannotEnter(Player* player, bool loginCheck = false) override;
    void SendResetWarnings(uint32 timeLeft) const;

    [[nodiscard]] uint32 GetMaxPlayers() const;
    [[nodiscard]] uint32 GetMaxResetDelay() const;

    void InitVisibilityDistance() override;

    std::string GetDebugInfo() const override;

private:
    bool m_resetAfterUnload;
    bool m_unloadWhenEmpty;
    InstanceScript* instance_data;
    uint32 i_script_id;
};

class BattlegroundMap : public Map
{
public:
    BattlegroundMap(uint32 id, uint32 InstanceId, Map* _parent, uint8 spawnMode);
    ~BattlegroundMap() override;

    bool AddPlayerToMap(Player*) override;
    void RemovePlayerFromMap(Player*, bool) override;
    void AfterPlayerUnlinkFromMap() override;
    EnterState CannotEnter(Player* player, bool loginCheck = false) override;
    void SetUnload();
    //void UnloadAll(bool pForce);
    void RemoveAllPlayers() override;

    void InitVisibilityDistance() override;
    Battleground* GetBG() { return m_bg; }
    void SetBG(Battleground* bg) { m_bg = bg; }
private:
    Battleground* m_bg;
};

template<class T, class CONTAINER>
inline void Map::Visit(Cell const& cell, TypeContainerVisitor<T, CONTAINER>& visitor)
{
    if (MapGridType* grid = GetLoadedMapGrid(static_cast<uint16>(cell.GridX()), static_cast<uint16>(cell.GridY())))
        grid->VisitCell(cell.CellX(), cell.CellY(), visitor);
}

#endif
