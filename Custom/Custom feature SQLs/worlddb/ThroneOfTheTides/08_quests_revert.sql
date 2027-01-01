-- Throne of the Tides (map 643): takes back 08_quests.sql
--
-- Needs a restart.
-- Written by tools/tott_world_make_sql.py: change the tools, not this file.

UPDATE `version` SET `cache_id` = `cache_id` + 1;
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 643;
DELETE FROM `creature_questender` WHERE `quest` IN (28833, 28834, 28836, 28843);
DELETE FROM `creature_queststarter` WHERE `quest` IN (28833, 28834, 28836, 28843);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (28833, 28834, 28836, 28843);
DELETE FROM `quest_request_items` WHERE `ID` IN (28833, 28834, 28836, 28843);
DELETE FROM `quest_details` WHERE `ID` IN (28833, 28834, 28836, 28843);
DELETE FROM `quest_template` WHERE `ID` IN (28833, 28834, 28836, 28843);
UPDATE `item_template` SET `ItemLevel` = 0, `bonding` = 0, `BuyPrice` = 0, `SellPrice` = 0, `RequiredLevel` = 1, `DisenchantID` = 0, `RequiredDisenchantSkill` = -1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `armor` = 0, `MaxDurability` = 0, `delay` = 1000 WHERE `entry` = 65654;
UPDATE `item_template` SET `ItemLevel` = 0, `bonding` = 0, `BuyPrice` = 0, `SellPrice` = 0, `RequiredLevel` = 1, `DisenchantID` = 0, `RequiredDisenchantSkill` = -1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `armor` = 0, `MaxDurability` = 0, `delay` = 1000 WHERE `entry` = 65655;
UPDATE `item_template` SET `ItemLevel` = 0, `bonding` = 0, `BuyPrice` = 0, `SellPrice` = 0, `RequiredLevel` = 1, `DisenchantID` = 0, `RequiredDisenchantSkill` = -1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `delay` = 1000 WHERE `entry` = 65656;
UPDATE `item_template` SET `ItemLevel` = 0, `bonding` = 0, `BuyPrice` = 0, `SellPrice` = 0, `RequiredLevel` = 1, `DisenchantID` = 0, `RequiredDisenchantSkill` = -1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `armor` = 0, `MaxDurability` = 0, `delay` = 1000 WHERE `entry` = 65657;
UPDATE `item_template` SET `ItemLevel` = 0, `bonding` = 0, `BuyPrice` = 0, `SellPrice` = 0, `RequiredLevel` = 1, `DisenchantID` = 0, `RequiredDisenchantSkill` = -1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `armor` = 0, `MaxDurability` = 0, `delay` = 1000 WHERE `entry` = 65658;
UPDATE `item_template` SET `ItemLevel` = 0, `bonding` = 0, `BuyPrice` = 0, `SellPrice` = 0, `RequiredLevel` = 1, `DisenchantID` = 0, `RequiredDisenchantSkill` = -1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `armor` = 0, `MaxDurability` = 0, `delay` = 1000 WHERE `entry` = 65659;
