-- Quests that nobody offered (12-28)
--
-- Giver, taker and targets of these quests stand on our maps, but the row that offers the quest was missing. Some of them still had
-- the levels of the old zones. Found while comparing with SkyFire's open repairs.
--   Western Plaguelands (751): Uther's Blessing 27169, The Abandoned Crypt 27170, Ambushed! 27171, The Writhing Haunt 27172 for the
--     Alliance; Victory, For Now 26926 and Strange New Faces 26979 for the Horde; An Audience with the Highlord 27002 for both.
--   Silverpine -> Hillsbrad (751): Empire of Dirt 27746. Plaguelands -> Badlands (753): Fuselight, Ho! 27762.
--   Badlands (753): The Titans' Trove 27912 / 27913. Twilight Highlands (753): Just You and Garona 27638.
--   Felwood (750): The Demon Prince 28129, Twin Temptresses 28131, Shadow Lord Fel'dan 28153, Fire in the Hole! 28368.
--   Hyjal (750): Into the Maw! 25617 / 25618, Good News... and Bad News 29066, The Protectors of Hyjal 29128, and the way into the
--     Molten Front: Guardians of Hyjal 29387 / 29388, which until now only a board in Brill offered, to the Horde.
--   Un'Goro (752): Here Lies Dadanga 24702 with 134 Bloodpetal Sprouts in the crater.
-- Agility Training: Run Like Hell! 25499 (Hyjal) could be accepted but not finished: the spell that starts the trainer and the one
-- that gives the credit after a minute were missing.
-- Also: Thassarian in Andorhal can no longer be attacked, like Koltira; four Risen in Hillsbrad stood under the ground; the
-- invisible mount 4148009 was visible for half of the players.
-- Active from the next server start. Undo: 04_unoffered_quests_revert.sql

-- 1. Levels, money and races of quests that still had their old values
UPDATE `quest_template` SET `MinLevel` = 146, `QuestLevel` = -1, `RewardMoney` = 101590, `AllowableRaces` = 908069965 WHERE `ID` = 27169;
UPDATE `quest_template` SET `MinLevel` = 146, `QuestLevel` = -1, `RewardMoney` = 67720, `AllowableRaces` = 908069965 WHERE `ID` = 27170;
UPDATE `quest_template` SET `MinLevel` = 146, `QuestLevel` = -1, `RewardMoney` = 169310, `AllowableRaces` = 908069965 WHERE `ID` = 27171;
UPDATE `quest_template` SET `AllowableRaces` = 908069965 WHERE `ID` = 27172;
UPDATE `quest_template` SET `MinLevel` = 146, `QuestLevel` = -1, `RewardMoney` = 13540, `AllowableRaces` = 1237320626 WHERE `ID` = 26926;
UPDATE `quest_template` SET `MinLevel` = 146, `QuestLevel` = -1, `RewardMoney` = 67720, `AllowableRaces` = 1237320626 WHERE `ID` = 26979;
UPDATE `quest_template` SET `MinLevel` = 173 WHERE `ID` = 27762;
UPDATE `quest_template` SET `MinLevel` = 93, `QuestLevel` = -1, `RewardMoney` = 90900, `AllowableRaces` = 2145390591 WHERE `ID` = 28129;
UPDATE `quest_template` SET `MinLevel` = 93, `QuestLevel` = -1, `RewardMoney` = 90900, `AllowableRaces` = 2145390591 WHERE `ID` = 28131;
UPDATE `quest_template` SET `MinLevel` = 93, `QuestLevel` = -1, `RewardMoney` = 90900, `AllowableRaces` = 2145390591 WHERE `ID` = 28153;
UPDATE `quest_template` SET `MinLevel` = 93, `QuestLevel` = -1, `RewardMoney` = 113620, `AllowableRaces` = 2145390591 WHERE `ID` = 28368;
UPDATE `quest_template` SET `MinLevel` = 124, `QuestLevel` = -1 WHERE `ID` = 29128;
UPDATE `quest_template` SET `MinLevel` = 110, `QuestLevel` = -1, `AllowableRaces` = 908069965 WHERE `ID` = 29387;
UPDATE `quest_template` SET `MinLevel` = 110, `QuestLevel` = -1, `AllowableRaces` = 1237320626 WHERE `ID` = 29388;

-- 2. Order
UPDATE `quest_template_addon` SET `PrevQuestID` = 26935 WHERE `ID` = 27002;
UPDATE `quest_template_addon` SET `PrevQuestID` = 27601 WHERE `ID` = 27746;
UPDATE `quest_template_addon` SET `PrevQuestID` = 26925 WHERE `ID` = 26926;
UPDATE `quest_template_addon` SET `PrevQuestID` = 26926 WHERE `ID` = 26979;

-- 3. Givers and takers
DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN ((3610838, 27169), (3601854, 27170), (3610838, 27172), (3611616, 27002), (3644452, 26926), (4110837, 26979));
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES (3610838, 27169), (3601854, 27170), (3610838, 27172), (3611616, 27002), (3644452, 26926), (4110837, 26979);
DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN ((4146124, 27746), (3648704, 27762), (45665, 27638), (3751664, 28129), (3751664, 28131), (3751664, 28153));
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES (4146124, 27746), (3648704, 27762), (45665, 27638), (3751664, 28129), (3751664, 28131), (3751664, 28153);
DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN ((3748127, 28368), (3739622, 25617), (3739627, 25618), (3639928, 29066), (7353073, 29128), (3652669, 29387));
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES (3748127, 28368), (3739622, 25617), (3739627, 25618), (3639928, 29066), (7353073, 29128), (3652669, 29387);
DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN ((3652669, 29388));
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES (3652669, 29388);
DELETE FROM `creature_questender` WHERE (`id`, `quest`) IN ((3601854, 27169), (3610838, 27171), (46650, 27762), (3751664, 28129), (3751664, 28131), (3751664, 28153));
INSERT INTO `creature_questender` (`id`, `quest`) VALUES (3601854, 27169), (3610838, 27171), (46650, 27762), (3751664, 28129), (3751664, 28131), (3751664, 28153);
DELETE FROM `gameobject_queststarter` WHERE (`id`, `quest`) IN ((3805258, 27171), (3907104, 28368), (202135, 24702), (206335, 27912), (206336, 27912), (206335, 27913));
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES (3805258, 27171), (3907104, 28368), (202135, 24702), (206335, 27912), (206336, 27912), (206335, 27913);
DELETE FROM `gameobject_queststarter` WHERE (`id`, `quest`) IN ((206336, 27913));
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES (206336, 27913);

-- 4. Uther's Blessing: the tribute has no spell in this client, so stepping in front of the statue gives the credit
UPDATE `creature_template` SET `AIName` = 'SmartAI', `faction` = 35, `unit_flags` = 33555202 WHERE `entry` = 45194;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45194 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
(45194, 0, 0, 0, 10, 0, 100, 0, 2, 10, 3000, 3000, 1, 33, 45194, 0, 7, 'Uther''s Blessing Credit - Player in front of the statue - Credit');
DELETE FROM `creature` WHERE `guid` = 15862540 AND `id` = 45194;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(15862540, 45194, 751, 4932, 4932, 1, 1, 976.3, -1823.4, 80.5, 2.46, 120, 0, 0, 'Western Plaguelands: Uther''s Blessing (DC)');

-- 5. Fire in the Hole!: Grolvitar the Everburning was missing
UPDATE `creature_template` SET `minlevel` = 106, `maxlevel` = 106, `exp` = 2, `DamageModifier` = 1.6, `mingold` = 10600, `maxgold` = 19080, `AIName` = 'SmartAI' WHERE `entry` = 3748352;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3748352 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
(3748352, 0, 0, 0, 0, 0, 100, 0, 2000, 4500, 12000, 15000, 0, 11, 13729, 0, 2, 'Grolvitar the Everburning - In Combat - Cast ''Flame Shock''');
DELETE FROM `creature` WHERE `guid` = 15862541 AND `id` = 3748352;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(15862541, 3748352, 750, 4927, 4927, 1, 1, 6335.31, -1578.19, 445.2, 1.17, 120, 0, 0, 'Felwood: Fire in the Hole! (DC)');

-- 6. Agility Training: Run Like Hell!
UPDATE `quest_template_addon` SET `SourceSpellID` = 75397 WHERE `ID` = 25499;
DELETE FROM `spell_dbc` WHERE `ID` = 75398;
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `CastingTimeIndex`, `RangeIndex`, `EquippedItemClass`, `Effect_1`, `EffectMiscValue_1`, `ImplicitTargetA_1`, `SchoolMask`, `Name_Lang_enUS`, `Name_Lang_Mask`) VALUES
(75398, 536871296, 1, 1, -1, 90, 40440, 1, 1, 'Agility Training Credit', 16712190);

-- 7. Here Lies Dadanga: Bloodpetal Sprouts in Un'Goro (places of the 5.4.8 data)
DELETE FROM `gameobject` WHERE `guid` BETWEEN 15862600 AND 15862733 AND `id` = 164958;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(15862600, 164958, 752, 16882, 16882, 1, 1, -6314.0, -1150.0, -269.48, 0.000, 0, 0, 0.0000, 1.0000, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862601, 164958, 752, 16882, 16882, 1, 1, -6511.0, -1515.0, -270.39, 2.400, 0, 0, 0.9320, 0.3624, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862602, 164958, 752, 16882, 16882, 1, 1, -7013.0, -1117.0, -269.25, 4.800, 0, 0, 0.6755, -0.7374, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862603, 164958, 752, 16882, 16882, 1, 1, -6777.0, -1924.0, -269.78, 0.917, 0, 0, 0.4426, 0.8967, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862604, 164958, 752, 16882, 16882, 1, 1, -6413.0, -1682.0, -270.47, 3.317, 0, 0, 0.9962, -0.0875, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862605, 164958, 752, 16882, 16882, 1, 1, -6347.0, -1050.0, -269.64, 5.717, 0, 0, 0.2794, -0.9602, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862606, 164958, 752, 16882, 16882, 1, 1, -7648.0, -726.0, -265.36, 1.834, 0, 0, 0.7937, 0.6083, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862607, 164958, 752, 16882, 16882, 1, 1, -6990.0, -1834.0, -272.41, 4.234, 0, 0, 0.8546, -0.5193, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862608, 164958, 752, 16882, 16882, 1, 1, -7622.0, -495.0, -270.62, 0.351, 0, 0, 0.1745, 0.9847, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862609, 164958, 752, 16882, 16882, 1, 1, -7338.0, -425.0, -271.7, 2.751, 0, 0, 0.9810, 0.1942, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862610, 164958, 752, 16882, 16882, 1, 1, -7059.0, -2202.0, -271.14, 5.151, 0, 0, 0.5365, -0.8439, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862611, 164958, 752, 16882, 16882, 1, 1, -6746.0, -574.0, -272.19, 1.268, 0, 0, 0.5922, 0.8058, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862612, 164958, 752, 16882, 16882, 1, 1, -6485.0, -1793.0, -274.38, 3.668, 0, 0, 0.9656, -0.2600, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862613, 164958, 752, 16882, 16882, 1, 1, -7408.0, -1065.0, -269.42, 6.068, 0, 0, 0.1076, -0.9942, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862614, 164958, 752, 16882, 16882, 1, 1, -7785.0, -1118.0, -263.16, 2.184, 0, 0, 0.8877, 0.4605, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862615, 164958, 752, 16882, 16882, 1, 1, -6851.0, -2096.0, -267.59, 4.584, 0, 0, 0.7509, -0.6605, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862616, 164958, 752, 16882, 16882, 1, 1, -6542.0, -2011.0, -270.93, 0.701, 0, 0, 0.3436, 0.9391, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862617, 164958, 752, 16882, 16882, 1, 1, -6378.0, -1548.0, -270.87, 3.101, 0, 0, 0.9998, 0.0201, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862618, 164958, 752, 16882, 16882, 1, 1, -7426.0, -531.0, -273.07, 5.501, 0, 0, 0.3810, -0.9246, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862619, 164958, 752, 16882, 16882, 1, 1, -6541.0, -716.0, -268.73, 1.618, 0, 0, 0.7237, 0.6901, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862620, 164958, 752, 16882, 16882, 1, 1, -6992.0, -1650.0, -272.55, 4.018, 0, 0, 0.9055, -0.4244, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862621, 164958, 752, 16882, 16882, 1, 1, -6939.0, -2125.0, -271.85, 0.135, 0, 0, 0.0676, 0.9977, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862622, 164958, 752, 16882, 16882, 1, 1, -6553.0, -1757.0, -273.36, 2.535, 0, 0, 0.9544, 0.2986, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862623, 164958, 752, 16882, 16882, 1, 1, -6943.0, -1222.0, -272.77, 4.935, 0, 0, 0.6241, -0.7813, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862624, 164958, 752, 16882, 16882, 1, 1, -6887.0, -446.0, -272.14, 1.052, 0, 0, 0.5021, 0.8648, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862625, 164958, 752, 16882, 16882, 1, 1, -7822.0, -1809.0, -271.99, 3.452, 0, 0, 0.9880, -0.1546, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862626, 164958, 752, 16882, 16882, 1, 1, -7953.0, -1001.0, -273.2, 5.852, 0, 0, 0.2139, -0.9769, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862627, 164958, 752, 16882, 16882, 1, 1, -7908.0, -797.0, -272.36, 1.969, 0, 0, 0.8330, 0.5533, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862628, 164958, 752, 16882, 16882, 1, 1, -6538.0, -885.0, -271.82, 4.369, 0, 0, 0.8175, -0.5759, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862629, 164958, 752, 16882, 16882, 1, 1, -7594.0, -1055.0, -264.66, 0.486, 0, 0, 0.2406, 0.9706, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862630, 164958, 752, 16882, 16882, 1, 1, -6316.0, -1244.0, -267.11, 2.886, 0, 0, 0.9918, 0.1275, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862631, 164958, 752, 16882, 16882, 1, 1, -6744.0, -1354.0, -272.22, 5.286, 0, 0, 0.4783, -0.8782, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862632, 164958, 752, 16882, 16882, 1, 1, -7680.0, -1217.0, -270.94, 1.403, 0, 0, 0.6453, 0.7639, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862633, 164958, 752, 16882, 16882, 1, 1, -6652.0, -868.0, -271.58, 3.803, 0, 0, 0.9458, -0.3246, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862634, 164958, 752, 16882, 16882, 1, 1, -6833.0, -1003.0, -269.44, 6.203, 0, 0, 0.0402, -0.9992, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862635, 164958, 752, 16882, 16882, 1, 1, -7209.0, -996.0, -270.82, 2.320, 0, 0, 0.9167, 0.3995, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862636, 164958, 752, 16882, 16882, 1, 1, -6534.0, -996.0, -269.9, 4.720, 0, 0, 0.7045, -0.7097, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862637, 164958, 752, 16882, 16882, 1, 1, -7642.0, -2039.0, -272.03, 0.837, 0, 0, 0.4062, 0.9138, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862638, 164958, 752, 16882, 16882, 1, 1, -7012.0, -551.0, -275.19, 3.237, 0, 0, 0.9989, -0.0475, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862639, 164958, 752, 16882, 16882, 1, 1, -7625.0, -1569.0, -271.81, 5.637, 0, 0, 0.3177, -0.9482, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862640, 164958, 752, 16882, 16882, 1, 1, -7679.0, -1014.0, -270.67, 1.754, 0, 0, 0.7687, 0.6396, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862641, 164958, 752, 16882, 16882, 1, 1, -6473.0, -1860.0, -269.26, 4.153, 0, 0, 0.8747, -0.4846, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862642, 164958, 752, 16882, 16882, 1, 1, -6952.0, -861.0, -267.83, 0.270, 0, 0, 0.1348, 0.9909, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862643, 164958, 752, 16882, 16882, 1, 1, -6587.0, -839.0, -272.25, 2.670, 0, 0, 0.9724, 0.2334, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862644, 164958, 752, 16882, 16882, 1, 1, -7734.0, -567.0, -265.85, 5.070, 0, 0, 0.5699, -0.8217, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862645, 164958, 752, 16882, 16882, 1, 1, -7788.0, -1011.0, -266.8, 1.187, 0, 0, 0.5594, 0.8289, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862646, 164958, 752, 16882, 16882, 1, 1, -6491.0, -1401.0, -267.81, 3.587, 0, 0, 0.9753, -0.2210, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862647, 164958, 752, 16882, 16882, 1, 1, -6811.0, -1829.0, -272.05, 5.987, 0, 0, 0.1474, -0.9891, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862648, 164958, 752, 16882, 16882, 1, 1, -7814.0, -2008.0, -271.35, 2.104, 0, 0, 0.8685, 0.4957, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862649, 164958, 752, 16882, 16882, 1, 1, -6931.0, -713.0, -271.89, 4.504, 0, 0, 0.7768, -0.6298, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862650, 164958, 752, 16882, 16882, 1, 1, -6614.0, -1144.0, -260.02, 0.621, 0, 0, 0.3056, 0.9522, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862651, 164958, 752, 16882, 16882, 1, 1, -7102.0, -494.0, -268.88, 3.021, 0, 0, 0.9982, 0.0602, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862652, 164958, 752, 16882, 16882, 1, 1, -7187.0, -383.0, -269.34, 5.421, 0, 0, 0.4178, -0.9085, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862653, 164958, 752, 16882, 16882, 1, 1, -7574.0, -855.0, -266.37, 1.538, 0, 0, 0.6954, 0.7186, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862654, 164958, 752, 16882, 16882, 1, 1, -7131.0, -2162.0, -266.36, 3.938, 0, 0, 0.9218, -0.3878, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862655, 164958, 752, 16882, 16882, 1, 1, -6622.0, -1038.0, -271.81, 0.055, 0, 0, 0.0275, 0.9996, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862656, 164958, 752, 16882, 16882, 1, 1, -7029.0, -2143.0, -267.97, 2.455, 0, 0, 0.9416, 0.3366, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862657, 164958, 752, 16882, 16882, 1, 1, -6492.0, -1682.0, -274.73, 4.855, 0, 0, 0.6550, -0.7557, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862658, 164958, 752, 16882, 16882, 1, 1, -6857.0, -1611.0, -270.73, 0.972, 0, 0, 0.4670, 0.8842, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862659, 164958, 752, 16882, 16882, 1, 1, -7615.0, -655.0, -254.14, 3.372, 0, 0, 0.9934, -0.1149, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862660, 164958, 752, 16882, 16882, 1, 1, -7267.0, -619.0, -270.3, 5.772, 0, 0, 0.2529, -0.9675, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862661, 164958, 752, 16882, 16882, 1, 1, -7196.0, -2208.0, -272.0, 1.889, 0, 0, 0.8101, 0.5863, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862662, 164958, 752, 16882, 16882, 1, 1, -6742.0, -1020.0, -268.72, 4.289, 0, 0, 0.8400, -0.5426, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862663, 164958, 752, 16882, 16882, 1, 1, -6626.0, -1849.0, -272.22, 0.406, 0, 0, 0.2014, 0.9795, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862664, 164958, 752, 16882, 16882, 1, 1, -6345.0, -1379.0, -269.07, 2.806, 0, 0, 0.9859, 0.1672, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862665, 164958, 752, 16882, 16882, 1, 1, -7313.0, -2076.0, -269.44, 5.206, 0, 0, 0.5131, -0.8583, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862666, 164958, 752, 16882, 16882, 1, 1, -7019.0, -707.0, -267.01, 1.323, 0, 0, 0.6141, 0.7892, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862667, 164958, 752, 16882, 16882, 1, 1, -7383.0, -2123.0, -275.32, 3.723, 0, 0, 0.9581, -0.2864, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862668, 164958, 752, 16882, 16882, 1, 1, -6493.0, -1590.0, -275.04, 6.122, 0, 0, 0.0803, -0.9968, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862669, 164958, 752, 16882, 16882, 1, 1, -7294.0, -359.0, -267.97, 2.239, 0, 0, 0.9000, 0.4359, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862670, 164958, 752, 16882, 16882, 1, 1, -7527.0, -2170.0, -271.08, 4.639, 0, 0, 0.7324, -0.6808, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862671, 164958, 752, 16882, 16882, 1, 1, -6741.0, -1553.0, -272.22, 0.756, 0, 0, 0.3692, 0.9293, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862672, 164958, 752, 16882, 16882, 1, 1, -7641.0, -1941.0, -269.93, 3.156, 0, 0, 1.0000, -0.0074, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862673, 164958, 752, 16882, 16882, 1, 1, -7703.0, -1441.0, -266.97, 5.556, 0, 0, 0.3555, -0.9347, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862674, 164958, 752, 16882, 16882, 1, 1, -6794.0, -1286.0, -271.34, 1.673, 0, 0, 0.7424, 0.6700, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862675, 164958, 752, 16882, 16882, 1, 1, -7470.0, -683.0, -263.16, 4.073, 0, 0, 0.8935, -0.4492, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862676, 164958, 752, 16882, 16882, 1, 1, -6409.0, -1256.0, -270.62, 0.190, 0, 0, 0.0950, 0.9955, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862677, 164958, 752, 16882, 16882, 1, 1, -7059.71, -2202.61, -271.35, 2.590, 0, 0, 0.9622, 0.2722, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862678, 164958, 752, 16882, 16882, 1, 1, -7195.9, -2208.03, -272.01, 4.990, 0, 0, 0.6024, -0.7982, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862679, 164958, 752, 16882, 16882, 1, 1, -7615.91, -655.98, -254.42, 1.107, 0, 0, 0.5257, 0.8507, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862680, 164958, 752, 16882, 16882, 1, 1, -7425.95, -530.78, -273.09, 3.507, 0, 0, 0.9834, -0.1817, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862681, 164958, 752, 16882, 16882, 1, 1, -7622.38, -494.91, -270.63, 5.907, 0, 0, 0.1870, -0.9824, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862682, 164958, 752, 16882, 16882, 1, 1, -6991.9, -1650.96, -272.47, 2.024, 0, 0, 0.8479, 0.5302, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862683, 164958, 752, 16882, 16882, 1, 1, -6951.33, -860.83, -267.94, 4.424, 0, 0, 0.8014, -0.5981, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862684, 164958, 752, 16882, 16882, 1, 1, -7641.12, -1939.97, -269.84, 0.541, 0, 0, 0.2672, 0.9637, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862685, 164958, 752, 16882, 16882, 1, 1, -7953.48, -1000.99, -273.1, 2.941, 0, 0, 0.9950, 0.1002, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862686, 164958, 752, 16882, 16882, 1, 1, -7208.4, -996.52, -270.85, 5.341, 0, 0, 0.4539, -0.8910, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862687, 164958, 752, 16882, 16882, 1, 1, -7013.67, -1117.57, -269.38, 1.458, 0, 0, 0.6660, 0.7459, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862688, 164958, 752, 16882, 16882, 1, 1, -6537.28, -884.67, -271.79, 3.858, 0, 0, 0.9366, -0.3505, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862689, 164958, 752, 16882, 16882, 1, 1, -6442.25, -883.04, -273.52, 6.258, 0, 0, 0.0127, -0.9999, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862690, 164958, 752, 16882, 16882, 1, 1, -7702.4, -1440.36, -266.92, 2.375, 0, 0, 0.9274, 0.3741, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862691, 164958, 752, 16882, 16882, 1, 1, -6777.45, -1924.64, -269.9, 4.775, 0, 0, 0.6848, -0.7288, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862692, 164958, 752, 16882, 16882, 1, 1, -7786.12, -1116.57, -263.09, 0.892, 0, 0, 0.4312, 0.9023, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862693, 164958, 752, 16882, 16882, 1, 1, -7787.23, -1009.99, -266.9, 3.292, 0, 0, 0.9972, -0.0749, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862694, 164958, 752, 16882, 16882, 1, 1, -6614.11, -1144.7, -260.01, 5.692, 0, 0, 0.2915, -0.9566, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862695, 164958, 752, 16882, 16882, 1, 1, -7187.86, -383.64, -269.32, 1.808, 0, 0, 0.7860, 0.6183, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862696, 164958, 752, 16882, 16882, 1, 1, -7131.48, -2163.23, -266.29, 4.208, 0, 0, 0.8611, -0.5085, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862697, 164958, 752, 16882, 16882, 1, 1, -7101.44, -495.31, -269.12, 0.325, 0, 0, 0.1620, 0.9868, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862698, 164958, 752, 16882, 16882, 1, 1, -6472.5, -1859.82, -269.15, 2.725, 0, 0, 0.9784, 0.2066, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862699, 164958, 752, 16882, 16882, 1, 1, -6377.58, -1547.36, -270.88, 5.125, 0, 0, 0.5471, -0.8371, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862700, 164958, 752, 16882, 16882, 1, 1, -6657.29, -2054.13, -256.85, 1.242, 0, 0, 0.5820, 0.8132, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862701, 164958, 752, 16882, 16882, 1, 1, -6542.85, -2010.53, -270.92, 3.642, 0, 0, 0.9688, -0.2477, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862702, 164958, 752, 16882, 16882, 1, 1, -7408.88, -1065.22, -269.48, 6.042, 0, 0, 0.1202, -0.9928, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862703, 164958, 752, 16882, 16882, 1, 1, -7019.17, -707.25, -266.96, 2.159, 0, 0, 0.8818, 0.4717, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862704, 164958, 752, 16882, 16882, 1, 1, -6811.56, -1829.85, -272.06, 4.559, 0, 0, 0.7592, -0.6509, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862705, 164958, 752, 16882, 16882, 1, 1, -7313.05, -2076.85, -269.49, 0.676, 0, 0, 0.3317, 0.9434, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862706, 164958, 752, 16882, 16882, 1, 1, -6652.35, -868.46, -271.57, 3.076, 0, 0, 0.9995, 0.0328, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862707, 164958, 752, 16882, 16882, 1, 1, -7908.92, -795.78, -272.32, 5.476, 0, 0, 0.3927, -0.9197, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862708, 164958, 752, 16882, 16882, 1, 1, -7011.81, -551.59, -275.06, 1.593, 0, 0, 0.7149, 0.6992, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862709, 164958, 752, 16882, 16882, 1, 1, -7338.21, -425.84, -271.7, 3.993, 0, 0, 0.9108, -0.4129, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862710, 164958, 752, 16882, 16882, 1, 1, -7649.27, -725.64, -265.75, 0.110, 0, 0, 0.0549, 0.9985, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862711, 164958, 752, 16882, 16882, 1, 1, -6626.66, -1848.48, -272.22, 2.510, 0, 0, 0.9505, 0.3106, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862712, 164958, 752, 16882, 16882, 1, 1, -6794.53, -1285.32, -271.31, 4.910, 0, 0, 0.6340, -0.7734, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862713, 164958, 752, 16882, 16882, 1, 1, -7470.31, -683.38, -263.11, 1.027, 0, 0, 0.4912, 0.8711, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862714, 164958, 752, 16882, 16882, 1, 1, -6551.9, -1758.14, -273.62, 3.427, 0, 0, 0.9899, -0.1421, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862715, 164958, 752, 16882, 16882, 1, 1, -6887.7, -447.13, -272.12, 5.827, 0, 0, 0.2262, -0.9741, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862716, 164958, 752, 16882, 16882, 1, 1, -6938.38, -2124.61, -271.85, 1.944, 0, 0, 0.8259, 0.5638, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862717, 164958, 752, 16882, 16882, 1, 1, -6990.33, -1834.41, -272.47, 4.344, 0, 0, 0.8247, -0.5655, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862718, 164958, 752, 16882, 16882, 1, 1, -7520.01, -2215.79, -271.97, 0.461, 0, 0, 0.2283, 0.9736, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862719, 164958, 752, 16882, 16882, 1, 1, -6942.75, -1223.21, -272.77, 2.861, 0, 0, 0.9901, 0.1400, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862720, 164958, 752, 16882, 16882, 1, 1, -6745.22, -574.24, -272.19, 5.261, 0, 0, 0.4893, -0.8721, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862721, 164958, 752, 16882, 16882, 1, 1, -7822.17, -1808.88, -271.98, 1.378, 0, 0, 0.6356, 0.7720, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862722, 164958, 752, 16882, 16882, 1, 1, -6334.02, -1441.27, -268.13, 3.777, 0, 0, 0.9499, -0.3126, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862723, 164958, 752, 16882, 16882, 1, 1, -6856.5, -1611.13, -270.78, 6.177, 0, 0, 0.0528, -0.9986, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862724, 164958, 752, 16882, 16882, 1, 1, -6831.82, -1003.39, -269.13, 2.294, 0, 0, 0.9116, 0.4110, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862725, 164958, 752, 16882, 16882, 1, 1, -7678.82, -1013.74, -270.65, 4.694, 0, 0, 0.7134, -0.7007, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862726, 164958, 752, 16882, 16882, 1, 1, -7082.15, -710.34, -269.36, 0.811, 0, 0, 0.3946, 0.9188, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862727, 164958, 752, 16882, 16882, 1, 1, -6586.04, -838.59, -271.98, 3.211, 0, 0, 0.9994, -0.0348, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862728, 164958, 752, 16882, 16882, 1, 1, -7293.43, -358.48, -267.87, 5.611, 0, 0, 0.3297, -0.9441, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862729, 164958, 752, 16882, 16882, 1, 1, -6744.66, -1354.65, -272.2, 1.728, 0, 0, 0.7605, 0.6493, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862730, 164958, 752, 16882, 16882, 1, 1, -6466.89, -1095.73, -269.92, 4.128, 0, 0, 0.8808, -0.4735, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862731, 164958, 752, 16882, 16882, 1, 1, -6723.25, -743.75, -272.2, 0.245, 0, 0, 0.1223, 0.9925, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862732, 164958, 752, 16882, 16882, 1, 1, -6413.73, -1681.09, -270.35, 2.645, 0, 0, 0.9693, 0.2457, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)'),
(15862733, 164958, 752, 16882, 16882, 1, 1, -6424.0, -1821.37, -279.76, 5.045, 0, 0, 0.5803, -0.8144, 300, 100, 1, 'Un''Goro: Bloodpetal Sprout (DC)');

-- 8. Map markers
DELETE FROM `quest_poi` WHERE `QuestID` IN (24702, 27169, 27171, 27762);
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `VerifiedBuild`) VALUES
(27169, 0, 0, 751, 1268, 0, 0, 1, 0),
(27169, 1, -1, 751, 1268, 0, 0, 3, 0),
(27171, 0, 4, 751, 1268, 0, 0, 1, 0),
(27171, 1, 5, 751, 1268, 0, 0, 1, 0),
(27171, 2, -1, 751, 1268, 0, 0, 3, 0),
(27762, 0, -1, 753, 1299, 0, 0, 1, 0),
(24702, 0, 4, 752, 1297, 0, 0, 1, 0),
(24702, 1, -1, 752, 1297, 0, 0, 3, 0);
DELETE FROM `quest_poi_points` WHERE `QuestID` IN (24702, 27169, 27171, 27762);
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(27169, 0, 0, 973, -1825, 0),
(27169, 1, 0, 980, -1822, 0),
(27171, 0, 0, 890, -2100, 0),
(27171, 0, 1, 1059, -1903, 0),
(27171, 0, 2, 1145, -2323, 0),
(27171, 0, 3, 1038, -3085, 0),
(27171, 1, 0, 890, -2100, 0),
(27171, 1, 1, 1059, -1903, 0),
(27171, 1, 2, 1145, -2323, 0),
(27171, 1, 3, 1038, -3085, 0),
(27171, 2, 0, 957, -1418, 0),
(27762, 0, 0, -6651, -4747, 0),
(24702, 0, 0, -6534, -996, 0),
(24702, 0, 1, -6491, -1401, 0),
(24702, 0, 2, -6378, -1548, 0),
(24702, 0, 3, -6334, -1441, 0),
(24702, 0, 4, -6316, -1244, 0),
(24702, 0, 5, -6314, -1150, 0),
(24702, 0, 6, -6347, -1050, 0),
(24702, 0, 7, -6442, -883, 0),
(24702, 1, 0, -6158, -1149, 0);

-- 9. Small repairs in the eastern zones
UPDATE `creature_template` SET `unit_flags` = `unit_flags` | 768 WHERE `entry` = 3644453;
UPDATE `creature` SET `position_z` = 46.98 WHERE `guid` = 16717194 AND `id` = 4147861;
UPDATE `creature` SET `position_z` = 46.6 WHERE `guid` = 16717324 AND `id` = 4147859;
UPDATE `creature` SET `position_z` = 46.62 WHERE `guid` = 16717350 AND `id` = 4147861;
UPDATE `creature` SET `position_z` = 46.82 WHERE `guid` = 16717513 AND `id` = 4147859;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 4148009 AND `CreatureDisplayID` = 16891;

-- 10. Changed quest levels: clients ask for the new data
UPDATE `version` SET `cache_id` = `cache_id` + 1;
