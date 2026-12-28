-- Takes 04_unselectable_attackers.sql back.

UPDATE `creature_template` SET `flags_extra` = `flags_extra` & ~2 WHERE `entry` IN (44842, 45316, 46644, 47810, 48334, 48477, 48839, 50066, 58931, 61653, 65580, 3633407, 3636673, 3636850, 3636932, 3642786, 3656894, 3733407);
UPDATE `smart_scripts` SET `event_flags` = 0, `event_param3` = 10000, `event_param4` = 14000, `comment` = 'Ik''thik Tendon-Slicer - On combat - Cast Vanish' WHERE `entryorguid` = 59888 AND `source_type` = 0 AND `id` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 59888 AND `source_type` = 0 AND `id` = 3;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `event_type`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
(59888, 0, 3, 0, 9000, 11000, 13000, 15000, 11, 115225, 1, 5, 'Ik''thik Tendon-Slicer - On combat - Cast Vanish');
