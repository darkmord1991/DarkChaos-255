-- DarkChaos: the bond level of the pet in a fight, for the combat meter's dc_bench_fight table
--
--   pet_bond                    0-10, also for the pets of bots, whose level follows the level of the bot
--
-- The worldserver checks for this column at startup and on .reload config and writes it only when it exists, so this
-- file can be applied before or after the new build, and while the server runs (ALGORITHM=INSTANT). It needs
-- 01_combat_meter_pet_columns.sql.
--
-- MySQL has no ADD COLUMN IF NOT EXISTS, hence the guard: re-running changes nothing. Apply to acore_chars.

SET @has_col := (SELECT 1 FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_bench_fight' AND `COLUMN_NAME` = 'pet_bond' LIMIT 1);
SET @stmt := IF(@has_col IS NULL, 'ALTER TABLE `dc_bench_fight` ADD COLUMN `pet_bond` TINYINT UNSIGNED NOT NULL DEFAULT 0, ALGORITHM=INSTANT', 'DO 0');
PREPARE `stmt` FROM @stmt;
EXECUTE `stmt`;
DEALLOCATE PREPARE `stmt`;
