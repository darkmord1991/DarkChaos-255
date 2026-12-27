-- Quests and achievements of the class pets out in the world (class pet expansion, stage 8): the Beast Handler
-- of the Sundered Wilds (map 750) with four hunter quests, and the achievements for tamed beasts.
-- Written by tools/pets/gen_pet_zone.py.
-- Database: acore_world. Run it after 02 to 07 of this folder, while the server is stopped, and before the server
-- program with this stage starts: that one needs the table dc_pet_quests. If 06_pet_abilities.sql is run again later,
-- run this one again after it, or Palewind loses its signature.
-- The achievements 11007-11016, their criteria 63710-63808 and the titles 136, 266 must be
-- in the server's Achievement.dbc, Achievement_Criteria.dbc and CharTitles.dbc. What is missing there is left out, with
-- a line in the log.

CREATE TABLE IF NOT EXISTS `dc_pet_quests` (
  `quest` INT UNSIGNED NOT NULL COMMENT 'quest_template.ID, the credit is its first objective',
  `goal` TINYINT UNSIGNED NOT NULL COMMENT '1 favorite food, 2 bond level, 3 kinds of beasts from a map, 4 lure',
  `value` INT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'by goal: nothing, the level, the map, the lure (gameobject)',
  `beast` INT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'goal 4: the creature that comes to the lure',
  `comment` VARCHAR(255) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '',
  PRIMARY KEY (`quest`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='DarkChaos: what hunter quests ask for';

DELETE FROM `dc_pet_quests` WHERE `quest` IN (305005, 305010, 305011, 305012, 305013);
INSERT INTO `dc_pet_quests` (`quest`, `goal`, `value`, `beast`, `comment`) VALUES
(305010, 1, 0, 0, 'The Way to Its Heart: Pet fed with its favorite food'),
(305011, 2, 3, 0, 'Through Thick and Thin: Bond level 3 reached'),
(305012, 3, 750, 0, 'Three of a Different Kind: Kinds of beasts from the Sundered Wilds'),
(305013, 4, 880000, 880005, 'The White One: Palewind tamed');

-- What a player gets credit for. These creatures stand nowhere.
DELETE FROM `creature_template` WHERE `entry` BETWEEN 880035 AND 880038 OR `entry` BETWEEN 880061 AND 880199;
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `BaseAttackTime`,
  `RangeAttackTime`, `unit_class`, `unit_flags`, `type`, `flags_extra`) VALUES
(880035, 'Credit: favorite food', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880036, 'Credit: bond level 3', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880037, 'Credit: beast of the Sundered Wilds', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880038, 'Credit: Palewind tamed', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880061, 'Credit: Alpha', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880062, 'Credit: Elder', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880063, 'Credit: Runt', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880071, 'Credit: Call of the Alpha', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880072, 'Credit: Crimson Talons', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880073, 'Credit: Stormcry', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880074, 'Credit: Living Bulwark', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880075, 'Credit: Silken Snare', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880076, 'Credit: King''s Venom', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880077, 'Credit: Earthbreaker', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880078, 'Credit: Bonecrusher', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880079, 'Credit: Primal Fury', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880101, 'Credit: Wolf', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880102, 'Credit: Cat', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880103, 'Credit: Spider', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880104, 'Credit: Bear', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880105, 'Credit: Boar', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880106, 'Credit: Crocolisk', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880107, 'Credit: Carrion Bird', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880108, 'Credit: Crab', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880109, 'Credit: Gorilla', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880111, 'Credit: Raptor', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880112, 'Credit: Tallstrider', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880120, 'Credit: Scorpid', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880121, 'Credit: Turtle', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880124, 'Credit: Bat', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880125, 'Credit: Hyena', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880126, 'Credit: Bird of Prey', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880135, 'Credit: Serpent', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880137, 'Credit: Moth', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880144, 'Credit: Wasp', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880150, 'Credit: Fox', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880152, 'Credit: Dog', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128);

DELETE FROM `creature_template_model` WHERE `CreatureID` BETWEEN 880035 AND 880038 OR `CreatureID` BETWEEN 880061 AND 880199;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(880035, 0, 11686, 1, 1),
(880036, 0, 11686, 1, 1),
(880037, 0, 11686, 1, 1),
(880038, 0, 11686, 1, 1),
(880061, 0, 11686, 1, 1),
(880062, 0, 11686, 1, 1),
(880063, 0, 11686, 1, 1),
(880071, 0, 11686, 1, 1),
(880072, 0, 11686, 1, 1),
(880073, 0, 11686, 1, 1),
(880074, 0, 11686, 1, 1),
(880075, 0, 11686, 1, 1),
(880076, 0, 11686, 1, 1),
(880077, 0, 11686, 1, 1),
(880078, 0, 11686, 1, 1),
(880079, 0, 11686, 1, 1),
(880101, 0, 11686, 1, 1),
(880102, 0, 11686, 1, 1),
(880103, 0, 11686, 1, 1),
(880104, 0, 11686, 1, 1),
(880105, 0, 11686, 1, 1),
(880106, 0, 11686, 1, 1),
(880107, 0, 11686, 1, 1),
(880108, 0, 11686, 1, 1),
(880109, 0, 11686, 1, 1),
(880111, 0, 11686, 1, 1),
(880112, 0, 11686, 1, 1),
(880120, 0, 11686, 1, 1),
(880121, 0, 11686, 1, 1),
(880124, 0, 11686, 1, 1),
(880125, 0, 11686, 1, 1),
(880126, 0, 11686, 1, 1),
(880135, 0, 11686, 1, 1),
(880137, 0, 11686, 1, 1),
(880144, 0, 11686, 1, 1),
(880150, 0, 11686, 1, 1),
(880152, 0, 11686, 1, 1);

-- The Beast Handler of Nighthaven: quests, stable, tonics
DELETE FROM `creature_template` WHERE `entry` = 880004;
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`,
  `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `type`, `HealthModifier`, `flags_extra`,
  `ScriptName`) VALUES
(880004, 'Tahla Dawnrunner', 'Beast Handler', 80, 80, 2, 35, 4194435, 2000, 2000, 1, 2, 7, 5, 2,
  'npc_dc_beast_handler');

-- Comes to the lure, for one hunter alone. Neutral, rare, no loot; the script gives it the level of the hunter.
DELETE FROM `creature_template` WHERE `entry` = 880005;
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `rank`, `BaseAttackTime`,
  `RangeAttackTime`, `unit_class`, `family`, `type`, `type_flags`, `HealthModifier`, `ScriptName`) VALUES
(880005, 'Palewind', 80, 80, 2, 7, 4, 2000, 2000, 1, 57, 1, 1, 3, 'npc_dc_pet_lured_beast');

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (880004, 880005);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(880004, 0, 2112, 1, 1),
(880005, 0, 509003, 1, 1);

DELETE FROM `dc_pet_signatures` WHERE `creature` = 880005;
INSERT INTO `dc_pet_signatures` (`creature`, `spell`, `comment`) VALUES
(880005, 970453, 'Palewind: Stormcry');

DELETE FROM `npc_vendor` WHERE `entry` = 880004;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(880004, 0, 910000, 0, 0, 0);

DELETE FROM `creature` WHERE `id` = 880004 AND `guid` = 9050017;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`,
  `position_z`, `orientation`, `spawntimesecs`, `curhealth`, `Comment`) VALUES
(9050017, 880004, 750, 4928, 4928, 1, 1, 7810, -2443, 488.31, 1.02, 60, 1, 'Nighthaven, Moonglade: Beast Handler');

-- The lure. Data1 is the quest, and flag 4 of the addon row says that only players who have it can click the basket.
DELETE FROM `gameobject_template` WHERE `entry` = 880000;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `Data1`, `ScriptName`) VALUES
(880000, 10, 5993, 'Tahla''s Basket', 1.2, 305013, 'go_dc_pet_lure');

DELETE FROM `gameobject_template_addon` WHERE `entry` = 880000;
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES
(880000, 0, 4);

DELETE FROM `gameobject` WHERE `id` = 880000 AND `guid` = 9050000;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`,
  `position_z`, `orientation`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(9050000, 880000, 750, 4928, 4928, 1, 1, 7573, -2399, 454.38, 1.3, 0.605186, 0.796084, 60, 100, 1,
  'Moonglade, western shore of the lake: lure of the hunter quest');

DELETE FROM `dc_teleporter` WHERE `id` = 2250;
INSERT INTO `dc_teleporter` (`id`, `parent`, `type`, `faction`, `security_level`, `comment`, `icon`, `name`, `map`,
  `x`, `y`, `z`, `o`) VALUES
(2250, 410, 2, -1, 0, 'beside the Beast Handler', 2, 'Nighthaven, Moonglade (Beast Handler, 80+)', 750,
  7815.5, -2434, 487.75, 4.16);

-- Flags 64: they can be done in a raid group as well
DELETE FROM `quest_template` WHERE `ID` IN (305005, 305010, 305011, 305012, 305013);
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `Flags`,
  `RewardXPDifficulty`, `RewardMoney`, `RewardItem1`, `RewardAmount1`, `RewardTitle`, `LogTitle`, `LogDescription`,
  `QuestDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `ObjectiveText1`) VALUES
(305005, 2, -1, 80, 5019, 64, 3, 0, 0, 0, 0, 'Something Rare',
  'Talk to Tahla Dawnrunner in Nighthaven, in the Moonglade of the Sundered Wilds.',
  'You know your own pet by now, $N. What about one that nobody has ever tamed?$B$BTahla Dawnrunner is after such a beast in Moonglade. White as the moon, and gone as soon as somebody comes close. Most people think that Tahla has been out in the woods for too long.$B$BThe Teleporter brings you to Nighthaven. Ask for the Sundered Wilds. And tell Tahla that I believe every word.',
  'Return to Tahla Dawnrunner in Nighthaven, in Moonglade.', 0, 0, ''),
(305010, 2, -1, 80, 4928, 64, 3, 50000, 0, 0, 0, 'The Way to Its Heart',
  'Feed your pet its favorite food, then talk to Tahla Dawnrunner in Nighthaven.',
  'A hungry beast eats what it gets. That says nothing about the two of you. But there is one dish it would walk through a snowstorm for. Do you know which one?$B$BThe page of your pet, in your character window, tells you. Find some of it and use Feed Pet. And watch its face.',
  'Return to Tahla Dawnrunner in Nighthaven, in Moonglade.', 880035, 1, 'Pet fed with its favorite food'),
(305011, 2, -1, 80, 4928, 64, 3, 50000, 910000, 1, 0, 'Through Thick and Thin',
  'Reach bond level 3 with a pet, then talk to Tahla Dawnrunner in Nighthaven.',
  'Food is the easy part. The rest takes time, and there is no way around that.$B$BFight at its side. Look after it when it is hurt. At the third level of your bond, a pet shows you a side of it that you have not seen before: a second quirk, and not always the one you would have picked.$B$BCome back when you know what it is.',
  'Return to Tahla Dawnrunner in Nighthaven, in Moonglade.', 880036, 1, 'Bond level 3 reached'),
(305012, 2, -1, 80, 4928, 64, 3, 50000, 0, 0, 0, 'Three of a Different Kind',
  'Own three different kinds of beasts that you have tamed in the Sundered Wilds, then talk to Tahla Dawnrunner in Nighthaven.',
  'The Sundered Wilds are full of beasts. Bears and owls in Winterspring, wolves in Felwood, turtles in Azshara, crabs along the coast of Darkshore, spiders in Ashenvale. Every one of them knows something that the others do not.$B$BI want you to have three from these lands, each of another kind. The ones that you have tamed here before count as well, as long as you still have them.$B$BThere is only room for one at your side. Leave the others with me. My stable has fifty places, too.',
  'Return to Tahla Dawnrunner in Nighthaven, in Moonglade.', 880037, 3, 'Kinds of beasts from the Sundered Wilds'),
(305013, 2, -1, 80, 4928, 64, 5, 150000, 910000, 2, 136, 'The White One',
  'Leave your pet in a stable, open Tahla''s Basket on the western shore of Lake Elune''ara and tame Palewind.',
  'I call it Palewind. A wilderling, half wolf and half wind, a very long way from home. In all these weeks it has not let me come closer than fifty steps.$B$BThere is a basket on the western shore of the lake, close to the small bridge, with silverfin in it. Open the basket, step back and wait. It will come for you and for nobody else.$B$BLeave your own pet with me first, or you cannot tame another. And do not hurt it. At the end of its strength it slips away, and you have to open the basket once more.',
  'Return to Tahla Dawnrunner in Nighthaven, in Moonglade.', 880038, 1, 'Palewind tamed');

-- The first one only shows the way to the second, and is not offered any more once a hunter has that one
DELETE FROM `quest_template_addon` WHERE `ID` IN (305005, 305010, 305011, 305012, 305013);
INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`, `PrevQuestID`, `BreadcrumbForQuestId`) VALUES
(305005, 4, 305003, 305010),
(305010, 4, 0, 0),
(305011, 4, 305010, 0),
(305012, 4, 305011, 0),
(305013, 4, 305012, 0);

DELETE FROM `quest_request_items` WHERE `ID` IN (305005, 305010, 305011, 305012, 305013);
INSERT INTO `quest_request_items` (`ID`, `CompletionText`) VALUES
(305005, 'You have come a long way.'),
(305010, 'Was that really its favorite? And if it has just had some, give it something else in between. Nobody wants the same dish twice in a row.'),
(305011, 'Not yet. It trusts you, but it still keeps something to itself.'),
(305012, 'Three kinds, and all of them from the Sundered Wilds. Two bears are still one kind.'),
(305013, 'Have you been at the basket? South of here, on the western shore, close to the small bridge.');

DELETE FROM `quest_offer_reward` WHERE `ID` IN (305005, 305010, 305011, 305012, 305013);
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`) VALUES
(305005, 'Haro sends you? Then Haro thinks that you are patient, and not many are.$B$BThe white one is real. But it does not go to anybody who walks up to it. It watches from the trees how people treat the beasts they have already. So this is where we start.'),
(305010, 'I saw that from here. So did somebody else, I think. There was something white between the trees.'),
(305011, 'Now you know each other. A tonic for the next one, should you want to begin again from the start. I would not give it to this one.'),
(305012, 'Three that would never have shared a meadow, and all three came along with you.$B$BYou are ready. And I think it knows that, too.'),
(305013, 'Look at that. Fifty steps, for weeks, and with you it walks right into the village.$B$BTake good care of it. There is a storm in that voice, you will hear it soon enough. And Haro will be unbearable about this.');

DELETE FROM `creature_queststarter` WHERE `quest` IN (305005, 305010, 305011, 305012, 305013);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(880000, 305005),
(880004, 305010),
(880004, 305011),
(880004, 305012),
(880004, 305013);

DELETE FROM `creature_questender` WHERE `quest` IN (305005, 305010, 305011, 305012, 305013);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(880004, 305005),
(880004, 305010),
(880004, 305011),
(880004, 305012),
(880004, 305013);

DELETE FROM `quest_poi` WHERE `QuestID` IN (305005, 305010, 305011, 305012, 305013);
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`,
  `Flags`) VALUES
(305005, 0, -1, 750, 1258, 0, 0, 1),
(305010, 0, -1, 750, 1258, 0, 0, 1),
(305011, 0, -1, 750, 1258, 0, 0, 1),
(305012, 0, -1, 750, 1258, 0, 0, 1),
(305013, 0, -1, 750, 1258, 0, 0, 1),
(305013, 1, 0, 750, 1258, 0, 0, 3);

DELETE FROM `quest_poi_points` WHERE `QuestID` IN (305005, 305010, 305011, 305012, 305013);
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`) VALUES
(305005, 0, 0, 7810, -2443),
(305010, 0, 0, 7810, -2443),
(305011, 0, 0, 7810, -2443),
(305012, 0, 0, 7810, -2443),
(305013, 0, 0, 7810, -2443),
(305013, 1, 0, 7573, -2399);

DELETE FROM `achievement_reward` WHERE `ID` BETWEEN 11007 AND 11016;
INSERT INTO `achievement_reward` (`ID`, `TitleA`, `TitleH`, `ItemID`, `Sender`, `Subject`, `Body`) VALUES
(11007, 0, 0, 910000, 880004, 'One of every kind', 'One of every kind that lives in Azshara Crater, and you brought them all home. Take this for the one that still does not listen.'),
(11008, 0, 0, 910000, 880004, 'One of every kind', 'One of every kind that lives in the Sundered Wilds, and you brought them all home. Take this for the one that still does not listen.'),
(11009, 0, 0, 910000, 880004, 'One of every kind', 'One of every kind that lives in the Fallen Kingdom, and you brought them all home. Take this for the one that still does not listen.'),
(11010, 0, 0, 910000, 880004, 'One of every kind', 'One of every kind that lives in Uldum, and you brought them all home. Take this for the one that still does not listen.'),
(11011, 0, 0, 910000, 880004, 'One of every kind', 'One of every kind that lives in the Twilight Highlands, and you brought them all home. Take this for the one that still does not listen.'),
(11012, 0, 0, 910000, 880004, 'One of every kind', 'One of every kind that lives in Pandaria, and you brought them all home. Take this for the one that still does not listen.'),
(11013, 0, 0, 910000, 880004, 'One of every kind', 'One of every kind that lives in the Broken Isles, and you brought them all home. Take this for the one that still does not listen.'),
(11014, 0, 0, 910000, 880004, 'Large, larger, small', 'An Alpha, an Elder and a Runt! People walk past them all day and see just another beast. You looked twice. Here is something for the next one.'),
(11015, 0, 0, 910000, 880004, 'Nine voices', 'Nine rare beasts, nine things that only they can do, and you have seen them all from close up. I have heard of nobody else who did.'),
(11016, 266, 266, 0, 0, '', '');

-- Type 20: only on this map. Without a row here the server counts none of them.
DELETE FROM `achievement_criteria_data` WHERE `criteria_id` BETWEEN 63710 AND 63808;
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(63710, 20, 37, 0, ''),
(63711, 20, 37, 0, ''),
(63712, 20, 37, 0, ''),
(63713, 20, 37, 0, ''),
(63714, 20, 37, 0, ''),
(63715, 20, 750, 0, ''),
(63716, 20, 750, 0, ''),
(63717, 20, 750, 0, ''),
(63718, 20, 750, 0, ''),
(63719, 20, 750, 0, ''),
(63720, 20, 750, 0, ''),
(63721, 20, 750, 0, ''),
(63722, 20, 750, 0, ''),
(63723, 20, 750, 0, ''),
(63724, 20, 751, 0, ''),
(63725, 20, 751, 0, ''),
(63726, 20, 751, 0, ''),
(63727, 20, 751, 0, ''),
(63728, 20, 751, 0, ''),
(63729, 20, 751, 0, ''),
(63730, 20, 751, 0, ''),
(63731, 20, 751, 0, ''),
(63732, 20, 751, 0, ''),
(63733, 20, 751, 0, ''),
(63734, 20, 751, 0, ''),
(63735, 20, 751, 0, ''),
(63736, 20, 751, 0, ''),
(63737, 20, 752, 0, ''),
(63738, 20, 752, 0, ''),
(63739, 20, 752, 0, ''),
(63740, 20, 752, 0, ''),
(63741, 20, 752, 0, ''),
(63742, 20, 752, 0, ''),
(63743, 20, 752, 0, ''),
(63744, 20, 752, 0, ''),
(63745, 20, 752, 0, ''),
(63746, 20, 752, 0, ''),
(63747, 20, 752, 0, ''),
(63748, 20, 752, 0, ''),
(63749, 20, 753, 0, ''),
(63750, 20, 753, 0, ''),
(63751, 20, 753, 0, ''),
(63752, 20, 753, 0, ''),
(63753, 20, 753, 0, ''),
(63754, 20, 753, 0, ''),
(63755, 20, 753, 0, ''),
(63756, 20, 753, 0, ''),
(63757, 20, 753, 0, ''),
(63758, 20, 753, 0, ''),
(63759, 20, 753, 0, ''),
(63760, 20, 753, 0, ''),
(63761, 20, 870, 0, ''),
(63762, 20, 870, 0, ''),
(63763, 20, 870, 0, ''),
(63764, 20, 870, 0, ''),
(63765, 20, 870, 0, ''),
(63766, 20, 870, 0, ''),
(63767, 20, 870, 0, ''),
(63768, 20, 870, 0, ''),
(63769, 20, 870, 0, ''),
(63770, 20, 870, 0, ''),
(63771, 20, 870, 0, ''),
(63772, 20, 870, 0, ''),
(63773, 20, 870, 0, ''),
(63774, 20, 870, 0, ''),
(63775, 20, 1220, 0, ''),
(63776, 20, 1220, 0, ''),
(63777, 20, 1220, 0, ''),
(63778, 20, 1220, 0, ''),
(63779, 20, 1220, 0, ''),
(63780, 20, 1220, 0, ''),
(63781, 20, 1220, 0, ''),
(63782, 20, 1220, 0, ''),
(63783, 20, 1220, 0, ''),
(63784, 20, 1220, 0, ''),
(63785, 20, 1220, 0, ''),
(63786, 20, 1220, 0, ''),
(63787, 20, 1220, 0, ''),
(63788, 20, 1220, 0, ''),
(63789, 20, 1220, 0, ''),
(63790, 0, 0, 0, ''),
(63791, 0, 0, 0, ''),
(63792, 0, 0, 0, ''),
(63793, 0, 0, 0, ''),
(63794, 0, 0, 0, ''),
(63795, 0, 0, 0, ''),
(63796, 0, 0, 0, ''),
(63797, 0, 0, 0, ''),
(63798, 0, 0, 0, ''),
(63799, 0, 0, 0, ''),
(63800, 0, 0, 0, ''),
(63801, 0, 0, 0, '');
