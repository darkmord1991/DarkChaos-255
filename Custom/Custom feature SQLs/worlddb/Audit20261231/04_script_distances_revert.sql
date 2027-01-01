-- Undo of 04_script_distances.sql (state of 2026-12-31). Restart the server after it.

UPDATE `smart_scripts` SET `event_param1` = 0, `event_param2` = 10, `event_param5` = 0, `event_param6` = 0
WHERE `entryorguid` = 43007 AND `source_type` = 0 AND `id` = 2 AND `event_type` = 9;

UPDATE `smart_scripts` SET `event_param1` = 8, `event_param2` = 40, `event_param5` = 0, `event_param6` = 0
WHERE `entryorguid` = 44135 AND `source_type` = 0 AND `id` = 0 AND `event_type` = 9;

UPDATE `smart_scripts` SET `event_param1` = 0, `event_param2` = 5, `event_param5` = 0, `event_param6` = 0
WHERE `entryorguid` = 5500050 AND `source_type` = 0 AND `id` = 0 AND `event_type` = 9;
