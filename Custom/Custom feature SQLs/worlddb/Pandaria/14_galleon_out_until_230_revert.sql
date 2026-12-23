-- Undo of 14_galleon_out_until_230.sql: the two spawns as they were on 2026-12-22.

DELETE FROM `creature` WHERE `id` IN (62346,62352) AND `guid` IN (4416614,4416616) AND `map` = 870;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(4416614,62352,870,5805,5985,1,1,1,-633.570984,-286.860992,156.041,0.704248011,300,0,0,1,0,0,0,0,0,'',18414,0,'PA-548 516614 tier 1'),
(4416616,62346,870,5805,6387,1,1,0,-572.945007,-102.899002,156.181,1.61634004,86400,0,0,1,0,0,0,0,0,'',18414,0,'PA-548 516616 tier 1');
