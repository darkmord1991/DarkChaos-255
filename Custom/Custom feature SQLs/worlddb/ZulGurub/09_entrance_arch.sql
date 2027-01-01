-- Zul'Gurub (map 859): the entrance in The Marshlands of Un'Goro (map 752) can be seen from afar
--
-- The portal floated in the meadow without a frame. Now the troll stone arch stands around it (ZulDrak_Archway_01),
-- the same one as at the door of Zul'Aman. Tried in the test client on 2026-12-31 with a temporary object: it stands on
-- the ground, with the portal in its middle.
--
-- Run it on acore_world. Works from the next restart. Can be run again.
-- Undo: 09_entrance_arch_revert.sql

DELETE FROM `gameobject_template` WHERE `entry` = 859002;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `castBarCaption`, `size`, `VerifiedBuild`) VALUES
(859002, 5, 60847, 'Zul''Gurub', '', 1, 0);

DELETE FROM `gameobject` WHERE `guid` = 7230027;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(7230027, 859002, 752, -7438.39, -2275.64, -268.1, 1.17841, 0.555699, 0.831384, 300, 100, 1);
