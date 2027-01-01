-- The Protectors of the Irontree Woods (Felwood, map 750, level 96): five closed quests open (2026-12-30)
--
-- Nature and Nurture (28229) -> Buzzers for Baby (28219) and Seeking Soil (28220) -> Singin' in the Sun (28222), and after The Last Protector (28224)
-- -> Rejoining the Forest (28228). Their givers were never placed, because in Cataclysm the protector follows the player through all of them.
-- Now a Seedling Protector stands on the hill beside the Sapling Protector, and a Flourishing Protector near the Withered Protector. Only the
-- three quests that lead a protector somewhere get a follower that its own player sees (script npc_irontree_protector).
--
-- * Nature and Nurture: the vial has no use spell in our client. It is filled by a click on the bucket at the moonwell and emptied by a click on the dry
--   ground on the hill.
-- * The Sapling Protector moves 7 yards, because the full-grown protector takes root on the top of the hill (own phase bit 512, only for players who led it there).
-- * Level, money and rewards like the other Felwood quests of the rebuilt map. The rewards of Cataclysm (level 48) are replaced by the mace, the
--   amulet and the ring of our ladder.
-- * The bees for Buzzers for Baby come back after 90 seconds instead of 5 minutes: 17 stand there and each player needs 10.
--
-- NEEDS THE PROGRAM WITH THE SCRIPT npc_irontree_protector. Run it shortly before the stop for that build, not earlier.
-- Together with it: 28220, 28222 and 28229 on Playerbots.DCLevelAreas.PointCreditQuests in the live playerbots.conf.
-- Can be run again. Undo: 09_felwood_protectors_revert.sql.

-- 1. Creatures
UPDATE `creature_template` SET `minlevel` = 100, `maxlevel` = 100, `exp` = 2, `ScriptName` = 'npc_irontree_protector' WHERE `entry` IN (3748032, 3748044);
UPDATE `creature_template` SET `ScriptName` = 'npc_irontree_protector' WHERE `entry` = 3748042;

DELETE FROM `creature_template` WHERE `entry` = 3748241;
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `detection_range`, `rank`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `family`, `type`, `AIName`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `RegenHealth`) VALUES
(3748241, 'Flourishing Protector', '', 100, 100, 2, 35, 2, 1, 1.14286, 20, 0, 1, 2000, 2000, 1, 1, 1, 768, 2048, 0, 4, '', 1, 1, 1, 1);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 3748241;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(3748241, 0, 29238, 1, 1, 0);

DELETE FROM `creature` WHERE `id` IN (3748032, 3748044, 3748241) AND `guid` IN (15862544, 15862545, 15862546);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(15862544, 3748032, 750, 4927, 4927, 1, 1, 6215.5, -1149.5, 380.12, 2.5, 120, 0, 0, 'Felwood: Seedling Protector on the Irontree Hill (DC)'),
(15862545, 3748044, 750, 4927, 4927, 1, 1, 6245, -1095, 369.96, 5.56, 120, 0, 0, 'Felwood: Flourishing Protector near the Withered Protector (DC)'),
(15862546, 3748241, 750, 4927, 4927, 1, 512, 6220.98, -1152.32, 383.26, 1.18682, 120, 0, 0, 'Felwood: Flourishing Protector rooted on the Irontree Hill (DC)');

UPDATE `creature` SET `position_x` = 6227, `position_y` = -1153.5, `position_z` = 380.8, `orientation` = 5.5 WHERE `id` = 3748042 AND `guid` = 9030010;
UPDATE `creature` SET `spawntimesecs` = 90 WHERE `id` = 3748038 AND `guid` IN (15830096, 15830097, 15830098, 15830099, 15830100, 15830101, 15830102, 15830103, 15830104, 15830105, 15830106, 15830107, 15830108, 15830109, 15830110, 15830111, 15830112);

DELETE FROM `creature_text` WHERE `CreatureID` = 3748044;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(3748044, 0, 0, 'Yes, this is the spot.', 12, 0, 100, 0, 0, 0, 0, 0, 'Flourishing Protector'),
(3748044, 1, 0, 'Farewell, $n...', 12, 0, 100, 0, 0, 0, 0, 0, 'Flourishing Protector');

DELETE FROM `dc_quest_phase` WHERE `map` = 750 AND `phase_mask` = 512 AND `quest` = 28228;
INSERT INTO `dc_quest_phase` (`map`, `phase_mask`, `quest`, `quest_status_mask`, `quest2`, `quest2_status_mask`, `team`, `areas`, `comment`) VALUES
(750, 512, 28228, 66, 0, 0, 0, '4927', 'Felwood: the Flourishing Protector rooted on the Irontree Hill after Rejoining the Forest');

-- 2. Objects
DELETE FROM `gameobject_template` WHERE `entry` IN (3906963, 3906966, 3906967, 3907063);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `AIName`, `ScriptName`) VALUES
(3906963, 5, 49, 'Rich Irontree Soil', 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', ''),
(3906966, 10, 239, 'Whisperwind Moonwell Water', 1, 43, 28229, 0, 3000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartGameObjectAI', ''),
(3906967, 10, 49, 'Dry Ground', 1, 43, 28229, 0, 3000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartGameObjectAI', ''),
(3907063, 5, 5431, 'Shaft of Sunlight', 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '');

DELETE FROM `gameobject` WHERE `id` IN (3906963, 3906966, 3906967, 3907063) AND `guid` IN (15862734, 15862735, 15862736, 15862737, 15862738, 15862739, 15862740, 15862741, 15862742, 15862743, 15862744, 15862745, 15862746, 15862747, 15862748, 15862749, 15862750, 15862751, 15862752, 15862753, 15862754, 15862755);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(15862734, 3906966, 750, 4927, 4927, 1, 1, 6098.5, -862.5, 412.0, 0.0, 0, 0, 0.000000, 1.000000, 120, 255, 1, 'Felwood: Whisperwind Moonwell Water (DC)'),
(15862735, 3906967, 750, 4927, 4927, 1, 1, 6221.5, -1158.0, 381.47, 0.0, 0, 0, 0.000000, 1.000000, 120, 255, 1, 'Felwood: Dry Ground on the Irontree Hill (DC)'),
(15862736, 3906963, 750, 4927, 4927, 1, 1, 5976.07, -1118.98, 380.205, 0.0, 0, 0, 0.000000, 1.000000, 120, 255, 1, 'Felwood: Rich Irontree Soil (DC)'),
(15862737, 3906963, 750, 4927, 4927, 1, 1, 5997.8, -1194.58, 376.645, 0.0, 0, 0, 0.000000, 1.000000, 120, 255, 1, 'Felwood: Rich Irontree Soil (DC)'),
(15862738, 3906963, 750, 4927, 4927, 1, 1, 6016.95, -1233.57, 376.616, 0.0, 0, 0, 0.000000, 1.000000, 120, 255, 1, 'Felwood: Rich Irontree Soil (DC)'),
(15862739, 3906963, 750, 4927, 4927, 1, 1, 6057.64, -1129.74, 380.679, 0.0, 0, 0, 0.000000, 1.000000, 120, 255, 1, 'Felwood: Rich Irontree Soil (DC)'),
(15862740, 3906963, 750, 4927, 4927, 1, 1, 6065.7, -1195.44, 376.086, 0.0, 0, 0, 0.000000, 1.000000, 120, 255, 1, 'Felwood: Rich Irontree Soil (DC)'),
(15862741, 3906963, 750, 4927, 4927, 1, 1, 6072.9, -1090.45, 382.295, 0.0, 0, 0, 0.000000, 1.000000, 120, 255, 1, 'Felwood: Rich Irontree Soil (DC)'),
(15862742, 3906963, 750, 4927, 4927, 1, 1, 6099.55, -1155.86, 373.044, 0.0, 0, 0, 0.000000, 1.000000, 120, 255, 1, 'Felwood: Rich Irontree Soil (DC)'),
(15862743, 3906963, 750, 4927, 4927, 1, 1, 6104.25, -1247.72, 375.481, 0.0, 0, 0, 0.000000, 1.000000, 120, 255, 1, 'Felwood: Rich Irontree Soil (DC)'),
(15862744, 3906963, 750, 4927, 4927, 1, 1, 6123.02, -1113.98, 376.876, 0.0, 0, 0, 0.000000, 1.000000, 120, 255, 1, 'Felwood: Rich Irontree Soil (DC)'),
(15862745, 3907063, 750, 4927, 4927, 1, 1, 6173.76, -1373.54, 385.671, 5.46288, 0, 0, 0.398749, -0.917060, 120, 255, 1, 'Felwood: Shaft of Sunlight (DC)'),
(15862746, 3907063, 750, 4927, 4927, 1, 1, 6211.91, -1290.37, 374.419, 2.77507, 0, 0, 0.983255, 0.182237, 120, 255, 1, 'Felwood: Shaft of Sunlight (DC)'),
(15862747, 3907063, 750, 4927, 4927, 1, 1, 6232.03, -1361.31, 376.999, 3.47321, 0, 0, 0.986285, -0.165050, 120, 255, 1, 'Felwood: Shaft of Sunlight (DC)'),
(15862748, 3907063, 750, 4927, 4927, 1, 1, 6272.73, -1341.75, 371.245, 2.77507, 0, 0, 0.983255, 0.182237, 120, 255, 1, 'Felwood: Shaft of Sunlight (DC)'),
(15862749, 3907063, 750, 4927, 4927, 1, 1, 6282.77, -1123.01, 371.131, 2.05949, 0, 0, 0.857168, 0.515037, 120, 255, 1, 'Felwood: Shaft of Sunlight (DC)'),
(15862750, 3907063, 750, 4927, 4927, 1, 1, 6287.6, -1369.11, 370.53, 2.79252, 0, 0, 0.984807, 0.173652, 120, 255, 1, 'Felwood: Shaft of Sunlight (DC)'),
(15862751, 3907063, 750, 4927, 4927, 1, 1, 6342.94, -1256.97, 374.217, 2.05949, 0, 0, 0.857168, 0.515037, 120, 255, 1, 'Felwood: Shaft of Sunlight (DC)'),
(15862752, 3907063, 750, 4927, 4927, 1, 1, 6369.22, -1327.92, 375.717, 2.49582, 0, 0, 0.948324, 0.317305, 120, 255, 1, 'Felwood: Shaft of Sunlight (DC)'),
(15862753, 3907063, 750, 4927, 4927, 1, 1, 6393.17, -1155.77, 387.513, 1.01229, 0, 0, 0.484809, 0.874620, 120, 255, 1, 'Felwood: Shaft of Sunlight (DC)'),
(15862754, 3907063, 750, 4927, 4927, 1, 1, 6416.35, -1307.89, 380.111, 2.74016, 0, 0, 0.979924, 0.199371, 120, 255, 1, 'Felwood: Shaft of Sunlight (DC)'),
(15862755, 3907063, 750, 4927, 4927, 1, 1, 6456.61, -1182.84, 401.868, 2.72271, 0, 0, 0.978147, 0.207913, 120, 255, 1, 'Felwood: Shaft of Sunlight (DC)');

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (3906966, 3906967) AND `source_type` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3906966, 1, 0, 1, 64, 0, 100, 0, 1, 0, 0, 0, 0, 0, 56, 63387, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Whisperwind Moonwell Water - On Click - Give Whisperwind Moonwell Water'),
(3906966, 1, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 57, 63332, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Whisperwind Moonwell Water - Linked - Take Empty Moonwell Vial'),
(3906967, 1, 0, 1, 64, 0, 100, 0, 1, 0, 0, 0, 0, 0, 57, 63387, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Dry Ground - On Click - Take Whisperwind Moonwell Water'),
(3906967, 1, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3748077, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Dry Ground - Linked - Credit (quest 28229)');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` IN (3906966, 3906967) AND `SourceId` = 1;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 3906966, 1, 0, 2, 0, 63387, 1, 0, 1, 0, 0, '', 'Whisperwind Moonwell Water - only without the filled vial'),
(22, 1, 3906967, 1, 0, 2, 0, 63387, 1, 0, 0, 0, 0, '', 'Dry Ground - only with the filled vial');

-- 3. Quests
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 96, `AllowableRaces` = 2145390591, `RewardNextQuest` = 0, `RewardItem1` = 400000, `RewardAmount1` = 4 WHERE `ID` IN (28219, 28220, 28222, 28228, 28229);
UPDATE `quest_template` SET `RewardMoney` = 90900 WHERE `ID` IN (28219, 28220, 28222);
UPDATE `quest_template` SET `RewardMoney` = 68180, `RewardSpell` = 0 WHERE `ID` = 28229;
UPDATE `quest_template` SET `RewardMoney` = 113620, `Flags` = `Flags` & ~65536, `RewardChoiceItemID1` = 503306, `RewardChoiceItemID2` = 503340, `RewardChoiceItemID3` = 503339 WHERE `ID` = 28228;
UPDATE `quest_template_addon` SET `ExclusiveGroup` = 0 WHERE `ID` IN (28219, 28220);
UPDATE `quest_template_addon` SET `ExclusiveGroup` = 0, `NextQuestID` = 0, `PrevQuestID` = 28220 WHERE `ID` = 28222;
UPDATE `quest_template_addon` SET `SpecialFlags` = 2 WHERE `ID` = 28228;

DELETE FROM `creature_queststarter` WHERE `quest` = 28222;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(3748042, 28222);

DELETE FROM `creature_questender` WHERE `id` IN (3748032, 3748044, 3748241) AND `quest` IN (28224, 28228, 28229);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(3748032, 28229),
(3748044, 28224),
(3748241, 28228);

DELETE FROM `quest_poi` WHERE `QuestID` IN (28219, 28220, 28222, 28229) AND `id` = 1;
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `VerifiedBuild`) VALUES
(28219, 1, -1, 750, 1257, 0, 0, 1, 0),
(28220, 1, -1, 750, 1257, 0, 0, 1, 0),
(28222, 1, -1, 750, 1257, 0, 0, 1, 0),
(28229, 1, -1, 750, 1257, 0, 0, 1, 0);

DELETE FROM `quest_poi_points` WHERE `QuestID` IN (28219, 28220, 28222, 28229) AND `Idx1` = 1;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(28219, 1, 0, 6221, -1152, 0),
(28220, 1, 0, 6221, -1152, 0),
(28222, 1, 0, 6221, -1152, 0),
(28229, 1, 0, 6221, -1152, 0);
