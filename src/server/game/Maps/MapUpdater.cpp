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

#include "MapUpdater.h"
#include "DatabaseEnv.h"
#include "Duration.h"
#include "LFGMgr.h"
#include "Log.h"
#include "Map.h"
#include "MapMgr.h"
#include "MapThread.h"
#include "Metric.h"
#include "StringFormat.h"
#include "dc_thread_utils.h"

class UpdateRequest
{
public:
    UpdateRequest() = default;
    virtual ~UpdateRequest() = default;

    virtual void call() = 0;
};

MapUpdater::MapUpdater() : pending_requests(0), _cancelationToken(false)
{
}

void MapUpdater::activate(std::size_t num_threads)
{
    _workerThreads.reserve(num_threads);
    _workerStates = std::make_unique<WorkerState[]>(num_threads);
    for (std::size_t i = 0; i < num_threads; ++i)
    {
        _workerThreads.push_back(std::thread([this, i]
        {
            // DarkChaos: named so top -H and perf can tell the map workers apart.
            DarkChaos::SetCurrentThreadName(Acore::StringFormat("map-upd-{:02}", i).c_str());
            WorkerThread(_workerStates[i]);
        }));
    }
}

void MapUpdater::deactivate()
{
    // Drain in-flight tasks before cancelling workers so wait() cannot deadlock
    wait();

    _cancelationToken = true;

    _queue.Cancel();  // Cancel the queue to prevent further task processing

    // Join all worker threads
    for (auto& thread : _workerThreads)
    {
        if (thread.joinable())
        {
            thread.join();
        }
    }
}

void MapUpdater::wait()
{
    std::unique_lock<std::mutex> guard(_lock);  // Guard lock for safe waiting

    auto const finished = [this] { return pending_requests.load(std::memory_order_acquire) == 0; };

    // Wait until there are no pending requests
    // DarkChaos: a map thread that hangs keeps the world thread here, so say which map it is.
    constexpr uint32 REPORT_SECONDS = 10;
    for (uint32 waited = REPORT_SECONDS; !_condition.wait_for(guard, Seconds(REPORT_SECONDS), finished);
        waited += REPORT_SECONDS)
        ReportRunningTasks(waited);
}

void MapUpdater::ReportRunningTasks(uint32 waitedSeconds) const
{
    for (std::size_t i = 0; i < _workerThreads.size(); ++i)
    {
        WorkerState const& state = _workerStates[i];
        switch (state.type.load(std::memory_order_relaxed))
        {
            case TaskType::MapUpdate:
                LOG_ERROR("dc.thread", "{} s of waiting for the map updates: map-upd-{:02} still updates map {}",
                    waitedSeconds, i, DarkChaos::MapLayer::Name(state.mapId.load(std::memory_order_relaxed),
                    state.instanceId.load(std::memory_order_relaxed)));
                break;
            case TaskType::LFGUpdate:
                LOG_ERROR("dc.thread", "{} s of waiting for the map updates: map-upd-{:02} still updates the dungeon finder",
                    waitedSeconds, i);
                break;
            default: // idle, or loading a map at the start, which takes its time
                break;
        }
    }
}

void MapUpdater::schedule_task(UpdateRequest* request)
{
    if (!request)
        return;

    Task task;
    task.type = TaskType::CustomRequest;
    task.request = request;

    pending_requests.fetch_add(1, std::memory_order_release);
    _queue.Push(task);
}

void MapUpdater::schedule_update(Map& map, uint32 diff, uint32 s_diff)
{
    Task task;
    task.type = TaskType::MapUpdate;
    task.map = &map;
    task.diff = diff;
    task.sDiff = s_diff;

    pending_requests.fetch_add(1, std::memory_order_release);
    _queue.Push(task);
}

void MapUpdater::schedule_map_preload(uint32 mapid)
{
    Task task;
    task.type = TaskType::MapPreload;
    task.mapId = mapid;

    pending_requests.fetch_add(1, std::memory_order_release);
    _queue.Push(task);
}

void MapUpdater::schedule_lfg_update(uint32 diff)
{
    Task task;
    task.type = TaskType::LFGUpdate;
    task.diff = diff;

    pending_requests.fetch_add(1, std::memory_order_release);
    _queue.Push(task);
}

bool MapUpdater::activated()
{
    return !_workerThreads.empty();
}

void MapUpdater::update_finished()
{
    // Release, so the acquire load in wait() synchronizes with every worker's decrement and sees
    // the map updates they made: the decrements are RMWs, so they all extend one release sequence.
    if (pending_requests.fetch_sub(1, std::memory_order_release) == 1)
    {
        // Only notify when pending_requests becomes 0 (i.e., all tasks are finished)
        std::lock_guard<std::mutex> lock(_lock);  // Lock only for condition variable notification
        _condition.notify_all();  // Notify waiting threads that all requests are complete
    }
}

void MapUpdater::WorkerThread(WorkerState& state)
{
    DarkChaos::MapThread::MarkWorker();

    LoginDatabase.WarnAboutSyncQueries(true);
    CharacterDatabase.WarnAboutSyncQueries(true);
    WorldDatabase.WarnAboutSyncQueries(true);

    while (!_cancelationToken)
    {
        Task task;
        _queue.WaitAndPop(task);

        if (_cancelationToken || task.type == TaskType::None)
        {
            if (task.type == TaskType::CustomRequest)
                delete task.request;

            break;
        }

        switch (task.type)
        {
            case TaskType::None:
                break;
            case TaskType::MapUpdate:
            {
                METRIC_TIMER("map_update_time_diff", METRIC_TAG("map_id", std::to_string(task.map->GetId())));
                state.mapId.store(task.map->GetId(), std::memory_order_relaxed);
                state.instanceId.store(task.map->GetInstanceId(), std::memory_order_relaxed);
                state.type.store(task.type, std::memory_order_relaxed);
                {
                    DarkChaos::MapThread::Scope const mapScope(task.map);
                    TimePoint const start = std::chrono::steady_clock::now();
                    task.map->Update(task.diff, task.sDiff);
                    task.map->AddUpdateTime(std::chrono::duration_cast<Microseconds>(
                        std::chrono::steady_clock::now() - start));
                }
                state.type.store(TaskType::None, std::memory_order_relaxed);
                update_finished();
                break;
            }
            case TaskType::MapPreload:
            {
                Map* map = sMapMgr->CreateBaseMap(task.mapId);
                LOG_INFO("server.loading", ">> Loading All Grids For Map {} ({})", map->GetId(), map->GetMapName());
                {
                    DarkChaos::MapThread::Scope const mapScope(map);
                    map->LoadAllGrids();
                }
                update_finished();
                break;
            }
            case TaskType::LFGUpdate:
            {
                state.type.store(task.type, std::memory_order_relaxed);
                sLFGMgr->Update(task.diff, 1);
                state.type.store(TaskType::None, std::memory_order_relaxed);
                update_finished();
                break;
            }
            case TaskType::CustomRequest:
            {
                if (task.request)
                {
                    task.request->call();
                    delete task.request;
                }
                break;
            }
        }
    }
}
