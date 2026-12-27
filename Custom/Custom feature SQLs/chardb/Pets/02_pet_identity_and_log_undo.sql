-- DarkChaos: takes the tables of 02_pet_identity_and_log.sql away again
--
-- All favourites, identities and the pet log are lost. The pets themselves (character_pet) are not touched.
-- Only after the worldserver runs a build from before the stable again: the newer one does not start without the
-- tables. Before that older build starts, tools/pets/park_stable.sql has to run, or it deletes the pets in the slots
-- 5-50. Apply to acore_chars.

DROP TABLE IF EXISTS `dc_pet_identity`;
DROP TABLE IF EXISTS `dc_pet_log`;
