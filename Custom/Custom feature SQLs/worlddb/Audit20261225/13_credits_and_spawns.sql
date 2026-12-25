-- Quest enemies that gave no credit or were missing on the copied zones (2026-12-25)
-- For the database acore_world. Can be run again. Takes effect at the next restart. Undo: 13_credits_and_spawns_revert.sql
--
-- 1. Map 750 has two sets of some creatures, and the quest counted only one of them. The texts of these quests say "any" of the
--    group, and the source databases have the credits:
--      13602   Naga of the Strand             now also the second set of Myrmidons, Wave Riders, Sorceresses, and the Priestesses
--      13624   A Squad of Your Own            now also the other 11 Ashenvale Wreckers (1 counted) and 53 Horde Invaders
--      13867   Culling the Furbolg Threat     now also the second set of Shamans, Avengers, Pathfinders
--      24435   Mop Up                         now also Spitelash Siren
--      28640   Fresh Frostsabers              now also Frostsaber Stalker
--      28641   Pride of the Dinner Table      now also the second set
--      303012  Yeti Manners                   now also the second set
--      27779   Gnomebliteration (map 752)     now also Crazed Spiderbot Pilot
-- 2. Quest enemies whose places never came along on map 750 (an import ended at the edge of Jadefire Run), from the Cataclysm data:
--      Blackfathom Tide Priestess   20 more
--      Jadefire Rogue               14 more
--      Jadefire Shadowstalker       10 more
--      Jaedenar Hunter               4 more
--      Infernal Sentry              11 more

UPDATE `creature_template` SET `KillCredit1` = 3703711, `KillCredit2` = 0 WHERE `entry` = 3603711; -- Wrathtail Myrmidon
UPDATE `creature_template` SET `KillCredit1` = 3703711, `KillCredit2` = 0 WHERE `entry` = 3603713; -- Wrathtail Wave Rider
UPDATE `creature_template` SET `KillCredit1` = 3703711, `KillCredit2` = 0 WHERE `entry` = 3603717; -- Wrathtail Sorceress
UPDATE `creature_template` SET `KillCredit1` = 3703711, `KillCredit2` = 0 WHERE `entry` = 3603944; -- Wrathtail Priestess
UPDATE `creature_template` SET `KillCredit1` = 6190, `KillCredit2` = 0 WHERE `entry` = 3606195; -- Spitelash Siren
UPDATE `creature_template` SET `KillCredit1` = 7431, `KillCredit2` = 0 WHERE `entry` = 3607432; -- Frostsaber Stalker
UPDATE `creature_template` SET `KillCredit1` = 7431, `KillCredit2` = 0 WHERE `entry` = 3707432; -- Frostsaber Stalker
UPDATE `creature_template` SET `KillCredit1` = 3707434, `KillCredit2` = 0 WHERE `entry` = 3607433; -- Frostsaber Huntress
UPDATE `creature_template` SET `KillCredit1` = 3707434, `KillCredit2` = 0 WHERE `entry` = 3607434; -- Frostsaber Pride Watcher
UPDATE `creature_template` SET `KillCredit1` = 3707458, `KillCredit2` = 0 WHERE `entry` = 3607458; -- Ice Thistle Yeti
UPDATE `creature_template` SET `KillCredit1` = 3707460, `KillCredit2` = 0 WHERE `entry` = 3607460; -- Ice Thistle Patriarch
UPDATE `creature_template` SET `KillCredit1` = 3733283, `KillCredit2` = 0 WHERE `entry` = 3633283; -- Ashenvale Wrecker
UPDATE `creature_template` SET `KillCredit1` = 3733334, `KillCredit2` = 0 WHERE `entry` = 3633334; -- Horde Invader
UPDATE `creature_template` SET `KillCredit1` = 3924, `KillCredit2` = 3603925 WHERE `entry` = 3703924; -- Thistlefur Shaman
UPDATE `creature_template` SET `KillCredit1` = 3925, `KillCredit2` = 3603925 WHERE `entry` = 3703925; -- Thistlefur Avenger
UPDATE `creature_template` SET `KillCredit1` = 3603925, `KillCredit2` = 0 WHERE `entry` = 3703926; -- Thistlefur Pathfinder
UPDATE `creature_template` SET `KillCredit1` = 46394, `KillCredit2` = 0 WHERE `entry` = 46568; -- Crazed Spiderbot Pilot

DELETE FROM `creature` WHERE `guid` BETWEEN 3889600 AND 3889658 AND `id` IN (3704802, 3707106, 3707110, 3707126, 3707136) AND `map` = 750;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `Comment`) VALUES
(3889600, 3704802, 750, 4931, 4931, 1, 1, 1, 4341.680, 884.226, -20.329, 5.9188, 90, 0, 0, 1, 0, 0, 'Blackfathom Tide Priestess'),
(3889601, 3704802, 750, 4931, 4931, 1, 1, 1, 4334.700, 860.866, -20.669, 1.7446, 90, 0, 0, 1, 0, 0, 'Blackfathom Tide Priestess'),
(3889602, 3704802, 750, 4931, 4931, 1, 1, 1, 4325.480, 916.593, -16.656, 3.8623, 90, 0, 0, 1, 0, 0, 'Blackfathom Tide Priestess'),
(3889603, 3704802, 750, 4931, 4931, 1, 1, 1, 4318.810, 898.655, -13.829, 0.0075, 90, 0, 0, 1, 0, 0, 'Blackfathom Tide Priestess'),
(3889604, 3704802, 750, 4931, 4931, 1, 1, 1, 4313.010, 947.744, -22.791, 2.6244, 90, 0, 0, 1, 0, 0, 'Blackfathom Tide Priestess'),
(3889605, 3704802, 750, 4931, 4931, 1, 1, 1, 4312.430, 935.293, -18.507, 5.3206, 90, 0, 0, 1, 0, 0, 'Blackfathom Tide Priestess'),
(3889606, 3704802, 750, 4931, 4931, 1, 1, 1, 4309.780, 864.253, -15.089, 5.5403, 90, 0, 0, 1, 0, 0, 'Blackfathom Tide Priestess'),
(3889607, 3704802, 750, 4931, 4931, 1, 1, 1, 4291.130, 896.790, -12.106, 5.1335, 90, 0, 0, 1, 0, 0, 'Blackfathom Tide Priestess'),
(3889608, 3704802, 750, 4931, 4931, 1, 1, 1, 4289.270, 976.253, -24.397, 5.9067, 90, 0, 0, 1, 0, 0, 'Blackfathom Tide Priestess'),
(3889609, 3704802, 750, 4931, 4931, 1, 1, 1, 4284.710, 850.422, -9.504, 5.3657, 90, 0, 0, 1, 0, 0, 'Blackfathom Tide Priestess'),
(3889610, 3704802, 750, 4931, 4931, 1, 1, 1, 4280.680, 947.359, -22.469, 4.4171, 90, 0, 0, 1, 0, 0, 'Blackfathom Tide Priestess'),
(3889611, 3704802, 750, 4931, 4931, 1, 1, 1, 4280.280, 849.049, -7.797, 3.6828, 90, 0, 0, 1, 0, 0, 'Blackfathom Tide Priestess'),
(3889612, 3704802, 750, 4931, 4931, 1, 1, 1, 4271.830, 840.690, -4.185, 0.2673, 90, 0, 0, 1, 0, 0, 'Blackfathom Tide Priestess'),
(3889613, 3704802, 750, 4931, 4931, 1, 1, 1, 4265.370, 899.157, -13.999, 4.8426, 90, 0, 0, 1, 0, 0, 'Blackfathom Tide Priestess'),
(3889614, 3704802, 750, 4931, 4931, 1, 1, 1, 4254.400, 665.796, -29.055, 5.2520, 90, 0, 0, 1, 0, 0, 'Blackfathom Tide Priestess'),
(3889615, 3704802, 750, 4931, 4931, 1, 1, 1, 4251.640, 821.716, -7.208, 5.6542, 90, 0, 0, 1, 0, 0, 'Blackfathom Tide Priestess'),
(3889616, 3704802, 750, 4931, 4931, 1, 1, 1, 4247.030, 680.036, -28.813, 2.6982, 90, 0, 0, 1, 0, 0, 'Blackfathom Tide Priestess'),
(3889617, 3704802, 750, 4931, 4931, 1, 1, 1, 4235.090, 792.741, -16.612, 1.0672, 90, 0, 0, 1, 0, 0, 'Blackfathom Tide Priestess'),
(3889618, 3704802, 750, 4931, 4931, 1, 1, 1, 4211.180, 745.555, -23.739, 4.9985, 90, 0, 0, 1, 0, 0, 'Blackfathom Tide Priestess'),
(3889619, 3704802, 750, 4931, 4931, 1, 1, 1, 4210.110, 717.455, -24.656, 4.1429, 90, 0, 0, 1, 0, 0, 'Blackfathom Tide Priestess'),
(3889620, 3707106, 750, 4927, 4927, 1, 1, 0, 4461.480, -487.730, 306.550, 4.3800, 90, 5, 0, 2880, 0, 1, 'Jadefire Rogue'),
(3889621, 3707106, 750, 4927, 4927, 1, 1, 0, 4478.420, -621.150, 279.910, 3.5200, 90, 5, 0, 2880, 0, 1, 'Jadefire Rogue'),
(3889622, 3707106, 750, 4927, 4927, 1, 1, 0, 4495.130, -476.410, 310.420, 4.6000, 90, 5, 0, 2880, 0, 1, 'Jadefire Rogue'),
(3889623, 3707106, 750, 4927, 4927, 1, 1, 0, 4499.760, -497.790, 304.720, 3.5200, 90, 5, 0, 2880, 0, 1, 'Jadefire Rogue'),
(3889624, 3707106, 750, 4927, 4927, 1, 1, 0, 4500.460, -519.450, 298.090, 4.4900, 90, 5, 0, 2880, 0, 1, 'Jadefire Rogue'),
(3889625, 3707106, 750, 4927, 4927, 1, 1, 0, 4502.210, -566.930, 289.570, 3.7800, 90, 5, 0, 2880, 0, 1, 'Jadefire Rogue'),
(3889626, 3707106, 750, 4927, 4927, 1, 1, 0, 4505.230, -535.670, 293.140, 4.7400, 90, 5, 0, 2880, 0, 1, 'Jadefire Rogue'),
(3889627, 3707106, 750, 4927, 4927, 1, 1, 0, 4509.050, -596.060, 283.240, 3.5200, 90, 5, 0, 2880, 0, 1, 'Jadefire Rogue'),
(3889628, 3707106, 750, 4927, 4927, 1, 1, 0, 4530.550, -489.270, 305.650, 5.2800, 90, 5, 0, 2880, 0, 1, 'Jadefire Rogue'),
(3889629, 3707106, 750, 4927, 4927, 1, 1, 0, 4544.340, -611.260, 278.010, 3.5200, 90, 5, 0, 2880, 0, 1, 'Jadefire Rogue'),
(3889630, 3707106, 750, 4927, 4927, 1, 1, 0, 4560.930, -486.790, 303.420, 3.9500, 90, 5, 0, 2880, 0, 1, 'Jadefire Rogue'),
(3889631, 3707106, 750, 4927, 4927, 1, 1, 0, 4577.210, -556.260, 290.170, 4.4500, 90, 5, 0, 2880, 0, 1, 'Jadefire Rogue'),
(3889632, 3707106, 750, 4927, 4927, 1, 1, 0, 4578.410, -518.890, 293.920, 3.1100, 90, 5, 0, 2880, 0, 1, 'Jadefire Rogue'),
(3889633, 3707106, 750, 4927, 4927, 1, 1, 0, 4596.570, -600.340, 281.120, 2.8600, 90, 5, 0, 2880, 0, 1, 'Jadefire Rogue'),
(3889634, 3707110, 750, 4927, 4927, 1, 1, 0, 4456.240, -558.750, 288.650, 4.8500, 90, 5, 0, 3082, 0, 1, 'Jadefire Shadowstalker'),
(3889635, 3707110, 750, 4927, 4927, 1, 1, 0, 4462.930, -591.280, 282.660, 4.7300, 90, 5, 0, 3082, 0, 1, 'Jadefire Shadowstalker'),
(3889636, 3707110, 750, 4927, 4927, 1, 1, 0, 4481.750, -522.030, 297.560, 3.7900, 90, 5, 0, 3082, 0, 1, 'Jadefire Shadowstalker'),
(3889637, 3707110, 750, 4927, 4927, 1, 1, 0, 4484.680, -586.310, 284.010, 5.1000, 90, 5, 0, 3082, 0, 1, 'Jadefire Shadowstalker'),
(3889638, 3707110, 750, 4927, 4927, 1, 1, 0, 4511.550, -623.760, 275.150, 5.4800, 90, 5, 0, 3082, 0, 1, 'Jadefire Shadowstalker'),
(3889639, 3707110, 750, 4927, 4927, 1, 1, 0, 4522.270, -569.330, 289.040, 6.0400, 90, 5, 0, 3082, 0, 1, 'Jadefire Shadowstalker'),
(3889640, 3707110, 750, 4927, 4927, 1, 1, 0, 4542.060, -517.550, 296.840, 2.0900, 90, 5, 0, 3082, 0, 1, 'Jadefire Shadowstalker'),
(3889641, 3707110, 750, 4927, 4927, 1, 1, 0, 4546.160, -582.900, 286.760, 3.7900, 90, 5, 0, 3082, 0, 1, 'Jadefire Shadowstalker'),
(3889642, 3707110, 750, 4927, 4927, 1, 1, 0, 4562.870, -584.100, 284.700, 5.4600, 90, 5, 0, 3082, 0, 1, 'Jadefire Shadowstalker'),
(3889643, 3707110, 750, 4927, 4927, 1, 1, 0, 4583.410, -490.880, 298.480, 5.1500, 90, 5, 0, 3082, 0, 1, 'Jadefire Shadowstalker'),
(3889644, 3707126, 750, 4927, 4927, 1, 1, 0, 4915.930, -393.370, 333.800, 3.0900, 120, 0, 0, 3082, 0, 0, 'Jaedenar Hunter'),
(3889645, 3707126, 750, 4927, 4927, 1, 1, 0, 5085.530, -467.760, 298.530, 4.7800, 120, 0, 0, 3082, 0, 0, 'Jaedenar Hunter'),
(3889646, 3707126, 750, 4927, 4927, 1, 1, 0, 5163.570, -468.950, 300.639, 2.9100, 120, 0, 0, 3082, 0, 0, 'Jaedenar Hunter'),
(3889647, 3707126, 750, 4927, 4927, 1, 1, 0, 5280.390, -698.680, 268.290, 1.5400, 120, 0, 0, 3082, 0, 0, 'Jaedenar Hunter'),
(3889648, 3707136, 750, 4927, 4927, 1, 1, 0, 5485.350, -745.410, 334.670, 6.2500, 60, 10, 0, 2964, 0, 1, 'Infernal Sentry'),
(3889649, 3707136, 750, 4927, 4927, 1, 1, 0, 5487.740, -954.180, 368.640, 4.6000, 60, 10, 0, 2964, 0, 1, 'Infernal Sentry'),
(3889650, 3707136, 750, 4927, 4927, 1, 1, 0, 5502.940, -820.570, 354.110, 4.2300, 60, 10, 0, 2964, 0, 1, 'Infernal Sentry'),
(3889651, 3707136, 750, 4927, 4927, 1, 1, 0, 5551.680, -878.970, 377.930, 4.0000, 60, 10, 0, 2964, 0, 1, 'Infernal Sentry'),
(3889652, 3707136, 750, 4927, 4927, 1, 1, 0, 5619.500, -949.460, 369.440, 6.1700, 60, 10, 0, 2964, 0, 1, 'Infernal Sentry'),
(3889653, 3707136, 750, 4927, 4927, 1, 1, 0, 5694.330, -857.700, 379.780, 2.4900, 60, 10, 0, 2964, 0, 1, 'Infernal Sentry'),
(3889654, 3707136, 750, 4927, 4927, 1, 1, 0, 5621.980, -684.911, 343.497, 1.6027, 60, 10, 0, 2964, 0, 1, 'Infernal Sentry'),
(3889655, 3707136, 750, 4927, 4927, 1, 1, 0, 5550.170, -682.577, 334.879, 1.0554, 60, 10, 0, 2964, 0, 1, 'Infernal Sentry'),
(3889656, 3707136, 750, 4927, 4927, 1, 1, 0, 5676.710, -774.422, 371.307, 0.3211, 60, 10, 0, 2964, 0, 1, 'Infernal Sentry'),
(3889657, 3707136, 750, 4927, 4927, 1, 1, 0, 5588.620, -786.878, 337.032, 2.7803, 60, 10, 0, 2964, 0, 1, 'Infernal Sentry'),
(3889658, 3707136, 750, 4927, 4927, 1, 1, 0, 5546.850, -736.161, 342.720, 1.6020, 60, 10, 0, 2964, 0, 1, 'Infernal Sentry');

UPDATE `version` SET `cache_id` = `cache_id` + 1;
