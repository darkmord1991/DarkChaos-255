-- Hour of Twilight (map 940): takes back 08_quests.sql
--
-- Needs a restart.
-- Written by HourOfTwilight/tools/cot_world_make_sql.py hot: change the tools, not this file.

UPDATE `version` SET `cache_id` = `cache_id` + 1;
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 940;
DELETE FROM `creature_questender` WHERE `quest` IN (30103, 30105);
DELETE FROM `creature_queststarter` WHERE `quest` IN (30103, 30105);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (30103, 30105);
DELETE FROM `quest_request_items` WHERE `ID` IN (30103, 30105);
DELETE FROM `quest_details` WHERE `ID` IN (30103, 30105);
DELETE FROM `quest_template` WHERE `ID` IN (30103, 30105);
DELETE FROM `item_dbc` WHERE `ID` IN (77957);
DELETE FROM `item_template` WHERE `entry` IN (77957);
