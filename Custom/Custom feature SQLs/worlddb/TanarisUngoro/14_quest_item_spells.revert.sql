-- DarkChaos: Tanaris / Un'Goro (map 752) fix 14 - REVERT of the quest item spells SQL (2026-12-18).
-- Removes the rows 14_quest_item_spells.sql adds and puts AIName back. Before the fix none of these rows existed
-- and the five templates had AIName ''. The spells stay in Spell.dbc; they just do nothing again.
-- Run alone, then restart the worldserver.

UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (38202, 38660, 38662, 38665, 4209163) AND `AIName` = 'SmartAI';

DELETE FROM `smart_scripts` WHERE `entryorguid` = 38202 AND `source_type` = 0 AND `id` IN (0, 1);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (38660, 38662, 38665) AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (4205419, 4205426, 4205429) AND `source_type` = 0 AND `id` IN (1, 2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4205471 AND `source_type` = 0 AND `id` BETWEEN 2 AND 6;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4205472 AND `source_type` = 0 AND `id` BETWEEN 1 AND 5;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4205473 AND `source_type` = 0 AND `id` BETWEEN 13 AND 17;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4205474 AND `source_type` = 0 AND `id` BETWEEN 1 AND 5;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4205475 AND `source_type` = 0 AND `id` BETWEEN 12 AND 16;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (4209163, 4209166) AND `source_type` = 0 AND `id` IN (1, 2);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (4206517, 4206518, 4206527) AND `source_type` = 0 AND `id` = 3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4206519 AND `source_type` = 0 AND `id` = 4;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2 AND `SourceId` = 0
    AND `SourceEntry` IN (4205419, 4205426, 4205429);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (71349, 72520);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` IN (71969, 71978);

DELETE FROM `item_loot_template` WHERE `Entry` = 50238 AND `Item` = 50236;
