-- Undo of 17_felwood_winterspring_hyjal_750_752.sql (state of 2026-12-30). Restart the server after it.

DELETE FROM `quest_poi_points` WHERE (`QuestID`, `Idx1`, `Idx2`) IN (
  (351, 1, 0), (939, 6, 0), (2876, 1, 0),
  (3884, 1, 0), (5083, 1, 0), (5123, 2, 0),
  (6564, 1, 0), (8446, 1, 0), (8470, 1, 0),
  (8471, 1, 0));
DELETE FROM `quest_poi` WHERE (`QuestID`, `id`) IN (
  (351, 1), (939, 6), (2876, 1),
  (3884, 1), (5083, 1), (5123, 2),
  (6564, 1), (8446, 1), (8470, 1),
  (8471, 1));
DELETE FROM `gameobject_questender` WHERE (`id`, `quest`) IN (
  (3906585, 27989), (3906585, 27994), (4076091, 105084));
DELETE FROM `gameobject_queststarter` WHERE (`id`, `quest`) IN (
  (3906585, 27989), (3906585, 27994), (3906585, 27995),
  (4076091, 105085));
DELETE FROM `creature_questender` WHERE (`id`, `quest`) IN (
  (3709116, 939), (3709298, 5083), (3709298, 5123),
  (3711558, 8470), (3711558, 8471), (3711832, 8446),
  (3712736, 6564), (4207784, 351), (4207882, 2876),
  (4209270, 3884));
DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN (
  (3639640, 25332), (3709298, 105084));
DELETE FROM `gameobject` WHERE `guid` IN (
  16480060, 16480061, 16480062, 16480063, 16480064, 16480065, 16480066, 16480067, 16480068,
  16480069, 16480070, 16480071, 16480072, 16480073, 16480074, 16480075, 16480076, 16480077,
  16480078, 16480079, 16480080, 16480081, 16480082, 16480083, 16480084, 16480085) AND `id` IN (3901091);
DELETE FROM `creature` WHERE `guid` = 16480100 AND `id` IN (3939640);
DELETE FROM `gameobject_loot_template` WHERE (`Entry`, `Item`) IN ((3901091, 62820));
DELETE FROM `smart_scripts` WHERE (`entryorguid`, `source_type`, `id`) IN (
  (3639640, 0, 0), (3639640, 0, 1), (3639640, 0, 2),
  (3639640, 0, 3), (3639640, 0, 4), (3639640, 0, 5),
  (3639640, 0, 6), (3639640, 0, 7), (3639640, 0, 8),
  (3639640, 0, 9), (3906585, 1, 0), (3906585, 1, 1));
DELETE FROM `gameobject_template` WHERE `entry` = 3901091;
DELETE FROM `creature_text` WHERE `CreatureID` = 3639640;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 3939640;
DELETE FROM `creature_template` WHERE `entry` = 3939640;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 9030006;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 3639640;
UPDATE `quest_template` SET `QuestLevel` = 116, `MinLevel` = 80, `RewardMoney` = 78000, `RewardChoiceItemID1` = 57362, `RewardChoiceItemQuantity1` = 1, `RewardChoiceItemID2` = 57361, `RewardChoiceItemQuantity2` = 1, `RewardChoiceItemID3` = 57360, `RewardChoiceItemQuantity3` = 1, `RewardItem1` = 0, `RewardAmount1` = 0, `RequiredNpcOrGo1` = 39808, `LogDescription` = 'Escort Kristoff out of Gar''gol''s Hovel.' WHERE `ID` = 25332;
UPDATE `quest_template_addon` SET `PrevQuestID` = 5087 WHERE `ID` = 5123;
UPDATE `quest_template` SET `QuestLevel` = 111, `MinLevel` = 52, `RewardMoney` = 0, `RewardItem1` = 0, `RewardAmount1` = 0, `RewardNextQuest` = 5086 WHERE `ID` = 105085;
UPDATE `quest_template_addon` SET `PrevQuestID` = 105083 WHERE `ID` = 105084;
UPDATE `quest_template` SET `QuestLevel` = 56, `MinLevel` = 52, `RewardMoney` = 0, `RewardItem1` = 0, `RewardAmount1` = 0, `RewardNextQuest` = 5085 WHERE `ID` = 105084;
UPDATE `gameobject_template` SET `AIName` = '' WHERE `entry` = 3906585;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 3707155;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 3707154;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 3707153;
UPDATE `quest_template` SET `QuestLevel` = 97, `MinLevel` = 44, `RewardMoney` = 6500, `RewardMoneyDifficulty` = 5, `RewardChoiceItemID1` = 65279, `RewardChoiceItemQuantity1` = 1, `RewardChoiceItemID2` = 65299, `RewardChoiceItemQuantity2` = 1, `RewardChoiceItemID3` = 65318, `RewardChoiceItemQuantity3` = 1, `RewardChoiceItemID4` = 65336, `RewardChoiceItemQuantity4` = 1, `RewardItem1` = 0, `RewardAmount1` = 0, `LogDescription` = 'Do a silly dance for Ruumbo.' WHERE `ID` = 27995;
UPDATE `quest_template` SET `QuestLevel` = 45, `MinLevel` = 44, `RewardMoney` = 6500, `RewardMoneyDifficulty` = 5, `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` = 27994;
UPDATE `quest_template` SET `QuestLevel` = 45, `MinLevel` = 44, `RewardMoney` = 6500, `RewardMoneyDifficulty` = 5, `RewardItem1` = 0, `RewardAmount1` = 0, `LogDescription` = 'Collect 10 Deadwood Honey Globs from the hives in Deadwood Village using Ruumbo''s Honey Stick.' WHERE `ID` = 27989;
