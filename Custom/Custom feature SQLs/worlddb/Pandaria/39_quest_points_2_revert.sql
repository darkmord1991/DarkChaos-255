-- Undo of 39_quest_points_2.sql

UPDATE `quest_poi` SET `ObjectiveIndex` = 0 WHERE `ObjectiveIndex` = 1 AND (`QuestID`, `id`) IN ((29898, 2), (31130, 2), (31190, 2), (31394, 1), (31395, 1), (31756, 2));
UPDATE `quest_poi` SET `ObjectiveIndex` = 0 WHERE `ObjectiveIndex` = 2 AND (`QuestID`, `id`) IN ((29898, 3), (31130, 3), (31190, 3), (31756, 3));
UPDATE `quest_poi` SET `ObjectiveIndex` = 0 WHERE `ObjectiveIndex` = 3 AND (`QuestID`, `id`) IN ((29898, 4), (31190, 4), (31756, 4));
UPDATE `quest_poi` SET `ObjectiveIndex` = 0 WHERE `ObjectiveIndex` = 4 AND (`QuestID`, `id`) IN ((31458, 2));
UPDATE `quest_poi` SET `ObjectiveIndex` = 4 WHERE `ObjectiveIndex` = 0 AND (`QuestID`, `id`) IN ((29555, 1));

DELETE FROM `quest_poi` WHERE `id` = 0 AND `QuestID` IN (31603, 31784, 32018, 32678, 32679);
DELETE FROM `quest_poi` WHERE `id` = 1 AND `QuestID` IN (29747, 29748, 29924, 30073, 30139, 30140, 30141, 30142, 30188, 30271, 30272, 30445, 30648, 30674, 31009, 31020, 31784, 31810, 31811, 33234, 33235, 33236, 33238, 33239);
DELETE FROM `quest_poi` WHERE `id` = 2 AND `QuestID` IN (29745, 30057, 30585, 30623, 30695, 30744, 30825, 31026, 31091, 32680, 32681);
DELETE FROM `quest_poi` WHERE `id` = 3 AND `QuestID` IN (30053, 31128, 31394, 31395, 32236);
DELETE FROM `quest_poi` WHERE `id` = 4 AND `QuestID` IN (29743, 30527, 30624, 30652, 30653, 30657, 30673, 31394, 31395, 31945, 31946, 31949);
DELETE FROM `quest_poi` WHERE `id` = 5 AND `QuestID` IN (30827, 31945);
DELETE FROM `quest_poi` WHERE `id` = 6 AND `QuestID` IN (31947);
DELETE FROM `quest_poi_points` WHERE `Idx1` = 0 AND `QuestID` IN (31603, 31784, 32018, 32678, 32679);
DELETE FROM `quest_poi_points` WHERE `Idx1` = 1 AND `QuestID` IN (29747, 29748, 29924, 30073, 30139, 30140, 30141, 30142, 30188, 30271, 30272, 30445, 30648, 30674, 31009, 31020, 31784, 31810, 31811, 33234, 33235, 33236, 33238, 33239);
DELETE FROM `quest_poi_points` WHERE `Idx1` = 2 AND `QuestID` IN (29745, 30057, 30585, 30623, 30695, 30744, 30825, 31026, 31091, 32680, 32681);
DELETE FROM `quest_poi_points` WHERE `Idx1` = 3 AND `QuestID` IN (30053, 31128, 31394, 31395, 32236);
DELETE FROM `quest_poi_points` WHERE `Idx1` = 4 AND `QuestID` IN (29743, 30527, 30624, 30652, 30653, 30657, 30673, 31394, 31395, 31945, 31946, 31949);
DELETE FROM `quest_poi_points` WHERE `Idx1` = 5 AND `QuestID` IN (30827, 31945);
DELETE FROM `quest_poi_points` WHERE `Idx1` = 6 AND `QuestID` IN (31947);

DELETE FROM `creature_questender` WHERE (`id`, `quest`) IN ((59188, 30271), (59188, 30272), (59188, 30695));
DELETE FROM `creature_queststarter` WHERE `id` = 59188 AND `quest` = 30273;
