-- Undo of 2026_12_25_29_quests_no_longer_lost.sql: the automatic offer of the next quest again
-- For the database acore_world. Can be run again. Takes effect at the next restart.

UPDATE `quest_template` SET `RewardNextQuest` = 37510 WHERE `ID` = 37528 AND `RewardNextQuest` = 0; -- Let Sleeping Giants Lie
UPDATE `quest_template` SET `RewardNextQuest` = 37510 WHERE `ID` = 37542 AND `RewardNextQuest` = 0; -- No Time for Tryouts
UPDATE `quest_template` SET `RewardNextQuest` = 38015 WHERE `ID` = 38014 AND `RewardNextQuest` = 0; -- Feasting on the Dragon
UPDATE `quest_template` SET `RewardNextQuest` = 38414 WHERE `ID` = 38412 AND `RewardNextQuest` = 0; -- Above the Winter Moonlight
UPDATE `quest_template` SET `RewardNextQuest` = 38414 WHERE `ID` = 38618 AND `RewardNextQuest` = 0; -- Above the Winter Moonlight
UPDATE `quest_template` SET `RewardNextQuest` = 38815 WHERE `ID` = 38823 AND `RewardNextQuest` = 0; -- The Runes that Bind
UPDATE `quest_template` SET `RewardNextQuest` = 39154 WHERE `ID` = 39385 AND `RewardNextQuest` = 0; -- A Gift for Greymane
UPDATE `quest_template` SET `RewardNextQuest` = 39062 WHERE `ID` = 39472 AND `RewardNextQuest` = 0; -- Cut Out the Heart
UPDATE `quest_template` SET `RewardNextQuest` = 38817 WHERE `ID` = 39791 AND `RewardNextQuest` = 0; -- Lay Them to Rest
UPDATE `quest_template` SET `RewardNextQuest` = 42641 WHERE `ID` = 42635 AND `RewardNextQuest` = 0; -- The Mystery of Dreyrgrot
UPDATE `quest_template` SET `RewardNextQuest` = 42641 WHERE `ID` = 42639 AND `RewardNextQuest` = 0; -- A Stone of Blood
UPDATE `quest_template` SET `RewardNextQuest` = 42751 WHERE `ID` = 42747 AND `RewardNextQuest` = 0; -- Where the Wildkin Are
UPDATE `quest_template` SET `RewardNextQuest` = 42751 WHERE `ID` = 42748 AND `RewardNextQuest` = 0; -- Emerald Sisters
UPDATE `quest_template` SET `RewardNextQuest` = 42751 WHERE `ID` = 42750 AND `RewardNextQuest` = 0; -- Dreamcatcher
