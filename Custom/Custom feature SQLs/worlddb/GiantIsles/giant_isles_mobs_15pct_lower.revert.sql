-- Revert of giant_isles_mobs_15pct_lower.sql: the Isle of Giants mobs get back the DamageModifier and HealthModifier
-- they had before that file first ran (kept in dc_balance_mob_tune_backup), and their backup rows are removed so a
-- later run starts from the restored values. Entries 400000-401999 are only ever backed up by that file.
-- Apply to acore_world, then restart the worldserver.

UPDATE `creature_template` AS `ct` JOIN `dc_balance_mob_tune_backup` AS `b` ON `b`.`entry` = `ct`.`entry`
SET `ct`.`HealthModifier` = `b`.`HealthModifier`, `ct`.`DamageModifier` = `b`.`DamageModifier`
WHERE `ct`.`entry` BETWEEN 400000 AND 401999;

DELETE FROM `dc_balance_mob_tune_backup` WHERE `entry` BETWEEN 400000 AND 401999;
