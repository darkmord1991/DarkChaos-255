-- Undo of step 1 of the Broken Isles port (TombOfSargeras).
-- Made by BrokenIsles/tools/sim_stage.py from the live rows BEFORE the apply: make it again right before applying.
-- Rows the files add go, rows they change or remove come back.

-- areatrigger: 2 rows out, 0 rows back
DELETE FROM `areatrigger` WHERE `entry` IN (11020, 11021);

-- areatrigger_teleport: 2 rows out, 0 rows back
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (11020, 11021);

-- creature: 468 rows out, 0 rows back
DELETE FROM `creature` WHERE `guid` IN (6060901, 6060902, 6060903, 6060904, 6060905, 6060906, 6060907, 6060908, 6060909, 6060910, 6060911, 6060912, 6060913, 6060916, 6060919, 6060921, 6060923, 6060924, 6060925, 6060926, 6060928, 6060929, 6060931, 6060932, 6060933, 6060934, 6060935, 6060936, 6060937, 6060938, 6060939, 6060940, 6060941, 6060944, 6060945, 6060946, 6060948, 6060949, 6060952, 6060954, 6060955, 6060958, 6060959, 6060961, 6060967, 6060978, 6060985, 6060986, 6060989, 6060991, 6060994, 6061003, 6061005, 6061006, 6061009, 6061010, 6061012, 6061014, 6061016, 6061020, 6061021, 6061024, 6061027, 6061029, 6061033, 6061034, 6061035, 6061036, 6061039, 6061043, 6061046, 6061047, 6061049, 6061053, 6061054, 6061056, 6061059, 6061061, 6061063, 6061065, 6061068, 6061071, 6061078, 6061082, 6061086, 6061089, 6061092, 6061093, 6061094, 6061097, 6061098, 6061099, 6061100, 6061101, 6061104, 6061106, 6061108, 6061110, 6061111, 6061114, 6061116, 6061117, 6061118, 6061119, 6061120, 6061121, 6061123, 6061124, 6061125, 6061126, 6061127, 6061128, 6061129, 6061130, 6061131, 6061133, 6061134, 6061135, 6061138, 6061140, 6061141, 6061142, 6061143, 6061144, 6061145, 6061147, 6061149, 6061151, 6061152, 6061153, 6061155, 6061160, 6061161, 6061163, 6061188, 6061189, 6061192, 6061193, 6061194, 6061195, 6061196, 6061197, 6061198, 6061199, 6061200, 6061201, 6061202, 6061203, 6061204, 6061205, 6061206, 6061207, 6061209, 6061210, 6061211, 6061212, 6061214, 6061215, 6061216, 6061217, 6061218, 6061219, 6061220, 6061221, 6061223, 6061225, 6061226, 6061227, 6061229, 6061230, 6061232, 6061235, 6061238, 6061240, 6061242, 6061243, 6061244, 6061245, 6061246, 6061247, 6061249, 6061251, 6061252, 6061253, 6061254, 6061255, 6061256, 6061258, 6061259, 6061261, 6061262, 6061263, 6061268, 6061269, 6061270, 6061271, 6061272, 6061273, 6061274, 6061275)
    AND `id` IN (45396, 115767, 115844, 116407, 116689, 116691, 117123, 117154, 118374, 118518, 118523, 119723, 119768, 120182, 120191, 120194, 120196, 120201, 120463, 120473, 120477, 120482, 120516, 120697, 120720, 120721, 120784, 120789, 120996, 121004, 121011, 121023, 121024, 121028, 121030, 121105, 121184, 121190, 121399, 121400, 121473, 121496, 121630, 122850, 122851);
DELETE FROM `creature` WHERE `guid` IN (6061276, 6061277, 6061278, 6061279, 6061280, 6061281, 6061283, 6061284, 6061285, 6061287, 6061288, 6061291, 6061292, 6061293, 6061294, 6061295, 6061296, 6061298, 6061299, 6061302, 6061303, 6061304, 6061306, 6061308, 6061309, 6061310, 6061312, 6061313, 6061314, 6061315, 6061316, 6061317, 6061318, 6061319, 6061320, 6061321, 6061322, 6061323, 6061324, 6061325, 6061326, 6061327, 6061328, 6061329, 6061330, 6061331, 6061332, 6061333, 6061334, 6061335, 6061336, 6061337, 6061338, 6061339, 6061340, 6061341, 6061342, 6061343, 6061344, 6061345, 6061346, 6061347, 6061348, 6061349, 6061350, 6061351, 6061352, 6061353, 6061354, 6061355, 6061356, 6061357, 6061358, 6061359, 6061360, 6061361, 6061362, 6061363, 6061364, 6061365, 6061366, 6061367, 6061368, 6061369, 6061370, 6061371, 6061372, 6061373, 6061374, 6061376, 6061377, 6061378, 6061380, 6061381, 6061382, 6061384, 6061385, 6061386, 6061388, 6061389, 6061390, 6061391, 6061392, 6061394, 6061396, 6061398, 6061399, 6061401, 6061405, 6061409, 6061410, 6061411, 6061412, 6061413, 6061414, 6061417, 6061418, 6061419, 6061420, 6061421, 6061422, 6061423, 6061424, 6061425, 6061426, 6061427, 6061428, 6061429, 6061430, 6061431, 6061432, 6061433, 6061434, 6061435, 6061436, 6061437, 6061438, 6061439, 6061440, 6061441, 6061442, 6061443, 6061444, 6061445, 6061446, 6061447, 6061448, 6061449, 6061450, 6061451, 6061452, 6061453, 6061454, 6061455, 6061456, 6061457, 6061458, 6061459, 6061460, 6061461, 6061462, 6061463, 6061464, 6061465, 6061484, 6061485, 6061486, 6061487, 6061488, 6061489, 6061490, 6061491, 6061496, 6061497, 6061499, 6061502, 6061503, 6061505, 6061506, 6061507, 6061508, 6061512, 6061516, 6061520, 6061521, 6061522, 6061523, 6061524, 6061525, 6061526, 6061527, 6061528, 6061530, 6061531, 6061532, 6061534, 6061535, 6061536, 6061537, 6061684)
    AND `id` IN (45396, 116939, 117279, 118289, 118460, 118462, 118701, 119726, 119728, 119729, 119730, 119768, 119777, 120153, 120158, 120182, 120188, 120191, 120194, 120196, 120201, 120240, 120449, 120697, 120720, 120721, 120808, 120851, 120867, 120988, 121110, 121111, 121494, 121495, 121498, 121790, 122847, 122850, 122851);
DELETE FROM `creature` WHERE `guid` IN (6061685, 6061686, 6061687, 6061688, 6061689, 6061690, 6061691, 6061692, 6061693, 6061694, 6061695, 6061696, 6061697, 6061698, 6061699, 6061700, 6061701, 6061702, 6061703, 6061704, 6061705, 6061706, 6061707, 6061708, 6061712, 6061713, 6061714, 6061721, 6061722, 6061723, 6061730, 6061737, 6061744, 6061745, 6061746, 6061747, 6061767, 6061771, 6061773, 6063872, 6064124, 6064125, 6064126, 6064127, 6064128, 6064129, 6064173, 6064232, 6064233, 6064234, 6064235, 6064236, 6064237, 6064238, 6064239, 6064240, 6064241, 6064242, 6064243, 6064244, 6064245, 6064246, 6064247, 6064248, 6064249, 6064250, 6064251, 6064252)
    AND `id` IN (117269, 117769, 117776, 117782, 118930, 120021, 120719, 121003, 121047, 121790, 124598);

-- creature_addon: 376 rows out, 0 rows back
DELETE FROM `creature_addon` WHERE `guid` IN (6060902, 6060904, 6060905, 6060907, 6060908, 6060909, 6060911, 6060912, 6060913, 6060916, 6060925, 6060926, 6060928, 6060931, 6060932, 6060936, 6060937, 6060938, 6060939, 6060945, 6060946, 6060948, 6060949, 6060952, 6060955, 6060958, 6060959, 6060967, 6060978, 6060985, 6060986, 6060989, 6060991, 6060994, 6061003, 6061005, 6061006, 6061009, 6061010, 6061012, 6061014, 6061016, 6061020, 6061021, 6061024, 6061027, 6061029, 6061034, 6061035, 6061036, 6061039, 6061043, 6061046, 6061047, 6061049, 6061054, 6061056, 6061059, 6061063, 6061065, 6061071, 6061078, 6061082, 6061086, 6061089, 6061092, 6061094, 6061098, 6061099, 6061104, 6061106, 6061108, 6061110, 6061111, 6061116, 6061117, 6061118, 6061119, 6061120, 6061121, 6061123, 6061124, 6061125, 6061126, 6061127, 6061128, 6061129, 6061130, 6061131, 6061133, 6061134, 6061135, 6061138, 6061140, 6061141, 6061142, 6061143, 6061144, 6061145, 6061147, 6061149, 6061151, 6061152, 6061153, 6061155, 6061160, 6061161, 6061163, 6061188, 6061189, 6061193, 6061195, 6061198, 6061199, 6061200, 6061201, 6061202, 6061203, 6061204, 6061205, 6061206, 6061207, 6061209, 6061210, 6061211, 6061212, 6061214, 6061215, 6061216, 6061217, 6061218, 6061219, 6061220, 6061221, 6061223, 6061225, 6061226, 6061227, 6061229, 6061230, 6061232, 6061235, 6061238, 6061240, 6061242, 6061243, 6061244, 6061245, 6061246, 6061247, 6061249, 6061251, 6061252, 6061253, 6061254, 6061255, 6061256, 6061258, 6061259, 6061261, 6061262, 6061263, 6061268, 6061269, 6061270, 6061271, 6061272, 6061273, 6061274, 6061275, 6061276, 6061277, 6061278, 6061279, 6061280, 6061281, 6061283, 6061284, 6061285, 6061287, 6061288, 6061291, 6061292, 6061293, 6061294, 6061295, 6061296, 6061298, 6061299, 6061302, 6061303, 6061304, 6061306, 6061308, 6061309, 6061310, 6061312, 6061313, 6061314, 6061315);
DELETE FROM `creature_addon` WHERE `guid` IN (6061316, 6061317, 6061318, 6061319, 6061320, 6061321, 6061322, 6061323, 6061324, 6061325, 6061326, 6061327, 6061328, 6061329, 6061330, 6061331, 6061332, 6061333, 6061334, 6061335, 6061336, 6061337, 6061338, 6061339, 6061340, 6061341, 6061342, 6061343, 6061344, 6061345, 6061346, 6061347, 6061348, 6061349, 6061350, 6061351, 6061352, 6061353, 6061354, 6061355, 6061356, 6061357, 6061358, 6061359, 6061360, 6061361, 6061362, 6061363, 6061365, 6061366, 6061368, 6061369, 6061373, 6061374, 6061376, 6061377, 6061378, 6061380, 6061381, 6061382, 6061384, 6061385, 6061386, 6061388, 6061389, 6061390, 6061391, 6061392, 6061394, 6061396, 6061398, 6061399, 6061401, 6061405, 6061409, 6061417, 6061418, 6061419, 6061420, 6061421, 6061422, 6061423, 6061424, 6061425, 6061426, 6061427, 6061428, 6061429, 6061430, 6061431, 6061432, 6061433, 6061434, 6061435, 6061436, 6061437, 6061438, 6061439, 6061440, 6061441, 6061442, 6061443, 6061444, 6061445, 6061446, 6061447, 6061448, 6061449, 6061450, 6061451, 6061452, 6061453, 6061454, 6061455, 6061456, 6061457, 6061458, 6061459, 6061460, 6061461, 6061462, 6061463, 6061464, 6061465, 6061484, 6061485, 6061486, 6061508, 6061527, 6061528, 6061530, 6061531, 6061532, 6061534, 6061535, 6061536, 6061537, 6061684, 6061685, 6061686, 6061687, 6061688, 6061689, 6061690, 6061691, 6061692, 6061693, 6061694, 6061695, 6061696, 6061698, 6061699, 6061700, 6061701, 6061702, 6061703, 6061704, 6061705, 6061706, 6061707, 6061708, 6061712, 6061713, 6061714, 6061721, 6061722, 6061723, 6061730, 6061737, 6061744, 6061745, 6061746, 6061747, 6061767, 6061771, 6061773);

-- creature_equip_template: 175 rows out, 0 rows back
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 115767 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 116569 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 116689 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 116939 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 117123 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 117154 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 117264 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 117596 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 117769 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 117782 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 118289 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 118374 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 118462 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 118518 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 118523 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 118715 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 118728 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 118729 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 119107 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 119206 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 119726 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 119728 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 119729 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 119730 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 120021 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 120182 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 120191 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 120194 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 120473 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 120482 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 120720 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 120721 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 120789 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 120851 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 120996 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 121004 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 121024 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 121030 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 121047 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 121184 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 121227 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 121400 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 121790 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 122850 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 122851 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 124598 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1515767 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1516569 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1516689 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1516939 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1517123 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1517154 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1517264 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1517596 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1517769 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1517782 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1518289 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1518374 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1518462 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1518518 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1518523 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1518715 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1518728 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1518729 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1519107 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1519206 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1519726 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1519728 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1519729 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1519730 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1520021 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1520182 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1520191 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1520194 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1520473 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1520482 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1520720 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1520721 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1520789 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1520851 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1521004 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1521030 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1521047 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1521227 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1521400 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1521790 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1522850 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1522851 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1524598 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1615767 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1616569 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1616689 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1616939 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1617123 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1617154 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1617264 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1617596 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1617769 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1617782 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1618289 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1618374 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1618462 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1618518 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1618523 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1618715 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1618728 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1618729 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1619107 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1619206 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1619726 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1619728 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1619729 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1619730 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1620021 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1620182 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1620191 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1620194 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1620473 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1620482 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1620720 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1620721 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1620789 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1620851 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1621004 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1621030 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1621047 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1621227 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1621400 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1621790 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1622850 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1622851 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1624598 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1715767 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1716569 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1716689 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1716939 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1717123 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1717154 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1717264 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1717596 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1717769 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1717782 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1718289 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1718374 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1718462 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1718518 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1718523 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1718715 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1718728 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1718729 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1719107 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1719206 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1719726 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1719728 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1719729 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1719730 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1720021 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1720182 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1720191 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1720194 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1720473 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1720482 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1720720 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1720721 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1720789 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1720851 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1721004 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1721030 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1721047 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1721227 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1721400 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1721790 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1722850 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1722851 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1724598 AND `ID` IN (1);

-- creature_loot_template: 284 rows out, 0 rows back
DELETE FROM `creature_loot_template` WHERE `Entry` = 115767 AND `Item` = 143643 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115767 AND `Item` = 470304 AND `Reference` = 470304 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115844 AND `Item` = 470300 AND `Reference` = 470300 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116407 AND `Item` = 470302 AND `Reference` = 470302 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116689 AND `Item` = 470301 AND `Reference` = 470301 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116939 AND `Item` = 470307 AND `Reference` = 470307 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117123 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117123 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117123 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117154 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117154 AND `Item` = 138001 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117154 AND `Item` = 138003 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117154 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117154 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117154 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117769 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117769 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117769 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117769 AND `Item` = 138991 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117769 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117769 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117769 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117776 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117776 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117776 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117776 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117776 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117776 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117782 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117782 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117782 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117782 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117782 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117782 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118289 AND `Item` = 470306 AND `Reference` = 470306 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118523 AND `Item` = 470303 AND `Reference` = 470303 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118930 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118930 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118930 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118930 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118930 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118930 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119072 AND `Item` = 470305 AND `Reference` = 470305 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120021 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120021 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120021 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120153 AND `Item` = 132216 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120153 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120153 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120153 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120153 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120153 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120158 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120158 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120158 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120158 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120158 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120182 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120182 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120182 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120182 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120182 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120182 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120188 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120188 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120188 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120188 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120191 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120191 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120191 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120191 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120191 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120191 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120194 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120194 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120194 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120194 AND `Item` = 138001 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120194 AND `Item` = 141918 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120194 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120194 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120194 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120201 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120201 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120201 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120201 AND `Item` = 132229 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120201 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120201 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120201 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120449 AND `Item` = 132216 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120449 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120449 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120449 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120449 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120449 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120463 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120463 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120463 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120463 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120463 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120463 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120473 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120473 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120473 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120473 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120477 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120477 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120477 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120477 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120477 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120477 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120477 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120482 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120482 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120482 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120482 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120516 AND `Item` = 138001 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120516 AND `Item` = 138007 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120516 AND `Item` = 141919 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120516 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120516 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120516 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120697 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120697 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120697 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120697 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120697 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120697 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120719 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120719 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120719 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120719 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120719 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120719 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120720 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120720 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120720 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120720 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120720 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120720 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120721 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120721 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120721 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120721 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120721 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120721 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120777 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120777 AND `Item` = 132213 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120777 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120777 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120777 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120777 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120789 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120789 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120789 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120789 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120789 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120789 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120808 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120808 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120808 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120808 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120808 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120808 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120851 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120851 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120851 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120851 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120851 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120851 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120867 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120867 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120867 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120996 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120996 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120996 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121003 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121003 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121003 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121003 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121003 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121003 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121004 AND `Item` = 138003 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121004 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121004 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121004 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121011 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121011 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121011 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121011 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121030 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121030 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121030 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121030 AND `Item` = 141918 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121030 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121030 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121030 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121047 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121047 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121047 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121184 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121184 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121184 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121399 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121399 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121399 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121399 AND `Item` = 138991 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121399 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121399 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121399 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121400 AND `Item` = 127925 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121400 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121400 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121400 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121400 AND `Item` = 137677 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121400 AND `Item` = 138991 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121400 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121400 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121400 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121473 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121473 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121473 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121473 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121473 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121473 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121498 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121498 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121498 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121790 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121790 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121790 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121790 AND `Item` = 132749 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121790 AND `Item` = 137677 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121790 AND `Item` = 138991 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121790 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121790 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121790 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122847 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122847 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122847 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122847 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122847 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122847 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122850 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122850 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122850 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122850 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122850 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122850 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122851 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122851 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122851 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122851 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122851 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122851 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124598 AND `Item` = 470349 AND `Reference` = 470349 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124598 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124598 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1515767 AND `Item` = 143643 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1515767 AND `Item` = 470304 AND `Reference` = 470304 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1515844 AND `Item` = 470300 AND `Reference` = 470300 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1516407 AND `Item` = 470302 AND `Reference` = 470302 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1516689 AND `Item` = 470301 AND `Reference` = 470301 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1516939 AND `Item` = 470307 AND `Reference` = 470307 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1518289 AND `Item` = 470306 AND `Reference` = 470306 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1518523 AND `Item` = 470303 AND `Reference` = 470303 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1519072 AND `Item` = 470305 AND `Reference` = 470305 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1615767 AND `Item` = 143643 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1615767 AND `Item` = 470354 AND `Reference` = 470354 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1615844 AND `Item` = 470350 AND `Reference` = 470350 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1616407 AND `Item` = 470352 AND `Reference` = 470352 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1616689 AND `Item` = 470351 AND `Reference` = 470351 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1616939 AND `Item` = 470357 AND `Reference` = 470357 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1618289 AND `Item` = 470356 AND `Reference` = 470356 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1618523 AND `Item` = 470353 AND `Reference` = 470353 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1619072 AND `Item` = 470355 AND `Reference` = 470355 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1715767 AND `Item` = 143643 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1715767 AND `Item` = 470354 AND `Reference` = 470354 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1715844 AND `Item` = 470350 AND `Reference` = 470350 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1716407 AND `Item` = 470352 AND `Reference` = 470352 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1716689 AND `Item` = 470351 AND `Reference` = 470351 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1716939 AND `Item` = 470357 AND `Reference` = 470357 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1718289 AND `Item` = 470356 AND `Reference` = 470356 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1718523 AND `Item` = 470353 AND `Reference` = 470353 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1719072 AND `Item` = 470355 AND `Reference` = 470355 AND `GroupId` IN (0);

-- creature_model_info: 111 rows out, 0 rows back
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (32311, 35322, 51409, 55144, 55719, 61871, 63626, 63747, 63759, 64390, 64719, 65812, 65850, 65971, 65995, 66152, 67453, 68593, 68594, 68633, 68826, 68857, 69148, 69305, 70551, 73362, 74020, 74282, 74283, 74287, 74438, 74493, 74496, 74497, 74498, 74504, 74596, 74597, 74598, 74729, 74748, 74775, 74861, 74874, 74875, 74894, 74933, 74934, 74939, 74973, 75045, 75059, 75101, 75438, 75495, 75607, 75620, 75655, 75659, 75663, 75664, 75665, 75668, 75669, 75671, 75672, 75673, 75675, 75781, 75786, 75789, 75790, 75801, 75802, 75839, 75923, 75924, 75925, 75930, 75933, 75934, 75937, 75960, 75975, 76005, 76011, 76059, 76064, 76069, 76076, 76079, 76094, 76095, 76099, 76104, 76105, 76138, 76139, 76160, 76353, 76582, 889801, 889802, 889803, 889805, 889806, 889807, 889808, 889809, 889810, 889811);

-- creature_template: 360 rows out, 0 rows back
DELETE FROM `creature_template` WHERE `entry` IN (115767, 115795, 115844, 115896, 115902, 116407, 116569, 116689, 116691, 116939, 116976, 117123, 117154, 117264, 117269, 117279, 117596, 117769, 117776, 117782, 118289, 118374, 118460, 118462, 118518, 118523, 118640, 118643, 118701, 118715, 118728, 118729, 118730, 118930, 119072, 119107, 119158, 119205, 119206, 119723, 119726, 119728, 119729, 119730, 120021, 120153, 120158, 120182, 120188, 120191, 120194, 120196, 120201, 120240, 120270, 120449, 120463, 120473, 120477, 120482, 120516, 120697, 120719, 120720, 120721, 120777, 120784, 120789, 120808, 120851, 120867, 120957, 120988, 120996, 121003, 121004, 121011, 121024, 121028, 121030, 121047, 121105, 121110, 121111, 121184, 121190, 121193, 121227, 121399, 121400, 121473, 121494, 121495, 121496, 121498, 121630, 121790, 122847, 122850, 122851, 124598, 124815, 1515767, 1515795, 1515844, 1515896, 1515902, 1516407, 1516569, 1516689, 1516691, 1516939, 1517123, 1517154, 1517264, 1517269, 1517596, 1517769, 1517776, 1517782, 1518289, 1518374, 1518460, 1518462, 1518518, 1518523, 1518640, 1518643, 1518701, 1518715, 1518728, 1518729, 1518730, 1518930, 1519072, 1519107, 1519158, 1519205, 1519206, 1519723, 1519726, 1519728, 1519729, 1519730, 1520021, 1520153, 1520158, 1520182, 1520188, 1520191, 1520194, 1520201, 1520270, 1520449, 1520463, 1520473, 1520477, 1520482, 1520516, 1520697, 1520719, 1520720, 1520721, 1520777, 1520789, 1520808, 1520851, 1520957, 1521003, 1521004, 1521011, 1521028, 1521030, 1521047, 1521105, 1521110, 1521111, 1521193, 1521227, 1521399, 1521400, 1521473, 1521498, 1521790, 1522847, 1522850, 1522851, 1524598, 1615767, 1615795, 1615844, 1615896, 1615902, 1616407, 1616569, 1616689, 1616691, 1616939, 1617123, 1617154);
DELETE FROM `creature_template` WHERE `entry` IN (1617264, 1617269, 1617596, 1617769, 1617776, 1617782, 1618289, 1618374, 1618460, 1618462, 1618518, 1618523, 1618640, 1618643, 1618701, 1618715, 1618728, 1618729, 1618730, 1618930, 1619072, 1619107, 1619158, 1619205, 1619206, 1619723, 1619726, 1619728, 1619729, 1619730, 1620021, 1620153, 1620158, 1620182, 1620188, 1620191, 1620194, 1620201, 1620270, 1620449, 1620463, 1620473, 1620477, 1620482, 1620516, 1620697, 1620719, 1620720, 1620721, 1620777, 1620789, 1620808, 1620851, 1620957, 1621003, 1621004, 1621011, 1621028, 1621030, 1621047, 1621105, 1621110, 1621111, 1621193, 1621227, 1621399, 1621400, 1621473, 1621498, 1621790, 1622847, 1622850, 1622851, 1624598, 1715767, 1715795, 1715844, 1715896, 1715902, 1716407, 1716569, 1716689, 1716691, 1716939, 1717123, 1717154, 1717264, 1717269, 1717596, 1717769, 1717776, 1717782, 1718289, 1718374, 1718460, 1718462, 1718518, 1718523, 1718640, 1718643, 1718701, 1718715, 1718728, 1718729, 1718730, 1718930, 1719072, 1719107, 1719158, 1719205, 1719206, 1719723, 1719726, 1719728, 1719729, 1719730, 1720021, 1720153, 1720158, 1720182, 1720188, 1720191, 1720194, 1720201, 1720270, 1720449, 1720463, 1720473, 1720477, 1720482, 1720516, 1720697, 1720719, 1720720, 1720721, 1720777, 1720789, 1720808, 1720851, 1720957, 1721003, 1721004, 1721011, 1721028, 1721030, 1721047, 1721105, 1721110, 1721111, 1721193, 1721227, 1721399, 1721400, 1721473, 1721498, 1721790, 1722847, 1722850, 1722851, 1724598);

-- creature_template_addon: 302 rows out, 0 rows back
DELETE FROM `creature_template_addon` WHERE `entry` IN (115767, 115844, 116407, 116569, 116689, 116691, 116939, 117123, 117154, 117269, 117279, 117596, 117769, 117776, 117782, 118289, 118374, 118460, 118462, 118518, 118523, 118640, 118643, 118701, 118715, 118728, 118729, 118730, 118930, 119158, 119723, 119726, 119728, 119729, 119730, 120153, 120158, 120182, 120188, 120191, 120194, 120196, 120201, 120240, 120270, 120449, 120463, 120473, 120477, 120482, 120516, 120697, 120720, 120721, 120784, 120789, 120808, 120851, 120867, 120988, 120996, 121004, 121011, 121024, 121028, 121030, 121105, 121110, 121111, 121184, 121190, 121193, 121227, 121399, 121400, 121473, 121494, 121495, 121496, 121498, 121630, 121790, 122847, 122850, 122851, 124598, 1515767, 1515844, 1516407, 1516569, 1516689, 1516691, 1516939, 1517123, 1517154, 1517269, 1517596, 1517769, 1517776, 1517782, 1518289, 1518374, 1518460, 1518462, 1518518, 1518523, 1518640, 1518643, 1518701, 1518715, 1518728, 1518729, 1518730, 1518930, 1519158, 1519723, 1519726, 1519728, 1519729, 1519730, 1520153, 1520158, 1520182, 1520188, 1520191, 1520194, 1520201, 1520270, 1520449, 1520463, 1520473, 1520477, 1520482, 1520516, 1520697, 1520720, 1520721, 1520789, 1520808, 1520851, 1521004, 1521011, 1521028, 1521030, 1521105, 1521110, 1521111, 1521193, 1521227, 1521399, 1521400, 1521473, 1521498, 1521790, 1522847, 1522850, 1522851, 1524598, 1615767, 1615844, 1616407, 1616569, 1616689, 1616691, 1616939, 1617123, 1617154, 1617269, 1617596, 1617769, 1617776, 1617782, 1618289, 1618374, 1618460, 1618462, 1618518, 1618523, 1618640, 1618643, 1618701, 1618715, 1618728, 1618729, 1618730, 1618930, 1619158, 1619723, 1619726, 1619728, 1619729, 1619730, 1620153, 1620158, 1620182, 1620188, 1620191, 1620194, 1620201, 1620270);
DELETE FROM `creature_template_addon` WHERE `entry` IN (1620449, 1620463, 1620473, 1620477, 1620482, 1620516, 1620697, 1620720, 1620721, 1620789, 1620808, 1620851, 1621004, 1621011, 1621028, 1621030, 1621105, 1621110, 1621111, 1621193, 1621227, 1621399, 1621400, 1621473, 1621498, 1621790, 1622847, 1622850, 1622851, 1624598, 1715767, 1715844, 1716407, 1716569, 1716689, 1716691, 1716939, 1717123, 1717154, 1717269, 1717596, 1717769, 1717776, 1717782, 1718289, 1718374, 1718460, 1718462, 1718518, 1718523, 1718640, 1718643, 1718701, 1718715, 1718728, 1718729, 1718730, 1718930, 1719158, 1719723, 1719726, 1719728, 1719729, 1719730, 1720153, 1720158, 1720182, 1720188, 1720191, 1720194, 1720201, 1720270, 1720449, 1720463, 1720473, 1720477, 1720482, 1720516, 1720697, 1720720, 1720721, 1720789, 1720808, 1720851, 1721004, 1721011, 1721028, 1721030, 1721105, 1721110, 1721111, 1721193, 1721227, 1721399, 1721400, 1721473, 1721498, 1721790, 1722847, 1722850, 1722851, 1724598);

-- creature_template_model: 449 rows out, 0 rows back
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115767 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115795 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115844 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115896 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115902 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116407 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116569 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116689 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116691 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116939 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116976 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 117123 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 117154 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 117264 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 117269 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 117279 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 117596 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 117769 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 117776 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 117782 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118289 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118374 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118460 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118462 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118518 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118523 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118640 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118643 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118701 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118715 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118728 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118729 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118730 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118930 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119072 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119107 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119158 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119205 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119206 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119723 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119726 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119728 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119729 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119730 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120021 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120153 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120158 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120182 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120188 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120191 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120194 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120196 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120201 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120240 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120270 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120449 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120463 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120473 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120477 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120482 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120516 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120697 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120719 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120720 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120721 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120777 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120784 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120789 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120808 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120851 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120867 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120957 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120988 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120996 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121003 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121004 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121011 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121024 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121028 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121030 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121047 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121105 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121110 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121111 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121184 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121190 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121193 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121227 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121399 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121400 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121473 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121494 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121495 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121496 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121498 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121630 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121790 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122847 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122850 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122851 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124598 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124815 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1515767 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1515795 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1515844 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1515896 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1515902 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1516407 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1516569 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1516689 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1516691 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1516939 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1517123 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1517154 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1517264 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1517269 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1517596 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1517769 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1517776 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1517782 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1518289 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1518374 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1518460 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1518462 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1518518 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1518523 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1518640 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1518643 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1518701 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1518715 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1518728 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1518729 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1518730 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1518930 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1519072 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1519107 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1519158 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1519205 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1519206 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1519723 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1519726 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1519728 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1519729 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1519730 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520021 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520153 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520158 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520182 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520188 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520191 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520194 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520201 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520270 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520449 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520463 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520473 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520477 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520482 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520516 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520697 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520719 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520720 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520721 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520777 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520789 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520808 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520851 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520957 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1521003 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1521004 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1521011 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1521028 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1521030 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1521047 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1521105 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1521110 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1521111 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1521193 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1521227 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1521399 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1521400 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1521473 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1521498 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1521790 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522847 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522850 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522851 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1524598 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1615767 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1615795 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1615844 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1615896 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1615902 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1616407 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1616569 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1616689 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1616691 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1616939 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1617123 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1617154 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1617264 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1617269 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1617596 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1617769 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1617776 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1617782 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1618289 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1618374 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1618460 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1618462 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1618518 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1618523 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1618640 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1618643 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1618701 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1618715 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1618728 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1618729 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1618730 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1618930 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1619072 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1619107 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1619158 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1619205 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1619206 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1619723 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1619726 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1619728 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1619729 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1619730 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620021 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620153 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620158 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620182 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620188 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620191 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620194 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620201 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620270 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620449 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620463 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620473 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620477 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620482 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620516 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620697 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620719 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620720 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620721 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620777 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620789 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620808 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620851 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1620957 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1621003 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1621004 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1621011 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1621028 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1621030 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1621047 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1621105 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1621110 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1621111 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1621193 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1621227 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1621399 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1621400 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1621473 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1621498 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1621790 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622847 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622850 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622851 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1624598 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1715767 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1715795 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1715844 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1715896 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1715902 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1716407 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1716569 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1716689 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1716691 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1716939 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1717123 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1717154 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1717264 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1717269 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1717596 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1717769 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1717776 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1717782 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1718289 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1718374 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1718460 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1718462 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1718518 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1718523 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1718640 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1718643 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1718701 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1718715 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1718728 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1718729 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1718730 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1718930 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1719072 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1719107 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1719158 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1719205 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1719206 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1719723 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1719726 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1719728 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1719729 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1719730 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720021 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720153 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720158 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720182 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720188 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720191 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720194 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720201 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720270 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720449 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720463 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720473 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720477 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720482 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720516 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720697 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720719 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720720 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720721 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720777 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720789 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720808 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720851 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1720957 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1721003 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1721004 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1721011 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1721028 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1721030 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1721047 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1721105 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1721110 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1721111 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1721193 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1721227 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1721399 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1721400 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1721473 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1721498 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1721790 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722847 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722850 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722851 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1724598 AND `Idx` IN (0);

-- creature_template_movement: 28 rows out, 0 rows back
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (116939, 120196, 120449, 120516, 120851, 120988, 121105, 121111, 121496, 121630, 1516939, 1520449, 1520516, 1520851, 1521105, 1521111, 1616939, 1620449, 1620516, 1620851, 1621105, 1621111, 1716939, 1720449, 1720516, 1720851, 1721105, 1721111);

-- creature_text: 126 rows out, 0 rows back
DELETE FROM `creature_text` WHERE `CreatureID` = 115767 AND `GroupID` = 0 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 115767 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 115767 AND `GroupID` = 10 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 115767 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115767 AND `GroupID` = 3 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 115767 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115767 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115767 AND `GroupID` = 6 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 115767 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115767 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115767 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115844 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115844 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115844 AND `GroupID` = 10 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115844 AND `GroupID` = 11 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115844 AND `GroupID` = 12 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115844 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115844 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115844 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115844 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115844 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115844 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115844 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115844 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 116407 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 116407 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 116407 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 116407 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 116689 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 116689 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 116691 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 116691 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 116939 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 116939 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 116939 AND `GroupID` = 2 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 116939 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 116939 AND `GroupID` = 4 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 116939 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 116939 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 116939 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 116939 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 117264 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 117264 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 117269 AND `GroupID` = 0 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 117269 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 117269 AND `GroupID` = 10 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 117269 AND `GroupID` = 11 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 117269 AND `GroupID` = 12 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 117269 AND `GroupID` = 13 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 117269 AND `GroupID` = 14 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 117269 AND `GroupID` = 15 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 117269 AND `GroupID` = 16 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 117269 AND `GroupID` = 17 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 117269 AND `GroupID` = 18 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 117269 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 117269 AND `GroupID` = 3 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 117269 AND `GroupID` = 4 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 117269 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 117269 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 117269 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 117269 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 117269 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 117596 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118289 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118289 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118289 AND `GroupID` = 2 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 118289 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118289 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118289 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118289 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118374 AND `GroupID` = 0 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 118374 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118374 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118460 AND `GroupID` = 0 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 118460 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118462 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118462 AND `GroupID` = 1 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 118462 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118462 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118462 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118462 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118518 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118518 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118518 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118518 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118523 AND `GroupID` = 0 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 118523 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 119072 AND `GroupID` = 0 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 119072 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 119158 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 119726 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 119726 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 120988 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 121184 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 121184 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 121184 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 121190 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 121227 AND `GroupID` = 0 AND `ID` IN (0);

-- dc_vault_raid_item_level: 4 rows out, 0 rows back
DELETE FROM `dc_vault_raid_item_level` WHERE `map_id` = 1676 AND `difficulty` IN (0, 1, 2, 3);

-- dungeon_access_template: 4 rows out, 0 rows back
DELETE FROM `dungeon_access_template` WHERE `id` IN (298, 299, 300, 301);

-- game_graveyard: 1 rows out, 0 rows back
DELETE FROM `game_graveyard` WHERE `ID` IN (5890);

-- game_tele: 2 rows out, 0 rows back
DELETE FROM `game_tele` WHERE `id` IN (10993, 10994);

-- gameobject: 56 rows out, 0 rows back
DELETE FROM `gameobject` WHERE `guid` IN (6060001, 6060901, 6060902, 6060903, 6060904, 6060905, 6060906, 6060907, 6060908, 6060909, 6060910, 6060911, 6060912, 6060913, 6060914, 6060915, 6060916, 6060917, 6060918, 6060919, 6060920, 6060921, 6060922, 6060923, 6060924, 6060925, 6060928, 6060929, 6060930, 6060934, 6060935, 6060936, 6060937, 6060938, 6060940, 6060941, 6060942, 6060943, 6060965, 6060967, 6060972, 6060973, 6060974, 6060975, 6060976, 6060977, 6060978, 6060979, 6060980, 6060981, 6060982, 6060983, 6060984, 6060986, 6063683, 6063684)
    AND `id` IN (253126, 253130, 268364, 268365, 268366, 268514, 268579, 268580, 268748, 268749, 268750, 268751, 268752, 268819, 269045, 269120, 269164, 269192, 269255, 269261, 269262, 269779, 269780, 269781, 269782, 269783, 269784, 269785, 269786, 269787, 269788, 269789, 269790, 269791, 269792, 269793, 269794, 269795, 269838, 269839, 269840, 269841, 269842, 269973, 269974, 269975, 269976, 269987, 269988, 270940, 271126, 271127, 272384, 272385, 272386, 272802);

-- gameobject_loot_template: 4 rows out, 0 rows back
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 1671099 AND `Item` IN (470308);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 1771099 AND `Item` IN (470358);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 1871099 AND `Item` IN (470358);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 271099 AND `Item` IN (470308);

-- gameobject_template: 60 rows out, 0 rows back
DELETE FROM `gameobject_template` WHERE `entry` IN (253126, 253130, 268364, 268365, 268366, 268514, 268579, 268580, 268748, 268749, 268750, 268751, 268752, 268819, 269045, 269120, 269164, 269192, 269255, 269261, 269262, 269779, 269780, 269781, 269782, 269783, 269784, 269785, 269786, 269787, 269788, 269789, 269790, 269791, 269792, 269793, 269794, 269795, 269838, 269839, 269840, 269841, 269842, 269973, 269974, 269975, 269976, 269987, 269988, 270940, 271099, 271126, 271127, 272384, 272385, 272386, 272802, 1671099, 1771099, 1871099);

-- gameobject_template_addon: 52 rows out, 0 rows back
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (253126, 253130, 268364, 268365, 268366, 268514, 268579, 268580, 268748, 268749, 268750, 268751, 268752, 268819, 269045, 269120, 269164, 269192, 269255, 269261, 269262, 269779, 269780, 269781, 269782, 269783, 269784, 269785, 269786, 269787, 269788, 269789, 269790, 269791, 269792, 269793, 269794, 269795, 269838, 269839, 269842, 269973, 269974, 269975, 269976, 269987, 269988, 270940, 272384, 272385, 272386, 272802);

-- gossip_menu: 1 rows out, 0 rows back
DELETE FROM `gossip_menu` WHERE `MenuID` = 21233 AND `TextID` IN (32215);

-- gossip_menu_option: 1 rows out, 0 rows back
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 21233 AND `OptionID` IN (0);

-- graveyard_zone: 1 rows out, 0 rows back
DELETE FROM `graveyard_zone` WHERE `ID` = 5890 AND `GhostZone` IN (8524);

-- instance_encounters: 36 rows out, 0 rows back
DELETE FROM `instance_encounters` WHERE `entry` IN (3640, 3641, 3642, 3643, 3644, 3645, 3646, 3647, 3648, 3649, 3650, 3651, 3652, 3653, 3654, 3655, 3656, 3657, 3658, 3659, 3660, 3661, 3662, 3663, 3664, 3665, 3666, 3667, 3668, 3669, 3670, 3671, 3672, 3673, 3674, 3675);

-- instance_template: 1 rows out, 0 rows back
DELETE FROM `instance_template` WHERE `map` IN (1676);

-- item_template: 452 rows out, 160 rows back
DELETE FROM `item_template` WHERE `entry` IN (140587, 143643, 146411, 146413, 146984, 146985, 146986, 146987, 146988, 146989, 146990, 146991, 146992, 146993, 146994, 146995, 146996, 146997, 146998, 146999, 147000, 147001, 147002, 147003, 147004, 147005, 147006, 147007, 147009, 147010, 147011, 147012, 147013, 147014, 147015, 147016, 147017, 147018, 147019, 147020, 147021, 147022, 147023, 147024, 147025, 147026, 147027, 147028, 147029, 147030, 147031, 147032, 147033, 147034, 147035, 147037, 147038, 147039, 147040, 147041, 147042, 147043, 147044, 147045, 147046, 147047, 147048, 147049, 147050, 147051, 147052, 147053, 147054, 147055, 147056, 147057, 147059, 147060, 147061, 147062, 147063, 147064, 147065, 147066, 147067, 147068, 147069, 147070, 147071, 147072, 147073, 147077, 147079, 147080, 147082, 147086, 147087, 147088, 147095, 147096, 147099, 147106, 147110, 147111, 147114, 147121, 147122, 147123, 147124, 147125, 147126, 147133, 147134, 147135, 147136, 147137, 147138, 147139, 147140, 147141, 147142, 147143, 147144, 147145, 147146, 147147, 147148, 147149, 147150, 147157, 147158, 147159, 147160, 147161, 147162, 147163, 147164, 147165, 147166, 147167, 147168, 147169, 147170, 147171, 147172, 147173, 147174, 147175, 147176, 147177, 147178, 147179, 147180, 147181, 147182, 147183, 147184, 147185, 147186, 147187, 147188, 147189, 147190, 147191, 147192, 147193, 147194, 147195, 147347, 147422, 147423, 147424, 147425, 147426, 147427, 147428, 147429, 151190, 458000, 458001, 458002, 458003, 458004, 458005, 458006, 458007, 458008, 458009, 458010, 458011, 458012, 458013, 458014, 458015, 458016, 458017, 458018, 458019, 458020, 458021);
DELETE FROM `item_template` WHERE `entry` IN (458022, 458023, 458024, 458025, 458026, 458027, 458028, 458029, 458030, 458031, 458032, 458033, 458034, 458035, 458036, 458037, 458038, 458039, 458040, 458041, 458042, 458043, 458044, 458045, 458046, 458047, 458048, 458049, 458050, 458051, 458052, 458053, 458054, 458055, 458056, 458057, 458058, 458059, 458060, 458061, 458062, 458063, 458064, 458065, 458066, 458067, 458068, 458069, 458070, 458071, 458072, 458073, 458074, 458075, 458076, 458077, 458078, 458079, 458080, 458081, 458082, 458083, 458084, 458085, 458086, 458087, 458088, 458089, 458090, 458091, 458092, 458093, 458094, 458095, 458096, 458097, 458098, 458099, 458100, 458101, 458102, 458103, 458104, 458105, 458106, 458107, 458108, 458109, 458110, 458111, 458112, 458113, 458114, 458115, 458116, 458117, 458118, 458119, 458120, 458121, 458122, 458123, 458124, 458125, 458126, 458127, 458128, 458129, 458130, 458131, 458132, 458133, 458134, 458135, 458136, 458137, 458138, 458139, 458140, 458141, 458142, 458143, 458144, 458145, 458146, 458147, 458148, 458149, 458150, 458151, 458152, 458153, 458154, 458155, 458156, 458157, 458158, 458159, 458160, 458161, 458162, 458163, 458164, 458165, 458166, 458167, 458168, 458169, 458170, 458171, 458172, 458173, 458174, 458175, 458176, 458177, 458178, 458179, 458180, 458181, 458182, 458183, 458184, 458185, 458186, 458187, 458188, 458189, 458190, 458191, 458192, 458193, 458194, 458195, 458196, 458197, 458198, 458199, 458200, 458201, 458202, 458203, 458204, 458205, 458206, 458207, 458208, 458209, 458210, 458211, 458212, 458213, 458214, 458215, 458216, 458217, 458218, 458219, 458220, 458221);
DELETE FROM `item_template` WHERE `entry` IN (458222, 458223, 458224, 458225, 458226, 458227, 458228, 458229, 458230, 458231, 458232, 458233, 458234, 458235, 458236, 458237, 458238, 458239, 458240, 458241, 458242, 458243, 458244, 458245, 458246, 458247, 458248, 458249, 458250, 458251, 458252, 458253, 458254, 458255, 458256, 458257, 458258, 458259, 458260, 458261, 458262, 458263, 458264, 458265, 458266, 458267, 458268, 458269, 458270, 458271, 458272, 458273, 458274, 458275, 458276, 458277, 458278, 458279, 458280, 458281, 458282, 458283, 458284, 458285, 458286, 458287, 458288, 458289, 458290, 458291, 458292, 458293, 458294, 458295, 458296, 458297, 458298, 458299, 458300, 458301, 458302, 458303, 458304, 458305, 458306, 458307, 458308, 458309, 458310, 458311, 458312, 458313, 458314, 458315, 458316, 458317, 458318, 458319, 458320, 458321, 458322, 458323, 458324, 458325, 458326, 458327, 458328, 458329, 458330, 458331, 458332, 458333, 458334, 458335, 458336, 458337, 458338, 458339, 458340, 458341, 458342, 458343, 458344, 458345, 458346, 458347, 458348, 458349, 458350, 458351, 458352, 458353, 458354, 458355, 458356, 458357, 458358, 458359, 458360, 458361, 458362, 458363, 458364, 458365, 458366, 458367, 458368, 458369, 458370, 458371, 458372, 458373, 458374, 458375, 458376, 458377, 458378, 458379, 458380, 458381, 458382, 458383, 458384, 458385, 458386, 458387, 458388, 458389, 458390, 458391, 458392, 458393, 458394, 458395, 458396, 458397, 458398, 458399, 458400, 458401, 458402, 458403, 458404, 458405, 458406, 458407, 458408, 458409, 458410, 458411, 458412, 458413, 458414, 458415, 458416, 458417, 458418, 458419, 458420, 458421);
DELETE FROM `item_template` WHERE `entry` IN (458422, 458423, 458424, 458425, 458426, 458427, 458428, 458429, 458430, 458431, 458432, 458433);
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `FlagsExtra`, `BuyCount`, `BuyPrice`, `SellPrice`, `InventoryType`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`, `RequiredSkill`, `RequiredSkillRank`, `requiredspell`, `requiredhonorrank`, `RequiredCityRank`, `RequiredReputationFaction`, `RequiredReputationRank`, `maxcount`, `stackable`, `ContainerSlots`, `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`, `stat_type3`, `stat_value3`, `stat_type4`, `stat_value4`, `stat_type5`, `stat_value5`, `stat_type6`, `stat_value6`, `stat_type7`, `stat_value7`, `stat_type8`, `stat_value8`, `stat_type9`, `stat_value9`, `stat_type10`, `stat_value10`, `ScalingStatDistribution`, `ScalingStatValue`, `dmg_min1`, `dmg_max1`, `dmg_type1`, `dmg_min2`, `dmg_max2`, `dmg_type2`, `armor`, `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`, `delay`, `ammo_type`, `RangedModRange`, `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellppmRate_1`, `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`, `spellid_2`, `spelltrigger_2`, `spellcharges_2`, `spellppmRate_2`, `spellcooldown_2`, `spellcategory_2`, `spellcategorycooldown_2`, `spellid_3`, `spelltrigger_3`, `spellcharges_3`, `spellppmRate_3`, `spellcooldown_3`, `spellcategory_3`, `spellcategorycooldown_3`, `spellid_4`, `spelltrigger_4`, `spellcharges_4`, `spellppmRate_4`, `spellcooldown_4`, `spellcategory_4`, `spellcategorycooldown_4`, `spellid_5`, `spelltrigger_5`, `spellcharges_5`, `spellppmRate_5`, `spellcooldown_5`, `spellcategory_5`, `spellcategorycooldown_5`, `bonding`, `description`, `PageText`, `LanguageID`, `PageMaterial`, `startquest`, `lockid`, `Material`, `sheath`, `RandomProperty`, `RandomSuffix`, `block`, `itemset`, `MaxDurability`, `area`, `Map`, `BagFamily`, `TotemCategory`, `socketColor_1`, `socketContent_1`, `socketColor_2`, `socketContent_2`, `socketColor_3`, `socketContent_3`, `socketBonus`, `GemProperties`, `RequiredDisenchantSkill`, `ArmorDamageModifier`, `duration`, `ItemLimitCategory`, `HolidayId`, `ScriptName`, `DisenchantID`, `FoodType`, `minMoneyLoot`, `maxMoneyLoot`, `flagsCustom`, `VerifiedBuild`) VALUES
(146984, 4, 1, -1, 'Cloak of Stifling Brimstone', 154355, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(146985, 4, 1, -1, 'Shroud of the Drowned Adherent', 156238, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(146986, 4, 1, -1, 'Emberscatter Treads', 158882, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(146987, 4, 1, -1, 'Slippers of Enduring Vigilance', 159488, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(146988, 4, 1, -1, 'Gloves of Furtive Oppression', 158884, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(146989, 4, 1, -1, 'Fel-Flecked Grips', 159489, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(146990, 4, 1, -1, 'Hundred-Fathom Veil', 161613, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(146991, 4, 1, -1, 'Blackened Mask of Disgrace', 161679, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(146992, 4, 1, -1, 'Legwraps of Fused Loathing', 158886, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(146993, 4, 1, -1, 'Leggings of Divine Portents', 159703, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(146994, 4, 1, -1, 'Robe of Aqueous Command', 161288, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(146995, 4, 1, -1, 'Soul Queen''s Ceremonial Robes', 161356, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(146996, 4, 1, -1, 'Mantle of Broken Spirits', 161612, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(146997, 4, 1, -1, 'Shoulderpads of Whispering Twilight', 158887, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(146998, 4, 1, -1, 'Braided Torture Lash', 159699, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(146999, 4, 1, -1, 'Strife-Riddled Cinch', 686185, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147000, 4, 1, -1, 'Ravenous Devotee''s Bracelets', 158888, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147001, 4, 1, -1, 'Oathbreaker''s Cuffs', 159493, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147002, 4, 0, -1, 'Charm of the Rising Tide', 9362646, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147003, 4, 0, -1, 'Barbaric Mindslaver', 8537021, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147004, 4, 0, -1, 'Sea Star of the Depthmother', 8133268, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147005, 4, 0, -1, 'Chalice of Moonlight', 8305294, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147006, 4, 0, -1, 'Archive of Faith', 9043741, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147007, 4, 0, -1, 'The Deceiver''s Grand Design', 8528948, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147009, 4, 0, -1, 'Infernal Cinders', 8840198, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147010, 4, 0, -1, 'Cradle of Anguish', 8328484, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147011, 4, 0, -1, 'Vial of Ceaseless Toxins', 8463902, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147012, 4, 0, -1, 'Umbral Moonglaives', 8132330, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147013, 4, 0, -1, 'String of Extracted Incisors', 9535071, 4, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147014, 4, 0, -1, 'Locket of Splintered Souls', 8133337, 4, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147015, 4, 0, -1, 'Engine of Eradication', 8526765, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147016, 4, 0, -1, 'Terror From Below', 8463487, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147017, 4, 0, -1, 'Tarnished Sentinel Medallion', 8237241, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147018, 4, 0, -1, 'Spectral Thurible', 9120352, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147019, 4, 0, -1, 'Tome of Unraveling Sanity', 9379227, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147020, 4, 0, -1, 'Scaled Band of Servitude', 9391752, 4, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147021, 4, 0, -1, 'Yathae''s Thumb Ring', 9408432, 4, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147022, 4, 0, -1, 'Feverish Carapace', 9526593, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147023, 4, 0, -1, 'Leviathan''s Hunger', 8236296, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147024, 4, 0, -1, 'Reliquary of the Damned', 8134547, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147025, 4, 0, -1, 'Recompiled Guardian Module', 8967515, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147026, 4, 0, -1, 'Shifting Cosmic Sliver', 8607851, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147027, 4, 2, -1, 'Spirebreaker Harness', 159640, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147028, 4, 2, -1, 'Hide of the Abyssal Behemoth', 159860, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147029, 4, 2, -1, 'Glacier Walkers', 159246, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147030, 4, 2, -1, 'Felscape Pathfinders', 159859, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147031, 4, 2, -1, 'Moonfire Stranglers', 159820, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147032, 4, 2, -1, 'Gloves of Wayward Compulsions', 159861, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147033, 4, 2, -1, 'Lunar-Wrath Headgear', 159980, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147034, 4, 2, -1, 'Shadow-Scarred Headcover', 159642, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147035, 4, 2, -1, 'Bonespur Studded Legwraps', 159822, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147037, 4, 2, -1, 'Dripping Arcfin Shoulderpads', 159644, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147038, 4, 2, -1, 'Wakening Horror Spaulders', 159250, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147039, 4, 2, -1, 'Cinch of Sizzling Flesh', 686175, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147040, 4, 2, -1, 'Etched Bone Waistband', 159818, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147041, 4, 2, -1, 'Sinew-Stitched Wristguards', 159865, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147042, 4, 2, -1, 'Bracers of Rippling Darkness', 159824, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147043, 4, 3, -1, 'Hauberk of Frozen Mist', 161698, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147044, 4, 3, -1, 'Soul-Rattle Ribcage', 161693, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147045, 4, 3, -1, 'Insulated Finpads', 159895, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147046, 4, 3, -1, 'Star-Stalker Treads', 159578, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147047, 4, 3, -1, 'Gauntlets of Spiteful Haunting', 159580, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147048, 4, 3, -1, 'Vicegrip of the Unrepentant', 159897, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147049, 4, 3, -1, 'Azure Squallshaper''s Helm', 159898, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147050, 4, 3, -1, 'Crown of Discarded Hope', 159581, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147051, 4, 3, -1, 'Flesh-Raking Leggings', 159582, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147052, 4, 3, -1, 'Legguards of Siphoned Power', 159899, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147053, 4, 3, -1, 'Pauldrons of the Gibbering Eye', 159583, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147054, 4, 3, -1, 'Mantle of Waning Radiance', 160778, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147055, 4, 3, -1, 'Belt of Screaming Slag', 159577, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147056, 4, 3, -1, 'Waistguard of Interminable Unity', 159894, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147057, 4, 3, -1, 'Pain-Singed Armguards', 159584, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147059, 4, 4, -1, 'Iron Ballast Sabatons', 158692, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147060, 4, 4, -1, 'Steadfast Purifier''s Warboots', 159527, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147061, 4, 4, -1, 'Dusk-Crusher Handguards', 164270, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147062, 4, 4, -1, 'Groundshatter Gauntlets', 158768, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147063, 4, 4, -1, 'Armet of the Rotten Mind', 160812, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147064, 4, 4, -1, 'Diadem of the Highborne', 161634, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147065, 4, 4, -1, 'Lava-Slough Legguards', 160001, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147066, 4, 4, -1, 'Greaves of Impure Midnight', 158695, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147067, 4, 4, -1, 'Wave-Hammered Breastplate', 158594, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147068, 4, 4, -1, 'Cuirass of Blinding Dawn', 158698, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147069, 4, 4, -1, 'Shoulderplates of Crackling Flame', 161633, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147070, 4, 4, -1, 'Grave-Dredged Pauldrons', 160817, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147071, 4, 4, -1, 'Shiversleet Waistguard', 158600, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147072, 4, 4, -1, 'Soul-Render''s Greatbelt', 159996, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147073, 4, 4, -1, 'Bonemeal-Crusted Armplates', 160003, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147121, 4, 4, -1, 'Gravewarden Chestplate', 159998, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147122, 4, 1, -1, 'Gravewarden Cloak', 160679, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147123, 4, 4, -1, 'Gravewarden Handguards', 159999, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147124, 4, 4, -1, 'Gravewarden Visage', 160812, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147125, 4, 4, -1, 'Gravewarden Legplates', 160001, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147126, 4, 4, -1, 'Gravewarden Pauldrons', 160817, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147133, 4, 2, -1, 'Stormheart Tunic', 159816, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147134, 4, 1, -1, 'Stormheart Drape', 160589, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147135, 4, 2, -1, 'Stormheart Gloves', 159820, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147136, 4, 2, -1, 'Stormheart Headdress', 159821, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147137, 4, 2, -1, 'Stormheart Legguards', 159822, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147138, 4, 2, -1, 'Stormheart Mantle', 159823, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147139, 4, 3, -1, 'Wildstalker Chestguard', 161693, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147140, 4, 1, -1, 'Wildstalker Cape', 160367, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147141, 4, 3, -1, 'Wildstalker Gauntlets', 159580, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147142, 4, 3, -1, 'Wildstalker Helmet', 159581, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147143, 4, 3, -1, 'Wildstalker Leggings', 159582, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147144, 4, 3, -1, 'Wildstalker Spaulders', 159583, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147145, 4, 1, -1, 'Drape of the Arcane Tempest', 160617, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147146, 4, 1, -1, 'Gloves of the Arcane Tempest', 161606, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147147, 4, 1, -1, 'Crown of the Arcane Tempest', 159702, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147148, 4, 1, -1, 'Leggings of the Arcane Tempest', 159703, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147149, 4, 1, -1, 'Robes of the Arcane Tempest', 161288, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147150, 4, 1, -1, 'Mantle of the Arcane Tempest', 159704, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147157, 4, 4, -1, 'Radiant Lightbringer Breastplate', 158594, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147158, 4, 1, -1, 'Radiant Lightbringer Cape', 158662, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147159, 4, 4, -1, 'Radiant Lightbringer Gauntlets', 164270, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147160, 4, 4, -1, 'Radiant Lightbringer Crown', 161634, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147161, 4, 4, -1, 'Radiant Lightbringer Greaves', 161270, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147162, 4, 4, -1, 'Radiant Lightbringer Shoulderguards', 161633, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147163, 4, 1, -1, 'Shawl of Blind Absolution', 160542, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147164, 4, 1, -1, 'Gloves of Blind Absolution', 159489, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147165, 4, 1, -1, 'Hood of Blind Absolution', 161613, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147166, 4, 1, -1, 'Leggings of Blind Absolution', 655460, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147167, 4, 1, -1, 'Robes of Blind Absolution', 161356, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147168, 4, 1, -1, 'Mantle of Blind Absolution', 161612, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147169, 4, 2, -1, 'Fanged Slayer''s Chestguard', 159860, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147170, 4, 1, -1, 'Fanged Slayer''s Shroud', 160933, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147171, 4, 2, -1, 'Fanged Slayer''s Handguards', 159861, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147172, 4, 2, -1, 'Fanged Slayer''s Helm', 159980, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147173, 4, 2, -1, 'Fanged Slayer''s Legguards', 159863, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147174, 4, 2, -1, 'Fanged Slayer''s Shoulderpads', 159864, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147175, 4, 3, -1, 'Harness of the Skybreaker', 161698, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147176, 4, 1, -1, 'Drape of the Skybreaker', 160853, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147177, 4, 3, -1, 'Grips of the Skybreaker', 159897, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147178, 4, 3, -1, 'Helmet of the Skybreaker', 159898, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147179, 4, 3, -1, 'Legguards of the Skybreaker', 159899, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147180, 4, 3, -1, 'Pauldrons of the Skybreaker', 160778, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147181, 4, 1, -1, 'Diabolic Shroud', 159074, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147182, 4, 1, -1, 'Diabolic Gloves', 158884, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147183, 4, 1, -1, 'Diabolic Helm', 161679, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147184, 4, 1, -1, 'Diabolic Leggings', 158886, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147185, 4, 1, -1, 'Diabolic Robe', 158889, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147186, 4, 1, -1, 'Diabolic Mantle', 158887, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147187, 4, 4, -1, 'Titanic Onslaught Breastplate', 158698, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147188, 4, 1, -1, 'Titanic Onslaught Cloak', 158836, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147189, 4, 4, -1, 'Titanic Onslaught Handguards', 158768, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147190, 4, 4, -1, 'Titanic Onslaught Greathelm', 158694, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147191, 4, 4, -1, 'Titanic Onslaught Greaves', 158695, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147192, 4, 4, -1, 'Titanic Onslaught Pauldrons', 158702, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147193, 4, 1, -1, 'Cape of Mindless Fury', 158279, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147194, 4, 0, -1, 'Band of Rescinded Truths', 9391724, 4, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147195, 4, 0, -1, 'Seal of the Second Duumvirate', 8897037, 4, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147347, 4, 2, -1, 'Waistguard of Profane Duplicity', 159245, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147422, 4, 1, -1, 'Acolyte''s Abandoned Footwraps', 159700, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147423, 4, 1, -1, 'Sash of the Unredeemed', 159487, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147424, 4, 2, -1, 'Treads of Violent Intrusion', 159639, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147425, 4, 2, -1, 'Cord of Pilfered Rosaries', 160096, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147426, 4, 3, -1, 'Treads of Panicked Escape', 159578, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147427, 4, 3, -1, 'Pristine Moon-Wrought Clasp', 159894, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147428, 4, 4, -1, 'Spiked Terrorwake Greatboots', 159997, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(147429, 4, 4, -1, 'Girdle of the Crumbling Sanctum', 158691, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151190, 4, 0, -1, 'Specter of Betrayal', 8463286, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL);

-- lfg_dungeon_template: 2 rows out, 0 rows back
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1525, 1526);

-- npc_spellclick_spells: 16 rows out, 0 rows back
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 118701 AND `spell_id` IN (235590);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 121105 AND `spell_id` IN (190910);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 121110 AND `spell_id` IN (190910);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 121111 AND `spell_id` IN (190910);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1518701 AND `spell_id` IN (235590);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1521105 AND `spell_id` IN (190910);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1521110 AND `spell_id` IN (190910);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1521111 AND `spell_id` IN (190910);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1618701 AND `spell_id` IN (235590);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1621105 AND `spell_id` IN (190910);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1621110 AND `spell_id` IN (190910);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1621111 AND `spell_id` IN (190910);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1718701 AND `spell_id` IN (235590);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1721105 AND `spell_id` IN (190910);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1721110 AND `spell_id` IN (190910);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1721111 AND `spell_id` IN (190910);

-- npc_text: 1 rows out, 0 rows back
DELETE FROM `npc_text` WHERE `ID` IN (32215);

-- reference_loot_template: 573 rows out, 0 rows back
DELETE FROM `reference_loot_template` WHERE `Entry` = 470300 AND `Item` IN (146984, 146986, 146992, 147009, 147022, 147027, 147039, 147055, 147057, 147065, 147069, 458000, 458001, 458008, 458011, 458014, 458017, 458020, 458023, 458026, 458029, 458031);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470301 AND `Item` IN (146996, 146998, 147003, 147010, 147013, 147035, 147041, 147051, 147053, 147073, 147124, 147136, 147142, 147147, 147160, 147165, 147172, 147178, 147183, 147190, 458038, 458041, 458044, 458047, 458050, 458053, 458056, 458059, 458063, 458067, 458070, 458074, 458077, 458079);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470302 AND `Item` IN (146994, 147000, 147002, 147020, 147029, 147037, 147043, 147045, 147067, 147071, 147123, 147135, 147141, 147146, 147159, 147164, 147171, 147177, 147182, 147189, 458085, 458088, 458091, 458094, 458097, 458100, 458103, 458106, 458109, 458113, 458117, 458120, 458124, 458127, 458129);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470303 AND `Item` IN (146987, 146997, 147005, 147012, 147017, 147021, 147031, 147033, 147054, 147056, 147061, 147068, 458137, 458140, 458143, 458146, 458149, 458152, 458155, 458157);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470304 AND `Item` IN (146985, 146990, 147004, 147011, 147016, 147023, 147028, 147049, 147059, 147125, 147137, 147143, 147148, 147161, 147166, 147173, 147179, 147184, 147191, 458159, 458160, 458166, 458171, 458174, 458177, 458180, 458183, 458186, 458190, 458194, 458197, 458201, 458204, 458206);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470305 AND `Item` IN (146995, 147014, 147018, 147024, 147040, 147047, 147063, 147070, 147122, 147134, 147140, 147145, 147158, 147163, 147170, 147176, 147181, 147188, 458212, 458215, 458218, 458221, 458224, 458225, 458229, 458230, 458234, 458235, 458239, 458240, 458244, 458245, 458249, 458250, 458254, 458255, 458259, 458260, 458264, 458265, 458269, 458270, 458274, 458276);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470306 AND `Item` IN (146993, 146999, 147015, 147025, 147032, 147050, 147060, 147121, 147133, 147139, 147149, 147157, 147167, 147169, 147175, 147185, 147187, 147194, 458282, 458285, 458288, 458291, 458294, 458297, 458301, 458305, 458308, 458312, 458316, 458318);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470307 AND `Item` IN (146991, 147001, 147006, 147030, 147042, 147052, 147062, 147126, 147138, 147144, 147150, 147162, 147168, 147174, 147180, 147186, 147192, 147193, 458323, 458326, 458329, 458332, 458335, 458338, 458341, 458345, 458349, 458352, 458356, 458359, 458360, 458364, 458366);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470308 AND `Item` IN (146988, 147007, 147019, 147026, 147034, 147046, 147048, 147066, 147072, 147195, 147347, 151190, 458370, 458374, 458377, 458380, 458383, 458386, 458390, 458393, 458396, 458398, 458400, 458402);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470349 AND `Item` IN (146989, 147038, 147044, 147064, 147422, 147423, 147424, 147425, 147426, 147427, 147428, 147429, 458405, 458408, 458411, 458416, 458419, 458422, 458425, 458428, 458431);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470350 AND `Item` IN (458002, 458003, 458004, 458005, 458006, 458007, 458009, 458010, 458012, 458013, 458015, 458016, 458018, 458019, 458021, 458022, 458024, 458025, 458027, 458028, 458030, 458032);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470351 AND `Item` IN (458033, 458034, 458035, 458036, 458037, 458039, 458040, 458042, 458043, 458045, 458046, 458048, 458049, 458051, 458052, 458054, 458055, 458057, 458058, 458060, 458061, 458062, 458064, 458065, 458066, 458068, 458069, 458071, 458072, 458073, 458075, 458076, 458078, 458080);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470352 AND `Item` IN (458081, 458082, 458083, 458084, 458086, 458087, 458089, 458090, 458092, 458093, 458095, 458096, 458098, 458099, 458101, 458102, 458104, 458105, 458107, 458108, 458110, 458111, 458112, 458114, 458115, 458116, 458118, 458119, 458121, 458122, 458123, 458125, 458126, 458128, 458130);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470353 AND `Item` IN (458131, 458132, 458133, 458134, 458135, 458136, 458138, 458139, 458141, 458142, 458144, 458145, 458147, 458148, 458150, 458151, 458153, 458154, 458156, 458158);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470354 AND `Item` IN (458161, 458162, 458163, 458164, 458165, 458167, 458168, 458169, 458170, 458172, 458173, 458175, 458176, 458178, 458179, 458181, 458182, 458184, 458185, 458187, 458188, 458189, 458191, 458192, 458193, 458195, 458196, 458198, 458199, 458200, 458202, 458203, 458205, 458207);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470355 AND `Item` IN (458208, 458209, 458210, 458211, 458213, 458214, 458216, 458217, 458219, 458220, 458222, 458223, 458226, 458227, 458228, 458231, 458232, 458233, 458236, 458237, 458238, 458241, 458242, 458243, 458246, 458247, 458248, 458251, 458252, 458253, 458256, 458257, 458258, 458261, 458262, 458263, 458266, 458267, 458268, 458271, 458272, 458273, 458275, 458277);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470356 AND `Item` IN (458278, 458279, 458280, 458281, 458283, 458284, 458286, 458287, 458289, 458290, 458292, 458293, 458295, 458296, 458298, 458299, 458300, 458302, 458303, 458304, 458306, 458307, 458309, 458310, 458311, 458313, 458314, 458315, 458317, 458319);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470357 AND `Item` IN (458320, 458321, 458322, 458324, 458325, 458327, 458328, 458330, 458331, 458333, 458334, 458336, 458337, 458339, 458340, 458342, 458343, 458344, 458346, 458347, 458348, 458350, 458351, 458353, 458354, 458355, 458357, 458358, 458361, 458362, 458363, 458365, 458367);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470358 AND `Item` IN (458368, 458369, 458371, 458372, 458373, 458375, 458376, 458378, 458379, 458381, 458382, 458384, 458385, 458387, 458388, 458389, 458391, 458392, 458394, 458395, 458397, 458399, 458401, 458403);

-- smart_scripts: 68 rows out, 0 rows back
DELETE FROM `smart_scripts` WHERE `entryorguid` = 117123 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 117154 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 117154 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 117776 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 117776 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 117782 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118930 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120021 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120021 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120021 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120153 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120158 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120182 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120182 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120188 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120188 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120188 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120191 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120191 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120194 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120194 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120201 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120449 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120449 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120463 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120463 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120473 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120473 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120477 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120482 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120482 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120516 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120516 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120697 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120697 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120697 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120697 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120719 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120720 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120721 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120777 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120777 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120777 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120789 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120808 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120808 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120808 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120808 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120851 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120851 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120851 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121003 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121004 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121004 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121011 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121030 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121030 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121047 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121399 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121400 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121473 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121498 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122847 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122850 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122851 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122851 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 124815 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 124815 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);

-- spell_dbc: 562 rows out, 0 rows back
DELETE FROM `spell_dbc` WHERE `ID` IN (154441, 173746, 224001, 225635, 229231, 230139, 230143, 230201, 230214, 230227, 230273, 230276, 230345, 230348, 230358, 230360, 230362, 230384, 230855, 230920, 230950, 231363, 231395, 231729, 231754, 231770, 231854, 231998, 232061, 232174, 232192, 232249, 232519, 232722, 232732, 232746, 232754, 232756, 232757, 232827, 232884, 232886, 232905, 232913, 232916, 233021, 233024, 233050, 233055, 233062, 233078, 233081, 233104, 233263, 233264, 233272, 233274, 233283, 233284, 233371, 233423, 233426, 233429, 233430, 233431, 233435, 233441, 233444, 233520, 233526, 233530, 233556, 233739, 233856, 233894, 233961, 233983, 234015, 234016, 234057, 234059, 234062, 234128, 234129, 234179, 234180, 234264, 234295, 234310, 234331, 234332, 234621, 234664, 234668, 234809, 234891, 234896, 234917, 234995, 234996, 234998, 234999, 235028, 235058, 235059, 235113, 235117, 235120, 235125, 235138, 235213, 235214, 235222, 235230, 235236, 235240, 235253, 235267, 235268, 235270, 235271, 235534, 235538, 235554, 235555, 235569, 235572, 235573, 235582, 235590, 235597, 235620, 235630, 235664, 235732, 235889, 235890, 235924, 235927, 235933, 235956, 235968, 235969, 235989, 236011, 236072, 236075, 236115, 236131, 236135, 236142, 236158, 236241, 236305, 236306, 236324, 236329, 236357, 236361, 236378, 236381, 236432, 236433, 236442, 236449, 236459, 236464, 236480, 236494, 236507, 236513, 236515, 236518, 236519, 236528, 236529, 236541, 236542, 236544, 236547, 236548, 236550, 236555, 236563, 236564, 236567, 236568, 236571, 236573, 236577, 236596, 236598, 236600, 236603, 236604, 236678, 236684, 236694, 236697, 236710);
DELETE FROM `spell_dbc` WHERE `ID` IN (236711, 236712, 236726, 236772, 237339, 237561, 237570, 237630, 237632, 237633, 237666, 237782, 237994, 238018, 238028, 238244, 238316, 238335, 238408, 238430, 238442, 238455, 238459, 238475, 238502, 238503, 238505, 238570, 238577, 238579, 238999, 239006, 239007, 239058, 239112, 239130, 239132, 239155, 239207, 239212, 239216, 239256, 239264, 239267, 239287, 239358, 239379, 239383, 239386, 239401, 239418, 239439, 239482, 239635, 239638, 239666, 239668, 239672, 239739, 239741, 239742, 239745, 239750, 239781, 239785, 239808, 239810, 239833, 239843, 239852, 239907, 239915, 239923, 239928, 239932, 240020, 240066, 240130, 240154, 240169, 240171, 240262, 240274, 240526, 240528, 240539, 240540, 240577, 240580, 240592, 240594, 240599, 240604, 240611, 240690, 240700, 240704, 240705, 240735, 240759, 240766, 240822, 240825, 240827, 240832, 240834, 240851, 240897, 240908, 240910, 240911, 240915, 240916, 240917, 240918, 240970, 241005, 241008, 241009, 241027, 241043, 241057, 241105, 241108, 241116, 241118, 241168, 241170, 241171, 241172, 241173, 241174, 241175, 241186, 241193, 241204, 241219, 241233, 241234, 241237, 241238, 241240, 241243, 241263, 241265, 241285, 241305, 241306, 241309, 241310, 241311, 241312, 241343, 241345, 241346, 241360, 241374, 241379, 241509, 241511, 241564, 241566, 241576, 241577, 241624, 241634, 241635, 241636, 241645, 241702, 241721, 241768, 241905, 241983, 242017, 242032, 242494, 242898, 243149, 243262, 243289, 243292, 243293, 243295, 243298, 243299, 243300, 243408, 243982, 244081, 244834, 245332, 245509, 245611, 247403, 247781, 248812, 248911, 250500, 530201);
DELETE FROM `spell_dbc` WHERE `ID` IN (530276, 530345, 530348, 530362, 530920, 530950, 531363, 531395, 531854, 531998, 532174, 532732, 532754, 532827, 532913, 532916, 533021, 533062, 533263, 533264, 533283, 533371, 533426, 533435, 533444, 533520, 533856, 533983, 534015, 534059, 534062, 534129, 534180, 534264, 534310, 534621, 534896, 534998, 535028, 535058, 535113, 535120, 535125, 535138, 535214, 535222, 535236, 535253, 535569, 535572, 535573, 535620, 535933, 535956, 535968, 535989, 536011, 536075, 536135, 536158, 536241, 536361, 536432, 536459, 536464, 536480, 536494, 536507, 536513, 536515, 536519, 536528, 536541, 536542, 536544, 536547, 536563, 536564, 536567, 536568, 536603, 536604, 536697, 536712, 536772, 537630, 537632, 537633, 537782, 538028, 538408, 538442, 538455, 538502, 538503, 539006, 539007, 539058, 539132, 539155, 539212, 539216, 539264, 539287, 539358, 539401, 539439, 539666, 539668, 539742, 539745, 539781, 539810, 539843, 539852, 539923, 540169, 540262, 540539, 540577, 540592, 540604, 540611, 540759, 540766, 540908, 540916, 541043, 541105, 541116, 541170, 541172, 541173, 541175, 541193, 541233, 541234, 541237, 541265, 541305, 541310, 541311, 541312, 541343, 541345, 541346, 541379, 541509, 541511, 541566, 541624, 541634, 541702, 541721, 542017, 542494, 543289, 543298, 543300, 545509, 547403, 548911);

-- spelldifficulty_dbc: 163 rows out, 0 rows back
DELETE FROM `spelldifficulty_dbc` WHERE `ID` IN (230201, 230276, 230345, 230348, 230362, 230920, 230950, 231363, 231395, 231854, 231998, 232174, 232732, 232754, 232827, 232913, 232916, 233021, 233062, 233263, 233264, 233283, 233371, 233426, 233435, 233444, 233520, 233856, 233983, 234015, 234059, 234062, 234129, 234180, 234264, 234310, 234621, 234896, 234998, 235028, 235058, 235113, 235120, 235125, 235138, 235214, 235222, 235236, 235253, 235569, 235572, 235573, 235620, 235933, 235956, 235968, 235989, 236011, 236075, 236135, 236158, 236241, 236361, 236432, 236459, 236464, 236480, 236494, 236507, 236513, 236515, 236519, 236528, 236541, 236542, 236544, 236547, 236563, 236564, 236567, 236568, 236603, 236604, 236697, 236712, 236772, 237630, 237632, 237633, 237782, 238028, 238408, 238442, 238455, 238502, 238503, 239006, 239007, 239058, 239132, 239155, 239212, 239216, 239264, 239287, 239358, 239401, 239439, 239666, 239668, 239742, 239745, 239781, 239810, 239843, 239852, 239923, 240169, 240262, 240539, 240577, 240592, 240604, 240611, 240759, 240766, 240908, 240916, 241043, 241105, 241116, 241170, 241172, 241173, 241175, 241193, 241233, 241234, 241237, 241265, 241305, 241310, 241311, 241312, 241343, 241345, 241346, 241379, 241509, 241511, 241566, 241624, 241634, 241702, 241721, 242017, 242494, 243289, 243298, 243300, 245509, 247403, 248911);
