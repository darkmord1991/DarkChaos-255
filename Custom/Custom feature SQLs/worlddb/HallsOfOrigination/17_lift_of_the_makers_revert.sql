-- Halls of Origination: undo 17_lift_of_the_makers.sql (values as live on 2026-12-20). The controllers teleport again.
DELETE FROM `gameobject` WHERE `guid` = 16575490 AND `id` = 207548;
DELETE FROM `gameobject_template_addon` WHERE `entry` = 207548;
DELETE FROM `gameobject_template` WHERE `entry` = 207548;
UPDATE `gameobject_template` SET `type` = 5, `Data0` = 0, `Data1` = 0 WHERE `entry` = 207547;
UPDATE `gameobject_template_addon` SET `flags` = 32 WHERE `entry` = 207547;
