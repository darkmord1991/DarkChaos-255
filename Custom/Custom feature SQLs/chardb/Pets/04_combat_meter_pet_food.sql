-- DarkChaos: what the pet had eaten in a fight, for the combat meter's dc_bench_fight table
--
--   pet_food                    0: not fed or no hunter pet, 1-6: item_template.FoodType, 11-16: the same as favourite food
-- What the pet really had when the fight first saw it, also for the pets of bots.
--
-- The worldserver checks for this column at startup and on .reload config and writes it only when it exists, so this
-- file can be applied before or after the new build, and while the server runs (ALGORITHM=INSTANT). It needs
-- 01_combat_meter_pet_columns.sql.
--
-- MySQL has no ADD COLUMN IF NOT EXISTS, hence the guard: re-running changes nothing. Apply to acore_chars.

SET @has_col := (SELECT 1 FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_bench_fight' AND `COLUMN_NAME` = 'pet_food' LIMIT 1);
SET @stmt := IF(@has_col IS NULL, 'ALTER TABLE `dc_bench_fight` ADD COLUMN `pet_food` TINYINT UNSIGNED NOT NULL DEFAULT 0, ALGORITHM=INSTANT', 'DO 0');
PREPARE `stmt` FROM @stmt;
EXECUTE `stmt`;
DEALLOCATE PREPARE `stmt`;
