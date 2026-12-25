-- Way back of 11_duel_and_relief.sql (database: acore_world). Active after a restart of the worldserver.
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 3645162;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 11943 AND `OptionID` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 11943 AND `SourceEntry` = 0;
DELETE FROM `creature_text` WHERE `CreatureID` = 3645162;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3645162 AND `source_type` = 0;
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` IN (42788, 44352, 44353) AND `source_type` = 0 AND `id` = 0 AND `event_type` = 10;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (42788, 44352, 44353) AND `source_type` = 0 AND `id` = 10;
UPDATE `creature_template` SET `faction` = 120 WHERE `entry` = 4308391;
