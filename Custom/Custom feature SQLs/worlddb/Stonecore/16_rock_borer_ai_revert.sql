-- The Stonecore (map 725): takes 16_rock_borer_ai.sql back.

UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 42845;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 42845 AND `source_type` = 0;
