-- DarkChaos: takes the columns of 25_pet_talent_sets.sql out of dc_pet_identity again
--
-- Only when an older server program runs again, with the server stopped: the build that knows the columns does not start
-- without them. The set of talents a pet does not have at the moment is lost. Re-running changes nothing. Apply to
-- acore_chars.

SET @has_col := (SELECT 1 FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_pet_identity' AND `COLUMN_NAME` = 'talent_set' LIMIT 1);
SET @stmt := IF(@has_col = 1, 'ALTER TABLE `dc_pet_identity` DROP COLUMN `talent_set`, DROP COLUMN `other_talents`, ALGORITHM=INSTANT', 'DO 0');
PREPARE `stmt` FROM @stmt;
EXECUTE `stmt`;
DEALLOCATE PREPARE `stmt`;
