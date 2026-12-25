-- Places on the Broken Isles where bots stood for minutes: the demon eye of the quest Eye See You, the walk of the quest Runas Knows the Way, flying creatures without flight
-- For the database acore_world. Can be run again. Takes effect at the next restart; the first part needs the new program, without it the server only reports an unknown script name.

-- Eye See You (42375): bots no longer get the demon eye they cannot steer, they walk to the three places
DELETE FROM `spell_script_names` WHERE `spell_id` = 212754 AND `ScriptName` = 'spell_eye_see_you_eye_of_kilrogg_dc';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(212754, 'spell_eye_see_you_eye_of_kilrogg_dc');

-- Runas Knows the Way (37857): whoever comes to the end of the walk gets the credit, with or without Runas (the Runas who stands there, spawn 5721351, keeps his gossip)
DELETE FROM `smart_scripts` WHERE `entryorguid` = -5721351 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(-5721351, 0, 0, 1, 62, 0, 100, 0, 18200, 0, 0, 0, 0, 0, 134, 180019, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Runas the Shamed - On Gossip Option Selected - Invoker Casts Summon Runas'),
(-5721351, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 9038300, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Runas the Shamed - Linked - Run Script'),
(-5721351, 0, 2, 0, 1, 0, 100, 0, 0, 0, 1000, 1000, 0, 0, 33, 90406, 0, 0, 0, 0, 0, 17, 0, 45, 0, 0, 0, 0, 0, 0, 'Runas the Shamed - Every second out of combat - Quest Credit ''Runas Knows the Way'' to the players within 45 yd (DC)');

-- 32 creatures that hang in the air can fly: without this they counted as walking monsters, and bots were sent to hunt under them (Dreadfang Skyterror stands 190 yd over the sea)
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (
91082, 91084, 91799, 91800, 92117, 92118, 92375, 92630, 92701, 93333, 93561, 93750, 94208, 94290, 94347, 94929,
95030, 95224, 97143, 97976, 98303, 98743, 101110, 102632, 103549, 104646, 106086, 112444, 5692630);
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`) VALUES
(91082, 1, 1, 1, 0),
(91084, 1, 1, 1, 0),
(91799, 1, 1, 1, 0),
(91800, 1, 1, 1, 0),
(92117, 1, 1, 1, 0),
(92118, 1, 1, 1, 0),
(92375, 1, 1, 1, 0),
(92630, 1, 1, 1, 0),
(92701, 1, 1, 1, 0),
(93333, 1, 1, 1, 0),
(93561, 1, 1, 1, 0),
(93750, 1, 1, 1, 0),
(94208, 1, 1, 1, 0),
(94290, 1, 1, 1, 0),
(94347, 1, 1, 1, 0),
(94929, 1, 1, 1, 0),
(95030, 1, 1, 1, 0),
(95224, 1, 1, 1, 0),
(97143, 1, 1, 1, 0),
(97976, 1, 1, 1, 0),
(98303, 1, 1, 1, 0),
(98743, 1, 1, 1, 0),
(101110, 1, 1, 1, 0),
(102632, 1, 1, 1, 0),
(103549, 1, 1, 1, 0),
(104646, 1, 1, 1, 0),
(106086, 1, 1, 1, 0),
(112444, 1, 1, 1, 0),
(5692630, 1, 1, 1, 0);
UPDATE `creature_template_movement` SET `Flight` = 1 WHERE `CreatureId` IN (97953, 108004, 114793);
