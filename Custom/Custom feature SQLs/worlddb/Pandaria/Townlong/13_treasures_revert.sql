-- Townlong Steppes: takes 13_treasures.sql back; characters keep what they have found

UPDATE `gameobject_template` SET `ScriptName` = '' WHERE `entry` IN
(213844, 213956, 213959, 213960, 213961);
DELETE FROM `quest_template_addon` WHERE `ID` IN (31423, 31424, 31425, 31426, 31427);
DELETE FROM `quest_template` WHERE `ID` IN (31423, 31424, 31425, 31426, 31427);
