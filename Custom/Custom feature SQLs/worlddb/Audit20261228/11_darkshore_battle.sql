-- The end of the Darkshore story: The Battle for Darkshore 13897 (12-28)
--
-- Neither the quest giver nor the enemy of this quest stood in the world (map 750), so nobody could get it. Now:
--   Malfurion Stormrage appears at Nazj'vel, below the altar, as soon as the goal of The Offering to Azshara (13900) is met,
--   and stays until the new quest is handed in. Queen Azshara shows herself to whoever comes near, and the two speak their lines.
--   The Avatar of Soggoth stands at the Master's Glaive for the same players: level 84, elite, about four times the health of the
--   cultists around it. It was level 20.
--   The Horn of the Ancients calls two Ancients of the Grove, who fight along for 45 seconds.
-- The quest gets the level range and the money of the other quests in Darkshore, and its two rewards fit that level: they were
-- item level 323 for level 89, now 283 for level 80. Places and lines come from the 4.3.4 data; strength and abilities are ours.
-- Active from the next server start. Undo: 11_darkshore_battle_revert.sql

-- 1. The creatures
UPDATE `creature_template` SET `unit_flags` = 768, `AIName` = 'SmartAI' WHERE `entry` = 3734422;
UPDATE `creature_template` SET `minlevel` = 84, `maxlevel` = 84, `exp` = 2, `HealthModifier` = 8, `DamageModifier` = 3, `mingold` = 21000, `maxgold` = 37800,
    `flags_extra` = 2097152, `AIName` = 'SmartAI' WHERE `entry` = 3734485;
DELETE FROM `creature_template` WHERE `entry` = 3734486;
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `detection_range`, `rank`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `type`, `AIName`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `RegenHealth`) VALUES
(3734486, 'Ancient of the Grove', 84, 84, 2, 250, 0, 1, 1.14286, 20, 0, 2.9, 2000, 2000, 1, 1, 1, 0, 2048, 4, 'SmartAI', 6, 1, 1, 1);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 3734486;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(3734486, 0, 1461, 0.8, 1, 0),
(3734486, 1, 1455, 1, 1, 0);

-- 2. Where they stand, and who sees them
DELETE FROM `creature` WHERE `guid` IN (15862542, 15862543) AND `id` IN (3734422, 3734485);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `Comment`) VALUES
(15862542, 3734422, 750, 4929, 4929, 1, 256, 0, 4558.18, 883.464, 33.5867, 4.50651, 300, 0, 0, 1, 0, 0, 'Darkshore 13897: Malfurion Stormrage at Nazj''vel'),
(15862543, 3734485, 750, 4929, 4929, 1, 256, 0, 4586.9, 382.762, 18.5828, 6.05531, 120, 0, 0, 1, 0, 0, 'Darkshore 13897: Avatar of Soggoth at the Master''s Glaive');

DELETE FROM `dc_quest_phase` WHERE `map` = 750 AND `phase_mask` = 256 AND `quest` IN (13897, 13900);
INSERT INTO `dc_quest_phase` (`map`, `phase_mask`, `quest`, `quest_status_mask`, `quest2`, `quest2_status_mask`, `team`, `areas`, `comment`) VALUES
(750, 256, 13900, 66, 13897, 43, 0, '', 'Darkshore: Malfurion and the Avatar of Soggoth after The Offering to Azshara, until 13897 is turned in'),
(750, 256, 13897, 10, 0, 0, 0, '', 'Darkshore: Malfurion and the Avatar of Soggoth while 13897 is in the log');

-- 3. What they say and do
DELETE FROM `creature_text` WHERE `CreatureID` = 3734485;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(3734485, 0, 0, 'I will devour your souls, insolent mortals!', 14, 0, 100, 0, 0, 0, 0, 0, 'Avatar of Soggoth');

DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` IN (3734422, 3734485, 3734486)) OR (`source_type` = 9 AND `entryorguid` = 373442200);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3734422, 0, 0, 0, 10, 0, 100, 0, 1, 45, 150000, 150000, 1, 0, 80, 373442200, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Malfurion Stormrage - Within 45 Yards Out of Combat LoS - Run Script'),
(3734485, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Avatar of Soggoth - On Aggro - Say Line 0'),
(3734485, 0, 1, 0, 0, 0, 100, 0, 4000, 6000, 10000, 13000, 0, 0, 11, 17547, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Avatar of Soggoth - In Combat - Cast Mortal Strike'),
(3734485, 0, 2, 0, 0, 0, 100, 0, 8000, 10000, 14000, 18000, 0, 0, 11, 36982, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Avatar of Soggoth - In Combat - Cast Whirlwind'),
(3734486, 0, 0, 0, 1, 0, 100, 0, 500, 500, 2000, 2000, 0, 0, 49, 0, 0, 0, 0, 0, 0, 19, 3734485, 60, 0, 0, 0, 0, 0, 0, 'Ancient of the Grove - Out of Combat - Attack the Avatar of Soggoth'),
(373442200, 9, 0, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 0, 0, 12, 3734416, 3, 45000, 0, 0, 0, 8, 0, 0, 0, 0, 4574.8, 896, 41.8, 3.788, 'Malfurion Stormrage - Actionlist - Summon Queen Azshara'),
(373442200, 9, 1, 0, 0, 0, 100, 0, 500, 500, 0, 0, 0, 0, 66, 0, 0, 0, 0, 0, 0, 19, 3734416, 60, 0, 0, 0, 0, 0, 0, 'Malfurion Stormrage - Actionlist - Turn to Queen Azshara'),
(373442200, 9, 2, 0, 0, 0, 100, 0, 1500, 1500, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 19, 3734416, 60, 0, 0, 0, 0, 0, 0, 'Malfurion Stormrage - Actionlist - Azshara Says Line 0'),
(373442200, 9, 3, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Malfurion Stormrage - Actionlist - Say Line 0'),
(373442200, 9, 4, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 19, 3734416, 60, 0, 0, 0, 0, 0, 0, 'Malfurion Stormrage - Actionlist - Azshara Says Line 1'),
(373442200, 9, 5, 0, 0, 0, 100, 0, 9000, 9000, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 19, 3734416, 60, 0, 0, 0, 0, 0, 0, 'Malfurion Stormrage - Actionlist - Azshara Says Line 2'),
(373442200, 9, 6, 0, 0, 0, 100, 0, 8000, 8000, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 19, 3734416, 60, 0, 0, 0, 0, 0, 0, 'Malfurion Stormrage - Actionlist - Despawn Queen Azshara'),
(373442200, 9, 7, 0, 0, 0, 100, 0, 1500, 1500, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Malfurion Stormrage - Actionlist - Say Line 1'),
(373442200, 9, 8, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Malfurion Stormrage - Actionlist - Say Line 2'),
(373442200, 9, 9, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 0, 0, 66, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Malfurion Stormrage - Actionlist - Turn Back');

DELETE FROM `event_scripts` WHERE `id` = 25433;
INSERT INTO `event_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`, `dataint`, `x`, `y`, `z`, `o`) VALUES
(25433, 0, 10, 3734486, 45000, 0, 4600, 372, 19.3, 2.5),
(25433, 1, 10, 3734486, 45000, 0, 4576, 395, 19.2, 5.4);

-- 4. The quest and its rewards
UPDATE `quest_template` SET `MinLevel` = 78, `QuestLevel` = -1, `RewardMoney` = 114750, `RewardItem1` = 400000, `RewardAmount1` = 2, `Flags` = 8 WHERE `ID` = 13897;
UPDATE `item_template` SET `ItemLevel` = 283, `RequiredLevel` = 80, `stat_value1` = 83, `stat_value2` = 73, `stat_value3` = 60, `stat_value4` = 44, `armor` = 600 WHERE `entry` = 52616;
UPDATE `item_template` SET `ItemLevel` = 283, `RequiredLevel` = 80, `stat_value1` = 83, `stat_value2` = 73, `stat_value3` = 60, `stat_value4` = 44, `stat_value5` = 31, `stat_value6` = 26, `armor` = 8358
    WHERE `entry` = 52655;

-- 5. Let the clients ask again for the changed quest and items
UPDATE `version` SET `cache_id` = `cache_id` + 1;
