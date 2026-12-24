-- ===========================================================================
-- Revert of 04_mythic_boss_level.sql: the two boss columns are TINYINT again.
--
-- Boss levels above 255 are cut to 255 first; nothing else changes. Run it
-- before an older worldserver build starts. Guarded: re-runnable.
-- ===========================================================================
UPDATE `dc_dungeon_mythic_profile` SET `heroic_level_boss` = 255 WHERE `heroic_level_boss` > 255;
UPDATE `dc_dungeon_mythic_profile` SET `mythic_level_boss` = 255 WHERE `mythic_level_boss` > 255;
SELECT IF(EXISTS (SELECT 1 FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_dungeon_mythic_profile' AND `COLUMN_NAME` IN ('heroic_level_boss', 'mythic_level_boss') AND `DATA_TYPE` = 'smallint'), 'ALTER TABLE `dc_dungeon_mythic_profile` MODIFY COLUMN `heroic_level_boss` TINYINT UNSIGNED NOT NULL DEFAULT ''0'' COMMENT ''Heroic boss level (0 = keep original)'', MODIFY COLUMN `mythic_level_boss` TINYINT UNSIGNED NOT NULL DEFAULT ''0'' COMMENT ''Mythic boss level (0 = keep original)''', 'DO 0') INTO @dc_mythic_boss_stmt;
PREPARE `dc_mythic_boss_alter` FROM @dc_mythic_boss_stmt;
EXECUTE `dc_mythic_boss_alter`;
DEALLOCATE PREPARE `dc_mythic_boss_alter`;
