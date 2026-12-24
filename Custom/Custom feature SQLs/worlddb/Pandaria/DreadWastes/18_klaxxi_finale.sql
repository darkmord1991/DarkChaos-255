-- Pandaria, Dread Wastes: the finale of the Klaxxi, the story that leads to the raid Heart of Fear
--
-- Five quests that were left out until the raid was there: Once in a Hundred Lifetimes (32030), Overthrone (31782), The
-- Empress' Gambit (31959), The Wrath of Shek'zeer (31609), Shadow of the Empire (31612). Level 230; the last three ask for
-- exalted with the Klaxxi, as in the source. The three scenes run on SmartAI alone:
--   Overthrone: the council's ritual fails before the player's eyes (14 seconds).
--   The Empress' Gambit: Malik's duel of words with Imperial Vizier Zor'lok at the gate (72 seconds, option at Malik).
--   Shadow of the Empire: Kil'ruk walks down into the chamber below Klaxxi'vess and tells of the Old Ones (2.5 minutes).
-- Kills: Akkolon, Shox'tik, the Manifestation of Terror and 25 Sra'thik Subjugates, who were friendly here until now.
-- Rewards: belts (choice of 6), rings (choice of 5). Read at the server start. Can be run twice.
-- Undo: 18_klaxxi_finale_revert.sql. Players delete Cache/WDB to see the new item stats.

-- 1. the five quests
DELETE FROM `quest_template` WHERE `ID` IN (31609, 31612, 31782, 31959, 32030);
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RequiredFactionId1`, `RequiredFactionId2`, `RequiredFactionValue1`, `RequiredFactionValue2`, `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `RewardDisplaySpell`, `RewardSpell`, `RewardHonor`, `RewardKillHonor`, `StartItem`, `Flags`, `RequiredPlayerKills`, `RewardItem1`, `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardItem3`, `RewardAmount3`, `RewardItem4`, `RewardAmount4`, `ItemDrop1`, `ItemDropQuantity1`, `ItemDrop2`, `ItemDropQuantity2`, `ItemDrop3`, `ItemDropQuantity3`, `ItemDrop4`, `ItemDropQuantity4`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `RewardChoiceItemID5`, `RewardChoiceItemQuantity5`, `RewardChoiceItemID6`, `RewardChoiceItemQuantity6`, `POIContinent`, `POIx`, `POIy`, `POIPriority`, `RewardTitle`, `RewardTalents`, `RewardArenaPoints`, `RewardFactionID1`, `RewardFactionValue1`, `RewardFactionOverride1`, `RewardFactionID2`, `RewardFactionValue2`, `RewardFactionOverride2`, `RewardFactionID3`, `RewardFactionValue3`, `RewardFactionOverride3`, `RewardFactionID4`, `RewardFactionValue4`, `RewardFactionOverride4`, `RewardFactionID5`, `RewardFactionValue5`, `RewardFactionOverride5`, `TimeAllowed`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`, `RequiredNpcOrGoCount4`, `RequiredItemId1`, `RequiredItemId2`, `RequiredItemId3`, `RequiredItemId4`, `RequiredItemId5`, `RequiredItemId6`, `RequiredItemCount1`, `RequiredItemCount2`, `RequiredItemCount3`, `RequiredItemCount4`, `RequiredItemCount5`, `RequiredItemCount6`, `Unknown0`, `ObjectiveText1`, `ObjectiveText2`, `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(32030, 2, -1, 230, 6138, 0, 0, 0, 0, 0, 0, 0, 1, 11400, 0, 0, 0, 0, 0, 0, 262144, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1337, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Once in a Hundred Lifetimes', 'Speak to Klaxxi''va Ik in Klaxxi''vess', 'The time has come, wakener.$B$BThe council''s power will combine to bring an end to the corrupted empress.$B$BThis ritual has not been witnessed in one hundred of your kind''s lifetimes - and never by an outsider.$B$BIn exchange for your deeds on our behalf, I invite you to behold this great moment in our history.', '', '', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', '', '', 18414),
(31782, 2, -1, 230, 6138, 0, 0, 0, 0, 0, 0, 0, 5, 114000, 0, 0, 0, 0, 0, 0, 262152, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 84029, 1, 84030, 1, 84032, 1, 84033, 1, 84034, 1, 84036, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Overthrone', 'Speak to Klaxxi''va Vor in Klaxxi''vess.', 'The council is in harmony, wakener.$B$BOur ritual will bring about the demise of the empress and allow us to secure the future of our great empire.$B$BBehold the power of the Klaxxi!', '', '', 65772, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Witnessed Klaxxi Ritual', '', '', '', 18414),
(31959, 2, -1, 230, 6138, 0, 0, 0, 0, 0, 0, 0, 5, 114000, 0, 0, 0, 0, 0, 0, 262144, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1337, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'The Empress'' Gambit', 'Report to Malik the Unscathed outside the Heart of Fear.', 'Grand Empress Shek''zeer has finally lost her patience with us. We have learned of an enormous army, massing in the shadows of the Heart of Fear, with orders to crush Klaxxi''vess.$B$BWe have been fortunate to hold out this long, but we cannot survive a siege of this scale.$B$BWakener, you have been invaluable to our efforts. Come, take your place on the field among we paragons.$B$BI will see you on the battlefield!', '', '', 66776, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Report to Malik the Unscathed', '', '', '', 18414),
(31609, 2, -1, 230, 6138, 0, 0, 0, 0, 0, 0, 0, 6, 228000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1337, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'The Wrath of Shek''zeer', 'Rout the Mantid Swarm by slaying Akkolon, Shox''tik, the Manifestation of Terror, and 25 mantid subjugates.', 'The rest of the freed paragons are scattered around the Heart of Fear, fighting off the mantid swarm. They may need your help!', '', 'Return to Kil''ruk the Wind-Reaver at Klaxxi''vess.', 66783, 66784, 66785, 66788, 1, 1, 1, 25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', '', 'Mantid subjugate slain', 18414),
(31612, 2, -1, 230, 6138, 0, 0, 0, 0, 0, 0, 0, 6, 228000, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 90858, 1, 90859, 1, 90860, 1, 90861, 1, 90862, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1337, 0, 100000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Shadow of the Empire', 'Accompany Kil''ruk the Wind-Reaver into the chamber below Klaxxi''vess.', 'You only understand part of our order. You are an outsider, and have been treated as such.$B$BIt is no longer appropriate that we keep our secrets from you. There is something you should see.', '', 'Speak with Kil''ruk the Wind-Reaver in Klaxxi''vess.', 66800, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Walk with Kil''ruk', '', '', '', 18414);

DELETE FROM `quest_template_addon` WHERE `ID` IN (31609, 31612, 31782, 31959, 32030);
INSERT INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`) VALUES
(32030, 0, 0, 0, 0, 0, 0, 31782, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(31782, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(31959, 0, 0, 0, 31782, 0, 0, 0, 0, 0, 0, 0, 1337, 0, 42000, 0, 0, 0),
(31609, 0, 0, 0, 31959, 0, 0, 0, 0, 0, 0, 0, 1337, 0, 42000, 0, 0, 0),
(31612, 0, 0, 0, 31609, 0, 0, 0, 0, 0, 0, 0, 1337, 0, 42000, 0, 0, 0);

DELETE FROM `quest_details` WHERE `ID` IN (31609, 31612, 31782, 31959, 32030);
INSERT INTO `quest_details` (`ID`, `Emote1`, `VerifiedBuild`) VALUES
(32030, 1, 18414),
(31782, 1, 18414),
(31959, 1, 18414),
(31609, 1, 18414),
(31612, 1, 18414);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (31609, 31612, 31782, 32030);
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`, `VerifiedBuild`) VALUES
(32030, 'Your arrival is timely, wakener.$B$BOur ritual is underway.', 18414),
(31782, 'We are... undone, wakener.$B$BYour efforts appear to have become imperative to our cause.$B$BOn behalf of the remaining council, I implore you to continue in your assistance.', 18414),
(31609, 'The siege is broken, for now.', 18414),
(31612, '<Kil''ruk gives you a strange glance.>$B$BThe Klaxxi''va may never accept you fully. Their xenophobic minds are closed to the possibility of a useful $R.$B$BI, for one, have been proud to fight by your side, $C. Your presence, and your assistance, do us great honor.', 18414);

DELETE FROM `creature_queststarter` WHERE `quest` IN (31609, 31612, 31782, 31959, 32030);
INSERT INTO `creature_queststarter` (`quest`, `id`) VALUES
(32030, 62667),
(32030, 64259),
(31782, 65767),
(31959, 62774),
(31609, 64599),
(31612, 62538);

DELETE FROM `creature_questender` WHERE `quest` IN (31609, 31612, 31782, 31959, 32030);
INSERT INTO `creature_questender` (`quest`, `id`) VALUES
(32030, 65767),
(31782, 62519),
(31959, 66776),
(31609, 62538),
(31612, 62538);

DELETE FROM `quest_poi` WHERE `QuestID` IN (31609, 31612, 31782, 31959, 32030);
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `VerifiedBuild`) VALUES
(32030, 0, -1, 870, 1211, 0, 0, 1, 18414),
(31782, 0, -1, 870, 1211, 0, 0, 1, 18414),
(31782, 1, 0, 870, 1211, 0, 0, 0, 18414),
(31959, 0, -1, 870, 1211, 0, 0, 1, 18414),
(31959, 1, 0, 870, 1211, 0, 0, 0, 18414),
(31609, 0, -1, 870, 1211, 0, 0, 1, 18414),
(31609, 1, 0, 870, 1211, 0, 0, 0, 18414),
(31609, 2, 1, 870, 1211, 0, 0, 0, 18414),
(31609, 3, 2, 870, 1211, 0, 0, 0, 18414),
(31609, 4, 3, 870, 1211, 0, 0, 0, 18414),
(31612, 0, -1, 870, 1211, 0, 0, 1, 18414),
(31612, 1, 0, 870, 1211, 0, 0, 0, 18414);

DELETE FROM `quest_poi_points` WHERE `QuestID` IN (31609, 31612, 31782, 31959, 32030);
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(32030, 0, 0, 177, 3211, 18414),
(31782, 0, 0, 194, 3190, 18414),
(31782, 1, 0, 182, 3211, 18414),
(31959, 0, 0, 183, 3977, 18414),
(31959, 1, 0, 183, 3977, 18414),
(31609, 0, 0, 137, 3193, 18414),
(31609, 1, 0, 148, 3731, 18414),
(31609, 2, 0, 7, 3882, 18414),
(31609, 3, 0, 435, 3803, 18414),
(31609, 4, 0, 350, 3735, 18414),
(31609, 4, 1, 376, 3739, 18414),
(31609, 4, 2, 480, 3777, 18414),
(31609, 4, 3, 450, 3839, 18414),
(31609, 4, 4, 416, 3875, 18414),
(31609, 4, 5, 370, 3899, 18414),
(31609, 4, 6, 201, 3944, 18414),
(31609, 4, 7, -48, 3916, 18414),
(31609, 4, 8, -54, 3884, 18414),
(31609, 4, 9, -49, 3845, 18414),
(31609, 4, 10, -24, 3805, 18414),
(31609, 4, 11, 144, 3741, 18414),
(31612, 0, 0, 137, 3193, 18414),
(31612, 1, 0, 137, 3193, 18414);

-- the first two open once one of four stories of the zone is told: 31026, 31085, 31354 or 31398, as in the source's chain
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 19 AND `SourceEntry` IN (32030, 31782);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(19, 0, 32030, 0, 0, 8, 0, 31026, 0, 0, 0, 0, 0, '', 'Klaxxi finale - quest 32030 after The Root of the Problem'),
(19, 0, 32030, 0, 1, 8, 0, 31085, 0, 0, 0, 0, 0, '', 'Klaxxi finale - quest 32030 after Fires and Fears of Old'),
(19, 0, 32030, 0, 2, 8, 0, 31354, 0, 0, 0, 0, 0, '', 'Klaxxi finale - quest 32030 after Mazu''s Bounty'),
(19, 0, 32030, 0, 3, 8, 0, 31398, 0, 0, 0, 0, 0, '', 'Klaxxi finale - quest 32030 after Falling to Pieces'),
(19, 0, 31782, 0, 0, 8, 0, 31026, 0, 0, 0, 0, 0, '', 'Klaxxi finale - quest 31782 after The Root of the Problem'),
(19, 0, 31782, 0, 1, 8, 0, 31085, 0, 0, 0, 0, 0, '', 'Klaxxi finale - quest 31782 after Fires and Fears of Old'),
(19, 0, 31782, 0, 2, 8, 0, 31354, 0, 0, 0, 0, 0, '', 'Klaxxi finale - quest 31782 after Mazu''s Bounty'),
(19, 0, 31782, 0, 3, 8, 0, 31398, 0, 0, 0, 0, 0, '', 'Klaxxi finale - quest 31782 after Falling to Pieces');

UPDATE `quest_template` SET `RewardNextQuest` = 32030 WHERE `ID` IN (31026, 31085, 31354, 31398);

-- 2. rewards: three belts and five rings that had no stats yet (belts blue 738 like their sisters, rings epic 742)
-- 84030 Withered Wood Waistguard
UPDATE `item_template` SET `Quality` = 3, `ItemLevel` = 738, `RequiredLevel` = 230, `bonding` = 1, `BuyPrice` = 589046, `SellPrice` = 117809, `DisenchantID` = 3624, `RequiredDisenchantSkill` = 825, `stat_type1` = 7, `stat_value1` = 789, `stat_type2` = 5, `stat_value2` = 526, `stat_type3` = 36, `stat_value3` = 381, `stat_type4` = 6, `stat_value4` = 299, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0, `armor` = 5009, `delay` = 0 WHERE `entry` = 84030;
-- 84032 Dreadspinner Cord
UPDATE `item_template` SET `Quality` = 3, `ItemLevel` = 738, `RequiredLevel` = 230, `bonding` = 1, `BuyPrice` = 589046, `SellPrice` = 117809, `DisenchantID` = 3624, `RequiredDisenchantSkill` = 825, `stat_type1` = 7, `stat_value1` = 792, `stat_type2` = 5, `stat_value2` = 528, `stat_type3` = 31, `stat_value3` = 283, `stat_type4` = 36, `stat_value4` = 392, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0, `armor` = 2939, `delay` = 0 WHERE `entry` = 84032;
-- 84036 Coldbite Girdle
UPDATE `item_template` SET `Quality` = 3, `ItemLevel` = 738, `RequiredLevel` = 230, `bonding` = 1, `BuyPrice` = 589046, `SellPrice` = 117809, `DisenchantID` = 3624, `RequiredDisenchantSkill` = 825, `stat_type1` = 7, `stat_value1` = 789, `stat_type2` = 4, `stat_value2` = 526, `stat_type3` = 36, `stat_value3` = 680, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0, `armor` = 6748, `delay` = 0 WHERE `entry` = 84036;
-- 90858 Seal of the Prime
UPDATE `item_template` SET `Quality` = 4, `ItemLevel` = 742, `RequiredLevel` = 230, `bonding` = 1, `BuyPrice` = 656780, `SellPrice` = 164195, `DisenchantID` = 3625, `RequiredDisenchantSkill` = 825, `stat_type1` = 5, `stat_value1` = 616, `stat_type2` = 7, `stat_value2` = 925, `stat_type3` = 6, `stat_value3` = 312, `stat_type4` = 36, `stat_value4` = 468, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0, `armor` = 0, `delay` = 0 WHERE `entry` = 90858;
-- 90859 Seal of the Lucid
UPDATE `item_template` SET `Quality` = 4, `ItemLevel` = 742, `RequiredLevel` = 230, `bonding` = 1, `BuyPrice` = 656780, `SellPrice` = 164195, `DisenchantID` = 3625, `RequiredDisenchantSkill` = 825, `stat_type1` = 5, `stat_value1` = 616, `stat_type2` = 7, `stat_value2` = 925, `stat_type3` = 31, `stat_value3` = 468, `stat_type4` = 36, `stat_value4` = 312, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0, `armor` = 0, `delay` = 0 WHERE `entry` = 90859;
-- 90860 Seal of the Unscathed
UPDATE `item_template` SET `Quality` = 4, `ItemLevel` = 742, `RequiredLevel` = 230, `bonding` = 1, `BuyPrice` = 656780, `SellPrice` = 164195, `DisenchantID` = 3625, `RequiredDisenchantSkill` = 825, `stat_type1` = 4, `stat_value1` = 606, `stat_type2` = 7, `stat_value2` = 910, `stat_type3` = 13, `stat_value3` = 410, `stat_type4` = 36, `stat_value4` = 394, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0, `armor` = 0, `delay` = 0 WHERE `entry` = 90860;
-- 90861 Seal of the Windreaver
UPDATE `item_template` SET `Quality` = 4, `ItemLevel` = 742, `RequiredLevel` = 230, `bonding` = 1, `BuyPrice` = 656780, `SellPrice` = 164195, `DisenchantID` = 3625, `RequiredDisenchantSkill` = 825, `stat_type1` = 3, `stat_value1` = 616, `stat_type2` = 7, `stat_value2` = 925, `stat_type3` = 32, `stat_value3` = 312, `stat_type4` = 31, `stat_value4` = 468, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0, `armor` = 0, `delay` = 0 WHERE `entry` = 90861;
-- 90862 Seal of the Bloodseeker
UPDATE `item_template` SET `Quality` = 4, `ItemLevel` = 742, `RequiredLevel` = 230, `bonding` = 1, `BuyPrice` = 656780, `SellPrice` = 164195, `DisenchantID` = 3625, `RequiredDisenchantSkill` = 825, `stat_type1` = 4, `stat_value1` = 616, `stat_type2` = 7, `stat_value2` = 925, `stat_type3` = 37, `stat_value3` = 468, `stat_type4` = 36, `stat_value4` = 312, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0, `armor` = 0, `delay` = 0 WHERE `entry` = 90862;

-- 3. the creatures of the scenes
DELETE FROM `creature_template` WHERE `entry` IN (65772, 66791, 66797, 66800);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(65772, 0, 0, 0, 0, 0, 'Klaxxi''va Ik Finale Bunny', NULL, NULL, 0, 228, 228, 2, 35, 0, 1, 1.14286, 1, 1, 20, 0, 0, 0.8417, 2000, 2000, 1, 1, 1, 33587970, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1, 0.9167, 1, 1, 1, 0, 0, 1, 0, 128, '', 18414),
(66791, 0, 0, 0, 0, 0, 'Imperial Vizier Zor''lok', 'Voice of the Empress', NULL, 0, 228, 228, 2, 35, 0, 1, 1.14286, 1, 1, 20, 0, 0, 0.8417, 2000, 2000, 1, 1, 1, 33538, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1, 0.9167, 1, 1, 1, 0, 0, 1, 0, 0, '', 18414),
(66797, 0, 0, 0, 0, 0, 'Malik the Unscathed', NULL, NULL, 0, 228, 228, 2, 35, 0, 1, 1.14286, 1, 1, 20, 0, 0, 0.8417, 2000, 2000, 1, 1, 1, 33538, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1, 0.9167, 1, 1, 1, 0, 0, 1, 0, 0, '', 18414),
(66800, 0, 0, 0, 0, 0, 'Kil''ruk the Wind-Reaver', NULL, NULL, 0, 228, 228, 2, 35, 0, 1.15, 1.14286, 1, 1, 20, 0, 0, 0.8417, 2000, 2000, 1, 1, 1, 33538, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1, 0.9167, 1, 1, 1, 0, 0, 1, 0, 0, '', 18414);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (65772, 66791, 66797, 66800);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(65772, 0, 11686, 1, 1, 18414),
(66791, 0, 42807, 1, 1, 18414),
(66797, 0, 43976, 1, 1, 18414),
(66800, 0, 42539, 1, 1, 18414);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (66776, 66791, 66797, 66800);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(66776, 1, 85576, 0, 0, 18414),
(66791, 1, 85947, 0, 0, 18414),
(66797, 1, 85576, 0, 0, 18414),
(66800, 1, 85399, 85399, 0, 18414);

DELETE FROM `creature_template_addon` WHERE `entry` IN (66791, 66797, 66800);
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(66791, 0, 0, 50331648, 1, 0, 0, '126316 132441'),
(66797, 0, 0, 0, 1, 0, 0, NULL),
(66800, 0, 0, 0, 1, 0, 0, NULL);

DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (66791);
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`) VALUES
(66791, 1, 0, 1, 0);

UPDATE `creature_template` SET `npcflag` = 3, `gossip_menu_id` = 66776, `AIName` = 'SmartAI' WHERE `entry` = 66776;
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 65767;
UPDATE `creature` SET `equipment_id` = 1 WHERE `guid` = 4430189 AND `id` = 66776;

DELETE FROM `gossip_menu` WHERE `MenuID` IN (66776);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(66776, 60006);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 66776 AND `OptionID` = 0;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(66776, 0, 0, 'Let''s get started.', 0, 1, 1, 0, 0, 0, 0, '', 0, 18414);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 13847 AND `OptionID` = 1;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(13847, 1, 0, 'I am ready, Kil''ruk. Walk with me.', 0, 1, 1, 0, 0, 0, 0, '', 0, 18414);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 66776 AND `SourceEntry` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 66776, 0, 0, 0, 9, 0, 31959, 0, 0, 0, 0, 0, '', 'Malik the Unscathed - option only while quest 31959 is open'),
(15, 66776, 0, 0, 0, 31, 1, 3, 66776, 0, 0, 0, 0, '', 'Malik the Unscathed - option only at creature 66776');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 13847 AND `SourceEntry` = 1;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 13847, 1, 0, 0, 9, 0, 31612, 0, 0, 0, 0, 0, '', 'Kil''ruk the Wind-Reaver - option only while quest 31612 is open'),
(15, 13847, 1, 0, 0, 31, 1, 3, 62538, 0, 0, 0, 0, '', 'Kil''ruk the Wind-Reaver - option only at creature 62538');

-- 4. their lines
DELETE FROM `creature_text` WHERE `CreatureID` IN (62519, 65767, 66791, 66797, 66800);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(62519, 0, 0, 'We are... undone, wakener.', 12, 0, 100, 1, 0, 0, 0, 0, 'Klaxxi''va Vor'),
(65767, 0, 0, 'Behold the power of the Klaxxi!', 14, 0, 100, 5, 0, 0, 0, 0, 'Klaxxi''va Ik'),
(66791, 0, 0, 'Treasonous Klaxxi... her magnificence was right about you.', 14, 0, 100, 1, 0, 0, 0, 0, 'Zor''lok'),
(66791, 1, 0, 'Grand Vizier Zor''lok, voice of the Empress.', 14, 0, 100, 6, 0, 0, 0, 0, 'Zor''lok'),
(66791, 2, 0, 'The Klaxxi are to be disbanded, by the will of the Empress.', 14, 0, 100, 0, 0, 0, 0, 0, 'Zor''lok'),
(66791, 3, 0, 'The desperate Klaxxi have resorted to digging up fossils. Very well: let us finish this.', 14, 0, 100, 1, 0, 0, 0, 0, 'Zor''lok'),
(66791, 4, 0, '"Unscathed," indeed.', 14, 0, 100, 1, 0, 0, 0, 0, 'Zor''lok'),
(66791, 5, 0, 'Forward! The Klaxxi reveal themselves as traitors. Decimate them, and leave nothing behind.', 14, 0, 100, 1, 0, 0, 0, 0, 'Zor''lok'),
(66797, 0, 0, 'Who holds this swarm? Show yourself! Answer to the Klaxxi.', 14, 0, 100, 6, 0, 0, 0, 0, 'Malik'),
(66797, 1, 0, 'Speak your name puppet, that our annals will be complete.', 14, 0, 100, 396, 0, 0, 0, 0, 'Malik'),
(66797, 2, 0, 'Your "Empress" has fallen. The Klaxxi have pronounced judgment. Stand aside or be brushed away.', 14, 0, 100, 0, 0, 0, 0, 0, 'Malik'),
(66797, 3, 0, 'Blaspheme!', 14, 0, 100, 0, 0, 0, 0, 0, 'Malik'),
(66800, 0, 0, 'Wakener, your deeds have earned you the trust of the Klaxxi.', 12, 0, 100, 0, 0, 0, 0, 0, 'Kil''ruk'),
(66800, 1, 0, 'You are to be rewarded. Walk with me.', 12, 0, 100, 0, 0, 0, 0, 0, 'Kil''ruk'),
(66800, 2, 0, 'We mantid are an elder race. The pandaren you associate with - they are but children. They have their role to play.', 12, 0, 100, 0, 0, 0, 0, 0, 'Kil''ruk'),
(66800, 3, 0, 'Each cycle, our young swarm their walls. The pandaren slay the weak. The strong return.', 12, 0, 100, 0, 0, 0, 0, 0, 'Kil''ruk'),
(66800, 4, 0, 'With each generation, we grow ever stronger.', 12, 0, 100, 0, 0, 0, 0, 0, 'Kil''ruk'),
(66800, 5, 0, 'Before your history began, our empire was vast. We shared this world with our sister kingdoms, Ahn''Qiraj and Azjol-Nerub.', 12, 0, 100, 0, 0, 0, 0, 0, 'Kil''ruk'),
(66800, 6, 0, 'Our Gods were many, and powerful. We mantid worshipped the seven heads of Y''shaarj.', 12, 0, 100, 0, 0, 0, 0, 0, 'Kil''ruk'),
(66800, 7, 0, 'Great was the Old One, and terrible was His wrath. He consumed hope and begat despair; He inhaled courage and breathed fear.', 12, 0, 100, 0, 0, 0, 0, 0, 'Kil''ruk'),
(66800, 8, 0, 'When the usurpers came - the ones you call "Titans" - Y''shaarj was destroyed.', 12, 0, 100, 0, 0, 0, 0, 0, 'Kil''ruk'),
(66800, 9, 0, 'His last terrible breath has haunted this land ever since, but the shadows he left behind are mere whispers of his former glory.', 12, 0, 100, 0, 0, 0, 0, 0, 'Kil''ruk'),
(66800, 10, 0, 'I tell you now, because you have earned this warning.', 12, 0, 100, 0, 0, 0, 0, 0, 'Kil''ruk'),
(66800, 11, 0, 'Your gods are not our gods, outsider.', 12, 0, 100, 0, 0, 0, 0, 0, 'Kil''ruk'),
(66800, 12, 0, 'If the Old Ones ever return, we mantid will once again stand by their side.', 12, 0, 100, 0, 0, 0, 0, 0, 'Kil''ruk'),
(66800, 13, 0, 'The wisest among you will do the same.', 12, 0, 100, 0, 0, 0, 0, 0, 'Kil''ruk');

-- 5. the ways: Kil'ruk down into the chamber, Malik up the stairs
DELETE FROM `waypoints` WHERE `entry` IN (66797, 66800);
INSERT INTO `waypoints` (`entry`, `pointid`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `point_comment`) VALUES
(66797, 1, 181.65, 3981, 233, 0, 0, 'Malik the Unscathed'),
(66797, 2, 181.43, 3984.66, 233.2, 0, 0, 'Malik the Unscathed'),
(66797, 3, 181.2, 3988.32, 233.4, 0, 0, 'Malik the Unscathed'),
(66797, 4, 180.7, 3991.3, 234.3, 0, 0, 'Malik the Unscathed'),
(66797, 5, 180.21, 3994.28, 235.6, 0, 0, 'Malik the Unscathed'),
(66797, 6, 179.72, 3997.27, 236.9, 0, 0, 'Malik the Unscathed'),
(66797, 7, 179.22, 4000.25, 238.1, 0, 0, 'Malik the Unscathed'),
(66797, 8, 178.23, 4005.13, 240.4, 0, 0, 'Malik the Unscathed'),
(66800, 1, 152.94, 3194.28, 214.9, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 2, 160.03, 3190.08, 215.1, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 3, 167.11, 3185.89, 215.3, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 4, 174.2, 3181.7, 215.4, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 5, 181.28, 3177.51, 215.3, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 6, 188.36, 3173.31, 215.2, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 7, 195.45, 3169.12, 215.1, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 8, 202.53, 3164.93, 215.2, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 9, 209.62, 3160.73, 215.4, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 10, 216.7, 3156.54, 215.5, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 11, 216.65, 3148.5, 214.8, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 12, 216.6, 3140.45, 214.1, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 13, 216.55, 3132.41, 213.8, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 14, 216.5, 3124.37, 213.4, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 15, 216.45, 3116.32, 212.8, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 16, 216.4, 3108.28, 210.6, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 17, 215.52, 3101.48, 206.9, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 18, 214.65, 3094.68, 203.3, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 19, 213.77, 3087.88, 198.9, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 20, 212.89, 3081.08, 194.8, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 21, 212.01, 3074.28, 191, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 22, 211.14, 3067.48, 188.1, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 23, 210.26, 3060.68, 186.5, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 24, 202.3, 3057.71, 183.8, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 25, 194.33, 3054.74, 180.9, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 26, 186.37, 3051.77, 179.8, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 27, 182.28, 3057.53, 181.4, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 28, 178.19, 3063.3, 180.9, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 29, 174.11, 3069.06, 178.4, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 30, 170.02, 3074.82, 176, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 31, 171.45, 3081.82, 173.8, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 32, 172.88, 3088.82, 172.1, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 33, 174.32, 3095.81, 169.5, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 34, 175.75, 3102.81, 167.5, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 35, 177.18, 3109.81, 165.4, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 36, 178.61, 3116.81, 162.9, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 37, 180.05, 3123.8, 160.2, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 38, 181.48, 3130.8, 157.4, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 39, 182.91, 3137.8, 154.7, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 40, 183.13, 3146.13, 153, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 41, 183.35, 3154.45, 153.1, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 42, 183.57, 3162.78, 153.2, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 43, 183.78, 3171.11, 152.3, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 44, 184, 3179.43, 151.6, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 45, 184.22, 3187.76, 151.6, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 46, 184.44, 3196.08, 151.6, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 47, 184.66, 3204.41, 151.6, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 48, 193.52, 3210.55, 151.6, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 49, 191.86, 3219, 151.6, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 50, 190.19, 3227.44, 151.6, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 51, 188.53, 3235.89, 151.6, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 52, 186.86, 3244.33, 151.7, 0, 0, 'Kil''ruk the Wind-Reaver'),
(66800, 53, 185.2, 3252.78, 151.8, 0, 0, 'Kil''ruk the Wind-Reaver');

-- 6. the scenes
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 62538 AND `id` IN (1, 2, 3);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (65767, 65772, 66776, 66791, 66797, 66800);
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` IN (6576700, 6577200, 6677600, 6679100, 6679700, 6680000);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(62538, 0, 1, 0, 19, 0, 100, 0, 31612, 0, 0, 0, 0, 0, 12, 66800, 3, 220000, 0, 0, 2, 8, 0, 0, 0, 0, 145.86, 3198.47, 214.76, 6.07, 'Kil''ruk the Wind-Reaver - On quest ''Shadow of the Empire'' taken - Summon the walking Kil''ruk for the player (DC)'),
(62538, 0, 2, 3, 62, 0, 100, 0, 13847, 1, 0, 0, 0, 0, 12, 66800, 3, 220000, 0, 0, 2, 8, 0, 0, 0, 0, 145.86, 3198.47, 214.76, 6.07, 'Kil''ruk the Wind-Reaver - On gossip option 1 selected - Summon the walking Kil''ruk for the player (DC)'),
(62538, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Kil''ruk the Wind-Reaver - On gossip option 1 selected - Close gossip (DC)'),
(66800, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 6680000, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kil''ruk the Wind-Reaver - On summoned - Start the walk (DC)'),
(66800, 0, 1, 2, 58, 0, 100, 0, 0, 66800, 0, 0, 0, 0, 33, 66800, 0, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 0, 'Kil''ruk the Wind-Reaver - On way ended - Quest credit ''Shadow of the Empire'' to the player (DC)'),
(66800, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 6000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kil''ruk the Wind-Reaver - On way ended - Despawn in 6 seconds (DC)'),
(6680000, 9, 0, 0, 0, 0, 100, 0, 1500, 1500, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kil''ruk the Wind-Reaver - Say line 0 (DC)'),
(6680000, 9, 1, 0, 0, 0, 100, 0, 7200, 7200, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kil''ruk the Wind-Reaver - Say line 1 (DC)'),
(6680000, 9, 2, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 0, 0, 53, 1, 66800, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kil''ruk the Wind-Reaver - Walk down into the chamber (DC)'),
(6680000, 9, 3, 0, 0, 0, 100, 0, 10200, 10200, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kil''ruk the Wind-Reaver - Say line 2 (DC)'),
(6680000, 9, 4, 0, 0, 0, 100, 0, 10000, 10000, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kil''ruk the Wind-Reaver - Say line 3 (DC)'),
(6680000, 9, 5, 0, 0, 0, 100, 0, 9000, 9000, 0, 0, 0, 0, 1, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kil''ruk the Wind-Reaver - Say line 4 (DC)'),
(6680000, 9, 6, 0, 0, 0, 100, 0, 11100, 11100, 0, 0, 0, 0, 1, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kil''ruk the Wind-Reaver - Say line 5 (DC)'),
(6680000, 9, 7, 0, 0, 0, 100, 0, 12000, 12000, 0, 0, 0, 0, 1, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kil''ruk the Wind-Reaver - Say line 6 (DC)'),
(6680000, 9, 8, 0, 0, 0, 100, 0, 8000, 8000, 0, 0, 0, 0, 1, 7, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kil''ruk the Wind-Reaver - Say line 7 (DC)'),
(6680000, 9, 9, 0, 0, 0, 100, 0, 13000, 13000, 0, 0, 0, 0, 1, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kil''ruk the Wind-Reaver - Say line 8 (DC)'),
(6680000, 9, 10, 0, 0, 0, 100, 0, 8000, 8000, 0, 0, 0, 0, 1, 9, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kil''ruk the Wind-Reaver - Say line 9 (DC)'),
(6680000, 9, 11, 0, 0, 0, 100, 0, 13400, 13400, 0, 0, 0, 0, 1, 10, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kil''ruk the Wind-Reaver - Say line 10 (DC)'),
(6680000, 9, 12, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 0, 0, 1, 11, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kil''ruk the Wind-Reaver - Say line 11 (DC)'),
(6680000, 9, 13, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 0, 0, 1, 12, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kil''ruk the Wind-Reaver - Say line 12 (DC)'),
(6680000, 9, 14, 0, 0, 0, 100, 0, 8000, 8000, 0, 0, 0, 0, 1, 13, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kil''ruk the Wind-Reaver - Say line 13 (DC)'),
(66776, 0, 0, 1, 62, 0, 100, 0, 66776, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Malik the Unscathed - On gossip option 0 selected - Close gossip (DC)'),
(66776, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 6677600, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Malik the Unscathed - On gossip option 0 selected - Start the scene at the gate (DC)'),
(66776, 0, 2, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 0, 47, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Malik the Unscathed - On respawn - Be visible (DC)'),
(6677600, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 66797, 3, 72000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Malik the Unscathed - Summon his double of the scene (DC)'),
(6677600, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 66791, 3, 95000, 0, 0, 0, 8, 0, 0, 0, 0, 164.97, 4069.48, 255.87, 5.09, 'Malik the Unscathed - Summon Zor''lok at the gate (DC)'),
(6677600, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 47, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Malik the Unscathed - Hide while his double acts (DC)'),
(6677600, 9, 3, 0, 0, 0, 100, 0, 71500, 71500, 0, 0, 0, 0, 33, 66776, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Malik the Unscathed - Quest credit ''The Empress'' Gambit'' to the player (DC)'),
(6677600, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 66776, 0, 0, 0, 0, 0, 17, 0, 60, 0, 0, 0, 0, 0, 0, 'Malik the Unscathed - Quest credit ''The Empress'' Gambit'' to the players within 60 yd (DC)'),
(6677600, 9, 5, 0, 0, 0, 100, 0, 1500, 1500, 0, 0, 0, 0, 47, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Malik the Unscathed - Be visible again (DC)'),
(66797, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 6679700, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Malik the Unscathed - On summoned - Start the scene (DC)'),
(6679700, 9, 0, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Malik the Unscathed - Say line 0 (DC)'),
(6679700, 9, 1, 0, 0, 0, 100, 0, 14000, 14000, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Malik the Unscathed - Say line 1 (DC)'),
(6679700, 9, 2, 0, 0, 0, 100, 0, 12000, 12000, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Malik the Unscathed - Say line 2 (DC)'),
(6679700, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 53, 1, 66797, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Malik the Unscathed - Walk up the stairs (DC)'),
(6679700, 9, 4, 0, 0, 0, 100, 0, 17000, 17000, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Malik the Unscathed - Say line 3 (DC)'),
(6679700, 9, 5, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 60, 1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Malik the Unscathed - Is lifted off the ground (DC)'),
(6679700, 9, 6, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 178.23, 4005.13, 254, 1.71, 'Malik the Unscathed - Rise into the air (DC)'),
(6679700, 9, 7, 0, 0, 0, 100, 0, 14500, 14500, 0, 0, 0, 0, 11, 36599, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Malik the Unscathed - Cast ''Bloody Explosion'' (DC)'),
(6679700, 9, 8, 0, 0, 0, 100, 0, 300, 300, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Malik the Unscathed - Die (DC)'),
(66791, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 6679100, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Imperial Vizier Zor''lok - On summoned - Start the scene (DC)'),
(6679100, 9, 0, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 176.1, 4041.6, 255.87, 5.09, 'Imperial Vizier Zor''lok - Come forward (DC)'),
(6679100, 9, 1, 0, 0, 0, 100, 0, 6500, 6500, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Imperial Vizier Zor''lok - Say line 0 (DC)'),
(6679100, 9, 2, 0, 0, 0, 100, 0, 15000, 15000, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Imperial Vizier Zor''lok - Say line 1 (DC)'),
(6679100, 9, 3, 0, 0, 0, 100, 0, 16000, 16000, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Imperial Vizier Zor''lok - Say line 2 (DC)'),
(6679100, 9, 4, 0, 0, 0, 100, 0, 9800, 9800, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Imperial Vizier Zor''lok - Say line 3 (DC)'),
(6679100, 9, 5, 0, 0, 0, 100, 0, 17000, 17000, 0, 0, 0, 0, 1, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Imperial Vizier Zor''lok - Say line 4 (DC)'),
(6679100, 9, 6, 0, 0, 0, 100, 0, 6200, 6200, 0, 0, 0, 0, 1, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Imperial Vizier Zor''lok - Say line 5 (DC)'),
(6679100, 9, 7, 0, 0, 0, 100, 0, 8400, 8400, 0, 0, 0, 0, 69, 2, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 164.97, 4069.48, 255.87, 5.09, 'Imperial Vizier Zor''lok - Go back through the gate (DC)'),
(6679100, 9, 8, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Imperial Vizier Zor''lok - Despawn (DC)'),
(65767, 0, 0, 1, 19, 0, 100, 0, 31782, 0, 0, 0, 0, 0, 12, 65772, 3, 30000, 0, 0, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Klaxxi''va Ik - On quest ''Overthrone'' taken - Summon the credit bunny for the player (DC)'),
(65767, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 6576700, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Klaxxi''va Ik - On quest ''Overthrone'' taken - Start the ritual (DC)'),
(65772, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 6577200, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Klaxxi''va Ik Finale Bunny - On summoned - Start its timer (DC)'),
(6577200, 9, 0, 0, 0, 0, 100, 0, 14000, 14000, 0, 0, 0, 0, 33, 65772, 0, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 0, 'Klaxxi''va Ik Finale Bunny - Quest credit ''Overthrone'' to the player (DC)'),
(6576700, 9, 0, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Klaxxi''va Ik - Say line 0 (DC)'),
(6576700, 9, 1, 0, 0, 0, 100, 0, 11000, 11000, 0, 0, 0, 0, 11, 36599, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Klaxxi''va Ik - Cast ''Bloody Explosion'' (DC)'),
(6576700, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 90, 7, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Klaxxi''va Ik - Fall dead (DC)'),
(6576700, 9, 3, 0, 0, 0, 100, 0, 400, 400, 0, 0, 0, 0, 86, 36599, 2, 19, 62518, 70, 0, 19, 62518, 70, 0, 0, 0, 0, 0, 0, 'Klaxxi''va Ik - Klaxxi''va Set casts ''Bloody Explosion'' (DC)'),
(6576700, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 90, 7, 0, 0, 0, 0, 0, 19, 62518, 70, 0, 0, 0, 0, 0, 0, 'Klaxxi''va Ik - Klaxxi''va Set falls dead (DC)'),
(6576700, 9, 5, 0, 0, 0, 100, 0, 400, 400, 0, 0, 0, 0, 86, 36599, 2, 19, 62521, 70, 0, 19, 62521, 70, 0, 0, 0, 0, 0, 0, 'Klaxxi''va Ik - Klaxxi''va Zan casts ''Bloody Explosion'' (DC)'),
(6576700, 9, 6, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 90, 7, 0, 0, 0, 0, 0, 19, 62521, 70, 0, 0, 0, 0, 0, 0, 'Klaxxi''va Ik - Klaxxi''va Zan falls dead (DC)'),
(6576700, 9, 7, 0, 0, 0, 100, 0, 400, 400, 0, 0, 0, 0, 86, 36599, 2, 19, 65396, 70, 0, 19, 65396, 70, 0, 0, 0, 0, 0, 0, 'Klaxxi''va Ik - Klaxxi''va Kor casts ''Bloody Explosion'' (DC)'),
(6576700, 9, 8, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 90, 7, 0, 0, 0, 0, 0, 19, 65396, 70, 0, 0, 0, 0, 0, 0, 'Klaxxi''va Ik - Klaxxi''va Kor falls dead (DC)'),
(6576700, 9, 9, 0, 0, 0, 100, 0, 2500, 2500, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 19, 62519, 70, 0, 0, 0, 0, 0, 0, 'Klaxxi''va Ik - Klaxxi''va Vor says line 0 (DC)'),
(6576700, 9, 10, 0, 0, 0, 100, 0, 9000, 9000, 0, 0, 0, 0, 91, 7, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Klaxxi''va Ik - Rise for the next visitor (DC)'),
(6576700, 9, 11, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 91, 7, 0, 0, 0, 0, 0, 19, 62518, 70, 0, 0, 0, 0, 0, 0, 'Klaxxi''va Ik - Klaxxi''va Set rises (DC)'),
(6576700, 9, 12, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 91, 7, 0, 0, 0, 0, 0, 19, 62521, 70, 0, 0, 0, 0, 0, 0, 'Klaxxi''va Ik - Klaxxi''va Zan rises (DC)'),
(6576700, 9, 13, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 91, 7, 0, 0, 0, 0, 0, 19, 65396, 70, 0, 0, 0, 0, 0, 0, 'Klaxxi''va Ik - Klaxxi''va Kor rises (DC)');

-- 7. the army before the Heart of Fear: hostile, on the move, with the zone's loot; three of them stood on Malik's stairs
UPDATE `creature_template` SET `faction` = 14, `lootid` = 66788 WHERE `entry` = 66788;
DELETE FROM `creature_loot_template` WHERE `Entry` IN (66788);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(66788, 870220, 870220, 0.6, 0, 1, 0, 1, 1, 'Dread Wastes 220 gear ladder'),
(66788, 870720, 870720, 0.05, 0, 1, 0, 1, 1, 'Dread Wastes 220 world epic');

UPDATE `creature` SET `wander_distance` = 8, `MovementType` = 1 WHERE `id` = 66788 AND `guid` IN (4430081, 4430083, 4430085, 4430086, 4430087, 4430088, 4430089, 4430090, 4430092, 4430093, 4430095, 4430520, 4430530, 4430531, 4430532, 4430533, 4430534, 4430535, 4430536, 4430537, 4430538, 4430539, 4430540, 4430541, 4430542, 4430543, 4430561, 4430618, 4430620, 4430623, 4430625, 4430626, 4430627, 4430628, 4430629, 4430631, 4430632, 4430634, 4430636, 4430637, 4430638, 4430649, 4430650, 4430651, 4430652, 4430653, 4430654, 4430655, 4430656);
UPDATE `creature` SET `position_x` = 158.0, `position_y` = 3746.0, `position_z` = 242.9 WHERE `guid` = 4430092 AND `id` = 66788;
UPDATE `creature` SET `position_x` = 212.0, `position_y` = 3740.0, `position_z` = 251.9 WHERE `guid` = 4430093 AND `id` = 66788;
UPDATE `creature` SET `position_x` = -4.0, `position_y` = 3920.0, `position_z` = 188.1 WHERE `guid` = 4430095 AND `id` = 66788;
UPDATE `creature` SET `position_z` = 221.1 WHERE `guid` = 4430083 AND `id` = 66788;
UPDATE `creature` SET `position_z` = 207.7 WHERE `guid` = 4430537 AND `id` = 66788;
