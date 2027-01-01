-- End Time (map 938): the quests of the dungeon
--
--   30094 / 30095 The End Time    (Horde / Alliance) from the quest master to Nozdormu at the entrance: "we are going to kill Deathwing"
--   30096 Murozond                Nozdormu, at the entrance and before the last fight, gives and takes it; reward: one of four pieces of gear
--   30097 Archival Purposes       Alurmi beside the first device: two echoes (a run has two); she gives her vessel (77955) along; one of three pieces
--   30102 The Hour of Twilight    from the quest master after 30096, to Thrall in the Hour of Twilight. Run its files first: Thrall's five entries (54548,
--                                 54634, 54971, 54972, 55779) take it. One sentence is changed, because it spoke of the Well of Eternity.
-- Level of the player, from level 172 on. Only 30102 has a quest before it (30096). In Cataclysm the first two come from two dragons in the cities, who are
-- not here: the quest master of the server (700100), who appears in the dungeon, has them.
-- Left out: 30098 (to the Well of Eternity) comes with that dungeon.
-- New quest items: 77955 Alurmi's Vessel.
-- Written by HourOfTwilight/tools/cot_world_make_sql.py et: change the tools, not this file.

-- Quest items: new rows in Item.dbc too
DELETE FROM `item_template` WHERE `entry` IN (77955);
INSERT INTO `item_template` (`entry`, `class`, `name`, `displayid`, `Quality`, `maxcount`, `bonding`, `description`) VALUES
(77955, 12, 'Alurmi''s Vessel', 43091, 1, 1, 4, 'The vessel does not have any buttons, hinges, levers, or other visible controls.');

DELETE FROM `item_dbc` WHERE `ID` IN (77955);
INSERT INTO `item_dbc` (`ID`, `ClassID`, `Sound_Override_Subclassid`, `DisplayInfoID`) VALUES
(77955, 12, -1, 43091);

-- RewardChoiceItemID: our copies of 07_loot.sql
DELETE FROM `quest_template` WHERE `ID` IN (30094, 30095, 30096, 30097, 30102);
INSERT INTO `quest_template` (`ID`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `RewardXPDifficulty`, `RewardMoney`, `StartItem`, `Flags`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `RequiredItemId2`, `RequiredItemCount2`, `ObjectiveText1`, `ObjectiveText2`, `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(30094, -1, 172, 5789, 81, 1, 9400, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 1237320626, 'The End Time', 'Speak with Nozdormu at the End Time.', 'Nozdormu, the bronze aspect, has asked for help from the champions of the Horde. You are on his short list. I can share few other details.$B$BIt is uncharacteristic of my master to request the assistance of mortals, but I suppose that all things change with time... even the Aspect of Time himself.$B$BHe awaits you at the End Time, in the distant future. I can help you to travel there, if you so choose.', 'Speak with Nozdormu at the End Time.', 0, 0, 0, 0, '', '', '', '', 15595),
(30095, -1, 172, 5789, 81, 1, 9400, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 908069965, 'The End Time', 'Speak with Nozdormu at the End Time.', 'Nozdormu, the bronze aspect, has asked for help from the champions of the Alliance. You are on his short list. I can share few other details.$B$BIt is uncharacteristic of my master to request the assistance of mortals, but I suppose that all things change with time... even the Aspect of Time himself.$B$BHe awaits you at the End Time, in the distant future. I can help you to travel there, if you so choose.', 'Speak with Nozdormu at the End Time.', 0, 0, 0, 0, '', '', '', '', 15595),
(30096, -1, 172, 5789, 81, 8, 376000, 0, 8, 938030, 1, 938031, 1, 938032, 1, 938033, 1, 0, 'Murozond', 'Slay Murozond.', 'If we are to destroy Deathwing, we will need the power of the Dragon Soul. To obtain the Dragon Soul, I would have to take you back to the Sundering, ten thousand years in the past... but that time passage is blocked to me.$B$BThe creature that blocks us from accessing this time passage is named Murozond. He must be slain, here, in this twisted future, before we can continue our plot to unmake Deathwing.$B$BThis is why you were brought here, $N.', 'Speak with Nozdormu at the Bronze Dragonshrine in the End Time.', 54432, 1, 0, 0, '', '', '', '', 15595),
(30097, -1, 172, 5789, 81, 8, 376000, 77955, 8, 938034, 1, 938035, 1, 938036, 1, 0, 0, 0, 'Archival Purposes', 'Slay two of the Echoes within the End Time, then allow Alurmi''s Vessel to archive their information.', 'From what I understand, you intend to avoid this future. If this is true, then we must archive data from this timestrand before it is lost to us.$B$BWe believe that the most interesting and valuable elements of this future are the powerful "echoes" that roam the dragonshrines.$B$BTake this vessel with you as you silence these echoes. A portion of their energies will be archived within the Bronze Dragonflight''s depository.', 'Return to Alurmi within the End Time.', 57855, 2, 77955, 1, 'Echo archived', '', '', '', 15595),
(30102, -1, 172, 5844, 81, 1, 9400, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'The Hour of Twilight', 'Speak with Thrall at the Hour of Twilight.', 'There''s no need to stand around here forever. Have you forgotten? We can CONTROL TIME. Especially since you got rid of that Murozond fellow, back in the future.$B$BThe Dragon Soul? Thrall already has it, back in your present day. And he''s going to need your help.$B$BYou ready to go?', 'Speak with Thrall at the Hour of Twilight.', 0, 0, 0, 0, '', '', '', '', 15595);

DELETE FROM `quest_template_addon` WHERE `ID` IN (30094, 30095, 30096, 30097, 30102);
INSERT INTO `quest_template_addon` (`ID`, `PrevQuestID`, `ProvidedItemCount`) VALUES
(30097, 0, 1),
(30102, 30096, 0);

DELETE FROM `quest_details` WHERE `ID` IN (30094, 30095, 30096, 30097, 30102);
INSERT INTO `quest_details` (`ID`, `Emote1`, `VerifiedBuild`) VALUES
(30094, 1, 0), (30095, 1, 0), (30096, 1, 0), (30097, 1, 0),
(30102, 1, 0);

-- Without words the window of an unfinished quest is empty.
DELETE FROM `quest_request_items` WHERE `ID` IN (30094, 30095, 30096, 30097, 30102);
INSERT INTO `quest_request_items` (`ID`, `CompletionText`, `VerifiedBuild`) VALUES
(30096, 'This is a future of Azeroth, yes... but not an inevitable one.$B$BThis future is what my fellow aspects are trying to avoid.', 15595),
(30097, 'Nozdormu is acting with haste. This is something that Nozdormu does not usually do.$B$BNormally I would be more thorough with my archival. However, given the circumstances, we are forced to pick and choose what we record... and to employ the help of mercenaries like you.', 15595);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (30094, 30095, 30096, 30097, 30102);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `RewardText`, `VerifiedBuild`) VALUES
(30094, 1, '$n, you have arrived. This is good. I apologize for bringing you to this strange place, and under such suspicious circumstances.$B$BI have a good reason for doing so.$B$BWe are going to kill Deathwing. And I require your aid.', 15595),
(30095, 1, '$n, you have arrived. This is good. I apologize for bringing you to this strange place, and under such suspicious circumstances.$B$BI have a good reason for doing so.$B$BWe are going to kill Deathwing. And I require your aid.', 15595),
(30096, 1, 'Murozond is no more. The timeways are open to me once again.', 15595),
(30097, 1, '<Alurmi collects the vessel from you.>$B$BI will handle these from here. Of course, they must be properly labeled, documented, and stored.', 15595),
(30102, 1, 'You''ve arrived.$B$BGood, let us begin.', 15595);

DELETE FROM `creature_queststarter` WHERE `quest` IN (30094, 30095, 30096, 30097, 30102);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(54476, 30096), (54751, 30096), (57864, 30097), (700100, 30094), (700100, 30095), (700100, 30096), (700100, 30097), (700100, 30102);

DELETE FROM `creature_questender` WHERE `quest` IN (30094, 30095, 30096, 30097, 30102);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(54476, 30094), (54476, 30095), (54476, 30096), (54548, 30102), (54634, 30102), (54751, 30096), (54971, 30102), (54972, 30102),
(55779, 30102), (57864, 30097), (700100, 30096), (700100, 30097);

DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 938;
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`) VALUES
(30094, 938), (30095, 938), (30096, 938), (30097, 938),
(30102, 938);

UPDATE `version` SET `cache_id` = `cache_id` + 1;
