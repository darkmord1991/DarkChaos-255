/*
 * Dark Chaos - what a pet rolls (PetRolls.h) and the roll that stays the same for a bot's pet (StableRoll.h)
 *
 * Both headers need nothing but Define.h, so this file also compiles alone with Google Test.
 */

#include "PetRolls.h"
#include "StableRoll.h"
#include "gtest/gtest.h"
#include <map>

using namespace DarkChaos;
using namespace DarkChaos::PetRolls;

namespace
{
    std::vector<Quirk> const Quirks =
    {
        { 1, WEIGHT_COMMON, 0 }, { 2, WEIGHT_COMMON, 0 }, { 3, WEIGHT_COMMON, 0 },
        { 4, WEIGHT_UNCOMMON, 0 }, { 5, WEIGHT_UNCOMMON, 0 },
        { 6, WEIGHT_RARE, 0 }
    };
}

TEST(StableRollTest, SameInputSameRoll)
{
    static_assert(StableRoll(4711, 299) == StableRoll(4711, 299));
    EXPECT_NE(StableRoll(4711, 299), StableRoll(4712, 299));
    EXPECT_NE(StableRoll(4711, 299), StableRoll(4711, 300));
}

// Every hunter bot's GUID ends in the same digit, and all of them have the same salt
TEST(StableRollTest, SpreadsGuidsThatAreEvenlySpaced)
{
    std::map<uint32, uint32> natures;
    for (uint32 bot = 0; bot < 12000; ++bot)
        ++natures[StableRoll(1000006 + bot * 10, 299) % 12];

    ASSERT_EQ(natures.size(), 12u);
    for (auto const& [nature, count] : natures)
        EXPECT_NEAR(count, 1000, 130) << "nature " << nature;
}

TEST(PetRollsTest, SizesStayInTheirRange)
{
    std::map<uint8, uint32> sizes;
    for (uint32 roll = 0; roll < 100 * 21 * 10; ++roll)
        ++sizes[GetSizePct(roll)];

    EXPECT_EQ(sizes[RUNT_SIZE_PCT], 630u);      // 3 of 100
    EXPECT_EQ(sizes[GIANT_SIZE_PCT], 630u);
    EXPECT_EQ(sizes.size(), 21u + 2u);
    for (uint32 size = MIN_SIZE_PCT; size <= MAX_SIZE_PCT; ++size)
        EXPECT_EQ(sizes[size], 940u) << "size " << size;
}

TEST(PetRollsTest, FavouriteFoodIsSomethingItEats)
{
    static_assert(PickFavouriteFood(0, 5) == 0);

    std::map<uint8, uint32> foods;
    for (uint32 roll = 0; roll < 6000; ++roll)
        ++foods[PickFavouriteFood(35, roll)];   // a fox: meat, fish, fruit

    ASSERT_EQ(foods.size(), 3u);
    for (uint8 food : { 1, 2, 6 })
        EXPECT_EQ(foods[food], 2000u) << "food " << uint32(food);

    // Bits above the six kinds of food are no food (a shale spider has 195)
    for (uint32 roll = 0; roll < 100; ++roll)
        EXPECT_LE(PickFavouriteFood(195, roll), 2);
}

// A wolf eats only meat: it likes one of the five others best
TEST(PetRollsTest, FavouriteFoodOfAFamilyWithOneKind)
{
    std::map<uint8, uint32> foods;
    for (uint32 roll = 0; roll < 5000; ++roll)
        ++foods[PickFavouriteFood(1, roll)];

    EXPECT_EQ(foods.size(), 5u);
    EXPECT_EQ(foods.count(1), 0u);
    EXPECT_EQ(foods.count(0), 0u);
}

TEST(PetRollsTest, VariantsComeByTheirWeight)
{
    std::vector<Variant> const variants = { { 1, 25, 118, 0 }, { 2, 35, 110, 0 }, { 3, 40, 85, 0 } };
    std::map<uint8, uint32> picked;
    for (uint32 roll = 0; roll < 1000; ++roll)
        ++picked[PickVariant(variants, roll)];

    EXPECT_EQ(picked.size(), 3u);
    EXPECT_EQ(picked[1], 250u);
    EXPECT_EQ(picked[2], 350u);
    EXPECT_EQ(picked[3], 400u);
    EXPECT_EQ(PickVariant({}, 7), 0);
    EXPECT_EQ(PickVariant({ { 1, 0, 118, 0 } }, 7), 0);
}

TEST(PetRollsTest, AVariantHasNoCommonQuirk)
{
    std::map<uint8, uint32> weights;
    for (uint32 roll = 0; roll < 4000; ++roll)
        ++weights[GetQuirkWeight(GetUncommonRarityRoll(roll))];

    EXPECT_EQ(weights.count(WEIGHT_COMMON), 0u);
    EXPECT_EQ(weights[WEIGHT_UNCOMMON], 3000u);
    EXPECT_EQ(weights[WEIGHT_RARE], 1000u);
}

TEST(PetRollsTest, QuirksComeInTheirRarity)
{
    std::map<uint8, uint32> weights;
    for (uint32 pet = 0; pet < 100000; ++pet)
    {
        uint8 const id = PickQuirk(Quirks, StableRoll(pet, 1), StableRoll(pet, 2));
        ASSERT_GE(id, 1);
        ASSERT_LE(id, Quirks.size());
        ++weights[Quirks[id - 1].Weight];
    }

    EXPECT_NEAR(weights[WEIGHT_COMMON], 60000, 1000);
    EXPECT_NEAR(weights[WEIGHT_UNCOMMON], 30000, 1000);
    EXPECT_NEAR(weights[WEIGHT_RARE], 10000, 1000);
}

TEST(PetRollsTest, NeverTheQuirkItHas)
{
    for (uint32 pet = 0; pet < 10000; ++pet)
    {
        uint8 const id = PickQuirk(Quirks, StableRoll(pet, 1), StableRoll(pet, 2), 2, 6);
        EXPECT_NE(id, 2);
        EXPECT_NE(id, 6);
        EXPECT_NE(id, 0);
    }
}

TEST(PetRollsTest, TakesAnotherRarityWhenOneIsUsedUp)
{
    // 95 is a rare one, and the only rare quirk is taken
    static_assert(GetQuirkWeight(95) == WEIGHT_RARE);
    uint8 const id = PickQuirk(Quirks, 95, 3, 6);
    EXPECT_GE(id, 1);
    EXPECT_LE(id, 5);

    EXPECT_EQ(PickQuirk({}, 0, 0), 0);
    EXPECT_EQ(PickQuirk({ { 7, WEIGHT_COMMON, 0 } }, 0, 0, 7), 0);
}

TEST(PetRollsTest, BondLevelsByPoints)
{
    std::vector<uint32> const needed = { 30, 80, 200 };
    EXPECT_EQ(GetBondLevel(needed, 0), 0);
    EXPECT_EQ(GetBondLevel(needed, 29), 0);
    EXPECT_EQ(GetBondLevel(needed, 30), 1);
    EXPECT_EQ(GetBondLevel(needed, 199), 2);
    EXPECT_EQ(GetBondLevel(needed, 200), 3);
    EXPECT_EQ(GetBondLevel(needed, 4000000000u), 3);
    EXPECT_EQ(GetBondLevel({}, 100), 0);
}

TEST(PetRollsTest, TheFirstAutocastHasTheLowestPriority)
{
    EXPECT_EQ(GetFirstAutocast({}), 0);
    EXPECT_EQ(GetFirstAutocast({ { 61684, 61684, 91 } }), 61684);
    EXPECT_EQ(GetFirstAutocast({ { 970401, 970401, 26 }, { 16827, 52472, 10 }, { 970302, 970302, 20 } }), 52472);
    // Of the same priority the lower first rank, in whatever order they come
    EXPECT_EQ(GetFirstAutocast({ { 200, 201, 10 }, { 100, 109, 10 } }), 109);
}

TEST(PetRollsTest, ABotUsesAnyAutocastButNoneThatOnlyMakesFaster)
{
    std::vector<Autocast> const spells = { { 50, 55, 20 }, { 61684, 61684, 91 }, { 10, 17, 10 }, { 30, 30, 26 } };
    std::vector<Autocast> const reversed(spells.rbegin(), spells.rend());
    std::map<uint32, uint32> picked;
    for (uint32 roll = 0; roll < 300; ++roll)
    {
        uint32 const spell = PickAutocast(spells, roll);
        EXPECT_EQ(PickAutocast(reversed, roll), spell);
        ++picked[spell];
    }

    EXPECT_EQ(picked, (std::map<uint32, uint32>{ { 17, 100 }, { 55, 100 }, { 30, 100 } }));

    // With nothing else it takes that one
    EXPECT_EQ(PickAutocast({ { 61684, 61684, 91 }, { 23145, 23145, 92 } }, 1), 61684);
    EXPECT_EQ(PickAutocast({}, 1), 0);
}

TEST(PetRollsTest, BondLevelOfABotFollowsItsLevel)
{
    EXPECT_EQ(GetBondLevelOfBot(24), 0);
    EXPECT_EQ(GetBondLevelOfBot(25), 1);
    EXPECT_EQ(GetBondLevelOfBot(80), 3);
    EXPECT_EQ(GetBondLevelOfBot(249), 9);
    EXPECT_EQ(GetBondLevelOfBot(250), 10);
    EXPECT_EQ(GetBondLevelOfBot(255), 10);
}
