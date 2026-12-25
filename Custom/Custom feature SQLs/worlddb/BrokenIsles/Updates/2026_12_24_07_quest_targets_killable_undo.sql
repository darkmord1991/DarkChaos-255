-- Undo of 2026_12_24_07_quest_targets_killable.sql, for the database acore_world

UPDATE `creature_template_addon` SET `auras` = '178902' WHERE `entry` IN (89350, 8451100);
UPDATE `creature_addon` SET `auras` = '178902' WHERE `guid` = 5722682;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 89350 AND `source_type` = 0 AND `id` = 3;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(89350, 0, 3, 0, 11, 0, 100, 1, 0, 0, 0, 0, 0, 0, 11, 178902, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Cast Jailer''s Ward on Spawn');
UPDATE `creature_template_addon` SET `auras` = '180986' WHERE `entry` = 8652222;
UPDATE `creature_template` SET `unit_flags` = 2147516416 WHERE `entry` = 8652222;
UPDATE `smart_scripts` SET `event_param2` = 3 WHERE `entryorguid` = 90622 AND `source_type` = 0 AND `id` = 0 AND `event_type` = 10;
UPDATE `smart_scripts` SET `target_param2` = 20 WHERE `entryorguid` = 9062200 AND `source_type` = 9 AND `id` = 3 AND `target_type` = 11 AND `target_param1` = 90621;
