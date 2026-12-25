-- Waning Refuge (44814, Suramar): "Leave Felsoul Advance on Deline's Gondola".
-- The credit and the ride went to the gondolier instead of the player, so nobody could finish the quest. Now the player
-- who accepts it gets both at once.
-- For the database acore_world. Can be run again. Takes effect at the next restart.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 11506700 AND `source_type` = 9 AND `id` IN (1, 2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115067 AND `source_type` = 0 AND `id` IN (3, 4);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(115067, 0, 3, 4, 19, 44814, 33, 115081, 7, 0, 0, 0, 0, 'Silgryn - On Quest ''Waning Refuge'' Taken - Quest Credit (DC)'),
(115067, 0, 4, 0, 61, 0, 62, 1220, 7, 477.337, 3745.81, 1.30581, 1.68776, 'Silgryn - Linked - Teleport to the End of the Gondola Ride (DC)');
