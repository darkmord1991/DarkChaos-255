-- Stratholme (map 821): the copy can be finished again, and the bots know its bosses.
-- For acore_world. No build. Takes effect at the next start. Safe to run twice. Way back: 09_behaviour_and_boss_credits_undo.sql
--
-- What was wrong since the copy was made (06_behaviour.sql):
--   * The table `conditions` was not copied. Baron Rivendare therefore evaded one second into every fight: his rule "evade near the doors"
--     had lost its "near the doors".
--   * 17237, 17239 and 17240 are only rays of light on the crystals, no teleports. 06 turned them into teleports, so all sixteen Thuzadin
--     Acolytes jumped to the crystals 50 yards above their chambers and no ziggurat could be cleared.
--   * 17475 to 17480 summon the baron's skeletons, they do not move him. In the copy he jumped about and had no skeletons.

-- 1. The rules "only if", with the ids of map 821 (15 of the 42 stock rows belong to the rays and are not needed, see 2).
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceId` = 0 AND `SourceEntry` IN (5500002, 5500003, 5500010, 5500033, 5500038, 5500046);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceId` = 1 AND `SourceEntry` IN (5600079, 5600094, 5600095, 5600096, 5600097, 5600098, 5600099);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (17279, 17471, 27191, 27203, 28731) AND `ElseGroup` = 20;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 5500010, 0, 0, 31, 1, 3, 5500010, 16740229, 0, 0, 0, '', 'Thuzadin Acolyte (map 821) - only the five of the second ziggurat upgrade it'),
(22, 1, 5500010, 0, 1, 31, 1, 3, 5500010, 16740230, 0, 0, 0, '', 'Thuzadin Acolyte (map 821) - only the five of the second ziggurat upgrade it'),
(22, 1, 5500010, 0, 2, 31, 1, 3, 5500010, 16740231, 0, 0, 0, '', 'Thuzadin Acolyte (map 821) - only the five of the second ziggurat upgrade it'),
(22, 1, 5500010, 0, 3, 31, 1, 3, 5500010, 16740232, 0, 0, 0, '', 'Thuzadin Acolyte (map 821) - only the five of the second ziggurat upgrade it'),
(22, 1, 5500010, 0, 4, 31, 1, 3, 5500010, 16740233, 0, 0, 0, '', 'Thuzadin Acolyte (map 821) - only the five of the second ziggurat upgrade it'),
(22, 3, 5500010, 0, 0, 29, 1, 5500010, 50, 0, 1, 0, 0, '', 'Thuzadin Acolyte (map 821) - only if no other acolyte lives within 50 yards'),
(22, 10, 5500002, 0, 0, 35, 1, 0, 5, 3, 0, 0, 0, '', 'Run action if distance to invoker >= 5'),
(22, 12, 5500002, 0, 0, 35, 1, 0, 5, 3, 1, 0, 0, '', 'Run action if distance to invoker not >= 5'),
(22, 10, 5500003, 0, 0, 35, 1, 0, 5, 3, 0, 0, 0, '', 'Run action if distance to invoker >= 5'),
(22, 12, 5500003, 0, 0, 35, 1, 0, 5, 3, 1, 0, 0, '', 'Run action if distance to invoker not >= 5'),
(22, 6, 5500033, 0, 0, 36, 0, 0, 0, 0, 1, 0, 0, '', 'Magistrate Barthilas (map 821) - action invoker is dead'),
(22, 13, 5500033, 0, 0, 21, 1, 16384, 0, 0, 1, 0, 0, '', 'Magistrate Barthilas (map 821) - is not fighting a player'),
(22, 18, 5500033, 0, 0, 13, 1, 6, 3, 0, 0, 0, 0, '', 'Magistrate Barthilas (map 821) - instance data 6 equals 3'),
(22, 18, 5500038, 0, 0, 30, 1, 5600022, 21, 0, 0, 0, 0, '', 'Baron Rivendare (map 821) - evade within 21 yards of the door 175405'),
(22, 18, 5500038, 0, 1, 30, 1, 5600101, 13, 0, 1, 0, 0, '', 'Baron Rivendare (map 821) - evade: not within 13 yards of Menethil''s Gift'),
(22, 18, 5500038, 0, 1, 30, 1, 5600070, 4, 0, 0, 0, 0, '', 'Baron Rivendare (map 821) - evade within 4 yards of the door 175796'),
(22, 7, 5500046, 0, 1, 29, 1, 5500024, 70, 0, 1, 0, 0, '', 'Timmy the Cruel (map 821) - no living Crimson Guardsman within 70 yards'),
(22, 7, 5500046, 0, 1, 29, 1, 5500025, 70, 0, 1, 0, 0, '', 'Timmy the Cruel (map 821) - no living Crimson Conjuror within 70 yards'),
(22, 7, 5500046, 0, 1, 29, 1, 5500026, 70, 0, 1, 0, 0, '', 'Timmy the Cruel (map 821) - no living Crimson Initiate within 70 yards'),
(22, 7, 5500046, 0, 1, 29, 1, 5500030, 70, 0, 1, 0, 0, '', 'Timmy the Cruel (map 821) - no living Crimson Gallant within 70 yards');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 5600079, 1, 0, 29, 1, 5500053, 50, 0, 1, 0, 0, '', 'Malor''s Strongbox (map 821) - Malor is not near'),
(22, 3, 5600094, 1, 0, 13, 1, 5, 3, 0, 0, 0, 0, '', 'Postbox (map 821) - instance data 5 equals 3'),
(22, 3, 5600095, 1, 0, 13, 1, 5, 3, 0, 0, 0, 0, '', 'Postbox (map 821) - instance data 5 equals 3'),
(22, 3, 5600096, 1, 0, 13, 1, 5, 3, 0, 0, 0, 0, '', 'Postbox (map 821) - instance data 5 equals 3'),
(22, 3, 5600097, 1, 0, 13, 1, 5, 3, 0, 0, 0, 0, '', 'Postbox (map 821) - instance data 5 equals 3'),
(22, 3, 5600098, 1, 0, 13, 1, 5, 3, 0, 0, 0, 0, '', 'Postbox (map 821) - instance data 5 equals 3'),
(22, 3, 5600099, 1, 0, 13, 1, 5, 3, 0, 0, 0, 0, '', 'Postbox (map 821) - instance data 5 equals 3');
-- The same for spells that look for a creature of the dungeon. The stock rows stay as they are, ours are one more "or".
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 17279, 0, 20, 31, 0, 3, 5500056, 0, 0, 0, 0, '', 'Target Stratholme Trigger (map 821)'),
(13, 1, 17471, 0, 20, 31, 0, 3, 5500067, 0, 0, 0, 0, '', 'Target Mindless Skeleton (map 821)'),
(13, 1, 28731, 0, 20, 31, 0, 3, 5500021, 0, 0, 0, 0, '', 'Target Ash''ari Crystal (map 821)'),
(13, 2, 27191, 0, 20, 31, 0, 3, 5500060, 0, 0, 0, 0, '', 'Target Jarien and Sothos Trigger (map 821)'),
(13, 2, 27203, 0, 20, 31, 0, 3, 5500060, 0, 0, 0, 0, '', 'Target Jarien and Sothos Trigger (map 821)');

-- 2. The acolytes stay in their chambers and send the ray to the crystal above them.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 5500010 AND `id` IN (4, 5, 6);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(5500010, 0, 4, 0, 1, 0, 100, 0, 5000, 5000, 5000, 5000, 0, 0, 11, 28731, 2, 0, 0, 0, 0, 19, 5500021, 60, 0, 0, 0, 0, 0, 0, 'Thuzadin Acolyte - Out of Combat - Cast Ribbon of Souls on the crystal above');

-- 3. The baron raises six skeletons again, of the level of the dungeon.
DELETE FROM `creature_template` WHERE `entry` = 5500067;
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `speed_walk`, `speed_run`, `detection_range`, `rank`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags2`, `type`, `AIName`, `MovementType`, `HealthModifier`, `CreatureImmunitiesId`, `VerifiedBuild`) VALUES
(5500067, 'Mindless Skeleton', 158, 158, 0, 21, 1, 1.14286, 18, 0, 1.9764, 2000, 2000, 1, 2048, 6, 'SmartAI', 1, 0.21638, -122, 12340);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 5500067;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(5500067, 0, 9784, 1, 1, 12340),
(5500067, 1, 7550, 1, 1, 12340),
(5500067, 2, 7555, 1, 1, 12340);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 5500067;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(5500067, 0, 0, 0, 1, 0, 100, 0, 0, 0, 3000, 3000, 0, 0, 49, 0, 0, 0, 0, 0, 0, 21, 150, 0, 0, 0, 0, 0, 0, 0, 'Mindless Skeleton - Out of Combat - Attack Start'),
(5500067, 0, 1, 0, 1, 0, 100, 513, 10000, 10000, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Mindless Skeleton - Out of Combat - Despawn'),
(5500067, 0, 2, 0, 8, 0, 100, 513, 17471, 0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Mindless Skeleton - On Spell Hit - Die');
UPDATE `smart_scripts` SET `action_type` = 12, `action_param1` = 5500067, `action_param2` = 2, `action_param3` = 300000, `target_type` = 8, `comment` = 'Baron Rivendare - In Combat - Raise a Mindless Skeleton' WHERE `source_type` = 0 AND `entryorguid` = 5500038 AND `id` BETWEEN 7 AND 12;
UPDATE `smart_scripts` SET `target_param1` = 5500067 WHERE `source_type` = 0 AND `entryorguid` = 5500038 AND `id` = 19;

-- 4. Timmy the Cruel as in today's stock dungeon: hidden until his guards are dead, then he comes out at the place where his path begins.
UPDATE `creature` SET `position_x` = 3624.6, `position_y` = -3188, `position_z` = 130.579, `orientation` = 2.99341 WHERE `guid` = 16740464 AND `id` = 5500046;
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` = 5500046) OR (`source_type` = 9 AND `entryorguid` = 8220014);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(5500046, 0, 0, 0, 0, 0, 100, 0, 10000, 15000, 10000, 15000, 0, 0, 11, 17470, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Timmy the Cruel - In Combat - Cast Ravenous Claw'),
(5500046, 0, 1, 0, 2, 0, 100, 1, 0, 50, 0, 0, 0, 0, 11, 8599, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Timmy the Cruel - Between 0-50% Health - Cast Enrage'),
(5500046, 0, 2, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Timmy the Cruel - On Aggro - Say Line 0'),
(5500046, 0, 3, 4, 11, 0, 100, 0, 0, 0, 0, 0, 0, 0, 47, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Timmy the Cruel - On Respawn - Set Invisible'),
(5500046, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 18, 768, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Timmy the Cruel - On Respawn - Set Immune to Players and NPCs'),
(5500046, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Timmy the Cruel - On Respawn - Set Event Phase 1'),
(5500046, 0, 6, 0, 1, 1, 100, 1, 10000, 10000, 10000, 10000, 0, 0, 80, 8220014, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Timmy the Cruel - Out of Combat - Run Emerge Actionlist'),
(8220014, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 17, 449, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Timmy the Cruel - Actionlist - Set Emerge Emote State'),
(8220014, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 47, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Timmy the Cruel - Actionlist - Set Visible'),
(8220014, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 19, 768, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Timmy the Cruel - Actionlist - Remove Immunity to Players and NPCs'),
(8220014, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Timmy the Cruel - Actionlist - Set Event Phase 0'),
(8220014, 9, 4, 0, 0, 0, 100, 0, 3500, 3500, 0, 0, 0, 0, 17, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Timmy the Cruel - Actionlist - Clear Emote State'),
(8220014, 9, 5, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 232, 2472270, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Timmy the Cruel - Actionlist - Start Repeating Path');

-- 5. The spirits of Jarien and Sothos look for each other, not for the stock ones.
UPDATE `smart_scripts` SET `target_param1` = 5500063 WHERE `source_type` = 0 AND `entryorguid` = 5500064 AND `id` = 3;
UPDATE `smart_scripts` SET `target_param1` = 5500062 WHERE `source_type` = 0 AND `entryorguid` = 5500065 AND `id` = 3;

-- 6. The kill credit of the thirteen bosses. Needs the rows 3760 to 3798 of the table file DungeonEncounter.dbc on the server.
DELETE FROM `instance_encounters` WHERE `entry` BETWEEN 3760 AND 3798;
INSERT INTO `instance_encounters` (`entry`, `creditType`, `creditEntry`, `lastEncounterDungeon`, `comment`) VALUES
(3760, 0, 5500043, 0, 'Stratholme 821 (normal) - The Unforgiven'),
(3761, 0, 5500045, 0, 'Stratholme 821 (normal) - Hearthsinger Forresten'),
(3762, 0, 5500046, 0, 'Stratholme 821 (normal) - Timmy the Cruel'),
(3763, 0, 5500051, 0, 'Stratholme 821 (normal) - Cannon Master Willey'),
(3764, 0, 5500053, 0, 'Stratholme 821 (normal) - Malor the Zealous'),
(3765, 0, 5500048, 0, 'Stratholme 821 (normal) - Archivist Galford'),
(3766, 0, 5500066, 0, 'Stratholme 821 (normal) - Balnazzar'),
(3767, 0, 5500034, 0, 'Stratholme 821 (normal) - Baroness Anastari'),
(3768, 0, 5500035, 0, 'Stratholme 821 (normal) - Nerub''enkan'),
(3769, 0, 5500036, 0, 'Stratholme 821 (normal) - Maleki the Pallid'),
(3770, 0, 5500033, 0, 'Stratholme 821 (normal) - Magistrate Barthilas'),
(3771, 0, 5500037, 0, 'Stratholme 821 (normal) - Ramstein the Gorger'),
(3772, 0, 5500038, 0, 'Stratholme 821 (normal) - Baron Rivendare'),
(3773, 0, 5500043, 0, 'Stratholme 821 (heroic) - The Unforgiven'),
(3774, 0, 5500045, 0, 'Stratholme 821 (heroic) - Hearthsinger Forresten'),
(3775, 0, 5500046, 0, 'Stratholme 821 (heroic) - Timmy the Cruel'),
(3776, 0, 5500051, 0, 'Stratholme 821 (heroic) - Cannon Master Willey'),
(3777, 0, 5500053, 0, 'Stratholme 821 (heroic) - Malor the Zealous'),
(3778, 0, 5500048, 0, 'Stratholme 821 (heroic) - Archivist Galford'),
(3779, 0, 5500066, 0, 'Stratholme 821 (heroic) - Balnazzar'),
(3780, 0, 5500034, 0, 'Stratholme 821 (heroic) - Baroness Anastari'),
(3781, 0, 5500035, 0, 'Stratholme 821 (heroic) - Nerub''enkan'),
(3782, 0, 5500036, 0, 'Stratholme 821 (heroic) - Maleki the Pallid'),
(3783, 0, 5500033, 0, 'Stratholme 821 (heroic) - Magistrate Barthilas'),
(3784, 0, 5500037, 0, 'Stratholme 821 (heroic) - Ramstein the Gorger'),
(3785, 0, 5500038, 0, 'Stratholme 821 (heroic) - Baron Rivendare'),
(3786, 0, 5500043, 0, 'Stratholme 821 (Mythic) - The Unforgiven'),
(3787, 0, 5500045, 0, 'Stratholme 821 (Mythic) - Hearthsinger Forresten'),
(3788, 0, 5500046, 0, 'Stratholme 821 (Mythic) - Timmy the Cruel'),
(3789, 0, 5500051, 0, 'Stratholme 821 (Mythic) - Cannon Master Willey'),
(3790, 0, 5500053, 0, 'Stratholme 821 (Mythic) - Malor the Zealous'),
(3791, 0, 5500048, 0, 'Stratholme 821 (Mythic) - Archivist Galford'),
(3792, 0, 5500066, 0, 'Stratholme 821 (Mythic) - Balnazzar'),
(3793, 0, 5500034, 0, 'Stratholme 821 (Mythic) - Baroness Anastari'),
(3794, 0, 5500035, 0, 'Stratholme 821 (Mythic) - Nerub''enkan'),
(3795, 0, 5500036, 0, 'Stratholme 821 (Mythic) - Maleki the Pallid'),
(3796, 0, 5500033, 0, 'Stratholme 821 (Mythic) - Magistrate Barthilas'),
(3797, 0, 5500037, 0, 'Stratholme 821 (Mythic) - Ramstein the Gorger'),
(3798, 0, 5500038, 0, 'Stratholme 821 (Mythic) - Baron Rivendare');
