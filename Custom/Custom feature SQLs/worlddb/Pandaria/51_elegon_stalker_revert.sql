-- Undo of 51_elegon_stalker.sql

UPDATE `creature_template` SET `unit_flags` = 0 WHERE `entry` = 61330 AND `unit_flags` = 33555202;
