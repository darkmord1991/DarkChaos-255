-- DarkChaos: REVERT of 01_log_check_fixes.sql (puts back the values read on 2026-12-20 before the fix).
-- Run alone, then restart the worldserver.

UPDATE `gameobject_template` SET `Data10` = 86947 WHERE `entry` IN (206312, 206313, 206314) AND `Data10` = 0;

UPDATE `smart_scripts` SET `link` = 12 WHERE `entryorguid` = 44722 AND `source_type` = 0 AND `id` = 2 AND `link` = 0;
