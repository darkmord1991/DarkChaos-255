-- Three quests whose enemies ran out (2026-12-27).
--
-- 1. "Defend the Tree!" (13935, Ashenvale on map 750) asks for 50 Warsong enemies, but only 10 Invaders stood there, each back after
--    5 minutes: more than 20 minutes for one player. The Demolishers and Tramplers, which count as well, were never imported.
--    Now they are there (24 more enemies), and all of them return after 1 minute. The next quest of the line (26456) needs this one.
-- 2. "Blastranaar!" (13947) asks for 10 Astranaar Throwers, and there were 4. Now 9, back after 1 minute.
-- 3. "Insurrection" (26621, Twilight Highlands): the 5 Dragonmaw Enforcers and 4 Warlocks of the battle return after 1 minute
--    instead of 5. The quest asks for 10 and 4.

DELETE FROM `creature_template` WHERE `entry` IN (3632850, 3634390);
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `speed_walk`, `speed_run`, `detection_range`, `rank`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `type`, `lootid`, `mingold`, `maxgold`, `KillCredit1`, `AIName`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RegenHealth`, `VerifiedBuild`) VALUES
(3632850, 'Warsong Demolisher', 91, 92, 2, 1801, 1, 1.14286, 20, 0, 1.50344, 2000, 2000, 1, 1, 1, 0, 2048, 9, 0, 0, 0, 3632856, 'SmartAI', 1.8, 1, 1, 1, 1, 0),
(3634390, 'Warsong Trampler', 91, 92, 2, 1801, 1, 1.14286, 20, 0, 1.50344, 2000, 2000, 1, 1, 1, 0, 2048, 7, 3632856, 9200, 16560, 3632856, '', 1.5, 1, 1, 1, 1, 0);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (3632850, 3634390);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(3632850, 0, 25092, 1, 1, 0),
(3634390, 0, 28566, 1, 1, 0),
(3634390, 1, 28569, 1, 1, 0),
(3634390, 2, 28567, 1, 1, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 3634390;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(3634390, 1, 10611, 12454, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3632850;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
(3632850, 0, 0, 0, 0, 0, 100, 0, 1000, 2000, 5000, 7000, 11, 9053, 64, 2, 'Warsong Demolisher - In Combat - Cast ''Fireball'' (DC)');

DELETE FROM `creature` WHERE `id` IN (3632850, 3634390, 3634492) AND `guid` BETWEEN 15862510 AND 15862538;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(15862510, 3632850, 750, 4931, 4931, 1, 1, 2707.13, -1972.46, 159.632, 1.51876, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862511, 3632850, 750, 4931, 4931, 1, 1, 2724.38, -1972.21, 161.139, 1.51876, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862512, 3632850, 750, 4931, 4931, 1, 1, 2758.52, -1952.06, 166.47, 2.11174, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862513, 3632850, 750, 4931, 4931, 1, 1, 2551.53, -1860.61, 147.731, 0.15609, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862514, 3632850, 750, 4931, 4931, 1, 1, 2580.1, -1887.98, 151.364, 0.62733, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862515, 3632850, 750, 4931, 4931, 1, 1, 2638.4, -1948.45, 156.346, 0.980761, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862516, 3632850, 750, 4931, 4931, 1, 1, 2623.8, -1932.79, 155.519, 0.615551, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862517, 3632850, 750, 4931, 4931, 1, 1, 2663.22, -1970.77, 157.861, 0.988616, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862518, 3632850, 750, 4931, 4931, 1, 1, 2650.94, -1954.32, 158.544, 0.701946, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862519, 3632850, 750, 4931, 4931, 1, 1, 2678.39, -1969.46, 159.659, 1.17711, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862520, 3632850, 750, 4931, 4931, 1, 1, 2597.73, -1907.8, 153.51, 0.717651, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862521, 3632850, 750, 4931, 4931, 1, 1, 2609.23, -1920.55, 154.133, 0.792264, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862522, 3632850, 750, 4931, 4931, 1, 1, 2694.15, -1970.53, 160.495, 1.452, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862523, 3634390, 750, 4931, 4931, 1, 1, 2610.43, -1843.24, 170.162, 0.365003, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862524, 3634390, 750, 4931, 4931, 1, 1, 2736.65, -1921.71, 181.188, 1.92324, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862525, 3634390, 750, 4931, 4931, 1, 1, 2716.88, -1916.91, 190.896, 5.13159, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862526, 3634390, 750, 4931, 4931, 1, 1, 2682.94, -1892.02, 190.01, 5.57141, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862527, 3634390, 750, 4931, 4931, 1, 1, 2660.4, -1874.31, 190.368, 0.269976, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862528, 3634390, 750, 4931, 4931, 1, 1, 2649.86, -1865.45, 188.478, 6.239, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862529, 3634390, 750, 4931, 4931, 1, 1, 2654, -1851.73, 187.355, 5.63817, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862530, 3634390, 750, 4931, 4931, 1, 1, 2651.91, -1841.01, 184.92, 0.262904, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862531, 3634390, 750, 4931, 4931, 1, 1, 2637.88, -1844.79, 184.304, 0.262904, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862532, 3634390, 750, 4931, 4931, 1, 1, 2640.03, -1857.3, 186.114, 0.0390658, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862533, 3634390, 750, 4931, 4931, 1, 1, 2623.52, -1857.94, 181.894, 0.0390658, 60, 0, 0, 'Ashenvale: Defend the Tree! (DC)'),
(15862534, 3634492, 750, 4931, 4931, 1, 1, 2782.63, -377.885, 107.601, 5.16617, 60, 0, 0, 'Ashenvale: Blastranaar! (DC)'),
(15862535, 3634492, 750, 4931, 4931, 1, 1, 2638.9, -425.036, 109.674, 3.22886, 60, 0, 0, 'Ashenvale: Blastranaar! (DC)'),
(15862536, 3634492, 750, 4931, 4931, 1, 1, 2743.25, -325.896, 108.919, 5.16617, 60, 0, 0, 'Ashenvale: Blastranaar! (DC)'),
(15862537, 3634492, 750, 4931, 4931, 1, 1, 2790.78, -275.021, 107.714, 1.95477, 60, 0, 0, 'Ashenvale: Blastranaar! (DC)'),
(15862538, 3634492, 750, 4931, 4931, 1, 1, 2691.39, -384.193, 108.93, 0.0349066, 60, 0, 0, 'Ashenvale: Blastranaar! (DC)');

UPDATE `creature` SET `equipment_id` = 1 WHERE `id` = 3634390 AND `guid` BETWEEN 15862510 AND 15862538;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `id` = 3632856 AND `guid` IN (16600285, 16600286, 16600287, 16600288, 16600289, 16600290, 16600291, 16600292, 16600293, 16600294);
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `id` = 3634492 AND `guid` IN (16605156, 16605158, 16605160, 16605162);
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `id` = 43575 AND `guid` IN (8212006, 8212007, 8212008, 8212009, 8212010);
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `id` = 43394 AND `guid` IN (8211678, 8211679, 8211680, 8211681);
