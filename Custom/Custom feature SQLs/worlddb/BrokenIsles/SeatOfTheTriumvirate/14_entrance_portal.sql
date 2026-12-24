-- SeatOfTheTriumvirate (map 1753): the picture of the instance portal at its entrance on the Broken Isles, map 1220,
-- above the Lightforged Beacon on Krasus Landing, Dalaran. By hand: the instance's own import only holds its own map. The way in itself is the area
-- trigger of 13_instance.sql. Object 252245 (Instance Portal) comes with Suramar's templates and with the Cathedral's own.

DELETE FROM `gameobject` WHERE `guid` = 6020001 AND `id` = 252245;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`,
  `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`,
  `Comment`) VALUES
(6020001, 252245, 1220, 0, 0, 1, 1, -853.705, 4262.12, 748.66, 0.7396, 0, 0, 0.361429, 0.932400, 7200, 255, 1, '', 26972, 'BI-735 portal of map 1753');
