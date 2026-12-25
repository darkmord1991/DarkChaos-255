-- DarkChaos professions phase 8.3b: undo of rev_1796410922034319200.sql (generated with it from
--    wowcore@192.168.178.175 acore_world). Apply to acore_world before
--    professions_phase8_band_drops_kultiran_revert_1796410922034319900.sql (which removes the loot tables).
UPDATE `creature_template` SET `skinloot` = 0 WHERE `skinloot` = 360135 AND `entry` IN (50843, 50854, 50885, 50944,
    50951, 50958, 50960, 50998, 51013, 56034, 56171, 56531, 56703, 56751, 56752, 56832, 57215, 57216, 57299, 57421,
    57851, 58071, 58111, 58116, 58231, 58435, 58450, 58452, 58454, 58457, 58568, 58741, 58766, 58885, 58891, 58910,
    58938, 59235, 59251, 59367, 59384, 59404, 59488, 59511, 59528, 59639, 59640, 59641, 59671, 59672, 59680, 59700,
    59763, 59984, 60010, 60072, 60196, 60198, 60200, 60278, 60282, 60401, 60523, 60668, 60748, 60758, 60783, 60800,
    60866, 61090, 61509, 61843, 61848, 61875, 62000, 62228, 62269, 62270, 62311, 62386, 62584, 62585, 62586, 62759,
    62768, 63018, 63020, 63375, 63470, 63587, 63696, 63697, 63796, 63895, 64403, 64411, 64551, 64937, 65330, 65390,
    65394, 65428, 65617, 65774, 65814, 65819, 65984, 66142, 66194, 66368, 66451, 66467, 66593, 66595, 66599, 66748,
    66753, 66783, 66801, 66818, 66867, 66868, 67087, 67125, 67128, 67436, 67439, 67576, 67703, 67704, 67759, 67763,
    68583, 69244, 69311, 69411, 69772, 69795, 69998, 70422, 71143, 71297, 72095, 72761, 72762, 72763, 72775, 72777,
    72842, 72908, 73158, 2258910, 2259641, 2459641, 2566194);
DELETE FROM `skinning_loot_template` WHERE `Item` = 360136 AND `Entry` IN (56106, 56239, 56256, 56357, 56523, 56524,
    56532, 56833, 57422, 58067, 58070, 58218, 58219, 58221, 58411, 58415, 58424, 58427, 58431, 58432, 58448, 58453,
    58455, 58456, 58459, 58474, 58475, 58489, 58548, 58549, 58588, 58631, 58641, 58642, 58755, 58768, 58769, 58804,
    58808, 58809, 58880, 58881, 58883, 58884, 58887, 58888, 58889, 58890, 58892, 58893, 58940, 58941, 59002, 59116,
    59139, 59158, 59196, 59197, 59295, 59523, 59534, 59670, 59775, 59970, 59977, 60201, 60202, 60203, 60204, 60242,
    60432, 60437, 60493, 60623, 60733, 60804, 60875, 60932, 61027, 61091, 61299, 61618, 61619, 61971, 61981, 62008,
    62023, 62029, 62160, 62162, 62266, 62346, 62448, 62760, 62763, 63347, 63353, 63537, 63538, 63540, 63586, 63588,
    63722, 63723, 63725, 63726, 63728, 63729, 63755, 63767, 63827, 63833, 63877, 63878, 63920, 63944, 63978, 63981,
    64309, 64321, 64323, 64436, 64444, 64638, 64717, 64724, 64725, 64726, 64745, 64965, 64982, 64983, 65118, 65520,
    65582, 65612, 65627, 65632, 65773, 65790, 65799, 65802, 65820, 65821, 65823, 65839, 66096, 66099, 66164, 66184,
    66187, 66188, 66208, 66319, 66418, 66421, 66448, 66462, 66463, 66464, 66471, 66472, 66476, 66479, 66514, 66549,
    66587, 66605, 66686, 66729, 66852, 66880, 66881, 66891, 66892, 66895, 67085, 67099, 67895, 67896, 69142, 69162,
    69180, 69183, 69193, 69207, 69306, 69384, 69406, 69523, 72049, 72764, 72765, 72766, 72805, 72807, 72808, 72841,
    72843, 72844, 72876, 72909, 73160, 73161, 73163, 73166, 73167, 73279);
DELETE FROM `creature_loot_template` WHERE `Item` BETWEEN 360136 AND 360147 AND `Reference` = `Item` AND `Entry` IN
    (50331, 50332, 50333, 50334, 50336, 50339, 50340, 50341, 50344, 50347, 50349, 50351, 50352, 50354, 50355, 50356,
    50359, 50364, 50388, 50733, 50734, 50739, 50749, 50766, 50768, 50769, 50772, 50776, 50780, 50783, 50787, 50789,
    50791, 50805, 50806, 50811, 50816, 50817, 50820, 50821, 50822, 50828, 50830, 50831, 50832, 50836, 50840, 50843,
    50854, 50885, 50944, 50951, 50958, 50960, 50998, 51013, 51059, 55593, 55873, 56034, 56106, 56171, 56184, 56185,
    56239, 56256, 56357, 56462, 56513, 56514, 56520, 56523, 56524, 56531, 56532, 56537, 56538, 56703, 56721, 56722,
    56723, 56751, 56752, 56832, 56833, 57134, 57195, 57196, 57213, 57215, 57216, 57223, 57267, 57299, 57413, 57415,
    57421, 57422, 57671, 57672, 57851, 58015, 58067, 58068, 58070, 58071, 58111, 58116, 58117, 58165, 58212, 58215,
    58216, 58218, 58219, 58221, 58231, 58273, 58274, 58285, 58367, 58368, 58377, 58411, 58412, 58415, 58424, 58427,
    58431, 58432, 58435, 58448, 58450, 58452, 58453, 58454, 58455, 58456, 58457, 58459, 58460, 58474, 58475, 58489,
    58548, 58549, 58568, 58588, 58610, 58614, 58631, 58634, 58641, 58642, 58671, 58741, 58755, 58766, 58768, 58769,
    58804, 58808, 58809, 58817, 58850, 58857, 58858, 58880, 58881, 58883, 58884, 58885, 58887, 58888, 58889, 58890,
    58891, 58892, 58893, 58899, 58900, 58910, 58927, 58928, 58931, 58938, 58940, 58941, 58949, 58961, 58981, 58983,
    58985, 58992, 59002, 59021, 59083, 59116, 59119, 59120, 59121, 59122, 59123, 59124, 59125, 59126, 59127, 59128,
    59129, 59130, 59131, 59132, 59133, 59134, 59135, 59139, 59147, 59148, 59158, 59165, 59166, 59180, 59181, 59196,
    59197, 59235, 59251, 59282, 59295, 59335, 59367, 59378, 59382, 59384, 59385, 59404, 59410, 59412, 59414, 59416,
    59424, 59430, 59435, 59436, 59443, 59483, 59486, 59488, 59495, 59511, 59513, 59514, 59515, 59516, 59523, 59528,
    59534, 59538, 59540, 59567, 59580, 59639, 59640, 59641, 59645, 59655, 59656, 59670, 59671, 59672, 59680, 59682,
    59693, 59694, 59700, 59714, 59715, 59718, 59758, 59763, 59775, 59790, 59797, 59802, 59803, 59805, 59826, 59832,
    59887, 59888, 59889, 59890, 59914, 59958, 59968, 59969, 59970, 59972, 59977, 59984, 60010, 60030, 60031, 60032,
    60072, 60090, 60127, 60138, 60164, 60169, 60170, 60188, 60195, 60196, 60198, 60200, 60201, 60202, 60203, 60204,
    60242, 60273, 60278, 60282, 60299, 60357, 60358, 60373, 60401, 60431, 60432, 60434, 60437, 60455, 60458, 60459,
    60475, 60482, 60523, 60524, 60546, 60550, 60560, 60564, 60569, 60580, 60582, 60601, 60602, 60603, 60623, 60624,
    60625, 60626, 60628, 60647, 60667, 60668, 60676, 60683, 60692, 60697, 60699, 60706, 60713, 60725, 60726, 60728,
    60733, 60742, 60743, 60744, 60745, 60746, 60747, 60748, 60749, 60752, 60753, 60756, 60758, 60767, 60769, 60783,
    60800, 60802, 60804, 60846, 60866, 60875, 60909, 60912, 60932, 60995, 61027, 61054, 61055, 61069, 61090, 61091,
    61092, 61130, 61181, 61299, 61302, 61303, 61354, 61355, 61365, 61373, 61374, 61376, 61377, 61475, 61502, 61508,
    61509, 61516, 61517, 61518, 61537, 61540, 61541, 61571, 61600, 61618, 61619, 61641, 61803, 61811, 61813, 61818,
    61842, 61843, 61848, 61875, 61886, 61960, 61970, 61971, 61981, 62000, 62008, 62014, 62023, 62029, 62073, 62074,
    62075, 62076, 62128, 62160, 62162, 62165, 62228, 62266, 62268, 62269, 62270, 62293, 62299, 62300, 62301, 62311,
    62346, 62386, 62440, 62441, 62448, 62457, 62515, 62520, 62522, 62530, 62541, 62552, 62553, 62554, 62559, 62563,
    62568, 62571, 62572, 62575, 62576, 62577, 62579, 62580, 62581, 62582, 62584, 62585, 62586, 62588, 62589, 62602,
    62608, 62613, 62677, 62680, 62686, 62748, 62749, 62754, 62755, 62756, 62757, 62758, 62759, 62760, 62763, 62768,
    62813, 62814, 62832, 62833, 62843, 62844, 62863, 62880, 62881, 62902, 62928, 62976, 63017, 63018, 63020, 63044,
    63045, 63065, 63081, 63082, 63101, 63102, 63103, 63104, 63176, 63179, 63206, 63219, 63240, 63257, 63294, 63339,
    63347, 63348, 63353, 63368, 63369, 63375, 63425, 63465, 63466, 63470, 63490, 63494, 63495, 63510, 63516, 63532,
    63536, 63537, 63538, 63540, 63576, 63586, 63587, 63588, 63610, 63611, 63671, 63673, 63677, 63678, 63680, 63681,
    63683, 63684, 63685, 63686, 63688, 63691, 63693, 63694, 63695, 63696, 63697, 63722, 63723, 63725, 63726, 63728,
    63729, 63755, 63767, 63796, 63827, 63833, 63840, 63844, 63875, 63877, 63878, 63888, 63895, 63920, 63933, 63944,
    63947, 63948, 63972, 63974, 63975, 63976, 63977, 63978, 63981, 63993, 63997, 63998, 63999, 64008, 64034, 64194,
    64195, 64196, 64197, 64201, 64202, 64203, 64277, 64309, 64321, 64323, 64403, 64411, 64412, 64436, 64444, 64551,
    64559, 64583, 64622, 64631, 64638, 64639, 64642, 64643, 64714, 64717, 64720, 64724, 64725, 64726, 64745, 64757,
    64831, 64890, 64937, 64965, 64970, 64971, 64973, 64979, 64982, 64983, 64995, 65024, 65118, 65130, 65131, 65132,
    65133, 65134, 65273, 65274, 65330, 65390, 65394, 65428, 65478, 65486, 65504, 65520, 65551, 65573, 65575, 65582,
    65584, 65598, 65612, 65613, 65617, 65619, 65626, 65627, 65632, 65638, 65646, 65684, 65685, 65773, 65774, 65790,
    65799, 65802, 65814, 65819, 65820, 65821, 65823, 65839, 65875, 65928, 65978, 65984, 65995, 66096, 66099, 66142,
    66162, 66164, 66165, 66169, 66174, 66182, 66184, 66187, 66188, 66194, 66196, 66205, 66206, 66208, 66229, 66261,
    66263, 66264, 66289, 66309, 66310, 66315, 66319, 66349, 66368, 66418, 66421, 66448, 66451, 66462, 66463, 66465,
    66467, 66471, 66472, 66476, 66479, 66513, 66514, 66549, 66570, 66587, 66593, 66595, 66599, 66605, 66655, 66686,
    66693, 66700, 66707, 66729, 66748, 66753, 66781, 66783, 66784, 66788, 66789, 66801, 66818, 66867, 66868, 66880,
    66881, 66891, 66892, 66895, 66933, 66934, 66935, 66936, 66938, 66944, 67030, 67034, 67035, 67085, 67087, 67099,
    67125, 67128, 67281, 67283, 67284, 67296, 67297, 67304, 67317, 67334, 67337, 67354, 67357, 67362, 67373, 67399,
    67425, 67435, 67436, 67439, 67441, 67466, 67545, 67563, 67576, 67598, 67636, 67646, 67661, 67689, 67703, 67704,
    67759, 67760, 67763, 67896, 67905, 67913, 67929, 67970, 67971, 67991, 68028, 68317, 68318, 68319, 68320, 68321,
    68322, 68544, 68547, 68554, 68576, 68583, 69029, 69065, 69136, 69142, 69144, 69154, 69155, 69162, 69170, 69171,
    69180, 69183, 69193, 69195, 69198, 69200, 69207, 69216, 69223, 69224, 69225, 69226, 69235, 69236, 69238, 69244,
    69250, 69254, 69255, 69256, 69264, 69266, 69269, 69272, 69274, 69281, 69285, 69286, 69294, 69295, 69296, 69297,
    69298, 69300, 69301, 69302, 69305, 69306, 69311, 69326, 69379, 69384, 69406, 69411, 69431, 69435, 69461, 69523,
    69567, 69568, 69569, 69570, 69663, 69664, 69665, 69666, 69769, 69772, 69795, 69903, 69996, 69997, 69998, 69999,
    70000, 70001, 70002, 70003, 70069, 70176, 70262, 70347, 70348, 70419, 70420, 70421, 70422, 70521, 70529, 70530,
    70588, 71082, 71143, 71297, 71511, 71823, 71920, 72049, 72057, 72095, 72761, 72762, 72763, 72764, 72765, 72766,
    72775, 72777, 72805, 72807, 72808, 72841, 72842, 72843, 72844, 72875, 72876, 72877, 72892, 72894, 72895, 72896,
    72897, 72898, 72908, 72909, 73158, 73160, 73161, 73163, 73166, 73167, 73169, 73170, 73171, 73172, 73173, 73174,
    73277, 73279, 73703, 73704, 73718, 2158415, 2163974, 2165573, 2258910, 2259641, 2269768, 2360572, 2366476, 2455873,
    2459641, 2563972, 2563973, 2566194, 2566471, 2658588, 2663973, 2663976, 2760242, 2763972, 2763973);
DELETE FROM `fishing_loot_template` WHERE `Item` = 360147 AND `Reference` = `Item` AND `Entry` IN (5805, 5840, 5841,
    5842, 6134, 6138, 6507, 6757, 10920);
DELETE FROM `skill_fishing_base_level` WHERE `skill` = 655 AND `entry` IN (5805, 5840, 5841, 5842, 6134, 6138, 6507,
    6757, 10920);
DELETE FROM `gameobject_loot_template` WHERE `Item` = 360147 AND `Reference` = `Item` AND `Entry` IN (42519, 42520,
    42523, 42526, 46970, 46971, 46973, 46974, 49457);

-- The fishing rows the forward file removed, as they were at generation.
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5805 AND `Item` = 45188;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5805 AND `Item` = 45189;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5805 AND `Item` = 45190;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5805 AND `Item` = 45191;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5805 AND `Item` = 45194;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5805 AND `Item` = 45195;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5805 AND `Item` = 45196;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5805 AND `Item` = 45197;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5805 AND `Item` = 45198;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5805 AND `Item` = 45199;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5805 AND `Item` = 45200;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5805 AND `Item` = 45201;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5805 AND `Item` = 45202;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5805 AND `Item` = 74857;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5805 AND `Item` = 74860;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5805 AND `Item` = 74866;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5840 AND `Item` = 45190;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5840 AND `Item` = 45194;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5840 AND `Item` = 45195;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5840 AND `Item` = 45196;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5840 AND `Item` = 45197;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5840 AND `Item` = 45198;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5840 AND `Item` = 45199;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5840 AND `Item` = 45200;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5840 AND `Item` = 45201;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5840 AND `Item` = 45202;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5840 AND `Item` = 74860;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5840 AND `Item` = 74866;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5841 AND `Item` = 36794;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5841 AND `Item` = 45188;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5841 AND `Item` = 45189;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5841 AND `Item` = 45190;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5841 AND `Item` = 45191;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5841 AND `Item` = 45194;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5841 AND `Item` = 45195;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5841 AND `Item` = 45196;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5841 AND `Item` = 45197;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5841 AND `Item` = 45198;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5841 AND `Item` = 45199;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5841 AND `Item` = 45200;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5841 AND `Item` = 45201;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5841 AND `Item` = 45202;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5841 AND `Item` = 74857;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5841 AND `Item` = 74866;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5841 AND `Item` = 83064;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5841 AND `Item` = 83065;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5842 AND `Item` = 36794;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5842 AND `Item` = 45188;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5842 AND `Item` = 45189;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5842 AND `Item` = 45190;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5842 AND `Item` = 45191;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5842 AND `Item` = 45194;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5842 AND `Item` = 45195;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5842 AND `Item` = 45196;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5842 AND `Item` = 45197;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5842 AND `Item` = 45198;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5842 AND `Item` = 45200;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5842 AND `Item` = 45201;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5842 AND `Item` = 74857;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5842 AND `Item` = 74860;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5842 AND `Item` = 74866;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5842 AND `Item` = 83064;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 5842 AND `Item` = 83065;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6134 AND `Item` = 45188;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6134 AND `Item` = 45189;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6134 AND `Item` = 45190;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6134 AND `Item` = 45191;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6134 AND `Item` = 45194;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6134 AND `Item` = 45195;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6134 AND `Item` = 45196;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6134 AND `Item` = 45197;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6134 AND `Item` = 45198;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6134 AND `Item` = 45199;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6134 AND `Item` = 45200;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6134 AND `Item` = 45201;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6134 AND `Item` = 45202;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6134 AND `Item` = 74857;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6134 AND `Item` = 74866;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6138 AND `Item` = 36794;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6138 AND `Item` = 45188;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6138 AND `Item` = 45189;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6138 AND `Item` = 45190;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6138 AND `Item` = 45191;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6138 AND `Item` = 45194;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6138 AND `Item` = 45195;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6138 AND `Item` = 45196;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6138 AND `Item` = 45198;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6138 AND `Item` = 45200;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6138 AND `Item` = 74857;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6138 AND `Item` = 74866;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6138 AND `Item` = 83064;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6138 AND `Item` = 83065;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6757 AND `Item` = 74857;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 6757 AND `Item` = 74866;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 10920 AND `Item` = 45190;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 10920 AND `Item` = 45194;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 10920 AND `Item` = 45195;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 10920 AND `Item` = 45196;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 10920 AND `Item` = 45197;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 10920 AND `Item` = 45198;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 10920 AND `Item` = 45199;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 10920 AND `Item` = 45200;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 10920 AND `Item` = 45201;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 10920 AND `Item` = 45202;
DELETE FROM `fishing_loot_template` WHERE `Entry` = 10920 AND `Item` = 74866;
INSERT INTO `fishing_loot_template`
(`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
VALUES
(5805, 45188, 0, 0.0445, 0, 1, 1, 1, 1, 'Valley of the Four Winds: MoP catch'),
(5805, 45189, 0, 0.0356, 0, 1, 1, 1, 1, 'Valley of the Four Winds: MoP catch'),
(5805, 45190, 0, 0.8915, 0, 1, 1, 1, 1, 'Valley of the Four Winds: MoP catch'),
(5805, 45191, 0, 0.0356, 0, 1, 1, 1, 1, 'Valley of the Four Winds: MoP catch'),
(5805, 45194, 0, 0.8915, 0, 1, 1, 1, 1, 'Valley of the Four Winds: MoP catch'),
(5805, 45195, 0, 0.0624, 0, 1, 1, 1, 1, 'Valley of the Four Winds: MoP catch'),
(5805, 45196, 0, 0.8915, 0, 1, 1, 1, 1, 'Valley of the Four Winds: MoP catch'),
(5805, 45197, 0, 0.0267, 0, 1, 1, 1, 1, 'Valley of the Four Winds: MoP catch'),
(5805, 45198, 0, 0.8915, 0, 1, 1, 1, 1, 'Valley of the Four Winds: MoP catch'),
(5805, 45199, 0, 0.0267, 0, 1, 1, 1, 1, 'Valley of the Four Winds: MoP catch'),
(5805, 45200, 0, 0.8915, 0, 1, 1, 1, 1, 'Valley of the Four Winds: MoP catch'),
(5805, 45201, 0, 0.0267, 0, 1, 1, 1, 1, 'Valley of the Four Winds: MoP catch'),
(5805, 45202, 0, 0.0267, 0, 1, 1, 1, 1, 'Valley of the Four Winds: MoP catch'),
(5805, 74857, 0, 0.6062, 0, 1, 1, 1, 1, 'Valley of the Four Winds: MoP catch'),
(5805, 74860, 0, 0.1872, 0, 1, 1, 1, 1, 'Valley of the Four Winds: MoP catch'),
(5805, 74866, 0, 36.5549, 0, 1, 1, 1, 1, 'Valley of the Four Winds: MoP catch'),
(5840, 45190, 0, 2.7693, 0, 1, 1, 1, 1, 'Vale of Eternal Blossoms: MoP catch'),
(5840, 45194, 0, 2.7693, 0, 1, 1, 1, 1, 'Vale of Eternal Blossoms: MoP catch'),
(5840, 45195, 0, 0.0553, 0, 1, 1, 1, 1, 'Vale of Eternal Blossoms: MoP catch'),
(5840, 45196, 0, 2.7693, 0, 1, 1, 1, 1, 'Vale of Eternal Blossoms: MoP catch'),
(5840, 45197, 0, 0.0553, 0, 1, 1, 1, 1, 'Vale of Eternal Blossoms: MoP catch'),
(5840, 45198, 0, 2.7693, 0, 1, 1, 1, 1, 'Vale of Eternal Blossoms: MoP catch'),
(5840, 45199, 0, 0.0553, 0, 1, 1, 1, 1, 'Vale of Eternal Blossoms: MoP catch'),
(5840, 45200, 0, 2.7693, 0, 1, 1, 1, 1, 'Vale of Eternal Blossoms: MoP catch'),
(5840, 45201, 0, 0.0553, 0, 1, 1, 1, 1, 'Vale of Eternal Blossoms: MoP catch'),
(5840, 45202, 0, 0.0553, 0, 1, 1, 1, 1, 'Vale of Eternal Blossoms: MoP catch'),
(5840, 74860, 0, 7.3848, 0, 1, 1, 1, 2, 'Vale of Eternal Blossoms: MoP catch'),
(5840, 74866, 0, 28.6162, 0, 1, 1, 1, 1, 'Vale of Eternal Blossoms: MoP catch'),
(5841, 36794, 0, 19.606, 0, 1, 1, 1, 1, 'Kun-Lai Summit: MoP catch'),
(5841, 45188, 0, 0.1425, 0, 1, 1, 1, 1, 'Kun-Lai Summit: MoP catch'),
(5841, 45189, 0, 0.1336, 0, 1, 1, 1, 1, 'Kun-Lai Summit: MoP catch'),
(5841, 45190, 0, 0.7129, 0, 1, 1, 1, 1, 'Kun-Lai Summit: MoP catch'),
(5841, 45191, 0, 0.1336, 0, 1, 1, 1, 1, 'Kun-Lai Summit: MoP catch'),
(5841, 45194, 0, 0.7129, 0, 1, 1, 1, 1, 'Kun-Lai Summit: MoP catch'),
(5841, 45195, 0, 0.1425, 0, 1, 1, 1, 1, 'Kun-Lai Summit: MoP catch'),
(5841, 45196, 0, 0.5881, 0, 1, 1, 1, 1, 'Kun-Lai Summit: MoP catch'),
(5841, 45197, 0, 0.0089, 0, 1, 1, 1, 1, 'Kun-Lai Summit: MoP catch'),
(5841, 45198, 0, 0.5614, 0, 1, 1, 1, 1, 'Kun-Lai Summit: MoP catch'),
(5841, 45199, 0, 0.0089, 0, 1, 1, 1, 1, 'Kun-Lai Summit: MoP catch'),
(5841, 45200, 0, 0.5703, 0, 1, 1, 1, 1, 'Kun-Lai Summit: MoP catch'),
(5841, 45201, 0, 0.0089, 0, 1, 1, 1, 1, 'Kun-Lai Summit: MoP catch'),
(5841, 45202, 0, 0.0089, 0, 1, 1, 1, 1, 'Kun-Lai Summit: MoP catch'),
(5841, 74857, 0, 3.5647, 0, 1, 1, 1, 2, 'Kun-Lai Summit: MoP catch'),
(5841, 74866, 0, 24.9532, 0, 1, 1, 1, 1, 'Kun-Lai Summit: MoP catch'),
(5841, 83064, 0, 24.9532, 0, 1, 1, 1, 2, 'Kun-Lai Summit: MoP catch'),
(5841, 83065, 0, 5.3471, 0, 1, 1, 1, 1, 'Kun-Lai Summit: MoP catch'),
(5842, 36794, 0, 0.7037, 0, 1, 1, 1, 1, 'Townlong Steppes: MoP catch'),
(5842, 45188, 0, 0.3613, 0, 1, 1, 1, 1, 'Townlong Steppes: MoP catch'),
(5842, 45189, 0, 0.3708, 0, 1, 1, 1, 1, 'Townlong Steppes: MoP catch'),
(5842, 45190, 0, 0.7227, 0, 1, 1, 1, 1, 'Townlong Steppes: MoP catch'),
(5842, 45191, 0, 0.3613, 0, 1, 1, 1, 1, 'Townlong Steppes: MoP catch'),
(5842, 45194, 0, 0.6847, 0, 1, 1, 1, 1, 'Townlong Steppes: MoP catch'),
(5842, 45195, 0, 0.3899, 0, 1, 1, 1, 1, 'Townlong Steppes: MoP catch'),
(5842, 45196, 0, 0.3804, 0, 1, 1, 1, 1, 'Townlong Steppes: MoP catch'),
(5842, 45197, 0, 0.0095, 0, 1, 1, 1, 1, 'Townlong Steppes: MoP catch'),
(5842, 45198, 0, 0.3233, 0, 1, 1, 1, 1, 'Townlong Steppes: MoP catch'),
(5842, 45200, 0, 0.3423, 0, 1, 1, 1, 1, 'Townlong Steppes: MoP catch'),
(5842, 45201, 0, 0.0095, 0, 1, 1, 1, 1, 'Townlong Steppes: MoP catch'),
(5842, 74857, 0, 8.5592, 0, 1, 1, 1, 2, 'Townlong Steppes: MoP catch'),
(5842, 74860, 0, 33.2857, 0, 1, 1, 1, 2, 'Townlong Steppes: MoP catch'),
(5842, 74866, 0, 27.5796, 0, 1, 1, 1, 1, 'Townlong Steppes: MoP catch'),
(5842, 83064, 0, 2.853, 0, 1, 1, 1, 2, 'Townlong Steppes: MoP catch'),
(5842, 83065, 0, 0.1902, 0, 1, 1, 1, 1, 'Townlong Steppes: MoP catch'),
(6134, 45188, 0, 1.7222, 0, 1, 1, 1, 1, 'Krasarang Wilds: MoP catch'),
(6134, 45189, 0, 1.7222, 0, 1, 1, 1, 1, 'Krasarang Wilds: MoP catch'),
(6134, 45190, 0, 2.5833, 0, 1, 1, 1, 1, 'Krasarang Wilds: MoP catch'),
(6134, 45191, 0, 1.7222, 0, 1, 1, 1, 1, 'Krasarang Wilds: MoP catch'),
(6134, 45194, 0, 2.5833, 0, 1, 1, 1, 1, 'Krasarang Wilds: MoP catch'),
(6134, 45195, 0, 1.7222, 0, 1, 1, 1, 1, 'Krasarang Wilds: MoP catch'),
(6134, 45196, 0, 1.7222, 0, 1, 1, 1, 1, 'Krasarang Wilds: MoP catch'),
(6134, 45197, 0, 0.0258, 0, 1, 1, 1, 1, 'Krasarang Wilds: MoP catch'),
(6134, 45198, 0, 0.8611, 0, 1, 1, 1, 1, 'Krasarang Wilds: MoP catch'),
(6134, 45199, 0, 0.0258, 0, 1, 1, 1, 1, 'Krasarang Wilds: MoP catch'),
(6134, 45200, 0, 0.8611, 0, 1, 1, 1, 1, 'Krasarang Wilds: MoP catch'),
(6134, 45201, 0, 0.0258, 0, 1, 1, 1, 1, 'Krasarang Wilds: MoP catch'),
(6134, 45202, 0, 0.0258, 0, 1, 1, 1, 1, 'Krasarang Wilds: MoP catch'),
(6134, 74857, 0, 13.7776, 0, 1, 1, 1, 2, 'Krasarang Wilds: MoP catch'),
(6134, 74866, 0, 34.4441, 0, 1, 1, 1, 1, 'Krasarang Wilds: MoP catch'),
(6138, 36794, 0, 13.2614, 0, 1, 1, 1, 1, 'Dread Wastes: MoP catch'),
(6138, 45188, 0, 0.5216, 0, 1, 1, 1, 1, 'Dread Wastes: MoP catch'),
(6138, 45189, 0, 0.5304, 0, 1, 1, 1, 1, 'Dread Wastes: MoP catch'),
(6138, 45190, 0, 0.6277, 0, 1, 1, 1, 1, 'Dread Wastes: MoP catch'),
(6138, 45191, 0, 0.495, 0, 1, 1, 1, 1, 'Dread Wastes: MoP catch'),
(6138, 45194, 0, 0.6188, 0, 1, 1, 1, 1, 'Dread Wastes: MoP catch'),
(6138, 45195, 0, 0.5127, 0, 1, 1, 1, 1, 'Dread Wastes: MoP catch'),
(6138, 45196, 0, 0.1326, 0, 1, 1, 1, 1, 'Dread Wastes: MoP catch'),
(6138, 45198, 0, 0.0884, 0, 1, 1, 1, 1, 'Dread Wastes: MoP catch'),
(6138, 45200, 0, 0.0972, 0, 1, 1, 1, 1, 'Dread Wastes: MoP catch'),
(6138, 74857, 0, 30.0592, 0, 1, 1, 1, 2, 'Dread Wastes: MoP catch'),
(6138, 74866, 0, 18.5659, 0, 1, 1, 1, 1, 'Dread Wastes: MoP catch'),
(6138, 83064, 0, 16.7978, 0, 1, 1, 1, 2, 'Dread Wastes: MoP catch'),
(6138, 83065, 0, 3.5363, 0, 1, 1, 1, 1, 'Dread Wastes: MoP catch'),
(6757, 74857, 0, 6.8951, 0, 1, 1, 1, 1, 'Timeless Isle: MoP catch'),
(6757, 74866, 0, 35.4609, 0, 1, 1, 1, 1, 'Timeless Isle: MoP catch'),
(10920, 45190, 0, 1.9015, 0, 1, 1, 1, 1, 'The Veiled Stair: MoP catch'),
(10920, 45194, 0, 1.9015, 0, 1, 1, 1, 1, 'The Veiled Stair: MoP catch'),
(10920, 45195, 0, 0.0285, 0, 1, 1, 1, 1, 'The Veiled Stair: MoP catch'),
(10920, 45196, 0, 1.9015, 0, 1, 1, 1, 1, 'The Veiled Stair: MoP catch'),
(10920, 45197, 0, 0.0285, 0, 1, 1, 1, 1, 'The Veiled Stair: MoP catch'),
(10920, 45198, 0, 1.9015, 0, 1, 1, 1, 1, 'The Veiled Stair: MoP catch'),
(10920, 45199, 0, 0.0285, 0, 1, 1, 1, 1, 'The Veiled Stair: MoP catch'),
(10920, 45200, 0, 1.9015, 0, 1, 1, 1, 1, 'The Veiled Stair: MoP catch'),
(10920, 45201, 0, 0.038, 0, 1, 1, 1, 1, 'The Veiled Stair: MoP catch'),
(10920, 45202, 0, 0.0285, 0, 1, 1, 1, 1, 'The Veiled Stair: MoP catch'),
(10920, 74866, 0, 62.7495, 0, 1, 1, 1, 1, 'The Veiled Stair: MoP catch');
