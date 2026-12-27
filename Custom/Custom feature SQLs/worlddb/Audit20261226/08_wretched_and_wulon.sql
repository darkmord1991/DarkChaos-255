-- Creatures with the names and sides of the old game, and a missing boss (2026-12-26)
--
-- 1. "Wretched Hive of Scum and Villainy" (27521, Eastern Plaguelands): the elves of Quel'Lithien Lodge had names and side of the old game and
--    were friends of the Alliance, so the Alliance could not kill them. Now Wretched and hostile to everybody, as in Cataclysm, and back
--    after two minutes instead of five.
-- 2. 10 more creatures of the rebuilt zones get the names of Cataclysm; looks and levels stay. Hawkspear, the leader of
--    the Wretched, is no longer a friend of the Alliance: both sides can attack now.
-- 3. "Wulon, the Granite Sentinel" (30227, Vale of Eternal Blossoms, daily): Wulon was missing in the Guo-Lai Halls. Now there, 30 yards beside
--    Gochao, with the strength and the loot of the other bosses of these dailies.
-- 4. "Where Silk Comes From" (30072): the three barrels of mulberry leaves come back after 30 seconds instead of two minutes.
-- 5. Two leftovers that only wrote errors into the log: a quest credit for "Protecting the Shipment" (400309) that the server refuses anyway,
--    and loot for a creature (8470022) that does not exist.
--
-- Run any time, works from the next server start. Can be run twice. Way back: 08_wretched_and_wulon_revert.sql

-- 1. The Wretched
UPDATE `creature_template` SET `name` = 'Wretched Woodsman', `faction` = 1924 WHERE `entry` = 3608563;
UPDATE `creature_template` SET `name` = 'Wretched Ranger', `faction` = 1924 WHERE `entry` = 3608564;
UPDATE `creature_template` SET `name` = 'Wretched Pathstrider', `faction` = 1924 WHERE `entry` = 3608565;
UPDATE `creature` SET `spawntimesecs` = 120 WHERE `id` IN (3608563, 3608564, 3608565) AND `guid` IN (13062683, 13062684, 13062685, 13062687, 13062688, 13062690, 13062691, 13062693, 13062697, 13062698, 13062699, 13062701, 13062703, 13062705, 13062706, 13062710, 13062711, 13062712, 13062713, 13062715, 13062717, 13062718, 13062719, 13062720, 13062722, 13062723, 13062725, 13062726, 13062727, 13062728, 13062729, 13062731, 13062732, 13062733, 13062736, 13062737);

-- 2. Names
UPDATE `creature_template` SET `name` = 'Singed Shambler' WHERE `entry` = 3603780;
UPDATE `creature_template` SET `name` = 'Shore Crab' WHERE `entry` = 3606827;
UPDATE `creature_template` SET `name` = 'Young Frostsaber' WHERE `entry` = 3607430;
UPDATE `creature_template` SET `name` = 'Young Frostsaber' WHERE `entry` = 3707430;
UPDATE `creature_template` SET `name` = 'Death-Hunter Hawkspear', `faction` = 189 WHERE `entry` = 3610824;
UPDATE `creature_template` SET `name` = 'Warsong Logger' WHERE `entry` = 3611681;
UPDATE `creature_template` SET `name` = 'Goblin Deforester' WHERE `entry` = 3611684;
UPDATE `creature_template` SET `name` = 'Crusade Commander Korfax' WHERE `entry` = 3616112;
UPDATE `creature_template` SET `name` = 'Crusade Commander Eligor Dawnbringer' WHERE `entry` = 3616115;
UPDATE `creature_template` SET `name` = 'Orc Overseer' WHERE `entry` = 3703734;

-- 3. Wulon
UPDATE `creature_template` SET `rank` = 1, `HealthModifier` = 6.78295, `DamageModifier` = 1.4042, `AIName` = 'SmartAI', `lootid` = 62880 WHERE `entry` = 63509;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 63509 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(63509, 0, 0, 0, 0, 0, 100, 0, 5000, 8000, 20000, 25000, 0, 0, 11, 126414, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Wulon - In Combat - Cast ''Flaming Paws'' (DC)'),
(63509, 0, 1, 0, 0, 0, 100, 0, 8000, 12000, 14000, 18000, 0, 0, 11, 126378, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Wulon - In Combat - Cast ''Impact'' (DC)');
DELETE FROM `creature` WHERE `guid` = 4482674 AND `id` = 63509;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(4482674, 63509, 870, 5840, 6496, 1, 1, 0, 1598.5, 1769.4, 265.3, 1.57, 120, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 'Wulon, the Granite Sentinel (30227)');

-- 4. Mulberry barrels
UPDATE `gameobject` SET `spawntimesecs` = 30 WHERE `id` IN (210080) AND `guid` IN (4413200, 4413201, 4413203);

-- 5. Leftovers
DELETE FROM `smart_scripts` WHERE `entryorguid` = 7499802 AND `source_type` = 9 AND `id` = 3;
DELETE FROM `creature_loot_template` WHERE `Entry` = 8470022;

-- The clients ask again for the names
UPDATE `version` SET `cache_id` = `cache_id` + 1;
