-- 26 more quests can be finished: nothing gave the credit for one of their targets (second look, 2026-12-23)
--
-- Maps 646, 750, 751 and 753. Givers, targets and quest items are there; only the way to the credit was missing. The ways come from the 5.4.8, Neltharion and BfA databases, made simple:
-- hit by the quest item's spell, clicked, talked to, killed. Not rebuilt: rides, Zen'Kiki's help, the talk of Sylvanas and Koltira, the flight as the Bird-Queen (the quill calls the birds from
-- the back of any flying mount), Pebble's way out (he follows for half a minute). Quests: 13523, 13547, 14297, 26659, 26710, 26791, 26792, 26800, 26954, 26955, 27089, 27144, 27226, 27377, 28056, 28096, 28264, 28266, 28361, 28391, 28438, 28615, 29125, 29126, 29147, 751264.
-- Works after a restart. Undo: 09_quest_credits_2.revert.sql

-- players can fight them
UPDATE `creature_template` SET `unit_flags` = 64 WHERE `entry` = 43641; -- Aeosera, 26659 and 28391
UPDATE `creature_template` SET `unit_flags` = 0 WHERE `entry` = 48156; -- Magma Lord Kolob, 28266 and 28438
UPDATE `creature_template` SET `unit_flags` = 0 WHERE `entry` = 4308400; -- Obsidion, 28056
UPDATE `creature_template` SET `unit_flags` = 0 WHERE `entry` = 3644481; -- Diseased Hawk, 26954
UPDATE `creature_template` SET `faction` = 14 WHERE `entry` = 3640465; -- Fallen Cultist, 751264
UPDATE `creature_template` SET `KillCredit1` = 45102 WHERE `entry` = 3645101; -- Frightened Provincial Minuteman, 27089
UPDATE `creature_template` SET `KillCredit2` = 45103 WHERE `entry` = 3645101;

-- clicks
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (3748457, 3644902, 4149340, 44126);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(3748457, 56685, 1, 0),
(3644902, 56685, 1, 0),
(4149340, 56685, 1, 0),
(44126, 56685, 1, 0);
UPDATE `creature_template` SET `npcflag` = 16777216 WHERE `entry` IN (3748457, 3644902, 44126);
UPDATE `creature_template` SET `npcflag` = 16777216 WHERE `entry` = 4149340; -- a corpse gives no quest
DELETE FROM `creature_queststarter` WHERE `id` = 4149340 AND `quest` = 26800;

-- talks: hidden options, and the three customers of quest 28096
UPDATE `gossip_menu_option` SET `OptionType` = 1 WHERE `MenuID` IN (10272, 10277, 10278, 10279, 12541);
UPDATE `gossip_menu_option` SET `OptionNpcFlag` = 1 WHERE `MenuID` IN (10272, 10277, 10278, 10279, 12541);
DELETE FROM `gossip_menu` WHERE `MenuID` IN (12273, 12276, 12279);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(12273, 17239),
(12276, 17241),
(12279, 17244);
DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (12273, 12276, 12279);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(12273, 0, 0, 'Maybe you should go take a nap or something. I don''t know if I have any work for you.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(12276, 0, 0, 'Um... Apparently there is some trouble at Southshore. Something about worgen insurgents. Maybe you could help with them?', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(12279, 0, 0, 'Well, we are having some problems at the Sludge Fields, located northeast of here. Warden Stillwater could use your help.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0);

-- the bird that was never brought over, and the strength of Galenges (the fire elementals next to him are level 128)
DELETE FROM `creature_template` WHERE `entry` = 3652594;
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `speed_walk`, `speed_run`, `unit_class`, `unit_flags`, `unit_flags2`, `type`, `DamageModifier`, `HealthModifier`, `AIName`) VALUES (3652594, 'Goldwing Hawk', 85, 85, 2, 35, 1, 1, 1, 32768, 2048, 1, 2.85186, 2.51989, 'SmartAI');
DELETE FROM `creature_template_model` WHERE `CreatureID` = 3652594;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES (3652594, 0, 25007, 1, 1, 0);
DELETE FROM `creature_template_movement` WHERE `CreatureId` = 3652594;
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`) VALUES (3652594, 1, 0, 1, 0);
UPDATE `creature_template` SET `minlevel` = 128, `maxlevel` = 128, `exp` = 2, `unit_flags` = 0, `npcflag` = 0, `HealthModifier` = 4.8, `DamageModifier` = 1.4 WHERE `entry` = 52399;

-- spawns: 60 birds around Nordrassil, Galenges, three customers
DELETE FROM `creature` WHERE `guid` BETWEEN 3886201 AND 3886264 AND `id` IN (3652594, 3652595, 3652596, 52399, 47442, 47443, 47444);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(3886201, 3652594, 750, 1, 1, 0, 4895.8, -1532.01, 1355.24, 0.690452, 120, 10, 1, 'quest 29147'),
(3886202, 3652594, 750, 1, 1, 0, 4981.59, -1523.7, 1407.19, 5.01439, 120, 10, 1, 'quest 29147'),
(3886203, 3652594, 750, 1, 1, 0, 4993.63, -1459.76, 1407.19, 2.96611, 120, 10, 1, 'quest 29147'),
(3886204, 3652594, 750, 1, 1, 0, 5001.15, -1770.58, 1391.68, 1.71484, 120, 10, 1, 'quest 29147'),
(3886205, 3652594, 750, 1, 1, 0, 5045.58, -1529.02, 1407.19, 1.47411, 120, 10, 1, 'quest 29147'),
(3886206, 3652594, 750, 1, 1, 0, 5112.71, -1294.6, 1461.98, 0.703507, 120, 10, 1, 'quest 29147'),
(3886207, 3652594, 750, 1, 1, 0, 5134.44, -1375.22, 1421.08, 2.64313, 120, 10, 1, 'quest 29147'),
(3886208, 3652594, 750, 1, 1, 0, 5139.22, -1378.21, 1421.08, 2.52644, 120, 10, 1, 'quest 29147'),
(3886209, 3652594, 750, 1, 1, 0, 5191.02, -1512.09, 1395.75, 2.18626, 120, 10, 1, 'quest 29147'),
(3886210, 3652594, 750, 1, 1, 0, 5230.72, -1538.69, 1395.75, 2.95012, 120, 10, 1, 'quest 29147'),
(3886211, 3652595, 750, 1, 1, 0, 4861.52, -1531.23, 1366.23, 5.07891, 120, 10, 1, 'quest 29147'),
(3886212, 3652595, 750, 1, 1, 0, 4888.13, -1652.34, 1328.99, 0.0759449, 120, 10, 1, 'quest 29147'),
(3886213, 3652595, 750, 1, 1, 0, 4912.26, -1536.11, 1357.54, 1.07524, 120, 10, 1, 'quest 29147'),
(3886214, 3652595, 750, 1, 1, 0, 4915.13, -1478.41, 1352.36, 5.22268, 120, 10, 1, 'quest 29147'),
(3886215, 3652595, 750, 1, 1, 0, 4923.77, -1459.74, 1363.37, 4.84132, 120, 10, 1, 'quest 29147'),
(3886216, 3652595, 750, 1, 1, 0, 4936.91, -1543.92, 1347.83, 2.86291, 120, 10, 1, 'quest 29147'),
(3886217, 3652595, 750, 1, 1, 0, 4942.6, -1540.04, 1348.44, 1.91998, 120, 10, 1, 'quest 29147'),
(3886218, 3652595, 750, 1, 1, 0, 4954.1, -1555.55, 1346.52, 6.15151, 120, 10, 1, 'quest 29147'),
(3886219, 3652595, 750, 1, 1, 0, 4957.03, -1550.58, 1346.19, 2.10548, 120, 10, 1, 'quest 29147'),
(3886220, 3652595, 750, 1, 1, 0, 4959.44, -1458.15, 1332.04, 4.13586, 120, 10, 1, 'quest 29147'),
(3886221, 3652595, 750, 1, 1, 0, 4962.88, -1582.48, 1340.1, 1.17437, 120, 10, 1, 'quest 29147'),
(3886222, 3652595, 750, 1, 1, 0, 4964.37, -1483.1, 1332.73, 3.68516, 120, 10, 1, 'quest 29147'),
(3886223, 3652595, 750, 1, 1, 0, 4971.6, -1672.75, 1358.73, 5.39202, 120, 10, 1, 'quest 29147'),
(3886224, 3652595, 750, 1, 1, 0, 4973.03, -1468.27, 1337.59, 5.07891, 120, 10, 1, 'quest 29147'),
(3886225, 3652595, 750, 1, 1, 0, 4985.29, -1478.86, 1342.98, 5.07891, 120, 10, 1, 'quest 29147'),
(3886226, 3652595, 750, 1, 1, 0, 4986.98, -1483.97, 1342.9, 5.03072, 120, 10, 1, 'quest 29147'),
(3886227, 3652595, 750, 1, 1, 0, 5025.63, -1363.35, 1360.62, 2.73422, 120, 10, 1, 'quest 29147'),
(3886228, 3652595, 750, 1, 1, 0, 5033.44, -1362.43, 1352.7, 3.20671, 120, 10, 1, 'quest 29147'),
(3886229, 3652595, 750, 1, 1, 0, 5055.67, -1298.14, 1386.53, 5.07891, 120, 10, 1, 'quest 29147'),
(3886230, 3652595, 750, 1, 1, 0, 5065.89, -1295.52, 1394, 5.19024, 120, 10, 1, 'quest 29147'),
(3886231, 3652595, 750, 1, 1, 0, 5071.64, -1295.14, 1385.7, 5.07891, 120, 10, 1, 'quest 29147'),
(3886232, 3652595, 750, 1, 1, 0, 5082.57, -1672.71, 1347.64, 5.05647, 120, 10, 1, 'quest 29147'),
(3886233, 3652595, 750, 1, 1, 0, 5082.75, -1501.55, 1352.71, 4.93839, 120, 10, 1, 'quest 29147'),
(3886234, 3652595, 750, 1, 1, 0, 5086.71, -1398.29, 1359.12, 5.07891, 120, 10, 1, 'quest 29147'),
(3886235, 3652595, 750, 1, 1, 0, 5143.5, -1377.2, 1366.52, 3.41184, 120, 10, 1, 'quest 29147'),
(3886236, 3652595, 750, 1, 1, 0, 5156.51, -1269.32, 1402.34, 0.304072, 120, 10, 1, 'quest 29147'),
(3886237, 3652595, 750, 1, 1, 0, 5163.88, -1397.91, 1366.25, 2.49951, 120, 10, 1, 'quest 29147'),
(3886238, 3652595, 750, 1, 1, 0, 5167.25, -1424.14, 1373.67, 5.07891, 120, 10, 1, 'quest 29147'),
(3886239, 3652595, 750, 1, 1, 0, 5172.52, -1402.56, 1384.87, 1.07221, 120, 10, 1, 'quest 29147'),
(3886240, 3652595, 750, 1, 1, 0, 5195.06, -1350.58, 1383.01, 1.90889, 120, 10, 1, 'quest 29147'),
(3886241, 3652595, 750, 1, 1, 0, 5202.31, -1253.6, 1398.89, 5.07891, 120, 10, 1, 'quest 29147'),
(3886242, 3652595, 750, 1, 1, 0, 5203.04, -1350.19, 1383.72, 0.445783, 120, 10, 1, 'quest 29147'),
(3886243, 3652595, 750, 1, 1, 0, 5204.71, -1359.13, 1384.65, 5.07891, 120, 10, 1, 'quest 29147'),
(3886244, 3652595, 750, 1, 1, 0, 5212.6, -1490.82, 1374.76, 0.745619, 120, 10, 1, 'quest 29147'),
(3886245, 3652595, 750, 1, 1, 0, 5214.47, -1287.49, 1376.84, 5.07891, 120, 10, 1, 'quest 29147'),
(3886246, 3652595, 750, 1, 1, 0, 5224.78, -1518.42, 1377.91, 0.654152, 120, 10, 1, 'quest 29147'),
(3886247, 3652596, 750, 1, 1, 0, 4838.41, -1619.37, 1346.34, 0.306422, 120, 10, 1, 'quest 29147'),
(3886248, 3652596, 750, 1, 1, 0, 4844.54, -1636.2, 1346.34, 5.19452, 120, 10, 1, 'quest 29147'),
(3886249, 3652596, 750, 1, 1, 0, 4866.9, -1539.19, 1365.1, 6.28232, 120, 10, 1, 'quest 29147'),
(3886250, 3652596, 750, 1, 1, 0, 4868.55, -1527.65, 1365.1, 5.19535, 120, 10, 1, 'quest 29147'),
(3886251, 3652596, 750, 1, 1, 0, 4875.88, -1533.47, 1366.23, 0.500186, 120, 10, 1, 'quest 29147'),
(3886252, 3652596, 750, 1, 1, 0, 4917.13, -1462.16, 1359.84, 4.99965, 120, 10, 1, 'quest 29147'),
(3886253, 3652596, 750, 1, 1, 0, 4929.88, -1465.32, 1352.02, 4.70351, 120, 10, 1, 'quest 29147'),
(3886254, 3652596, 750, 1, 1, 0, 4934.34, -1655.32, 1359.52, 1.95636, 120, 10, 1, 'quest 29147'),
(3886255, 3652596, 750, 1, 1, 0, 4983.8, -1381.38, 1370.34, 5.51692, 120, 10, 1, 'quest 29147'),
(3886256, 3652596, 750, 1, 1, 0, 5029.17, -1371.59, 1380.69, 2.88836, 120, 10, 1, 'quest 29147'),
(3886257, 3652596, 750, 1, 1, 0, 5051.98, -1304.07, 1411.52, 1.64081, 120, 10, 1, 'quest 29147'),
(3886258, 3652596, 750, 1, 1, 0, 5085.06, -1376.38, 1372.23, 1.11469, 120, 10, 1, 'quest 29147'),
(3886259, 3652596, 750, 1, 1, 0, 5117.38, -1486.77, 1383.3, 5.61329, 120, 10, 1, 'quest 29147'),
(3886260, 3652596, 750, 1, 1, 0, 5200.51, -1310.95, 1413.83, 0.635225, 120, 10, 1, 'quest 29147'),
(3886261, 52399, 750, 1, 1, 0, 4607.61, -2704.23, 1143.13, 2.21189, 120, 0, 0, 'quest 29126'),
(3886262, 47444, 751, 1, 1, 0, -577.5, 431.5, 80.33, 5.6, 120, 0, 0, 'quest 28096'),
(3886263, 47443, 751, 1, 1, 0, -574, 434, 80.57, 5.6, 120, 0, 0, 'quest 28096'),
(3886264, 47442, 751, 1, 1, 0, -580, 427, 79.95, 5.6, 120, 0, 0, 'quest 28096');

-- the quill of the Bird-Queen calls the birds itself
UPDATE `item_template` SET `spellid_1` = 97240 WHERE `entry` = 69234;

-- scripts
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (3733001, 3733033, 3733035, 3733037, 47442, 47443, 47444, 3749177, 4145196, 3748457, 3644902, 44126, 3652176, 3644451);
UPDATE `gameobject_template` SET `AIName` = 'SmartGameObjectAI' WHERE `entry` = 3797332;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 44126 AND `id` IN (30);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 47442 AND `id` IN (30, 31);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 47443 AND `id` IN (30, 31);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 47444 AND `id` IN (30, 31);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 47991 AND `id` IN (30);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 49956 AND `id` IN (30, 31, 32);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3644451 AND `id` IN (30);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3644481 AND `id` IN (30);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3644902 AND `id` IN (30, 31);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3652176 AND `id` IN (30, 31);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3652594 AND `id` IN (0);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3732890 AND `id` IN (30, 31);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3733001 AND `id` IN (30, 31);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3733033 AND `id` IN (30, 31);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3733035 AND `id` IN (30, 31);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3733037 AND `id` IN (30, 31);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3747842 AND `id` IN (30, 31, 32, 33, 34, 35);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3748457 AND `id` IN (30, 31);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3749177 AND `id` IN (30, 31);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 4145196 AND `id` IN (30, 31);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 4149340 AND `id` IN (30, 31);
DELETE FROM `smart_scripts` WHERE `source_type` = 1 AND `entryorguid` = 3797332 AND `id` IN (0, 1);
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` = 4364100 AND `id` IN (13);
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` = 5259400 AND `id` IN (0, 1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `target_type`, `target_param1`, `target_param2`, `comment`) VALUES
(44126, 0, 30, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 33, 44126, 0, 7, 0, 0, 'DC quest credit: War Guardian: credit'),
(47442, 0, 30, 31, 62, 0, 100, 0, 12279, 0, 0, 0, 0, 33, 47442, 0, 7, 0, 0, 'DC quest credit: told: credit'),
(47442, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 72, 0, 0, 7, 0, 0, 'DC quest credit: close the talk'),
(47443, 0, 30, 31, 62, 0, 100, 0, 12276, 0, 0, 0, 0, 33, 47443, 0, 7, 0, 0, 'DC quest credit: told: credit'),
(47443, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 72, 0, 0, 7, 0, 0, 'DC quest credit: close the talk'),
(47444, 0, 30, 31, 62, 0, 100, 0, 12273, 0, 0, 0, 0, 33, 47444, 0, 7, 0, 0, 'DC quest credit: told: credit'),
(47444, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 72, 0, 0, 7, 0, 0, 'DC quest credit: close the talk'),
(47991, 0, 30, 0, 19, 0, 100, 0, 27377, 0, 0, 0, 0, 33, 48108, 0, 7, 0, 0, 'DC quest credit: Devoured accepted: credit (inside the Maw)'),
(49956, 0, 30, 31, 62, 0, 100, 0, 12541, 0, 0, 0, 0, 33, 49956, 0, 7, 0, 0, 'DC quest credit: found: credit'),
(49956, 0, 31, 32, 61, 0, 100, 0, 0, 0, 0, 0, 0, 29, 3, 180, 7, 0, 0, 'DC quest credit: follows for a while'),
(49956, 0, 32, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 30000, 0, 1, 0, 0, 'DC quest credit: back at his place after his respawn'),
(3644451, 0, 30, 0, 19, 0, 100, 0, 27144, 0, 0, 0, 0, 33, 45111, 0, 7, 0, 0, 'DC quest credit: The Reckoning accepted: credit (the talk is not rebuilt)'),
(3644481, 0, 30, 0, 10, 0, 100, 0, 2, 80, 2000, 2000, 1, 49, 0, 0, 7, 0, 0, 'DC quest credit: swoops down on a hunter of quest 26954'),
(3644902, 0, 30, 31, 73, 0, 100, 0, 0, 0, 0, 0, 0, 33, 3644902, 0, 7, 0, 0, 'DC quest credit: freed: credit'),
(3644902, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 1500, 0, 1, 0, 0, 'DC quest credit: gone until its respawn'),
(3652176, 0, 30, 31, 10, 0, 100, 0, 0, 4, 1000, 1000, 1, 33, 3652176, 0, 7, 0, 0, 'DC quest credit: walked into: credit'),
(3652176, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 500, 0, 1, 0, 0, 'DC quest credit: gone until its respawn'),
(3652594, 0, 0, 0, 8, 0, 100, 0, 97240, 0, 0, 0, 0, 80, 5259400, 2, 1, 0, 0, 'DC quest credit: called: comes along'),
(3732890, 0, 30, 31, 8, 0, 100, 0, 62517, 0, 2000, 2000, 0, 33, 3732937, 0, 7, 0, 0, 'DC quest credit: Orb of Elune on the remains: credit'),
(3732890, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 2000, 0, 1, 0, 0, 'DC quest credit: gone until its respawn'),
(3733001, 0, 30, 31, 62, 0, 100, 0, 10272, 0, 0, 0, 0, 33, 3733001, 0, 7, 0, 0, 'DC quest credit: told: credit'),
(3733001, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 72, 0, 0, 7, 0, 0, 'DC quest credit: close the talk'),
(3733033, 0, 30, 31, 62, 0, 100, 0, 10277, 0, 0, 0, 0, 33, 3733033, 0, 7, 0, 0, 'DC quest credit: told: credit'),
(3733033, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 72, 0, 0, 7, 0, 0, 'DC quest credit: close the talk'),
(3733035, 0, 30, 31, 62, 0, 100, 0, 10278, 0, 0, 0, 0, 33, 3733035, 0, 7, 0, 0, 'DC quest credit: told: credit'),
(3733035, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 72, 0, 0, 7, 0, 0, 'DC quest credit: close the talk'),
(3733037, 0, 30, 31, 62, 0, 100, 0, 10279, 0, 0, 0, 0, 33, 3733037, 0, 7, 0, 0, 'DC quest credit: told: credit'),
(3733037, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 72, 0, 0, 7, 0, 0, 'DC quest credit: close the talk'),
(3747842, 0, 30, 31, 62, 0, 100, 0, 12398, 0, 0, 0, 0, 2, 14, 0, 1, 0, 0, 'DC quest credit: accused: hostile'),
(3747842, 0, 31, 32, 61, 0, 100, 0, 0, 0, 0, 0, 0, 72, 0, 0, 7, 0, 0, 'DC quest credit: close the talk'),
(3747842, 0, 32, 33, 61, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 7, 0, 0, 'DC quest credit: says his line'),
(3747842, 0, 33, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 49, 0, 0, 7, 0, 0, 'DC quest credit: attacks'),
(3747842, 0, 34, 0, 7, 0, 100, 0, 0, 0, 0, 0, 0, 2, 0, 0, 1, 0, 0, 'DC quest credit: peaceful again'),
(3747842, 0, 35, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 2, 0, 0, 1, 0, 0, 'DC quest credit: peaceful again'),
(3748457, 0, 30, 31, 73, 0, 100, 0, 0, 0, 0, 0, 0, 33, 3748457, 0, 7, 0, 0, 'DC quest credit: scrubbed: credit'),
(3748457, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 1500, 0, 1, 0, 0, 'DC quest credit: gone until its respawn'),
(3749177, 0, 30, 31, 8, 0, 100, 0, 91647, 0, 2000, 2000, 0, 33, 3749177, 0, 7, 0, 0, 'DC quest credit: overcharged: credit'),
(3749177, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 1000, 0, 1, 0, 0, 'DC quest credit: gone until its respawn'),
(4145196, 0, 30, 31, 8, 0, 100, 0, 84514, 0, 2000, 2000, 0, 33, 4145196, 0, 7, 0, 0, 'DC quest credit: roused: credit'),
(4145196, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 4000, 0, 1, 0, 0, 'DC quest credit: gone until its respawn'),
(4149340, 0, 30, 31, 73, 0, 100, 0, 0, 0, 0, 0, 0, 33, 4149340, 0, 7, 0, 0, 'DC quest credit: corpse taken: credit'),
(4149340, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 1000, 0, 1, 0, 0, 'DC quest credit: gone until its respawn'),
(3797332, 1, 0, 1, 64, 0, 100, 0, 1, 0, 0, 0, 0, 33, 3636722, 0, 7, 0, 0, 'DC quest credit: cage opened: credit'),
(3797332, 1, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 2000, 0, 19, 3636722, 8, 'DC quest credit: the laborer runs away'),
(4364100, 9, 13, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 33, 43640, 0, 17, 0, 60, 'DC quest credit: Aeosera gives up: credit for the crystal as well'),
(5259400, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 33, 52594, 0, 7, 0, 0, 'DC quest credit: credit'),
(5259400, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 41, 0, 0, 1, 0, 0, 'DC quest credit: gone until its respawn');

-- who may
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 18 AND `SourceEntry` = 56685 AND `SourceGroup` IN (3748457, 3644902, 4149340, 44126)) OR (`SourceTypeOrReferenceId` = 15 AND `SourceEntry` = 0 AND `SourceGroup` IN (10272, 10277, 10278, 10279, 12273, 12276, 12279, 12541, 12398)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceId` = 0 AND `SourceGroup` = 31 AND `SourceEntry` IN (3644481, 3652176)) OR (`SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 62517) OR (`SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 97240 AND `ConditionValue2` = 3652594);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 3748457, 56685, 0, 0, 9, 0, 28361, 0, 0, 0, 0, 0, '', 'DC: click only with quest 28361'),
(18, 3644902, 56685, 0, 0, 9, 0, 26955, 0, 0, 0, 0, 0, '', 'DC: click only with quest 26955'),
(18, 4149340, 56685, 0, 0, 9, 0, 26800, 0, 0, 0, 0, 0, '', 'DC: click only with quest 26800'),
(18, 44126, 56685, 0, 0, 9, 0, 26791, 0, 0, 0, 0, 0, '', 'DC: click only with quest 26791'),
(18, 44126, 56685, 0, 1, 9, 0, 26792, 0, 0, 0, 0, 0, '', 'DC: click only with quest 26792'),
(15, 10272, 0, 0, 0, 9, 0, 13547, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 13547'),
(15, 10277, 0, 0, 0, 9, 0, 13547, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 13547'),
(15, 10278, 0, 0, 0, 9, 0, 13547, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 13547'),
(15, 10279, 0, 0, 0, 9, 0, 13547, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 13547'),
(15, 12273, 0, 0, 0, 9, 0, 28096, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 28096'),
(15, 12276, 0, 0, 0, 9, 0, 28096, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 28096'),
(15, 12279, 0, 0, 0, 9, 0, 28096, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 28096'),
(15, 12541, 0, 0, 0, 9, 0, 26710, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 26710'),
(15, 12398, 0, 0, 0, 9, 0, 28264, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 28264'),
(22, 31, 3644481, 0, 0, 9, 0, 26954, 0, 0, 0, 0, 0, '', 'DC: swoops only on quest 26954'),
(22, 31, 3652176, 0, 0, 9, 0, 29125, 0, 0, 0, 0, 0, '', 'DC: caught only with quest 29125'),
(17, 0, 62517, 0, 0, 36, 1, 0, 0, 0, 1, 0, 0, '', 'DC: Orb of Elune: only on remains'),
(13, 1, 97240, 0, 5, 31, 0, 3, 3652594, 0, 0, 0, 0, '', 'DC: Call the Flock: Goldwing Hawk');
