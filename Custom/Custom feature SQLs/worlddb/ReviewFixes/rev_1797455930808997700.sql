-- Two stock quest scripts fixed by CoA (12-13), checked against DC's world DB on 2026-12-16.
--
-- Zelfrax (23864, Dustwallow Marsh; CoA rev_20261213_81, #15043): actionlist 2386400 starts his path with
-- SMART_ACTION_WP_START react state 0 (passive), and 2386401 only removes his immune flags and attacks. A passive
-- creature drops that attack on its next update and never takes a victim again, so he stood at the dock and did not
-- fight. Make him aggressive before he attacks.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 2386401 AND `source_type` = 9 AND `id` IN (2, 3);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
    `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
    `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
    `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(2386401, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
 'Zelfrax - Actionlist - Set Reactstate Aggressive'),
(2386401, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 21, 30, 0, 0, 0, 0, 0, 0, 0,
 'Zelfrax - Actionlist - Start Attacking');

-- Rite of Vision (772; CoA rev_20261213_33, from TrinityCore 2017_11_08_26_world_335): The Plains Vision (2983) set
-- off along its path the moment it was summoned and never used its howl (creature_text group 1). It now waits a
-- second, runs to the first point of its path, stops there for 5 seconds and howls, then leads the way. Row 2983/0/1
-- (despawn at point 50) stays. Actionlists 298300/298301 were unused in DC.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 2983 AND `id` IN (0, 2);
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` IN (298300, 298301);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
    `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
    `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
    `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(2983, 0, 0, 0, 54, 0, 100, 512, 0, 0, 0, 0, 0, 0, 80, 298300, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
 'The Plains Vision - On Just Summoned - Run Script'),
(2983, 0, 2, 0, 40, 0, 100, 512, 1, 2983, 0, 0, 0, 0, 80, 298301, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
 'The Plains Vision - On Waypoint 1 Reached - Run Script'),
(298300, 9, 0, 0, 0, 0, 100, 512, 1000, 1000, 0, 0, 0, 0, 53, 1, 2983, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
 'The Plains Vision - On Script - Start Waypoint'),
(298301, 9, 0, 0, 0, 0, 100, 512, 0, 0, 0, 0, 0, 0, 54, 5000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
 'The Plains Vision - On Script - Pause Waypoint'),
(298301, 9, 1, 0, 0, 0, 100, 512, 1000, 1000, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
 'The Plains Vision - On Script - Talk 1');
