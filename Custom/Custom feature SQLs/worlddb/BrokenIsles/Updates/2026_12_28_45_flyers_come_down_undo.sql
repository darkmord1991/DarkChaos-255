-- Undo of 2026_12_28_45_flyers_come_down.sql (world database).
UPDATE `smart_scripts` SET `action_param2` = 64
WHERE `source_type` = 0 AND `event_type` = 0 AND `action_type` = 11 AND `action_param2` = 0
  AND ((`entryorguid` = 95266 AND `id` = 1 AND `action_param1` = 194242)
    OR (`entryorguid` = 93556 AND `id` = 2 AND `action_param1` = 182739)
    OR (`entryorguid` = 101900 AND `id` = 2 AND `action_param1` = 182739));
