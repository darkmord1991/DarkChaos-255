-- DarkChaos: Deepholm - undo rev_1796500000000000035.sql (quest turn-in map points)
--
-- Puts back the turn-in points read from acore_world on 2026-12-12 before 035 was written, and removes the four
-- turn-in POIs 035 added. Restart the worldserver afterwards.

UPDATE `quest_poi_points` SET `X` = 1110, `Y` = -310 WHERE `QuestID` = 26247 AND `Idx1` = 0 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 1927, `Y` = 80 WHERE `QuestID` = 26426 AND `Idx1` = 0 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = -234, `Y` = 658 WHERE `QuestID` = 27934 AND `Idx1` = 0 AND `Idx2` = 0;

DELETE FROM `quest_poi_points` WHERE (`QuestID`, `Idx1`) IN ((27040, 1), (27041, 1), (26261, 2), (28869, 0));
DELETE FROM `quest_poi` WHERE (`QuestID`, `id`) IN ((27040, 1), (27041, 1), (26261, 2), (28869, 0));
