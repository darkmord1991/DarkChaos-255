-- Undo of 18_horror_submerges_at_once.sql (world database).
UPDATE `smart_scripts` SET `action_param2` = 0
WHERE `source_type` = 0 AND `entryorguid` = 40808 AND `id` = 3 AND `action_type` = 11 AND `action_param1` = 76084
  AND `action_param2` = 3;
