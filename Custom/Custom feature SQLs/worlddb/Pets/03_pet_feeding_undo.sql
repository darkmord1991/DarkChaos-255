-- Takes 03_pet_feeding.sql out again. Database: acore_world, server stopped.
-- Only together with a worldserver from before stage 3, or with DC.Pets.Feeding.Enable = 0 and
-- DC.Pets.CompanionAuras.Enable = 0: otherwise the server ends at startup, because the tables are missing.
-- The favourite food of a pet stays in dc_pet_identity (characters).

DELETE FROM `spell_script_names` WHERE `spell_id` BETWEEN 970181 AND 970190;
DROP TABLE IF EXISTS `dc_pet_food_buffs`;
DROP TABLE IF EXISTS `dc_pet_companion_auras`;
