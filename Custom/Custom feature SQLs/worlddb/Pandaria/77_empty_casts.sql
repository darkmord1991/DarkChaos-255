-- Pandaria: 15 kinds of enemies whose only spells did nothing (322 spawns)
--
-- Their spells (Seek and Destroy, Cackling Howl, Shoot 130791, Rupture Line, Throw Grenade and others) have no effect in our client and no script on the
-- server, so these enemies only swung their weapons. Spell 115006 is even a leftover of our own with another meaning. They now cast a working spell of a relative:
-- * Grookin Reinforcement 55461: Savage Strikes from Broketooth Charger
-- * Hozen Groundpounder 55470: Savage Strikes from Broketooth Charger
-- * Stoneskin Basilisk 56650: Chomp from Veiled Basilisk
-- * Ashfang Hyena 60932: Rend from Swift Gray Wolf
-- * Ik'thik Warrior 65573: Infected Slash from Ik'thik Infestor
-- * Oona Goon 65621: Savage Strikes from Broketooth Charger
-- * Korjan Slavemaster 65638: Dominating Strike from Shao-Tien Dominator
-- * Thunder Hold Soldier 66200: Shoot from Gai-Cho Boltshooter
-- * Thunder Hold Laborer 66202: Shoot from Gai-Cho Boltshooter
-- * Garrosh'ar Grunt 66398: Shoot from Gai-Cho Boltshooter
-- * Ik'thik Warrior 2165573: Infected Slash from Ik'thik Infestor
-- * Dokko Barrelback 8470900: Savage Strikes from Broketooth Charger
-- * Oona Goon 8471101: Savage Strikes from Broketooth Charger
-- * Ale-Addled Hozen 8473100: Savage Strikes from Broketooth Charger
-- * Korjan Slavemaster 8476200: Dominating Strike from Shao-Tien Dominator
-- Strength as in 72 and 76. Works from the next start of the server. Can be run again. Undo: 77_empty_casts_revert.sql.

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND ((`entryorguid` IN (55461, 55470, 56650, 60932, 65573, 65621, 66200, 66202, 66398, 2165573, 8470900, 8471101, 8473100, 8476200) AND `id` = 0) OR (`entryorguid` IN (65573, 2165573) AND `id` IN (1, 2, 3)) OR (`entryorguid` = 66398 AND `id` = 1) OR (`entryorguid` = 65638 AND `id` = 2));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(55461, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 9000, 14000, 0, 0, 11, 119569, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Grookin Reinforcement - In Combat - Cast ''Savage Strikes'' (DC)'),
(55470, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 9000, 14000, 0, 0, 11, 119569, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Hozen Groundpounder - In Combat - Cast ''Savage Strikes'' (DC)'),
(56650, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 10000, 15000, 0, 0, 218, 32906, 0, 5, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Stoneskin Basilisk - In Combat - Cast ''Chomp'' (DC)'),
(60932, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 17000, 22000, 0, 0, 218, 13443, 0, 7, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Ashfang Hyena - In Combat - Cast ''Rend'' (DC)'),
(65573, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 118532, 0, 0, 9, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Ik''thik Warrior - In Combat - Cast ''Infected Slash'' (DC)'),
(65621, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 9000, 14000, 0, 0, 11, 119569, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Oona Goon - In Combat - Cast ''Savage Strikes'' (DC)'),
(65638, 0, 2, 0, 0, 0, 100, 0, 3000, 6000, 11000, 16000, 0, 0, 218, 126177, 0, 0, 14, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Korjan Slavemaster - In Combat - Cast ''Dominating Strike'' (DC)'),
(66200, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 121263, 0, 38, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Thunder Hold Soldier - In Combat - Cast ''Shoot'' (DC)'),
(66202, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 121263, 0, 38, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Thunder Hold Laborer - In Combat - Cast ''Shoot'' (DC)'),
(66398, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 121263, 0, 38, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Garrosh''ar Grunt - In Combat - Cast ''Shoot'' (DC)'),
(2165573, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 118532, 0, 0, 9, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Ik''thik Warrior - In Combat - Cast ''Infected Slash'' (DC)'),
(8470900, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 9000, 14000, 0, 0, 11, 119569, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Dokko Barrelback - In Combat - Cast ''Savage Strikes'' (DC)'),
(8471101, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 9000, 14000, 0, 0, 11, 119569, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Oona Goon - In Combat - Cast ''Savage Strikes'' (DC)'),
(8473100, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 9000, 14000, 0, 0, 11, 119569, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Ale-Addled Hozen - In Combat - Cast ''Savage Strikes'' (DC)'),
(8476200, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 11000, 16000, 0, 0, 218, 126177, 0, 0, 14, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Korjan Slavemaster - In Combat - Cast ''Dominating Strike'' (DC)');
