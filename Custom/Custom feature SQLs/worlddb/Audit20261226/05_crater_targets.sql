-- Azshara Crater: quest targets that were gone for up to two hours (2026-12-26). Everybody who came second had to wait; bots gave up.
--
-- 1. Seven bounties with a single target each: Prince Nazjak, Molok the Crusher, Marticar and Doomsayer Jurim came back after one hour,
--    Gondria after two hours, Lethtendris and Nexus-Prince Shaffar after five minutes. Now two minutes.
-- 2. "Tide of Murlocs", "The Turned Timbermaw", "The Restless Dead", "Varo'then's Journal": five to eleven targets for up to fifteen
--    kills, back after five minutes. Now one minute.
-- 3. "The Captive Elder" (300303) asks for ten Thistlefur Shamans and there was only one, back after five minutes. Three more beside it,
--    all back after 30 seconds.
--
-- Run any time, works from the next server start. Can be run twice. Way back: 05_crater_targets_revert.sql

-- 1. Bounties
UPDATE `creature` SET `spawntimesecs` = 120 WHERE `id` IN (2604, 2779, 14327, 18344, 18680, 18686, 33776) AND `guid` IN (9000947, 9000932, 9001098, 9001266, 9001284, 9001252, 9001354);

-- 2. Groups of targets
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `id` IN (46, 6185, 6187, 16303) AND `guid` IN (9000584, 9000585, 9000586, 9000587, 9000589, 9000948, 9000949, 9000950, 9000951, 9000952, 9000953, 9000954, 9000955, 9000956, 9000957, 9000958, 9000615, 9000616, 9000617, 9000618, 9000619, 9000620, 9000621, 9000622, 9000623, 9000624, 9000625);

-- 3. Thistlefur Shamans
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `id` IN (3924) AND `guid` IN (9000694);
DELETE FROM `creature` WHERE `id` = 3924 AND `guid` IN (9010101, 9010102, 9010103);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(9010101, 3924, 37, 0, 0, 1, 1, 1, 272, 556, 279.52, 4.1, 30, 8, 0, 1, 0, 1, 0, 0, 0, '', 0, 'The Captive Elder (300303)'),
(9010102, 3924, 37, 0, 0, 1, 1, 1, 256, 560, 280.89, 4.9, 30, 8, 0, 1, 0, 1, 0, 0, 0, '', 0, 'The Captive Elder (300303)'),
(9010103, 3924, 37, 0, 0, 1, 1, 1, 246, 549, 281.83, 5.6, 30, 8, 0, 1, 0, 1, 0, 0, 0, '', 0, 'The Captive Elder (300303)');
