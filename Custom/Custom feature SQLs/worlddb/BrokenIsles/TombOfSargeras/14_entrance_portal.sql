-- TombOfSargeras (map 1676): the picture of the raid's portal at its entrance on the Broken Isles, map 1220, above the steps of the
-- Tomb of Sargeras, Broken Shore. By hand: the raid's own import only holds its own map. The way in itself is the area trigger of
-- 21_raid_instance.sql. Object 253130 is 253126 (Instance Portal) twice as large; in Legion it also stands at the Trial of Valor.

DELETE FROM `gameobject_template` WHERE `entry` = 253130;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(253130,5,6450,'Instance Portal','','','',3,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',26972);

DELETE FROM `gameobject_template_addon` WHERE `entry` = 253130;
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`) VALUES
(253130,0,32,0,0,0,0,0,0);

DELETE FROM `gameobject` WHERE `guid` = 6060001;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`,
  `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`,
  `Comment`) VALUES
(6060001, 253130, 1220, 0, 0, 1, 1, -539.802, 2433.68, 113.95, 2.2136, 0, 0, 0.894271, 0.447526, 7200, 255, 1, '', 26972, 'BI-735 portal of map 1676');
