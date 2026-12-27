-- Takes 02_pet_identity.sql out again. Database: acore_world, server stopped.
-- Only together with a worldserver from before this stage: one that knows it ends at startup without the two tables. To
-- turn the traits off and keep the server, set DC.Pets.Identity.Enable = 0 instead.
-- What a pet rolled stays in dc_pet_identity (characters) and is used again when the file is run again.
-- Tonics in bags disappear at the next login of their owner. A character that knows "Pet: Move To" (970152) forgets it
-- when the spell is no longer in Spell.dbc.

DELETE FROM `spell_script_names` WHERE `spell_id` IN (970143, 970144, 970145, 970146, 970151, 970152);
DELETE FROM `item_template` WHERE `entry` = 910000;
DELETE FROM `achievement_reward` WHERE `ID` IN (11000, 11001, 11002);
DELETE FROM `creature` WHERE `id` = 880000;
DELETE FROM `npc_vendor` WHERE `entry` = 880000;
DELETE FROM `npc_text` WHERE `ID` IN (880000, 880001);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 880000;
DELETE FROM `creature_template` WHERE `entry` = 880000;
DROP TABLE IF EXISTS `dc_pet_natures`;
DROP TABLE IF EXISTS `dc_pet_quirks`;
