-- Undo of 08_trainer_texts.sql

DELETE FROM `creature_text` WHERE `CreatureID` = 3640434 AND `GroupID` IN (1, 2);
