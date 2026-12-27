-- DarkChaos: takes the columns of 03_combat_meter_pet_traits.sql out of dc_bench_fight again
--
-- Run this while the worldserver is stopped, or type .reload config right after it: until then the meter still writes to
-- the columns and its fights are not saved. Re-running changes nothing. Apply to acore_chars.

SET @has_col := (SELECT 1 FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_bench_fight' AND `COLUMN_NAME` = 'pet_quirk2' LIMIT 1);
SET @stmt := IF(@has_col = 1, 'ALTER TABLE `dc_bench_fight` DROP COLUMN `pet_nature`, DROP COLUMN `pet_quirk1`, DROP COLUMN `pet_quirk2`, ALGORITHM=INSTANT', 'DO 0');
PREPARE `stmt` FROM @stmt;
EXECUTE `stmt`;
DEALLOCATE PREPARE `stmt`;
