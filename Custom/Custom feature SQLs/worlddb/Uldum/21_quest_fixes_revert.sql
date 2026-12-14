-- DarkChaos: Uldum - revert of 21_quest_fixes.sql (the values before Uldum quest fix 21, read from acore_world on
-- 2026-12-12). Needs a worldserver restart, like the fixes.

UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 11967 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12058 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12121 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12231 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12354 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12356 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12358 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12361 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12403 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12441 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12591 AND `OptionID` = 0;

UPDATE `creature_template` SET `gossip_menu_id` = 12359 WHERE `entry` = 47715;
UPDATE `creature_template` SET `gossip_menu_id` = 12360 WHERE `entry` = 47930;
UPDATE `quest_template` SET `LogDescription` = 'Kill the Obsidian Colossus.' WHERE `ID` = 27748;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 4518000 AND `source_type` = 9 AND `id` = 3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4518000 AND `source_type` = 9 AND `id` = 4;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4518000 AND `source_type` = 9 AND `id` = 5;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4715800 AND `source_type` = 9 AND `id` = 3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4794000 AND `source_type` = 9 AND `id` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4794000 AND `source_type` = 9 AND `id` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4794000 AND `source_type` = 9 AND `id` = 3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4852800 AND `source_type` = 9 AND `id` = 4;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4852800 AND `source_type` = 9 AND `id` = 5;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4852800 AND `source_type` = 9 AND `id` = 6;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45874 AND `source_type` = 0 AND `id` = 2;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 11967 AND `SourceEntry` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12058 AND `SourceEntry` = 1;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12121 AND `SourceEntry` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12231 AND `SourceEntry` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12354 AND `SourceEntry` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12356 AND `SourceEntry` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12358 AND `SourceEntry` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12361 AND `SourceEntry` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12403 AND `SourceEntry` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12441 AND `SourceEntry` = 0;
