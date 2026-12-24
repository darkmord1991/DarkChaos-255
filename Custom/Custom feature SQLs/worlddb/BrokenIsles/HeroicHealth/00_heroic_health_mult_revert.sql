-- Takes back 00_heroic_health_mult.sql.
SET @s = (SELECT IF(COUNT(*) = 1, 'ALTER TABLE `dc_dungeon_mythic_profile` DROP COLUMN `heroic_health_mult`', 'DO 0')
  FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_dungeon_mythic_profile' AND `COLUMN_NAME` = 'heroic_health_mult');
PREPARE st FROM @s;
EXECUTE st;
DEALLOCATE PREPARE st;
