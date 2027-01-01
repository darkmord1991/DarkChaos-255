-- Map 750 (Felwood, Winterspring, Hyjal) and map 752: quests that could not be started or not be handed in.
-- Found by the check of 2026-12-30. Run once on acore_world, then restart the server.
-- Undo: 17_felwood_winterspring_hyjal_750_752_revert.sql
--
-- Felwood: the Totem of Ruumbo gives Ruumbo Demands Honey, Ruumbo Demands Justice and Dance for Ruumbo!; 26 beehives.
-- Winterspring: Falling to Corruption (Donova Snowden -> Deadwood Cauldron) and Mystery Goo (back to her).
-- Hyjal: Get Me Outta Here! - Kristoff follows the player to the exit of Gar'gol's Hovel.
-- Items that start a quest: ten quests that dropped here but had nobody who took them now end at the characters of these maps.

-- ---------------------------------------------------------------------------
-- Felwood: the Totem of Ruumbo
-- ---------------------------------------------------------------------------
-- 27989 Ruumbo Demands Honey
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 93, `RewardMoney` = 90900, `RewardMoneyDifficulty` = 0, `RewardItem1` = 400000, `RewardAmount1` = 4, `LogDescription` = 'Collect 10 Deadwood Honey Globs from the hives in Deadwood Village.' WHERE `ID` = 27989;
-- 27994 Ruumbo Demands Justice
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 93, `RewardMoney` = 90900, `RewardMoneyDifficulty` = 0, `RewardItem1` = 400000, `RewardAmount1` = 4 WHERE `ID` = 27994;
-- 27995 Dance for Ruumbo!
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 93, `RewardMoney` = 90900, `RewardMoneyDifficulty` = 0, `RewardChoiceItemID1` = 0, `RewardChoiceItemQuantity1` = 0, `RewardChoiceItemID2` = 0, `RewardChoiceItemQuantity2` = 0, `RewardChoiceItemID3` = 0, `RewardChoiceItemQuantity3` = 0, `RewardChoiceItemID4` = 0, `RewardChoiceItemQuantity4` = 0, `RewardItem1` = 400000, `RewardAmount1` = 4, `LogDescription` = 'You danced for Ruumbo, and heard giggling behind the totem. Tell Grazle what you found out.' WHERE `ID` = 27995;
-- every furbolg of Deadwood Village counts for Ruumbo Demands Justice
UPDATE `creature_template` SET `KillCredit1` = 3747329 WHERE `entry` = 3707153;
UPDATE `creature_template` SET `KillCredit1` = 3747329 WHERE `entry` = 3707154;
UPDATE `creature_template` SET `KillCredit1` = 3747329 WHERE `entry` = 3707155;
UPDATE `gameobject_template` SET `AIName` = 'SmartGameObjectAI' WHERE `entry` = 3906585;

-- ---------------------------------------------------------------------------
-- Winterspring: Winterfall Firewater, Falling to Corruption, Mystery Goo, The Final Piece
-- ---------------------------------------------------------------------------
-- 105084 Falling to Corruption
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 101, `RewardMoney` = 73910, `RewardItem1` = 400000, `RewardAmount1` = 6, `RewardNextQuest` = 105085 WHERE `ID` = 105084;
UPDATE `quest_template_addon` SET `PrevQuestID` = 5083 WHERE `ID` = 105084;
-- 105085 Mystery Goo
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 101, `RewardMoney` = 73910, `RewardItem1` = 400000, `RewardAmount1` = 6, `RewardNextQuest` = 105086 WHERE `ID` = 105085;
-- the log of High Chief Winterfall starts quest 5123; on this map the quest before it has another number
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` = 5123;

-- ---------------------------------------------------------------------------
-- Hyjal: Get Me Outta Here!
-- ---------------------------------------------------------------------------
-- 25332 Get Me Outta Here!
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 110, `RewardMoney` = 108450, `RewardChoiceItemID1` = 0, `RewardChoiceItemQuantity1` = 0, `RewardChoiceItemID2` = 0, `RewardChoiceItemQuantity2` = 0, `RewardChoiceItemID3` = 0, `RewardChoiceItemQuantity3` = 0, `RewardItem1` = 400000, `RewardAmount1` = 10, `RequiredNpcOrGo1` = 3639640, `LogDescription` = 'Lead Kristoff out of Gar''gol''s Hovel. He follows you.' WHERE `ID` = 25332;
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 3639640;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` = 9030006;

-- ---------------------------------------------------------------------------
-- Characters
-- ---------------------------------------------------------------------------
DELETE FROM `creature_template` WHERE `entry` = 3939640;
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`,
  `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`,
  `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`,
  `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`,
  `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`,
  `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`,
  `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`,
  `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(3939640, 0, 0, 0, 0, 0, 'Gar''gol''s Hovel Exit', '', '', 0, 60, 60, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 2000, 2000, 1.0, 1.0, 1, 33554688, 2048, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 128, '', NULL);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 3939640;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(3939640, 0, 11686, 1, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 3639640;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Probability`, `comment`) VALUES
(3639640, 0, 0, 'Good! Make a break for the exit, and I''ll follow.', 12, 100, 'Kristoff Manheim'),
(3639640, 1, 0, 'Fresh air! Tell Royce I made it. I know my way from here.', 12, 100, 'Kristoff Manheim');

-- ---------------------------------------------------------------------------
-- Objects
-- ---------------------------------------------------------------------------
DELETE FROM `gameobject_template` WHERE `entry` = 3901091;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`,
  `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`,
  `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `AIName`) VALUES
(3901091, 3, 7926, 'Deadwood Beehive', 1, 43, 3901091, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '');

-- ---------------------------------------------------------------------------
-- What they do
-- ---------------------------------------------------------------------------
DELETE FROM `smart_scripts` WHERE (`entryorguid`, `source_type`, `id`) IN (
  (3639640, 0, 0), (3639640, 0, 1), (3639640, 0, 2),
  (3639640, 0, 3), (3639640, 0, 4), (3639640, 0, 5),
  (3639640, 0, 6), (3639640, 0, 7), (3639640, 0, 8),
  (3639640, 0, 9), (3906585, 1, 0), (3906585, 1, 1));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`,
  `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`,
  `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`,
  `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`,
  `target_z`, `target_o`, `comment`) VALUES
(3906585, 1, 0, 1, 19, 0, 100, 0, 27995, 0, 0, 0, 0, 0, 5, 94, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Totem of Ruumbo - On Quest Accepted - Player Dances'),
(3906585, 1, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3747555, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Totem of Ruumbo - Linked - Quest Credit'),
(3639640, 0, 0, 1, 19, 0, 100, 0, 25332, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 16, 0, 0, 0, 0, 0, 0, 0, 0, 'Kristoff Manheim - On Quest Accepted - Remember The Party'),
(3639640, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 29, 2, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Kristoff Manheim - Linked - Follow'),
(3639640, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kristoff Manheim - Linked - Set Phase 1'),
(3639640, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 83, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kristoff Manheim - Linked - No Quest For Others Meanwhile'),
(3639640, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 67, 1, 600000, 600000, 0, 0, 100, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kristoff Manheim - Linked - Start Timer 10 Minutes'),
(3639640, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kristoff Manheim - Linked - Say Line 0'),
(3639640, 0, 6, 7, 75, 1, 100, 1, 0, 3939640, 18, 1000, 0, 0, 33, 3639640, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Kristoff Manheim - Near The Exit - Quest Credit (No Repeat)'),
(3639640, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kristoff Manheim - Linked - Say Line 1'),
(3639640, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 4000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kristoff Manheim - Linked - Despawn'),
(3639640, 0, 9, 0, 59, 0, 100, 0, 1, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kristoff Manheim - On Timer - Despawn');

-- ---------------------------------------------------------------------------
-- Loot
-- ---------------------------------------------------------------------------
DELETE FROM `gameobject_loot_template` WHERE (`Entry`, `Item`) IN ((3901091, 62820));
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`,
  `Comment`) VALUES
(3901091, 62820, 0, 100, 1, 1, 0, 1, 2, 'Deadwood Honey Glob');

-- ---------------------------------------------------------------------------
-- Places
-- ---------------------------------------------------------------------------
DELETE FROM `creature` WHERE `guid` = 16480100 AND `id` IN (3939640);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`,
  `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(16480100, 3939640, 750, 4923, 4923, 1, 1, 0, 5174, -2099, 1280.74, 0, 300, 0, 0, 'Gar''gol''s Hovel Exit');
DELETE FROM `gameobject` WHERE `guid` IN (
  16480060, 16480061, 16480062, 16480063, 16480064, 16480065, 16480066, 16480067, 16480068,
  16480069, 16480070, 16480071, 16480072, 16480073, 16480074, 16480075, 16480076, 16480077,
  16480078, 16480079, 16480080, 16480081, 16480082, 16480083, 16480084, 16480085) AND `id` IN (3901091);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`,
  `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`,
  `Comment`) VALUES
(16480060, 3901091, 750, 4927, 4927, 1, 1, 3509.32, -1125.78, 225.45, 4.57, 0, 0, 0.75562, -0.65502, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480061, 3901091, 750, 4927, 4927, 1, 1, 3509.89, -1140.11, 225.48, 4.57, 0, 0, 0.75562, -0.65502, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480062, 3901091, 750, 4927, 4927, 1, 1, 3532.39, -1096.94, 225.45, 4.57, 0, 0, 0.75562, -0.65502, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480063, 3901091, 750, 4927, 4927, 1, 1, 3544.88, -1171.89, 225.23, 4.57, 0, 0, 0.75562, -0.65502, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480064, 3901091, 750, 4927, 4927, 1, 1, 3551.04, -1133.35, 221.16, 0.99, 0, 0, 0.47503, 0.87997, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480065, 3901091, 750, 4927, 4927, 1, 1, 3566.53, -1177.27, 220.35, 1.38, 0, 0, 0.63654, 0.77125, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480066, 3901091, 750, 4927, 4927, 1, 1, 3578.83, -1022.38, 226.51, 6.25, 0, 0, 0.01659, -0.99986, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480067, 3901091, 750, 4927, 4927, 1, 1, 3609.76, -1129.07, 210.79, 4.57, 0, 0, 0.75562, -0.65502, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480068, 3901091, 750, 4927, 4927, 1, 1, 3623.04, -1199.54, 214.74, 4.57, 0, 0, 0.75562, -0.65502, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480069, 3901091, 750, 4927, 4927, 1, 1, 3628.59, -1165.05, 210.51, 4.57, 0, 0, 0.75562, -0.65502, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480070, 3901091, 750, 4927, 4927, 1, 1, 3655.07, -1161.52, 208.64, 4.57, 0, 0, 0.75562, -0.65502, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480071, 3901091, 750, 4927, 4927, 1, 1, 3675.35, -1046.83, 221.62, 2.27, 0, 0, 0.90653, 0.42213, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480072, 3901091, 750, 4927, 4927, 1, 1, 3698.52, -1157.71, 207.04, 4.57, 0, 0, 0.75562, -0.65502, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480073, 3901091, 750, 4927, 4927, 1, 1, 3705.8, -1122.83, 208.16, 5.55, 0, 0, 0.35844, -0.93355, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480074, 3901091, 750, 4927, 4927, 1, 1, 3742.51, -1215.9, 209.41, 4.57, 0, 0, 0.75562, -0.65502, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480075, 3901091, 750, 4927, 4927, 1, 1, 3743.15, -977.79, 242.43, 5.06, 0, 0, 0.57417, -0.81873, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480076, 3901091, 750, 4927, 4927, 1, 1, 3749.3, -1155.93, 209.85, 3.56, 0, 0, 0.9782, -0.20768, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480077, 3901091, 750, 4927, 4927, 1, 1, 3751.57, -1180.28, 210.0, 4.57, 0, 0, 0.75562, -0.65502, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480078, 3901091, 750, 4927, 4927, 1, 1, 3752.38, -1228.95, 208.88, 4.57, 0, 0, 0.75562, -0.65502, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480079, 3901091, 750, 4927, 4927, 1, 1, 3774.45, -1071.03, 228.13, 3.47, 0, 0, 0.98655, -0.16347, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480080, 3901091, 750, 4927, 4927, 1, 1, 3800.44, -1279.14, 207.3, 4.57, 0, 0, 0.75562, -0.65502, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480081, 3901091, 750, 4927, 4927, 1, 1, 3803.65, -1174.37, 232.29, 4.57, 0, 0, 0.75562, -0.65502, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480082, 3901091, 750, 4927, 4927, 1, 1, 3803.79, -1157.46, 236.66, 4.57, 0, 0, 0.75562, -0.65502, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480083, 3901091, 750, 4927, 4927, 1, 1, 3817.15, -1132.2, 237.58, 4.57, 0, 0, 0.75562, -0.65502, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480084, 3901091, 750, 4927, 4927, 1, 1, 3825.08, -1147.09, 237.75, 4.57, 0, 0, 0.75562, -0.65502, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey'),
(16480085, 3901091, 750, 4927, 4927, 1, 1, 3834.54, -1305.67, 208.24, 4.57, 0, 0, 0.75562, -0.65502, 60, 255, 1, 'Deadwood Beehive, Ruumbo Demands Honey');

-- ---------------------------------------------------------------------------
-- Who gives and who takes
-- ---------------------------------------------------------------------------
DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN (
  (3639640, 25332), (3709298, 105084));
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(3709298, 105084),
(3639640, 25332);
DELETE FROM `creature_questender` WHERE (`id`, `quest`) IN (
  (3709116, 939), (3709298, 5083), (3709298, 5123),
  (3711558, 8470), (3711558, 8471), (3711832, 8446),
  (3712736, 6564), (4207784, 351), (4207882, 2876),
  (4209270, 3884));
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(3709298, 5083),
(3709298, 5123),
(3711558, 8470),
(3711558, 8471),
(3709116, 939),
(3711832, 8446),
(3712736, 6564),
(4207784, 351),
(4207882, 2876),
(4209270, 3884);
DELETE FROM `gameobject_queststarter` WHERE (`id`, `quest`) IN (
  (3906585, 27989), (3906585, 27994), (3906585, 27995),
  (4076091, 105085));
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES
(3906585, 27989),
(3906585, 27994),
(3906585, 27995),
(4076091, 105085);
DELETE FROM `gameobject_questender` WHERE (`id`, `quest`) IN (
  (3906585, 27989), (3906585, 27994), (4076091, 105084));
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES
(3906585, 27989),
(3906585, 27994),
(4076091, 105084);

-- ---------------------------------------------------------------------------
-- Texts and marks on the map
-- ---------------------------------------------------------------------------
DELETE FROM `quest_poi` WHERE (`QuestID`, `id`) IN (
  (351, 1), (939, 6), (2876, 1),
  (3884, 1), (5083, 1), (5123, 2),
  (6564, 1), (8446, 1), (8470, 1),
  (8471, 1));
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`) VALUES
(5083, 1, -1, 750, 1256, 0, 0, 1),
(5123, 2, -1, 750, 1256, 0, 0, 1),
(8470, 1, -1, 750, 1257, 0, 0, 1),
(8471, 1, -1, 750, 1257, 0, 0, 1),
(939, 6, -1, 750, 1257, 0, 0, 1),
(8446, 1, -1, 750, 1258, 0, 0, 1),
(6564, 1, -1, 750, 1261, 0, 0, 1),
(351, 1, -1, 752, 1296, 0, 0, 1),
(2876, 1, -1, 752, 1296, 0, 0, 1),
(3884, 1, -1, 752, 1297, 0, 0, 1);
DELETE FROM `quest_poi_points` WHERE (`QuestID`, `Idx1`, `Idx2`) IN (
  (351, 1, 0), (939, 6, 0), (2876, 1, 0),
  (3884, 1, 0), (5083, 1, 0), (5123, 2, 0),
  (6564, 1, 0), (8446, 1, 0), (8470, 1, 0),
  (8471, 1, 0));
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`) VALUES
(5083, 1, 0, 6396, -2537),
(5123, 2, 0, 6396, -2537),
(8470, 1, 0, 7000, -2124),
(8471, 1, 0, 7000, -2124),
(939, 6, 0, 4009, -1311),
(8446, 1, 0, 7848, -2216),
(6564, 1, 0, 3355, 1033),
(351, 1, 0, -8852, -4375),
(2876, 1, 0, -6974, -4846),
(3884, 1, 0, -7502, -1505);
