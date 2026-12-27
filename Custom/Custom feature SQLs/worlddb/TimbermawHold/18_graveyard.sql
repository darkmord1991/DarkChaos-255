-- Timbermaw Hold (map 819): where the dead go
--
-- The dungeon's area 5640 had no graveyard. The core then sends the dead to its default graveyard in Westfall or the
-- Barrens, on another map than the door. Now: Winterspring, West GY, map 750, about 570 yards from the door.
-- Can be run again. Needs a restart. Undo: 18_graveyard_undo.sql.

DELETE FROM `graveyard_zone` WHERE `GhostZone` = 5640;
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Faction`, `Comment`) VALUES
(15025, 5640, 0, 'Timbermaw Hold (map 819) -> Winterspring, West GY (750)');
