/*
 * Dark Chaos - which map a thread works on, and what it leaves for the world thread
 *
 * Maps are updated at the same time, one thread each. A map thread may change what is on its own map and nothing
 * else. Work that touches another map or a list of the whole server goes through RunOnWorldThread: the world thread
 * does it right after the map updates of the same tick, when no map thread runs.
 *
 * The guard (DC.MapThread.Guard) reports the places that do not keep to this. It compares two pointers per call,
 * writes to the logger "dc.thread" and changes nothing.
 */

#ifndef DC_MAP_THREAD_H
#define DC_MAP_THREAD_H

#include "Define.h"
#include <atomic>
#include <functional>

class Map;
class WorldObject;

namespace DarkChaos::MapThread
{
    // Where the guard looks. Keep PlaceNames in MapThread.cpp in the same order.
    enum class Place : uint8
    {
        DealDamage,
        AddAura,
        AddThreat,
        SetMinion,
        SetCharmedBy,
        EnterVehicle,
        KnockbackFrom,
        StopMoving,
        AddToMap,
        RemoveFromMap,
        StoreItem,
        QuestCredit,
        LootRollVote,       // world thread only
        GroupMembers,       // world thread only
        SpawnLists,         // world thread only
        LayerChoice,        // world thread only

        Count
    };

    namespace Detail
    {
        inline constinit thread_local bool OnWorker = false;
        inline constinit thread_local Map const* CurrentMap = nullptr;
        inline std::atomic<bool> GuardEnabled{ false };

        AC_GAME_API void Report(Place place, WorldObject const* object, Map const* objectMap);
    }

    // Called once by every map worker thread when it starts.
    inline void MarkWorker() { Detail::OnWorker = true; }

    // True on a map worker thread, whether it updates a map or the dungeon finder.
    [[nodiscard]] inline bool IsWorker() { return Detail::OnWorker; }

    // The map this worker updates, nullptr on every other thread.
    [[nodiscard]] inline Map const* GetCurrentMap() { return Detail::CurrentMap; }

    // False for a worker that asks another map than its own: the objects there may come and go at this moment.
    [[nodiscard]] inline bool MayReadObjects(Map const* map) { return !Detail::OnWorker || map == Detail::CurrentMap; }

    // The map this worker updates, for the length of its update.
    class Scope
    {
    public:
        explicit Scope(Map const* map) { Detail::CurrentMap = map; }
        ~Scope() { Detail::CurrentMap = nullptr; }

        Scope(Scope const&) = delete;
        Scope& operator=(Scope const&) = delete;
    };

    // Runs task on the world thread: at once when no map worker calls, otherwise after the map updates of this tick, in
    // the order of the calls. Objects may be gone by then, so task keeps guids and ids and no pointers to them.
    AC_GAME_API void RunOnWorldThread(std::function<void()> task);

    // World thread only, while no map is updated.
    AC_GAME_API void ProcessQueued();

    AC_GAME_API void SetGuardEnabled(bool enabled);

    // How often the guard found something at this place since the start.
    [[nodiscard]] AC_GAME_API uint64 GetReportCount(Place place);

    // The caller is about to change object. An object on no map belongs to whoever holds it and is not reported.
    template<class T>
    inline void Check(T const* object, Place place)
    {
        if (!Detail::OnWorker || !object || !Detail::GuardEnabled.load(std::memory_order_relaxed))
            return;

        Map const* map = object->FindMap();
        if (map && map != Detail::CurrentMap) [[unlikely]]
            Detail::Report(place, object, map);
    }

    // The caller is about to change the lists of map.
    inline void CheckMap(Map const* map, Place place)
    {
        if (Detail::OnWorker && map != Detail::CurrentMap && Detail::GuardEnabled.load(std::memory_order_relaxed))
            Detail::Report(place, nullptr, map);
    }

    // The caller is about to change something that belongs to the world thread.
    inline void CheckWorldThread(Place place)
    {
        if (Detail::OnWorker && Detail::GuardEnabled.load(std::memory_order_relaxed))
            Detail::Report(place, nullptr, nullptr);
    }
}

#endif // DC_MAP_THREAD_H
