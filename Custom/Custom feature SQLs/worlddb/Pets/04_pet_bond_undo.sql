-- Takes 04_pet_bond.sql out again. Database: acore_world, server stopped.
-- Only together with a worldserver from before stage 4, or with DC.Pets.Bond.Enable = 0: otherwise the server ends at
-- startup, because the table is missing.
-- What the pets have earned stays in dc_pet_identity (characters).

DROP TABLE IF EXISTS `dc_pet_bond_levels`;
