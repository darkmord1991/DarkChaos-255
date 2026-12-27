-- Emerald Sanctum: takes back 19_trash_spawns.sql (run 20_trash_tuning_undo.sql first)

DELETE FROM `waypoint_data` WHERE `id` BETWEEN 165201000 AND 165209999;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 16520100 AND 16520999;
DELETE FROM `creature` WHERE `guid` BETWEEN 16520100 AND 16520999 AND `id` IN (883, 1420, 4030101, 4030102, 4030103, 4030104, 4030105, 4030106, 4030107, 4030108, 4030109, 4030110, 4030111, 4030112, 4030113, 4030114);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` BETWEEN 4030111 AND 4030150;
DELETE FROM `creature_loot_template` WHERE `Entry` BETWEEN 4030111 AND 4030150;
DELETE FROM `creature_equip_template` WHERE `CreatureID` BETWEEN 4030111 AND 4030150;
DELETE FROM `creature_template_model` WHERE `CreatureID` BETWEEN 4030111 AND 4030150;
DELETE FROM `creature_template` WHERE `entry` BETWEEN 4030111 AND 4030150;

-- Check
SELECT 'trash spawns (want 0)' AS `check`, CAST(COUNT(*) AS CHAR) AS `result`
    FROM `creature` WHERE `guid` BETWEEN 16520100 AND 16520999
UNION ALL SELECT 'new templates (want 0)' AS `check`, CAST(COUNT(*) AS CHAR) AS `result`
    FROM `creature_template` WHERE `entry` BETWEEN 4030111 AND 4030150;
