-- Well of Eternity (map 939): takes back 08_quests.sql
--
-- Needs a restart.
-- Written by HourOfTwilight/tools/cot_world_make_sql.py woe: change the tools, not this file.

UPDATE `version` SET `cache_id` = `cache_id` + 1;
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 939 AND `quest_id` = 30102;
DELETE FROM `creature_queststarter` WHERE `id` IN (57913) AND `quest` = 30102;
UPDATE `quest_template` SET `QuestDescription` = 'There''s no need to stand around here forever. Have you forgotten? We can CONTROL TIME. Especially since you got rid of that Murozond fellow, back in the future.$B$BThe Dragon Soul? Thrall already has it, back in your present day. And he''s going to need your help.$B$BYou ready to go?' WHERE `ID` = 30102;
UPDATE `quest_template_addon` SET `PrevQuestID` = 30096 WHERE `ID` = 30102;
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 939;
DELETE FROM `creature_questender` WHERE `quest` IN (30098, 30099, 30100, 30101, 30104);
DELETE FROM `creature_queststarter` WHERE `quest` IN (30098, 30099, 30100, 30101, 30104);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (30098, 30099, 30100, 30101, 30104);
DELETE FROM `quest_request_items` WHERE `ID` IN (30098, 30099, 30100, 30101, 30104);
DELETE FROM `quest_details` WHERE `ID` IN (30098, 30099, 30100, 30101, 30104);
DELETE FROM `quest_template_addon` WHERE `ID` IN (30098, 30099, 30100, 30101, 30104);
DELETE FROM `quest_template` WHERE `ID` IN (30098, 30099, 30100, 30101, 30104);
