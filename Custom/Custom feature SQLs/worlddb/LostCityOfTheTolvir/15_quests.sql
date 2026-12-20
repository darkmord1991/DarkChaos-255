-- Lost City of the Tol'vir (map 755): Captain Hadan's quests and King Phaoris' way in
-- ---------------------------------------------------------------------
-- Source: cata_world 4.3.4 (quest rows, texts, starters/enders), levelled to the band as Grim Batol's
-- 11_quests.sql: QuestLevel -1 and MinLevel 164 (the Lost City's entry level).
--
--   28870 Return to the Lost City   King Phaoris (47684, Ramkahen, map 752) sends you to Captain Hadan (50038)
--                                   at the Lost City's entrance. No prerequisite, as in Cata.
--   28781 Targets of Opportunity    Hadan: kill General Husam and 2 Oathsworn Captains (one Husam and two
--                                   captains are spawned, normal and heroic; heroic kills count: kill credit
--                                   uses the base entry).
--   28783 The Source of Their Power Hadan: kill Siamat.
--
-- Reputation with Ramkahen (1173), Cata's RewardFactionValue index (7, 1 for 28870). Rewards 66905-66910 (the
-- choices of 28781 / 28783) are levelled by 15_quest_reward_items.sql: apply that first. Dropped Cata-only
-- fields: RewardBonusMoney, portraits, quest-giver text window, sounds. The flags are all 3.3.5 bits.
-- AllowableRaces 0: all races (Ramkahen is neutral).
--
-- Undo: 15_quests_revert.sql.
-- =====================================================================

-- ---------------------------------------------------------------------
-- Quests
-- ---------------------------------------------------------------------
DELETE FROM `quest_template` WHERE `ID` IN (28870, 28781, 28783);
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `Flags`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardFactionID1`, `RewardFactionValue1`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`, `RequiredNpcOrGoCount4`, `RequiredItemId1`, `RequiredItemCount1`, `ObjectiveText1`, `ObjectiveText2`, `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(28870, 2, -1, 164, 5396, 81, 0, 1, 9400, 0, 262280, 0, 0, 0, 0, 0, 0, 1173, 1, 0, 'Return to the Lost City',
 'Speak to Captain Hadan inside the Lost City of the Tol''vir.',
 'We might''ve taken Neferset City, but the Neferset have a new seat of power.$B$BThanks to Siamat, the powerful djinn of the south wind, the Neferset have become considerably more dangerous.$B$BWe just learned that some of Nadun''s ambushed reconnaissance party managed to secure the entrance to the Lost City.$B$BGo find Captain Hadan and get whatever information you need to bring down Siamat and the Neferset scum.',
 '', '', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
 '', '', '', '', 15595),
(28781, 2, -1, 164, 5396, 81, 0, 8, 376000, 0, 136, 66907, 1, 66905, 1, 66906, 1, 1173, 7, 0, 'Targets of Opportunity',
 'Slay General Husam and 2 Oathsworn Captains.',
 'We were part of a clandestine operation put together by Prince Nadun of Ramkahen.  We lost most of our unit during an ambush and we''re now unable to finish our mission.$B$BShould you be up for it, I can arrange for a sizable reward for you.$B$BWe were instructed to take out any targets of opportunity that would damage the enemy''s military infrastructure.$B$BWe''ve spotted General Husam and two of his captains up ahead.  Slaying them for us will be a great favor for Ramkahen.',
 '', 'Return to Captain Hadan in the Lost City of the Tol''vir.', 44577, 45122, 0, 0, 1, 2, 0, 0, 0, 0,
 '', '', '', '', 15595),
(28783, 2, -1, 164, 5396, 81, 0, 8, 376000, 0, 136, 66910, 1, 66908, 1, 66909, 1, 1173, 7, 0, 'The Source of Their Power',
 'Slay Siamat.',
 'We managed to do extensive scouting before our crew was ambushed.$B$BWe discovered that Deathwing''s envoy, Siamat, is giving the Neferset their newfound power.$B$BThey claim it has restored them to the greatness of old, but something else has happened.  Their very souls have been corrupted.$B$BAs one of the four winds, Siamat is incredibly powerful.  But that power has been drained considerably by this process.$B$BStrike now, while it is possible for you to slay him and bring an end to this madness.',
 '', 'Return to Captain Hadan in the Lost City of the Tol''vir.', 44819, 0, 0, 0, 1, 0, 0, 0, 0, 0,
 '', '', '', '', 15595);

DELETE FROM `quest_details` WHERE `ID` IN (28870, 28781, 28783);
INSERT INTO `quest_details` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `VerifiedBuild`) VALUES
(28870, 0, 0, 0, 0, 0, 0, 0, 0, 15595),
(28781, 1, 0, 0, 0, 0, 0, 0, 0, 15595),
(28783, 0, 0, 0, 0, 0, 0, 0, 0, 15595);

DELETE FROM `quest_request_items` WHERE `ID` IN (28870, 28781, 28783);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`, `VerifiedBuild`) VALUES
(28781, 0, 0, 'Is it done, $N?', 15595),
(28783, 0, 0, 'You''re back, $N..  What news do you bring?', 15595);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (28870, 28781, 28783);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(28870, 0, 0, 0, 0, 0, 0, 0, 0, 'Hail, $N.  Nadun spoke highly of you.$B$BAre you here to aid us?', 15595),
(28781, 0, 0, 0, 0, 0, 0, 0, 0, 'Excellent work, $N.  Your reputation is well-deserved.', 15595),
(28783, 0, 0, 0, 0, 0, 0, 0, 0, 'It is true, then?  The great blight upon our race will soon end now that the Neferset have lost the ability to corrupt any more of our people.$B$BName your reward, $c.  It is the least we can do for you.', 15595);

DELETE FROM `creature_queststarter` WHERE `quest` IN (28870, 28781, 28783);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(47684, 28870),
(50038, 28781),
(50038, 28783);

DELETE FROM `creature_questender` WHERE `quest` IN (28870, 28781, 28783);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(50038, 28870),
(50038, 28781),
(50038, 28783);

UPDATE `version` SET `cache_id` = `cache_id` + 1;
