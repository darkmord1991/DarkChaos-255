-- Three imported creatures use a spell only when their enemy touches them: the distance stood in the wrong columns.
-- This core reads the distance of the "range" event from event_param5 and event_param6; the sources have it in 1 and 2.
-- Run once on acore_world. Works from the next start of the server. Undo: 04_script_distances_revert.sql

-- Shadra (43007, The Hinterlands, map 751): Web at 0 to 10 yards
UPDATE `smart_scripts` SET `event_param1` = 0, `event_param2` = 0, `event_param5` = 0, `event_param6` = 10
WHERE `entryorguid` = 43007 AND `source_type` = 0 AND `id` = 2 AND `event_type` = 9 AND `event_param6` = 0;

-- Zoltrik Drakebane (44135): his shot at 8 to 40 yards
UPDATE `smart_scripts` SET `event_param1` = 0, `event_param2` = 0, `event_param5` = 8, `event_param6` = 40
WHERE `entryorguid` = 44135 AND `source_type` = 0 AND `id` = 0 AND `event_type` = 9 AND `event_param6` = 0;

-- Aurius (5500050, the raised Stratholme): Crusader Strike at 0 to 5 yards
UPDATE `smart_scripts` SET `event_param1` = 0, `event_param2` = 0, `event_param5` = 0, `event_param6` = 5
WHERE `entryorguid` = 5500050 AND `source_type` = 0 AND `id` = 0 AND `event_type` = 9 AND `event_param6` = 0;
