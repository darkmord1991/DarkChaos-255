-- Undo of 2026_12_26_37_four_quests_without_credit.sql (world database).
DELETE FROM `smart_scripts` WHERE `entryorguid` = 95259 AND `source_type` = 0 AND `id` = 4;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96318 AND `source_type` = 0 AND `id` = 10;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 11 AND `SourceEntry` = 96318 AND `SourceId` = 0;
UPDATE `smart_scripts` SET `target_param1` = 15 WHERE `entryorguid` = 9714002 AND `source_type` = 9 AND `id` = 22 AND `action_type` = 33;
UPDATE `quest_template` SET `StartItem` = 0, `ItemDrop1` = 0, `ItemDropQuantity1` = 0 WHERE `ID` = 41258;
UPDATE `quest_template_addon` SET `ProvidedItemCount` = 0 WHERE `ID` = 41258;
