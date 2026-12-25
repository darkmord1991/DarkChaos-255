-- Takes back 2026_12_25_creature_health.sql: every creature it raised gets its old health again. For the database acore_world. Effect at the next restart.
-- A row changed by a later file is left alone.

UPDATE `creature_template` `ct` JOIN `dc_balance_health_backup_20261225` `b` ON `b`.`entry` = `ct`.`entry`
SET `ct`.`HealthModifier` = `b`.`HealthModifier`
WHERE `ct`.`HealthModifier` BETWEEN `b`.`HealthModifier` * `b`.`factor` * 0.9995 AND `b`.`HealthModifier` * `b`.`factor` * 1.0005;

DROP TABLE IF EXISTS `dc_balance_health_backup_20261225`;
