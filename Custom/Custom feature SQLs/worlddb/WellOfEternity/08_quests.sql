-- Well of Eternity (map 939): the quests of the dungeon
--
--   30098 The Well of Eternity        Nozdormu in End Time (or the quest master) after 30096, to Nozdormu at the entrance here
--   30099 In Unending Numbers         Nozdormu: the three portals and Peroth'arn
--   30100 The Vainglorious            Nozdormu: Queen Azshara
--   30101 The Path to the Dragon Soul Nozdormu: Mannoroth; ends with Illidan beside him; reward: one of four pieces of gear
--   30104 Documenting the Timeways    Alurmi beside Nozdormu: a Legion Demon, a handmaiden, Varo'then; she gives her vessel (77955) along; one of four pieces
--   30102 The Hour of Twilight        moves: it came with End Time and follows on 30101 now, in Cataclysm's own words; Chromie beside Mannoroth has it too
-- Level of the player, from level 172 on. Cataclysm makes a chain of 30098 to 30101; here a group finds all of them at the entrance, so that one run does for
-- all. After Mannoroth's death Nozdormu and Illidan stand beside him, there they can be ended.
-- Run End Time's files first: Nozdormu (54476, 54751), the quests 30096 and 30102 and the item 77955 come from there. After a new run of its 08_quests.sql run
-- this file again.
-- Written by HourOfTwilight/tools/cot_world_make_sql.py woe: change the tools, not this file.

-- RewardChoiceItemID: our copies of 07_loot.sql
DELETE FROM `quest_template` WHERE `ID` IN (30098, 30099, 30100, 30101, 30104);
INSERT INTO `quest_template` (`ID`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `RewardXPDifficulty`, `RewardMoney`, `StartItem`, `Flags`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `LogTitle`, `LogDescription`, `QuestDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`, `RequiredNpcOrGoCount4`, `ObjectiveText1`, `ObjectiveText2`, `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(30098, -1, 172, 17234, 81, 1, 9400, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 'The Well of Eternity', 'Speak with Nozdormu at the Well of Eternity.', 'We must move quickly, before any remaining Infinite agents intervene. Time is precious.$B$BI will now take you from your distant future into your distant past... the War of the Ancients. Our goal is the Dragon Soul, an artifact of immense power... enough power to break Deathwing, and end his reign over your present.', 'Speak with Nozdormu at the Well of Eternity.', 0, 0, 0, 0, 0, 0, 0, 0, '', '', '', '', 15595),
(30099, -1, 172, 17234, 81, 8, 376000, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 'In Unending Numbers', 'Disable the three demon portals, then slay Peroth''arn.', 'Between us and the Dragon Soul lies a legion of demons. They will have to be dispatched before we proceed.$B$BIf my timing is correct - and it usually is - a young night elf named Illidan Stormrage should be crossing our path shortly. He will undoubtedly be of some use when it comes to demon hunting.$B$BHelp Illidan disable the demons'' portals, then slay their leader, Peroth''arn.', 'Speak with Nozdormu near the Well of Eternity.', 58239, 58240, 58241, 55085, 1, 1, 1, 1, 'First portal disabled', 'Second portal disabled', 'Third portal disabled', '', 15595),
(30100, -1, 172, 17234, 81, 8, 376000, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 'The Vainglorious', 'Dispatch of Queen Azshara.', 'Queen Azshara and her royal guard lie ahead of us. We cannot afford the possibility of any interference with our plan. So we will take the fight to her, before she has a chance to meddle.$B$BIt is quite unlikely that you will kill Queen Azshara today; very few coherent timelines exist along that branch. Consider it a victory if you are simply able to occupy her attention, however temporarily.', 'Speak with Nozdormu at the Well of Eternity.', 54853, 0, 0, 0, 1, 0, 0, 0, 'Queen Azshara defeated', '', '', '', 15595),
(30101, -1, 172, 17234, 81, 8, 376000, 0, 8, 939024, 1, 939025, 1, 939026, 1, 939027, 1, 'The Path to the Dragon Soul', 'Slay Mannoroth.', 'I cannot simply fly up and grab the Dragon Soul. The old gods protect it.$B$BTo make matters worse, their shield is strengthened by the swirling, arcane energies that emanate from the Well of Eternity, and those energies are being focused by the great demon Mannoroth.$B$BDistract Mannoroth, and the link between the Dragon Soul and the Well will be broken. Without the Well''s power, the old gods'' ward will be weakened, and the Dragon Soul will be vulnerable.$B$BAnd then I will take it.', 'Speak with Illidan at the Well of Eternity.', 54969, 0, 0, 0, 1, 0, 0, 0, '', '', '', '', 15595),
(30104, -1, 172, 17234, 81, 8, 376000, 77955, 8, 939028, 1, 939029, 1, 939030, 1, 939031, 1, 'Documenting the Timeways', 'Slay a Legion Demon, a Royal Handmaiden, and Captain Varo''then, then allow Alurmi''s Vessel to archive their information.', 'You... $N, was it? You assisted with our archival in the past. Well, technically it was the future, but I believe you understand. Time is highly relative.$B$BI require more information for our archive. While you and Nozdormu don''t intend to overwrite this timestrand, as you did in the End Time, we can still benefit from more data.$B$BI require information on Captain Varo''then, one of Azshara''s pretty little handmaidens, and... hmm... oh, how about that big felguard, just down those stairs?', 'Bring Alurmi''s Vessel back to Alurmi near the Well of Eternity.', 57856, 57857, 57858, 0, 1, 1, 1, 0, 'Legion Demon archived', 'Royal Handmaiden archived', 'Captain Varo''then archived', '', 15595);

DELETE FROM `quest_template_addon` WHERE `ID` IN (30098, 30099, 30100, 30101, 30104);
INSERT INTO `quest_template_addon` (`ID`, `PrevQuestID`, `ProvidedItemCount`) VALUES
(30098, 30096, 0),
(30104, 0, 1);

DELETE FROM `quest_details` WHERE `ID` IN (30098, 30099, 30100, 30101, 30104);
INSERT INTO `quest_details` (`ID`, `Emote1`, `VerifiedBuild`) VALUES
(30098, 1, 0), (30099, 1, 0), (30100, 1, 0), (30101, 1, 0),
(30104, 1, 0);

-- Without words the window of an unfinished quest is empty.
DELETE FROM `quest_request_items` WHERE `ID` IN (30098, 30099, 30100, 30101, 30104);
INSERT INTO `quest_request_items` (`ID`, `CompletionText`, `VerifiedBuild`) VALUES
(30099, 'You should temporarily lay aside any prejudices you may carry against Illidan. Remember, you are ten thousand years in your past, and he must not be punished for any future crimes.', 15595),
(30100, 'Azshara and her fawners have long prepared for this day. She will not take our interference lightly.', 15595),
(30101, 'What?', 15595),
(30104, 'Our repository is never full.', 15595);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (30098, 30099, 30100, 30101, 30104);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `RewardText`, `VerifiedBuild`) VALUES
(30098, 1, 'Let us proceed.', 15595),
(30099, 1, 'Good. We march on.', 15595),
(30100, 1, 'We are but moments away from the Dragon Soul.', 15595),
(30101, 1, 'Thank you for your help, stranger.$B$BYou fight well. I hope to fight with you again in the future.', 15595),
(30104, 1, 'We rarely enjoy the opportunity to employ a brave $c like you. Our archive grows more thorough, thanks to your efforts.', 15595);

DELETE FROM `creature_queststarter` WHERE `quest` IN (30098, 30099, 30100, 30101, 30104);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(54476, 30098), (54751, 30098), (55624, 30099), (55624, 30100), (55624, 30101), (700100, 30098), (700100, 30099), (700100, 30100),
(700100, 30101), (700100, 30104), (939004, 30104);

DELETE FROM `creature_questender` WHERE `quest` IN (30098, 30099, 30100, 30101, 30104);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(55532, 30101), (55624, 30098), (55624, 30099), (55624, 30100), (700100, 30099), (700100, 30100), (700100, 30101), (700100, 30104),
(939004, 30104);

DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 939;
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`) VALUES
(30098, 939), (30099, 939), (30100, 939), (30101, 939),
(30104, 939);

-- 30102 The Hour of Twilight: a row of End Time, whose 08_quests.sql has to run before
UPDATE `quest_template` SET `QuestDescription` = 'There''s no need to stand around here forever. Have you forgotten? We can CONTROL TIME. Especially since you got rid of that Murozond fellow, back in the future.$B$BThat Dragon Soul that you just liberated? Thrall already has it, back in your present day. And he''s going to need your help.$B$BYou ready to go?' WHERE `ID` = 30102;
UPDATE `quest_template_addon` SET `PrevQuestID` = 30101 WHERE `ID` = 30102;

DELETE FROM `creature_queststarter` WHERE `id` IN (57913) AND `quest` = 30102;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(57913, 30102);

DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 939 AND `quest_id` = 30102;
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`) VALUES
(30102, 939);

UPDATE `version` SET `cache_id` = `cache_id` + 1;
