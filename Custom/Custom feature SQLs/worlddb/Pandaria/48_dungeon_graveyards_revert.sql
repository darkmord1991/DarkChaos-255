-- Way back of 48_dungeon_graveyards.sql: the three dungeons use the graveyards on map 751 again.
--
-- Database: acore_world. Active after a restart of the worldserver.

START TRANSACTION;

DELETE FROM `graveyard_zone` WHERE `ID` IN (15354,15355,15356);
DELETE FROM `game_graveyard` WHERE `ID` IN (15354,15355,15356);

DELETE FROM `graveyard_zone` WHERE (`ID`, `GhostZone`) IN ((15138, 6052), (15138, 6109), (15139, 6066));
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Faction`, `Comment`) VALUES
(15138, 6052, 0, 'DC1001 Scarlet Halls - Tirisfal Glades GY (map 751)'),
(15138, 6109, 0, 'DC1004 Scarlet Monastery (Pandaria) - Tirisfal Glades GY (map 751)'),
(15139, 6066, 0, 'DC1007 Scholomance (Pandaria) - Caer Darrow GY (map 751)');

COMMIT;
