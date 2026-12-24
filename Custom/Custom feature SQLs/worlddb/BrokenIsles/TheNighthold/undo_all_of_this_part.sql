-- Undo of step 1 of the Broken Isles port (TheNighthold).
-- Made by BrokenIsles/tools/sim_stage.py from the live rows BEFORE the apply: make it again right before applying.
-- Rows the files add go, rows they change or remove come back.

-- areatrigger: 2 rows out, 0 rows back
DELETE FROM `areatrigger` WHERE `entry` IN (11000, 11001);

-- areatrigger_teleport: 2 rows out, 0 rows back
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (11000, 11001);

-- conditions: 1 rows out, 0 rows back
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 106522 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 29 AND `ConditionTarget` = 0 AND `ConditionValue1` = 104154 AND `ConditionValue2` = 50 AND `ConditionValue3` IN (0);

-- creature: 710 rows out, 0 rows back
DELETE FROM `creature` WHERE `guid` IN (6050001, 6050002, 6050003, 6050004, 6050005, 6050006, 6050007, 6050008, 6050009, 6050010, 6050901, 6050902, 6050903, 6050904, 6050905, 6050906, 6050907, 6050910, 6050911, 6050912, 6050913, 6050914, 6050915, 6050916, 6050917, 6050918, 6050919, 6050920, 6050921, 6050922, 6050923, 6050924, 6050925, 6050926, 6050927, 6050928, 6050929, 6050930, 6050931, 6050932, 6050933, 6050934, 6050935, 6050936, 6050937, 6050938, 6050939, 6050940, 6050941, 6050942, 6050943, 6050944, 6050945, 6050946, 6050947, 6050948, 6050949, 6050950, 6050951, 6050952, 6050953, 6050954, 6050955, 6050956, 6050957, 6050958, 6050959, 6050960, 6050961, 6050962, 6050963, 6050964, 6050965, 6050966, 6050967, 6050968, 6050969, 6050970, 6050971, 6050972, 6050973, 6050974, 6050975, 6050976, 6050977, 6050978, 6050980, 6050981, 6050982, 6050988, 6050989, 6050990, 6050991, 6050992, 6050993, 6050995, 6051028, 6051029, 6051030, 6051031, 6051032, 6051033, 6051034, 6051038, 6051039, 6051040, 6051041, 6051047, 6051048, 6051049, 6051050, 6051051, 6051053, 6051054, 6051055, 6051058, 6051059, 6051060, 6051063, 6051064, 6051066, 6051068, 6051069, 6051070, 6051072, 6051073, 6051075, 6051076, 6051077, 6051078, 6051079, 6051080, 6051081, 6051082, 6051083, 6051084, 6051085, 6051086, 6051087, 6051088, 6051089, 6051090, 6051091, 6051092, 6051093, 6051094, 6051095, 6051096, 6051097, 6051098, 6051099, 6051100, 6051101, 6051102, 6051103, 6051104, 6051105, 6051106, 6051107, 6051108, 6051109, 6051110, 6051111, 6051112, 6051113, 6051114, 6051115, 6051116, 6051117, 6051118, 6051119, 6051120, 6051121, 6051122, 6051123, 6051124, 6051125, 6051126, 6051127, 6051128, 6051129, 6051130, 6051132, 6051133, 6051134, 6051135, 6051136, 6051137, 6051138, 6051139, 6051140, 6051141, 6051142, 6051143, 6051144, 6051145, 6051146, 6051147, 6051148, 6051149)
    AND `id` IN (106643, 110791, 111151, 111164, 111166, 111170, 112603, 112655, 112660, 112665, 112671, 112675, 112676, 112709, 112804, 112973, 113012, 113013, 113043, 113052, 113128, 113307, 113321, 113383, 115683, 116662, 116667, 116670, 116820);
DELETE FROM `creature` WHERE `guid` IN (6051150, 6051151, 6051152, 6051153, 6051154, 6051155, 6051156, 6051157, 6051158, 6051159, 6051160, 6051161, 6051162, 6051163, 6051164, 6051165, 6051166, 6051167, 6051168, 6051169, 6051170, 6051171, 6051172, 6051173, 6051174, 6051175, 6051176, 6051177, 6051178, 6051179, 6051180, 6051181, 6051182, 6051183, 6051184, 6051185, 6051187, 6051188, 6051189, 6051190, 6051191, 6051192, 6051193, 6051194, 6051195, 6051196, 6051197, 6051198, 6051199, 6051200, 6051201, 6051202, 6051203, 6051204, 6051205, 6051206, 6051207, 6051208, 6051209, 6051210, 6051211, 6051212, 6051213, 6051214, 6051215, 6051216, 6051217, 6051218, 6051219, 6051220, 6051221, 6051222, 6051223, 6051224, 6051225, 6051226, 6051227, 6051228, 6051229, 6051230, 6051231, 6051232, 6051233, 6051234, 6051235, 6051236, 6051237, 6051238, 6051239, 6051240, 6051241, 6051242, 6051243, 6051244, 6051245, 6051257, 6051258, 6051259, 6051260, 6051261, 6051262, 6051263, 6051264, 6051265, 6051266, 6051267, 6051268, 6051270, 6051271, 6051272, 6051273, 6051274, 6051275, 6051276, 6051277, 6051278, 6051279, 6051280, 6051281, 6051282, 6051283, 6051284, 6051285, 6051286, 6051287, 6051288, 6051289, 6051290, 6051291, 6051292, 6051293, 6051294, 6051295, 6051296, 6051297, 6051298, 6051299, 6051300, 6051301, 6051302, 6051303, 6051304, 6051305, 6051306, 6051307, 6051308, 6051310, 6051311, 6051312, 6051314, 6051315, 6051316, 6051317, 6051318, 6051320, 6051321, 6051322, 6051323, 6051324, 6051325, 6051326, 6051329, 6051331, 6051337, 6051342, 6051357, 6051358, 6051360, 6051361, 6051362, 6051366, 6051367, 6051368, 6051369, 6051371, 6051374, 6051375, 6051376, 6051377, 6051378, 6051379, 6051381, 6051384, 6051385, 6051386, 6051388, 6051389, 6051390, 6051391, 6051392, 6051393, 6051396, 6051397, 6051398, 6051399, 6051400, 6051401, 6051402, 6051403, 6051404)
    AND `id` IN (103758, 104154, 104881, 107997, 111587, 112603, 112638, 112655, 112660, 112665, 112671, 112675, 112676, 112709, 112718, 112803, 112804, 113307, 113321, 113383, 113406, 114838, 114841, 114883, 115772, 115840, 116256, 116372, 117085);
DELETE FROM `creature` WHERE `guid` IN (6051412, 6051413, 6051414, 6051416, 6051417, 6051418, 6051419, 6051420, 6051423, 6051424, 6051425, 6051426, 6051427, 6051428, 6051429, 6051430, 6051431, 6051432, 6051433, 6051434, 6051435, 6051436, 6051437, 6051438, 6051439, 6051440, 6051441, 6051442, 6051443, 6051444, 6051445, 6051446, 6051447, 6051448, 6051449, 6051451, 6051452, 6051453, 6051454, 6051455, 6051456, 6051457, 6051458, 6051459, 6051460, 6051462, 6051463, 6051464, 6051465, 6051466, 6051467, 6051468, 6051469, 6051470, 6051471, 6051472, 6051585, 6051587, 6051588, 6051589, 6051590, 6051591, 6051592, 6051593, 6051594, 6051595, 6051608, 6051647, 6051648, 6051649, 6051650, 6051651, 6051652, 6051653, 6051654, 6051655, 6051656, 6051657, 6051658, 6051659, 6051660, 6051661, 6051662, 6051663, 6051664, 6051665, 6051666, 6051667, 6051668, 6051669, 6051670, 6051671, 6051672, 6051676, 6051677, 6051678, 6051679, 6051680, 6051681, 6051682, 6051683, 6051684, 6051685, 6051686, 6051687, 6051688, 6051689, 6051690, 6051691, 6051692, 6051693, 6051694, 6051695, 6051696, 6051697, 6051698, 6051699, 6051700, 6051701, 6051702, 6051703, 6051704, 6051705, 6051714, 6051723, 6051793, 6051794, 6051795, 6051798, 6051799, 6051801, 6051802, 6051803, 6051804, 6051806, 6051808, 6051810, 6051811, 6051812, 6051813, 6051814, 6051816, 6051819, 6051820, 6051821, 6051822, 6051823, 6051825, 6051826, 6051827, 6051828, 6051829, 6051830, 6051831, 6051832, 6051833, 6051834, 6051835, 6051836, 6051837, 6051838, 6051839, 6051840, 6051841, 6051842, 6051843, 6051844, 6051845, 6051846, 6051847, 6051848, 6051849, 6051850, 6051851, 6051852, 6051853, 6051854, 6051855, 6051857, 6051858, 6051859, 6051860, 6051861, 6051862, 6051863, 6051864, 6051865, 6051866, 6051867, 6051868, 6051869, 6051870, 6051871, 6051872, 6051873, 6051874, 6051875, 6051876, 6051877, 6053740)
    AND `id` IN (101002, 104288, 104528, 106522, 107997, 110677, 111164, 111166, 111170, 111225, 111226, 111227, 111295, 111303, 111581, 112595, 112596, 112603, 112665, 112671, 112675, 112676, 112678, 112804, 112955, 112956, 113012, 113013, 113043, 113052, 113307, 114838, 114841, 114883, 115772, 115840, 116146, 116256, 116372);
DELETE FROM `creature` WHERE `guid` IN (6053785, 6053801, 6053804, 6053810, 6053811, 6053818, 6053820, 6053833, 6053839, 6053845, 6053925, 6053927, 6053929, 6053930, 6053933, 6053935, 6053936, 6053940, 6053943, 6053946, 6053950, 6053952, 6053970, 6053978, 6053979, 6053980, 6053986, 6053987, 6053989, 6053998, 6053999, 6054103, 6054106, 6054114, 6054156, 6054159, 6054168, 6054170, 6054172, 6054173, 6054182, 6054184, 6054202, 6054214, 6054218, 6054221, 6054222, 6054230, 6054231, 6054250, 6054253, 6054255, 6054256, 6054257, 6054258, 6054259, 6054260, 6054261, 6054262, 6054263, 6054264, 6054265, 6054266, 6054267, 6054268, 6054269, 6054270, 6054271, 6054272, 6054273, 6054274, 6054275, 6054276, 6056303, 6056305, 6056309, 6056310, 6056312, 6056313, 6056316, 6056319, 6056320, 6056321, 6056350, 6056352, 6056355, 6056367, 6056372, 6056373, 6056381, 6056382, 6056384, 6056386, 6056395, 6056397, 6056399, 6056400, 6056401, 6056402, 6056403, 6056404, 6056572, 6056573, 6056577, 6056581, 6056583, 6056585, 6056589, 6056593, 6056596)
    AND `id` IN (102263, 103685, 104415, 108359, 108360, 108361, 110791, 110792, 111071, 111073, 111075, 111081, 111210, 112251, 112255, 113367, 113512, 113605, 113608, 115499, 115847, 115850, 115914, 116819);

-- creature_addon: 528 rows out, 0 rows back
DELETE FROM `creature_addon` WHERE `guid` IN (6050901, 6050902, 6050903, 6050904, 6050905, 6050906, 6050907, 6050910, 6050911, 6050912, 6050913, 6050914, 6050915, 6050916, 6050918, 6050920, 6050921, 6050922, 6050924, 6050925, 6050926, 6050927, 6050928, 6050929, 6050931, 6050932, 6050933, 6050934, 6050935, 6050936, 6050937, 6050938, 6050939, 6050940, 6050942, 6050943, 6050944, 6050945, 6050946, 6050950, 6050953, 6050955, 6050956, 6050957, 6050958, 6050959, 6050961, 6050962, 6050963, 6050964, 6050965, 6050968, 6050969, 6050972, 6050973, 6050974, 6050975, 6050976, 6050977, 6050978, 6050980, 6050981, 6050982, 6050988, 6050989, 6050990, 6050991, 6050992, 6050993, 6050995, 6051028, 6051029, 6051031, 6051038, 6051039, 6051040, 6051041, 6051047, 6051048, 6051049, 6051050, 6051054, 6051059, 6051060, 6051063, 6051066, 6051068, 6051069, 6051072, 6051073, 6051075, 6051076, 6051078, 6051079, 6051080, 6051081, 6051082, 6051083, 6051085, 6051086, 6051087, 6051088, 6051089, 6051090, 6051091, 6051092, 6051093, 6051094, 6051095, 6051096, 6051097, 6051098, 6051099, 6051100, 6051103, 6051104, 6051105, 6051106, 6051107, 6051108, 6051109, 6051110, 6051111, 6051112, 6051113, 6051115, 6051116, 6051117, 6051118, 6051119, 6051120, 6051121, 6051122, 6051123, 6051124, 6051126, 6051127, 6051128, 6051129, 6051130, 6051132, 6051133, 6051134, 6051135, 6051136, 6051137, 6051138, 6051139, 6051140, 6051141, 6051143, 6051144, 6051146, 6051147, 6051148, 6051149, 6051150, 6051151, 6051152, 6051153, 6051154, 6051155, 6051156, 6051157, 6051158, 6051159, 6051160, 6051161, 6051162, 6051163, 6051164, 6051165, 6051166, 6051167, 6051168, 6051169, 6051170, 6051171, 6051172, 6051173, 6051174, 6051175, 6051176, 6051177, 6051178, 6051179, 6051180, 6051181, 6051182, 6051183, 6051184, 6051185, 6051187, 6051188, 6051189, 6051190, 6051191, 6051192, 6051193, 6051194);
DELETE FROM `creature_addon` WHERE `guid` IN (6051196, 6051197, 6051199, 6051200, 6051201, 6051202, 6051203, 6051204, 6051205, 6051207, 6051208, 6051209, 6051211, 6051212, 6051213, 6051214, 6051215, 6051216, 6051217, 6051218, 6051219, 6051220, 6051221, 6051222, 6051223, 6051224, 6051225, 6051226, 6051227, 6051229, 6051231, 6051234, 6051235, 6051236, 6051237, 6051238, 6051239, 6051240, 6051241, 6051242, 6051243, 6051244, 6051245, 6051257, 6051258, 6051259, 6051260, 6051261, 6051262, 6051263, 6051264, 6051265, 6051267, 6051268, 6051272, 6051273, 6051274, 6051275, 6051276, 6051277, 6051278, 6051279, 6051281, 6051282, 6051283, 6051284, 6051285, 6051286, 6051287, 6051288, 6051289, 6051290, 6051291, 6051292, 6051293, 6051294, 6051296, 6051297, 6051299, 6051300, 6051301, 6051302, 6051303, 6051304, 6051305, 6051306, 6051307, 6051308, 6051310, 6051311, 6051312, 6051314, 6051315, 6051316, 6051318, 6051320, 6051321, 6051322, 6051323, 6051324, 6051325, 6051326, 6051329, 6051331, 6051337, 6051342, 6051357, 6051358, 6051360, 6051361, 6051362, 6051366, 6051367, 6051368, 6051369, 6051371, 6051374, 6051375, 6051376, 6051377, 6051378, 6051379, 6051381, 6051384, 6051386, 6051388, 6051389, 6051390, 6051391, 6051392, 6051393, 6051396, 6051397, 6051398, 6051399, 6051400, 6051401, 6051402, 6051403, 6051404, 6051412, 6051413, 6051414, 6051416, 6051417, 6051418, 6051419, 6051420, 6051423, 6051424, 6051425, 6051426, 6051427, 6051428, 6051429, 6051430, 6051431, 6051432, 6051433, 6051434, 6051435, 6051436, 6051437, 6051438, 6051439, 6051440, 6051441, 6051442, 6051443, 6051444, 6051445, 6051446, 6051447, 6051448, 6051449, 6051451, 6051452, 6051453, 6051454, 6051455, 6051456, 6051457, 6051458, 6051459, 6051460, 6051462, 6051463, 6051464, 6051465, 6051466, 6051467, 6051468, 6051469, 6051470, 6051471, 6051472, 6051585, 6051587, 6051588, 6051589);
DELETE FROM `creature_addon` WHERE `guid` IN (6051590, 6051591, 6051592, 6051593, 6051594, 6051595, 6051608, 6051649, 6051650, 6051653, 6051655, 6051656, 6051657, 6051658, 6051659, 6051660, 6051663, 6051664, 6051665, 6051666, 6051667, 6051668, 6051669, 6051670, 6051671, 6051672, 6051676, 6051679, 6051680, 6051681, 6051682, 6051683, 6051684, 6051685, 6051686, 6051687, 6051688, 6051689, 6051690, 6051691, 6051692, 6051693, 6051694, 6051695, 6051696, 6051697, 6051698, 6051700, 6051702, 6051703, 6051704, 6051705, 6051714, 6051723, 6051793, 6051794, 6051795, 6051798, 6051799, 6051801, 6051802, 6051803, 6051804, 6051806, 6051808, 6051810, 6051811, 6051812, 6051813, 6051814, 6051816, 6051819, 6051820, 6051821, 6051822, 6051823, 6051825, 6051826, 6051827, 6051828, 6051829, 6051830, 6051831, 6051832, 6051833, 6051834, 6051835, 6051836, 6051837, 6051838, 6051839, 6051840, 6051841, 6051842, 6051843, 6051844, 6051845, 6051846, 6051847, 6051848, 6051849, 6051850, 6051851, 6051852, 6051853, 6051854, 6051855, 6051857, 6051858, 6051859, 6051860, 6051861, 6051862, 6051863, 6051864, 6051865, 6051866, 6051867, 6051868, 6051869, 6051870, 6051871, 6051872, 6051873, 6051874, 6051875, 6051876, 6051877);

-- creature_equip_template: 121 rows out, 0 rows back
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 104881 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 106522 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 107980 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 108591 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 110791 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 110792 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 111164 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 111166 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 111170 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 111225 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 111226 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 111227 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 111303 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 112595 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 112596 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 112603 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 112638 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 112671 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 112675 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 112676 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 112678 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 112709 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 112803 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 112973 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 113012 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 113013 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 113052 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 113605 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 113608 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 115914 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 116146 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1504881 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1506522 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1508591 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1510791 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1510792 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1511164 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1511166 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1511170 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1511225 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1511226 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1511227 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1511303 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1512595 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1512596 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1512603 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1512638 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1512671 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1512675 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1512676 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1512678 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1512709 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1512803 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1512973 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1513012 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1513013 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1513052 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1513605 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1513608 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1515914 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1516146 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1604881 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1606522 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1608591 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1610791 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1610792 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1611164 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1611166 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1611170 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1611225 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1611226 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1611227 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1611303 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1612595 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1612596 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1612603 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1612638 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1612671 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1612675 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1612676 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1612678 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1612709 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1612803 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1612973 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1613012 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1613013 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1613052 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1613605 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1613608 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1615914 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1616146 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1704881 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1706522 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1708591 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1710791 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1710792 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1711164 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1711166 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1711170 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1711225 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1711226 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1711227 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1711303 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1712595 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1712596 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1712603 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1712638 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1712671 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1712675 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1712676 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1712678 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1712709 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1712803 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1712973 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1713012 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1713013 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1713052 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1713605 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1713608 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1715914 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1716146 AND `ID` IN (1);

-- creature_loot_template: 331 rows out, 0 rows back
DELETE FROM `creature_loot_template` WHERE `Entry` = 102263 AND `Item` = 470200 AND `Reference` = 470200 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 103685 AND `Item` = 470204 AND `Reference` = 470204 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 103758 AND `Item` = 470207 AND `Reference` = 470207 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104154 AND `Item` = 470209 AND `Reference` = 470209 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104288 AND `Item` = 470202 AND `Reference` = 470202 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104415 AND `Item` = 470201 AND `Reference` = 470201 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104528 AND `Item` = 470206 AND `Reference` = 470206 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104881 AND `Item` = 470203 AND `Reference` = 470203 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106643 AND `Item` = 470208 AND `Reference` = 470208 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 107699 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 107699 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 107699 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108359 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108359 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108359 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108359 AND `Item` = 138004 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108359 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108359 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108359 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108360 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108360 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108360 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108360 AND `Item` = 138010 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108360 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108360 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108360 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108361 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108361 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108361 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108361 AND `Item` = 138007 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108361 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108361 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108361 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 109040 AND `Item` = 137759 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 109040 AND `Item` = 139647 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 109040 AND `Item` = 143751 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 109040 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 109040 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 109040 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111071 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111071 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111071 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111071 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111075 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111075 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111075 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111075 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111081 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111081 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111081 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111081 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111081 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111151 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111151 AND `Item` = 121389 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111151 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111151 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111151 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111164 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111164 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111164 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111166 AND `Item` = 140227 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111166 AND `Item` = 141293 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111166 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111166 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111166 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111170 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111170 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111170 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111210 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111210 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111210 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111210 AND `Item` = 137677 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111210 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111210 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111210 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111225 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111225 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111225 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111225 AND `Item` = 138817 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111225 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111225 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111225 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111226 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111226 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111226 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111226 AND `Item` = 137677 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111226 AND `Item` = 138817 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111226 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111226 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111226 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111227 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111227 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111227 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111227 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111227 AND `Item` = 137677 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111227 AND `Item` = 138817 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111227 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111227 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111227 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111295 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111295 AND `Item` = 127037 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111295 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111295 AND `Item` = 132230 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111295 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111295 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111295 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111303 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111303 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111303 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111303 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111303 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111587 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111587 AND `Item` = 132213 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111587 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111587 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111587 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111587 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112251 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112251 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112251 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112251 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112255 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112255 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112255 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112255 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112255 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112255 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112595 AND `Item` = 141293 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112595 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112595 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112595 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112596 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112596 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112596 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112596 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112596 AND `Item` = 137841 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112596 AND `Item` = 141918 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112596 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112596 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112596 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112603 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112603 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112603 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112603 AND `Item` = 139559 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112603 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112603 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112603 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112638 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112638 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112638 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112638 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112638 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112638 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112655 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112655 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112655 AND `Item` = 132230 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112655 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112655 AND `Item` = 138004 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112655 AND `Item` = 138010 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112655 AND `Item` = 139559 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112655 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112655 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112655 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112665 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112665 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112665 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112665 AND `Item` = 132213 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112665 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112665 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112665 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112665 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112671 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112671 AND `Item` = 128610 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112671 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112671 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112671 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112671 AND `Item` = 137841 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112671 AND `Item` = 139559 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112671 AND `Item` = 141918 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112671 AND `Item` = 141919 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112671 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112671 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112671 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112675 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112675 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112675 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112675 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112676 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112676 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112676 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112676 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112676 AND `Item` = 137841 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112676 AND `Item` = 139559 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112676 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112676 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112676 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112678 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112678 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112678 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112678 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112678 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112678 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112709 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112709 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112709 AND `Item` = 138001 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112709 AND `Item` = 139559 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112709 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112709 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112709 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112718 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112718 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112718 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112718 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112803 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112803 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112803 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112803 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112803 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112803 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112803 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112804 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112804 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112804 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112804 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112804 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112955 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112955 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112955 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112955 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112955 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112956 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112956 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112956 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112956 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112973 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112973 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112973 AND `Item` = 128610 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112973 AND `Item` = 137841 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112973 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112973 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112973 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113012 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113012 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113012 AND `Item` = 139559 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113012 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113012 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113012 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113013 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113013 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113013 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113013 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113013 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113043 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113043 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113043 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113043 AND `Item` = 137677 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113043 AND `Item` = 138817 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113043 AND `Item` = 138991 AND `Reference` = 0 AND `GroupId` IN (7);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113043 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113043 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113043 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113052 AND `Item` = 127925 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113052 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113052 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113052 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113052 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113052 AND `Item` = 138817 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113052 AND `Item` = 138991 AND `Reference` = 0 AND `GroupId` IN (7);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113052 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113052 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113052 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113128 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113128 AND `Item` = 132213 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113128 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113128 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113128 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113128 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113307 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113307 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113307 AND `Item` = 132213 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113307 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113307 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113307 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113307 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113321 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113321 AND `Item` = 132213 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113321 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113321 AND `Item` = 138007 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113321 AND `Item` = 141918 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113321 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113321 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113321 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113512 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113512 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113512 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113512 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115847 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115847 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115847 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115850 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115850 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115914 AND `Item` = 470249 AND `Reference` = 470249 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115914 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115914 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1502263 AND `Item` = 470200 AND `Reference` = 470200 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1503685 AND `Item` = 470204 AND `Reference` = 470204 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1503758 AND `Item` = 470207 AND `Reference` = 470207 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1504154 AND `Item` = 470209 AND `Reference` = 470209 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1504288 AND `Item` = 470202 AND `Reference` = 470202 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1504415 AND `Item` = 470201 AND `Reference` = 470201 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1504528 AND `Item` = 470206 AND `Reference` = 470206 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1504881 AND `Item` = 470203 AND `Reference` = 470203 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1506643 AND `Item` = 470208 AND `Reference` = 470208 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1602263 AND `Item` = 470250 AND `Reference` = 470250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1603685 AND `Item` = 470254 AND `Reference` = 470254 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1603758 AND `Item` = 470257 AND `Reference` = 470257 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1604154 AND `Item` = 470259 AND `Reference` = 470259 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1604288 AND `Item` = 470252 AND `Reference` = 470252 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1604415 AND `Item` = 470251 AND `Reference` = 470251 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1604528 AND `Item` = 470256 AND `Reference` = 470256 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1604881 AND `Item` = 470253 AND `Reference` = 470253 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1606643 AND `Item` = 470258 AND `Reference` = 470258 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1702263 AND `Item` = 470250 AND `Reference` = 470250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1703685 AND `Item` = 470254 AND `Reference` = 470254 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1703758 AND `Item` = 470257 AND `Reference` = 470257 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1704154 AND `Item` = 470259 AND `Reference` = 470259 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1704288 AND `Item` = 470252 AND `Reference` = 470252 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1704415 AND `Item` = 470251 AND `Reference` = 470251 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1704528 AND `Item` = 470256 AND `Reference` = 470256 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1704881 AND `Item` = 470253 AND `Reference` = 470253 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1706643 AND `Item` = 470258 AND `Reference` = 470258 AND `GroupId` IN (0);

-- creature_model_info: 131 rows out, 0 rows back
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (39623, 54893, 55131, 55143, 55233, 55561, 58623, 58899, 61971, 62180, 62387, 64062, 64171, 64304, 64487, 64629, 65834, 66246, 66255, 66266, 66275, 66277, 66547, 66555, 66586, 66589, 67031, 67087, 67340, 67345, 67384, 68089, 68101, 68320, 68323, 68372, 68378, 68480, 68500, 68501, 68565, 68566, 68567, 68616, 68625, 68626, 68627, 68819, 68890, 68891, 68903, 68963, 68970, 69080, 69082, 69232, 69315, 69435, 69625, 69634, 69635, 69877, 69878, 69885, 70038, 70079, 70080, 70082, 70124, 70158, 70160, 70161, 70177, 70210, 70243, 70244, 70249, 70279, 70367, 70548, 70667, 70822, 70823, 70824, 70825, 70878, 70879, 71134, 71176, 71214, 71423, 71685, 71734, 71737, 71739, 71740, 71753, 71769, 71770, 71771, 71794, 71895, 72124, 72131, 72145, 72161, 72162, 72163, 72164, 72201, 72211, 72342, 72712, 72773, 72822, 72850, 73210, 73271, 73514, 73853, 73854, 73864, 73967, 74015, 74381, 74382, 75432, 75437, 889501, 889502, 889503);

-- creature_questender: 1 rows out, 0 rows back
DELETE FROM `creature_questender` WHERE `id` = 106522 AND `quest` IN (45417);

-- creature_questitem: 5 rows out, 0 rows back
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 104154 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 104288 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 106643 AND `Idx` IN (0);

-- creature_queststarter: 1 rows out, 0 rows back
DELETE FROM `creature_queststarter` WHERE `id` = 110791 AND `quest` IN (45417);

-- creature_template: 489 rows out, 0 rows back
DELETE FROM `creature_template` WHERE `entry` IN (101002, 102263, 103209, 103217, 103224, 103685, 103725, 103758, 104154, 104157, 104262, 104288, 104325, 104326, 104327, 104415, 104528, 104534, 104536, 104537, 104569, 104596, 104676, 104688, 104880, 104881, 105295, 105299, 105301, 105315, 105364, 105622, 105630, 106522, 106545, 106643, 106680, 106986, 107232, 107233, 107237, 107285, 107287, 107510, 107584, 107592, 107694, 107699, 107754, 107980, 108359, 108360, 108361, 108467, 108591, 108593, 108625, 108739, 108934, 109038, 109040, 109041, 109042, 109075, 109804, 110125, 110677, 110688, 110791, 110792, 111071, 111073, 111075, 111081, 111151, 111164, 111166, 111170, 111210, 111225, 111226, 111227, 111295, 111303, 111581, 111587, 112251, 112255, 112595, 112596, 112603, 112638, 112655, 112660, 112665, 112671, 112675, 112676, 112678, 112709, 112718, 112803, 112804, 112955, 112956, 112973, 113012, 113013, 113043, 113052, 113128, 113307, 113321, 113367, 113383, 113406, 113512, 113554, 113605, 113608, 114437, 114438, 114671, 115683, 115847, 115850, 115914, 116146, 116662, 116667, 116670, 116819, 116820, 116908, 117085, 1501002, 1502263, 1503217, 1503224, 1503685, 1503758, 1504154, 1504157, 1504262, 1504288, 1504325, 1504326, 1504327, 1504415, 1504528, 1504534, 1504536, 1504537, 1504569, 1504676, 1504688, 1504880, 1504881, 1505295, 1505299, 1505301, 1505630, 1506522, 1506545, 1506643, 1506986, 1507232, 1507233, 1507237, 1507285, 1507287, 1507510, 1507584, 1507592, 1507694, 1507699, 1508359, 1508360, 1508361, 1508467, 1508591, 1508593, 1508739, 1508934, 1509038, 1509040, 1509041, 1509042, 1509075, 1509804, 1510125, 1510677, 1510688, 1510791, 1510792, 1511071, 1511073, 1511075, 1511081, 1511151);
DELETE FROM `creature_template` WHERE `entry` IN (1511164, 1511166, 1511170, 1511210, 1511225, 1511226, 1511227, 1511295, 1511303, 1511587, 1512251, 1512255, 1512595, 1512596, 1512603, 1512638, 1512655, 1512660, 1512665, 1512671, 1512675, 1512676, 1512678, 1512709, 1512718, 1512803, 1512804, 1512955, 1512956, 1512973, 1513012, 1513013, 1513043, 1513052, 1513128, 1513307, 1513321, 1513367, 1513406, 1513512, 1513554, 1513605, 1513608, 1514437, 1514438, 1514671, 1515683, 1515847, 1515850, 1515914, 1516146, 1516908, 1517085, 1601002, 1602263, 1603217, 1603224, 1603685, 1603758, 1604154, 1604157, 1604262, 1604288, 1604325, 1604326, 1604327, 1604415, 1604528, 1604534, 1604536, 1604537, 1604569, 1604676, 1604688, 1604880, 1604881, 1605295, 1605299, 1605301, 1605630, 1606522, 1606545, 1606643, 1606986, 1607232, 1607233, 1607237, 1607285, 1607287, 1607510, 1607584, 1607592, 1607694, 1607699, 1608359, 1608360, 1608361, 1608467, 1608591, 1608593, 1608739, 1608934, 1609038, 1609040, 1609041, 1609042, 1609075, 1609804, 1610125, 1610677, 1610688, 1610791, 1610792, 1611071, 1611073, 1611075, 1611081, 1611151, 1611164, 1611166, 1611170, 1611210, 1611225, 1611226, 1611227, 1611295, 1611303, 1611587, 1612251, 1612255, 1612595, 1612596, 1612603, 1612638, 1612655, 1612660, 1612665, 1612671, 1612675, 1612676, 1612678, 1612709, 1612718, 1612803, 1612804, 1612955, 1612956, 1612973, 1613012, 1613013, 1613043, 1613052, 1613128, 1613307, 1613321, 1613367, 1613406, 1613512, 1613554, 1613605, 1613608, 1614437, 1614438, 1614671, 1615683, 1615847, 1615850, 1615914, 1616146, 1616908, 1617085, 1701002, 1702263, 1703217, 1703224, 1703685, 1703758, 1704154, 1704157, 1704262, 1704288, 1704325, 1704326, 1704327, 1704415, 1704528, 1704534, 1704536, 1704537, 1704569, 1704676, 1704688, 1704880, 1704881, 1705295, 1705299, 1705301, 1705630, 1706522, 1706545);
DELETE FROM `creature_template` WHERE `entry` IN (1706643, 1706986, 1707232, 1707233, 1707237, 1707285, 1707287, 1707510, 1707584, 1707592, 1707694, 1707699, 1708359, 1708360, 1708361, 1708467, 1708591, 1708593, 1708739, 1708934, 1709038, 1709040, 1709041, 1709042, 1709075, 1709804, 1710125, 1710677, 1710688, 1710791, 1710792, 1711071, 1711073, 1711075, 1711081, 1711151, 1711164, 1711166, 1711170, 1711210, 1711225, 1711226, 1711227, 1711295, 1711303, 1711587, 1712251, 1712255, 1712595, 1712596, 1712603, 1712638, 1712655, 1712660, 1712665, 1712671, 1712675, 1712676, 1712678, 1712709, 1712718, 1712803, 1712804, 1712955, 1712956, 1712973, 1713012, 1713013, 1713043, 1713052, 1713128, 1713307, 1713321, 1713367, 1713406, 1713512, 1713554, 1713605, 1713608, 1714437, 1714438, 1714671, 1715683, 1715847, 1715850, 1715914, 1716146, 1716908, 1717085);

-- creature_template_addon: 260 rows out, 0 rows back
DELETE FROM `creature_template_addon` WHERE `entry` IN (101002, 103685, 103725, 103758, 104154, 104326, 104528, 104881, 105315, 105364, 105630, 106522, 106545, 106643, 106680, 107754, 107980, 108591, 108739, 108934, 109075, 109804, 110677, 110791, 110792, 111151, 111164, 111166, 111170, 111225, 111226, 111227, 111295, 111303, 111581, 111587, 112595, 112596, 112603, 112638, 112655, 112660, 112665, 112671, 112675, 112676, 112678, 112709, 112718, 112803, 112804, 112955, 112956, 112973, 113012, 113013, 113043, 113052, 113128, 113307, 113321, 113383, 113406, 113605, 113608, 114437, 114438, 115683, 116146, 116662, 116667, 116670, 116820, 117085, 1501002, 1503685, 1503758, 1504154, 1504326, 1504528, 1504881, 1505630, 1506522, 1506545, 1506643, 1508591, 1508739, 1508934, 1509075, 1509804, 1510677, 1510791, 1510792, 1511151, 1511164, 1511166, 1511170, 1511225, 1511226, 1511227, 1511295, 1511303, 1511587, 1512595, 1512596, 1512603, 1512638, 1512655, 1512660, 1512665, 1512671, 1512675, 1512676, 1512678, 1512709, 1512718, 1512803, 1512804, 1512955, 1512956, 1512973, 1513012, 1513013, 1513043, 1513052, 1513128, 1513307, 1513321, 1513406, 1513605, 1513608, 1514437, 1514438, 1515683, 1516146, 1517085, 1601002, 1603685, 1603758, 1604154, 1604326, 1604528, 1604881, 1605630, 1606522, 1606545, 1606643, 1608591, 1608739, 1608934, 1609075, 1609804, 1610677, 1610791, 1610792, 1611151, 1611164, 1611166, 1611170, 1611225, 1611226, 1611227, 1611295, 1611303, 1611587, 1612595, 1612596, 1612603, 1612638, 1612655, 1612660, 1612665, 1612671, 1612675, 1612676, 1612678, 1612709, 1612718, 1612803, 1612804, 1612955, 1612956, 1612973, 1613012, 1613013, 1613043, 1613052, 1613128, 1613307, 1613321, 1613406, 1613605, 1613608, 1614437, 1614438, 1615683, 1616146, 1617085, 1701002, 1703685);
DELETE FROM `creature_template_addon` WHERE `entry` IN (1703758, 1704154, 1704326, 1704528, 1704881, 1705630, 1706522, 1706545, 1706643, 1708591, 1708739, 1708934, 1709075, 1709804, 1710677, 1710791, 1710792, 1711151, 1711164, 1711166, 1711170, 1711225, 1711226, 1711227, 1711295, 1711303, 1711587, 1712595, 1712596, 1712603, 1712638, 1712655, 1712660, 1712665, 1712671, 1712675, 1712676, 1712678, 1712709, 1712718, 1712803, 1712804, 1712955, 1712956, 1712973, 1713012, 1713013, 1713043, 1713052, 1713128, 1713307, 1713321, 1713406, 1713605, 1713608, 1714437, 1714438, 1715683, 1716146, 1717085);

-- creature_template_model: 632 rows out, 0 rows back
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101002 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102263 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103209 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103217 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103224 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103685 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103725 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103758 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104154 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104157 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104262 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104288 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104325 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104326 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104327 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104415 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104528 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104534 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104536 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104537 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104569 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104596 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104676 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104688 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104880 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104881 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105295 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105299 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105301 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105315 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105364 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105622 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105630 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106522 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106545 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106643 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106680 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106986 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107232 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107233 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107237 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107285 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107287 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107510 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107584 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107592 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107694 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107699 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107754 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107980 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 108359 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 108360 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 108361 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 108467 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 108591 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 108593 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 108625 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 108739 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 108934 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 109038 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 109040 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 109041 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 109042 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 109075 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 109804 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 110125 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 110677 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 110688 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 110791 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 110792 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111071 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111073 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111075 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111081 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111151 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111164 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111166 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111170 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111210 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111225 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111226 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111227 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111295 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111303 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111581 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111587 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112251 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112255 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112595 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112596 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112603 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112638 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112655 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112660 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112665 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112671 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112675 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112676 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112678 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112709 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112718 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112803 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112804 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112955 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112956 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112973 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113012 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113013 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113043 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113052 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113128 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113307 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113321 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113367 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113383 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113406 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113512 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113554 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113605 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113608 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114437 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114438 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114671 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115683 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115847 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115850 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115914 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116146 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116662 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116667 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116670 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116819 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116820 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116908 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 117085 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1501002 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1502263 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1503217 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1503224 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1503685 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1503758 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1504154 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1504157 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1504262 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1504288 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1504325 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1504326 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1504327 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1504415 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1504528 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1504534 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1504536 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1504537 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1504569 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1504676 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1504688 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1504880 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1504881 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1505295 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1505299 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1505301 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1505630 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1506522 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1506545 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1506643 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1506986 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1507232 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1507233 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1507237 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1507285 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1507287 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1507510 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1507584 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1507592 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1507694 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1507699 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1508359 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1508360 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1508361 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1508467 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1508591 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1508593 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1508739 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1508934 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1509038 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1509040 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1509041 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1509042 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1509075 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1509804 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1510125 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1510677 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1510688 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1510791 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1510792 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511071 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511073 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511075 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511081 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511151 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511164 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511166 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511170 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511210 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511225 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511226 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511227 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511295 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511303 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511587 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512251 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512255 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512595 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512596 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512603 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512638 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512655 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512660 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512665 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512671 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512675 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512676 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512678 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512709 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512718 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512803 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512804 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512955 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512956 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512973 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513012 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513013 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513043 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513052 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513128 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513307 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513321 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513367 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513406 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513512 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513554 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513605 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513608 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514437 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514438 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514671 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1515683 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1515847 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1515850 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1515914 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1516146 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1516908 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1517085 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1601002 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1602263 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1603217 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1603224 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1603685 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1603758 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1604154 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1604157 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1604262 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1604288 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1604325 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1604326 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1604327 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1604415 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1604528 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1604534 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1604536 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1604537 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1604569 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1604676 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1604688 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1604880 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1604881 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1605295 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1605299 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1605301 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1605630 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1606522 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1606545 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1606643 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1606986 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1607232 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1607233 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1607237 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1607285 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1607287 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1607510 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1607584 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1607592 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1607694 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1607699 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1608359 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1608360 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1608361 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1608467 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1608591 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1608593 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1608739 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1608934 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1609038 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1609040 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1609041 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1609042 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1609075 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1609804 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1610125 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1610677 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1610688 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1610791 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1610792 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611071 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611073 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611075 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611081 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611151 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611164 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611166 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611170 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611210 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611225 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611226 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611227 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611295 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611303 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611587 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612251 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612255 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612595 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612596 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612603 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612638 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612655 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612660 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612665 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612671 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612675 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612676 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612678 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612709 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612718 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612803 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612804 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612955 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612956 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612973 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613012 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613013 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613043 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613052 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613128 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613307 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613321 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613367 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613406 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613512 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613554 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613605 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613608 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614437 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614438 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614671 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1615683 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1615847 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1615850 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1615914 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1616146 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1616908 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1617085 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1701002 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1702263 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1703217 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1703224 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1703685 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1703758 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1704154 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1704157 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1704262 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1704288 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1704325 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1704326 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1704327 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1704415 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1704528 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1704534 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1704536 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1704537 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1704569 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1704676 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1704688 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1704880 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1704881 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1705295 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1705299 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1705301 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1705630 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1706522 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1706545 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1706643 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1706986 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1707232 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1707233 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1707237 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1707285 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1707287 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1707510 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1707584 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1707592 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1707694 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1707699 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1708359 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1708360 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1708361 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1708467 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1708591 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1708593 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1708739 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1708934 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1709038 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1709040 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1709041 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1709042 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1709075 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1709804 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1710125 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1710677 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1710688 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1710791 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1710792 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711071 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711073 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711075 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711081 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711151 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711164 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711166 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711170 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711210 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711225 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711226 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711227 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711295 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711303 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711587 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712251 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712255 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712595 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712596 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712603 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712638 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712655 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712660 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712665 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712671 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712675 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712676 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712678 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712709 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712718 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712803 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712804 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712955 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712956 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712973 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713012 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713013 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713043 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713052 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713128 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713307 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713321 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713367 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713406 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713512 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713554 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713605 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713608 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714437 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714438 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714671 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1715683 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1715847 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1715850 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1715914 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1716146 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1716908 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1717085 AND `Idx` IN (0);

-- creature_text: 196 rows out, 0 rows back
DELETE FROM `creature_text` WHERE `CreatureID` = 101002 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101002 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101002 AND `GroupID` = 10 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101002 AND `GroupID` = 11 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101002 AND `GroupID` = 12 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101002 AND `GroupID` = 13 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101002 AND `GroupID` = 15 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101002 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101002 AND `GroupID` = 26 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101002 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101002 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101002 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101002 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101002 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101002 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101002 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102263 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102263 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103685 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103685 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103685 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103685 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103685 AND `GroupID` = 4 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 103685 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103685 AND `GroupID` = 6 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 103685 AND `GroupID` = 7 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 103685 AND `GroupID` = 8 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 103685 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103758 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103758 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103758 AND `GroupID` = 10 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103758 AND `GroupID` = 13 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103758 AND `GroupID` = 16 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103758 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103758 AND `GroupID` = 222 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103758 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103758 AND `GroupID` = 39 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103758 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103758 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103758 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103758 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 10 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 11 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 12 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 13 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 131 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 132 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 14 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 15 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 16 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 17 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 18 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 186 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 19 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 20 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 21 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 22 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 224 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 23 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 24 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 25 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 26 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 30 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 60 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 80 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 85 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104154 AND `GroupID` = 96 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104288 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104288 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104288 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104288 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104415 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104415 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104415 AND `GroupID` = 108 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104415 AND `GroupID` = 130 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104415 AND `GroupID` = 131 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104415 AND `GroupID` = 136 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104415 AND `GroupID` = 2 AND `ID` IN (0, 1, 2, 3);
DELETE FROM `creature_text` WHERE `CreatureID` = 104415 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104415 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104415 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104415 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104415 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104415 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104415 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104528 AND `GroupID` = 0 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 104528 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104528 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104528 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104528 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104528 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104528 AND `GroupID` = 6 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 104528 AND `GroupID` = 7 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 104528 AND `GroupID` = 8 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 104528 AND `GroupID` = 9 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 104537 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104880 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104881 AND `GroupID` = 0 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 104881 AND `GroupID` = 1 AND `ID` IN (0, 1, 2, 3, 4, 5);
DELETE FROM `creature_text` WHERE `CreatureID` = 104881 AND `GroupID` = 2 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 104881 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104881 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104881 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104881 AND `GroupID` = 6 AND `ID` IN (0, 1, 2, 3, 4);
DELETE FROM `creature_text` WHERE `CreatureID` = 104881 AND `GroupID` = 7 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 104881 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 105364 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 105364 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 105622 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 105630 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106522 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106522 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106522 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106522 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106522 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106545 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106643 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106643 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106643 AND `GroupID` = 10 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106643 AND `GroupID` = 11 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106643 AND `GroupID` = 12 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106643 AND `GroupID` = 13 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 106643 AND `GroupID` = 14 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106643 AND `GroupID` = 15 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106643 AND `GroupID` = 16 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106643 AND `GroupID` = 17 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106643 AND `GroupID` = 18 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106643 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106643 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106643 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106643 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106643 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106643 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106643 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106643 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106680 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106680 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 109038 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 109038 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 109040 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 109040 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 109040 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 109040 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 109040 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 109041 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 109041 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 110791 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 110791 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 110791 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 110791 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 110791 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 110791 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 110791 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 111227 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 112660 AND `GroupID` = 3 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 117085 AND `GroupID` = 3 AND `ID` IN (0, 1);

-- dc_vault_raid_item_level: 4 rows out, 0 rows back
DELETE FROM `dc_vault_raid_item_level` WHERE `map_id` = 1530 AND `difficulty` IN (0, 1, 2, 3);

-- dungeon_access_template: 4 rows out, 0 rows back
DELETE FROM `dungeon_access_template` WHERE `id` IN (298, 299, 300, 301);

-- game_graveyard: 1 rows out, 0 rows back
DELETE FROM `game_graveyard` WHERE `ID` IN (5708);

-- game_tele: 2 rows out, 0 rows back
DELETE FROM `game_tele` WHERE `id` IN (10993, 10994);

-- gameobject: 114 rows out, 0 rows back
DELETE FROM `gameobject` WHERE `guid` IN (6050901, 6050902, 6050903, 6050904, 6050905, 6050906, 6050907, 6050908, 6050909, 6050910, 6050911, 6050912, 6050913, 6050914, 6050915, 6050916, 6050917, 6050918, 6050919, 6050920, 6050921, 6050922, 6050923, 6050924, 6050925, 6050926, 6050927, 6050928, 6050929, 6050930, 6050931, 6050932, 6050933, 6050934, 6050935, 6050936, 6050937, 6050938, 6050939, 6050940, 6050941, 6050942, 6050943, 6050944, 6050945, 6050946, 6050947, 6050948, 6050949, 6050950, 6050951, 6050952, 6050953, 6050954, 6050955, 6050956, 6050957, 6050958, 6050959, 6050961, 6050962, 6050963, 6050964, 6050965, 6050966, 6050967, 6050968, 6050969, 6050970, 6050973, 6050974, 6050975, 6050976, 6050977, 6050978, 6050979, 6050987, 6050988, 6050992, 6050993, 6050997, 6050998, 6050999, 6051000, 6051001, 6051002, 6051003, 6051004, 6051005, 6051006, 6051007, 6051008, 6051009, 6051010, 6051011, 6053632, 6053642, 6053646, 6053650, 6053665, 6053673, 6053682, 6053695, 6053696, 6053697, 6053703, 6053707, 6053711, 6053712, 6053715, 6053724, 6053726, 6053731, 6053741)
    AND `id` IN (243403, 247970, 247971, 247972, 247973, 248932, 250241, 250242, 250243, 251397, 251398, 251401, 251519, 251608, 251609, 251610, 251611, 251612, 251683, 251684, 251685, 251686, 251687, 251832, 251833, 251981, 251982, 251983, 251984, 251988, 252103, 252105, 252315, 252316, 252317, 252318, 252319, 252320, 252321, 252322, 252323, 252324, 252325, 252326, 252348, 252349, 252435, 253128, 253178, 253462, 253923, 253924, 253988, 253989, 254240, 254241, 254242, 254243, 255925, 255926, 255927, 255928, 256857, 256872, 256873, 256874, 256875, 256876, 256877, 256878, 256879, 256880, 256881, 256882, 256883, 256884, 256885, 256886, 256887, 256892, 256893, 256894, 256898, 256899, 256901, 256902, 256903, 258843, 258846, 258847, 258848, 260985, 266173, 266174, 266180, 266181, 266182, 266183, 266395, 266835, 266959, 8149909);

-- gameobject_loot_template: 4 rows out, 0 rows back
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 1648513 AND `Item` IN (470205);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 1748513 AND `Item` IN (470255);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 1848513 AND `Item` IN (470255);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 248513 AND `Item` IN (470205);

-- gameobject_template: 114 rows out, 0 rows back
DELETE FROM `gameobject_template` WHERE `entry` IN (243403, 247970, 247971, 247972, 247973, 248513, 248932, 250241, 250242, 250243, 251397, 251398, 251401, 251519, 251608, 251609, 251610, 251611, 251612, 251683, 251684, 251685, 251686, 251687, 251832, 251833, 251981, 251982, 251983, 251984, 251988, 252103, 252105, 252315, 252316, 252317, 252318, 252319, 252320, 252321, 252322, 252323, 252324, 252325, 252326, 252348, 252349, 252435, 253128, 253178, 253462, 253923, 253924, 253988, 253989, 254240, 254241, 254242, 254243, 255925, 255926, 255927, 255928, 256857, 256872, 256873, 256874, 256875, 256876, 256877, 256878, 256879, 256880, 256881, 256882, 256883, 256884, 256885, 256886, 256887, 256892, 256893, 256894, 256898, 256899, 256901, 256902, 256903, 258843, 258846, 258847, 258848, 260985, 266173, 266174, 266180, 266181, 266182, 266183, 266395, 266835, 266959, 1648513, 1748513, 1848513, 8149901, 8149902, 8149903, 8149904, 8149905, 8149906, 8149907, 8149908, 8149909);

-- gameobject_template_addon: 71 rows out, 0 rows back
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (243403, 247970, 247971, 247972, 247973, 248932, 250241, 250242, 250243, 251397, 251398, 251401, 251519, 251608, 251609, 251610, 251611, 251612, 251683, 251684, 251685, 251686, 251687, 251832, 251833, 251981, 251982, 251983, 251984, 251988, 252103, 252105, 252315, 252316, 252318, 252319, 252320, 252321, 252322, 252348, 252349, 252435, 253128, 253178, 253462, 253923, 253924, 253988, 253989, 254240, 254241, 254242, 254243, 255925, 255926, 255927, 255928, 258843, 258846, 258847, 258848, 260985, 266173, 266174, 266180, 266181, 266182, 266183, 266395, 266835, 266959);

-- gossip_menu: 8 rows out, 0 rows back
DELETE FROM `gossip_menu` WHERE `MenuID` = 20094 AND `TextID` IN (29853);
DELETE FROM `gossip_menu` WHERE `MenuID` = 20407 AND `TextID` IN (30511);
DELETE FROM `gossip_menu` WHERE `MenuID` = 20408 AND `TextID` IN (30513);
DELETE FROM `gossip_menu` WHERE `MenuID` = 20697 AND `TextID` IN (31058);
DELETE FROM `gossip_menu` WHERE `MenuID` = 20698 AND `TextID` IN (31058);
DELETE FROM `gossip_menu` WHERE `MenuID` = 20717 AND `TextID` IN (31058);
DELETE FROM `gossip_menu` WHERE `MenuID` = 20718 AND `TextID` IN (31058);
DELETE FROM `gossip_menu` WHERE `MenuID` = 20721 AND `TextID` IN (31106);

-- gossip_menu_option: 16 rows out, 0 rows back
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 20094 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 20697 AND `OptionID` IN (0, 1, 2, 3, 4, 5);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 20698 AND `OptionID` IN (2);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 20717 AND `OptionID` IN (0, 1, 3, 4);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 20718 AND `OptionID` IN (0, 1, 3, 4);

-- graveyard_zone: 1 rows out, 0 rows back
DELETE FROM `graveyard_zone` WHERE `ID` = 5708 AND `GhostZone` IN (8025);

-- instance_encounters: 40 rows out, 0 rows back
DELETE FROM `instance_encounters` WHERE `entry` IN (3600, 3601, 3602, 3603, 3604, 3605, 3606, 3607, 3608, 3609, 3610, 3611, 3612, 3613, 3614, 3615, 3616, 3617, 3618, 3619, 3620, 3621, 3622, 3623, 3624, 3625, 3626, 3627, 3628, 3629, 3630, 3631, 3632, 3633, 3634, 3635, 3636, 3637, 3638, 3639);

-- instance_template: 1 rows out, 0 rows back
DELETE FROM `instance_template` WHERE `map` IN (1530);

-- item_template: 464 rows out, 157 rows back
DELETE FROM `item_template` WHERE `entry` IN (137574, 137575, 137756, 137758, 137759, 138309, 138310, 138311, 138312, 138313, 138314, 138315, 138316, 138317, 138318, 138319, 138320, 138321, 138322, 138323, 138324, 138326, 138327, 138329, 138330, 138332, 138333, 138335, 138336, 138338, 138339, 138340, 138341, 138342, 138343, 138344, 138345, 138346, 138347, 138348, 138349, 138350, 138351, 138352, 138353, 138354, 138355, 138356, 138357, 138358, 138359, 138360, 138361, 138362, 138363, 138364, 138365, 138366, 138368, 138369, 138370, 138371, 138372, 138373, 138374, 138828, 139644, 139646, 139647, 140196, 140197, 140198, 140789, 140790, 140791, 140792, 140793, 140794, 140795, 140796, 140797, 140798, 140799, 140800, 140801, 140802, 140803, 140804, 140805, 140806, 140807, 140808, 140809, 140813, 140816, 140822, 140825, 140832, 140834, 140835, 140836, 140839, 140848, 140849, 140850, 140851, 140852, 140853, 140854, 140855, 140857, 140858, 140859, 140860, 140861, 140862, 140863, 140864, 140865, 140866, 140867, 140868, 140869, 140870, 140871, 140872, 140873, 140874, 140875, 140876, 140877, 140878, 140879, 140880, 140881, 140882, 140883, 140884, 140885, 140886, 140887, 140888, 140889, 140890, 140891, 140892, 140893, 140894, 140895, 140896, 140897, 140898, 140899, 140900, 140901, 140902, 140903, 140904, 140905, 140906, 140907, 140908, 140909, 140910, 140911, 140912, 140913, 140914, 140917, 140919, 143751, 143757, 144399, 144400, 144401, 144403, 144404, 144405, 144406, 144407, 457000, 457001, 457002, 457003, 457004, 457005, 457006, 457007, 457008, 457009, 457010, 457011, 457012, 457013, 457014, 457015, 457016, 457017, 457018, 457019);
DELETE FROM `item_template` WHERE `entry` IN (457020, 457021, 457022, 457025, 457026, 457027, 457028, 457029, 457030, 457031, 457032, 457033, 457034, 457035, 457036, 457037, 457038, 457039, 457040, 457041, 457042, 457043, 457044, 457045, 457046, 457047, 457048, 457049, 457054, 457055, 457056, 457057, 457058, 457059, 457060, 457061, 457062, 457063, 457064, 457065, 457066, 457067, 457068, 457069, 457070, 457071, 457072, 457073, 457074, 457075, 457076, 457077, 457078, 457079, 457080, 457081, 457082, 457083, 457084, 457085, 457086, 457087, 457088, 457089, 457090, 457091, 457092, 457093, 457094, 457095, 457096, 457097, 457098, 457099, 457100, 457101, 457102, 457103, 457104, 457105, 457106, 457107, 457108, 457109, 457110, 457111, 457112, 457113, 457114, 457115, 457116, 457117, 457118, 457119, 457120, 457121, 457122, 457123, 457124, 457125, 457130, 457131, 457132, 457133, 457134, 457135, 457136, 457137, 457138, 457139, 457140, 457141, 457142, 457143, 457144, 457145, 457146, 457147, 457148, 457149, 457150, 457151, 457152, 457153, 457154, 457155, 457156, 457157, 457158, 457159, 457160, 457161, 457162, 457163, 457164, 457165, 457166, 457167, 457168, 457169, 457170, 457171, 457172, 457173, 457174, 457175, 457176, 457177, 457178, 457179, 457180, 457181, 457182, 457183, 457184, 457185, 457186, 457187, 457188, 457189, 457190, 457191, 457192, 457193, 457194, 457195, 457196, 457197, 457198, 457199, 457200, 457201, 457202, 457203, 457204, 457205, 457206, 457207, 457208, 457209, 457210, 457211, 457212, 457213, 457214, 457215, 457216, 457217, 457218, 457219, 457220, 457221, 457222, 457223, 457224, 457225, 457226, 457227, 457228, 457229);
DELETE FROM `item_template` WHERE `entry` IN (457230, 457231, 457232, 457233, 457234, 457235, 457236, 457237, 457238, 457239, 457240, 457241, 457242, 457243, 457244, 457245, 457246, 457247, 457248, 457249, 457250, 457251, 457252, 457253, 457254, 457255, 457256, 457257, 457258, 457259, 457260, 457261, 457262, 457263, 457264, 457265, 457266, 457267, 457270, 457271, 457272, 457273, 457274, 457275, 457276, 457277, 457278, 457279, 457280, 457281, 457282, 457283, 457284, 457285, 457286, 457287, 457288, 457289, 457290, 457291, 457292, 457293, 457294, 457295, 457296, 457297, 457298, 457299, 457300, 457301, 457302, 457303, 457304, 457305, 457306, 457307, 457308, 457309, 457310, 457313, 457314, 457315, 457316, 457317, 457318, 457319, 457320, 457321, 457322, 457323, 457324, 457325, 457326, 457327, 457328, 457329, 457330, 457331, 457332, 457333, 457334, 457335, 457336, 457337, 457338, 457339, 457340, 457341, 457342, 457343, 457344, 457345, 457346, 457347, 457348, 457349, 457350, 457351, 457352, 457353, 457354, 457355, 457356, 457357, 457358, 457359, 457360, 457361, 457362, 457365, 457366, 457367, 457368, 457369, 457370, 457371, 457372, 457373, 457374, 457375, 457376, 457377, 457378, 457379, 457380, 457381, 457382, 457383, 457384, 457385, 457386, 457387, 457388, 457389, 457390, 457391, 457392, 457393, 457394, 457395, 457396, 457397, 457398, 457399, 457400, 457401, 457402, 457403, 457404, 457407, 457408, 457409, 457410, 457411, 457412, 457413, 457414, 457415, 457416, 457417, 457418, 457419, 457420, 457421, 457422, 457423, 457424, 457425, 457426, 457427, 457428, 457429, 457430, 457431, 457432, 457433, 457434, 457435, 457436, 457437);
DELETE FROM `item_template` WHERE `entry` IN (457438, 457439, 457440, 457441, 457442, 457443, 457444, 457445, 457446, 457447, 457448, 457449, 457450, 457451, 457452, 457453, 457454, 457455, 457456, 457457, 457458);
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `FlagsExtra`, `BuyCount`, `BuyPrice`, `SellPrice`, `InventoryType`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`, `RequiredSkill`, `RequiredSkillRank`, `requiredspell`, `requiredhonorrank`, `RequiredCityRank`, `RequiredReputationFaction`, `RequiredReputationRank`, `maxcount`, `stackable`, `ContainerSlots`, `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`, `stat_type3`, `stat_value3`, `stat_type4`, `stat_value4`, `stat_type5`, `stat_value5`, `stat_type6`, `stat_value6`, `stat_type7`, `stat_value7`, `stat_type8`, `stat_value8`, `stat_type9`, `stat_value9`, `stat_type10`, `stat_value10`, `ScalingStatDistribution`, `ScalingStatValue`, `dmg_min1`, `dmg_max1`, `dmg_type1`, `dmg_min2`, `dmg_max2`, `dmg_type2`, `armor`, `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`, `delay`, `ammo_type`, `RangedModRange`, `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellppmRate_1`, `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`, `spellid_2`, `spelltrigger_2`, `spellcharges_2`, `spellppmRate_2`, `spellcooldown_2`, `spellcategory_2`, `spellcategorycooldown_2`, `spellid_3`, `spelltrigger_3`, `spellcharges_3`, `spellppmRate_3`, `spellcooldown_3`, `spellcategory_3`, `spellcategorycooldown_3`, `spellid_4`, `spelltrigger_4`, `spellcharges_4`, `spellppmRate_4`, `spellcooldown_4`, `spellcategory_4`, `spellcategorycooldown_4`, `spellid_5`, `spelltrigger_5`, `spellcharges_5`, `spellppmRate_5`, `spellcooldown_5`, `spellcategory_5`, `spellcategorycooldown_5`, `bonding`, `description`, `PageText`, `LanguageID`, `PageMaterial`, `startquest`, `lockid`, `Material`, `sheath`, `RandomProperty`, `RandomSuffix`, `block`, `itemset`, `MaxDurability`, `area`, `Map`, `BagFamily`, `TotemCategory`, `socketColor_1`, `socketContent_1`, `socketColor_2`, `socketContent_2`, `socketColor_3`, `socketContent_3`, `socketBonus`, `GemProperties`, `RequiredDisenchantSkill`, `ArmorDamageModifier`, `duration`, `ItemLimitCategory`, `HolidayId`, `ScriptName`, `DisenchantID`, `FoodType`, `minMoneyLoot`, `maxMoneyLoot`, `flagsCustom`, `VerifiedBuild`) VALUES
(138309, 4, 1, -1, 'Gloves of Everburning Knowledge', 153494, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138310, 4, 1, -1, 'Purifier''s Gloves', 151196, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138311, 4, 1, -1, 'Clutch of Azj''Aqir', 155149, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138312, 4, 1, -1, 'Hood of Everburning Knowledge', 153495, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138313, 4, 1, -1, 'Purifier''s Gorget', 151197, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138314, 4, 1, -1, 'Eyes of Azj''Aqir', 150195, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138315, 4, 1, -1, 'Leggings of Everburning Knowledge', 153496, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138316, 4, 1, -1, 'Purifier''s Leggings', 151198, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138317, 4, 1, -1, 'Leggings of Azj''Aqir', 149572, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138318, 4, 1, -1, 'Robe of Everburning Knowledge', 154652, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138319, 4, 1, -1, 'Purifier''s Cassock', 157325, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138320, 4, 1, -1, 'Finery of Azj''Aqir', 149575, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138321, 4, 1, -1, 'Mantle of Everburning Knowledge', 153497, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138322, 4, 1, -1, 'Purifier''s Mantle', 151199, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138323, 4, 1, -1, 'Pauldrons of Azj''Aqir', 149573, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138324, 4, 2, -1, 'Robe of the Astral Warden', 155603, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138326, 4, 2, -1, 'Doomblade Tunic', 150698, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138327, 4, 2, -1, 'Gloves of the Astral Warden', 155604, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138329, 4, 2, -1, 'Doomblade Gauntlets', 157751, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138330, 4, 2, -1, 'Hood of the Astral Warden', 159412, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138332, 4, 2, -1, 'Doomblade Cowl', 154484, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138333, 4, 2, -1, 'Leggings of the Astral Warden', 153443, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138335, 4, 2, -1, 'Doomblade Pants', 157812, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138336, 4, 2, -1, 'Mantle of the Astral Warden', 153903, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138338, 4, 2, -1, 'Doomblade Spaulders', 154483, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138339, 4, 3, -1, 'Eagletalon Tunic', 155726, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138340, 4, 3, -1, 'Eagletalon Gauntlets', 156323, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138341, 4, 3, -1, 'Gauntlets of Shackled Elements', 153739, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138342, 4, 3, -1, 'Eagletalon Cowl', 150580, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138343, 4, 3, -1, 'Helm of Shackled Elements', 157605, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138344, 4, 3, -1, 'Eagletalon Legchains', 155698, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138345, 4, 3, -1, 'Leggings of Shackled Elements', 153765, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138346, 4, 3, -1, 'Raiment of Shackled Elements', 153849, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138347, 4, 3, -1, 'Eagletalon Spaulders', 150582, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138348, 4, 3, -1, 'Pauldrons of Shackled Elements', 153741, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138349, 4, 4, -1, 'Dreadwyrm Breastplate', 150624, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138350, 4, 4, -1, 'Breastplate of the Highlord', 155135, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138351, 4, 4, -1, 'Chestplate of the Obsidian Aspect', 157591, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138352, 4, 4, -1, 'Dreadwyrm Gauntlets', 157647, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138353, 4, 4, -1, 'Gauntlets of the Highlord', 150357, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138354, 4, 4, -1, 'Gauntlets of the Obsidian Aspect', 157595, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138355, 4, 4, -1, 'Dreadwyrm Crown', 150628, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138356, 4, 4, -1, 'Helmet of the Highlord', 150462, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138357, 4, 4, -1, 'Warhelm of the Obsidian Aspect', 684989, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138358, 4, 4, -1, 'Dreadwyrm Legplates', 150629, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138359, 4, 4, -1, 'Legplates of the Highlord', 150363, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138360, 4, 4, -1, 'Legplates of the Obsidian Aspect', 154500, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138361, 4, 4, -1, 'Dreadwyrm Shoulderguards', 150630, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138362, 4, 4, -1, 'Pauldrons of the Highlord', 150461, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138363, 4, 4, -1, 'Shoulderplates of the Obsidian Aspect', 154501, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138364, 4, 1, -1, 'Dreadwyrm Greatcloak', 150874, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138365, 4, 1, -1, 'Cloak of Everburning Knowledge', 154096, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138366, 4, 1, -1, 'Cloak of the Astral Warden', 153890, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138368, 4, 1, -1, 'Eagletalon Cloak', 150951, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138369, 4, 1, -1, 'Greatmantle of the Highlord', 150514, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138370, 4, 1, -1, 'Purifier''s Drape', 151112, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138371, 4, 1, -1, 'Doomblade Shadowwrap', 156383, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138372, 4, 1, -1, 'Cloak of Shackled Elements', 154374, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138373, 4, 1, -1, 'Cloak of Azj''Aqir', 148954, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138374, 4, 1, -1, 'Greatcloak of the Obsidian Aspect', 156312, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140789, 4, 0, -1, 'Animated Exoskeleton', 8134882, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140790, 4, 0, -1, 'Claw of the Crystalline Scorpid', 8133448, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140791, 4, 0, -1, 'Royal Dagger Haft', 8134885, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140792, 4, 0, -1, 'Erratic Metronome', 8134376, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140793, 4, 0, -1, 'Perfectly Preserved Cake', 8133783, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140794, 4, 0, -1, 'Arcanogolem Digit', 8133874, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140795, 4, 0, -1, 'Aluriel''s Mirror', 8458243, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140796, 4, 0, -1, 'Entwined Elemental Foci', 8136027, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140797, 4, 0, -1, 'Fang of Tichondrius', 8136231, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140798, 4, 0, -1, 'Icon of Rot', 9029009, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140799, 4, 0, -1, 'Might of Krosus', 9122135, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140800, 4, 0, -1, 'Pharamere''s Forbidden Grimoire', 8134556, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140801, 4, 0, -1, 'Fury of the Burning Sky', 9029580, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140802, 4, 0, -1, 'Nightblooming Frond', 8458235, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140803, 4, 0, -1, 'Etraeus'' Celestial Map', 9519351, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140804, 4, 0, -1, 'Star Gate', 9362630, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140805, 4, 0, -1, 'Ephemeral Paradox', 9362660, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140806, 4, 0, -1, 'Convergence of Fates', 9391675, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140807, 4, 0, -1, 'Infernal Contract', 9362662, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140808, 4, 0, -1, 'Draught of Souls', 8463926, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140809, 4, 0, -1, 'Whispers in the Dark', 9362664, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140848, 4, 1, -1, 'Robes of Fluctuating Energy', 154652, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140849, 4, 1, -1, 'Antiquated Highborne Cinch', 686207, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140850, 4, 1, -1, 'Bracers of Harnessed Flame', 153498, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140851, 4, 1, -1, 'Nighthold Custodian''s Hood', 153495, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140852, 4, 1, -1, 'Master Warmage''s Leggings', 151198, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140853, 4, 1, -1, 'Chaos-Scarred Mantle', 153497, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140854, 4, 1, -1, 'Perpetually Muddy Sandals', 149569, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140855, 4, 1, -1, 'Dreadlord''s Tattered Wingcover', 156253, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140857, 4, 2, -1, 'Well-Flattened Wristguards', 155987, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140858, 4, 2, -1, 'Cake Carrier''s Girdle', 686192, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140859, 4, 2, -1, 'Girdle of Nefarious Strategy', 154485, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140860, 4, 2, -1, 'Stutterstep Treads', 156054, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140861, 4, 2, -1, 'Grove-Tender''s Moccasins', 153439, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140862, 4, 2, -1, 'Gnawed Nightfallen Britches', 155985, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140863, 4, 2, -1, 'Temporally Displaced Gloves', 171621, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140864, 4, 2, -1, 'Mantle of the Torn Sky', 157583, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140865, 4, 2, -1, 'Tunic of Unwavering Devotion', 155934, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140866, 4, 2, -1, 'Nightborne Battle-Magus Hood', 158985, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140867, 4, 3, -1, 'Sabatons of Burning Steps', 153834, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140868, 4, 3, -1, 'Emblazoned Duskwatch Belt', 150576, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140869, 4, 3, -1, 'Sterilizer''s Insulated Gauntlets', 156323, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140870, 4, 3, -1, 'Architect''s Coif of Despair', 157605, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140871, 4, 3, -1, 'Pertinacious Legplates', 155698, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140872, 4, 3, -1, 'Pauldrons of Warped Memory', 153741, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140873, 4, 3, -1, 'Shal''dorei Weedstompers', 150577, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140874, 4, 3, -1, 'Thistle-Proof Thorngrabbers', 150583, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140875, 4, 3, -1, 'Arcanochitin Hauberk', 153853, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140876, 4, 3, -1, 'Stinger Resistant Bracers', 150583, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140877, 4, 4, -1, 'Captain''s Parade Breastplate', 155135, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140878, 4, 4, -1, 'Duskwatch Plate Bracers', 150362, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140879, 4, 4, -1, 'Gauntlets of Fractured Eons', 150357, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140880, 4, 4, -1, 'Gilded Nightborne Waistplate', 685866, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140881, 4, 4, -1, 'Eventide Casque', 684989, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140882, 4, 4, -1, 'Chrono-Tempered Legplates', 150363, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140883, 4, 4, -1, 'Shoulderguard of the Eclipse', 154501, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140884, 4, 4, -1, 'Leystone-Toe Kickers', 157652, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140885, 4, 1, -1, 'Treads of Galactic Odyssey', 153786, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140886, 4, 1, -1, 'Woven Lasher Tendril Bracers', 149574, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140887, 4, 1, -1, 'Man''ari Skullbuckled Cinch', 149568, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140888, 4, 1, -1, 'Scorpid Handler''s Gloves', 153494, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140889, 4, 2, -1, 'Bracers of Impossible Choices', 150702, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140890, 4, 3, -1, 'Belt of Celestial Alignment', 686204, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140891, 4, 4, -1, 'Sabatons of Unchanging Fate', 157652, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140892, 4, 4, -1, 'Goresmeared Abyssal Waistplate', 685861, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140893, 4, 4, -1, 'Eternally Recurring Bracers', 154502, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140894, 4, 0, -1, 'Zealous Timestone Pendant', 9360023, 4, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140895, 4, 0, -1, 'Spellblade''s Gemmed Signet', 9391748, 4, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140896, 4, 0, -1, 'Ring of Braided Stems', 9391735, 4, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140897, 4, 0, -1, 'Ring of the Scoured Clan', 9391740, 4, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140898, 4, 0, -1, 'Radiant String of Scorpid Eyes', 9360053, 4, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140899, 4, 0, -1, 'Beleron''s Choker of Misery', 9360006, 4, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140900, 4, 0, -1, 'Brooch of the Astral Scryer', 9360056, 4, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140901, 4, 2, -1, 'Vintage Suramar Nobility Hat', 159412, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140902, 4, 4, -1, 'Jagged Carapace Wristclamps', 150631, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140903, 4, 3, -1, 'Hood of Fading Opportunity', 150580, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140904, 4, 4, -1, 'Immaculately Polished Boots', 150355, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140905, 4, 2, -1, 'Gloves of Synchronous Elements', 157751, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140906, 4, 0, -1, 'Ring of Exclusive Servitude', 9391751, 4, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140907, 4, 4, -1, 'Bridgebreaker Gauntlets', 157647, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140908, 4, 2, -1, 'Trousers of Cultivation', 153443, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140909, 4, 1, -1, 'Astromancer''s Greatcloak', 150909, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140910, 4, 1, -1, 'Cloak of Temporal Recalibration', 156081, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140911, 4, 1, -1, 'Mantle of Prestidigitation', 149573, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140912, 4, 4, -1, 'Waistplate of Fractured Realities', 150659, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140913, 4, 4, -1, 'Breastplate of the Remembered King', 157591, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140914, 4, 1, -1, 'Outcast Wanderer''s Footrags', 149569, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140917, 4, 3, -1, 'Netherbranded Shoulderpads', 150582, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140919, 4, 2, -1, 'High Shadow Councilor''s Wrap', 155932, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144399, 4, 1, -1, 'Aristocrat''s Winter Drape', 156304, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144400, 4, 1, -1, 'Feathermane Feather Cloak', 153890, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144401, 4, 1, -1, 'Cloak of Multitudinous Sheaths', 156386, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144403, 4, 1, -1, 'Fashionable Autumn Cloak', 156018, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144404, 4, 1, -1, 'Mana-Cord of Deception', 153491, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144405, 4, 2, -1, 'Waistclasp of Unethical Power', 155980, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144406, 4, 3, -1, 'Vintage Duskwatch Cinch', 150576, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144407, 4, 4, -1, 'Gleaming Celestial Waistguard', 685866, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL);

-- lfg_dungeon_template: 2 rows out, 0 rows back
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1351, 1352);

-- npc_spellclick_spells: 25 rows out, 0 rows back
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 102263 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 104154 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 104596 AND `spell_id` IN (207433);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 106522 AND `spell_id` IN (232917);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 111071 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 111073 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 112255 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1502263 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1504154 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1506522 AND `spell_id` IN (232917);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1511071 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1511073 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1512255 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1602263 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1604154 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1606522 AND `spell_id` IN (232917);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1611071 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1611073 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1612255 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1702263 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1704154 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1706522 AND `spell_id` IN (232917);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1711071 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1711073 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1712255 AND `spell_id` IN (46598);

-- npc_text: 5 rows out, 0 rows back
DELETE FROM `npc_text` WHERE `ID` IN (29853, 30511, 30513, 31058, 31106);

-- pickpocketing_loot_template: 57 rows out, 0 rows back
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 111166 AND `Item` IN (136567);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 111225 AND `Item` IN (136556, 136561, 136569, 151115, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151157, 151159);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 111226 AND `Item` IN (136545, 136561, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151154, 151156, 151157, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 111227 AND `Item` IN (136545, 136556, 136561, 136569, 151146, 151147, 151148, 151149, 151150, 151152, 151154, 151155, 151157);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 112595 AND `Item` IN (136557);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 112596 AND `Item` IN (136557, 136558);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 112603 AND `Item` IN (136558, 136567);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 112671 AND `Item` IN (136569);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 112675 AND `Item` IN (136558, 136567, 136569);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 112676 AND `Item` IN (136557);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 112709 AND `Item` IN (136567);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 113128 AND `Item` IN (136560, 136598);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 113321 AND `Item` IN (136560, 136567, 136569, 136598);

-- quest_template: 1 rows out, 0 rows back
DELETE FROM `quest_template` WHERE `ID` IN (45417);

-- quest_template_addon: 1 rows out, 0 rows back
DELETE FROM `quest_template_addon` WHERE `ID` IN (45417);

-- reference_loot_template: 579 rows out, 0 rows back
DELETE FROM `reference_loot_template` WHERE `Entry` = 470200 AND `Item` IN (140789, 140790, 140849, 140862, 140875, 140876, 140884, 140888, 140898, 140901, 140902, 457003, 457006, 457009, 457012, 457017, 457020, 457025, 457441);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470201 AND `Item` IN (140791, 140792, 140848, 140853, 140860, 140863, 140872, 140879, 140882, 140894, 140903, 457031, 457034, 457037, 457040, 457043, 457047, 457443, 457445);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470202 AND `Item` IN (138364, 138365, 138366, 138368, 138369, 138370, 138371, 138372, 138373, 138374, 140793, 140794, 140851, 140854, 140858, 140865, 140869, 140871, 140880, 140904, 457054, 457055, 457059, 457060, 457064, 457065, 457069, 457070, 457074, 457075, 457079, 457080, 457084, 457085, 457089, 457090, 457094, 457095, 457099, 457100, 457108, 457111, 457114, 457117, 457120, 457123, 457447, 457449);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470203 AND `Item` IN (140795, 140796, 140850, 140852, 140866, 140867, 140868, 140877, 140878, 140895, 140905, 457131, 457136, 457139, 457142, 457145, 457148, 457152, 457155, 457157);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470204 AND `Item` IN (138321, 138322, 138323, 138336, 138338, 138347, 138348, 138361, 138362, 138363, 140797, 140798, 140855, 140859, 140892, 140906, 457162, 457165, 457168, 457171, 457174, 457177, 457180, 457183, 457187, 457188, 457192, 457195, 457199, 457201);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470205 AND `Item` IN (138318, 138319, 138320, 138324, 138326, 138339, 138346, 138349, 138350, 138351, 140799, 140800, 140857, 140870, 140887, 140899, 140907, 457206, 457209, 457212, 457215, 457218, 457221, 457224, 457229, 457232, 457237, 457240, 457242);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470206 AND `Item` IN (140801, 140802, 140861, 140873, 140874, 140881, 140883, 140886, 140896, 140908, 457246, 457249, 457252, 457255, 457258, 457263, 457266, 457451);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470207 AND `Item` IN (138309, 138310, 138311, 138327, 138329, 138340, 138341, 138352, 138353, 138354, 140803, 140804, 140864, 140885, 140891, 140900, 140909, 457273, 457276, 457279, 457282, 457285, 457288, 457291, 457296, 457300, 457304, 457305, 457309, 457453);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470208 AND `Item` IN (138312, 138313, 138314, 138330, 138332, 138342, 138343, 138355, 138356, 138357, 140805, 140806, 140889, 140890, 140893, 140910, 140911, 140912, 457316, 457319, 457322, 457325, 457328, 457331, 457334, 457338, 457341, 457344, 457347, 457350, 457351, 457356, 457359, 457361, 457455);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470209 AND `Item` IN (138315, 138316, 138317, 138333, 138335, 138344, 138345, 138358, 138359, 138360, 140807, 140808, 140809, 140897, 140913, 140914, 140917, 140919, 457368, 457371, 457374, 457377, 457380, 457383, 457386, 457393, 457397, 457400, 457403, 457407, 457409, 457457);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470249 AND `Item` IN (144399, 144400, 144401, 144403, 144404, 144405, 144406, 144407, 457411, 457412, 457416, 457417, 457421, 457422, 457426, 457427, 457432, 457435, 457438);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470250 AND `Item` IN (457000, 457001, 457002, 457004, 457005, 457007, 457008, 457010, 457011, 457013, 457014, 457015, 457016, 457018, 457019, 457021, 457022, 457026, 457442);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470251 AND `Item` IN (457027, 457028, 457029, 457030, 457032, 457033, 457035, 457036, 457038, 457039, 457041, 457042, 457044, 457045, 457046, 457048, 457049, 457444, 457446);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470252 AND `Item` IN (457056, 457057, 457058, 457061, 457062, 457063, 457066, 457067, 457068, 457071, 457072, 457073, 457076, 457077, 457078, 457081, 457082, 457083, 457086, 457087, 457088, 457091, 457092, 457093, 457096, 457097, 457098, 457101, 457102, 457103, 457104, 457105, 457106, 457107, 457109, 457110, 457112, 457113, 457115, 457116, 457118, 457119, 457121, 457122, 457124, 457125, 457448, 457450);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470253 AND `Item` IN (457130, 457132, 457133, 457134, 457135, 457137, 457138, 457140, 457141, 457143, 457144, 457146, 457147, 457149, 457150, 457151, 457153, 457154, 457156, 457158);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470254 AND `Item` IN (457159, 457160, 457161, 457163, 457164, 457166, 457167, 457169, 457170, 457172, 457173, 457175, 457176, 457178, 457179, 457181, 457182, 457184, 457185, 457186, 457189, 457190, 457191, 457193, 457194, 457196, 457197, 457198, 457200, 457202);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470255 AND `Item` IN (457203, 457204, 457205, 457207, 457208, 457210, 457211, 457213, 457214, 457216, 457217, 457219, 457220, 457222, 457223, 457225, 457226, 457227, 457228, 457230, 457231, 457233, 457234, 457235, 457236, 457238, 457239, 457241, 457243);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470256 AND `Item` IN (457244, 457245, 457247, 457248, 457250, 457251, 457253, 457254, 457256, 457257, 457259, 457260, 457261, 457262, 457264, 457265, 457267, 457452);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470257 AND `Item` IN (457270, 457271, 457272, 457274, 457275, 457277, 457278, 457280, 457281, 457283, 457284, 457286, 457287, 457289, 457290, 457292, 457293, 457294, 457295, 457297, 457298, 457299, 457301, 457302, 457303, 457306, 457307, 457308, 457310, 457454);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470258 AND `Item` IN (457313, 457314, 457315, 457317, 457318, 457320, 457321, 457323, 457324, 457326, 457327, 457329, 457330, 457332, 457333, 457335, 457336, 457337, 457339, 457340, 457342, 457343, 457345, 457346, 457348, 457349, 457352, 457353, 457354, 457355, 457357, 457358, 457360, 457362, 457456);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470259 AND `Item` IN (457365, 457366, 457367, 457369, 457370, 457372, 457373, 457375, 457376, 457378, 457379, 457381, 457382, 457384, 457385, 457387, 457388, 457389, 457390, 457391, 457392, 457394, 457395, 457396, 457398, 457399, 457401, 457402, 457404, 457408, 457410, 457458);

-- skinning_loot_template: 5 rows out, 0 rows back
DELETE FROM `skinning_loot_template` WHERE `Entry` = 112956 AND `Item` IN (124115, 124124, 124438, 129746, 129867);

-- smart_scripts: 71 rows out, 0 rows back
DELETE FROM `smart_scripts` WHERE `entryorguid` = 104569 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 106522 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 106522 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 10652200 AND `source_type` = 9 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 10758722 AND `source_type` = 9 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 10758722 AND `source_type` = 9 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108359 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108359 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108360 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108360 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108361 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111151 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111164 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111164 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111166 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111166 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111170 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111170 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111170 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111210 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111210 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111295 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111303 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111303 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112595 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112595 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112595 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112596 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112596 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112603 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112603 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112603 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112638 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112638 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112665 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112671 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112671 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112675 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112675 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112676 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112678 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112678 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112709 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112709 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112718 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112718 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112718 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112804 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112955 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112956 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113012 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113012 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113012 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113013 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113043 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113043 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113052 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113052 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113128 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113128 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113307 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113321 AND `source_type` = 0 AND `id` = 0 AND `link` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113321 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113605 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113605 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113608 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113608 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115847 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115847 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115847 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 117085 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);

-- spell_dbc: 730 rows out, 0 rows back
DELETE FROM `spell_dbc` WHERE `ID` IN (105014, 142193, 143807, 152987, 167819, 167935, 169040, 171827, 175047, 177380, 190299, 192817, 192819, 192820, 192869, 192871, 192872, 204275, 204284, 204292, 204306, 204316, 204373, 204448, 204459, 204471, 204483, 204531, 204697, 204698, 204732, 204733, 204766, 205289, 205344, 205348, 205361, 205370, 205391, 205408, 205420, 205429, 205445, 205486, 205554, 205563, 205647, 205649, 205707, 205862, 205863, 205875, 205880, 205881, 205947, 205984, 206219, 206220, 206221, 206222, 206227, 206280, 206281, 206307, 206311, 206339, 206340, 206350, 206351, 206352, 206354, 206365, 206367, 206370, 206376, 206384, 206388, 206393, 206398, 206433, 206462, 206464, 206466, 206474, 206480, 206482, 206488, 206503, 206509, 206514, 206515, 206516, 206517, 206554, 206555, 206557, 206559, 206560, 206570, 206577, 206581, 206585, 206589, 206603, 206607, 206608, 206609, 206610, 206611, 206612, 206613, 206615, 206617, 206618, 206628, 206641, 206645, 206675, 206677, 206698, 206737, 206744, 206749, 206757, 206788, 206789, 206792, 206796, 206798, 206820, 206821, 206824, 206835, 206838, 206840, 206883, 206884, 206885, 206893, 206894, 206896, 206921, 206936, 206938, 206939, 206949, 206953, 206965, 207006, 207011, 207012, 207013, 207141, 207143, 207148, 207228, 207327, 207328, 207433, 207439, 207491, 207502, 207503, 207513, 207531, 207620, 207625, 207627, 207630, 207631, 207714, 207718, 207720, 207768, 207813, 207831, 207938, 208194, 208203, 208230, 208369, 208426, 208499, 208501, 208506, 208536, 208545, 208546, 208626, 208659, 208666, 208671, 208672, 208802, 208861, 208865, 208866, 208885, 208886, 208910);
DELETE FROM `spell_dbc` WHERE `ID` IN (208918, 208924, 208944, 209005, 209007, 209011, 209017, 209023, 209030, 209086, 209087, 209126, 209127, 209136, 209165, 209166, 209168, 209174, 209191, 209244, 209248, 209270, 209291, 209433, 209500, 209518, 209568, 209597, 209598, 209599, 209615, 209881, 209882, 209971, 209973, 210022, 210024, 210074, 210165, 210546, 210588, 211107, 211132, 211133, 211152, 211261, 211478, 211615, 211659, 211799, 211887, 211897, 211907, 211927, 212090, 212099, 212115, 212140, 212258, 212262, 212275, 212292, 212293, 212492, 212494, 212530, 212531, 212568, 212587, 212647, 212648, 212721, 212722, 212734, 212735, 212736, 212794, 212795, 212874, 212997, 213083, 213085, 213134, 213148, 213166, 213179, 213182, 213238, 213275, 213276, 213278, 213281, 213316, 213328, 213377, 213390, 213504, 213519, 213520, 213531, 213534, 213564, 213565, 213566, 213567, 213568, 213569, 213621, 213622, 213624, 213760, 213761, 213796, 213807, 213808, 213809, 213852, 213853, 213854, 213864, 213867, 213869, 213955, 213956, 214049, 214050, 214181, 214278, 214425, 214486, 214573, 214583, 214606, 215048, 215413, 215458, 215605, 215668, 215736, 215738, 215739, 215879, 215906, 215918, 215973, 215988, 216024, 216026, 216027, 216028, 216040, 216041, 216256, 216277, 216344, 216345, 216723, 216726, 216830, 216832, 216877, 216878, 217440, 217507, 217766, 217770, 217771, 218148, 218152, 218155, 218304, 218342, 218357, 218424, 218438, 218463, 218466, 218470, 218503, 218508, 218520, 218774, 218780, 218806, 218807, 218809, 218821, 218838, 218927, 219009, 219049, 219231, 219233, 219235, 219248, 219340, 219808, 219815, 219823, 219950);
DELETE FROM `spell_dbc` WHERE `ID` IN (219984, 220061, 221153, 221156, 221158, 221160, 221164, 221172, 221189, 221191, 221270, 221333, 221340, 221356, 221460, 221464, 221465, 221485, 221487, 221528, 221552, 221577, 221589, 221603, 221605, 221606, 221614, 221728, 221781, 221783, 221807, 221864, 221875, 221891, 222078, 222079, 222156, 222192, 222283, 222761, 223539, 223601, 223865, 224124, 224181, 224194, 224205, 224229, 224234, 224378, 224387, 224390, 224394, 224439, 224472, 224483, 224510, 224511, 224515, 224560, 224561, 224570, 224632, 224638, 224655, 224814, 224825, 224829, 224861, 224885, 224943, 224944, 224970, 224972, 224974, 224982, 224984, 224995, 225003, 225043, 225047, 225105, 225362, 225374, 225404, 225407, 225410, 225412, 225425, 225509, 225511, 225579, 225583, 225653, 225800, 225801, 225809, 225825, 225840, 225851, 225855, 225857, 225858, 225953, 225958, 226005, 227371, 227427, 227550, 227556, 227671, 227674, 227743, 228190, 228267, 228335, 228877, 229738, 229740, 229741, 229886, 229889, 229946, 229947, 229948, 229951, 229952, 230247, 230377, 230379, 230438, 230482, 230873, 230880, 230980, 231086, 231124, 232277, 232550, 232917, 232922, 233010, 233098, 233278, 233348, 452987, 467819, 467935, 477380, 504275, 504292, 504483, 504766, 505289, 505348, 505370, 505391, 505420, 505486, 505649, 505707, 505862, 505863, 505875, 505880, 505881, 506339, 506340, 506352, 506367, 506370, 506376, 506388, 506398, 506433, 506464, 506480, 506488, 506503, 506515, 506517, 506555, 506577, 506585, 506607, 506610, 506612, 506615, 506641, 506675, 506677, 506749, 506757, 506792, 506798, 506821, 506896, 506921, 506936, 506938);
DELETE FROM `spell_dbc` WHERE `ID` IN (506953, 506965, 507006, 507141, 507228, 507328, 507439, 507491, 507627, 507631, 507720, 507813, 508194, 508203, 508501, 508536, 508546, 508626, 508659, 508671, 508672, 508802, 508865, 508918, 509087, 509174, 509191, 509248, 509291, 509433, 509518, 509568, 509599, 509615, 509971, 510024, 510074, 511132, 511261, 511659, 511799, 511907, 512099, 512262, 512494, 512568, 512648, 512734, 512736, 512795, 513085, 513166, 513276, 513278, 513328, 513504, 513520, 513534, 513568, 513624, 513760, 513761, 513807, 513809, 515988, 516024, 516027, 516041, 516726, 517770, 518155, 518304, 518463, 518466, 518470, 518780, 518806, 518838, 519235, 519823, 519950, 521153, 521156, 521164, 521172, 521189, 521270, 521460, 521577, 521781, 521807, 521864, 521891, 522079, 522156, 523539, 523865, 524194, 524205, 524378, 524394, 524483, 524510, 524511, 524570, 524638, 524943, 524970, 524984, 525003, 525362, 525374, 525404, 525407, 525412, 525511, 525583, 525855, 527550, 528190, 528267, 528335, 529738, 529741, 529951, 530377, 530379, 530438, 530482, 533098);

-- spelldifficulty_dbc: 185 rows out, 0 rows back
DELETE FROM `spelldifficulty_dbc` WHERE `ID` IN (152987, 167819, 167935, 177380, 204275, 204292, 204483, 204766, 205289, 205348, 205370, 205391, 205420, 205486, 205649, 205707, 205862, 205863, 205875, 205880, 205881, 206339, 206340, 206352, 206367, 206370, 206376, 206388, 206398, 206433, 206464, 206480, 206488, 206503, 206515, 206517, 206555, 206577, 206585, 206607, 206610, 206612, 206615, 206641, 206675, 206677, 206749, 206757, 206792, 206798, 206821, 206896, 206921, 206936, 206938, 206953, 206965, 207006, 207141, 207228, 207328, 207439, 207491, 207627, 207631, 207720, 207813, 208194, 208203, 208501, 208536, 208546, 208626, 208659, 208671, 208672, 208802, 208865, 208918, 209087, 209174, 209191, 209248, 209291, 209433, 209518, 209568, 209599, 209615, 209971, 210024, 210074, 211132, 211261, 211659, 211799, 211907, 212099, 212262, 212494, 212568, 212648, 212734, 212736, 212795, 213085, 213166, 213276, 213278, 213328, 213504, 213520, 213534, 213568, 213624, 213760, 213761, 213807, 213809, 215988, 216024, 216027, 216041, 216726, 217770, 218155, 218304, 218463, 218466, 218470, 218780, 218806, 218838, 219235, 219823, 219950, 221153, 221156, 221164, 221172, 221189, 221270, 221460, 221577, 221781, 221807, 221864, 221891, 222079, 222156, 223539, 223865, 224194, 224205, 224378, 224394, 224483, 224510, 224511, 224570, 224638, 224943, 224970, 224984, 225003, 225362, 225374, 225404, 225407, 225412, 225511, 225583, 225855, 227550, 228190, 228267, 228335, 229738, 229741, 229951, 230377, 230379, 230438, 230482, 233098);

-- vehicle_accessory: 1 rows out, 0 rows back
DELETE FROM `vehicle_accessory` WHERE `guid` = 6051404 AND `seat_id` IN (0);
