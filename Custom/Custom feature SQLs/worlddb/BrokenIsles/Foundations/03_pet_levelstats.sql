-- Broken Isles: hunter pet damage above level 230 follows the new balance reference (01)
--
-- The same statement as Pandaria/08_pet_levelstats.sql, for the levels that 01_balance_reference.sql moves: the pet's level-80
-- damage (60-100) times dc_balance_reference.weapon_growth, so that it grows like its owner's weapon. Levels 1-230 are not touched.
--
-- Damage per hit: before, 6513-10855 at every level 231-255; after, 6695-11158 at 231, 8580-14300 at 240, 11302-18837 at 250 and
-- 12972-21620 at 255.
--
-- Apply after 01_balance_reference.sql, to acore_world, then restart the worldserver (pet_levelstats is read at startup).
-- Re-running gives the same result. Undo: 03_pet_levelstats_revert.sql.

UPDATE `pet_levelstats` AS `p` JOIN `dc_balance_reference` AS `r` ON `r`.`level` = `p`.`level` SET `p`.`min_dmg` = 60 * `r`.`weapon_growth`, `p`.`max_dmg` = 100 * `r`.`weapon_growth` WHERE `p`.`creature_entry` = 1 AND `p`.`level` > 230;
