-- Revert of 31_quest_item_spells_2.sql (map 752): removes its rows; the Cursed Engineer's AIName back to the value
-- read on 2026-12-18 (''). Neltharion's lists 4661700-4661702 (08_) stay.

DELETE FROM `smart_scripts` WHERE `entryorguid` = 46617 AND `source_type` = 0 AND `id` IN (0, 1, 2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46682 AND `source_type` = 0 AND `id` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (4668200, 4668201, 4668202) AND `source_type` = 9;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 46617 AND `AIName` = 'SmartAI';
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 87020;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 87122;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 87125;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 87126;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 88236;
DELETE FROM `creature_template` WHERE `entry` = 46682;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 46682;
