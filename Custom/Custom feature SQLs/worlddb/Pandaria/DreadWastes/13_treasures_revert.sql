-- Dread Wastes: takes 13_treasures.sql back; characters keep what they have found

UPDATE `creature_template` SET `ScriptName` = '' WHERE `entry` IN (65552);
UPDATE `gameobject_template` SET `ScriptName` = '' WHERE `entry` IN
(213962, 213964, 213966, 213967, 213968, 213969, 213970, 213971, 213972);
DELETE FROM `quest_template_addon` WHERE `ID` IN (31430, 31431, 31432, 31433, 31434, 31435, 31436, 31437, 31438, 31666);
DELETE FROM `quest_template` WHERE `ID` IN (31430, 31431, 31432, 31433, 31434, 31435, 31436, 31437, 31438, 31666);
