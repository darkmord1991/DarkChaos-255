-- Revert of 21_import_sweep.sql (map 753): restores the values read from the live DB on 2026-12-13.

UPDATE `creature` SET `MovementType` = 46 WHERE `id` = 50457 AND `guid` = 8246892 AND `MovementType` = 0;
UPDATE `creature_template` SET `npcflag` = 16777216 WHERE `entry` IN (50635, 50636, 50638, 50643);
UPDATE `smart_scripts` SET `action_param1` = 0 WHERE `entryorguid` = 44806 AND `source_type` = 0 AND `id` = 0
    AND `action_type` = 62 AND `action_param1` = 753;
