-- Undo of 65_zhus_despair.sql

UPDATE `creature_template` SET `faction` = 35, `AIName` = '' WHERE `entry` = 58360;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 58360 AND `source_type` = 0;

DELETE FROM `creature` WHERE `id` = 40217 AND `guid` IN (4405704, 4411897);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(4405704, 40217, 870, 5785, 6517, 1, 1, 0, 4.5, -1328.56, -9.91719e32, 8, 300, 7.786, 0, 1, 0, 1, 0, 0, 0, '', 18414, 0, 'PA-548 505704 tier 0'),
(4411897, 40217, 870, 5805, 5805, 1, 1, 0, 4.5, -1091.54, -9.92094e32, 8, 300, 7.786, 0, 1, 0, 1, 0, 0, 0, '', 18414, 0, 'PA-548 511897 tier 0');
DELETE FROM `creature` WHERE `id` = 62277 AND `guid` IN (4400075, 4401561, 4403820);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(4400075, 62277, 870, 5785, 5785, 1, 1, 0, 1347.28, -792.719, -5364.13, 1.75202, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 18414, 0, 'PA-548 500075 tier 1'),
(4401561, 62277, 870, 5785, 5867, 1, 1, 0, 2549.66, -628.483, -5053.1, 6.27957, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 18414, 0, 'PA-548 501561 tier 0'),
(4403820, 62277, 870, 5785, 5953, 1, 1, 0, 1125.98, -384.405, -2281.36, 0.151369, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 18414, 0, 'PA-548 503820 tier 1');
DELETE FROM `gameobject` WHERE `id` = 212177 AND `guid` = 4400014;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(4400014, 212177, 870, 5785, 5785, 1, 1, 1300.7, -847.451, -5050.21, 3.14159, 0, 0, 1, 0.00000126759, 300, 255, 1, '', 18414, 'PA-548 500014 tier 1');
