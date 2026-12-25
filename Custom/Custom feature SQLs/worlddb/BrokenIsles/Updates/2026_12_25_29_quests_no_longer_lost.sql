-- Fourteen quests of the Broken Isles can no longer be lost
-- The core refuses a quest for good once the quest behind it was taken. They only lose the automatic offer of the next quest.
-- For the database acore_world. Can be run again. Takes effect at the next restart.

UPDATE `quest_template` SET `RewardNextQuest` = 0 WHERE `ID` = 37528 AND `RewardNextQuest` = 37510; -- Let Sleeping Giants Lie
UPDATE `quest_template` SET `RewardNextQuest` = 0 WHERE `ID` = 37542 AND `RewardNextQuest` = 37510; -- No Time for Tryouts
UPDATE `quest_template` SET `RewardNextQuest` = 0 WHERE `ID` = 38014 AND `RewardNextQuest` = 38015; -- Feasting on the Dragon
UPDATE `quest_template` SET `RewardNextQuest` = 0 WHERE `ID` = 38412 AND `RewardNextQuest` = 38414; -- Above the Winter Moonlight
UPDATE `quest_template` SET `RewardNextQuest` = 0 WHERE `ID` = 38618 AND `RewardNextQuest` = 38414; -- Above the Winter Moonlight
UPDATE `quest_template` SET `RewardNextQuest` = 0 WHERE `ID` = 38823 AND `RewardNextQuest` = 38815; -- The Runes that Bind
UPDATE `quest_template` SET `RewardNextQuest` = 0 WHERE `ID` = 39385 AND `RewardNextQuest` = 39154; -- A Gift for Greymane
UPDATE `quest_template` SET `RewardNextQuest` = 0 WHERE `ID` = 39472 AND `RewardNextQuest` = 39062; -- Cut Out the Heart
UPDATE `quest_template` SET `RewardNextQuest` = 0 WHERE `ID` = 39791 AND `RewardNextQuest` = 38817; -- Lay Them to Rest
UPDATE `quest_template` SET `RewardNextQuest` = 0 WHERE `ID` = 42635 AND `RewardNextQuest` = 42641; -- The Mystery of Dreyrgrot
UPDATE `quest_template` SET `RewardNextQuest` = 0 WHERE `ID` = 42639 AND `RewardNextQuest` = 42641; -- A Stone of Blood
UPDATE `quest_template` SET `RewardNextQuest` = 0 WHERE `ID` = 42747 AND `RewardNextQuest` = 42751; -- Where the Wildkin Are
UPDATE `quest_template` SET `RewardNextQuest` = 0 WHERE `ID` = 42748 AND `RewardNextQuest` = 42751; -- Emerald Sisters
UPDATE `quest_template` SET `RewardNextQuest` = 0 WHERE `ID` = 42750 AND `RewardNextQuest` = 42751; -- Dreamcatcher
