-- Vale of Eternal Blossoms (map 870, level 230): five more dailies of the Golden Lotus (2026-12-30)
--
-- The 5.4.8 data has these quests, but no giver for four of them and no place for any of their enemies. All givers stand in our Vale already.
-- * Whitepetal Lake: A Thousand Pointy Teeth (30284, 9 Knifetooth Swarmers in the lake), The Moving Mists (30313, 8 Fog Walkers on the shore)
--   and Under Watchful Eyes (30341, 8 Shao-Tien Surveyors above the shore). The lake had only 6 dailies for 2 places a day; now 9 for 3.
-- * Mistfall Village: Sprite Plight (30190, 8 Slateskin Troublemakers; they do not attack by themselves).
-- * Ruins of Guo-Lai: Troubling the Troublemakers (30228, 8 Stonebark sprites).
-- 99 enemies at places chosen by hand: on open ground or in deep enough water, reachable from the giver, away from other enemies. They come back
-- after 60 seconds. Level, health, damage and pay like the other enemies and dailies of the Vale.
-- Simpler than in Mists of Pandaria: the Surveyors are not hidden, so their quest needs no flare.
-- Works from the next start of the server. Can be run again. Undo: 73_golden_lotus_dailies_revert.sql.

-- 1. Enemies
DELETE FROM `creature_template` WHERE `entry` IN (58545, 58672, 58673, 59379, 2759404);
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `speed_walk`, `speed_run`, `detection_range`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `type`, `lootid`, `pickpocketloot`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `RegenHealth`, `VerifiedBuild`) VALUES
(58545, 'Stonebark Trickster', 228, 230, 2, 16, 1, 1.14286, 20, 0.7575, 2000, 2000, 1, 1, 1, 32768, 2048, 7, 59378, 59378, 23000, 41400, 'SmartAI', 1, 1, 1.5825, 1, 1, 1, 18414),
(58672, 'Fog Walker', 228, 230, 2, 16, 1, 1.14286, 20, 0.8417, 2000, 2000, 1, 1, 1, 32768, 2048, 4, 58672, 0, 23000, 41400, 'SmartAI', 1, 1, 2.1101, 1, 1, 1, 18414),
(58673, 'Slateskin Troublemaker', 228, 230, 2, 15, 1, 1.14286, 20, 0.7575, 2000, 2000, 1, 1, 1, 32768, 2048, 7, 59378, 59378, 23000, 41400, 'SmartAI', 1, 1, 1.6880, 1, 1, 1, 18414),
(59379, 'Shao-Tien Surveyor', 228, 230, 2, 2480, 1, 1.14286, 20, 0.8417, 2000, 2000, 1, 1, 1, 32768, 2048, 7, 59378, 59378, 23000, 41400, 'SmartAI', 1, 1, 2.1101, 1, 1, 1, 18414),
(2759404, 'Knifetooth Swarmer', 228, 230, 2, 16, 1, 1.14286, 20, 0.5050, 2000, 2000, 1, 1, 1, 0, 0, 1, 2759404, 0, 0, 0, 'SmartAI', 1, 1, 0.8440, 1, 1, 1, 18414);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (58545, 58672, 58673, 59379, 2759404);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(58545, 0, 43095, 1, 1, 18414),
(58545, 1, 43096, 1, 1, 18414),
(58672, 0, 40543, 1, 1, 18414),
(58673, 0, 39802, 1, 1, 18414),
(58673, 1, 39805, 1, 1, 18414),
(59379, 0, 45712, 1, 1, 18414),
(59379, 1, 45713, 1, 1, 18414),
(59379, 2, 45714, 1, 1, 18414),
(59379, 3, 45715, 1, 1, 18414),
(2759404, 0, 31902, 1, 1, 18414),
(2759404, 1, 31901, 1, 1, 18414);

DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (58545, 58672, 58673, 59379, 2759404);
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`) VALUES
(58545, 1, 1, 0, 0),
(58672, 1, 1, 0, 0),
(58673, 1, 1, 0, 0),
(59379, 1, 1, 0, 0),
(2759404, 0, 1, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (58545, 58672, 58673, 59379, 2759404);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(58545, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 12000, 17000, 0, 0, 11, 120770, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Stonebark Trickster - In Combat - Cast ''Needles'' (DC)'),
(58545, 0, 1, 0, 0, 0, 100, 0, 1000, 4000, 25000, 35000, 0, 0, 11, 115358, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Stonebark Trickster - In Combat - Cast ''Mischief'' (DC)'),
(58672, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 10000, 15000, 0, 0, 218, 128059, 0, 24, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Fog Walker - In Combat - Cast ''Shadow Claw'' (DC)'),
(58673, 0, 0, 0, 0, 0, 100, 0, 1000, 4000, 25000, 35000, 0, 0, 11, 115358, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Slateskin Troublemaker - In Combat - Cast ''Mischief'' (DC)'),
(59379, 0, 0, 0, 0, 0, 100, 0, 4000, 7000, 11000, 16000, 0, 0, 11, 126269, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Shao-Tien Surveyor - In Combat - Cast ''Impale Flesh'' (DC)'),
(2759404, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 9000, 14000, 0, 0, 11, 126922, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Knifetooth Swarmer - In Combat - Cast ''Razor Teeth'' (DC)');

DELETE FROM `creature_loot_template` WHERE `Entry` IN (58672, 2759404);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(58672, 89112, 0, 16, 0, 1, 0, 1, 1, 'Fog Walker - Mote of Harmony'),
(58672, 870230, 870230, 1.2, 0, 1, 0, 1, 1, 'Vale of Eternal Blossoms 230 gear ladder'),
(58672, 870730, 870730, 0.1, 0, 1, 0, 1, 1, 'Vale of Eternal Blossoms 230 world epic'),
(2759404, 89112, 0, 8, 0, 1, 0, 1, 1, 'Knifetooth Swarmer - Mote of Harmony');

DELETE FROM `creature` WHERE `id` IN (58545, 58672, 58673, 59379, 2759404) AND `guid` IN (15863000, 15863001, 15863002, 15863003, 15863004, 15863005, 15863006, 15863007, 15863008, 15863009, 15863010, 15863011, 15863012, 15863013, 15863014, 15863015, 15863016, 15863017, 15863018, 15863019, 15863020, 15863021, 15863022, 15863023, 15863024, 15863025, 15863026, 15863027, 15863028, 15863029, 15863030, 15863031, 15863032, 15863033, 15863034, 15863035, 15863036, 15863037, 15863038, 15863039, 15863040, 15863041, 15863042, 15863043, 15863044, 15863045, 15863046, 15863047, 15863048, 15863049, 15863050, 15863051, 15863052, 15863053, 15863054, 15863055, 15863056, 15863057, 15863058, 15863059, 15863060, 15863061, 15863062, 15863063, 15863064, 15863065, 15863066, 15863067, 15863068, 15863069, 15863070, 15863071, 15863072, 15863073, 15863074, 15863075, 15863076, 15863077, 15863078, 15863079, 15863080, 15863081, 15863082, 15863083, 15863084, 15863085, 15863086, 15863087, 15863088, 15863089, 15863090, 15863091, 15863092, 15863093, 15863094, 15863095, 15863096, 15863097, 15863098);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(15863000, 58545, 870, 5840, 11085, 1, 1, 1279.40, 1604.75, 345.83, 5.5743, 60, 6, 1, 'Ruins of Guo-Lai: Stonebark Trickster (DC)'),
(15863001, 58545, 870, 5840, 11085, 1, 1, 1393.70, 1618.42, 348.30, 6.0940, 60, 6, 1, 'Ruins of Guo-Lai: Stonebark Trickster (DC)'),
(15863002, 58545, 870, 5840, 11085, 1, 1, 1244.11, 1544.44, 350.13, 4.2398, 60, 6, 1, 'Ruins of Guo-Lai: Stonebark Trickster (DC)'),
(15863003, 58545, 870, 5840, 11085, 1, 1, 1328.01, 1730.79, 347.94, 1.6280, 60, 6, 1, 'Ruins of Guo-Lai: Stonebark Trickster (DC)'),
(15863004, 58545, 870, 5840, 11085, 1, 1, 1323.79, 1683.57, 344.81, 4.9622, 60, 6, 1, 'Ruins of Guo-Lai: Stonebark Trickster (DC)'),
(15863005, 58545, 870, 5840, 11085, 1, 1, 1305.77, 1659.89, 346.64, 0.7487, 60, 6, 1, 'Ruins of Guo-Lai: Stonebark Trickster (DC)'),
(15863006, 58545, 870, 5840, 11085, 1, 1, 1245.68, 1558.47, 347.42, 2.0692, 60, 6, 1, 'Ruins of Guo-Lai: Stonebark Trickster (DC)'),
(15863007, 58545, 870, 5840, 11085, 1, 1, 1369.56, 1544.30, 394.19, 3.8885, 60, 6, 1, 'Ruins of Guo-Lai: Stonebark Trickster (DC)'),
(15863008, 58545, 870, 5840, 11085, 1, 1, 1308.35, 1689.35, 345.65, 3.2260, 60, 6, 1, 'Ruins of Guo-Lai: Stonebark Trickster (DC)'),
(15863009, 58545, 870, 5840, 11085, 1, 1, 1298.42, 1725.32, 347.14, 3.2086, 60, 6, 1, 'Ruins of Guo-Lai: Stonebark Trickster (DC)'),
(15863010, 58545, 870, 5840, 11085, 1, 1, 1387.15, 1664.66, 340.65, 0.8985, 60, 6, 1, 'Ruins of Guo-Lai: Stonebark Trickster (DC)'),
(15863011, 58545, 870, 5840, 11085, 1, 1, 1314.01, 1670.18, 345.73, 3.4584, 60, 6, 1, 'Ruins of Guo-Lai: Stonebark Trickster (DC)'),
(15863012, 58545, 870, 5840, 11085, 1, 1, 1214.81, 1586.38, 351.12, 2.7239, 60, 6, 1, 'Ruins of Guo-Lai: Stonebark Trickster (DC)'),
(15863013, 58545, 870, 5840, 11085, 1, 1, 1249.67, 1601.26, 349.40, 5.0318, 60, 6, 1, 'Ruins of Guo-Lai: Stonebark Trickster (DC)'),
(15863014, 58545, 870, 5840, 11085, 1, 1, 1201.76, 1565.66, 347.42, 2.1751, 60, 6, 1, 'Ruins of Guo-Lai: Stonebark Trickster (DC)'),
(15863015, 58545, 870, 5840, 11085, 1, 1, 1401.19, 1546.15, 383.81, 2.9537, 60, 6, 1, 'Ruins of Guo-Lai: Stonebark Trickster (DC)'),
(15863016, 58545, 870, 5840, 11085, 1, 1, 1335.80, 1720.18, 345.87, 3.2811, 60, 6, 1, 'Ruins of Guo-Lai: Stonebark Trickster (DC)'),
(15863017, 58545, 870, 5840, 11085, 1, 1, 1238.36, 1580.84, 350.57, 5.2600, 60, 6, 1, 'Ruins of Guo-Lai: Stonebark Trickster (DC)'),
(15863018, 58545, 870, 5840, 11085, 1, 1, 1292.81, 1654.51, 349.84, 3.8535, 60, 6, 1, 'Ruins of Guo-Lai: Stonebark Trickster (DC)'),
(15863019, 58545, 870, 5840, 11085, 1, 1, 1341.95, 1671.11, 343.60, 3.0619, 60, 6, 1, 'Ruins of Guo-Lai: Stonebark Trickster (DC)'),
(15863020, 58672, 870, 5840, 11087, 1, 1, 1109.50, 1534.85, 348.01, 2.2736, 60, 6, 1, 'Whitepetal Lake: Fog Walker (DC)'),
(15863021, 58672, 870, 5840, 11087, 1, 1, 1157.96, 1503.84, 348.94, 5.5414, 60, 6, 1, 'Whitepetal Lake: Fog Walker (DC)'),
(15863022, 58672, 870, 5840, 11087, 1, 1, 1078.27, 1550.64, 347.28, 2.3365, 60, 6, 1, 'Whitepetal Lake: Fog Walker (DC)'),
(15863023, 58672, 870, 5840, 11087, 1, 1, 1058.11, 1394.95, 349.69, 1.2141, 60, 6, 1, 'Whitepetal Lake: Fog Walker (DC)'),
(15863024, 58672, 870, 5840, 11087, 1, 1, 1196.44, 1496.79, 345.55, 3.0432, 60, 6, 1, 'Whitepetal Lake: Fog Walker (DC)'),
(15863025, 58672, 870, 5840, 11087, 1, 1, 1022.54, 1541.95, 345.23, 4.2477, 60, 6, 1, 'Whitepetal Lake: Fog Walker (DC)'),
(15863026, 58672, 870, 5840, 11087, 1, 1, 1031.85, 1510.00, 344.67, 5.9213, 60, 6, 1, 'Whitepetal Lake: Fog Walker (DC)'),
(15863027, 58672, 870, 5840, 11087, 1, 1, 1058.97, 1454.25, 347.75, 4.4411, 60, 6, 1, 'Whitepetal Lake: Fog Walker (DC)'),
(15863028, 58672, 870, 5840, 11087, 1, 1, 1180.69, 1509.65, 350.03, 1.6988, 60, 6, 1, 'Whitepetal Lake: Fog Walker (DC)'),
(15863029, 58672, 870, 5840, 11087, 1, 1, 1082.54, 1535.10, 346.01, 2.1302, 60, 6, 1, 'Whitepetal Lake: Fog Walker (DC)'),
(15863030, 58672, 870, 5840, 11087, 1, 1, 1131.24, 1515.28, 347.27, 2.1396, 60, 6, 1, 'Whitepetal Lake: Fog Walker (DC)'),
(15863031, 58672, 870, 5840, 11087, 1, 1, 1233.78, 1408.06, 357.38, 2.6640, 60, 6, 1, 'Whitepetal Lake: Fog Walker (DC)'),
(15863032, 58672, 870, 5840, 11087, 1, 1, 1113.13, 1377.66, 347.43, 6.1740, 60, 6, 1, 'Whitepetal Lake: Fog Walker (DC)'),
(15863033, 58672, 870, 5840, 11087, 1, 1, 1030.55, 1577.89, 347.20, 5.7427, 60, 6, 1, 'Whitepetal Lake: Fog Walker (DC)'),
(15863034, 58672, 870, 5840, 11087, 1, 1, 1076.96, 1377.53, 353.94, 3.7146, 60, 6, 1, 'Whitepetal Lake: Fog Walker (DC)'),
(15863035, 58672, 870, 5840, 11087, 1, 1, 1047.50, 1407.64, 349.59, 1.5332, 60, 6, 1, 'Whitepetal Lake: Fog Walker (DC)'),
(15863036, 58672, 870, 5840, 11087, 1, 1, 1065.88, 1559.69, 347.67, 3.3740, 60, 6, 1, 'Whitepetal Lake: Fog Walker (DC)'),
(15863037, 58673, 870, 5840, 11084, 1, 1, 770.00, 1573.61, 372.03, 4.6137, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863038, 58673, 870, 5840, 11084, 1, 1, 715.13, 1518.53, 385.81, 6.1184, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863039, 58673, 870, 5840, 11084, 1, 1, 634.20, 1507.49, 412.34, 5.5454, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863040, 58673, 870, 5840, 11084, 1, 1, 618.18, 1491.78, 412.34, 1.3600, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863041, 58673, 870, 5840, 11084, 1, 1, 712.83, 1550.25, 377.27, 0.9877, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863042, 58673, 870, 5840, 11084, 1, 1, 744.11, 1551.33, 373.13, 2.5223, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863043, 58673, 870, 5840, 11084, 1, 1, 742.98, 1585.52, 374.11, 0.1331, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863044, 58673, 870, 5840, 11084, 1, 1, 605.42, 1518.97, 405.66, 1.7444, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863045, 58673, 870, 5840, 11084, 1, 1, 743.33, 1519.28, 385.15, 1.3302, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863046, 58673, 870, 5840, 11084, 1, 1, 694.19, 1556.87, 379.30, 2.6488, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863047, 58673, 870, 5840, 11084, 1, 1, 636.67, 1520.46, 412.51, 2.9936, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863048, 58673, 870, 5840, 11084, 1, 1, 769.29, 1592.97, 371.70, 5.6371, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863049, 58673, 870, 5840, 11084, 1, 1, 671.84, 1520.92, 392.34, 2.5536, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863050, 58673, 870, 5840, 11084, 1, 1, 658.19, 1539.38, 386.47, 0.4493, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863051, 58673, 870, 5840, 11084, 1, 1, 730.16, 1639.12, 377.78, 1.0952, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863052, 58673, 870, 5840, 11084, 1, 1, 654.98, 1500.14, 412.34, 4.4413, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863053, 58673, 870, 5840, 11084, 1, 1, 739.38, 1616.09, 378.75, 5.9960, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863054, 58673, 870, 5840, 11084, 1, 1, 670.94, 1545.28, 381.51, 4.3743, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863055, 58673, 870, 5840, 11084, 1, 1, 749.77, 1496.88, 385.57, 5.3903, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863056, 58673, 870, 5840, 11084, 1, 1, 660.94, 1674.05, 378.26, 4.7797, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863057, 58673, 870, 5840, 11084, 1, 1, 647.00, 1616.41, 384.37, 2.5563, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863058, 58673, 870, 5840, 11084, 1, 1, 713.23, 1532.25, 385.43, 4.4884, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863059, 58673, 870, 5840, 11084, 1, 1, 576.68, 1524.14, 412.36, 5.4139, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863060, 58673, 870, 5840, 11084, 1, 1, 767.79, 1509.56, 381.43, 4.6880, 60, 6, 1, 'Mistfall Village: Slateskin Troublemaker (DC)'),
(15863061, 59379, 870, 5840, 11087, 1, 1, 1053.33, 1427.69, 350.18, 3.4960, 60, 4, 1, 'Whitepetal Lake: Shao-Tien Surveyor (DC)'),
(15863062, 59379, 870, 5840, 11087, 1, 1, 987.57, 1517.69, 348.87, 5.8850, 60, 4, 1, 'Whitepetal Lake: Shao-Tien Surveyor (DC)'),
(15863063, 59379, 870, 5840, 11087, 1, 1, 1128.90, 1530.19, 349.76, 1.8983, 60, 4, 1, 'Whitepetal Lake: Shao-Tien Surveyor (DC)'),
(15863064, 59379, 870, 5840, 11087, 1, 1, 1125.75, 1344.62, 351.42, 1.2900, 60, 4, 1, 'Whitepetal Lake: Shao-Tien Surveyor (DC)'),
(15863065, 59379, 870, 5840, 11087, 1, 1, 1074.19, 1585.67, 347.89, 6.0185, 60, 4, 1, 'Whitepetal Lake: Shao-Tien Surveyor (DC)'),
(15863066, 59379, 870, 5840, 11087, 1, 1, 1044.54, 1577.18, 347.55, 3.4603, 60, 4, 1, 'Whitepetal Lake: Shao-Tien Surveyor (DC)'),
(15863067, 59379, 870, 5840, 11087, 1, 1, 1194.46, 1531.93, 348.63, 0.0612, 60, 4, 1, 'Whitepetal Lake: Shao-Tien Surveyor (DC)'),
(15863068, 59379, 870, 5840, 11087, 1, 1, 1029.24, 1595.41, 349.34, 4.1647, 60, 4, 1, 'Whitepetal Lake: Shao-Tien Surveyor (DC)'),
(15863069, 59379, 870, 5840, 11087, 1, 1, 1219.50, 1493.45, 349.73, 5.9976, 60, 4, 1, 'Whitepetal Lake: Shao-Tien Surveyor (DC)'),
(15863070, 59379, 870, 5840, 11087, 1, 1, 996.25, 1500.17, 349.79, 2.8170, 60, 4, 1, 'Whitepetal Lake: Shao-Tien Surveyor (DC)'),
(15863071, 59379, 870, 5840, 11087, 1, 1, 1032.01, 1435.07, 352.27, 5.1022, 60, 4, 1, 'Whitepetal Lake: Shao-Tien Surveyor (DC)'),
(15863072, 59379, 870, 5840, 11087, 1, 1, 1053.15, 1381.41, 354.58, 1.1912, 60, 4, 1, 'Whitepetal Lake: Shao-Tien Surveyor (DC)'),
(15863073, 59379, 870, 5840, 11087, 1, 1, 1034.90, 1411.66, 354.04, 0.1797, 60, 4, 1, 'Whitepetal Lake: Shao-Tien Surveyor (DC)'),
(15863074, 59379, 870, 5840, 11087, 1, 1, 1123.19, 1368.77, 348.28, 4.5181, 60, 4, 1, 'Whitepetal Lake: Shao-Tien Surveyor (DC)'),
(15863075, 59379, 870, 5840, 11087, 1, 1, 1080.09, 1567.52, 349.70, 5.2435, 60, 4, 1, 'Whitepetal Lake: Shao-Tien Surveyor (DC)'),
(15863076, 59379, 870, 5840, 11087, 1, 1, 1104.83, 1564.06, 347.84, 5.2428, 60, 4, 1, 'Whitepetal Lake: Shao-Tien Surveyor (DC)'),
(15863077, 59379, 870, 5840, 11087, 1, 1, 1200.06, 1327.49, 360.49, 1.4910, 60, 4, 1, 'Whitepetal Lake: Shao-Tien Surveyor (DC)'),
(15863078, 59379, 870, 5840, 11087, 1, 1, 1248.07, 1439.33, 353.23, 3.9010, 60, 4, 1, 'Whitepetal Lake: Shao-Tien Surveyor (DC)'),
(15863079, 2759404, 870, 5840, 11087, 1, 1, 1125.78, 1440.79, 341.00, 0.1539, 60, 6, 1, 'Whitepetal Lake: Knifetooth Swarmer (DC)'),
(15863080, 2759404, 870, 5840, 11087, 1, 1, 1079.25, 1505.78, 341.00, 3.3526, 60, 6, 1, 'Whitepetal Lake: Knifetooth Swarmer (DC)'),
(15863081, 2759404, 870, 5840, 11087, 1, 1, 1155.70, 1447.94, 341.00, 3.2168, 60, 6, 1, 'Whitepetal Lake: Knifetooth Swarmer (DC)'),
(15863082, 2759404, 870, 5840, 11087, 1, 1, 1184.27, 1428.22, 341.00, 3.9379, 60, 6, 1, 'Whitepetal Lake: Knifetooth Swarmer (DC)'),
(15863083, 2759404, 870, 5840, 11087, 1, 1, 1160.81, 1422.07, 341.00, 2.5041, 60, 6, 1, 'Whitepetal Lake: Knifetooth Swarmer (DC)'),
(15863084, 2759404, 870, 5840, 11087, 1, 1, 1109.53, 1470.34, 341.00, 5.9364, 60, 6, 1, 'Whitepetal Lake: Knifetooth Swarmer (DC)'),
(15863085, 2759404, 870, 5840, 11087, 1, 1, 1109.47, 1420.07, 341.00, 5.5980, 60, 6, 1, 'Whitepetal Lake: Knifetooth Swarmer (DC)'),
(15863086, 2759404, 870, 5840, 11087, 1, 1, 1190.09, 1476.24, 341.00, 2.8802, 60, 6, 1, 'Whitepetal Lake: Knifetooth Swarmer (DC)'),
(15863087, 2759404, 870, 5840, 11087, 1, 1, 1132.49, 1488.49, 341.00, 5.1823, 60, 6, 1, 'Whitepetal Lake: Knifetooth Swarmer (DC)'),
(15863088, 2759404, 870, 5840, 11087, 1, 1, 1158.62, 1472.32, 341.00, 4.7634, 60, 6, 1, 'Whitepetal Lake: Knifetooth Swarmer (DC)'),
(15863089, 2759404, 870, 5840, 11087, 1, 1, 1038.91, 1533.95, 341.00, 5.9469, 60, 6, 1, 'Whitepetal Lake: Knifetooth Swarmer (DC)'),
(15863090, 2759404, 870, 5840, 11087, 1, 1, 1116.74, 1398.71, 341.00, 0.2934, 60, 6, 1, 'Whitepetal Lake: Knifetooth Swarmer (DC)'),
(15863091, 2759404, 870, 5840, 11087, 1, 1, 1052.34, 1521.64, 341.00, 4.8815, 60, 6, 1, 'Whitepetal Lake: Knifetooth Swarmer (DC)'),
(15863092, 2759404, 870, 5840, 11087, 1, 1, 1201.49, 1456.82, 341.00, 1.9899, 60, 6, 1, 'Whitepetal Lake: Knifetooth Swarmer (DC)'),
(15863093, 2759404, 870, 5840, 11087, 1, 1, 1094.06, 1430.82, 341.00, 0.2801, 60, 6, 1, 'Whitepetal Lake: Knifetooth Swarmer (DC)'),
(15863094, 2759404, 870, 5840, 11087, 1, 1, 1183.81, 1456.19, 341.00, 2.2573, 60, 6, 1, 'Whitepetal Lake: Knifetooth Swarmer (DC)'),
(15863095, 2759404, 870, 5840, 11087, 1, 1, 1136.30, 1454.69, 341.00, 0.5914, 60, 6, 1, 'Whitepetal Lake: Knifetooth Swarmer (DC)'),
(15863096, 2759404, 870, 5840, 11087, 1, 1, 1172.21, 1441.49, 341.00, 5.5992, 60, 6, 1, 'Whitepetal Lake: Knifetooth Swarmer (DC)'),
(15863097, 2759404, 870, 5840, 11087, 1, 1, 1152.06, 1398.95, 341.00, 3.2595, 60, 6, 1, 'Whitepetal Lake: Knifetooth Swarmer (DC)'),
(15863098, 2759404, 870, 5840, 11087, 1, 1, 1136.36, 1412.77, 341.00, 3.1031, 60, 6, 1, 'Whitepetal Lake: Knifetooth Swarmer (DC)');

-- 2. Quests
DELETE FROM `quest_template` WHERE `ID` IN (30190, 30228, 30284, 30313, 30341);
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RequiredFactionId1`, `RequiredFactionId2`, `RequiredFactionValue1`, `RequiredFactionValue2`, `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `RewardDisplaySpell`, `RewardSpell`, `RewardHonor`, `RewardKillHonor`, `StartItem`, `Flags`, `RequiredPlayerKills`, `RewardItem1`, `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardItem3`, `RewardAmount3`, `RewardItem4`, `RewardAmount4`, `ItemDrop1`, `ItemDropQuantity1`, `ItemDrop2`, `ItemDropQuantity2`, `ItemDrop3`, `ItemDropQuantity3`, `ItemDrop4`, `ItemDropQuantity4`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `RewardChoiceItemID5`, `RewardChoiceItemQuantity5`, `RewardChoiceItemID6`, `RewardChoiceItemQuantity6`, `POIContinent`, `POIx`, `POIy`, `POIPriority`, `RewardTitle`, `RewardTalents`, `RewardArenaPoints`, `RewardFactionID1`, `RewardFactionValue1`, `RewardFactionOverride1`, `RewardFactionID2`, `RewardFactionValue2`, `RewardFactionOverride2`, `RewardFactionID3`, `RewardFactionValue3`, `RewardFactionOverride3`, `RewardFactionID4`, `RewardFactionValue4`, `RewardFactionOverride4`, `RewardFactionID5`, `RewardFactionValue5`, `RewardFactionOverride5`, `TimeAllowed`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`, `RequiredNpcOrGoCount4`, `RequiredItemId1`, `RequiredItemId2`, `RequiredItemId3`, `RequiredItemId4`, `RequiredItemId5`, `RequiredItemId6`, `RequiredItemCount1`, `RequiredItemCount2`, `RequiredItemCount3`, `RequiredItemCount4`, `RequiredItemCount5`, `RequiredItemCount6`, `RewardFactionFlags`, `ObjectiveText1`, `ObjectiveText2`, `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(30190, 2, -1, 230, 5840, 0, 0, 0, 0, 0, 0, 0, 5, 114000, 0, 0, 0, 0, 0, 0, 4096, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1269, 5, 10000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Sprite Plight', 'Kill 8 Slateskin Troublemakers.', 'Sprites again! I hate these things. We need to stop them before they hurt someone or burn down half of the village!$B$BIf you see any of the pests, please deal with them!', '', 'Return to Mayor Shiyo at Mistfall Village in the Vale of Eternal Blossoms.', 58673, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Slateskin Troublemaker slain', '', '', '', 18414),
(30228, 2, -1, 230, 5840, 0, 0, 0, 0, 0, 0, 0, 5, 114000, 0, 0, 0, 0, 0, 0, 4096, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1269, 5, 10000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Troubling the Troublemakers', 'Kill 8 Stonebark sprites.', 'The wood sprites are back. I need you to kill them before they cause anymore trouble.', '', 'Return to Anji Autumnlight at the Ruins of Guo-Lai in the Vale of Eternal Blossoms.', 58545, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Stonebark sprite slain', '', '', '', 18414),
(30284, 2, -1, 230, 5840, 0, 0, 0, 0, 0, 0, 0, 5, 114000, 0, 0, 0, 0, 0, 0, 4096, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1269, 5, 10000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'A Thousand Pointy Teeth', 'Kill 9 Knifetooth Swarmers.', 'The water has been frothing with danger this day! Some sort of swarming, meat-eating fishy nastiness has taken up residence in our lake! Deplorable. And just when I was considering stripping down to my nothings to take a mid-day dip!$B$BYou are adept in the ways of slaughtering any manner of nasty, are you not? Would you put your skills to use this day, in the name of pandaren everywhere desiring a swim?$B$BIt''s a truly noble cause, especially with me among their ranks!', '', 'Return to Ren Firetongue at Whitepetal Lake in the Vale of Eternal Blossoms.', 2759404, 0, 0, 0, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Knifetooth Swarmer slain', '', '', '', 18414),
(30313, 2, -1, 230, 5840, 0, 0, 0, 0, 0, 0, 0, 5, 114000, 0, 0, 0, 0, 0, 0, 4096, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1269, 5, 10000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'The Moving Mists', 'Kill 8 Fog Walkers.', '<He looks down at the dead fog creature at his feet, looks up at you, then points out into the mists surrounding the lake. It seems he wants you to find and kill more of these fog creatures.>', '', 'Return to He Softfoot at Whitepetal Lake in the Vale of Eternal Blossoms.', 58672, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Fog Walker slain', '', '', '', 18414),
(30341, 2, -1, 230, 5840, 0, 0, 0, 0, 0, 0, 0, 5, 114000, 0, 0, 0, 0, 0, 0, 4096, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1269, 5, 10000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Under Watchful Eyes', 'Kill 8 Shao-Tien Surveyors.', '<He looks down at the dead mogu scout at his feet, looks up at you, then points out down the lake shore. It seems he wants you to find and kill more of these mogu scouts.>', '', 'Return to He Softfoot at Whitepetal Lake in the Vale of Eternal Blossoms.', 59379, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Shao-Tien Surveyor slain', '', '', '', 18414);

DELETE FROM `quest_template_addon` WHERE `ID` IN (30190, 30228, 30284, 30313, 30341);
INSERT INTO `quest_template_addon` (`ID`, `SpecialFlags`) VALUES
(30190, 1),
(30228, 1),
(30284, 1),
(30313, 1),
(30341, 1);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (30190, 30228, 30284, 30313, 30341);
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`, `VerifiedBuild`) VALUES
(30190, 'We need to figure out where these things are coming from. We''re dealing with this near daily and it''s getting out of hand.$B$BThank you for your help.', 18414),
(30228, 'Some peace and quiet. Thank you.', 18414),
(30284, 'Aren''t you just the sweetest thing?! I do rather like you.$B$BI''m going to take that afore-mentioned dip now. I''ll be modest and delay my disrobing until you depart, as a repayment for your kindness.$B$B...you''re missing quite the sight though, I must say.', 18414),
(30313, '<He pats you on the shoulder and nods his thanks.>', 18414),
(30341, '<He bows thankfully.>', 18414);

DELETE FROM `creature_queststarter` WHERE `quest` IN (30190, 30228, 30284, 30313, 30341);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(58819, 30190),
(58503, 30228),
(59343, 30284),
(59342, 30313),
(59342, 30341);

DELETE FROM `creature_questender` WHERE `quest` IN (30190, 30228, 30284, 30313, 30341);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(58819, 30190),
(58503, 30228),
(59343, 30284),
(59342, 30313),
(59342, 30341);

DELETE FROM `quest_poi` WHERE `QuestID` IN (30190, 30228, 30284, 30313, 30341);
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `VerifiedBuild`) VALUES
(30190, 0, -1, 870, 1212, 0, 0, 1, 0),
(30190, 1, 0, 870, 1212, 0, 0, 0, 0),
(30228, 0, -1, 870, 1212, 0, 0, 1, 0),
(30228, 1, 0, 870, 1212, 0, 0, 0, 0),
(30284, 0, -1, 870, 1212, 0, 0, 1, 0),
(30284, 1, 0, 870, 1212, 0, 0, 0, 0),
(30313, 0, -1, 870, 1212, 0, 0, 1, 0),
(30313, 1, 0, 870, 1212, 0, 0, 0, 0),
(30341, 0, -1, 870, 1212, 0, 0, 1, 0),
(30341, 1, 0, 870, 1212, 0, 0, 0, 0);

DELETE FROM `quest_poi_points` WHERE `QuestID` IN (30190, 30228, 30284, 30313, 30341);
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(30190, 0, 0, 698, 1585, 0),
(30190, 1, 0, 577, 1524, 0),
(30190, 1, 1, 618, 1492, 0),
(30190, 1, 2, 750, 1497, 0),
(30190, 1, 3, 768, 1510, 0),
(30190, 1, 4, 770, 1574, 0),
(30190, 1, 5, 769, 1593, 0),
(30190, 1, 6, 730, 1639, 0),
(30190, 1, 7, 661, 1674, 0),
(30228, 0, 0, 1305, 1621, 0),
(30228, 1, 0, 1202, 1566, 0),
(30228, 1, 1, 1244, 1544, 0),
(30228, 1, 2, 1370, 1544, 0),
(30228, 1, 3, 1401, 1546, 0),
(30228, 1, 4, 1394, 1618, 0),
(30228, 1, 5, 1387, 1665, 0),
(30228, 1, 6, 1328, 1731, 0),
(30228, 1, 7, 1298, 1725, 0),
(30284, 0, 0, 1171, 1409, 0),
(30284, 1, 0, 1039, 1534, 0),
(30284, 1, 1, 1094, 1431, 0),
(30284, 1, 2, 1117, 1399, 0),
(30284, 1, 3, 1152, 1399, 0),
(30284, 1, 4, 1184, 1428, 0),
(30284, 1, 5, 1201, 1457, 0),
(30284, 1, 6, 1190, 1476, 0),
(30313, 0, 0, 1171, 1375, 0),
(30313, 1, 0, 1023, 1542, 0),
(30313, 1, 1, 1048, 1408, 0),
(30313, 1, 2, 1058, 1395, 0),
(30313, 1, 3, 1077, 1378, 0),
(30313, 1, 4, 1113, 1378, 0),
(30313, 1, 5, 1234, 1408, 0),
(30313, 1, 6, 1196, 1497, 0),
(30313, 1, 7, 1181, 1510, 0),
(30313, 1, 8, 1031, 1578, 0),
(30341, 0, 0, 1171, 1375, 0),
(30341, 1, 0, 988, 1518, 0),
(30341, 1, 1, 1035, 1412, 0),
(30341, 1, 2, 1053, 1381, 0),
(30341, 1, 3, 1126, 1345, 0),
(30341, 1, 4, 1200, 1327, 0),
(30341, 1, 5, 1248, 1439, 0),
(30341, 1, 6, 1220, 1493, 0),
(30341, 1, 7, 1194, 1532, 0),
(30341, 1, 8, 1074, 1586, 0),
(30341, 1, 9, 1029, 1595, 0);

-- 3. Daily rotation: Whitepetal Lake 3 of 9 a day, Mistfall Village 2 of 11, Ruins of Guo-Lai 3 of 9
DELETE FROM `pool_quest` WHERE `entry` IN (30190, 30228, 30284, 30313, 30341);
INSERT INTO `pool_quest` (`entry`, `pool_entry`, `description`) VALUES
(30190, 84208, 'Sprite Plight'),
(30228, 84211, 'Troubling the Troublemakers'),
(30284, 84207, 'A Thousand Pointy Teeth'),
(30313, 84207, 'The Moving Mists'),
(30341, 84207, 'Under Watchful Eyes');

UPDATE `pool_template` SET `max_limit` = 3 WHERE `entry` = 84207;
