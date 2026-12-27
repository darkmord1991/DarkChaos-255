-- Timbermaw Hold (map 819): takes 18_graveyard.sql back. Before it the area had no row at all.

DELETE FROM `graveyard_zone` WHERE `GhostZone` = 5640 AND `ID` = 15025;
