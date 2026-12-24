-- Broken Isles looks: creature_model_info for 21 display ids (made by BrokenIsles/tools/run_looks.py gen with
-- worlddb/Pandaria/tools/p2_looks_gen.py from bfa_world's creature_model_info). Needs the staged DBC rows of
-- looks/dbc_rows in the server's data/dbc first. Revert: 03_creature_model_info_revert.sql.

DELETE FROM `creature_model_info` WHERE `DisplayID` IN (38845, 62703, 64808, 67466, 68225, 69803, 69816, 69849, 70163,
    70164, 70165, 70659, 70775, 70946, 70975, 71277, 71534, 71550, 72025, 880013, 890401);

INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`,
    `VerifiedBuild`) VALUES
(38845, 0, 0, 2, 0, 0),
(62703, 2.42613, 4, 2, 0, 0),
(64808, 0.579843, 1.5, 2, 0, 0),
(67466, 0.804745, 1.5, 2, 0, 0),
(68225, 2, 8, 2, 0, 0),
(69803, 0, 0, 2, 0, 0),
(69816, 2.25, 20.25, 2, 0, 0),
(69849, 2.24417, 3.7, 2, 0, 0),
(70163, 0.277778, 1.2, 2, 0, 0),
(70164, 0, 0, 2, 0, 0),
(70165, 0.277778, 1.2, 2, 0, 0),
(70659, 2.25, 22.5, 2, 0, 0),
(70775, 0.306, 1.5, 2, 0, 0),
(70946, 1.2, 44, 2, 0, 0),
(70975, 1.86, 9, 2, 0, 0),
(71277, 0, 0, 2, 0, 0),
(71534, 0, 0, 2, 0, 0),
(71550, 0, 0, 2, 0, 0),
(72025, 0, 0, 2, 0, 0),
(880013, 0.45, 1.5, 2, 0, 0),
(890401, 0.579843, 1.5, 2, 0, 0);
