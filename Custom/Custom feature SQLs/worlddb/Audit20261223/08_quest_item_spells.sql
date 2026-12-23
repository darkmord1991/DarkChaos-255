-- Ten quest items of the maps 750 and 751 get their use spell, and their quests the credit (2026-12-23)
--
-- Quests 13766, 25411, 25464, 25807, 26861, 27421, 27528, 27530, 28333, 28334 and 28324. The items had no spell because the 15 spells (63578 to 89828) were never brought over from Cataclysm.
-- NEEDS those 15 rows in Spell.dbc of client AND server first. Made simple: the prowlers are not hidden, three lightwells need 15 seconds (one alone 45), no target has to be clicked.
-- Works after a restart. Undo: 08_quest_item_spells.revert.sql

UPDATE `item_template` SET `spellid_1` = 63578 WHERE `entry` = 45545;
UPDATE `item_template` SET `spellid_1` = 74763 WHERE `entry` = 53120;
UPDATE `item_template` SET `spellid_1` = 75192 WHERE `entry` = 54463;
UPDATE `item_template` SET `spellid_1` = 77394 WHERE `entry` = 56016;
UPDATE `item_template` SET `spellid_1` = 83883 WHERE `entry` = 60501;
UPDATE `item_template` SET `spellid_1` = 84964 WHERE `entry` = 61036;
UPDATE `item_template` SET `spellid_1` = 85555 WHERE `entry` = 61369;
UPDATE `item_template` SET `spellid_1` = 85590 WHERE `entry` = 61375;
UPDATE `item_template` SET `spellid_1` = 89822 WHERE `entry` = 63513;
UPDATE `item_template` SET `spellid_1` = 89809 WHERE `entry` = 63514;
-- the oilcan is used up
UPDATE `item_template` SET `spellid_1` = 89828, `spellcharges_1` = -1 WHERE `entry` = 63515;

-- Baron Geddon: the server's own rows of the two spells come before Spell.dbc
UPDATE `spell_dbc` SET `ImplicitTargetA_1` = 38 WHERE `ID` = 75192;
UPDATE `spell_dbc` SET `Effect_1` = 3, `ImplicitTargetA_1` = 25, `RangeIndex` = 7 WHERE `ID` = 75193;

-- the lightwell
DELETE FROM `creature_template` WHERE `entry` = 3645921;
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `faction`, `unit_class`, `unit_flags`, `type`, `AIName`) VALUES (3645921, 'Argent Lightwell', 1, 1, 35, 1, 516, 10, 'SmartAI');
DELETE FROM `creature_template_model` WHERE `CreatureID` = 3645921;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES (3645921, 0, 27769, 1, 1, 0);

-- eight Talonbranch Prowlers, at the level of the shredders next to them
UPDATE `creature_template` SET `minlevel` = 98, `maxlevel` = 99, `exp` = 2, `HealthModifier` = 1.0208, `DamageModifier` = 1.35745 WHERE `entry` = 3748311;
DELETE FROM `creature` WHERE `id` = 3748311 AND `guid` BETWEEN 3886001 AND 3886008;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(3886001, 3748311, 750, 1, 1, 0, 6624.85, -1246.25, 450.841, 0.00629541, 60, 5, 1, 'quest 28334'),
(3886002, 3748311, 750, 1, 1, 0, 6647.4, -1239.6, 456.793, 0.287154, 60, 5, 1, 'quest 28334'),
(3886003, 3748311, 750, 1, 1, 0, 6641.68, -1272.2, 455.046, 1.13932, 60, 5, 1, 'quest 28334'),
(3886004, 3748311, 750, 1, 1, 0, 6550.45, -1350.92, 438.099, 4.54617, 60, 5, 1, 'quest 28334'),
(3886005, 3748311, 750, 1, 1, 0, 6634.92, -1380.8, 462.624, 2.23852, 60, 5, 1, 'quest 28334'),
(3886006, 3748311, 750, 1, 1, 0, 6521.58, -1448.15, 438.164, 0.464658, 60, 5, 1, 'quest 28334'),
(3886007, 3748311, 750, 1, 1, 0, 6628.13, -1318.1, 455.42, 3.70847, 60, 5, 1, 'quest 28334'),
(3886008, 3748311, 750, 1, 1, 0, 6650.98, -1313.56, 459.867, 3.62814, 60, 5, 1, 'quest 28334');

-- scripts
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (3633767, 3641300, 3645486, 3645487, 3645488, 3645886, 3645893, 3645895);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `id` BETWEEN 20 AND 22 AND `entryorguid` IN (44930, 44931, 3633767, 3639974, 3640147, 3641300, 3645486, 3645487, 3645488, 3645851, 3645886, 3645893, 3645895, 3645921, 3748259, 4148319);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `target_type`, `target_param1`, `comment`) VALUES
(44930, 0, 20, 0, 8, 0, 100, 0, 83883, 0, 0, 0, 33, 44930, 0, 7, 0, 'DC quest item: Stormstone: credit'),
(44931, 0, 20, 0, 8, 0, 100, 0, 83883, 0, 0, 0, 33, 44931, 0, 7, 0, 'DC quest item: Stormstone: credit'),
(3633767, 0, 20, 21, 8, 0, 100, 0, 63579, 0, 0, 0, 33, 3633767, 0, 7, 0, 'DC quest item: closed by Gnarl''s Bough: credit'),
(3633767, 0, 21, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 1000, 0, 1, 0, 'DC quest item: closed: gone until its respawn'),
(3639974, 0, 20, 21, 8, 0, 100, 0, 74763, 0, 0, 0, 33, 40099, 0, 7, 0, 'DC quest item: Bottled Bileberry Brew on the corpse: credit'),
(3639974, 0, 21, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 2000, 0, 1, 0, 'DC quest item: corpse used'),
(3640147, 0, 20, 0, 8, 0, 100, 0, 75193, 0, 0, 0, 33, 40334, 0, 7, 0, 'DC quest item: each second of the Flameseer''s Staff: credit'),
(3641300, 0, 20, 0, 8, 0, 100, 0, 77394, 0, 0, 0, 33, 41310, 0, 7, 0, 'DC quest item: Herald''s Incense: credit'),
(3645486, 0, 20, 0, 8, 0, 100, 0, 84964, 0, 0, 0, 33, 3645486, 0, 7, 0, 'DC quest item: Rayne''s Seeds: credit'),
(3645487, 0, 20, 0, 8, 0, 100, 0, 84964, 0, 0, 0, 33, 3645487, 0, 7, 0, 'DC quest item: Rayne''s Seeds: credit'),
(3645488, 0, 20, 0, 8, 0, 100, 0, 84964, 0, 0, 0, 33, 3645488, 0, 7, 0, 'DC quest item: Rayne''s Seeds: credit'),
(3645851, 0, 20, 0, 8, 0, 100, 0, 85555, 0, 0, 0, 41, 3000, 0, 1, 0, 'DC quest item: burnt corpse is gone after 3 s'),
(3645886, 0, 20, 0, 8, 0, 100, 0, 85593, 0, 0, 0, 63, 1, 1, 1, 0, 'DC quest item: one more hit by an Argent Lightwell'),
(3645886, 0, 21, 22, 77, 0, 100, 0, 1, 45, 0, 0, 33, 3645886, 0, 18, 30, 'DC quest item: 45 hits (three lightwells: 15 s): credit for the players around'),
(3645886, 0, 22, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 1000, 0, 1, 0, 'DC quest item: destroyed'),
(3645893, 0, 20, 0, 8, 0, 100, 0, 85593, 0, 0, 0, 63, 1, 1, 1, 0, 'DC quest item: one more hit by an Argent Lightwell'),
(3645893, 0, 21, 22, 77, 0, 100, 0, 1, 45, 0, 0, 33, 3645886, 0, 18, 30, 'DC quest item: 45 hits (three lightwells: 15 s): credit for the players around'),
(3645893, 0, 22, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 1000, 0, 1, 0, 'DC quest item: destroyed'),
(3645895, 0, 20, 0, 8, 0, 100, 0, 85593, 0, 0, 0, 63, 1, 1, 1, 0, 'DC quest item: one more hit by an Argent Lightwell'),
(3645895, 0, 21, 22, 77, 0, 100, 0, 1, 45, 0, 0, 33, 3645886, 0, 18, 30, 'DC quest item: 45 hits (three lightwells: 15 s): credit for the players around'),
(3645895, 0, 22, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 1000, 0, 1, 0, 'DC quest item: destroyed'),
(3645921, 0, 20, 0, 60, 0, 100, 0, 1000, 1000, 1000, 1000, 11, 85593, 2, 1, 0, 'DC quest item: Light Barrage every second'),
(3748259, 0, 20, 0, 8, 0, 100, 0, 89828, 0, 0, 0, 33, 3748330, 0, 7, 0, 'DC quest item: oiled: credit'),
(4148319, 0, 20, 0, 8, 0, 100, 0, 89756, 0, 0, 0, 33, 48290, 0, 7, 0, 'DC quest item: each sample taken: credit');

-- who the spells may hit
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (63578, 74763, 75192, 77394, 83883, 84964, 85555, 85593, 89822, 89828);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 63578, 0, 0, 31, 0, 3, 3633767, 0, 0, 0, 0, '', 'Gnarl''s Bough: its quest target'),
(13, 1, 74763, 0, 0, 31, 0, 3, 3639974, 0, 0, 0, 0, '', 'Subjugate: its quest target'),
(13, 1, 74763, 0, 0, 36, 0, 0, 0, 0, 1, 0, 0, '', 'Subjugate: dead ones only'),
(13, 1, 75192, 0, 0, 31, 0, 3, 3640147, 0, 0, 0, 0, '', 'Weakening: its quest target'),
(13, 2, 77394, 0, 0, 31, 0, 3, 3641300, 0, 0, 0, 0, '', 'A Prayer for Aviana: its quest target'),
(13, 1, 83883, 0, 0, 31, 0, 3, 44930, 0, 0, 0, 0, '', 'Disrupt Gate: its quest target'),
(13, 1, 83883, 0, 1, 31, 0, 3, 44931, 0, 0, 0, 0, '', 'Disrupt Gate: its quest target'),
(13, 1, 84964, 0, 0, 31, 0, 3, 3645486, 0, 0, 0, 0, '', 'Rayne''s Seed: its quest target'),
(13, 1, 84964, 0, 1, 31, 0, 3, 3645487, 0, 0, 0, 0, '', 'Rayne''s Seed: its quest target'),
(13, 1, 84964, 0, 2, 31, 0, 3, 3645488, 0, 0, 0, 0, '', 'Rayne''s Seed: its quest target'),
(13, 1, 85555, 0, 0, 31, 0, 3, 3645851, 0, 0, 0, 0, '', 'Burn Corpse: its quest target'),
(13, 1, 85555, 0, 0, 36, 0, 0, 0, 0, 1, 0, 0, '', 'Burn Corpse: dead ones only'),
(13, 1, 85555, 0, 0, 1, 0, 85555, 0, 0, 1, 0, 0, '', 'Burn Corpse: not burnt yet'),
(13, 1, 85593, 0, 0, 31, 0, 3, 3645886, 0, 0, 0, 0, '', 'Light Barrage: its quest target'),
(13, 1, 85593, 0, 1, 31, 0, 3, 3645893, 0, 0, 0, 0, '', 'Light Barrage: its quest target'),
(13, 1, 85593, 0, 2, 31, 0, 3, 3645895, 0, 0, 0, 0, '', 'Light Barrage: its quest target'),
(13, 1, 89822, 0, 0, 31, 0, 3, 3748310, 0, 0, 0, 0, '', 'Grab Oil Balloon: its quest target'),
(13, 1, 89828, 0, 0, 31, 0, 3, 3748259, 0, 0, 0, 0, '', 'Oil Shredder: its quest target');

-- Studies in Lethality (28324) waited for a quest nobody can take (28251): 28324, now it opens with its item
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` = 28324;
