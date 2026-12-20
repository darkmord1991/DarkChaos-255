-- Halls of Origination (map 644): Brann Bronzebeard's three quests
-- ---------------------------------------------------------------------
-- Source: cata_world 4.3.4 (quest rows, texts, starters/enders), levelled to the band as Grim Batol's
-- 11_quests.sql: QuestLevel -1 and MinLevel 166 (the Halls' entry level).
--
--   28654 The Heart of the Matter    Brann at the Coffer of Promise in Uldum (49204 / 49351, map 752) sends you
--                                    to Brann (39908) in the Vault of Lights. Needs 28633 The Coffer of Promise,
--                                    as in Cata. Made the breadcrumb of 28746 here (Cata only chains it through
--                                    RewardNextQuest): it is hidden once 28746 is taken or done.
--   28746 Penetrating Their Defenses Brann (39908): breach the Titan Control Room. Brann's script casts 92439
--                                    (kill credit 39908 to the whole map) when Anraphet dies, so the objective
--                                    needs no new data. Cata gated it behind 28654; here it is open to every
--                                    group, as the other dungeon quests, so dungeon-finder parties can take it.
--   28753 Doing it the Hard Way      Brann (39908), after 28746: kill Isiset, Ammunae, Rajh and Setesh (heroic
--                                    kills count: kill credit uses the base entry). Turned in to Brann (49941)
--                                    in the uppermost chamber: only his questender row is added, his npcflag
--                                    and gossip are not touched. Cata's reward spell 92911 is not on this
--                                    server: dropped.
--
-- Rewards 66911-66921 (the choices of 28746 / 28753) are levelled by 15_quest_reward_items.sql: apply that
-- first. Dropped Cata-only fields: RewardBonusMoney, portraits, quest-giver text window, sounds. Flags keep the
-- 3.3.5 bits only (28654's 0x01100000 and 28753's 0x00200000 have no meaning here). AllowableRaces 0: all
-- races. Cata has no request-items text for these three: none is added.
--
-- Undo: 15_quests_revert.sql.
-- =====================================================================

-- ---------------------------------------------------------------------
-- Quests
-- ---------------------------------------------------------------------
DELETE FROM `quest_template` WHERE `ID` IN (28654, 28746, 28753);
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `Flags`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardFactionID1`, `RewardFactionValue1`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`, `RequiredNpcOrGoCount4`, `RequiredItemId1`, `RequiredItemCount1`, `ObjectiveText1`, `ObjectiveText2`, `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(28654, 2, -1, 166, 4945, 81, 28746, 5, 0, 0, 128, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'The Heart of the Matter',
 'Brann Bronzebeard wants you to meet him in the Halls of Origination.',
 'Well, $gladdie:little lady;, half of me wishes I could stick around a while and take in the sights with ye.$b$bI''ve seen some mighty amazin'' things in my day, but this here takes the cake.$b$bSadly, I have a fair bit o'' research ta do on these discs before I make my way into the Halls of Origination.$b$bYou seem ta be worth your salt, perhaps ye''d like ta tag along and see how a REAL archaeologist works, eh?',
 '', '', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
 '', '', '', '', 15595),
(28746, 2, -1, 166, 4945, 81, 28753, 8, 344000, 0, 136, 66913, 1, 66911, 1, 66914, 1, 0, 0, 0, 'Penetrating Their Defenses',
 'Gain entry to the Titan Control Room.',
 'Here we go, $n!$b$bJust beyond that door lies the control room.$b$bI''ll just run in, disable the reorigination mechanism, and then we all go home. Nice an'' easy.$b$bYe see, $glad:lass;, it''s this level of preparation that separates yer true archaeologist from yer average treasure hunter.$b$bNo sense in stirring up the beasties if ye don''t have to. Just makes a mess a'' things...',
 '', 'Speak to Brann Bronzebeard in the Vault of Lights in the Halls of Origination.', 39908, 0, 0, 0, 1, 0, 0, 0, 0, 0,
 'Titan Control Room Breached', '', '', '', 15595),
(28753, 2, -1, 166, 4945, 81, 0, 8, 344000, 0, 136, 66917, 1, 66921, 1, 66915, 1, 0, 0, 0, 'Doing it the Hard Way',
 'Brann Bronzebeard wants you to kill Isiset, Ammunae, Setesh, and Rajh.',
 'Blast it all!$b$bSomeone''s gone and corrupted the entire system! There be no way fer me ta access the main repository from this console.$b$bWe''re gunna hafta do this the hard way, $glad:lass;. I hope you an'' yer friends here are up to a fight.$b$bThere be four guardians on the upper level of this place. I won''t be able ta utilize these discs ''til they be... uhh, offline, shall we say.',
 '', 'Speak to Brann Bronzebeard in the uppermost chamber of the Halls of Origination.', 39587, 39731, 39378, 39732, 1, 1, 1, 1, 0, 0,
 'Isiset Slain', 'Ammunae Slain', 'Rajh Slain', 'Setesh Slain', 15595);

DELETE FROM `quest_template_addon` WHERE `ID` IN (28654, 28746, 28753);
INSERT INTO `quest_template_addon` (`ID`, `PrevQuestID`, `BreadcrumbForQuestId`) VALUES
(28654, 28633, 28746),
(28753, 28746, 0);

DELETE FROM `quest_details` WHERE `ID` IN (28654, 28746, 28753);
INSERT INTO `quest_details` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `VerifiedBuild`) VALUES
(28654, 396, 396, 6, 0, 0, 500, 500, 0, 15595),
(28746, 396, 396, 0, 0, 0, 1000, 0, 0, 15595),
(28753, 396, 396, 396, 0, 0, 500, 500, 0, 15595);

DELETE FROM `quest_request_items` WHERE `ID` IN (28654, 28746, 28753);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (28654, 28746, 28753);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(28654, 396, 0, 0, 0, 0, 0, 0, 0, 'Bout time ye showed up, $glad:lass;.$b$bNow let''s get goin''! There be work ta do!', 15595),
(28746, 396, 0, 0, 0, 0, 0, 0, 0, 'Well, I''ve got bad news and I''ve got...$b$bNo, scratch that. There only be bad news.', 15595),
(28753, 0, 0, 0, 0, 0, 0, 0, 0, 'Arrite, then.$b$bLet''s deposit these discs and be done with this!', 15595);

DELETE FROM `creature_queststarter` WHERE `quest` IN (28654, 28746, 28753);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(49204, 28654),
(49351, 28654),
(39908, 28746),
(39908, 28753);

DELETE FROM `creature_questender` WHERE `quest` IN (28654, 28746, 28753);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(39908, 28654),
(39908, 28746),
(49941, 28753);

UPDATE `version` SET `cache_id` = `cache_id` + 1;
