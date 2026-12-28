-- Undo of 10_thunderdrome.sql
UPDATE `quest_template_addon` SET `SpecialFlags` = 0, `PrevQuestID` = 0 WHERE `ID` IN (25067, 25094, 25095, 25513, 25591);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 39034;
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` IN (39034, 39075, 39148, 39149, 40875, 40876, 41077, 41083)) OR (`source_type` = 9 AND `entryorguid` IN (3903400, 3903401, 3903402, 3903403, 3903404, 4087500, 4087501, 4087600, 4087601));
DELETE FROM `creature_text` WHERE `CreatureID` IN (39034, 39075, 39148, 40875, 40876);
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (39075, 40876);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (39075, 39148, 39149, 39374, 40875, 40876, 41077, 41083);
DELETE FROM `creature_template` WHERE `entry` IN (39075, 39148, 39149, 39374, 40875, 40876, 41077, 41083);
