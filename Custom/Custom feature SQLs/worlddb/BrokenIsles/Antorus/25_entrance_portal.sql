-- Antorus (map 1712): the picture of the instance portal at its entrance on the Broken Isles, map 1220, on Krasus' Landing in Dalaran, eight
-- yards beside the one of the Seat of the Triumvirate. By hand: the instance's own import only holds its own map. The way in itself is the
-- area trigger of 21_raid_instance.sql. Object 252245 (Instance Portal) comes with Suramar's templates and with the Cathedral's own.

DELETE FROM `gameobject` WHERE `guid` = 6020002;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`,
  `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`,
  `Comment`) VALUES
(6020002, 252245, 1220, 0, 0, 1, 1, -859, 4268.8, 748.58, 0.7396, 0, 0, 0.361429, 0.932400, 7200, 255, 1, '', 26972, 'BI-735 portal of map 1712');
