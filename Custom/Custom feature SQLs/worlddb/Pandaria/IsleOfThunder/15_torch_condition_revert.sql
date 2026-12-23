-- Undo of 15_torch_condition.sql
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 136711;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 136711, 0, 0, 31, 0, 3, 69337, 0, 0, 0, 0, '', 'Blessed Torch - only on Mummified Remains (DC)'),
(13, 1, 136711, 0, 1, 31, 0, 3, 69331, 0, 0, 0, 0, '', 'Blessed Torch - only on Mummified Remains (DC)');
