-- Takes 2026_12_31_03_profession_dailies_140_229.sql back: the 120 dailies and their pools go.
-- For the database acore_world. Loads at the next server start.

DELETE FROM `pool_quest` WHERE `entry` BETWEEN 302090 AND 302209;
DELETE FROM `pool_template` WHERE `entry` BETWEEN 302030 AND 302069;
DELETE FROM `creature_queststarter` WHERE `quest` BETWEEN 302090 AND 302209;
DELETE FROM `creature_questender` WHERE `quest` BETWEEN 302090 AND 302209;
DELETE FROM `quest_offer_reward` WHERE `ID` BETWEEN 302090 AND 302209;
DELETE FROM `quest_request_items` WHERE `ID` BETWEEN 302090 AND 302209;
DELETE FROM `quest_template_addon` WHERE `ID` BETWEEN 302090 AND 302209;
DELETE FROM `quest_template` WHERE `ID` BETWEEN 302090 AND 302209;
