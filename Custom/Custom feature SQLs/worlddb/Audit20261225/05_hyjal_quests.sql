-- Five quests of Mount Hyjal and the Molten Front that no player could finish (2026-12-25)
-- For the database acore_world. Can be run again. Takes effect at the next restart. Undo: 05_hyjal_quests_revert.sql
--
--   25323 Flamebreaker             the Flameseer's Staff had no spell. Used on a Blazebound Elemental it now breaks it into six Unbound
--                                  Flame Spirits. 25464 and 25430 come after this quest and could not be reached either.
--   29210 Enduring the Heat        the Igneous Depths were empty: the eight flame runes, the entrance and Theresa Barkskin now stand
--                                  there, with five fire elementals. The quest asks for eight runes instead of one.
--   29211 Solar Core Destruction   the Solar Core wanted a spell that does not exist; using it now counts
--   29263 A Bitter Pill            the bubbling lava called a creature without a script, and the pill had no spell. The right worm
--                                  comes now, at level 126-127 and with attacks a single player survives; the pill can be used on it.
--   29288 Starting Young           the hatchlings stood nowhere: 15 of them now sit on Fireplume Peak, at their original places
--
-- The last line makes the game clients read the changed quest, item and object again.

-- new creatures: Unstable Flamerager and Fire Hawk Hatchling
DELETE FROM `creature_template` WHERE `entry` IN (3652662, 3653275);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(3652662, 0, 0, 0, 0, 0, 'Unstable Flamerager', '', '', 0, 125, 127, 2, 2234, 0, 1, 1, 1, 1, 20, 0, 0, 0.812272, 2000, 2000, 1, 1, 1, 4, 2048, 4, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.2, 1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(3653275, 0, 0, 0, 0, 0, 'Fire Hawk Hatchling', '', 'Interact', 0, 130, 130, 2, 35, 16777216, 1, 1, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 768, 0, 0, 0, 1, 4096, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1, 1, 1, 1, 1, 0, 0, 1, 0, 0, '', 0);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (3652662, 3653275);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(3652662, 0, 38064, 1, 1),
(3653275, 0, 38012, 0.3, 1);

-- runes, entrance, turn-in, worm
UPDATE `creature_template` SET `AIName` = 'SmartAI', `ScriptName` = '' WHERE `entry` IN (3652884, 3652885, 3652886, 3652887, 3652888, 3652889, 3652890, 3653887);
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 128 WHERE `entry` = 3653886;
UPDATE `creature_template` SET `minlevel` = 130, `maxlevel` = 130 WHERE `entry` = 3652823;
UPDATE `creature_template` SET `minlevel` = 126, `maxlevel` = 127, `HealthModifier` = 4, `DamageModifier` = 0.812272, `BaseAttackTime` = 2000 WHERE `entry` = 3653112;

-- clicks count only with the quest
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 3653275;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(3653275, 56685, 1, 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND ((`SourceGroup` IN (3652884, 3652885, 3652886, 3652887, 3652888, 3652889, 3652890, 3653887) AND `SourceEntry` = 97773) OR (`SourceGroup` = 3653275 AND `SourceEntry` = 56685));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 3652884, 97773, 0, 0, 9, 0, 29210, 0, 0, 0, 0, 0, '', 'Flame Protection Rune - click only with Enduring the Heat'),
(18, 3652885, 97773, 0, 0, 9, 0, 29210, 0, 0, 0, 0, 0, '', 'Flame Protection Rune - click only with Enduring the Heat'),
(18, 3652886, 97773, 0, 0, 9, 0, 29210, 0, 0, 0, 0, 0, '', 'Flame Protection Rune - click only with Enduring the Heat'),
(18, 3652887, 97773, 0, 0, 9, 0, 29210, 0, 0, 0, 0, 0, '', 'Flame Protection Rune - click only with Enduring the Heat'),
(18, 3652888, 97773, 0, 0, 9, 0, 29210, 0, 0, 0, 0, 0, '', 'Flame Protection Rune - click only with Enduring the Heat'),
(18, 3652889, 97773, 0, 0, 9, 0, 29210, 0, 0, 0, 0, 0, '', 'Flame Protection Rune - click only with Enduring the Heat'),
(18, 3652890, 97773, 0, 0, 9, 0, 29210, 0, 0, 0, 0, 0, '', 'Flame Protection Rune - click only with Enduring the Heat'),
(18, 3653887, 97773, 0, 0, 9, 0, 29210, 0, 0, 0, 0, 0, '', 'Flame Protection Rune - click only with Enduring the Heat'),
(18, 3653275, 56685, 0, 0, 9, 0, 29288, 0, 0, 0, 0, 0, '', 'Fire Hawk Hatchling - click only with Starting Young');

DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` IN (3652884, 3652885, 3652886, 3652887, 3652888, 3652889, 3652890, 3653887, 3653275)) OR (`source_type` = 1 AND `entryorguid` = 3808474) OR (`source_type` = 0 AND `entryorguid` = 3638896 AND `id` BETWEEN 2 AND 8);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3652884, 0, 0, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 30, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Flame Protection Rune - On Click - Despawn For 30 Seconds'),
(3652885, 0, 0, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 30, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Flame Protection Rune - On Click - Despawn For 30 Seconds'),
(3652886, 0, 0, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 30, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Flame Protection Rune - On Click - Despawn For 30 Seconds'),
(3652887, 0, 0, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 30, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Flame Protection Rune - On Click - Despawn For 30 Seconds'),
(3652888, 0, 0, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 30, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Flame Protection Rune - On Click - Despawn For 30 Seconds'),
(3652889, 0, 0, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 30, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Flame Protection Rune - On Click - Despawn For 30 Seconds'),
(3652890, 0, 0, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 30, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Flame Protection Rune - On Click - Despawn For 30 Seconds'),
(3653887, 0, 0, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 30, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Flame Protection Rune - On Click - Despawn For 30 Seconds'),
(3653275, 0, 0, 1, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 56, 69845, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Fire Hawk Hatchling - On Click - Give Item Fire Hawk Hatchling'),
(3653275, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 300, 45, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Fire Hawk Hatchling - Linked - Despawn For 45 Seconds'),
(3808474, 1, 0, 0, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3652950, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Solar Core - On Use - Credit Solar Core Detonated'),
(3638896, 0, 2, 3, 8, 0, 100, 0, 98914, 0, 0, 0, 0, 0, 12, 3640080, 4, 60000, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Blazebound Elemental - On Flameseer''s Staff - Summon Unbound Flame Spirit'),
(3638896, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 3640080, 4, 60000, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Blazebound Elemental - Linked - Summon Unbound Flame Spirit'),
(3638896, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 3640080, 4, 60000, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Blazebound Elemental - Linked - Summon Unbound Flame Spirit'),
(3638896, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 3640080, 4, 60000, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Blazebound Elemental - Linked - Summon Unbound Flame Spirit'),
(3638896, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 3640080, 4, 60000, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Blazebound Elemental - Linked - Summon Unbound Flame Spirit'),
(3638896, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 3640080, 4, 60000, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Blazebound Elemental - Linked - Summon Unbound Flame Spirit'),
(3638896, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Blazebound Elemental - Linked - Die');

-- the worm: called with its script, spits lava and burns the ground with less force, dies of the pill
UPDATE `smart_scripts` SET `action_type` = 12, `action_param1` = 3653112, `action_param2` = 4, `action_param3` = 60000, `action_param4` = 1, `target_type` = 1 WHERE `entryorguid` = 5313100 AND `source_type` = 9 AND `id` = 2;
UPDATE `smart_scripts` SET `event_param3` = 3500, `event_param4` = 4500, `action_type` = 218, `action_param1` = 97306, `action_param2` = 0, `action_param3` = 2200 WHERE `entryorguid` = 3653112 AND `source_type` = 0 AND `id` = 3;
UPDATE `smart_scripts` SET `event_param3` = 12000, `event_param4` = 12000, `action_type` = 218, `action_param1` = 98268, `action_param2` = 1, `action_param3` = 13000 WHERE `entryorguid` = 3653112 AND `source_type` = 0 AND `id` = 4;
UPDATE `smart_scripts` SET `event_flags` = 1 WHERE `entryorguid` = 3653112 AND `source_type` = 0 AND `id` = 7;
UPDATE `item_template` SET `spellid_1` = 98914, `spelltrigger_1` = 0, `spellcharges_1` = 0, `spellcooldown_1` = 10000, `Flags` = 64 WHERE `entry` = 69759;

-- the two staffs (53107 and 54463) and the flame spirits, six at once for one player
UPDATE `item_template` SET `spellid_1` = 98914, `spelltrigger_1` = 0, `spellcharges_1` = 0, `spellcooldown_1` = 10000, `Flags` = 64 WHERE `entry` = 53107;
UPDATE `item_template` SET `Flags` = 64 WHERE `entry` = 54463;
UPDATE `creature_template` SET `minlevel` = 112, `maxlevel` = 113, `rank` = 0, `HealthModifier` = 0.35, `DamageModifier` = 0.3 WHERE `entry` = 3640080;

-- the Solar Core and the count of the runes
UPDATE `gameobject_template` SET `Data10` = 0, `AIName` = 'SmartGameObjectAI' WHERE `entry` = 3808474;
UPDATE `quest_template` SET `RequiredNpcOrGoCount2` = 8, `ObjectiveText2` = 'Flame Runes destroyed' WHERE `ID` = 29210;

-- spawns
DELETE FROM `creature` WHERE `guid` BETWEEN 15351000 AND 15351029 AND `id` IN (3652662, 3652823, 3652884, 3652885, 3652886, 3652887, 3652888, 3652889, 3652890, 3653275, 3653886, 3653887);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(15351000, 3652884, 861, 4925, 4925, 1, 192, 0, 1317.43, 203.016, 14.58, 3.665, 60, 0, 0, '29210 flame rune'),
(15351001, 3652885, 861, 4925, 4925, 1, 192, 0, 1287.79, 144.082, 4.344, 3.351, 60, 0, 0, '29210 flame rune'),
(15351002, 3652886, 861, 4925, 4925, 1, 192, 0, 1239.11, 114.234, 4.342, 3.019, 60, 0, 0, '29210 flame rune'),
(15351003, 3652887, 861, 4925, 4925, 1, 192, 0, 1177.72, 170.061, 4.47, 4.747, 60, 0, 0, '29210 flame rune'),
(15351004, 3652888, 861, 4925, 4925, 1, 192, 0, 1225.69, 213.175, 4.15, 4.241, 60, 0, 0, '29210 flame rune'),
(15351005, 3652889, 861, 4925, 4925, 1, 192, 0, 1281.87, 200.431, 3.881, 3.787, 60, 0, 0, '29210 flame rune'),
(15351006, 3652890, 861, 4925, 4925, 1, 192, 0, 1231.35, 163.328, 10.807, 3.822, 60, 0, 0, '29210 flame rune'),
(15351007, 3653887, 861, 4925, 4925, 1, 192, 0, 1174.27, 123.03, 4.34, 0.611, 60, 0, 0, '29210 flame rune'),
(15351008, 3653886, 861, 4925, 4925, 1, 192, 0, 1309, 246.5, 25.6, 1.937, 60, 0, 0, '29210 entrance'),
(15351009, 3652823, 861, 4925, 4925, 1, 192, 0, 1309.1, 246.477, 25.57, 1.937, 60, 0, 0, '29210 turn-in'),
(15351010, 3652662, 861, 4925, 4925, 1, 1, 0, 1176.59, 189.37, 4.34, 5.9, 120, 5, 1, 'Igneous Depths'),
(15351011, 3652662, 861, 4925, 4925, 1, 1, 0, 1193.36, 213.47, 3.35, 5.2, 120, 5, 1, 'Igneous Depths'),
(15351012, 3652662, 861, 4925, 4925, 1, 1, 0, 1210.51, 219.84, 3.5, 4.6, 120, 5, 1, 'Igneous Depths'),
(15351013, 3652662, 861, 4925, 4925, 1, 1, 0, 1203.98, 216.11, 3.14, 4.9, 120, 5, 1, 'Igneous Depths'),
(15351014, 3652662, 861, 4925, 4925, 1, 1, 0, 1205.99, 216.54, 3.1, 1.6, 120, 5, 1, 'Igneous Depths'),
(15351015, 3653275, 861, 4925, 4925, 1, 8, 0, 1329.06, 583.05, 99.48, 2.893, 45, 0, 0, '29288 hatchling'),
(15351016, 3653275, 861, 4925, 4925, 1, 8, 0, 1358.93, 695.17, 117.13, 6.077, 45, 0, 0, '29288 hatchling'),
(15351017, 3653275, 861, 4925, 4925, 1, 8, 0, 1374.57, 692.92, 117.8, 2.402, 45, 0, 0, '29288 hatchling'),
(15351018, 3653275, 861, 4925, 4925, 1, 8, 0, 1390.62, 699.87, 117.33, 4.292, 45, 0, 0, '29288 hatchling'),
(15351019, 3653275, 861, 4925, 4925, 1, 8, 0, 1414.54, 699.69, 116.63, 3.084, 45, 0, 0, '29288 hatchling'),
(15351020, 3653275, 861, 4925, 4925, 1, 8, 0, 1416.99, 707.46, 116.39, 5.145, 45, 0, 0, '29288 hatchling'),
(15351021, 3653275, 861, 4925, 4925, 1, 8, 0, 1405.18, 728.89, 98.81, 5.577, 45, 0, 0, '29288 hatchling'),
(15351022, 3653275, 861, 4925, 4925, 1, 8, 0, 1394.66, 730.41, 97.24, 0.243, 45, 0, 0, '29288 hatchling'),
(15351023, 3653275, 861, 4925, 4925, 1, 8, 0, 1355.81, 717.16, 91.1, 2.008, 45, 0, 0, '29288 hatchling'),
(15351024, 3653275, 861, 4925, 4925, 1, 8, 0, 1342.97, 579.52, 97.59, 3.672, 45, 0, 0, '29288 hatchling'),
(15351025, 3653275, 861, 4925, 4925, 1, 8, 0, 1306.03, 693.26, 89.57, 1.834, 45, 0, 0, '29288 hatchling'),
(15351026, 3653275, 861, 4925, 4925, 1, 8, 0, 1363.56, 561.61, 80.22, 4.779, 45, 0, 0, '29288 hatchling'),
(15351027, 3653275, 861, 4925, 4925, 1, 8, 0, 1322.66, 605.78, 101.93, 1.048, 45, 0, 0, '29288 hatchling'),
(15351028, 3653275, 861, 4925, 4925, 1, 8, 0, 1330.72, 702.1, 89.88, 1.648, 45, 0, 0, '29288 hatchling'),
(15351029, 3653275, 861, 4925, 4925, 1, 8, 0, 1313.55, 562.1, 80.52, 6.199, 45, 0, 0, '29288 hatchling');

UPDATE `version` SET `cache_id` = `cache_id` + 1;
