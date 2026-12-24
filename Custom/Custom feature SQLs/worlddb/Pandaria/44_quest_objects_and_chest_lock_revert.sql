-- Undo of 44_quest_objects_and_chest_lock.sql (read at the server start)

UPDATE `gameobject_loot_template` SET `QuestRequired` = 0 WHERE `Entry` = 211306 AND `Item` = 80511;
UPDATE `gameobject_loot_template` SET `QuestRequired` = 0 WHERE `Entry` = 211396 AND `Item` = 80807;
UPDATE `gameobject_loot_template` SET `QuestRequired` = 0 WHERE `Entry` = 40483 AND `Item` = 75217;
UPDATE `gameobject_loot_template` SET `QuestRequired` = 0 WHERE `Entry` = 40514 AND `Item` = 76209;

UPDATE `gameobject_template` SET `Data0` = 2129
WHERE `entry` BETWEEN 220994 AND 221026 AND `type` = 3 AND `ScriptName` = 'go_timeless_isle_chest' AND `Data0` = 8200;
