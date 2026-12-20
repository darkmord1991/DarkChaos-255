-- Grim Batol (map 670): the three dungeon quests of the entrance NPCs
-- ---------------------------------------------------------------------
-- Velastrasza (50390), Farseer Tooranu (50385) and Baleflame (50387) stand at the entrance with the questgiver
-- flag but had no quests. Source: cata_world 4.3.4 (quest rows, texts, starters/enders), levelled to the band:
-- QuestLevel -1 and MinLevel 180 (Grim Batol's entry level), as Stonecore's 28824 Wayward Child.
--
--   28853 Kill the Courier       Tooranu: loot the Missive to Cho'gall (66927, new) from Drahga Shadowburner.
--   28854 Closing a Dark Chapter Baleflame: kill Erudax (the heroic Erudax counts: kill credit uses the base entry).
--   28852 Soften them Up         Velastrasza: 15 Twilight's Hammer minions and 30 Trogg Dwellers. In Cata these
--                                are killed from a freed Battered Red Drake (39294, vehicle + C++ script); neither
--                                the drake nor its script is here, so the quest is done on foot: the cult's members
--                                (Twilight * and Ascended *) and the Trogg Dwellers credit the two Cata credit
--                                entries 51184 / 51182 (new invisible templates) through KillCredit1, normal and
--                                heroic entries. Its log text and request text are reworded to match, and Cata had
--                                no reward text for it: DC text. Reward: 66943 Treasures from Grim Batol (new), a
--                                box with 36-40 gold, as Cata's (which paid its money from the box).
--
-- Rewards 66933-66938 (the choices of 28853 / 28854) are levelled by 11_quest_reward_items.sql: apply that first.
-- 66927 and 66943 also need their Item.dbc rows (Item.csv; Custom/DBCs/Item.dbc and the server copy carry them).
-- Dropped Cata-only fields: RewardBonusMoney, portraits, quest-giver text window, sounds. Flags keep the 3.3.5
-- bits only (Cata's 0x08000000 has no meaning here). AllowableRaces 0: all races (the Earthen Ring and the red
-- dragonflight are neutral).
--
-- Undo: 11_quests_revert.sql.
-- =====================================================================

-- ---------------------------------------------------------------------
-- Kill credit entries (Cata 51182 / 51184): never spawned, only counted
-- ---------------------------------------------------------------------
DELETE FROM `creature_template` WHERE `entry` IN (51182, 51184);
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `faction`, `unit_class`, `type`, `unit_flags`, `flags_extra`, `VerifiedBuild`) VALUES
(51182, 'Trogg Dweller Credit', 1, 1, 35, 1, 10, 33554432, 128, 15595),
(51184, 'Twilight Minion Credit', 1, 1, 35, 1, 10, 33554432, 128, 15595);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (51182, 51184);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(51182, 0, 11686, 1, 1, 15595),
(51184, 0, 11686, 1, 1, 15595);

-- Trogg Dweller (normal / heroic) -> 51182
UPDATE `creature_template` SET `KillCredit1` = 51182 WHERE `entry` IN (39450, 48509) AND `KillCredit1` = 0;
-- the Twilight's Hammer: Twilight * and Ascended * (normal / heroic) -> 51184
UPDATE `creature_template` SET `KillCredit1` = 51184 WHERE `KillCredit1` = 0 AND `entry` IN (
40167, 48695, -- Twilight Beguiler
40448, 48667, -- Twilight Enforcer
39956, 48666, -- Twilight Enforcer
39890, 48595, -- Twilight Earthshaper
39962, 48597, -- Twilight Stormbreaker
40268, 48744, -- Twilight War-Mage
41073, 48611, -- Twilight Armsmaster
40306, 48610, -- Twilight Armsmaster
40270, 48750, -- Twilight Thundercaller
39870, 48748, -- Twilight Firecatcher
39954, 48669, -- Twilight Shadow Weaver
39873, 48754, -- Twilight Wyrmcaller
40273, 48753, -- Ascended Waterlasher
40272, 48751, -- Ascended Rockbreaker
39414, 48676, -- Ascended Windwalker
39415, 48677); -- Ascended Flameseeker

-- ---------------------------------------------------------------------
-- Items: the missive (quest item, drops for each group member on the quest) and the reward box
-- ---------------------------------------------------------------------
DELETE FROM `item_template` WHERE `entry` IN (66927, 66943);
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `BuyCount`, `BuyPrice`, `SellPrice`, `InventoryType`, `ItemLevel`, `RequiredLevel`, `maxcount`, `stackable`, `bonding`, `description`, `Material`, `minMoneyLoot`, `maxMoneyLoot`, `VerifiedBuild`) VALUES
(66927, 12, 0, -1, 'Missive to Cho''gall', 5567, 1, 2048, 1, 0, 0, 0, 1, 0, 1, 1, 4, 'A scroll detailing numbers and locations of detatchments sent all over the Highlands.', 4, 0, 0, 15595),
(66943, 15, 0, -1, 'Treasures from Grim Batol', 12331, 1, 4, 1, 0, 0, 0, 184, 0, 0, 1, 1, 'Miscellaneous odds and ends rescued from the depths.', 7, 360000, 400000, 15595);

-- Drahga Shadowburner (normal / heroic) drops the missive while the quest is active
DELETE FROM `creature_loot_template` WHERE `Entry` IN (40319, 48784) AND `Item` = 66927;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(40319, 66927, 0, 100, 1, 1, 0, 1, 1, 'Drahga Shadowburner - Missive to Cho''gall'),
(48784, 66927, 0, 100, 1, 1, 0, 1, 1, 'Drahga Shadowburner (heroic) - Missive to Cho''gall');

-- ---------------------------------------------------------------------
-- Quests
-- ---------------------------------------------------------------------
DELETE FROM `quest_template` WHERE `ID` IN (28852, 28853, 28854);
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `Flags`, `RewardItem1`, `RewardAmount1`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardFactionID1`, `RewardFactionValue1`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredItemId1`, `RequiredItemCount1`, `ObjectiveText1`, `ObjectiveText2`, `VerifiedBuild`) VALUES
(28852, 2, -1, 180, 4950, 81, 8, 0, 0, 136, 66943, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Soften them Up',
 'Slay 30 Trogg Dwellers and 15 Twilight''s Hammer minions within Grim Batol.',
 'At last, reinforcements! I''m so glad you''re here. We never imagined just how entrenched the Twilight''s Hammer forces are. And there are so many!$B$BOur drakes were taken in the main hall before they could break through, and the cult holds them still. Until they fly again, the work falls to you.$B$BCut down the troggs and the Twilight''s Hammer minions in the halls ahead. You will definitely want to cut down the enemy numbers before delving deeper into the ruins.',
 '', 'Return to Velastrasza within the entrance to Grim Batol.', 51184, 51182, 15, 30, 0, 0,
 'Twilight''s Hammer Minion slain', 'Trogg Dweller slain', 15595),
(28853, 2, -1, 180, 4950, 81, 8, 376000, 0, 8, 0, 0, 66937, 1, 66936, 1, 66938, 1, 1135, 6, 0, 'Kill the Courier',
 'Kill Drahga Shadowburner and grab his Missive to Cho''gall.',
 'Thank you, $c, for braving the horrors of this dark and terrible place.$B$BThe bowels of Grim Batol are the heart of Cho''gall''s war machine. If we are to stop his machinations throughout the Highlands, we must learn all we can from these depths.$B$BSeek out Drahga Shadowburner within. He is Cho''gall''s runner, the link between here and the Bastion of Twilight. We must learn the secrets he carries.',
 '', 'Deliver the missive to Farseer Tooranu within the entrance to Grim Batol.', 0, 0, 0, 0, 66927, 1,
 '', '', 15595),
(28854, 2, -1, 180, 4950, 81, 8, 376000, 0, 136, 0, 0, 66934, 1, 66935, 1, 66933, 1, 0, 0, 0, 'Closing a Dark Chapter',
 'Slay Erudax, the Duke of Below.',
 'This terrible place was Alexstrasza''s nightmare. During what mortals call the second war, she was chained in the depths below, her tormented offspring forced to serve the demon-corrupted Horde.$B$BAlexstrasza may be free, but the beast known as Erudax still corrupts her offspring below.$B$B<Baleflame''s body tenses in anger.>$B$BDestroy him, $c. Crush him that we may end these horrors once and for all!',
 '', 'Return to Baleflame within the entrance to Grim Batol.', 40484, 0, 1, 0, 0, 0,
 '', '', 15595);

DELETE FROM `quest_details` WHERE `ID` IN (28852, 28853, 28854);
INSERT INTO `quest_details` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `VerifiedBuild`) VALUES
(28852, 5, 1, 0, 0, 0, 0, 0, 0, 15595),
(28853, 273, 1, 0, 0, 0, 0, 0, 0, 15595),
(28854, 1, 5, 0, 0, 0, 0, 0, 0, 15595);

DELETE FROM `quest_request_items` WHERE `ID` IN (28852, 28853, 28854);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`, `VerifiedBuild`) VALUES
(28852, 0, 6, 'How goes the fight in the halls, $c? Are their numbers thinning?', 15595),
(28853, 0, 0, 'What have you discovered, $c?', 15595),
(28854, 0, 6, 'What of Erudax, $c?', 15595);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (28852, 28853, 28854);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(28852, 1, 0, 0, 0, 0, 0, 0, 0, 'Their lines are breaking, $N. Every cultist you cut down is one less standing between us and our captive kin.$B$BTake these spoils from the halls. You have earned them.', 15595),
(28853, 1, 0, 0, 0, 0, 0, 0, 0, '<Tooranu looks over the documents you discovered.>$B$BIt''s all here, $N. Details of how the cult is tearing up the Highlands, who they''ve sent, where they are, and what they plan to do. Invaluable.$B$BI shall distribute this knowledge to the rest of the Earthen Ring at once. Thank you, friend.', 15595),
(28854, 1, 0, 0, 0, 0, 0, 0, 0, 'So it is done.$B$BWould that I could bring this entire mountain down upon itself, I would.', 15595);

DELETE FROM `creature_queststarter` WHERE `quest` IN (28852, 28853, 28854);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(50390, 28852),
(50385, 28853),
(50387, 28854);

DELETE FROM `creature_questender` WHERE `quest` IN (28852, 28853, 28854);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(50390, 28852),
(50385, 28853),
(50387, 28854);

UPDATE `version` SET `cache_id` = `cache_id` + 1;
