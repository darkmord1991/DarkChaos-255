-- Broken Isles: undo of 03_pet_levelstats.sql
--
-- Writes back the hunter pet damage of the flat reference (weapon_growth 108.5514 held from 230): 6513-10855 at levels 231-255,
-- as read from the live table on 2026-12-23. Apply to acore_world, then restart the worldserver.

UPDATE `pet_levelstats` SET `min_dmg` = 6513, `max_dmg` = 10855 WHERE `creature_entry` = 1 AND `level` BETWEEN 231 AND 255;
