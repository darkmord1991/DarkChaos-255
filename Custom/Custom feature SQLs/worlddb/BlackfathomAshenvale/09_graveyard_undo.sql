-- Blackfathom Deeps (Ashenvale, map 820): takes 09_graveyard.sql back. The Darkshore row of the stock dungeon stays.

DELETE FROM `graveyard_zone` WHERE `ID` = 15060 AND `GhostZone` IN (719, 16103);
