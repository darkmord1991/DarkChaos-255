-- The Stonecore (map 725): undo 15_quests.sql
-- Removes the two quests, their addon rows, texts, givers and enders, the documents' loot and item, and
-- gives gameobject 207415 back its loot id 0 (only where it still holds the file's value). None of the rows
-- existed before. 28824 / 28866 and Yrsa's other rows are not touched. Rewards 66891-66893: undo
-- 15_quest_reward_items.sql with 15_quest_reward_items_revert.sql.
-- =====================================================================

DELETE FROM `creature_queststarter` WHERE `quest` IN (28815, 28814);
DELETE FROM `creature_questender` WHERE `quest` IN (28815, 28814);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (28815, 28814);
DELETE FROM `quest_request_items` WHERE `ID` IN (28815, 28814);
DELETE FROM `quest_details` WHERE `ID` IN (28815, 28814);
DELETE FROM `quest_template_addon` WHERE `ID` IN (28815, 28814);
DELETE FROM `quest_template` WHERE `ID` IN (28815, 28814);

DELETE FROM `gameobject_loot_template` WHERE `Entry` = 36130 AND `Item` = 65734;
UPDATE `gameobject_template` SET `Data1` = 0 WHERE `entry` = 207415 AND `Data1` = 36130;
DELETE FROM `item_template` WHERE `entry` = 65734;

UPDATE `version` SET `cache_id` = `cache_id` + 1;
