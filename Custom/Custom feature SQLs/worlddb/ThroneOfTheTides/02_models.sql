-- Throne of the Tides (map 643): creature_model_info for the 26 displays acore_world lacks (of 41; the others stay).
-- Values from: nelt_world 26.
-- acore_world, needs a restart and the new CreatureDisplayInfo.dbc on the server (tools/tott_install_rows.py).
-- Undo: 02_models_revert.sql. Generator: tools/tott_cmi_sql.py

DELETE FROM `creature_model_info` WHERE `DisplayID` IN (30408, 31539, 31674, 31982, 32018, 32081, 32259, 32312, 32313, 32348, 32578, 32911, 33322, 33792, 33845, 34135, 34342, 34352, 36746, 36747, 37356, 37370, 37386, 37387, 37388, 643001);
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`, `VerifiedBuild`) VALUES
(30408, 1.2, 1.5, 0, 0, NULL),
(31539, 0.417, 1.5, 0, 0, NULL),
(31674, 0.62, 6, 2, 0, NULL),
(31982, 0.347222, 0.5, 0, 0, NULL),
(32018, 0.62, 6, 2, 0, NULL),
(32081, 0.01, 7, 0, 0, NULL),
(32259, 0.525, 1.5, 2, 0, NULL),
(32312, 0.417, 1.5, 0, 0, NULL),
(32313, 0.417, 1.5, 0, 0, NULL),
(32348, 0.675, 3.375, 0, 0, NULL),
(32578, 0.351394, 1.15, 2, 0, NULL),
(32911, 0.3, 11, 0, 0, NULL),
(33322, 1.65, 60.5, 0, 0, NULL),
(33792, 0.93, 9, 2, 0, NULL),
(33845, 0.015278, 0.05, 2, 0, NULL),
(34135, 0.3, 50, 0, 0, NULL),
(34342, 1.085, 1.5, 1, 0, NULL),
(34352, 0.01, 1, 0, 0, NULL),
(36746, 0.306, 1.5, 0, 0, NULL),
(36747, 0.372, 1.5, 0, 0, NULL),
(37356, 0.5, 1, 2, 0, NULL),
(37370, 0.520833, 2.25, 0, 0, NULL),
(37386, 0.520833, 2.25, 0, 0, NULL),
(37387, 1.25, 1.25, 1, 0, NULL),
(37388, 1.25, 1.25, 1, 0, NULL),
(643001, 0.397228, 1.3, 2, 0, NULL);
