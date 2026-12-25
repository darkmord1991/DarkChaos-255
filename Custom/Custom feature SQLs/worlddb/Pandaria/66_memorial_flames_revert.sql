-- Undo of 66_memorial_flames.sql

UPDATE `gameobject_template` SET `type` = 5, `displayId` = 6548, `name` = 'New Year Horde Hanging Banner 02', `size` = 1, `Data0` = 0, `Data1` = 0, `Data4` = 0 WHERE `entry` = 210213;
UPDATE `gameobject_template` SET `type` = 5, `displayId` = 6549, `name` = 'New Year Alliance Standing Banner', `size` = 1, `Data0` = 0, `Data1` = 0, `Data4` = 0 WHERE `entry` = 210214;
UPDATE `gameobject_template_addon` SET `flags` = 0 WHERE `entry` IN (210213, 210214);
