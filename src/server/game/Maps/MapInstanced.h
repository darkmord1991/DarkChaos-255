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

#ifndef ACORE_MAP_INSTANCED_H
#define ACORE_MAP_INSTANCED_H

#include "DBCEnums.h"
#include "InstanceSaveMgr.h"
#include "Map.h"
#include <vector>

class MapInstanced : public Map
{
    friend class MapMgr;
public:
    using InstancedMaps = std::unordered_map<uint32, Map*>;

    MapInstanced(uint32 id);
    ~MapInstanced() override {}

    // functions overwrite Map versions
    void Update(const uint32, const uint32, bool thread = true) override;
    [[nodiscard]] bool HasPartialUpdateWork() const override;
    void DelayedUpdate(const uint32 diff) override;
    //void RelocationNotify();
    void UnloadAll() override;
    EnterState CannotEnter(Player* player, bool loginCheck = false) override;

    Map* CreateInstanceForPlayer(const uint32 mapId, Player* player);
    Map* FindInstanceMap(uint32 instanceId) const
    {
        InstancedMaps::const_iterator i = m_InstancedMaps.find(instanceId);
        return(i == m_InstancedMaps.end() ? nullptr : i->second);
    }
    bool DestroyInstance(InstancedMaps::iterator& itr);

    // DarkChaos: destroys the instances whose unload timer ran out in Update(). World thread only,
    // called by MapMgr::Update once the map workers are done (see _pendingDestroys).
    void DestroyPendingInstances();
    [[nodiscard]] bool HasPendingDestroys() const { return !_pendingDestroys.empty(); }

    InstancedMaps& GetInstancedMaps() { return m_InstancedMaps; }
    void InitVisibilityDistance() override;

private:
    InstanceMap* CreateInstance(uint32 InstanceId, InstanceSave* save, Difficulty difficulty, Player* player);
    BattlegroundMap* CreateBattleground(uint32 InstanceId, Battleground* bg);
    BattlegroundMap* FindOrCreateGameMasterBattleground();

    InstancedMaps m_InstancedMaps;
    uint32 _gameMasterBattlegroundInstanceId{0};  // the copy FindOrCreateGameMasterBattleground made last

    // DarkChaos: Update() runs on a map worker, and destroying an instance there let ~InstanceMap
    // erase from InstanceSaveMgr's unlocked save map while other workers read it. Update() only
    // records the ids; DestroyPendingInstances() does the work on the world thread.
    std::vector<uint32> _pendingDestroys;
};
#endif
