-- Pandaria: takes 22_rare_families.sql back (the rows the zone files write)

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN
    (50350, 50351, 50352, 50354, 50355, 50356, 50782, 50783, 50787, 50789, 50791, 50805, 50808, 50811, 50817, 50820,
    50821, 50823, 50828, 50831, 50832, 50836);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`,
    `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`,
    `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`,
    `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`,
    `comment`) VALUES
(50782,0,0,0,4,0,100,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Sarnak - On aggro - Say line 0 (DC round 8)'),
(50783,0,0,0,4,0,100,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Salyin Warscout - On aggro - Say line 0 (DC round 8)');

UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN
    (50350, 50351, 50352, 50354, 50355, 50356, 50787, 50789, 50791, 50805, 50808, 50811, 50817, 50820, 50821, 50823,
    50828, 50831, 50832, 50836);
UPDATE `creature_template` SET `minlevel` = 210, `maxlevel` = 212 WHERE `entry` = 64014;
