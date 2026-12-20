-- Halls of Origination (map 644): undo 15_quests.sql
-- Removes the three quests, their addon rows, texts, givers and enders (none of them existed before).
-- Rewards 66911-66921: undo 15_quest_reward_items.sql with 15_quest_reward_items_revert.sql.
-- =====================================================================

DELETE FROM `creature_queststarter` WHERE `quest` IN (28654, 28746, 28753);
DELETE FROM `creature_questender` WHERE `quest` IN (28654, 28746, 28753);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (28654, 28746, 28753);
DELETE FROM `quest_request_items` WHERE `ID` IN (28654, 28746, 28753);
DELETE FROM `quest_details` WHERE `ID` IN (28654, 28746, 28753);
DELETE FROM `quest_template_addon` WHERE `ID` IN (28654, 28746, 28753);
DELETE FROM `quest_template` WHERE `ID` IN (28654, 28746, 28753);

UPDATE `version` SET `cache_id` = `cache_id` + 1;
