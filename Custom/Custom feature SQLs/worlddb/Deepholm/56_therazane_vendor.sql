-- Deepholm (map 646): the goods of Therazane's quartermaster, D'lom the Collector (45408)
--
-- His four rings for "revered" were item level 346 for level 101, while the zone's quests pay 416 to 429 for level 118 to 120.
-- They get the values of the zone's blue rings (item level 429, level 120), with their own stats.
-- His eight shoulder inscriptions do nothing here: their enchantments do not exist in 3.3.5. He no longer sells them.
-- Can be run again. Works from the next server start. Undo: 56_therazane_vendor_revert.sql.

UPDATE `item_template` SET `ItemLevel` = 429, `RequiredLevel` = 120, `BuyPrice` = 332955, `SellPrice` = 83239, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3606,
`stat_value1` = 166, `stat_value2` = 249, `stat_value3` = 213 WHERE `entry` IN (62348, 62351);
UPDATE `item_template` SET `ItemLevel` = 429, `RequiredLevel` = 120, `BuyPrice` = 332955, `SellPrice` = 83239, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3606,
`stat_value1` = 166, `stat_value2` = 249, `stat_value3` = 92, `stat_value4` = 121 WHERE `entry` = 62350;
UPDATE `item_template` SET `ItemLevel` = 429, `RequiredLevel` = 120, `BuyPrice` = 332955, `SellPrice` = 83239, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3606,
`stat_value1` = 166, `stat_value2` = 249, `stat_value3` = 92, `stat_value4` = 121, `stat_value5` = 172 WHERE `entry` = 62352;

DELETE FROM `npc_vendor` WHERE `entry` = 45408 AND `item` IN (62321, 62333, 62342, 62343, 62344, 62345, 62346, 62347);
