-- Undo of 10_drops_and_lines.sql (acore_world)

DELETE FROM `creature_loot_template` WHERE `Entry` = 3608560 AND `Item` = 61313 AND `Reference` = 0 AND `GroupId` = 0;
DELETE FROM `creature_loot_template` WHERE `Entry` = 3608561 AND `Item` = 61313 AND `Reference` = 0 AND `GroupId` = 0;
DELETE FROM `creature_loot_template` WHERE `Entry` = 3608562 AND `Item` = 61313 AND `Reference` = 0 AND `GroupId` = 0;
DELETE FROM `creature_loot_template` WHERE `Entry` = 3610822 AND `Item` = 61313 AND `Reference` = 0 AND `GroupId` = 0;
DELETE FROM `creature_loot_template` WHERE `Entry` = 4101541 AND `Item` = 2859 AND `Reference` = 0 AND `GroupId` = 0;
DELETE FROM `creature_loot_template` WHERE `Entry` = 4102248 AND `Item` = 64380 AND `Reference` = 0 AND `GroupId` = 0;
DELETE FROM `creature_loot_template` WHERE `Entry` = 4305840 AND `Item` = 18960 AND `Reference` = 0 AND `GroupId` = 0;
DELETE FROM `creature_loot_template` WHERE `Entry` = 4309776 AND `Item` = 63423 AND `Reference` = 0 AND `GroupId` = 0;
DELETE FROM `creature_loot_template` WHERE `Entry` = 4309779 AND `Item` = 63423 AND `Reference` = 0 AND `GroupId` = 0;

DELETE FROM `creature_text` WHERE `CreatureID` = 58410 AND `GroupID` = 0 AND `ID` = 0;
DELETE FROM `creature_text` WHERE `CreatureID` = 64244 AND `GroupID` = 0 AND `ID` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 5841000 AND `source_type` = 9 AND `id` IN (0, 1, 2, 3);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(5841000, 9, 0, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Script - Say Text 0'),
(5841000, 9, 1, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Script - Say Text 1'),
(5841000, 9, 2, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Script - Say Text 2'),
(5841000, 9, 3, 0, 0, 0, 100, 0, 9000, 9000, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Script - Say Text 3');
