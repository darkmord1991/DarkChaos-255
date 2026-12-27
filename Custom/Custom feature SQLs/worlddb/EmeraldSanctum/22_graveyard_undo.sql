-- Emerald Sanctum (map 824): takes 22_graveyard.sql back. Before it the area had no row at all.

DELETE FROM `graveyard_zone` WHERE `GhostZone` = 16106 AND `ID` = 15015;
