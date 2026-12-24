-- Quests that stop at a dialogue option nobody can see (2026-12-23)
--
-- 1. Characters in Deepholm, Uldum, Tanaris and the Twilight Highlands: the option was imported as hidden.
-- 2. Characters whose option was never imported (Pandaria, Hyjal, Tirisfal, Tanaris, the Highlands).
-- 3. Map markers for the characters that take the quests of 13_quest_givers.sql back.
-- 4. Map 750: 24 copied dialogue menus had lost every condition of their originals, their next pages were missing, and seven copied characters waited for the menu number of the original.
-- 5. Battlefront Triage, Reactivate the Constructs, Gobbles!, Salhet's Gambit, Planting the Seed of Fear: the script never started.
-- 6. Creature 69627 (Amber Parasite, Dread Wastes) had no template (80 error lines per hour).
-- Made simple: the Injured Earthen and the War Constructs are clicked, no patch kit needed; talking to Schnottz counts, his ritual scene is not shown; the tadpoles pass out when you get within 5 yards.
-- Works after a restart. Undo: 15_quest_talk.revert.sql

-- 1. hidden options become visible
UPDATE `gossip_menu_option` SET `OptionType` = 1, `OptionNpcFlag` = 1 WHERE `OptionID` = 0 AND `MenuID` IN (10978, 10982, 11093, 11739, 11872, 11873, 11916, 12055, 12058, 12397, 12459);
UPDATE `gossip_menu_option` SET `OptionType` = 1, `OptionNpcFlag` = 1 WHERE `OptionID` = 1 AND `MenuID` IN (12227);
UPDATE `creature_template` SET `gossip_menu_id` = 11093 WHERE `entry` IN (4205471, 4205472, 4205473, 4205475); -- the Dunemaul ogres sign the charter
UPDATE `creature_template` SET `gossip_menu_id` = 11872 WHERE `entry` = 44647; -- Mariahn the Soulcleanser
UPDATE `creature_template` SET `npcflag` = 1 WHERE `entry` = 46100; -- the Salvageable Shredder can be used (27622)
UPDATE `creature_template` SET `gossip_menu_id` = 4206646 WHERE `entry` = 4211811; -- Narain Soothfancy gets a menu of his own, 6646 is the stock one
UPDATE `smart_scripts` SET `event_param2` = 1 WHERE `entryorguid` = 47195 AND `source_type` = 0 AND `id` IN (2); -- Slate Quicksand: the ritual is option 1

-- 2. missing options
DELETE FROM `gossip_menu_option` WHERE (`MenuID` = 55267 AND `OptionID` = 0) OR (`MenuID` = 13354 AND `OptionID` = 0) OR (`MenuID` = 13468 AND `OptionID` = 0) OR (`MenuID` = 59392 AND `OptionID` = 0) OR (`MenuID` = 59392 AND `OptionID` = 1) OR (`MenuID` = 13646 AND `OptionID` = 0) OR (`MenuID` = 13850 AND `OptionID` = 1) OR (`MenuID` = 14381 AND `OptionID` = 0) OR (`MenuID` = 4206646 AND `OptionID` = 0) OR (`MenuID` = 12271 AND `OptionID` = 0) OR (`MenuID` = 12204 AND `OptionID` = 0) OR (`MenuID` = 11136 AND `OptionID` = 0) OR (`MenuID` = 12975 AND `OptionID` = 0) OR (`MenuID` = 12981 AND `OptionID` = 0) OR (`MenuID` = 12979 AND `OptionID` = 0);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(55267, 0, 0, 'Come on, little one. Let''s get you out of here.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(13354, 0, 0, 'Please, Yi-Mo: your aunt''s worried sick about you.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(13468, 0, 0, 'I''m ready, Koro.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(59392, 0, 0, 'I have a piece of jade for you.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(59392, 1, 0, 'I would like to fly to the Temple of the Jade Serpent.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(13646, 0, 0, 'I am ready to leave.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(13850, 1, 0, 'I''m ready to go!', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(14381, 0, 0, 'Let''s do this, Mishi!', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(4206646, 0, 0, 'I''m ready to pilot our silithid.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(12271, 0, 0, 'Come on, let''s get out of here!', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(12204, 0, 0, 'Hop in, baby.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(11136, 0, 0, 'Your father?', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(12975, 0, 0, 'And why is that, exactly?', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(12981, 0, 0, 'I''m sorry to hear that.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(12979, 0, 0, 'Fascinating.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0);
UPDATE `creature_template` SET `gossip_menu_id` = 55267 WHERE `entry` = 55267;
UPDATE `creature_template` SET `gossip_menu_id` = 59392 WHERE `entry` = 59392;
UPDATE `smart_scripts` SET `event_param1` = 4206646 WHERE `entryorguid` = 4211811 AND `source_type` = 0 AND `id` IN (1); -- Narain Soothfancy
UPDATE `smart_scripts` SET `event_param1` = 13354 WHERE `entryorguid` = 58376 AND `source_type` = 0 AND `id` IN (1); -- Yi-Mo Longbrow
UPDATE `smart_scripts` SET `event_param1` = 13468 WHERE `entryorguid` = 58547 AND `source_type` = 0 AND `id` IN (1); -- Koro Mistwalker
UPDATE `smart_scripts` SET `event_param1` = 13646 WHERE `entryorguid` = 59899 AND `source_type` = 0 AND `id` IN (0); -- Fei
UPDATE `smart_scripts` SET `event_param1` = 14381 WHERE `entryorguid` = 64244 AND `source_type` = 0 AND `id` IN (0); -- Mishi
UPDATE `smart_scripts` SET `event_param1` = 13850 WHERE `entryorguid` = 62377 AND `source_type` = 0 AND `id` IN (0, 4); -- Gardener Fran
UPDATE `smart_scripts` SET `event_param2` = 1 WHERE `entryorguid` = 62377 AND `source_type` = 0 AND `id` IN (0); -- I'm ready to go!
UPDATE `smart_scripts` SET `event_param2` = 0 WHERE `entryorguid` = 62377 AND `source_type` = 0 AND `id` IN (4); -- hops
UPDATE `smart_scripts` SET `event_param1` = 12204 WHERE `entryorguid` = 47126 AND `source_type` = 0 AND `id` IN (0, 1, 2, 3, 4); -- Blood Elf Admirer
-- her last line sent the player to map 0; the ride counts for the whole story instead
UPDATE `smart_scripts` SET `action_type` = 33 WHERE `entryorguid` = 47126 AND `source_type` = 0 AND `id` IN (2); -- credit
UPDATE `smart_scripts` SET `action_param1` = 46471 WHERE `entryorguid` = 47126 AND `source_type` = 0 AND `id` IN (2); -- Deathwing
DELETE FROM `gossip_menu` WHERE (`MenuID` = 4206646 AND `TextID` = 7902) OR (`MenuID` = 11136 AND `TextID` = 15489) OR (`MenuID` = 12975 AND `TextID` = 18250) OR (`MenuID` = 12979 AND `TextID` = 18254) OR (`MenuID` = 12981 AND `TextID` = 18256);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(4206646, 7902),
(11136, 15489),
(12975, 18250),
(12979, 18254),
(12981, 18256);

-- the options show only while the quest is in the log
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND ((`SourceGroup` = 10978 AND `SourceEntry` = 0) OR (`SourceGroup` = 10982 AND `SourceEntry` = 0) OR (`SourceGroup` = 11093 AND `SourceEntry` = 0) OR (`SourceGroup` = 11136 AND `SourceEntry` = 0) OR (`SourceGroup` = 11739 AND `SourceEntry` = 0) OR (`SourceGroup` = 11872 AND `SourceEntry` = 0) OR (`SourceGroup` = 11873 AND `SourceEntry` = 0) OR (`SourceGroup` = 11916 AND `SourceEntry` = 0) OR (`SourceGroup` = 12055 AND `SourceEntry` = 0) OR (`SourceGroup` = 12058 AND `SourceEntry` = 0) OR (`SourceGroup` = 12204 AND `SourceEntry` = 0) OR (`SourceGroup` = 12227 AND `SourceEntry` = 1) OR (`SourceGroup` = 12271 AND `SourceEntry` = 0) OR (`SourceGroup` = 12397 AND `SourceEntry` = 0) OR (`SourceGroup` = 12459 AND `SourceEntry` = 0) OR (`SourceGroup` = 13354 AND `SourceEntry` = 0) OR (`SourceGroup` = 13468 AND `SourceEntry` = 0) OR (`SourceGroup` = 13646 AND `SourceEntry` = 0) OR (`SourceGroup` = 13850 AND `SourceEntry` = 1) OR (`SourceGroup` = 14381 AND `SourceEntry` = 0) OR (`SourceGroup` = 55267 AND `SourceEntry` = 0) OR (`SourceGroup` = 59392 AND `SourceEntry` = 0) OR (`SourceGroup` = 59392 AND `SourceEntry` = 1) OR (`SourceGroup` = 4206646 AND `SourceEntry` = 0));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 10978, 0, 0, 0, 9, 0, 24703, 0, 0, 0, 0, 0, '', 'DC quest talk: option 10978/0 while quest 24703 is taken'),
(15, 10982, 0, 0, 0, 9, 0, 24703, 0, 0, 0, 0, 0, '', 'DC quest talk: option 10982/0 while quest 24703 is taken'),
(15, 11093, 0, 0, 0, 9, 0, 24955, 0, 0, 0, 0, 0, '', 'DC quest talk: option 11093/0 while quest 24955 is taken'),
(15, 11136, 0, 0, 0, 9, 0, 24979, 0, 0, 0, 0, 0, '', 'DC quest talk: option 11136/0 while quest 24979 is taken'),
(15, 11739, 0, 0, 0, 9, 0, 26583, 0, 0, 0, 0, 0, '', 'DC quest talk: option 11739/0 while quest 26583 is taken'),
(15, 11739, 0, 0, 1, 9, 0, 28390, 0, 0, 0, 0, 0, '', 'DC quest talk: option 11739/0 while quest 28390 is taken'),
(15, 11872, 0, 0, 0, 9, 0, 26827, 0, 0, 0, 0, 0, '', 'DC quest talk: option 11872/0 while quest 26827 is taken'),
(15, 11873, 0, 0, 0, 9, 0, 26827, 0, 0, 0, 0, 0, '', 'DC quest talk: option 11873/0 while quest 26827 is taken'),
(15, 11916, 0, 0, 0, 9, 0, 26632, 0, 0, 0, 0, 0, '', 'DC quest talk: option 11916/0 while quest 26632 is taken'),
(15, 12055, 0, 0, 0, 9, 0, 27516, 0, 0, 0, 0, 0, '', 'DC quest talk: option 12055/0 while quest 27516 is taken'),
(15, 12058, 0, 0, 0, 9, 0, 27541, 0, 0, 0, 0, 0, '', 'DC quest talk: option 12058/0 while quest 27541 is taken'),
(15, 12204, 0, 0, 0, 9, 0, 27715, 0, 0, 0, 0, 0, '', 'DC quest talk: option 12204/0 while quest 27715 is taken'),
(15, 12227, 1, 0, 0, 9, 0, 27934, 0, 0, 0, 0, 0, '', 'DC quest talk: option 12227/1 while quest 27934 is taken'),
(15, 12271, 0, 0, 0, 9, 0, 28055, 0, 0, 0, 0, 0, '', 'DC quest talk: option 12271/0 while quest 28055 is taken'),
(15, 12397, 0, 0, 0, 9, 0, 28266, 0, 0, 0, 0, 0, '', 'DC quest talk: option 12397/0 while quest 28266 is taken'),
(15, 12397, 0, 0, 1, 9, 0, 28438, 0, 0, 0, 0, 0, '', 'DC quest talk: option 12397/0 while quest 28438 is taken'),
(15, 12459, 0, 0, 0, 9, 0, 28409, 0, 0, 0, 0, 0, '', 'DC quest talk: option 12459/0 while quest 28409 is taken'),
(15, 12459, 0, 0, 1, 9, 0, 28864, 0, 0, 0, 0, 0, '', 'DC quest talk: option 12459/0 while quest 28864 is taken'),
(15, 13354, 0, 0, 0, 9, 0, 30082, 0, 0, 0, 0, 0, '', 'DC quest talk: option 13354/0 while quest 30082 is taken'),
(15, 13468, 0, 0, 0, 9, 0, 30269, 0, 0, 0, 0, 0, '', 'DC quest talk: option 13468/0 while quest 30269 is taken'),
(15, 13646, 0, 0, 0, 9, 0, 30648, 0, 0, 0, 0, 0, '', 'DC quest talk: option 13646/0 while quest 30648 is taken'),
(15, 13850, 1, 0, 0, 9, 0, 30050, 0, 0, 0, 0, 0, '', 'DC quest talk: option 13850/1 while quest 30050 is taken'),
(15, 14381, 0, 0, 0, 9, 0, 31303, 0, 0, 0, 0, 0, '', 'DC quest talk: option 14381/0 while quest 31303 is taken'),
(15, 55267, 0, 0, 0, 9, 0, 29716, 0, 0, 0, 0, 0, '', 'DC quest talk: option 55267/0 while quest 29716 is taken'),
(15, 59392, 0, 0, 0, 9, 0, 30495, 0, 0, 0, 0, 0, '', 'DC quest talk: option 59392/0 while quest 30495 is taken'),
(15, 59392, 1, 0, 0, 9, 0, 29932, 0, 0, 0, 0, 0, '', 'DC quest talk: option 59392/1 while quest 29932 is taken'),
(15, 4206646, 0, 0, 0, 9, 0, 24953, 0, 0, 0, 0, 0, '', 'DC quest talk: option 4206646/0 while quest 24953 is taken');

-- 3. map markers at the characters that take the quests back
UPDATE `quest_poi` SET `ObjectiveIndex` = 0 WHERE `QuestID` IN (28317, 28450) AND `id` = 0; -- the walk-up credit of 48316
DELETE FROM `quest_poi` WHERE (`QuestID` = 28317 AND `id` = 1) OR (`QuestID` = 28450 AND `id` = 1) OR (`QuestID` = 28435 AND `id` = 1) OR (`QuestID` = 27985 AND `id` = 1) OR (`QuestID` = 28061 AND `id` = 2) OR (`QuestID` = 28062 AND `id` = 1) OR (`QuestID` = 27709 AND `id` = 1) OR (`QuestID` = 27886 AND `id` = 1);
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `VerifiedBuild`) VALUES
(28317, 1, -1, 753, 1301, 0, 0, 1, 0),
(28450, 1, -1, 753, 1301, 0, 0, 1, 0),
(28435, 1, -1, 753, 1301, 0, 0, 1, 0),
(27985, 1, -1, 753, 1300, 0, 0, 1, 0),
(28061, 2, -1, 753, 1300, 0, 0, 1, 0),
(28062, 1, -1, 753, 1300, 0, 0, 1, 0),
(27709, 1, -1, 753, 1299, 0, 0, 1, 0),
(27886, 1, -1, 753, 1299, 0, 0, 1, 0);
DELETE FROM `quest_poi_points` WHERE (`QuestID` = 28317 AND `Idx1` = 1) OR (`QuestID` = 28450 AND `Idx1` = 1) OR (`QuestID` = 28435 AND `Idx1` = 1) OR (`QuestID` = 27985 AND `Idx1` = 1) OR (`QuestID` = 28061 AND `Idx1` = 2) OR (`QuestID` = 28062 AND `Idx1` = 1) OR (`QuestID` = 27709 AND `Idx1` = 1) OR (`QuestID` = 27886 AND `Idx1` = 1);
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(28317, 1, 0, -8396, -2786, 0),
(28450, 1, 0, -7500, -2189, 0),
(28435, 1, 0, -8072, -1893, 0),
(27985, 1, 0, -6491, -983, 0),
(28061, 2, 0, -6501, -1173, 0),
(28062, 1, 0, -6501, -1173, 0),
(27709, 1, 0, -6896, -3375, 0),
(27886, 1, 0, -6896, -3375, 0);
UPDATE `quest_poi_points` SET `X` = 4923, `Y` = -1875 WHERE `QuestID` = 25411 AND `Idx1` = 1 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 4887, `Y` = -2816 WHERE `QuestID` = 25663 AND `Idx1` = 0 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = -7036, `Y` = -2552 WHERE `QuestID` = 27858 AND `Idx1` = 0 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = -7036, `Y` = -2552 WHERE `QuestID` = 27898 AND `Idx1` = 0 AND `Idx2` = 0;

-- 4. the copied menus of map 750 get the conditions of their originals back, then their scripts wait for the right menu
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (14, 15) AND `SourceGroup` IN (3700347, 3700349, 3702208, 3702562, 3702703, 3702984, 3703131, 3703142, 3703803, 3703925, 3704687, 3704694, 3704783, 3705482, 3706092, 3709821, 3710215, 3721210, 3721400, 3730201, 3756000, 4201470, 4206094, 4206658);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(14, 3702208, 2844, 0, 0, 8, 0, 3781, 0, 0, 1, 0, 0, '', 'DC copy of the condition on menu 2208'),
(14, 3702208, 2845, 0, 0, 8, 0, 3781, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 2208'),
(14, 3702208, 2848, 0, 0, 6, 0, 67, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 2208'),
(14, 3702703, 3377, 0, 0, 8, 0, 100975, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 2703'),
(14, 3703131, 4788, 0, 0, 8, 0, 100979, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 3131'),
(14, 3703803, 4636, 0, 0, 8, 0, 105248, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 3803'),
(14, 3703925, 4783, 0, 0, 15, 0, 511, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 3925'),
(14, 3703925, 4784, 0, 0, 15, 0, 1024, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 3925'),
(14, 3704687, 4783, 0, 0, 15, 0, 511, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 4687'),
(14, 3704687, 4784, 0, 0, 15, 0, 1024, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 4687'),
(14, 3704694, 4993, 0, 0, 15, 0, 4, 0, 0, 1, 0, 0, '', 'DC copy of the condition on menu 4694'),
(14, 3704694, 6160, 0, 0, 15, 0, 4, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 4694'),
(14, 3704783, 5838, 0, 0, 15, 0, 4, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 4783'),
(14, 3704783, 5839, 0, 0, 15, 0, 4, 0, 0, 1, 0, 0, '', 'DC copy of the condition on menu 4783'),
(14, 3706092, 7249, 0, 0, 25, 0, 23486, 0, 0, 1, 0, 0, '', 'DC copy of the condition on menu 6092'),
(14, 3706092, 10366, 0, 0, 25, 0, 23486, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 6092'),
(14, 3709821, 13557, 0, 0, 15, 0, 4, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 9821'),
(14, 3709821, 13584, 0, 0, 15, 0, 4, 0, 0, 1, 0, 0, '', 'DC copy of the condition on menu 9821'),
(14, 4201470, 2140, 0, 0, 8, 0, 3528, 0, 0, 1, 0, 0, '', 'DC copy of the condition on menu 1470'),
(14, 4201470, 2140, 0, 1, 2, 0, 10818, 1, 1, 0, 0, 0, '', 'DC copy of the condition on menu 1470'),
(14, 4206094, 7251, 0, 0, 25, 0, 23489, 0, 0, 1, 0, 0, '', 'DC copy of the condition on menu 6094'),
(14, 4206658, 7916, 0, 0, 8, 0, 8599, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 6658'),
(15, 3700347, 0, 0, 0, 1, 0, 24755, 0, 0, 1, 0, 0, '', 'DC copy of the condition on menu 347'),
(15, 3700347, 0, 0, 0, 12, 0, 12, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 347'),
(15, 3700349, 0, 0, 0, 1, 0, 24755, 0, 0, 1, 0, 0, '', 'DC copy of the condition on menu 349'),
(15, 3700349, 0, 0, 0, 12, 0, 12, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 349'),
(15, 3702208, 0, 0, 0, 8, 0, 3781, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 2208'),
(15, 3702208, 0, 0, 1, 2, 0, 11511, 1, 1, 1, 0, 0, '', 'DC copy of the condition on menu 2208'),
(15, 3702208, 1, 0, 0, 8, 0, 3781, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 2208'),
(15, 3702562, 1, 0, 0, 7, 0, 356, 1, 0, 1, 0, 0, '', 'DC copy of the condition on menu 2562'),
(15, 3702562, 1, 0, 0, 47, 0, 1141, 8, 0, 0, 0, 0, '', 'DC copy of the condition on menu 2562'),
(15, 3702703, 0, 0, 0, 47, 0, 100969, 8, 0, 0, 0, 0, '', 'DC copy of the condition on menu 2703'),
(15, 3702703, 1, 0, 0, 47, 0, 100969, 8, 0, 0, 0, 0, '', 'DC copy of the condition on menu 2703'),
(15, 3702703, 2, 0, 0, 2, 0, 12384, 1, 1, 1, 0, 0, '', 'DC copy of the condition on menu 2703'),
(15, 3702703, 2, 0, 0, 8, 0, 100975, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 2703'),
(15, 3702984, 0, 0, 0, 8, 0, 105047, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 2984'),
(15, 3703142, 0, 0, 0, 8, 0, 104442, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 3142'),
(15, 3703925, 0, 0, 0, 15, 0, 1024, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 3925'),
(15, 3703925, 1, 0, 0, 15, 0, 1024, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 3925'),
(15, 3703925, 2, 0, 0, 15, 0, 1024, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 3925'),
(15, 3704687, 0, 0, 0, 15, 0, 1024, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 4687'),
(15, 3704687, 1, 0, 0, 15, 0, 1024, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 4687'),
(15, 3704687, 2, 0, 0, 15, 0, 1024, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 4687'),
(15, 3704694, 0, 0, 0, 15, 0, 4, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 4694'),
(15, 3704694, 1, 0, 0, 15, 0, 4, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 4694'),
(15, 3704694, 2, 0, 0, 15, 0, 4, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 4694'),
(15, 3704783, 0, 0, 0, 15, 0, 4, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 4783'),
(15, 3704783, 1, 0, 0, 15, 0, 4, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 4783'),
(15, 3705482, 0, 0, 0, 2, 0, 16309, 1, 0, 1, 0, 0, '', 'DC copy of the condition on menu 5482'),
(15, 3705482, 0, 0, 0, 8, 0, 6602, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 5482'),
(15, 3706092, 0, 0, 0, 7, 0, 202, 260, 0, 0, 0, 0, '', 'DC copy of the condition on menu 6092'),
(15, 3706092, 0, 0, 0, 25, 0, 20222, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 6092'),
(15, 3706092, 0, 0, 0, 25, 0, 23486, 0, 0, 1, 0, 0, '', 'DC copy of the condition on menu 6092'),
(15, 3710215, 0, 0, 0, 9, 0, 113074, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 10215'),
(15, 3710215, 1, 0, 0, 28, 0, 113075, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 10215'),
(15, 3721210, 1, 0, 0, 47, 0, 2118, 8, 0, 0, 0, 0, '', 'DC copy of the condition on menu 21210'),
(15, 3721400, 0, 0, 0, 8, 0, 3781, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 21400'),
(15, 3721400, 0, 0, 1, 2, 0, 11511, 1, 1, 1, 0, 0, '', 'DC copy of the condition on menu 21400'),
(15, 3721400, 1, 0, 0, 8, 0, 3781, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 21400'),
(15, 3730201, 0, 0, 0, 2, 0, 18707, 1, 1, 1, 0, 0, '', 'DC copy of the condition on menu 30201'),
(15, 3730201, 0, 0, 0, 2, 0, 18713, 1, 1, 1, 0, 0, '', 'DC copy of the condition on menu 30201'),
(15, 3730201, 0, 0, 0, 2, 0, 18724, 1, 1, 1, 0, 0, '', 'DC copy of the condition on menu 30201'),
(15, 3730201, 0, 0, 0, 8, 0, 107635, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 30201'),
(15, 3730201, 0, 0, 0, 8, 0, 107636, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 30201'),
(15, 3730201, 1, 0, 0, 2, 0, 18707, 1, 1, 1, 0, 0, '', 'DC copy of the condition on menu 30201'),
(15, 3730201, 1, 0, 0, 2, 0, 18715, 1, 1, 1, 0, 0, '', 'DC copy of the condition on menu 30201'),
(15, 3730201, 1, 0, 0, 2, 0, 18724, 1, 1, 1, 0, 0, '', 'DC copy of the condition on menu 30201'),
(15, 3730201, 1, 0, 0, 8, 0, 107635, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 30201'),
(15, 3730201, 1, 0, 0, 8, 0, 107636, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 30201'),
(15, 3756000, 0, 0, 0, 9, 0, 7624, 0, 0, 0, 0, 0, '', 'DC copy of the condition on menu 56000');
-- the next page of these dialogues was never copied: use the original page
UPDATE `gossip_menu_option` SET `ActionMenuID` = 21320 WHERE `MenuID` = 3702703 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 21321 WHERE `MenuID` = 3702703 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 2991 WHERE `MenuID` = 3702984 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 3621 WHERE `MenuID` = 3703622 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 4461 WHERE `MenuID` = 3703925 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 10371 WHERE `MenuID` = 3703925 AND `OptionID` = 2;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 4225 WHERE `MenuID` = 3704041 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 4226 WHERE `MenuID` = 3704041 AND `OptionID` = 2;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 4223 WHERE `MenuID` = 3704042 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 4224 WHERE `MenuID` = 3704042 AND `OptionID` = 2;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 4461 WHERE `MenuID` = 3704687 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 10371 WHERE `MenuID` = 3704687 AND `OptionID` = 2;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 4461 WHERE `MenuID` = 3704694 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 10371 WHERE `MenuID` = 3704694 AND `OptionID` = 2;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 9789 WHERE `MenuID` = 3704783 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 6520 WHERE `MenuID` = 3704783 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 5764 WHERE `MenuID` = 3705102 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 5844 WHERE `MenuID` = 3705845 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 8309 WHERE `MenuID` = 3706092 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 9820 WHERE `MenuID` = 3709821 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 56001 WHERE `MenuID` = 3756000 AND `OptionID` = 0;
UPDATE `smart_scripts` SET `event_param1` = 3703142 WHERE `entryorguid` = 3709116 AND `source_type` = 0 AND `id` IN (0); -- menu of the copy
UPDATE `smart_scripts` SET `event_param1` = 3702703 WHERE `entryorguid` = 3710307 AND `source_type` = 0 AND `id` IN (1); -- menu of the copy
UPDATE `smart_scripts` SET `event_param1` = 3705482 WHERE `entryorguid` = 3710929 AND `source_type` = 0 AND `id` IN (1); -- menu of the copy
UPDATE `smart_scripts` SET `event_param1` = 3700349 WHERE `entryorguid` = 3711118 AND `source_type` = 0 AND `id` IN (0); -- menu of the copy
UPDATE `smart_scripts` SET `event_param1` = 3710215 WHERE `entryorguid` = 3711832 AND `source_type` = 0 AND `id` IN (0, 1); -- menu of the copy
UPDATE `smart_scripts` SET `event_param1` = 3730201 WHERE `entryorguid` = 3714524 AND `source_type` = 0 AND `id` IN (0, 1); -- menu of the copy
UPDATE `smart_scripts` SET `event_param1` = 3706092 WHERE `entryorguid` = 3714742 AND `source_type` = 0 AND `id` IN (0); -- menu of the copy

-- 5. five quests whose script never started
UPDATE `creature_template` SET `npcflag` = 1 WHERE `entry` IN (43229, 43984); -- Injured Earthen (26591), Deactivated War Construct (26762): click them
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 49345; -- Salhet sends the Ranger Captain out (28486)
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND ((`entryorguid` = 43229 AND `id` = 0) OR (`entryorguid` = 43984 AND `id` = 0) OR (`entryorguid` = 47159 AND `id` = 1) OR (`entryorguid` = 47159 AND `id` = 2) OR (`entryorguid` = 49345 AND `id` = 0) OR (`entryorguid` = 4138937 AND `id` = 2));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `target_type`, `target_param1`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(43229, 0, 0, 0, 64, 0, 100, 1, 0, 0, 0, 0, 0, 80, 4322900, 2, 1, 0, 0, 0, 0, 0, 'DC quest talk: Injured Earthen - patch up (26591)'),
(43984, 0, 0, 0, 64, 0, 100, 1, 0, 0, 0, 0, 0, 80, 4398400, 2, 1, 0, 0, 0, 0, 0, 'DC quest talk: Deactivated War Construct - reactivate (26762)'),
(47159, 0, 1, 0, 62, 0, 100, 0, 12213, 0, 0, 0, 0, 33, 47249, 0, 7, 0, 0, 0, 0, 0, 'DC quest talk: Commander Schnottz - credit for Gobbles! (27950)'),
(47159, 0, 2, 0, 62, 0, 100, 0, 12213, 0, 0, 0, 0, 72, 0, 0, 7, 0, 0, 0, 0, 0, 'DC quest talk: Commander Schnottz - close gossip'),
(49345, 0, 0, 0, 19, 0, 100, 0, 28486, 0, 0, 0, 0, 12, 49253, 3, 8, 0, -10722.5, -838, 91.5, 3.4, 'DC quest talk: Salhet - Salhet''s Gambit accepted - summon the Ranger Captain'),
(4138937, 0, 2, 0, 10, 0, 100, 0, 1, 5, 2000, 2000, 1, 37, 0, 0, 1, 0, 0, 0, 0, 0, 'DC quest talk: Vile Fin Tadpole - player within 5 yd - pass out (24999)');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceId` = 0 AND ((`SourceGroup` = 1 AND `SourceEntry` = 43229) OR (`SourceGroup` = 1 AND `SourceEntry` = 43984) OR (`SourceGroup` = 3 AND `SourceEntry` = 4138937));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 43229, 0, 0, 9, 0, 26591, 0, 0, 0, 0, 0, '', 'DC quest talk: only while Battlefront Triage is taken'),
(22, 1, 43984, 0, 0, 9, 0, 26762, 0, 0, 0, 0, 0, '', 'DC quest talk: only while Reactivate the Constructs is taken'),
(22, 3, 4138937, 0, 0, 9, 0, 24999, 0, 0, 0, 0, 0, '', 'DC quest talk: only while Planting the Seed of Fear is taken');

-- 6. the Amber Parasite that Summon Amberworm calls (124699) had no template: a copy of 63865
DELETE FROM `creature_template` WHERE `entry` = 69627;
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(69627, 0, 0, 0, 0, 0, 'Amber Parasite', NULL, NULL, 0, 222, 224, 2, 16, 0, 1, 1.14286, 1, 1, 20, 0, 0, 0.5595, 2000, 2000, 1, 1, 1, 0, 0, 0, 42, 1, 65537, 63865, 0, 0, 0, 0, 0, 0, '', 1, 1, 0.2199, 1, 1, 1, 0, 0, 1, 0, 0, '', 18414);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 69627;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(69627, 0, 38731, 1, 1, 18414);
