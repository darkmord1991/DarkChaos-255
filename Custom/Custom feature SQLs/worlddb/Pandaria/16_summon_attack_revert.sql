-- Undo of 16_summon_attack.sql: the value 2 as it was on 2026-12-22 (the server skips these five lines then).

UPDATE `smart_scripts` SET `action_param4` = 2
  WHERE `source_type` = 0 AND `entryorguid` = 56222 AND `id` = 1 AND `action_type` = 12 AND `action_param1` = 59572 AND `action_param4` = 1;

UPDATE `smart_scripts` SET `action_param4` = 2
  WHERE `source_type` = 0 AND `entryorguid` = 56525 AND `id` IN (1, 2, 3) AND `action_type` = 12 AND `action_param1` = 59572
    AND `action_param4` = 1;

UPDATE `smart_scripts` SET `action_param4` = 2
  WHERE `source_type` = 0 AND `entryorguid` = 59563 AND `id` = 1 AND `action_type` = 12 AND `action_param1` = 59562 AND `action_param4` = 1;
