-- The Stonecore (map 725): Earthwarden Yrsa's two missing quests
-- ---------------------------------------------------------------------
-- Source: cata_world 4.3.4 (quest rows, texts, starters/enders, the documents' loot). The 120-130 band
-- (Deepholm's): QuestLevel -1 and MinLevel 126 (the Stonecore's entry level). 28824 Wayward Child and 28866
-- Into the Stonecore are already here (MinLevel 120) and are left alone.
--
--   28815 Twilight Documents     Yrsa (50048): bring her the Twilight Documents (65734, new quest item). When
--                                Corborus breaks in, Millhouse Manastorm casts 93167 (boss_corborus.cpp), whose
--                                script summons the documents (gameobject 207415) at the Generic Trigger LAB.
--                                That chest had no loot here (Data1 0): it gets Cata's loot id 36130, the
--                                documents at 100 %, quest-required (one copy for each member on the quest).
--                                Cata's flag 0x10000 is dropped: in 3.3.5 it is AUTOCOMPLETE, which completes
--                                the quest on accept and skips the documents.
--   28814 Followers and Leaders  Yrsa, after 28815 (as in Cata, which offers it on the turn-in): kill High
--                                Priestess Azil and 101 Devout Followers (100 kneel around her, her waves
--                                summon more; heroic kills count). Cata's AUTO_ACCEPT flag (0x80000) is
--                                dropped. Cata also lists Azil and a follower as its starters (hostile mobs):
--                                not used, Yrsa only.
--
-- Reputation with the Earthen Ring (1135), Cata's RewardFactionValue index 7. Rewards 66891-66893 (the
-- choices of 28814) are levelled by 15_quest_reward_items.sql to the band (item level 434, as 28824's): apply
-- that first. 65734 also needs its Item.dbc row (class 0, subclass 0, display 65914): Item.csv does not have
-- it yet. Dropped Cata-only fields: RewardBonusMoney, portraits, quest-giver text window, sounds.
-- AllowableRaces 0: all races. The gameobject_template change needs a worldserver restart.
--
-- Undo: 15_quests_revert.sql.
-- =====================================================================

-- ---------------------------------------------------------------------
-- The Twilight Documents: quest item, the chest's loot id and its loot
-- ---------------------------------------------------------------------
DELETE FROM `item_template` WHERE `entry` = 65734;
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `BuyCount`, `BuyPrice`, `SellPrice`, `InventoryType`, `ItemLevel`, `RequiredLevel`, `maxcount`, `stackable`, `bonding`, `description`, `Material`, `minMoneyLoot`, `maxMoneyLoot`, `VerifiedBuild`) VALUES
(65734, 0, 0, -1, 'Twilight Documents', 65914, 1, 2048, 1, 0, 0, 0, 1, 0, 1, 1, 4, '', 4, 0, 0, 15595);

UPDATE `gameobject_template` SET `Data1` = 36130 WHERE `entry` = 207415 AND `Data1` = 0;

DELETE FROM `gameobject_loot_template` WHERE `Entry` = 36130 AND `Item` = 65734;
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(36130, 65734, 0, 100, 1, 1, 0, 1, 1, 'Twilight Documents - Twilight Documents');

-- ---------------------------------------------------------------------
-- Quests
-- ---------------------------------------------------------------------
DELETE FROM `quest_template` WHERE `ID` IN (28815, 28814);
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `Flags`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardFactionID1`, `RewardFactionValue1`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`, `RequiredNpcOrGoCount4`, `RequiredItemId1`, `RequiredItemCount1`, `ObjectiveText1`, `ObjectiveText2`, `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(28815, 2, -1, 126, 5088, 81, 28814, 8, 360000, 0, 262280, 0, 0, 0, 0, 0, 0, 1135, 7, 0, 'Twilight Documents',
 'Obtain the Twilight Documents.',
 'We''ve tailed one of the Twilight''s Hammer operatives here.  He goes by the name of Millhouse Manastorm.$B$BWe have reason to believe he''s carrying important documents.$B$BThis is as far as we can safely go, however, without neglecting our duty to defend the Temple of Earth''s inner perimeter.$B$BTrack down Manastorm and retrieve the documents from him.',
 '', '', 0, 0, 0, 0, 0, 0, 0, 0, 65734, 1,
 '', '', '', '', 15595),
(28814, 2, -1, 126, 5088, 81, 0, 8, 360000, 0, 128, 66892, 1, 66893, 1, 66891, 1, 1135, 7, 0, 'Followers and Leaders',
 'Slay High Priestess Azil and 101 Devout Followers.',
 'The documents detail the arrival of High Priestess Azil to the depths of the Stonecore.$B$BAzil is described as a high-ranking member of the Twilight Council.  Additionally, her entourage of over a hundred devout followers is preparing for an unholy ritual of unforeseen darkness.$B$BSounds like an event you need to put a stop to.',
 '', 'Return to Earthwarden Yrsa in the Stonecore.', 42333, 42428, 0, 0, 1, 101, 0, 0, 0, 0,
 '', '', '', '', 15595);

DELETE FROM `quest_template_addon` WHERE `ID` IN (28815, 28814);
INSERT INTO `quest_template_addon` (`ID`, `PrevQuestID`, `BreadcrumbForQuestId`) VALUES
(28814, 28815, 0);

DELETE FROM `quest_details` WHERE `ID` IN (28815, 28814);
INSERT INTO `quest_details` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `VerifiedBuild`) VALUES
(28815, 0, 0, 0, 0, 0, 0, 0, 0, 15595),
(28814, 0, 0, 0, 0, 0, 0, 0, 0, 15595);

DELETE FROM `quest_request_items` WHERE `ID` IN (28815, 28814);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`, `VerifiedBuild`) VALUES
(28815, 0, 0, 'These appear to be the right documents.', 15595);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (28815, 28814);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(28815, 0, 0, 0, 0, 0, 0, 0, 0, '<You open the documents and look for any noteworthy information.>', 15595),
(28814, 0, 0, 0, 0, 0, 0, 0, 0, 'A high priestess, you say?  And a member of the Twilight Council?$B$BExcellent work.  I hope you find your rewards suitable.', 15595);

DELETE FROM `creature_queststarter` WHERE `quest` IN (28815, 28814);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(50048, 28815),
(50048, 28814);

DELETE FROM `creature_questender` WHERE `quest` IN (28815, 28814);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(50048, 28815),
(50048, 28814);

UPDATE `version` SET `cache_id` = `cache_id` + 1;
