-- Takes 07_pet_life.sql out again. Database: acore_world, server stopped.
-- Only together with a worldserver from before stage 7: a server that knows this stage ends at startup when the tables
-- are missing. To turn it off, use DC.Pets.Behaviour.Enable = 0 and DC.Pets.WildVariants.Enable = 0 and leave them.
-- A tamed Alpha, Elder or Runt keeps its size; what it is stays in dc_pet_identity (characters).

DELETE FROM `spell_script_names` WHERE `spell_id` BETWEEN 970501 AND 970503;
DROP TABLE IF EXISTS `dc_pet_wild_variants`;
DROP TABLE IF EXISTS `dc_pet_rest_poses`;
DROP TABLE IF EXISTS `dc_pet_chatter`;
