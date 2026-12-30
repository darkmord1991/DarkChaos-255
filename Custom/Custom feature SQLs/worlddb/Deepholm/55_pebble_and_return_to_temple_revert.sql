-- Undo of 55_pebble_and_return_to_temple.sql
DELETE FROM `quest_template` WHERE `ID` = 26440;
DELETE FROM `quest_template_addon` WHERE `ID` = 26440;
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` IN (26255, 26441);
DELETE FROM `quest_offer_reward` WHERE `ID` = 26440;
DELETE FROM `quest_request_items` WHERE `ID` = 26440;
DELETE FROM `creature_queststarter` WHERE `quest` IN (26255, 26440, 26441);
DELETE FROM `creature_questender` WHERE `quest` = 26440;
UPDATE `item_template` SET `ItemLevel` = 0, `RequiredLevel` = 1, `bonding` = 0, `BuyPrice` = 0, `SellPrice` = 0, `armor` = 0,
`stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0,
`stat_type5` = 0, `stat_value5` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (61424, 61425, 61426);
DELETE FROM `creature` WHERE `guid` BETWEEN 9809036 AND 9809038;
DELETE FROM `creature_template` WHERE `entry` = 43172;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 43172;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 43172 AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49956 AND `source_type` = 0 AND `id` IN (40, 41);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 43172 AND `SourceId` = 0;
DELETE FROM `creature_text` WHERE `CreatureID` = 49956 AND `GroupID` IN (10, 11);
UPDATE `quest_poi_points` SET `X` = 1897, `Y` = 721 WHERE `QuestID` = 28869;
DELETE FROM `quest_poi` WHERE `QuestID` = 26440;
DELETE FROM `quest_poi_points` WHERE `QuestID` = 26440;
