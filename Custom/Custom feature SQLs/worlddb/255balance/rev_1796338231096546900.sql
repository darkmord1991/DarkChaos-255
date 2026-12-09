-- DarkChaos: trim Frost death knights and Assassination rogues above level 80 (owner, 2026-12-03).
-- Both led every band of the combat meter (balance check 12-03: Frost DK +28%, Assassination +25% over the
-- band mean at 131-160). The 81+ ranks of Mutilate (both hands), Envenom, Obliterate and Frost Strike (main and
-- off hand) and Howling Blast lose 30% of their flat damage; Obliterate's weapon damage goes 80% -> 70% and
-- Frost Strike's 55% -> 48%. The trim grows from nothing at level 80 to its full size at the level-99 rank, so
-- the level-81 rank still hits like the level-80 one. Expected at 99+: Frost about -7%, Assassination about -4.5%.
-- Levels 1-80 and their ranks are not touched.
--
-- spell_dbc overrides Spell.dbc column by column: a NULL column keeps the DBC value (DBCDatabaseLoader).
-- The same values are in Custom/CSV DBC/Spell.csv and come from tools/balance/gen_class_ranks.py RANK_TRIMS,
-- so the client's Spell.dbc (tooltips) and a later server Spell.dbc rebuild carry them too.
-- Revert: delete the spell_dbc rows of the id ranges below. Needs a worldserver restart (Spell.dbc is read at
-- startup).

-- Mutilate, ranks for levels 81-129
DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 925041 AND 925049;
INSERT INTO `spell_dbc` (`ID`, `EffectBasePoints_1`, `EffectRealPointsPerLevel_1`, `EffectBasePoints_2`,
    `EffectDieSides_2`, `EffectRealPointsPerLevel_2`) VALUES
(925041, 189, 11.63, NULL, NULL, NULL),
(925042, 259, 9.36, NULL, NULL, NULL),
(925043, 315, 1.92, NULL, NULL, NULL),
(925044, 327, 6.28, NULL, NULL, NULL),
(925045, 364, 6.27, NULL, NULL, NULL),
(925046, 402, 8.03, NULL, NULL, NULL),
(925047, 450, 9.17, NULL, NULL, NULL),
(925048, 505, 10.08, NULL, NULL, NULL),
(925049, 566, 13.51, NULL, NULL, NULL);

-- Mutilate, ranks for levels 81-129
DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 925051 AND 925059;
INSERT INTO `spell_dbc` (`ID`, `EffectBasePoints_1`, `EffectRealPointsPerLevel_1`, `EffectBasePoints_2`,
    `EffectDieSides_2`, `EffectRealPointsPerLevel_2`) VALUES
(925051, 189, 11.63, NULL, NULL, NULL),
(925052, 259, 9.36, NULL, NULL, NULL),
(925053, 315, 1.92, NULL, NULL, NULL),
(925054, 327, 6.28, NULL, NULL, NULL),
(925055, 364, 6.27, NULL, NULL, NULL),
(925056, 402, 8.03, NULL, NULL, NULL),
(925057, 450, 9.17, NULL, NULL, NULL),
(925058, 505, 10.08, NULL, NULL, NULL),
(925059, 566, 13.51, NULL, NULL, NULL);

-- Envenom, ranks for levels 81-129
DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 925111 AND 925119;
INSERT INTO `spell_dbc` (`ID`, `EffectBasePoints_1`, `EffectRealPointsPerLevel_1`, `EffectBasePoints_2`,
    `EffectDieSides_2`, `EffectRealPointsPerLevel_2`) VALUES
(925111, 231, 21.7, NULL, NULL, NULL),
(925112, 362, 18.13, NULL, NULL, NULL),
(925113, 470, 4.68, NULL, NULL, NULL),
(925114, 499, 10.78, NULL, NULL, NULL),
(925115, 563, 10.85, NULL, NULL, NULL),
(925116, 628, 14.12, NULL, NULL, NULL),
(925117, 713, 16.82, NULL, NULL, NULL),
(925118, 814, 19.01, NULL, NULL, NULL),
(925119, 928, 25.89, NULL, NULL, NULL);

-- Mutilate, ranks for levels 135-159
DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 925541 AND 925545;
INSERT INTO `spell_dbc` (`ID`, `EffectBasePoints_1`, `EffectRealPointsPerLevel_1`, `EffectBasePoints_2`,
    `EffectDieSides_2`, `EffectRealPointsPerLevel_2`) VALUES
(925541, 647, 16.11, NULL, NULL, NULL),
(925542, 743, 18.58, NULL, NULL, NULL),
(925543, 855, 21.64, NULL, NULL, NULL),
(925544, 985, 25.11, NULL, NULL, NULL),
(925545, 1135, 0.57, NULL, NULL, NULL);

-- Mutilate, ranks for levels 135-159
DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 925551 AND 925555;
INSERT INTO `spell_dbc` (`ID`, `EffectBasePoints_1`, `EffectRealPointsPerLevel_1`, `EffectBasePoints_2`,
    `EffectDieSides_2`, `EffectRealPointsPerLevel_2`) VALUES
(925551, 647, 16.11, NULL, NULL, NULL),
(925552, 743, 18.58, NULL, NULL, NULL),
(925553, 855, 21.64, NULL, NULL, NULL),
(925554, 985, 25.11, NULL, NULL, NULL),
(925555, 1135, 0.57, NULL, NULL, NULL);

-- Envenom, ranks for levels 135-159
DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 925611 AND 925615;
INSERT INTO `spell_dbc` (`ID`, `EffectBasePoints_1`, `EffectRealPointsPerLevel_1`, `EffectBasePoints_2`,
    `EffectDieSides_2`, `EffectRealPointsPerLevel_2`) VALUES
(925611, 1083, 31.29, NULL, NULL, NULL),
(925612, 1271, 36.94, NULL, NULL, NULL),
(925613, 1493, 43.5, NULL, NULL, NULL),
(925614, 1754, 51.19, NULL, NULL, NULL),
(925615, 2061, 0.67, NULL, NULL, NULL);

-- Howling Blast, ranks for levels 81-129
DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 927061 AND 927069;
INSERT INTO `spell_dbc` (`ID`, `EffectBasePoints_1`, `EffectRealPointsPerLevel_1`, `EffectBasePoints_2`,
    `EffectDieSides_2`, `EffectRealPointsPerLevel_2`) VALUES
(927061, NULL, NULL, 555, 48, 50.1),
(927062, NULL, NULL, 856, 74, 41.73),
(927063, NULL, NULL, 1106, 96, 10.62),
(927064, NULL, NULL, 1170, 102, 25.04),
(927065, NULL, NULL, 1320, 115, 25.19),
(927066, NULL, NULL, 1471, 128, 32.74),
(927067, NULL, NULL, 1668, 145, 38.88),
(927068, NULL, NULL, 1901, 165, 43.85),
(927069, NULL, NULL, 2164, 188, 59.66);

-- Obliterate, ranks for levels 81-129
DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 927071 AND 927079;
INSERT INTO `spell_dbc` (`ID`, `EffectBasePoints_1`, `EffectRealPointsPerLevel_1`, `EffectBasePoints_2`,
    `EffectDieSides_2`, `EffectRealPointsPerLevel_2`) VALUES
(927071, 613, 37.67, 78, NULL, NULL),
(927072, 839, 30.32, 75, NULL, NULL),
(927073, 1021, 6.22, 72, NULL, NULL),
(927074, 1058, 20.33, 69, NULL, NULL),
(927075, 1180, 20.31, 69, NULL, NULL),
(927076, 1302, 26, 69, NULL, NULL),
(927077, 1458, 29.71, 69, NULL, NULL),
(927078, 1636, 32.66, 69, NULL, NULL),
(927079, 1832, 43.77, 69, NULL, NULL);

-- Frost Strike, ranks for levels 81-129
DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 927091 AND 927099;
INSERT INTO `spell_dbc` (`ID`, `EffectBasePoints_1`, `EffectRealPointsPerLevel_1`, `EffectBasePoints_2`,
    `EffectDieSides_2`, `EffectRealPointsPerLevel_2`) VALUES
(927091, 262, 16.09, NULL, NULL, NULL),
(927092, 358, 12.95, 51, NULL, NULL),
(927093, 436, 2.65, 49, NULL, NULL),
(927094, 452, 8.68, 47, NULL, NULL),
(927095, 504, 8.67, 47, NULL, NULL),
(927096, 556, 11.11, 47, NULL, NULL),
(927097, 623, 12.69, 47, NULL, NULL),
(927098, 699, 13.95, 47, NULL, NULL),
(927099, 783, 18.69, 47, NULL, NULL);

-- Obliterate, ranks for levels 81-129
DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 927151 AND 927159;
INSERT INTO `spell_dbc` (`ID`, `EffectBasePoints_1`, `EffectRealPointsPerLevel_1`, `EffectBasePoints_2`,
    `EffectDieSides_2`, `EffectRealPointsPerLevel_2`) VALUES
(927151, 306, 18.8, 78, NULL, NULL),
(927152, 419, 15.14, 75, NULL, NULL),
(927153, 510, 3.1, 72, NULL, NULL),
(927154, 528, 10.15, 69, NULL, NULL),
(927155, 589, 10.14, 69, NULL, NULL),
(927156, 650, 12.98, 69, NULL, NULL),
(927157, 728, 14.83, 69, NULL, NULL),
(927158, 817, 16.3, 69, NULL, NULL),
(927159, 915, 21.85, 69, NULL, NULL);

-- Frost Strike, ranks for levels 81-129
DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 927161 AND 927169;
INSERT INTO `spell_dbc` (`ID`, `EffectBasePoints_1`, `EffectRealPointsPerLevel_1`, `EffectBasePoints_2`,
    `EffectDieSides_2`, `EffectRealPointsPerLevel_2`) VALUES
(927161, 130, 8.01, NULL, NULL, NULL),
(927162, 178, 6.45, 51, NULL, NULL),
(927163, 217, 1.32, 49, NULL, NULL),
(927164, 225, 4.32, 47, NULL, NULL),
(927165, 251, 4.32, 47, NULL, NULL),
(927166, 277, 5.53, 47, NULL, NULL),
(927167, 310, 6.32, 47, NULL, NULL),
(927168, 348, 6.95, 47, NULL, NULL),
(927169, 390, 9.31, 47, NULL, NULL);

-- Howling Blast, ranks for levels 135-159
DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 927561 AND 927565;
INSERT INTO `spell_dbc` (`ID`, `EffectBasePoints_1`, `EffectRealPointsPerLevel_1`, `EffectBasePoints_2`,
    `EffectDieSides_2`, `EffectRealPointsPerLevel_2`) VALUES
(927561, NULL, NULL, 2522, 220, 72.03),
(927562, NULL, NULL, 2954, 257, 84.9),
(927563, NULL, NULL, 3464, 301, 99.88),
(927564, NULL, NULL, 4063, 354, 117.43),
(927565, NULL, NULL, 4767, 415, 1.62);

-- Obliterate, ranks for levels 135-159
DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 927571 AND 927575;
INSERT INTO `spell_dbc` (`ID`, `EffectBasePoints_1`, `EffectRealPointsPerLevel_1`, `EffectBasePoints_2`,
    `EffectDieSides_2`, `EffectRealPointsPerLevel_2`) VALUES
(927571, 2095, 52.19, 69, NULL, NULL),
(927572, 2408, 60.19, 69, NULL, NULL),
(927573, 2769, 70.08, 69, NULL, NULL),
(927574, 3190, 81.32, 69, NULL, NULL),
(927575, 3678, 1.84, 69, NULL, NULL);

-- Frost Strike, ranks for levels 135-159
DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 927591 AND 927595;
INSERT INTO `spell_dbc` (`ID`, `EffectBasePoints_1`, `EffectRealPointsPerLevel_1`, `EffectBasePoints_2`,
    `EffectDieSides_2`, `EffectRealPointsPerLevel_2`) VALUES
(927591, 895, 22.29, 47, NULL, NULL),
(927592, 1028, 25.71, 47, NULL, NULL),
(927593, 1183, 29.93, 47, NULL, NULL),
(927594, 1362, 34.73, 47, NULL, NULL),
(927595, 1571, 0.79, 47, NULL, NULL);

-- Obliterate, ranks for levels 135-159
DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 927651 AND 927655;
INSERT INTO `spell_dbc` (`ID`, `EffectBasePoints_1`, `EffectRealPointsPerLevel_1`, `EffectBasePoints_2`,
    `EffectDieSides_2`, `EffectRealPointsPerLevel_2`) VALUES
(927651, 1046, 26.05, 69, NULL, NULL),
(927652, 1202, 30.04, 69, NULL, NULL),
(927653, 1382, 34.98, 69, NULL, NULL),
(927654, 1592, 40.59, 69, NULL, NULL),
(927655, 1836, 0.92, 69, NULL, NULL);

-- Frost Strike, ranks for levels 135-159
DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 927661 AND 927665;
INSERT INTO `spell_dbc` (`ID`, `EffectBasePoints_1`, `EffectRealPointsPerLevel_1`, `EffectBasePoints_2`,
    `EffectDieSides_2`, `EffectRealPointsPerLevel_2`) VALUES
(927661, 446, 11.1, 47, NULL, NULL),
(927662, 512, 12.8, 47, NULL, NULL),
(927663, 589, 14.9, 47, NULL, NULL),
(927664, 678, 17.3, 47, NULL, NULL),
(927665, 782, 0.39, 47, NULL, NULL);
