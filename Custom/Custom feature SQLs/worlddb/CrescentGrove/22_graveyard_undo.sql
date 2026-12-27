-- Crescent Grove (map 823): takes 22_graveyard.sql back. Before it the area had no row at all.

DELETE FROM `graveyard_zone` WHERE `GhostZone` = 16104 AND `ID` = 15049;
