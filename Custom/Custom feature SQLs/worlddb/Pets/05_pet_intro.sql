-- The introduction line of the class pets and their achievements (class pet expansion, stage 5).
-- Written by tools/pets/gen_pet_intro.py.
-- Database: acore_world. Run it after 02_pet_identity.sql (the Beast Handler), while the server is stopped. Not before the
-- server program with this stage is in use: an older one offers the quests and gives nobody credit for them.
-- The achievements 11003, 11004, 11005, 11006, their criteria 63700-63706 and the titles 162, 265 must be in the
-- server's Achievement.dbc, Achievement_Criteria.dbc and CharTitles.dbc. What is missing there is left out, with a line in
-- the log.
-- To stop the offer when somebody enters the Jade Forest: enabled = 0 in dc_quest_auto_offer.

-- What a player gets credit for. These creatures stand nowhere.
DELETE FROM `creature_template` WHERE `entry` IN (880030, 880031, 880032, 880033, 880034, 880041, 880042, 880043, 880044, 880045, 880046, 880049);
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `BaseAttackTime`,
  `RangeAttackTime`, `unit_class`, `unit_flags`, `type`, `flags_extra`) VALUES
(880030, 'Credit: pet shown to the Beast Handler', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880031, 'Credit: pet fed', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880032, 'Credit: pet put into the stable', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880033, 'Credit: favorite called', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880034, 'Credit: bond level 2', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880041, 'Credit: food, meat', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880042, 'Credit: food, fish', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880043, 'Credit: food, cheese', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880044, 'Credit: food, bread', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880045, 'Credit: food, fungus', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880046, 'Credit: food, fruit', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880049, 'Credit: favorite food', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (880030, 880031, 880032, 880033, 880034, 880041, 880042, 880043, 880044, 880045, 880046, 880049);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(880030, 0, 11686, 1, 1),
(880031, 0, 11686, 1, 1),
(880032, 0, 11686, 1, 1),
(880033, 0, 11686, 1, 1),
(880034, 0, 11686, 1, 1),
(880041, 0, 11686, 1, 1),
(880042, 0, 11686, 1, 1),
(880043, 0, 11686, 1, 1),
(880044, 0, 11686, 1, 1),
(880045, 0, 11686, 1, 1),
(880046, 0, 11686, 1, 1),
(880049, 0, 11686, 1, 1);

-- Flags 64: they can be done in a raid group as well
DELETE FROM `quest_template` WHERE `ID` BETWEEN 305000 AND 305004;
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `Flags`,
  `RewardXPDifficulty`, `RewardMoney`, `RewardItem1`, `RewardAmount1`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`,
  `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`,
  `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `RewardChoiceItemID5`, `RewardChoiceItemQuantity5`,
  `RewardChoiceItemID6`, `RewardChoiceItemQuantity6`, `RewardTitle`, `LogTitle`, `LogDescription`, `QuestDescription`,
  `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `ObjectiveText1`) VALUES
(305000, 2, -1, 80, 5019, 64, 3, 50000, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  'A Bond Worth Keeping',
  'Bring your pet to Haro Softpaw at Thunderpaw Refuge in the Jade Forest.',
  'Something follows at your heels, $N, or ought to. Beast, demon, ghoul or living water, I make no difference.$B$BNo two of them are alike. Each has a temperament of its own and a quirk or two, and most people fight beside theirs for years without ever noticing.$B$BVisit me at Thunderpaw Refuge. The Teleporter knows the way, ask for the pet area in the Jade Forest. Bring your pet, let me have a good look at it, and I will tell you who you have been traveling with.',
  'Return to Haro Softpaw at Thunderpaw Refuge in the Jade Forest.', 880030, 1, 'Your pet shown to Haro Softpaw'),
(305001, 2, -1, 80, 5019, 64, 3, 50000, 0, 0,
  35953, 20, 35951, 20, 35952, 20, 35950, 20, 35947, 20, 35948, 20, 0,
  'Fed and Ready',
  'Feed your pet, then talk to Haro Softpaw at Thunderpaw Refuge.',
  'Your pet will fight on an empty stomach, and it will not hold that against you. But a fed one fights better, for a whole hour.$B$BWhat it gets out of a meal depends on the food. Meat makes it hit harder, fish helps it find the weak spots, cheese keeps it healthy, bread and fungus make it tougher, and fruit makes it quick. And each has one favorite, which does it even more good. The page of your pet tells you which.$B$BUse Feed Pet on something it eats. Po Fullbasket sells all six kinds, right over there.',
  'Return to Haro Softpaw at Thunderpaw Refuge in the Jade Forest.', 880031, 1, 'Pet fed'),
(305002, 2, -1, 80, 5019, 64, 3, 50000, 910000, 1,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  'Room for More',
  'Put a pet into the stable at any Stable Master, then talk to Haro Softpaw at Thunderpaw Refuge.',
  'You will meet more beasts worth keeping than can walk beside you. No need to send one away for another.$B$BTalk to Lian Goldenmane, or to any other Stable Master. There is room for fifty pets, and it costs nothing. Put yours in for a moment and see how well it is looked after. You can take it out again right away.',
  'Return to Haro Softpaw at Thunderpaw Refuge in the Jade Forest.', 880032, 1, 'Pet put into the stable'),
(305003, 2, -1, 80, 5019, 64, 3, 50000, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  'Old Friends',
  'Mark a pet in the stable as a favorite and call it, then talk to Haro Softpaw at Thunderpaw Refuge.',
  'Some of them become more than one of fifty. They know your whistle, and they come when they hear it, almost wherever you are.$B$BLeave a pet with the Stable Master, select it in the stable and press Favorite. You may have up to five of them. Then close the stable, walk away and type /dcpets: right-click the one you want at your side. The pet that is with you takes its place in the stable.$B$BThey need some rest between two calls, and they do not come into a fight.',
  'Return to Haro Softpaw at Thunderpaw Refuge in the Jade Forest.', 880033, 1, 'Favorite called'),
(305004, 2, -1, 80, 5019, 64, 3, 50000, 910000, 1,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 162,
  'Stronger Together',
  'Reach bond level 2 with a pet, then talk to Haro Softpaw at Thunderpaw Refuge.',
  'The rest is not up to me. A bond is not taught, it grows.$B$BFight side by side. Every worthy foe counts, a strong one counts for more, and a beast that is well fed by its hunter grows fond of that hunter, too. The page of your pet shows how far you two have come.$B$BCome back when it shows the second level. By then your pet has earned itself a title, and so have you.',
  'Return to Haro Softpaw at Thunderpaw Refuge in the Jade Forest.', 880034, 1, 'Bond level 2 reached');

DELETE FROM `quest_template_addon` WHERE `ID` BETWEEN 305000 AND 305004;
INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`, `PrevQuestID`) VALUES
(305000, 420, 0),
(305001, 4, 305000),
(305002, 4, 305001),
(305003, 4, 305002),
(305004, 420, 305000);

DELETE FROM `quest_request_items` WHERE `ID` BETWEEN 305000 AND 305004;
INSERT INTO `quest_request_items` (`ID`, `CompletionText`) VALUES
(305000, 'Where is it? Call your pet, then talk to me again. I would like to meet it.'),
(305001, 'It still looks hungry to me. Use Feed Pet, then pick some food from your bags.'),
(305002, 'Lian does not bite. Most of the pets do not either.'),
(305003, 'Leave a pet in the stable, select it and press Favorite. Then walk away from the Stable Master, type /dcpets and right-click it.'),
(305004, 'Not yet, but I can see it growing. Keep your pet at your side.');

DELETE FROM `quest_offer_reward` WHERE `ID` BETWEEN 305000 AND 305004;
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`) VALUES
(305000, 'So this is who you are traveling with!$B$BWhat I see in it you can see for yourself: open your character window and choose the page with the pet. There you find its temperament, its quirks, and the bond between the two of you.$B$BThat bond grows with every worthy fight you win together, and it never shrinks. Take good care of each other.'),
(305001, 'Look at it, licking its chops!$B$BHere is some more for the road. Take what your pet likes best.'),
(305002, 'Fifty places, and yours has a warm one.$B$BTake this tonic with you. A pet that drinks it wakes up with another temperament and other quirks, and the old ones are gone for good. If you like yours as it is, keep the bottle closed.'),
(305003, 'There it is! All the way from the stable, and hardly out of breath.'),
(305004, 'I can see it from here. It looks at you before it looks at me.$B$BThere are ten levels in all, and there is something waiting on the way. Go on, you two. And should you ever tire of its moods, here is a bottle for that as well.');

DELETE FROM `creature_queststarter` WHERE `quest` BETWEEN 305000 AND 305004;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(880000, 305000),
(880000, 305001),
(880000, 305002),
(880000, 305003),
(880000, 305004);

DELETE FROM `creature_questender` WHERE `quest` BETWEEN 305000 AND 305004;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(880000, 305000),
(880000, 305001),
(880000, 305002),
(880000, 305003),
(880000, 305004);

DELETE FROM `quest_poi` WHERE `QuestID` BETWEEN 305000 AND 305004;
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`) VALUES
(305000, 0, -1, 745, 1101, 0, 0, 1),
(305000, 1, 0, 745, 1101, 0, 0, 3),
(305001, 0, -1, 745, 1101, 0, 0, 1),
(305002, 0, -1, 745, 1101, 0, 0, 1),
(305002, 1, 0, 745, 1101, 0, 0, 3),
(305003, 0, -1, 745, 1101, 0, 0, 1),
(305004, 0, -1, 745, 1101, 0, 0, 1);

DELETE FROM `quest_poi_points` WHERE `QuestID` BETWEEN 305000 AND 305004;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`) VALUES
(305000, 0, 0, 2213, -1000),
(305000, 1, 0, 2213, -1000),
(305001, 0, 0, 2213, -1000),
(305002, 0, 0, 2213, -1000),
(305002, 1, 0, 2226, -974),
(305003, 0, 0, 2213, -1000),
(305004, 0, 0, 2213, -1000);

-- Only for a pet that stays: a ghoul without Master of Ghouls and an elemental without the glyph go again after a while
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 19 AND `SourceEntry` BETWEEN 305000 AND 305004;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
  `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
  `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(19, 0, 305000, 0, 0, 15, 0, 260, 0, 0, 0, 0, 0, '', 'A Bond Worth Keeping: hunter or warlock'),
(19, 0, 305000, 0, 1, 15, 0, 32, 0, 0, 0, 0, 0, '', 'A Bond Worth Keeping: death knight'),
(19, 0, 305000, 0, 1, 25, 0, 52143, 0, 0, 0, 0, 0, '', 'A Bond Worth Keeping: with Master of Ghouls'),
(19, 0, 305000, 0, 2, 15, 0, 128, 0, 0, 0, 0, 0, '', 'A Bond Worth Keeping: mage'),
(19, 0, 305000, 0, 2, 25, 0, 31687, 0, 0, 0, 0, 0, '', 'A Bond Worth Keeping: with Summon Water Elemental'),
(19, 0, 305000, 0, 2, 1, 0, 70937, 0, 0, 0, 0, 0, '', 'A Bond Worth Keeping: with Glyph of Eternal Water'),
(19, 0, 305004, 0, 0, 15, 0, 260, 0, 0, 0, 0, 0, '', 'Stronger Together: hunter or warlock'),
(19, 0, 305004, 0, 1, 15, 0, 32, 0, 0, 0, 0, 0, '', 'Stronger Together: death knight'),
(19, 0, 305004, 0, 1, 25, 0, 52143, 0, 0, 0, 0, 0, '', 'Stronger Together: with Master of Ghouls'),
(19, 0, 305004, 0, 2, 15, 0, 128, 0, 0, 0, 0, 0, '', 'Stronger Together: mage'),
(19, 0, 305004, 0, 2, 25, 0, 31687, 0, 0, 0, 0, 0, '', 'Stronger Together: with Summon Water Elemental'),
(19, 0, 305004, 0, 2, 1, 0, 70937, 0, 0, 0, 0, 0, '', 'Stronger Together: with Glyph of Eternal Water');

DELETE FROM `dc_quest_auto_offer` WHERE `quest_id` = 305000;
INSERT INTO `dc_quest_auto_offer` (`quest_id`, `zone_id`, `area_id`, `min_level`, `max_level`, `enabled`, `comment`) VALUES
(305000, 5019, 0, 80, 0, 1, 'Jade Forest: the introduction line of the class pets');

DELETE FROM `achievement_reward` WHERE `ID` IN (11003, 11004, 11005, 11006);
INSERT INTO `achievement_reward` (`ID`, `TitleA`, `TitleH`, `ItemID`, `Sender`, `Subject`, `Body`) VALUES
(11003, 0, 0, 910000, 880000, 'Compliments to the cook', 'Meat, fish, cheese, bread, fungus and fruit, and not a crumb left. Your pets are better fed than I am. Have a drink on me. Well, not you.'),
(11004, 0, 0, 910000, 880000, 'Spoiled rotten', 'Fifty times the favorite dish! You know your pets, and they know it. This is for the next one that turns up its nose at supper.'),
(11005, 0, 0, 910000, 880000, 'The two of you', 'Word gets around about the two of you. I do not think you will ever want to use this on that one, so save it for another.'),
(11006, 265, 265, 0, 0, '', '');

-- Without a row here the server counts none of them
DELETE FROM `achievement_criteria_data` WHERE `criteria_id` BETWEEN 63700 AND 63706;
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(63700, 0, 0, 0, ''),
(63701, 0, 0, 0, ''),
(63702, 0, 0, 0, ''),
(63703, 0, 0, 0, ''),
(63704, 0, 0, 0, ''),
(63705, 0, 0, 0, ''),
(63706, 0, 0, 0, '');
