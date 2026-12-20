-- Revert of 30_quest_item_spells_2.sql (map 753): removes its rows; AIName back to the value read on 2026-12-18 ('')
-- for the Pyrewing and the two spirits. The shrine markers' 19_ walk-up rows (id 0) stay.

DELETE FROM `smart_scripts` WHERE `entryorguid` = 46141 AND `source_type` = 0 AND `id` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47823 AND `source_type` = 0 AND `id` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47824 AND `source_type` = 0 AND `id` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47838 AND `source_type` = 0 AND `id` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47839 AND `source_type` = 0 AND `id` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47840 AND `source_type` = 0 AND `id` IN (1);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (46141, 47823, 47824) AND `AIName` = 'SmartAI';
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 85784;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 88914;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 88983;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 91787;
DELETE FROM `event_scripts` WHERE `id` = 26466;
