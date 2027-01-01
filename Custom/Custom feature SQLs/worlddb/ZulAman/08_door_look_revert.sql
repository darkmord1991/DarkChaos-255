-- Zul'Aman (map 826): takes back 08_door_look.sql
--
-- Works from the next restart.

DELETE FROM `gameobject` WHERE `guid` = 7210075;
DELETE FROM `gameobject_template` WHERE `entry` = 7400827;
UPDATE `gameobject_template` SET `displayId` = 672, `size` = 1.6 WHERE `entry` = 7400826;
