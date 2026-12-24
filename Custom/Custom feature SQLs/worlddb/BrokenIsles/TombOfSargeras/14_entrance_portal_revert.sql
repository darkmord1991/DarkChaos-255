-- Takes 14_entrance_portal.sql back.

DELETE FROM `gameobject` WHERE `guid` = 6060001;
DELETE FROM `gameobject_template_addon` WHERE `entry` = 253130;
DELETE FROM `gameobject_template` WHERE `entry` = 253130;
