-- DarkChaos: what a character's pet did in a fight, for the combat meter's dc_bench_fight table
--
--   pet_entry, pet_level        the pet that was out in the fight (0: none)
--   pet_state_start, pet_state_end
--                               0 owns no pet, 1 out, 2 dead, 3 owned but not out, 4 put away by a mount, vehicle or
--                               teleport, 5 out but passive or told to stay, 6 out but found no way to its target.
--                               When the character dies, the end state is the one at the killing blow, because a dead
--                               character's pet is removed before the fight ends
--   pet_deaths                  how often a pet died in the fight
--   pet_first_hit_ms            when the pet first dealt damage, from the start of the fight, at least 1 (0: never)
--   pet_damage_taken            with damage_taken: the pet's share of what the pair took, so how well it holds aggro
--   pet_healing_taken           effective healing the pet received, from anyone
--   pet_max_health, pet_attack_power
--                               when the pet was first seen in the fight
-- The worldserver checks for these columns at startup and on .reload config and writes them only when they exist, so
-- this file can be applied before or after the new build. ALGORITHM=INSTANT does not rewrite the rows, so it can be
-- applied while the server runs.
--
-- MySQL has no ADD COLUMN IF NOT EXISTS, hence the guard: re-running changes nothing. Apply to acore_chars.

SET @has_col := (SELECT 1 FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_bench_fight' AND `COLUMN_NAME` = 'pet_attack_power' LIMIT 1);
SET @stmt := IF(@has_col IS NULL, 'ALTER TABLE `dc_bench_fight` ADD COLUMN `pet_entry` INT UNSIGNED NOT NULL DEFAULT 0, ADD COLUMN `pet_level` TINYINT UNSIGNED NOT NULL DEFAULT 0, ADD COLUMN `pet_state_start` TINYINT UNSIGNED NOT NULL DEFAULT 0, ADD COLUMN `pet_state_end` TINYINT UNSIGNED NOT NULL DEFAULT 0, ADD COLUMN `pet_deaths` TINYINT UNSIGNED NOT NULL DEFAULT 0, ADD COLUMN `pet_first_hit_ms` INT UNSIGNED NOT NULL DEFAULT 0, ADD COLUMN `pet_damage_taken` INT UNSIGNED NOT NULL DEFAULT 0, ADD COLUMN `pet_healing_taken` INT UNSIGNED NOT NULL DEFAULT 0, ADD COLUMN `pet_max_health` INT UNSIGNED NOT NULL DEFAULT 0, ADD COLUMN `pet_attack_power` INT UNSIGNED NOT NULL DEFAULT 0, ALGORITHM=INSTANT', 'DO 0');
PREPARE `stmt` FROM @stmt;
EXECUTE `stmt`;
DEALLOCATE PREPARE `stmt`;
