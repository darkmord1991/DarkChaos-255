-- Second step: creatures of level 176-255 in the open world get 5 to 37 percent more health on top of 2026_12_25_creature_health.sql.
-- Why: after the first step they live 7 seconds of the middle damage at level 185-210 and 6 from level 225 on, against 8.3 at 131-175
-- (737,000 solo fights of bots, 12-26 00:03 to 11:13 CET, with the higher caster damage). Expected with this file: 7 to 8 seconds.
-- Factor: 1.12 at 180, 1.17 at 185, 1.18 at 205, 1.22 at 210, 1.25 at 215, 1.28 at 220, 1.33 at 225, 1.36 at 230, 1.37 at 255. Damage, experience and loot stay.
-- Touched: creatures that still hold exactly the value of the first step, and the world quest creatures of Pandaria (8470001-8499999), which got the first step in their own file.
-- NOT touched: creatures that a later file made weaker or stronger on purpose (Audit20261225/22_weak_creatures.sql and others), world bosses, dungeons, raids,
-- and 30 creatures that already kill 12 percent or more of the solo bots that fight them (12-25 and 12-26, at least 40 fights each).
-- For the database acore_world. Needs 2026_12_25_creature_health.sql before it. Can be run again. Effect at the next restart.
-- Undo: 2026_12_26_creature_health_step2_undo.sql

CREATE TABLE IF NOT EXISTS `dc_balance_health_backup_20261226` (
  `entry` INT UNSIGNED NOT NULL,
  `HealthModifier` FLOAT NOT NULL COMMENT 'value before this file',
  `factor` FLOAT NOT NULL,
  `before_step1` FLOAT NOT NULL COMMENT 'value before 2026_12_25_creature_health.sql',
  PRIMARY KEY (`entry`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

DELETE FROM `dc_balance_health_backup_20261226` WHERE `entry` NOT IN (SELECT `entry` FROM `creature_template`);
INSERT IGNORE INTO `dc_balance_health_backup_20261226` (`entry`, `HealthModifier`, `factor`, `before_step1`)
SELECT `w`.`entry`, `w`.`HealthModifier`,
       CASE
           WHEN `w`.`lvl` <= 180 THEN 1.00 + (`w`.`lvl` - 175) * 0.0240
           WHEN `w`.`lvl` <= 185 THEN 1.12 + (`w`.`lvl` - 180) * 0.0100
           WHEN `w`.`lvl` <= 205 THEN 1.17 + (`w`.`lvl` - 185) * 0.0005
           WHEN `w`.`lvl` <= 210 THEN 1.18 + (`w`.`lvl` - 205) * 0.0080
           WHEN `w`.`lvl` <= 215 THEN 1.22 + (`w`.`lvl` - 210) * 0.0060
           WHEN `w`.`lvl` <= 220 THEN 1.25 + (`w`.`lvl` - 215) * 0.0060
           WHEN `w`.`lvl` <= 225 THEN 1.28 + (`w`.`lvl` - 220) * 0.0100
           WHEN `w`.`lvl` <= 230 THEN 1.33 + (`w`.`lvl` - 225) * 0.0060
           ELSE 1.36 + (`w`.`lvl` - 230) * 0.0004 END,
       `w`.`before_step1`
FROM (
    SELECT `ct`.`entry`, `ct`.`HealthModifier`, (`ct`.`minlevel` + `ct`.`maxlevel`) / 2 AS `lvl`, IF(`b`.`entry` IS NULL, `ct`.`HealthModifier`, `b`.`HealthModifier`) AS `before_step1`
    FROM `creature_template` `ct`
    LEFT JOIN `dc_balance_health_backup_20261225` `b` ON `b`.`entry` = `ct`.`entry`
    WHERE `ct`.`minlevel` >= 176 AND `ct`.`maxlevel` <= 255
      AND (`ct`.`HealthModifier` BETWEEN `b`.`HealthModifier` * `b`.`factor` * 0.9995 AND `b`.`HealthModifier` * `b`.`factor` * 1.0005
           OR (`ct`.`entry` BETWEEN 8470001 AND 8499999 AND `ct`.`HealthModifier` > 0))
  ) `w`
WHERE `w`.`entry` NOT IN (46323, 47374, 47611, 48119, 48174, 48472, 49519, 49605, 49729, 55291, 57257, 57330, 58945, 60603, 62568, 62572, 63494, 65584, 65880, 67071, 96307, 101116, 102729, 103208, 106516, 107098, 108489, 111489, 111490, 111767);

-- A row that no longer holds the value kept above (already raised, or changed by a later file) is left alone.
UPDATE `creature_template` `ct` JOIN `dc_balance_health_backup_20261226` `b` ON `b`.`entry` = `ct`.`entry`
SET `ct`.`HealthModifier` = `b`.`HealthModifier` * `b`.`factor`
WHERE `ct`.`HealthModifier` BETWEEN `b`.`HealthModifier` * 0.9995 AND `b`.`HealthModifier` * 1.0005;
