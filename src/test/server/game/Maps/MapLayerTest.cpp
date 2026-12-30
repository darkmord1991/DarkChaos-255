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

#include "MapLayer.h"
#include "ObjectGuid.h"
#include "gtest/gtest.h"
#include <map>
#include <string>

namespace
{
    using namespace DarkChaos::MapLayer;

    TEST(MapLayerTest, FirstLayerIsTheMapItself)
    {
        EXPECT_EQ(ToInstanceId(0), 0u);
        EXPECT_FALSE(IsLayerId(0));
        EXPECT_EQ(ToLayer(0), 0u);
    }

    TEST(MapLayerTest, NumberSurvivesTheInstanceId)
    {
        for (uint32 layer = 0; layer < MAX_LAYERS; ++layer)
            EXPECT_EQ(ToLayer(ToInstanceId(layer)), layer);

        for (uint32 layer = 1; layer < MAX_LAYERS; ++layer)
            EXPECT_TRUE(IsLayerId(ToInstanceId(layer)));
    }

    TEST(MapLayerTest, OrdinaryInstanceIsNoLayer)
    {
        EXPECT_FALSE(IsLayerId(4711));
        EXPECT_FALSE(IsLayerId(INSTANCE_ID_BASE));
        EXPECT_EQ(ToLayer(4711), 0u);
        EXPECT_EQ(WithoutLayer(4711), 4711u);
        EXPECT_EQ(WithoutLayer(ToInstanceId(2)), 0u);
    }

    TEST(MapLayerTest, GuidRangesDoNotTouch)
    {
        for (HighGuid high : { HighGuid::Unit, HighGuid::GameObject, HighGuid::DynamicObject })
        {
            uint32 const maxCounter = ObjectGuid::GetMaxCounter(high);
            EXPECT_EQ(FirstGuid(0, maxCounter), 1u);
            for (uint32 layer = 1; layer < MAX_LAYERS; ++layer)
                EXPECT_EQ(FirstGuid(layer, maxCounter), FirstGuid(layer - 1, maxCounter) + GuidRangeSize(maxCounter));

            EXPECT_LE(FirstGuid(MAX_LAYERS - 1, maxCounter) + GuidRangeSize(maxCounter) - 1, maxCounter);
        }
    }

    TEST(MapLayerTest, ReadsTheMapList)
    {
        std::string errors;
        std::map<uint32, uint32> const maps = ParseMaps(" 750:4, 752 : 2 ,", errors);

        EXPECT_EQ(maps, (std::map<uint32, uint32>{ { 750, 4 }, { 752, 2 } }));
        EXPECT_TRUE(errors.empty()) << errors;
    }

    TEST(MapLayerTest, EmptyListHasNoMaps)
    {
        std::string errors;
        EXPECT_TRUE(ParseMaps("", errors).empty());
        EXPECT_TRUE(errors.empty()) << errors;
    }

    TEST(MapLayerTest, NamesWhatItCannotRead)
    {
        std::string errors;
        std::map<uint32, uint32> const maps = ParseMaps("750,751:0,752:5,x:2,753:2,753:3,870:-1", errors);

        EXPECT_EQ(maps, (std::map<uint32, uint32>{ { 753, 2 } }));
        EXPECT_EQ(errors, "750, 751:0, 752:5, x:2, 753:3, 870:-1");
    }
}
