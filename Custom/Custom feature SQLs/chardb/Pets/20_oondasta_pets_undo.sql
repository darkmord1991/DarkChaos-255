-- DarkChaos: takes 20_oondasta_pets.sql back, the pets have the entry of the world boss again
--
-- Run it with the server down, together with worlddb/Pets/18_retail_pets_3_undo.sql: without the creature 3472999 its
-- pets cannot be called.

UPDATE `character_pet` SET `entry` = 400100 WHERE `entry` = 3472999;
UPDATE `dc_pet_identity` SET `entry` = 400100 WHERE `entry` = 3472999;
UPDATE `dc_pet_log` SET `entry` = 400100 WHERE `entry` = 3472999;
