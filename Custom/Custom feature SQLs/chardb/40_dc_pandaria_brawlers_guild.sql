-- acore_characters: how far each character has come in the Brawler's Guild (map 1043). Run it before the new worldserver starts:
-- the server looks for the table once, at its start; without it the doorman takes no names.
CREATE TABLE IF NOT EXISTS `dc_pandaria_brawlers_guild` (
  `guid` INT UNSIGNED NOT NULL COMMENT 'characters.guid',
  `progress` TINYINT UNSIGNED NOT NULL DEFAULT '0' COMMENT 'opponents beaten in the fixed order, 0 to 28; four make a rank',
  `wins` INT UNSIGNED NOT NULL DEFAULT '0' COMMENT 'fights won, repeated ones included',
  `losses` INT UNSIGNED NOT NULL DEFAULT '0' COMMENT 'fights lost',
  PRIMARY KEY (`guid`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='DarkChaos: ranks in the Brawler''s Guild, per character';
