-- CathedralOfEternalNight (map 1677): the picture of the instance portal at its entrance on the Broken Isles, map 1220,
-- on the steps of the Tomb of Sargeras, Broken Shore. By hand: the instance's own import only holds its own map. The way in itself is the area
-- trigger of 13_instance.sql. Object 252245 (Instance Portal) comes with Suramar's templates and with the Cathedral's own.

DELETE FROM `gameobject` WHERE `guid` = 6010001 AND `id` = 252245;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`,
  `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`,
  `Comment`) VALUES
(6010001, 252245, 1220, 0, 0, 1, 1, -432.998, 2422.34, 110.693, 0.771, 0, 0, 0.376022, 0.926611, 7200, 255, 1, '', 26972, 'BI-735 portal of map 1677');
