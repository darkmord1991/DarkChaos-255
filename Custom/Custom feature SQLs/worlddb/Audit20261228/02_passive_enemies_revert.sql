-- Undo of 02_passive_enemies.sql

UPDATE `creature_template` SET `AIName` = '' WHERE `AIName` = 'AggressorAI' AND `entry` IN (
    38750, 40170, 40668, 42543, 45642, 45648, 45649, 56034, 58117, 59367, 59680, 59984, 60668, 60748, 63993, 64411,
    66142, 68544, 3636640, 3636649, 3639833, 3640340, 3640650, 4142592, 4142815, 4145301);
UPDATE `creature_template` SET `AIName` = '' WHERE `AIName` = 'ReactorAI' AND `entry` IN (58415, 60860, 2158415);
