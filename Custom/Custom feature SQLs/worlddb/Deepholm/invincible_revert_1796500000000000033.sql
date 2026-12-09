-- DarkChaos: Deepholm - revert of rev ...033: the Temperamental Rumbler 43480 and the Raging Crystal-walker 43373
-- stop taking damage at 1 % of max health again (their SmartAI row id 2, as rev ...002 imported it).
-- Apply to acore_world, then restart the worldserver.

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (43373,43480) AND `id` = 2;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(43373,0,2,0,0,0,100,1,100,100,0,0,0,0,42,50,1,0,0,0,0,1,0,0,0,0,0,0,0,0,' '),
(43480,0,2,0,0,0,100,1,100,100,0,0,0,0,42,50,1,0,0,0,0,1,0,0,0,0,0,0,0,0,' ');
