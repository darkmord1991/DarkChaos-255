-- Revert of 23_quest_item_spells.sql (map 753): removes its rows; AIName back to the value read on 2026-12-13 ('').

DELETE FROM `smart_scripts` WHERE `entryorguid` = 45862 AND `source_type` = 0 AND `id` IN (1, 2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45863 AND `source_type` = 0 AND `id` IN (1, 2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45864 AND `source_type` = 0 AND `id` IN (1, 2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45865 AND `source_type` = 0 AND `id` IN (1, 2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46321 AND `source_type` = 0 AND `id` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46849 AND `source_type` = 0 AND `id` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47186 AND `source_type` = 0 AND `id` IN (0, 1, 2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47855 AND `source_type` = 0 AND `id` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49144 AND `source_type` = 0 AND `id` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49380 AND `source_type` = 0 AND `id` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49381 AND `source_type` = 0 AND `id` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49548 AND `source_type` = 0 AND `id` IN (1);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (46849, 47186) AND `AIName` = 'SmartAI';
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 85389;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 85478;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 85481;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 86873;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 87250;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 87937;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 89008;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 89557;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 91976;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 92245;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 92317;
DELETE FROM `spell_target_position` WHERE `ID` = 86873 AND `EffectIndex` = 0;
