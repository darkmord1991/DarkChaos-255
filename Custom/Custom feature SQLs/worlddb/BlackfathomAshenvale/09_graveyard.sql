-- Blackfathom Deeps (Ashenvale, map 820): where the dead go
--
-- The building reports area 719, the same as the stock dungeon (map 48). Its only graveyard is in Darkshore on the old
-- Kalimdor map, far away from our door. Now: Ashenvale, Zoram Strand GY on map 750, about 435 yards from the door.
-- 16103 is the area of the whole map, for places the building does not cover.
-- Needs Map.dbc with entrance map 750 for map 820. Without it area 719 still leads to Darkshore.
-- The stock dungeon keeps its graveyard: the core takes the one on the entrance map of the dungeon.
-- Can be run again. Needs a restart. Undo: 09_graveyard_undo.sql.

DELETE FROM `graveyard_zone` WHERE `ID` = 15060 AND `GhostZone` IN (719, 16103);
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Faction`, `Comment`) VALUES
(15060, 719, 0, 'Blackfathom Deeps Ashenvale (map 820) -> Zoram Strand GY (750)'),
(15060, 16103, 0, 'Blackfathom Deeps Ashenvale (map 820) -> Zoram Strand GY (750)');
