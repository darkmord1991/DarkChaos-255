-- Zul'Aman (map 826): the door at Jintha'Alor can be seen from afar
--
-- The old portal (display 672) is only a faint haze in daylight on the meadow. Now a troll stone arch
-- (ZulDrak_Archway_01) stands around it, and the portal is the blue one of the Cataclysm dungeons (display 8196).
-- Tried in the test client on 2026-12-31: one walks through the arch straight into the dungeon.
--
-- Run it on acore_world. Works from the next restart. Can be run again.
-- Undo: 08_door_look_revert.sql

UPDATE `gameobject_template` SET `displayId` = 8196, `size` = 1 WHERE `entry` = 7400826;

DELETE FROM `gameobject_template` WHERE `entry` = 7400827;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `castBarCaption`, `size`, `VerifiedBuild`) VALUES
(7400827, 5, 60847, 'Zul''Aman', '', 1, 0);

DELETE FROM `gameobject` WHERE `guid` = 7210075;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(7210075, 7400827, 751, -664, -3936, 239.2, 1, 300, 100, 1);
