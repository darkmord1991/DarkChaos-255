-- DarkChaos: Deepholm - undo rev_1796500000000000036.sql (five quest turn-in map points)
--
-- Puts back the turn-in points read from acore_world on 2026-12-12 before 036 was written, including the 12-point
-- outline of Petrified Delicacies 26507. Restart the worldserver afterwards.

UPDATE `quest_poi_points` SET `X` = 1450, `Y` = 187 WHERE `QuestID` = 26376 AND `Idx1` = 0 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 2342, `Y` = 104 WHERE `QuestID` = 27049 AND `Idx1` = 1 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 2352, `Y` = 109 WHERE `QuestID` = 27050 AND `Idx1` = 1 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 2357, `Y` = 210 WHERE `QuestID` = 28391 AND `Idx1` = 2 AND `Idx2` = 0;

UPDATE `quest_poi_points` SET `X` = 1916, `Y` = 585 WHERE `QuestID` = 26507 AND `Idx1` = 1 AND `Idx2` = 0;
DELETE FROM `quest_poi_points` WHERE `QuestID` = 26507 AND `Idx1` = 1 AND `Idx2` BETWEEN 1 AND 11;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(26507, 1, 1, 2002, 590, 19831),
(26507, 1, 2, 2031, 676, 19831),
(26507, 1, 3, 2011, 743, 19831),
(26507, 1, 4, 1973, 786, 19831),
(26507, 1, 5, 1911, 834, 19831),
(26507, 1, 6, 1859, 848, 19831),
(26507, 1, 7, 1811, 848, 19831),
(26507, 1, 8, 1787, 786, 19831),
(26507, 1, 9, 1787, 710, 19831),
(26507, 1, 10, 1811, 638, 19831),
(26507, 1, 11, 1863, 604, 19831);
