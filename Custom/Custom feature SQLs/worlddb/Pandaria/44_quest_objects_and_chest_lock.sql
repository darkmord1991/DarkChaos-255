-- Pandaria: quest objects nobody could click, and the lock of the Timeless Chests
--
-- 1. Three quest objects could be clicked by nobody: Revelite Crystal (quest 30636 Stones of Power), Battle Axe of the
--    Thunder King (quest 30642) and Zen Lotus (quest 29886). They open only for players on the quest, and the game reads
--    that from the mark "quest item" in their loot, which was missing. Chunk of Jade (quest 29928) could be clicked, but
--    did not sparkle; same mark.
-- 2. The 29 Timeless Chests of Kukuru's Grotto had lock 2129, which is a herbalism lock on this server: herbalists opened
--    them without a key, and Kukuru's key (item 101538) did nothing. They get lock 8200, which only that key opens.
--    Needs Lock.dbc with row 8200 on the server BEFORE the start; without it the chests stay shut for everybody.
-- Read at the server start. Can be run twice. Undo: 44_quest_objects_and_chest_lock_revert.sql

-- 1. quest items
UPDATE `gameobject_loot_template` SET `QuestRequired` = 1 WHERE `Entry` = 211306 AND `Item` = 80511; -- Revelite Crystal
UPDATE `gameobject_loot_template` SET `QuestRequired` = 1 WHERE `Entry` = 211396 AND `Item` = 80807; -- Battle Axe of the Thunder King
UPDATE `gameobject_loot_template` SET `QuestRequired` = 1 WHERE `Entry` = 40483 AND `Item` = 75217; -- Zen Lotus
UPDATE `gameobject_loot_template` SET `QuestRequired` = 1 WHERE `Entry` = 40514 AND `Item` = 76209; -- Chunk of Jade

-- 2. Timeless Chests
UPDATE `gameobject_template` SET `Data0` = 8200
WHERE `entry` BETWEEN 220994 AND 221026 AND `type` = 3 AND `ScriptName` = 'go_timeless_isle_chest' AND `Data0` = 2129;
