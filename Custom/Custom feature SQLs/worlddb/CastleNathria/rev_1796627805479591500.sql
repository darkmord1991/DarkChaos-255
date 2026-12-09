-- Castle Nathria (map 2296, zone 13224): add a graveyard.
-- The raid had no graveyard_zone row, so a ghost released inside was sent to the faction
-- default graveyard (Westfall or the Crossroads) and logged "Table `graveyard_zone`
-- incomplete: Zone 13224". The raid has no walk-in entrance (players arrive by the
-- dc_teleporter row 802 or game_tele 10620), so an outside graveyard would leave the ghost
-- unable to reach its corpse. The graveyard sits inside, at the teleporter landing point;
-- the ghost walks back to its corpse. Faction 0 = both teams.
-- Live without a restart: .reload game_graveyard, then .reload graveyard_zone.
DELETE FROM `game_graveyard` WHERE `ID` = 15330;
INSERT INTO `game_graveyard` (`ID`, `Map`, `x`, `y`, `z`, `Comment`) VALUES
(15330, 2296, -1865.94, 6721.381, 4319.212, 'Castle Nathria, raid entrance (teleporter landing)');

DELETE FROM `graveyard_zone` WHERE `ID` = 15330 AND `GhostZone` = 13224;
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Faction`, `Comment`) VALUES
(15330, 13224, 0, 'Castle Nathria - raid entrance');
