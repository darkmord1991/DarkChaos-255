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

#include "ObjectUpdatePass.h"
#include "gtest/gtest.h"
#include <memory>
#include <random>
#include <vector>

namespace
{
    struct FakeObject
    {
        std::size_t Offset = 0;
        uint32 LastUpdate = 0;
        uint32 AddedAt = 0;
        uint64 Received = 0;
        uint32 Updates = 0;
        uint32 UpdatesInPass = 0;
        bool Listed = false;
    };

    // The update list as Map keeps it: a removal moves the last object to the free index.
    class FakeMap
    {
    public:
        DarkChaos::ObjectUpdatePass Pass;
        std::vector<FakeObject*> List;
        std::vector<std::unique_ptr<FakeObject>> All;

        FakeObject* Add()
        {
            All.push_back(std::make_unique<FakeObject>());
            FakeObject* object = All.back().get();
            object->Offset = List.size();
            object->LastUpdate = Pass.Now();
            object->AddedAt = Pass.Now();
            object->Listed = true;
            List.push_back(object);
            return object;
        }

        void Remove(FakeObject* object)
        {
            List.back()->Offset = object->Offset;
            List[object->Offset] = List.back();
            List.pop_back();
            object->Listed = false;
        }

        template<class OnUpdate>
        std::size_t Tick(uint32 diff, bool fullTick, OnUpdate onUpdate)
        {
            std::size_t updated = 0;
            Pass.BeginTick(diff, fullTick, List.size());
            std::size_t index = 0;
            while (Pass.Next(List.size(), index))
            {
                FakeObject* object = List.at(index);
                if (Pass.IsUpdatedInPass(object->LastUpdate))
                    continue;

                object->Received += Pass.GetElapsed(object->LastUpdate);
                object->LastUpdate = Pass.Now();
                ++object->Updates;
                ++object->UpdatesInPass;
                ++updated;
                onUpdate(object);
            }
            return updated;
        }

        std::size_t Tick(uint32 diff, bool fullTick)
        {
            return Tick(diff, fullTick, [](FakeObject*) { });
        }
    };
}

TEST(ObjectUpdatePassTest, SplitsTheListOverThreeTicks)
{
    FakeMap map;
    for (uint32 i = 0; i < 10; ++i)
        map.Add();

    EXPECT_EQ(map.Tick(80, true), 4u);
    EXPECT_EQ(map.Tick(80, false), 3u);
    EXPECT_EQ(map.Tick(80, false), 3u);

    for (FakeObject const* object : map.List)
        EXPECT_EQ(object->Updates, 1u);
}

TEST(ObjectUpdatePassTest, StartsAPassOnlyOnAFullTick)
{
    FakeMap map;
    for (uint32 i = 0; i < 6; ++i)
        map.Add();

    EXPECT_EQ(map.Tick(1, false), 0u);
    EXPECT_EQ(map.Tick(1, true), 2u);
    EXPECT_EQ(map.Tick(1, false), 2u);
    EXPECT_EQ(map.Tick(1, false), 2u);
    EXPECT_EQ(map.Tick(1, false), 0u);
    EXPECT_EQ(map.Tick(1, true), 2u);
}

TEST(ObjectUpdatePassTest, HandlesSmallAndEmptyLists)
{
    FakeMap map;
    EXPECT_EQ(map.Tick(50, true), 0u);
    EXPECT_EQ(map.Tick(50, false), 0u);

    FakeObject const* object = map.Add();
    EXPECT_EQ(map.Tick(50, false), 0u);
    EXPECT_EQ(map.Tick(50, true), 1u);
    EXPECT_EQ(map.Tick(50, false), 0u);
    EXPECT_EQ(map.Tick(50, false), 0u);
    EXPECT_EQ(object->Received, 100u);
}

// Spawns and removals between and during the updates: every object that stays gets one update per pass and its whole time.
TEST(ObjectUpdatePassTest, KeepsEveryObjectAndAllItsTime)
{
    std::mt19937 random(20261222);
    auto roll = [&random](uint32 max) { return static_cast<uint32>(random() % max); };

    FakeMap map;
    // close to the wrap of the 32-bit clock, so the run crosses it
    map.Pass.BeginTick(0xFFFFFFFFu - 100000u, false, 0);
    for (uint32 i = 0; i < 2000; ++i)
        map.Add();

    for (uint32 pass = 0; pass < 2000; ++pass)
    {
        std::vector<FakeObject*> const before = map.List;
        for (FakeObject* object : before)
            object->UpdatesInPass = 0;

        for (uint32 tick = 0; tick < DarkChaos::ObjectUpdatePass::PASS_TICKS; ++tick)
        {
            for (uint32 i = roll(6); i; --i)
                map.Add();
            for (uint32 i = roll(6); i && !map.List.empty(); --i)
                map.Remove(map.List[roll(uint32(map.List.size()))]);

            // now and then a burst, as the check every 30 s removes many at once
            if (!roll(50))
                for (uint32 i = roll(800); i && map.List.size() > 100; --i)
                    map.Remove(map.List[roll(uint32(map.List.size()))]);
            if (!roll(50))
                for (uint32 i = roll(800); i; --i)
                    map.Add();

            map.Tick(20 + roll(200), !tick, [&](FakeObject* updated)
            {
                if (!roll(100))
                    map.Remove(updated);
                if (!roll(100) && !map.List.empty())
                    map.Remove(map.List[roll(uint32(map.List.size()))]);
                if (!roll(100))
                    map.Add();
            });
        }

        for (FakeObject const* object : before)
        {
            if (object->Listed)
                ASSERT_EQ(object->UpdatesInPass, 1u) << "pass " << pass;
            ASSERT_LE(object->UpdatesInPass, 1u) << "pass " << pass;
        }
    }

    for (std::unique_ptr<FakeObject> const& object : map.All)
        ASSERT_EQ(uint32(object->Received), object->LastUpdate - object->AddedAt);
}
