-- Shows the new hunter pets of 17 and 18 in the Beastmaster's list again. 16_new_pet_families.sql does the same.

UPDATE `dc_beastmaster_pets` SET `enabled` = 1 WHERE `creature_id` BETWEEN 3471000 AND 3472998;
