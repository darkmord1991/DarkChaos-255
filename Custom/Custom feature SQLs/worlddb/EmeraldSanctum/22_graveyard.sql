-- Emerald Sanctum (map 824): where the dead go
--
-- The dungeon's area 16106 had no graveyard. The core then sends the dead to its default graveyard in Westfall or the
-- Barrens, on another map than the door. Now: Mount Hyjal, Nordrassil, map 750, about 70 yards from the door.
-- Can be run again. Needs a restart. Undo: 22_graveyard_undo.sql.

DELETE FROM `graveyard_zone` WHERE `GhostZone` = 16106;
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Faction`, `Comment`) VALUES
(15015, 16106, 0, 'Emerald Sanctum (map 824) -> Mount Hyjal, Nordrassil (750)');
