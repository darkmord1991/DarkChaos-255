-- Deepholm (map 646): Pebble's quest "Clingy" and the two quests that nobody handed out
--
-- 26440 "Clingy" was never imported, so 26441 "So Big, So Round..." had no giver and Pebble's story ended after 28869.
-- 26255 "Return to the Temple of Earth" had no giver either: he stands on the gunship, a map we do not have.
-- Reads the reference database cata_world on the same MySQL server. Can be run again.
-- Works from the next server start. Undo: 55_pebble_and_return_to_temple_revert.sql.

-- The missing quest. Level, money and race mask follow its neighbours 26437-26439.
DELETE FROM `quest_template` WHERE `ID` = 26440;
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `Flags`,
`RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`,
`RewardFactionID1`, `RewardFactionValue1`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `QuestCompletionLog`,
`RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `ObjectiveText1`, `VerifiedBuild`)
SELECT `ID`, 2, -1, 118, 4922, 26441, `RewardXPDifficulty`, 86000, `Flags`, 61425, 1, 61424, 1, 61426, 1, 1171, 7, 2145390591,
`LogTitle`, `LogDescription`, `QuestDescription`, '', `QuestCompletionLog`, 43172, 1, `ObjectiveText1`, 0
FROM `cata_world`.`quest_template` WHERE `ID` = 26440;

DELETE FROM `quest_template_addon` WHERE `ID` IN (26255, 26440, 26441);
INSERT INTO `quest_template_addon` (`ID`, `PrevQuestID`) VALUES
(26255, 26247),
(26440, 28869),
(26441, 26440);

DELETE FROM `quest_offer_reward` WHERE `ID` = 26440;
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `RewardText`, `VerifiedBuild`)
SELECT `ID`, `Emote1`, `RewardText`, 0 FROM `cata_world`.`quest_offer_reward` WHERE `ID` = 26440;

DELETE FROM `quest_request_items` WHERE `ID` = 26440;
INSERT INTO `quest_request_items` (`ID`, `CompletionText`, `VerifiedBuild`)
SELECT `ID`, `CompletionText`, 0 FROM `cata_world`.`quest_request_items` WHERE `ID` = 26440;

-- Givers and takers. Mylra (44010) already takes the quest before 26255.
DELETE FROM `creature_queststarter` WHERE `quest` IN (26255, 26440, 26441);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(44010, 26255),
(49956, 26440),
(49956, 26441);

DELETE FROM `creature_questender` WHERE `quest` = 26440;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(49956, 26440);

-- The three rewards were empty shells (no item level, no stats). Values of the other item level 421 rewards of Deepholm.
UPDATE `item_template` SET `ItemLevel` = 421, `RequiredLevel` = 118, `bonding` = 1, `BuyPrice` = 480123, `SellPrice` = 96024, `armor` = 3080,
`stat_type1` = 4, `stat_value1` = 179, `stat_type2` = 7, `stat_value2` = 268, `stat_type3` = 32, `stat_value3` = 121, `stat_type4` = 36, `stat_value4` = 116,
`RequiredDisenchantSkill` = 475, `DisenchantID` = 3603 WHERE `entry` = 61424;
UPDATE `item_template` SET `ItemLevel` = 421, `RequiredLevel` = 118, `bonding` = 1, `BuyPrice` = 179823, `SellPrice` = 35964, `armor` = 760,
`stat_type1` = 5, `stat_value1` = 134, `stat_type2` = 7, `stat_value2` = 201, `stat_type3` = 32, `stat_value3` = 85, `stat_type4` = 36, `stat_value4` = 92,
`stat_type5` = 45, `stat_value5` = 164, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603 WHERE `entry` = 61425;
UPDATE `item_template` SET `ItemLevel` = 421, `RequiredLevel` = 118, `bonding` = 1, `BuyPrice` = 266517, `SellPrice` = 66629,
`stat_type1` = 3, `stat_value1` = 134, `stat_type2` = 7, `stat_value2` = 202, `stat_type3` = 32, `stat_value3` = 92, `stat_type4` = 31, `stat_value4` = 85,
`RequiredDisenchantSkill` = 475, `DisenchantID` = 3603 WHERE `entry` = 61426;

-- Marker at the crystals: whoever has the quest and comes within 20 yards gets the credit.
DELETE FROM `creature_template` WHERE `entry` = 43172;
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `speed_walk`, `speed_run`, `unit_class`, `unit_flags2`, `type`, `AIName`, `flags_extra`, `VerifiedBuild`) VALUES
(43172, 'Pebble Crystal Event Credit', 80, 80, 2, 35, 1, 1.14286, 1, 2048, 10, 'SmartAI', 128, 0);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 43172;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(43172, 0, 16480, 1, 1, 0);

DELETE FROM `smart_scripts` WHERE `entryorguid` = 43172 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(43172, 0, 0, 0, 10, 0, 100, 0, 2, 20, 10000, 10000, 1, 33, 43172, 7, 'Pebble Crystal Event Credit - player with quest 26440 within 20 yd - kill credit');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 43172 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(22, 1, 43172, 0, 0, 9, 0, 26440, 0, 0, 0, 'Pebble Crystal Event Credit: quest 26440 taken');

-- Pebble stood only near the basilisks and in the Crumbling Depths, 650 yards from the spires that 28869 names.
-- One now stands beside Berracite, where the quest before ends, and one at the crystals with the marker.
DELETE FROM `creature` WHERE `guid` BETWEEN 9809036 AND 9809038;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `curhealth`, `Comment`) VALUES
(9809036, 49956, 646, 1, 1, 1595, 1300, 29.4, 0.6, 300, 1, 'Deepholm 55: Pebble at the Shuddering Spires (28869, 26440)'),
(9809037, 49956, 646, 1, 1, 1202.19, 1523.81, 40.1, 4.9, 300, 1, 'Deepholm 55: Pebble at the crystals (26440, 26441)'),
(9809038, 43172, 646, 1, 1, 1202.19, 1523.81, 41.5, 0, 300, 1, 'Deepholm 55: marker 26440 at the crystals');

DELETE FROM `creature_text` WHERE `CreatureID` = 49956 AND `GroupID` IN (10, 11);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(49956, 10, 0, 'Pebble races in circles, clearly happy.', 16, 0, 100, 0, 0, 0, 0, 0, 'Pebble - 26440 turned in'),
(49956, 11, 0, 'Pebble bobbles around appreciatively.', 16, 0, 100, 0, 0, 0, 0, 0, 'Pebble - 26507 turned in');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 49956 AND `source_type` = 0 AND `id` IN (40, 41);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(49956, 0, 40, 0, 20, 0, 100, 0, 26440, 1, 10, 1, 'Pebble - quest 26440 turned in - say line'),
(49956, 0, 41, 0, 20, 0, 100, 0, 26507, 1, 11, 1, 'Pebble - quest 26507 turned in - say line');

-- Map markers.
UPDATE `quest_poi_points` SET `X` = 1595, `Y` = 1300 WHERE `QuestID` = 28869;

DELETE FROM `quest_poi` WHERE `QuestID` = 26440;
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `VerifiedBuild`) VALUES
(26440, 0, 0, 646, 640, 0, 0, 7, 0),
(26440, 1, -1, 646, 640, 0, 0, 7, 0);

DELETE FROM `quest_poi_points` WHERE `QuestID` = 26440;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(26440, 0, 0, 1202, 1524, 0),
(26440, 1, 0, 1202, 1524, 0);
