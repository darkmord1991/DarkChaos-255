-- Incense, spittoon, stacks to break and the scarecrow (database: acore_world)
--
-- ONLY AFTER the client step: these eight need the new rows in CreatureDisplayInfo.dbc and CreatureModelData.dbc
-- on the server and in the client. Without them the server skips their looks and the spells
-- go on doing nothing. What players notice:
--  * Kun-Lai Summit: incense that is lit burns and smokes for 30 s (22 Lucky Burlap Incense, 6 Snow Lily Incense, quest
--    30617 Roadside Assistance). Without that end every click would leave one in the world for good.
--  * Toys: Silversage Incense (20 s), Shushen's Spittoon (1 min), the stacks of boards, bamboo and blocks (5 min, they
--    cannot be broken) and the Pandaren Scarecrow (2.5 min).
-- None of them can be attacked, moves, drops something or counts as a kill.
--
-- Active after a restart of the worldserver. Can be run twice. Way back: 57_new_looks_revert.sql

START TRANSACTION;

DELETE FROM `creature_template` WHERE `entry` IN (60831, 60956, 65298, 65334, 66024, 66037, 66038, 66768);
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `speed_walk`,
    `speed_run`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`, `type`,
    `type_flags`, `AIName`, `HealthModifier`, `flags_extra`, `VerifiedBuild`) VALUES
(60831, 'Burning Incense', 1, 1, 0, 35, 1, 1.14286, 2000, 2000, 1, 772, 2048, 10, 1074790416, 'SmartAI', 1, 2, 18414),
(60956, 'Snow Lily Incense', 1, 1, 0, 35, 1, 1.14286, 2000, 2000, 1, 772, 2048, 10, 1074790416, 'SmartAI', 1, 2, 18414),
(65298, 'Silversage Incense', 1, 1, 0, 35, 1, 1.14286, 2000, 2000, 1, 772, 2048, 10, 1074790416, '', 1, 2, 18414),
(65334, 'Shushen''s Spittoon', 1, 1, 0, 35, 1, 1.14286, 2000, 2000, 1, 772, 2048, 10, 1074790416, '', 1, 2, 18414),
(66024, 'Breakable Wooden Board', 1, 1, 0, 35, 1, 1.14286, 2000, 2000, 1, 772, 2048, 10, 1074790416, '', 1, 2, 18414),
(66037, 'Breakable Bamboo Board', 1, 1, 0, 35, 1, 1.14286, 2000, 2000, 1, 772, 2048, 10, 1074790416, '', 1, 2, 18414),
(66038, 'Breakable Stack of Blocks', 1, 1, 0, 35, 1, 1.14286, 2000, 2000, 1, 772, 2048, 10, 1074790416, '', 1, 2, 18414),
(66768, 'Pandaren Scarecrow', 1, 1, 0, 35, 1, 1.14286, 2000, 2000, 1, 772, 2048, 10, 1074790416, '', 1, 2, 18414);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (60831, 60956, 65298, 65334, 66024, 66037, 66038, 66768);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
    `VerifiedBuild`) VALUES
(60831, 0, 41007, 1, 1, 18414),
(60831, 1, 41008, 1, 1, 18414),
(60956, 0, 41007, 1, 1, 18414),
(60956, 1, 41008, 1, 1, 18414),
(65298, 0, 41007, 1, 1, 18414),
(65298, 1, 41008, 1, 1, 18414),
(65334, 0, 43890, 1, 1, 18414),
(66024, 0, 44743, 1, 1, 18414),
(66037, 0, 44750, 1, 1, 18414),
(66038, 0, 44751, 1, 1, 18414),
(66768, 0, 45436, 1, 1, 18414);

DELETE FROM `creature_model_info` WHERE `DisplayID` IN (41007, 41008, 43890, 44743, 44750, 44751, 45436);
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`,
    `VerifiedBuild`) VALUES
(41007, 0.306, 1.5, 2, 0, 18414),
(41008, 0.306, 1.5, 2, 0, 18414),
(43890, 0.306, 1.5, 2, 0, 18414),
(44743, 0.306, 1.5, 2, 0, 18414),
(44750, 0.306, 1.5, 2, 0, 18414),
(44751, 0.306, 1.5, 2, 0, 18414),
(45436, 0.306, 1.5, 2, 0, 18414);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (60831, 60956);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `action_type`, `action_param1`, `action_param2`,
    `action_param3`, `target_type`, `target_param1`, `target_param2`, `comment`) VALUES
(60831, 0, 0, 0, 54, 0, 100, 0, 0, 0, 41, 30000, 0, 0, 1, 0, 0, 'Burning Incense - On Just Summoned - Despawn in 30 s (DC)'),
(60956, 0, 0, 0, 54, 0, 100, 0, 0, 0, 41, 30000, 0, 0, 1, 0, 0, 'Snow Lily Incense - On Just Summoned - Despawn in 30 s (DC)');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceId` = 0 AND `SourceEntry` IN (117821, 118131);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `Comment`) VALUES
(13, 1, 117821, 0, 0, 31, 0, 5, 211539, 0, 'Burning Burlap Incense - the smoke stands on the incense that was lit (DC)'),
(13, 1, 118131, 0, 0, 31, 0, 5, 211568, 0, 'Snow Lily Incense - the smoke stands on the incense that was lit (DC)');

COMMIT;
