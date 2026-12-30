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

#include "MapGuidGenerator.h"
#include "MapLayer.h"
#include "gtest/gtest.h"
#include <algorithm>
#include <vector>

namespace
{
    using Counters = std::vector<ObjectGuid::LowType>;

    Counters Take(MapGuidGenerator& generator, std::size_t count)
    {
        Counters counters;
        for (std::size_t i = 0; i < count; ++i)
            counters.push_back(generator.Generate());

        return counters;
    }

    TEST(MapGuidGeneratorTest, CountsThroughItsRange)
    {
        MapGuidGenerator generator(HighGuid::Unit, 11, 15, [] { return Counters{}; });
        EXPECT_EQ(Take(generator, 5), (Counters{ 11, 12, 13, 14, 15 }));
        EXPECT_EQ(generator.GetRounds(), 0u);
        EXPECT_FLOAT_EQ(generator.GetUse(), 1.0f);
    }

    TEST(MapGuidGeneratorTest, StartsAgainInItsRange)
    {
        MapGuidGenerator generator(HighGuid::Unit, 11, 13, [] { return Counters{}; });
        EXPECT_EQ(Take(generator, 7), (Counters{ 11, 12, 13, 11, 12, 13, 11 }));
        EXPECT_EQ(generator.GetRounds(), 2u);
    }

    TEST(MapGuidGeneratorTest, LeavesOutWhatIsInUse)
    {
        // Not sorted, one twice, two of another range
        MapGuidGenerator generator(HighGuid::Unit, 11, 18, [] { return Counters{ 15, 11, 12, 12, 18, 3, 40 }; });
        Take(generator, 8);
        EXPECT_EQ(Take(generator, 4), (Counters{ 13, 14, 16, 17 }));
        EXPECT_EQ(generator.GetRounds(), 1u);
    }

    TEST(MapGuidGeneratorTest, AsksAnewInEveryRound)
    {
        Counters used;
        MapGuidGenerator generator(HighGuid::GameObject, 1, 4, [&used] { return used; });
        Take(generator, 4);
        used = { 2 };
        EXPECT_EQ(Take(generator, 3), (Counters{ 1, 3, 4 }));
        used = { 1, 4 };
        EXPECT_EQ(Take(generator, 2), (Counters{ 2, 3 }));
    }

    TEST(MapGuidGeneratorTest, TheEndOfTheRangeMayBeInUse)
    {
        MapGuidGenerator generator(HighGuid::Unit, 1, 6, [] { return Counters{ 5, 6 }; });
        Take(generator, 6);
        EXPECT_EQ(Take(generator, 6), (Counters{ 1, 2, 3, 4, 1, 2 }));
        EXPECT_EQ(generator.GetRounds(), 2u);
    }

    TEST(MapGuidGeneratorTest, NothingInUseIsEverHandedOut)
    {
        // A small world: 60 objects live in a range of 200, the oldest one goes when a new one comes.
        std::vector<ObjectGuid::LowType> living;
        MapGuidGenerator generator(HighGuid::Unit, 1, 200, [&living] { return living; });
        for (uint32 i = 0; i < 5000; ++i)
        {
            ObjectGuid::LowType const counter = generator.Generate();
            ASSERT_TRUE(std::find(living.begin(), living.end(), counter) == living.end()) << i;
            ASSERT_LE(counter, 200u);

            // Every seventh object stays for good until 40 of them do.
            bool const stays = i % 7 == 0 && i < 280;
            if (living.size() >= 60 && !stays)
                living.erase(living.begin() + 40);

            living.insert(stays ? living.begin() : living.end(), counter);
        }
    }

    TEST(MapGuidGeneratorTest, LastLayerStaysBelowTheEnd)
    {
        using namespace DarkChaos::MapLayer;
        for (HighGuid high : { HighGuid::Unit, HighGuid::GameObject, HighGuid::DynamicObject })
        {
            uint32 const maxCounter = ObjectGuid::GetMaxCounter(high);
            uint32 const first = FirstGuid(MAX_LAYERS - 1, maxCounter);
            uint32 const last = first + GuidRangeSize(maxCounter) - 1;
            EXPECT_LT(last, maxCounter);

            MapGuidGenerator generator(high, last - 1, last, [] { return Counters{}; });
            EXPECT_EQ(Take(generator, 3), (Counters{ last - 1, last, last - 1 }));
        }
    }
}
