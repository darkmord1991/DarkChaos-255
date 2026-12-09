-- DarkChaos professions phase 3.5: first-craft XP (acore_chars).
--
-- The first craft of each recipe of the 80-160 tier gives XP once per character (dc_professions.cpp,
-- DC.Professions.FirstCraftXP.*). A row is written only when the craft paid XP, so a craft at the level cap
-- still pays after a prestige reset. The rows of a deleted character are removed with it.
-- Without this table the worldserver logs one error at startup and gives no first-craft XP.

CREATE TABLE IF NOT EXISTS `dc_character_first_craft` (
  `guid` INT UNSIGNED NOT NULL COMMENT 'characters.guid',
  `spell` INT UNSIGNED NOT NULL COMMENT 'the recipe spell',
  `crafted_at` TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`guid`, `spell`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='DC professions: first craft of each recipe';
