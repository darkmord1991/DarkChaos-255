-- DarkChaos: takes the pet columns of 01_combat_meter_pet_columns.sql out of dc_bench_fight again
--
-- The recorded pet numbers are lost, the fights themselves stay. The worldserver looks for the columns only at startup
-- and on .reload config. Run this while it is stopped, or type .reload config right after it: until then the meter
-- still writes to the columns and its fights are not saved.
--
-- MySQL has no DROP COLUMN IF EXISTS, hence the guard: re-running changes nothing. Apply to acore_chars.

SET @has_col := (SELECT 1 FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_bench_fight' AND `COLUMN_NAME` = 'pet_attack_power' LIMIT 1);
SET @stmt := IF(@has_col = 1, 'ALTER TABLE `dc_bench_fight` DROP COLUMN `pet_entry`, DROP COLUMN `pet_level`, DROP COLUMN `pet_state_start`, DROP COLUMN `pet_state_end`, DROP COLUMN `pet_deaths`, DROP COLUMN `pet_first_hit_ms`, DROP COLUMN `pet_damage_taken`, DROP COLUMN `pet_healing_taken`, DROP COLUMN `pet_max_health`, DROP COLUMN `pet_attack_power`, ALGORITHM=INSTANT', 'DO 0');
PREPARE `stmt` FROM @stmt;
EXECUTE `stmt`;
DEALLOCATE PREPARE `stmt`;
