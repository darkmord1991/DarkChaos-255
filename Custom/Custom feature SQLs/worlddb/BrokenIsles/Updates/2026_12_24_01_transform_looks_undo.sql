-- Undo of 2026_12_24_01_transform_looks.sql
-- For the database acore_world. Only the rows that differ from the live tables of 2026-12-24 15:51 CET. Can be run again.
-- Only as long as nobody changed the same rows later.

SET NAMES utf8mb4 COLLATE utf8mb4_unicode_ci;

-- creature_template: 29 rows, 0 of them stay
DELETE FROM `creature_template` WHERE `entry` IN (50125, 61796, 62087, 62221, 64055, 64669, 64670, 64671, 66193, 66864, 66920, 66945, 67072, 67074, 67076, 67078, 67079, 67080, 68309, 68461, 82164, 84677, 97277, 98289, 106469, 108392, 110798, 114652, 116484);

-- creature_template_model: 38 rows, 0 of them stay
DELETE FROM `creature_template_model` WHERE `CreatureID` = 50125 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 61796 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 62087 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 62221 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 64055 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 64669 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 64670 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 64671 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 66193 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 66864 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 66920 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 66945 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 67072 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 67074 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 67076 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 67078 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 67079 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 67080 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 68309 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 68461 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 82164 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 84677 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97277 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98289 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106469 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 108392 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 110798 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114652 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116484 AND `Idx` IN (0);
