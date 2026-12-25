-- Entrances for the seven instances without a row in areatrigger_teleport. Without one the Group Finder leaves an
-- instance out of its list, and a login into a reset copy ends at the hearthstone instead of the entrance.
--
-- The triggers have no size on purpose: they tell the server where an instance starts, nobody can walk into them, and
-- the client needs no AreaTrigger.dbc rows. Stratholme, Scholomance and Naxxramas 40 keep their doors on map 751 (trigger
-- creatures and the runestone); the other four stay reachable through the teleporter and the Group Finder only.
-- The arrival points are those of dc_teleporter. Ids: 70000 + map id.
--
-- Can be run again. Needs a restart (areatrigger has no reload command). Undo: 04_missing_instance_entrances_revert.sql

DELETE FROM `areatrigger` WHERE `entry` IN (70821, 70822, 71001, 71004, 71007, 72296, 72921);
INSERT INTO `areatrigger` (`entry`, `map`, `x`, `y`, `z`, `radius`, `length`, `width`, `height`, `orientation`) VALUES
(70821, 751, 3392.46, -3389.2, 143.07, 0, 0, 0, 0, 0),
(70822, 751, 1282.05, -2548.73, 85.4, 0, 0, 0, 0, 0),
(71001, 751, 2869.32, -820.818, 160.333, 0, 0, 0, 0, 0),
(71004, 751, 2915.34, -801.58, 160.333, 0, 0, 0, 0, 0),
(71007, 751, 1273.91, -2553.09, 90.6353, 0, 0, 0, 0, 0),
(72296, 2296, -1865.94, 6721.381, 4319.212, 0, 0, 0, 0, 0),
(72921, 751, 3123.26, -3869.36, 138.34, 0, 0, 0, 0, 0);

DELETE FROM `areatrigger_teleport` WHERE `ID` IN (70821, 70822, 71001, 71004, 71007, 72296, 72921);
INSERT INTO `areatrigger_teleport` (`ID`, `Name`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(70821, 'Stratholme (DarkChaos) - Entrance point', 821, 3393.27, -3392, 143.15, 1.571),
(70822, 'Scholomance (DarkChaos) - Entrance point', 822, 199.88, 125.35, 138.43, 4.677),
(71001, 'Scarlet Halls - Entrance point', 1001, 836.666, 605.141, 12.8149, 4.65618),
(71004, 'Scarlet Monastery (Pandaria) - Entrance point', 1004, 1124.64, 512.467, 0.989549, 1.5708),
(71007, 'Scholomance (Pandaria) - Entrance point', 1007, 199.876, 125.346, 138.43, 4.67748),
(72296, 'Castle Nathria - Entrance point', 2296, -1865.94, 6721.381, 4319.212, 1.6),
(72921, 'Naxxramas 40 - Entrance point', 2921, 3005.51, -3434.64, 304.195, 6.2831);
