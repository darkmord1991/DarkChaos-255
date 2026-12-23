-- acore_characters: what is in the ground of the Tillers' farm, one row for each plot that is not untilled. Run it before the new
-- worldserver starts; without the table the farm stays closed.
CREATE TABLE IF NOT EXISTS `dc_tillers_farm` (
  `guid` INT UNSIGNED NOT NULL COMMENT 'characters.guid',
  `plot` TINYINT UNSIGNED NOT NULL COMMENT '0 to 15',
  `seed` INT UNSIGNED NOT NULL DEFAULT '0' COMMENT 'item id of the seed in the ground, 0 = tilled and empty',
  `need` TINYINT UNSIGNED NOT NULL DEFAULT '0' COMMENT '0 none, 1 water, 2 pest spray, 3 weeding',
  `since` INT UNSIGNED NOT NULL DEFAULT '0' COMMENT 'unix time from which the crop grows',
  PRIMARY KEY (`guid`, `plot`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='DarkChaos: the farm of the Tillers at Sunsong Ranch, per character';
