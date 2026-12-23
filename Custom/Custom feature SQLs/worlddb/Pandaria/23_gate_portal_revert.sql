-- Undo of 23_gate_portal.sql: no visible portal at the Gate's entrance, and Xuen's two conditions as they were on 2026-12-22.

DELETE FROM `gameobject` WHERE `guid` = 4423543 AND `id` = 212899;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 64528 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 64528, 0, 0, 9, 0, 31394, 0, 0, 0, 0, 0, '', 'Xuen - only while quest 31394 is taken'),
(22, 1, 64528, 0, 1, 9, 0, 31395, 0, 0, 0, 0, 0, '', 'Xuen - only while quest 31395 is taken');
