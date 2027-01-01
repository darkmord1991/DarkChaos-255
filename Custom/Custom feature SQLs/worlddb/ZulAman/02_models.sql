-- Zul'Aman (map 826): creature_model_info for the 33 displays acore_world lacks (of 129; the others stay).
-- Values from: nelt_world 19, TC_Cata_world 4, same model 9, zero 1.
-- acore_world, needs a restart and the new CreatureDisplayInfo.dbc on the server (tools/za_install_rows.py).
-- Undo: 02_models_revert.sql. Generator: tools/za_cmi_sql.py

DELETE FROM `creature_model_info` WHERE `DisplayID` IN (31232, 37573, 37574, 38029, 38075, 38076, 38077, 38078, 38079, 38080, 38081, 38086, 38087, 38092, 38093, 38094, 38095, 38096, 38097, 38098, 38099, 38100, 38102, 38103, 38104, 38105, 38108, 38109, 38118, 38119, 38120, 38121, 38122);
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`, `VerifiedBuild`) VALUES
(31232, 0.416666, 1.8, 2, 0, NULL),
(37573, 0.255, 1.275, 2, 0, NULL),
(37574, 0.167449, 0.837245, 2, 0, NULL),
(38029, 0, 0, 2, 0, NULL),
(38075, 0.4979, 1.95, 2, 0, NULL),
(38076, 0.3978, 1.95, 2, 0, NULL),
(38077, 0.4979, 1.95, 2, 0, NULL),
(38078, 0.306, 1.5, 2, 0, NULL),
(38079, 0.383, 1.5, 2, 0, NULL),
(38080, 0.383, 1.5, 2, 0, NULL),
(38081, 0.9747, 4.05, 2, 0, NULL),
(38086, 0.306, 1.5, 0, 0, NULL),
(38087, 0.306, 1.5, 0, 0, NULL),
(38092, 0.306, 1.5, 0, 0, NULL),
(38093, 0.306, 1.5, 0, 0, NULL),
(38094, 0.306, 1.5, 0, 0, NULL),
(38095, 0.306, 1.5, 0, 0, NULL),
(38096, 0.306, 1.5, 0, 0, NULL),
(38097, 0.306, 1.5, 0, 0, NULL),
(38098, 0.306, 1.5, 1, 0, NULL),
(38099, 0.306, 1.5, 1, 0, NULL),
(38100, 0.208, 1.5, 1, 0, NULL),
(38102, 0.694444, 3, 0, 0, NULL),
(38103, 0.7986, 3.45, 2, 0, NULL),
(38104, 0.694444, 3, 0, 0, NULL),
(38105, 0.7986, 3.45, 2, 0, NULL),
(38108, 0.694444, 3, 0, 0, NULL),
(38109, 0.7986, 3.45, 2, 0, NULL),
(38118, 0.694444, 3, 0, 0, NULL),
(38119, 0.277778, 1.2, 0, 0, NULL),
(38120, 0.277778, 1.2, 0, 0, NULL),
(38121, 0.277778, 1.2, 0, 0, NULL),
(38122, 0.277778, 1.2, 0, 0, NULL);
