-- Undo of step 1 of the Broken Isles port (EyeOfAzshara).
-- Made by BrokenIsles/tools/sim_stage.py from the live rows BEFORE the apply: make it again right before applying.
-- Rows the files add go, rows they change or remove come back.

-- areatrigger: 2 rows out, 0 rows back
DELETE FROM `areatrigger` WHERE `entry` IN (10700, 10701);

-- areatrigger_teleport: 2 rows out, 0 rows back
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (10700, 10701);

-- creature: 553 rows out, 0 rows back
DELETE FROM `creature` WHERE `guid` IN (5900901, 5900902, 5900903, 5900904, 5900905, 5900906, 5900907, 5900908, 5900909, 5900910, 5900911, 5900912, 5900913, 5900914, 5900915, 5900917, 5900918, 5900920, 5900921, 5900922, 5900923, 5900924, 5900925, 5900926, 5900927, 5900928, 5900929, 5900930, 5900931, 5900932, 5900933, 5900934, 5900935, 5900936, 5900937, 5900938, 5900939, 5900940, 5900941, 5900942, 5900944, 5900945, 5900946, 5900947, 5900948, 5900949, 5900950, 5900951, 5900952, 5900953, 5900954, 5900955, 5900956, 5900957, 5900958, 5900959, 5900960, 5900961, 5900962, 5900963, 5900964, 5900965, 5900966, 5900967, 5900968, 5900970, 5900972, 5900973, 5900980, 5900982, 5900987, 5900991, 5900992, 5900993, 5900994, 5900995, 5900997, 5900998, 5900999, 5901000, 5901001, 5901002, 5901003, 5901004, 5901005, 5901006, 5901007, 5901008, 5901009, 5901010, 5901011, 5901012, 5901013, 5901014, 5901015, 5901016, 5901017, 5901018, 5901019, 5901020, 5901021, 5901022, 5901023, 5901024, 5901025, 5901026, 5901027, 5901028, 5901029, 5901030, 5901031, 5901032, 5901033, 5901034, 5901035, 5901036, 5901037, 5901038, 5901039, 5901040, 5901043, 5901045, 5901047, 5901048, 5901049, 5901050, 5901051, 5901052, 5901053, 5901054, 5901055, 5901056, 5901057, 5901058, 5901059, 5901060, 5901061, 5901062, 5901063, 5901064, 5901065, 5901066, 5901067, 5901068, 5901069, 5901070, 5901071, 5901072, 5901073, 5901074, 5901075, 5901076, 5901077, 5901078, 5901079, 5901080, 5901081, 5901082, 5901083, 5901084, 5901085, 5901086, 5901087, 5901088, 5901089, 5901090, 5901091, 5901092, 5901093, 5901094, 5901095, 5901096, 5901097, 5901098, 5901099, 5901100, 5901101, 5901102, 5901103, 5901104, 5901105, 5901106, 5901107, 5901108, 5901109, 5901110, 5901111, 5901112, 5901113, 5901114, 5901115, 5901116, 5901117, 5901118, 5901119, 5901120, 5901121, 5901122, 5901123, 5901124)
    AND `id` IN (91786, 91787, 91788, 91790, 91792, 91793, 91794, 91796, 91808, 95920, 95940, 95947, 97170, 97172, 97173, 97263, 99629, 99630, 99901, 99908, 100688, 101411, 101414, 106780, 106785, 106786, 106787, 106847, 108541, 108543);
DELETE FROM `creature` WHERE `guid` IN (5901125, 5901126, 5901127, 5901128, 5901129, 5901130, 5901131, 5901132, 5901133, 5901134, 5901135, 5901136, 5901137, 5901138, 5901139, 5901140, 5901141, 5901142, 5901143, 5901144, 5901145, 5901146, 5901147, 5901148, 5901149, 5901150, 5901151, 5901152, 5901153, 5901154, 5901155, 5901156, 5901157, 5901158, 5901159, 5901160, 5901161, 5901162, 5901163, 5901164, 5901165, 5901166, 5901167, 5901168, 5901169, 5901170, 5901171, 5901172, 5901173, 5901174, 5901175, 5901176, 5901177, 5901178, 5901179, 5901180, 5901181, 5901182, 5901183, 5901184, 5901185, 5901186, 5901187, 5901188, 5901189, 5901190, 5901191, 5901192, 5901193, 5901194, 5901195, 5901196, 5901197, 5901198, 5901199, 5901200, 5901201, 5901202, 5901203, 5901204, 5901205, 5901206, 5901207, 5901208, 5901209, 5901210, 5901211, 5901212, 5901213, 5901214, 5901215, 5901216, 5901217, 5901218, 5901219, 5901220, 5901221, 5901222, 5901223, 5901224, 5901225, 5901226, 5901227, 5901228, 5901229, 5901230, 5901231, 5901232, 5901233, 5901234, 5901235, 5901236, 5901237, 5901238, 5901239, 5901240, 5901242, 5901243, 5901245, 5901246, 5901248, 5901249, 5901250, 5901251, 5901252, 5901253, 5901254, 5901256, 5901257, 5901258, 5901259, 5901260, 5901262, 5901264, 5901265, 5901266, 5901267, 5901268, 5901269, 5901271, 5901272, 5901273, 5901277, 5901278, 5901279, 5901281, 5901282, 5901284, 5901285, 5901286, 5901289, 5901291, 5901294, 5901296, 5901297, 5901299, 5901310, 5901311, 5901312, 5901313, 5901314, 5901315, 5901316, 5901317, 5901318, 5901319, 5901320, 5901321, 5901322, 5901323, 5901324, 5901327, 5901328, 5901329, 5901330, 5901331, 5901332, 5901333, 5901334, 5901335, 5901336, 5901337, 5901338, 5901339, 5901340, 5901341, 5901342, 5901343, 5901344, 5901345, 5901346, 5901347, 5901348, 5901349, 5901350, 5901351, 5901352, 5901353, 5901354, 5901355)
    AND `id` IN (91781, 91782, 91783, 91785, 91786, 91787, 91790, 91792, 91793, 91794, 91796, 95861, 95939, 95940, 97172, 97263, 99629, 99630, 99908, 100216, 100688, 101414, 106785, 106786, 106787);
DELETE FROM `creature` WHERE `guid` IN (5901356, 5901357, 5901358, 5901359, 5901360, 5901361, 5901362, 5901363, 5901364, 5901365, 5901366, 5901367, 5901368, 5901369, 5901370, 5901371, 5901372, 5901373, 5901374, 5901375, 5901376, 5901377, 5901378, 5901379, 5901380, 5901381, 5901382, 5901383, 5901384, 5901385, 5901386, 5901387, 5901388, 5901389, 5901390, 5901391, 5901392, 5901393, 5901394, 5901395, 5901396, 5901397, 5901398, 5901399, 5901400, 5901401, 5901402, 5901403, 5901404, 5901405, 5901406, 5901407, 5901408, 5901409, 5901410, 5901411, 5901412, 5901413, 5901414, 5901415, 5901416, 5901417, 5901418, 5901419, 5901420, 5901422, 5901423, 5901424, 5901425, 5901426, 5901427, 5901428, 5901429, 5901430, 5901431, 5901432, 5901433, 5901434, 5901435, 5901436, 5901437, 5901438, 5901439, 5901440, 5901441, 5901442, 5901443, 5901444, 5901445, 5901446, 5901447, 5901448, 5901449, 5901450, 5901451, 5901452, 5901453, 5901454, 5901455, 5901456, 5901457, 5901458, 5901459, 5901460, 5901461, 5901462, 5901463, 5901464, 5901465, 5901466, 5901467, 5901468, 5901469, 5901470, 5901471, 5901472, 5901473, 5901474, 5901475, 5901476, 5901477, 5901478, 5901479, 5901480, 5901481, 5901482, 5901483, 5901484, 5901485, 5901486, 5901487, 5901488, 5901489, 5901490, 5901492, 5901493, 5901494, 5901495, 5901496, 5901497, 5901498, 5901499, 5901500, 5901501, 5901502, 5901503, 5901505, 5901506, 5901507, 5901508, 5901509, 5901510, 5901511)
    AND `id` IN (91781, 91782, 91783, 91784, 91785, 91786, 91787, 91789, 91794, 91796, 91797, 95861, 95939, 96028, 97063, 97171, 97172, 97173, 98173, 99629, 99908, 100216, 100248, 100249, 100250, 101414, 101467, 106785, 106786, 106787);

-- creature_addon: 510 rows out, 0 rows back
DELETE FROM `creature_addon` WHERE `guid` IN (5900906, 5900907, 5900909, 5900910, 5900911, 5900912, 5900913, 5900914, 5900915, 5900917, 5900918, 5900920, 5900921, 5900922, 5900923, 5900924, 5900925, 5900926, 5900927, 5900928, 5900929, 5900930, 5900931, 5900932, 5900933, 5900934, 5900935, 5900936, 5900937, 5900938, 5900939, 5900940, 5900941, 5900942, 5900944, 5900945, 5900946, 5900947, 5900948, 5900949, 5900950, 5900951, 5900952, 5900953, 5900954, 5900955, 5900956, 5900957, 5900958, 5900959, 5900960, 5900961, 5900962, 5900963, 5900964, 5900965, 5900966, 5900967, 5900968, 5900980, 5900991, 5900992, 5900994, 5900995, 5900997, 5900998, 5900999, 5901000, 5901001, 5901002, 5901003, 5901004, 5901005, 5901006, 5901007, 5901008, 5901009, 5901010, 5901011, 5901012, 5901013, 5901014, 5901015, 5901016, 5901017, 5901018, 5901019, 5901020, 5901021, 5901022, 5901023, 5901024, 5901025, 5901026, 5901027, 5901028, 5901029, 5901030, 5901031, 5901032, 5901033, 5901034, 5901035, 5901036, 5901037, 5901038, 5901039, 5901040, 5901043, 5901045, 5901047, 5901048, 5901049, 5901058, 5901059, 5901060, 5901061, 5901062, 5901063, 5901064, 5901065, 5901066, 5901067, 5901068, 5901069, 5901070, 5901071, 5901072, 5901073, 5901074, 5901075, 5901076, 5901077, 5901078, 5901079, 5901080, 5901081, 5901082, 5901083, 5901084, 5901085, 5901086, 5901087, 5901088, 5901090, 5901091, 5901092, 5901093, 5901094, 5901095, 5901096, 5901098, 5901100, 5901101, 5901102, 5901103, 5901104, 5901105, 5901106, 5901107, 5901108, 5901109, 5901110, 5901111, 5901112, 5901114, 5901115, 5901116, 5901117, 5901118, 5901119, 5901120, 5901121, 5901122, 5901123, 5901124, 5901125, 5901126, 5901127, 5901128, 5901129, 5901130, 5901132, 5901133, 5901134, 5901135, 5901136, 5901137, 5901138, 5901140, 5901141, 5901142, 5901143, 5901144, 5901145, 5901146, 5901147, 5901148, 5901149, 5901150);
DELETE FROM `creature_addon` WHERE `guid` IN (5901151, 5901152, 5901153, 5901154, 5901155, 5901156, 5901157, 5901158, 5901159, 5901160, 5901161, 5901162, 5901163, 5901164, 5901165, 5901166, 5901167, 5901168, 5901169, 5901170, 5901171, 5901172, 5901173, 5901174, 5901175, 5901176, 5901177, 5901178, 5901179, 5901180, 5901181, 5901182, 5901183, 5901184, 5901185, 5901186, 5901187, 5901188, 5901189, 5901190, 5901191, 5901192, 5901193, 5901194, 5901195, 5901196, 5901197, 5901198, 5901199, 5901200, 5901201, 5901202, 5901203, 5901204, 5901205, 5901206, 5901207, 5901208, 5901209, 5901210, 5901211, 5901212, 5901213, 5901214, 5901215, 5901216, 5901217, 5901218, 5901219, 5901220, 5901221, 5901222, 5901223, 5901224, 5901225, 5901226, 5901227, 5901228, 5901229, 5901230, 5901231, 5901232, 5901233, 5901234, 5901235, 5901236, 5901237, 5901238, 5901239, 5901240, 5901242, 5901243, 5901245, 5901246, 5901248, 5901249, 5901250, 5901251, 5901252, 5901253, 5901254, 5901256, 5901257, 5901258, 5901259, 5901260, 5901262, 5901264, 5901265, 5901266, 5901267, 5901268, 5901269, 5901271, 5901272, 5901273, 5901277, 5901278, 5901279, 5901281, 5901282, 5901284, 5901285, 5901286, 5901289, 5901291, 5901294, 5901296, 5901297, 5901299, 5901310, 5901311, 5901312, 5901313, 5901314, 5901315, 5901316, 5901317, 5901318, 5901319, 5901320, 5901321, 5901322, 5901323, 5901324, 5901327, 5901328, 5901329, 5901330, 5901331, 5901332, 5901333, 5901334, 5901335, 5901336, 5901337, 5901338, 5901339, 5901340, 5901341, 5901342, 5901343, 5901344, 5901345, 5901346, 5901347, 5901348, 5901349, 5901350, 5901351, 5901352, 5901353, 5901354, 5901355, 5901356, 5901357, 5901358, 5901359, 5901360, 5901361, 5901362, 5901363, 5901364, 5901365, 5901366, 5901367, 5901368, 5901369, 5901370, 5901371, 5901372, 5901373, 5901374, 5901375, 5901376, 5901377, 5901378, 5901379, 5901380, 5901381);
DELETE FROM `creature_addon` WHERE `guid` IN (5901382, 5901383, 5901384, 5901385, 5901386, 5901387, 5901388, 5901389, 5901390, 5901391, 5901392, 5901393, 5901394, 5901395, 5901396, 5901397, 5901398, 5901399, 5901400, 5901401, 5901402, 5901403, 5901404, 5901405, 5901406, 5901407, 5901408, 5901409, 5901410, 5901411, 5901412, 5901413, 5901414, 5901415, 5901416, 5901417, 5901418, 5901419, 5901420, 5901422, 5901423, 5901424, 5901425, 5901426, 5901427, 5901428, 5901429, 5901430, 5901431, 5901432, 5901433, 5901434, 5901435, 5901436, 5901437, 5901438, 5901439, 5901440, 5901441, 5901442, 5901443, 5901444, 5901445, 5901446, 5901447, 5901448, 5901449, 5901450, 5901451, 5901452, 5901453, 5901454, 5901455, 5901456, 5901457, 5901458, 5901459, 5901460, 5901461, 5901462, 5901463, 5901464, 5901465, 5901466, 5901467, 5901468, 5901469, 5901470, 5901471, 5901472, 5901473, 5901474, 5901475, 5901476, 5901477, 5901478, 5901479, 5901480, 5901481, 5901482, 5901483, 5901487, 5901488, 5901489, 5901490, 5901492, 5901493, 5901505, 5901510, 5901511);

-- creature_equip_template: 20 rows out, 0 rows back
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 100216 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 100248 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 100249 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 100250 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 106785 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 106786 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 106787 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 91781 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 91783 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 91784 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 91789 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 95861 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 95940 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 97170 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 97171 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 97264 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 97269 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98173 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99629 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99630 AND `ID` IN (1);

-- creature_loot_template: 341 rows out, 0 rows back
DELETE FROM `creature_loot_template` WHERE `Entry` = 100216 AND `Item` = 121046 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100216 AND `Item` = 121334 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100216 AND `Item` = 121350 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100216 AND `Item` = 121352 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100216 AND `Item` = 121358 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100216 AND `Item` = 121359 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100216 AND `Item` = 121366 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100216 AND `Item` = 121394 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100216 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100216 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100216 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100216 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100216 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100216 AND `Item` = 140220 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100216 AND `Item` = 140224 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100216 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100216 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100248 AND `Item` = 121370 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100248 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100248 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100248 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100249 AND `Item` = 121336 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100249 AND `Item` = 121356 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100249 AND `Item` = 140226 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100249 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100249 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100250 AND `Item` = 121051 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100250 AND `Item` = 121357 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100250 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100250 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100250 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101411 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101411 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101411 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101411 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101411 AND `Item` = 137781 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101411 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101411 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101414 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101414 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101414 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101414 AND `Item` = 138993 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101414 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101414 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101467 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101467 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101467 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101467 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101467 AND `Item` = 137726 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101467 AND `Item` = 137781 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101467 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101467 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106785 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106785 AND `Item` = 137726 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106785 AND `Item` = 138003 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106785 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106785 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106786 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106786 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106786 AND `Item` = 137726 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106786 AND `Item` = 138004 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106786 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106786 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106787 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106787 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106787 AND `Item` = 137726 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106787 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106787 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108541 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108541 AND `Item` = 132237 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108541 AND `Item` = 132238 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108541 AND `Item` = 132239 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108541 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108541 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108543 AND `Item` = 132237 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108543 AND `Item` = 132238 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108543 AND `Item` = 132239 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108543 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 108543 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91781 AND `Item` = 121332 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91781 AND `Item` = 121333 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91781 AND `Item` = 121335 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91781 AND `Item` = 121340 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91781 AND `Item` = 121343 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91781 AND `Item` = 121346 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91781 AND `Item` = 121350 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91781 AND `Item` = 121351 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91781 AND `Item` = 124124 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91781 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91781 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91781 AND `Item` = 151157 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91781 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91781 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91782 AND `Item` = 121019 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91782 AND `Item` = 121040 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91782 AND `Item` = 121332 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91782 AND `Item` = 121356 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91782 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91782 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91782 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91782 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91783 AND `Item` = 121023 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91783 AND `Item` = 121043 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91783 AND `Item` = 121047 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91783 AND `Item` = 121332 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91783 AND `Item` = 121333 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91783 AND `Item` = 121340 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91783 AND `Item` = 121348 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91783 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91783 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91783 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91783 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91783 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91783 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91784 AND `Item` = 134223 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91784 AND `Item` = 134240 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91784 AND `Item` = 134251 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91784 AND `Item` = 134261 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91784 AND `Item` = 134441 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91784 AND `Item` = 134484 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91784 AND `Item` = 134492 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91784 AND `Item` = 137360 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91784 AND `Item` = 137361 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91784 AND `Item` = 137362 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91784 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91784 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91785 AND `Item` = 124115 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91785 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91785 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91785 AND `Item` = 129862 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91785 AND `Item` = 129894 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91785 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91785 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91785 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91785 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91785 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91786 AND `Item` = 121023 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91786 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91786 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91786 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91786 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91786 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91786 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91787 AND `Item` = 124121 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91787 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91787 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91787 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91787 AND `Item` = 132192 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91787 AND `Item` = 132193 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91787 AND `Item` = 132225 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91787 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91787 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91788 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91788 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91788 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91788 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91788 AND `Item` = 141032 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91788 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91788 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91789 AND `Item` = 134230 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91789 AND `Item` = 134238 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91789 AND `Item` = 134253 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91789 AND `Item` = 134263 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91789 AND `Item` = 134433 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91789 AND `Item` = 134471 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91789 AND `Item` = 134505 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91789 AND `Item` = 134525 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91789 AND `Item` = 137364 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91789 AND `Item` = 137367 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91789 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91789 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91790 AND `Item` = 121007 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91790 AND `Item` = 124121 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91790 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91790 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91790 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91790 AND `Item` = 132193 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91790 AND `Item` = 134239 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91790 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91790 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91792 AND `Item` = 121002 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91792 AND `Item` = 121008 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91792 AND `Item` = 121021 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91792 AND `Item` = 121048 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91792 AND `Item` = 124121 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91792 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91792 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91792 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91792 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91792 AND `Item` = 132225 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91792 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91792 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91793 AND `Item` = 124115 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91793 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91793 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91793 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91793 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91794 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91794 AND `Item` = 137726 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91794 AND `Item` = 138003 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91794 AND `Item` = 138010 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91794 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91794 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91796 AND `Item` = 121024 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91796 AND `Item` = 121350 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91796 AND `Item` = 121368 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91796 AND `Item` = 121392 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91796 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91796 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91796 AND `Item` = 141284 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91796 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91796 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91797 AND `Item` = 134406 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91797 AND `Item` = 134428 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91797 AND `Item` = 134456 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91797 AND `Item` = 134514 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91797 AND `Item` = 134539 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91797 AND `Item` = 137368 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91797 AND `Item` = 137369 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91797 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91797 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91808 AND `Item` = 127929 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91808 AND `Item` = 134228 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91808 AND `Item` = 134239 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91808 AND `Item` = 134256 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91808 AND `Item` = 134260 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91808 AND `Item` = 134438 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91808 AND `Item` = 134465 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91808 AND `Item` = 134508 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91808 AND `Item` = 136705 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91808 AND `Item` = 137372 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91808 AND `Item` = 137373 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91808 AND `Item` = 137825 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91808 AND `Item` = 137877 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91808 AND `Item` = 141592 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91808 AND `Item` = 141916 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91808 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91808 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95861 AND `Item` = 121020 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95861 AND `Item` = 121047 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95861 AND `Item` = 121334 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95861 AND `Item` = 121341 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95861 AND `Item` = 121357 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95861 AND `Item` = 121360 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95861 AND `Item` = 121367 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95861 AND `Item` = 121408 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95861 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95861 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95861 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95861 AND `Item` = 140220 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95861 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95861 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95920 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95920 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95920 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95920 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95920 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95920 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95939 AND `Item` = 121001 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95939 AND `Item` = 121028 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95939 AND `Item` = 121336 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95939 AND `Item` = 121366 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95939 AND `Item` = 121370 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95939 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95939 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95939 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95940 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95940 AND `Item` = 137726 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95940 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95940 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95947 AND `Item` = 121023 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95947 AND `Item` = 121024 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95947 AND `Item` = 121049 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95947 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95947 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95947 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95947 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95947 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95947 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96028 AND `Item` = 127929 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96028 AND `Item` = 134225 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96028 AND `Item` = 134237 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96028 AND `Item` = 134255 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96028 AND `Item` = 134259 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96028 AND `Item` = 134417 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96028 AND `Item` = 134459 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96028 AND `Item` = 134478 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96028 AND `Item` = 134497 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96028 AND `Item` = 134512 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96028 AND `Item` = 134532 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96028 AND `Item` = 136705 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96028 AND `Item` = 137378 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96028 AND `Item` = 137825 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96028 AND `Item` = 137877 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96028 AND `Item` = 141592 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96028 AND `Item` = 141916 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96028 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96028 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97170 AND `Item` = 121355 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97170 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97170 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97170 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97170 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97171 AND `Item` = 121346 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97171 AND `Item` = 121347 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97171 AND `Item` = 121355 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97171 AND `Item` = 124121 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97171 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97171 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97171 AND `Item` = 132193 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97171 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97171 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97171 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97171 AND `Item` = 141051 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97171 AND `Item` = 141284 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97171 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97171 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97172 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97172 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97172 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97172 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97172 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97173 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97173 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97173 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97173 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97173 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97173 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98173 AND `Item` = 121049 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98173 AND `Item` = 121055 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98173 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98173 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98173 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99629 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99629 AND `Item` = 137726 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99629 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99629 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99630 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99630 AND `Item` = 137726 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99630 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99630 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);

-- creature_model_info: 39 rows out, 0 rows back
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (29934, 31183, 45494, 45568, 51124, 51219, 51409, 55459, 55460, 60790, 61620, 65110, 65114, 65145, 65146, 66063, 66152, 66153, 66163, 66397, 66499, 66508, 66509, 66510, 66511, 66534, 66535, 66536, 66741, 66813, 66815, 66819, 66820, 67197, 67254, 69148, 885001, 885002, 885003);

-- creature_questender: 1 rows out, 0 rows back
DELETE FROM `creature_questender` WHERE `id` = 106780 AND `quest` IN (38286);

-- creature_questitem: 57 rows out, 0 rows back
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 100216 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 100248 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 100249 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 100250 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 101411 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 101414 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 101467 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 91781 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 91782 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 91783 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 91784 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 91785 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 91787 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 91789 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 91790 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 91792 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 91793 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 91796 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 91797 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 91808 AND `Idx` IN (0, 1, 2, 3, 4);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 95861 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 95920 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 95939 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 95947 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 96028 AND `Idx` IN (0, 1, 2, 3, 4, 5);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 97170 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 97171 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 97173 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 97269 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 98173 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 99300 AND `Idx` IN (0);

-- creature_queststarter: 1 rows out, 0 rows back
DELETE FROM `creature_queststarter` WHERE `id` = 91403 AND `quest` IN (38286);

-- creature_template: 59 rows out, 0 rows back
DELETE FROM `creature_template` WHERE `entry` IN (91781, 91782, 91783, 91784, 91785, 91786, 91787, 91788, 91789, 91790, 91792, 91793, 91794, 91796, 91797, 91808, 95861, 95920, 95939, 95940, 95947, 96028, 97063, 97170, 97171, 97172, 97173, 97259, 97260, 97263, 97264, 97269, 97673, 97691, 97739, 97844, 97916, 98173, 98293, 99300, 99629, 99630, 99852, 99901, 99908, 100216, 100248, 100249, 100250, 100688, 101411, 101414, 101467, 106780, 106785, 106786, 106787, 108541, 108543);

-- creature_template_addon: 46 rows out, 0 rows back
DELETE FROM `creature_template_addon` WHERE `entry` IN (91781, 91782, 91783, 91784, 91785, 91786, 91787, 91790, 91792, 91793, 91794, 91796, 91797, 91808, 95861, 95920, 95939, 95940, 95947, 96028, 97063, 97170, 97171, 97172, 97173, 97259, 97263, 97691, 97739, 97844, 98173, 99629, 99630, 99901, 99908, 100216, 100248, 100249, 100250, 100688, 101414, 101467, 106780, 106785, 106786, 106787);

-- creature_template_model: 81 rows out, 0 rows back
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100216 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100248 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100249 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100250 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100688 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101411 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101414 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101467 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106780 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106785 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106786 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106787 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 108541 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 108543 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91781 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91782 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91783 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91784 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91785 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91786 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91787 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91788 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91789 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91790 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91792 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91793 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91794 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91796 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91797 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91808 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95861 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95920 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95939 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95940 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95947 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96028 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97063 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97170 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97171 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97172 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97173 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97259 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97260 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97263 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97264 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97269 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97673 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97691 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97739 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97844 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97916 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98173 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98293 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99300 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99629 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99630 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99852 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99901 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99908 AND `Idx` IN (0, 1, 2);

-- creature_template_movement: 7 rows out, 0 rows back
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (91787, 96028, 97263, 97691, 97739, 97916, 99901);

-- creature_template_spell: 3 rows out, 0 rows back
DELETE FROM `creature_template_spell` WHERE `CreatureID` = 91781 AND `Index` IN (0, 1, 2);

-- creature_text: 49 rows out, 0 rows back
DELETE FROM `creature_text` WHERE `CreatureID` = 100216 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 100248 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 100249 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 100250 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91784 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91784 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91784 AND `GroupID` = 10 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91784 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91784 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91784 AND `GroupID` = 4 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 91784 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91784 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91784 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91784 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91784 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91789 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91789 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 91789 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91789 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91789 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91789 AND `GroupID` = 5 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 91789 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91797 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91797 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91797 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91797 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91797 AND `GroupID` = 4 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 91797 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91797 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91808 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91808 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96028 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96028 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96028 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96028 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96028 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96028 AND `GroupID` = 5 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 96028 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96028 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96028 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96028 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 97171 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 97171 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98173 AND `GroupID` = 0 AND `ID` IN (0);

-- dc_dungeon_mythic_profile: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` IN (1456);

-- dc_mplus_dungeons: 1 rows out, 0 rows back
DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` IN (1456);

-- dungeon_access_template: 3 rows out, 0 rows back
DELETE FROM `dungeon_access_template` WHERE `id` IN (298, 299, 300);

-- game_graveyard: 1 rows out, 0 rows back
DELETE FROM `game_graveyard` WHERE `ID` IN (6200);

-- game_tele: 2 rows out, 0 rows back
DELETE FROM `game_tele` WHERE `id` IN (10993, 10994);

-- gameobject: 24 rows out, 0 rows back
DELETE FROM `gameobject` WHERE `guid` IN (5900901, 5900902, 5900903, 5900904, 5900905, 5900906, 5900907, 5900908, 5900909, 5900910, 5900911, 5900912, 5900913, 5900914, 5900915, 5900916, 5900917, 5900918, 5900919, 5900920, 5900922, 5900923, 5906303, 5906304)
    AND `id` IN (240788, 244690, 246982, 246983, 248930, 252247);

-- gameobject_questitem: 1 rows out, 0 rows back
DELETE FROM `gameobject_questitem` WHERE `GameObjectEntry` = 248930 AND `Idx` IN (0);

-- gameobject_template: 5 rows out, 0 rows back
DELETE FROM `gameobject_template` WHERE `entry` IN (240788, 244690, 246982, 246983, 248930);

-- gameobject_template_addon: 5 rows out, 0 rows back
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (240788, 244690, 246982, 246983, 248930);

-- graveyard_zone: 1 rows out, 0 rows back
DELETE FROM `graveyard_zone` WHERE `ID` = 6200 AND `GhostZone` IN (8040);

-- instance_encounters: 15 rows out, 0 rows back
DELETE FROM `instance_encounters` WHERE `entry` IN (3000, 3001, 3002, 3003, 3004, 3005, 3006, 3007, 3008, 3009, 3010, 3011, 3012, 3013, 3014);

-- instance_template: 1 rows out, 0 rows back
DELETE FROM `instance_template` WHERE `map` IN (1456);

-- item_template: 20 rows out, 43 rows back
DELETE FROM `item_template` WHERE `entry` IN (127048, 127873, 127929, 129921, 130106, 132238, 132239, 134223, 134225, 134228, 134230, 134239, 134251, 134253, 134255, 134256, 134260, 134261, 134263, 134406, 134417, 134428, 134433, 134438, 134441, 134456, 134459, 134465, 134471, 134478, 134484, 134492, 134497, 134505, 134508, 134512, 134514, 134525, 134532, 134539, 136705, 137360, 137361, 137362, 137364, 137367, 137368, 137369, 137372, 137373, 137378, 137825, 137877, 138968, 138969, 138971, 138993, 138995, 139464, 140312, 141385, 141592, 141916);
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `FlagsExtra`, `BuyCount`, `BuyPrice`, `SellPrice`, `InventoryType`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`, `RequiredSkill`, `RequiredSkillRank`, `requiredspell`, `requiredhonorrank`, `RequiredCityRank`, `RequiredReputationFaction`, `RequiredReputationRank`, `maxcount`, `stackable`, `ContainerSlots`, `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`, `stat_type3`, `stat_value3`, `stat_type4`, `stat_value4`, `stat_type5`, `stat_value5`, `stat_type6`, `stat_value6`, `stat_type7`, `stat_value7`, `stat_type8`, `stat_value8`, `stat_type9`, `stat_value9`, `stat_type10`, `stat_value10`, `ScalingStatDistribution`, `ScalingStatValue`, `dmg_min1`, `dmg_max1`, `dmg_type1`, `dmg_min2`, `dmg_max2`, `dmg_type2`, `armor`, `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`, `delay`, `ammo_type`, `RangedModRange`, `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellppmRate_1`, `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`, `spellid_2`, `spelltrigger_2`, `spellcharges_2`, `spellppmRate_2`, `spellcooldown_2`, `spellcategory_2`, `spellcategorycooldown_2`, `spellid_3`, `spelltrigger_3`, `spellcharges_3`, `spellppmRate_3`, `spellcooldown_3`, `spellcategory_3`, `spellcategorycooldown_3`, `spellid_4`, `spelltrigger_4`, `spellcharges_4`, `spellppmRate_4`, `spellcooldown_4`, `spellcategory_4`, `spellcategorycooldown_4`, `spellid_5`, `spelltrigger_5`, `spellcharges_5`, `spellppmRate_5`, `spellcooldown_5`, `spellcategory_5`, `spellcategorycooldown_5`, `bonding`, `description`, `PageText`, `LanguageID`, `PageMaterial`, `startquest`, `lockid`, `Material`, `sheath`, `RandomProperty`, `RandomSuffix`, `block`, `itemset`, `MaxDurability`, `area`, `Map`, `BagFamily`, `TotemCategory`, `socketColor_1`, `socketContent_1`, `socketColor_2`, `socketContent_2`, `socketColor_3`, `socketContent_3`, `socketBonus`, `GemProperties`, `RequiredDisenchantSkill`, `ArmorDamageModifier`, `duration`, `ItemLimitCategory`, `HolidayId`, `ScriptName`, `DisenchantID`, `FoodType`, `minMoneyLoot`, `maxMoneyLoot`, `flagsCustom`, `VerifiedBuild`) VALUES
(134223, 4, 4, -1, 'Coralplate Chestguard', 145076, 2, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134225, 4, 4, -1, 'Coralplate Girdle', 150747, 2, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134228, 4, 4, -1, 'Coralplate Pauldrons', 145080, 2, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134230, 4, 4, -1, 'Coralplate Wristguard', 145081, 2, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134239, 4, 2, -1, 'Brinewashed Leather Grips', 145319, 2, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134251, 4, 3, -1, 'Sea Stalker''s Cinch', 150736, 2, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134253, 4, 3, -1, 'Sea Stalker''s Gloves', 145679, 2, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134255, 4, 3, -1, 'Sea Stalker''s Hood', 685011, 2, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134256, 4, 3, -1, 'Sea Stalker''s Leggings', 145681, 2, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134260, 4, 1, -1, 'Seawitch Hood', 685079, 2, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134261, 4, 1, -1, 'Seawitch Gloves', 145837, 2, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134263, 4, 1, -1, 'Seawitch Robes', 145845, 2, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134406, 4, 1, -1, 'Mainsail Cloak', 153600, 3, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134417, 4, 1, -1, 'Slippers of Martyrdom', 145263, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134428, 4, 1, -1, 'Rising Ocean Legwraps', 145267, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134433, 4, 1, -1, 'Cord of the Sea-Caller', 145262, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134438, 4, 2, -1, 'Tunic of the Pitiless Monstrosity', 144653, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134441, 4, 2, -1, 'Shellshock Footguards', 144668, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134456, 4, 2, -1, 'Taut Halyard Waistband', 150751, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134459, 4, 2, -1, 'Cuffs of the Arcane Storm', 144658, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134465, 4, 3, -1, 'Hydra Scale Sabatons', 145457, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134471, 4, 3, -1, 'Helm of Endless Dunes', 145339, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134478, 4, 3, -1, 'Thundercrush Pauldrons', 145340, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134484, 4, 3, -1, 'Crestrider Conduit Bracers', 145342, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134492, 4, 0, -1, 'Hatecoil Commander''s Amulet', 9360032, 3, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134497, 4, 0, -1, 'Stormcharged Choker', 9359994, 3, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134505, 4, 4, -1, 'Horizon Line Warboots', 145041, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134508, 4, 4, -1, 'Stormwake Handguards', 145043, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134512, 4, 4, -1, 'Casque of the Deep', 685013, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134514, 4, 4, -1, 'Keelhauler Legplates', 145045, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134525, 4, 0, -1, 'Seal of the Nazjatar Empire', 9408443, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134532, 4, 0, -1, 'Band of Fused Coral', 9408454, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134539, 4, 0, -1, 'Braided Silver Ring', 8629694, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137360, 4, 1, -1, 'Shoulderpads of Crashing Waves', 145269, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137361, 4, 4, -1, 'Roaring Shellbreaker Greatbelt', 145040, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137362, 4, 0, -1, 'Parjesh''s Medallion', 9362630, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137364, 4, 2, -1, 'Crashing Oceantide Mantle', 144657, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137367, 4, 0, -1, 'Stormsinger Fulmination Charge', 9362652, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137368, 4, 3, -1, 'Breastplate of Ten Lashes', 145337, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137369, 4, 0, -1, 'Giant Ornamental Pearl', 8237372, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137372, 4, 1, -1, 'Wristbands of the Swirling Deeps', 145268, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137373, 4, 0, -1, 'Tempered Egg of Serpentrix', 8516864, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137378, 4, 0, -1, 'Bottled Hurricane', 8134783, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL);

-- lfg_dungeon_template: 2 rows out, 0 rows back
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1174, 1175);

-- pickpocketing_loot_template: 394 rows out, 0 rows back
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 100216 AND `Item` IN (136546, 136547, 136562, 136569, 136572, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159, 151160, 151161, 151162, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 100248 AND `Item` IN (136546, 136547, 136562, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151164);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 100249 AND `Item` IN (136546, 136547, 136562, 136569, 139781, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151159);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 100250 AND `Item` IN (136546, 136547, 136562, 139781, 151115, 151146, 151147, 151148, 151149, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151162);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 101414 AND `Item` IN (136547, 136548, 136562, 136569, 136570, 136597, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151162, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 106785 AND `Item` IN (136546, 136547, 136562, 136569, 136572, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151160, 151161, 151164);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 106786 AND `Item` IN (136546, 136547, 136562, 136569, 136572, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151160, 151161, 151162);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 106787 AND `Item` IN (136546, 136547, 136562, 136569, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 91781 AND `Item` IN (136546, 136547, 136562, 136569, 136572, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159, 151160, 151161, 151162, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 91783 AND `Item` IN (136546, 136547, 136562, 136569, 136572, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159, 151160, 151161, 151162);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 91794 AND `Item` IN (136547, 136548, 136562, 136569, 136570, 136597, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159, 151161, 151162);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 95861 AND `Item` IN (136546, 136547, 136562, 136569, 136572, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159, 151160, 151162);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 95940 AND `Item` IN (136546, 136547, 136562, 136569, 136572, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159, 151160, 151161, 151162, 151163, 151165);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 97170 AND `Item` IN (136546, 136547, 136562, 136569, 136572, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151160, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 97171 AND `Item` IN (136546, 136547, 136562, 136569, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 97173 AND `Item` IN (136547, 136569, 151148, 151150, 151153, 151156, 151157);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 98173 AND `Item` IN (136546, 136547, 136572, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151160, 151162);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 99629 AND `Item` IN (136546, 136547, 136562, 136569, 136572, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151160, 151162, 151163, 151164);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 99630 AND `Item` IN (136546, 136547, 136562, 136569, 136572, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151164, 151165);

-- quest_details: 1 rows out, 0 rows back
DELETE FROM `quest_details` WHERE `ID` IN (38286);

-- quest_offer_reward: 1 rows out, 0 rows back
DELETE FROM `quest_offer_reward` WHERE `ID` IN (38286);

-- quest_template: 1 rows out, 0 rows back
DELETE FROM `quest_template` WHERE `ID` IN (38286);

-- quest_template_addon: 1 rows out, 0 rows back
DELETE FROM `quest_template_addon` WHERE `ID` IN (38286);

-- skinning_loot_template: 34 rows out, 0 rows back
DELETE FROM `skinning_loot_template` WHERE `Entry` = 101411 AND `Item` IN (124115, 124438, 129746, 129894);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 101467 AND `Item` IN (124115, 124124, 124438, 129894);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91785 AND `Item` IN (124115, 124124, 124438, 129894);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91787 AND `Item` IN (124113, 124124, 124438, 129746, 129888);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91792 AND `Item` IN (124115, 124124, 124438, 124439, 129746, 129862, 129894);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91793 AND `Item` IN (124115, 124124, 124438, 129746, 129894);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91808 AND `Item` IN (124115, 124124, 124439, 129865, 129894);

-- smart_scripts: 63 rows out, 0 rows back
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100216 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100216 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100216 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 101411 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 101411 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 101414 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 101467 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 101467 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 101467 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 106785 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 106786 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 106787 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108541 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108541 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108543 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91781 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91781 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91782 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91782 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91783 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91783 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91783 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91785 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91785 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91785 AND `source_type` = 0 AND `id` = 2 AND `link` IN (3);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91785 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91785 AND `source_type` = 0 AND `id` = 4 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91786 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91787 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91788 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91790 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91790 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91793 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91793 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91793 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91794 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91796 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 95861 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 95861 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 95920 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 95939 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 95940 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 95947 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97170 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97170 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97170 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97171 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97171 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97171 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97171 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97172 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97172 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97172 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97173 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97173 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97264 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97269 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97269 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98293 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99300 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99300 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99629 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99630 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);

-- spell_area: 4 rows out, 0 rows back
DELETE FROM `spell_area` WHERE `spell` = 191815 AND `area` = 8040 AND `quest_start` = 0 AND `aura_spell` = 0 AND `racemask` = 0 AND `gender` IN (2);
DELETE FROM `spell_area` WHERE `spell` = 191816 AND `area` = 8040 AND `quest_start` = 0 AND `aura_spell` = 0 AND `racemask` = 0 AND `gender` IN (2);
DELETE FROM `spell_area` WHERE `spell` = 212614 AND `area` = 8040 AND `quest_start` = 0 AND `aura_spell` = 0 AND `racemask` = 0 AND `gender` IN (2);
DELETE FROM `spell_area` WHERE `spell` = 212615 AND `area` = 8040 AND `quest_start` = 0 AND `aura_spell` = 0 AND `racemask` = 0 AND `gender` IN (2);

-- spell_cone: 3 rows out, 0 rows back
DELETE FROM `spell_cone` WHERE `ID` IN (195094, 195473, 196129);

-- spell_dbc: 164 rows out, 0 rows back
DELETE FROM `spell_dbc` WHERE `ID` IN (161837, 188335, 191798, 191815, 191816, 191841, 191843, 191845, 191847, 191848, 191850, 191855, 191856, 191873, 191900, 191919, 191946, 191975, 191977, 192003, 192005, 192007, 192041, 192050, 192072, 192073, 192094, 192131, 192135, 192138, 192617, 192619, 192632, 192673, 192675, 192680, 192696, 192706, 192708, 192753, 192794, 192796, 192801, 192985, 193014, 193018, 193047, 193051, 193054, 193055, 193088, 193093, 193152, 193153, 193159, 193167, 193171, 193175, 193183, 193196, 193491, 193597, 193611, 193624, 193636, 193682, 193683, 193698, 193700, 193712, 193716, 193717, 194712, 194899, 195037, 195046, 195094, 195103, 195104, 195105, 195108, 195109, 195129, 195165, 195172, 195217, 195232, 195234, 195253, 195284, 195396, 195473, 195528, 195541, 195561, 195595, 195801, 195832, 195910, 195944, 196027, 196028, 196031, 196058, 196059, 196060, 196064, 196107, 196108, 196111, 196127, 196129, 196144, 196175, 196183, 196201, 196203, 196287, 196290, 196294, 196296, 196515, 196516, 196563, 196609, 196610, 196613, 196632, 196665, 196666, 196870, 196871, 197064, 197105, 197115, 197137, 197141, 197144, 197164, 197165, 197326, 197365, 197502, 197504, 197550, 197868, 199847, 199848, 200031, 200626, 200661, 201055, 202314, 202315, 202680, 209510, 211850, 212614, 212615, 215693, 215697, 215721, 227240, 228409);

-- spell_script_names: 5 rows out, 0 rows back
DELETE FROM `spell_script_names` WHERE `spell_id` = 193018 AND `ScriptName` IN ('spell_eoa_gaseous_bubbles');
DELETE FROM `spell_script_names` WHERE `spell_id` = 193597 AND `ScriptName` IN ('spell_eoa_static_nova');
DELETE FROM `spell_script_names` WHERE `spell_id` = 193698 AND `ScriptName` IN ('spell_eoa_curse_of_the_witch');
DELETE FROM `spell_script_names` WHERE `spell_id` = 196175 AND `ScriptName` IN ('spell_eoa_armorshell');
DELETE FROM `spell_script_names` WHERE `spell_id` = 197365 AND `ScriptName` IN ('spell_eoa_crushing_depths');

-- waypoint_data: 223 rows out, 0 rows back
DELETE FROM `waypoint_data` WHERE `id` = 59009060 AND `point` IN (1, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 2, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 3, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 4, 40, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59009070 AND `point` IN (1, 2, 3, 4, 5, 6);
DELETE FROM `waypoint_data` WHERE `id` = 59009230 AND `point` IN (1, 10, 11, 12, 13, 14, 15, 16, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59009640 AND `point` IN (1, 10, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59010670 AND `point` IN (1, 10, 11, 12, 13, 14, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59011170 AND `point` IN (1, 10, 11, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59012150 AND `point` IN (1, 2, 3, 4, 5, 6);
DELETE FROM `waypoint_data` WHERE `id` = 59014380 AND `point` IN (1, 10, 11, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59015050 AND `point` IN (1, 2, 3, 4, 5, 6, 7);
DELETE FROM `waypoint_data` WHERE `id` = 59015100 AND `point` IN (1, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 2, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 3, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 4, 40, 41, 42, 43, 44, 45, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59015110 AND `point` IN (1, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 2, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 3, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 4, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 5, 50, 51, 52, 53, 54, 55, 56, 57, 6, 7, 8, 9);
