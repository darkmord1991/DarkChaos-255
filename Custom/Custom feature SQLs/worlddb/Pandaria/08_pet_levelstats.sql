-- DarkChaos Pandaria: hunter pet damage above level 190 follows the new balance reference (06)
--
-- 255balance/rev_1794733143831284200.sql gives the hunter pet (pet_levelstats creature_entry 1) damage columns above
-- level 80: its level-80 values (60-100) times dc_balance_reference.weapon_growth, so the pet's base damage grows like
-- its owner's weapon. 06_balance_reference.sql moves weapon_growth at levels 191-255 only (Pandaria's gear, item level
-- 610 at 190 to 730 at 230 and flat above; the band ladder's one-hand weapons go from 4,793 to 14,662 damage per
-- second over the same span), so this file runs that statement again for those levels. Levels 1-190 are not touched.
-- The other two parts of that file (pet armour by level, Water Elemental intellect) do not read the reference.
--
-- Damage per hit: before, 2163-3605 at every level 191-255; after, 2223-3705 at 191, 2849-4749 at 200, 3753-6255
-- at 210, 4944-8240 at 220 and 6513-10855 at 230-255.
--
-- Apply after 06_balance_reference.sql, to acore_world, then restart the worldserver (pet_levelstats is read at
-- startup). Re-running gives the same result. 08_pet_levelstats_revert.sql writes back 2163-3605.

UPDATE `pet_levelstats` AS `p` JOIN `dc_balance_reference` AS `r` ON `r`.`level` = `p`.`level` SET `p`.`min_dmg` = 60 * `r`.`weapon_growth`, `p`.`max_dmg` = 100 * `r`.`weapon_growth` WHERE `p`.`creature_entry` = 1 AND `p`.`level` > 190;
