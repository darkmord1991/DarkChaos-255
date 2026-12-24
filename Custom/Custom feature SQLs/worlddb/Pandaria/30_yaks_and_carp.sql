-- Two Pandaria quests that could only be done against their own text (2026-12-23).
-- 30491 At the Yak Wash: the escaped yaks counted only when they were killed. Now they are ridden to the Yak Wash:
--   the credit comes within 15 yd of Muskpaw Jr. (59354) at the entrance. Same way as 30518 (Escaped Shagskin 59491).
-- 30674 Balance Without Violence: the carp counted only when they were killed. Now a click throws them back.
-- Both can no longer be attacked. Active after a restart of the worldserver. Can be run twice.
-- Undo: 30_yaks_and_carp_revert.sql
UPDATE `creature_template` SET `AIName` = 'SmartAI', `faction` = 35 WHERE `entry` = 59319;
UPDATE `creature_template` SET `AIName` = 'SmartAI', `faction` = 35, `npcflag` = 1 WHERE `entry` = 60367;

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (59319, 60367);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(59319, 0, 0, 0, 27, 0, 100, 512, 0, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Escaped Yak - On Passenger Boarded - Store the rider (DC)'),
(59319, 0, 1, 2, 75, 0, 100, 513, 0, 59354, 15, 2000, 0, 0, 33, 59319, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Escaped Yak - Within 15 yd of Muskpaw Jr. at the Yak Wash - Quest Credit (DC)'),
(59319, 0, 2, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 28, 46598, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Escaped Yak - On Link - The rider gets off (DC)'),
(59319, 0, 3, 0, 28, 0, 100, 512, 0, 0, 0, 0, 0, 0, 41, 3000, 60, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Escaped Yak - On Passenger Removed - Despawn in 3 s, back in 60 s (DC)'),
(60367, 0, 0, 1, 64, 0, 100, 512, 0, 0, 0, 0, 0, 0, 33, 60367, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Flailing Carp - On Gossip Hello - Quest Credit (DC)'),
(60367, 0, 1, 2, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Flailing Carp - On Link - Close Gossip (DC)'),
(60367, 0, 2, 3, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 83, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Flailing Carp - On Link - Remove Npc Flag Gossip (DC)'),
(60367, 0, 3, 4, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 97, 4, 9, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Flailing Carp - On Link - Tossed up (DC)'),
(60367, 0, 4, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 41, 1200, 60, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Flailing Carp - On Link - Despawn, back in 60 s (DC)'),
(60367, 0, 5, 0, 11, 0, 100, 512, 0, 0, 0, 0, 0, 0, 82, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Flailing Carp - On Respawn - Add Npc Flag Gossip (DC)');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 59319 AND `SourceEntry` = 46598;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 60367 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 59319, 46598, 0, 0, 9, 0, 30491, 0, 0, 0, 0, 0, '', 'Escaped Yak - only while quest 30491 is taken (DC)'),
(22, 1, 60367, 0, 0, 9, 0, 30674, 0, 0, 0, 0, 0, '', 'Flailing Carp - thrown only while quest 30674 is taken (DC)');
