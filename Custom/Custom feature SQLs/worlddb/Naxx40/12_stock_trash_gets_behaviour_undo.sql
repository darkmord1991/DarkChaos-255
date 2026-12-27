-- Way back of 12_stock_trash_gets_behaviour.sql: the stock rows stand in the raid again.
-- For acore_world. Safe to run twice. 

UPDATE `creature` SET `id` = 16448 WHERE `map` = 2921 AND `id` = 351100;
UPDATE `creature` SET `id` = 16449 WHERE `map` = 2921 AND `id` = 351101;
UPDATE `creature` SET `id` = 16453 WHERE `map` = 2921 AND `id` = 351102;
UPDATE `creature` SET `id` = 16157 WHERE `map` = 2921 AND `id` = 351103;
UPDATE `creature` SET `id` = 16158 WHERE `map` = 2921 AND `id` = 351104;
UPDATE `creature` SET `id` = 16451 WHERE `map` = 2921 AND `id` = 351105;
UPDATE `creature` SET `id` = 16452 WHERE `map` = 2921 AND `id` = 351106;
UPDATE `creature` SET `id` = 16861 WHERE `map` = 2921 AND `id` = 351107;
DELETE FROM `creature_template` WHERE `entry` IN (351100, 351101, 351102, 351103, 351104, 351105, 351106, 351107);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (351100, 351101, 351102, 351103, 351104, 351105, 351106, 351107);
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (351100, 351101, 351102, 351103, 351104, 351105, 351106, 351107);
DELETE FROM `creature_template_addon` WHERE `entry` IN (351100, 351101, 351102, 351103, 351104, 351105, 351106, 351107);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (351100, 351101, 351102, 351103, 351104, 351105, 351106, 351107);
