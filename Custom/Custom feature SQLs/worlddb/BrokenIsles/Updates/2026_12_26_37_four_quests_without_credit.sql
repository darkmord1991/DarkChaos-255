-- Broken Isles: four quests nobody could finish, players included (world database). Takes effect at the next server start.

-- 39860 Rite of Blood: the click on Navarrogg gives the first goal.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 95259 AND `source_type` = 0 AND `id` = 4;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(95259, 0, 4, 0, 8, 0, 100, 0, 192482, 0, 0, 0, 0, 33, 95259, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Navarrogg - On Spellhit \'Preparing for Ritual\' - Quest Credit \'Rite of Blood\'');

-- 39578 Titanic Showdown: walking up to Huln at the marker gives the first goal.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96318 AND `source_type` = 0 AND `id` = 10;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(96318, 0, 10, 0, 10, 0, 100, 0, 2, 20, 1000, 1000, 1, 33, 96318, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Huln Highmountain - Out of Combat Line of Sight - Quest Credit \'Titanic Showdown\'');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 11 AND `SourceEntry` = 96318 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 11, 96318, 0, 0, 9, 0, 39578, 0, 0, 0, 0, 0, '', 'Huln Highmountain - credit only with quest Titanic Showdown'),
(22, 11, 96318, 0, 0, 31, 1, 3, 96318, 5725047, 0, 0, 0, '', 'Huln Highmountain - credit only from the one beside the vision');

-- 40325 Scenes from a Memory: the credit at the end of the scene reaches 40 yards instead of 15.
UPDATE `smart_scripts` SET `target_param1` = 40 WHERE `entryorguid` = 9714002 AND `source_type` = 9 AND `id` = 22 AND `action_type` = 33;

-- 41258 Fruit of the Doom: the bowls take a Shadowbloom, which no one could pick up. The giver hands one out now, the flowers give one too.
UPDATE `quest_template` SET `StartItem` = 134014, `ItemDrop1` = 134014, `ItemDropQuantity1` = 1 WHERE `ID` = 41258;
UPDATE `quest_template_addon` SET `ProvidedItemCount` = 1 WHERE `ID` = 41258;
