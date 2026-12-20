-- DarkChaos audit 2026-12-19 (round 2): patrols on the custom maps.
-- 77 spawns stood still (MovementType 0/1) while their copy in the source DB (found by name + position) walks a
-- path. The path is copied from that spawn (cata_world or nelt_world waypoint_data), shifted by the spawn's own
-- height difference where our terrain sits higher/lower (3 paths), and attached via creature_addon.path_id.
-- Path id = guid * 10 (next free id if taken). Waypoint actions are dropped (action 0): their scripts are not here.
-- A new creature_addon row copies the entry's creature_template_addon (mount/bytes/emote/auras), because a
-- guid row replaces the template addon completely (14 of the new rows carry template values).
-- 2 more spawns already had their own path id but MovementType 0: only MovementType is set to 2.
-- Left out:
--   13 source path is per entry, not per spawn
--   1 SmartAI starts its own waypoints
--   6 formation follower
-- Generated 2026-12-19 from the live DB. Re-runnable. Revert: 03_patrols.revert.sql.

-- 5000014 Blackhowl Footsoldier (map 751), source nelt_world guid 256798 path 2091680
DELETE FROM `waypoint_data` WHERE `id` = 50000140;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50000140, 1, -1533.5, 1290.81, 0.350536, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50000140, 2, -1496.17, 1299.98, 0.221139, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000014;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000014, 50000140, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000014;
-- 5000015 Blackhowl Footsoldier (map 751), source nelt_world guid 256799 path 2091650
DELETE FROM `waypoint_data` WHERE `id` = 50000150;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50000150, 1, -1460.6, 1306.84, 0.195261, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50000150, 2, -1473.18, 1303.51, 0.304791, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50000150, 3, -1491.98, 1298.53, 0.277523, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000015;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000015, 50000150, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000015;
-- 5000018 Blackhowl Footsoldier (map 751), source nelt_world guid 256802 path 2091620
DELETE FROM `waypoint_data` WHERE `id` = 50000180;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50000180, 1, -1448.77, 1402.08, 35.5568, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50000180, 2, -1433.85, 1402.14, 35.5568, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000018;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000018, 50000180, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000018;
-- 5000019 Blackhowl Footsoldier (map 751), source nelt_world guid 256803 path 2091600
DELETE FROM `waypoint_data` WHERE `id` = 50000190;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50000190, 1, -1447.9, 1386.04, 35.5568, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50000190, 2, -1435.18, 1386.12, 35.5568, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000019;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000019, 50000190, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000019;
-- 5000024 Blackhowl Footsoldier (map 751), source nelt_world guid 256808 path 2091550
DELETE FROM `waypoint_data` WHERE `id` = 50000240;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50000240, 1, -1407.49, 1367.55, 35.5561, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50000240, 2, -1431.03, 1362.83, 35.5561, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000024;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000024, 50000240, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000024;
-- 5000025 Blackhowl Footsoldier (map 751), source nelt_world guid 256809 path 2091530
DELETE FROM `waypoint_data` WHERE `id` = 50000250;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50000250, 1, -1456.69, 1324.61, 35.8747, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50000250, 2, -1489.13, 1315.64, 35.8741, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000025;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000025, 50000250, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000025;
-- 5000216 Blackhowl Packmaster (map 751), source nelt_world guid 257000 path 2091520
DELETE FROM `waypoint_data` WHERE `id` = 50002160;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50002160, 1, -1462.8, 1317.5, 35.8753, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50002160, 2, -1465.25, 1325.7, 35.8758, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000216;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000216, 50002160, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000216;
-- 5000037 Blackhowl Footsoldier (map 751), source nelt_world guid 256821 path 2091370
DELETE FROM `waypoint_data` WHERE `id` = 50000370;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50000370, 1, -1559.75, 1383.52, 36.1674, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50000370, 2, -1547.62, 1383.3, 36.0053, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000037;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000037, 50000370, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000037;
-- 5000042 Blackhowl Footsoldier (map 751), source nelt_world guid 256826 path 2091290
DELETE FROM `waypoint_data` WHERE `id` = 50000420;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50000420, 1, -1634.28, 1270.28, 20.2834, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50000420, 2, -1672.33, 1269.05, 20.2834, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000042;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000042, 50000420, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000042;
-- 5000050 Blackhowl Footsoldier (map 751), source nelt_world guid 256834 path 2091210
DELETE FROM `waypoint_data` WHERE `id` = 50000500;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50000500, 1, -1801.33, 1533.62, 20.4786, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50000500, 2, -1804.85, 1506.36, 19.7823, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000050;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000050, 50000500, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000050;
-- 5000057 Blackhowl Footsoldier (map 751), source nelt_world guid 256841 path 2091100
DELETE FROM `waypoint_data` WHERE `id` = 50000570;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50000570, 1, -1518.99, 1329.69, 35.557, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50000570, 2, -1523.06, 1344.67, 35.557, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000057;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000057, 50000570, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000057;
-- 5000221 Blackhowl Packmaster (map 751), source nelt_world guid 257005 path 2091030
DELETE FROM `waypoint_data` WHERE `id` = 50002210;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50002210, 1, -1513.33, 1399.04, 35.5562, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50002210, 2, -1513.19, 1388.67, 35.5562, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000221;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000221, 50002210, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000221;
-- 5000064 Blackhowl Footsoldier (map 751), source nelt_world guid 256848 path 2091010
DELETE FROM `waypoint_data` WHERE `id` = 50000640;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50000640, 1, -1505.27, 1418.41, 35.3949, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50000640, 2, -1490.47, 1418.12, 35.5562, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000064;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000064, 50000640, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000064;
-- 5000076 Blackhowl Footsoldier (map 751), source nelt_world guid 256860 path 2090870
DELETE FROM `waypoint_data` WHERE `id` = 50000760;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50000760, 1, -1466.33, 1351.44, 35.557, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50000760, 2, -1503.4, 1341.46, 35.557, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000076;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000076, 50000760, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000076;
-- 5000224 Blackhowl Packmaster (map 751), source nelt_world guid 257008 path 2090730
DELETE FROM `waypoint_data` WHERE `id` = 50002240;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50002240, 1, -1760.89, 1454.7, 20.4217, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50002240, 2, -1804.82, 1453.72, 18.9251, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000224;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000224, 50002240, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000224;
-- 5000105 Blackhowl Footsoldier (map 751), source nelt_world guid 256889 path 2090520
DELETE FROM `waypoint_data` WHERE `id` = 50001050;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50001050, 1, -1833.05, 1419.73, 20.2965, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001050, 2, -1835.59, 1438.75, 20.295, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001050, 3, -1834.91, 1492.3, 20.295, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000105;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000105, 50001050, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000105;
-- 5000114 Blackhowl Footsoldier (map 751), source nelt_world guid 256898 path 2090410
DELETE FROM `waypoint_data` WHERE `id` = 50001140;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50001140, 1, -1808.3, 1336.97, 20.2791, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001140, 2, -1815.49, 1348.89, 20.2786, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001140, 3, -1821.67, 1359.76, 20.2786, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001140, 4, -1826.61, 1369.58, 20.2786, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000114;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000114, 50001140, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000114;
-- 5000127 Blackhowl Footsoldier (map 751), source nelt_world guid 256911 path 2090250
DELETE FROM `waypoint_data` WHERE `id` = 50001270;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50001270, 1, -1778.78, 1289.78, 20.2861, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001270, 2, -1755.28, 1273.3, 1.1128, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000127;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000127, 50001270, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000127;
-- 5000128 Blackhowl Footsoldier (map 751), source nelt_world guid 256912 path 2090220
DELETE FROM `waypoint_data` WHERE `id` = 50001280;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50001280, 1, -1669.24, 1257.44, 0.610321, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001280, 2, -1687.95, 1257.08, 0.515293, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001280, 3, -1707.73, 1259.13, 0.544573, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000128;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000128, 50001280, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000128;
-- 5000129 Blackhowl Footsoldier (map 751), source nelt_world guid 256913 path 2090200
DELETE FROM `waypoint_data` WHERE `id` = 50001290;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50001290, 1, -1581.86, 1278.12, 35.8811, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001290, 2, -1558.12, 1284.76, 18.5198, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001290, 3, -1535.85, 1290.57, 1.66744, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000129;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000129, 50001290, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000129;
-- 5000132 Blackhowl Footsoldier (map 751), source nelt_world guid 256916 path 2090140
DELETE FROM `waypoint_data` WHERE `id` = 50001320;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50001320, 1, -1756.23, 1330.29, 19.866, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001320, 2, -1749.5, 1337.6, 19.8179, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000132;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000132, 50001320, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000132;
-- 5000229 Blackhowl Packmaster (map 751), source nelt_world guid 257013 path 2090120
DELETE FROM `waypoint_data` WHERE `id` = 50002290;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50002290, 1, -1739.67, 1377.47, 19.9381, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50002290, 2, -1753.37, 1363.73, 19.7805, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000229;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000229, 50002290, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000229;
-- 5000134 Blackhowl Footsoldier (map 751), source nelt_world guid 256918 path 2090110
DELETE FROM `waypoint_data` WHERE `id` = 50001340;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50001340, 1, -1742.93, 1369.18, 19.933, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001340, 2, -1723.76, 1355.33, 19.8396, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000134;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000134, 50001340, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000134;
-- 5000250 Blackhowl Sniper (map 751), source nelt_world guid 257034 path 2090090
DELETE FROM `waypoint_data` WHERE `id` = 50002500;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50002500, 1, -1731.61, 1369.0, 19.8321, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50002500, 2, -1742.18, 1356.3, 19.792, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000250;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000250, 50002500, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000250;
-- 5000139 Blackhowl Footsoldier (map 751), source nelt_world guid 256923 path 2090040
DELETE FROM `waypoint_data` WHERE `id` = 50001390;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50001390, 1, -1717.43, 1361.15, 19.7742, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001390, 2, -1725.77, 1344.33, 19.7581, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000139;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000139, 50001390, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000139;
-- 5000231 Blackhowl Packmaster (map 751), source nelt_world guid 257015 path 2089950
DELETE FROM `waypoint_data` WHERE `id` = 50002310;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50002310, 1, -1675.68, 1332.13, 15.5026, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50002310, 2, -1673.58, 1346.74, 15.1351, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000231;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000231, 50002310, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000231;
-- 5000159 Blackhowl Footsoldier (map 751), source nelt_world guid 256943 path 2089810
DELETE FROM `waypoint_data` WHERE `id` = 50001590;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50001590, 1, -1653.86, 1311.52, 20.2941, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001590, 2, -1653.69, 1299.14, 20.2856, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000159;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000159, 50001590, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000159;
-- 5000162 Blackhowl Footsoldier (map 751), source nelt_world guid 256946 path 2089770
DELETE FROM `waypoint_data` WHERE `id` = 50001620;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50001620, 1, -1635.46, 1348.35, 19.824, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001620, 2, -1635.49, 1388.85, 19.9321, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000162;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000162, 50001620, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000162;
-- 5000253 Blackhowl Sniper (map 751), source nelt_world guid 257037 path 2089720
DELETE FROM `waypoint_data` WHERE `id` = 50002530;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50002530, 1, -1628.52, 1310.0, 20.1768, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50002530, 2, -1607.19, 1314.12, 18.1368, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000253;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000253, 50002530, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000253;
-- 5000165 Blackhowl Footsoldier (map 751), source nelt_world guid 256949 path 2089710
DELETE FROM `waypoint_data` WHERE `id` = 50001650;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50001650, 1, -1596.72, 1359.9, 35.9989, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001650, 2, -1596.79, 1326.39, 35.9992, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000165;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000165, 50001650, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000165;
-- 5000167 Blackhowl Footsoldier (map 751), source nelt_world guid 256951 path 2089680
DELETE FROM `waypoint_data` WHERE `id` = 50001670;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50001670, 1, -1599.09, 1323.59, 36.2633, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001670, 2, -1575.87, 1325.1, 36.2632, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000167;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000167, 50001670, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000167;
-- 5000213 Blackhowl Packmaster (map 751), source nelt_world guid 256997 path 2089660
DELETE FROM `waypoint_data` WHERE `id` = 50002130;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50002130, 1, -1575.95, 1292.15, 35.8788, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50002130, 2, -1582.47, 1290.39, 35.8788, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000213;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000213, 50002130, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000213;
-- 5000174 Blackhowl Footsoldier (map 751), source nelt_world guid 256958 path 2089590
DELETE FROM `waypoint_data` WHERE `id` = 50001740;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50001740, 1, -1597.07, 1299.52, 36.0204, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001740, 2, -1562.92, 1308.1, 35.8807, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000174;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000174, 50001740, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000174;
-- 5000175 Blackhowl Footsoldier (map 751), source nelt_world guid 256959 path 2089580
DELETE FROM `waypoint_data` WHERE `id` = 50001750;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50001750, 1, -1578.94, 1318.37, 33.9568, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001750, 2, -1598.11, 1315.89, 21.6964, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000175;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000175, 50001750, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000175;
-- 5000182 Blackhowl Footsoldier (map 751), source nelt_world guid 256966 path 2089510
DELETE FROM `waypoint_data` WHERE `id` = 50001820;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50001820, 1, -1545.67, 1372.05, 36.0051, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001820, 2, -1559.45, 1372.92, 36.1674, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000182;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000182, 50001820, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000182;
-- 5000183 Blackhowl Footsoldier (map 751), source nelt_world guid 256967 path 2089500
DELETE FROM `waypoint_data` WHERE `id` = 50001830;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50001830, 1, -1550.88, 1346.32, 35.5559, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001830, 2, -1565.84, 1346.41, 35.5561, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000183;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000183, 50001830, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000183;
-- 5000190 Blackhowl Footsoldier (map 751), source nelt_world guid 256974 path 2089410
DELETE FROM `waypoint_data` WHERE `id` = 50001900;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50001900, 1, -1499.13, 1362.44, 35.5562, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50001900, 2, -1507.73, 1362.86, 35.5562, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000190;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000190, 50001900, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000190;
-- 5000215 Blackhowl Packmaster (map 751), source nelt_world guid 256999 path 2089270
DELETE FROM `waypoint_data` WHERE `id` = 50002150;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50002150, 1, -1459.07, 1417.71, 35.5567, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50002150, 2, -1466.12, 1417.84, 35.5567, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000215;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000215, 50002150, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000215;
-- 5000203 Blackhowl Footsoldier (map 751), source nelt_world guid 256987 path 2089200
DELETE FROM `waypoint_data` WHERE `id` = 50002030;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50002030, 1, -1464.99, 1386.06, 36.0051, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50002030, 2, -1485.63, 1386.3, 35.8795, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000203;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000203, 50002030, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000203;
-- 5000208 Blackhowl Footsoldier (map 751), source nelt_world guid 256992 path 2089140
DELETE FROM `waypoint_data` WHERE `id` = 50002080;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50002080, 1, -1425.55, 1357.15, 35.5557, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50002080, 2, -1440.12, 1353.22, 35.5557, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000208;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000208, 50002080, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000208;
-- 5000212 Blackhowl Footsoldier (map 751), source nelt_world guid 256996 path 2089100
DELETE FROM `waypoint_data` WHERE `id` = 50002120;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50002120, 1, -1413.67, 1311.77, 36.4278, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50002120, 2, -1428.47, 1307.95, 36.4278, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000212;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000212, 50002120, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000212;
-- 16715916 Dark Ranger (map 751), source nelt_world guid 216636 path 66657687
DELETE FROM `waypoint_data` WHERE `id` = 167159160;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(167159160, 1, 1366.51, 1068.69, 53.0116, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167159160, 2, 1374.39, 1075.99, 52.9633, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167159160, 3, 1379.34, 1081.56, 52.4998, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167159160, 4, 1383.98, 1086.79, 53.113, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167159160, 5, 1390.21, 1090.98, 55.2996, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167159160, 6, 1397.06, 1093.96, 58.3695, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167159160, 7, 1403.93, 1095.32, 60.4239, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167159160, 8, 1408.09, 1091.57, 60.478, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167159160, 9, 1413.97, 1086.27, 60.478, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167159160, 10, 1404.9, 1065.03, 60.478, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167159160, 11, 1416.15, 1088.04, 60.478, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167159160, 12, 1403.87, 1094.77, 60.4098, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167159160, 13, 1395.49, 1095.22, 57.7391, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167159160, 14, 1391.23, 1092.37, 55.7442, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167159160, 15, 1386.11, 1087.94, 53.7414, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167159160, 16, 1381.21, 1082.93, 52.6544, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167159160, 17, 1365.91, 1067.24, 52.949, 0, 0.0, 0, 0, 0, 0, 100, 0);
UPDATE `creature_addon` SET `path_id` = 167159160 WHERE `guid` = 16715916;
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 16715916;
-- 16714337 Hammerfall Guardian (map 751), source nelt_world guid 20537 path 10000248
DELETE FROM `waypoint_data` WHERE `id` = 167143370;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(167143370, 1, -1041.6, -3549.51, 55.0004, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143370, 2, -1028.47, -3554.2, 56.343, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143370, 3, -1022.02, -3556.52, 56.5096, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143370, 4, -1019.78, -3573.65, 56.8174, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143370, 5, -1004.9, -3537.26, 56.9182, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143370, 6, -990.852, -3525.81, 56.6543, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143370, 7, -984.119, -3509.21, 56.6138, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143370, 8, -978.437, -3498.99, 56.3066, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143370, 9, -972.103, -3495.13, 55.0388, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143370, 10, -951.42, -3482.94, 51.3115, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143370, 11, -966.2, -3494.78, 53.5003, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143370, 12, -972.947, -3499.78, 55.6879, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143370, 13, -986.838, -3511.71, 56.9017, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143370, 14, -995.843, -3531.95, 56.8027, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143370, 15, -1021.25, -3541.94, 56.4916, 0, 0.0, 0, 0, 0, 0, 100, 0);
UPDATE `creature_addon` SET `path_id` = 167143370 WHERE `guid` = 16714337;
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 16714337;
-- 16714338 Hammerfall Guardian (map 751), source nelt_world guid 20540 path 10000249
DELETE FROM `waypoint_data` WHERE `id` = 167143380;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(167143380, 1, -1066.52, -3551.09, 52.1713, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143380, 2, -1087.93, -3551.7, 49.7756, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143380, 3, -1134.34, -3545.99, 50.846, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143380, 4, -1149.59, -3536.18, 49.3637, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143380, 5, -1132.08, -3546.03, 50.622, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143380, 6, -1103.23, -3557.95, 48.4816, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143380, 7, -1044.26, -3550.88, 54.8278, 0, 0.0, 0, 0, 0, 0, 100, 0);
UPDATE `creature_addon` SET `path_id` = 167143380 WHERE `guid` = 16714338;
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 16714338;
-- 16713980 Refuge Pointe Defender (map 751), source nelt_world guid 69978 path 10000244
DELETE FROM `waypoint_data` WHERE `id` = 167139800;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(167139800, 1, -1293.55, -2467.62, 34.8257, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167139800, 2, -1273.56, -2489.65, 23.8874, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167139800, 3, -1249.76, -2521.39, 19.8969, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167139800, 4, -1239.21, -2547.04, 20.7328, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167139800, 5, -1266.0, -2501.04, 20.9083, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167139800, 6, -1276.7, -2484.12, 26.106, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167139800, 7, -1288.52, -2473.41, 32.2208, 0, 0.0, 0, 0, 0, 0, 100, 0);
UPDATE `creature_addon` SET `path_id` = 167139800 WHERE `guid` = 16713980;
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 16713980;
-- 16714023 Refuge Pointe Defender (map 751), source nelt_world guid 69962 path 10000245
DELETE FROM `waypoint_data` WHERE `id` = 167140230;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(167140230, 1, -1235.44, -2557.16, 24.2582, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167140230, 2, -1229.44, -2541.7, 22.695, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167140230, 3, -1221.22, -2534.93, 23.4747, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167140230, 4, -1244.64, -2520.05, 22.3321, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167140230, 5, -1254.22, -2533.51, 22.4649, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167140230, 6, -1241.82, -2548.64, 23.0208, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167140230, 7, -1234.24, -2559.4, 24.8169, 0, 0.0, 0, 0, 0, 0, 100, 0);
UPDATE `creature_addon` SET `path_id` = 167140230 WHERE `guid` = 16714023;
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 16714023;
-- 16714340 Hammerfall Guardian (map 751), source nelt_world guid 20527 path 10000247
DELETE FROM `waypoint_data` WHERE `id` = 167143400;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(167143400, 1, -969.173, -3507.42, 56.4173, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143400, 2, -952.005, -3512.41, 56.981, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143400, 3, -943.627, -3513.02, 61.835, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143400, 4, -937.679, -3513.18, 65.5596, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143400, 5, -932.851, -3513.3, 68.4427, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143400, 6, -928.095, -3513.1, 70.2136, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143400, 7, -882.487, -3511.38, 72.1451, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143400, 8, -927.352, -3513.3, 70.3305, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143400, 9, -930.918, -3513.46, 69.1176, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143400, 10, -935.937, -3513.0, 66.6345, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143400, 11, -943.566, -3512.92, 62.4471, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143400, 12, -948.762, -3512.68, 58.6367, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143400, 13, -954.496, -3512.42, 56.9771, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167143400, 14, -985.06, -3504.35, 56.8433, 0, 0.0, 0, 0, 0, 0, 100, 0);
UPDATE `creature_addon` SET `path_id` = 167143400 WHERE `guid` = 16714340;
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 16714340;
-- 16720702 Carendin Halgar (map 751), source nelt_world guid 49599 path 10000179
DELETE FROM `waypoint_data` WHERE `id` = 167207020;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(167207020, 1, 1719.72, 52.1088, -62.285, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167207020, 2, 1721.28, 43.2147, -62.284, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167207020, 3, 1720.58, 35.827, -62.2895, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167207020, 4, 1710.57, 24.9139, -62.2928, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167207020, 5, 1694.26, 27.0891, -62.2964, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167207020, 6, 1690.06, 35.9875, -62.3131, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167207020, 7, 1686.57, 43.3949, -62.2937, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167207020, 8, 1698.04, 57.4362, -62.2919, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167207020, 9, 1708.82, 57.6999, -62.2918, 0, 0.0, 0, 0, 0, 0, 100, 0);
UPDATE `creature_addon` SET `path_id` = 167207020 WHERE `guid` = 16720702;
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 16720702;
-- 16718889 Deathguard Randolph (map 751), source nelt_world guid 12938 path 10000068
DELETE FROM `waypoint_data` WHERE `id` = 167188890;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(167188890, 1, 1881.78, 1588.37, 90.5851, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167188890, 2, 1819.0, 1589.88, 96.7033, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167188890, 3, 1872.11, 1588.22, 91.7702, 0, 0.0, 0, 0, 0, 0, 100, 0);
UPDATE `creature_addon` SET `path_id` = 167188890 WHERE `guid` = 16718889;
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 16718889;
-- 16721447 Deathstalker Commander Belmont (map 751), source nelt_world guid 219530 path 2195300
DELETE FROM `waypoint_data` WHERE `id` = 167214470;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(167214470, 1, -926.276, 1632.31, 68.381, 0, 0.0, 0, 0, 0, 0, 100, 0),
(167214470, 2, -934.451, 1631.94, 68.382, 0, 0.0, 0, 0, 0, 0, 100, 0);
UPDATE `creature_addon` SET `path_id` = 167214470 WHERE `guid` = 16721447;
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 16721447;
-- 9034005 High Warlord Cromush (map 751), source nelt_world guid 221979 path 2219790
DELETE FROM `waypoint_data` WHERE `id` = 90340050;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(90340050, 1, -202.593, 1301.06, 41.3216, 0, 0.0, 0, 0, 0, 0, 100, 0),
(90340050, 2, -216.548, 1316.48, 39.5218, 0, 0.0, 0, 0, 0, 0, 100, 0),
(90340050, 3, -204.226, 1302.9, 41.0482, 0, 0.0, 0, 0, 0, 0, 100, 0),
(90340050, 4, -183.829, 1296.8, 43.1539, 0, 0.0, 0, 0, 0, 0, 100, 0),
(90340050, 5, -171.511, 1282.9, 46.561, 0, 0.0, 0, 0, 0, 0, 100, 0),
(90340050, 6, -169.409, 1277.19, 47.8086, 0, 0.0, 0, 0, 0, 0, 100, 0),
(90340050, 7, -164.989, 1274.81, 48.6115, 0, 0.0, 25000, 0, 0, 0, 100, 0),
(90340050, 8, -173.6, 1284.41, 46.0588, 0, 0.0, 0, 0, 0, 0, 100, 0),
(90340050, 9, -182.466, 1289.58, 44.1483, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 9034005;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(9034005, 90340050, 0, 0, 257, 0, 3, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 9034005;
-- 5000008 Blackhowl Footsoldier (map 751), source nelt_world guid 256792 path 2091780
DELETE FROM `waypoint_data` WHERE `id` = 50000080;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50000080, 1, -1636.38, 1317.13, 19.6829, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50000080, 2, -1636.02, 1345.48, 19.8212, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000008;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000008, 50000080, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000008;
-- 5000001 Blackhowl Footsoldier (map 751), source nelt_world guid 256785 path 2091890
DELETE FROM `waypoint_data` WHERE `id` = 50000010;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50000010, 1, -1768.05, 1354.44, 19.7262, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50000010, 2, -1750.66, 1336.48, 19.8514, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000001;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000001, 50000010, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000001;
-- 5000002 Blackhowl Footsoldier (map 751), source nelt_world guid 256786 path 2091870
DELETE FROM `waypoint_data` WHERE `id` = 50000020;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50000020, 1, -1756.13, 1338.0, 19.8935, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50000020, 2, -1767.4, 1350.2, 19.4949, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000002;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000002, 50000020, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000002;
-- 5000007 Blackhowl Footsoldier (map 751), source nelt_world guid 256791 path 2091800
DELETE FROM `waypoint_data` WHERE `id` = 50000070;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(50000070, 1, -1661.04, 1386.59, 15.135, 0, 0.0, 0, 0, 0, 0, 100, 0),
(50000070, 2, -1646.93, 1393.84, 19.6616, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 5000007;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(5000007, 50000070, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 5000007;
-- 10065800 Muigin (map 752), source cata_world guid 364690 path 3646900
DELETE FROM `waypoint_data` WHERE `id` = 100658000;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(100658000, 1, -7547.96, -1501.41, -247.617, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(100658000, 2, -7543.96, -1501.15, -247.747, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(100658000, 3, -7543.96, -1503.4, -247.497, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(100658000, 4, -7543.84, -1501.2, -247.82, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(100658000, 5, -7544.09, -1503.45, -247.57, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(100658000, 6, -7544.09, -1504.7, -247.57, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(100658000, 7, -7547.52, -1504.99, -247.441, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(100658000, 8, -7547.94, -1501.44, -247.606, NULL, 0.0, 0, 0, 0, 0, 100, 0);
UPDATE `creature_addon` SET `path_id` = 100658000 WHERE `guid` = 10065800;
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 10065800;
-- 10065797 Larion (map 752), source cata_world guid 364704 path 3647040
DELETE FROM `waypoint_data` WHERE `id` = 100657970;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(100657970, 1, -7533.62, -1598.21, -247.184, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(100657970, 2, -7533.62, -1599.96, -247.184, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(100657970, 3, -7533.69, -1600.03, -247.303, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(100657970, 4, -7533.69, -1601.78, -247.303, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(100657970, 5, -7536.94, -1601.53, -247.053, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(100657970, 6, -7536.99, -1601.48, -247.131, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(100657970, 7, -7537.49, -1601.48, -247.131, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(100657970, 8, -7537.24, -1599.98, -247.131, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(100657970, 9, -7537.35, -1601.5, -247.035, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(100657970, 10, -7537.35, -1600.0, -247.035, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(100657970, 11, -7537.1, -1598.5, -247.035, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(100657970, 12, -7533.78, -1598.21, -247.187, NULL, 0.0, 0, 0, 0, 0, 100, 0);
UPDATE `creature_addon` SET `path_id` = 100657970 WHERE `guid` = 10065797;
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 10065797;
-- 14050386 Twilight Fire Guard (map 753), source cata_world guid 359441 path 3594410
DELETE FROM `waypoint_data` WHERE `id` = 140503860;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(140503860, 1, -6645.79, -736.074, 247.708, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140503860, 2, -6647.13, -752.608, 248.531, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140503860, 3, -6674.18, -761.246, 246.096, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140503860, 4, -6696.79, -766.36, 236.779, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140503860, 5, -6709.67, -755.167, 235.038, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140503860, 6, -6721.57, -745.498, 236.047, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140503860, 7, -6723.67, -732.734, 235.011, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140503860, 8, -6717.35, -719.757, 237.824, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140503860, 9, -6719.47, -708.601, 239.143, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140503860, 10, -6717.35, -719.757, 237.824, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140503860, 11, -6723.71, -732.475, 234.951, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140503860, 12, -6721.57, -745.498, 236.047, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140503860, 13, -6709.88, -754.999, 235.113, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140503860, 14, -6696.79, -766.36, 236.779, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140503860, 15, -6674.18, -761.246, 246.096, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140503860, 16, -6647.13, -752.608, 248.531, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140503860, 17, -6645.79, -736.074, 247.708, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140503860, 18, -6656.21, -731.607, 244.974, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140503860, 19, -6667.89, -717.902, 238.516, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140503860, 20, -6656.21, -731.607, 244.974, NULL, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 14050386;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(14050386, 140503860, 0, 0, 1, 0, 0, '18968');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 14050386;
-- 14050359 Twilight Fire Guard (map 753), source cata_world guid 359443 path 3594430
DELETE FROM `waypoint_data` WHERE `id` = 140503590;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(140503590, 1, -6470.11, -894.34, 324.171, NULL, 0.0, 23000, 0, 0, 0, 100, 0),
(140503590, 2, -6470.11, -894.34, 324.171, NULL, 0.0, 2000, 0, 0, 0, 100, 0),
(140503590, 3, -6470.11, -894.34, 324.171, 3.78736, 0.0, 500, 0, 0, 0, 100, 0),
(140503590, 4, -6470.11, -894.34, 324.171, NULL, 0.0, 2000, 0, 0, 0, 100, 0),
(140503590, 5, -6470.11, -894.34, 324.171, 6.24828, 0.0, 1000, 0, 0, 0, 100, 0);
UPDATE `creature_addon` SET `path_id` = 140503590 WHERE `guid` = 14050359;
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 14050359;
-- 14050401 Twilight Geomancer (map 753), source cata_world guid 359477 path 3594770
DELETE FROM `waypoint_data` WHERE `id` = 140504010;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(140504010, 1, -6470.11, -894.34, 324.171, NULL, 0.0, 23000, 0, 0, 0, 100, 0),
(140504010, 2, -6470.11, -894.34, 324.171, NULL, 0.0, 2000, 0, 0, 0, 100, 0),
(140504010, 3, -6470.11, -894.34, 324.171, 3.78736, 0.0, 500, 0, 0, 0, 100, 0),
(140504010, 4, -6470.11, -894.34, 324.171, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140504010, 5, -6470.11, -894.34, 324.171, NULL, 0.0, 3000, 0, 0, 0, 100, 0),
(140504010, 6, -6470.11, -894.34, 324.171, 6.24828, 0.0, 1000, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 14050401;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(14050401, 140504010, 0, 0, 1, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 14050401;
-- 14061737 Enslaved Archaeologist (map 753), source cata_world guid 359535 path 3595350
DELETE FROM `waypoint_data` WHERE `id` = 140617370;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(140617370, 1, -6432.58, -1215.31, 180.799, 1.55334, 0.0, 1000, 0, 1, 0, 100, 0),
(140617370, 2, -6432.58, -1215.31, 180.799, NULL, 0.0, 42000, 0, 0, 0, 100, 0),
(140617370, 3, -6432.58, -1215.31, 180.799, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140617370, 4, -6460.12, -1252.2, 180.477, NULL, 0.0, 1000, 0, 0, 0, 100, 0),
(140617370, 5, -6460.12, -1252.2, 180.477, NULL, 0.0, 31000, 0, 0, 0, 100, 0),
(140617370, 6, -6460.12, -1252.2, 180.477, NULL, 0.0, 27000, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 14061737;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(14061737, 140617370, 0, 0, 1, 69, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 14061737;
-- 14061736 Enslaved Archaeologist (map 753), source cata_world guid 359536 path 3595360
DELETE FROM `waypoint_data` WHERE `id` = 140617360;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(140617360, 1, -6454.82, -1196.93, 180.932, 1.0472, 0.0, 1000, 0, 1, 0, 100, 0),
(140617360, 2, -6454.82, -1196.93, 180.932, NULL, 0.0, 37000, 0, 0, 0, 100, 0),
(140617360, 3, -6454.82, -1196.93, 180.932, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140617360, 4, -6461.54, -1251.62, 180.455, NULL, 0.0, 1000, 0, 0, 0, 100, 0),
(140617360, 5, -6461.54, -1251.62, 180.455, NULL, 0.0, 25000, 0, 0, 0, 100, 0),
(140617360, 6, -6461.54, -1251.62, 180.455, NULL, 0.0, 20000, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 14061736;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(14061736, 140617360, 0, 0, 1, 69, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 14061736;
-- 14061738 Enslaved Archaeologist (map 753), source cata_world guid 359537 path 3595370
DELETE FROM `waypoint_data` WHERE `id` = 140617380;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(140617380, 1, -6478.13, -1212.84, 180.078, 1.8326, 0.0, 1000, 0, 1, 0, 100, 0),
(140617380, 2, -6478.13, -1212.84, 180.078, NULL, 0.0, 28000, 0, 0, 0, 100, 0),
(140617380, 3, -6478.13, -1212.84, 180.078, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140617380, 4, -6463.0, -1251.81, 180.445, NULL, 0.0, 1000, 0, 0, 0, 100, 0),
(140617380, 5, -6463.0, -1251.81, 180.445, NULL, 0.0, 43000, 0, 0, 0, 100, 0),
(140617380, 6, -6463.0, -1251.81, 180.445, NULL, 0.0, 13000, 0, 0, 0, 100, 0);
UPDATE `creature_addon` SET `path_id` = 140617380 WHERE `guid` = 14061738;
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 14061738;
-- 14061732 Enslaved Archaeologist (map 753), source cata_world guid 359538 path 3595380
DELETE FROM `waypoint_data` WHERE `id` = 140617320;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(140617320, 1, -6499.06, -1212.11, 180.353, 1.5708, 0.0, 1000, 0, 1, 0, 100, 0),
(140617320, 2, -6499.06, -1212.11, 180.353, NULL, 0.0, 22000, 0, 0, 0, 100, 0),
(140617320, 3, -6499.06, -1212.11, 180.353, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140617320, 4, -6463.88, -1252.34, 180.445, NULL, 0.0, 1000, 0, 0, 0, 100, 0),
(140617320, 5, -6463.88, -1252.34, 180.445, NULL, 0.0, 37000, 0, 0, 0, 100, 0),
(140617320, 6, -6463.88, -1252.34, 180.445, NULL, 0.0, 15000, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 14061732;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(14061732, 140617320, 0, 0, 1, 69, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 14061732;
-- 14062742 Dark Iron Lookout (map 753), source cata_world guid 359549 path 3595490
DELETE FROM `waypoint_data` WHERE `id` = 140627420;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(140627420, 1, -6940.63, -1479.13, 235.695, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140627420, 2, -6947.82, -1483.78, 236.127, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140627420, 3, -6954.58, -1488.57, 237.988, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140627420, 4, -6960.09, -1492.49, 240.711, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140627420, 5, -6954.58, -1488.57, 237.988, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140627420, 6, -6947.82, -1483.78, 236.127, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140627420, 7, -6940.63, -1479.13, 235.695, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140627420, 8, -6933.64, -1473.94, 236.75, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140627420, 9, -6927.6, -1469.27, 238.963, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140627420, 10, -6924.58, -1467.45, 239.351, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140627420, 11, -6927.6, -1469.27, 238.963, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(140627420, 12, -6933.64, -1473.94, 236.75, NULL, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 14062742;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(14062742, 140627420, 0, 0, 1, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 14062742;
-- 14230070 Minister Letherio (map 753), source cata_world guid 359748 path 3597480
DELETE FROM `waypoint_data` WHERE `id` = 142300700;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(142300700, 1, -6636.78, -649.983, 241.776, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(142300700, 2, -6636.35, -646.354, 241.898, 0.226893, 0.0, 3000, 0, 0, 0, 100, 0),
(142300700, 3, -6636.35, -646.354, 241.898, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(142300700, 4, -6639.62, -640.309, 241.735, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(142300700, 5, -6642.24, -638.634, 241.494, 1.51844, 0.0, 3000, 0, 0, 0, 100, 0),
(142300700, 6, -6646.29, -656.899, 241.297, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(142300700, 7, -6639.7, -657.064, 241.468, 4.60767, 0.0, 3000, 0, 0, 0, 100, 0),
(142300700, 8, -6636.73, -655.108, 241.586, 5.44543, 0.0, 3000, 0, 0, 0, 100, 0);
UPDATE `creature_addon` SET `path_id` = 142300700 WHERE `guid` = 14230070;
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 14230070;
-- 15300638 Fire Hawk (map 861), source cata_world guid 395743 path 3957430
DELETE FROM `waypoint_data` WHERE `id` = 153006380;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(153006380, 1, 1436.99, 599.25, 94.944, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(153006380, 2, 1426.79, 589.295, 95.0302, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(153006380, 3, 1424.01, 578.924, 93.9719, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(153006380, 4, 1422.2, 567.884, 92.2157, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(153006380, 5, 1415.73, 562.93, 90.8731, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(153006380, 6, 1422.2, 567.884, 92.2157, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(153006380, 7, 1424.01, 578.924, 93.9719, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(153006380, 8, 1426.79, 589.295, 95.0302, NULL, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 15300638;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(15300638, 153006380, 0, 0, 0, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 15300638;
-- 9850039 Stone Trogg Rock Flinger (map 644), source nelt_world guid 194945 path 194945
DELETE FROM `waypoint_data` WHERE `id` = 98500390;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(98500390, 1, -337.794, 318.667, 82.146, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500390, 2, -339.07, 332.603, 77.9784, 0, 0.0, 5000, 0, 0, 0, 100, 0),
(98500390, 3, -341.487, 345.784, 75.9168, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500390, 4, -330.77, 350.365, 75.9151, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500390, 5, -319.793, 344.248, 75.9093, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500390, 6, -320.771, 335.564, 77.0991, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500390, 7, -322.129, 329.269, 78.984, 0, 0.0, 2000, 0, 0, 0, 100, 0),
(98500390, 8, -323.085, 319.451, 81.9108, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500390, 9, -323.052, 310.114, 84.7135, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500390, 10, -321.144, 295.687, 88.936, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500390, 11, -320.398, 286.97, 89.1232, 0, 0.0, 2000, 0, 0, 0, 100, 0),
(98500390, 12, -319.529, 278.9, 89.1249, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500390, 13, -311.739, 271.861, 89.1251, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500390, 14, -322.162, 266.512, 89.1251, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500390, 15, -331.705, 264.381, 89.1255, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500390, 16, -337.92, 269.446, 89.1255, 0, 0.0, 2000, 0, 0, 0, 100, 0),
(98500390, 17, -340.381, 279.732, 89.1255, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500390, 18, -339.369, 289.58, 89.1241, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500390, 19, -338.831, 299.468, 87.8297, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 9850039;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(9850039, 98500390, 0, 0, 1, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 9850039;
-- 9850002 Stone Trogg Rock Flinger (map 644), source nelt_world guid 194934 path 194934
DELETE FROM `waypoint_data` WHERE `id` = 98500020;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(98500020, 1, -341.42, 446.931, 89.1228, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500020, 2, -339.356, 440.726, 89.1228, 0, 0.0, 5000, 0, 0, 0, 100, 0),
(98500020, 3, -338.48, 431.422, 86.9354, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500020, 4, -337.324, 422.15, 84.14, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500020, 5, -337.197, 413.401, 81.5139, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500020, 6, -337.731, 405.264, 79.1203, 0, 0.0, 2000, 0, 0, 0, 100, 0),
(98500020, 7, -338.247, 398.283, 77.099, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500020, 8, -340.878, 386.319, 75.9145, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500020, 9, -336.799, 383.069, 75.9145, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500020, 10, -331.048, 382.324, 75.9145, 0, 0.0, 2000, 0, 0, 0, 100, 0),
(98500020, 11, -320.843, 391.724, 75.9015, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500020, 12, -320.151, 395.76, 76.3623, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500020, 13, -321.208, 404.44, 78.8847, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500020, 14, -322.141, 416.088, 82.3204, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500020, 15, -322.011, 424.242, 84.7691, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500020, 16, -321.304, 432.366, 87.2338, 0, 0.0, 2000, 0, 0, 0, 100, 0),
(98500020, 17, -320.459, 441.074, 89.1606, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500020, 18, -319.596, 450.816, 89.1457, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500020, 19, -318.017, 457.002, 89.1507, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500020, 20, -313.539, 462.303, 89.1346, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500020, 21, -317.637, 469.03, 89.1316, 0, 0.0, 2000, 0, 0, 0, 100, 0),
(98500020, 22, -325.022, 469.639, 89.1382, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500020, 23, -334.953, 469.23, 89.1258, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500020, 24, -338.802, 464.418, 89.1258, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 9850002;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(9850002, 98500020, 0, 0, 1, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 9850002;
-- 9850018 Stone Trogg Rock Flinger (map 644), source nelt_world guid 194952 path 194952
DELETE FROM `waypoint_data` WHERE `id` = 98500180;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(98500180, 1, -232.221, 331.153, 78.4174, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500180, 2, -233.761, 342.101, 75.9035, 0, 0.0, 5000, 0, 0, 0, 100, 0),
(98500180, 3, -233.997, 349.001, 75.91, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500180, 4, -228.236, 349.906, 75.9118, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500180, 5, -214.805, 346.609, 75.912, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500180, 6, -214.665, 337.922, 76.3675, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500180, 7, -215.208, 328.599, 79.1839, 0, 0.0, 2000, 0, 0, 0, 100, 0),
(98500180, 8, -215.058, 314.005, 83.549, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500180, 9, -213.71, 296.024, 88.8412, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500180, 10, -214.142, 280.307, 89.1245, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500180, 11, -208.41, 273.756, 89.125, 0, 0.0, 2000, 0, 0, 0, 100, 0),
(98500180, 12, -219.185, 266.333, 89.125, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500180, 13, -229.474, 268.129, 89.1254, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500180, 14, -232.598, 275.478, 89.1254, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500180, 15, -232.689, 290.024, 89.1239, 0, 0.0, 2000, 0, 0, 0, 100, 0),
(98500180, 16, -232.507, 294.652, 89.1235, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500180, 17, -231.178, 309.47, 84.9044, 0, 0.0, 0, 0, 0, 0, 100, 0),
(98500180, 18, -231.683, 319.955, 81.7628, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 9850018;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(9850018, 98500180, 0, 0, 1, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 9850018;
-- 339747 Trogg Dweller (map 670), source nelt_world guid 190541 path 19054100
DELETE FROM `waypoint_data` WHERE `id` = 3397470;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(3397470, 1, -560.49, -249.753, 276.449, 0, 0.0, 0, 0, 1, 0, 100, 0),
(3397470, 2, -560.033, -250.459, 276.446, 0, 0.0, 11500, 0, 1, 0, 100, 0),
(3397470, 3, -532.998, -241.214, 276.399, 0, 0.0, 11500, 0, 1, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 339747;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(339747, 3397470, 0, 0, 1, 0, 3, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 339747;
-- 254072 Bound Deluge (map 671), source cata_world guid 254072 path 2540720
DELETE FROM `waypoint_data` WHERE `id` = 2540720;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(2540720, 1, -971.889, -608.387, 831.905, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(2540720, 2, -981.156, -603.071, 831.903, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(2540720, 3, -995.457, -602.689, 831.902, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(2540720, 4, -971.889, -608.387, 831.905, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(2540720, 5, -981.156, -603.071, 831.903, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(2540720, 6, -995.457, -602.689, 831.902, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(2540720, 7, -971.889, -608.387, 831.905, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(2540720, 8, -964.018, -600.738, 831.905, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(2540720, 9, -971.889, -608.387, 831.905, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(2540720, 10, -981.156, -603.071, 831.903, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(2540720, 11, -995.457, -602.689, 831.902, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(2540720, 12, -1010.36, -604.818, 831.901, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(2540720, 13, -981.156, -603.071, 831.903, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(2540720, 14, -995.457, -602.689, 831.902, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(2540720, 15, -995.457, -602.689, 831.902, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(2540720, 16, -981.156, -603.071, 831.903, NULL, 0.0, 0, 0, 0, 0, 100, 0);
UPDATE `creature_addon` SET `path_id` = 2540720 WHERE `guid` = 254072;
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 254072;
-- 254074 Bound Deluge (map 671), source cata_world guid 254074 path 2540740
DELETE FROM `waypoint_data` WHERE `id` = 2540740;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(2540740, 1, -978.3, -582.661, 831.901, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(2540740, 2, -1007.61, -582.665, 831.9, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(2540740, 3, -978.3, -582.661, 831.901, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(2540740, 4, -968.924, -582.823, 831.901, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(2540740, 5, -978.3, -582.661, 831.901, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(2540740, 6, -1007.61, -582.665, 831.9, NULL, 0.0, 0, 0, 0, 0, 100, 0),
(2540740, 7, -1037.83, -582.778, 831.902, NULL, 0.0, 0, 0, 0, 0, 100, 0);
UPDATE `creature_addon` SET `path_id` = 2540740 WHERE `guid` = 254074;
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 254074;
-- 339718 Twilight-Shifter (map 671), source nelt_world guid 222364 path 6766170
DELETE FROM `waypoint_data` WHERE `id` = 3397180;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(3397180, 1, -1116.22, -788.766, 835.006, 0, 0.0, 0, 0, 0, 0, 100, 0),
(3397180, 2, -1116.47, -810.316, 835.006, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 339718;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(339718, 3397180, 0, 0, 1, 0, 3, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 339718;
-- 339727 Twilight-Shifter (map 671), source nelt_world guid 222362 path 6766172
DELETE FROM `waypoint_data` WHERE `id` = 3397270;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(3397270, 1, -1204.03, -807.931, 835.044, 0, 0.0, 0, 0, 0, 0, 100, 0),
(3397270, 2, -1204.29, -790.447, 835.044, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 339727;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(339727, 3397270, 0, 0, 1, 0, 3, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 339727;
-- 254250 Twilight-Shifter (map 671), source nelt_world guid 222361 path 6766173
DELETE FROM `waypoint_data` WHERE `id` = 2542500;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(2542500, 1, -1208.1, -811.219, 835.046, 0, 0.0, 0, 0, 0, 0, 100, 0),
(2542500, 2, -1208.13, -787.816, 835.044, 0, 0.0, 0, 0, 0, 0, 100, 0);
UPDATE `creature_addon` SET `path_id` = 2542500 WHERE `guid` = 254250;
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 254250;
-- 340515 Rock Borer (map 725), source nelt_world guid 209655 path 2096550
DELETE FROM `waypoint_data` WHERE `id` = 3405150;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(3405150, 1, 1140.05, 964.056, 283.97, 0, 0.0, 0, 0, 0, 0, 100, 0),
(3405150, 2, 1134.15, 965.785, 284.126, 0, 0.0, 0, 0, 0, 0, 100, 0),
(3405150, 3, 1133.05, 961.496, 284.866, 0, 0.0, 0, 0, 0, 0, 100, 0),
(3405150, 4, 1145.12, 957.221, 283.76, 0, 0.0, 0, 0, 0, 0, 100, 0),
(3405150, 5, 1153.32, 960.155, 283.354, 0, 0.0, 0, 0, 0, 0, 100, 0),
(3405150, 6, 1165.86, 977.918, 277.806, 0, 0.0, 0, 0, 0, 0, 100, 0),
(3405150, 7, 1171.2, 995.665, 273.941, 0, 0.0, 0, 0, 0, 0, 100, 0),
(3405150, 8, 1162.14, 1019.0, 269.523, 0, 0.0, 0, 0, 0, 0, 100, 0),
(3405150, 9, 1145.99, 1024.26, 267.74, 0, 0.0, 0, 0, 0, 0, 100, 0),
(3405150, 10, 1143.46, 1018.69, 268.481, 0, 0.0, 0, 0, 0, 0, 100, 0),
(3405150, 11, 1150.96, 1008.37, 270.706, 0, 0.0, 0, 0, 0, 0, 100, 0),
(3405150, 12, 1159.59, 996.517, 273.333, 0, 0.0, 0, 0, 0, 0, 100, 0),
(3405150, 13, 1162.61, 982.832, 277.045, 0, 0.0, 0, 0, 0, 0, 100, 0),
(3405150, 14, 1156.96, 969.219, 281.557, 0, 0.0, 0, 0, 0, 0, 100, 0),
(3405150, 15, 1151.92, 962.771, 283.083, 0, 0.0, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_addon` WHERE `guid` = 340515;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(340515, 3405150, 0, 0, 1, 0, 0, '');
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 340515;
-- 12250898 Blazewing (map 750): own path 130250898 (2 points)
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 12250898;
-- 15820017 Captain Soren Moonfall (map 750): own path 2522650 (8 points)
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 15820017;
