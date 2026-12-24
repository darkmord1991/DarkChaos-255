-- Broken Isles five-mans: an own health factor for Heroic (map rows of level 230-255 played at 255). Optional; the reader is in
-- dc_mythicplus_difficulty_scaling.cpp (files/, heroic_health_mult.patch). 1 = the usual step of 1.15. A second run changes nothing.
SET @s = (SELECT IF(COUNT(*) = 0, 'ALTER TABLE `dc_dungeon_mythic_profile` ADD COLUMN `heroic_health_mult` FLOAT NOT NULL DEFAULT 1 AFTER `base_health_mult`', 'DO 0')
  FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_dungeon_mythic_profile' AND `COLUMN_NAME` = 'heroic_health_mult');
PREPARE st FROM @s;
EXECUTE st;
DEALLOCATE PREPARE st;
