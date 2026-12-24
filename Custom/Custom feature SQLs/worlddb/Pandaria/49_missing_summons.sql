-- Toys, pets and two quest steps that summoned nothing (database: acore_world)
--
-- The spell of the item ran, but the creature it calls was missing on our server. What players notice:
--  * Ten pets that can be bought, fished or looted come out: Panther Cub, Creepy Crate, Alliance and Horde Balloon, Tiny
--    Goldfish, Spawn of G'nathus and the four tiny carp.
--  * Four toys work: Helpful Wikky's Whistle (30 s), Puntable Marmot (15 s, it stands there, no kick), Jin Warmkeg's Brew
--    (a keg for a minute, no drink) and the Foxicopter Controller (steer the flying fox for 45 s).
--  * Darkshore, quest 13580 Soothing the Elements: the totem now appears. Set on top of the reef it gives the credit to the
--    players within 50 yd after 32 s. Until now nobody could finish the quest, nor the ones after it.
--  * Darkshore, quest 13925 An Ounce of Prevention: the Lifebringer Sapling shows the Devouring Presence at the animal
--    for 10 s.
-- None of them can be attacked, fights, drops something or counts as a kill. No client change is needed: the new client
-- has all looks (the old one lacks two, Wikky and the keg, as it lacks the other Pandaria looks).
--
-- Active after a restart of the worldserver. Can be run twice. Way back: 49_missing_summons_revert.sql

START TRANSACTION;

DELETE FROM `creature_template` WHERE `entry` IN (52226, 54128, 54539, 54541, 63559, 70098, 70257, 70258, 70259, 70260, 65096, 65325, 65409, 65562, 3734328, 3734367);
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `speed_walk`,
    `speed_run`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`, `type`,
    `type_flags`, `AIName`, `HealthModifier`, `flags_extra`, `VerifiedBuild`) VALUES
(52226, 'Panther Cub', 1, 1, 0, 35, 1, 0.857143, 2000, 2000, 1, 768, 2048, 12, 0, '', 1, 2, 18414),
(54128, 'Creepy Crate', 1, 1, 0, 35, 1, 0.857143, 2000, 2000, 1, 768, 2048, 12, 0, '', 1, 2, 18414),
(54539, 'Alliance Balloon', 1, 1, 0, 35, 1.38889, 0.857143, 2000, 2000, 1, 768, 2048, 12, 0, '', 1, 2, 18414),
(54541, 'Horde Balloon', 1, 1, 0, 35, 1.38889, 0.857143, 2000, 2000, 1, 768, 2048, 12, 0, '', 1, 2, 18414),
(63559, 'Tiny Goldfish', 1, 1, 0, 35, 1, 1.14286, 2000, 2000, 1, 768, 2048, 12, 0, '', 1, 2, 18414),
(70098, 'Spawn of G''nathus', 1, 1, 0, 35, 1, 1.14286, 2000, 2000, 1, 768, 2048, 12, 0, '', 1, 2, 18414),
(70257, 'Tiny Red Carp', 1, 1, 0, 35, 1, 1.14286, 2000, 2000, 1, 768, 2048, 12, 0, '', 1, 2, 18414),
(70258, 'Tiny Blue Carp', 1, 1, 0, 35, 1, 1.14286, 2000, 2000, 1, 768, 2048, 12, 0, '', 1, 2, 18414),
(70259, 'Tiny Green Carp', 1, 1, 0, 35, 1, 1.14286, 2000, 2000, 1, 768, 2048, 12, 0, '', 1, 2, 18414),
(70260, 'Tiny White Carp', 1, 1, 0, 35, 1, 1.14286, 2000, 2000, 1, 768, 2048, 12, 0, '', 1, 2, 18414),
(65096, 'Helpful Wikky', 1, 1, 0, 35, 1, 1.14286, 2000, 2000, 1, 768, 2048, 7, 0, '', 1, 2, 18414),
(65325, 'Puntable Marmot', 1, 1, 0, 35, 1, 1.14286, 2000, 2000, 1, 768, 2048, 8, 0, '', 1, 2, 18414),
(65409, 'Jin Warmkeg''s Brew', 1, 1, 0, 35, 1, 1.14286, 2000, 2000, 1, 772, 2048, 10, 1074790416, '', 1, 2, 18414),
(65562, 'Foxicopter', 1, 1, 0, 35, 1, 1.14286, 2000, 2000, 1, 768, 2048, 9, 1024, '', 1, 514, 18414),
(3734328, 'Devouring Presence', 20, 20, 0, 190, 1, 1.14286, 2000, 2000, 1, 33555200, 2048, 10, 0, 'SmartAI', 1, 2, 18414),
(3734367, 'Energized Soothing Totem', 1, 1, 0, 35, 1, 1.14286, 2000, 2000, 1, 772, 2048, 10, 0, 'SmartAI', 1, 2, 18414);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (52226, 54128, 54539, 54541, 63559, 70098, 70257, 70258, 70259, 70260, 65096, 65325, 65409, 65562, 3734328, 3734367);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
    `VerifiedBuild`) VALUES
(52226, 0, 502632, 1, 1, 18414),
(54128, 0, 501212, 1, 1, 18414),
(54539, 0, 502738, 1, 1, 18414),
(54541, 0, 502740, 1, 1, 18414),
(63559, 0, 502275, 1, 1, 18414),
(70098, 0, 502994, 1, 1, 18414),
(70257, 0, 502278, 1, 1, 18414),
(70258, 0, 502276, 1, 1, 18414),
(70259, 0, 502277, 1, 1, 18414),
(70260, 0, 502279, 1, 1, 18414),
(65096, 0, 40994, 0.6, 1, 18414),
(65325, 0, 2838, 1, 1, 18414),
(65409, 0, 43567, 0.5, 1, 18414),
(65562, 0, 504767, 1, 1, 18414),
(3734328, 0, 27849, 1, 1, 18414),
(3734367, 0, 4589, 2.3, 1, 18414);

-- the fox flies: 34873 is a plain flying aura, flags_extra 512 keeps the server from taking the flying away on the ground
DELETE FROM `creature_template_addon` WHERE `entry` IN (65562);
INSERT INTO `creature_template_addon` (`entry`, `bytes1`, `bytes2`, `auras`) VALUES
(65562, 0, 1, '34873');

DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (65562);
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`) VALUES
(65562, 1, 1, 2, 0);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (3734328, 3734367);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `action_type`, `action_param1`, `action_param2`,
    `action_param3`, `target_type`, `target_param1`, `target_param2`, `comment`) VALUES
(3734328, 0, 0, 0, 54, 0, 100, 0, 0, 0, 5, 53, 0, 0, 1, 0, 0, 'Devouring Presence - On Just Summoned - Play Emote 53 (DC)'),
(3734367, 0, 0, 0, 54, 0, 100, 0, 0, 0, 80, 373436700, 2, 0, 1, 0, 0, 'Energized Soothing Totem - On Just Summoned at the top of the reef - Run Script (DC)');

DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` IN (373436700);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `action_type`, `action_param1`, `action_param2`,
    `action_param3`, `target_type`, `target_param1`, `target_param2`, `comment`) VALUES
(373436700, 9, 0, 0, 0, 0, 100, 0, 32000, 32000, 33, 3734371, 0, 0, 17, 0, 50, 'Energized Soothing Totem - Actionlist - After 32 s - Quest Credit for players within 50 yd (DC)'),
(373436700, 9, 1, 0, 0, 0, 100, 0, 2000, 2000, 41, 0, 0, 0, 1, 0, 0, 'Energized Soothing Totem - Actionlist - After 2 s - Despawn (DC)');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceId` = 0 AND `SourceEntry` IN (3734367);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `Comment`) VALUES
(22, 1, 3734367, 0, 0, 29, 1, 3724042, 25, 0, 'Energized Soothing Totem - works only within 25 yd of a marker on top of the reef (quest 13580, DC)');

COMMIT;
