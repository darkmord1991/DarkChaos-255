-- Zul'Gurub (map 859): takes back 08_quests.sql
--
-- Needs a restart.
-- Written by tools/zg_world_make_sql.py: change the tools, not this file.

UPDATE `version` SET `cache_id` = `cache_id` + 1;
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 859;
DELETE FROM `creature_questender` WHERE `quest` IN (29154, 29172, 29173, 29175, 29241, 29242, 29252);
DELETE FROM `creature_queststarter` WHERE `quest` IN (29154, 29172, 29173, 29175, 29241, 29242, 29252);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (29154, 29172, 29173, 29175, 29241, 29242, 29252);
DELETE FROM `quest_request_items` WHERE `ID` IN (29154, 29172, 29173, 29175, 29241, 29242, 29252);
DELETE FROM `quest_details` WHERE `ID` IN (29154, 29172, 29173, 29175, 29241, 29242, 29252);
DELETE FROM `quest_template` WHERE `ID` IN (29154, 29172, 29173, 29175, 29241, 29242, 29252);
DELETE FROM `item_dbc` WHERE `ID` IN (69647, 69774);
DELETE FROM `item_template` WHERE `entry` IN (69647, 69774);
