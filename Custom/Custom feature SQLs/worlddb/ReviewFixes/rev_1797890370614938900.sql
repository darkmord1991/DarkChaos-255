-- DC: widen dungeon_access_template.id and dungeon_access_requirements.dungeon_access_id from TINYINT UNSIGNED to
-- SMALLINT UNSIGNED. 252 of the 255 ids were in use on 2026-12-21; the next dungeons (Shado-Pan Monastery, Siege
-- of Niuzao Temple, ...) need more. ObjectMgr::LoadAccessRequirements reads the id as uint16 since the same change;
-- the old binary still reads every id up to 255, so the order of this file and the new binary does not matter, but
-- no id above 255 may be written before the new binary runs. A second run changes nothing.
ALTER TABLE `dungeon_access_template` MODIFY COLUMN `id` SMALLINT UNSIGNED NOT NULL AUTO_INCREMENT COMMENT 'The dungeon template ID';
ALTER TABLE `dungeon_access_requirements` MODIFY COLUMN `dungeon_access_id` SMALLINT UNSIGNED NOT NULL COMMENT 'ID from dungeon_access_template';
