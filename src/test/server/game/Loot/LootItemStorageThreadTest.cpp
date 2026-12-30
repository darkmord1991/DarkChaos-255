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

#include "DatabaseEnv.h"
#include "LootItemStorage.h"
#include "LootMgr.h"
#include "ObjectGuid.h"
#include "IntegrationTestFixture.h"
#include <atomic>
#include <thread>
#include <vector>

namespace
{
constexpr uint32 THREADS = 8;
constexpr uint32 CONTAINERS_PER_THREAD = 500;
constexpr ObjectGuid::LowType FIRST_CONTAINER = 71000;

ObjectGuid ContainerGuid(uint32 thread, uint32 index)
{
    return ObjectGuid::Create<HighGuid::Item>(FIRST_CONTAINER + thread * CONTAINERS_PER_THREAD + index);
}
} // namespace

// Players on several maps open containers, disenchant and prospect at the same time, each their own items
TEST_F(IntegrationTestFixture, LootItemStorageIsUsedByAllMapThreadsAtOnce)
{
    CharacterDatabase.InitPreparedStatementSizesForTest(MAX_CHARACTERDATABASE_STATEMENTS, 32);
    std::atomic<uint32> wrong{ 0 };

    std::vector<std::thread> threads;
    for (uint32 thread = 0; thread < THREADS; ++thread)
        threads.emplace_back([thread, &wrong]
        {
            for (uint32 i = 0; i < CONTAINERS_PER_THREAD; ++i)
            {
                ObjectGuid const guid = ContainerGuid(thread, i);
                Loot loot;
                loot.containerGUID = guid;
                loot.gold = 10;

                if (sLootItemStorage->HasStoredLoot(guid))
                    ++wrong;

                sLootItemStorage->AddNewStoredLoot(&loot, nullptr); // money only, so no player is needed
                if (!sLootItemStorage->HasStoredLoot(guid))
                    ++wrong;

                // Every second container stays
                if (i % 2)
                    sLootItemStorage->RemoveStoredLoot(guid);
            }
        });

    for (std::thread& thread : threads)
        thread.join();

    EXPECT_EQ(wrong.load(), 0u);
    for (uint32 thread = 0; thread < THREADS; ++thread)
        for (uint32 i = 0; i < CONTAINERS_PER_THREAD; ++i)
        {
            EXPECT_EQ(sLootItemStorage->HasStoredLoot(ContainerGuid(thread, i)), i % 2 == 0);
            sLootItemStorage->RemoveStoredLoot(ContainerGuid(thread, i));
        }

    while (SQLOperation* operation = CharacterDatabase.PopQueuedOperationForTest())
        delete operation;
}
