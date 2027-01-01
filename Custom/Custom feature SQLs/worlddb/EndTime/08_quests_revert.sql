-- End Time (map 938): takes back 08_quests.sql
--
-- Needs a restart.
-- Written by HourOfTwilight/tools/cot_world_make_sql.py et: change the tools, not this file.

UPDATE `version` SET `cache_id` = `cache_id` + 1;
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 938;
DELETE FROM `creature_questender` WHERE `quest` IN (30094, 30095, 30096, 30097, 30102);
DELETE FROM `creature_queststarter` WHERE `quest` IN (30094, 30095, 30096, 30097, 30102);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (30094, 30095, 30096, 30097, 30102);
DELETE FROM `quest_request_items` WHERE `ID` IN (30094, 30095, 30096, 30097, 30102);
DELETE FROM `quest_details` WHERE `ID` IN (30094, 30095, 30096, 30097, 30102);
DELETE FROM `quest_template_addon` WHERE `ID` IN (30094, 30095, 30096, 30097, 30102);
DELETE FROM `quest_template` WHERE `ID` IN (30094, 30095, 30096, 30097, 30102);
DELETE FROM `item_dbc` WHERE `ID` IN (77955);
DELETE FROM `item_template` WHERE `entry` IN (77955);
