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

// Relative include, like HLBGAffixTest: the DC scripts directory is not on the test include path.
#include "../../../../server/scripts/DC/HinterlandBG/hlbg_rating.h"
#include "gtest/gtest.h"

using HinterlandBGRating::RatingChange;

TEST(HLBGRatingTest, EvenTeamsMoveHalfTheKFactor)
{
    EXPECT_EQ(RatingChange(1200, 1200, 1.0f), 16);
    EXPECT_EQ(RatingChange(1200, 1200, 0.0f), -16);
    EXPECT_EQ(RatingChange(1200, 1200, 0.5f), 0);
}

TEST(HLBGRatingTest, AnUpsetPaysMoreThanTheExpectedResult)
{
    // 1000 beating a 1400 team was expected about 9% of the time.
    EXPECT_EQ(RatingChange(1000, 1400, 1.0f), 29);
    EXPECT_EQ(RatingChange(1400, 1000, 1.0f), 3);
    EXPECT_EQ(RatingChange(1400, 1000, 0.0f), -29);
}

TEST(HLBGRatingTest, ChangesStayWithinTheKFactor)
{
    EXPECT_LE(RatingChange(0, 3000, 1.0f), 32);
    EXPECT_GE(RatingChange(3000, 0, 0.0f), -32);
}
