-- Blessed Torch (item 93751, spell 136711, Isle of Thunder): the spell has one chosen target, so the server ignored its conditions of kind 13 (area targets)
-- and named them at every start. As conditions of kind 17 they work: the torch burns only the Mummified Remains (69337, 69331).
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 136711;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 136711, 0, 0, 31, 1, 3, 69337, 0, 0, 12, 0, '', 'Blessed Torch - only on Mummified Remains (DC)'),
(17, 0, 136711, 0, 1, 31, 1, 3, 69331, 0, 0, 12, 0, '', 'Blessed Torch - only on Mummified Remains (DC)');
