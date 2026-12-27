-- Undo of 14_level_160_items.sql. Run 16 and 15 undo first.
-- For acore_world. Safe to run twice.
-- The item rows stay on purpose: a player may own one, and item_template rows are never deleted. Without loot and quests nobody gets new ones.

UPDATE `item_template` SET `itemset` = 0 WHERE `entry` BETWEEN 506000 AND 506388;
DELETE FROM `itemset_dbc` WHERE `ID` BETWEEN 1301 AND 1319;
DELETE FROM `item_set_names` WHERE `entry` BETWEEN 506000 AND 506388;
DELETE FROM `spell_proc` WHERE `SpellId` BETWEEN 947141 AND 947192;
DELETE FROM `spell_script_names` WHERE `spell_id` BETWEEN 947141 AND 947192;
DELETE FROM `spell_bonus_data` WHERE `entry` BETWEEN 947141 AND 947192;
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` BETWEEN 947141 AND 947192;
