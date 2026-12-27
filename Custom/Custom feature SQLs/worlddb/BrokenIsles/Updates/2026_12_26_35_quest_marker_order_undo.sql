-- Undo of 2026_12_26_35_quest_marker_order.sql (world database).
UPDATE `quest_poi` SET `ObjectiveIndex` = 0 WHERE `QuestID` = 39387 AND `id` = 1;
UPDATE `quest_poi` SET `ObjectiveIndex` = 1 WHERE `QuestID` = 39387 AND `id` = 5;
UPDATE `quest_poi` SET `ObjectiveIndex` = 0 WHERE `QuestID` = 39456 AND `id` = 1;
UPDATE `quest_poi` SET `ObjectiveIndex` = 1 WHERE `QuestID` = 39456 AND `id` IN (9, 10, 11);
UPDATE `quest_poi` SET `ObjectiveIndex` = 0 WHERE `QuestID` = 42834 AND `id` = 1;
UPDATE `quest_poi` SET `ObjectiveIndex` = 1 WHERE `QuestID` = 42834 AND `id` = 2;
UPDATE `quest_poi` SET `ObjectiveIndex` = 2 WHERE `QuestID` = 42834 AND `id` = 3;
UPDATE `quest_poi` SET `ObjectiveIndex` = 0 WHERE `QuestID` = 43318 AND `id` = 1;
UPDATE `quest_poi` SET `ObjectiveIndex` = 1 WHERE `QuestID` = 43318 AND `id` = 2;
