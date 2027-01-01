-- Vale of Eternal Blossoms (map 870, level 230): two more dailies of the Golden Lotus (2026-12-31)
--
-- * Mistfall Village: My Town, It's on Fire (30192, Mayor Shiyo): put out 15 of 48 fires with a click.
-- * Whitepetal Lake: Stunning Display (30291, Ren Firetongue): collect 12 stunned carp, 26 float on the lake.
-- Both givers stand in our Vale already. All fires can be reached on foot from the mayor. Fires and fish come back after 60 seconds and can only
-- be clicked by somebody who has the quest. Pay and level like the other dailies of the Vale; the daily rotation picks from two more quests.
-- Changed against Mists of Pandaria: 15 fires instead of 30, because each one takes a click here (there it was enough to walk over them).
-- Works from the next start of the server, with or without file 73. Can be run again. Undo: 75_golden_lotus_dailies_2_revert.sql.

-- 1. Fires and fish
DELETE FROM `gameobject_template` WHERE `entry` IN (2763787, 2784656);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data3`, `Data5`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(2763787, 10, 396, 'Brazier Fire', '', 'Putting Out', '', 1.4, 1691, 30192, 1, 1, '', '', 0),
(2784656, 3, 242, 'Stunned Whitepetal Carp', '', 'Collecting', '', 2, 1690, 2784656, 1, 0, '', '', 0);

DELETE FROM `gameobject_template_addon` WHERE `entry` IN (2763787, 2784656);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`) VALUES
(2763787, 0, 4, 0, 0),
(2784656, 0, 4, 0, 0);

DELETE FROM `gameobject_loot_template` WHERE `Entry` = 2784656;
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(2784656, 84656, 0, 100, 1, 1, 0, 1, 1, 'Stunned Whitepetal Carp (quest 30291)');

DELETE FROM `gameobject` WHERE `id` IN (2763787, 2784656) AND `guid` IN (15862756, 15862757, 15862758, 15862759, 15862760, 15862761, 15862762, 15862763, 15862764, 15862765, 15862766, 15862767, 15862768, 15862769, 15862770, 15862771, 15862772, 15862773, 15862774, 15862775, 15862776, 15862777, 15862778, 15862779, 15862780, 15862781, 15862782, 15862783, 15862784, 15862785, 15862786, 15862787, 15862788, 15862789, 15862790, 15862791, 15862792, 15862793, 15862794, 15862795, 15862796, 15862797, 15862798, 15862799, 15862800, 15862801, 15862802, 15862803, 15862804, 15862805, 15862806, 15862807, 15862808, 15862809, 15862810, 15862811, 15862812, 15862813, 15862814, 15862815, 15862816, 15862817, 15862818, 15862819, 15862820, 15862821, 15862822, 15862823, 15862824, 15862825, 15862826, 15862827, 15862828, 15862829);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(15862756, 2763787, 870, 5840, 11084, 1, 1, 735.01, 1689.06, 373.92, 0.0000, 0, 0, 0.000000, 1.000000, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862757, 2763787, 870, 5840, 11084, 1, 1, 713.77, 1570.80, 381.56, 2.4000, 0, 0, 0.932039, 0.362358, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862758, 2763787, 870, 5840, 11084, 1, 1, 778.93, 1631.83, 370.61, 4.7999, 0, 0, 0.675500, -0.737360, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862759, 2763787, 870, 5840, 11084, 1, 1, 737.14, 1673.87, 373.90, 0.9167, 0, 0, 0.442469, 0.896784, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862760, 2763787, 870, 5840, 11084, 1, 1, 752.84, 1622.77, 370.61, 3.3167, 0, 0, 0.996170, -0.087442, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862761, 2763787, 870, 5840, 11084, 1, 1, 650.74, 1480.43, 412.39, 5.7166, 0, 0, 0.279519, -0.960140, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862762, 2763787, 870, 5840, 11084, 1, 1, 663.26, 1643.15, 377.83, 1.8334, 0, 0, 0.793598, 0.608442, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862763, 2763787, 870, 5840, 11084, 1, 1, 735.40, 1615.17, 378.65, 4.2334, 0, 0, 0.854658, -0.519191, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862764, 2763787, 870, 5840, 11084, 1, 1, 762.86, 1650.79, 370.61, 0.3501, 0, 0, 0.174157, 0.984718, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862765, 2763787, 870, 5840, 11084, 1, 1, 783.19, 1649.28, 370.61, 2.7501, 0, 0, 0.980903, 0.194499, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862766, 2763787, 870, 5840, 11084, 1, 1, 766.15, 1514.10, 380.64, 5.1501, 0, 0, 0.536718, -0.843762, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862767, 2763787, 870, 5840, 11084, 1, 1, 613.49, 1495.06, 412.45, 1.2669, 0, 0, 0.591929, 0.805990, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862768, 2763787, 870, 5840, 11084, 1, 1, 754.30, 1666.98, 373.53, 3.6668, 0, 0, 0.965717, -0.259596, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862769, 2763787, 870, 5840, 11084, 1, 1, 622.29, 1580.09, 384.39, 6.0668, 0, 0, 0.107982, -0.994153, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862770, 2763787, 870, 5840, 11084, 1, 1, 694.33, 1635.65, 378.25, 2.1836, 0, 0, 0.887458, 0.460889, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862771, 2763787, 870, 5840, 11084, 1, 1, 749.94, 1496.91, 386.03, 4.5835, 0, 0, 0.751177, -0.660101, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862772, 2763787, 870, 5840, 11084, 1, 1, 766.76, 1637.02, 370.61, 0.7003, 0, 0, 0.343039, 0.939321, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862773, 2763787, 870, 5840, 11084, 1, 1, 728.19, 1507.78, 385.46, 3.1003, 0, 0, 0.999787, 0.020645, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862774, 2763787, 870, 5840, 11084, 1, 1, 679.43, 1543.11, 380.69, 5.5002, 0, 0, 0.381569, -0.924341, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862775, 2763787, 870, 5840, 11084, 1, 1, 678.73, 1493.99, 412.41, 1.6170, 0, 0, 0.723252, 0.690584, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862776, 2763787, 870, 5840, 11084, 1, 1, 693.71, 1490.76, 412.66, 4.0170, 0, 0, 0.905727, -0.423861, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862777, 2763787, 870, 5840, 11084, 1, 1, 765.41, 1553.24, 373.94, 0.1337, 0, 0, 0.066800, 0.997766, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862778, 2763787, 870, 5840, 11084, 1, 1, 729.82, 1647.29, 378.14, 2.5337, 0, 0, 0.954163, 0.299288, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862779, 2763787, 870, 5840, 11084, 1, 1, 710.30, 1604.74, 378.85, 4.9337, 0, 0, 0.624696, -0.780868, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862780, 2763787, 870, 5840, 11084, 1, 1, 729.26, 1700.03, 373.45, 1.0504, 0, 0, 0.501386, 0.865224, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862781, 2763787, 870, 5840, 11084, 1, 1, 729.08, 1555.10, 375.23, 3.4504, 0, 0, 0.988103, -0.153791, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862782, 2763787, 870, 5840, 11084, 1, 1, 578.27, 1527.57, 412.40, 5.8504, 0, 0, 0.214708, -0.976678, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862783, 2763787, 870, 5840, 11084, 1, 1, 708.78, 1531.84, 385.97, 1.9671, 0, 0, 0.832470, 0.554071, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862784, 2763787, 870, 5840, 11084, 1, 1, 786.96, 1619.74, 370.62, 4.3671, 0, 0, 0.818067, -0.575122, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862785, 2763787, 870, 5840, 11084, 1, 1, 634.82, 1487.04, 412.50, 0.4839, 0, 0, 0.239596, 0.970873, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862786, 2763787, 870, 5840, 11084, 1, 1, 712.96, 1642.63, 378.08, 2.8839, 0, 0, 0.991711, 0.128490, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862787, 2763787, 870, 5840, 11084, 1, 1, 773.69, 1655.24, 370.75, 5.2838, 0, 0, 0.479156, -0.877730, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862788, 2763787, 870, 5840, 11084, 1, 1, 683.60, 1504.87, 412.62, 1.4006, 0, 0, 0.644447, 0.764649, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862789, 2763787, 870, 5840, 11084, 1, 1, 616.89, 1554.44, 400.88, 3.8006, 0, 0, 0.946203, -0.323573, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862790, 2763787, 870, 5840, 11084, 1, 1, 681.22, 1617.99, 379.79, 6.2005, 0, 0, 0.041331, -0.999146, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862791, 2763787, 870, 5840, 11084, 1, 1, 705.04, 1692.27, 370.41, 2.3173, 0, 0, 0.916263, 0.400577, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862792, 2763787, 870, 5840, 11084, 1, 1, 624.69, 1506.67, 412.52, 4.7173, 0, 0, 0.705368, -0.708841, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862793, 2763787, 870, 5840, 11084, 1, 1, 690.81, 1659.92, 378.61, 0.8340, 0, 0, 0.405019, 0.914308, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862794, 2763787, 870, 5840, 11084, 1, 1, 750.62, 1569.88, 373.67, 3.2340, 0, 0, 0.998933, -0.046187, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862795, 2763787, 870, 5840, 11084, 1, 1, 573.88, 1540.69, 412.40, 5.6340, 0, 0, 0.318923, -0.947781, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862796, 2763787, 870, 5840, 11084, 1, 1, 626.76, 1544.84, 399.36, 1.7507, 0, 0, 0.767768, 0.640728, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862797, 2763787, 870, 5840, 11084, 1, 1, 776.50, 1612.49, 370.70, 4.1507, 0, 0, 0.875390, -0.483417, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862798, 2763787, 870, 5840, 11084, 1, 1, 765.76, 1622.27, 370.61, 0.2675, 0, 0, 0.133352, 0.991069, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862799, 2763787, 870, 5840, 11084, 1, 1, 742.96, 1698.23, 373.34, 2.6674, 0, 0, 0.972024, 0.234881, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862800, 2763787, 870, 5840, 11084, 1, 1, 777.72, 1563.64, 373.73, 5.0674, 0, 0, 0.571139, -0.820853, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862801, 2763787, 870, 5840, 11084, 1, 1, 663.26, 1610.82, 384.38, 1.1842, 0, 0, 0.558105, 0.829770, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862802, 2763787, 870, 5840, 11084, 1, 1, 776.76, 1552.32, 374.01, 3.5841, 0, 0, 0.975623, -0.219453, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862803, 2763787, 870, 5840, 11084, 1, 1, 747.61, 1546.48, 374.26, 5.9841, 0, 0, 0.148986, -0.988839, 60, 100, 1, 'Mistfall Village: Brazier Fire (DC)'),
(15862804, 2784656, 870, 5840, 11087, 1, 1, 1084.32, 1520.28, 342.95, 0.0000, 0, 0, 0.000000, 1.000000, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862805, 2784656, 870, 5840, 11087, 1, 1, 1063.67, 1539.03, 342.43, 2.4000, 0, 0, 0.932039, 0.362358, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862806, 2784656, 870, 5840, 11087, 1, 1, 1073.61, 1441.61, 342.95, 4.7999, 0, 0, 0.675500, -0.737360, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862807, 2784656, 870, 5840, 11087, 1, 1, 1091.14, 1390.07, 342.95, 0.9167, 0, 0, 0.442469, 0.896784, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862808, 2784656, 870, 5840, 11087, 1, 1, 1190.49, 1488.25, 342.95, 3.3167, 0, 0, 0.996170, -0.087442, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862809, 2784656, 870, 5840, 11087, 1, 1, 1210.58, 1465.35, 342.95, 5.7166, 0, 0, 0.279519, -0.960140, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862810, 2784656, 870, 5840, 11087, 1, 1, 1218.07, 1448.28, 342.95, 1.8334, 0, 0, 0.793598, 0.608442, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862811, 2784656, 870, 5840, 11087, 1, 1, 1068.34, 1404.97, 342.95, 4.2334, 0, 0, 0.854658, -0.519191, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862812, 2784656, 870, 5840, 11087, 1, 1, 1118.56, 1388.88, 342.95, 0.3501, 0, 0, 0.174157, 0.984718, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862813, 2784656, 870, 5840, 11087, 1, 1, 1161.07, 1495.32, 342.95, 2.7501, 0, 0, 0.980903, 0.194499, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862814, 2784656, 870, 5840, 11087, 1, 1, 1081.12, 1460.51, 342.95, 5.1501, 0, 0, 0.536718, -0.843762, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862815, 2784656, 870, 5840, 11087, 1, 1, 1073.79, 1425.63, 342.95, 1.2669, 0, 0, 0.591929, 0.805990, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862816, 2784656, 870, 5840, 11087, 1, 1, 1165.02, 1379.22, 342.95, 3.6668, 0, 0, 0.965717, -0.259596, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862817, 2784656, 870, 5840, 11087, 1, 1, 1214.13, 1411.18, 342.95, 6.0668, 0, 0, 0.107982, -0.994153, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862818, 2784656, 870, 5840, 11087, 1, 1, 1118.42, 1499.20, 342.95, 2.1836, 0, 0, 0.887458, 0.460889, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862819, 2784656, 870, 5840, 11087, 1, 1, 1080.61, 1476.80, 342.95, 4.5835, 0, 0, 0.751177, -0.660101, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862820, 2784656, 870, 5840, 11087, 1, 1, 1215.10, 1425.24, 342.95, 0.7003, 0, 0, 0.343039, 0.939321, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862821, 2784656, 870, 5840, 11087, 1, 1, 1046.79, 1545.39, 342.01, 3.1003, 0, 0, 0.999787, 0.020645, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862822, 2784656, 870, 5840, 11087, 1, 1, 1035.27, 1516.95, 342.30, 5.5002, 0, 0, 0.381569, -0.924341, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862823, 2784656, 870, 5840, 11087, 1, 1, 1051.40, 1504.67, 342.91, 1.6170, 0, 0, 0.723252, 0.690584, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862824, 2784656, 870, 5840, 11087, 1, 1, 1201.41, 1476.13, 342.95, 4.0170, 0, 0, 0.905727, -0.423861, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862825, 2784656, 870, 5840, 11087, 1, 1, 1080.60, 1398.81, 342.95, 0.1337, 0, 0, 0.066800, 0.997766, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862826, 2784656, 870, 5840, 11087, 1, 1, 1138.34, 1504.90, 342.95, 2.5337, 0, 0, 0.954163, 0.299288, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862827, 2784656, 870, 5840, 11087, 1, 1, 1155.99, 1388.35, 342.95, 4.9337, 0, 0, 0.624696, -0.780868, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862828, 2784656, 870, 5840, 11087, 1, 1, 1098.45, 1521.22, 342.95, 1.0504, 0, 0, 0.501386, 0.865224, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)'),
(15862829, 2784656, 870, 5840, 11087, 1, 1, 1105.77, 1506.35, 342.95, 3.4504, 0, 0, 0.988103, -0.153791, 60, 100, 1, 'Whitepetal Lake: Stunned Whitepetal Carp (DC)');

-- 2. Quests
DELETE FROM `quest_template` WHERE `ID` IN (30192, 30291);
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RequiredFactionId1`, `RequiredFactionId2`, `RequiredFactionValue1`, `RequiredFactionValue2`, `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `RewardDisplaySpell`, `RewardSpell`, `RewardHonor`, `RewardKillHonor`, `StartItem`, `Flags`, `RequiredPlayerKills`, `RewardItem1`, `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardItem3`, `RewardAmount3`, `RewardItem4`, `RewardAmount4`, `ItemDrop1`, `ItemDropQuantity1`, `ItemDrop2`, `ItemDropQuantity2`, `ItemDrop3`, `ItemDropQuantity3`, `ItemDrop4`, `ItemDropQuantity4`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `RewardChoiceItemID5`, `RewardChoiceItemQuantity5`, `RewardChoiceItemID6`, `RewardChoiceItemQuantity6`, `POIContinent`, `POIx`, `POIy`, `POIPriority`, `RewardTitle`, `RewardTalents`, `RewardArenaPoints`, `RewardFactionID1`, `RewardFactionValue1`, `RewardFactionOverride1`, `RewardFactionID2`, `RewardFactionValue2`, `RewardFactionOverride2`, `RewardFactionID3`, `RewardFactionValue3`, `RewardFactionOverride3`, `RewardFactionID4`, `RewardFactionValue4`, `RewardFactionOverride4`, `RewardFactionID5`, `RewardFactionValue5`, `RewardFactionOverride5`, `RewardFactionFlags`, `TimeAllowed`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`, `RequiredNpcOrGoCount4`, `RequiredItemId1`, `RequiredItemId2`, `RequiredItemId3`, `RequiredItemId4`, `RequiredItemId5`, `RequiredItemId6`, `RequiredItemCount1`, `RequiredItemCount2`, `RequiredItemCount3`, `RequiredItemCount4`, `RequiredItemCount5`, `RequiredItemCount6`, `ObjectiveText1`, `ObjectiveText2`, `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(30192, 2, -1, 230, 5840, 0, 0, 0, 0, 0, 0, 0, 5, 114000, 0, 0, 0, 0, 0, 0, 4096, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1269, 5, 10000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'My Town, It''s on Fire', 'Put out 15 Brazier Fires.', 'I don''t know if you noticed, but my town is burning...$B$BThe sprites have started kicking the braziers! They''re going to set fire to the whole town!$B$BPlease help us! Stamp out any fires you see!', '', 'Return to Mayor Shiyo at Mistfall Village in the Vale of Eternal Blossoms.', -2763787, 0, 0, 0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Brazier Fire put out', '', '', '', 18414),
(30291, 2, -1, 230, 5840, 0, 0, 0, 0, 0, 0, 0, 5, 114000, 0, 0, 0, 0, 0, 0, 4096, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1269, 5, 10000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Stunning Display', 'Collect 12 Stunned Whitepetal Carp.', 'I''ve been talking to Tantan here... again... and he insists that fishing is some kind of fabulous. I was skeptical, but I gave it another go. I''m not a big fan of that whole holding a stick and waiting method though, so I tried something a bit more direct.$B$BWould you be a doll and go collect any of the still intact fish floating belly up in the lake for me?', '', 'Return to Ren Firetongue at Whitepetal Lake in the Vale of Eternal Blossoms.', 0, 0, 0, 0, 0, 0, 0, 0, 84656, 0, 0, 0, 0, 0, 12, 0, 0, 0, 0, 0, '', '', '', '', 18414);

DELETE FROM `quest_template_addon` WHERE `ID` IN (30192, 30291);
INSERT INTO `quest_template_addon` (`ID`, `SpecialFlags`) VALUES
(30192, 1),
(30291, 1);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (30192, 30291);
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`, `VerifiedBuild`) VALUES
(30192, 'I really wish you guys would stop throwing the buckets at the fire too - just the water would have been fine.$B$BReally though, it''s a relief that you''re here to help. Thank you.', 18414),
(30291, 'Marvelous! You''re quite the efficient fetcher.$B$BI''m grateful that you don''t mind getting that fancy armor of yours wet.', 18414);

DELETE FROM `quest_request_items` WHERE `ID` IN (30192, 30291);
INSERT INTO `quest_request_items` (`ID`, `CompletionText`, `VerifiedBuild`) VALUES
(30291, 'As an added bonus, my method ensures they''re already cooked! If that''s not a marvel of modern efficiency, I don''t know what is.', 18414);

DELETE FROM `creature_queststarter` WHERE `quest` IN (30192, 30291);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(58819, 30192),
(59343, 30291);

DELETE FROM `creature_questender` WHERE `quest` IN (30192, 30291);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(58819, 30192),
(59343, 30291);

DELETE FROM `quest_poi` WHERE `QuestID` IN (30192, 30291);
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `VerifiedBuild`) VALUES
(30192, 0, -1, 870, 1212, 0, 0, 1, 0),
(30192, 1, 0, 870, 1212, 0, 0, 0, 0),
(30291, 0, -1, 870, 1212, 0, 0, 1, 0),
(30291, 1, 4, 870, 1212, 0, 0, 0, 0);

DELETE FROM `quest_poi_points` WHERE `QuestID` IN (30192, 30291);
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(30192, 0, 0, 698, 1585, 0),
(30192, 1, 0, 574, 1541, 0),
(30192, 1, 1, 578, 1528, 0),
(30192, 1, 2, 613, 1495, 0),
(30192, 1, 3, 651, 1480, 0),
(30192, 1, 4, 750, 1497, 0),
(30192, 1, 5, 766, 1514, 0),
(30192, 1, 6, 777, 1552, 0),
(30192, 1, 7, 787, 1620, 0),
(30192, 1, 8, 783, 1649, 0),
(30192, 1, 9, 743, 1698, 0),
(30192, 1, 10, 729, 1700, 0),
(30192, 1, 11, 705, 1692, 0),
(30291, 0, 0, 1171, 1409, 0),
(30291, 1, 0, 1035, 1517, 0),
(30291, 1, 1, 1068, 1405, 0),
(30291, 1, 2, 1091, 1390, 0),
(30291, 1, 3, 1165, 1379, 0),
(30291, 1, 4, 1214, 1411, 0),
(30291, 1, 5, 1218, 1448, 0),
(30291, 1, 6, 1211, 1465, 0),
(30291, 1, 7, 1201, 1476, 0),
(30291, 1, 8, 1190, 1488, 0),
(30291, 1, 9, 1064, 1539, 0),
(30291, 1, 10, 1047, 1545, 0);

-- 3. Daily rotation: Mistfall Village and Whitepetal Lake
DELETE FROM `pool_quest` WHERE `entry` IN (30192, 30291);
INSERT INTO `pool_quest` (`entry`, `pool_entry`, `description`) VALUES
(30192, 84208, 'My Town, It''s on Fire'),
(30291, 84207, 'Stunning Display');
