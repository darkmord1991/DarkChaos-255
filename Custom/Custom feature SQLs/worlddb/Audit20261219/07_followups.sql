-- Audit20261219 07: follow-ups of the round-2 audit on the custom maps
-- Generated 2026-12-19. Revert: 07_followups.revert.sql. Needs a worldserver restart (new creature
-- templates and spawns) and the 2026-12-19 taxi DBCs (TaxiNodes 9/15/57/220, TaxiPath 9810-9819).

-- 1. Nine clone NPCs lost the SAI conditions (type 22) of the entry they were copied from, so rows meant to
--    run only near a banner, during Winter Veil, while a quest is taken or in one area run always or
--    never as intended. The conditions are copied from the entry each clone's SAI came from (same row ids,
--    checked). Foulweald Warrior / Totemic: "attack the nearest player within 60 yd on reset" ran without
--    the Karang's Banner check, so they pulled from 60 yd. The Threshwackonator clone checks its own quest
--    102078 instead of 2078. Orgrimmar Grunt 3603296 (the conditioned row is not in the clone) and Mother
--    Rootwither 4030152 (not a copy of 30152) need nothing.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceId` = 0 AND `SourceEntry` IN (3603743, 3603750, 3623837, 3706669, 3715760, 3722834, 4101547, 4101548, 4106741);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`,
    `ConditionValue3`, `NegativeCondition`,
    `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 3, 3603743, 0, 0, 30, 1, 178205, 60, 0, 0,
    0, 0, '',
    'Requires GO in range'),
(22, 4, 3603750, 0, 0, 30, 1, 178205, 60, 0, 0,
    0, 0, '',
    'Requires GO in range'),
(22, 1, 3623837, 0, 0, 23, 1, 4325, 0, 0, 0,
    0, 0, '',
    'SAI Elm General Purpose Bunny spellcast Ritual Bunny Channel if at Quetz''lun''s Altar'),
(22, 7, 3623837, 0, 0, 23, 1, 4179, 0, 0, 0,
    0, 0, '',
    'Only run SAI at Emerald Dragonshrine'),
(22, 7, 3623837, 0, 1, 23, 1, 3979, 0, 0, 0,
    0, 0, '',
    'Only run SAI at Emerald Dragonshrine'),
(22, 1, 3706669, 0, 0, 9, 0, 102078, 0, 0, 1,
    0, 0, '',
    'The Threshwackonator 4000 - Default Gossip'),
(22, 2, 3706669, 0, 0, 9, 0, 102078, 0, 0, 0,
    0, 0, '',
    'The Threshwackonator 4000 - Gossip when Quest ID: 102078 taken'),
(22, 1, 3715760, 0, 0, 1, 0, 26218, 1, 0, 1,
    0, 0, '',
    'execute sai only if player has not Mistletoe Debuff'),
(22, 1, 3715760, 0, 0, 12, 0, 2, 0, 0, 0,
    0, 0, '',
    'execute sai only if Winter Veil'),
(22, 2, 3722834, 0, 0, 1, 0, 39601, 1, 0, 1,
    0, 0, '',
    'Event SAI triggred only if the player don''t have the aura 39601'),
(22, 3, 4101547, 0, 0, 8, 0, 24992, 0, 0, 1,
    0, 0, '',
    'event require quest not rewarded'),
(22, 3, 4101547, 0, 0, 9, 0, 24992, 0, 0, 1,
    0, 0, '',
    'event require quest not taken'),
(22, 3, 4101547, 0, 0, 28, 0, 24992, 0, 0, 1,
    0, 0, '',
    'event require quest not complete'),
(22, 3, 4101548, 0, 0, 8, 0, 24992, 0, 0, 1,
    0, 0, '',
    'event require quest not rewarded'),
(22, 3, 4101548, 0, 0, 9, 0, 24992, 0, 0, 1,
    0, 0, '',
    'event require quest not taken'),
(22, 3, 4101548, 0, 0, 28, 0, 24992, 0, 0, 1,
    0, 0, '',
    'event require quest not complete'),
(22, 3, 4106741, 0, 0, 9, 0, 8354, 0, 0, 0,
    0, 0, '',
    'SAI id 2 for NPC Innkeeper Norman can only run if player has quest Chicken Clucking for a '
    'Mint');

-- 2. The Threshwackonator 4100 clone 3706669 (map 750, quest 102078 "Gyromast's Revenge"): its SAI still
--    sends the stock gossip menu 21208, whose key option is gated on stock quest 2078, so a player on 102078
--    never sees it; and its escort waits for stock spawn 36625 (Gelkak on map 1), so it would never turn
--    hostile at the end. It now uses its own menu 3721208 (same text and option) gated on 102078, and
--    Gelkak's map-750 spawn 15800208.
UPDATE `smart_scripts` SET `action_param1` = 3721208
    WHERE `entryorguid` = 3706669 AND `source_type` = 0 AND `id` IN (0, 1) AND `action_param1` = 21208;
UPDATE `smart_scripts` SET `event_param1` = 3721208
    WHERE `entryorguid` = 3706669 AND `source_type` = 0 AND `id` IN (2) AND `event_param1` = 21208;
UPDATE `smart_scripts` SET `event_param1` = 15800208
    WHERE `entryorguid` = 3706669 AND `source_type` = 0 AND `id` IN (5) AND `event_param1` = 36625;
UPDATE `smart_scripts` SET `target_param1` = 15800208
    WHERE `entryorguid` = 370666901 AND `source_type` = 9 AND `id` = 0 AND `target_param1` = 36625;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 3721208;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`,
    `ConditionValue3`, `NegativeCondition`,
    `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 3721208, 0, 0, 0, 9, 0, 102078, 0, 0, 0,
    0, 0, '',
    'The Threshwackonator 4100 - show the key option only while quest 102078 is taken');

-- 3. The same bug in other SAI on the custom maps: a spawn guid of the source map kept in a copy. Each now
--    names the spawn at the same spot on its own map (checked: same entry, 0.0 yd).
--    Hyjal attackers: Baron Geddon (cata guid)
UPDATE `smart_scripts` SET `target_param1` = 9840843
    WHERE `entryorguid` = 3640148 AND `source_type` = 0 AND `id` IN (0, 7) AND `target_param1` = 384466;
UPDATE `smart_scripts` SET `target_param1` = 9840843
    WHERE `entryorguid` = 3640149 AND `source_type` = 0 AND `id` IN (4) AND `target_param1` = 384466;
--    Malyfous Darkhammer: Malyfous's Catalogue
UPDATE `smart_scripts` SET `target_param1` = 15800650
    WHERE `entryorguid` = 371063700 AND `source_type` = 9 AND `id` IN (1) AND `target_param1` = 49074;
--    Ruul Snowhoof: his cage (and its entry, 178147 -> 4078147)
UPDATE `smart_scripts` SET `target_param1` = 15800438
    WHERE `entryorguid` = 3712818 AND `source_type` = 0 AND `id` IN (0) AND `target_param1` = 48166;
UPDATE `smart_scripts` SET `target_param2` = 4078147
    WHERE `entryorguid` = 3712818 AND `source_type` = 0 AND `id` IN (0) AND `target_param2` = 178147;
--    Parqual Fintallas: himself
UPDATE `smart_scripts` SET `target_param1` = 16720113
    WHERE `entryorguid` = 4104488 AND `source_type` = 0 AND `id` IN (0, 5, 6, 10, 14, 19) AND `target_param1` = 32022;
--    Deepholm 44361 / 44362 (White Braid Channel): the import replaced nelt's "closest Generic Trigger LAB
--    28332 within 40 yd" by guid 350062, which exists nowhere. Back to nelt's target (one stands 35 yd away).
UPDATE `smart_scripts` SET `target_type` = 19, `target_param1` = 28332, `target_param2` = 40
    WHERE `entryorguid` IN (44361, 44362) AND `source_type` = 0 AND `id` = 0 AND `target_param1` = 350062;
--    Tiev Mordune 4107007 (751): his action list respawns two effect objects that exist on map 0 only.
--    They are spawned at the same spot on 751 (9012000-9012001, despawned until he calls them); the second
--    row also asked for the wrong entry (106528 for the Cleansing Water Aura 106529).
DELETE FROM `gameobject` WHERE `guid` IN (9012000, 9012001);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`,
    `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`,
    `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(9012000, 106528, 751, 0, 0, 1, 1, 417.169, 1822.22, 12.551, 2.74,
    0.0, 0.0, 0.979908, 0.19945, -180, 0, 1, '', 0, 'Audit20261219 07: Tiev Mordune, map-0 guid 15175'),
(9012001, 106529, 751, 0, 0, 1, 1, 417.05, 1822.39, 13.007, 0.035,
    0.0, 0.0, 0.017499, 0.999847, -180, 0, 1, '', 0, 'Audit20261219 07: Tiev Mordune, map-0 guid 15176');
UPDATE `smart_scripts` SET `target_param1` = 9012000
    WHERE `entryorguid` = 410700700 AND `source_type` = 9 AND `id` = 0 AND `target_param1` = 15175;
UPDATE `smart_scripts` SET `target_param1` = 9012001, `target_param2` = 106529
    WHERE `entryorguid` = 410700700 AND `source_type` = 9 AND `id` = 2 AND `target_param1` = 15176;

-- 4. Blood Seeker 3868: six spawns on Deepholm (646) use the stock Shadowfang Keep entry (level 20 elite).
--    They move to a Deepholm copy 6403868: level 124-126, normal rank and Deepholm stats like Stone Bat
--    42523 (whose loot it shares), and flight movement: their nelt paths fly 100-370 yd above the ground.
DELETE FROM `creature_template` WHERE `entry` = 6403868;
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`,
    `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`,
    `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`,
    `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`,
    `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`,
    `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`,
    `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`,
    `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`,
    `VerifiedBuild`) VALUES
(6403868, 0, 0, 0, 0, 0, 'Blood Seeker', '', NULL, 0,
    124, 126, 2, 24, 0, 1.0, 1.14286, 1.0, 1.0, 20.0,
    0, 0, 0.865697, 2000, 2000, 1.0, 1.0, 1, 64, 2048,
    0, 24, 1, 1, 42523, 0, 0, 12814, 0, 0,
    0, 'SmartAI', 1, 1.0, 0.994018, 1.0, 1.0, 1.0, 0, 121,
    1, 0, 0, '', 0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 6403868;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
    `VerifiedBuild`) VALUES
(6403868, 0, 1955, 1.0, 1.0, 0);
DELETE FROM `creature_template_spell` WHERE `CreatureID` = 6403868;
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`, `VerifiedBuild`) VALUES
(6403868, 0, 7140, 0);
DELETE FROM `creature_template_movement` WHERE `CreatureId` = 6403868;
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`,
    `Random`, `InteractionPauseTimer`) VALUES
(6403868, 0, 0, 1, 0, 0, 0, 0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 6403868 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`,
    `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`,
    `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`,
    `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(6403868, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 7000, 12000, 0, 0,
    11, 7140, 0, 0, 0, 0, 0, 2, 0, 0,
    0, 0, 0, 0, 0, 0, 'Blood Seeker - In Combat - Cast Expose Weakness');
UPDATE `creature` SET `id` = 6403868
    WHERE `id` = 3868 AND `map` = 646 AND `guid` IN (9534486, 9534487, 9534488, 9534489, 9534490, 9534491);

-- 5. Blackfathom Camp (west Ashenvale, map 750) has its Cata hub but no flight master: Solais (cata 34374)
--    was never imported. She is added as 3734374 (a copy of Myre Moonglide 3634378, the next flight master
--    south) at her Cata spot; her look 33326 is not in our CreatureDisplayInfo, so she wears Thyssiana's
--    night elf look 2415. Her TaxiNodes row 57 (Cata node 338) links to Astranaar, Grove of the Ancients
--    and Emerald Sanctuary in the 2026-12-19 taxi DBCs.
DELETE FROM `creature_template` WHERE `entry` = 3734374;
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`,
    `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`,
    `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`,
    `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`,
    `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`,
    `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`,
    `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`,
    `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`,
    `VerifiedBuild`) VALUES
(3734374, 0, 0, 0, 0, 0, 'Solais', 'Flight Master', '', 0,
    98, 98, 2, 80, 8192, 1.0, 1.14286, 1.0, 1.0, 20.0,
    1, 0, 0.8454, 2000, 2000, 1.0, 1.0, 1, 768, 2048,
    0, 0, 7, 128, 0, 0, 0, 0, 0, 0,
    0, '', 0, 1.0, 3.0, 3.0, 1.0, 1.0, 0, 0,
    1, 0, 8192, '', 0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 3734374;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
    `VerifiedBuild`) VALUES
(3734374, 0, 2415, 1.0, 1.0, 0);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 3734374;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(3734374, 1, 0, 0, 5259, 0);
DELETE FROM `creature` WHERE `guid` = 9012000;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`,
    `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`,
    `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`,
    `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(9012000, 3734374, 750, 0, 0, 1, 1, 1, 3881.6,
    654.097, 10.5395, 5.07891, 300, 0.0, 0, 1, 0, 0,
    0, 0, 0, '', 0, 0, 'Audit20261219 07: Blackfathom Camp flight master (cata 269717)');

-- 6. Giant Isles (1405): Flight Masters Aldric, Krag and Skywing had only a gossip text, so they flew
--    nowhere. Each faction's camp now flies to the neutral Warden's Landing and back (TaxiNodes 9 / 15 / 220,
--    TaxiPath 9816-9819, routed over the island's terrain and trees by taxi_iog_lift.py). The flights
--    start from a gossip option through SmartAI (action 52), so the island needs no taxi map; Skywing offers
--    each faction only its own camp.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (401103, 401108, 401116) AND `AIName` = '';
DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (400103, 400108, 400116);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`,
    `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`,
    `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(400103, 0, 2, 'Fly to Warden''s Landing.', 0, 1, 1,
    0, 0, 0, 0, '', 0, 0),
(400108, 0, 2, 'Fly to Warden''s Landing.', 0, 1, 1,
    0, 0, 0, 0, '', 0, 0),
(400116, 0, 2, 'Fly to Beeble''s Wreck.', 0, 1, 1,
    0, 0, 0, 0, '', 0, 0),
(400116, 1, 2, 'Fly to Bozzle''s Wreck.', 0, 1, 1,
    0, 0, 0, 0, '', 0, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 400116;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`,
    `ConditionValue3`, `NegativeCondition`,
    `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 400116, 0, 0, 0, 6, 0, 469, 0, 0, 0,
    0, 0, '',
    'Flight Master Skywing - Alliance only'),
(15, 400116, 1, 0, 0, 6, 0, 67, 0, 0, 0,
    0, 0, '',
    'Flight Master Skywing - Horde only');
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (401103, 401108, 401116) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`,
    `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`,
    `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`,
    `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(401103, 0, 0, 1, 62, 0, 100, 0, 400103, 0, 0, 0, 0, 0,
    72, 0, 0, 0, 0, 0, 0, 7, 0, 0,
    0, 0, 0, 0, 0, 0, 'Flight Master Aldric - On Gossip Option 0 Selected - Close Gossip'),
(401103, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0,
    52, 9816, 0, 0, 0, 0, 0, 7, 0, 0,
    0, 0, 0, 0, 0, 0, 'Flight Master Aldric - On Gossip Option 0 Selected - Fly Taxi Path 9816 (Warden''s Landing)'),
(401108, 0, 0, 1, 62, 0, 100, 0, 400108, 0, 0, 0, 0, 0,
    72, 0, 0, 0, 0, 0, 0, 7, 0, 0,
    0, 0, 0, 0, 0, 0, 'Flight Master Krag - On Gossip Option 0 Selected - Close Gossip'),
(401108, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0,
    52, 9818, 0, 0, 0, 0, 0, 7, 0, 0,
    0, 0, 0, 0, 0, 0, 'Flight Master Krag - On Gossip Option 0 Selected - Fly Taxi Path 9818 (Warden''s Landing)'),
(401116, 0, 0, 1, 62, 0, 100, 0, 400116, 0, 0, 0, 0, 0,
    72, 0, 0, 0, 0, 0, 0, 7, 0, 0,
    0, 0, 0, 0, 0, 0, 'Flight Master Skywing - On Gossip Option 0 Selected - Close Gossip'),
(401116, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0,
    52, 9817, 0, 0, 0, 0, 0, 7, 0, 0,
    0, 0, 0, 0, 0, 0, 'Flight Master Skywing - On Gossip Option 0 Selected - Fly Taxi Path 9817 (Beeble''s Wreck)'),
(401116, 0, 2, 3, 62, 0, 100, 0, 400116, 1, 0, 0, 0, 0,
    72, 0, 0, 0, 0, 0, 0, 7, 0, 0,
    0, 0, 0, 0, 0, 0, 'Flight Master Skywing - On Gossip Option 1 Selected - Close Gossip'),
(401116, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0,
    52, 9819, 0, 0, 0, 0, 0, 7, 0, 0,
    0, 0, 0, 0, 0, 0, 'Flight Master Skywing - On Gossip Option 1 Selected - Fly Taxi Path 9819 (Bozzle''s Wreck)');

-- 7. Gryfe 4210583 stands twice on 752: at Marshal's Stand (his Cata flight point, TaxiNodes 217) and at
--    the old Marshal's Refuge, a pre-Cata spot nelt kept (guid 69758). Cata has no flight point there, so
--    the second one opened the flight map 849 yd from the nearest node. That spawn is removed.
DELETE FROM `creature` WHERE `guid` = 10069758 AND `id` = 4210583;
