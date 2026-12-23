-- Kun-Lai Summit: takes 12_treasures.sql back; characters keep what they have found

UPDATE `creature_template` SET `ScriptName` = '' WHERE `entry` = 64227;
UPDATE `gameobject_template` SET `ScriptName` = '' WHERE `entry` IN
(213751, 213768, 213769, 213770, 213771, 213774, 213782, 213793, 213842, 214407, 214438);
DELETE FROM `quest_template_addon` WHERE `ID` IN (31304, 31412, 31413, 31414, 31415, 31416, 31417, 31418, 31419, 31420, 31421, 31422, 31868);
DELETE FROM `quest_template` WHERE `ID` IN (31304, 31412, 31413, 31414, 31415, 31416, 31417, 31418, 31419, 31420, 31421, 31422, 31868);
