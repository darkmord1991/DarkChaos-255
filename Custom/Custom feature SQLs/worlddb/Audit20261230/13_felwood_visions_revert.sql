-- Undo of 13_felwood_visions.sql

UPDATE `quest_template_addon` SET `SpecialFlags` = 0, `PrevQuestID` = 0 WHERE `ID` IN (28218, 28256, 28257);

UPDATE `creature_template` SET `ScriptName` = '' WHERE `entry` = 3747923;

DELETE FROM `gameobject_template` WHERE `entry` = 3947812;
DELETE FROM `creature_text` WHERE `CreatureID` IN (3747733, 3747735, 3747819, 3747917, 3748134, 3748135);
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (3747733, 3747735, 3747819);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (3747733, 3747735, 3747795, 3747800, 3747802, 3747819, 3747917, 3748134, 3748135);
DELETE FROM `creature_template` WHERE `entry` IN (3747733, 3747735, 3747795, 3747800, 3747802, 3747819, 3747917, 3748134, 3748135);
