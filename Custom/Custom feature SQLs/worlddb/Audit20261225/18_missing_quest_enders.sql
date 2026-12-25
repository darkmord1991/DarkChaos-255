-- Six quests that nobody could hand in, or bots could not
-- For the database acore_world. Can be run again. Takes effect at the next restart. Undo: 18_missing_quest_enders_revert.sql

-- 29284 Aid of the Ancients (Matoclaw, Hyjal): Elderlimb at Malfurion's Breach (map 861) was missing.
-- 29202 The Fate of Runetotem (Matoclaw, Hyjal): Dorda'en Nightweaver at the Sanctuary of Malorne was missing.
DELETE FROM `creature_template` WHERE `entry` IN (3652488, 3652986);
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `rank`, `DamageModifier`, `unit_class`, `unit_flags`, `unit_flags2`, `type`, `type_flags`, `HealthModifier`, `VerifiedBuild`) VALUES
(3652488, 'Elderlimb', 'Ancient of Lore', 128, 128, 2, 2252, 2, 0.8, 0.571429, 1, 1.33208, 1, 512, 2048, 10, 266240, 5, 15595),
(3652986, 'Dorda''en Nightweaver', 'Hamuul''s Attendant', 128, 128, 2, 2252, 2, 1, 1.14286, 0, 1.33208, 1, 512, 2048, 7, 0, 3, 15595);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (3652488, 3652986);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(3652488, 0, 34201, 1, 1),
(3652986, 0, 38116, 1, 1);
DELETE FROM `creature_model_info` WHERE `DisplayID` = 38116;
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`) VALUES
(38116, 0.389, 1.5, 0, 0);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 3652986;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(3652986, 1, 5276, 0, 0);
DELETE FROM `creature` WHERE `guid` IN (15351030, 15351031) AND `id` IN (3652488, 3652986);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `Comment`) VALUES
(15351030, 3652488, 861, 1, 1, 0, 995.68, 412.446, 40.9031, 5.63741, 300, 'DC: takes quest 29284'),
(15351031, 3652986, 750, 1, 1, 1, 4425.33, -2099.69, 1205.68, 0.119988, 300, 'DC: takes quest 29202');

-- 29335 Into Slashing Winds: Cyclonas stands in Uldum (map 752) already.
-- 30129 The Mogu Agenda: the Kang at Thunder Cleft takes it too and gives 30128 The Pools of Youth. A player's own Kang goes on doing both; bots only know the one with a fixed place.
DELETE FROM `creature_questender` WHERE (`id` = 3652488 AND `quest` = 29284) OR (`id` = 3652986 AND `quest` = 29202) OR (`id` = 53524 AND `quest` = 29335) OR (`id` = 56112 AND `quest` = 30129);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(3652488, 29284),
(3652986, 29202),
(53524, 29335),
(56112, 30129);
DELETE FROM `creature_queststarter` WHERE `id` = 56112 AND `quest` = 30128;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(56112, 30128);

-- 28189 Do the Right Thing (Hillsbrad, map 751): a window took it in Cataclysm, now the shovel that gives it does.
DELETE FROM `gameobject_questender` WHERE `id` = 4806944 AND `quest` = 28189;
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES
(4806944, 28189);

-- 25945 We're Here to Do One Thing, Maybe Two...: leads to the Fold in Stonetalon, which has no people on map 750. No longer offered.
DELETE FROM `creature_queststarter` WHERE `id` = 3641678 AND `quest` = 25945;
