-- Five quests of the Broken Isles that nobody finished in the first night
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- Minion! Kill Them! (38232, Azsuna): the Olive Sprigs could not be used, their Wild Olive was not marked as an item of the quest
UPDATE `gameobject_loot_template` SET `QuestRequired` = 1 WHERE `Entry` = 240346 AND `Item` = 122447;

-- Poisoned Crops (39272, Highmountain): the Poison Idols counted as enemies, so nobody could click them
UPDATE `creature_template` SET `faction` = 35 WHERE `entry` IN (99433, 99434, 99435, 99436);

-- Pump it Up (38358, Stormheim): the Volatile Barrels had an empty lock, now the plain one for opening by hand
UPDATE `gameobject_template` SET `Data0` = 1690 WHERE `entry` IN (240600, 249829);

-- The Windrunner's Fate (38360, Stormheim): untying Dread-Captain Tattersail counts by her own script too, bots only know that way
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 91904;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91904 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(91904, 0, 0, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 91904, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Dread-Captain Tattersail - On Spell Click - Quest Credit ''The Windrunner''s Fate'' (DC)');

-- Dances With Ravenbears (42447, Stormheim): Nithogg only shows himself at the end of the dance, he cannot be attacked any more (bots ran to him and missed the credit)
UPDATE `creature_template` SET `faction` = 35, `unit_flags` = `unit_flags` | 770 WHERE `entry` = 107544;
