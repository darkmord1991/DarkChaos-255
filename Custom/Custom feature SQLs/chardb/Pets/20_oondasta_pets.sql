-- DarkChaos: pets that are Oondasta get the new creature entry 3472999 (2026-12-27)
--
-- The world boss 400100 is 12 times as big as his model, and his pets were too: about 43 yards. The pet has an entry of
-- its own now, from worlddb/Pets/18_retail_pets_3.sql. Run this in the same stop, after that file, server down: a
-- running server writes the old entry back when it saves the pet. Can run again; undo: 20_oondasta_pets_undo.sql.

UPDATE `character_pet` SET `entry` = 3472999 WHERE `entry` = 400100;
UPDATE `dc_pet_identity` SET `entry` = 3472999 WHERE `entry` = 400100;
UPDATE `dc_pet_log` SET `entry` = 3472999 WHERE `entry` = 400100;
