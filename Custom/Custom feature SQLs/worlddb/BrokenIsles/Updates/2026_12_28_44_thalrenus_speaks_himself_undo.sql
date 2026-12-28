-- Undo of 2026_12_28_44_thalrenus_speaks_himself.sql (world database).
UPDATE `smart_scripts` SET `target_type` = 7
WHERE `entryorguid` = 10176601 AND `source_type` = 9 AND `id` IN (0, 1) AND `action_type` = 1 AND `target_type` = 1;
