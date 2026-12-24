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

#include "IntegrationTestFixture.h"

#ifndef TEST_F
#define TEST_F(fixture, name) void fixture##_##name()
#endif

namespace
{
// A level field ends at 255. A boss that should stand above it keeps its lead in getLevelForTarget, and everything
// that compares levels or skills (5 per level) reads it from there.
class BossLevelAboveCapTest : public IntegrationTestFixture
{
protected:
    void SetUp() override
    {
        IntegrationTestFixture::SetUp();
        ON_CALL(*GetWorldMock(), getIntConfig(CONFIG_WORLD_BOSS_LEVEL_DIFF)).WillByDefault(Return(3));

        _boss = CreateTestCreature(1, 99001, TEST_FACTION_HOSTILE_TO_ALL);
        _player = CreateTestPlayer();
        SetBossFlag(true);
    }

    void TearDown() override
    {
        SetBossFlag(false);
        IntegrationTestFixture::TearDown();
    }

    // All test creatures share one template
    void SetBossFlag(bool boss)
    {
        const_cast<CreatureTemplate*>(_boss->GetCreatureTemplate())->type_flags =
            boss ? uint32(CREATURE_TYPE_FLAG_BOSS_MOB) : 0u;
    }

    // Miss chance of a player whose weapon skill is at its maximum
    float MissChance(uint8 playerLevel)
    {
        _player->SetLevel(playerLevel);
        return _player->MeleeSpellMissChance(_boss, BASE_ATTACK,
            int32(playerLevel) * 5 - int32(_boss->GetMaxSkillValueForLevel(_player)), 0);
    }

    TestCreature* _boss = nullptr;
    TestPlayer* _player = nullptr;
};

TEST_F(BossLevelAboveCapTest, RaidBossIsThreeLevelsAboveEveryPlayer)
{
    for (uint8 level : { 80, 230, 252, 253, 254, 255 })
    {
        _player->SetLevel(level);
        EXPECT_EQ(_boss->getLevelForTarget(_player), level + 3) << "player level " << uint32(level);
        EXPECT_EQ(_boss->GetMaxSkillValueForLevel(_player), (level + 3) * 5);
        EXPECT_EQ(_boss->GetUnitMeleeSkill(_player), uint32(level + 3) * 5);
        EXPECT_EQ(_boss->GetDefenseSkillValue(_player), uint32(level + 3) * 5);
    }
}

TEST_F(BossLevelAboveCapTest, MissChanceAgainstARaidBossIsEightPercentAtEveryLevel)
{
    for (uint8 level : { 80, 230, 252, 253, 254, 255 })
        EXPECT_FLOAT_EQ(MissChance(level), 8.0f) << "player level " << uint32(level);
}

TEST_F(BossLevelAboveCapTest, CritIsSuppressedAtEveryLevel)
{
    for (uint8 level : { 80, 252, 253, 254, 255 })
    {
        _player->SetLevel(level);
        EXPECT_FLOAT_EQ(_player->GetCritChanceFromSkillDiff(_boss), -4.8f) << "player level " << uint32(level);
    }
}

TEST_F(BossLevelAboveCapTest, LevelFieldStaysInsideItsRange)
{
    _boss->SetLevel(255);
    _player->SetLevel(255);
    EXPECT_EQ(_boss->GetLevel(), 255);
    EXPECT_EQ(_boss->getLevelForTarget(_player), 258);
}

TEST_F(BossLevelAboveCapTest, MythicBossWithoutTheBossFlagKeepsTheLevelsItWasGiven)
{
    SetBossFlag(false);
    _player->SetLevel(255);
    _boss->SetLevel(255);
    EXPECT_EQ(_boss->getLevelForTarget(_player), 255);
    EXPECT_FLOAT_EQ(MissChance(255), 5.0f);

    _boss->SetLevelsAboveCap(2);
    EXPECT_EQ(_boss->GetLevel(), 255);
    EXPECT_EQ(_boss->getLevelForTarget(_player), 257);
    EXPECT_FLOAT_EQ(MissChance(255), 6.0f);

    _boss->SetLevelsAboveCap(0);
    EXPECT_EQ(_boss->getLevelForTarget(_player), 255);
}
}
