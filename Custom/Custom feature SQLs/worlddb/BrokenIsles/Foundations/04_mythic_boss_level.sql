-- ===========================================================================
-- Levels 231-255, step 4 -- boss levels above 255 in dc_dungeon_mythic_profile.
--
-- A Mythic+ boss is 2 levels above a player at the top of its dungeon (232 at
-- 230). For a level 255 dungeon that is 257, which a TINYINT cannot hold: the
-- two boss columns become SMALLINT. No value changes.
--
-- Levels above 255 need the worldserver build that reads these columns as 16
-- bits (dc_mythicplus_difficulty_scaling.cpp). That build reads the old layout
-- as well; an older build reads 256 and above as 0 = "keep original level".
-- So: build first, then this file, then the first level above 255.
--
-- Guarded: re-runnable. Revert: 04_mythic_boss_level_revert.sql.
-- ===========================================================================
SELECT IF(EXISTS (SELECT 1 FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_dungeon_mythic_profile' AND `COLUMN_NAME` IN ('heroic_level_boss', 'mythic_level_boss') AND `DATA_TYPE` = 'tinyint'), 'ALTER TABLE `dc_dungeon_mythic_profile` MODIFY COLUMN `heroic_level_boss` SMALLINT UNSIGNED NOT NULL DEFAULT ''0'' COMMENT ''Heroic boss level (0 = keep original)'', MODIFY COLUMN `mythic_level_boss` SMALLINT UNSIGNED NOT NULL DEFAULT ''0'' COMMENT ''Mythic boss level (0 = keep original)''', 'DO 0') INTO @dc_mythic_boss_stmt;
PREPARE `dc_mythic_boss_alter` FROM @dc_mythic_boss_stmt;
EXECUTE `dc_mythic_boss_alter`;
DEALLOCATE PREPARE `dc_mythic_boss_alter`;
