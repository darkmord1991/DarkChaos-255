-- Boot log round 39 (2026-12-08, minipc run since 2026-12-07 20:32 UTC, Errors.log and Server.log compared with the
-- runs of 12-06 and 12-07). World DB only. Every statement is safe to re-run. Revert: 342_boot_log_round39_revert.sql.
--
-- Fixed here:
-- 1. Culling of Stratholme, the crowd around Brandon Eiredeck: npc_cos_stratholme_citizien makes every citizen
--    within 10 yards of him say text group 3 (SAY_BRANDON_CROWD_AMBIENT), but only the Agitated Stratholme Citizen
--    31126 had that group (upstream 2026_03_22_02). Stratholme Resident 28169 and Agitated Stratholme Resident
--    31127 stand there too: "Could not find TextGroup 3" 236 times in one night. They get the crowd's other retail
--    lines (broadcast texts 32030, 32031, 32033, 32034, 32036, 32037); 31126 keeps 32032 and 32035.
-- 2. Blackwing Descent, Omnotron Defense System: the golems walk path 4218600 (BOSS_OMNOTRON * 100 in
--    boss_omnotron_defense_system.cpp) once they reach their start point, but the path did not exist: "creature
--    Magmatron ... doesn't have waypoint path id: 4218600", and they stood still. The 4 points come from the
--    Cata 4.3.4 world database (cata_world), next to the Omnotron spawn at (-325, -419). The path repeats.
-- 3. Josie Birch's copy in the guild house Dalaran (map 1409, spawn 9283030, path 53865941, a copy of the Dalaran
--    path 1147810): point 3 runs waypoint script 1077, First Aid on a Wounded Dalaran Shield Guard (32651), and
--    no such guard is spawned on map 1409: "SCRIPT_COMMAND_CAST_SPELL ('waypoint_scripts' script id: 1077) no
--    target unit found for spell 746", 14 times in one night. The copy's point 3 runs nothing now. Her kneel
--    (1078) and her First Aid on the Wounded Dalaran Watcher (1079, spawned on map 1409) stay; the stock path
--    keeps 1077.
--
-- Not here: the Risen Zombie lines, and the Brandon and Stephanie crowds never turning into zombies, are a script
-- bug, fixed in culling_of_stratholme.cpp (needs a build).

-- 1. Brandon Eiredeck's crowd
DELETE FROM `creature_text` WHERE `CreatureID` IN (28169, 31127) AND `GroupID` = 3;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(28169, 3, 0, 'My family''s sick!', 12, 0, 100, 5, 0, 0, 32030, 0, 'Stratholme Resident - Brandon Crowd'),
(28169, 3, 1, 'The whole city''s ill!', 12, 0, 100, 5, 0, 0, 32031, 0, 'Stratholme Resident - Brandon Crowd'),
(28169, 3, 2, 'You brought this down on us! I''d bet gold on it!', 12, 0, 100, 5, 0, 0, 32033, 0, 'Stratholme Resident - Brandon Crowd'),
(28169, 3, 3, 'It''s poison! Cartloads of poison!', 12, 0, 100, 5, 0, 0, 32034, 0, 'Stratholme Resident - Brandon Crowd'),
(28169, 3, 4, 'Give us one good reason why we shouldn''t set fire to these sacks!', 12, 0, 100, 5, 0, 0, 32036, 0, 'Stratholme Resident - Brandon Crowd'),
(28169, 3, 5, 'This is all your fault!', 12, 0, 100, 5, 0, 0, 32037, 0, 'Stratholme Resident - Brandon Crowd'),
(31127, 3, 0, 'My family''s sick!', 12, 0, 100, 5, 0, 0, 32030, 0, 'Agitated Stratholme Resident - Brandon Crowd'),
(31127, 3, 1, 'The whole city''s ill!', 12, 0, 100, 5, 0, 0, 32031, 0, 'Agitated Stratholme Resident - Brandon Crowd'),
(31127, 3, 2, 'You brought this down on us! I''d bet gold on it!', 12, 0, 100, 5, 0, 0, 32033, 0, 'Agitated Stratholme Resident - Brandon Crowd'),
(31127, 3, 3, 'It''s poison! Cartloads of poison!', 12, 0, 100, 5, 0, 0, 32034, 0, 'Agitated Stratholme Resident - Brandon Crowd'),
(31127, 3, 4, 'Give us one good reason why we shouldn''t set fire to these sacks!', 12, 0, 100, 5, 0, 0, 32036, 0, 'Agitated Stratholme Resident - Brandon Crowd'),
(31127, 3, 5, 'This is all your fault!', 12, 0, 100, 5, 0, 0, 32037, 0, 'Agitated Stratholme Resident - Brandon Crowd');

-- 2. Omnotron Defense System golem path
DELETE FROM `waypoint_data` WHERE `id` = 4218600;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`, `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(4218600, 1, -309.773, -392.986, 213.949, NULL, 0, 0, 0, 0, 0, 100, 0),
(4218600, 2, -324.78, -399.078, 213.825, NULL, 0, 0, 0, 0, 0, 100, 0),
(4218600, 3, -342.267, -392.661, 213.937, NULL, 0, 0, 0, 0, 0, 100, 0),
(4218600, 4, -324.78, -399.078, 213.825, NULL, 0, 0, 0, 0, 0, 100, 0);

-- 3. Josie Birch's copy on map 1409: no First Aid on a guard that is not there
UPDATE `waypoint_data` SET `action` = 0 WHERE `id` = 53865941 AND `point` = 3 AND `action` = 1077;
