-- --------------------------------------------------------------------------
-- Gilneas City (map 815): instance, access, graveyards, teleport names
--
-- Needs Map row 815 on the server. Without it the core logs errors for map 815 and skips the rows.
-- Heroic and Mythic have no access row on purpose: they are closed (07_dc_difficulty.sql).
-- Written by tools/gen_gilneas_city.py: change the script, not this file.
-- --------------------------------------------------------------------------

DELETE FROM `instance_template` WHERE `map` = 815;
INSERT INTO `instance_template` (`map`, `parent`, `script`, `allowMount`) VALUES
(815, 751, 'instance_gilneas_city_dc', 0);

DELETE FROM `dungeon_access_template` WHERE `id` IN (1290, 1291, 1292) OR `map_id` = 815;
INSERT INTO `dungeon_access_template` (`id`, `map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`) VALUES
(1290, 815, 0, 130, 0, 0, 'Gilneas City - Normal');

DELETE FROM `graveyard_zone` WHERE `GhostZone` = 5208;
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Faction`, `Comment`) VALUES
(15134, 5208, 67, 'Gilneas City -> Forsaken Forward Command'),
(15135, 5208, 0, 'Gilneas City -> map 751'),
(15140, 5208, 469, 'Gilneas City -> 7th Legion Submarine');

DELETE FROM `game_tele` WHERE `id` IN (5840000, 5840001) OR `name` IN ('dcgilneascity', 'dcgilneasdoor');
INSERT INTO `game_tele` (`id`, `position_x`, `position_y`, `position_z`, `orientation`, `map`, `name`) VALUES
(5840000, -1100, 2237.75, 182.86, 2.6, 815, 'dcgilneascity'),
(5840001, -880.3, 1447.5, 36.95, 2.23, 751, 'dcgilneasdoor');
