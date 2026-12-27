-- DarkChaos: takes the column of 04_combat_meter_pet_food.sql out of dc_bench_fight again
--
-- Run this while the worldserver is stopped, or type .reload config right after it: until then the meter still writes to
-- the column and its fights are not saved. Re-running changes nothing. Apply to acore_chars.

SET @has_col := (SELECT 1 FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_bench_fight' AND `COLUMN_NAME` = 'pet_food' LIMIT 1);
SET @stmt := IF(@has_col = 1, 'ALTER TABLE `dc_bench_fight` DROP COLUMN `pet_food`, ALGORITHM=INSTANT', 'DO 0');
PREPARE `stmt` FROM @stmt;
EXECUTE `stmt`;
DEALLOCATE PREPARE `stmt`;
