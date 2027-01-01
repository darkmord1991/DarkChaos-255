-- DarkChaos: undo of 05_quest_levels.sql (acore_world).

-- the quests
UPDATE `quest_template` SET `MinLevel` = 128, `RewardMoney` = 119700 WHERE `ID` = 26931;
UPDATE `quest_template` SET `MinLevel` = 128, `RewardMoney` = 119700 WHERE `ID` = 26933;
UPDATE `quest_template` SET `MinLevel` = 128, `RewardMoney` = 119700 WHERE `ID` = 26934;
UPDATE `quest_template` SET `MinLevel` = 128, `RewardMoney` = 59850 WHERE `ID` = 26936;
UPDATE `quest_template` SET `MinLevel` = 128, `RewardMoney` = 119700 WHERE `ID` = 26978;
UPDATE `quest_template` SET `MinLevel` = 128, `RewardMoney` = 11970 WHERE `ID` = 27083;
UPDATE `quest_template` SET `MinLevel` = 128, `RewardMoney` = 29920 WHERE `ID` = 226920;
UPDATE `quest_template` SET `MinLevel` = 128, `RewardMoney` = 89780 WHERE `ID` = 226930;
UPDATE `quest_template` SET `MinLevel` = 128, `RewardMoney` = 11970 WHERE `ID` = 226952;
UPDATE `quest_template` SET `MinLevel` = 128, `RewardMoney` = 59850 WHERE `ID` = 226979;
UPDATE `quest_template` SET `MinLevel` = 168, `RewardMoney` = 94000 WHERE `ID` = 28107;
UPDATE `quest_template` SET `MinLevel` = 168, `RewardMoney` = 94000 WHERE `ID` = 28109;

-- their rewards
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `BuyPrice` = 168997, `SellPrice` = 42249,
    `stat_type1` = 7, `stat_value1` = 122, `stat_type2` = 32, `stat_value2` = 134, `stat_type3` = 5, `stat_value3` = 100, `stat_type4` = 45, `stat_value4` = 123, `stat_type5` = 0, `stat_value5` = 0
    WHERE `entry` = 62160;
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `armor` = 2277, `BuyPrice` = 190957, `SellPrice` = 47739,
    `stat_type1` = 7, `stat_value1` = 221, `stat_type2` = 31, `stat_value2` = 199, `stat_type3` = 3, `stat_value3` = 193, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0
    WHERE `entry` = 62161;
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `armor` = 3426, `BuyPrice` = 190957, `SellPrice` = 47739,
    `stat_type1` = 7, `stat_value1` = 198, `stat_type2` = 36, `stat_value2` = 179, `stat_type3` = 5, `stat_value3` = 193, `stat_type4` = 45, `stat_value4` = 263, `stat_type5` = 0, `stat_value5` = 0
    WHERE `entry` = 62162;
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `dmg_min1` = 2875, `dmg_max1` = 3889, `BuyPrice` = 190957, `SellPrice` = 47739,
    `stat_type1` = 7, `stat_value1` = 73, `stat_type2` = 4, `stat_value2` = 58, `stat_type3` = 32, `stat_value3` = 19, `stat_type4` = 31, `stat_value4` = 15, `stat_type5` = 0, `stat_value5` = 0
    WHERE `entry` = 62163;
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `BuyPrice` = 168997, `SellPrice` = 42249,
    `stat_type1` = 7, `stat_value1` = 122, `stat_type2` = 3, `stat_value2` = 100, `stat_type3` = 32, `stat_value3` = 74, `stat_type4` = 44, `stat_value4` = 60, `stat_type5` = 0, `stat_value5` = 0
    WHERE `entry` = 62168;
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `armor` = 1021, `BuyPrice` = 190957, `SellPrice` = 47739,
    `stat_type1` = 5, `stat_value1` = 161, `stat_type2` = 32, `stat_value2` = 72, `stat_type3` = 36, `stat_value3` = 59, `stat_type4` = 45, `stat_value4` = 172, `stat_type5` = 0, `stat_value5` = 0
    WHERE `entry` = 62169;
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `armor` = 13131, `BuyPrice` = 190957, `SellPrice` = 47739,
    `stat_type1` = 7, `stat_value1` = 170, `stat_type2` = 5, `stat_value2` = 112, `stat_type3` = 36, `stat_value3` = 70, `stat_type4` = 32, `stat_value4` = 58, `stat_type5` = 45, `stat_value5` = 123
    WHERE `entry` = 62170;
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `armor` = 908, `BuyPrice` = 140470, `SellPrice` = 35117,
    `stat_type1` = 7, `stat_value1` = 129, `stat_type2` = 36, `stat_value2` = 106, `stat_type3` = 4, `stat_value3` = 128, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0
    WHERE `entry` = 62171;
UPDATE `item_template` SET `ItemLevel` = 550, `RequiredLevel` = 168, `armor` = 4349,
    `stat_type1` = 4, `stat_value1` = 239, `stat_type2` = 7, `stat_value2` = 359, `stat_type3` = 13, `stat_value3` = 176, `stat_type4` = 36, `stat_value4` = 133, `stat_type5` = 0, `stat_value5` = 0
    WHERE `entry` = 63766;
UPDATE `item_template` SET `ItemLevel` = 550, `RequiredLevel` = 168, `armor` = 2935,
    `stat_type1` = 3, `stat_value1` = 237, `stat_type2` = 7, `stat_value2` = 356, `stat_type3` = 31, `stat_value3` = 157, `stat_type4` = 36, `stat_value4` = 157, `stat_type5` = 0, `stat_value5` = 0
    WHERE `entry` = 63767;
UPDATE `item_template` SET `ItemLevel` = 550, `RequiredLevel` = 168, `armor` = 1377,
    `stat_type1` = 5, `stat_value1` = 239, `stat_type2` = 7, `stat_value2` = 358, `stat_type3` = 32, `stat_value3` = 140, `stat_type4` = 36, `stat_value4` = 171, `stat_type5` = 45, `stat_value5` = 208
    WHERE `entry` = 63768;

UPDATE `version` SET `cache_id` = `cache_id` + 1;

UPDATE `creature` SET `position_y` = -350999 WHERE `guid` = 361103 AND `id` = 351059;
