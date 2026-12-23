-- Undo of 41_start_lines.sql
UPDATE `creature_template` SET `type` = 15 WHERE `entry` IN (63597, 64132, 463597, 464132, 563597, 564132, 663597, 664132) AND `type` = 10;
DELETE FROM `spell_target_position` WHERE `ID` = 123811 AND `EffectIndex` = 0;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(123811, 0, 1009, -2275.27, 258.48, 406.38, 3.12, 18414);
UPDATE `gameobject` SET `rotation0` = 0.000488281, `rotation1` = 0.00030613, `rotation2` = 0.292623, `rotation3` = 0.995623 WHERE `guid` = 4442175 AND `id` = 213526;
