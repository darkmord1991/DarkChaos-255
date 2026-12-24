-- Undo of 42_voice_lines.sql: these lines are missing again.

DELETE FROM `creature_text` WHERE `CreatureID` = 56473 AND (`GroupID`, `ID`) IN ((0, 0));
DELETE FROM `creature_text` WHERE `CreatureID` = 56732 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (3, 0), (4, 0), (4, 1), (5, 0));
DELETE FROM `creature_text` WHERE `CreatureID` = 59822 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (3, 0), (4, 0), (5, 0));
DELETE FROM `creature_text` WHERE `CreatureID` = 67260 AND (`GroupID`, `ID`) IN ((39, 0), (40, 0), (41, 0), (42, 0));
DELETE FROM `creature_text` WHERE `CreatureID` = 67678 AND (`GroupID`, `ID`) IN ((2, 0));
DELETE FROM `creature_text` WHERE `CreatureID` = 68904 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (3, 0));
DELETE FROM `creature_text` WHERE `CreatureID` = 68905 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (3, 0));
DELETE FROM `creature_text` WHERE `CreatureID` = 69132 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (2, 1), (2, 2), (3, 0), (3, 1), (4, 0));
DELETE FROM `creature_text` WHERE `CreatureID` = 70279 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (3, 0), (4, 0), (5, 0), (6, 0), (7, 0), (8, 0), (9, 0));
DELETE FROM `creature_text` WHERE `CreatureID` = 71480 AND (`GroupID`, `ID`) IN ((0, 0), (2, 0), (3, 0), (5, 0), (6, 0));
DELETE FROM `creature_text` WHERE `CreatureID` = 71858 AND (`GroupID`, `ID`) IN ((0, 0), (2, 0), (5, 0), (8, 0));
DELETE FROM `creature_text` WHERE `CreatureID` = 72248 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (3, 0), (4, 0), (5, 0), (8, 0), (9, 0), (15, 0));
DELETE FROM `creature_text` WHERE `CreatureID` = 72302 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (3, 0), (4, 0), (5, 0), (6, 0), (7, 0));
DELETE FROM `creature_text` WHERE `CreatureID` = 72356 AND (`GroupID`, `ID`) IN ((0, 0));
DELETE FROM `creature_text` WHERE `CreatureID` = 72438 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (3, 0), (4, 0));
DELETE FROM `creature_text` WHERE `CreatureID` = 72492 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0));
DELETE FROM `creature_text` WHERE `CreatureID` = 72498 AND (`GroupID`, `ID`) IN ((0, 0));
DELETE FROM `creature_text` WHERE `CreatureID` = 72561 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (3, 0), (4, 0), (5, 0), (6, 0));
DELETE FROM `creature_text` WHERE `CreatureID` = 73550 AND (`GroupID`, `ID`) IN ((0, 0));
DELETE FROM `creature_text` WHERE `CreatureID` = 73551 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0));
DELETE FROM `creature_text` WHERE `CreatureID` = 73598 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (3, 0), (4, 0));
DELETE FROM `creature_text` WHERE `CreatureID` = 73962 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(56732, 0, 0, '', 14, 0, 100, 0, 0, 0, 0, 0, 'Liu Flameheart'),
(56732, 1, 0, '', 14, 0, 100, 0, 0, 0, 0, 0, 'Liu Flameheart'),
(56732, 2, 0, '', 14, 0, 100, 0, 0, 0, 0, 0, 'Liu Flameheart'),
(56732, 3, 0, '', 14, 0, 100, 0, 0, 0, 0, 0, 'Liu Flameheart'),
(56732, 4, 0, '', 14, 0, 100, 0, 0, 0, 0, 0, 'Liu Flameheart'),
(56732, 4, 1, '', 14, 0, 100, 0, 0, 0, 0, 0, 'Liu Flameheart'),
(56732, 5, 0, '', 14, 0, 100, 0, 0, 0, 0, 0, 'Liu Flameheart');
