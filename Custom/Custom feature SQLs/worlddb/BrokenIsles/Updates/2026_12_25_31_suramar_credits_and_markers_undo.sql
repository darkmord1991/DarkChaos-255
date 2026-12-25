-- Undo of update 31.
UPDATE `smart_scripts` SET `event_flags` = 1, `event_param3` = 0, `event_param4` = 0, `target_type` = 21, `target_param1` = 10, `comment` = 'Killcredit' WHERE `entryorguid` = 97140 AND `source_type` = 0 AND `id` = 1 AND `event_type` = 10;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2 AND `SourceEntry` = 97140 AND `SourceId` = 0;
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 104478 AND `source_type` = 0 AND `id` = 1 AND `event_type` = 40;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 104478 AND `source_type` = 0 AND `id` = 2;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 104478 AND `SourceId` = 0;
UPDATE `quest_poi_points` SET `X` = -413, `Y` = 7112 WHERE `QuestID` = 36920 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -378 AND `Y` = 7143; -- From Within: as before
UPDATE `quest_poi_points` SET `X` = 47, `Y` = 6290 WHERE `QuestID` = 37468 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 184 AND `Y` = 6342; -- Into the Academy: as before
UPDATE `quest_poi_points` SET `X` = -294, `Y` = 7334 WHERE `QuestID` = 37656 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -212 AND `Y` = 7365; -- Fel Machinations: as before
UPDATE `quest_poi_points` SET `X` = 628, `Y` = 6560 WHERE `QuestID` = 38014 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 612 AND `Y` = 6673; -- Feasting on the Dragon: as before
UPDATE `quest_poi_points` SET `X` = -841, `Y` = 4634 WHERE `QuestID` = 38035 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 3215 AND `Y` = 3087; -- A Royal Summons: as before
UPDATE `quest_poi_points` SET `X` = 1729, `Y` = 6832 WHERE `QuestID` = 38143 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1652 AND `Y` = 6867; -- Awakening the Archdruid: as before
UPDATE `quest_poi_points` SET `X` = 1965, `Y` = 6911 WHERE `QuestID` = 38147 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1813 AND `Y` = 6870; -- Entangled Dreams: as before
UPDATE `quest_poi_points` SET `X` = 2656, `Y` = 6683 WHERE `QuestID` = 38148 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 2611 AND `Y` = 6745; -- Return to the Grove: as before
UPDATE `quest_poi_points` SET `X` = -451, `Y` = 5716 WHERE `QuestID` = 38232 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -424 AND `Y` = 5794; -- Minion! Kill Them!: as before
UPDATE `quest_poi_points` SET `X` = -451, `Y` = 5716 WHERE `QuestID` = 38232 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = -424 AND `Y` = 5794; -- Minion! Kill Them!: as before
UPDATE `quest_poi_points` SET `X` = 2610, `Y` = 6694 WHERE `QuestID` = 38322 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 2611 AND `Y` = 6745; -- Return to the Grove: as before
UPDATE `quest_poi_points` SET `X` = 2610, `Y` = 6694 WHERE `QuestID` = 38323 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 2611 AND `Y` = 6745; -- Return to the Grove: as before
UPDATE `quest_poi_points` SET `X` = 2427, `Y` = 2363 WHERE `QuestID` = 38342 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 2348 AND `Y` = 2388; -- Another Way: as before
UPDATE `quest_poi_points` SET `X` = 3979, `Y` = 2897 WHERE `QuestID` = 38362 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 4348 AND `Y` = 2832; -- A Grim Trophy: as before
UPDATE `quest_poi_points` SET `X` = -451, `Y` = 5716 WHERE `QuestID` = 38460 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -424 AND `Y` = 5794; -- Let's Make A Deal: as before
UPDATE `quest_poi_points` SET `X` = 2637, `Y` = 6715 WHERE `QuestID` = 38595 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 2739 AND `Y` = 6293; -- Malfurion's Fury: as before
UPDATE `quest_poi_points` SET `X` = 2551, `Y` = 2327 WHERE `QuestID` = 38612 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 2495 AND `Y` = 2303; -- A Grapple a Day: as before
UPDATE `quest_poi_points` SET `X` = 2551, `Y` = 2327 WHERE `QuestID` = 38616 AND `Idx1` = 3 AND `Idx2` = 0 AND `X` = 2495 AND `Y` = 2303; -- Built to Scale: as before
UPDATE `quest_poi_points` SET `X` = 2788, `Y` = 7254 WHERE `QuestID` = 38691 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 3018 AND `Y` = 7355; -- Jarod's Mission: as before
UPDATE `quest_poi_points` SET `X` = 3072, `Y` = 7377 WHERE `QuestID` = 38714 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 3018 AND `Y` = 7355; -- Maiev's Trail: as before
UPDATE `quest_poi_points` SET `X` = 3053, `Y` = 7406 WHERE `QuestID` = 38715 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 3018 AND `Y` = 7355; -- The Rook's Guard: as before
UPDATE `quest_poi_points` SET `X` = 3252, `Y` = 7280 WHERE `QuestID` = 38717 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 3338 AND `Y` = 7370; -- Black Rook Prison: as before
UPDATE `quest_poi_points` SET `X` = 3848, `Y` = 4476 WHERE `QuestID` = 38916 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 3866 AND `Y` = 4516; -- Secrets of Highmountain: as before
UPDATE `quest_poi_points` SET `X` = 1936, `Y` = 6656 WHERE `QuestID` = 39032 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 2033 AND `Y` = 6644; -- A Summons from Saylanna: as before
UPDATE `quest_poi_points` SET `X` = 5830, `Y` = 4607 WHERE `QuestID` = 39426 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 5870 AND `Y` = 4578; -- Blood Debt: as before
UPDATE `quest_poi_points` SET `X` = 4231, `Y` = 4861 WHERE `QuestID` = 39572 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 4057 AND `Y` = 4373; -- Moozy's Adventure: as before
UPDATE `quest_poi_points` SET `X` = 3420, `Y` = 4294 WHERE `QuestID` = 39578 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 3405 AND `Y` = 4186; -- Titanic Showdown: as before
UPDATE `quest_poi_points` SET `X` = 4723, `Y` = 4776 WHERE `QuestID` = 39764 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 4818 AND `Y` = 4786; -- Shiny, But Deadly: as before
UPDATE `quest_poi_points` SET `X` = 4880, `Y` = 3796 WHERE `QuestID` = 39769 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 4994 AND `Y` = 3778; -- The Gates of Wax: as before
UPDATE `quest_poi_points` SET `X` = 3946, `Y` = 3917 WHERE `QuestID` = 39777 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 3659 AND `Y` = 3918; -- Buy Us Time: as before
UPDATE `quest_poi_points` SET `X` = 3662, `Y` = 3928 WHERE `QuestID` = 39780 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 3944 AND `Y` = 3923; -- The Underking: as before
UPDATE `quest_poi_points` SET `X` = 6210, `Y` = 4184 WHERE `QuestID` = 40047 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 6447 AND `Y` = 4668; -- I'll Huff, I'll Puff...: as before
UPDATE `quest_poi_points` SET `X` = 6210, `Y` = 4184 WHERE `QuestID` = 40102 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 6447 AND `Y` = 4668; -- Murlocs: The Next Generation: as before
UPDATE `quest_poi_points` SET `X` = 4819, `Y` = 6388 WHERE `QuestID` = 40170 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 4500 AND `Y` = 4859; -- Amateur Hour: as before
UPDATE `quest_poi_points` SET `X` = 3471, `Y` = 4251 WHERE `QuestID` = 40219 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 3652 AND `Y` = 4341; -- In Defiance of Deathwing: as before
UPDATE `quest_poi_points` SET `X` = 3471, `Y` = 4251 WHERE `QuestID` = 40219 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 3652 AND `Y` = 4341; -- In Defiance of Deathwing: as before
UPDATE `quest_poi_points` SET `X` = 1913, `Y` = 4117 WHERE `QuestID` = 40227 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1822 AND `Y` = 3930; -- Bad Intentions: as before
UPDATE `quest_poi_points` SET `X` = 5775, `Y` = 4677 WHERE `QuestID` = 40229 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 5870 AND `Y` = 4578; -- Step into the Dark: as before
UPDATE `quest_poi_points` SET `X` = 6210, `Y` = 4184 WHERE `QuestID` = 40230 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 6447 AND `Y` = 4668; -- Oh, the Clawdacity!: as before
UPDATE `quest_poi_points` SET `X` = 973, `Y` = 2607 WHERE `QuestID` = 40334 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1258 AND `Y` = 2646; -- Fisherman's Tonic: as before
UPDATE `quest_poi_points` SET `X` = 1257, `Y` = 4722 WHERE `QuestID` = 40424 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 1167 AND `Y` = 4563; -- A Desperate Journey: as before
UPDATE `quest_poi_points` SET `X` = 1189, `Y` = 4655 WHERE `QuestID` = 40424 AND `Idx1` = 2 AND `Idx2` = 0 AND `X` = 1167 AND `Y` = 4563; -- A Desperate Journey: as before
UPDATE `quest_poi_points` SET `X` = 3721, `Y` = 3931 WHERE `QuestID` = 40594 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 3926 AND `Y` = 3924; -- Justice Rains from Above: as before
UPDATE `quest_poi_points` SET `X` = 1675, `Y` = 4973 WHERE `QuestID` = 40796 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1675 AND `Y` = 4564; -- Lingering on the Edge: as before
UPDATE `quest_poi_points` SET `X` = -413, `Y` = 7112 WHERE `QuestID` = 40815 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -378 AND `Y` = 7143; -- From Within: as before
UPDATE `quest_poi_points` SET `X` = 1642, `Y` = 5664 WHERE `QuestID` = 41143 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 1530 AND `Y` = 5812; -- Mglrgrs Of Our Grmlgrlr: as before
UPDATE `quest_poi_points` SET `X` = 2317, `Y` = 5482 WHERE `QuestID` = 41197 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 2301 AND `Y` = 5233; -- You've Got to Be Kitten Me Right Meow: as before
UPDATE `quest_poi_points` SET `X` = 2260, `Y` = 5298 WHERE `QuestID` = 41453 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 2320 AND `Y` = 5473; -- Homeward Bounding: as before
UPDATE `quest_poi_points` SET `X` = 2324, `Y` = 5470 WHERE `QuestID` = 41462 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 2301 AND `Y` = 5233; -- Trouble Has Huge Feet: as before
UPDATE `quest_poi_points` SET `X` = 1479, `Y` = 4410 WHERE `QuestID` = 41607 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1315 AND `Y` = 4413; -- Taking a Promenade: as before
UPDATE `quest_poi_points` SET `X` = 1482, `Y` = 4407 WHERE `QuestID` = 41916 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 813 AND `Y` = 4346; -- A Better Future: as before
UPDATE `quest_poi_points` SET `X` = 3884, `Y` = 3990 WHERE `QuestID` = 42088 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 3944 AND `Y` = 3923; -- Evacuate Snowmane: as before
UPDATE `quest_poi_points` SET `X` = -451, `Y` = 5716 WHERE `QuestID` = 42238 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -424 AND `Y` = 5794; -- Missing Demon: as before
UPDATE `quest_poi_points` SET `X` = 1455, `Y` = 5800 WHERE `QuestID` = 42728 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1530 AND `Y` = 5815; -- A Mlrglrmg For Grlmrgl: as before
UPDATE `quest_poi_points` SET `X` = 1334, `Y` = 3488 WHERE `QuestID` = 42835 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1524 AND `Y` = 3544; -- The Old Fashioned Way: as before
UPDATE `quest_poi_points` SET `X` = 969, `Y` = 4485 WHERE `QuestID` = 43317 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1142 AND `Y` = 4257; -- In the Bag: as before
UPDATE `quest_poi_points` SET `X` = 1142, `Y` = 4256 WHERE `QuestID` = 43813 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1204 AND `Y` = 4248; -- Sanctum of Order Teleporter Online!: as before
UPDATE `quest_poi_points` SET `X` = -413, `Y` = 7112 WHERE `QuestID` = 44140 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -378 AND `Y` = 7143; -- From Within: as before
UPDATE `quest_poi_points` SET `X` = 1279, `Y` = 4205 WHERE `QuestID` = 44832 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1235 AND `Y` = 4214; -- Scouting the Breach: as before
UPDATE `quest_poi_points` SET `X` = 1776, `Y` = 4627 WHERE `QuestID` = 44870 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 1722 AND `Y` = 4604; -- Mouths to Feed: as before
UPDATE `quest_poi_points` SET `X` = 1551, `Y` = 4464 WHERE `QuestID` = 45056 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1675 AND `Y` = 4564; -- Noressa: as before
UPDATE `quest_poi_points` SET `X` = 1675, `Y` = 4973 WHERE `QuestID` = 45056 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 1675 AND `Y` = 4564; -- Noressa: as before
UPDATE `quest_poi_points` SET `X` = 1719, `Y` = 4597 WHERE `QuestID` = 45067 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1777 AND `Y` = 4624; -- Telemantic Expanse: as before
UPDATE `quest_poi` SET `WorldMapAreaId` = 1226 WHERE `QuestID` = 38035 AND `id` = 0 AND `WorldMapAreaId` = 1228; -- A Royal Summons
DELETE FROM `quest_poi_points` WHERE `QuestID` = 44827 AND `Idx1` = 1; -- Citizens' Army
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(44827, 1, 0, 3204, 7160, 26972),
(44827, 1, 1, 3257, 7214, 26972),
(44827, 1, 2, 3269, 7228, 26972),
(44827, 1, 3, 3063, 7383, 26972),
(44827, 1, 4, 2917, 7406, 26972),
(44827, 1, 5, 2921, 7378, 26972),
(44827, 1, 6, 2934, 7326, 26972),
(44827, 1, 7, 3007, 7182, 26972),
(44827, 1, 8, 3048, 7177, 26972);
UPDATE `quest_poi` SET `WorldMapAreaId` = 1229 WHERE `QuestID` = 44827 AND `id` = 1 AND `WorldMapAreaId` = 1232; -- Citizens' Army
UPDATE `quest_poi_points` SET `X` = 2984, `Y` = 7401 WHERE `QuestID` = 44829 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 2676 AND `Y` = 4765; -- We Need Weapons: as before
UPDATE `quest_poi` SET `WorldMapAreaId` = 1229 WHERE `QuestID` = 44829 AND `id` = 0 AND `WorldMapAreaId` = 1232; -- We Need Weapons
UPDATE `quest_poi_points` SET `X` = 3145, `Y` = 7315 WHERE `QuestID` = 44829 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 2743 AND `Y` = 5158; -- We Need Weapons: as before
UPDATE `quest_poi` SET `WorldMapAreaId` = 1229 WHERE `QuestID` = 44829 AND `id` = 1 AND `WorldMapAreaId` = 1232; -- We Need Weapons
UPDATE `quest_poi_points` SET `X` = 3155, `Y` = 7149 WHERE `QuestID` = 44829 AND `Idx1` = 2 AND `Idx2` = 0 AND `X` = 2798 AND `Y` = 4973; -- We Need Weapons: as before
UPDATE `quest_poi` SET `WorldMapAreaId` = 1229 WHERE `QuestID` = 44829 AND `id` = 2 AND `WorldMapAreaId` = 1232; -- We Need Weapons
DELETE FROM `quest_poi_points` WHERE `QuestID` = 44830 AND `Idx1` = 1; -- Learning From the Dead
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(44830, 1, 0, 3081, 7094, 26972),
(44830, 1, 1, 3167, 7094, 26972),
(44830, 1, 2, 3272, 7102, 26972),
(44830, 1, 3, 3338, 7145, 26972),
(44830, 1, 4, 3299, 7258, 26972),
(44830, 1, 5, 3054, 7473, 26972),
(44830, 1, 6, 2933, 7465, 26972),
(44830, 1, 7, 2898, 7422, 26972),
(44830, 1, 8, 2874, 7336, 26972),
(44830, 1, 9, 2886, 7231, 26972),
(44830, 1, 10, 2925, 7164, 26972),
(44830, 1, 11, 3018, 7102, 26972);
UPDATE `quest_poi` SET `WorldMapAreaId` = 1229 WHERE `QuestID` = 44830 AND `id` = 1 AND `WorldMapAreaId` = 1232; -- Learning From the Dead
UPDATE `quest_poi_points` SET `X` = 2900, `Y` = 7347 WHERE `QuestID` = 38715 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 3048 AND `Y` = 7404; -- The Rook's Guard: as before
UPDATE `quest_poi_points` SET `X` = 3102, `Y` = 7244 WHERE `QuestID` = 38715 AND `Idx1` = 2 AND `Idx2` = 0 AND `X` = 2900 AND `Y` = 7347; -- The Rook's Guard: as before
UPDATE `quest_poi_points` SET `X` = 3016, `Y` = 7362 WHERE `QuestID` = 38715 AND `Idx1` = 3 AND `Idx2` = 0 AND `X` = 3053 AND `Y` = 7285; -- The Rook's Guard: as before
UPDATE `quest_poi_points` SET `X` = 2272, `Y` = 3588 WHERE `QuestID` = 40748 AND `Idx1` = 4 AND `Idx2` = 0 AND `X` = 2169 AND `Y` = 3471; -- Network Security: as before
UPDATE `quest_poi_points` SET `X` = 1680, `Y` = 4819 WHERE `QuestID` = 44790 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 1626 AND `Y` = 4777; -- Trial by Demonfire: as before
UPDATE `quest_poi_points` SET `X` = 532, `Y` = 4321 WHERE `QuestID` = 41989 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 526 AND `Y` = 4253; -- Blood of My Blood: as before
UPDATE `quest_poi` SET `ObjectiveIndex` = 1 WHERE `QuestID` = 44719 AND `id` = 1 AND `ObjectiveIndex` = 2; -- Breaching the Sanctum: as before
UPDATE `quest_poi` SET `ObjectiveIndex` = 2 WHERE `QuestID` = 44719 AND `id` = 2 AND `ObjectiveIndex` = 1; -- Breaching the Sanctum: as before
