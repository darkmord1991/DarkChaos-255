-- Hour of Twilight (map 940): creature_model_info for the 25 displays acore_world lacks (of 81; the others stay).
-- Written by other files that run first: none
-- Values from: nelt_world 23, TC_Cata_world 1, same model 1. Gender of a character look: from CreatureDisplayInfoExtra.
-- acore_world, needs a restart and the new CreatureDisplayInfo.dbc on the server (row files in J:/ClaudeTemp/cot3/hot/tables).
-- Undo: 02_models_revert.sql. Generator: HourOfTwilight/tools/cot_cmi_sql.py hot

DELETE FROM `creature_model_info` WHERE `DisplayID` IN (35219, 35943, 38333, 38916, 38991, 38992, 38995, 39030, 39031, 39032, 39033, 39034, 39094, 39145, 39343, 39344, 39345, 39346, 39373, 39374, 39375, 39397, 39581, 39790, 40164);
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`, `VerifiedBuild`) VALUES
(35219, 0.306, 1.5, 0, 0, NULL),
(35943, 5, 50, 0, 0, NULL),
(38333, 0.8, 8, 2, 0, NULL),
(38916, 5.29684, 2.5, 2, 0, NULL),
(38991, 0.4284, 2.1, 0, 0, NULL),
(38992, 0.4284, 2.1, 0, 0, NULL),
(38995, 0.86175, 3.375, 1, 0, NULL),
(39030, 0.5745, 2.25, 0, 0, NULL),
(39031, 0.4284, 2.1, 0, 0, NULL),
(39032, 0.4284, 2.1, 1, 0, NULL),
(39033, 0.4858, 2.1, 0, 0, NULL),
(39034, 0.5208, 2.1, 0, 0, NULL),
(39094, 0.775, 17.5, 2, 0, NULL),
(39145, 0.341, 1.1, 0, 0, NULL),
(39343, 0.279, 1.8, 2, 0, NULL),
(39344, 0.248, 4.88, 2, 0, NULL),
(39345, 0.1, 5, 2, 0, NULL),
(39346, 0.341, 5, 2, 0, NULL),
(39373, 0.5745, 2.25, 0, 0, NULL),
(39374, 0.5745, 2.25, 0, 0, NULL),
(39375, 0.5745, 2.25, 0, 0, NULL),
(39397, 0.9, 3, 2, 0, NULL),
(39581, 2, 8, 2, 0, NULL),
(39790, 0.465, 1.5, 2, 0, NULL),
(40164, 1.2, 1.2, 2, 0, NULL);
