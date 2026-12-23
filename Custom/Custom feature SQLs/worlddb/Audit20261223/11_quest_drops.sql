-- 35 quests can be finished: the item they ask for could not be got on the quest's map (2026-12-23)
--
-- Maps 646, 750, 751, 753, 821 and 870. The copied creatures had lost the drop, the object or creature stood on the stock map only, or the owner of the item could not be attacked.
-- Places and drops come from the 5.4.8, Neltharion, BfA and stock data. Made simple: Nemesis and Thol'embaar are killed instead of tricked, the laxative works by walking up to Gormungan,
-- animals, flameflies, Smoot and the recruits are clicked, the acorns lie at the shrine without the dream, the pike bites without the worm. The stock maps stay as they are.
-- Quests: 13558, 13922, 14323, 14385, 25274, 25385, 25428, 25507, 26049, 26361, 26876, 26912, 27364, 28226, 28415, 28491, 28755, 29317, 29319, 29320, 29322, 30150, 104106, 104111, 105056, 105885, 105890, 113074, 201035, 204972, 204973, 205344, 206133, 206621, 209474.
-- Works after a restart. Undo: 11_quest_drops.revert.sql

-- players can fight them
UPDATE `creature_template` SET `unit_flags` = 0 WHERE `entry` = 3733041; -- Aetherion, 13558
UPDATE `creature_template` SET `unit_flags` = 32768 WHERE `entry` = 44289; -- Abyssion, 26876: he stands in his lair, the banner has no spell
UPDATE `creature_template` SET `faction` = 7 WHERE `entry` = 58363; -- Honeykeeper, 30150: was a friend of every player

-- drops, only seen with the quest
DELETE FROM `creature_loot_template` WHERE (`Entry` = 3603758 AND `Item` = 5508) OR (`Entry` = 3603759 AND `Item` = 5508) OR (`Entry` = 3603762 AND `Item` = 5508) OR (`Entry` = 3603763 AND `Item` = 5508) OR (`Entry` = 3636131 AND `Item` = 49172) OR (`Entry` = 3640340 AND `Item` = 54745) OR (`Entry` = 3640107 AND `Item` = 53454) OR (`Entry` = 4145405 AND `Item` = 60977) OR (`Entry` = 4111022 AND `Item` = 13470) OR (`Entry` = 4307039 AND `Item` = 63333) OR (`Entry` = 4307039 AND `Item` = 63334) OR (`Entry` = 4307039 AND `Item` = 63335) OR (`Entry` = 4307039 AND `Item` = 63336);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(3603758, 5508, 0, 50, 1, 1, 0, 1, 1, 'Felmusk Satyr - Fallen Moonstone'),
(3603759, 5508, 0, 50, 1, 1, 0, 1, 1, 'Felmusk Rogue - Fallen Moonstone'),
(3603762, 5508, 0, 50, 1, 1, 0, 1, 1, 'Felmusk Felsworn - Fallen Moonstone'),
(3603763, 5508, 0, 50, 1, 1, 0, 1, 1, 'Felmusk Shadowstalker - Fallen Moonstone'),
(3636131, 49172, 0, 100, 1, 1, 0, 1, 2, 'Vile Splash - Simmering Water Droplet'),
(3640340, 54745, 0, 100, 1, 1, 0, 1, 1, 'Nemesis - Nemesis Shell Fragment'),
(3640107, 53454, 0, 100, 1, 1, 0, 1, 1, 'Thol''embaar - Black Heart of Thol''embaar'),
(4145405, 60977, 0, 100, 1, 1, 0, 1, 1, 'Master Sergeant Pietro Zaren - Orders from High Command'),
(4111022, 13470, 0, 100, 1, 1, 0, 1, 1, 'Alexi Barov - Head of Alexi Barov'),
(4307039, 63333, 0, 100, 1, 1, 0, 1, 2, 'War Reaver - Obsidian Piston'),
(4307039, 63334, 0, 100, 1, 1, 0, 1, 1, 'War Reaver - Stone Power Core'),
(4307039, 63335, 0, 100, 1, 1, 0, 1, 2, 'War Reaver - Thorium Gearshaft'),
(4307039, 63336, 0, 100, 1, 1, 0, 1, 2, 'War Reaver - Flux Exhaust Sieve');
DELETE FROM `skinning_loot_template` WHERE `Entry` IN (360000, 360001) AND `Item` = 11512;
INSERT INTO `skinning_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(360000, 11512, 0, 50, 1, 1, 0, 1, 1, 'Tainted beasts of Felwood - Patch of Tainted Skin'),
(360001, 11512, 0, 50, 1, 1, 0, 1, 1, 'Tainted beasts of Felwood - Patch of Tainted Skin');
DELETE FROM `fishing_loot_template` WHERE (`Entry` = 4940 AND `Item` = 69901) OR (`Entry` = 4940 AND `Item` = 69911) OR (`Entry` = 4933 AND `Item` = 69905) OR (`Entry` = 4933 AND `Item` = 69909);
INSERT INTO `fishing_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(4940, 69901, 0, 20, 1, 1, 0, 1, 1, 'Undercity - Severed Abomination Head'),
(4940, 69911, 0, 60, 1, 1, 0, 1, 1, 'Undercity - Squirming Slime Mold'),
(4933, 69905, 0, 60, 1, 1, 0, 1, 1, 'Tirisfal Glades - Giant Flesh-Eating Tadpole'),
(4933, 69909, 0, 20, 1, 1, 0, 1, 1, 'Tirisfal Glades - Corpse-Fed Pike');

-- creatures that were never brought over
DELETE FROM `creature_template` WHERE `entry` IN (3640107, 4145405, 4111022, 3636297);
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `speed_walk`, `speed_run`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`, `type`, `lootid`, `DamageModifier`, `HealthModifier`, `AIName`) VALUES
(3640107, 'Thol''embaar', 115, 115, 2, 2146, 1, 1.14286, 2000, 2000, 1, 0, 2048, 4, 3640107, 1.6, 3.5, ''),
(4145405, 'Master Sergeant Pietro Zaren', 138, 138, 2, 123, 1, 1.14286, 2000, 2000, 1, 0, 2048, 7, 4145405, 1.4, 4, ''),
(4111022, 'Alexi Barov', 146, 146, 2, 83, 1, 1.14286, 2000, 2000, 1, 32768, 2048, 7, 4111022, 1.4, 4, ''),
(3636297, 'Gormungan', 84, 84, 2, 35, 1, 1.14286, 2000, 2000, 1, 768, 2048, 5, 0, 1, 10, 'SmartAI');
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (3640107, 4145405, 4111022, 3636297);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(3640107, 0, 9210, 1, 1, 0),
(4145405, 0, 36316, 1, 1, 0),
(4111022, 0, 10456, 1, 1, 0),
(3636297, 0, 12813, 1, 1, 0);
DELETE FROM `creature` WHERE `guid` BETWEEN 3886301 AND 3886304 AND `id` IN (3640107, 4145405, 4111022, 3636297);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(3886301, 3640107, 750, 1, 1, 0, 4972.38, -1526.16, 1330.2, 5.67, 120, 3, 1, 'quest 25428'),
(3886302, 4145405, 751, 1, 1, 0, -1528.83, 1587.73, 26.62, 1.95, 120, 0, 0, 'quest 27364'),
(3886303, 4111022, 751, 1, 1, 0, 1680.5, -719.77, 58.95, 5.85, 180, 0, 0, 'quest 205344'),
(3886304, 3636297, 750, 1, 1, 0, 2604.2, -6005.9, 101.5, 6.07, 120, 0, 0, 'quest 14385');

-- objects: two new ones, the others are the stock ones at the same place on our map
DELETE FROM `gameobject_template` WHERE `entry` IN (3896462, 4107389);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `Data0`, `Data1`, `Data3`, `Data8`) VALUES
(3896462, 3, 228, 'Giant-Sized Laxative', 4, 57, 3896462, 1, 14385),
(4107389, 3, 8133, 'Annals of the Silver Hand', 1, 57, 4107389, 1, 28755);
DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (3896462, 4107389);
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(3896462, 49230, 0, 100, 1, 1, 0, 1, 1, 'Giant-Sized Laxative'),
(4107389, 65615, 0, 100, 1, 1, 0, 1, 1, 'Annals of the Silver Hand');
DELETE FROM `gameobject` WHERE `guid` BETWEEN 3886301 AND 3886327 AND `id` IN (2705, 103819, 175802, 177747, 178206, 181629, 192676, 3896462, 4107389);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(3886301, 3896462, 750, 1, 1, 2264.47, -5572.77, 35.12, 1.03, 0.492535, 0.870293, 60, 100, 1, 'quest 14385'),
(3886302, 4107389, 821, 7, 1, 3457.54, -3106, 137.9, 1.9, 0.813416, 0.581683, 300, 100, 1, 'quest 28755'),
(3886303, 2705, 751, 1, 1, -943, -3117, 48.42, 3.14, 1.0, 0.000796, 120, 100, 1, 'quests 26049 and 26912: the scroll works here'),
(3886304, 178206, 750, 1, 1, 2232.68, -1550.47, 93.21, 0, 0.0, 1.0, 180, 100, 1, 'quest 206621: the banner works here'),
(3886305, 103819, 750, 1, 1, 8071.34, -3843.02, 690.85, 0, 0.0, 1.0, 180, 100, 1, 'quest 105056: the meat works here'),
(3886306, 181629, 751, 1, 1, 2692.74, -1956.57, 107.24, 1.1, 0.522687, 0.852525, 60, 100, 1, 'quest 209474'),
(3886307, 177747, 751, 1, 1, 3327.59, -4203.74, 160.06, 3.07, 0.999359, 0.035789, 60, 100, 1, 'quest 206133'),
(3886308, 192676, 750, 1, 1, 7855.61, -2135.22, 485.81, 1.48, 0.674288, 0.738469, 60, 100, 1, 'quest 113074'),
(3886309, 192676, 750, 1, 1, 7882.03, -2173.15, 479.58, 1.94, 0.824886, 0.5653, 60, 100, 1, 'quest 113074'),
(3886310, 192676, 750, 1, 1, 7802.15, -2166.12, 476.39, 2.39, 0.930216, 0.367013, 60, 100, 1, 'quest 113074'),
(3886311, 192676, 750, 1, 1, 7850.24, -2201.15, 473.99, 5.79, 0.244101, -0.96975, 60, 100, 1, 'quest 113074'),
(3886312, 192676, 750, 1, 1, 7900.72, -2198.91, 483.23, 0.11, 0.054972, 0.998488, 60, 100, 1, 'quest 113074'),
(3886313, 192676, 750, 1, 1, 7894.44, -2202.75, 480.96, 2.3, 0.912764, 0.408487, 60, 100, 1, 'quest 113074'),
(3886314, 192676, 750, 1, 1, 7890.26, -2160.28, 485.16, 3.27, 0.99794, -0.06416, 60, 100, 1, 'quest 113074'),
(3886315, 175802, 751, 1, 1, 1259.74, -1457.78, 59.25, -1.71, -0.754571, 0.656219, 180, 100, 1, 'quests 204972 and 204973'),
(3886316, 175802, 751, 1, 1, 1395.32, -1405.5, 55.5, -2.48, -0.945784, 0.324796, 180, 100, 1, 'quests 204972 and 204973'),
(3886317, 175802, 751, 1, 1, 1366.37, -1677.68, 65.46, 1.83, 0.792563, 0.609791, 180, 100, 1, 'quests 204972 and 204973'),
(3886318, 175802, 751, 1, 1, 1370.68, -1228.98, 61.4, 0.45, 0.223106, 0.974794, 180, 100, 1, 'quests 204972 and 204973'),
(3886319, 175802, 751, 1, 1, 1460.78, -1587.64, 67.2, -2.09, -0.864925, 0.501902, 180, 100, 1, 'quests 204972 and 204973'),
(3886320, 175802, 751, 1, 1, 1408.24, -1429.33, 56.64, -1.38, -0.636537, 0.771246, 180, 100, 1, 'quests 204972 and 204973'),
(3886321, 175802, 751, 1, 1, 1253.12, -1527.2, 59.86, -2.23, -0.897911, 0.440177, 180, 100, 1, 'quests 204972 and 204973'),
(3886322, 175802, 751, 1, 1, 1476.04, -1518.45, 56.29, 0.31, 0.15438, 0.988012, 180, 100, 1, 'quests 204972 and 204973'),
(3886323, 175802, 751, 1, 1, 1371.54, -1419.11, 47.6, -1.2, -0.564642, 0.825336, 180, 100, 1, 'quests 204972 and 204973'),
(3886324, 175802, 751, 1, 1, 1347.66, -1510.8, 59.03, -1.95, -0.827702, 0.561168, 180, 100, 1, 'quests 204972 and 204973'),
(3886325, 175802, 751, 1, 1, 1275.18, -1578.36, 59.47, -2.13, -0.874789, 0.484504, 180, 100, 1, 'quests 204972 and 204973'),
(3886326, 175802, 751, 1, 1, 1461.21, -1317, 60.8, -0.61, -0.300293, 0.953847, 180, 100, 1, 'quests 204972 and 204973'),
(3886327, 175802, 751, 1, 1, 1278.55, -1511.36, 59.68, 2.64, 0.968715, 0.248175, 180, 100, 1, 'quests 204972 and 204973');

-- clicks
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (3639997, 3639998, 48671, 3642644, 3639619);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(3639997, 56685, 1, 0),
(3639998, 56685, 1, 0),
(48671, 56685, 1, 0),
(3642644, 56685, 1, 0),
(3639619, 56685, 1, 0);
UPDATE `creature_template` SET `npcflag` = 16777216 WHERE `entry` IN (3639997, 3639998, 48671, 3642644);

-- scripts
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (3639997, 3639998, 48671, 3642644, 3639619);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (48671, 3636297, 3639619, 3639997, 3639998, 3642644) AND `id` IN (30, 31, 32);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `target_type`, `target_param1`, `target_param2`, `comment`) VALUES
(48671, 0, 30, 31, 73, 0, 100, 0, 0, 0, 0, 0, 0, 56, 64409, 1, 7, 0, 0, 'DC quest item: flamefly caught'),
(48671, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 500, 0, 1, 0, 0, 'DC quest item: gone until its respawn'),
(3636297, 0, 30, 0, 10, 0, 100, 0, 0, 15, 3000, 3000, 1, 33, 3636420, 0, 7, 0, 0, 'DC quest item: Gormungan is offered the laxative: credit'),
(3639619, 0, 30, 31, 73, 0, 100, 0, 0, 0, 0, 0, 0, 56, 52685, 1, 7, 0, 0, 'DC quest item: recruit lured away: his papers'),
(3639619, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 2000, 0, 1, 0, 0, 'DC quest item: gone until its respawn'),
(3639997, 0, 30, 31, 73, 0, 100, 0, 0, 0, 0, 0, 0, 56, 53060, 1, 7, 0, 0, 'DC quest item: animal rescued'),
(3639997, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 500, 0, 1, 0, 0, 'DC quest item: gone until its respawn'),
(3639998, 0, 30, 31, 73, 0, 100, 0, 0, 0, 0, 0, 0, 56, 53060, 1, 7, 0, 0, 'DC quest item: animal rescued'),
(3639998, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 500, 0, 1, 0, 0, 'DC quest item: gone until its respawn'),
(3642644, 0, 30, 31, 73, 0, 100, 0, 0, 0, 0, 0, 0, 1, 1, 0, 7, 0, 0, 'DC quest item: Smoot is tackled'),
(3642644, 0, 31, 32, 61, 0, 100, 0, 0, 0, 0, 0, 0, 56, 58224, 1, 7, 0, 0, 'DC quest item: Smoot''s Samophlange'),
(3642644, 0, 32, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 3000, 0, 1, 0, 0, 'DC quest item: gone until his respawn');

-- who may
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 18 AND `SourceEntry` = 56685 AND `SourceGroup` IN (3639997, 3639998, 48671, 3642644, 3639619)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceId` = 0 AND `SourceEntry` = 3636297);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 3639997, 56685, 0, 0, 9, 0, 25385, 0, 0, 0, 0, 0, '', 'DC: click only with quest 25385'),
(18, 3639998, 56685, 0, 0, 9, 0, 25385, 0, 0, 0, 0, 0, '', 'DC: click only with quest 25385'),
(18, 48671, 56685, 0, 0, 9, 0, 28415, 0, 0, 0, 0, 0, '', 'DC: click only with quest 28415'),
(18, 48671, 56685, 0, 1, 9, 0, 28491, 0, 0, 0, 0, 0, '', 'DC: click only with quest 28491'),
(18, 3642644, 56685, 0, 0, 9, 0, 26361, 0, 0, 0, 0, 0, '', 'DC: click only with quest 26361'),
(18, 3639619, 56685, 0, 0, 9, 0, 25274, 0, 0, 0, 0, 0, '', 'DC: click only with quest 25274'),
(22, 31, 3636297, 0, 0, 9, 0, 14385, 0, 0, 0, 0, 0, '', 'DC: laxative only on quest 14385'),
(22, 31, 3636297, 0, 0, 2, 0, 49230, 1, 0, 0, 0, 0, '', 'DC: laxative has to be in the bags');
