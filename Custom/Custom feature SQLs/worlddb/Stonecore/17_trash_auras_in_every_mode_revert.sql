-- The Stonecore (map 725): takes 17_trash_auras_in_every_mode.sql back.

UPDATE `creature_addon` SET `auras` = NULL WHERE `guid` IN (340678, 340693, 340719, 340732, 340450);
UPDATE `creature_template_addon` SET `auras` = NULL WHERE `entry` IN (49661, 49669, 49624, 49642);

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 43662;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 43662 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`,
`event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`,
`action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
`target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(43662, 0, 0, 0, 0, 0, 100, 0, 1000, 3000, 6000, 9000, 0, 0, 11, 81711, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Unbound Earth Rager - In Combat - Cast ''Fracture''');
