-- =====================================================================
-- Shado-Pan Monastery (959) in the Universal Quest Master (700100) system
-- ---------------------------------------------------------------------
-- As in DungeonQuest/pandaria_dungeons_quest_master.sql for the first two Pandaria dungeons: the quest-master follower
-- spawns in the instance and offers / takes back the quests started inside.
--
--   map  dungeon              levels   follower look (the giver at the entrance)   quests
--   959  Shado-Pan Monastery  209-215  41861 Ban Bearheart (62236)                 30757, 31342
--
-- Levels are the zone's (informational only, the quests keep their own MinLevel). expansion 4 = Mists of Pandaria.
-- Left out on purpose: 31031 is a breadcrumb that starts outside, in Kun-Lai Summit; only its ender stands inside.
--
-- Apply AFTER 08_quests.sql, which creates the quests and their givers. It deletes starter / ender rows by giver and
-- quest, so running it again keeps the 700100 rows of this file.
-- Undo: 12_dungeon_quest_master_revert.sql.
-- =====================================================================
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 959 AND `quest_master_entry` = 700100;
INSERT INTO `dc_dungeon_npc_mapping`
    (`map_id`, `quest_master_entry`, `dungeon_name`, `expansion`, `min_level`, `max_level`, `enabled`, `display_id`)
VALUES (959, 700100, 'Shado-Pan Monastery', 4, 209, 215, 1, 41861);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` IN (30757, 31342);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES (30757, 959, 1), (31342, 959, 1);
DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` IN (30757, 31342);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES (700100, 30757), (700100, 31342);
DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` IN (30757, 31342);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES (700100, 30757), (700100, 31342);
