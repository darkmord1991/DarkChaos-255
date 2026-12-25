-- Three quests that hang on a friendly person (database: acore_world, 2026-12-24)
--
--  1. 27156 It's About Time! (Hearthglen, map 751): the seven trainees belong to the Argent Crusade. Whoever is friendly with it could
--     not attack them, and their line "Lieutenant Myner asked me to challenge you to a duel" was hidden. Now the line shows while the
--     quest is open: the trainee fights the challenger, gives up at 15 percent health, gives the credit and leaves for five minutes.
--     27157 Drudges... <Sigh> waits behind it.
--  2. 26312 Crumbling Defenses (Deepholm): Hargoth Dimblaze, Tawn Winterbluff and Stormcaller Mylra thank whoever comes near once
--     their own fight is over, but never gave the credit. Now they do. The quest opens with 26315 (file 08).
--  3. 28056 Rise, Obsidion (map 753): Lathoric the Black belonged to Booty Bay; whoever is friendly with it could not attack him.
--     He is hostile now, like the original Lathoric (8391) in this database.
--
-- Active after a restart of the worldserver. Can be run twice. Way back: 11_duel_and_relief.revert.sql

-- 1. the duel in Hearthglen
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 3645162;
UPDATE `gossip_menu_option` SET `OptionType` = 1, `OptionNpcFlag` = 1 WHERE `MenuID` = 11943 AND `OptionID` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 11943 AND `SourceEntry` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 11943, 0, 0, 0, 9, 0, 27156, 0, 0, 0, 0, 0, '', 'Hearthglen Trainee: the challenge only with quest 27156');
DELETE FROM `creature_text` WHERE `CreatureID` = 3645162;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(3645162, 0, 0, 'Fine.  You want some of this?', 12, 0, 100, 0, 0, 0, 0, 0, 'Hearthglen Trainee'),
(3645162, 0, 1, 'The time for the Crusade is now!', 12, 0, 100, 0, 0, 0, 0, 0, 'Hearthglen Trainee'),
(3645162, 0, 2, 'Fine... but I won''t hold back!', 12, 0, 100, 0, 0, 0, 0, 0, 'Hearthglen Trainee'),
(3645162, 0, 3, 'Get ready, ''cause here I come!', 12, 0, 100, 0, 0, 0, 0, 0, 'Hearthglen Trainee'),
(3645162, 1, 0, 'Well fought.', 12, 0, 100, 0, 0, 0, 0, 0, 'Hearthglen Trainee'),
(3645162, 1, 1, 'I suppose I need some more practice.', 12, 0, 100, 0, 0, 0, 0, 0, 'Hearthglen Trainee'),
(3645162, 1, 2, 'Mom was right... I''ll NEVER make it into the Argent Crusade.', 12, 0, 100, 0, 0, 0, 0, 0, 'Hearthglen Trainee'),
(3645162, 1, 3, 'You win.  This time.', 12, 0, 100, 0, 0, 0, 0, 0, 'Hearthglen Trainee');
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3645162 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3645162, 0, 0, 1, 25, 0, 100, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: duel: peaceful again'),
(3645162, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 81, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: duel: can be challenged'),
(3645162, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 42, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: duel: cannot be killed'),
(3645162, 0, 3, 4, 62, 0, 100, 0, 11943, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: duel: remembers the challenger'),
(3645162, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: duel: closes the talk'),
(3645162, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 83, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: duel: no second challenger'),
(3645162, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: duel: takes the challenge'),
(3645162, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 2, 14, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: duel: fights'),
(3645162, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: duel: attacks the challenger'),
(3645162, 0, 9, 10, 2, 0, 100, 0, 0, 15, 0, 0, 0, 0, 33, 3645162, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: duel: beaten: credit for the challenger'),
(3645162, 0, 10, 11, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 27, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: duel: stops the fight'),
(3645162, 0, 11, 12, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: duel: peaceful again'),
(3645162, 0, 12, 13, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: duel: admits it'),
(3645162, 0, 13, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 5000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: duel: leaves');

-- 2. the three helpers in Deepholm
UPDATE `smart_scripts` SET `link` = 10 WHERE `entryorguid` IN (42788, 44352, 44353) AND `source_type` = 0 AND `id` = 0 AND `event_type` = 10;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (42788, 44352, 44353) AND `source_type` = 0 AND `id` = 10;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(42788, 0, 10, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 42788, 0, 0, 0, 0, 0, 18, 25, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: 26312 relieved: credit for the players around'),
(44352, 0, 10, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 44352, 0, 0, 0, 0, 0, 18, 25, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: 26312 relieved: credit for the players around'),
(44353, 0, 10, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 44353, 0, 0, 0, 0, 0, 18, 25, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: 26312 relieved: credit for the players around');

-- 3. Lathoric the Black
UPDATE `creature_template` SET `faction` = 14 WHERE `entry` = 4308391;
