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

#include "MapLayerPolicy.h"
#include "gtest/gtest.h"
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace
{
    using namespace DarkChaos::MapLayer;

    // Tables of layers read as { real players, bots }.
    using Layers = std::vector<Population>;

    Limits const LIMITS;    // open 1300, hard 1500, real 1200, target 900

    TEST(MapLayerPolicyTest, OneLayerUntilTheLimit)
    {
        EXPECT_EQ(GetWantedChange(Layers{ { 0, 1300 } }, 4, LIMITS), Change::None);
        EXPECT_EQ(GetWantedChange(Layers{ { 0, 1301 } }, 4, LIMITS), Change::Open);
        EXPECT_EQ(GetWantedChange(Layers{ { 1, 1300 } }, 4, LIMITS), Change::Open);
        EXPECT_EQ(GetWantedChange(Layers{ { 0, 1500 } }, 4, LIMITS), Change::OpenNow);
    }

    TEST(MapLayerPolicyTest, RealPlayersOpenALayerAtOnce)
    {
        EXPECT_EQ(GetWantedChange(Layers{ { 1200, 0 } }, 4, LIMITS), Change::None);
        EXPECT_EQ(GetWantedChange(Layers{ { 1201, 0 } }, 4, LIMITS), Change::OpenNow);
        EXPECT_EQ(GetWantedChange(Layers{ { 1200, 0 }, { 1200, 0 } }, 4, LIMITS), Change::None);
    }

    TEST(MapLayerPolicyTest, LimitHoldsForAllOpenLayersTogether)
    {
        EXPECT_EQ(GetWantedChange(Layers{ { 0, 1300 }, { 0, 1300 } }, 4, LIMITS), Change::None);
        EXPECT_EQ(GetWantedChange(Layers{ { 0, 1200 }, { 0, 1401 } }, 4, LIMITS), Change::Open);
        EXPECT_EQ(GetWantedChange(Layers{ { 0, 1600 }, { 0, 1400 } }, 4, LIMITS), Change::OpenNow);
    }

    TEST(MapLayerPolicyTest, NeverMoreThanAllowed)
    {
        EXPECT_EQ(GetWantedChange(Layers{ { 0, 5000 } }, 1, LIMITS), Change::None);
        EXPECT_EQ(GetWantedChange(Layers{ { 0, 2500 }, { 0, 2500 } }, 2, LIMITS), Change::None);
    }

    TEST(MapLayerPolicyTest, ClosesWhenTheOthersHaveRoom)
    {
        EXPECT_EQ(GetWantedChange(Layers{ { 0, 500 }, { 0, 401 } }, 4, LIMITS), Change::None);
        EXPECT_EQ(GetWantedChange(Layers{ { 0, 500 }, { 0, 400 } }, 4, LIMITS), Change::Close);
        EXPECT_EQ(GetWantedChange(Layers{ { 0, 600 }, { 0, 600 }, { 0, 600 } }, 4, LIMITS), Change::Close);
        EXPECT_EQ(GetWantedChange(Layers{ { 0, 0 } }, 4, LIMITS), Change::None);
    }

    // Real players get a notice and time (MapLayerMgr), so they do not keep a layer open.
    TEST(MapLayerPolicyTest, LayerWithARealPlayerClosesToo)
    {
        EXPECT_EQ(GetWantedChange(Layers{ { 0, 100 }, { 1, 0 } }, 4, LIMITS), Change::Close);
        EXPECT_EQ(GetWantedChange(Layers{ { 1, 100 }, { 0, 0 } }, 4, LIMITS), Change::Close);
    }

    TEST(MapLayerPolicyTest, SlowMapGetsALowerTarget)
    {
        EXPECT_EQ(LowerTarget(LIMITS, 0).target, 900u);
        EXPECT_EQ(LowerTarget(LIMITS, 1000).target, 800u);
        EXPECT_EQ(LowerTarget(LIMITS, 5000).target, 900u);
        EXPECT_EQ(LowerTarget(LIMITS, 1).target, 1u);
        EXPECT_EQ(LowerTarget(LIMITS, 1000).openAt, LIMITS.openAt);
    }

    // The layer that a slow map got must not close again as soon as it is there.
    TEST(MapLayerPolicyTest, SlowMapKeepsItsNewLayer)
    {
        Limits const limits = LowerTarget(LIMITS, 850);
        EXPECT_EQ(GetWantedChange(Layers{ { 0, 850 }, { 0, 0 } }, 4, LIMITS), Change::Close);
        EXPECT_EQ(GetWantedChange(Layers{ { 0, 850 }, { 0, 0 } }, 4, limits), Change::None);
        EXPECT_EQ(GetWantedChange(Layers{ { 0, 340 }, { 0, 340 } }, 4, limits), Change::Close);
        EXPECT_GT(850u, GetStartOfMoves(GetGoal(850, 2)));  // so bots go to the new one
    }

    TEST(MapLayerPolicyTest, SlowMinutesHaveToBeInARow)
    {
        SlowWatch watch;
        for (int i = 0; i < 4; ++i)
            watch.AddMinute(21.0f, 21.0f, 50.0f, 20.0f);
        EXPECT_EQ(watch.GetSlowMinutes(), 4u);

        watch.AddMinute(19.9f, 19.9f, 50.0f, 20.0f);
        EXPECT_EQ(watch.GetSlowMinutes(), 0u);

        watch.AddMinute(20.0f, 20.0f, 50.0f, 20.0f);
        EXPECT_EQ(watch.GetSlowMinutes(), 1u);
        watch.Reset();
        EXPECT_EQ(watch.GetSlowMinutes(), 0u);
    }

    TEST(MapLayerPolicyTest, SlowerMapComesFirst)
    {
        SlowWatch watch;
        watch.AddMinute(21.0f, 30.0f, 50.0f, 20.0f);
        EXPECT_EQ(watch.GetSlowMinutes(), 0u);
        watch.AddMinute(28.0f, 30.0f, 50.0f, 20.0f);
        EXPECT_EQ(watch.GetSlowMinutes(), 1u);
    }

    TEST(MapLayerPolicyTest, BackupIsNoReasonForALayer)
    {
        SlowWatch watch;
        for (int i = 0; i < 10; ++i)
            watch.AddMinute(12.0f, 12.0f, 50.0f, 20.0f);

        watch.AddMinute(30.0f, 30.0f, 120.0f, 20.0f);
        EXPECT_EQ(watch.GetSlowMinutes(), 0u);
        watch.AddMinute(30.0f, 30.0f, 52.0f, 20.0f);
        EXPECT_EQ(watch.GetSlowMinutes(), 1u);
    }

    TEST(MapLayerPolicyTest, NoLimitForTheTickMeansNever)
    {
        SlowWatch watch;
        watch.AddMinute(500.0f, 500.0f, 50.0f, 0.0f);
        EXPECT_EQ(watch.GetSlowMinutes(), 0u);
    }

    // What one layer opens at must not be what two close at.
    TEST(MapLayerPolicyTest, OpeningIsNotFollowedByClosing)
    {
        for (uint32 active = 1; active < 4; ++active)
        {
            uint32 const all = active * LIMITS.openAt + 1;
            Layers after(active + 1, Population{ 0, all / (active + 1) });
            EXPECT_EQ(GetWantedChange(after, 4, LIMITS), Change::None) << active;
        }
    }

    TEST(MapLayerPolicyTest, BotTakesTheEmptiest)
    {
        EXPECT_EQ(ChooseForBot({ 10 }), 0u);
        EXPECT_EQ(ChooseForBot({ 10, 5, 7 }), 1u);
        EXPECT_EQ(ChooseForBot({ 5, 5 }), 0u);
    }

    TEST(MapLayerPolicyTest, BotThatMakesRoomGoesElsewhere)
    {
        EXPECT_EQ(ChooseForBot({ 5, 10, 7 }, 0), 2u);
        EXPECT_EQ(ChooseForBot({ 5, 1, 7 }, 1), 0u);
        EXPECT_EQ(ChooseForBot({ 5 }, 0), 0u);
        EXPECT_EQ(ChooseForBot({ 5, 3 }, 2), 1u);   // from a closed layer
    }

    TEST(MapLayerPolicyTest, RealPlayersShareTheFirstLayer)
    {
        EXPECT_EQ(ChooseForRealPlayer(Layers{ { 1199, 200 }, { 0, 1400 } }, LIMITS), 0u);
        EXPECT_EQ(ChooseForRealPlayer(Layers{ { 1200, 200 }, { 0, 1400 } }, LIMITS), 1u);
        EXPECT_EQ(ChooseForRealPlayer(Layers{ { 1300, 0 }, { 1250, 0 } }, LIMITS), 1u);
    }

    // Bots cannot make them equal any more, so the next real players do.
    TEST(MapLayerPolicyTest, RealPlayersFillNoLayerBeyondAnEvenShare)
    {
        EXPECT_EQ(ChooseForRealPlayer(Layers{ { 999, 1 }, { 0, 1000 } }, LIMITS), 0u);
        EXPECT_EQ(ChooseForRealPlayer(Layers{ { 1000, 0 }, { 0, 1000 } }, LIMITS), 1u);
        EXPECT_EQ(ChooseForRealPlayer(Layers{ { 1000, 0 }, { 1000, 0 }, { 0, 1000 } }, LIMITS), 2u);
    }

    TEST(MapLayerPolicyTest, FewRealPlayersStayTogether)
    {
        EXPECT_EQ(ChooseForRealPlayer(Layers{ { 3, 0 }, { 0, 0 } }, LIMITS), 0u);
        EXPECT_EQ(ChooseForRealPlayer(Layers{ { 900, 0 }, { 0, 0 } }, LIMITS), 0u);
        EXPECT_EQ(ChooseForRealPlayer(Layers{ { 0, 0 } }, LIMITS), 0u);
    }

    TEST(MapLayerPolicyTest, BotsDoNotPushRealPlayersAway)
    {
        EXPECT_EQ(ChooseForRealPlayer(Layers{ { 1, 5000 }, { 0, 0 } }, LIMITS), 0u);
    }

    TEST(MapLayerPolicyTest, GoalIsAnEvenShare)
    {
        EXPECT_EQ(GetGoal(1400, 2), 700u);
        EXPECT_EQ(GetGoal(2501, 2), 1251u);
        EXPECT_EQ(GetGoal(5000, 4), 1250u);
    }

    // Nobody is moved for a few players more, also on a map with few of them.
    TEST(MapLayerPolicyTest, MovesBeginAboveTheShare)
    {
        EXPECT_EQ(GetStartOfMoves(0), 10u);
        EXPECT_EQ(GetStartOfMoves(200), 210u);
        EXPECT_EQ(GetStartOfMoves(1000), 1050u);
    }

    TEST(MapLayerPolicyTest, LargeGroupDoesNotGoToAndFro)
    {
        EXPECT_FALSE(MakesEven(263, 237, 40));
        EXPECT_FALSE(MakesEven(237, 263, 1));
        EXPECT_FALSE(MakesEven(101, 100, 1));
        EXPECT_TRUE(MakesEven(102, 100, 1));

        // The fuller one always gets less full, so it ends.
        for (uint32 players = 1; players < 60; ++players)
        {
            uint32 from = 400;
            uint32 to = 0;
            uint32 moves = 0;
            for (; MakesEven(from, to, players); ++moves)
            {
                from -= players;
                to += players;
                if (from < to)
                    std::swap(from, to);
            }

            EXPECT_LE(moves, 400u / players) << players;
        }
    }

    // A new layer of a map that opened it at 2000 is filled up to the same number.
    TEST(MapLayerPolicyTest, NewLayerGetsAnEvenShare)
    {
        uint32 const goal = GetGoal(2001, 2);
        EXPECT_GT(2001u, GetStartOfMoves(goal));
        EXPECT_LE(2001u - goal, goal);
        EXPECT_LE(goal - (2001u - goal), 1u);
    }

    // With every layer at the goal at most, nobody has to go for ever.
    TEST(MapLayerPolicyTest, GoalLeavesRoomForAll)
    {
        for (uint32 active = 1; active <= 4; ++active)
            for (uint32 all = 0; all < 6000; all += 7)
                EXPECT_GE(GetGoal(all, active) * active, all);
    }

    TEST(MapLayerPolicyTest, GroupGoesWhereMostRealPlayersAre)
    {
        EXPECT_EQ(ChooseGroupLayer({ { 0, true, true }, { 1, true, false }, { 1, true, false } }), 1u);
        EXPECT_EQ(ChooseGroupLayer({ { 0, true, false }, { 1, true, true } }), 1u);
        EXPECT_EQ(ChooseGroupLayer({ { 2, true, false }, { 1, true, false } }), 1u);
    }

    TEST(MapLayerPolicyTest, BotsDecideNothingForPeople)
    {
        EXPECT_EQ(ChooseGroupLayer({ { 0, false, true }, { 0, false, false }, { 2, true, false } }), 2u);
        EXPECT_EQ(ChooseGroupLayer({ { 1, false, true }, { 0, true, false }, { 1, true, false } }), 0u);
    }

    TEST(MapLayerPolicyTest, GroupOfBotsFollowsItsLeader)
    {
        EXPECT_EQ(ChooseGroupLayer({ { 0, false, false }, { 0, false, false }, { 3, false, true } }), 3u);
        EXPECT_EQ(ChooseGroupLayer({ { 1, false, false }, { 0, false, false } }), 1u);
    }

    TEST(MapLayerPolicyTest, HopsWaitLongerAndLonger)
    {
        std::vector<uint32> const steps = { 1, 2, 5, 10 };
        EXPECT_EQ(GetHopWait(steps, 0), 0min);
        EXPECT_EQ(GetHopWait(steps, 1), 1min);
        EXPECT_EQ(GetHopWait(steps, 4), 10min);
        EXPECT_EQ(GetHopWait(steps, 40), 10min);
        EXPECT_EQ(GetHopWait({}, 3), 0min);
    }

    TEST(MapLayerPolicyTest, PicksFromTheWholeList)
    {
        EXPECT_EQ(PickEvenly(10, 5), (std::vector<std::size_t>{ 0, 2, 4, 6, 8 }));
        EXPECT_EQ(PickEvenly(3, 9), (std::vector<std::size_t>{ 0, 1, 2 }));
        EXPECT_TRUE(PickEvenly(0, 5).empty());
        EXPECT_TRUE(PickEvenly(5, 0).empty());
    }

    TEST(MapLayerPolicyTest, ReadsLimitsOfSingleMaps)
    {
        std::string errors;
        std::map<uint32, Limits> const limits = ParseLimits("752:130:120, 750:2600:900", LIMITS, errors);

        EXPECT_TRUE(errors.empty()) << errors;
        ASSERT_EQ(limits.size(), 2u);
        EXPECT_EQ(limits.at(752).openAt, 130u);
        EXPECT_EQ(limits.at(752).target, 120u);
        EXPECT_EQ(limits.at(752).hardMax, 150u);
        EXPECT_EQ(limits.at(752).realPlayers, LIMITS.realPlayers);
        EXPECT_EQ(limits.at(750).hardMax, 3000u);
    }

    TEST(MapLayerPolicyTest, RefusesLimitsThatOpenAndCloseForEver)
    {
        std::string errors;
        EXPECT_TRUE(ParseLimits("752:100:150,750:100:0,751:100,x:1:1,870:5000:4000", LIMITS, errors).empty());
        EXPECT_EQ(errors, "752:100:150, 750:100:0, 751:100, x:1:1, 870:5000:4000");
    }

    TEST(MapLayerPolicyTest, ReadsNumbers)
    {
        std::string errors;
        EXPECT_EQ(ParseNumbers("1, 2,5,10", errors), (std::vector<uint32>{ 1, 2, 5, 10 }));
        EXPECT_TRUE(errors.empty()) << errors;
        EXPECT_EQ(ParseNumbers("1,x,3", errors), (std::vector<uint32>{ 1, 3 }));
        EXPECT_EQ(errors, "x");
    }
}
