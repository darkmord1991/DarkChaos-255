#pragma once

#include "Creature.h"
#include "GameObject.h"
#include "Map.h"
#include <unordered_map>
#include <vector>

// HLZoneResetWorker: respawns and resets the creatures and gameobjects in the battle area.
//
// The map walk only collects guids; Apply() does the work afterwards. Respawning installs vehicle accessories and
// runs respawn scripts, either of which can add a creature to the object store being walked, and a rehash then
// leaves the walk on freed nodes.
struct HLZoneResetWorker
{
    uint32 areaId;
    uint32 creatureCount = 0;
    uint32 goCount = 0;
    std::vector<ObjectGuid> creatures;
    std::vector<ObjectGuid> gameObjects;

    void Visit(std::unordered_map<ObjectGuid, Creature*>& creatureMap)
    {
        for (auto const& p : creatureMap)
        {
            Creature* c = p.second;
            if (!c || !c->IsInWorld())
                continue;
            if (c->GetAreaId() != areaId)
                continue;
            // Skip non-world NPCs
            if (c->IsPlayer() || c->IsPet() || c->IsTotem() || c->IsGuardian() || c->IsSummon())
                continue;

            creatures.push_back(p.first);
        }
    }

    void Visit(std::unordered_map<ObjectGuid, GameObject*>& goMap)
    {
        for (auto const& p : goMap)
        {
            GameObject* go = p.second;
            if (!go || !go->IsInWorld())
                continue;
            if (go->GetAreaId() != areaId)
                continue;
            gameObjects.push_back(p.first);
        }
    }

    template<class T>
    void Visit(std::unordered_map<ObjectGuid, T*>&) { /* ignore other object types */ }

    void Apply(Map* map)
    {
        for (ObjectGuid const& guid : creatures)
        {
            Creature* c = map->GetCreature(guid);
            if (!c || !c->IsInWorld())
                continue;

            c->CombatStop(true);
            c->GetThreatMgr().ClearAllThreat();
            c->RemoveAllAuras();
            float x, y, z, o;
            c->GetRespawnPosition(x, y, z, &o);
            c->NearTeleportTo(x, y, z, o, false);
            if (!c->IsAlive())
                c->Respawn(true);
            c->SetFullHealth();
            ++creatureCount;
        }

        for (ObjectGuid const& guid : gameObjects)
        {
            GameObject* go = map->GetGameObject(guid);
            if (!go || !go->IsInWorld())
                continue;
            go->Respawn();
            ++goCount;
        }
    }
};
