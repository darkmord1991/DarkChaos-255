-- Takes 08_pet_zone.sql out again. Database: acore_world, server stopped. Not with the server program of
-- this stage: it does not start without the table dc_pet_quests.
-- What characters have done stays: finished quests, achievements, titles and Palewind itself.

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
