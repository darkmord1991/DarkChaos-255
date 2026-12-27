-- Scarlet Citadel (map 816), step 1: the server's entries for the map.
-- Needs Map.dbc row 816 and the MapDifficulty rows on server and clients, and the copied vmap/mmap files (00_README.md).
-- areatrigger 70816 has no size on purpose: it only tells the Group Finder and the login code where the instance starts.
-- Can be run again. Undo: 99_undo.sql.

DELETE FROM `instance_template` WHERE `map` = 816;
INSERT INTO `instance_template` (`map`, `parent`, `script`, `allowMount`) VALUES
(816, 0, 'instance_scarlet_citadel_dc', 0);

DELETE FROM `dungeon_access_template` WHERE `id` BETWEEN 1293 AND 1295 AND `map_id` = 816;
INSERT INTO `dungeon_access_template` (`id`, `map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`) VALUES
(1293, 816, 0, 132, 0, 0, 'Scarlet Citadel - Normal'),
(1294, 816, 1, 230, 255, 0, 'Scarlet Citadel - Heroic'),
(1295, 816, 2, 230, 255, 0, 'Scarlet Citadel - Mythic');

DELETE FROM `graveyard_zone` WHERE `GhostZone` = 17100;
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Faction`, `Comment`) VALUES
(15138, 17100, 0, 'Scarlet Citadel (map 816) -> Tirisfal Glades, Scarlet Monastery GY (751)');

DELETE FROM `areatrigger` WHERE `entry` = 70816;
INSERT INTO `areatrigger` (`entry`, `map`, `x`, `y`, `z`, `radius`, `length`, `width`, `height`, `orientation`) VALUES
(70816, 751, 2884.45, -822.01, 160.333, 0, 0, 0, 0, 0);

DELETE FROM `areatrigger_teleport` WHERE `ID` = 70816;
INSERT INTO `areatrigger_teleport` (`ID`, `Name`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(70816, 'Scarlet Citadel - Entrance point', 816, 66, 11, 18.78, 0);

DELETE FROM `game_tele` WHERE `id` = 5842000 AND `name` = 'dcscarletcitadel';
INSERT INTO `game_tele` (`id`, `position_x`, `position_y`, `position_z`, `orientation`, `map`, `name`) VALUES
(5842000, 66, 11, 18.78, 0, 816, 'dcscarletcitadel');

SELECT 'instance_template row (want 1)' AS `check`,
    CAST(COUNT(*) AS CHAR) AS `result`
    FROM `instance_template` WHERE `map` = 816 AND `script` = 'instance_scarlet_citadel_dc'
UNION ALL SELECT 'access rows (want 3)',
    CAST(COUNT(*) AS CHAR)
    FROM `dungeon_access_template` WHERE `map_id` = 816
UNION ALL SELECT 'graveyard (want 1)',
    CAST(COUNT(*) AS CHAR)
    FROM `graveyard_zone` WHERE `GhostZone` = 17100
UNION ALL SELECT 'entrance point (want 1)',
    CAST(COUNT(*) AS CHAR)
    FROM `areatrigger` `a` JOIN `areatrigger_teleport` `t` ON `t`.`ID` = `a`.`entry` WHERE `a`.`entry` = 70816 AND `t`.`target_map` = 816
UNION ALL SELECT 'teleport command (want 1)',
    CAST(COUNT(*) AS CHAR)
    FROM `game_tele` WHERE `id` = 5842000;
