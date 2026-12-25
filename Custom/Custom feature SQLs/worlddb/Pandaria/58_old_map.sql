-- The old map: the story of Old Man Thistle's treasure, Valley of the Four Winds (database: acore_world)
--
-- Four quests that were never brought over: 31312 The Old Map, 31313 Just A Folk Story, 31314 Old Man Thistle's
-- Treasure and 31315 The Heartland Legacy. The map already drops (Enormous Cattail Grouper, 7 %) but started nothing,
-- the chest in the cave already stands there but could not be opened, and four people in Halfhill already ask a
-- question in their menu that did nothing when it was clicked.
--  * Level 230 like the other late quests of the Tillers. The money and experience steps are those of 30326.
--  * The questions in Halfhill now show only while Just A Folk Story is under way, and each gives its answer and its tick.
--  * The two places in the Cavern of Endless Echoes are ticked by two unseen helpers (15 and 12 yards). MoP used area
--    triggers, which would need a new client table. Fish Fellreed does not come along into the cave.
--  * The chest gives Old Man Thistle's Treasure (seven rare gems and two bags of seeds, contents already in the database).
--
-- Active after a restart of the worldserver. Can be run twice. Way back: 58_old_map_revert.sql

START TRANSACTION;

DELETE FROM `quest_template` WHERE `ID` IN (31312, 31313, 31314, 31315);
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `RewardXPDifficulty`,
    `RewardMoney`, `StartItem`, `Flags`, `RewardItem1`, `RewardAmount1`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`,
    `RequiredNpcOrGo3`, `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`,
    `RequiredNpcOrGoCount4`, `RequiredItemId1`, `RequiredItemCount1`, `LogTitle`, `LogDescription`, `QuestDescription`,
    `QuestCompletionLog`, `ObjectiveText1`, `ObjectiveText2`, `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(31312, 2, -1, 230, 5805, 5, 114000, 86404, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 86404, 1, 'The Old Map',
    'Show the map to Fish Fellreed at Cattail Lake or Halfhill Market in the Valley of the Four Winds.',
    'The old, faded leather is falling apart, but still legible.$B$BScrawled on it is some kind of map, and the following lines:$B$B$BDeep in the valley where four winds blow,$BThe maiden laughs behind her golden fan.$BAt the feet of her ancestors'' stair,$BShe whispers secrets into the echoing dark.',
    '', '', '', '', '', 18414),
(31313, 2, -1, 230, 5805, 5, 114000, 0, 0, 0, 0, 64312, 64315, 64313, 64327, 1, 1, 1, 1, 0, 0, 'Just A Folk Story',
    'Speak to Grainsorter Pei, Stonecarver Mac, Mama Min, and Old Man Whitewhiskers.',
    'What!?! This don''t make any sense! <Fish''s face falls.>$B$BWhat''s this mumber jumber about a maiden and an ancestor and a buncha stairs?$B$BI can''t make any reason outta this, can you?$B$BWell, there are lotsa folks ''round here who''re much older than you and me, $n.$B$BCan you go talk to the folks in Halfhill? I betcha they might know somethin''! ',
    'Return to Fish Fellreed at Cattail Lake or Halfhill Market in the Valley of the Four Winds.', 'Speak to Grainsorter Pei', 'Speak to Stonecarver Mac', 'Speak to Mama Min', 'Speak to Old Man Whitewhiskers', 18414),
(31314, 2, -1, 230, 5805, 5, 0, 0, 0, 86428, 1, 64328, 64329, 0, 0, 1, 1, 0, 0, 0, 0, 'Old Man Thistle''s Treasure',
    'Find the cave entrance and recover Old Man Thistle''s hidden treasure.',
    'Well high golly! This is turning into a real life treasure hunt!$B$BThere''s gotta be some kind of entrance or opening to the north, where the mountains meet Cattail Lake.$B$BI''ll meet ya at the entrance! Let''s go get that treasure!',
    'Open the Hidden Treasure inside the Cavern of Endless Echoes in the Valley of the Four Winds.', 'Find the cave entrance', 'Find Old Man Thistle''s Treasure', '', '', 18414),
(31315, 2, -1, 230, 5805, 5, 114000, 86421, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 86421, 1, 'The Heartland Legacy',
    'Take Old Man Thistle''s Almanac to Seedkeeper Shing Sing at Halfhill in the Valley of the Four Winds.',
    'At the very bottom of the treasure chest, you find a stack of scrolls and a soft leather sack with seeds.$B$BUnrolling the scrolls, you see they contain detailed farming notes, drawings of plants, numbers and calculations, locations of nearby water springs, and countless other snippets.$B$BThere might be someone at the Tillers Union who would like to see this.',
    '', '', '', '', '', 18414);

DELETE FROM `quest_template_addon` WHERE `ID` IN (31312, 31313, 31314, 31315);
INSERT INTO `quest_template_addon` (`ID`, `PrevQuestID`, `NextQuestID`, `ProvidedItemCount`) VALUES
(31312, 0, 0, 1),
(31313, 31312, 0, 0),
(31314, 31313, 0, 0),
(31315, 31314, 0, 1);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (31312, 31313, 31314, 31315);
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`, `VerifiedBuild`) VALUES
(31312, 'Whoa! I think you found it, $n! You found the map to Old Man Thistle treasure!', 18414),
(31313, 'Of course! It makes perfect sense. So the location of the treasure must be where the lake meets the mountains!', 18414),
(31314, 'The chest''s lid slides off with the lightest touch. You peer inside...', 18414),
(31315, 'Ah yes, I know the story of Old Man Thistle quite well, $r.$B$BThere are all sorts of crazy tales about his quest for treasure.$B$BBut the truth of the matter is that he was a bit of a recluse, a bit eccentric, and an excellent farmer.$B$BAs he grew near the end of his life, he retreated up into the mountains and was never seen again.$B$BHe was just a man, and it seems that you have found his legacy.$B$BBut don''t tell Fish the truth. Some stories are best left tall in the telling.', 18414);

DELETE FROM `quest_request_items` WHERE `ID` IN (31312, 31315);
INSERT INTO `quest_request_items` (`ID`, `CompletionText`, `VerifiedBuild`) VALUES
(31312, 'What do you have there?', 18414),
(31315, 'What do you have there?', 18414);

DELETE FROM `creature_queststarter` WHERE `id` = 58705 AND `quest` IN (31313, 31314);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(58705, 31313),
(58705, 31314);

DELETE FROM `creature_questender` WHERE (`id` = 58705 AND `quest` IN (31312, 31313)) OR (`id` = 64314 AND `quest` = 31315);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(58705, 31312),
(58705, 31313),
(64314, 31315);

DELETE FROM `gameobject_questender` WHERE `id` = 213767 AND `quest` = 31314;
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES
(213767, 31314);

DELETE FROM `gameobject_queststarter` WHERE `id` = 213767 AND `quest` = 31315;
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES
(213767, 31315);

UPDATE `item_template` SET `startquest` = 31312 WHERE `entry` = 86404 AND `startquest` = 0;

DELETE FROM `quest_poi` WHERE `QuestID` IN (31312, 31313, 31314, 31315);
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`,
    `VerifiedBuild`) VALUES
(31312, 0, -1, 870, 1207, 0, 0, 1, 18414),
(31312, 1, -1, 870, 1207, 0, 0, 1, 18414),
(31313, 0, -1, 870, 1207, 0, 0, 1, 18414),
(31313, 1, -1, 870, 1207, 0, 0, 1, 18414),
(31313, 2, 0, 870, 1207, 0, 0, 0, 18414),
(31313, 3, 1, 870, 1207, 0, 0, 0, 18414),
(31313, 4, 2, 870, 1207, 0, 0, 0, 18414),
(31313, 5, 3, 870, 1207, 0, 0, 0, 18414),
(31314, 0, -1, 870, 1207, 0, 0, 1, 18414),
(31314, 1, 0, 870, 1207, 0, 0, 0, 18414),
(31314, 2, 1, 870, 1207, 0, 0, 0, 18414),
(31315, 0, -1, 870, 1207, 0, 0, 1, 18414);

DELETE FROM `quest_poi_points` WHERE `QuestID` IN (31312, 31313, 31314, 31315);
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(31312, 0, 0, -261, 608, 18414),
(31312, 1, 0, 310, 1041, 18414),
(31313, 0, 0, -261, 608, 18414),
(31313, 1, 0, 310, 1041, 18414),
(31313, 2, 0, -68, 562, 18414),
(31313, 3, 0, -144, 515, 18414),
(31313, 4, 0, -93, 472, 18414),
(31313, 5, 0, -134, 528, 18414),
(31314, 0, 0, 594, 1311, 18414),
(31314, 1, 0, 440, 1190, 18414),
(31314, 2, 0, 594, 1311, 18414),
(31315, 0, 0, -144, 564, 18414);

-- The two unseen helpers in the cave, like the other ones of this kind (57284).
DELETE FROM `creature_template` WHERE `entry` IN (64328, 64329);
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `speed_walk`, `speed_run`,
    `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `type`, `type_flags`, `AIName`, `HealthModifier`,
    `VerifiedBuild`) VALUES
(64328, 'Kill Credit: Find Cave Entrance', 1, 1, 2, 35, 1, 1.14286, 2000, 2000, 1, 33555200, 10, 1074790400, 'SmartAI', 1, 18414),
(64329, 'Kill Credit: Find Treasure', 1, 1, 2, 35, 1, 1.14286, 2000, 2000, 1, 33555200, 10, 1074790400, 'SmartAI', 1, 18414);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (64328, 64329);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
    `VerifiedBuild`) VALUES
(64328, 0, 16925, 1, 1, 18414),
(64329, 0, 16925, 1, 1, 18414);

DELETE FROM `creature` WHERE `id` IN (64328, 64329) AND `guid` IN (3872100, 3872101);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`,
    `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `VerifiedBuild`,
    `Comment`) VALUES
(3872100, 64328, 870, 5805, 0, 1, 1, 0, 440.537, 1190.53, 213.881, 0, 60, 0, 0, 18414, 'DC: 31314, cave entrance'),
(3872101, 64329, 870, 5805, 0, 1, 1, 0, 593.809, 1310.51, 213.694, 0, 60, 0, 0, 18414, 'DC: 31314, treasure');

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (64312, 64313, 64315, 64327) AND `AIName` = ''
    AND `ScriptName` = '';

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (64312, 64313, 64315, 64327, 64328, 64329);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
    `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(64312, 0, 0, 1, 62, 0, 100, 0, 14423, 0, 0, 0, 0, 72, 0, 7, 'Grainsorter Pei - On gossip menu 14423 option 0 selected - Close gossip menu (DC)'),
(64312, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 7, 'Grainsorter Pei - On gossip menu 14423 option 0 selected - Talk 0 (DC)'),
(64312, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 33, 64312, 7, 'Grainsorter Pei - On gossip menu 14423 option 0 selected - Quest Credit ''Just A Folk Story'' (DC)'),
(64315, 0, 0, 1, 62, 0, 100, 0, 14426, 0, 0, 0, 0, 72, 0, 7, 'Stonecarver Mac - On gossip menu 14426 option 0 selected - Close gossip menu (DC)'),
(64315, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 7, 'Stonecarver Mac - On gossip menu 14426 option 0 selected - Talk 0 (DC)'),
(64315, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 33, 64315, 7, 'Stonecarver Mac - On gossip menu 14426 option 0 selected - Quest Credit ''Just A Folk Story'' (DC)'),
(64313, 0, 0, 1, 62, 0, 100, 0, 14424, 0, 0, 0, 0, 72, 0, 7, 'Mama Min - On gossip menu 14424 option 0 selected - Close gossip menu (DC)'),
(64313, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 7, 'Mama Min - On gossip menu 14424 option 0 selected - Talk 0 (DC)'),
(64313, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 33, 64313, 7, 'Mama Min - On gossip menu 14424 option 0 selected - Quest Credit ''Just A Folk Story'' (DC)'),
(64327, 0, 0, 1, 62, 0, 100, 0, 14430, 0, 0, 0, 0, 72, 0, 7, 'Old Man Whitewhiskers - On gossip menu 14430 option 0 selected - Close gossip menu (DC)'),
(64327, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 7, 'Old Man Whitewhiskers - On gossip menu 14430 option 0 selected - Talk 0 (DC)'),
(64327, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 33, 64327, 7, 'Old Man Whitewhiskers - On gossip menu 14430 option 0 selected - Quest Credit ''Just A Folk Story'' (DC)'),
(64328, 0, 0, 0, 10, 0, 100, 0, 2, 15, 1500, 1500, 1, 33, 64328, 7, 'Cave Entrance - On OOC LOS (a player within 15 yd) - Quest Credit ''Old Man Thistle''s Treasure'' (DC)'),
(64329, 0, 0, 0, 10, 0, 100, 0, 2, 12, 1500, 1500, 1, 33, 64329, 7, 'Treasure - On OOC LOS (a player within 12 yd) - Quest Credit ''Old Man Thistle''s Treasure'' (DC)');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` IN (14423, 14424, 14426, 14430) AND `SourceEntry` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 14423, 0, 0, 0, 9, 0, 31313, 0, 0, 0, 0, 0, '', 'Grainsorter Pei - question only while ''Just A Folk Story'' is under way (DC)'),
(15, 14426, 0, 0, 0, 9, 0, 31313, 0, 0, 0, 0, 0, '', 'Stonecarver Mac - question only while ''Just A Folk Story'' is under way (DC)'),
(15, 14424, 0, 0, 0, 9, 0, 31313, 0, 0, 0, 0, 0, '', 'Mama Min - question only while ''Just A Folk Story'' is under way (DC)'),
(15, 14430, 0, 0, 0, 9, 0, 31313, 0, 0, 0, 0, 0, '', 'Old Man Whitewhiskers - question only while ''Just A Folk Story'' is under way (DC)');

COMMIT;
