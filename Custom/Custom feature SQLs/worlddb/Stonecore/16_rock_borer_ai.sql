-- The Stonecore (map 725): Rock Borers bore
--
-- The 49 Rock Borers (42845) only hit, because they had neither SmartAI nor a script. In Cataclysm they put Rock Bore (80028) on
-- their target: 1,000 damage every 3 seconds, stacks up to ten times (heroic 92630: 4,000). First after 4.5-6 s, then every 18.5-22 s.
-- Can be run again. Works from the next server start. Undo: 16_rock_borer_ai_revert.sql.

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 42845;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 42845 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`,
`event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`,
`action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
`target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(42845, 0, 0, 0, 0, 0, 100, 0, 4500, 6000, 18500, 22000, 0, 0, 11, 80028, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Rock Borer - In Combat - Cast Rock Bore');
