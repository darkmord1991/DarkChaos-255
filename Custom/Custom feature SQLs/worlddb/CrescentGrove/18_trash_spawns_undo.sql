-- Crescent Grove: takes back 18_trash_spawns.sql (run 19_trash_tuning_undo.sql first)

DELETE FROM `waypoint_data` WHERE `id` BETWEEN 165101000 AND 165109999;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 16510100 AND 16510999;
DELETE FROM `creature` WHERE `guid` BETWEEN 16510100 AND 16510999 AND `id` IN (883, 4020101, 4020102, 4020103, 4020104, 4020105, 4020106, 4020107, 4020108, 4020109, 4020110, 4020111, 4020112, 4020113, 4020114, 4020115, 4020116, 4020117, 4020118, 4020119, 4020120, 4020121);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` BETWEEN 4020113 AND 4020150;
DELETE FROM `creature_loot_template` WHERE `Entry` BETWEEN 4020113 AND 4020150;
DELETE FROM `creature_equip_template` WHERE `CreatureID` BETWEEN 4020113 AND 4020150;
DELETE FROM `creature_template_model` WHERE `CreatureID` BETWEEN 4020113 AND 4020150;
DELETE FROM `creature_template` WHERE `entry` BETWEEN 4020113 AND 4020150;

-- Check
SELECT 'trash spawns (want 0)' AS `check`, CAST(COUNT(*) AS CHAR) AS `result`
    FROM `creature` WHERE `guid` BETWEEN 16510100 AND 16510999
UNION ALL SELECT 'new templates (want 0)' AS `check`, CAST(COUNT(*) AS CHAR) AS `result`
    FROM `creature_template` WHERE `entry` BETWEEN 4020113 AND 4020150;
