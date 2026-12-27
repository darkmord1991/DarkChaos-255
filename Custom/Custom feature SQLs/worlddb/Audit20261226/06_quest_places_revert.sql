-- Way back for 06_quest_places.sql

-- 1. to 3. Markers
DELETE FROM `quest_poi_points` WHERE `QuestID` = 27506 AND `Idx1` = 1;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(27506, 1, 0, -3353, -4167, 15595),
(27506, 1, 1, -3298, -4162, 15595),
(27506, 1, 2, -3273, -4142, 15595),
(27506, 1, 3, -3253, -4103, 15595),
(27506, 1, 4, -3223, -3958, 15595),
(27506, 1, 5, -3218, -3893, 15595),
(27506, 1, 6, -3233, -3843, 15595),
(27506, 1, 7, -3283, -3828, 15595),
(27506, 1, 8, -3333, -3873, 15595),
(27506, 1, 9, -3353, -3908, 15595),
(27506, 1, 10, -3413, -4108, 15595),
(27506, 1, 11, -3408, -4152, 15595);
DELETE FROM `quest_poi_points` WHERE `QuestID` = 29743 AND `Idx1` = 3;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(29743, 3, 0, 2562, -633, 18414);
DELETE FROM `quest_poi_points` WHERE `QuestID` = 27839 AND `Idx1` = 1;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(27839, 1, 0, -10423, -1302, 15595);
DELETE FROM `quest_poi` WHERE `QuestID` = 29726 AND `id` IN (2, 4, 6, 8);
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `VerifiedBuild`) VALUES
(29726, 2, 0, 870, 1206, 0, 0, 1, 18414),
(29726, 4, 1, 870, 1206, 0, 0, 0, 18414),
(29726, 6, 2, 870, 1206, 0, 0, 0, 18414),
(29726, 8, 3, 870, 1206, 0, 0, 0, 18414);
DELETE FROM `quest_poi_points` WHERE `QuestID` = 29726 AND `Idx1` IN (2, 4, 6, 8);
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(29726, 2, 0, -159, -2673, 18414),
(29726, 4, 0, -159, -2673, 18414),
(29726, 6, 0, -159, -2673, 18414),
(29726, 8, 0, -159, -2673, 18414);

-- 4. Waiting times
UPDATE `gameobject` SET `spawntimesecs` = 120 WHERE `id` IN (206393) AND `guid` IN (7619532, 7619533, 7619534);
UPDATE `creature` SET `spawntimesecs` = 500 WHERE `id` IN (4307039) AND `guid` IN (14057028, 14057030, 14057032, 14057036, 14057040, 14057046, 14057048, 14057050);
UPDATE `gameobject` SET `spawntimesecs` = 120 WHERE `id` IN (3803143) AND `guid` IN (12613391, 12613392, 12613393, 12613394, 12613395, 12613396, 12613397, 12613398, 12613399, 12613400, 12613401, 12613402, 12613403, 12613404, 12613405, 12613406, 12613407, 12613408);
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `id` IN (3803143) AND `guid` IN (9735287, 9735289, 9735290, 9735329, 9735442, 9735443, 9735444, 9735445, 9735446, 9735447, 9735453, 9735454);

-- 5. Miran
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4301379 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(4301379, 0, 0, 0, 38, 0, 100, 0, 1, 1, 0, 0, 0, 0, 80, 1379099, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, ''),
(4301379, 0, 1, 0, 40, 0, 100, 0, 1, 1379, 0, 0, 0, 0, 47, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, ''),
(4301379, 0, 2, 0, 38, 0, 100, 0, 2, 2, 0, 0, 0, 0, 80, 1379098, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, '');
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (1379098, 1379099) AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(1379098, 9, 0, 0, 0, 0, 100, 0, 12000, 12000, 0, 0, 0, 0, 47, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, ''),
(1379098, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 66, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 5.305, ''),
(1379099, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 47, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, ''),
(1379099, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, ''),
(1379099, 9, 2, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 0, 0, 53, 1, 1379, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, '');
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 4301379;

-- 6. Quests of the Horde
UPDATE `quest_template` SET `AllowableRaces` = 2147483647 WHERE `ID` = 26428;
UPDATE `quest_template` SET `AllowableRaces` = 2145388543 WHERE `ID` = 28154;
