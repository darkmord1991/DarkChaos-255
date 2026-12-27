-- Five quests that bots take and never or hardly ever finish; two of them could not be finished by players either (2026-12-26).
--
-- 1. "What the Fire Spared" (303037): its markers led to Darkshore, Felwood and Hyjal, but Wildheart Amber only drops from
--    the nodes in Ashenvale. New markers right at Ashenvale nodes, the ones nearest to the quest giver first.
-- 2. "Regroup!" (29694): the markers of Kiryn, Rivett and Gorrok were 83 to 223 yards away from them.
-- 3. "Sweet, Horrible Freedom" (28055, from level 178): the Slave Workers were level 188, everyone around them 181 to 183.
--    Now 180 to 181 and as strong as the Dark Iron next to them.
-- 4. "Grudge Match" (25496, from level 110): Gromm'ko did nothing when he was challenged, and he was level 128 among
--    creatures of 113 to 116. Now he fights the challenger, at level 116, with twice the health of the enforcers there.
-- 5. "Egg Wave" (25560): the Firelands Eggs did not break. Now each one breaks and counts for a player on the quest who comes
--    within 6 yards, on foot or flying. It is back after 5 minutes, as before.
--
-- Run any time, works from the next server start. Can be run twice. Way back: 01_quest_targets_revert.sql

-- 1. What the Fire Spared (303037)
DELETE FROM `quest_poi` WHERE `QuestID` = 303037;
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `VerifiedBuild`) VALUES
(303037, 0, 4, 750, 1261, 0, 0, 1, 0),
(303037, 1, 4, 750, 1261, 0, 0, 1, 0),
(303037, 2, 4, 750, 1261, 0, 0, 1, 0),
(303037, 3, 4, 750, 1261, 0, 0, 1, 0),
(303037, 4, 4, 750, 1261, 0, 0, 1, 0),
(303037, 5, 4, 750, 1261, 0, 0, 1, 0),
(303037, 6, 4, 750, 1261, 0, 0, 1, 0),
(303037, 7, 4, 750, 1261, 0, 0, 1, 0);

DELETE FROM `quest_poi_points` WHERE `QuestID` = 303037;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(303037, 0, 0, 3303, -1429, 0),
(303037, 1, 0, 3195, -1379, 0),
(303037, 1, 1, 3202, -1392, 0),
(303037, 1, 2, 3218, -1392, 0),
(303037, 1, 3, 3225, -1379, 0),
(303037, 1, 4, 3233, -1216, 0),
(303037, 1, 5, 3226, -1203, 0),
(303037, 1, 6, 3210, -1203, 0),
(303037, 1, 7, 3203, -1216, 0),
(303037, 2, 0, 3046, -2789, 0),
(303037, 3, 0, 2893, -3055, 0),
(303037, 4, 0, 3214, -562, 0),
(303037, 4, 1, 3222, -575, 0),
(303037, 4, 2, 3236, -575, 0),
(303037, 4, 3, 3304, -465, 0),
(303037, 4, 4, 3312, -452, 0),
(303037, 4, 5, 3304, -439, 0),
(303037, 4, 6, 3290, -439, 0),
(303037, 4, 7, 3222, -549, 0),
(303037, 5, 0, 3187, -271, 0),
(303037, 5, 1, 3194, -284, 0),
(303037, 5, 2, 3210, -284, 0),
(303037, 5, 3, 3322, -255, 0),
(303037, 5, 4, 3330, -242, 0),
(303037, 5, 5, 3322, -229, 0),
(303037, 5, 6, 3308, -229, 0),
(303037, 5, 7, 3194, -258, 0),
(303037, 6, 0, 3418, 0, 0),
(303037, 6, 1, 3456, -71, 0),
(303037, 6, 2, 3472, -71, 0),
(303037, 6, 3, 3479, -58, 0),
(303037, 6, 4, 3507, 34, 0),
(303037, 6, 5, 3500, 47, 0),
(303037, 6, 6, 3484, 47, 0),
(303037, 6, 7, 3426, 13, 0),
(303037, 7, 0, 4039, 892, 0),
(303037, 7, 1, 4046, 879, 0),
(303037, 7, 2, 4062, 879, 0),
(303037, 7, 3, 4069, 892, 0),
(303037, 7, 4, 4091, 941, 0),
(303037, 7, 5, 4084, 954, 0),
(303037, 7, 6, 4068, 954, 0),
(303037, 7, 7, 4061, 941, 0);

-- 2. Regroup! (29694)
DELETE FROM `quest_poi_points` WHERE `QuestID` = 29694 AND `Idx1` IN (1, 2, 3);
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(29694, 1, 0, 3114, -786, 18414),
(29694, 2, 0, 3094, -679, 18414),
(29694, 3, 0, 3102, -578, 18414);

-- 3. and 4. levels
UPDATE `creature_template` SET `minlevel` = 180, `maxlevel` = 181, `HealthModifier` = 1.1562, `DamageModifier` = 0.8172 WHERE `entry` = 4305843;
UPDATE `creature_template` SET `minlevel` = 116, `maxlevel` = 116, `HealthModifier` = 1.5418, `DamageModifier` = 1.16406 WHERE `entry` = 3640409;

-- 4. and 5. what they do
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (3640409, 3640762);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (3640409, 3640762) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3640409, 0, 0, 1, 62, 0, 100, 0, 11382, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Gromm''ko - On Gossip Option 0 Selected - Close Gossip'),
(3640409, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 2, 2254, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Gromm''ko - Linked - Set Faction Hostile'),
(3640409, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Gromm''ko - Linked - Attack The Challenger'),
(3640409, 0, 3, 0, 7, 0, 100, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Gromm''ko - On Evade - Set Faction Back'),
(3640762, 0, 0, 1, 10, 0, 100, 0, 2, 6, 1000, 1000, 1, 0, 33, 3640762, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Firelands Egg - Player Within 6 yd - Kill Credit'),
(3640762, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Firelands Egg - Linked - Despawn');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 3640762 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 3640762, 0, 0, 9, 0, 25560, 0, 0, 0, 0, 0, '', 'Firelands Egg - only for players on quest 25560');
