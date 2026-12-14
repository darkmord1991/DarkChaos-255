-- DarkChaos: Twilight Highlands (map 753) rider vehicles, 2026-12-13. VehicleId from nelt_world; riders
-- (vehicle_template_accessory) from nelt_world, else cata_world. Every vehicle here already has the 46598
-- npc_spellclick_spells row the accessory loader needs.
--
-- APPLY ONLY AFTER these staged DBCs from K:\Dark-Chaos\retailextracts\_stage_vehicles_20261213
-- are in that server's data/dbc, then restart. Vehicle + VehicleSeat: vehicles
-- 613, 1166, 1168, 1250, 1310, 1312, 1330, 1347, 1352, 1353, 1404, 1408, 1517 (528 is stock).
-- CreatureDisplayInfo + CreatureDisplayInfoExtra + ItemDisplayInfo: the rider's displays 30870-30873.
-- The client needs the same DBCs and the 4 staged bake textures.
-- Without the DBC rows the core logs the id and resets VehicleId to 0 (no harm). Re-runnable: updates are
-- guarded by the old value, inserts are DELETE + INSERT, so it also runs on top of the earlier version
-- of this file. Revert: 22_vehicles_revert.sql.
--
-- AI: with an empty AIName the core gives a vehicle VehicleAI (permit 800), which never attacks
-- (CombatAI.h: AttackStart/MoveInLineOfSight are empty). Thundermar War Gryphon 47186:
-- hostile and attackable, SmartAI in the source, AIName empty here, so AggressorAI is set by name.
-- (Before any vehicle SQL the import's click flag gave them NullCreatureAI: they never fought back.)
-- The other vehicles keep their SmartAI, or are faction 35 / immune / click-flagged and fought nothing.
-- Click flag: the core sets UNIT_NPC_FLAG_SPELLCLICK at spawn when a seat can be entered and clears it
-- once riders fill those seats (Vehicle.cpp), whatever the DB says.
-- After an attackable rider dies its seat can be entered, so the vehicle takes the click flag and any
-- player can sit on it (no control seat): 48197, 48256, 48739, 48790. Same as in the source data.

-- 1. VehicleId
-- 45526 Highbank Siege Tank (4 spawns) -> vehicle 528; rider 45524 seat 0
UPDATE `creature_template` SET `VehicleId` = 528 WHERE `entry` = 45526 AND `VehicleId` = 0;
-- 46088 Victor's Point Gryphon (39 spawns) -> vehicle 1166; rider 46084 seat 0
UPDATE `creature_template` SET `VehicleId` = 1166 WHERE `entry` = 46088 AND `VehicleId` = 0;
-- 46107 Victor's Point Gryphon (49 spawns) -> vehicle 1168; rider 46106 seat 0
UPDATE `creature_template` SET `VehicleId` = 1168 WHERE `entry` = 46107 AND `VehicleId` = 0;
-- 47186 Thundermar War Gryphon (35 spawns) -> vehicle 1250; rider 46321 seat 0
UPDATE `creature_template` SET `VehicleId` = 1250 WHERE `entry` = 47186 AND `VehicleId` = 0;
-- 47482 Jora "Nobbly" Wildwing (1 spawn) -> vehicle 613; rider 37977 seat 0
UPDATE `creature_template` SET `VehicleId` = 613 WHERE `entry` = 47482 AND `VehicleId` = 0;
-- 48197 Dragonmaw Black Drake (6 spawns) -> vehicle 1310; rider 48194 seat 0
UPDATE `creature_template` SET `VehicleId` = 1310 WHERE `entry` = 48197 AND `VehicleId` = 0;
-- 48256 Torth (1 spawn) -> vehicle 1312; rider 48257 seat 0
UPDATE `creature_template` SET `VehicleId` = 1312 WHERE `entry` = 48256 AND `VehicleId` = 0;
-- 48476 Firebeard War Gryphon (10 spawns) -> vehicle 1330; rider 48477 seat 0
UPDATE `creature_template` SET `VehicleId` = 1330 WHERE `entry` = 48476 AND `VehicleId` = 0;
-- 48739 Tentacle of Iso'rath (1 spawn) -> vehicle 1347; rider 48743 seat 0
UPDATE `creature_template` SET `VehicleId` = 1347 WHERE `entry` = 48739 AND `VehicleId` = 0;
-- 48790 Tentacle of Iso'rath (1 spawn) -> vehicle 1352; rider 48789 seat 0
UPDATE `creature_template` SET `VehicleId` = 1352 WHERE `entry` = 48790 AND `VehicleId` = 0;
-- 48794 Tentacle of Iso'rath (1 spawn) -> vehicle 1353; rider 48793 seat 0
UPDATE `creature_template` SET `VehicleId` = 1353 WHERE `entry` = 48794 AND `VehicleId` = 0;
-- 49683 Wildhammer Stormtalon (54 spawns) -> vehicle 1404; rider 49684 seat 0
UPDATE `creature_template` SET `VehicleId` = 1404 WHERE `entry` = 49683 AND `VehicleId` = 0;
-- 49848 Krazz Cannon (12 spawns) -> vehicle 1408; rider 49849 seat 0
UPDATE `creature_template` SET `VehicleId` = 1408 WHERE `entry` = 49848 AND `VehicleId` = 0;
-- 50612 Wildhammer Gryphon (6 spawns) -> vehicle 1517; rider 50603 seat 0
UPDATE `creature_template` SET `VehicleId` = 1517 WHERE `entry` = 50612 AND `VehicleId` = 0;

-- 2. Click flag off where the import set it (cosmetic on a vehicle: the core redoes it from the seats).
--    Left on the other vehicles here: without the DBC rows they would otherwise lose NullCreatureAI.
UPDATE `creature_template` SET `npcflag` = `npcflag` & ~16777216
    WHERE `entry` IN (45526, 47186) AND `npcflag` & 16777216;

-- 3. AI kept by name (only while AIName is still empty)
UPDATE `creature_template` SET `AIName` = 'AggressorAI' WHERE `entry` IN (47186) AND `AIName` = '';

-- 4. Riders of the vehicles that had none here (minion/summontype/summontimer as in the source)
DELETE FROM `vehicle_template_accessory` WHERE `entry` IN (46088, 46107, 47482, 48197, 48256, 48476);
DELETE FROM `vehicle_template_accessory` WHERE `entry` IN (48739, 48790, 48794, 49683, 49848, 50612);
INSERT INTO `vehicle_template_accessory` (`entry`, `accessory_entry`, `seat_id`, `minion`, `description`, `summontype`,
    `summontimer`) VALUES
(46088, 46084, 0, 1, 'Victor''s Point Gryphon - Victor''s Point Wildhammer', 8, 0),
(46107, 46106, 0, 1, 'Victor''s Point Gryphon', 8, 0),
(47482, 37977, 0, 1, '', 6, 0),
(48197, 48194, 0, 1, 'Dragonmaw Black Drake - Dragonmaw Skyclaw', 8, 0),
(48256, 48257, 0, 1, 'Torth - Narkrall Rakeclaw', 8, 0),
(48476, 48477, 0, 1, 'Firebeard War Gryphon', 8, 0),
(48739, 48743, 0, 1, 'Tentacle of Iso''rath - Hargoth Dimblaze', 8, 0),
(48790, 48789, 0, 1, 'Tentacle of Iso''rath - Stormcaller Jalara', 8, 0),
(48794, 48793, 0, 1, 'Tentacle of Iso''rath - Earthmender Duarn', 8, 0),
(49683, 49684, 0, 1, 'Wildhammer Stormtalon - Stormtalon Rider', 8, 0),
(49848, 49849, 0, 1, 'Krazz Cannon - Krazzworks Cannoneer', 8, 0),
(50612, 50603, 0, 1, 'Wildhammer Gryphon', 8, 0);

-- 5. Rider 37977 Wildhammer Mercenary (for 47482 Jora "Nobbly" Wildwing), TH step-3 rules from cata_world:
--    levels 33-34 kept (th_band leaves stock levels below 80 alone; the rider is NOT_SELECTABLE), loot 0
--    (none here), no SmartAI: of its source script the Stormhammer row needs spell 82837 (not here) and
--    the rest stores its summoner and reports its death to it, which is no simple script. Displays
--    30870-30873 (stock dwarf models 53/54, Extras 20532-20535 + ItemDisplayInfo 63433) are staged;
--    creature_model_info is Neltharion's; addon from Neltharion, equipment from cata_world.
DELETE FROM `creature_template` WHERE `entry` = 37977;
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`,
    `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`,
    `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`,
    `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`,
    `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`,
    `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`,
    `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`,
    `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(37977, 0, 0, 0, 0, 0, 'Wildhammer Mercenary', '', '', 0, 33, 34, 0, 1077, 0, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000,
    1, 1, 1, 33554432, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 2, 1, 1, 1, 0, 0, 1, 0, 0, '', 15595);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 37977;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
    `VerifiedBuild`) VALUES
(37977, 0, 30871, 1, 1, 15595),
(37977, 1, 30870, 1, 1, 15595),
(37977, 2, 30872, 1, 1, 15595),
(37977, 3, 30873, 1, 1, 15595);
DELETE FROM `creature_template_addon` WHERE `entry` = 37977;
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(37977, 0, 0, 0, 1, 0, 0, NULL);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 37977;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(37977, 1, 2182, 0, 12523, 15595);
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (30870, 30871, 30872, 30873);
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`,
    `VerifiedBuild`) VALUES
(30870, 0.347, 1.5, 0, 0, 15595),
(30871, 0.347, 1.5, 1, 0, 15595),
(30872, 0.347, 1.5, 0, 0, 15595),
(30873, 0.347, 1.5, 1, 0, 15595);

-- Check: every vehicle should list its VehicleId, its rider and a 46598 spellclick row.
SELECT `creature_template`.`entry`, `VehicleId`, `AIName`, `accessory_entry`, `seat_id`, `spell_id`
FROM `creature_template`
LEFT JOIN `vehicle_template_accessory` ON `vehicle_template_accessory`.`entry` = `creature_template`.`entry`
LEFT JOIN `npc_spellclick_spells` ON `npc_entry` = `creature_template`.`entry`
WHERE `creature_template`.`entry` IN (45526, 46088, 46107, 47186, 47482, 48197, 48256, 48476, 48739, 48790, 48794,
    49683, 49848, 50612);
