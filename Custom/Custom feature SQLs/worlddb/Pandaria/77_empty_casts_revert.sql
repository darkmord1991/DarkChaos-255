-- Undo of 77_empty_casts.sql

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND ((`entryorguid` IN (55461, 55470, 56650, 60932, 65573, 65621, 66200, 66202, 66398, 2165573, 8470900, 8471101, 8473100, 8476200) AND `id` = 0) OR (`entryorguid` IN (65573, 2165573) AND `id` IN (1, 2, 3)) OR (`entryorguid` = 66398 AND `id` = 1) OR (`entryorguid` = 65638 AND `id` = 2));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(55461, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 12000, 20000, 0, 0, 11, 114152, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Grookin Reinforcement - On combat - Cast Throw Grenade'),
(55470, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 12000, 20000, 0, 0, 11, 115006, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Hozen Groundpounder - On combat - Cast Hozen Rage'),
(56650, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 12000, 20000, 0, 0, 11, 89932, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Stoneskin Basilisk - On combat - Cast Rupture Line'),
(60932, 0, 0, 0, 0, 0, 100, 0, 0, 0, 3400, 4700, 0, 0, 11, 128432, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Cast Cackling Howl'),
(65573, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 12000, 20000, 0, 0, 11, 127811, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Ik''thik Warrior - On combat - Master of Puppets'),
(65573, 0, 1, 0, 0, 0, 100, 0, 8000, 10000, 20000, 25000, 0, 0, 11, 127357, 1, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 'Ik''thik Warrior - On combat - Cast Seek and Destroy1'),
(65573, 0, 2, 0, 0, 0, 100, 0, 5000, 8000, 10000, 14000, 0, 0, 11, 127358, 1, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Ik''thik Warrior - On combat - Cast Seek and Destroy1'),
(65573, 0, 3, 0, 0, 0, 100, 0, 9000, 11000, 13000, 15000, 0, 0, 11, 127359, 1, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Ik''thik Warrior - On combat - Cast Seek and Destroy2'),
(65621, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 12000, 20000, 0, 0, 11, 115006, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Oona Goon - in combat - cast Hozen Rage'),
(65638, 0, 2, 0, 9, 0, 100, 0, 0, 0, 0, 0, 0, 8, 11, 129577, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Cast Chains of Torture'),
(66200, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 12000, 20000, 0, 0, 11, 130266, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Thunder Hold Soldier - in combat - cast Aimed Shot'),
(66202, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 12000, 20000, 0, 0, 11, 130266, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Thunder Hold Laborer - in combat - cast Shoot'),
(66398, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 12000, 20000, 0, 0, 11, 131022, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Garrosh''ar Grunt - On combat - Cast Shoot'),
(66398, 0, 1, 0, 0, 0, 100, 0, 8000, 10000, 20000, 25000, 0, 0, 11, 130791, 1, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 'Garrosh''ar Grunt - On combat - Cast Shoot'),
(2165573, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 12000, 20000, 0, 0, 11, 127811, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Ik''thik Warrior - On combat - Master of Puppets'),
(2165573, 0, 1, 0, 0, 0, 100, 0, 8000, 10000, 20000, 25000, 0, 0, 11, 127357, 1, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 'Ik''thik Warrior - On combat - Cast Seek and Destroy1'),
(2165573, 0, 2, 0, 0, 0, 100, 0, 5000, 8000, 10000, 14000, 0, 0, 11, 127358, 1, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Ik''thik Warrior - On combat - Cast Seek and Destroy1'),
(2165573, 0, 3, 0, 0, 0, 100, 0, 9000, 11000, 13000, 15000, 0, 0, 11, 127359, 1, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Ik''thik Warrior - On combat - Cast Seek and Destroy2'),
(8470900, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 12000, 20000, 0, 0, 11, 115006, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'World quest copy of 55470 - On combat - Cast Hozen Rage'),
(8471101, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 12000, 20000, 0, 0, 11, 115006, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'World quest copy of 65621 - in combat - cast Hozen Rage'),
(8473100, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 12000, 20000, 0, 0, 11, 69526, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'World quest copy of 57672 - On combat - Cast Barrel Toss'),
(8476200, 0, 0, 0, 9, 0, 100, 0, 0, 0, 0, 0, 0, 8, 11, 129577, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'World quest copy of 65638 - Cast Chains of Torture');
