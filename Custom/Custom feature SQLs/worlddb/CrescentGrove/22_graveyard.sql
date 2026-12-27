-- Crescent Grove (map 823): where the dead go
--
-- The dungeon's area 16104 had no graveyard. The core then sends the dead to its default graveyard in Westfall or the
-- Barrens, on another map than the door. Now: Ashenvale, Nightsong GY, map 750, about 730 yards from the door.
-- Can be run again. Needs a restart. Undo: 22_graveyard_undo.sql.

DELETE FROM `graveyard_zone` WHERE `GhostZone` = 16104;
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Faction`, `Comment`) VALUES
(15049, 16104, 0, 'Crescent Grove (map 823) -> Ashenvale, Nightsong GY (750)');
