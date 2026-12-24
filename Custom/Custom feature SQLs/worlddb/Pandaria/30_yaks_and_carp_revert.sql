-- Undo of 30_yaks_and_carp.sql.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 59319 AND `SourceEntry` = 46598;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 60367 AND `SourceId` = 0;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (59319, 60367);
UPDATE `creature_template` SET `AIName` = '', `faction` = 7 WHERE `entry` = 59319;
UPDATE `creature_template` SET `AIName` = '', `faction` = 7, `npcflag` = 0 WHERE `entry` = 60367;
