-- Eight more quest items get their use spell, and their quests the credit (2026-12-23)
--
-- Quests 13595, 26375, 27168, 27420, 27467, 28370, 28383 and 28387 (maps 646, 750, 751). The items had no spell because the eight spells (62506 to 90156) were never brought over from Cataclysm.
-- NEEDS those eight rows in Spell.dbc of client AND server first. Made simple: no control rune is needed for the Plague Disseminators, no released soul turns on the player.
-- Works after a restart. Undo: 10_quest_item_spells_2.revert.sql

UPDATE `item_template` SET `spellid_1` = 80351 WHERE `entry` = 58254;
UPDATE `item_template` SET `spellid_1` = 62506 WHERE `entry` = 44967;
UPDATE `item_template` SET `spellid_1` = 84375 WHERE `entry` = 60861;
UPDATE `item_template` SET `spellid_1` = 84973 WHERE `entry` = 61038;
UPDATE `item_template` SET `spellid_1` = 85252 WHERE `entry` = 61302;
UPDATE `item_template` SET `spellid_1` = 89892 WHERE `entry` = 64301;
UPDATE `item_template` SET `spellid_1` = 90114 WHERE `entry` = 63698;
UPDATE `item_template` SET `spellid_1` = 90156 WHERE `entry` = 64300;

-- scripts
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (3733183, 3645475, 3645695, 3748317, 3748454);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `id` BETWEEN 40 AND 43 AND `entryorguid` IN (42900, 3645166, 3645475, 3645695, 3733183, 3748317, 3748454);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
(42900, 0, 40, 41, 8, 0, 100, 0, 80351, 0, 2000, 2000, 33, 42900, 0, 7, 'DC quest item: chain smashed: credit'),
(42900, 0, 41, 0, 61, 0, 100, 0, 0, 0, 0, 0, 80, 4290000, 2, 1, 'DC quest item: looks around and runs off'),
(3645166, 0, 40, 43, 8, 0, 100, 0, 84375, 0, 2000, 2000, 33, 3645166, 0, 7, 'DC quest item: released: credit'),
(3645166, 0, 43, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 1500, 0, 1, 'DC quest item: gone until its respawn'),
(3645475, 0, 40, 43, 8, 0, 100, 0, 84973, 0, 2000, 2000, 33, 3645475, 0, 7, 'DC quest item: destroyed: credit'),
(3645475, 0, 43, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 2500, 0, 1, 'DC quest item: gone until its respawn'),
(3645695, 0, 40, 43, 8, 0, 100, 0, 85252, 0, 2000, 2000, 33, 3645695, 0, 7, 'DC quest item: blade buried: credit'),
(3645695, 0, 43, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 1500, 0, 1, 'DC quest item: gone until its respawn'),
(3733183, 0, 40, 0, 8, 0, 100, 0, 62506, 0, 2000, 2000, 33, 3733183, 0, 7, 'DC quest item: burnt: credit'),
(3748317, 0, 40, 43, 8, 0, 100, 0, 89892, 0, 2000, 2000, 33, 3748317, 0, 7, 'DC quest item: ignited: credit'),
(3748317, 0, 43, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 4000, 0, 1, 'DC quest item: gone until its respawn'),
(3748454, 0, 40, 43, 8, 0, 100, 0, 90114, 0, 2000, 2000, 33, 3748454, 0, 7, 'DC quest item: captured: credit'),
(3748454, 0, 41, 43, 8, 0, 100, 0, 90156, 0, 2000, 2000, 33, 3748454, 0, 7, 'DC quest item: captured: credit'),
(3748454, 0, 43, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 500, 0, 1, 'DC quest item: gone until its respawn');

-- who the spells may hit
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (62506, 80351, 84973, 89892, 90114, 90156)) OR (`SourceTypeOrReferenceId` = 17 AND `SourceEntry` IN (84375, 85252));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 62506, 0, 0, 31, 0, 3, 3733183, 0, 0, 0, 0, '', 'DC: Bottle of Wildfire: its quest target'),
(13, 1, 80351, 0, 0, 31, 0, 3, 42900, 0, 0, 0, 0, '', 'DC: Smash Chain: its quest target'),
(13, 1, 84973, 0, 0, 31, 0, 3, 3645475, 0, 0, 0, 0, '', 'DC: Overcharge: its quest target'),
(13, 1, 89892, 0, 0, 31, 0, 3, 3748317, 0, 0, 0, 0, '', 'DC: Throw Bomb: its quest target'),
(13, 1, 90114, 0, 0, 31, 0, 3, 3748454, 0, 0, 0, 0, '', 'DC: Capture Wisp: its quest target'),
(13, 1, 90156, 0, 0, 31, 0, 3, 3748454, 0, 0, 0, 0, '', 'DC: Capture Wisp: its quest target'),
(17, 0, 84375, 0, 0, 31, 1, 3, 3645166, 0, 0, 0, 0, '', 'DC: Holy Thurible: only on its quest target'),
(17, 0, 85252, 0, 0, 31, 1, 3, 3645695, 0, 0, 0, 0, '', 'DC: Bury Blade: only on its quest target');
