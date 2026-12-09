-- DarkChaos: Azshara Crater levels 30-50 - more mobs in the existing camps, nine new quests, Razortalon
-- moved (2026-11-29).
--
-- Why: crater quests give about 10-16% of the XP needed from 31 to 50, and the camps for that range were
--   thin (8 Witherbark, 8 Bloodscalp, 6 elementals, 5 Ironfur Bears). The Witherbark and Bloodscalp troll
--   camps, the dig-site elementals and Steamsmiths, the Ironfur Bears and the Thunderhead flock had no quest.
--   There is no room for a new hub, so the existing camps and quest givers carry the new content.
-- What:
--   1. 62 creature spawns, guids 9039010-9039071, in the existing camps. Placed on the server navmesh
--      (ground polys, main component, 2.5 yd clearance), 8+ yd apart, 60+ yd from Azshara Bruisers, 35+ yd
--      from service NPCs, and outside the aggro range of mobs 5+ levels higher. Respawn 180 s.
--      Fire Elementals got only one extra spot: the rest of the dig is inside Dark Iron / Flamelash range.
--   2. Razortalon 8210 (rare, 44) leaves the middle of the 31-37 troll camps for the 41-42 Ironfur Bears.
--   3. Quests 300967-300975 (QuestSortID 268, XP difficulty 6, reward sets of the existing crater quests):
--      300967 Witherbark Encroachment    QL 33 (min 29)  giver 300030
--      300968 Witherbark Berserkers      QL 36 (min 32)  giver 300030
--      300969 Bloodscalp Raiders         QL 34 (min 30)  giver 300030
--      300970 Silence the Mystics        QL 35 (min 31)  giver 300030
--      300971 Plaguemaw the Rotting      QL 37 (min 33)  giver 300030
--      300972 Unstable Ground            QL 43 (min 39)  giver 300083
--      300973 Steam and Iron             QL 46 (min 42)  giver 300083
--      300974 The Ironfur Menace         QL 42 (min 38)  giver 300040
--      300975 The Thunderhead Flock      QL 48 (min 44)  giver 300040
--      300971 is a group quest (Plaguemaw the Rotting, elite 37). Givers also take the turn-in.
--   4. Map markers: a rectangle around each objective's spawns, WorldMapAreaId 613.
-- Live: worldserver restart (new spawns and quests). Re-runnable.

-- 1. Spawns
DELETE FROM `creature` WHERE `guid` BETWEEN 9039010 AND 9039071 AND `id` BETWEEN 575 AND 8637;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`,
`position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`,
`Comment`) VALUES
(9039010, 2553, 37, 268, 268, 1, 1, 1, -167.38, 323.56, 293.79, 0.576, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039011, 2553, 37, 268, 268, 1, 1, 1, -150.76, 345.12, 292.72, 5.290, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039012, 2553, 37, 268, 268, 1, 1, 1, -177.77, 329.39, 294.32, 3.236, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039013, 2553, 37, 268, 268, 1, 1, 1, -155.56, 321.69, 293.08, 2.320, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039014, 2553, 37, 268, 268, 1, 1, 1, -145.96, 334.30, 292.19, 0.678, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039015, 2553, 37, 268, 268, 1, 1, 1, -174.22, 343.70, 293.17, 3.774, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039016, 2555, 37, 268, 268, 1, 1, 1, -76.23, 347.44, 293.97, 2.379, 180, 4, 1, 'Azshara Crater 30-50 camps'),
(9039017, 2555, 37, 268, 268, 1, 1, 1, -83.91, 337.53, 293.26, 2.789, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039018, 2555, 37, 268, 268, 1, 1, 1, -55.47, 294.39, 289.97, 6.102, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039019, 2555, 37, 268, 268, 1, 1, 1, -159.47, 352.32, 292.72, 0.572, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039020, 2555, 37, 268, 268, 1, 1, 1, -76.22, 283.29, 289.17, 1.813, 180, 4, 1, 'Azshara Crater 30-50 camps'),
(9039021, 2558, 37, 268, 268, 1, 1, 1, -103.11, 358.31, 293.97, 4.429, 180, 4, 1, 'Azshara Crater 30-50 camps'),
(9039022, 2558, 37, 268, 268, 1, 1, 1, -101.69, 339.90, 292.01, 3.535, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039023, 2558, 37, 268, 268, 1, 1, 1, -60.21, 262.64, 289.08, 3.601, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039024, 2558, 37, 268, 268, 1, 1, 1, -66.61, 274.49, 287.83, 3.309, 180, 4, 1, 'Azshara Crater 30-50 camps'),
(9039025, 2558, 37, 268, 268, 1, 1, 1, -78.48, 302.30, 288.10, 2.620, 180, 4, 1, 'Azshara Crater 30-50 camps'),
(9039026, 587, 37, 268, 268, 1, 1, 1, -27.19, 203.47, 293.61, 4.120, 180, 4, 1, 'Azshara Crater 30-50 camps'),
(9039027, 587, 37, 268, 268, 1, 1, 1, -23.64, 182.76, 294.68, 0.431, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039028, 587, 37, 268, 268, 1, 1, 1, 11.38, 186.31, 295.21, 0.148, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039029, 587, 37, 268, 268, 1, 1, 1, -49.60, 190.27, 294.59, 1.001, 180, 4, 1, 'Azshara Crater 30-50 camps'),
(9039030, 587, 37, 268, 268, 1, 1, 1, -32.14, 173.77, 296.19, 4.574, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039031, 587, 37, 268, 268, 1, 1, 1, 7.11, 199.11, 294.77, 1.369, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039032, 702, 37, 268, 268, 1, 1, 1, -78.71, 324.26, 289.17, 4.395, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039033, 702, 37, 268, 268, 1, 1, 1, -93.87, 324.25, 287.39, 5.756, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039034, 702, 37, 268, 268, 1, 1, 1, -29.96, 270.67, 290.77, 1.777, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039035, 702, 37, 268, 268, 1, 1, 1, -70.40, 315.02, 289.08, 3.024, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039036, 702, 37, 268, 268, 1, 1, 1, -7.02, 272.53, 293.70, 3.882, 180, 4, 1, 'Azshara Crater 30-50 camps'),
(9039037, 701, 37, 268, 268, 1, 1, 1, -0.18, 262.58, 294.06, 2.821, 180, 4, 1, 'Azshara Crater 30-50 camps'),
(9039038, 701, 37, 268, 268, 1, 1, 1, -52.27, 203.90, 294.77, 0.016, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039039, 701, 37, 268, 268, 1, 1, 1, -36.26, 210.49, 293.26, 0.554, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039040, 701, 37, 268, 268, 1, 1, 1, -47.64, 214.75, 294.41, 2.143, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039041, 701, 37, 268, 268, 1, 1, 1, -17.69, 248.44, 292.28, 6.279, 180, 4, 1, 'Azshara Crater 30-50 camps'),
(9039042, 575, 37, 268, 268, 1, 1, 0, 428.22, 488.98, 286.77, 0.982, 180, 4, 1, 'Azshara Crater 30-50 camps'),
(9039043, 2736, 37, 268, 268, 1, 1, 0, 348.00, 498.13, 293.26, 1.540, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039044, 2736, 37, 268, 268, 1, 1, 0, 321.11, 501.78, 296.81, 2.978, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039045, 2736, 37, 268, 268, 1, 1, 0, 369.42, 493.87, 288.37, 3.416, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039046, 2736, 37, 268, 268, 1, 1, 0, 309.77, 496.00, 299.39, 1.329, 180, 4, 1, 'Azshara Crater 30-50 camps'),
(9039047, 2736, 37, 268, 268, 1, 1, 0, 320.22, 493.11, 299.75, 2.695, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039048, 5840, 37, 268, 268, 1, 1, 1, 449.78, 503.20, 291.57, 5.755, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039049, 5840, 37, 268, 268, 1, 1, 1, 438.58, 508.18, 291.92, 1.743, 180, 4, 1, 'Azshara Crater 30-50 camps'),
(9039050, 5840, 37, 268, 268, 1, 1, 1, 458.67, 441.87, 281.08, 0.339, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039051, 5840, 37, 268, 268, 1, 1, 1, 448.36, 450.07, 281.97, 2.522, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039052, 5839, 37, 268, 268, 1, 1, 1, 423.51, 504.40, 287.12, 1.222, 180, 4, 1, 'Azshara Crater 30-50 camps'),
(9039053, 5839, 37, 268, 268, 1, 1, 1, 423.20, 518.13, 288.10, 0.293, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039054, 8637, 37, 268, 268, 1, 1, 1, 437.60, 468.39, 284.63, 4.427, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039055, 8637, 37, 268, 268, 1, 1, 1, 417.93, 454.67, 282.68, 4.406, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039056, 5268, 37, 268, 268, 1, 1, 0, 493.86, -183.40, 280.99, 3.455, 180, 4, 1, 'Azshara Crater 30-50 camps'),
(9039057, 5268, 37, 268, 268, 1, 1, 0, 512.44, -70.84, 267.48, 0.257, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039058, 5268, 37, 268, 268, 1, 1, 0, 506.44, -167.11, 278.06, 4.231, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039059, 5268, 37, 268, 268, 1, 1, 0, 511.14, 34.40, 273.88, 6.074, 180, 4, 1, 'Azshara Crater 30-50 camps'),
(9039060, 5268, 37, 268, 268, 1, 1, 0, 556.80, -68.00, 275.57, 0.029, 180, 4, 1, 'Azshara Crater 30-50 camps'),
(9039061, 5268, 37, 268, 268, 1, 1, 0, 525.42, 16.98, 271.39, 3.237, 180, 4, 1, 'Azshara Crater 30-50 camps'),
(9039062, 5268, 37, 268, 268, 1, 1, 0, 559.38, -92.00, 277.26, 3.718, 180, 4, 1, 'Azshara Crater 30-50 camps'),
(9039063, 6375, 37, 268, 268, 1, 1, 0, 334.22, -116.63, 272.63, 2.091, 180, 4, 1, 'Azshara Crater 30-50 camps'),
(9039064, 6375, 37, 268, 268, 1, 1, 0, 322.37, -132.74, 273.70, 3.885, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039065, 6375, 37, 268, 268, 1, 1, 0, 305.78, -123.26, 274.59, 5.464, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039066, 6375, 37, 268, 268, 1, 1, 0, 316.66, -47.90, 275.30, 5.862, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039067, 6375, 37, 268, 268, 1, 1, 0, 293.67, -98.66, 274.41, 3.058, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039068, 6378, 37, 268, 268, 1, 1, 0, 297.25, 4.98, 242.41, 2.809, 180, 4, 1, 'Azshara Crater 30-50 camps'),
(9039069, 6378, 37, 268, 268, 1, 1, 0, 314.55, -2.84, 244.19, 6.091, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039070, 6378, 37, 268, 268, 1, 1, 0, 312.89, 18.96, 241.61, 3.608, 180, 0, 0, 'Azshara Crater 30-50 camps'),
(9039071, 6378, 37, 268, 268, 1, 1, 0, 335.97, 17.45, 243.39, 4.087, 180, 4, 1, 'Azshara Crater 30-50 camps');

-- 2. Razortalon to the Ironfur Bears (was -108.40, 292.44, 293.26 among the level 31-37 trolls)
UPDATE `creature` SET `position_x` = 499.94, `position_y` = -107.99 WHERE `guid` = 9000933 AND `id` = 8210;
UPDATE `creature` SET `position_z` = 268.85 WHERE `guid` = 9000933 AND `id` = 8210;

-- 3. Quests
REPLACE INTO `quest_template` (
`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RewardXPDifficulty`,
`RewardMoney`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`,
`RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`,
`AllowableRaces`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGo2`, `RequiredNpcOrGoCount2`,
`LogTitle`, `LogDescription`, `AreaDescription`, `QuestCompletionLog`) VALUES
(300967, 2, 33, 29, 268, 0, 0, 6, 3300, 2951, 1, 29158, 1, 13088, 1, 7722, 1, 0, 2553, 8, 2555, 6,
    'Witherbark Encroachment',
    'Kill 8 Witherbark Shadowcasters and 6 Witherbark Witch Doctors.',
    'Azshara Crater', 'The Witherbark chanting has stopped.');
UPDATE `quest_template` SET `QuestDescription` =
    'The naga are not the only ones eyeing my river, $N. A war band of Witherbark trolls has made camp '
    'east of my post, with the Bloodscalp huts just beyond them.$B$BTheir shadowcasters chant at the '
    'water every night, and their witch doctors brew something foul that drifts down to us. My scouts '
    'keep coming back sick.$B$BGo east and kill eight Witherbark Shadowcasters and six Witherbark Witch '
    'Doctors. Break the chanting before it draws something worse to my shore.'
    WHERE `ID` = 300967;
REPLACE INTO `quest_template` (
`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RewardXPDifficulty`,
`RewardMoney`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`,
`RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`,
`AllowableRaces`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGo2`, `RequiredNpcOrGoCount2`,
`LogTitle`, `LogDescription`, `AreaDescription`, `QuestCompletionLog`) VALUES
(300968, 2, 36, 32, 268, 0, 0, 6, 3600, 2951, 1, 29158, 1, 13088, 1, 7722, 1, 0, 2558, 8, 0, 0,
    'Witherbark Berserkers',
    'Kill 8 Witherbark Berserkers.',
    'Azshara Crater', 'Witherbark Berserkers slain.');
UPDATE `quest_template` SET `QuestDescription` =
    'With their casters dead, the Witherbark have sent their berserkers to the water. Big brutes, $N, '
    'painted in blood and half mad on whatever the witch doctors fed them.$B$BThey wade into the '
    'shallows and smash our fish traps for sport. Sooner or later they will come for the '
    'bunkers.$B$BKill eight Witherbark Berserkers before they find the courage.'
    WHERE `ID` = 300968;
REPLACE INTO `quest_template` (
`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RewardXPDifficulty`,
`RewardMoney`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`,
`RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`,
`AllowableRaces`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGo2`, `RequiredNpcOrGoCount2`,
`LogTitle`, `LogDescription`, `AreaDescription`, `QuestCompletionLog`) VALUES
(300969, 2, 34, 30, 268, 0, 0, 6, 3400, 2951, 1, 29158, 1, 13088, 1, 7722, 1, 0, 587, 8, 702, 6,
    'Bloodscalp Raiders',
    'Kill 8 Bloodscalp Warriors and 6 Bloodscalp Scavengers.',
    'Azshara Crater', 'Bloodscalp raiders slain.');
UPDATE `quest_template` SET `QuestDescription` =
    'The Bloodscalp crossed the sea from Stranglethorn chasing tales of Highborne gold. They found none, '
    'so now they raid whatever they can reach, and my supply carts pass right by their camp.$B$BTheir '
    'warriors ambush the carts. Their scavengers strip what is left before my people can even bury the '
    'dead.$B$BKill eight Bloodscalp Warriors and six Bloodscalp Scavengers, $N. Make the road safe again.'
    WHERE `ID` = 300969;
REPLACE INTO `quest_template` (
`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RewardXPDifficulty`,
`RewardMoney`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`,
`RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`,
`AllowableRaces`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGo2`, `RequiredNpcOrGoCount2`,
`LogTitle`, `LogDescription`, `AreaDescription`, `QuestCompletionLog`) VALUES
(300970, 2, 35, 31, 268, 0, 0, 6, 3500, 2951, 1, 29158, 1, 13088, 1, 7722, 1, 0, 701, 8, 0, 0,
    'Silence the Mystics',
    'Kill 8 Bloodscalp Mystics.',
    'Azshara Crater', 'Bloodscalp Mystics slain.');
UPDATE `quest_template` SET `QuestDescription` =
    'The Bloodscalp mystics are the reason their warriors keep coming back, $N. They patch the wounded, '
    'curse my scouts and whisper to spirits I would rather not meet.$B$BWhile the mystics live, every '
    'raider you cut down is back on his feet by morning.$B$BKill eight Bloodscalp Mystics. Then we will '
    'see how brave the rest of the tribe is.'
    WHERE `ID` = 300970;
REPLACE INTO `quest_template` (
`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RewardXPDifficulty`,
`RewardMoney`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`,
`RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`,
`AllowableRaces`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGo2`, `RequiredNpcOrGoCount2`,
`LogTitle`, `LogDescription`, `AreaDescription`, `QuestCompletionLog`) VALUES
(300971, 2, 37, 33, 268, 1, 3, 6, 3700, 2951, 1, 29158, 1, 13088, 1, 7722, 1, 0, 7356, 1, 0, 0,
    'Plaguemaw the Rotting',
    'Slay Plaguemaw the Rotting. Bring companions.',
    'Azshara Crater', 'Plaguemaw the Rotting slain.');
UPDATE `quest_template` SET `QuestDescription` =
    'Something walks the hills between my post and the Witherbark camp, $N. The trolls call it '
    'Plaguemaw, and even the Witherbark will not go near it.$B$BIt is a hulking, rotting thing, and the '
    'sickness it carries soaks into the ground wherever it sleeps. If it wanders down to the water, the '
    'whole crater drinks its plague.$B$BDo not face it alone. Gather companions, find Plaguemaw the '
    'Rotting and put it down for good.'
    WHERE `ID` = 300971;
REPLACE INTO `quest_template` (
`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RewardXPDifficulty`,
`RewardMoney`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`,
`RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`,
`AllowableRaces`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGo2`, `RequiredNpcOrGoCount2`,
`LogTitle`, `LogDescription`, `AreaDescription`, `QuestCompletionLog`) VALUES
(300972, 2, 43, 39, 268, 0, 0, 6, 4300, 1447, 1, 13089, 1, 17707, 1, 5266, 1, 0, 2736, 10, 575, 4,
    'Unstable Ground',
    'Slay 10 Greater Rock Elementals and 4 Fire Elementals at the dig site.',
    'Azshara Crater', 'The ground around the dig is quiet.');
UPDATE `quest_template` SET `QuestDescription` =
    'Me survey''s goin'' sideways, $N. Every time the Dark Iron blast a new tunnel, the ground answers. '
    'Rock that walks, fire that crawls out of the cracks, and none of it friendly.$B$BThe rock '
    'elementals keep smashin'' me survey stakes and the fire spirits have scorched me tent twice. I '
    'can''t map a claim that won''t hold still!$B$BPut down ten Greater Rock Elementals and four Fire '
    'Elementals around the dig, and mind the Dark Iron while ye''re at it.'
    WHERE `ID` = 300972;
REPLACE INTO `quest_template` (
`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RewardXPDifficulty`,
`RewardMoney`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`,
`RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`,
`AllowableRaces`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGo2`, `RequiredNpcOrGoCount2`,
`LogTitle`, `LogDescription`, `AreaDescription`, `QuestCompletionLog`) VALUES
(300973, 2, 46, 42, 268, 0, 0, 6, 4600, 1447, 1, 13089, 1, 17707, 1, 5266, 1, 0, 5840, 8, 0, 0,
    'Steam and Iron',
    'Slay 8 Dark Iron Steamsmiths.',
    'Azshara Crater', 'Dark Iron Steamsmiths slain.');
UPDATE `quest_template` SET `QuestDescription` =
    'Ye''ve met their Watchmen and their Geologists. Now meet the ones who keep the whole operation '
    'runnin'', $N: the Steamsmiths.$B$BThey keep the Dark Iron drills and pumps hissin'' day and night. '
    'Kill the smiths and the machines choke, and a choked machine digs no tunnels toward me '
    'claim.$B$BSlay eight Dark Iron Steamsmiths. And steer clear of Ambassador Flamelash. That one''s no '
    'smith, and no friend o'' yours.'
    WHERE `ID` = 300973;
REPLACE INTO `quest_template` (
`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RewardXPDifficulty`,
`RewardMoney`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`,
`RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`,
`AllowableRaces`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGo2`, `RequiredNpcOrGoCount2`,
`LogTitle`, `LogDescription`, `AreaDescription`, `QuestCompletionLog`) VALUES
(300974, 2, 42, 38, 268, 0, 0, 6, 4200, 1447, 1, 13089, 1, 17707, 1, 5266, 1, 0, 5268, 10, 0, 0,
    'The Ironfur Menace',
    'Kill 10 Ironfur Bears in the woods south-east of Vex''ara''s camp.',
    'Azshara Crater', 'Ironfur Bears slain.');
UPDATE `quest_template` SET `QuestDescription` =
    'The bears in the woods south-east of my camp have changed, $N. Ironfur, the trappers call them. '
    'Larger than they should be, and far more vicious. The same raw arcane that turned the Timbermaw has '
    'soaked into their blood.$B$BThey disrupt my fieldwork and maul anyone foolish enough to walk those '
    'woods.$B$BKill ten Ironfur Bears. I will study whatever is left of them.'
    WHERE `ID` = 300974;
REPLACE INTO `quest_template` (
`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RewardXPDifficulty`,
`RewardMoney`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`,
`RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`,
`AllowableRaces`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGo2`, `RequiredNpcOrGoCount2`,
`LogTitle`, `LogDescription`, `AreaDescription`, `QuestCompletionLog`) VALUES
(300975, 2, 48, 44, 268, 0, 0, 6, 4800, 1447, 1, 13089, 1, 17707, 1, 5266, 1, 0, 6375, 8, 6378, 4,
    'The Thunderhead Flock',
    'Kill 8 Thunderhead Hippogryphs and 4 Thunderhead Skystormers.',
    'Azshara Crater', 'The Thunderhead flock is thinned.');
UPDATE `quest_template` SET `QuestDescription` =
    'A flock of Thunderhead hippogryphs roosts near the Timbermaw dens, $N, and the storm-callers among '
    'them have begun drawing on the same corruption as everything else in this crater.$B$BWhen they '
    'dive, the air crackles with power that is not theirs. I want it stopped before the flock carries it '
    'further.$B$BKill eight Thunderhead Hippogryphs and four Thunderhead Skystormers.'
    WHERE `ID` = 300975;

DELETE FROM `quest_offer_reward` WHERE `ID` BETWEEN 300967 AND 300975;
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`) VALUES
(300967, ''),
(300968, ''),
(300969, ''),
(300970, ''),
(300971, ''),
(300972, ''),
(300973, ''),
(300974, ''),
(300975, '');
UPDATE `quest_offer_reward` SET `RewardText` =
    'The water tastes clean again this morning, and my scouts are back on their feet.$B$BThe Witherbark '
    'will learn that this river has a warden. Take your pick from the stores, $N.'
    WHERE `ID` = 300967;
UPDATE `quest_offer_reward` SET `RewardText` =
    'Eight fewer brutes near my river. The traps can go back in the water.$B$BYou fight like the tide, '
    '$N. Steady and without mercy.'
    WHERE `ID` = 300968;
UPDATE `quest_offer_reward` SET `RewardText` =
    'The carts came through untouched today, the first time in a week.$B$BYou have my thanks, $N, and '
    'something from the stores besides.'
    WHERE `ID` = 300969;
UPDATE `quest_offer_reward` SET `RewardText` =
    'No more chanting from the troll camp. Their warriors will have to stay down now.$B$BWell done, $N.'
    WHERE `ID` = 300970;
UPDATE `quest_offer_reward` SET `RewardText` =
    'Then the hills are clean, and the river with them.$B$BThat beast frightened trolls, $N. Remember '
    'that when the next one comes. Choose something from the stores.'
    WHERE `ID` = 300971;
UPDATE `quest_offer_reward` SET `RewardText` =
    'Hah! The stakes are standin'' and me tent''s not on fire. A fine day''s work, $N.$B$BTake '
    'somethin'' from me kit. Ye''ve earned it.'
    WHERE `ID` = 300972;
UPDATE `quest_offer_reward` SET `RewardText` =
    'Listen to that, $N. Silence. Not a single pump turnin'' down there.$B$BThe Dark Iron will be '
    'fixin'' boilers for a week. Here, take this.'
    WHERE `ID` = 300973;
UPDATE `quest_offer_reward` SET `RewardText` =
    'Ten carcasses, all of them steeped in arcane. My notes were right.$B$BYou may go, $C. Take '
    'something for your trouble.'
    WHERE `ID` = 300974;
UPDATE `quest_offer_reward` SET `RewardText` =
    'The air over the flock''s roost is still again. Good.$B$BYou are more useful than most who come to '
    'me, $C. Choose your reward.'
    WHERE `ID` = 300975;

DELETE FROM `creature_queststarter` WHERE `quest` BETWEEN 300967 AND 300975;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(300030, 300967),
(300030, 300968),
(300030, 300969),
(300030, 300970),
(300030, 300971),
(300083, 300972),
(300083, 300973),
(300040, 300974),
(300040, 300975);
DELETE FROM `creature_questender` WHERE `quest` BETWEEN 300967 AND 300975;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(300030, 300967),
(300030, 300968),
(300030, 300969),
(300030, 300970),
(300030, 300971),
(300083, 300972),
(300083, 300973),
(300040, 300974),
(300040, 300975);

-- 4. Map markers: one rectangle per objective around its spawns (+25 yd)
DELETE FROM `quest_poi` WHERE `QuestID` BETWEEN 300967 AND 300975;
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`,
`Flags`) VALUES
(300967, 0, 0, 37, 613, 0, 0, 3),
(300967, 1, 1, 37, 613, 0, 0, 3),
(300968, 0, 0, 37, 613, 0, 0, 3),
(300969, 0, 0, 37, 613, 0, 0, 3),
(300969, 1, 1, 37, 613, 0, 0, 3),
(300970, 0, 0, 37, 613, 0, 0, 3),
(300971, 0, 0, 37, 613, 0, 0, 3),
(300972, 0, 0, 37, 613, 0, 0, 3),
(300972, 1, 1, 37, 613, 0, 0, 3),
(300973, 0, 0, 37, 613, 0, 0, 3),
(300974, 0, 0, 37, 613, 0, 0, 3),
(300975, 0, 0, 37, 613, 0, 0, 3),
(300975, 1, 1, 37, 613, 0, 0, 3);
DELETE FROM `quest_poi_points` WHERE `QuestID` BETWEEN 300967 AND 300975;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`) VALUES
(300967, 0, 0, -202, 296),
(300967, 0, 1, -202, 370),
(300967, 0, 2, -120, 370),
(300967, 0, 3, -120, 296),
(300967, 1, 0, -188, 258),
(300967, 1, 1, -188, 377),
(300967, 1, 2, -30, 377),
(300967, 1, 3, -30, 258),
(300968, 0, 0, -128, 237),
(300968, 0, 1, -128, 383),
(300968, 0, 2, -29, 383),
(300968, 0, 3, -29, 237),
(300969, 0, 0, -74, 148),
(300969, 0, 1, -74, 228),
(300969, 0, 2, 36, 228),
(300969, 0, 3, 36, 148),
(300969, 1, 0, -133, 239),
(300969, 1, 1, -133, 349),
(300969, 1, 2, 17, 349),
(300969, 1, 3, 17, 239),
(300970, 0, 0, -123, 173),
(300970, 0, 1, -123, 307),
(300970, 0, 2, 24, 307),
(300970, 0, 3, 24, 173),
(300971, 0, 0, -195, 378),
(300971, 0, 1, -195, 428),
(300971, 0, 2, -145, 428),
(300971, 0, 3, -145, 378),
(300972, 0, 0, 284, 397),
(300972, 0, 1, 284, 536),
(300972, 0, 2, 500, 536),
(300972, 0, 3, 500, 397),
(300972, 1, 0, 368, 413),
(300972, 1, 1, 368, 513),
(300972, 1, 2, 453, 513),
(300972, 1, 3, 453, 413),
(300973, 0, 0, 413, 396),
(300973, 0, 1, 413, 533),
(300973, 0, 2, 498, 533),
(300973, 0, 3, 498, 396),
(300974, 0, 0, 422, -277),
(300974, 0, 1, 422, 59),
(300974, 0, 2, 584, 59),
(300974, 0, 3, 584, -277),
(300975, 0, 0, 257, -209),
(300975, 0, 1, 257, -22),
(300975, 0, 2, 362, -22),
(300975, 0, 3, 362, -209),
(300975, 1, 0, 272, -27),
(300975, 1, 1, 272, 73),
(300975, 1, 2, 385, 73),
(300975, 1, 3, 385, -27);
