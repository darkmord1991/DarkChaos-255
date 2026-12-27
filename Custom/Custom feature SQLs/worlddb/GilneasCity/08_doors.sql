-- --------------------------------------------------------------------------
-- Gilneas City (map 815): way in on map 751 and way out
--
-- The spot at the Greymane Wall is a PROPOSAL. Look at it first: .go xyz -880.3 1447.5 36.95 751 2.23
-- The client needs AreaTrigger rows 11140 and 11141 as well, otherwise nothing happens on touch.
-- Written by tools/gen_gilneas_city.py: change the script, not this file.
-- --------------------------------------------------------------------------

DELETE FROM `areatrigger` WHERE `entry` IN (11140, 11141);
INSERT INTO `areatrigger` (`entry`, `map`, `x`, `y`, `z`, `radius`, `length`, `width`, `height`, `orientation`) VALUES
(11140, 815, -1091.2, 2232.21, 182.86, 3, 0, 0, 0, 0),
(11141, 751, -873, 1438, 38.76, 3, 0, 0, 0, 0);

DELETE FROM `areatrigger_teleport` WHERE `ID` IN (11140, 11141);
INSERT INTO `areatrigger_teleport` (`ID`, `Name`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(11140, 'Gilneas City - Exit', 751, -880.3, 1447.5, 36.95, 2.23),
(11141, 'Gilneas City - Entrance', 815, -1100, 2237.75, 182.86, 2.6);

DELETE FROM `gameobject_template` WHERE `entry` = 5841900;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `ScriptName`) VALUES
(5841900, 5, 672, 'Gilneas City', 1.6, '');

DELETE FROM `gameobject` WHERE `guid` = 16580999 AND `id` = 5841900;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(16580999, 5841900, 751, 1, 1, -873, 1438, 38.76, 2.23, 0, 0, 0.89791, 0.44018, 300, 100, 1);
