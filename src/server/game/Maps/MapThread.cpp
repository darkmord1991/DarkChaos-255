/*
 * Dark Chaos - which map a thread works on, and what it leaves for the world thread
 */

#include "MapThread.h"
#include "Log.h"
#include "Map.h"
#include "Object.h"
#include "StringFormat.h"
#include <array>
#include <cstdlib>
#include <mutex>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

#if __has_include(<execinfo.h>)
#include <execinfo.h>
#endif

namespace
{
    using DarkChaos::MapThread::Place;

    constexpr std::size_t PLACE_COUNT = static_cast<std::size_t>(Place::Count);

    constexpr std::array<char const*, PLACE_COUNT> PlaceNames =
    {
        "DealDamage", "AddAura", "AddThreat", "SetMinion", "SetCharmedBy", "EnterVehicle", "KnockbackFrom",
        "StopMoving", "AddToMap", "RemoveFromMap", "StoreItem", "QuestCredit", "LootRollVote", "GroupMembers",
        "SpawnLists", "LayerChoice"
    };

    // Every way to a place is written once, told apart by its innermost frames. A place that reports all the time gets a
    // look at every 1024th call only, because reading the call stack is the expensive part.
    constexpr uint64 REPORTS_WITH_STACK = 1000;
    constexpr uint64 REPORT_SAMPLE = 1024;
    constexpr std::size_t MAX_WRITTEN_PER_PLACE = 40;
    constexpr int MAX_FRAMES = 24;
    constexpr int COMPARED_FRAMES = 10;

    std::array<std::atomic<uint64>, PLACE_COUNT> ReportCounts{};

    std::mutex WrittenLock;
    std::array<std::unordered_set<uint64>, PLACE_COUNT> WrittenReports; // guarded by WrittenLock

    std::mutex QueueLock;
    std::vector<std::function<void()>> Queue; // guarded by QueueLock

    std::string MapName(Map const* map)
    {
        return map ? DarkChaos::MapLayer::Name(map->GetId(), map->GetInstanceId()) : "none";
    }

    struct CallStack
    {
#if __has_include(<execinfo.h>)
        CallStack() : count(backtrace(frames.data(), MAX_FRAMES)) { }
#endif

        std::array<void*, MAX_FRAMES> frames{};
        int count = 0;

        [[nodiscard]] uint64 Hash() const
        {
            uint64 hash = 14695981039346656037ULL;
            for (int i = 0; i < count && i < COMPARED_FRAMES; ++i)
                hash = (hash ^ reinterpret_cast<uintptr_t>(frames[i])) * 1099511628211ULL;
            return hash;
        }

        // The frames as "binary(+offset)"; resolve them against the same build.
        [[nodiscard]] std::string Names() const
        {
#if __has_include(<execinfo.h>)
            char** names = backtrace_symbols(frames.data(), count);
            if (!names)
                return {};

            std::string out;
            for (int i = 1; i < count; ++i)
                out.append("\n    ").append(names[i]);

            std::free(names);
            return out;
#else
            return " (no call stack on this platform)";
#endif
        }
    };
}

void DarkChaos::MapThread::Detail::Report(Place place, WorldObject const* object, Map const* objectMap)
{
    uint64 const count = ReportCounts[static_cast<std::size_t>(place)].fetch_add(1, std::memory_order_relaxed) + 1;
    if (count > REPORTS_WITH_STACK && count % REPORT_SAMPLE)
        return;

    CallStack const stack;
    {
        std::lock_guard<std::mutex> guard(WrittenLock);
        std::unordered_set<uint64>& written = WrittenReports[static_cast<std::size_t>(place)];
        if (written.size() >= MAX_WRITTEN_PER_PLACE || !written.insert(stack.Hash()).second)
            return;
    }

    char const* const name = PlaceNames[static_cast<std::size_t>(place)];
    if (objectMap)
        LOG_WARN("dc.thread", "{} on map {} from the thread of map {}: {} (number {} of this place){}", name,
            MapName(objectMap), MapName(CurrentMap), object ? object->GetGUID().ToString() : "the map itself", count,
            stack.Names());
    else
        LOG_WARN("dc.thread", "{} belongs to the world thread, came from map {} (number {} of this place){}", name,
            MapName(CurrentMap), count, stack.Names());
}

void DarkChaos::MapThread::RunOnWorldThread(std::function<void()> task)
{
    if (!IsWorker())
    {
        task();
        return;
    }

    std::lock_guard<std::mutex> guard(QueueLock);
    Queue.push_back(std::move(task));
}

void DarkChaos::MapThread::ProcessQueued()
{
    std::vector<std::function<void()>> tasks;
    {
        std::lock_guard<std::mutex> guard(QueueLock);
        if (Queue.empty())
            return;

        tasks.swap(Queue);
    }

    for (std::function<void()> const& task : tasks)
        task();
}

void DarkChaos::MapThread::SetGuardEnabled(bool enabled)
{
    Detail::GuardEnabled.store(enabled, std::memory_order_relaxed);
}

uint64 DarkChaos::MapThread::GetReportCount(Place place)
{
    return ReportCounts[static_cast<std::size_t>(place)].load(std::memory_order_relaxed);
}
