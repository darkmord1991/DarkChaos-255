-- Takes 05_pet_intro.sql out again. Database: acore_world, server stopped.
-- What characters have done stays: finished quests, achievements and titles. A quest that is still in a log disappears.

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
