-- Undo of 2026_12_26_39_runas_the_shamed.sql (world database).
UPDATE `smart_scripts` SET `target_param1` = 15 WHERE `entryorguid` = 9037200 AND `source_type` = 9 AND `id` = 2 AND `action_type` = 33;
UPDATE `smart_scripts` SET `action_type` = 134, `action_param2` = 0, `target_type` = 24, `target_param1` = 0 WHERE `entryorguid` = 9037200 AND `source_type` = 9 AND `id` = 3 AND `action_param1` = 180066;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 90476 AND `source_type` = 0 AND `id` IN (5, 6);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 6 AND `SourceEntry` = 90476 AND `SourceId` = 0;
