-- 29 spells that change a character's look (hex, disguise, raven form ...) did nothing, because the creature they borrow the look from was missing.
-- Adds these 29 creatures as empty shells with their looks. Nothing is spawned. Takes effect at the next restart, no hurry.
-- For the database acore_world. Only the rows that differ from the live tables of 2026-12-24 15:51 CET. Can be run again.
-- Undo: 2026_12_24_01_transform_looks_undo.sql

SET NAMES utf8mb4 COLLATE utf8mb4_unicode_ci;

-- creature_template: 29 rows
DELETE FROM `creature_template` WHERE `entry` IN (50125, 61796, 62087, 62221, 64055, 64669, 64670, 64671, 66193, 66864, 66920, 66945, 67072, 67074, 67076, 67078, 67079, 67080, 68309, 68461, 82164, 84677, 97277, 98289, 106469, 108392, 110798, 114652, 116484);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(50125, 0, 0, 0, 0, 0, 'Twilight Drakonid', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(61796, 0, 0, 0, 0, 0, 'King Varian Wrynn', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(62087, 0, 0, 0, 0, 0, 'Garrosh Hellscream', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(62221, 0, 0, 0, 0, 0, 'Shado-Pan Monastery Guard', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(64055, 0, 0, 0, 0, 0, 'Rockshell Snapclaw', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(64669, 0, 0, 0, 0, 0, 'Wulon', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(64670, 0, 0, 0, 0, 0, 'Wulon', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(64671, 0, 0, 0, 0, 0, 'Wulon', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(66193, 0, 0, 0, 0, 0, 'Luckydo', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(66864, 0, 0, 0, 0, 0, 'Cursed Form', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(66920, 0, 0, 0, 0, 0, 'Corrupted Taran Zhu', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(66945, 0, 0, 0, 0, 0, 'Meat Pile', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(67072, 0, 0, 0, 0, 0, 'Mean Townlong Yak', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(67074, 0, 0, 0, 0, 0, 'Angry Townlong Yak', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(67076, 0, 0, 0, 0, 0, 'Mean, Angry Townlong Yak', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(67078, 0, 0, 0, 0, 0, 'Angry, Stabby Townlong Yak', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(67079, 0, 0, 0, 0, 0, 'Mean, Smelly Townlong Yak', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(67080, 0, 0, 0, 0, 0, 'Mean, Smelly, Angry, Stabby, Very Bad Townlong Yak', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(68309, 0, 0, 0, 0, 0, 'General Purpose Bunny JMF (Shard of Archstone)', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(68461, 0, 0, 0, 0, 0, 'Grummle Packer', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(82164, 0, 0, 0, 0, 0, 'Archmage Khadgar', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(84677, 0, 0, 0, 0, 0, 'Stalker', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(97277, 0, 0, 0, 0, 0, 'Hexxed Frog', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(98289, 0, 0, 0, 0, 0, 'Curseborn Roc', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(106469, 0, 0, 0, 0, 0, 'Spider', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(108392, 0, 0, 0, 0, 0, 'Timeworn Oracle', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(110798, 0, 0, 0, 0, 0, 'Helmouth Warrior', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(114652, 0, 0, 0, 0, 0, 'Personal Murloc Egg', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0),
(116484, 0, 0, 0, 0, 0, 'Sigryn', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 0, 0, 1.0, 1.0, 1, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', 0);

-- creature_template_model: 38 rows
DELETE FROM `creature_template_model` WHERE `CreatureID` = 50125 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 61796 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 62087 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 62221 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 64055 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 64669 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 64670 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 64671 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 66193 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 66864 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 66920 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 66945 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 67072 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 67074 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 67076 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 67078 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 67079 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 67080 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 68309 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 68461 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 82164 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 84677 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97277 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98289 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106469 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 108392 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 110798 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114652 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116484 AND `Idx` IN (0);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(50125, 0, 36727, 1.0, 1.0, 0),
(61796, 0, 45975, 1.0, 1.0, 0),
(62087, 0, 32904, 1.0, 1.0, 0),
(62221, 0, 41414, 1.0, 1.0, 0),
(64055, 0, 43443, 1.0, 1.0, 0),
(64055, 1, 43444, 1.0, 1.0, 0),
(64055, 2, 43445, 1.0, 1.0, 0),
(64669, 0, 43631, 1.0, 1.0, 0),
(64670, 0, 45429, 1.0, 1.0, 0),
(64671, 0, 45430, 1.0, 1.0, 0),
(66193, 0, 28075, 1.0, 1.0, 0),
(66864, 0, 17457, 1.0, 1.0, 0),
(66920, 0, 41121, 1.0, 1.0, 0),
(66945, 0, 45513, 1.0, 1.0, 0),
(67072, 0, 40733, 1.0, 1.0, 0),
(67074, 0, 40733, 1.0, 1.0, 0),
(67076, 0, 40733, 1.0, 1.0, 0),
(67078, 0, 40733, 1.0, 1.0, 0),
(67079, 0, 40733, 1.0, 1.0, 0),
(67080, 0, 40733, 1.0, 1.0, 0),
(68309, 0, 31174, 1.0, 1.0, 0),
(68461, 0, 40786, 1.0, 1.0, 0),
(68461, 1, 40787, 1.0, 1.0, 0),
(68461, 2, 40788, 1.0, 1.0, 0),
(68461, 3, 40789, 1.0, 1.0, 0),
(82164, 0, 32546, 1.0, 1.0, 0),
(84677, 0, 16946, 1.0, 1.0, 0),
(97277, 0, 21950, 1.0, 1.0, 0),
(97277, 1, 14934, 1.0, 1.0, 0),
(98289, 0, 64987, 1.0, 1.0, 0),
(106469, 0, 43199, 1.0, 1.0, 0),
(106469, 1, 27718, 1.0, 1.0, 0),
(106469, 2, 35985, 1.0, 1.0, 0),
(108392, 0, 1079, 1.0, 1.0, 0),
(110798, 0, 25775, 1.0, 1.0, 0),
(110798, 1, 23553, 1.0, 1.0, 0),
(114652, 0, 47755, 1.0, 1.0, 0),
(116484, 0, 70496, 1.0, 1.0, 0);
