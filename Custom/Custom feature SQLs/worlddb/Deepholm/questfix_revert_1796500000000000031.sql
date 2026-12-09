-- DarkChaos: REVERT of rev_1796500000000000030.sql (Deepholm quest fixes) and rev_1796500000000000032.sql (their
-- quest map points; at the end of this file)
--
-- Puts back what rev ...030 changed, with the values read from acore_world on 2026-12-06 before it was written:
-- KillCredit1 0, Pebble npcflag 1, the credit creatures' faction (35, 43038 2298), flags_extra without TRIGGER and an
-- empty AIName, the "That's No Pyramid!" givers, and the old log text of 26247. Spawns, SmartAI rows, conditions,
-- loot rows and turn-ins that 030 added go.
-- Apply to acore_world, then restart the worldserver.

DELETE FROM `creature` WHERE `guid` BETWEEN 9809000 AND 9809003 AND `id` IN (43641, 44148, 44289, 49956);
DELETE FROM `creature` WHERE `guid` BETWEEN 9809010 AND 9809013 AND `id` IN (43027, 43028, 43029, 43038);
DELETE FROM `creature` WHERE `guid` BETWEEN 9809014 AND 9809016 AND `id` IN (44207, 44281, 44282);
DELETE FROM `creature` WHERE `guid` BETWEEN 9809017 AND 9809020 AND `id` IN (43164, 43165, 43166, 43167);
DELETE FROM `creature` WHERE `guid` BETWEEN 9809021 AND 9809028 AND `id` IN (43649, 46139, 43597, 44051);
DELETE FROM `creature` WHERE `guid` BETWEEN 9809029 AND 9809035 AND `id` IN (44133, 44938, 44290);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (-9809000, -9809001, -9809002, 43027, 43028,
    43029, 43038, 43164, 43165, 43166, 43167, 43597, 43649, 44051, 44133, 44207, 44281, 44282, 44290, 44938, 46139);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 44768 AND `source_type` = 0 AND `id` IN (6, 7, 8);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceId` = 0 AND `SourceGroup` = 1
    AND `SourceEntry` IN (43027, 43028, 43029, 43038, 43164, 43165, 43166, 43167, 43597, 43649, 44051, 44133, 44207,
    44281, 44282, 44290, 44938, 46139);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 44768 AND `SourceGroup` = 7;

UPDATE `creature_template` SET `faction` = 35, `flags_extra` = `flags_extra` & ~128, `AIName` = ''
WHERE `entry` IN (43027, 43028, 43029, 43164, 43165, 43166, 43167, 43597, 43649, 44051, 44133, 44207, 44281, 44282,
    44290, 44938, 46139);
UPDATE `creature_template` SET `faction` = 2298, `flags_extra` = `flags_extra` & ~128, `AIName` = ''
WHERE `entry` = 43038;

UPDATE `creature_template` SET `KillCredit1` = 0
WHERE `entry` IN (42479, 43254, 43258, 43954, 43960, 43388, 43641, 44768);

UPDATE `creature_template` SET `npcflag` = 1 WHERE `entry` = 49956;

DELETE FROM `creature_loot_template` WHERE (`Entry`, `Item`) IN ((43981, 60297), (43123, 60837), (44259, 64404));

DELETE FROM `creature_questender` WHERE (`id`, `quest`) IN ((44010, 26247), (44799, 27040), (44823, 27041));
DELETE FROM `creature_questender` WHERE (`id`, `quest`) IN ((47195, 27934), (49956, 26507), (49956, 28869));

DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN ((44799, 28292), (44823, 28293));
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(44799, 28292),
(44823, 28293);

UPDATE `quest_template` SET `LogDescription` = 'Meet Stormcaller Mylra aboard the Alliance Gunship.'
WHERE `ID` = 26247;

-- Undo of rev_1796500000000000032.sql (quest map points), with the points it replaced (read 2026-12-07). Harmless
-- when 032 was never applied.
UPDATE `quest_poi_points` SET `X` = 220, `Y` = 170 WHERE `QuestID` = 26245 AND `Idx1` = 3 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 248, `Y` = 210 WHERE `QuestID` = 26245 AND `Idx1` = 1 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 253, `Y` = 169 WHERE `QuestID` = 26245 AND `Idx1` = 2 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 1927, `Y` = 84 WHERE `QuestID` = 26426 AND `Idx1` = 2 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 1763, `Y` = 427 WHERE `QuestID` = 26426 AND `Idx1` = 1 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 483, `Y` = 1585 WHERE `QuestID` = 26501 AND `Idx1` = 4 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 390, `Y` = 1652 WHERE `QuestID` = 26501 AND `Idx1` = 1 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 457, `Y` = 1736 WHERE `QuestID` = 26501 AND `Idx1` = 2 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 533, `Y` = 1657 WHERE `QuestID` = 26501 AND `Idx1` = 3 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 2293, `Y` = 448 WHERE `QuestID` = 26656 AND `Idx1` = 0 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 2140, `Y` = 1019 WHERE `QuestID` = 26656 AND `Idx1` = 1 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 2357, `Y` = 147 WHERE `QuestID` = 26752 AND `Idx1` = 1 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 546, `Y` = -762 WHERE `QuestID` = 27010 AND `Idx1` = 2 AND `Idx2` = 0;

DELETE FROM `quest_poi` WHERE `QuestID` = 26827 AND `id` BETWEEN 2 AND 5;
DELETE FROM `quest_poi_points` WHERE `QuestID` = 26827 AND `Idx1` BETWEEN 1 AND 5;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(26827, 1, 0, 1006, 429, 19831),
(26827, 1, 1, 1125, 489, 19831),
(26827, 1, 2, 1127, 494, 19831),
(26827, 1, 3, 1127, 496, 19831),
(26827, 1, 4, 1106, 600, 19831),
(26827, 1, 5, 1103, 602, 19831),
(26827, 1, 6, 969, 610, 19831),
(26827, 1, 7, 967, 609, 19831),
(26827, 1, 8, 963, 572, 19831),
(26827, 1, 9, 963, 569, 19831),
(26827, 1, 10, 963, 568, 19831),
(26827, 1, 11, 986, 462, 19831);
