-- All stages of the class pets in one file, for the CHARACTER database. The same as 02 to 05 of this folder.
-- Run it in the planned stop, before the new worldserver starts: without dc_pet_identity and dc_pet_log it does not start.
-- Can be run again: nothing that is there already is changed. The last result is a list; both lines must say OK.
-- The way back: nothing to undo here, an older program does not use the tables. See worlddb/Pets/10_all_pet_stages_undo.sql.

USE `acore_chars`;

-- ============================================================
-- Part 1 of 4: what a pet has of its own, and the log (02_pet_identity_and_log.sql)
-- ============================================================

CREATE TABLE IF NOT EXISTS `dc_pet_identity` (
  `id` INT UNSIGNED NOT NULL COMMENT 'character_pet.id',
  `owner` INT UNSIGNED NOT NULL COMMENT 'characters.guid',
  `entry` INT UNSIGNED NOT NULL COMMENT 'creature_template.entry',
  `nature` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `quirk1` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `quirk2` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `size_pct` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `favourite_food` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `variant` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `flags` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `bond` INT UNSIGNED NOT NULL DEFAULT 0,
  `bond_level` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `kills` INT UNSIGNED NOT NULL DEFAULT 0,
  `boss_kills` INT UNSIGNED NOT NULL DEFAULT 0,
  `deaths` INT UNSIGNED NOT NULL DEFAULT 0,
  `feedings` INT UNSIGNED NOT NULL DEFAULT 0,
  `seconds_together` INT UNSIGNED NOT NULL DEFAULT 0,
  `origin` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `created_at` INT UNSIGNED NOT NULL DEFAULT 0,
  PRIMARY KEY (`id`),
  KEY `idx_owner` (`owner`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='DarkChaos: identity of class pets';

CREATE TABLE IF NOT EXISTS `dc_pet_log` (
  `id` INT UNSIGNED NOT NULL AUTO_INCREMENT,
  `time` INT UNSIGNED NOT NULL,
  `owner` INT UNSIGNED NOT NULL,
  `pet_id` INT UNSIGNED NOT NULL COMMENT 'character_pet.id',
  `entry` INT UNSIGNED NOT NULL,
  `event` TINYINT UNSIGNED NOT NULL,
  `from_slot` TINYINT UNSIGNED NOT NULL,
  `to_slot` TINYINT UNSIGNED NOT NULL,
  `level` TINYINT UNSIGNED NOT NULL DEFAULT 1,
  `name` VARCHAR(21) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '',
  `display_id` INT UNSIGNED NOT NULL DEFAULT 0,
  `nature` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `quirk1` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `quirk2` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `size_pct` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `favourite_food` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `variant` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `bond` INT UNSIGNED NOT NULL DEFAULT 0,
  `bond_level` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `origin` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `restored` TINYINT UNSIGNED NOT NULL DEFAULT 0 COMMENT '1: this released pet was given back',
  PRIMARY KEY (`id`),
  KEY `idx_owner_time` (`owner`, `time`),
  KEY `idx_pet` (`pet_id`),
  KEY `idx_time` (`time`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='DarkChaos: moves of class pets';

-- ============================================================
-- Part 2 of 4: combat meter: temperament and quirks (03_combat_meter_pet_traits.sql)
-- ============================================================

SET @has_col := (SELECT 1 FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_bench_fight' AND `COLUMN_NAME` = 'pet_quirk2' LIMIT 1);
SET @stmt := IF(@has_col IS NULL, 'ALTER TABLE `dc_bench_fight` ADD COLUMN `pet_nature` TINYINT UNSIGNED NOT NULL DEFAULT 0, ADD COLUMN `pet_quirk1` TINYINT UNSIGNED NOT NULL DEFAULT 0, ADD COLUMN `pet_quirk2` TINYINT UNSIGNED NOT NULL DEFAULT 0, ALGORITHM=INSTANT', 'DO 0');
PREPARE `stmt` FROM @stmt;
EXECUTE `stmt`;
DEALLOCATE PREPARE `stmt`;

-- ============================================================
-- Part 3 of 4: combat meter: food (04_combat_meter_pet_food.sql)
-- ============================================================

SET @has_col := (SELECT 1 FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_bench_fight' AND `COLUMN_NAME` = 'pet_food' LIMIT 1);
SET @stmt := IF(@has_col IS NULL, 'ALTER TABLE `dc_bench_fight` ADD COLUMN `pet_food` TINYINT UNSIGNED NOT NULL DEFAULT 0, ALGORITHM=INSTANT', 'DO 0');
PREPARE `stmt` FROM @stmt;
EXECUTE `stmt`;
DEALLOCATE PREPARE `stmt`;

-- ============================================================
-- Part 4 of 4: combat meter: bond (05_combat_meter_pet_bond.sql)
-- ============================================================

SET @has_col := (SELECT 1 FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_bench_fight' AND `COLUMN_NAME` = 'pet_bond' LIMIT 1);
SET @stmt := IF(@has_col IS NULL, 'ALTER TABLE `dc_bench_fight` ADD COLUMN `pet_bond` TINYINT UNSIGNED NOT NULL DEFAULT 0, ALGORITHM=INSTANT', 'DO 0');
PREPARE `stmt` FROM @stmt;
EXECUTE `stmt`;
DEALLOCATE PREPARE `stmt`;

-- The last result: every line must say OK
SELECT `part`, `found`, `expected`, IF(`found` = `expected`, 'OK', 'MISSING') AS `result` FROM (
  SELECT 'tables' AS `part`, (SELECT COUNT(*) FROM `information_schema`.`tables` WHERE `table_schema` = DATABASE() AND `table_name` IN ('dc_pet_identity', 'dc_pet_log')) AS `found`, 2 AS `expected`
  UNION ALL SELECT 'combat meter' AS `part`, (SELECT COUNT(*) FROM `information_schema`.`columns` WHERE `table_schema` = DATABASE() AND `table_name` = 'dc_bench_fight' AND `column_name` IN ('pet_nature', 'pet_quirk1', 'pet_quirk2', 'pet_food', 'pet_bond')) AS `found`, 5 AS `expected`
) AS `checked`;
