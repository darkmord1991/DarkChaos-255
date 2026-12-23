-- Undo of 17_raid_graveyard.sql: the rows of 02_graveyards.sql.
DELETE FROM `game_graveyard` WHERE `ID` = 4575;
INSERT INTO `game_graveyard` (`ID`, `Map`, `x`, `y`, `z`, `Comment`) VALUES
(4575, 870, 1167.39, 685.608, 348.911, 'DC870 Vale of Eternal Blossoms - Vale Raid GY');
DELETE FROM `graveyard_zone` WHERE `ID` = 4575;
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Faction`, `Comment`) VALUES
(4575, 5840, 0, 'DC870 Vale of Eternal Blossoms: gy 4575 (both factions)');
DELETE FROM `creature` WHERE `guid` = 3870083;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(3870083, 6491, 870, 5840, 6145, 1, 1, 0, 1162.62, 689.852, 348.993, 5.57747, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'DC870 spirit healer, gy 4575 (5.4.8 506581)');
