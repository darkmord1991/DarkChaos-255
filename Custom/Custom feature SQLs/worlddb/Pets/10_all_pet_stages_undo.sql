-- Takes 10_all_pet_stages.sql out of the WORLD database again, for the way back to an older server program.
-- Server stopped. The tables of the character database can stay, but tools/pets/park_stable.sql has to run before an older
-- program starts, or it deletes the pets in the stable slots from 5 on.

USE `acore_world`;

-- ============================================================
-- Part 1 of 8: hunter quests on map 750, achievements (08_pet_zone_undo.sql)
-- ============================================================

DROP TABLE IF EXISTS `dc_pet_quests`;
DELETE FROM `creature_template` WHERE `entry` = 880004 OR `entry` BETWEEN 880035 AND 880038 OR `entry` BETWEEN 880061 AND 880199;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 880004 OR `CreatureID` BETWEEN 880035 AND 880038 OR `CreatureID` BETWEEN 880061 AND 880199;
DELETE FROM `npc_vendor` WHERE `entry` = 880004;
DELETE FROM `creature` WHERE `id` = 880004 AND `guid` = 9050017;
DELETE FROM `gameobject_template` WHERE `entry` = 880000;
DELETE FROM `gameobject_template_addon` WHERE `entry` = 880000;
DELETE FROM `gameobject` WHERE `id` = 880000 AND `guid` = 9050000;
DELETE FROM `dc_teleporter` WHERE `id` = 2250;
DELETE FROM `quest_template` WHERE `ID` IN (305005, 305010, 305011, 305012, 305013);
DELETE FROM `quest_template_addon` WHERE `ID` IN (305005, 305010, 305011, 305012, 305013);
DELETE FROM `quest_request_items` WHERE `ID` IN (305005, 305010, 305011, 305012, 305013);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (305005, 305010, 305011, 305012, 305013);
DELETE FROM `creature_queststarter` WHERE `quest` IN (305005, 305010, 305011, 305012, 305013);
DELETE FROM `creature_questender` WHERE `quest` IN (305005, 305010, 305011, 305012, 305013);
DELETE FROM `quest_poi` WHERE `QuestID` IN (305005, 305010, 305011, 305012, 305013);
DELETE FROM `quest_poi_points` WHERE `QuestID` IN (305005, 305010, 305011, 305012, 305013);
DELETE FROM `achievement_reward` WHERE `ID` BETWEEN 11007 AND 11016;
DELETE FROM `achievement_criteria_data` WHERE `criteria_id` BETWEEN 63710 AND 63808;

-- The template of Palewind and its signature stay, because a pet whose creature is missing cannot be loaded.
-- Once nobody has one any more:
-- DELETE FROM `creature_template` WHERE `entry` = 880005;
-- DELETE FROM `creature_template_model` WHERE `CreatureID` = 880005;
-- DELETE FROM `dc_pet_signatures` WHERE `creature` = 880005;

-- ============================================================
-- Part 2 of 8: behaviour, chatter, wild variants (07_pet_life_undo.sql)
-- ============================================================

DELETE FROM `spell_script_names` WHERE `spell_id` BETWEEN 970501 AND 970503;
DROP TABLE IF EXISTS `dc_pet_wild_variants`;
DROP TABLE IF EXISTS `dc_pet_rest_poses`;
DROP TABLE IF EXISTS `dc_pet_chatter`;

-- ============================================================
-- Part 3 of 8: new spells, wild traits, signatures (06_pet_abilities_undo.sql)
-- ============================================================

DELETE FROM `spell_group` WHERE `id` = 3001 OR `spell_id` BETWEEN 970301 AND 970459;
DELETE FROM `spell_group_stack_rules` WHERE `group_id` = 3001;
DELETE FROM `spell_bonus_data` WHERE `entry` BETWEEN 970301 AND 970459;
DELETE FROM `spell_proc` WHERE `SpellId` = 970322;
DELETE FROM `spell_script_names` WHERE `spell_id` BETWEEN 970301 AND 970459;
DROP TABLE IF EXISTS `dc_pet_spell_kinds`;
DROP TABLE IF EXISTS `dc_pet_wild_spells`;
DROP TABLE IF EXISTS `dc_pet_signatures`;

-- ============================================================
-- Part 4 of 8: introduction quests (05_pet_intro_undo.sql)
-- ============================================================

DELETE FROM `creature_template` WHERE `entry` IN (880030, 880031, 880032, 880033, 880034, 880041, 880042, 880043, 880044, 880045, 880046, 880049);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (880030, 880031, 880032, 880033, 880034, 880041, 880042, 880043, 880044, 880045, 880046, 880049);
DELETE FROM `quest_template` WHERE `ID` BETWEEN 305000 AND 305004;
DELETE FROM `quest_template_addon` WHERE `ID` BETWEEN 305000 AND 305004;
DELETE FROM `quest_request_items` WHERE `ID` BETWEEN 305000 AND 305004;
DELETE FROM `quest_offer_reward` WHERE `ID` BETWEEN 305000 AND 305004;
DELETE FROM `creature_queststarter` WHERE `quest` BETWEEN 305000 AND 305004;
DELETE FROM `creature_questender` WHERE `quest` BETWEEN 305000 AND 305004;
DELETE FROM `quest_poi` WHERE `QuestID` BETWEEN 305000 AND 305004;
DELETE FROM `quest_poi_points` WHERE `QuestID` BETWEEN 305000 AND 305004;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 19 AND `SourceEntry` BETWEEN 305000 AND 305004;
DELETE FROM `dc_quest_auto_offer` WHERE `quest_id` = 305000;
DELETE FROM `achievement_reward` WHERE `ID` IN (11003, 11004, 11005, 11006);
DELETE FROM `achievement_criteria_data` WHERE `criteria_id` BETWEEN 63700 AND 63706;

-- ============================================================
-- Part 5 of 8: bond levels (04_pet_bond_undo.sql)
-- ============================================================

DROP TABLE IF EXISTS `dc_pet_bond_levels`;

-- ============================================================
-- Part 6 of 8: food and companion auras (03_pet_feeding_undo.sql)
-- ============================================================

DELETE FROM `spell_script_names` WHERE `spell_id` BETWEEN 970181 AND 970190;
DROP TABLE IF EXISTS `dc_pet_food_buffs`;
DROP TABLE IF EXISTS `dc_pet_companion_auras`;

-- ============================================================
-- Part 7 of 8: temperaments, quirks, Beast Handler, tonic (02_pet_identity_undo.sql)
-- ============================================================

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

-- ============================================================
-- Part 8 of 8: Growl above level 80 (01_growl_ranks_undo.sql)
-- ============================================================

DELETE FROM `spell_ranks` WHERE `spell_id` BETWEEN 970001 AND 970007;
