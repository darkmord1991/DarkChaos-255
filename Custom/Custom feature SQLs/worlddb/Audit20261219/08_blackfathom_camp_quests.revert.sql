-- Revert of Audit20261219 08_blackfathom_camp_quests.sql (values as they were on 2026-12-19).

DELETE FROM `quest_template` WHERE `ID` IN (13594, 13617, 13602, 26473, 26465, 26466, 13876);
DELETE FROM `quest_template_addon` WHERE `ID` IN (13594, 13617, 13602, 26473, 26465, 26466, 13876);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (13594, 13617, 13602, 26473, 26465, 26466, 13876);
DELETE FROM `quest_request_items` WHERE `ID` IN (13594, 13617, 13602, 26473, 26465, 26466, 13876);
DELETE FROM `quest_details` WHERE `ID` IN (13594, 13617, 13602, 26473, 26465, 26466, 13876);
DELETE FROM `quest_poi` WHERE `QuestID` IN (13594, 13617, 13602, 26473, 26465, 26466, 13876);
DELETE FROM `quest_poi_points` WHERE `QuestID` IN (13594, 13617, 13602, 26473, 26465, 26466, 13876);
UPDATE `item_template` SET `maxcount` = 1, `stackable` = 1 WHERE `entry` = 5424 AND `maxcount` = 10;
DELETE FROM `creature` WHERE `guid` IN (9012001, 9012002, 9012003, 9012004, 9012005, 9012006, 9012007, 9012008);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3703943 AND `source_type` = 0;
DELETE FROM `creature_loot_template` WHERE `Entry` = 3703943;
DELETE FROM `gossip_menu` WHERE `MenuID` IN (3710309, 3710310, 3710313);
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (3733187, 3733204, 3733208, 3703845, 3734251, 3703943);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (3733187, 3733204, 3733208, 3703845, 3734251, 3703943);
DELETE FROM `creature_template` WHERE `entry` IN (3733187, 3733204, 3733208, 3703845, 3734251, 3703943);
DELETE FROM `creature_queststarter` WHERE `quest` IN (13594, 13617, 13602, 26473, 26465, 26466, 13876) OR (`id` = 3733204 AND `quest` = 13623);
DELETE FROM `creature_questender` WHERE `quest` IN (13594, 13617, 13602, 26473, 26465, 26466, 13876) OR (`id` = 3733204 AND `quest` = 13623);
DELETE FROM `creature_queststarter` WHERE `id` = 3703846 AND `quest` IN (1007, 1009);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES (3703846, 1007), (3703846, 1009);
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 3703733 AND `KillCredit1` = 3703734;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 3703713 AND `KillCredit1` = 3703711;
