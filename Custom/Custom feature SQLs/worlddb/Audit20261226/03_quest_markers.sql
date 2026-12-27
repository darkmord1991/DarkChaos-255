-- Quest markers in the wrong place, and one missing helper (2026-12-26). Players see the markers on the map, bots walk to them.
--
-- 1. "The Lorewalkers" (31367, Vale of Eternal Blossoms): Mishi, the one to talk to, was missing beside Scrollmaker Resshi. There was only
--    the second Mishi, 840 yards away. None of the 46 bots with the quest in the log had got any further.
-- 2. Five quests had the markers of two objectives the wrong way round: "Block the Gates" (26861), "After the Fall" (27624),
--    "Just a Fancy Cockroach" (27627), "Sending a Message" (28195), "Magic Prehistoric" (28839).
-- 3. "The Thrill of Discovery" (27511): the markers of the northern and southern hieroglyphs lay 150 and 360 yards away from them.
-- 4. The markers of these stood on the old paths of creatures that no longer walk them, or beside the only place of the target:
--    "Too Far Gone" (13876) and "Culling the Threat" (201054): Dal Bloodclaw. "Ursius of the Shardtooth" (105054): both places of Ursius.
--    "Winterfall Runners" (105087): both roads. "Duskwing, Oh How I Hate Thee..." (27523, 206135): Duskwing.
--    "Mushan Mastery: Darkhide" (30184): Darkhide. "The Terrors of Iso'rath" (27379): Earthmender Duarn, whose marker was 5,000 yards off.
-- 5. Chronicler Vaelin (820062, 820063, 820064, 820067, 820068): the turn-in marker stood 115 yards away from the chronicler.
-- 6. "Dropping the Hammer" (27817, Twilight Highlands): a second marker below the rocks of the Twilight Stormbenders, beside Servias
--    Windterror. Bots could not get near enough to the first one.
--
-- Run any time, works from the next server start. Can be run twice. Way back: 03_quest_markers_revert.sql

-- 1. The Lorewalkers: Mishi beside Scrollmaker Resshi
DELETE FROM `creature` WHERE `guid` = 4482673 AND `id` = 65716;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(4482673, 65716, 870, 5840, 6142, 1, 1, 0, 936.174, 329.556, 456.562, 3.03695, 60, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 'The Lorewalkers (31367): Mishi beside Resshi');

-- 2. Markers the wrong way round
UPDATE `quest_poi` SET `ObjectiveIndex` = 1 WHERE `QuestID` = 26861 AND `id` = 0;
UPDATE `quest_poi` SET `ObjectiveIndex` = 0 WHERE `QuestID` = 26861 AND `id` = 1;
UPDATE `quest_poi` SET `ObjectiveIndex` = 7 WHERE `QuestID` = 27624 AND `id` = 0;
UPDATE `quest_poi` SET `ObjectiveIndex` = 4 WHERE `QuestID` = 27624 AND `id` = 3;
UPDATE `quest_poi` SET `ObjectiveIndex` = 2 WHERE `QuestID` = 27627 AND `id` = 1;
UPDATE `quest_poi` SET `ObjectiveIndex` = 1 WHERE `QuestID` = 27627 AND `id` = 2;
UPDATE `quest_poi` SET `ObjectiveIndex` = 1 WHERE `QuestID` = 28195 AND `id` = 0;
UPDATE `quest_poi` SET `ObjectiveIndex` = 0 WHERE `QuestID` = 28195 AND `id` = 1;
UPDATE `quest_poi` SET `ObjectiveIndex` = 6 WHERE `QuestID` = 28839 AND `id` = 1;
UPDATE `quest_poi` SET `ObjectiveIndex` = 5 WHERE `QuestID` = 28839 AND `id` = 2;

-- 3. The Thrill of Discovery
UPDATE `quest_poi_points` SET `X` = -9091, `Y` = -1485 WHERE `QuestID` = 27511 AND `Idx1` = 2 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = -9427, `Y` = -1622 WHERE `QuestID` = 27511 AND `Idx1` = 3 AND `Idx2` = 0;

-- 4. Markers beside the target
UPDATE `quest_poi_points` SET `X` = 3301, `Y` = -702 WHERE `QuestID` IN (13876, 201054) AND `Idx1` = 0 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 1999, `Y` = -3378 WHERE `QuestID` IN (27523, 206135) AND `Idx1` = 0 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = -880, `Y` = 1651 WHERE `QuestID` = 30184 AND `Idx1` = 1 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = -2708, `Y` = -4967 WHERE `QuestID` = 27379 AND `Idx1` = 3 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 7121, `Y` = -4662 WHERE `QuestID` = 105054 AND `Idx1` = 0 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 6549, `Y` = -2968 WHERE `QuestID` = 105087 AND `Idx1` = 2 AND `Idx2` = 0;
DELETE FROM `quest_poi` WHERE (`QuestID`, `id`) IN ((105054, 2), (105087, 3));
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `VerifiedBuild`) VALUES
(105054, 2, 0, 750, 1216, 0, 0, 1, 0),
(105087, 3, 4, 750, 1216, 0, 0, 3, 0);
DELETE FROM `quest_poi_points` WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((105054, 2, 0), (105087, 3, 0));
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(105054, 2, 0, 7391, -4861, 0),
(105087, 3, 0, 6891, -4090, 0);

-- 5. Chronicler Vaelin
UPDATE `quest_poi_points` SET `X` = 933, `Y` = -2660 WHERE `QuestID` IN (820062, 820064) AND `Idx1` = 0 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 933, `Y` = -2660 WHERE `QuestID` IN (820063, 820067, 820068) AND `Idx1` = 1 AND `Idx2` = 0;

-- 6. Dropping the Hammer
DELETE FROM `quest_poi` WHERE `QuestID` = 27817 AND `id` = 3;
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `VerifiedBuild`) VALUES
(27817, 3, 0, 753, 1289, 0, 0, 1, 0);
DELETE FROM `quest_poi_points` WHERE `QuestID` = 27817 AND `Idx1` = 3 AND `Idx2` = 0;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(27817, 3, 0, -3998, -5491, 0);
