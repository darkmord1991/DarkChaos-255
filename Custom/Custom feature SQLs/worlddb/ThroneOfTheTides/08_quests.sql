-- Throne of the Tides (map 643): the quests of Captain Taylor and Legionnaire Nazgrim inside
--
--   28834 / 28833 Rescue the Earthspeaker!   free Erunak Stonespeaker (Mindbender Ghur'sha dies), he himself takes the quest
--   28836 / 28843 Sins of the Sea Witch      kill Lady Naz'jar
-- Captain Taylor (50270) has the first number of each pair for the Alliance, Legionnaire Nazgrim (50272) the second for the Horde. As in
-- Grim Batol: level of the player, from level 170 on, no quest before or behind, so nothing can hide them; the quest master of the
-- server (700100) has them too. In Cataclysm quests of Vashj'ir lead here; that zone does not exist on this server, so nothing starts there.
-- The six rewards were shells without item level: made for level 165 like the normal loot. Rewards and texts: cata_world, one text nelt_world.
-- Dropped, because 3.3.5 does not know them: bonus money, portraits, sounds.
-- Written by tools/tott_world_make_sql.py: change the tools, not this file.

-- The six rewards
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 393708, `SellPrice` = 78741, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 4, `stat_value1` = 314, `stat_type2` = 7, `stat_value2` = 471, `stat_type3` = 32, `stat_value3` = 209, `stat_type4` = 36, `stat_value4` = 209, `armor` = 3968, `MaxDurability` = 55, `delay` = 0 WHERE `entry` = 65654;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 673560, `SellPrice` = 134712, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 3, `stat_value1` = 480, `stat_type2` = 7, `stat_value2` = 722, `stat_type3` = 32, `stat_value3` = 321, `stat_type4` = 36, `stat_value4` = 321, `armor` = 4581, `MaxDurability` = 105, `delay` = 0 WHERE `entry` = 65655;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 213737, `SellPrice` = 53434, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 5, `stat_value1` = 313, `stat_type2` = 7, `stat_value2` = 470, `stat_type3` = 6, `stat_value3` = 210, `stat_type4` = 32, `stat_value4` = 210, `delay` = 0 WHERE `entry` = 65656;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 452283, `SellPrice` = 90456, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 5, `stat_value1` = 485, `stat_type2` = 7, `stat_value2` = 729, `stat_type3` = 36, `stat_value3` = 348, `stat_type4` = 32, `stat_value4` = 283, `armor` = 3072, `MaxDurability` = 100, `delay` = 0 WHERE `entry` = 65657;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 349275, `SellPrice` = 69855, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 5, `stat_value1` = 314, `stat_type2` = 7, `stat_value2` = 471, `stat_type3` = 6, `stat_value3` = 209, `stat_type4` = 36, `stat_value4` = 209, `armor` = 2945, `MaxDurability` = 50, `delay` = 0 WHERE `entry` = 65658;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 528534, `SellPrice` = 105706, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 3, `stat_value1` = 485, `stat_type2` = 7, `stat_value2` = 729, `stat_type3` = 32, `stat_value3` = 283, `stat_type4` = 36, `stat_value4` = 348, `armor` = 3837, `MaxDurability` = 120, `delay` = 0 WHERE `entry` = 65659;

-- AllowableRaces: all races of one side, the added ones too
DELETE FROM `quest_template` WHERE `ID` IN (28833, 28834, 28836, 28843);
INSERT INTO `quest_template` (`ID`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `RewardXPDifficulty`, `RewardMoney`, `Flags`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `ObjectiveText1`, `VerifiedBuild`) VALUES
(28833, -1, 170, 4738, 81, 8, 328000, 136, 65656, 1, 65655, 1, 65654, 1, 1237320626, 'Rescue the Earthspeaker!', 'Rescue Erunak Stonespeaker.', 'Good! You''ve brought allies.$B$BYou must hurry if we are to rescue Erunak.$B$BFight your way through Neptulon''s halls. Find the shaman and free him from these worms... if he still lives.$B$BDon''t worry about them coming up from behind you. Nothing''s making it past me!', 'Speak to Erunak Stonespeaker in the Throne of the Tides.', 40788, 1, 'Erunak Stonespeaker Rescued', 15595),
(28834, -1, 170, 4738, 81, 8, 328000, 136, 65656, 1, 65655, 1, 65654, 1, 908069965, 'Rescue the Earthspeaker!', 'Rescue Erunak Stonespeaker.', 'Good! You''ve brought allies.$B$BYou must hurry if we are to rescue Erunak.$B$BGo now. Fight your way through Neptulon''s halls. Find the shaman and free him from these worms... if he still lives.$B$BDon''t worry about them coming up from behind you. I''ll see that nothing makes it past me!', 'Speak to Erunak Stonespeaker in the Throne of the Tides.', 40788, 1, 'Erunak Stonespeaker Rescued', 15595),
(28836, -1, 170, 4738, 81, 8, 328000, 136, 65657, 1, 65659, 1, 65658, 1, 908069965, 'Sins of the Sea Witch', 'Slay Lady Naz''jar in the Throne of Tides.', 'That vile worm has earned a thousand deaths!$B$BIt won''t be easy. She and her minions are firmly entrenched in this place, but she''s bound to be exhausted from her fight with Neptulon.$B$BNow is the time to strike! We won''t have another opportunity like this.$B$BRun her through, $n!', 'Speak to Captain Taylor in the Throne of the Tides.', 40586, 1, 'Lady Naz''jar Slain', 15595),
(28843, -1, 170, 4738, 81, 8, 328000, 136, 65657, 1, 65659, 1, 65658, 1, 1237320626, 'Sins of the Sea Witch', 'Legionnaire Nazgrim wants you to slay Lady Naz''jar.', 'Naz''jar! She''s the one responsible for this mess.$B$BShe''s in here somewhere, $n. She must be exhausted after that fight with Neptulon.$B$BNow is the time to strike! We won''t have another opportunity like this.$B$BI''ll handle anything that tries to aid her from this direction.$B$BFind her, $n, and run her through!', 'Speak to Legionnaire Nazgrim at the Throne of Tides.', 40586, 1, '', 15595);

DELETE FROM `quest_details` WHERE `ID` IN (28833, 28834, 28836, 28843);
INSERT INTO `quest_details` (`ID`, `Emote1`, `VerifiedBuild`) VALUES
(28833, 1, 0), (28834, 1, 0), (28836, 1, 0), (28843, 1, 0);

-- Cataclysm has no words here; without them the window of an unfinished quest is empty. Ours.
DELETE FROM `quest_request_items` WHERE `ID` IN (28833, 28834, 28836, 28843);
INSERT INTO `quest_request_items` (`ID`, `CompletionText`, `VerifiedBuild`) VALUES
(28833, 'Erunak is still in there somewhere, held by those worms. Hurry, $n!', 0),
(28834, 'Erunak is still in there somewhere, held by those worms. Hurry, $n!', 0),
(28836, 'Does the sea witch still draw breath, $n?', 0),
(28843, 'Does Naz''jar still draw breath, $n?', 0);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (28833, 28834, 28836, 28843);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `RewardText`, `VerifiedBuild`) VALUES
(28833, 1, 'What is this? You... rescuing me?$B$B<Erunak smiles at you.>$B$BThis will take some getting used to.', 15595),
(28834, 1, 'What is this? You... rescuing me?$B$B<Erunak smiles at you.>$B$BThis will take some getting used to.', 15595),
(28836, 1, 'Well done, $n!$B$BKnow that without your aid, things would be far different here.$B$BNot only would I be long dead, but the naga and their allies would have free reign over the sea.$B$BThe king himself shall hear of your heroism in this realm.', 15595),
(28843, 1, 'Hellscream shall know of your deeds here, $n.$B$BWithout you, things here would be far worse.$B$BLok''tar ogar, my friend!', 15595);

DELETE FROM `creature_queststarter` WHERE `quest` IN (28833, 28834, 28836, 28843);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(50270, 28834), (50270, 28836), (50272, 28833), (50272, 28843), (700100, 28833), (700100, 28834), (700100, 28836), (700100, 28843);

DELETE FROM `creature_questender` WHERE `quest` IN (28833, 28834, 28836, 28843);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(40825, 28833), (40825, 28834), (50270, 28836), (50272, 28843), (700100, 28833), (700100, 28834), (700100, 28836), (700100, 28843);

DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 643;
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`) VALUES
(28833, 643), (28834, 643), (28836, 643), (28843, 643);

UPDATE `version` SET `cache_id` = `cache_id` + 1;
