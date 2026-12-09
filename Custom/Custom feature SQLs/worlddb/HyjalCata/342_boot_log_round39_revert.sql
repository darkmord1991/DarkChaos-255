-- Revert of 342_boot_log_round39.sql (World DB). Before it: no group 3 for 28169 / 31127, no path 4218600, and
-- action 1077 on point 3 of path 53865941. Safe to re-run.

DELETE FROM `creature_text` WHERE `CreatureID` IN (28169, 31127) AND `GroupID` = 3;

DELETE FROM `waypoint_data` WHERE `id` = 4218600;

UPDATE `waypoint_data` SET `action` = 1077 WHERE `id` = 53865941 AND `point` = 3 AND `action` = 0;
