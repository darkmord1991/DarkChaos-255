-- Two missing lines of the Blazing Trainer in Hyjal (12-28)
--
-- Agility Training: Run Like Hell! (25499) fails when the trainer catches the player or when the player leaves the area. The
-- script says so with the lines 1 and 2, but only line 0 was ever imported: the quest failed without a word. No source of ours
-- has the original wording, so these are our own words.
-- Active from the next server start. Undo: 08_trainer_texts_revert.sql

DELETE FROM `creature_text` WHERE `CreatureID` = 3640434 AND `GroupID` IN (1, 2);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(3640434, 1, 0, 'The Blazing Trainer caught you! Abandon the quest and speak to Instructor Mylva to try again.', 41, 0, 100, 0, 3000, 0, 0, 0, 'Blazing Trainer - player caught (DC)'),
(3640434, 2, 0, 'You left the training area! Abandon the quest and speak to Instructor Mylva to try again.', 41, 0, 100, 0, 3000, 0, 0, 0, 'Blazing Trainer - player left the area (DC)');
