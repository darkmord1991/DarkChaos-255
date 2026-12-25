-- Creatures of level 176-255 in the open world get more health, so that a fight lasts as long as at level 61-190 again.
-- Why: above 160 creature health grows in a straight line, weapon and spell damage grows much faster. A normal creature lives 8 seconds of
-- the middle damage up to level 175, 7 at 190, 6 at 210 and 5 from 220 on (900,000 bot fights, 12-24 19:20 to 12-25 10:33).
-- Factor: 1.10 at 180, 1.23 at 200, 1.57 at 220, 1.70 at 225-230, 1.52 at 235, 1.60-1.62 at 240-255. Damage, experience and loot stay.
-- Only maps 753, 870, 1064, 1220, and the creatures their creatures call. NOT touched: world bosses, training dummies, everything that also stands in a dungeon or raid,
-- and nine creatures that already kill 12 to 28 percent of the solo bots that fight them.
-- Entries 8470001-8499999 (Pandaria world quests) already hold the higher health in their own file 68_world_quests.sql and are left out.
-- For the database acore_world. Can be run again (the old values are kept in dc_balance_health_backup_20261225). Effect at the next restart. Undo: 2026_12_25_creature_health_undo.sql

CREATE TABLE IF NOT EXISTS `dc_balance_health_backup_20261225` (
  `entry` INT UNSIGNED NOT NULL,
  `HealthModifier` FLOAT NOT NULL,
  `factor` FLOAT NOT NULL,
  PRIMARY KEY (`entry`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

DELETE FROM `dc_balance_health_backup_20261225` WHERE `entry` NOT IN (SELECT `entry` FROM `creature_template`);
INSERT IGNORE INTO `dc_balance_health_backup_20261225` (`entry`, `HealthModifier`, `factor`)
SELECT `ct`.`entry`, `ct`.`HealthModifier`,
       CASE
           WHEN (`ct`.`minlevel` + `ct`.`maxlevel`) / 2 <= 180 THEN 1.00 + ((`ct`.`minlevel` + `ct`.`maxlevel`) / 2 - 175) * 0.0200
           WHEN (`ct`.`minlevel` + `ct`.`maxlevel`) / 2 <= 190 THEN 1.10 + ((`ct`.`minlevel` + `ct`.`maxlevel`) / 2 - 180) * 0.0050
           WHEN (`ct`.`minlevel` + `ct`.`maxlevel`) / 2 <= 200 THEN 1.15 + ((`ct`.`minlevel` + `ct`.`maxlevel`) / 2 - 190) * 0.0080
           WHEN (`ct`.`minlevel` + `ct`.`maxlevel`) / 2 <= 205 THEN 1.23 + ((`ct`.`minlevel` + `ct`.`maxlevel`) / 2 - 200) * 0.0080
           WHEN (`ct`.`minlevel` + `ct`.`maxlevel`) / 2 <= 210 THEN 1.27 + ((`ct`.`minlevel` + `ct`.`maxlevel`) / 2 - 205) * 0.0200
           WHEN (`ct`.`minlevel` + `ct`.`maxlevel`) / 2 <= 215 THEN 1.37 + ((`ct`.`minlevel` + `ct`.`maxlevel`) / 2 - 210) * 0.0220
           WHEN (`ct`.`minlevel` + `ct`.`maxlevel`) / 2 <= 220 THEN 1.48 + ((`ct`.`minlevel` + `ct`.`maxlevel`) / 2 - 215) * 0.0180
           WHEN (`ct`.`minlevel` + `ct`.`maxlevel`) / 2 <= 225 THEN 1.57 + ((`ct`.`minlevel` + `ct`.`maxlevel`) / 2 - 220) * 0.0260
           WHEN (`ct`.`minlevel` + `ct`.`maxlevel`) / 2 <= 230 THEN 1.70 + ((`ct`.`minlevel` + `ct`.`maxlevel`) / 2 - 225) * 0.0000
           WHEN (`ct`.`minlevel` + `ct`.`maxlevel`) / 2 <= 235 THEN 1.70 + ((`ct`.`minlevel` + `ct`.`maxlevel`) / 2 - 230) * -0.0360
           WHEN (`ct`.`minlevel` + `ct`.`maxlevel`) / 2 <= 240 THEN 1.52 + ((`ct`.`minlevel` + `ct`.`maxlevel`) / 2 - 235) * 0.0160
           WHEN (`ct`.`minlevel` + `ct`.`maxlevel`) / 2 <= 255 THEN 1.60 + ((`ct`.`minlevel` + `ct`.`maxlevel`) / 2 - 240) * 0.0013
           ELSE 1.62 END
FROM (
    SELECT `c`.`id` AS `entry` FROM `creature` `c` WHERE `c`.`map` IN (753, 870, 1064, 1220)
    UNION
    SELECT `s`.`action_param1` FROM `smart_scripts` `s`
    JOIN (SELECT DISTINCT `c2`.`id` FROM `creature` `c2` WHERE `c2`.`map` IN (753, 870, 1064, 1220)) `o` ON `o`.`id` = `s`.`entryorguid`
    WHERE `s`.`source_type` = 0 AND `s`.`action_type` = 12
  ) `w`
JOIN `creature_template` `ct` ON `ct`.`entry` = `w`.`entry`
LEFT JOIN (SELECT DISTINCT `ci`.`id` FROM `creature` `ci` JOIN `instance_template` `it` ON `it`.`map` = `ci`.`map`) `i` ON `i`.`id` = `ct`.`entry`
WHERE `i`.`id` IS NULL AND `ct`.`minlevel` >= 176 AND `ct`.`maxlevel` <= 255 AND `ct`.`rank` <> 3 AND `ct`.`type` NOT IN (8, 11, 12, 13, 14)
  AND `ct`.`HealthModifier` > 0 AND `ct`.`HealthModifier` < 50 AND `ct`.`name` NOT LIKE '%Training Dummy%'
  AND `ct`.`entry` NOT IN (60601, 60602, 63976, 65641, 65905, 66000, 91157, 106356, 4305843)
  AND `ct`.`entry` NOT BETWEEN 8470001 AND 8499999;

-- A row that no longer holds its old value (already raised, or changed by a later file) is left alone.
UPDATE `creature_template` `ct` JOIN `dc_balance_health_backup_20261225` `b` ON `b`.`entry` = `ct`.`entry`
SET `ct`.`HealthModifier` = `b`.`HealthModifier` * `b`.`factor`
WHERE `ct`.`HealthModifier` BETWEEN `b`.`HealthModifier` * 0.9995 AND `b`.`HealthModifier` * 1.0005;
