-- Naxxramas (map 2921): the 97 stock creatures of the raid get level 160 copies of their own, with abilities.
-- For acore_world. Safe to run twice. Way back: 12_stock_trash_gets_behaviour_undo.sql
-- NOT YET: runs together with the new spells (Spell.dbc, ids 947001 to 947140) and the build that knows them.
--
-- Plagued Deathhounds, Spirits, Necro Stalkers, Doom and Death Touched Warriors, Vindicators, Necro Knight Guardians and the one Death Lord
-- were the rows of the Northrend raid: level 61, and all but the Necro Stalker without a single ability. New entries 351100 to 351107.
-- Our own: a Plagued Deathhound bursts when it dies (damage and slow around it), so a pack should not die in one heap.

DELETE FROM `creature_template` WHERE `entry` IN (351100, 351101, 351102, 351103, 351104, 351105, 351106, 351107);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (351100, 351101, 351102, 351103, 351104, 351105, 351106, 351107);
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (351100, 351101, 351102, 351103, 351104, 351105, 351106, 351107);
DELETE FROM `creature_template_addon` WHERE `entry` IN (351100, 351101, 351102, 351103, 351104, 351105, 351106, 351107);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (351100, 351101, 351102, 351103, 351104, 351105, 351106, 351107);

INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `speed_walk`, `speed_run`, `detection_range`, `rank`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags2`, `family`, `type`, `type_flags`, `lootid`, `PetSpellDataId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HealthModifier`, `movementId`, `CreatureImmunitiesId`, `VerifiedBuild`) VALUES
(351100, 'Plagued Deathhound', 161, 161, 2, 16, 2, 2.14286, 20, 1, 1.7216, 2000, 2000, 1, 2048, 0, 1, 8, 0, 0, 0, 0, 'SmartAI', 0, 6.8979, 191, -403, 12340),
(351101, 'Spirit of Naxxramas', 161, 161, 2, 21, 1, 1.42857, 20, 1, 1.7216, 2000, 2000, 1, 2048, 0, 6, 8, 0, 0, 987, 3951, 'SmartAI', 1, 10.9739, 144, -390, 12340),
(351102, 'Necro Stalker', 161, 161, 2, 312, 1, 1.42857, 20, 1, 1.7216, 2000, 2000, 1, 2048, 3, 1, 9, 100004, 13149, 0, 0, 'SmartAI', 0, 8.1521, 147, -416, 12340),
(351103, 'Doom Touched Warrior', 161, 161, 2, 21, 1, 1.42857, 20, 1, 1.7216, 2000, 2000, 1, 2048, 0, 7, 8, 0, 0, 0, 0, 'SmartAI', 1, 5.0167, 144, -385, 12340),
(351104, 'Death Touched Warrior', 161, 161, 2, 21, 1, 1.42857, 20, 1, 5.8753, 2000, 2000, 1, 2048, 0, 7, 8, 0, 0, 0, 0, 'SmartAI', 0, 4.1151, 144, -385, 12340),
(351105, 'Deathknight Vindicator', 162, 162, 2, 21, 2.2, 1.14286, 20, 1, 8.8081, 1000, 2000, 1, 2048, 0, 6, 8, 0, 0, 1067, 4269, 'SmartAI', 1, 13.1939, 164, -93, 12340),
(351106, 'Necro Knight Guardian', 162, 162, 2, 21, 1, 1.71429, 20, 1, 6.3763, 1200, 2000, 1, 2048, 0, 6, 8, 0, 0, 1067, 4269, 'SmartAI', 1, 6.597, 164, -403, 12340),
(351107, 'Death Lord', 161, 161, 2, 21, 1, 1.14286, 20, 1, 8.3583, 2000, 2000, 1, 2048, 0, 6, 72, 0, 0, 0, 0, 'SmartAI', 0, 46.2952, 144, -93, 12340);

INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`)
SELECT 351100, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild` FROM `creature_template_model` WHERE `CreatureID` = 16448;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`)
SELECT 351101, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild` FROM `creature_template_model` WHERE `CreatureID` = 16449;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`)
SELECT 351102, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild` FROM `creature_template_model` WHERE `CreatureID` = 16453;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`)
SELECT 351103, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild` FROM `creature_template_model` WHERE `CreatureID` = 16157;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`)
SELECT 351104, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild` FROM `creature_template_model` WHERE `CreatureID` = 16158;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`)
SELECT 351105, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild` FROM `creature_template_model` WHERE `CreatureID` = 16451;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`)
SELECT 351106, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild` FROM `creature_template_model` WHERE `CreatureID` = 16452;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`)
SELECT 351107, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild` FROM `creature_template_model` WHERE `CreatureID` = 16861;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`)
SELECT 351103, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild` FROM `creature_equip_template` WHERE `CreatureID` = 16157;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`)
SELECT 351104, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild` FROM `creature_equip_template` WHERE `CreatureID` = 16158;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`)
SELECT 351105, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild` FROM `creature_equip_template` WHERE `CreatureID` = 16451;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`)
SELECT 351106, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild` FROM `creature_equip_template` WHERE `CreatureID` = 16452;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`)
SELECT 351107, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild` FROM `creature_equip_template` WHERE `CreatureID` = 16861;

INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(351100, 0, 0, 0, 9, 0, 100, 0, 3000, 6000, 9000, 13000, 0, 5, 11, 947098, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Plagued Deathhound - Within 0-5 Range - Cast Flesh Rot'),
(351100, 0, 1, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 947106, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Plagued Deathhound - On Just Died - Cast Slime Burst'),
(351101, 0, 0, 0, 9, 0, 100, 0, 2000, 4000, 7000, 10000, 0, 30, 11, 947060, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Spirit of Naxxramas - Within 0-30 Range - Cast Shadow Bolt Volley'),
(351101, 0, 1, 0, 2, 0, 100, 1, 0, 50, 0, 0, 0, 0, 11, 28440, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Spirit of Naxxramas - Between 0-50% Health - Cast Veil of Shadow'),
(351102, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 947057, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Necro Stalker - On Aggro - Cast Poison Charge'),
(351102, 0, 1, 0, 0, 0, 100, 0, 4000, 7000, 8000, 12000, 0, 0, 11, 947085, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Necro Stalker - In Combat - Cast Acid Spit'),
(351103, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 9000, 12000, 0, 0, 11, 13737, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Doom Touched Warrior - In Combat - Cast Mortal Strike'),
(351103, 0, 1, 0, 0, 0, 100, 0, 6000, 9000, 14000, 18000, 0, 0, 11, 947054, 0, 0, 0, 0, 0, 5, 30, 0, 0, 0, 0, 0, 0, 0, 'Doom Touched Warrior - In Combat - Cast Aura of Agony'),
(351104, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 6000, 9000, 0, 0, 11, 947008, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Death Touched Warrior - In Combat - Cast Cleave'),
(351104, 0, 1, 0, 0, 0, 100, 0, 5000, 9000, 12000, 16000, 0, 0, 11, 947053, 0, 0, 0, 0, 0, 5, 30, 0, 0, 0, 0, 0, 0, 0, 'Death Touched Warrior - In Combat - Cast Death Coil'),
(351105, 0, 0, 0, 0, 0, 100, 0, 4000, 7000, 9000, 13000, 0, 0, 11, 16856, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deathknight Vindicator - In Combat - Cast Mortal Strike'),
(351105, 0, 1, 0, 9, 0, 100, 0, 6000, 9000, 12000, 16000, 0, 8, 11, 947046, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Deathknight Vindicator - Within 0-8 Range - Cast Whirlwind'),
(351106, 0, 0, 0, 9, 0, 100, 0, 3000, 6000, 15000, 20000, 0, 10, 11, 947104, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Necro Knight Guardian - Within 0-10 Range - Cast Frost Nova'),
(351106, 0, 1, 0, 9, 0, 100, 0, 5000, 8000, 9000, 13000, 0, 10, 11, 947105, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Necro Knight Guardian - Within 0-10 Range - Cast Cone of Cold'),
(351106, 0, 2, 0, 0, 0, 100, 0, 9000, 12000, 18000, 24000, 0, 0, 11, 29883, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Necro Knight Guardian - In Combat - Cast Blink'),
(351107, 0, 0, 0, 0, 0, 100, 0, 2000, 4000, 6000, 9000, 0, 0, 11, 947008, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Death Lord - In Combat - Cast Cleave'),
(351107, 0, 1, 0, 9, 0, 100, 0, 8000, 11000, 14000, 18000, 0, 8, 11, 947046, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Death Lord - Within 0-8 Range - Cast Whirlwind'),
(351107, 0, 2, 0, 9, 0, 100, 0, 5000, 7000, 10000, 14000, 0, 45, 11, 947052, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Death Lord - Within 0-45 Range - Cast Shadow Bolt Volley'),
(351107, 0, 3, 0, 2, 0, 100, 1, 0, 30, 0, 0, 0, 0, 11, 947003, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Death Lord - Between 0-30% Health - Cast Frenzy');

UPDATE `creature` SET `id` = 351100 WHERE `map` = 2921 AND `id` = 16448; -- Plagued Deathhound
UPDATE `creature` SET `id` = 351101 WHERE `map` = 2921 AND `id` = 16449; -- Spirit of Naxxramas
UPDATE `creature` SET `id` = 351102 WHERE `map` = 2921 AND `id` = 16453; -- Necro Stalker
UPDATE `creature` SET `id` = 351103 WHERE `map` = 2921 AND `id` = 16157; -- Doom Touched Warrior
UPDATE `creature` SET `id` = 351104 WHERE `map` = 2921 AND `id` = 16158; -- Death Touched Warrior
UPDATE `creature` SET `id` = 351105 WHERE `map` = 2921 AND `id` = 16451; -- Deathknight Vindicator
UPDATE `creature` SET `id` = 351106 WHERE `map` = 2921 AND `id` = 16452; -- Necro Knight Guardian
UPDATE `creature` SET `id` = 351107 WHERE `map` = 2921 AND `id` = 16861; -- Death Lord
