-- Pandaria 48: Scarlet Halls (1001), Scarlet Monastery (1004) and Scholomance (1007) get their graveyard inside.
--
-- Database: acore_world. Active after a restart of the worldserver.
-- Needs the worldserver build with the change in Player::UpdateHomebindTime (a player without a group is sent home from
-- an instance whose graveyard lies inside it). Without it such a player would be put back to the start again and again.
--
-- The only way into the three dungeons is the teleporter. A player who died there and released stood as a ghost in
-- Tirisfal or at Caer Darrow (map 751) and could not run back in: there is no door that leads to the body.
-- Now the ghost stands at the start of the dungeon, where the teleporter drops players, and walks to the body.
-- Castle Nathria and the four scenarios do the same.
--
-- Way back: 48_dungeon_graveyards_revert.sql. Can be run again.

START TRANSACTION;

DELETE FROM `game_graveyard` WHERE `ID` IN (15354,15355,15356);
INSERT INTO `game_graveyard` (`ID`, `Map`, `x`, `y`, `z`, `Comment`) VALUES
(15354, 1001, 836.666, 605.141, 12.815, 'DC1001 Scarlet Halls, start'),
(15355, 1004, 1124.64, 512.467, 0.99, 'DC1004 Scarlet Monastery (Pandaria), start'),
(15356, 1007, 199.876, 125.346, 138.43, 'DC1007 Scholomance (Pandaria), start');

DELETE FROM `graveyard_zone` WHERE (`ID`, `GhostZone`) IN ((15138, 6052), (15138, 6109), (15139, 6066));

DELETE FROM `graveyard_zone` WHERE `ID` IN (15354,15355,15356);
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Faction`, `Comment`) VALUES
(15354, 6052, 0, 'DC1001 Scarlet Halls - start of the dungeon'),
(15355, 6109, 0, 'DC1004 Scarlet Monastery (Pandaria) - start of the dungeon'),
(15356, 6066, 0, 'DC1007 Scholomance (Pandaria) - start of the dungeon');

COMMIT;
