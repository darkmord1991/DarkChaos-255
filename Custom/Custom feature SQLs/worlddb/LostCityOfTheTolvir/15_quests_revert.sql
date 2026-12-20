-- Lost City of the Tol'vir (map 755): undo 15_quests.sql
-- Removes the three quests, their texts, givers and enders (none of them existed before). 15_quests.sql
-- writes no quest_template_addon rows; the DELETE below only clears any left by hand.
-- Rewards 66905-66910: undo 15_quest_reward_items.sql with 15_quest_reward_items_revert.sql.
-- =====================================================================

DELETE FROM `creature_queststarter` WHERE `quest` IN (28870, 28781, 28783);
DELETE FROM `creature_questender` WHERE `quest` IN (28870, 28781, 28783);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (28870, 28781, 28783);
DELETE FROM `quest_request_items` WHERE `ID` IN (28870, 28781, 28783);
DELETE FROM `quest_details` WHERE `ID` IN (28870, 28781, 28783);
DELETE FROM `quest_template_addon` WHERE `ID` IN (28870, 28781, 28783);
DELETE FROM `quest_template` WHERE `ID` IN (28870, 28781, 28783);

UPDATE `version` SET `cache_id` = `cache_id` + 1;
