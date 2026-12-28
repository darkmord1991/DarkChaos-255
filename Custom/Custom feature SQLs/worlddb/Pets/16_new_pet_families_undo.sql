-- Takes 16_new_pet_families.sql out again. Database: acore_world, server stopped. Run 17_retail_pets_2_undo.sql before
-- it: a beast without a family cannot be a pet.

DELETE FROM `dc_pet_spell_kinds` WHERE `spell` BETWEEN 970800 AND 970899;
DELETE FROM `dc_pet_companion_auras` WHERE `family` BETWEEN 61 AND 81;
DELETE FROM `spell_script_names` WHERE `spell_id` BETWEEN 970800 AND 970899;
DELETE FROM `spell_proc` WHERE `SpellId` BETWEEN 970800 AND 970899;
DELETE FROM `skilllineability_dbc` WHERE `ID` BETWEEN 78000 AND 78999;
DELETE FROM `creaturefamily_dbc` WHERE `ID` BETWEEN 61 AND 81;
