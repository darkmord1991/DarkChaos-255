-- Gate of the Setting Sun: the visible portal at the dungeon's entrance on the wall (map 870). Release 5 has the entrance trigger, but the portal
-- itself was only in the files of the Vale of Eternal Blossoms. The Vale writes the same row again later.
-- Also deleted: two conditions of Xuen (64528, Kun-Lai) for a SmartAI row that no longer exists, because Xuen has a C++ script since release 3.
-- Needs release 5's SQL. Takes effect with the next restart. Undo: 23_gate_portal_revert.sql

DELETE FROM `gameobject` WHERE `guid` = 4423543 AND `id` = 212899;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(4423543, 212899, 870, 5840, 6396, 1, 1, 698.727, 2079.7, 374.694, 3.20397, 0, 0, 0, 1, 120, 255, 1, '', 18414, 'PA-548 523543 tier 0');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 64528 AND `SourceId` = 0;
