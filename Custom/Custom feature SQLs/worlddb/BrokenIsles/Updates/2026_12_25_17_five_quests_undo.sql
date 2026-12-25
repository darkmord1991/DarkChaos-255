-- Takes 2026_12_25_17_five_quests.sql back
-- For the database acore_world.

UPDATE `gameobject_loot_template` SET `QuestRequired` = 0 WHERE `Entry` = 240346 AND `Item` = 122447;
UPDATE `creature_template` SET `faction` = 1375 WHERE `entry` IN (99433, 99434, 99435, 99436);
UPDATE `gameobject_template` SET `Data0` = 2382 WHERE `entry` IN (240600, 249829);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 91904;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91904 AND `source_type` = 0;
UPDATE `creature_template` SET `faction` = 14, `unit_flags` = 0 WHERE `entry` = 107544;
