/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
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

#include "DisableMgr.h"
#include "GameEventMgr.h"
#include "MapThread.h"
#include "ObjectGuid.h"
#include "IntegrationTestFixture.h"
#include <algorithm>
#include <memory>
#include <thread>
#include <vector>

namespace
{
    using namespace DarkChaos;
    using MapThread::Place;

    constexpr std::size_t THREADS = 8;

    // Runs work(index) on several threads that count as map workers.
    template<class Work>
    void OnWorkers(std::size_t count, Work work)
    {
        std::vector<std::thread> threads;
        for (std::size_t i = 0; i < count; ++i)
            threads.emplace_back([i, &work]
            {
                MapThread::MarkWorker();
                work(i);
            });

        for (std::thread& thread : threads)
            thread.join();
    }

    class MapThreadTest : public IntegrationTestFixture
    {
    protected:
        void SetUp() override
        {
            IntegrationTestFixture::SetUp();
            MapThread::SetGuardEnabled(true);
        }

        void TearDown() override
        {
            MapThread::ProcessQueued();
            MapThread::SetGuardEnabled(false);
            IntegrationTestFixture::TearDown();
        }
    };
}

TEST_F(MapThreadTest, TaskRunsAtOnceOutsideOfMapWorkers)
{
    EXPECT_FALSE(MapThread::IsWorker());

    bool done = false;
    MapThread::RunOnWorldThread([&done] { done = true; });
    EXPECT_TRUE(done);
}

TEST_F(MapThreadTest, TaskOfWorkerWaitsForWorldThread)
{
    std::thread::id ranOn;
    OnWorkers(1, [&ranOn](std::size_t)
    {
        EXPECT_TRUE(MapThread::IsWorker());
        MapThread::RunOnWorldThread([&ranOn] { ranOn = std::this_thread::get_id(); });
    });

    EXPECT_EQ(ranOn, std::thread::id());
    MapThread::ProcessQueued();
    EXPECT_EQ(ranOn, std::this_thread::get_id());
}

TEST_F(MapThreadTest, EveryTaskRunsOnceAndInTheOrderOfItsThread)
{
    constexpr uint32 TASKS = 500;
    std::vector<std::vector<uint32>> order(THREADS);

    OnWorkers(THREADS, [&order](std::size_t thread)
    {
        for (uint32 task = 0; task < TASKS; ++task)
            MapThread::RunOnWorldThread([&order, thread, task] { order[thread].push_back(task); });
    });

    MapThread::ProcessQueued();
    MapThread::ProcessQueued();

    for (std::vector<uint32> const& tasks : order)
    {
        EXPECT_EQ(tasks.size(), TASKS);
        EXPECT_TRUE(std::is_sorted(tasks.begin(), tasks.end()));
    }
}

TEST_F(MapThreadTest, TaskMayAskForAnotherTask)
{
    int done = 0;
    OnWorkers(1, [&done](std::size_t)
    {
        MapThread::RunOnWorldThread([&done]
        {
            ++done;
            MapThread::RunOnWorldThread([&done] { ++done; });
        });
    });

    MapThread::ProcessQueued();
    EXPECT_EQ(done, 2);
}

TEST_F(MapThreadTest, GuardIsSilentOnTheOwnMap)
{
    Player const* player = CreateTestPlayer();
    Map const* map = GetTestMap();

    OnWorkers(1, [player, map](std::size_t)
    {
        MapThread::Scope const scope(map);
        MapThread::Check(player, Place::DealDamage);
        MapThread::Check(static_cast<Player const*>(nullptr), Place::DealDamage);
        MapThread::CheckMap(map, Place::AddToMap);
    });

    EXPECT_EQ(MapThread::GetReportCount(Place::DealDamage), 0u);
    EXPECT_EQ(MapThread::GetReportCount(Place::AddToMap), 0u);
}

TEST_F(MapThreadTest, GuardIsSilentOnTheWorldThread)
{
    uint64 const removals = MapThread::GetReportCount(Place::RemoveFromMap);
    MapThread::Check(CreateTestPlayer(), Place::StopMoving);
    MapThread::CheckMap(GetTestMap(), Place::RemoveFromMap);
    MapThread::CheckWorldThread(Place::SpawnLists);

    EXPECT_EQ(MapThread::GetReportCount(Place::StopMoving), 0u);
    EXPECT_EQ(MapThread::GetReportCount(Place::RemoveFromMap), removals);
    EXPECT_EQ(MapThread::GetReportCount(Place::SpawnLists), 0u);
}

TEST_F(MapThreadTest, GuardReportsWorkOnAnotherMap)
{
    Player const* player = CreateTestPlayer();
    Map const* map = GetTestMap();
    auto const otherMap = std::make_unique<TestMap>();
    uint64 const threats = MapThread::GetReportCount(Place::AddThreat);
    uint64 const removals = MapThread::GetReportCount(Place::RemoveFromMap);

    OnWorkers(1, [&](std::size_t)
    {
        {
            MapThread::Scope const scope(otherMap.get());
            MapThread::Check(player, Place::AddThreat);
            MapThread::CheckMap(map, Place::RemoveFromMap);
        }

        // Between two maps, as while the dungeon finder is updated
        MapThread::Check(player, Place::AddThreat);
    });

    EXPECT_EQ(MapThread::GetReportCount(Place::AddThreat) - threats, 2u);
    EXPECT_EQ(MapThread::GetReportCount(Place::RemoveFromMap) - removals, 1u);
}

TEST_F(MapThreadTest, OnlyTheOwnThreadReadsTheObjectsOfAMap)
{
    Map const* map = GetTestMap();
    EXPECT_TRUE(MapThread::MayReadObjects(map));
    EXPECT_EQ(MapThread::GetCurrentMap(), nullptr);

    OnWorkers(1, [map](std::size_t)
    {
        EXPECT_FALSE(MapThread::MayReadObjects(map));

        MapThread::Scope const scope(map);
        EXPECT_TRUE(MapThread::MayReadObjects(map));
        EXPECT_EQ(MapThread::GetCurrentMap(), map);
    });
}

TEST_F(MapThreadTest, GuardReportsWorkThatBelongsToTheWorldThread)
{
    uint64 const before = MapThread::GetReportCount(Place::GroupMembers);
    OnWorkers(THREADS, [](std::size_t)
    {
        for (int i = 0; i < 1000; ++i)
            MapThread::CheckWorldThread(Place::GroupMembers);
    });
    EXPECT_EQ(MapThread::GetReportCount(Place::GroupMembers) - before, THREADS * 1000);

    MapThread::SetGuardEnabled(false);
    OnWorkers(1, [](std::size_t) { MapThread::CheckWorldThread(Place::GroupMembers); });
    EXPECT_EQ(MapThread::GetReportCount(Place::GroupMembers) - before, THREADS * 1000);
}

// No event is loaded here, so one that is started or stopped at once would reach behind the end of the event list.
TEST_F(MapThreadTest, EventsOfMapThreadsWaitAndAreCheckedAgain)
{
    constexpr uint16 EVENT = 60000;
    sDisableMgr->AddDisable(DISABLE_TYPE_GAME_EVENT, EVENT, 0, "", "");

    OnWorkers(1, [](std::size_t)
    {
        EXPECT_FALSE(sGameEventMgr->StartEvent(EVENT));
        sGameEventMgr->StopEvent(EVENT);
    });

    MapThread::ProcessQueued(); // the start is refused as disabled, the stop because the event is not active
    EXPECT_FALSE(sGameEventMgr->IsActiveEvent(EVENT));
}

// All map threads create items: two of them must never get the same guid.
TEST(ObjectGuidGeneratorTest, SeveralThreadsNeverGetTheSameGuid)
{
    constexpr std::size_t PER_THREAD = 50000;
    ObjectGuidGenerator<HighGuid::Item> generator;
    generator.Set(1000);

    std::vector<std::vector<ObjectGuid::LowType>> guids(THREADS);
    OnWorkers(THREADS, [&](std::size_t thread)
    {
        guids[thread].reserve(PER_THREAD);
        for (std::size_t i = 0; i < PER_THREAD; ++i)
            guids[thread].push_back(generator.Generate());
    });

    std::vector<ObjectGuid::LowType> all;
    for (std::vector<ObjectGuid::LowType> const& part : guids)
        all.insert(all.end(), part.begin(), part.end());

    std::sort(all.begin(), all.end());
    ASSERT_EQ(all.size(), THREADS * PER_THREAD);
    EXPECT_EQ(std::adjacent_find(all.begin(), all.end()), all.end());
    EXPECT_EQ(all.front(), 1000u);
    EXPECT_EQ(all.back(), 1000u + THREADS * PER_THREAD - 1);
}
