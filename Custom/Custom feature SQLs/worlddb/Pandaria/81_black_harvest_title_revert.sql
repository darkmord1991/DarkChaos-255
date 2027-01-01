-- Undo of 81_black_harvest_title.sql: the quest gives no title. Titles that characters already have stay.

UPDATE `quest_template` SET `RewardTitle` = 0 WHERE `ID` = 306141 AND `RewardTitle` = 88;
