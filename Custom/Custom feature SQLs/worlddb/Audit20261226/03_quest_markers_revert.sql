-- Way back for 03_quest_markers.sql: the markers as they were before, without the second Mishi.

DELETE FROM `creature` WHERE `guid` = 4482673 AND `id` = 65716;

UPDATE `quest_poi` SET `ObjectiveIndex` = 0 WHERE `QuestID` = 26861 AND `id` = 0;
UPDATE `quest_poi` SET `ObjectiveIndex` = 1 WHERE `QuestID` = 26861 AND `id` = 1;
UPDATE `quest_poi` SET `ObjectiveIndex` = 4 WHERE `QuestID` = 27624 AND `id` = 0;
UPDATE `quest_poi` SET `ObjectiveIndex` = 7 WHERE `QuestID` = 27624 AND `id` = 3;
UPDATE `quest_poi` SET `ObjectiveIndex` = 1 WHERE `QuestID` = 27627 AND `id` = 1;
UPDATE `quest_poi` SET `ObjectiveIndex` = 2 WHERE `QuestID` = 27627 AND `id` = 2;
UPDATE `quest_poi` SET `ObjectiveIndex` = 0 WHERE `QuestID` = 28195 AND `id` = 0;
UPDATE `quest_poi` SET `ObjectiveIndex` = 1 WHERE `QuestID` = 28195 AND `id` = 1;
UPDATE `quest_poi` SET `ObjectiveIndex` = 5 WHERE `QuestID` = 28839 AND `id` = 1;
UPDATE `quest_poi` SET `ObjectiveIndex` = 6 WHERE `QuestID` = 28839 AND `id` = 2;

UPDATE `quest_poi_points` SET `X` = -9235, `Y` = -1534 WHERE `QuestID` = 27511 AND `Idx1` = 2 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = -9064, `Y` = -1620 WHERE `QuestID` = 27511 AND `Idx1` = 3 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 3486, `Y` = -621 WHERE `QuestID` = 13876 AND `Idx1` = 0 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 3277, `Y` = -584 WHERE `QuestID` = 201054 AND `Idx1` = 0 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 2821, `Y` = -4149 WHERE `QuestID` = 27523 AND `Idx1` = 0 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 2164, `Y` = -3314 WHERE `QuestID` = 206135 AND `Idx1` = 0 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = -725, `Y` = 1631 WHERE `QuestID` = 30184 AND `Idx1` = 1 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = -3000, `Y` = -10021 WHERE `QuestID` = 27379 AND `Idx1` = 3 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 6990, `Y` = -4296 WHERE `QuestID` = 105054 AND `Idx1` = 0 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 6854, `Y` = -2340 WHERE `QuestID` = 105087 AND `Idx1` = 2 AND `Idx2` = 0;
DELETE FROM `quest_poi` WHERE (`QuestID`, `id`) IN ((105054, 2), (105087, 3));
DELETE FROM `quest_poi_points` WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((105054, 2, 0), (105087, 3, 0));

UPDATE `quest_poi_points` SET `X` = 913, `Y` = -2546 WHERE `QuestID` IN (820062, 820064) AND `Idx1` = 0 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 913, `Y` = -2546 WHERE `QuestID` IN (820063, 820067, 820068) AND `Idx1` = 1 AND `Idx2` = 0;

DELETE FROM `quest_poi` WHERE `QuestID` = 27817 AND `id` = 3;
DELETE FROM `quest_poi_points` WHERE `QuestID` = 27817 AND `Idx1` = 3 AND `Idx2` = 0;
