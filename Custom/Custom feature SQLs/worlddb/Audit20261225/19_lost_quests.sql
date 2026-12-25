-- Quests that got lost when another one was taken
-- For the database acore_world. Can be run again. Takes effect at the next restart. Undo: 19_lost_quests_revert.sql

-- 1. "Only one of these": 51 groups, 111 quests. The original game lets a player do all of them (While We're Here and Rune Ruination, Hard Falls
--    and Fragile Values). True alternatives with the same name stay as they are.
UPDATE `quest_template_addon` SET `ExclusiveGroup` = 0 WHERE `ID` IN (
    24927, 24928, 24949, 25019, 25020, 25052, 25053, 25054, 25534, 25541, 25655, 25656, 26376, 26377, 26410, 26584, 26657, 26658, 26659, 26791,
    26792, 26829, 26832, 26886, 26887, 26924, 26925, 27075, 27077, 27084, 27086, 27117, 27135, 27341, 27366, 27528, 27529, 27539, 27617, 27618,
    27643, 27645, 27646, 27648, 27688, 27689, 27695, 27696, 27702, 27703, 27719, 27742, 27743, 27744, 27765, 27766, 27796, 27797, 27798, 27803,
    27804, 27807, 27809, 27810, 27812, 27813, 27815, 27883, 27884, 27932, 27933, 28028, 28029, 28030, 28054, 28055, 28056, 28090, 28091, 28103,
    28104, 28173, 28177, 28178, 28179, 28181, 28182, 28191, 28225, 28226, 28246, 28252, 28271, 28272, 28331, 28332, 28357, 28360, 28361, 28370,
    28387, 28388, 28419, 28420, 28421, 28423, 28424, 28434, 28435, 28593, 28594);

-- 2. 181 quests were closed for ever as soon as the quest named as their next one was taken. Among them Anduin's Decision 29901, which 42 quests
--    of the Alliance in the Jade Forest wait for, The Root of the Problem 31026, Going West 30132 and Resonating Blow 26659.
--    They only lose the automatic offer of the next quest.
UPDATE `quest_template` SET `RewardNextQuest` = 0 WHERE `ID` IN (
    24687, 24927, 24928, 24949, 24964, 24965, 24966, 24967, 24968, 24969, 25019, 25020, 25052, 25053, 25054, 25412, 25534, 25541, 25655, 25656,
    26267, 26268, 26376, 26377, 26388, 26410, 26473, 26491, 26492, 26497, 26546, 26547, 26584, 26657, 26658, 26659, 26762, 26791, 26792, 26829,
    26832, 26886, 26887, 26924, 26925, 27004, 27005, 27040, 27041, 27075, 27077, 27084, 27086, 27117, 27135, 27161, 27162, 27163, 27164, 27176,
    27179, 27366, 27369, 27372, 27387, 27389, 27392, 27451, 27452, 27485, 27486, 27528, 27529, 27539, 27612, 27613, 27614, 27615, 27616, 27619,
    27646, 27648, 27688, 27689, 27693, 27695, 27696, 27702, 27703, 27709, 27719, 27742, 27743, 27744, 27761, 27765, 27766, 27777, 27798, 27803,
    27804, 27810, 27813, 27858, 27885, 27886, 27898, 27932, 27933, 27935, 27936, 27942, 28028, 28029, 28030, 28054, 28055, 28056, 28090, 28091,
    28103, 28104, 28173, 28177, 28178, 28179, 28181, 28182, 28191, 28202, 28203, 28204, 28205, 28221, 28225, 28226, 28246, 28252, 28271, 28272,
    28357, 28360, 28361, 28370, 28387, 28388, 28419, 28420, 28421, 28423, 28424, 28428, 28429, 28430, 28431, 28434, 28435, 28593, 28594, 28629,
    28631, 29694, 29716, 29747, 29748, 29879, 29901, 30132, 30271, 30272, 30363, 30485, 30535, 30684, 30695, 31026, 31085, 31306, 31354, 31362, 31398);

-- 3. Protect the World Tree 25317 begins the story of Mount Hyjal at Ysera, also for those who did not take the flight from Moonglade.
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` = 25317;

-- 4. Ga'trul (The Fall of Ga'trul 30070) stands among soldiers of level 191 to 193 and was level 200.
UPDATE `creature_template` SET `minlevel` = 191, `maxlevel` = 193 WHERE `entry` = 66276;

-- 5. French quest texts
UPDATE `quest_template` SET `LogDescription` = 'Find Shakes O''Breen at Faldir''s Cove in Arathi Highlands.' WHERE `ID` = 26336;
UPDATE `quest_template` SET `LogDescription` = 'Find Donnelly Dunwald.' WHERE `ID` = 27643;
UPDATE `quest_template` SET `LogDescription` = 'Find Eoin Dunwald.' WHERE `ID` = 27644;
UPDATE `quest_template` SET `LogDescription` = 'Find Cayden Dunwald.' WHERE `ID` = 27645;
UPDATE `quest_offer_reward` SET `RewardText` = 'Greetings, $n!$b$bWelcome to Dawn''s Blossom, a home of my people.$b$bSadly I must depart. Alas, a Lorewalker''s work is never done.$b$bMake yourself at home. Our people could surely make use of one with your talents.' WHERE `ID` = 30015;

-- 6. clients read the quest texts again
UPDATE `version` SET `cache_id` = `cache_id` + 1;
