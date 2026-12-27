-- 24742 Finding the Source (map 752): the thermometer reads only at Krakle's Thermometer, and none of its eight
-- spots there had a script, so no spot gave the credit. The same as on map 1: one hot spot, the others too cold.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (-10069722, -10069723, -10069724, -10069725, -10069726, -10069727, -10069728, -10069729);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(-10069729, 0, 0, 1, 8, 0, 100, 512, 16378, 0, 0, 0, 0, 0, 33, 10541, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Krakle''s Thermometer - On Spellhit ''Temperature Reading'' - Quest Credit ''Finding the Source'''),
(-10069729, 0, 1, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Krakle''s Thermometer - On Spellhit ''Temperature Reading'' - Say Line 0'),
(-10069722, 0, 0, 0, 8, 0, 100, 0, 16378, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Krakle''s Thermometer - On Spellhit ''Temperature Reading'' - Say Line 1'),
(-10069723, 0, 0, 0, 8, 0, 100, 0, 16378, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Krakle''s Thermometer - On Spellhit ''Temperature Reading'' - Say Line 1'),
(-10069724, 0, 0, 0, 8, 0, 100, 0, 16378, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Krakle''s Thermometer - On Spellhit ''Temperature Reading'' - Say Line 1'),
(-10069725, 0, 0, 0, 8, 0, 100, 0, 16378, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Krakle''s Thermometer - On Spellhit ''Temperature Reading'' - Say Line 1'),
(-10069726, 0, 0, 0, 8, 0, 100, 0, 16378, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Krakle''s Thermometer - On Spellhit ''Temperature Reading'' - Say Line 1'),
(-10069727, 0, 0, 0, 8, 0, 100, 0, 16378, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Krakle''s Thermometer - On Spellhit ''Temperature Reading'' - Say Line 1'),
(-10069728, 0, 0, 0, 8, 0, 100, 0, 16378, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Krakle''s Thermometer - On Spellhit ''Temperature Reading'' - Say Line 1');
