-- Takes back 2026_12_26_creature_health_step2.sql: every creature it raised gets the health of the first step again. For the database acore_world. Effect at the next restart.
-- To take back both steps, run this file first and 2026_12_25_creature_health_undo.sql after it. If that one was run first by mistake, this file goes straight back to the
-- health before both steps. A row changed by a later file is left alone.

UPDATE `creature_template` `ct` JOIN `dc_balance_health_backup_20261226` `b` ON `b`.`entry` = `ct`.`entry`
SET `ct`.`HealthModifier` = IF(EXISTS (SELECT 1 FROM `information_schema`.`TABLES` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_balance_health_backup_20261225'), `b`.`HealthModifier`, `b`.`before_step1`)
WHERE `ct`.`HealthModifier` BETWEEN `b`.`HealthModifier` * `b`.`factor` * 0.9995 AND `b`.`HealthModifier` * `b`.`factor` * 1.0005;

DROP TABLE IF EXISTS `dc_balance_health_backup_20261226`;
