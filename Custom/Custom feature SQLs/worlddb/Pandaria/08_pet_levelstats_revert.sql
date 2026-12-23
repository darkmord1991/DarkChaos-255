-- DarkChaos Pandaria: revert of 08_pet_levelstats.sql
--
-- Writes back the hunter pet damage the Twilight Highlands reference gave levels 191-255 (weapon_growth 36.0474 held
-- from 190): 2163-3605 per hit at every one of those levels, as read from the live table on 2026-12-21. Apply to
-- acore_world, then restart the worldserver.

UPDATE `pet_levelstats` SET `min_dmg` = 2163, `max_dmg` = 3605 WHERE `creature_entry` = 1 AND `level` BETWEEN 191 AND 255;
