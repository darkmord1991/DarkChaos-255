-- Broken Isles: Trial of Valor (map 1648): Odyn's chest, one spawn per difficulty
-- Hand-made (work/chest_sql.py). Templates and loot: 02_templates.sql, 24_raid_loot.sql. Negative time: the chest is not there
-- until the instance script calls DoRespawnGameObject.

-- the importer writes every spawn for the first difficulty only
UPDATE `creature` SET `spawnMask` = 15 WHERE `map` = 1648 AND `spawnMask` = 1;
UPDATE `gameobject` SET `spawnMask` = 15 WHERE `map` = 1648 AND `spawnMask` = 1;

DELETE FROM `gameobject` WHERE `guid` IN (6040001,6040002,6040003,6040004);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(6040001,260526,1648,8440,8440,1,1,2412.42,528.691,748.995,0,0,0,0,1,-1,255,1,'',0,'BI-735 Odyn''s chest (10)'),
(6040002,1660526,1648,8440,8440,2,1,2412.42,528.691,748.995,0,0,0,0,1,-1,255,1,'',0,'BI-735 Odyn''s chest (25)'),
(6040003,1760526,1648,8440,8440,4,1,2412.42,528.691,748.995,0,0,0,0,1,-1,255,1,'',0,'BI-735 Odyn''s chest (10 heroic)'),
(6040004,1860526,1648,8440,8440,8,1,2412.42,528.691,748.995,0,0,0,0,1,-1,255,1,'',0,'BI-735 Odyn''s chest (25 heroic)');
