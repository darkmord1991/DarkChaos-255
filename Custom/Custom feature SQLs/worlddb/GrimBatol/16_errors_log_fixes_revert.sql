-- Grim Batol: undo 16_errors_log_fixes.sql (value as live on 2026-12-17).
UPDATE `creature_template` SET `faction` = 2245 WHERE `entry` = 43070;
