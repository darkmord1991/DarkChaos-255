-- Hour of Twilight (map 940): the quests of the dungeon
--
--   30103 To Wyrmrest!            Thrall gives it at each stage of the way, wants Archbishop Benedictus dead, and takes it on the platform
--   30105 The Twilight Prophet    from a letter (77957) that Arcurion and Asira have; Benedictus again. Cataclysm counts an unseen helper (57854)
--                                 that "unmasks" him, here his death counts
-- As in the other dungeons: level of the player, from level 172 on, no quest before or behind, so nothing can hide them; the quest master of the
-- server (700100) gives 30103 and takes both. Reward: experience, money and one of three pieces of gear of the normal mode.
-- 30102 The Hour of Twilight (Chromie sends people here after End Time) stands in EndTime/08_quests.sql: Thrall takes it.
-- New quest items: 77957 Urgent Twilight Missive.
-- Written by HourOfTwilight/tools/cot_world_make_sql.py hot: change the tools, not this file.

-- Quest items: new rows in Item.dbc too
DELETE FROM `item_template` WHERE `entry` IN (77957);
INSERT INTO `item_template` (`entry`, `class`, `name`, `displayid`, `Quality`, `Flags`, `maxcount`, `bonding`, `description`, `startquest`, `Material`) VALUES
(77957, 12, 'Urgent Twilight Missive', 65914, 1, 2048, 1, 1, 'Sealed with the mark of the Twilight''s Hammer.', 30105, 4);

DELETE FROM `item_dbc` WHERE `ID` IN (77957);
INSERT INTO `item_dbc` (`ID`, `ClassID`, `Sound_Override_Subclassid`, `Material`, `DisplayInfoID`) VALUES
(77957, 12, -1, 4, 65914);

-- RewardChoiceItemID: our copies of 07_loot.sql
DELETE FROM `quest_template` WHERE `ID` IN (30103, 30105);
INSERT INTO `quest_template` (`ID`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `RewardXPDifficulty`, `RewardMoney`, `Flags`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `LogTitle`, `LogDescription`, `QuestDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `ObjectiveText1`, `ObjectiveText2`, `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(30103, -1, 172, 5844, 81, 8, 376000, 8, 940024, 1, 940025, 1, 940026, 1, 'To Wyrmrest!', 'Escort Thrall safely to Wyrmrest Temple.', 'The Dragon Soul... a weapon with enough power to defeat Deathwing. Thanks to you, it is now safely in our hands.$B$BCome! The aspects await us. We must bring the Dragon Soul to Wyrmrest Temple, in the center of Dragonblight.', 'Speak with Thrall at the Hour of Twilight.', 54938, 1, 'Escort Thrall safely to Wyrmrest', '', '', '', 15595),
(30105, -1, 172, 5844, 81, 8, 376000, 8, 940027, 1, 940028, 1, 940029, 1, 'The Twilight Prophet', 'Find and unmask the Twilight Prophet.', 'The missive reads as follows:$B$B"The Hour of Twilight is upon us. The world-shaman Thrall approaches Wyrmrest with the Dragon Soul in hand, feebly whimpering one final threat to destroy our glorious master."$B$B"Stop Thrall, and we win our war. I will be watching you from nearby."$B$B   ~ The Twilight Prophet', 'Speak with Thrall at the Hour of Twilight.', 54938, 1, 'The Twilight Prophet unmasked', '', '', '', 15595);

DELETE FROM `quest_details` WHERE `ID` IN (30103, 30105);
INSERT INTO `quest_details` (`ID`, `Emote1`, `VerifiedBuild`) VALUES
(30103, 1, 0), (30105, 1, 0);

-- Without words the window of an unfinished quest is empty.
DELETE FROM `quest_request_items` WHERE `ID` IN (30103, 30105);
INSERT INTO `quest_request_items` (`ID`, `CompletionText`, `VerifiedBuild`) VALUES
(30103, 'Come, $N. We do not have much further to travel.', 15595),
(30105, 'I have my suspicions about this Twilight Prophet.', 15595);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (30103, 30105);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `RewardText`, `VerifiedBuild`) VALUES
(30103, 1, 'I owe my life to you, heroes.$B$BNow that we hold the Dragon Soul safely within Wyrmrest, it may be that all of Azeroth owes their lives to you.', 15595),
(30105, 1, 'It is truly as we foresaw: Benedictus was the Twilight Prophet. And now he is no more.$B$BWe dealt a mighty blow to the Twilight''s Hammer today. Let us hope that it was a deathblow.', 15595);

DELETE FROM `creature_queststarter` WHERE `quest` IN (30103, 30105);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(54548, 30103), (54634, 30103), (54972, 30103), (55779, 30103), (700100, 30103);

DELETE FROM `creature_questender` WHERE `quest` IN (30103, 30105);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(54548, 30103), (54548, 30105), (54971, 30103), (54971, 30105), (700100, 30103), (700100, 30105);

DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 940;
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`) VALUES
(30103, 940), (30105, 940);

UPDATE `version` SET `cache_id` = `cache_id` + 1;
