-- End Time (map 938): creature_model_info for the 22 displays acore_world lacks (of 53; the others stay).
-- Written by other files that run first: none
-- Values from: nelt_world 18, TC_Cata_world 1, same model 2, zero 1. Gender of a character look: from CreatureDisplayInfoExtra.
-- acore_world, needs a restart and the new CreatureDisplayInfo.dbc on the server (row files in J:/ClaudeTemp/cot3/et/tables).
-- Undo: 02_models_revert.sql. Generator: HourOfTwilight/tools/cot_cmi_sql.py et

DELETE FROM `creature_model_info` WHERE `DisplayID` IN (38671, 38791, 38796, 38802, 38848, 38894, 38908, 38909, 38910, 38911, 38931, 38961, 38962, 38963, 38964, 38965, 39066, 39067, 39524, 39559, 39617, 39909);
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`, `VerifiedBuild`) VALUES
(38671, 1.09468, 3.75, 2, 0, NULL),
(38791, 1.9494, 8.1, 0, 0, NULL),
(38796, 0, 0, 2, 0, NULL),
(38802, 0.62, 1.5, 1, 0, NULL),
(38848, 0.05, 1.5, 2, 0, NULL),
(38894, 0.62, 1.5, 2, 0, NULL),
(38908, 0.459, 2.25, 1, 0, NULL),
(38909, 0.459, 2.25, 1, 0, NULL),
(38910, 0.459, 2.25, 1, 0, NULL),
(38911, 0.459, 2.25, 1, 0, NULL),
(38931, 2.5, 20, 2, 0, NULL),
(38961, 0.5446, 2.1, 0, 0, NULL),
(38962, 0.459, 2.25, 0, 0, NULL),
(38963, 0.5745, 2.25, 0, 0, NULL),
(38964, 0.5745, 2.25, 1, 0, NULL),
(38965, 0.5205, 2.25, 0, 0, NULL),
(39066, 0.45, 1.5, 2, 0, NULL),
(39067, 0.45, 1.5, 2, 0, NULL),
(39524, 0.31, 6, 2, 0, NULL),
(39559, 0.1, 5, 1, 0, NULL),
(39617, 0.558, 1.8, 1, 0, NULL),
(39909, 0.278, 1.25, 1, 0, NULL);
