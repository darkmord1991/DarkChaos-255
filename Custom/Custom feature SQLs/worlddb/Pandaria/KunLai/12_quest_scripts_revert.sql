-- Kun-Lai Summit: takes 11_quest_scripts.sql back to the state of Kun-Lai's 02-09, with their SmartAI stand-ins

DELETE FROM `creature_text` WHERE `CreatureID` IN (59273, 60795, 60973);

DELETE FROM `creature` WHERE `guid` = 4410118 AND `id` = 61315;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(4410118,61315,870,5841,6184,1,1,0,3490.1,2097.21,1083.9,5.28149,300,0,0,1,0,0,0,0,0,'',18414,0,'PA-548 510118 tier 1');

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (60795, 60973, 64528, 64656, 64684, 64744);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(60795,0,0,1,62,0,100,0,13723,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Lorewalker Cho - On Gossip Option 0 Selected - Close Gossip (DC)'),
(60795,0,1,2,61,0,100,0,0,0,0,0,0,0,81,2,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Lorewalker Cho - On Link - Quest Giver Only (DC)'),
(60795,0,2,3,61,0,100,0,0,0,0,0,0,0,67,1,90000,90000,0,0,0,1,0,0,0,0,0,0,0,0,'Lorewalker Cho - On Link - Timed Event 1 in 90 s (DC)'),
(60795,0,3,4,61,0,100,0,0,0,0,0,0,0,12,61305,4,120000,1,0,0,8,0,0,0,0,3463,2120,1084,5.6,'Lorewalker Cho - On Link - Summon Reclaimer Zuan (DC)'),
(60795,0,4,5,61,0,100,0,0,0,0,0,0,0,12,61307,4,120000,1,0,0,8,0,0,0,0,3460,2118,1084.2,5.6,'Lorewalker Cho - On Link - Summon Yachi (DC)'),
(60795,0,5,0,61,0,100,0,0,0,0,0,0,0,12,61306,4,120000,1,0,0,8,0,0,0,0,3466,2124,1083,5.6,'Lorewalker Cho - On Link - Summon Yao (DC)'),
(60795,0,6,0,59,0,100,0,1,0,0,0,0,0,81,3,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Lorewalker Cho - On Timed Event 1 - Gossip and Quest Giver (DC)'),
(60973,0,0,1,62,0,100,0,13783,0,0,0,0,0,33,60973,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Waterspeaker Gorai - On Gossip Option 0 Selected - Quest Credit ''The Ritual'' (DC)'),
(60973,0,1,2,61,0,100,0,0,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Waterspeaker Gorai - On Link - Close Gossip (DC)'),
(60973,0,2,3,61,0,100,0,0,0,0,0,0,0,67,1,8000,8000,0,0,0,1,0,0,0,0,0,0,0,0,'Waterspeaker Gorai - On Link - Timed Event 1 in 8 s (DC)'),
(60973,0,3,0,61,0,100,0,0,0,0,0,0,0,67,2,16000,16000,0,0,0,1,0,0,0,0,0,0,0,0,'Waterspeaker Gorai - On Link - Timed Event 2 in 16 s (DC)'),
(60973,0,4,0,59,0,100,0,1,0,0,0,0,0,33,61654,0,0,0,0,0,18,30,0,0,0,0,0,0,0,'Waterspeaker Gorai - On Timed Event 1 - Quest Credit 61654 to the players within 30 yd (DC)'),
(60973,0,5,0,59,0,100,0,2,0,0,0,0,0,12,61530,4,60000,0,0,0,8,0,0,0,0,1921.28,167.02,477.38,4.7,'Waterspeaker Gorai - On Timed Event 2 - Summon the Explosive Hatred (DC)'),
(64528,0,0,1,64,0,100,0,0,0,0,0,0,0,33,64528,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Xuen - On Gossip Hello - Quest Credit ''A Celestial Experience'' (DC)'),
(64528,0,1,2,61,0,100,0,0,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Xuen - On Link - Close Gossip (DC)'),
(64528,0,2,3,61,0,100,0,0,0,0,0,0,0,81,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Xuen - On Link - Clear Npc Flags (DC)'),
(64528,0,3,4,61,0,100,0,0,0,0,0,0,0,67,1,60000,60000,0,0,0,1,0,0,0,0,0,0,0,0,'Xuen - On Link - Timed Event 1 in 60 s (DC)'),
(64528,0,4,5,61,0,100,0,0,0,0,0,0,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Xuen - On Link - Say Line 1 (DC)'),
(64528,0,5,0,61,0,100,0,0,0,0,0,0,0,12,64656,4,60000,0,0,0,8,0,0,0,0,3812,529,639.1,0,'Xuen - On Link - Summon the Spirit of Violence (DC)'),
(64528,0,6,0,59,0,100,0,1,0,0,0,0,0,81,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Xuen - On Timed Event 1 - Gossip (DC)'),
(64656,0,0,0,6,0,100,0,0,0,0,0,0,0,12,64684,4,60000,0,0,0,8,0,0,0,0,3812,529,639.1,0,'Spirit of Violence - On Death - Summon the Spirit of Anger (DC)'),
(64684,0,0,0,6,0,100,0,0,0,0,0,0,0,12,64744,4,60000,0,0,0,8,0,0,0,0,3812,529,639.1,0,'Spirit of Anger - On Death - Summon the Spirit of Hatred (DC)'),
(64744,0,0,0,0,0,100,0,2000,4000,10000,14000,0,0,11,126628,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Spirit of Hatred - In Combat - Cast 126628 (DC)'),
(64744,0,1,0,0,0,100,0,6000,8000,40000,40000,0,0,11,126633,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Spirit of Hatred - In Combat - Cast 126633 (DC)');

UPDATE `creature_template` SET `AIName` = 'SmartAI', `ScriptName` = '' WHERE `entry` IN (60795, 60973, 64528, 64656, 64684, 64744);
