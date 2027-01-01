-- Flight masters and innkeepers of the new lands never attack first (283 NPCs).
-- They attacked passing bots and players of the other faction, the bots fought back, and the NPC was dead for minutes.
-- flags_extra 2 = CREATURE_FLAG_EXTRA_CIVILIAN: the NPC starts no fight and helps no other NPC, but it still defends
-- itself. Most flight masters and innkeepers of the old continents have it already; those are not touched.
-- Safe to run twice. Works from the next server start.
-- Undo: 01_flight_masters_and_innkeepers_never_attack_first_undo.sql

-- Azshara Crater (map 37): 5
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 2 WHERE `entry` IN (
800010, 800012, 800013, 800014, 800015);

-- Deepholm (map 646): 1
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 2 WHERE `entry` IN (
45300);

-- The Sundered Wilds (80-130) (map 750): 29
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 2 WHERE `entry` IN (
832002, 3634378, 3634429, 3634943, 3636728, 3637005, 3640843, 3641860, 3641861, 3643328, 3643481, 3643487, 3643549,
3643624, 3643633, 3643771, 3649882, 3653779, 3654392, 3733253, 3734374, 3743073, 3743079, 3743085, 3743420, 3743606,
3747931, 3748215, 3748599);

-- The Fallen Kingdom (130-160) (map 751): 30
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 2 WHERE `entry` IN (
3629480, 3637888, 3644230, 3644231, 3644232, 3644233, 3646004, 3646006, 3646011, 3646269, 3647857, 3647875, 4137915,
4143104, 4143124, 4143570, 4143573, 4143699, 4143739, 4145479, 4145496, 4146271, 4146552, 4147644, 4147655, 4147661,
4147665, 4149394, 4149430, 4150463);

-- Uldum (160-170) (map 752): 12
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 2 WHERE `entry` IN (
38488, 38714, 39175, 40827, 41214, 41215, 48273, 48274, 48275, 48886, 49406, 49528);

-- Twilight Highlands (170-190) (map 753): 29
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 2 WHERE `entry` IN (
43576, 45904, 47061, 47116, 47118, 47119, 47121, 47133, 47147, 47154, 47155, 47156, 47174, 47927, 47942, 48054, 48093,
48321, 49498, 49574, 49591, 49599, 49686, 49688, 49747, 49762, 49783, 49795, 49934);

-- The Molten Front (map 861): 1
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 2 WHERE `entry` IN (
832301);

-- Pandaria (map 870): 89
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 2 WHERE `entry` IN (
55233, 55809, 56737, 57313, 58184, 58691, 58843, 59046, 59047, 59048, 59049, 59186, 59405, 59582, 59688, 59727, 59732,
59733, 59735, 59736, 60230, 60231, 60232, 60416, 60420, 60441, 60605, 60952, 61118, 61121, 61122, 61473, 61474, 61504,
61511, 61512, 61599, 61651, 61744, 61745, 61759, 62322, 62658, 62867, 62868, 62869, 62871, 62872, 62873, 62874, 62875,
62877, 62878, 62879, 62882, 62883, 62898, 62901, 62903, 62909, 62917, 62967, 62975, 62996, 63008, 63016, 63497, 63498,
63500, 63501, 64149, 64310, 65189, 65220, 65511, 65528, 65907, 65976, 66023, 66227, 66236, 67182, 67775, 67785, 68226,
69088, 71939, 71940, 73622);

-- Isle of Thunder (map 1064): 2
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 2 WHERE `entry` IN (
67668, 70182);

-- Broken Isles (map 1220): 76
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 2 WHERE `entry` IN (
88110, 89639, 89939, 90556, 90639, 91457, 91535, 92001, 92560, 92684, 93447, 93460, 93940, 94099, 94973, 95118, 95688,
95889, 96565, 97786, 97852, 97860, 97868, 97870, 98066, 98105, 98106, 98108, 98112, 98113, 98114, 98124, 98161, 98966,
98968, 98972, 99207, 100459, 100468, 100550, 100559, 103796, 107457, 108504, 108554, 108557, 108559, 108888, 109304,
109372, 109377, 110971, 111314, 111327, 111418, 111420, 111624, 111675, 112226, 112864, 112866, 112926, 113515,
114666, 114718, 114837, 115376, 115382, 115736, 3500144, 3500145, 3502128, 3502129, 3502135, 3502138, 3505000);

-- Isle of Giants (map 1405): 5
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 2 WHERE `entry` IN (
401103, 401104, 401108, 401109, 401116);

-- GuildHouse Dalaran 2 (map 1413): 4
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 2 WHERE `entry` IN (
3500128, 3500129, 3500135, 3500138);
