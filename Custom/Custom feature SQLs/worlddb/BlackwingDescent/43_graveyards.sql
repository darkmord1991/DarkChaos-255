-- Three raids without a graveyard (world database). Takes effect at the next server start.
-- Who died in Blackwing Descent, the Karazhan Crypts or Naxxramas (map 2921) and released his spirit came to Westfall or Crossroads.
-- Now: Sea of Cinders in the Searing Gorge as in Cataclysm, Morgan's Plot in Deadwind Pass, Blackwood Lake in the Eastern Plaguelands.
-- Undo: 43_graveyards_revert.sql
DELETE FROM `graveyard_zone` WHERE (`ID` = 1848 AND `GhostZone` = 5788) OR (`ID` = 36 AND `GhostZone` = 16074) OR (`ID` = 15116 AND `GhostZone` = 16394);
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Faction`, `Comment`) VALUES
(1848, 5788, 0, 'Searing Gorge, Sea of Cinders GY (753) - Blackwing Descent'),
(36, 16074, 0, 'Deadwind Pass, Morgan''s Plot - Karazhan Crypts'),
(15116, 16394, 0, 'Eastern Plaguelands, Blackwood Lake (751) - Naxxramas (2921)');
