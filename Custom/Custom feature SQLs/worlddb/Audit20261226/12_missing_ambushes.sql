-- Quests a player could not finish on the rebuilt maps (2026-12-26)
--
-- Bots get the credit for these goals at the map marker, so nobody noticed that something is missing for players.
-- Run any time, works from the next server start. Can be run twice. Way back: 12_missing_ambushes_revert.sql

-- Creatures: the three kidnappers of Lard Lost His Lunch, and the robbers of the Undercroft with their leader
DELETE FROM `creature_template` WHERE `entry` IN (4111886, 4111887, 4114748);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(4111886, 0, 0, 0, 0, 0, 'Mercutio Filthgorger', NULL, NULL, 0, 152, 152, 2, 16, 0, 1, 1.14286, 1, 1, 18, 0, 0, 0.72778, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 7, 0, 4111886, 0, 0, 0, 0, 110, 409, 'SmartAI', 0, 1, 1.356496, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(4111887, 0, 0, 0, 0, 0, 'Crypt Robber', NULL, NULL, 0, 152, 152, 2, 16, 0, 1, 1.14286, 1, 1, 18, 0, 0, 0.547203, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 7, 0, 3611290, 0, 0, 0, 0, 110, 409, '', 0, 1, 0.678248, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(4114748, 0, 0, 0, 0, 0, 'Vilebranch Kidnapper', NULL, NULL, 0, 147, 147, 2, 795, 0, 1, 1.14286, 1, 1, 18, 0, 0, 0.495309, 2000, 2000, 1, 1, 1, 32768, 2048, 0, 0, 7, 0, 4114748, 0, 0, 0, 0, 351, 463, 'SmartAI', 0, 1, 0.692263, 1, 1, 1, 0, 0, 1, 0, 64, '', 12340);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (4111886, 4111887, 4114748);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(4111886, 0, 11830, 1, 1, 12340),
(4111887, 0, 11831, 1, 1, 12340),
(4111887, 1, 11832, 1, 1, 12340),
(4111887, 2, 11833, 1, 1, 12340),
(4111887, 3, 11834, 1, 1, 12340),
(4114748, 0, 28248, 1, 1, 12340),
(4114748, 1, 6513, 1, 1, 51831);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (4111886, 4111887, 4114748);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(4111886, 1, 3346, 13610, 0, 18019),
(4111887, 1, 3346, 13609, 0, 18019),
(4114748, 1, 1909, 0, 0, 18019);

DELETE FROM `creature_text` WHERE `CreatureID` = 4114748;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(4114748, 0, 0, 'Another fool falls for the trap!', 12, 0, 100, 0, 0, 0, 10003, 0, 'Vilebranch Kidnapper'),
(4114748, 0, 1, 'Dinner has arrived!', 12, 0, 100, 0, 0, 0, 10004, 0, 'Vilebranch Kidnapper'),
(4114748, 0, 2, 'The High Priestess will feast on your bones!', 12, 0, 100, 0, 0, 0, 10005, 0, 'Vilebranch Kidnapper');

DELETE FROM `creature_loot_template` WHERE `Entry` IN (4111886, 4114748);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(4111886, 14613, 0, 100, 1, 1, 0, 1, 1, 'Mercutio Filthgorger - Taelan''s Hammer'),
(4114748, 19034, 0, 100, 1, 1, 0, 1, 1, 'Vilebranch Kidnapper - Lard''s Lunch');

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (4111886, 4114748) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(4111886, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 6000, 8000, 0, 0, 11, 14516, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Mercutio Filthgorger - In Combat - Cast ''Strike'''),
(4111886, 0, 1, 0, 0, 0, 100, 0, 6000, 8000, 8000, 11000, 0, 0, 11, 12540, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Mercutio Filthgorger - In Combat - Cast ''Gouge'''),
(4111886, 0, 2, 0, 9, 0, 100, 0, 0, 0, 6000, 10000, 0, 5, 11, 11971, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Mercutio Filthgorger - Within 0-5 Range - Cast ''Sunder Armor'''),
(4114748, 0, 0, 0, 7, 0, 100, 512, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Vilebranch Kidnapper - On Evade - Despawn Instant'),
(4114748, 0, 1, 0, 12, 0, 100, 1, 0, 20, 0, 0, 0, 0, 11, 7160, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Vilebranch Kidnapper - Target Between 0-20% Health - Cast ''Execute'' (No Repeat)'),
(4114748, 0, 2, 0, 2, 0, 100, 1, 0, 15, 0, 0, 0, 0, 25, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Vilebranch Kidnapper - Between 0-15% Health - Flee For Assist (No Repeat)'),
(4114748, 0, 3, 0, 4, 0, 100, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Vilebranch Kidnapper - On Aggro - Say Line 0 (No Repeat)');

-- Lard's Picnic Basket: a click calls the three kidnappers, as on the old map
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4779910 AND `source_type` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(4779910, 1, 0, 1, 70, 0, 100, 0, 2, 0, 0, 0, 0, 0, 12, 4114748, 4, 30000, 1, 0, 0, 8, 0, 0, 0, 0, 421.357, -4806.02, 11.9855, 3.12414, 'Lard''s Picnic Basket - On Gameobject State Changed - Summon Creature ''Vilebranch Kidnapper'''),
(4779910, 1, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 4114748, 4, 30000, 1, 0, 0, 8, 0, 0, 0, 0, 399.936, -4824.07, 9.13856, 5.39307, 'Lard''s Picnic Basket - On Gameobject State Changed - Summon Creature ''Vilebranch Kidnapper'''),
(4779910, 1, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 4114748, 4, 30000, 1, 0, 0, 8, 0, 0, 0, 0, 378.172, -4784.85, -2.44194, 4.29351, 'Lard''s Picnic Basket - On Gameobject State Changed - Summon Creature ''Vilebranch Kidnapper''');

UPDATE `gameobject_template` SET `AIName` = 'SmartGameObjectAI' WHERE `entry` = 4779910;

-- Of Forgotten Memories: the Loose Dirt Mound and Tirion Fordring's Grave were missing in the Eastern Plaguelands
DELETE FROM `gameobject_template` WHERE `entry` = 4777240;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(4777240, 10, 20, 'Loose Dirt Mound', '', '', '', 1, 43, 205781, 4605759, 3000, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 11723);

DELETE FROM `gameobject_template_addon` WHERE `entry` = 4777240;
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`) VALUES
(4777240, 0, 4, 0, 0, 0, 0, 0, 0);

DELETE FROM `event_scripts` WHERE `id` = 4605759;
INSERT INTO `event_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`, `dataint`, `x`, `y`, `z`, `o`) VALUES
(4605759, 2, 10, 4111886, 600000, 0, 1571.63, -3276, 88.88, 6.05),
(4605759, 6, 10, 4111887, 600000, 0, 1569.4, -3272, 88.15, 0.28),
(4605759, 6, 10, 4111887, 600000, 0, 1572.08, -3278, 89.31, 0.34),
(4605759, 6, 10, 4111887, 600000, 0, 1576.6, -3275, 89.08, 0.16);

DELETE FROM `gameobject` WHERE `guid` IN (9037600, 9037601) AND `id` IN (177239, 4777240);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(9037600, 4777240, 751, 0, 0, 1, 1, 1557.35, -3281.02, 86.6763, -0.087267, 0, 0, -0.0436197, 0.999048, 2, 100, 1, '', 0, NULL),
(9037601, 177239, 751, 0, 0, 1, 1, 1556.88, -3284.6, 86.2749, -0.10472, 0, 0, -0.0523361, 0.99863, 900, 100, 1, '', 0, NULL);

-- Map markers of old quests that lay beyond the edge of the map: they now point to the map where the place is
-- Felbound Ancients: Teldrassil
UPDATE `quest_poi` SET `MapID` = 1, `WorldMapAreaId` = 381 WHERE `QuestID` = 104441 AND `ObjectiveIndex` = 4 AND `MapID` = 750;
-- A Reliquary of Purity: Silithus
UPDATE `quest_poi` SET `MapID` = 1, `WorldMapAreaId` = 261 WHERE `QuestID` = 105527 AND `ObjectiveIndex` = 4 AND `MapID` = 750;
-- Flawless Fel Essence: Blasted Lands
UPDATE `quest_poi` SET `MapID` = 0, `WorldMapAreaId` = 19 WHERE `QuestID` = 107602 AND `ObjectiveIndex` = 6 AND `MapID` = 750;
-- Stave of the Ancients: Un'Goro Crater, Burning Steppes, Silithus
UPDATE `quest_poi` SET `MapID` = 752, `WorldMapAreaId` = 1297 WHERE `QuestID` = 107636 AND `ObjectiveIndex` = 4 AND `MapID` = 750;
-- (Burning Steppes)
UPDATE `quest_poi` SET `MapID` = 753, `WorldMapAreaId` = 1301 WHERE `QuestID` = 107636 AND `ObjectiveIndex` = 5 AND `MapID` = 750;
-- (Silithus)
UPDATE `quest_poi` SET `MapID` = 1, `WorldMapAreaId` = 261 WHERE `QuestID` = 107636 AND `ObjectiveIndex` = 6 AND `MapID` = 750;

-- Warsong Supplies: the axe shipment lies in Booty Bay and had no marker at all
DELETE FROM `quest_poi` WHERE `QuestID` = 206571 AND `id` = 6;
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `VerifiedBuild`) VALUES
(206571, 6, 5, 0, 37, 0, 0, 3, 0);

DELETE FROM `quest_poi_points` WHERE `QuestID` = 206571 AND `Idx1` = 6;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(206571, 6, 0, -14327, 562, 0);

-- The Videre Elixir: Gregan Brewspewer and the rest of its story are not on our maps, so Donova Snowden no longer offers it
DELETE FROM `creature_queststarter` WHERE `id` = 3709298 AND `quest` = 103909;
