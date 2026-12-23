-- Pandaria: harmless error lines that release 9 writes at every start. Undo: 41_start_lines_revert.sql
-- Heart of Fear: MoP's creature type 15 (aberration) does not exist here, the server made humanoids of the two ambers; 10 = not specified. Spell 123811 has no target
-- "stored place", its row did nothing. Mogu'shan Vaults: the turn of Elegon's floor had a wrong length; the server used the orientation, as this row does now.
UPDATE `creature_template` SET `type` = 10 WHERE `entry` IN (63597, 64132, 463597, 464132, 563597, 564132, 663597, 664132) AND `type` = 15;
DELETE FROM `spell_target_position` WHERE `ID` = 123811 AND `EffectIndex` = 0;
UPDATE `gameobject` SET `rotation0` = 0, `rotation1` = 0, `rotation2` = 1, `rotation3` = 0 WHERE `guid` = 4442175 AND `id` = 213526;
