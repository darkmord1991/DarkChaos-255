-- Quests that no player could finish: items without their spell, missing drops, one missing creature, one locked cage (2026-12-25)
-- For the database acore_world. Can be run again. Takes effect at the next restart. Undo: 01_quest_repairs_revert.sql
--
--   28000 Do the Imp-Possible        the Enchanted Imp Sack had no spell
--   29164 Perfecting Your Howl       the Fang of the Wolf had no spell, the bodies did not answer to it
--   25294 Walking the Dog            leash and meat had no spell
--   27161 The Endless Flow           the Hand Grenades had no spell (a help in 27164 too)
--   27932, 25923                     axe and totem help again (both quests could be done without)
--   27478, 26526, 26369              ring and tablet were not in the loot of their bosses
--   13542 Against the Wind           the cyclones dropped no bracers
--   28602, 27517 Be Prepared         the Tomb-Robbers with the rope were never brought to our Uldum
--   30607 Hozen Love Their Keys      the caged yeti could not be clicked; it now needs the quest and the key
--   30650, 30655 Pandaren Prisoners  one step near a prisoner gave all eight credits; now each one is freed with a click
--   25574 Flames from Above          Tholo's Horn has no spell in the client; the dragon now comes when a player with
--                                    the quest walks up to the infiltrators' camp in Hyjal
-- The spells of the items above are all in the client and on the server already.

-- items get their spell, its cooldown and the "can be used" mark
UPDATE `item_template` SET `spellid_1` = 74142, `spelltrigger_1` = 0, `spellcooldown_1` = 2000, `Flags` = 64 WHERE `entry` = 52708;
UPDATE `item_template` SET `spellid_1` = 74138, `spelltrigger_1` = 0, `spellcooldown_1` = 20000, `Flags` = 64 WHERE `entry` = 52717;
UPDATE `item_template` SET `spellid_1` = 77770, `spelltrigger_1` = 0, `spellcooldown_1` = 20000, `Flags` = 64 WHERE `entry` = 56207;
UPDATE `item_template` SET `spellid_1` = 82747, `spelltrigger_1` = 0, `spellcooldown_1` = 10000, `Flags` = 64 WHERE `entry` = 60490;
UPDATE `item_template` SET `spellid_1` = 83108, `spelltrigger_1` = 0, `spellcooldown_1` = 1000, `Flags` = 64 WHERE `entry` = 60849;
UPDATE `item_template` SET `spellid_1` = 88354, `spelltrigger_1` = 0, `spellcooldown_1` = -1, `Flags` = 64 WHERE `entry` = 62899;
UPDATE `item_template` SET `spellid_1` = 97605, `spelltrigger_1` = 0, `spellcooldown_1` = -1, `Flags` = 64 WHERE `entry` = 69235;

-- drops
DELETE FROM `creature_loot_template` WHERE (`Entry` = 4145734 AND `Item` = 61312) OR (`Entry` = 4142877 AND `Item` = 58241) OR (`Entry` = 3732985 AND `Item` = 44868) OR (`Entry` = 45765 AND `Item` = 61321);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(4145734, 61312, 0, 100, 1, 1, 0, 1, 1, 'Relios the Relic Keeper - Dalaran Archmage''s Signet Ring'),
(4142877, 58241, 0, 100, 1, 1, 0, 1, 1, 'Morta''gya the Keeper - Tablet of Shadra'),
(3732985, 44868, 0, 50, 1, 1, 0, 1, 1, 'Frenzied Cyclone - Frenzied Cyclone Bracers'),
(45765, 61321, 0, 100, 1, 1, 0, 2, 3, 'Tormented Tomb-Robber - Piece of Rope');

-- the Tomb-Robber: health and damage as the pygmies next door
DELETE FROM `creature_template` WHERE `entry` = 45765;
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(45765, 0, 0, 0, 0, 0, 'Tormented Tomb-Robber', '', '', 0, 162, 162, 2, 14, 0, 1, 1, 1, 1, 20, 0, 0, 0.8001, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 6, 0, 45765, 0, 0, 0, 0, 16200, 29160, '', 0, 1, 0.9115, 1, 1, 1, 0, 0, 1, 0, 0, '', 15595);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 45765;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(45765, 0, 11078, 1, 1, 18414);

DELETE FROM `creature` WHERE `id` = 45765 AND `guid` IN (7762801, 7762802);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(7762801, 45765, 752, 16875, 5431, 1, 1, 0, -9115.43, -1618.74, -170.827, 4.78221, 60, 8, 0, 53681, 0, 1, 0, 0, 0, '', 0, 0, 'DC quest 28602: tomb-robber with rope'),
(7762802, 45765, 752, 16875, 5431, 1, 1, 0, -9176.29, -1405.92, -170.827, 2.00713, 60, 8, 0, 53681, 0, 1, 0, 0, 0, '', 0, 0, 'DC quest 28602: tomb-robber with rope');

-- the caged yeti: a click with the quest and the key
UPDATE `creature_template` SET `npcflag` = 16777216, `AIName` = 'SmartAI' WHERE `entry` = 59421;

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 59421;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(59421, 56685, 1, 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 59421;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 59421, 56685, 0, 0, 9, 0, 30607, 0, 0, 0, 0, 0, '', 'DC: free Old Poot Poot only with quest 30607'),
(18, 59421, 56685, 0, 0, 2, 0, 80535, 1, 0, 0, 0, 0, '', 'DC: and with the Yeti Shackle Key');

-- the prisoners: a click with one of the two quests
UPDATE `creature_template` SET `npcflag` = 16777216 WHERE `entry` = 60038;

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 60038;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(60038, 56685, 1, 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 60038;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 60038, 56685, 0, 0, 9, 0, 30650, 0, 0, 0, 0, 0, '', 'DC: free a prisoner only with quest 30650'),
(18, 60038, 56685, 0, 1, 9, 0, 30655, 0, 0, 0, 0, 0, '', 'DC: free a prisoner only with quest 30655');

-- the bodies in the Regrowth answer to the howl
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (3652791, 3652794);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (59421, 60038, 3652791, 3652794);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(59421, 0, 0, 1, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 59421, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Old Poot Poot - On Click - Quest Credit (DC, quest 30607)'),
(59421, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 60015, 3, 60000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Old Poot Poot - Linked - The Freed Yeti Appears (DC)'),
(59421, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 30, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Old Poot Poot - Linked - Leave The Cage For 30 Seconds (DC)'),
(3652791, 0, 0, 1, 8, 0, 100, 0, 97605, 0, 1000, 1000, 0, 0, 33, 52819, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Charred Flamewaker - On Howl Over The Body - Quest Credit (DC, quest 29164)'),
(3652791, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Charred Flamewaker - Linked - Body Vanishes (DC)'),
(3652794, 0, 0, 1, 8, 0, 100, 0, 97605, 0, 1000, 1000, 0, 0, 33, 52819, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Brimstone Destroyer - On Howl Over The Body - Quest Credit (DC, quest 29164)'),
(3652794, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Brimstone Destroyer - Linked - Body Vanishes (DC)'),
(60038, 0, 0, 1, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 60038, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Pandaren Prisoner - On Click - Quest Credit (DC, quests 30650 and 30655)'),
(60038, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 91, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Pandaren Prisoner - Linked - Stand Up (DC)'),
(60038, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 3000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Pandaren Prisoner - Linked - Leave (DC)');

-- quest 25574: an unseen marker in the camp calls the dragon; its flight gives the credit as before
DELETE FROM `creature_template` WHERE `entry` = 3640857;
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(3640857, 0, 0, 0, 0, 0, 'Infiltrators'' Encampment Marker', '', '', 0, 1, 1, 0, 35, 0, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1, 1, 1, 1, 1, 0, 0, 1, 0, 128, '', 15595);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 3640857;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(3640857, 0, 328, 1, 1, 0);

DELETE FROM `creature` WHERE `id` = 3640857 AND `guid` = 7762803;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(7762803, 3640857, 750, 4923, 4923, 1, 1, 0, 5762.7, -3296.7, 1605, 0, 60, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'DC quest 25574: calls the Emerald Flameweaver');

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3640857;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3640857, 0, 0, 0, 10, 0, 100, 0, 1, 25, 40000, 40000, 1, 0, 12, 3640856, 3, 60000, 0, 0, 0, 8, 0, 0, 0, 0, 5734.722, -3301.18, 1622.117, 0.6, 'Infiltrators'' Encampment Marker - Player In Sight - Summon Emerald Flameweaver (DC, quest 25574)');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 3640857;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 3640857, 0, 0, 9, 0, 25574, 0, 0, 0, 0, 0, '', 'DC: the dragon comes only with quest 25574');
