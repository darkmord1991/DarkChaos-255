-- Broken Isles looks: creature_model_info for 13 display ids (made by BrokenIsles/tools/run_looks.py gen with
-- worlddb/Pandaria/tools/p2_looks_gen.py from bfa_world's creature_model_info). Needs the staged DBC rows of
-- looks/dbc_rows in the server's data/dbc first. Revert: 03_creature_model_info_revert.sql.

DELETE FROM `creature_model_info` WHERE `DisplayID` IN (60399, 66181, 67129, 67541, 67881, 68613, 68615, 69849, 70058,
    70702, 70726, 70811, 73924);

INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`,
    `VerifiedBuild`) VALUES
(60399, 1.5, 6.75, 2, 0, 0),
(66181, 2.00156, 3.3, 2, 0, 0),
(67129, 1, 9, 2, 0, 0),
(67541, 5.05413, 7.2, 2, 0, 0),
(67881, 2.5, 10, 2, 0, 0),
(68613, 4.82274, 3.75, 2, 0, 0),
(68615, 5.29921, 3.75, 2, 0, 0),
(69849, 2.24417, 3.7, 2, 0, 0),
(70058, 0, 0, 2, 0, 0),
(70702, 2.20778, 5.625, 2, 0, 0),
(70726, 1.33937, 3, 2, 0, 0),
(70811, 1.33937, 3, 2, 0, 0),
(73924, 0, 0, 2, 0, 0);
