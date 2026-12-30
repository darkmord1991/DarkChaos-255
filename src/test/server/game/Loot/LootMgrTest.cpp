/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by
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

#include "Define.h"
#include "Field.h"
#include "gtest/gtest.h"
#include "IntegrationTestFixture.h"
#include "ItemTemplate.h"
#include "LootMgr.h"
#include "ObjectMgr.h"
#include "QuestDef.h"
#include "SharedDefines.h"
#include "TestPlayer.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <memory>
#include <set>
#include <vector>

namespace
{
// Test ids chosen to avoid collisions with real data
constexpr uint32 TEST_REFERENCE_ID_A = 999001;
constexpr uint32 TEST_REFERENCE_ID_B = 999002;
constexpr uint32 TEST_MISSING_REFERENCE_ID = 999999;

constexpr uint32 TEST_COLLIDING_ID = 999101;
constexpr uint32 TEST_REF_QUEST_DIRECT_ID = 999102;
constexpr uint32 TEST_REF_QUEST_GROUPED_ID = 999103;
constexpr uint32 TEST_REF_NESTED_ID = 999104;

constexpr uint32 TEST_UNGROUPED_COLLIDING_LOOT = 999110;
constexpr uint32 TEST_UNGROUPED_REF_QUEST_LOOT = 999111;
constexpr uint32 TEST_EXPLICIT_GROUP_COLLIDING_LOOT = 999112;
constexpr uint32 TEST_EXPLICIT_GROUP_REF_QUEST_LOOT = 999113;
constexpr uint32 TEST_EQUAL_GROUP_COLLIDING_LOOT = 999114;
constexpr uint32 TEST_EQUAL_GROUP_REF_QUEST_LOOT = 999115;

constexpr uint32 TEST_NORMAL_ITEM_ID = 999120;
constexpr uint32 TEST_COLLIDING_QUEST_ITEM_ID = 999121;
constexpr uint32 TEST_REF_QUEST_ITEM_ID = 999122;
constexpr uint32 TEST_QUEST_ID = 999130;

// quest_template columns the Quest constructor reads
constexpr std::size_t QUEST_TEMPLATE_FIELDS = 104;

class ReferenceQuestItemQuest : public Quest
{
public:
    explicit ReferenceQuestItemQuest(std::vector<::Field> fields = std::vector<::Field>(QUEST_TEMPLATE_FIELDS))
        : Quest(fields.data())
    {
        Id = TEST_QUEST_ID;
        RequiredItemId[0] = TEST_COLLIDING_QUEST_ITEM_ID;
        RequiredItemCount[0] = 1;
        RequiredItemId[1] = TEST_REF_QUEST_ITEM_ID;
        RequiredItemCount[1] = 1;
    }
};

// DarkChaos: ids for the comparison of random loot and random quest logs
constexpr uint32 TEST_RANDOM_ITEM_ID = 999200;
constexpr uint32 TEST_RANDOM_ITEMS = 60;
constexpr uint32 TEST_RANDOM_QUEST_ID = 999300;
constexpr uint32 TEST_RANDOM_QUESTS = 12;
constexpr uint32 TEST_RANDOM_REFERENCE_ID = 999400;
constexpr uint32 TEST_RANDOM_REFERENCES = 12;
constexpr uint32 TEST_RANDOM_LOOT_ID = 999500;
constexpr uint32 TEST_RANDOM_LOOTS = 40;
constexpr uint32 TEST_RANDOM_LOGS = 300;

// The same numbers in every run
class FixedRandom
{
public:
    uint32 Below(uint32 limit)
    {
        _state = _state * 6364136223846793005ull + 1442695040888963407ull;
        return uint32(_state >> 33) % limit;
    }

private:
    uint64 _state = 20261230;
};

class RandomItemQuest : public Quest
{
public:
    explicit RandomItemQuest(std::vector<::Field> fields = std::vector<::Field>(QUEST_TEMPLATE_FIELDS))
        : Quest(fields.data()) { }

    void Fill(uint32 id, FixedRandom& random)
    {
        Id = id;
        for (uint32 i = 0; i < QUEST_ITEM_OBJECTIVES_COUNT; ++i)
            if (!random.Below(4))
            {
                RequiredItemId[i] = TEST_RANDOM_ITEM_ID + random.Below(TEST_RANDOM_ITEMS);
                RequiredItemCount[i] = 1 + random.Below(5);
            }

        for (uint32 i = 0; i < QUEST_SOURCE_ITEM_IDS_COUNT; ++i)
            if (!random.Below(6))
            {
                ItemDrop[i] = TEST_RANDOM_ITEM_ID + random.Below(TEST_RANDOM_ITEMS);
                ItemDropQuantity[i] = random.Below(3);
            }
    }
};
}  // namespace

class LootTemplateCollectItemIdsTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        // A references B, and B references A, forming a cycle.
        LootTemplate* templateA = new LootTemplate();
        templateA->AddEntry(new LootStoreItem(500, 0, 100.0f, false, 1, 0, 1, 1));
        templateA->AddEntry(new LootStoreItem(0, TEST_REFERENCE_ID_B, 100.0f, false, 1, 0, 1, 1));
        LootTemplates_Reference.m_LootTemplates[TEST_REFERENCE_ID_A] = templateA;

        LootTemplate* templateB = new LootTemplate();
        templateB->AddEntry(new LootStoreItem(600, 0, 100.0f, false, 1, 0, 1, 1));
        templateB->AddEntry(new LootStoreItem(0, TEST_REFERENCE_ID_A, 100.0f, false, 1, 0, 1, 1));
        LootTemplates_Reference.m_LootTemplates[TEST_REFERENCE_ID_B] = templateB;
    }

    void TearDown() override
    {
        auto removeTemplate = [](uint32 lootId)
        {
            auto itr = LootTemplates_Reference.m_LootTemplates.find(lootId);
            if (itr == LootTemplates_Reference.m_LootTemplates.end())
                return;

            delete itr->second;
            LootTemplates_Reference.m_LootTemplates.erase(itr);
        };

        removeTemplate(TEST_REFERENCE_ID_A);
        removeTemplate(TEST_REFERENCE_ID_B);
    }
};

TEST_F(LootTemplateCollectItemIdsTest, CollectsEveryItemOnce)
{
    LootTemplate loot;

    loot.AddEntry(new LootStoreItem(100, 0, 100.0f, false, 1, 0, 1, 1));  // ungrouped
    loot.AddEntry(new LootStoreItem(200, 0, 100.0f, false, 1, 1, 1, 1));  // group 1, explicit chance
    loot.AddEntry(new LootStoreItem(300, 0, 0.0f, false, 1, 1, 1, 1));    // group 1, equal chanced
    loot.AddEntry(new LootStoreItem(400, 0, 50.0f, false, 1, 2, 1, 1));   // group 2
    loot.AddEntry(new LootStoreItem(100, 0, 100.0f, false, 1, 0, 1, 1));  // duplicate collapses

    std::set<uint32> itemIds;
    loot.CollectItemIds(itemIds);

    EXPECT_EQ(itemIds, (std::set<uint32>{100, 200, 300, 400}));
}

TEST_F(LootTemplateCollectItemIdsTest, AppendsWithoutClearing)
{
    LootTemplate loot;
    loot.AddEntry(new LootStoreItem(100, 0, 100.0f, false, 1, 0, 1, 1));

    std::set<uint32> itemIds{42};
    loot.CollectItemIds(itemIds);

    EXPECT_EQ(itemIds, (std::set<uint32>{42, 100}));
}

TEST_F(LootTemplateCollectItemIdsTest, CollectsGatedEntries)
{
    LootTemplate loot;
    loot.AddEntry(new LootStoreItem(700, 0, 100.0f, true, 2, 0, 1, 1));   // quest drop, loot mode 2
    loot.AddEntry(new LootStoreItem(800, 0, 100.0f, false, 4, 1, 1, 1));  // group, loot mode 4

    std::set<uint32> itemIds;
    loot.CollectItemIds(itemIds);

    EXPECT_EQ(itemIds, (std::set<uint32>{700, 800}));
}

TEST_F(LootTemplateCollectItemIdsTest, EmptyTemplate)
{
    LootTemplate loot;

    std::set<uint32> itemIds;
    loot.CollectItemIds(itemIds);

    EXPECT_TRUE(itemIds.empty());
}

TEST_F(LootTemplateCollectItemIdsTest, FollowsReferencesAndTerminatesOnCycles)
{
    LootTemplate loot;

    loot.AddEntry(new LootStoreItem(400, 0, 100.0f, false, 1, 0, 1, 1));
    loot.AddEntry(new LootStoreItem(0, TEST_REFERENCE_ID_A, 100.0f, false, 1, 0, 1, 1));

    std::set<uint32> itemIds;
    loot.CollectItemIds(itemIds);

    // A -> B -> A must terminate, collecting each referenced item once.
    EXPECT_EQ(itemIds, (std::set<uint32>{400, 500, 600}));
}

TEST_F(LootTemplateCollectItemIdsTest, IgnoresMissingReferences)
{
    LootTemplate loot;

    loot.AddEntry(new LootStoreItem(0, TEST_MISSING_REFERENCE_ID, 100.0f, false, 1, 0, 1, 1));

    std::set<uint32> itemIds;
    loot.CollectItemIds(itemIds);

    EXPECT_TRUE(itemIds.empty());
}

class LootQuestReferenceTest : public IntegrationTestFixture
{
protected:
    void SetUp() override
    {
        IntegrationTestFixture::SetUp();

        Store = std::make_unique<LootStore>("test_loot_template", "entry", false);

        // Same numeric ID holds a quest drop in Store, but only a normal drop in LootTemplates_Reference.
        auto* collidingStoreTemplate = new LootTemplate();
        collidingStoreTemplate->AddEntry(
            new LootStoreItem(TEST_COLLIDING_QUEST_ITEM_ID, 0, 100.0f, true, LOOT_MODE_DEFAULT, 0, 1, 1));
        Store->m_LootTemplates[TEST_COLLIDING_ID] = collidingStoreTemplate;

        auto* collidingRefTemplate = new LootTemplate();
        collidingRefTemplate->AddEntry(
            new LootStoreItem(TEST_NORMAL_ITEM_ID, 0, 100.0f, false, LOOT_MODE_DEFAULT, 0, 1, 1));
        AddReferenceTemplate(TEST_COLLIDING_ID, collidingRefTemplate);

        // Direct quest item inside a reference template.
        auto* directQuestRef = new LootTemplate();
        directQuestRef->AddEntry(
            new LootStoreItem(TEST_REF_QUEST_ITEM_ID, 0, 100.0f, true, LOOT_MODE_DEFAULT, 0, 1, 1));
        AddReferenceTemplate(TEST_REF_QUEST_DIRECT_ID, directQuestRef);

        // Grouped quest item inside a nested reference template.
        auto* groupedQuestRef = new LootTemplate();
        groupedQuestRef->AddEntry(
            new LootStoreItem(TEST_REF_QUEST_ITEM_ID, 0, 0.0f, true, LOOT_MODE_DEFAULT, 1, 1, 1));
        AddReferenceTemplate(TEST_REF_QUEST_GROUPED_ID, groupedQuestRef);

        auto* nestedRef = new LootTemplate();
        nestedRef->AddEntry(
            new LootStoreItem(1, TEST_REF_QUEST_GROUPED_ID, 100.0f, false, LOOT_MODE_DEFAULT, 0, 1, 1));
        AddReferenceTemplate(TEST_REF_NESTED_ID, nestedRef);

        // Ungrouped references in Store.
        AddStoreReference(TEST_UNGROUPED_COLLIDING_LOOT, TEST_COLLIDING_ID, 100.0f, 0);
        AddStoreReference(TEST_UNGROUPED_REF_QUEST_LOOT, TEST_REF_QUEST_DIRECT_ID, 100.0f, 0);

        // Explicitly-chanced grouped references in Store.
        AddStoreReference(TEST_EXPLICIT_GROUP_COLLIDING_LOOT, TEST_COLLIDING_ID, 50.0f, 1);
        AddStoreReference(TEST_EXPLICIT_GROUP_REF_QUEST_LOOT, TEST_REF_NESTED_ID, 50.0f, 1);

        // Equal-chanced grouped references in Store.
        AddStoreReference(TEST_EQUAL_GROUP_COLLIDING_LOOT, TEST_COLLIDING_ID, 0.0f, 1);
        AddStoreReference(TEST_EQUAL_GROUP_REF_QUEST_LOOT, TEST_REF_NESTED_ID, 0.0f, 1);
    }

    void TearDown() override
    {
        if (QuestRegistered)
        {
            sObjectMgr->RemoveQuestTemplateForTest(TEST_QUEST_ID);
            QuestRegistered = false;
        }

        for (uint32 refId : AddedReferenceIds)
        {
            auto itr = LootTemplates_Reference.m_LootTemplates.find(refId);
            if (itr == LootTemplates_Reference.m_LootTemplates.end())
                continue;

            delete itr->second;
            LootTemplates_Reference.m_LootTemplates.erase(itr);
        }

        AddedReferenceIds.clear();
        Store.reset();
        IntegrationTestFixture::TearDown();
    }

    void AddReferenceTemplate(uint32 refId, LootTemplate* tmpl)
    {
        LootTemplates_Reference.m_LootTemplates[refId] = tmpl;
        AddedReferenceIds.push_back(refId);
    }

    void AddStoreReference(uint32 lootId, int32 refId, float chance, uint8 groupId)
    {
        auto* tmpl = new LootTemplate();
        tmpl->AddEntry(new LootStoreItem(1, refId, chance, false, LOOT_MODE_DEFAULT, groupId, 1, 1));
        Store->m_LootTemplates[lootId] = tmpl;
    }

    void AddStoreTemplate(uint32 lootId, LootTemplate* tmpl) { Store->m_LootTemplates[lootId] = tmpl; }

    std::unique_ptr<LootStore> Store;
    std::vector<uint32> AddedReferenceIds;
    bool QuestRegistered{false};
};

TEST_F(LootQuestReferenceTest, HaveQuestLootForResolvesReferencesInReferenceStore)
{
    EXPECT_FALSE(Store->HaveQuestLootFor(TEST_UNGROUPED_COLLIDING_LOOT));
    EXPECT_TRUE(Store->HaveQuestLootFor(TEST_UNGROUPED_REF_QUEST_LOOT));
}

TEST_F(LootQuestReferenceTest, HaveQuestLootForResolvesGroupedAndNestedReferences)
{
    EXPECT_FALSE(Store->HaveQuestLootFor(TEST_EXPLICIT_GROUP_COLLIDING_LOOT));
    EXPECT_TRUE(Store->HaveQuestLootFor(TEST_EXPLICIT_GROUP_REF_QUEST_LOOT));
    EXPECT_FALSE(Store->HaveQuestLootFor(TEST_EQUAL_GROUP_COLLIDING_LOOT));
    EXPECT_TRUE(Store->HaveQuestLootFor(TEST_EQUAL_GROUP_REF_QUEST_LOOT));
}

TEST_F(LootQuestReferenceTest, HaveQuestLootForPlayerResolvesReferencesInReferenceStore)
{
    ReferenceQuestItemQuest quest;
    sObjectMgr->AddQuestTemplateForTest(&quest);
    QuestRegistered = true;

    TestPlayer* player = CreateTestPlayer(9701, "QuestLooter");
    QuestStatusData status;
    status.Status = QUEST_STATUS_INCOMPLETE;
    player->getQuestStatusMap()[TEST_QUEST_ID] = status;
    player->SetQuestSlot(0, TEST_QUEST_ID);

    EXPECT_FALSE(Store->HaveQuestLootForPlayer(TEST_UNGROUPED_COLLIDING_LOOT, player));
    EXPECT_TRUE(Store->HaveQuestLootForPlayer(TEST_UNGROUPED_REF_QUEST_LOOT, player));
    EXPECT_FALSE(Store->HaveQuestLootForPlayer(TEST_EXPLICIT_GROUP_COLLIDING_LOOT, player));
    EXPECT_TRUE(Store->HaveQuestLootForPlayer(TEST_EXPLICIT_GROUP_REF_QUEST_LOOT, player));
    EXPECT_FALSE(Store->HaveQuestLootForPlayer(TEST_EQUAL_GROUP_COLLIDING_LOOT, player));
    EXPECT_TRUE(Store->HaveQuestLootForPlayer(TEST_EQUAL_GROUP_REF_QUEST_LOOT, player));
}

// DarkChaos: HaveQuestLootForPlayer() asks Player::HasQuestForItem() only for the items that open quests name. The
// answer has to be the same as with the question for every item that the loot can hold.
TEST_F(LootQuestReferenceTest, HaveQuestLootForPlayerAgreesWithTheCheckOfEveryItem)
{
    FixedRandom random;

    std::array<ItemTemplate, TEST_RANDOM_ITEMS> items{};
    auto* itemStore = const_cast<std::vector<ItemTemplate*>*>(sObjectMgr->GetItemTemplateStoreFast());
    std::size_t const oldItemStoreSize = itemStore->size();
    itemStore->resize(std::max<std::size_t>(oldItemStoreSize, TEST_RANDOM_ITEM_ID + TEST_RANDOM_ITEMS));
    for (uint32 i = 0; i < TEST_RANDOM_ITEMS; ++i)
    {
        items[i].ItemId = TEST_RANDOM_ITEM_ID + i;
        items[i].Stackable = random.Below(2);       // 0: a source item without an own amount is never asked for
        items[i].MaxCount = random.Below(2);
        (*itemStore)[items[i].ItemId] = &items[i];
    }

    std::vector<std::unique_ptr<RandomItemQuest>> quests;
    for (uint32 i = 0; i < TEST_RANDOM_QUESTS; ++i)
    {
        quests.push_back(std::make_unique<RandomItemQuest>());
        quests.back()->Fill(TEST_RANDOM_QUEST_ID + i, random);
        sObjectMgr->AddQuestTemplateForTest(quests.back().get());
    }

    // References only point to later ones, so there is no circle.
    auto const makeTemplate = [&random](uint32 firstReference)
    {
        auto* tmpl = new LootTemplate();
        for (uint32 count = 1 + random.Below(6); count; --count)
        {
            float const chance = random.Below(2) ? 10.0f : 0.0f;
            uint8 const groupId = chance == 0.0f ? 1 + random.Below(2) : random.Below(3);
            bool const isReference = firstReference < TEST_RANDOM_REFERENCES && !random.Below(3);
            int32 const reference = isReference ?
                TEST_RANDOM_REFERENCE_ID + firstReference + random.Below(TEST_RANDOM_REFERENCES - firstReference) : 0;
            tmpl->AddEntry(new LootStoreItem(TEST_RANDOM_ITEM_ID + random.Below(TEST_RANDOM_ITEMS), reference, chance,
                false, LOOT_MODE_DEFAULT, groupId, 1, 1));
        }

        return tmpl;
    };

    for (uint32 i = 0; i < TEST_RANDOM_REFERENCES; ++i)
        AddReferenceTemplate(TEST_RANDOM_REFERENCE_ID + i, makeTemplate(i + 1));

    for (uint32 i = 0; i < TEST_RANDOM_LOOTS; ++i)
        AddStoreTemplate(TEST_RANDOM_LOOT_ID + i, makeTemplate(0));

    TestPlayer* player = CreateTestPlayer(9702, "RandomLooter");
    uint32 hits = 0;
    uint32 misses = 0;
    for (uint32 log = 0; log < TEST_RANDOM_LOGS; ++log)
    {
        player->getQuestStatusMap().clear();
        for (uint32 slot = 0; slot < MAX_QUEST_LOG_SIZE; ++slot)
            player->SetQuestSlot(slot, 0);

        // Every third log is nearly empty, the others hold up to all quests, also in the last slots.
        uint32 const rarity = log % 3 ? 2 : 10;
        for (uint32 i = 0; i < TEST_RANDOM_QUESTS; ++i)
        {
            if (random.Below(rarity))
                continue;

            QuestStatusData status;
            status.Status = random.Below(4) ? QUEST_STATUS_INCOMPLETE : QUEST_STATUS_COMPLETE;
            for (uint16& itemCount : status.ItemCount)
                itemCount = random.Below(6);

            player->getQuestStatusMap()[TEST_RANDOM_QUEST_ID + i] = status;
            player->SetQuestSlot(i % 2 ? MAX_QUEST_LOG_SIZE - 1 - i : i, TEST_RANDOM_QUEST_ID + i);
        }

        for (uint32 i = 0; i < TEST_RANDOM_LOOTS; ++i)
        {
            std::set<uint32> itemIds;
            Store->GetLootFor(TEST_RANDOM_LOOT_ID + i)->CollectItemIds(itemIds);
            bool const expected = std::any_of(itemIds.begin(), itemIds.end(),
                [player](uint32 itemId) { return player->HasQuestForItem(itemId); });

            EXPECT_EQ(Store->HaveQuestLootForPlayer(TEST_RANDOM_LOOT_ID + i, player), expected)
                << "log " << log << ", loot " << i;
            ++(expected ? hits : misses);
        }
    }

    // Both answers have to occur often, or the comparison says nothing.
    EXPECT_GT(hits, TEST_RANDOM_LOGS * TEST_RANDOM_LOOTS / 10);
    EXPECT_GT(misses, TEST_RANDOM_LOGS * TEST_RANDOM_LOOTS / 10);

    player->getQuestStatusMap().clear();
    for (uint32 i = 0; i < TEST_RANDOM_QUESTS; ++i)
        sObjectMgr->RemoveQuestTemplateForTest(TEST_RANDOM_QUEST_ID + i);

    for (ItemTemplate const& item : items)
        (*itemStore)[item.ItemId] = nullptr;

    itemStore->resize(oldItemStoreSize);
}
