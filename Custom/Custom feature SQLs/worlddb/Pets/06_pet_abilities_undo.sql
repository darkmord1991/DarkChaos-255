-- Takes 06_pet_abilities.sql out again. Database: acore_world, server stopped.
-- Only together with a worldserver from before stage 6, or with DC.Pets.Abilities.Enable = 0 and
-- DC.Pets.OneOfAKind.Enable = 0: otherwise the server ends at startup, because the tables are missing.
-- What a pet has learned stays in pet_spell (characters). The server takes a spell that is not in Spell.dbc any more
-- out of there by itself.

DELETE FROM `spell_group` WHERE `id` = 3001 OR `spell_id` BETWEEN 970301 AND 970459;
DELETE FROM `spell_group_stack_rules` WHERE `group_id` = 3001;
DELETE FROM `spell_bonus_data` WHERE `entry` BETWEEN 970301 AND 970459;
DELETE FROM `spell_proc` WHERE `SpellId` = 970322;
DELETE FROM `spell_script_names` WHERE `spell_id` BETWEEN 970301 AND 970459;
DROP TABLE IF EXISTS `dc_pet_spell_kinds`;
DROP TABLE IF EXISTS `dc_pet_wild_spells`;
DROP TABLE IF EXISTS `dc_pet_signatures`;
