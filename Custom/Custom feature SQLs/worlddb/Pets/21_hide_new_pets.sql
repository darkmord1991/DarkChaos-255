-- DarkChaos: takes the new hunter pets of 17 and 18 out of the Beastmaster's list (2026-12-27)
--
-- Only for the way back to a program or DBC files from before 2026-12-27: they do not know the new looks, and a pet
-- without a look stays invisible. Works at the next start, or after some minutes on a running server. Oondasta
-- (3472999) stays in the list, his look is an old one. Can run again; undo: 21_hide_new_pets_undo.sql or
-- 16_new_pet_families.sql.

UPDATE `dc_beastmaster_pets` SET `enabled` = 0 WHERE `creature_id` BETWEEN 3471000 AND 3472998;
