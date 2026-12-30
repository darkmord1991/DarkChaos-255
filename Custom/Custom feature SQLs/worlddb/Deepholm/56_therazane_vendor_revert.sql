-- Undo of 56_therazane_vendor.sql
UPDATE `item_template` SET `ItemLevel` = 346, `RequiredLevel` = 101, `BuyPrice` = 213737, `SellPrice` = 53434, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0,
`stat_value1` = 72, `stat_value2` = 88, `stat_value3` = 82 WHERE `entry` IN (62348, 62351);
UPDATE `item_template` SET `ItemLevel` = 346, `RequiredLevel` = 101, `BuyPrice` = 213737, `SellPrice` = 53434, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0,
`stat_value1` = 72, `stat_value2` = 88, `stat_value3` = 41, `stat_value4` = 41 WHERE `entry` = 62350;
UPDATE `item_template` SET `ItemLevel` = 346, `RequiredLevel` = 101, `BuyPrice` = 213737, `SellPrice` = 53434, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0,
`stat_value1` = 72, `stat_value2` = 88, `stat_value3` = 41, `stat_value4` = 41, `stat_value5` = 91 WHERE `entry` = 62352;

DELETE FROM `npc_vendor` WHERE `entry` = 45408 AND `item` IN (62321, 62333, 62342, 62343, 62344, 62345, 62346, 62347);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(45408, 0, 62321, 0, 0, 0, NULL),
(45408, 0, 62333, 0, 0, 0, NULL),
(45408, 0, 62342, 0, 0, 0, NULL),
(45408, 0, 62343, 0, 0, 0, NULL),
(45408, 0, 62344, 0, 0, 0, NULL),
(45408, 0, 62345, 0, 0, 0, NULL),
(45408, 0, 62346, 0, 0, 0, NULL),
(45408, 0, 62347, 0, 0, 0, NULL);
