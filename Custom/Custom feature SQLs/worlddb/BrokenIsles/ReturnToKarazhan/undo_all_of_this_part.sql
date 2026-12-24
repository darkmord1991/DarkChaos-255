-- Undo of step 1 of the Broken Isles port (ReturnToKarazhan).
-- Made by BrokenIsles/tools/sim_stage.py from the live rows BEFORE the apply: make it again right before applying.
-- Rows the files add go, rows they change or remove come back.

-- areatrigger: 2 rows out, 0 rows back
DELETE FROM `areatrigger` WHERE `entry` IN (10900, 10901);

-- areatrigger_teleport: 2 rows out, 0 rows back
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (10900, 10901);

-- creature: 622 rows out, 0 rows back
DELETE FROM `creature` WHERE `guid` IN (6001922, 6003601, 6003602, 6003603, 6003604, 6003605, 6003606, 6003607, 6003608, 6003609, 6003610, 6003611, 6003612, 6003613, 6003615, 6003616, 6003617, 6003618, 6003619, 6003620, 6003621, 6003622, 6003623, 6003624, 6003625, 6003626, 6003627, 6003628, 6003629, 6003630, 6003631, 6003632, 6003633, 6003634, 6003635, 6003636, 6003637, 6003638, 6003639, 6003640, 6003641, 6003642, 6003643, 6003644, 6003645, 6003646, 6003647, 6003648, 6003649, 6003650, 6003651, 6003652, 6003653, 6003654, 6003655, 6003656, 6003657, 6003658, 6003659, 6003660, 6003661, 6003662, 6003663, 6003664, 6003665, 6003666, 6003667, 6003668, 6003669, 6003670, 6003671, 6003672, 6003673, 6003674, 6003675, 6003676, 6003677, 6003678, 6003679, 6003680, 6003681, 6003682, 6003683, 6003684, 6003685, 6003686, 6003687, 6003688, 6003689, 6003690, 6003691, 6003692, 6003693, 6003694, 6003695, 6003696, 6003697, 6003698, 6003699, 6003700, 6003701, 6003702, 6003703, 6003704, 6003705, 6003706, 6003707, 6003708, 6003709, 6003710, 6003711, 6003712, 6003713, 6003714, 6003715, 6003716, 6003717, 6003718, 6003719, 6003720, 6003721, 6003722, 6003723, 6003724, 6003725, 6003726, 6003727, 6003728, 6003729, 6003730, 6003731, 6003732, 6003733, 6003734, 6003735, 6003736, 6003737, 6003738, 6003739, 6003740, 6003741, 6003742, 6003743, 6003744, 6003745, 6003746, 6003747, 6003748, 6003749, 6003750, 6003751, 6003752, 6003753, 6003754, 6003755, 6003756, 6003757, 6003758, 6003759, 6003760, 6003761, 6003762, 6003763, 6003764, 6003765, 6003766, 6003767, 6003768, 6003769, 6003770, 6003771, 6003772, 6003773, 6003774, 6003775, 6003776, 6003777, 6003778, 6003779, 6003780, 6003781, 6003782, 6003783, 6003784, 6003785, 6003786, 6003787, 6003788, 6003789, 6003790, 6003791, 6003792, 6003793, 6003794, 6003795, 6003796, 6003797, 6003798, 6003799, 6003800)
    AND `id` IN (113971, 114262, 114312, 114334, 114338, 114364, 114541, 114544, 114552, 114554, 114624, 114625, 114628, 114629, 114632, 114633, 114634, 114636, 114637, 114783, 114792, 114796, 114799, 114801, 114802, 114803, 114804, 114815, 115019, 115020, 115030, 115032, 115033, 115034, 115057, 115059, 115061, 115062, 115063, 115103, 115118, 115123, 115124, 115743, 115765);
DELETE FROM `creature` WHERE `guid` IN (6003801, 6003802, 6003803, 6003804, 6003805, 6003806, 6003807, 6003808, 6003809, 6003810, 6003811, 6003812, 6003813, 6003814, 6003815, 6003816, 6003817, 6003818, 6003819, 6003820, 6003821, 6003822, 6003823, 6003824, 6003825, 6003826, 6003827, 6003828, 6003829, 6003830, 6003831, 6003832, 6003833, 6003834, 6003835, 6003836, 6003837, 6003838, 6003839, 6003840, 6003841, 6003842, 6003843, 6003844, 6003845, 6003846, 6003847, 6003848, 6003849, 6003850, 6003851, 6003852, 6003853, 6003854, 6003855, 6003856, 6003857, 6003861, 6003862, 6003863, 6003864, 6003865, 6003866, 6003867, 6003868, 6003869, 6003870, 6003871, 6003872, 6003873, 6003874, 6003875, 6003876, 6003877, 6003878, 6003879, 6003880, 6003881, 6003883, 6003884, 6003885, 6003886, 6003887, 6003888, 6003890, 6003891, 6003892, 6003893, 6003894, 6003895, 6003897, 6003898, 6003899, 6003900, 6003901, 6003902, 6003903, 6003904, 6003905, 6003906, 6003907, 6003908, 6003909, 6003910, 6003911, 6003912, 6003913, 6003914, 6003915, 6003916, 6003917, 6003918, 6003919, 6003920, 6003921, 6003922, 6003923, 6003924, 6003925, 6003926, 6003927, 6003928, 6003929, 6003930, 6003931, 6003932, 6003933, 6003934, 6003939, 6003940, 6003941, 6003942, 6003943, 6003944, 6003945, 6003946, 6003950, 6003951, 6003952, 6003953, 6003954, 6003955, 6003956, 6003957, 6003958, 6003959, 6003960, 6003961, 6003962, 6003963, 6003964, 6003965, 6003966, 6003967, 6003968, 6003969, 6003970, 6003971, 6003972, 6003973, 6003974, 6003975, 6003976, 6003977, 6003978, 6003979, 6003980, 6003981, 6003982, 6003983, 6003984, 6003985, 6003986, 6003987, 6003988, 6003989, 6003990, 6003991, 6003992, 6003993, 6003994, 6003995, 6003996, 6003997, 6003998, 6003999, 6004000, 6004001, 6004002, 6004003, 6004004, 6004005, 6004006, 6004007, 6004008, 6004009, 6004010, 6004011, 6004012, 6004013)
    AND `id` IN (114247, 114252, 114338, 114350, 114364, 114541, 114542, 114544, 114625, 114626, 114628, 114636, 114637, 114714, 114715, 114716, 114790, 114792, 114794, 115019, 115020, 115033, 115059, 115061, 115388, 115395, 115401, 115402, 115406, 115407, 115417, 115418, 115419, 115484, 115486, 115488, 115501, 115743, 115746, 115757, 115831, 116491, 116495, 116549, 116551, 116573, 116864, 116865);
DELETE FROM `creature` WHERE `guid` IN (6004017, 6004018, 6004019, 6004020, 6004021, 6004022, 6004023, 6004024, 6004025, 6004026, 6004027, 6004028, 6004029, 6004030, 6004031, 6004032, 6004033, 6004034, 6004035, 6004036, 6004037, 6004039, 6004040, 6004041, 6004042, 6004043, 6004044, 6004045, 6004046, 6004047, 6004048, 6004049, 6004050, 6004051, 6004052, 6004053, 6004054, 6004055, 6004056, 6004057, 6004058, 6004059, 6004060, 6004061, 6004062, 6004063, 6004064, 6004065, 6004066, 6004067, 6004068, 6004069, 6004071, 6004072, 6004073, 6004074, 6004075, 6004076, 6004077, 6004078, 6004079, 6004080, 6004081, 6004082, 6004083, 6004084, 6004085, 6004086, 6004087, 6004088, 6004089, 6004090, 6004091, 6004092, 6004093, 6004094, 6004095, 6004096, 6004097, 6004098, 6004099, 6004100, 6004101, 6004102, 6004103, 6004104, 6004105, 6004106, 6004107, 6004108, 6004109, 6004110, 6004111, 6004112, 6004113, 6004114, 6004115, 6004116, 6004117, 6004118, 6004119, 6004120, 6004121, 6004122, 6004123, 6004124, 6004125, 6004126, 6004127, 6004128, 6004129, 6004130, 6004131, 6004132, 6004133, 6004134, 6004135, 6004136, 6004137, 6004138, 6004139, 6004140, 6004141, 6004142, 6004143, 6004144, 6004145, 6004146, 6004147, 6004148, 6004149, 6004150, 6004151, 6004152, 6004153, 6004154, 6004155, 6004156, 6004157, 6004158, 6004159, 6004160, 6004161, 6004162, 6004163, 6004164, 6004165, 6004166, 6004167, 6004168, 6004169, 6004170, 6004171, 6004172, 6004173, 6004174, 6004175, 6004176, 6004177, 6004178, 6004179, 6004180, 6004181, 6004182, 6004183, 6004184, 6004186, 6004187, 6004188, 6004189, 6004190, 6004191, 6004192, 6004193, 6004194, 6004195, 6004196, 6004197, 6004198, 6004199, 6004200, 6004201, 6004202, 6004203, 6004205, 6004206, 6004207, 6004209, 6004210, 6004211, 6004212, 6004213, 6004214, 6004215, 6004216, 6004217, 6004218, 6004219, 6004220, 6004221)
    AND `id` IN (114338, 114339, 114364, 114526, 114541, 114542, 114544, 114555, 114556, 114584, 114616, 114624, 114625, 114626, 114627, 114629, 114632, 114634, 114637, 114646, 114647, 114648, 114649, 114714, 114715, 114716, 114783, 114792, 114794, 114796, 115013, 115019, 115030, 115033, 115038, 115059, 115061, 115101, 115105, 115113, 115496, 115967, 115976, 115981, 115982, 115983, 115984, 115985, 115986, 116002, 116003, 116549, 116550);
DELETE FROM `creature` WHERE `guid` IN (6004223, 6004224, 6004225, 6004226, 6004227, 6004228, 6004229, 6004230, 6004231, 6004232, 6004233, 6004235, 6004236, 6004237, 6004238, 6004239, 6004240, 6004241, 6004242, 6004243, 6004244, 6004245)
    AND `id` IN (114625, 114626, 114627, 114628, 114715, 114783, 114792, 114796, 115030, 115118);

-- creature_addon: 20 rows out, 0 rows back
DELETE FROM `creature_addon` WHERE `guid` IN (6003606, 6003618, 6003648, 6003654, 6003665, 6003674, 6003724, 6003728, 6003759, 6003775, 6003840, 6003846, 6003963, 6003980, 6004028, 6004121, 6004131, 6004211, 6004235, 6004237);

-- creature_equip_template: 44 rows out, 0 rows back
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114251 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114260 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114261 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114262 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114265 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114266 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114284 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114312 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114316 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114317 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114318 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114319 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114320 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114321 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114350 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114545 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114584 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114629 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114636 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114637 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114714 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114715 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114716 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114799 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114801 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114802 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114803 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114815 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 115022 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 115038 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 115388 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 115406 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 115486 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 115496 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 115497 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 115501 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 115730 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 115757 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 115967 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 115976 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 115984 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 116002 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 116573 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 116574 AND `ID` IN (1);

-- creature_loot_template: 471 rows out, 0 rows back
DELETE FROM `creature_loot_template` WHERE `Entry` = 113971 AND `Item` = 142124 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113971 AND `Item` = 142138 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113971 AND `Item` = 142139 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113971 AND `Item` = 142153 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113971 AND `Item` = 142158 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113971 AND `Item` = 142170 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113971 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113971 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114247 AND `Item` = 142125 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114247 AND `Item` = 142130 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114247 AND `Item` = 142133 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114247 AND `Item` = 142141 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114247 AND `Item` = 142149 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114247 AND `Item` = 142165 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114247 AND `Item` = 142172 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114247 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114247 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114251 AND `Item` = 142137 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114251 AND `Item` = 142198 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114251 AND `Item` = 142204 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114251 AND `Item` = 142205 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114251 AND `Item` = 142296 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114251 AND `Item` = 142298 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114251 AND `Item` = 142299 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114251 AND `Item` = 142300 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114251 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114251 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114252 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114252 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114260 AND `Item` = 142146 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114260 AND `Item` = 142154 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114260 AND `Item` = 142160 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114260 AND `Item` = 142164 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114260 AND `Item` = 142178 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114260 AND `Item` = 142186 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114260 AND `Item` = 142190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114260 AND `Item` = 142201 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114260 AND `Item` = 142302 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114260 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114260 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114261 AND `Item` = 142146 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114261 AND `Item` = 142154 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114261 AND `Item` = 142160 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114261 AND `Item` = 142164 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114261 AND `Item` = 142201 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114261 AND `Item` = 142302 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114261 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114261 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114262 AND `Item` = 138004 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114262 AND `Item` = 142126 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114262 AND `Item` = 142136 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114262 AND `Item` = 142140 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114262 AND `Item` = 142148 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114262 AND `Item` = 142161 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114262 AND `Item` = 142174 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114262 AND `Item` = 142236 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114262 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114262 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114284 AND `Item` = 142137 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114284 AND `Item` = 142175 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114284 AND `Item` = 142179 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114284 AND `Item` = 142194 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114284 AND `Item` = 142198 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114284 AND `Item` = 142204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114284 AND `Item` = 142205 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114284 AND `Item` = 142296 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114284 AND `Item` = 142298 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114284 AND `Item` = 142299 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114284 AND `Item` = 142300 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114284 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114284 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114312 AND `Item` = 138797 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114312 AND `Item` = 142123 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114312 AND `Item` = 142134 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114312 AND `Item` = 142143 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114312 AND `Item` = 142147 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114312 AND `Item` = 142159 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114312 AND `Item` = 142171 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114312 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114312 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114328 AND `Item` = 142168 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114328 AND `Item` = 142196 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114328 AND `Item` = 142197 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114328 AND `Item` = 142202 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114328 AND `Item` = 142206 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114328 AND `Item` = 142304 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114328 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114328 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114334 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114334 AND `Item` = 132213 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114334 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114334 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114334 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114334 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114338 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114338 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114338 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114338 AND `Item` = 132213 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114338 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114338 AND `Item` = 132230 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114338 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114338 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114338 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114350 AND `Item` = 138798 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114350 AND `Item` = 142129 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114350 AND `Item` = 142131 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114350 AND `Item` = 142145 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114350 AND `Item` = 142152 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114350 AND `Item` = 142157 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114350 AND `Item` = 142169 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114350 AND `Item` = 142207 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114350 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114350 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114364 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114364 AND `Item` = 129866 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114364 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114364 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114364 AND `Item` = 132230 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114364 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114364 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114364 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114526 AND `Item` = 124124 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114526 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114526 AND `Item` = 136574 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114526 AND `Item` = 143553 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114526 AND `Item` = 143554 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114526 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114526 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114541 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114541 AND `Item` = 128610 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114541 AND `Item` = 136554 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114541 AND `Item` = 143552 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114541 AND `Item` = 143553 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114541 AND `Item` = 143554 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114541 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114541 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114542 AND `Item` = 121395 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114542 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114542 AND `Item` = 138007 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114542 AND `Item` = 143552 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114542 AND `Item` = 143553 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114542 AND `Item` = 143554 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114542 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114542 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114544 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114544 AND `Item` = 128610 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114544 AND `Item` = 136551 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114544 AND `Item` = 143553 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114544 AND `Item` = 143554 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114544 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114544 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114584 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114584 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114584 AND `Item` = 143553 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114584 AND `Item` = 143554 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114584 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114584 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114624 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114624 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114624 AND `Item` = 132213 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114624 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114624 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114624 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114625 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114625 AND `Item` = 128610 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114625 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114625 AND `Item` = 136568 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114625 AND `Item` = 138010 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114625 AND `Item` = 141918 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114625 AND `Item` = 141919 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114625 AND `Item` = 143553 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114625 AND `Item` = 143554 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114625 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114625 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114626 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114626 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114626 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114626 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114626 AND `Item` = 143554 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114626 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114626 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114627 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114627 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114627 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114627 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114627 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114627 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114628 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114628 AND `Item` = 124124 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114628 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114628 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114628 AND `Item` = 138004 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114628 AND `Item` = 138797 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114628 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114628 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114629 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114629 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114629 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114629 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114629 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114632 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114632 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114632 AND `Item` = 138010 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114632 AND `Item` = 143554 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114632 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114632 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114633 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114633 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114633 AND `Item` = 143553 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114633 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114633 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114634 AND `Item` = 121408 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114634 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114634 AND `Item` = 143553 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114634 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114634 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114636 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114636 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114636 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114637 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114637 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114637 AND `Item` = 143528 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114637 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114637 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114714 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114714 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114714 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114714 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114714 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114714 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114715 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114715 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114715 AND `Item` = 132229 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114715 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114715 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114716 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114716 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114716 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114716 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114716 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114716 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114716 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114716 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114783 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114783 AND `Item` = 138004 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114783 AND `Item` = 142077 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114783 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114783 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114790 AND `Item` = 142127 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114790 AND `Item` = 142132 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114790 AND `Item` = 142142 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114790 AND `Item` = 142151 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114790 AND `Item` = 142167 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114790 AND `Item` = 142173 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114790 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114790 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114792 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114792 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114792 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114794 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114794 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114794 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114794 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114794 AND `Item` = 132229 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114794 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114794 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114794 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114796 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114796 AND `Item` = 128610 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114796 AND `Item` = 138001 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114796 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114796 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114801 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114801 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114801 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114801 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114801 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114802 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114802 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114802 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114802 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114802 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114802 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114803 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114803 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114803 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114803 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114803 AND `Item` = 132229 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114803 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114803 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114803 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114804 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114804 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114804 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114804 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114804 AND `Item` = 132229 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114804 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114804 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114804 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114895 AND `Item` = 124124 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114895 AND `Item` = 140227 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114895 AND `Item` = 142166 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114895 AND `Item` = 142203 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114895 AND `Item` = 142297 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114895 AND `Item` = 142301 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114895 AND `Item` = 142303 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114895 AND `Item` = 142552 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114895 AND `Item` = 143523 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114895 AND `Item` = 143524 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114895 AND `Item` = 143525 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114895 AND `Item` = 143526 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114895 AND `Item` = 143527 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114895 AND `Item` = 143528 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114895 AND `Item` = 143529 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114895 AND `Item` = 143530 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114895 AND `Item` = 143531 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114895 AND `Item` = 143532 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114895 AND `Item` = 143615 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114895 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114895 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115019 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115019 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115019 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115019 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115019 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115020 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115020 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115020 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115020 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115020 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115059 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115059 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115061 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115061 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115062 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115062 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115063 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115063 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115115 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115115 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115115 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115115 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115115 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115388 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115388 AND `Item` = 143665 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115388 AND `Item` = 143666 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115388 AND `Item` = 143667 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115388 AND `Item` = 143668 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115388 AND `Item` = 143669 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115388 AND `Item` = 143670 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115388 AND `Item` = 143671 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115388 AND `Item` = 143672 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115388 AND `Item` = 143673 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115388 AND `Item` = 143674 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115388 AND `Item` = 143675 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115388 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115388 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115395 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115395 AND `Item` = 143667 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115395 AND `Item` = 143668 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115395 AND `Item` = 143669 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115395 AND `Item` = 143672 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115395 AND `Item` = 143673 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115395 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115395 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115401 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115401 AND `Item` = 143665 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115401 AND `Item` = 143667 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115401 AND `Item` = 143668 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115401 AND `Item` = 143670 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115401 AND `Item` = 143675 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115401 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115401 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115402 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115402 AND `Item` = 143666 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115402 AND `Item` = 143668 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115402 AND `Item` = 143669 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115402 AND `Item` = 143671 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115402 AND `Item` = 143675 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115402 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115402 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115406 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115406 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115406 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115406 AND `Item` = 138007 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115406 AND `Item` = 143665 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115406 AND `Item` = 143666 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115406 AND `Item` = 143667 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115406 AND `Item` = 143668 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115406 AND `Item` = 143669 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115406 AND `Item` = 143670 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115406 AND `Item` = 143671 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115406 AND `Item` = 143672 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115406 AND `Item` = 143673 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115406 AND `Item` = 143674 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115406 AND `Item` = 143675 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115406 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115406 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115407 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115407 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115407 AND `Item` = 143665 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115407 AND `Item` = 143666 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115407 AND `Item` = 143673 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115407 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115407 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115417 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115417 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115417 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115417 AND `Item` = 132185 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115417 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115417 AND `Item` = 143619 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115417 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115417 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115418 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115418 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115418 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115418 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115418 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115419 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115419 AND `Item` = 143618 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115419 AND `Item` = 143619 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115419 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115419 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115484 AND `Item` = 124113 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115484 AND `Item` = 132197 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115484 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115484 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115484 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115484 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115484 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115486 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115486 AND `Item` = 127925 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115486 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115486 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115486 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115486 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115486 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115488 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115488 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115488 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115488 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115488 AND `Item` = 137677 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115488 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115488 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115757 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115757 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115757 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115757 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115757 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115757 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115765 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115765 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115765 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115765 AND `Item` = 132213 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115765 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115765 AND `Item` = 138001 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115765 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115765 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115831 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 115831 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116549 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116549 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116550 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116550 AND `Item` = 124124 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116550 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116550 AND `Item` = 128610 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116550 AND `Item` = 143552 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116550 AND `Item` = 143553 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116550 AND `Item` = 143554 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116550 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116550 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);

-- creature_model_info: 116 rows out, 0 rows back
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (31183, 37786, 44539, 44898, 44899, 44901, 48519, 48520, 48521, 55144, 56765, 60886, 61125, 61850, 62384, 62387, 63419, 65104, 65203, 65834, 71911, 72245, 72773, 73156, 73157, 73159, 73161, 73162, 73193, 73194, 73195, 73196, 73197, 73198, 73199, 73201, 73202, 73203, 73262, 73301, 73302, 73309, 73313, 73323, 73324, 73325, 73334, 73336, 73337, 73338, 73339, 73341, 73342, 73343, 73344, 73348, 73354, 73355, 73356, 73357, 73358, 73359, 73417, 73418, 73419, 73420, 73454, 73458, 73461, 73465, 73466, 73467, 73468, 73470, 73472, 73520, 73521, 73528, 73598, 73607, 73613, 73709, 73790, 73795, 73796, 73797, 73804, 73811, 73834, 73837, 73838, 73857, 73858, 73859, 73944, 73974, 73975, 74223, 74235, 74236, 74237, 74238, 74244, 74335, 74362, 74363, 74364, 74365, 888001, 888002, 888003, 888004, 888005, 888006, 888007, 888008);

-- creature_questender: 6 rows out, 0 rows back
DELETE FROM `creature_questender` WHERE `id` = 115496 AND `quest` IN (44734, 44735);
DELETE FROM `creature_questender` WHERE `id` = 115497 AND `quest` IN (44734, 44735);
DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` IN (44734, 44735);

-- creature_questitem: 19 rows out, 0 rows back
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 114251 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 114261 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 114312 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 114328 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 114350 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 114364 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 114541 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 114542 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 114790 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 115417 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 115484 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 115831 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 116550 AND `Idx` IN (0);

-- creature_queststarter: 4 rows out, 0 rows back
DELETE FROM `creature_queststarter` WHERE `id` = 115496 AND `quest` IN (44734, 44735);
DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` IN (44734, 44735);

-- creature_template: 154 rows out, 0 rows back
DELETE FROM `creature_template` WHERE `entry` IN (113971, 114247, 114249, 114251, 114252, 114260, 114261, 114262, 114264, 114265, 114266, 114284, 114312, 114315, 114316, 114317, 114318, 114319, 114320, 114321, 114324, 114327, 114328, 114329, 114330, 114334, 114338, 114339, 114350, 114364, 114408, 114463, 114471, 114522, 114526, 114541, 114542, 114544, 114545, 114551, 114552, 114554, 114555, 114556, 114583, 114584, 114616, 114624, 114625, 114626, 114627, 114628, 114629, 114632, 114633, 114634, 114636, 114637, 114646, 114647, 114648, 114649, 114650, 114675, 114714, 114715, 114716, 114783, 114790, 114792, 114794, 114796, 114799, 114801, 114802, 114803, 114804, 114815, 114895, 114903, 114913, 115005, 115007, 115013, 115019, 115020, 115022, 115030, 115032, 115033, 115034, 115038, 115057, 115059, 115061, 115062, 115063, 115101, 115103, 115105, 115113, 115115, 115118, 115123, 115124, 115213, 115274, 115388, 115395, 115401, 115402, 115406, 115407, 115417, 115418, 115419, 115426, 115427, 115484, 115486, 115488, 115493, 115496, 115497, 115501, 115533, 115694, 115730, 115734, 115743, 115746, 115757, 115765, 115789, 115831, 115967, 115976, 115981, 115982, 115983, 115984, 115985, 115986, 116002, 116003, 116491, 116495, 116549, 116550, 116551, 116573, 116574, 116864, 116865);

-- creature_template_addon: 2 rows out, 0 rows back
DELETE FROM `creature_template_addon` WHERE `entry` IN (114327, 115694);

-- creature_template_model: 237 rows out, 0 rows back
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113971 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114247 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114249 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114251 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114252 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114260 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114261 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114262 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114264 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114265 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114266 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114284 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114312 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114315 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114316 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114317 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114318 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114319 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114320 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114321 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114324 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114327 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114328 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114329 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114330 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114334 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114338 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114339 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114350 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114364 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114408 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114463 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114471 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114522 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114526 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114541 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114542 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114544 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114545 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114551 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114552 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114554 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114555 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114556 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114583 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114584 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114616 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114624 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114625 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114626 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114627 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114628 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114629 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114632 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114633 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114634 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114636 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114637 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114646 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114647 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114648 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114649 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114650 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114675 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114714 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114715 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114716 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114783 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114790 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114792 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114794 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114796 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114799 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114801 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114802 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114803 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114804 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114815 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114895 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114903 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114913 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115005 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115007 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115013 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115019 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115020 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115022 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115030 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115032 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115033 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115034 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115038 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115057 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115059 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115061 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115062 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115063 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115101 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115103 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115105 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115113 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115115 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115118 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115123 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115124 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115213 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115274 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115388 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115395 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115401 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115402 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115406 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115407 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115417 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115418 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115419 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115426 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115427 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115484 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115486 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115488 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115493 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115496 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115497 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115501 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115533 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115694 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115730 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115734 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115743 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115746 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115757 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115765 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115789 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115831 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115967 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115976 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115981 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115982 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115983 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115984 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115985 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115986 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116002 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116003 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116491 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116495 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116549 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116550 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116551 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116573 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116574 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116864 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116865 AND `Idx` IN (0, 1, 2, 3);

-- creature_template_movement: 18 rows out, 0 rows back
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (114247, 114249, 114262, 114264, 114312, 114350, 114675, 114790, 114895, 114903, 114913, 115419, 115484, 115493, 115789, 116551, 116864, 116865);

-- creature_text: 204 rows out, 0 rows back
DELETE FROM `creature_text` WHERE `CreatureID` = 113971 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 113971 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 113971 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 113971 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 113971 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 113971 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 113971 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 113971 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 113971 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114247 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114247 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114247 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114251 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114251 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114251 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114251 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114260 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114260 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114260 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114260 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114261 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114261 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114261 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114261 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114261 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114262 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114262 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114262 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114262 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114262 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114264 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114284 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114284 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114284 AND `GroupID` = 2 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114284 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114312 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114312 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114312 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114312 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114328 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114328 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114328 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114329 AND `GroupID` = 0 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114329 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114330 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114330 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114339 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114339 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114339 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114339 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114339 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114339 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114339 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114339 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114339 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114339 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114350 AND `GroupID` = 0 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114350 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114350 AND `GroupID` = 2 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114350 AND `GroupID` = 3 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114350 AND `GroupID` = 4 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114350 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114463 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114463 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114463 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114463 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114463 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114522 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114522 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114541 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114541 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114542 AND `GroupID` = 0 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114542 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114544 AND `GroupID` = 0 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 114544 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114545 AND `GroupID` = 3 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114551 AND `GroupID` = 3 AND `ID` IN (0, 1, 2, 3);
DELETE FROM `creature_text` WHERE `CreatureID` = 114552 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114554 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114584 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114584 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114624 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114625 AND `GroupID` = 0 AND `ID` IN (0, 3, 4, 6, 7);
DELETE FROM `creature_text` WHERE `CreatureID` = 114626 AND `GroupID` = 0 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114626 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114627 AND `GroupID` = 0 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114627 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114628 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114629 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114632 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114633 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114634 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114634 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114636 AND `GroupID` = 0 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114637 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114637 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114714 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114715 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114783 AND `GroupID` = 0 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 114783 AND `GroupID` = 1 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 114790 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114790 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114790 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114790 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114790 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114790 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114790 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114790 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114790 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114790 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114792 AND `GroupID` = 0 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 114792 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114792 AND `GroupID` = 2 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114796 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114796 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114796 AND `GroupID` = 2 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114799 AND `GroupID` = 0 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 114801 AND `GroupID` = 0 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114801 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114802 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114802 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114802 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114803 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114803 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114895 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114895 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114895 AND `GroupID` = 13 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114895 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114895 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114895 AND `GroupID` = 4 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 114895 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114895 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114895 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114895 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114903 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114913 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115022 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115022 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115022 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115022 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115022 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115038 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115038 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115038 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115038 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115038 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115213 AND `GroupID` = 3 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 115426 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115426 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115427 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115488 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115496 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115496 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115497 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115497 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115497 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115497 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115501 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 115789 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 116003 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 116549 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 116549 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 116550 AND `GroupID` = 0 AND `ID` IN (0);

-- dc_dungeon_mythic_profile: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` IN (1651);

-- dc_dungeon_npc_mapping: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 1651 AND `quest_master_entry` IN (700100);

-- dc_dungeon_quest_mapping: 2 rows out, 0 rows back
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` = 44734 AND `dungeon_id` IN (1651);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` = 44735 AND `dungeon_id` IN (1651);

-- dc_mplus_dungeons: 1 rows out, 0 rows back
DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` IN (1651);

-- dungeon_access_template: 3 rows out, 0 rows back
DELETE FROM `dungeon_access_template` WHERE `id` IN (298, 299, 300);

-- game_graveyard: 1 rows out, 0 rows back
DELETE FROM `game_graveyard` WHERE `ID` IN (6210);

-- game_tele: 2 rows out, 0 rows back
DELETE FROM `game_tele` WHERE `id` IN (10993, 10994);

-- gameobject: 272 rows out, 0 rows back
DELETE FROM `gameobject` WHERE `guid` IN (6003603, 6003604, 6003605, 6003606, 6003607, 6003608, 6003610, 6003614, 6003616, 6003617, 6003618, 6003622, 6003623, 6003624, 6003632, 6003633, 6003634, 6003635, 6003636, 6003638, 6003639, 6003640, 6003641, 6003642, 6003643, 6003644, 6003645, 6003646, 6003647, 6003648, 6003649, 6003650, 6003651, 6003652, 6003653, 6003654, 6003655, 6003656, 6003657, 6003658, 6003659, 6003660, 6003661, 6003662, 6003663, 6003664, 6003665, 6003666, 6003667, 6003668, 6003669, 6003670, 6003671, 6003672, 6003673, 6003674, 6003675, 6003676, 6003677, 6003678, 6003679, 6003680, 6003681, 6003682, 6003684, 6003685, 6003686, 6003687, 6003689, 6003690, 6003691, 6003692, 6003693, 6003694, 6003696, 6003697, 6003698, 6003699, 6003700, 6003701, 6003702, 6003706, 6003707, 6003708, 6003709, 6003710, 6003711, 6003712, 6003714, 6003716, 6003717, 6003718, 6003719, 6003720, 6003721, 6003722, 6003723, 6003724, 6003725, 6003726, 6003727, 6003728, 6003729, 6003730, 6003732, 6003733, 6003734, 6003735, 6003736, 6003738, 6003739, 6003740, 6003741, 6003742, 6003743, 6003745, 6003746, 6003747, 6003748, 6003749, 6003750, 6003751, 6003752, 6003753, 6003754, 6003755, 6003756, 6003757, 6003759, 6003760, 6003761, 6003763, 6003764, 6003766, 6003768, 6003769, 6003770, 6003771, 6003772, 6003773, 6003774, 6003775, 6003776, 6003777, 6003778, 6003779, 6003780, 6003781, 6003782, 6003783, 6003784, 6003785, 6003786, 6003787, 6003788, 6003789, 6003790, 6003791, 6003792, 6003793, 6003794, 6003795, 6003796, 6003797, 6003798, 6003799, 6003800, 6003801, 6003802, 6003803, 6003804, 6003805, 6003806, 6003807, 6003809, 6003810, 6003811, 6003812, 6003813, 6003814, 6003815, 6003816, 6003817, 6003818, 6003819, 6003820, 6003821, 6003823, 6003824, 6003825, 6003826, 6003828, 6003829, 6003830, 6003831, 6003832, 6003833, 6003834, 6003835, 6003836)
    AND `id` IN (259524, 259525, 259526, 259527, 259528, 259529, 259541, 259542, 259544, 259545, 259546, 259547, 259548, 259549, 259550, 259552, 259553, 259554, 259555, 259556, 259557, 259558, 259559, 259560, 259561, 259562, 259563, 259571, 259572, 259573, 259574, 259575, 259576, 259577, 259578, 259579, 259580, 259581, 259582, 259583, 259586, 259590, 259591, 259592, 259593, 259594, 259595, 259596, 259597, 259598, 259599, 259600, 259601, 259602, 259603, 259604, 259605, 259609, 259610, 259611, 259612, 259613, 259614, 259615, 259616, 259617, 259618, 259619, 259620, 259621, 259622, 259623, 259624, 259625, 259626, 259628, 259632, 259633, 259634, 259635, 259636, 259637, 259638, 259639, 259640, 259641, 259642, 259643, 259644, 259645, 259646, 259647, 259648, 259649, 259650, 259651, 259652, 259653, 259654, 259655, 259656, 259657, 259658, 259659, 259660, 259661, 259662, 259663, 259664, 259665, 259666, 259668, 259670, 259671, 259672, 259673, 259674, 259675, 259676, 259678, 259679, 259680, 259681, 259682, 259683, 259684, 259685, 259686, 259687, 259688, 259691, 259692, 259693, 259694, 259695, 259696, 259698, 259699, 259700, 259701, 259702, 259703, 259704, 259705, 259710, 259711, 259712, 259713, 259714, 259715, 259716, 259958, 259959, 259960, 259961, 259962, 259963, 259964, 259965, 259966, 259967, 259968, 259969, 259970, 259971, 259972, 259973, 259974, 259975, 259976, 259977, 259978, 259979, 259980, 259981, 259982, 259983, 259984, 259985, 259986, 260298, 260312, 260313, 265488, 265489, 266508, 266510, 266592, 266593, 266656, 266806, 266846, 266858, 266894, 266895, 266896, 266903, 266904, 266905);
DELETE FROM `gameobject` WHERE `guid` IN (6003837, 6003838, 6003839, 6003840, 6003841, 6003842, 6003843, 6003844, 6003845, 6003846, 6003847, 6003848, 6003849, 6003850, 6003851, 6003852, 6003853, 6003854, 6003855, 6003856, 6003857, 6003858, 6003859, 6003860, 6003861, 6003862, 6003863, 6003864, 6003865, 6003866, 6003867, 6003868, 6003870, 6003871, 6003872, 6003873, 6003874, 6003875, 6003876, 6003877, 6003878, 6003879, 6003880, 6003882, 6003883, 6003884, 6003885, 6003886, 6003887, 6003888, 6003889, 6003890, 6003891, 6003892, 6003893, 6003897, 6003898, 6003899, 6003900, 6003901, 6003902, 6003903, 6003905, 6003906, 6003907, 6003908, 6003909, 6003910, 6003911, 6003912, 6003913, 6003914)
    AND `id` IN (259530, 259531, 259532, 259533, 259534, 259535, 259536, 259537, 259538, 259539, 259540, 259543, 259551, 259564, 259565, 259566, 259567, 259568, 259569, 259570, 259584, 259585, 259587, 259588, 259589, 259606, 259607, 259608, 259627, 259629, 259630, 259631, 259689, 259690, 259697, 259706, 259707, 259708, 259709, 259717, 259718, 259719, 259720, 259721, 259722, 259723, 259724, 259725, 259726, 259727, 259728, 259730, 259928, 260299, 260300, 260301, 260303, 260304, 260305, 260306, 260307, 260308, 260311, 266803, 266804, 269977, 269978);

-- gameobject_loot_template: 7 rows out, 0 rows back
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 266592 AND `Item` IN (142128, 142135, 142144, 142150, 142162, 142215, 143615);

-- gameobject_template: 266 rows out, 0 rows back
DELETE FROM `gameobject_template` WHERE `entry` IN (259524, 259525, 259526, 259527, 259528, 259529, 259530, 259531, 259532, 259533, 259534, 259535, 259536, 259537, 259538, 259539, 259540, 259541, 259542, 259543, 259544, 259545, 259546, 259547, 259548, 259549, 259550, 259551, 259552, 259553, 259554, 259555, 259556, 259557, 259558, 259559, 259560, 259561, 259562, 259563, 259564, 259565, 259566, 259567, 259568, 259569, 259570, 259571, 259572, 259573, 259574, 259575, 259576, 259577, 259578, 259579, 259580, 259581, 259582, 259583, 259584, 259585, 259586, 259587, 259588, 259589, 259590, 259591, 259592, 259593, 259594, 259595, 259596, 259597, 259598, 259599, 259600, 259601, 259602, 259603, 259604, 259605, 259606, 259607, 259608, 259609, 259610, 259611, 259612, 259613, 259614, 259615, 259616, 259617, 259618, 259619, 259620, 259621, 259622, 259623, 259624, 259625, 259626, 259627, 259628, 259629, 259630, 259631, 259632, 259633, 259634, 259635, 259636, 259637, 259638, 259639, 259640, 259641, 259642, 259643, 259644, 259645, 259646, 259647, 259648, 259649, 259650, 259651, 259652, 259653, 259654, 259655, 259656, 259657, 259658, 259659, 259660, 259661, 259662, 259663, 259664, 259665, 259666, 259668, 259670, 259671, 259672, 259673, 259674, 259675, 259676, 259678, 259679, 259680, 259681, 259682, 259683, 259684, 259685, 259686, 259687, 259688, 259689, 259690, 259691, 259692, 259693, 259694, 259695, 259696, 259697, 259698, 259699, 259700, 259701, 259702, 259703, 259704, 259705, 259706, 259707, 259708, 259709, 259710, 259711, 259712, 259713, 259714, 259715, 259716, 259717, 259718, 259719, 259720, 259721, 259722, 259723, 259724, 259725, 259726);
DELETE FROM `gameobject_template` WHERE `entry` IN (259727, 259728, 259730, 259928, 259958, 259959, 259960, 259961, 259962, 259963, 259964, 259965, 259966, 259967, 259968, 259969, 259970, 259971, 259972, 259973, 259974, 259975, 259976, 259977, 259978, 259979, 259980, 259981, 259982, 259983, 259984, 259985, 259986, 260298, 260299, 260300, 260301, 260303, 260304, 260305, 260306, 260307, 260308, 260311, 260312, 260313, 265488, 265489, 266508, 266510, 266592, 266593, 266656, 266803, 266804, 266806, 266846, 266858, 266894, 266895, 266896, 266903, 266904, 266905, 269977, 269978);

-- gameobject_template_addon: 20 rows out, 0 rows back
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (259684, 259689, 259690, 259694, 259697, 259702, 259728, 259730, 259985, 265488, 266508, 266510, 266593, 266656, 266803, 266804, 266806, 266846, 269977, 269978);

-- gossip_menu: 4 rows out, 0 rows back
DELETE FROM `gossip_menu` WHERE `MenuID` = 20467 AND `TextID` IN (8970);
DELETE FROM `gossip_menu` WHERE `MenuID` = 20468 AND `TextID` IN (8971);
DELETE FROM `gossip_menu` WHERE `MenuID` = 20749 AND `TextID` IN (9003);
DELETE FROM `gossip_menu` WHERE `MenuID` = 99636 AND `TextID` IN (60001);

-- gossip_menu_option: 4 rows out, 0 rows back
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 20467 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 20468 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 20749 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 99636 AND `OptionID` IN (0);

-- graveyard_zone: 1 rows out, 0 rows back
DELETE FROM `graveyard_zone` WHERE `ID` = 6210 AND `GhostZone` IN (8443);

-- instance_encounters: 27 rows out, 0 rows back
DELETE FROM `instance_encounters` WHERE `entry` IN (3400, 3401, 3402, 3403, 3404, 3405, 3406, 3407, 3408, 3409, 3410, 3411, 3412, 3413, 3414, 3415, 3416, 3417, 3418, 3419, 3420, 3421, 3422, 3423, 3424, 3425, 3426);

-- instance_template: 1 rows out, 0 rows back
DELETE FROM `instance_template` WHERE `map` IN (1651);

-- item_template: 35 rows out, 69 rows back
DELETE FROM `item_template` WHERE `entry` IN (129866, 136551, 136554, 136568, 138797, 138798, 142122, 142123, 142124, 142125, 142126, 142127, 142128, 142129, 142130, 142131, 142132, 142133, 142134, 142135, 142136, 142137, 142138, 142139, 142140, 142141, 142142, 142143, 142144, 142145, 142146, 142147, 142148, 142149, 142150, 142151, 142152, 142153, 142154, 142157, 142158, 142159, 142160, 142161, 142162, 142164, 142165, 142166, 142167, 142168, 142169, 142170, 142171, 142172, 142173, 142174, 142175, 142178, 142179, 142186, 142190, 142194, 142196, 142197, 142198, 142201, 142202, 142203, 142204, 142205, 142206, 142207, 142215, 142236, 142275, 142296, 142297, 142298, 142299, 142300, 142301, 142302, 142303, 142304, 142454, 142552, 143523, 143524, 143525, 143526, 143527, 143528, 143529, 143530, 143531, 143532, 143548, 143551, 143552, 143553, 143554, 143615, 143618, 143619);
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `FlagsExtra`, `BuyCount`, `BuyPrice`, `SellPrice`, `InventoryType`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`, `RequiredSkill`, `RequiredSkillRank`, `requiredspell`, `requiredhonorrank`, `RequiredCityRank`, `RequiredReputationFaction`, `RequiredReputationRank`, `maxcount`, `stackable`, `ContainerSlots`, `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`, `stat_type3`, `stat_value3`, `stat_type4`, `stat_value4`, `stat_type5`, `stat_value5`, `stat_type6`, `stat_value6`, `stat_type7`, `stat_value7`, `stat_type8`, `stat_value8`, `stat_type9`, `stat_value9`, `stat_type10`, `stat_value10`, `ScalingStatDistribution`, `ScalingStatValue`, `dmg_min1`, `dmg_max1`, `dmg_type1`, `dmg_min2`, `dmg_max2`, `dmg_type2`, `armor`, `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`, `delay`, `ammo_type`, `RangedModRange`, `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellppmRate_1`, `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`, `spellid_2`, `spelltrigger_2`, `spellcharges_2`, `spellppmRate_2`, `spellcooldown_2`, `spellcategory_2`, `spellcategorycooldown_2`, `spellid_3`, `spelltrigger_3`, `spellcharges_3`, `spellppmRate_3`, `spellcooldown_3`, `spellcategory_3`, `spellcategorycooldown_3`, `spellid_4`, `spelltrigger_4`, `spellcharges_4`, `spellppmRate_4`, `spellcooldown_4`, `spellcategory_4`, `spellcategorycooldown_4`, `spellid_5`, `spelltrigger_5`, `spellcharges_5`, `spellppmRate_5`, `spellcooldown_5`, `spellcategory_5`, `spellcategorycooldown_5`, `bonding`, `description`, `PageText`, `LanguageID`, `PageMaterial`, `startquest`, `lockid`, `Material`, `sheath`, `RandomProperty`, `RandomSuffix`, `block`, `itemset`, `MaxDurability`, `area`, `Map`, `BagFamily`, `TotemCategory`, `socketColor_1`, `socketContent_1`, `socketColor_2`, `socketContent_2`, `socketColor_3`, `socketContent_3`, `socketBonus`, `GemProperties`, `RequiredDisenchantSkill`, `ArmorDamageModifier`, `duration`, `ItemLimitCategory`, `HolidayId`, `ScriptName`, `DisenchantID`, `FoodType`, `minMoneyLoot`, `maxMoneyLoot`, `flagsCustom`, `VerifiedBuild`) VALUES
(142123, 4, 4, -1, 'Breastplate of Obligation', 145084, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142124, 4, 4, -1, 'Treads of the Depraved', 145083, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142125, 4, 4, -1, 'Repurposed Golem Grips', 145085, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142126, 4, 4, -1, 'Helm of Phantasmal Scars', 145086, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142127, 4, 4, -1, 'Tassets of Perpetual Despair', 145087, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142128, 4, 4, -1, 'Pauldrons of Encroaching Limits', 145088, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142129, 4, 4, -1, 'Spellwarding Waistguard', 150748, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142130, 4, 4, -1, 'Bite-Marked Wristplates', 145089, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142131, 4, 3, -1, 'Frozen-Link Chestguard', 145670, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142132, 4, 3, -1, 'Doomstride Footguards', 145669, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142133, 4, 3, -1, 'Gauntlets of Confinement', 145671, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142134, 4, 3, -1, 'Castellan''s Blinders', 685010, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142135, 4, 3, -1, 'Legguards of Countless Hours', 145673, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142136, 4, 3, -1, 'Mantle of Hideous Trophies', 145674, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142137, 4, 3, -1, 'Short Jibbet Waistguard', 150735, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142138, 4, 3, -1, 'Confiscated Manacles', 145675, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142139, 4, 2, -1, 'Vest of Wanton Deeds', 145305, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142140, 4, 2, -1, 'Calliard''s Galoshes', 145304, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142141, 4, 2, -1, 'Custodian''s Soothing Touch', 145306, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142142, 4, 2, -1, 'Unbound Reality Mask', 145307, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142143, 4, 2, -1, 'Willbreaker Legguards', 145308, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142144, 4, 2, -1, 'Unending Horizon Spaulders', 145309, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142145, 4, 2, -1, 'Girdle of Ghostly Exclusion', 150743, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142146, 4, 2, -1, 'Blackfin Wristband', 145310, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142147, 4, 1, -1, 'Robes of Wicked Modesty', 145874, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142148, 4, 1, -1, 'Wilderness Stalker''s Softsoles', 145867, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142149, 4, 1, -1, 'Gloves of Arcane Confluence', 145869, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142150, 4, 1, -1, 'Hood of Uncanny Perspectives', 685076, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142151, 4, 1, -1, 'Leggings of Countless Worlds', 145871, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142152, 4, 1, -1, 'Shoulderpads of Chaotic Thought', 145872, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142153, 4, 1, -1, 'Cord of the Penitent', 145866, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142154, 4, 1, -1, 'Bracelets of the Sorrowful Bride', 145873, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142157, 4, 0, -1, 'Aran''s Relaxing Ruby', 8134129, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142158, 4, 0, -1, 'Faith''s Crucible', 8971289, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142159, 4, 0, -1, 'Bloodstained Handkerchief', 8133209, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142160, 4, 0, -1, 'Mrrgria''s Favor', 8463527, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142161, 4, 0, -1, 'Inescapable Dread', 8133572, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142162, 4, 0, -1, 'Fluctuating Energy', 8132849, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142164, 4, 0, -1, 'Toe Knee''s Promise', 9362644, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142165, 4, 0, -1, 'Deteriorated Construct Core', 8443373, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142166, 4, 0, -1, 'Ethereal Urn', 8134514, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142167, 4, 0, -1, 'Eye of Command', 9362633, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142168, 4, 0, -1, 'Majordomo''s Dinner Bell', 8133706, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142169, 4, 0, -1, 'Raven Eidolon', 8463480, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142170, 4, 1, -1, 'Drape of Shame', 151326, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142171, 4, 0, -1, 'Seal of Darkshire Nobility', 9408446, 4, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142172, 4, 0, -1, 'Terestian''s Signet Ring', 8133379, 4, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142173, 4, 0, -1, 'Ring of Collapsing Futures', 9391745, 4, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142174, 4, 0, -1, 'Choker of Barbed Reins', 8133309, 4, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142196, 4, 2, -1, 'Cinch of Improbable Desire', 150743, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142197, 4, 3, -1, 'Legguards of Imprisonment', 145673, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142198, 4, 4, -1, 'Inordinately Wondrous Wristguards', 145089, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142201, 4, 4, -1, 'Mantle of Conflicted Loyalties', 145088, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142202, 4, 1, -1, 'Trousers of Royal Vanity', 145871, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142203, 4, 2, -1, 'Harness of Smoldering Betrayal', 145305, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142204, 4, 3, -1, 'Boots of False Promises', 145669, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142205, 4, 2, -1, 'Jabber Grookin'' Gauntlets', 145306, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142206, 4, 1, -1, 'Cloak of Sweltering Flame', 156491, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142207, 4, 0, -1, 'Amulet of the Last Guardian', 8648547, 4, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142215, 4, 1, -1, 'Wine-Stained Mantle', 149999, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142296, 4, 1, -1, 'Wikket Witch''s Hat', 153573, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142297, 4, 1, -1, 'Robes of the Ancient Chronicle', 145874, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142298, 4, 1, -1, 'Astonishingly Scarlet Slippers', 155863, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142299, 4, 4, -1, 'Horkin'' Stuff-Lobbers', 145085, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142300, 4, 2, -1, 'Greaves of Miraculous Magnificence', 145308, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142301, 4, 3, -1, 'Hauberk of Warped Intuition', 145670, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142302, 4, 3, -1, 'Armguards of Burning Passion', 145675, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142303, 4, 4, -1, 'Chestplate of Impenetrable Darkness', 145084, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142304, 4, 4, -1, 'Visage of Brutish Iron', 145086, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL);

-- lfg_dungeon_template: 4 rows out, 0 rows back
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1474, 1475, 1476, 1477);

-- npc_spellclick_spells: 15 rows out, 0 rows back
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 115013 AND `spell_id` IN (229007);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 115030 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 115032 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 115033 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 115034 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 115057 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 115101 AND `spell_id` IN (229007);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 115103 AND `spell_id` IN (229007);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 115105 AND `spell_id` IN (229007);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 115113 AND `spell_id` IN (229007);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 115118 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 115123 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 115124 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 116495 AND `spell_id` IN (230240);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 116551 AND `spell_id` IN (232083);

-- npc_vendor: 11 rows out, 0 rows back
DELETE FROM `npc_vendor` WHERE `entry` = 114815 AND `item` = 2528 AND `ExtendedCost` IN (0);
DELETE FROM `npc_vendor` WHERE `entry` = 114815 AND `item` = 2529 AND `ExtendedCost` IN (0);
DELETE FROM `npc_vendor` WHERE `entry` = 114815 AND `item` = 2530 AND `ExtendedCost` IN (0);
DELETE FROM `npc_vendor` WHERE `entry` = 114815 AND `item` = 2531 AND `ExtendedCost` IN (0);
DELETE FROM `npc_vendor` WHERE `entry` = 114815 AND `item` = 2532 AND `ExtendedCost` IN (0);
DELETE FROM `npc_vendor` WHERE `entry` = 114815 AND `item` = 2533 AND `ExtendedCost` IN (0);
DELETE FROM `npc_vendor` WHERE `entry` = 114815 AND `item` = 2534 AND `ExtendedCost` IN (0);
DELETE FROM `npc_vendor` WHERE `entry` = 114815 AND `item` = 2535 AND `ExtendedCost` IN (0);
DELETE FROM `npc_vendor` WHERE `entry` = 114815 AND `item` = 31393 AND `ExtendedCost` IN (0);
DELETE FROM `npc_vendor` WHERE `entry` = 114815 AND `item` = 31394 AND `ExtendedCost` IN (0);
DELETE FROM `npc_vendor` WHERE `entry` = 114815 AND `item` = 31395 AND `ExtendedCost` IN (0);

-- pickpocketing_loot_template: 121 rows out, 0 rows back
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114312 AND `Item` IN (23436, 27859, 29569);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114526 AND `Item` IN (136551, 136554, 136568, 136569, 136574, 139781);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114541 AND `Item` IN (136551, 136554, 136568, 136569, 139781);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114542 AND `Item` IN (136551, 136554, 136568, 136569);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114544 AND `Item` IN (136551, 136554, 136568, 136569, 139781);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114584 AND `Item` IN (136551, 136574);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114625 AND `Item` IN (136551, 136554, 136568, 136569, 136574, 139781);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114628 AND `Item` IN (136551, 136554, 136568, 136569);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114629 AND `Item` IN (136551, 136554, 136568);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114634 AND `Item` IN (136551, 136554, 136568, 136569);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114636 AND `Item` IN (136551, 136554, 136568, 139781);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114637 AND `Item` IN (136551, 136554, 136568, 136569, 136574, 139781);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114715 AND `Item` IN (136568);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114783 AND `Item` IN (136551, 136568, 139781);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114792 AND `Item` IN (136568, 136569);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114801 AND `Item` IN (136551, 136554, 136568, 139781);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114802 AND `Item` IN (136551, 136554);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114803 AND `Item` IN (136551, 136554);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114804 AND `Item` IN (136551, 136554, 136568, 136574, 139781);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 115388 AND `Item` IN (136551, 136554);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 115406 AND `Item` IN (136551, 136568);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 115486 AND `Item` IN (136545, 136556, 136561, 136569, 136571, 151115, 151146, 151147, 151149, 151150, 151151, 151152, 151154, 151155, 151156, 151157);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 115488 AND `Item` IN (136545, 136556, 136561, 136569, 139781, 151146, 151148, 151149, 151150, 151151, 151153, 151154, 151155, 151156, 151157, 151159, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 115757 AND `Item` IN (136545, 136561, 151146, 151147, 151148, 151151, 151155, 151156, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 116550 AND `Item` IN (136551, 136554, 136568, 139781);

-- quest_details: 1 rows out, 0 rows back
DELETE FROM `quest_details` WHERE `ID` IN (44734);

-- quest_offer_reward: 2 rows out, 0 rows back
DELETE FROM `quest_offer_reward` WHERE `ID` IN (44734, 44735);

-- quest_request_items: 1 rows out, 0 rows back
DELETE FROM `quest_request_items` WHERE `ID` IN (44734);

-- quest_template: 2 rows out, 0 rows back
DELETE FROM `quest_template` WHERE `ID` IN (44734, 44735);

-- quest_template_addon: 2 rows out, 0 rows back
DELETE FROM `quest_template_addon` WHERE `ID` IN (44734, 44735);

-- skinning_loot_template: 18 rows out, 0 rows back
DELETE FROM `skinning_loot_template` WHERE `Entry` = 114364 AND `Item` IN (124113, 124120, 124124, 124439, 129746);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 115417 AND `Item` IN (124113, 124124, 124438, 124439);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 115484 AND `Item` IN (124113, 124438, 124439, 129746);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 115831 AND `Item` IN (124113, 124120, 124124, 124439, 129746);

-- smart_scripts: 145 rows out, 0 rows back
DELETE FROM `smart_scripts` WHERE `entryorguid` = -6003636 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = -6003636 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114324 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114334 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114338 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114364 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114364 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114526 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114526 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114526 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114541 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114541 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114541 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114541 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114542 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114542 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114542 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114542 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114542 AND `source_type` = 0 AND `id` = 4 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114544 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114544 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114544 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114544 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114552 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114552 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114552 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114552 AND `source_type` = 0 AND `id` = 3 AND `link` IN (4);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114552 AND `source_type` = 0 AND `id` = 4 AND `link` IN (5);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114552 AND `source_type` = 0 AND `id` = 5 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114554 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114554 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114554 AND `source_type` = 0 AND `id` = 3 AND `link` IN (4);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114554 AND `source_type` = 0 AND `id` = 4 AND `link` IN (5);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114554 AND `source_type` = 0 AND `id` = 5 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114584 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114584 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114584 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114584 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114624 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114624 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114624 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114625 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114625 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114625 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114625 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114626 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114626 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114626 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114626 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114627 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114627 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114627 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114627 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114628 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114629 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114629 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114632 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114632 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114633 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114633 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114634 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114634 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114634 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114636 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114636 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114636 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114637 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114637 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114637 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114637 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114650 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114650 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114714 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114714 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114715 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114715 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114716 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114716 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114783 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114783 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114783 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114783 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114783 AND `source_type` = 0 AND `id` = 4 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114783 AND `source_type` = 0 AND `id` = 5 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114792 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114792 AND `source_type` = 0 AND `id` = 1 AND `link` IN (2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114792 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114792 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114792 AND `source_type` = 0 AND `id` = 4 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114794 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114794 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114796 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114796 AND `source_type` = 0 AND `id` = 1 AND `link` IN (2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114796 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114796 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114796 AND `source_type` = 0 AND `id` = 4 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114796 AND `source_type` = 0 AND `id` = 5 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114799 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114801 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114801 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114801 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114802 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114803 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114803 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114803 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114803 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114804 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114804 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115019 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115019 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115020 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115115 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115115 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115417 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115417 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115417 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115418 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115418 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115418 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115419 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115419 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115419 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115484 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115484 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115484 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115486 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115486 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115488 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115488 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115488 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115757 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115757 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115765 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115765 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115765 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115831 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 116549 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 116549 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 116549 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 116549 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 116550 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 116550 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 116550 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 116574 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 116574 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);

-- spell_cone: 12 rows out, 0 rows back
DELETE FROM `spell_cone` WHERE `ID` IN (227339, 227493, 227672, 228603, 228625, 228785, 228986, 229151, 229608, 229623, 230002, 241774);

-- spell_dbc: 269 rows out, 0 rows back
DELETE FROM `spell_dbc` WHERE `ID` IN (189573, 217255, 217257, 227254, 227257, 227267, 227270, 227279, 227285, 227289, 227296, 227297, 227298, 227325, 227338, 227339, 227341, 227346, 227363, 227404, 227405, 227410, 227415, 227416, 227420, 227422, 227423, 227434, 227447, 227449, 227457, 227461, 227463, 227466, 227469, 227471, 227472, 227473, 227493, 227497, 227502, 227505, 227507, 227508, 227523, 227529, 227532, 227542, 227543, 227545, 227568, 227575, 227578, 227592, 227615, 227616, 227618, 227620, 227621, 227628, 227641, 227644, 227646, 227651, 227672, 227693, 227736, 227742, 227776, 227777, 227779, 227780, 227783, 227789, 227799, 227800, 227806, 227809, 227817, 227823, 227832, 227844, 227845, 227851, 227898, 227900, 227909, 227917, 227925, 227927, 227965, 227966, 227977, 227981, 227983, 227985, 227987, 227999, 228000, 228001, 228009, 228010, 228011, 228013, 228017, 228019, 228025, 228026, 228086, 228161, 228164, 228193, 228197, 228215, 228221, 228239, 228241, 228249, 228252, 228254, 228255, 228257, 228262, 228269, 228273, 228276, 228277, 228278, 228279, 228280, 228320, 228334, 228339, 228362, 228389, 228396, 228521, 228524, 228526, 228528, 228554, 228559, 228567, 228571, 228572, 228602, 228603, 228608, 228610, 228625, 228637, 228650, 228700, 228729, 228738, 228785, 228787, 228790, 228792, 228793, 228796, 228800, 228829, 228834, 228835, 228837, 228839, 228844, 228852, 228864, 228895, 228958, 228985, 228986, 228991, 228995, 228998, 229007, 229083, 229151, 229159, 229161, 229243, 229244, 229248, 229249, 229285, 229298, 229307, 229384, 229392, 229426, 229427, 229429, 229489, 229495, 229499, 229544, 229545, 229546);
DELETE FROM `spell_dbc` WHERE `ID` IN (229558, 229559, 229560, 229562, 229563, 229564, 229567, 229568, 229570, 229595, 229597, 229607, 229608, 229611, 229620, 229621, 229622, 229623, 229679, 229680, 229692, 229693, 229698, 229704, 229705, 229706, 229711, 229714, 229716, 229905, 229906, 229911, 230002, 230043, 230050, 230084, 230089, 230161, 230162, 230240, 230280, 230297, 231048, 231428, 232083, 232084, 232115, 232135, 232142, 232144, 232153, 232154, 232156, 232271, 232274, 232406, 232685, 232686, 232695, 233210, 238566, 238605, 238606, 241774, 241784, 241788, 241801, 241828, 242894);

-- spell_target_position: 1 rows out, 0 rows back
DELETE FROM `spell_target_position` WHERE `ID` = 232406 AND `EffectIndex` IN (0);

-- waypoint_data: 114 rows out, 0 rows back
DELETE FROM `waypoint_data` WHERE `id` = 60036060 AND `point` IN (1, 2, 3);
DELETE FROM `waypoint_data` WHERE `id` = 60036180 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60036480 AND `point` IN (1, 2, 3);
DELETE FROM `waypoint_data` WHERE `id` = 60036540 AND `point` IN (1, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 60036650 AND `point` IN (1, 2);
DELETE FROM `waypoint_data` WHERE `id` = 60036740 AND `point` IN (1, 2, 3, 4, 5, 6, 7);
DELETE FROM `waypoint_data` WHERE `id` = 60037240 AND `point` IN (1, 2, 3);
DELETE FROM `waypoint_data` WHERE `id` = 60037280 AND `point` IN (1, 2, 3, 4, 5, 6, 7);
DELETE FROM `waypoint_data` WHERE `id` = 60037590 AND `point` IN (1, 10, 11, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 60037750 AND `point` IN (1, 2);
DELETE FROM `waypoint_data` WHERE `id` = 60038400 AND `point` IN (1, 2);
DELETE FROM `waypoint_data` WHERE `id` = 60038460 AND `point` IN (1, 2, 3, 4, 5, 6);
DELETE FROM `waypoint_data` WHERE `id` = 60039630 AND `point` IN (1, 2, 3);
DELETE FROM `waypoint_data` WHERE `id` = 60039800 AND `point` IN (1, 2, 3, 4, 5);
DELETE FROM `waypoint_data` WHERE `id` = 60040280 AND `point` IN (1, 2, 3, 4, 5, 6);
DELETE FROM `waypoint_data` WHERE `id` = 60041210 AND `point` IN (1, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 60041310 AND `point` IN (1, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 60042110 AND `point` IN (1, 2, 3, 4, 5, 6, 7, 8);
DELETE FROM `waypoint_data` WHERE `id` = 60042350 AND `point` IN (1, 2, 3, 4, 5);
DELETE FROM `waypoint_data` WHERE `id` = 60042370 AND `point` IN (1, 10, 2, 3, 4, 5, 6, 7, 8, 9);
