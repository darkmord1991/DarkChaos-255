-- Pandaria 74: two missing side quests of the Alliance at Pearlfin Village (Jade Forest)
--
-- 29733 "SI:7 Report: Lost in the Woods" and 30565 "An Unexpected Advantage" are in the quest table with all
-- their texts and map markers, but the two people who give them and take them back were never placed: no
-- source has a spawn for them. Their places here come from the hand-in markers of the two quests.
--   Rell Nightwind (55333) lies wounded beside the other scouts. Rell's report counts as heard when the quest
--   is taken, as with Amber Kearnen's report (29727): no source holds the words.
--   Sully "The Pickle" McLeary (59550) wants gears and bolts from the Slingtail Ambushers (59554). They carried
--   the faction "friendly to all", so nobody could fight them. They now have the faction of the other Slingtail
--   hozen (83, enemies of the Alliance) and the leap of the Slingtail Treeleapers.

DELETE FROM `creature_template` WHERE `entry` IN (55333, 59550);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(55333,0,0,0,0,0,'Rell Nightwind','SI:7',NULL,0,200,200,2,35,2,1,1.14286,1,1,20,0,0,0.8289,2000,2000,1,1,1,0,0,0,0,7,0,0,0,0,0,0,0,0,'SmartAI',0,1,1.32551,1,1,1,0,0,1,0,0,'',18414),
(59550,0,0,0,0,0,'Sully "The Pickle" McLeary','SI:7',NULL,0,200,200,2,35,2,1,1.14286,1,1,20,0,0,0.8289,2000,2000,1,1,1,0,0,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1.32551,1,1,1,0,0,1,0,0,'',18414);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (55333, 59550);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(55333,0,40820,1,1,18414),
(59550,0,38872,1,1,18414);

DELETE FROM `creature_template_addon` WHERE `entry` IN (55333, 59550);
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(55333,0,0,65543,257,0,0,NULL),
(59550,0,0,65536,257,0,0,NULL);

DELETE FROM `creature` WHERE `id` IN (55333, 59550) AND `guid` IN (15862547, 15862548);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(15862547,55333,870,5785,5935,1,1,0,-156,-2667,1.20156,3.05,300,0,0,1,0,0,0,0,0,'',18414,0,'Pandaria 74: Rell Nightwind, Pearlfin Village'),
(15862548,59550,870,5785,5935,1,1,0,-178,-2637,0.957765,5.6,300,0,0,1,0,0,0,0,0,'',18414,0,'Pandaria 74: Sully McLeary with the ballista, Pearlfin Village');

DELETE FROM `creature_queststarter` WHERE `id` IN (55333, 59550) AND `quest` IN (29733, 30565);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(55333,29733),
(59550,30565);

DELETE FROM `creature_questender` WHERE `id` IN (55333, 59550) AND `quest` IN (29733, 30565);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(55333,29733),
(59550,30565);

UPDATE `creature_template` SET `faction` = 83, `AIName` = 'SmartAI' WHERE `entry` = 59554;

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (55333, 59554) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(55333,0,0,0,19,0,100,0,29733,0,0,0,0,0,33,67152,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Rell Nightwind - On quest 29733 accepted - Kill credit 67152'),
(59554,0,0,0,0,0,100,0,2000,5000,12000,20000,0,0,11,120467,1,0,0,0,0,2,0,0,0,0,0,0,0,0,'Slingtail Ambusher - On combat - Cast Leap');
