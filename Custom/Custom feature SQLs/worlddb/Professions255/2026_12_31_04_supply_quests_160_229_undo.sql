-- Takes 2026_12_31_04_supply_quests_160_229.sql back: the 166 quests go, and the traders that were no quest
-- givers before are none again.
-- For the database acore_world. Loads at the next server start.

UPDATE `creature_template` SET `npcflag` = `npcflag` & ~2 WHERE `entry` IN (38561, 38714, 47937, 47939, 47942, 48057, 48058, 48060, 48853, 48868, 48886, 49409, 49579, 49704, 49775, 50248, 56777, 57262, 59320, 59691, 59827, 62661, 62873, 62874, 62879, 63016, 64331, 64465, 64836, 65114, 65121, 65172, 65186, 65877, 67052, 67171, 67183, 4203000, 4208137, 4301473, 4301683, 4303298, 4303708);
DELETE FROM `creature_queststarter` WHERE `quest` BETWEEN 303200 AND 303409;
DELETE FROM `creature_questender` WHERE `quest` BETWEEN 303200 AND 303409;
DELETE FROM `quest_poi_points` WHERE `QuestID` BETWEEN 303200 AND 303409;
DELETE FROM `quest_poi` WHERE `QuestID` BETWEEN 303200 AND 303409;
DELETE FROM `quest_offer_reward` WHERE `ID` BETWEEN 303200 AND 303409;
DELETE FROM `quest_request_items` WHERE `ID` BETWEEN 303200 AND 303409;
DELETE FROM `quest_template_addon` WHERE `ID` BETWEEN 303200 AND 303409;
DELETE FROM `quest_template` WHERE `ID` BETWEEN 303200 AND 303409;
