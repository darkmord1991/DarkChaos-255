-- Takes back 2026_12_25_21_waning_refuge.sql. For the database acore_world.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115067 AND `source_type` = 0 AND `id` IN (3, 4);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 11506700 AND `source_type` = 9 AND `id` IN (1, 2);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `event_type`, `event_param1`, `event_param2`, `action_type`, `action_param1`, `target_type`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(11506700, 9, 1, 0, 0, 0, 33, 115081, 7, 0, 0, 0, 0, 'killcredit'),
(11506700, 9, 2, 0, 2000, 2000, 62, 1220, 7, 477.337, 3745.81, 1.30581, 1.68776, 'teleport');
