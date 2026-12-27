-- DarkChaos: temperament and quirks of the pet in a fight, for the combat meter's dc_bench_fight table
--
--   pet_nature                  number in acore_world.dc_pet_natures, 0: none or not known
--   pet_quirk1, pet_quirk2      numbers in acore_world.dc_pet_quirks, 0: none
-- What the pet really had when the fight first saw it, also for the pets of bots, which have no row in dc_pet_identity.
--
-- The worldserver checks for these columns at startup and on .reload config and writes them only when they exist, so
-- this file can be applied before or after the new build, and while the server runs (ALGORITHM=INSTANT). It needs
-- 01_combat_meter_pet_columns.sql.
--
-- MySQL has no ADD COLUMN IF NOT EXISTS, hence the guard: re-running changes nothing. Apply to acore_chars.

SET @has_col := (SELECT 1 FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_bench_fight' AND `COLUMN_NAME` = 'pet_quirk2' LIMIT 1);
SET @stmt := IF(@has_col IS NULL, 'ALTER TABLE `dc_bench_fight` ADD COLUMN `pet_nature` TINYINT UNSIGNED NOT NULL DEFAULT 0, ADD COLUMN `pet_quirk1` TINYINT UNSIGNED NOT NULL DEFAULT 0, ADD COLUMN `pet_quirk2` TINYINT UNSIGNED NOT NULL DEFAULT 0, ALGORITHM=INSTANT', 'DO 0');
PREPARE `stmt` FROM @stmt;
EXECUTE `stmt`;
DEALLOCATE PREPARE `stmt`;
