-- DarkChaos: what class pets have of their own, and the log of every move of a stabled pet
--
-- dc_pet_identity: one row for each pet of a player (hunter pets, demons, ghouls, water elementals), none for bots.
--   id is character_pet.id. The row belongs to the pet only while owner and entry match too, because pet numbers can be
--   used again. Stage 1 (the stable) writes flags and origin. The other columns stay 0 = "not rolled yet" until the
--   stage that uses them, so no later stage has to change a table that holds player data.
--     flags    1 favourite
--     origin   0 owned before this system, 1 tamed, 2 given (Beastmaster, command), 3 summoned
--
-- dc_pet_log: every pet that was tamed, given, stored, taken out, called, released, repaired or restored. A released pet
--   keeps its name, look and identity here, so a game master can give it back (.dcpet restore <id>). The worldserver
--   removes rows older than DC.Pets.Log.KeepDays.
--     event    1 tamed, 2 given, 3 stored, 4 taken out, 5 called, 6 released, 7 repaired at login, 8 restored
--     from_slot, to_slot   0 current pet, 1-50 stable, 100 dismissed, 255 none
--
-- MUST run before the new build starts: it prepares statements for both tables and does not start without them.
-- Running it again changes nothing. Apply to acore_chars.

CREATE TABLE IF NOT EXISTS `dc_pet_identity` (
  `id` INT UNSIGNED NOT NULL COMMENT 'character_pet.id',
  `owner` INT UNSIGNED NOT NULL COMMENT 'characters.guid',
  `entry` INT UNSIGNED NOT NULL COMMENT 'creature_template.entry',
  `nature` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `quirk1` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `quirk2` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `size_pct` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `favourite_food` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `variant` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `flags` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `bond` INT UNSIGNED NOT NULL DEFAULT 0,
  `bond_level` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `kills` INT UNSIGNED NOT NULL DEFAULT 0,
  `boss_kills` INT UNSIGNED NOT NULL DEFAULT 0,
  `deaths` INT UNSIGNED NOT NULL DEFAULT 0,
  `feedings` INT UNSIGNED NOT NULL DEFAULT 0,
  `seconds_together` INT UNSIGNED NOT NULL DEFAULT 0,
  `origin` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `created_at` INT UNSIGNED NOT NULL DEFAULT 0,
  PRIMARY KEY (`id`),
  KEY `idx_owner` (`owner`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='DarkChaos: identity of class pets';

CREATE TABLE IF NOT EXISTS `dc_pet_log` (
  `id` INT UNSIGNED NOT NULL AUTO_INCREMENT,
  `time` INT UNSIGNED NOT NULL,
  `owner` INT UNSIGNED NOT NULL,
  `pet_id` INT UNSIGNED NOT NULL COMMENT 'character_pet.id',
  `entry` INT UNSIGNED NOT NULL,
  `event` TINYINT UNSIGNED NOT NULL,
  `from_slot` TINYINT UNSIGNED NOT NULL,
  `to_slot` TINYINT UNSIGNED NOT NULL,
  `level` TINYINT UNSIGNED NOT NULL DEFAULT 1,
  `name` VARCHAR(21) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '',
  `display_id` INT UNSIGNED NOT NULL DEFAULT 0,
  `nature` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `quirk1` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `quirk2` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `size_pct` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `favourite_food` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `variant` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `bond` INT UNSIGNED NOT NULL DEFAULT 0,
  `bond_level` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `origin` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `restored` TINYINT UNSIGNED NOT NULL DEFAULT 0 COMMENT '1: this released pet was given back',
  PRIMARY KEY (`id`),
  KEY `idx_owner_time` (`owner`, `time`),
  KEY `idx_pet` (`pet_id`),
  KEY `idx_time` (`time`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='DarkChaos: moves of class pets';
