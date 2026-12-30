-- Hunter quests with pets on the other six leveling maps (class pet expansion): a Beast Handler with three quests
-- and a rare beast with a signature of its own on the maps 37, 751, 752, 753, 870 and 1220.
-- Written by tools/pets/gen_pet_zone_chains.py.
-- Database: acore_world. Run it after 10_all_pet_stages.sql (or 08_pet_zone.sql) and the dishes (11 and 23). It works
-- from the next start of the server; no new program, no new DBC files and no new client files are needed.
-- If 06_pet_abilities.sql is run again later, run this one again after it, or the beasts lose their signatures.

DELETE FROM `dc_pet_quests` WHERE `quest` BETWEEN 305020 AND 305072;
INSERT INTO `dc_pet_quests` (`quest`, `goal`, `value`, `beast`, `comment`) VALUES
(305020, 1, 0, 0, 'The Best Seat by the Fire: Pet fed with its favorite food'),
(305021, 3, 37, 0, 'Two Are Company: Kinds of beasts from the Azshara Crater'),
(305022, 4, 880001, 880250, 'The Light on the Slope: Lanternleg tamed'),
(305030, 3, 751, 0, 'What Came Back: Kinds of beasts from the Fallen Kingdom'),
(305031, 2, 4, 0, 'The Ones That Stay: Bond level 4 reached'),
(305032, 4, 880002, 880251, 'Vigil: Vigil tamed'),
(305040, 1, 0, 0, 'A Guest Eats Three Times: Pet fed with its favorite food'),
(305041, 3, 752, 0, 'Four at the River: Kinds of beasts from Uldum'),
(305042, 4, 880003, 880252, 'The Gold That Walked Away: Goldsting tamed'),
(305050, 2, 5, 0, 'A Very Short Life: Bond level 5 reached'),
(305051, 3, 753, 0, 'Small Neighbors: Kinds of beasts from the Highlands and around'),
(305052, 4, 880004, 880253, 'Out of the Twilight: Duskcoil tamed'),
(305060, 3, 870, 0, 'Everybody Walks Through the Valley: Kinds of beasts from Pandaria'),
(305061, 1, 0, 0, 'Which Side of the Bowl: Pet fed with its favorite food'),
(305062, 4, 880005, 880254, 'The Old Lady of the Pond: Old Cinnabar tamed'),
(305070, 3, 1220, 0, 'Guests of the Mountain: Kinds of beasts from the Broken Isles'),
(305071, 2, 6, 0, 'One Breath: Bond level 6 reached'),
(305072, 4, 880006, 880255, 'The Sound of Nothing: Hushwing tamed');

DELETE FROM `creature_template` WHERE `entry` BETWEEN 880240 AND 880279;
-- What a player gets credit for. These creatures stand nowhere, and every quest has its own.
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `BaseAttackTime`,
  `RangeAttackTime`, `unit_class`, `unit_flags`, `type`, `flags_extra`) VALUES
(880260, 'Credit: The Best Seat by the Fire', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880261, 'Credit: Two Are Company', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880262, 'Credit: The Light on the Slope', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880263, 'Credit: What Came Back', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880264, 'Credit: The Ones That Stay', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880265, 'Credit: Vigil', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880266, 'Credit: A Guest Eats Three Times', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880267, 'Credit: Four at the River', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880268, 'Credit: The Gold That Walked Away', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880269, 'Credit: A Very Short Life', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880270, 'Credit: Small Neighbors', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880271, 'Credit: Out of the Twilight', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880272, 'Credit: Everybody Walks Through the Valley', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880273, 'Credit: Which Side of the Bowl', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880274, 'Credit: The Old Lady of the Pond', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880275, 'Credit: Guests of the Mountain', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880276, 'Credit: One Breath', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128),
(880277, 'Credit: The Sound of Nothing', 'Class pets', 1, 1, 35, 2000, 2000, 1, 33555200, 10, 128);

-- The Beast Handlers: quests, stable, tonics
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`,
  `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `type`, `HealthModifier`, `flags_extra`,
  `ScriptName`) VALUES
(880240, 'Orla Burrfoot', 'Beast Handler', 80, 80, 2, 35, 4194435, 2000, 2000, 1, 2, 7, 5, 2, 'npc_dc_beast_handler'),
(880241, 'Corwin Vale', 'Beast Handler', 150, 150, 2, 35, 4194435, 2000, 2000, 1, 2, 7, 5, 2, 'npc_dc_beast_handler'),
(880242, 'Khaset', 'Beast Handler', 168, 168, 2, 35, 4194435, 2000, 2000, 1, 2, 7, 5, 2, 'npc_dc_beast_handler'),
(880243, 'Calistrasza', 'Beast Handler', 184, 184, 2, 35, 4194435, 2000, 2000, 1, 2, 7, 5, 2, 'npc_dc_beast_handler'),
(880244, 'Bo Softstep', 'Beast Handler', 206, 206, 2, 35, 4194435, 2000, 2000, 1, 2, 7, 5, 2, 'npc_dc_beast_handler'),
(880245, 'Talra Skyhorn', 'Beast Handler', 244, 244, 2, 35, 4194435, 2000, 2000, 1, 2, 7, 5, 2, 'npc_dc_beast_handler');

-- They come to the baskets, for one hunter alone. Neutral, rare, no loot; the script gives them the hunter's level.
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `rank`, `BaseAttackTime`,
  `RangeAttackTime`, `unit_class`, `family`, `type`, `type_flags`, `HealthModifier`, `ScriptName`) VALUES
(880250, 'Lanternleg', 80, 80, 2, 7, 4, 2000, 2000, 1, 3, 1, 1, 3, 'npc_dc_pet_lured_beast'),
(880251, 'Vigil', 80, 80, 2, 7, 4, 2000, 2000, 1, 1, 1, 1, 3, 'npc_dc_pet_lured_beast'),
(880252, 'Goldsting', 80, 80, 2, 7, 4, 2000, 2000, 1, 20, 1, 1, 3, 'npc_dc_pet_lured_beast'),
(880253, 'Duskcoil', 80, 80, 2, 7, 4, 2000, 2000, 1, 27, 1, 1, 3, 'npc_dc_pet_lured_beast'),
(880254, 'Old Cinnabar', 80, 80, 2, 7, 4, 2000, 2000, 1, 21, 1, 1, 3, 'npc_dc_pet_lured_beast'),
(880255, 'Hushwing', 80, 80, 2, 7, 4, 2000, 2000, 1, 26, 1, 1, 3, 'npc_dc_pet_lured_beast');

DELETE FROM `creature_template_model` WHERE `CreatureID` BETWEEN 880240 AND 880279;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(880240, 0, 10477, 1, 1),
(880250, 0, 18831, 0.6, 1),
(880260, 0, 11686, 1, 1),
(880261, 0, 11686, 1, 1),
(880262, 0, 11686, 1, 1),
(880241, 0, 9252, 1, 1),
(880251, 0, 19042, 1, 1),
(880263, 0, 11686, 1, 1),
(880264, 0, 11686, 1, 1),
(880265, 0, 11686, 1, 1),
(880242, 0, 35127, 1, 1),
(880252, 0, 8969, 1.2, 1),
(880266, 0, 11686, 1, 1),
(880267, 0, 11686, 1, 1),
(880268, 0, 11686, 1, 1),
(880243, 0, 34534, 1, 1),
(880253, 0, 15137, 1, 1),
(880269, 0, 11686, 1, 1),
(880270, 0, 11686, 1, 1),
(880271, 0, 11686, 1, 1),
(880244, 0, 40916, 1, 1),
(880254, 0, 5030, 1.8, 1),
(880272, 0, 11686, 1, 1),
(880273, 0, 11686, 1, 1),
(880274, 0, 11686, 1, 1),
(880245, 0, 65475, 1, 1),
(880255, 0, 16730, 1.5, 1),
(880275, 0, 11686, 1, 1),
(880276, 0, 11686, 1, 1),
(880277, 0, 11686, 1, 1);

-- No creature had these looks until now, so their rows held no size
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (18831, 19042, 8969, 15137, 5030, 16730);
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`,
  `DisplayID_Other_Gender`) VALUES
(18831, 1.5, 3.45, 2, 0),
(19042, 1.3, 1.625, 2, 0),
(8969, 0.575, 1.15, 2, 0),
(15137, 1, 1, 2, 0),
(5030, 0.21, 0.48, 2, 0),
(16730, 0.1575, 0.675, 2, 0);

DELETE FROM `dc_pet_signatures` WHERE `creature` BETWEEN 880250 AND 880255;
INSERT INTO `dc_pet_signatures` (`creature`, `spell`, `comment`) VALUES
(880250, 970455, 'Lanternleg: Silken Snare'),
(880251, 970451, 'Vigil: Call of the Alpha'),
(880252, 970456, 'Goldsting: King''s Venom'),
(880253, 970459, 'Duskcoil: Primal Fury'),
(880254, 970454, 'Old Cinnabar: Living Bulwark'),
(880255, 970452, 'Hushwing: Crimson Talons');

DELETE FROM `npc_vendor` WHERE `entry` BETWEEN 880240 AND 880245;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(880240, 0, 910000, 0, 0, 0),
(880241, 0, 910000, 0, 0, 0),
(880242, 0, 910000, 0, 0, 0),
(880243, 0, 910000, 0, 0, 0),
(880244, 0, 910000, 0, 0, 0),
(880245, 0, 910000, 0, 0, 0);

DELETE FROM `creature` WHERE `guid` BETWEEN 9050018 AND 9050023 AND `id` BETWEEN 880240 AND 880245;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`,
  `position_z`, `orientation`, `spawntimesecs`, `curhealth`, `Comment`) VALUES
(9050018, 880240, 37, 268, 268, 1, 1, 97, 1024, 297.2, 5.64, 60, 1, 'Orla Burrfoot, Beast Handler'),
(9050019, 880241, 751, 4932, 4932, 1, 1, 2451, -1625, 106.99, 6.17, 60, 1, 'Corwin Vale, Beast Handler'),
(9050020, 880242, 752, 16875, 5466, 1, 1, -9437, -974, 111.18, 3.14, 60, 1, 'Khaset, Beast Handler'),
(9050021, 880243, 753, 16876, 5155, 1, 1, -3019, -4009, 280.47, 3.65, 60, 1, 'Calistrasza, Beast Handler'),
(9050022, 880244, 870, 5805, 5980, 1, 1, -200, 502, 187.95, 3.76, 60, 1, 'Bo Softstep, Beast Handler'),
(9050023, 880245, 1220, 7503, 7877, 1, 1, 4608, 5179, 854.67, 3.14, 60, 1, 'Talra Skyhorn, Beast Handler');

-- The baskets. Data1 is the quest, and flag 4 of the addon row says that only players who have it can click them.
DELETE FROM `gameobject_template` WHERE `entry` BETWEEN 880001 AND 880006;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `Data1`, `ScriptName`) VALUES
(880001, 10, 5993, 'Basket of Moths', 1.2, 305022, 'go_dc_pet_lure'),
(880002, 10, 5993, 'Basket with an Old Coat', 1.2, 305032, 'go_dc_pet_lure'),
(880003, 10, 5993, 'Basket of River Fish', 1.2, 305042, 'go_dc_pet_lure'),
(880004, 10, 5993, 'Basket with a Warm Stone', 1.2, 305052, 'go_dc_pet_lure'),
(880005, 10, 5993, 'Basket of Turnips', 1.2, 305062, 'go_dc_pet_lure'),
(880006, 10, 5993, 'Basket of Mice', 1.2, 305072, 'go_dc_pet_lure');

DELETE FROM `gameobject_template_addon` WHERE `entry` BETWEEN 880001 AND 880006;
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES
(880001, 0, 4),
(880002, 0, 4),
(880003, 0, 4),
(880004, 0, 4),
(880005, 0, 4),
(880006, 0, 4);

DELETE FROM `gameobject` WHERE `guid` BETWEEN 9050001 AND 9050006 AND `id` BETWEEN 880001 AND 880006;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`,
  `position_z`, `orientation`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(9050001, 880001, 37, 268, 268, 1, 1, 150, 1098, 324.24, 3.53, 0.981202, -0.192985, 60, 100, 1, 'Lanternleg: lure of the hunter quest'),
(9050002, 880002, 751, 4932, 4932, 1, 1, 2337, -1680, 105.37, 0, 0.000000, 1.000000, 60, 100, 1, 'Vigil: lure of the hunter quest'),
(9050003, 880003, 752, 16875, 5466, 1, 1, -9354, -879, 120.33, 0, 0.000000, 1.000000, 60, 100, 1, 'Goldsting: lure of the hunter quest'),
(9050004, 880004, 753, 16876, 5155, 1, 1, -3132, -4107, 258.89, 0.39, 0.193767, 0.981048, 60, 100, 1, 'Duskcoil: lure of the hunter quest'),
(9050005, 880005, 870, 5805, 5980, 1, 1, -180, 599, 168.35, 3.14, 1.000000, 0.000796, 60, 100, 1, 'Old Cinnabar: lure of the hunter quest'),
(9050006, 880006, 1220, 7503, 7877, 1, 1, 4524, 5325, 865.11, 0, 0.000000, 1.000000, 60, 100, 1, 'Hushwing: lure of the hunter quest');

-- The other four handlers stand where the Teleporter goes already
DELETE FROM `dc_teleporter` WHERE `id` BETWEEN 2260 AND 2261;
INSERT INTO `dc_teleporter` (`id`, `parent`, `type`, `faction`, `security_level`, `comment`, `icon`, `name`, `map`,
  `x`, `y`, `z`, `o`) VALUES
(2260, 420, 2, -1, 0, 'beside the Beast Handler', 2, 'The Menders'' Stead (Beast Handler, 145+)', 751, 2460, -1626, 106.5, 3.03),
(2261, 2060, 2, -1, 0, 'beside the Beast Handler', 2, 'Highmountain: Trueshot Lodge (Beast Handler, 238+)', 1220, 4601, 5179, 854.89, 0);

-- Flags 64: they can be done in a raid group as well
DELETE FROM `quest_template` WHERE `ID` BETWEEN 305020 AND 305072;
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `Flags`,
  `RewardXPDifficulty`, `RewardMoney`, `RewardItem1`, `RewardAmount1`, `LogTitle`, `LogDescription`,
  `QuestDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `ObjectiveText1`) VALUES
(305020, 2, -1, 20, 268, 64, 3, 5000, 910001, 5, 'The Best Seat by the Fire',
  'Feed your pet its favorite food, then talk to Orla Burrfoot in the camp of the Azshara Crater.',
  'Look at that beast of yours. It follows you through half the crater, it gets bitten for you, and what does it get in the evening? Whatever was left over, I bet.$B$BEvery one of them has a dish that it likes best. The page of your pet, in your character window, tells you which. Get some of it and use Feed Pet. And give it the best seat by the fire, for once.',
  'Return to Orla Burrfoot in the camp of the Azshara Crater.', 880260, 1, 'Pet fed with its favorite food'),
(305021, 2, -1, 20, 268, 64, 3, 5000, 910003, 5, 'Two Are Company',
  'Own two different kinds of beasts that you have tamed in the Azshara Crater, then talk to Orla Burrfoot in the camp.',
  'My grandfather had one dog all his life. A fine dog. But he never knew what a bear is good for, and when the wolves came, that was a pity.$B$BThere are bears, boars, wolves, turtles and spiders in this crater. I want you to have two kinds from here. Those that you have tamed here before count as well, as long as you still have them.$B$BOnly one can walk with you. Leave the other one with me or with Morganus.',
  'Return to Orla Burrfoot in the camp of the Azshara Crater.', 880261, 2, 'Kinds of beasts from the Azshara Crater'),
(305022, 2, -1, 20, 268, 64, 5, 20000, 910000, 2, 'The Light on the Slope',
  'Leave your pet in a stable, open the Basket of Moths on the slope north-west of the camp and tame Lanternleg.',
  'On some nights there is a light on the slope above the camp. It is not a torch. It walks, and it has eight legs.$B$BIt is a spider, black as coal, with a back that burns like a lamp. I call it Lanternleg. The goblins say that it is a demon. It eats moths, so I say that it is not.$B$BI have put a basket of moths up there, close to the big red fir. Leave your own pet with me first, or you cannot tame another. Open the basket, step back and wait. And do not hurt it. When it has had enough, it slips away, and you have to open the basket once more.',
  'Return to Orla Burrfoot in the camp of the Azshara Crater.', 880262, 1, 'Lanternleg tamed'),
(305030, 2, -1, 145, 4932, 64, 3, 60000, 910013, 5, 'What Came Back',
  'Own three different kinds of beasts that you have tamed in the Fallen Kingdom, then talk to Corwin Vale at The Menders'' Stead.',
  'For years, nothing lived here that was not sick. I have buried more dogs in this ground than I can count.$B$BLook at it now. Foxes, birds, deer. Many of the beasts in the Fallen Kingdom still carry the plague in them, but they heal, if somebody takes them in and stays with them.$B$BTake in three. Bears, wolves, hounds, spiders or bats, it does not matter, as long as each is of another kind. Those that you have tamed in these lands before count as well, if you still have them.',
  'Return to Corwin Vale at The Menders'' Stead, in the Western Plaguelands.', 880263, 3, 'Kinds of beasts from the Fallen Kingdom'),
(305031, 2, -1, 145, 4932, 64, 3, 60000, 910007, 5, 'The Ones That Stay',
  'Reach bond level 4 with a pet, then talk to Corwin Vale at The Menders'' Stead.',
  'People ask me what makes a good dog. It is not the strongest one, and it is not the cleverest one. It is the one that stays.$B$BBut that goes both ways. A beast does not stay with somebody who leaves it in the stable whenever a better one comes along.$B$BReach the fourth level of your bond with one of yours. It takes many fights, and a good meal now and then. After that I will tell you about one that stayed too long.',
  'Return to Corwin Vale at The Menders'' Stead, in the Western Plaguelands.', 880264, 1, 'Bond level 4 reached'),
(305032, 2, -1, 145, 4932, 64, 5, 180000, 910000, 2, 'Vigil',
  'Leave your pet in a stable, open the Basket with an Old Coat in the meadow south of The Menders'' Stead and tame Vigil.',
  'There was a farmer here who had raised a wolf by hand. When the plague came, he told it to wait, and went to get help.$B$BHe never came back. The wolf waited. It waited until it died, and then it went on waiting. I see it in the evening, in the meadow south of here. It lies in the grass and looks up at the houses. I call it Vigil.$B$BI have put the old coat of that farmer into a basket and left it in the meadow. Leave your own pet with me or with Hank, open the basket and step back. And be gentle. When it is hurt it slips away, and you have to open the basket once more.',
  'Return to Corwin Vale at The Menders'' Stead, in the Western Plaguelands.', 880265, 1, 'Vigil tamed'),
(305040, 2, -1, 165, 16875, 64, 3, 70000, 910016, 5, 'A Guest Eats Three Times',
  'Feed your pets their favorite food three times, then talk to Khaset in Ramkahen.',
  'In Ramkahen, a guest eats three times before anybody asks what the guest wants. For beasts it is the same. Do not laugh. The camels know that rule, and they insist on it.$B$BGive your pet its favorite dish three times. But not one after the other, because nobody wants the same dish twice in a row: give it something else in between. Or let three of your pets have a meal each.$B$BThe page of your pet, in your character window, tells you what it likes best.',
  'Return to Khaset in Ramkahen.', 880266, 3, 'Pet fed with its favorite food'),
(305041, 2, -1, 165, 16875, 64, 3, 70000, 910004, 5, 'Four at the River',
  'Own four different kinds of beasts that you have tamed in Uldum, then talk to Khaset in Ramkahen.',
  'The river feeds everybody. Crocolisks, turtles and crabs live in it. Hyenas, snakes and scorpids come to it at night. Vultures sit beside it and wait for all the others.$B$BA hunter who knows only one of them knows nothing about the river. Own four different kinds of beasts from Uldum. Those that you have tamed here before count as well, as long as you still have them.$B$BDarwishi and I have room for the ones that cannot walk with you.',
  'Return to Khaset in Ramkahen.', 880267, 4, 'Kinds of beasts from Uldum'),
(305042, 2, -1, 165, 16875, 64, 5, 200000, 910000, 2, 'The Gold That Walked Away',
  'Leave your pet in a stable, open the Basket of River Fish under the palms north-west of the king''s hall and tame Goldsting.',
  'When the first kings of Uldum were laid to rest, a golden scorpid was put into every grave, to guard it. Most of them are still there. One is not.$B$BI know how that sounds. But there is a scorpid out there that shines like a coin in the sun, and nobody can say how old it is. We call it Goldsting. A scratch from it is enough.$B$BThere is a basket of river fish under the palms, north-west of the king''s hall, where the sand begins. Leave your pet with me or with Darwishi, open the basket and step back. Do not strike it. If it has had enough of you, it goes back into the sand, and you have to open the basket once more.',
  'Return to Khaset in Ramkahen.', 880268, 1, 'Goldsting tamed'),
(305050, 2, -1, 180, 16876, 64, 3, 80000, 910015, 5, 'A Very Short Life',
  'Reach bond level 5 with a pet, then talk to Calistrasza at the Vermillion Redoubt.',
  'Forgive me for asking, but how do you do it? My last friend among the mortals lived for seventy years. I had hardly learned how to spell the name.$B$BAnd you give your heart to a beast that lives for fifteen. When it is over, you do it again. We dragons talk about that at night, and none of us understands it.$B$BShow me. Reach the fifth level of your bond with one of your pets, and let me see the two of you.',
  'Return to Calistrasza at the Vermillion Redoubt, in the Twilight Highlands.', 880269, 1, 'Bond level 5 reached'),
(305051, 2, -1, 180, 16876, 64, 3, 80000, 910006, 5, 'Small Neighbors',
  'Own four different kinds of beasts that you have tamed in the Twilight Highlands, the Badlands or the lands around them, then talk to Calistrasza at the Vermillion Redoubt.',
  'From up there, they all look the same. Something small that runs. My sisters think that there is one kind of beast in these lands, and that it tastes like sheep.$B$BOn foot I have learned better. There are wolves and bears, foxes and boars, owls and spiders, and turtles in the lakes. Own four different kinds from the Highlands, the Badlands or the lands around them, and lead them past this place. My sisters shall see them from close up.$B$BThose that you have tamed here before count as well, as long as you still have them.',
  'Return to Calistrasza at the Vermillion Redoubt, in the Twilight Highlands.', 880270, 4, 'Kinds of beasts from the Highlands and around'),
(305052, 2, -1, 180, 16876, 64, 5, 220000, 910000, 2, 'Out of the Twilight',
  'Leave your pet in a stable, open the Basket with a Warm Stone on the slope south-east of the Vermillion Redoubt and tame Duskcoil.',
  'The Twilight''s Hammer did not only steal the eggs of dragons. They took whatever hatches. A wind serpent got away from them, blue as the end of a day, with a fury in it that is not its own.$B$BI could catch it with one claw. That is the problem. It has seen enough claws.$B$BI have put a warm stone into a basket and left it on the slope south-east of here. Leave your pet with me, open the basket and step back. Speak softly and do not hurt it. If it slips away, open the basket once more. I have named it Duskcoil. It does not have to keep the name.',
  'Return to Calistrasza at the Vermillion Redoubt, in the Twilight Highlands.', 880271, 1, 'Duskcoil tamed'),
(305060, 2, -1, 200, 5805, 64, 3, 90000, 910002, 5, 'Everybody Walks Through the Valley',
  'Own five different kinds of beasts that you have tamed in Pandaria, then talk to Bo Softstep in Halfhill.',
  'My cousin Haro has a whole refuge full of beasts. I have a stool and a view of the market. But I know everybody who walks through this valley on four legs, and most of them owe me a carrot.$B$BPandaria has more kinds of beasts than Haro has stories. Cats and crabs, hawks and moths, spiders, wasps and foxes. Own five different kinds from here. Those that you have tamed before count as well, as long as you still have them.$B$BSlowly, please. If you run after a beast, you only learn what its tail looks like.',
  'Return to Bo Softstep in Halfhill, in the Valley of the Four Winds.', 880272, 5, 'Kinds of beasts from Pandaria'),
(305061, 2, -1, 200, 5805, 64, 3, 90000, 910010, 5, 'Which Side of the Bowl',
  'Feed your pets their favorite food five times, then talk to Bo Softstep in Halfhill.',
  'Halfhill has the best market in the world. People come here, buy noodles, eat them while they walk, and say that it was good. What a waste.$B$BSit down with your pet. Give it its favorite dish and watch how it eats. Then give it something else, so that it looks forward to its favorite again. Five times in all. After that you will know whether it starts on the left side of the bowl or on the right.$B$BYou can do it with several pets, too. But then you will not know about the bowl.',
  'Return to Bo Softstep in Halfhill, in the Valley of the Four Winds.', 880273, 5, 'Pet fed with its favorite food'),
(305062, 2, -1, 200, 5805, 64, 5, 250000, 910000, 2, 'The Old Lady of the Pond',
  'Leave your pet in a stable, open the Basket of Turnips at the pond west of Halfhill''s market and tame Old Cinnabar.',
  'My grandmother rode to school on her back. So did her grandmother. Old Cinnabar is a turtle, red as lacquer, and she has seen more harvests than this valley has fields.$B$BNobody has ever tamed her. But this summer she walked around the market three times, looked at every hunter, and went back to her pond. I think that she is bored.$B$BThere is a basket of turnips at the pond, west of here, right beside the water. Leave your pet with me or with Su first. Open the basket, step back and wait. It can take a moment. And do not hurt her! She pulls in her head and leaves, and you have to open the basket once more.',
  'Return to Bo Softstep in Halfhill, in the Valley of the Four Winds.', 880274, 1, 'Old Cinnabar tamed'),
(305070, 2, -1, 238, 7503, 64, 3, 100000, 910014, 5, 'Guests of the Mountain',
  'Own five different kinds of beasts that you have tamed on the Broken Isles, then talk to Talra Skyhorn at the Trueshot Lodge.',
  'The hunters of this lodge have come from everywhere, and every one of them has hung a trophy on the wall. I look at the walls and ask myself: who of them has a friend from here?$B$BMy people do not hang up anything. We know the eagles by their voice, the bears by their steps and the worgs by the places where they sleep.$B$BOwn five different kinds of beasts from the Broken Isles. Those that you have tamed here before count as well, as long as you still have them. Then the mountain will know you.',
  'Return to Talra Skyhorn at the Trueshot Lodge, in Highmountain.', 880275, 5, 'Kinds of beasts from the Broken Isles'),
(305071, 2, -1, 238, 7503, 64, 3, 100000, 910012, 5, 'One Breath',
  'Reach bond level 6 with a pet, then talk to Talra Skyhorn at the Trueshot Lodge.',
  'When one of my tribe flies with an eagle, there are no reins. The one thinks of the valley, and the other one turns. We call it one breath.$B$BNobody can teach it. It comes after a thousand fights, or after more, and one day it is there. Reach the sixth level of your bond with one of your pets. Then come up here again, and I will tell you who has been watching you since you arrived.',
  'Return to Talra Skyhorn at the Trueshot Lodge, in Highmountain.', 880276, 1, 'Bond level 6 reached'),
(305072, 2, -1, 238, 7503, 64, 5, 300000, 910000, 2, 'The Sound of Nothing',
  'Leave your pet in a stable, open the Basket of Mice on the snowy slope west of the Trueshot Lodge and tame Hushwing.',
  'In the trees behind the last house of the lodge lives an owl, pale as the first hour of the day. We call her Hushwing. Nobody has ever heard her. You find a feather, and three mice are gone. Once it was a felbat.$B$BShe has no nest and no mate. I think that she is looking for somebody who can keep still.$B$BThere is a basket of mice on the slope in the west, where the snow lies and the trees begin. Leave your pet with me or with Pan. Open the basket, step back and wait. Do not hurt her. If she slips away, you have to open the basket once more.',
  'Return to Talra Skyhorn at the Trueshot Lodge, in Highmountain.', 880277, 1, 'Hushwing tamed');

DELETE FROM `quest_template_addon` WHERE `ID` BETWEEN 305020 AND 305072;
INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`, `PrevQuestID`) VALUES
(305020, 4, 0),
(305021, 4, 305020),
(305022, 4, 305021),
(305030, 4, 0),
(305031, 4, 305030),
(305032, 4, 305031),
(305040, 4, 0),
(305041, 4, 305040),
(305042, 4, 305041),
(305050, 4, 0),
(305051, 4, 305050),
(305052, 4, 305051),
(305060, 4, 0),
(305061, 4, 305060),
(305062, 4, 305061),
(305070, 4, 0),
(305071, 4, 305070),
(305072, 4, 305071);

DELETE FROM `quest_request_items` WHERE `ID` BETWEEN 305020 AND 305072;
INSERT INTO `quest_request_items` (`ID`, `CompletionText`) VALUES
(305020, 'Still hungry, the poor thing. The page of your pet says what it likes best.'),
(305021, 'Two kinds, and both from this crater. Two wolves are still one kind, however much they argue.'),
(305022, 'Go up the slope, north-west of the camp, and look for the big red fir. The basket is close to it.'),
(305030, 'Three different kinds, all from the Fallen Kingdom. There is no hurry. The land has time now, too.'),
(305031, 'Not yet. You cannot hurry it. Nobody can.'),
(305032, 'The basket is in the meadow south of here. You can see the stable from there. So can the wolf.'),
(305040, 'Three meals, stranger. And something else in between.'),
(305041, 'Four kinds, and all of them from Uldum.'),
(305042, 'Under the palms, north-west of the king''s hall. Where the green ends and the sand begins.'),
(305050, 'Not yet? Take your time. I have plenty.'),
(305051, 'Four kinds. My sisters are still looking at the sheep.'),
(305052, 'The slope south-east of here, below my sisters. The stone should still be warm.'),
(305060, 'Five kinds. Sit down for a moment if you like. They walk past sooner or later.'),
(305061, 'Which side of the bowl? You see. Sit down again.'),
(305062, 'The pond is west of the market. She is not late. You are early.'),
(305070, 'Five kinds, and all of them from these islands.'),
(305071, 'I still hear two of you breathing. Go on. You are close.'),
(305072, 'In the west, behind the last house, where the trees begin. And be quiet.');

DELETE FROM `quest_offer_reward` WHERE `ID` BETWEEN 305020 AND 305072;
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`) VALUES
(305020, 'There. Did you see that? That is how they look at you when you get it right.$B$BTake these along. My own recipe, and no, I will not tell you what the pepper is for.'),
(305021, 'Now you have a choice, and that is the whole secret. My grandfather would be jealous.$B$BSit down. There is something in this crater that I do not tell everybody.'),
(305022, 'So it is real! Eleven people have laughed at me, and I am going to show it to every single one of them.$B$BIts silk is the strongest that I have ever seen. And you will never need a candle again.'),
(305030, 'Three that will not die in a ditch. You would have liked it here in the old days, $N. Every farm had a dog, and every dog had a name.$B$BTake this bread. It is baked for beasts that walk where the dead walk.'),
(305031, 'Yes, that is what I mean. You do not even have to call it any more.$B$BSit with me for a moment. It is a sad story, but maybe you can give it a better end.'),
(305032, 'It came with you. After all those years it got up and came with you.$B$BDo not tell it to wait, $N. Not ever. Just call it. And when it howls, you will see how fast an old wolf can still run.'),
(305040, 'Good manners! The king has guests who are worse.$B$BTake some candy for the road. It is made of stone, more or less. So are we, more or less, and we like it.'),
(305041, 'Four, and none of them has eaten another one. The river has not seen so much peace for a long time.$B$BNow you may hear about the fifth.'),
(305042, 'It lets you touch it? The last one who tried that was a prince, and he was carried home.$B$BThen it has chosen. Keep the sting away from your bedroll, and polish it now and then. Gold likes that.'),
(305050, 'Ah. I think that I begin to see. It does not count the years. It has no idea that there are any.$B$BThank you, $N. The cook has made something for you. I am told that it is pork, and I have decided to believe it.'),
(305051, 'You should have seen their faces! One of them wanted to know whether they have names.$B$BNow I can ask you for something that is not funny at all.'),
(305052, 'It came to your hand. And it is calm, as long as you are near.$B$BThe fury will stay, I am afraid. But now there is somebody who tells it when. Most of us cannot hope for more.'),
(305060, 'Five! Haro will say that he had six at your age. He had three, and one of them was a goat.$B$BHoney cakes. They are for your pets, not for you. Well, one is for you.'),
(305061, 'On the left? Mine too!$B$BNow you are slow enough for the old lady.'),
(305062, 'Look at her. She walks through the market as if she had bought it.$B$BStay behind her when it gets dangerous. That shell has stopped a cart, a landslide and my uncle.'),
(305070, 'Five, and each of them came along because it wanted to. I can see that.$B$BThe Legion does not understand such things. It only knows leashes. Take this for the next time that you meet it.'),
(305071, 'One breath. I heard only one of you coming.$B$BSomebody else has noticed it, too. And she notices everything.'),
(305072, 'There she sits. And you did not hear her either, did you?$B$BWelcome to the mountain, $N. Do not look at her claws too closely. That red does not wash off.');

DELETE FROM `creature_queststarter` WHERE `quest` BETWEEN 305020 AND 305072;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(880240, 305020),
(880240, 305021),
(880240, 305022),
(880241, 305030),
(880241, 305031),
(880241, 305032),
(880242, 305040),
(880242, 305041),
(880242, 305042),
(880243, 305050),
(880243, 305051),
(880243, 305052),
(880244, 305060),
(880244, 305061),
(880244, 305062),
(880245, 305070),
(880245, 305071),
(880245, 305072);

DELETE FROM `creature_questender` WHERE `quest` BETWEEN 305020 AND 305072;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(880240, 305020),
(880240, 305021),
(880240, 305022),
(880241, 305030),
(880241, 305031),
(880241, 305032),
(880242, 305040),
(880242, 305041),
(880242, 305042),
(880243, 305050),
(880243, 305051),
(880243, 305052),
(880244, 305060),
(880244, 305061),
(880244, 305062),
(880245, 305070),
(880245, 305071),
(880245, 305072);

DELETE FROM `quest_poi` WHERE `QuestID` BETWEEN 305020 AND 305072;
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`,
  `Flags`) VALUES
(305020, 0, -1, 37, 613, 0, 0, 1),
(305021, 0, -1, 37, 613, 0, 0, 1),
(305022, 0, -1, 37, 613, 0, 0, 1),
(305022, 1, 0, 37, 613, 0, 0, 3),
(305030, 0, -1, 751, 1268, 0, 0, 1),
(305031, 0, -1, 751, 1268, 0, 0, 1),
(305032, 0, -1, 751, 1268, 0, 0, 1),
(305032, 1, 0, 751, 1268, 0, 0, 3),
(305040, 0, -1, 752, 1287, 0, 0, 1),
(305041, 0, -1, 752, 1287, 0, 0, 1),
(305042, 0, -1, 752, 1287, 0, 0, 1),
(305042, 1, 0, 752, 1287, 0, 0, 3),
(305050, 0, -1, 753, 1289, 0, 0, 1),
(305051, 0, -1, 753, 1289, 0, 0, 1),
(305052, 0, -1, 753, 1289, 0, 0, 1),
(305052, 1, 0, 753, 1289, 0, 0, 3),
(305060, 0, -1, 870, 1207, 0, 0, 1),
(305061, 0, -1, 870, 1207, 0, 0, 1),
(305062, 0, -1, 870, 1207, 0, 0, 1),
(305062, 1, 0, 870, 1207, 0, 0, 3),
(305070, 0, -1, 1220, 1231, 0, 0, 1),
(305071, 0, -1, 1220, 1231, 0, 0, 1),
(305072, 0, -1, 1220, 1231, 0, 0, 1),
(305072, 1, 0, 1220, 1231, 0, 0, 3);

DELETE FROM `quest_poi_points` WHERE `QuestID` BETWEEN 305020 AND 305072;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`) VALUES
(305020, 0, 0, 97, 1024),
(305021, 0, 0, 97, 1024),
(305022, 0, 0, 97, 1024),
(305022, 1, 0, 150, 1098),
(305030, 0, 0, 2451, -1625),
(305031, 0, 0, 2451, -1625),
(305032, 0, 0, 2451, -1625),
(305032, 1, 0, 2337, -1680),
(305040, 0, 0, -9437, -974),
(305041, 0, 0, -9437, -974),
(305042, 0, 0, -9437, -974),
(305042, 1, 0, -9354, -879),
(305050, 0, 0, -3019, -4009),
(305051, 0, 0, -3019, -4009),
(305052, 0, 0, -3019, -4009),
(305052, 1, 0, -3132, -4107),
(305060, 0, 0, -200, 502),
(305061, 0, 0, -200, 502),
(305062, 0, 0, -200, 502),
(305062, 1, 0, -180, 599),
(305070, 0, 0, 4608, 5179),
(305071, 0, 0, 4608, 5179),
(305072, 0, 0, 4608, 5179),
(305072, 1, 0, 4524, 5325);
