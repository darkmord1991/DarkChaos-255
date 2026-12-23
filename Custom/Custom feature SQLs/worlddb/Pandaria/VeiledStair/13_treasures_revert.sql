-- The Veiled Stair: takes 13_treasures.sql back; characters keep what they have found

UPDATE `gameobject_template` SET `ScriptName` = '' WHERE `entry` IN (213845, 214325);
DELETE FROM `quest_template_addon` WHERE `ID` IN (31428, 31867);
DELETE FROM `quest_template` WHERE `ID` IN (31428, 31867);
