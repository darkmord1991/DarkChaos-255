-- Undo of 2026_12_28_42_enemies_nobody_could_hit.sql (world database).
UPDATE `creature_template` SET `unit_flags` = `unit_flags` | 65536 WHERE `entry` IN (91579, 111766, 111768, 8450900, 8650220, 8652161);
UPDATE `creature` SET `unit_flags` = 98306 WHERE `id` = 111766 AND `guid` = 5741220;
UPDATE `smart_scripts` SET `action_type` = 24, `action_param1` = 0, `action_param2` = 0 WHERE `entryorguid` = 9037200 AND `source_type` = 9 AND `id` = 5;
