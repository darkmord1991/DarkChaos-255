-- DarkChaos professions phase 4.6: the weekly profession boards (acore_chars).
--
-- Per character and week (the DarkChaos weekly reset, as Great Vault and Mythic+ use it): the crafts of recipes of
-- the 80-160 tier, and the gathers of nodes and corpses from skill 425 up that were not grey for the gatherer
-- (dc_professions.cpp, DC.Professions.Weekly.*). The leaderboard category "Professions" ranks the current week; after
-- the weekly reset the best of each board get Artisan's Tokens by mail (dc_weekly_reset_state row 'dc_professions'
-- remembers the week paid). Weeks older than eight are deleted then, and a deleted character's rows with it.
-- `orders` waits for the crafting orders board (phase 7).
-- Without this table the worldserver logs one error at startup and keeps no weekly boards.

CREATE TABLE IF NOT EXISTS `dc_character_profession_week` (
  `guid` INT UNSIGNED NOT NULL COMMENT 'characters.guid',
  `week_start` INT UNSIGNED NOT NULL COMMENT 'Unix time of the weekly reset that began the week',
  `crafts` INT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'crafts of recipes of the 80-160 tier',
  `gathers` INT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'nodes and corpses from skill 425 up, not grey',
  `orders` INT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'crafting orders filled (phase 7)',
  PRIMARY KEY (`guid`, `week_start`),
  KEY `idx_week_crafts` (`week_start`, `crafts`),
  KEY `idx_week_gathers` (`week_start`, `gathers`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='DC professions: weekly crafts and gathers';
