-- Ghosts from the raised copies of Stratholme (map 821) and Shadowfang Keep (map 825) go to map 751.
-- The upstream update 2026_12_29_00.sql (merge 61) clears the graveyards of zones 2017 and 209 and knows only the stock
-- maps; without these two rows a ghost lands on the old Eastern Kingdoms (map 0).
-- Run it AFTER the first start with merge 61, then: .reload graveyard_zone
DELETE FROM `graveyard_zone` WHERE (`ID` = 15127 AND `GhostZone` = 2017) OR (`ID` = 15137 AND `GhostZone` = 209);
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Faction`, `Comment`) VALUES
(15127, 2017, 0, 'Stratholme copy (map 821) - Eastern Plaguelands, Stratholme (751)'),
(15137, 209, 0, 'Shadowfang Keep copy (map 825) - Silverpine Forest, Shadowfang Keep GY (751)');
