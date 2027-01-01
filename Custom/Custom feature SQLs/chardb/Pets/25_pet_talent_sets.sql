-- DarkChaos: a hunter's pet remembers its talents for Beast Mastery and for the time without it (2026-12-31)
--
--   dc_pet_identity.talent_set      which set the pet has now: 0 not asked yet, 1 usual, 2 Beast Mastery
--   dc_pet_identity.other_talents   the other one: spells of the talents, a minus before an ability that is not on autocast
--
-- MUST run before the new build starts: it reads both columns and does not start without them. The build before it does
-- not know them and works as before, so this can run while the server is up. No pet changes by it.
--
-- MySQL has no ADD COLUMN IF NOT EXISTS, hence the guard: re-running changes nothing. Apply to acore_chars.

SET @has_col := (SELECT 1 FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_pet_identity' AND `COLUMN_NAME` = 'talent_set' LIMIT 1);
SET @stmt := IF(@has_col IS NULL, 'ALTER TABLE `dc_pet_identity` ADD COLUMN `talent_set` TINYINT UNSIGNED NOT NULL DEFAULT 0, ADD COLUMN `other_talents` VARCHAR(255) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '''', ALGORITHM=INSTANT', 'DO 0');
PREPARE `stmt` FROM @stmt;
EXECUTE `stmt`;
DEALLOCATE PREPARE `stmt`;
