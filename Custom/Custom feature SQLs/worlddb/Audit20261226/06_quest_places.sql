-- Quests nobody could finish because of the place, the waiting time or the wrong side (2026-12-26)
--
-- 1. "Life from Death" (27506, Twilight Highlands): the marker pointed at the friendly guards. It now covers the camp of the
--    Twilight Abductors and Flamequenchers.
-- 2. "Monstrosity" (29743, The Jade Forest) and "Ancient Weapons" (27839): the marker stood 30 to 45 yards beside the
--    only objects. The three objects of "Ancient Weapons" come back after 30 seconds instead of two minutes.
-- 3. "SI:7 Report: Hostile Natives" (29726): each of the four objectives had a second marker at the place of the turn-in, 2,100 yards away.
-- 4. "Scrapped Golems" (28226): the eight war reavers come back after one minute instead of eight.
--    "Scrambling for Eggs" (25656): the thirty stolen eggs come back after one minute instead of two to five.
-- 5. "After the Ambush" (400454): Miran, who takes the quest, walked away and turned invisible each time somebody started "Protecting the
--    Shipment" (400309), and did not come back to the post until the next server start. Miran now stays.
-- 6. "Muckgill's Flipper or Something..." (28154) and "To Steal From Thieves" (26428) are quests of the Horde, with givers and takers of the
--    Horde. The Alliance could take the first one from an item and never hand it in.
--
-- Run any time, works from the next server start. Can be run twice. Way back: 06_quest_places_revert.sql

-- 1. Marker on the enemies
DELETE FROM `quest_poi_points` WHERE `QuestID` = 27506 AND `Idx1` = 1;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(27506, 1, 0, -2682, -3600, 0),
(27506, 1, 1, -2726, -3459, 0),
(27506, 1, 2, -2832, -3400, 0),
(27506, 1, 3, -2938, -3459, 0),
(27506, 1, 4, -2982, -3600, 0),
(27506, 1, 5, -2938, -3741, 0),
(27506, 1, 6, -2832, -3800, 0),
(27506, 1, 7, -2726, -3741, 0);

-- 2. Markers beside the objects
DELETE FROM `quest_poi_points` WHERE `QuestID` = 29743 AND `Idx1` = 3;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(29743, 3, 0, 2606, -641, 0);
DELETE FROM `quest_poi_points` WHERE `QuestID` = 27839 AND `Idx1` = 1;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(27839, 1, 0, -10453, -1304, 0);
UPDATE `gameobject` SET `spawntimesecs` = 30 WHERE `id` IN (206393) AND `guid` IN (7619532, 7619533, 7619534);

-- 3. Second markers at the turn-in
DELETE FROM `quest_poi` WHERE `QuestID` = 29726 AND `id` IN (2, 4, 6, 8);
DELETE FROM `quest_poi_points` WHERE `QuestID` = 29726 AND `Idx1` IN (2, 4, 6, 8);

-- 4. Waiting times
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `id` IN (4307039) AND `guid` IN (14057028, 14057030, 14057032, 14057036, 14057040, 14057046, 14057048, 14057050);
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `id` IN (3803143) AND `guid` IN (9735287, 9735289, 9735290, 9735329, 9735442, 9735443, 9735444, 9735445, 9735446, 9735447, 9735453, 9735454, 12613391, 12613392, 12613393, 12613394, 12613395, 12613396, 12613397, 12613398, 12613399, 12613400, 12613401, 12613402, 12613403, 12613404, 12613405, 12613406, 12613407, 12613408);

-- 5. Miran stays
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4301379 AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (1379098, 1379099) AND `source_type` = 9;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 4301379;

-- 6. Quests of the Horde
UPDATE `quest_template` SET `AllowableRaces` = 1237320626 WHERE `ID` IN (26428, 28154);
